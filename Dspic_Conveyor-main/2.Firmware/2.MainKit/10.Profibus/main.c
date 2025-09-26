#include <main.h>
#include <stdint.h>
#include <profibus_master.c>

volatile uint16_t systick_500ms = 0;
volatile uint16_t systick_1000ms = 0;
volatile uint8_t rx_char = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick_500ms++;
   systick_1000ms++;
   PROFIBUS_TickHandler();
}

#INT_RDA
void  rda_isr(void) 
{
  rx_char = fgetc(UART_FROFIBUS);
  PROFIBUS_GetRxData(rx_char);
}

void main()
{

   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INT_RDA);
   enable_interrupts(INTR_GLOBAL);
   
   PROFIBUS_Init();
   PROFIBUS_SetNumberInput(6, 4, 4);
   
   while(TRUE)
   {
      //TODO: User Code
      if(systick_500ms >= 5)
      {
         output_toggle(D11);
         systick_500ms = 0;
      }
      
      if(systick_1000ms >= 1000)
      {
         systick_1000ms = 0;
         if(pfbus_write_register[0]++ >= 200)
         {
            pfbus_write_register[0] = 0;
         }
         PROFIBUS_CyclicData(6, pfbus_read_register, pfbus_write_register);
         
      }
   }

}
