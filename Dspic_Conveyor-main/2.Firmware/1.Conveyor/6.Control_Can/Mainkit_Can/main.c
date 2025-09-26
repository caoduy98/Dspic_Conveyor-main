#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 
#include <keyboard.c>
#include <display.c>

#define CAN_USE_EXTENDED_ID   TRUE

#include <can-PIC24.c>

#define ID_CONTROL 0x202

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
   systick10ms++;
   systick200ms++;
   systick;
}

uint8_t data_transmit[8] = {0};

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);
   
   can_init();
   can_enable_b_transfer(TRB0);
   can_enable_b_transfer(TRB1);
   can_enable_b_transfer(TRB2);
   can_enable_b_transfer(TRB3);
   
   delay_ms(1000);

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
            data_transmit[0] = 'S';
            data_transmit[1] = speed_control / 256;
            data_transmit[2] = speed_control % 256;
            can_putd(ID_CONTROL, data_transmit, 3,1,1,0);
         }
      }
   }

}
