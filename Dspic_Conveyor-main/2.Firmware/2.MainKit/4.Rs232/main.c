#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 

#define MAX_SIZE_DATA_RX   32
#define MAX_SIZE_DATA_TX   32

uint8_t rs232_rx_buff[MAX_SIZE_DATA_RX];
uint8_t rs232_tx_buff[MAX_SIZE_DATA_TX];

uint8_t rs232_rx_count = 0;
uint8_t rs232_tx_count = 0;

volatile uint8_t systick = 0;
volatile uint8_t tick_rx_rs232 = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
}

#INT_RDA
void  rda_isr(void) 
{
   rs232_rx_buff[rs232_rx_count] = fgetc(UART_RS232);
   rs232_rx_count++;
   if(rs232_rx_count >= MAX_SIZE_DATA_RX) rs232_rx_count = MAX_SIZE_DATA_RX - 1;
   tick_rx_rs232 = 3;
}



void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   fputs("Demo rs232 communication ", UART_RS232);

   while(TRUE)
   {
      if(systick >= 5)
      {
         systick = 0;
         
         if(tick_rx_rs232)
         {
            tick_rx_rs232--;
            if(!tick_rx_rs232)
            {
               memset(rs232_tx_buff, 0x00, MAX_SIZE_DATA_RX);
               memcpy(rs232_tx_buff, rs232_rx_buff, rs232_rx_count);
               memset(rs232_rx_buff, 0x00, MAX_SIZE_DATA_RX);
               rs232_rx_count = 0;
               fputs(rs232_tx_buff, UART_RS232);
            }
         }
      }
   }
}
