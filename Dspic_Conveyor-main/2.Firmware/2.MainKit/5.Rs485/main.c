#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 

#define MAX_SIZE_DATA_RX   32
#define MAX_SIZE_DATA_TX   32

uint8_t rs485_rx_buff[MAX_SIZE_DATA_RX];
uint8_t rs485_tx_buff[MAX_SIZE_DATA_TX];

uint8_t rs485_rx_count = 0;
uint8_t rs485_tx_count = 0;

volatile uint8_t systick = 0;
volatile uint8_t tick_rx_rs485 = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
}

#INT_RDA
void  rda_isr(void) 
{
   rs485_rx_buff[rs485_rx_count] = fgetc(UART_RS485);
   rs485_rx_count++;
   if(rs485_rx_count >= MAX_SIZE_DATA_RX) rs485_rx_count = MAX_SIZE_DATA_RX - 1;
   tick_rx_rs485 = 5;
}



void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA);
   enable_interrupts(INTR_GLOBAL);

   delay_ms(1000);
   
   output_high(DTE);
   delay_ms(5);
   fputs("Demo rs485 communication ", UART_RS485);
   delay_ms(5);
   output_low(DTE);
   
   while(TRUE)
   {
      //TODO: User Code
      if(systick >= 5)
      {
         systick = 0;
         
         if(tick_rx_rs485)
         {
            tick_rx_rs485--;
            if(!tick_rx_rs485)
            {
               memset(rs485_tx_buff, 0x00, MAX_SIZE_DATA_RX);
               memcpy(rs485_tx_buff, rs485_rx_buff, rs485_rx_count);
               memset(rs485_rx_buff, 0x00, MAX_SIZE_DATA_RX);
               rs485_rx_count = 0;
               
               output_high(DTE);
               delay_ms(5);
               fputs(rs485_tx_buff, UART_RS485);
               delay_ms(5);
               output_low(DTE);
            }
         }
      }
   }

}
