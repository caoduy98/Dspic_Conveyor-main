#ifndef __PROFIBUS_MASTER_C__
#define __PROFIBUS_MASTER_C__

#include <stdint.h>
#include <stdbool.h>
#include "profibus_master.h"

#define PROFIBUS_MAX_RX 64
#define PROFIBUS_MAX_TX 64

#define PROFIBUS_RES_READ 16
#define PROFIBUS_RES_WRITE 16

#define FROFIBUS_TX_ENABLE output_high(DTE);
#define FROFIBUS_RX_ENABLE output_low(DTE);

volatile uint16_t pfbus_tick = 0;
uint8_t pfbus_rx_count = 0;
uint8_t pfbus_rx_target = 0;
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
    slave_addr = 0;
    pdu_size = 0;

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
}

void PROFIBUS_TickHandler(void)
{
    if(pfbus_tick)
    {
        pfbus_tick--;
    }
}

void PROFIBUS_SetSlaveAddress(uint8_t destination_add, uint8_t new_address)
{
    // Creat message
    memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
    pfbus_tx_buff[0] = SD2;
    pfbus_tx_buff[1] = 9;
    pfbus_tx_buff[2] = 9;
    pfbus_tx_buff[3] = SD2;
    pfbus_tx_buff[4] = destination_add | 0x80;     // Destination code
    pfbus_tx_buff[5] = MASTER_ADD_DEFAULT;  // Source code
    pfbus_tx_buff[6] = 0x40;                // Function code
    pfbus_tx_buff[7] = SAP_SET_SLAVE_ADR;   // DSAP
    pfbus_tx_buff[8] = 62;                  // SSAP
    pfbus_tx_buff[9] = new_address;
    pfbus_tx_buff[10]= IDENT_HIGH_BYTE;
    pfbus_tx_buff[11]= IDENT_LOW_BYTE;
    pfbus_tx_buff[12]= 0x00;                // Extensions
    pfbus_tx_buff[13]= pfbus_check_sum(&pfbus_tx_buff[4], 3);
    pfbus_tx_buff[14]= ED;
    // Transmit telegram
    pfbus_transmitData(pfbus_tx_buff, 15);
    // Wait response
    pfbus_tick = 1000;
    pfbus_rx_target = 1;
    do
    {
        if(pfbus_rx_count == pfbus_rx_target) break;
    } while(pfbus_tick);
    // check response
    if(pfbus_rx_buff[0] == SC)
    {
        // Set Success
    }
    
    // Reset variable
    pfbus_rx_target = 0;
    pfbus_tick = 0;
    pfbus_rx_count = 0;
    memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);
}

void PROFIBUS_SetNumberInput(uint8_t destination_add, uint8_t number_input, uint8_t number_output)
{
    pfbus_input_size = number_input;
    pfbus_output_size = number_output;
/*    // Creat message
    memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
    pfbus_tx_buff[0] = SD2;
    pfbus_tx_buff[1] = 4;
    pfbus_tx_buff[2] = 4;
    pfbus_tx_buff[3] = SD2;
    pfbus_tx_buff[4] = destination_add | 0x80;     // Destination code
    pfbus_tx_buff[5] = MASTER_ADD_DEFAULT;  // Source code
    pfbus_tx_buff[6] = 0x40;                // Function code
    pfbus_tx_buff[7] = SAP_CHK_CFG      ;   // DSAP
    pfbus_tx_buff[8] = 62;                  // SSAP
    pfbus_tx_buff[9] = (number_input & CFG_BYTE_CNT_) | CFG_INPUT;
    pfbus_tx_buff[10] = (number_output & CFG_BYTE_CNT_) | CFG_INPUT;
    pfbus_tx_buff[11]= pfbus_check_sum(&pfbus_tx_buff[4], 7);
    pfbus_tx_buff[12]= ED;
    // Transmit telegram
    pfbus_transmitData(pfbus_tx_buff, 13);
    // Wait response
    pfbus_tick = 1000;
    pfbus_rx_target = 1;
    do
    {
        if(pfbus_rx_count == pfbus_rx_target) break;
    } while(pfbus_tick);
    // check response
    if(pfbus_rx_buff[0] == SC)
    {
        // Set Success
    }
    
    // Reset variable
    pfbus_rx_target = 0;
    pfbus_tick = 0;
    pfbus_rx_count = 0;
    memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);*/
}

void PROFIBUS_CyclicData(uint8_t destination_add, uint8_t* pIn, uint8_t* pOut)
{
    // Creat message
    memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);
    pfbus_tx_buff[0] = SD2;
    pfbus_tx_buff[1] = pfbus_input_size;
    pfbus_tx_buff[2] = pfbus_input_size;
    pfbus_tx_buff[3] = SD2;
    pfbus_tx_buff[4] = destination_add;     // Destination code
    pfbus_tx_buff[5] = MASTER_ADD_DEFAULT;  // Source code
    pfbus_tx_buff[6] = REQUEST_ + FCV_ + SRD_HIGH;  // Function code
    for (uint8_t i = 0; i < pfbus_input_size; i++)
    {
        pfbus_tx_buff[7 + i] = pOut[i];
    }
    
    pfbus_tx_buff[7 + pfbus_input_size]= pfbus_check_sum(&pfbus_tx_buff[4], pfbus_input_size + 3);
    pfbus_tx_buff[8 + pfbus_input_size]= ED;
    // Transmit telegram
    pfbus_transmitData(pfbus_tx_buff, pfbus_input_size + 9);
    // Wait response
    pfbus_tick = 1000;
    pfbus_rx_target = pfbus_output_size + 9;
    do
    {
        if(pfbus_rx_count == pfbus_rx_target) break;
    } while(pfbus_tick);

    if (!pfbus_tick)
    {
        return;
    }
    
    // check response
    if(pfbus_rx_buff[0] == SD2)
    {
        // Set Success du lieu bat dau tu index = 7
        for (uint8_t i = 0; i < pfbus_input_size; i++)
        {
            pIn[i] = pfbus_rx_buff[7 + i];
        }
    }
    
    // Reset variable
    pfbus_rx_target = 0;
    pfbus_tick = 0;
    pfbus_rx_count = 0;
    memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);
}

bool PROFIBUS_GetStatus(uint8_t destination_add)
{
    bool ret = false;
    // Creat message
    memset(pfbus_tx_buff, 0x00, PROFIBUS_MAX_TX);

    pfbus_tx_buff[0] = SD1;
    pfbus_tx_buff[1] = destination_add;     // Destination code
    pfbus_tx_buff[2] = MASTER_ADD_DEFAULT;  // Source code
    pfbus_tx_buff[3] = REQUEST_ + FDL_STATUS;  // Function code
    pfbus_tx_buff[4] = pfbus_check_sum(&pfbus_tx_buff[1], 3);
    pfbus_tx_buff[5] = ED;
    // Transmit telegram
    pfbus_transmitData(pfbus_tx_buff, 6);
    // Wait response
    pfbus_tick = 1000;
    pfbus_rx_target = 1;
    do
    {
        if(pfbus_rx_count == pfbus_rx_target) break;
    } while(pfbus_tick);

    // check response
    if(pfbus_rx_buff[0] == SD1 && pfbus_rx_buff[3] == FDL_STATUS_OK)
    {
        ret = true;
    }
    
    // Reset variable
    pfbus_rx_target = 0;
    pfbus_tick = 0;
    pfbus_rx_count = 0;
    memset(pfbus_rx_buff, 0x00, PROFIBUS_MAX_RX);

    return ret;
}


static void pfbus_transmitData(uint8_t *pData, uint8_t length)
{
    FROFIBUS_TX_ENABLE
    delay_ms(5);
    for (uint8_t i = 0; i < length; i++)
    {
        fputc(pData[i], UART_FROFIBUS);
    }
    delay_ms(10);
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

#endif /* __PROFIBUS_MASTER_C__ */
