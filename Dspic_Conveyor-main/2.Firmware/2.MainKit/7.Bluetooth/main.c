#include <main.h>
#include <stdint.h>
#include "hc05.c"

volatile uint16_t systick_10ms = 0;
volatile uint16_t systick_1000ms = 0;
volatile uint16_t tick_rx = 0;

uint8_t char_rx = 0;
uint8_t bl_transmit_data;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick_10ms++;
   systick_1000ms++;
}

#INT_RDA2
void  rda2_isr(void) 
{
/*   char_rx = fgetc(BT_SERIAL);
   HC05_GetChar(char_rx);
   tick_rx = 5;*/
}


void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA2);
   enable_interrupts(INTR_GLOBAL);
   
   HC05_Init();
   delay_ms(1000);
   
   while(TRUE)
   {
      if(systick_10ms >= 10)
      {
         systick_10ms = 0;
      }
      
      if(systick_1000ms >= 1000)
      {
         systick_1000ms = 0;
         bl_transmit_data++;
         putchar(bl_transmit_data);
         //HC05_SendData(bl_transmit_data, 1);
      }
   }

}
