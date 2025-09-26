#include "hc05.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define MAX_BUFFER_RX    64
#define MAX_ADDR_BL      32
#define MAX_SIZE_COMMAND 32

uint8_t hc_addr[MAX_ADDR_BL];
uint8_t hc_rx_data[MAX_BUFFER_RX];
uint8_t hc_rx_count;
uint8_t hc_command[MAX_SIZE_COMMAND];
uint8_t hc_command_length = 0;

char Res_OK[] = "OK";

void HC05_SendCommand(char * pData, uint16_t length)
{
   for (int i = 0; i < length; ++i)
   {
      fputc(pData[i], BT_SERIAL);
   }
}

void HC05_GetChar(uint8_t data)
{
   hc_rx_data[hc_rx_count++] = data;
   if(hc_rx_count >= MAX_BUFFER_RX) hc_rx_count = 0;
}

void HC05_ClearRxBuffer(void)
{
   hc_rx_count = 0;
   memset(hc_rx_data, 0x00, MAX_BUFFER_RX);
}

bool HC05_CheckResponeOK(void)
{
   if (strstr(hc_rx_data, Res_OK) != NULL)
   {
      return true;
   }
   return false;
}

void HC05_Init(void)
{
   // Enter At Mode
   output_low(BLUE_RESET);

   output_high(BLUE_KEY);

   output_high(BLUE_RESET);

#ifdef HC05_MODE_MASTER
   HC05_ClearRxBuffer();
   hc_command_length = sprintf(hc_command, "AT+RMAAD\r\n"); 
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+PSWD=1234\r\n"); 
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+ROLE=1\r\n"); 
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+INIT\r\n"); 
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+LINK=\r\n"); 
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   HC05_ClearRxBuffer();
#endif 

#ifdef HC05_MODE_SLAVE
   HC05_ClearRxBuffer();
   
   hc_command_length = sprintf(hc_command, "AT+UART=9600,0,0\r\n");
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+RMAAD\r\n");
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+PSWD=1234\r\n");
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);
   
   hc_command_length = sprintf(hc_command, "AT+ROLE=0\r\n");
   HC05_SendCommand(hc_command, hc_command_length);
   delay_ms(1000);

   HC05_ClearRxBuffer();
#endif

   // Enter At Mode
   output_low(BLUE_RESET);

   output_low(BLUE_KEY);

   output_high(BLUE_RESET);
}

void HC05_SendData(char* pData, uint16_t length)
{
   for (int i = 0; i < length; ++i)
   {
      putchar(pData[i]);
   }
}

void HC05_GetData(char* pData, uint16_t length)
{
   for (int i = 0; i < length; ++i)
   {
      *pData[i] = hc_rx_data[i];
   }
}
