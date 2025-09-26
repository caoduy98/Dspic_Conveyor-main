#include <main.h>
#include <stdint.h>
#include "sx1278.c"

volatile uint16_t systick = 0;
volatile uint16_t systick1000 = 0;
uint8_t value_send = 0;
uint8_t lora_tx_data[32] = {0};
SX1278_t SX1278;

#INT_TIMER3
void  timer3_isr(void) 
{
   systick++;
   systick1000++;
}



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
      if(systick >= 10)
      {
         systick = 0;
         
      }
      
      if(systick1000 >= 1000)
      {
         systick1000 = 0;
         
         value_send++;
         if(value_send >= 100) value_send = 0;
         lora_tx_data[0] = value_send;
         
         if(SX1278_LoRaTxPacket(&SX1278, (uint8_t*) lora_tx_data, 4, 2000))
         {
            delay_ms(200);
            SX1278_clearLoRaIrq(&SX1278);
         }
         else
         {
            output_toggle(D14);
         }
         
         output_toggle(D15);
      }
   }

}
