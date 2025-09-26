#ifndef __PROFIBUS_SLAVE_C__
#define __PROFIBUS_SLAVE_C__

#include <stdint.h>
#include <stdbool.h>
#include "profibus_slave.h"

#define PROFIBUS_MAX_RX 64
#define PROFIBUS_MAX_TX 64

#define PROFIBUS_RES_READ 16
#define PROFIBUS_RES_WRITE 16

#define FROFIBUS_TX_ENABLE output_high(DTE);
#define FROFIBUS_RX_ENABLE output_low(DTE);

extern bool run_state;
extern uint16_t speed_conveyor;
extern bool set_speed;

volatile uint8_t pfbus_tick = 0;
uint8_t pfbus_rx_count = 0;
uint8_t pfbus_tx_count = 0;

uint8_t pfbus_rx_buff[PROFIBUS_MAX_RX];
uint8_t pfbus_tx_buff[PROFIBUS_MAX_TX];

uint8_t pfbus_group;

uint8_t telegramm_type = 0;
uint8_t dsap_value; // SAP Destination
uint8_t ssap_value; // SAP Source
uint8_t process_data = 0;
uint8_t function_code = 0;
uint8_t destination_add = 0;
uint8_t source_add = 0;
uint8_t slave_addr = 0;
uint8_t check_sum = 0;
uint8_t pdu_size = 0;

uint8_t pfbus_write_register[PROFIBUS_RES_WRITE];
uint8_t pfbus_read_register[PROFIBUS_RES_READ];

uint8_t pfbus_input_size;
uint8_t pfbus_output_size;

static void pfbus_transmitData(uint8_t *pData, uint8_t length);
static bool pfbus_check_match(uint8_t destination_add);
static uint8_t pfbus_check_sum(uint8_t *data, uint8_t length);

void PROFIBUS_Init(void)
{
    memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);
    memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
    
    memset(pfbus_write_register, 0x00, PROFIBUS_RES_WRITE);
    memset(pfbus_read_register, 0x00, PROFIBUS_RES_READ);

    pfbus_rx_count = 0;
    pfbus_tx_count = 0;

    process_data = 0;
    telegramm_type = 0;
    dsap_value = 0;
    ssap_value = 0;

    function_code = 0;
    destination_add = 0;
    source_add = 0;
    check_sum = 0;
    slave_addr = SLAVE_ADDRESS;
    pdu_size = 0;
    
    pfbus_output_size = 4;
    pfbus_input_size = 4;
    
    FROFIBUS_RX_ENABLE
}

void PROFIBUS_GetRxData(uint8_t data)
{
    pfbus_rx_buff[pfbus_rx_count] = data;
    pfbus_rx_count++;
    if (pfbus_rx_count >= PROFIBUS_MAX_RX)
    {
        pfbus_rx_count = 0;
    }

    pfbus_tick = 5;
}

void PROFIBUS_Process(void)
{
    if (pfbus_tick)
    {
        pfbus_tick--;
        if (!pfbus_tick) //  time out = 0
        {
            process_data = false;
            telegramm_type = pfbus_rx_buff[0];

            switch (telegramm_type)
            {
            case SD1:
                // Check length telegram
                if (pfbus_rx_count != 6)
                    break;
                // Get information
                destination_add = pfbus_rx_buff[1];
                source_add      = pfbus_rx_buff[2];
                function_code   = pfbus_rx_buff[3];
                check_sum       = pfbus_rx_buff[4];
                // Check address and check sum
                if (pfbus_check_match(destination_add) == false)
                    break;
                if (pfbus_check_sum(&pfbus_rx_buff[1], 3) != check_sum)
                    break;
                // Set Handle
                process_data = true;
                break;

            case SD2:
                // Check length telegram
                if (pfbus_rx_count != (pfbus_rx_buff[1] + 9))
                    break;
                // Get information
                pdu_size        = pfbus_rx_buff[1];
                destination_add = pfbus_rx_buff[4];
                source_add      = pfbus_rx_buff[5];
                function_code   = pfbus_rx_buff[6];
                check_sum       = pfbus_rx_buff[pdu_size + 7];
                // Check address and check sum
                if (pfbus_check_match(destination_add) == false)
                    break;
                if (pfbus_check_sum(&pfbus_rx_buff[4], pdu_size + 3) != check_sum)
                    break;
                // Set Handle
                process_data = true;
                break;

            case SD3:
                /*// Check length telegram
                if (pfbus_rx_count != 14)
                    break;
                // Get information
                pdu_size        = 11; // DA + SA + FC + PDU
                destination_add = pfbus_rx_buff[1];
                source_add      = pfbus_rx_buff[2];
                function_code   = pfbus_rx_buff[3];
                check_sum       = pfbus_rx_buff[12];
                // Check address and check sum
                if (addmatch(destination_add) == false)
                    break;
                if (checksum(&pfbus_rx_buff[1], 11) != check_sum)
                    break;
                // Set Handle
                process_data = true;*/
                break;

            case SD4:
                // Token telegram
                break;

            default:
                break;
            }

            // Handle telegram have PDU
            if (process_data)
            {
                if ((destination_add & 0x80) && (source_add & 0x80))
                {
                    // Telegram 2 not 3
                    dsap_value = pfbus_rx_buff[7];
                    ssap_value = pfbus_rx_buff[8];

                    switch(dsap_value)
                    {
                        case SAP_SET_SLAVE_ADR:
                            slave_addr = pfbus_rx_buff[9];
                            // Create message response
                            memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
                            pfbus_tx_buff[0] = SC;
                            // Transmit data
                            pfbus_transmitData(pfbus_tx_buff, 1);
                            break;

                        case SAP_GLOBAL_CONTROL:
                            if (pfbus_rx_buff[9] & CLEAR_DATA_)
                            {
                                // Status "PLC not ready"
                            }
                            else
                            {
                                // Status "PLC OK"
                            }

                            // No response with Golobal Control
                            break;

                        case SAP_SLAVE_DIAGNOSIS:
                            // This is code simple -> no handler diagno
                            if (function_code == (REQUEST_ + FCB_ + SRD_HIGH))
                            {
                                pfbus_tx_buff[0] = SD2;
                                pfbus_tx_buff[1] = 11;  // Length of the PDU incl. DA, SA and FC
                                pfbus_tx_buff[2] = 11;
                                pfbus_tx_buff[3] = SD2;
                                pfbus_tx_buff[4] = source_add;
                                pfbus_tx_buff[5] = slave_addr;
                                pfbus_tx_buff[6] = DATA_LOW;
                                pfbus_tx_buff[7] = ssap_value;                    // Target SAP Master
                                pfbus_tx_buff[8] = dsap_value;                    // Source SAP Slave
                                pfbus_tx_buff[9]  = STATION_NOT_READY_;           // Status 1
                                pfbus_tx_buff[10] = STATUS_2_DEFAULT + PRM_REQ_;  // Status 2
                                pfbus_tx_buff[11] = DIAG_SIZE_OK;                 // Status 3
                                pfbus_tx_buff[12] = MASTER_ADD_DEFAULT;           // Address Master
                                pfbus_tx_buff[13] = IDENT_HIGH_BYTE;              // Ident high
                                pfbus_tx_buff[14] = IDENT_LOW_BYTE;               // Ident low
                                pfbus_tx_buff[15] = pfbus_check_sum(&pfbus_tx_buff[4], 11);
                                pfbus_tx_buff[16] = ED;
                                // Transmit data
                                pfbus_transmitData(pfbus_tx_buff, 17);
                            }
                            else if (function_code == (REQUEST_ + FCV_ + SRD_HIGH) ||
                                    function_code == (REQUEST_ + FCV_ + FCB_ + SRD_HIGH))
                            {
                                // Diagnostic request to check data from Check Config Request
                                pfbus_tx_buff[0] = SD2;
                                pfbus_tx_buff[1] = 11;  // Length of the PDU incl. DA, SA and FC
                                pfbus_tx_buff[2] = 11;
                                pfbus_tx_buff[3] = SD2;
                                pfbus_tx_buff[4] = source_add;
                                pfbus_tx_buff[5] = slave_addr;
                                pfbus_tx_buff[6] = DATA_LOW;
                                pfbus_tx_buff[7] = ssap_value;                    // Target SAP Master
                                pfbus_tx_buff[8] = dsap_value;                    // Source SAP slave
                                pfbus_tx_buff[9]  = 0x00;                         // Status 1
                                pfbus_tx_buff[10] = STATUS_2_DEFAULT;             // Status 2
                                pfbus_tx_buff[11] = DIAG_SIZE_OK;                 // Status 3
                                pfbus_tx_buff[12] = source_add - SAP_OFFSET;      // Address Master
                                pfbus_tx_buff[13] = IDENT_HIGH_BYTE;              // Ident high
                                pfbus_tx_buff[14] = IDENT_LOW_BYTE;               // Ident low
                                pfbus_tx_buff[15] = pfbus_check_sum(&pfbus_tx_buff[4], 11);
                                pfbus_tx_buff[16] = ED;
                                // Transmit data
                                pfbus_transmitData(pfbus_tx_buff, 17);
                            }
                            break;

                        case SAP_SET_PRM:
                            // After receiving the parameters, the DP slave changes state
                            // "Wait Parameter" (WPRM) in the state "Wait Configuration" (WCFG)

                            // Only accept data for our device
                            if ((pfbus_rx_buff[13] == IDENT_HIGH_BYTE) && (pfbus_rx_buff[14] == IDENT_LOW_BYTE))
                            {
                                // User Parameter Size = Length - DA, SA, FC, DSAP, SSAP, 7 Parameter Bytes
                                // Vendor_Data_size = pdu_size - 12;
                                // Read in user parameters
                                // Read group
                                // for (group = 0; uart_buffer[15] != 0; group++) uart_buffer[15]>>=1;
                                memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
                                pfbus_tx_buff[0] = SC;
                                // Transmit data
                                pfbus_transmitData(pfbus_tx_buff, 1);
                            }

                            break;

                        case SAP_CHK_CFG:
                            pfbus_input_size = 0;
                            pfbus_output_size = 0;

                            for(uint8_t cnt = 0; cnt < pdu_size - 5; cnt++)
                            {
                                switch (pfbus_rx_buff[9+cnt] & CFG_DIRECTION_)
                                {
                                    case CFG_INPUT:
                                        if (pfbus_rx_buff[9+cnt] & CFG_WORD)
                                        {
                                            pfbus_input_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1) * 2;
                                        }
                                        else
                                        {
                                            pfbus_input_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1);
                                        }
                                        break;

                                    case CFG_OUTPUT:
                                        if (pfbus_rx_buff[9+cnt] & CFG_WORD)
                                        {
                                            pfbus_output_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1) * 2;
                                        }
                                        else
                                        {
                                            pfbus_output_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1);
                                        }
                                        break;

                                    case CFG_INPUT_OUTPUT:
                                        if (pfbus_rx_buff[9+cnt] & CFG_WORD)
                                        {
                                            pfbus_input_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1) * 2;
                                            pfbus_output_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1) * 2;
                                        }
                                        else
                                        {
                                            pfbus_input_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1);
                                            pfbus_output_size += ((pfbus_rx_buff[9+cnt] & CFG_BYTE_CNT_) + 1);
                                        }
                                        break;

                                    case CFG_SPECIAL:
                                        // This is code simple -> no handler
                                        break;
                                    
                                    default:
                                        break;
                                }
                            }

                            // Create message
                            memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
                            pfbus_tx_buff[0] = SC;
                            // Transmit data
                            pfbus_transmitData(pfbus_tx_buff, 1);
                            break;
                        
                        default:
                            break;
                    }
                }
                else if (destination_add == slave_addr) // Destination: Slave address
                {
                    if (function_code == (REQUEST_ + FDL_STATUS))
                    {
                        
                        // Create message response
                        memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
                        pfbus_tx_buff[0] = SD1;
                        pfbus_tx_buff[1] = source_add;
                        pfbus_tx_buff[2] = slave_addr;
                        pfbus_tx_buff[3] = FDL_STATUS_OK;
                        pfbus_tx_buff[4] = pfbus_check_sum(&pfbus_tx_buff[1], 3);
                        pfbus_tx_buff[5] = ED;
                        // Transmit data
                        pfbus_transmitData(pfbus_tx_buff, 6);
                    }
                    else if ((function_code == (REQUEST_ + FCV_ + SRD_HIGH)) ||
                         (function_code == (REQUEST_ + FCV_ + FCB_ + SRD_HIGH)))
                   {
                       // Update Register Write
                       for (uint8_t i = 0; i < pfbus_output_size; i++)
                       {
                           pfbus_write_register[i] = pfbus_rx_buff[i + 7];
                       }
                       
                       if(run_state)
                       {
                           set_speed = true;
                           speed_conveyor = pfbus_write_register[0] * 256 + pfbus_write_register[1];
                       }
   
                       // Update Register Read
                       for (i = 0; i < pfbus_input_size; i++)
                       {
                           pfbus_tx_buff[i + 7] = pfbus_read_register[i];
                       }
   
                       // Create message
                       memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
                       pfbus_tx_buff[0] = SD2;
                       pfbus_tx_buff[1] = pfbus_input_size + 3;  // Length of the PDU incl. DA, SA and FC
                       pfbus_tx_buff[2] = pfbus_input_size + 3;
                       pfbus_tx_buff[3] = SD2;
                       pfbus_tx_buff[4] = source_add;
                       pfbus_tx_buff[5] = slave_addr;
                       pfbus_tx_buff[6] = DATA_LOW;
                       //Data is already filled in before the function is called
                       pfbus_tx_buff[7+pfbus_input_size] = pfbus_check_sum(&pfbus_tx_buff[4], pfbus_input_size + 3);
                       pfbus_tx_buff[8+pfbus_input_size] = ED;
                       // Transmit data
                       pfbus_transmitData(pfbus_tx_buff, pfbus_input_size + 9);
                   }
                }
                
               memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);
               pfbus_rx_count = 0;
            }
            else
            {
               memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);
               pfbus_rx_count = 0;
            }
        }
    }
}

static void pfbus_transmitData(uint8_t *pData, uint8_t length)
{
    FROFIBUS_TX_ENABLE
    delay_ms(5);
    for (uint8_t i = 0; i < length; i++)
    {
        fputc(pData[i], UART_PROFIBUS);
    }
    delay_ms(5);
    FROFIBUS_RX_ENABLE
}

static bool pfbus_check_match(uint8_t destination_add)
{
    if ((destination_add != slave_addr) &&              // Slave
        (destination_add != slave_addr + SAP_OFFSET) && // SAP Slave
        (destination_add != BROADCAST_ADD) &&           // Broadcast
        (destination_add != BROADCAST_ADD + SAP_OFFSET))
    { // SAP Broadcast
        return false;
    }
    return true;
}

static uint8_t pfbus_check_sum(uint8_t *data, uint8_t length)
{
    uint8_t csum = 0;
    while (length--)
    {
        csum += data[length];
    }
    return csum;
}

#endif /* __PROFIBUS_SLAVE_C__ */
