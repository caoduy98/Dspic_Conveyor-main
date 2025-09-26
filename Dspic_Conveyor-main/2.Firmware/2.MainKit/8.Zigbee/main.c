#include <main.h>
#include <stdint.h>
#include "mrf24j40.c"

volatile uint16_t systick_1000;
uint16_t val_send = 0;
#INT_TIMER3
void  timer3_isr(void) 
{
   systick_1000++;
}


void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   MRF24J40ME_Init();
   
   delay_ms(1000);
   while(TRUE)
   {
      if(systick_1000 >= 1000)
      {
         systick_1000 = 0;
         val_send++;
         output_toggle(LED_1);
         
         MRF24J40ME_SendData(val_send);
      }
   }

}
