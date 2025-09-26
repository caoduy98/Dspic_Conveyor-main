#include <main.h>
#include <system.c>

volatile uint16_t tick10ms = 0;
volatile uint16_t tick100ms = 0;
volatile uint16_t tick500ms = 0;
volatile uint16_t tick1000ms = 0;

uint16_t speed_conveyor;
uint16_t all_object;
uint16_t magnetic_object;
bool run_state;
#INT_TIMER2
void  timer2_isr(void) 
{

}

#INT_TIMER3
void  timer3_isr(void) 
{
   tick10ms++;
   tick100ms++;
   tick500ms++;
   tick1000ms++;
}

#INT_RDA
void  rda_isr(void) 
{

}

#INT_IC7
void  ic7_isr(void) 
{

}

#INT_IC8
void  ic8_isr(void) 
{

}

#INT_RDA2
void  rda2_isr(void) 
{

}



void main()
{

   //setup_timer2(TMR_INTERNAL | TMR_DIV_BY_8, 1000);   // timer tick
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);   // system tick
/*
   setup_adc_ports(sAN8 | sAN9 | sAN10 | sAN11, VSS_VDD);   // analog
   setup_adc(ADC_CLOCK_INTERNAL | ADC_TAD_MUL_4);           // clock analog

   setup_capture(7, CAPTURE_FE | INTERRUPT_EVERY_CAPTURE | CAPTURE_TIMER2);   // input compare
   setup_capture(8, CAPTURE_FE | INTERRUPT_EVERY_CAPTURE | CAPTURE_TIMER2);   // input compare
*/
  /* setup_compare(5, COMPARE_PWM | COMPARE_TIMER2);
   set_pwm_duty(5, 500);*/

   //enable_interrupts(INT_TIMER2);   // ngat timer tick
   enable_interrupts(INT_TIMER3); // ngat system tick
   //enable_interrupts(INT_RDA);   // ngat nhan uart hardware 1
   //enable_interrupts(INT_IC7);   // ngat nhan input compare 1
   //enable_interrupts(INT_IC8);   // ngat nhan input compare 2
   //enable_interrupts(INT_RDA2);  // ngat nhan uart hardware 2
   enable_interrupts(INTR_GLOBAL);  // interrupt global
   
   delay_ms(1000);
   SYSTEM_Init();
   
   while(TRUE)
   {
      
      if(tick10ms >= 10)
      {
         tick10ms = 0;
         //SYSTEM_Process10ms();
      }
      
      if(tick100ms >= 100)
      {
         tick100ms = 0;
         SYSTEM_Process100ms();
      }
      
      if(tick500ms >= 500)
      {
         tick500ms = 0;
        SYSTEM_Process500ms();
      }
      
      if(tick1000ms >= 1000)
      {
         tick1000ms = 0;
         SYSTEM_Process1000ms();
      }
   }

}
