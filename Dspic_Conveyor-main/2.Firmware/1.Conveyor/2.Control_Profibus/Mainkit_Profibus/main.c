#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 
#include <keyboard.c>
#include <display.c>
#include <profibus_master.c>

volatile uint32_t systick10ms = 0;
volatile uint32_t systick200ms = 0;
volatile uint32_t systick = 0;

volatile uint32_t speed_control = 200;
volatile uint32_t speed_setup = 100;
volatile uint8_t state_display = 0;
volatile uint8_t send_mess = 0;

#INT_TIMER3
void  timer3_isr(void) 
{
   PROFIBUS_TickHandler();
   systick10ms++;
   systick200ms++;
   systick;
}

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   
   delay_ms(1000);
   PROFIBUS_Init();
   PROFIBUS_SetNumberInput(6, 4, 4);
   
   while(TRUE)
   {
      if(systick10ms >= 10)
      {
         systick10ms = 0;
         Display_Process();
      }
      
      if(systick200ms >= 200)
      {
         systick200ms = 0;
         KeyPad_Process();
         
         if(send_mess)
         {
            send_mess = 0;
            pfbus_write_register[0] = speed_control / 256;
            pfbus_write_register[1] = speed_control % 256;
            PROFIBUS_CyclicData(6, pfbus_read_register, pfbus_write_register);
         }
      }
   }

}
