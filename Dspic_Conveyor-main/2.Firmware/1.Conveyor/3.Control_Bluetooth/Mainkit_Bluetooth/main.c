#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 
#include <keyboard.c>
#include <display.c>
#include <hc05.c>

volatile uint32_t systick10ms = 0;
volatile uint32_t systick200ms = 0;
volatile uint32_t systick = 0;

volatile uint32_t speed_control = 200;
volatile uint32_t speed_setup = 100;
volatile uint8_t state_display = 0;
volatile uint8_t send_mess = 0;
uint8_t buf_tx[8] = {0};

#INT_TIMER3
void  timer3_isr(void) 
{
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
   HC05_Init();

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
            buf_tx[0] = 'S';
            buf_tx[1] = speed_control / 256;
            buf_tx[2] = speed_control % 256;
            HC05_SendData(buf_tx, 3);
         }
      }
   }

}
