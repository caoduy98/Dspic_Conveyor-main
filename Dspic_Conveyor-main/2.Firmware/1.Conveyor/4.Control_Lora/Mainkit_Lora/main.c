#include <main.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h> 
#include <keyboard.c>
#include <display.c>
#include <sx1278.c>

volatile uint32_t systick10ms = 0;
volatile uint32_t systick200ms = 0;
volatile uint32_t systick = 0;

volatile uint32_t speed_control = 200;
volatile uint32_t speed_setup = 100;
volatile uint8_t state_display = 0;
volatile uint8_t send_mess = 0;

SX1278_t SX1278;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick10ms++;
   systick200ms++;
   systick;
}

uint8_t lora_tx_data[4] = {0};

void main()
{
   setup_timer3(TMR_INTERNAL | TMR_DIV_BY_1, 3688);

   enable_interrupts(INT_TIMER3);
   enable_interrupts(INTR_GLOBAL);

   delay_ms(1000);
   SX1278_init(&SX1278, 434000000, SX1278_POWER_17DBM, SX1278_LORA_SF_7,
   SX1278_LORA_BW_125KHZ, SX1278_LORA_CR_4_5, SX1278_LORA_CRC_EN, 10);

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
            lora_tx_data[0] = 'S';
            lora_tx_data[1] = speed_control / 256;
            lora_tx_data[2] = speed_control % 256;
            lora_tx_data[3] = 0x00;
            if(SX1278_LoRaTxPacket(&SX1278, (uint8_t*) lora_tx_data, 4, 2000))
            {
               delay_ms(100);
               SX1278_clearLoRaIrq(&SX1278);
            }
         }
      }
   }

}
