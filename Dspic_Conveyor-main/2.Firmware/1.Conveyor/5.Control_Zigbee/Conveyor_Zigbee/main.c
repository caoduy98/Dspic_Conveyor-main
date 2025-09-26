#include <main.h>
#include <system.c>
#include <mrf24j40.c>

volatile uint16_t tick10ms = 0;
volatile uint16_t tick100ms = 0;
volatile uint16_t tick500ms = 0;
volatile uint16_t tick1000ms = 0;
volatile uint32_t systick = 0;

uint16_t speed_conveyor = 0;
uint16_t all_object = 0;
uint16_t magnetic_object = 0;
bool run_state =  false;
bool set_speed = false;

#INT_TIMER2
void  timer2_isr(void) 
{

}

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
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

#INT_EXT2
void  ext2_isr(void) 
{
      MRF24J40ME_InterruptHandle();
      disable_interrupts(INT_EXT2);
      enable_interrupts(INT_EXT2);
}

void main()
{

   setup_timer2(TMR_INTERNAL | TMR_DIV_BY_8, 1000);   // timer tick
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);   // system tick

   setup_adc_ports(sAN8 | sAN9 | sAN10 | sAN11, VSS_VDD);   // analog
   setup_adc(ADC_CLOCK_INTERNAL | ADC_TAD_MUL_4);           // clock analog

   setup_motor_pwm(1, MPWM_FREE_RUN, 1, 0, 500); // PWM mode 1, free run mode, prescalar of 1, dat truoc bang 1, dem 500 tuong duong 50%
   set_motor_unit(1, 1,MPWM_ENABLE_L | MPWM_FAULT_NO_CHANGE, 5, 5);
   set_motor_pwm_duty(1, 1, 0);
   
   ext_int_edge( 2, H_TO_L);
   enable_interrupts(INT_EXT2);
   
   enable_interrupts(INT_TIMER2);   // ngat timer tick
   enable_interrupts(INT_TIMER3); // ngat system tick
/*   enable_interrupts(INT_RDA);   // ngat nhan uart hardware 1
   enable_interrupts(INT_IC7);   // ngat nhan input compare 1
   enable_interrupts(INT_IC8);   // ngat nhan input compare 2
   enable_interrupts(INT_RDA2);  // ngat nhan uart hardware 2*/
   enable_interrupts(INTR_GLOBAL);  // interrupt global
   
   output_high(LORA_CS);
   SYSTEM_Init();
   
   delay_ms(1000);
   MRF24J40ME_Init();

   while(TRUE)
   {
      if(tick10ms >= 10)
      {
         tick10ms = 0;
         MRF24J40ME_Process();
         SYSTEM_Process10ms();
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
