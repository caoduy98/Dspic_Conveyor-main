#ifndef __LIB_MODBUS_C__ 
#define __LIB_MODBUS_C__ 

#include "lib_modbus.h"

#define MODBUS_MAX_RX      64
#define MODBUS_MAX_TX      64

#define MODBUS_TX_ENABLE   output_high(DTE);
#define MODBUS_RX_ENABLE   output_low(DTE);

extern uint16_t speed_conveyor;
extern uint16_t all_object;
extern uint16_t magnetic_object;
extern bool set_speed;

uint16_t modbus_register_value[4] = {0}; //  tong so 4 thanh ghi
uint32_t modbus_coil = 0;              //  tong so 32 trang thai

uint8_t modbus_rx_buff[MODBUS_MAX_RX];
uint8_t modbus_tx_buff[MODBUS_MAX_TX];

uint8_t modbus_rx_count = 0;
uint8_t modbus_tx_count = 0;

volatile uint8_t modbus_tick = 0;

uint8_t bufReqest[MODBUS_MAX_RX] = {0};
uint8_t lengRequest = 0;

static void modbus_transmitData(uint8_t * pData, uint8_t length);
static uint16_t modbus_crc(uint8_t * pData, uint8_t length);
static void modbus_clearRxBuff(void);


static void mudbus_responseFunc01(uint16_t addr_start, uint16_t length);
static void modbus_responseFunc03(uint16_t addr_start, uint16_t length);
static void modbus_responseFunc05(uint16_t addr_start, uint16_t value);
static void modbus_responseFunc06(uint16_t addr_start, uint16_t value);

void MODBUS_Init(void)
{
   memset(modbus_rx_buff, 0x00, MODBUS_MAX_RX);
   memset(modbus_tx_buff, 0x00, MODBUS_MAX_TX);
   modbus_rx_count = 0;
   modbus_tx_count = 0;
   
   MODBUS_RX_ENABLE
}

void MODBUS_GetData(uint8_t data)
{
   modbus_rx_buff[modbus_rx_count] = data;
   modbus_rx_count++;
   if(modbus_rx_count >= MODBUS_MAX_RX) modbus_rx_count = 0;
   modbus_tick = 5;
}

extern bool run_state;
void MODBUS_Procees(void)
{
   uint8_t bytefollow = 0;
   uint16_t crc = 0;
   uint16_t addr = 0;
   uint16_t length_request = 0;
   uint16_t value_register_write;
   uint8_t func;

   if(modbus_tick)
   {
      modbus_tick--;
      if(!modbus_tick)
      {
         if(modbus_rx_count > 0)
         {
            /*Clear last request */
            memset(bufReqest, 0x00, MODBUS_MAX_RX);
            lengRequest = 0;

            if(modbus_rx_buff[0] == MODBUS_ADDR)
            {
               bufReqest[lengRequest++] = MODBUS_ADDR;
               bufReqest[lengRequest++] = modbus_rx_buff[1]; // functioncode
               func =  modbus_rx_buff[1];
               // Address resgiter
               bufReqest[lengRequest++] = modbus_rx_buff[2];
               bufReqest[lengRequest++] = modbus_rx_buff[3];
               addr = modbus_rx_buff[2];
               addr = addr << 8;
               addr = addr | modbus_rx_buff[3];
               // Length
               bufReqest[lengRequest++] = modbus_rx_buff[4];
               bufReqest[lengRequest++] = modbus_rx_buff[5];
               length_request = modbus_rx_buff[4];
               length_request = length_request << 8;
               length_request = length_request | modbus_rx_buff[5];
               value_register_write = length_request;
               
               if((modbus_rx_buff[1] == MODBUS_FUNCTION_WRITE_MULTIPLE_COILS) || (modbus_rx_buff[1] == MODBUS_FUNCTION_WRITE_MULTIPLE_REGS))
               {
                  /* Get byte follow */
                  bytefollow = modbus_rx_buff[6];
                  bufReqest[lengRequest++] = bytefollow;
                  
                  for(uint8_t count = 0; count < bytefollow; count++)
                  {
                     bufReqest[lengRequest++] = modbus_rx_buff[count + 7];
                  }
                  
                  bytefollow++;
               }
               else
               {
                  bytefollow = 0;
               }
               
               crc = modbus_rx_buff[6 + bytefollow];
               crc = ((crc << 8 ) | (modbus_rx_buff[7 + bytefollow]));
               if(crc == modbus_crc(bufReqest, lengRequest))
               {
                  switch(func)
                  {
                     case MODBUS_FUNCTION_READ_COILS:
                        mudbus_responseFunc01(addr, length_request);
                        break;
                        
                     case MODBUS_FUNCTION_READ_DISCRETE_INPUTS:
                        break;
                        
                     case MODBUS_FUNCTION_READ_HOLDING_REGS:
                        if(addr < 0x0004)
                        {
                           modbus_responseFunc03(addr, length_request);
                        }
                        break;
                        
                     case MODBUS_FUNCTION_READ_INPUT_REGS:
                        break;
                        
                     case MODBUS_FUNCTION_WRITE_SINGLE_COIL:
                        modbus_responseFunc05(addr, value_register_write);
                        break;
                        
                     case MODBUS_FUNCTION_WRITE_SINGLE_REG:
                        if(addr < 0x004)
                        {
                           modbus_responseFunc06(addr, value_register_write);
                        }
                        
                        if((addr == 0x0000) && run_state)
                        {
                           speed_conveyor  = value_register_write;
                           set_speed = true;
                        }
                        
                        break;
                        
                     case MODBUS_FUNCTION_WRITE_MULTIPLE_COILS:
                        break;
                        
                     case MODBUS_FUNCTION_WRITE_MULTIPLE_REGS:
                        break;
                  }
                  modbus_clearRxBuff();
               }
               else
               {
                  modbus_clearRxBuff();
               }
            }
         }
         
         modbus_clearRxBuff();
      }
   }
}

static void mudbus_responseFunc01(uint16_t addr_start, uint16_t length)
{
   uint16_t crc_tx;
   uint8_t temp_value = 0;
   uint8_t temp_length = length;
   uint8_t index_coil = 0;
   uint8_t count = 0;
   
   modbus_tx_count = 0;
   
   modbus_tx_buff[modbus_tx_count++] = MODBUS_ADDR;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_READ_COILS;
   // Gan do dai du lieu gui
   modbus_tx_buff[modbus_tx_count++] = (temp_length + 7) / 8;
   // Gan du lieu bit   
   do
   {
      if(READBIT(modbus_coil, addr_start + index_coil))
      {
         SETBIT(temp_value, count);
      }
      index_coil++;
      count++;
      if(count >= 8)
      {
         modbus_tx_buff[modbus_tx_count++] = temp_value;
         temp_value = 0;
         count = 0;
      }
      
      temp_length--;
      if((temp_length == 0) && (count != 0))
      {
         modbus_tx_buff[modbus_tx_count++] = temp_value;
         break;
      }
   }while(temp_length);
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
}

static void modbus_responseFunc03(uint16_t addr_start, uint16_t length)
{
   uint16_t crc_tx;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_ADDR;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_READ_HOLDING_REGS;
   
   modbus_tx_buff[modbus_tx_count++] = length  * 2;

   for(uint8_t i = 0; i < length; i++)
   {
      modbus_tx_buff[modbus_tx_count++] = (modbus_register_value[addr_start + i] >> 8 ) & 0xFF;
      modbus_tx_buff[modbus_tx_count++] =  modbus_register_value[addr_start + i] & 0xFF;
   }
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
   
   
}

static void modbus_responseFunc05(uint16_t addr_start, uint16_t value)
{
   uint16_t crc_tx;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_ADDR;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_WRITE_SINGLE_COIL;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_start >> 8 ) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = (addr_start & 0xFF);
   
   modbus_tx_buff[modbus_tx_count++] = (value >> 8 ) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = (value & 0xFF);
   
   if(value == 0xFF00)
   {
      SETBIT(modbus_coil, addr_start);
   }
   else
   {
      CLEARBIT(modbus_coil, addr_start);
   }
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
}

static void modbus_responseFunc06(uint16_t addr_start, uint16_t value)
{
   uint16_t crc_tx;
   modbus_tx_count = 0;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_ADDR;
   modbus_tx_buff[modbus_tx_count++] = MODBUS_FUNCTION_WRITE_SINGLE_REG;
   
   modbus_tx_buff[modbus_tx_count++] = (addr_start >> 8 ) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = (addr_start & 0xFF);
   
   modbus_tx_buff[modbus_tx_count++] = (value >> 8 ) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] = (value & 0xFF);
   
   modbus_register_value[addr_start] = value;
   
   crc_tx = modbus_crc(modbus_tx_buff, modbus_tx_count);
   modbus_tx_buff[modbus_tx_count++] = (crc_tx >> 8) & 0xFF;
   modbus_tx_buff[modbus_tx_count++] =  crc_tx & 0xFF;
   modbus_transmitData(modbus_tx_buff, modbus_tx_count);
}

static void modbus_transmitData(uint8_t * pData, uint8_t length)
{
   MODBUS_TX_ENABLE
   for(uint8_t i = 0; i < length; i++)
   {
      fputc(pData[i], MODBUS_PORT);
   }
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

static void modbus_clearRxBuff(void)
{
   memset(modbus_rx_buff, 0x00, MODBUS_MAX_RX);
   modbus_rx_count = 0;
}
#endif /* __LIB_MODBUS_C__ */

