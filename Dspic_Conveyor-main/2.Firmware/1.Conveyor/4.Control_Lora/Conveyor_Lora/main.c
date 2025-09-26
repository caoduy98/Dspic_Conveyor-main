#include <main.h>
#include <system.c>
#include <sx1278.c>



volatile uint16_t tick10ms = 0;
volatile uint16_t tick100ms = 0;
volatile uint16_t tick500ms = 0;
volatile uint16_t tick1000ms = 0;
volatile uint32_t systick = 0;

uint16_t speed_conveyor = 0;
uint16_t all_object = 0;
uint16_t magnetic_object = 0;
bool run_state = false;
bool set_speed = false;
SX1278_t SX1278;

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

volatile bool flag_lora_hand = false;
#INT_EXT1
void  ext1_isr(void) 
{
      disable_interrupts(INT_EXT1);
      SX1287_GetRxPacket(&SX1278);
      SX1278_LoRaEntryRx(&SX1278, 4);
      flag_lora_hand = true;
      enable_interrupts(INT_EXT1);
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
   
   enable_interrupts(INT_TIMER2);   // ngat timer tick*/
   enable_interrupts(INT_TIMER3); // ngat system tick
   //enable_interrupts(INT_RDA);   // ngat nhan uart hardware 1
   //enable_interrupts(INT_IC7);   // ngat nhan input compare 1
   //enable_interrupts(INT_IC8);   // ngat nhan input compare 2
   //enable_interrupts(INT_RDA2);  // ngat nhan uart hardware 2
   ext_int_edge( 1, L_TO_H);       // ngat ngoai 1
   enable_interrupts(INT_EXT1);
   enable_interrupts(INTR_GLOBAL);  // interrupt global
   
   delay_ms(1000);
   output_high(ZIGBEE_CS);
   SYSTEM_Init();

   SX1278_init(&SX1278, 434020000, SX1278_POWER_17DBM, SX1278_LORA_SF_7,
   SX1278_LORA_BW_125KHZ, SX1278_LORA_CR_4_5, SX1278_LORA_CRC_EN, 10);
   
   SX1278_LoRaEntryRx(&SX1278, 4);
   
   while(TRUE)
   {
      if(tick10ms >= 10)
      {
         tick10ms = 0;
         if(flag_lora_hand)
         {
            flag_lora_hand = false;
            if(SX1278.rxBuffer[0] == 'S' && run_state)
            {
               speed_conveyor = SX1278.rxBuffer[1] * 256 + SX1278.rxBuffer[2];
               set_speed = true;
            }
         }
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
         SYSTEM_Process1000ms();
      }
   }

}
