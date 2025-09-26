#include <main.h>
#include <system.c>

#define CAN_USE_EXTENDED_ID   TRUE

#include <can-PIC24.c>

#define ID_CONTROL    0x202

uint16_t speed_conveyor = 0;
uint16_t all_object = 0;
uint16_t magnetic_object = 0;
bool run_state = false;
bool set_speed = false;

volatile uint16_t tick10ms = 0;
volatile uint16_t tick100ms = 0;
volatile uint16_t tick500ms = 0;
volatile uint16_t tick1000ms = 0;
volatile uint32_t systick = 0;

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


#INT_RDA2
void  rda2_isr(void) 
{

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

   enable_interrupts(INT_TIMER3); // ngat system tick
   enable_interrupts(INT_RDA);   // ngat nhan uart hardware 1
   enable_interrupts(INT_IC7);   // ngat nhan input compare 1
   enable_interrupts(INT_IC8);   // ngat nhan input compare 2
   enable_interrupts(INT_RDA2);  // ngat nhan uart hardware 2
   enable_interrupts(INTR_GLOBAL);  // interrupt global
   
   SYSTEM_Init();
   
   can_init();
   can_enable_b_transfer(TRB0);
   can_enable_b_transfer(TRB1);
   can_enable_b_transfer(TRB2);
   can_enable_b_transfer(TRB3);
   
   struct rx_stat rxstat;
   unsigned int32 rx_id;
   unsigned int8 buffer[8];
   unsigned int8 rx_len;
   
   /* buffer for speed over can */
   uint16_t tmp_speed = 0;
   
   while(TRUE)
   {
      if ( can_kbhit() )   //if data is waiting in buffer...
      {
         if(can_getd(rx_id, buffer, rx_len, rxstat)) { //...then get data from buffer
            if (rx_id == ID_CONTROL) {
               if((buffer[0] == 'S') && run_state )
               {
                  tmp_speed = buffer[1] * 256 + buffer[2];
                  if(tmp_speed >= 1000) tmp_speed = 1000; // check limit
                  speed_conveyor = tmp_speed; // converter to adc output
                  set_speed = TRUE;
               }
            }
         }
      }
      
      if(tick10ms >= 10)
      {
         tick10ms = 0;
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
