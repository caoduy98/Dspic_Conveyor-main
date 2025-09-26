#ifndef __LIB_MODBUS_MASTER_C__
#define __LIB_MODBUS_MASTER_C__

#include "lib_modbus_master.h"

#define MODBUS_MAX_RX      64
#define MODBUS_MAX_TX      64

#define MODBUS_TX_ENABLE   output_high(DTE);
#define MODBUS_RX_ENABLE   output_low(DTE);

uint8_t modbus_rx_buff[MODBUS_MAX_RX];
uint8_t modbus_tx_buff[MODBUS_MAX_TX];

uint8_t modbus_rx_count = 0;
uint8_t modbus_tx_count = 0;

volatile uint8_t modbus_timeout = 0;

static void modbus_transmitData(uint8_t * pData, uint8_t length);
static uint16_t modbus_crc(uint8_t * pData, uint8_t length);

void MODBUS_Init(void)
{
   memset(modbus_rx_buff, 0x00, MODBUS_MAX_RX);
   memset(modbus_tx_buff, 0x00, MODBUS_MAX_TX);
   modbus_rx_count = 0;
   modbus_tx_count = 0;
   
   MODBUS_RX_ENABLE
}

void MODBUS_GetData(uint8_t value)
{
   modbus_rx_buff[modbus_rx_count] = value;
   modbus_rx_count++;
   if(modbus_rx_count >= MODBUS_MAX_RX) modbus_rx_count = 0;
}

void MODBUS_TickCheckMs(void)
{
   if(modbus_timeout)
   {
      modbus_timeout--;
   }
}

bool MODBUS_ReadCoil(uint8_t addr_slave, uint16_t addr_coil, uint16_t length, uint8_t *pData)
{
   uint16_t crc_tx;
   uint8_t rx_count_taget = 0;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = addr_slave;
   
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_READ_COILS;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_coil >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = addr_coil & 0xFF;
   
   modbus_tx_buff[modbus_tx_count++] = (length >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = length & 0xFF;
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
   //wait time out
   rx_count_taget = (length + 7) / 8 + 5; //1 + 1 + 1 + 2
   modbus_timeout = 1000;
   do
   {
      if(modbus_rx_count == rx_count_taget) break;
   }while(modbus_timeout);
   
   if(modbus_timeout == 0) return false;
   
   // check data
}

bool MODBUS_ReadRegister(uint8_t addr_slave, uint16_t addr_res, uint16_t length, uint16_t * pData)
{
   uint16_t crc_tx;
   uint8_t rx_count_taget = 0;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = addr_slave;
   
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_READ_HOLDING_REGS;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_res >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = addr_res & 0xFF;
   
   modbus_tx_buff[modbus_tx_count++] = (length >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = length & 0xFF;
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
   //wait time out
   rx_count_taget = (length * 2 )  + 5; 
   modbus_timeout = 1000;
   do
   {
      if(modbus_rx_count == rx_count_taget) break;
   }while(modbus_timeout);
   
   if(modbus_timeout == 0) return false;
   // check data
}

bool MODBUS_WriteCoils(uint8_t addr_slave, uint16_t addr_coil, uint16_t value)
{
   uint16_t crc_tx;
   uint8_t rx_count_taget = 0;
   uint16_t state_coil = 0;
   
   if(value == 1) state_coil = 0xFF00;
   
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = addr_slave;
   
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_WRITE_SINGLE_COIL;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_coil >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = addr_coil & 0xFF;
   
   modbus_tx_buff[modbus_tx_count++] = (state_coil >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = state_coil & 0xFF;
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
   //wait time out
   rx_count_taget = 8;
   modbus_timeout = 1000;
   do
   {
      if(modbus_rx_count == rx_count_taget) break;
   }while(modbus_timeout);
   
   if(modbus_timeout == 0) return false;
   // check data
}

bool MODBUS_WriteRegister(uint8_t addr_slave, uint16_t addr_res, uint16_t value)
{
   uint16_t crc_tx;
   uint8_t rx_count_taget = 0;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = addr_slave;
   
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_WRITE_SINGLE_REG;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_res >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = addr_res & 0xFF;
   
   modbus_tx_buff[modbus_tx_count++] = (value >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = value & 0xFF;
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
   //wait time out
   rx_count_taget = 8;
   modbus_timeout = 1000;
   do
   {
      if(modbus_rx_count == rx_count_taget) break;
   }while(modbus_timeout);
   
   if(modbus_timeout == 0) return false;
   // check data
}

static void modbus_transmitData(uint8_t * pData, uint8_t length)
{
   MODBUS_TX_ENABLE
   delay_ms(5);
   for(uint8_t i = 0; i < length; i++)
   {
      fputc(pData[i], MODBUS_PORT);
   }
   delay_ms(20);
   MODBUS_RX_ENABLE
}

static uint16_t modbus_crc(uint8_t * pData, uint8_t length)
{
   uint16_t temp, temp2, flag;
   temp = 0xFFFF;
   for(uint8_t i = 0; i < length; i++)
   {
      temp = temp ^ *(pData + i);
      for(uint8_t j = 1; j <= 8; j++)
      {
         flag = temp & 0x0001;
         temp >>= 1;
         if (flag)
         temp ^= 0xA001;
      }
   }
   // Reverse byte order.
   temp2 = temp >> 8;
   temp = (temp << 8) | temp2;
   temp &= 0xFFFF;
   // the returned value
   // crcLo byte is first & crcHi byte is last
   return temp;
}

#endif /* __LIB_MODBUS_MASTER_C__ */

