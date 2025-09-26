#include "mrf24j40.h"
#include <stdint.h>

uint16_t myShortAdd = 0x4001;
uint16_t myScShortAdd = 0x4000;
uint32_t myLongAddL = 0x00AACC00;
uint32_t myLongAddH = 0x12EEAA34;
uint16_t myPANID = 0x8000;
uint8_t mychannel = 25;
uint8_t rxbuffer[15] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};


uint8_t statHandleIt = 0;

void spi_write_long_address(uint16_t addr, uint8_t value);
uint8_t spi_read_long_address(uint16_t addr);

void spi_write_short_address(uint8_t addr, uint8_t value);
uint8_t spi_read_short_address(uint8_t addr);

void mrf_set_channel(uint8_t channel);
void mrf_address_rf(uint16_t shortAddr, uint32_t longAddrHigh, uint32_t longAddrLow, uint16_t panID);

uint8_t data = 0;

static void delay_loop_us(uint32_t us)
{
    delay_us(us);
}

static void HAL_Delay(uint16_t ms)
{
   delay_ms(ms);
}

void MRF24J40ME_Init (void)
{
    output_high(ZIGBEE_RESET);
    output_high(ZIGBEE_WAKE);
    output_low(SPI_SCK);
    output_low(SPI_MOSI);
    output_high(ZIGBEE_CS);
    
    output_low(ZIGBEE_RESET);
    HAL_Delay(30);
    output_high(ZIGBEE_RESET);
    output_high(ZIGBEE_WAKE);
    HAL_Delay(1000);
    
    spi_write_short_address(WRITE_SOFTRST,0x07);
    spi_write_short_address(WRITE_RXMCR,0x01);
    spi_write_short_address(WRITE_RXFLUSH,0x00);
    mrf_address_rf(myShortAdd, myLongAddH, myLongAddL, myPANID);
    spi_write_long_address(RFCTRL0,0x03);
    spi_write_long_address(RFCTRL1,0x02); 
    spi_write_long_address(RFCTRL2,0x80);
    spi_write_long_address(RFCTRL3, TX_POWER);
    spi_write_long_address(RFCTRL6,0x90);
    spi_write_long_address(RFCTRL7,0x80);
    spi_write_long_address(RFCTRL8,0x10);
    spi_write_long_address(SCLKDIV, 0x21);

    spi_write_short_address(WRITE_BBREG2,0x80);
    spi_write_short_address(WRITE_RSSITHCCA,0x60);
    spi_write_short_address(WRITE_BBREG6,0x40);

    spi_write_short_address(WRITE_GPIODIR,0x08);
    spi_write_short_address(WRITE_GPIO,0x08);
    spi_write_long_address(TESTMODE, 0x0F);

    spi_write_short_address(WRITE_FFOEN, 0x98);
    spi_write_short_address(WRITE_TXPEMISP, 0x95);
    while(1)
    {
        data = spi_read_long_address(RFSTATE);
        if((data & 0xA0) == 0xA0)
        {
            break;
        }
        HAL_Delay(500);
    };

    spi_write_short_address(WRITE_INTMSK,0xF7);

    spi_write_long_address(RFCTRL0, 0x03);
    spi_write_long_address(RFCTRL1, 0x02);
    mrf_set_channel(mychannel);
    spi_write_short_address(WRITE_RFCTL,0x04);
    spi_write_short_address(WRITE_RFCTL,0x00);
    HAL_Delay(1);
    statHandleIt = 0;
}

void MRF24J40ME_InterruptHandle(void)
{
    statHandleIt = 1;
}

uint32_t data_rec = 0;
extern bool set_speed;
extern uint16_t speed_conveyor;

void MRF24J40ME_Process(void)
{
    if(statHandleIt)
    {
        statHandleIt = 0;
        spi_write_short_address(WRITE_BBREG1,0x04);
        uint8_t set_framelength = 15;
        uint8_t framelength = spi_read_long_address(0x300);
        uint8_t pan_id_low = spi_read_long_address(0x304);
        uint8_t pan_id_high = spi_read_long_address(0x305);
        uint16_t pan_id = pan_id_high*256 + pan_id_low;
        if((framelength == set_framelength + 4) && (pan_id == myPANID))
        {
            for(uint8_t j = 0; j < set_framelength; j ++)
            {
                rxbuffer[j] = spi_read_long_address(0x301 + j);
            }

            uint8_t read_crc_low = spi_read_long_address(0x301 + set_framelength);
            uint8_t read_crc_high = spi_read_long_address(0x302 + set_framelength);
            uint16_t crc_return = read_crc_high*256 + read_crc_low;
            spi_write_short_address(WRITE_BBREG1,0x00);
            
            data_rec = rxbuffer[14]*16777216 + rxbuffer[13]*65536 + rxbuffer[12]*256 + rxbuffer[11];
            if(rxbuffer[11] == 'S')
            {
               speed_conveyor = rxbuffer[12]*256 + rxbuffer[13];
               set_speed = true;
            }
        }
        else 
        {
            spi_write_short_address(WRITE_BBREG1,0x00);
        }
        spi_read_short_address(READ_ISRSTS);
    }
}

uint8_t txbuffer[15] = {0};

void send_data_txfifo (uint8_t *send_data,uint8_t header_length, 
                                uint8_t data_length, uint16_t crc)
{
   spi_write_long_address(0x000,header_length);
   spi_write_long_address(0x001,header_length + data_length + 2);
   for(uint8_t j = 0; j < (header_length + data_length); j ++)
   {
      spi_write_long_address(0x002 + j,*send_data++);
   }
   spi_write_long_address(0x002 + header_length + data_length,(crc&0x00FF));
   spi_write_long_address(0x003 + header_length + data_length,((crc >> 8)&0x00FF));
   spi_write_short_address(WRITE_TXNMTRIG,0x01);
}

void send_data_buffer_crc (uint8_t num_steps,uint8_t frame_type,
uint8_t securty,uint8_t dsPANID,uint16_t dsShortAdd,uint32_t data)
{
    //unsigned int16 crc_send;
   txbuffer[0]  = num_steps;
   txbuffer[1]  = frame_type;
   txbuffer[2]  = securty;
   txbuffer[3]  = (myPANID&0x00FF);
   txbuffer[4]  = ((myPANID >> 8)&0x00FF);
   txbuffer[5]  = (dsShortAdd&0x00FF);
   txbuffer[6]  = ((dsShortAdd >> 8)&0x00FF);
   txbuffer[7]  = (myPANID&0x00FF);
   txbuffer[8]  = ((myPANID >> 8)&0x00FF);
   txbuffer[9]  = (myShortAdd&0x00FF);
   txbuffer[10] = ((myShortAdd >> 8)&0x00FF);
   txbuffer[11] = (data&0x000000FF);
   txbuffer[12] = ((data >> 8)&0x000000FF);
   txbuffer[13] = ((data >> 16)&0x000000FF);
   txbuffer[14] = ((data >> 24)&0x000000FF);
   uint16_t crc_send = 12345;
   send_data_txfifo(txbuffer,11,4,crc_send);
}

void MRF24J40ME_SendData(uint32_t value)
{
    send_data_buffer_crc (1,0x03,0x56,myPANID,myScShortAdd,value);
}

void MRF24J40ME_SendSpeed(uint16_t value)
{
   txbuffer[0]  = 1;
   txbuffer[1]  = 0x03;
   txbuffer[2]  = 0x56;
   txbuffer[3]  = (myPANID&0x00FF);
   txbuffer[4]  = ((myPANID >> 8)&0x00FF);
   txbuffer[5]  = (myScShortAdd&0x00FF);
   txbuffer[6]  = ((myScShortAdd >> 8)&0x00FF);
   txbuffer[7]  = (myPANID&0x00FF);
   txbuffer[8]  = ((myPANID >> 8)&0x00FF);
   txbuffer[9]  = (myShortAdd&0x00FF);
   txbuffer[10] = ((myShortAdd >> 8)&0x00FF);
   txbuffer[11] = 'S';
   txbuffer[12] = value / 256;
   txbuffer[13] = value % 256;
   txbuffer[14] = 0x01;
   uint16_t crc_send = 12345;
   send_data_txfifo(txbuffer,11,4,crc_send);
}


void mrf_set_channel(uint8_t channel)
{
    if((channel >= 11)&&(channel < 26))
    spi_write_long_address(RFCTRL0,((channel-11)<<4)|0x03);
    spi_write_short_address(WRITE_RFCTL,0x04);   // reset RF state machine
    spi_write_short_address(WRITE_RFCTL,0x00);   // back to normal
}

void mrf_address_rf(uint16_t shortAddr, uint32_t longAddrHigh, uint32_t longAddrLow, uint16_t panID)
{
    spi_write_short_address(WRITE_SADRL, (shortAddr & 0x00FF));
    spi_write_short_address(WRITE_SADRH, ((shortAddr >> 8)&0x00FF));
    spi_write_short_address(WRITE_PANIDL,(panID & 0x00FF));
    spi_write_short_address(WRITE_PANIDH,((panID >> 8)&0x00FF));
    spi_write_short_address(WRITE_EADR0, (longAddrLow & 0x000000FF));
    spi_write_short_address(WRITE_EADR1, ((longAddrLow >> 8)&0x000000FF));
    spi_write_short_address(WRITE_EADR2, ((longAddrLow >> 16)&0x000000FF));
    spi_write_short_address(WRITE_EADR3, ((longAddrLow >> 24)&0x000000FF));
    spi_write_short_address(WRITE_EADR4, (longAddrHigh & 0x000000FF));
    spi_write_short_address(WRITE_EADR5, ((longAddrHigh >> 8)&0x000000FF));
    spi_write_short_address(WRITE_EADR6, ((longAddrHigh >> 16)&0x000000FF));
    spi_write_short_address(WRITE_EADR7, ((longAddrHigh >> 24)&0x000000FF));
}

void write_spi_data (uint8_t data)
{
    output_low(SPI_SCK);
    for(uint8_t i = 0; i < 8; i++)
    {
        if(((data >> (7 - i)) & 0x01))
        {
            output_high(SPI_MOSI);
        }
        else
        {
            output_low(SPI_MOSI);
        }
        output_high(SPI_SCK);
        delay_us(10);
        output_low(SPI_SCK);
        delay_us(10);
    }
}
uint8_t read_spi_data (void)
{
    uint8_t spi_data = 0xef;
    output_low(SPI_MOSI);
    delay_us(100);
    for(uint8_t i = 0; i < 8; i++)
    {
        
        if(input_state(SPI_MISO))
        {
            spi_data = (spi_data <<1)|1;
        }
        else
        {
            spi_data = (spi_data <<1)|0;
        }
        output_high(SPI_SCK);
        delay_us(10);
        output_low(SPI_SCK);
        delay_us(10);
    }
    
   return (spi_data);
}

void spi_write_long_address(uint16_t addr, uint8_t value)
{
    output_low(ZIGBEE_CS);
    delay_loop_us(100);
    write_spi_data((((addr>>3))&0x7F)|0x80);
    write_spi_data((((addr<<5))&0xE0)|0x10);
    write_spi_data(value);
    output_high(ZIGBEE_CS);
}

uint8_t spi_read_long_address(uint16_t addr)
{

    uint8_t ret_reg = 0x00;
    output_low(ZIGBEE_CS);
    delay_loop_us(100);
    write_spi_data(((addr>>3)&0x7F)|0x80);
    write_spi_data((addr<<5)&0xE0);
    ret_reg = read_spi_data();
    output_high(ZIGBEE_CS);
    delay_loop_us(100);
    return ret_reg;
}

void spi_write_short_address(uint8_t addr, uint8_t value)
{
    output_low(ZIGBEE_CS);
    write_spi_data(addr);
    write_spi_data(value);
    output_high(ZIGBEE_CS);
}

uint8_t spi_read_short_address(uint8_t addr)
{
    uint8_t ret_reg = 0x00;
    output_low(ZIGBEE_CS);
    delay_loop_us(100);
    write_spi_data(addr);
    ret_reg = read_spi_data();
    output_high(ZIGBEE_CS);
    
    return ret_reg;
}



