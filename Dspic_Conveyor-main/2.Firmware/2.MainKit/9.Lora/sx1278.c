#ifndef _SX1278_C_
#define _SX1278_C_

#include "sx1278.h"

#define SX1278_NSS LORA_CS

void write_spi_data (uint8_t data)
{
    output_low(SPI_SCK);
    for(uint8_t i = 0; i < 8; i++)
    {
        if(((data >> (7 - i)) & 0x01))
        {
            output_high(SPI_MOSI);
        }
        else
        {
            output_low(SPI_MOSI);
        }
        output_high(SPI_SCK);
        delay_us(10);
        output_low(SPI_SCK);
        delay_us(10);
    }
}
uint8_t read_spi_data (void)
{
    uint8_t spi_data = 0xef;
    output_low(SPI_MOSI);
    delay_us(100);
    for(uint8_t i = 0; i < 8; i++)
    {
        
        if(input_state(SPI_MISO))
        {
            spi_data = (spi_data <<1)|1;
        }
        else
        {
            spi_data = (spi_data <<1)|0;
        }
        output_high(SPI_SCK);
        delay_us(10);
        output_low(SPI_SCK);
        delay_us(10);
    }
    
   return (spi_data);
}

void SX1278_hw_DelayMs(uint32_t time)
{
   delay_ms(time);
}

int SX1278_hw_GetDIO0() {
 return input(LORA_DIO0);
}

void SX1278_hw_Reset()
{
   output_high(SX1278_NSS);
   output_low(LORA_RESET);
   SX1278_hw_DelayMs(100);
   
   output_high(LORA_RESET);
   SX1278_hw_DelayMs(100);
}

uint8_t SX1278_SPIRead(SX1278_t *module, uint8_t addr) {
   uint8_t tmp;
   output_low(SX1278_NSS);   delay_ms(1);
   write_spi_data(addr);
   tmp = read_spi_data();
   delay_ms(1); output_high(SX1278_NSS);   
   return tmp;
}

void SX1278_SPIWrite(SX1278_t *module, uint8_t addr, uint8_t cmd) {
   output_low(SX1278_NSS);   delay_ms(1);
   write_spi_data(addr | 0x80);
   write_spi_data(cmd);
   delay_ms(1); output_high(SX1278_NSS);   
}

void SX1278_SPIBurstRead(SX1278_t *module, uint8_t addr, uint8_t *rxBuf, uint8_t length) {
   uint8_t i;
   if (length <= 1) {
      return;
   } else {
      output_low(SX1278_NSS);   delay_ms(1);
      write_spi_data(addr);
      for (i = 0; i < length; i++) {
         *(rxBuf + i) = read_spi_data();
      }
      delay_ms(1); output_high(SX1278_NSS);   
   }
}

void SX1278_SPIBurstWrite(SX1278_t *module, uint8_t addr, uint8_t *txBuf, uint8_t length) {
   unsigned char i;
   if (length <= 1) {
      return;
   } else {
       output_low(SX1278_NSS);  delay_ms(1);
      write_spi_data(addr | 0x80);
      for (i = 0; i < length; i++) {
         write_spi_data( *(txBuf + i));
      }
     delay_us(10); output_high(SX1278_NSS);   
   }
}

void SX1278_sleep(SX1278_t *module) {
   SX1278_SPIWrite(module, LR_RegOpMode, 0x08);
   module->status = SX_SLEEP;
}

void SX1278_standby(SX1278_t *module) {
   SX1278_SPIWrite(module, LR_RegOpMode, 0x09);
   module->status = SX_STANDBY;
}

void SX1278_entryLoRa(SX1278_t *module) {
   SX1278_SPIWrite(module, LR_RegOpMode, 0x88);
}

void SX1278_clearLoRaIrq(SX1278_t *module) {
   SX1278_SPIWrite(module, LR_RegIrqFlags, 0xFF);
}

void SX1278_config(SX1278_t *module) {
   SX1278_hw_Reset();
   SX1278_sleep(module); //Change modem mode Must in Sleep mode
   SX1278_hw_DelayMs(15);
   SX1278_sleep(module); //Change modem mode Must in Sleep mode
   SX1278_hw_DelayMs(15);

   SX1278_entryLoRa(module);
   //SX1278_SPIWrite(module, 0x5904); //?? Change digital regulator form 1.6V to 1.47V: see errata note

   uint64_t freq = ((uint64_t) module->frequency << 19) / 32000000;
   uint8_t freq_reg[3];
   freq_reg[0] = (uint8_t) (freq >> 16);
   freq_reg[1] = (uint8_t) (freq >> 8);
   freq_reg[2] = (uint8_t) (freq >> 0);
   SX1278_SPIBurstWrite(module, LR_RegFrMsb, (uint8_t*) freq_reg, 3); //setting  frequency parameter

   SX1278_SPIWrite(module, LR_RegFrMsb, 0x6C);
   SX1278_SPIWrite(module, LR_RegFrMid, 0x80);
   SX1278_SPIWrite(module, LR_RegFrLsb, 0xFF);

   //setting base parameter
   SX1278_SPIWrite(module, LR_RegPaConfig, SX1278_Power[module->power]); //Setting output power parameter

   SX1278_SPIWrite(module, LR_RegOcp, 0x0B);         //RegOcp,Close Ocp
   SX1278_SPIWrite(module, LR_RegLna, 0x23);      //RegLNA,High & LNA Enable
   if (SX1278_SpreadFactor[module->LoRa_SF] == 6) {   //SFactor=6
      uint8_t tmp;
      SX1278_SPIWrite(module,
      LR_RegModemConfig1, ((SX1278_LoRaBandwidth[module->LoRa_BW] << 4) + (SX1278_CodingRate[module->LoRa_CR] << 1) + 0x01)); //Implicit Enable CRC Enable(0x02) & Error Coding rate 4/5(0x01), 4/6(0x02), 4/7(0x03), 4/8(0x04)

      SX1278_SPIWrite(module, LR_RegModemConfig2, ((SX1278_SpreadFactor[module->LoRa_SF] << 4) + (SX1278_CRC_Sum[module->LoRa_CRC_sum] << 2) + 0x03));

      tmp = SX1278_SPIRead(module, 0x31);
      tmp &= 0xF8;
      tmp |= 0x05;
      SX1278_SPIWrite(module, 0x31, tmp);
      SX1278_SPIWrite(module, 0x37, 0x0C);
   } else {
      SX1278_SPIWrite(module, LR_RegModemConfig1, ((SX1278_LoRaBandwidth[module->LoRa_BW] << 4) + (SX1278_CodingRate[module->LoRa_CR] << 1) + 0x00)); //Explicit Enable CRC Enable(0x02) & Error Coding rate 4/5(0x01), 4/6(0x02), 4/7(0x03), 4/8(0x04)

      SX1278_SPIWrite(module, LR_RegModemConfig2, ((SX1278_SpreadFactor[module->LoRa_SF] << 4) + (SX1278_CRC_Sum[module->LoRa_CRC_sum] << 2) + 0x00)); //SFactor &  LNA gain set by the internal AGC loop
   }

   SX1278_SPIWrite(module, LR_RegModemConfig3, 0x0C);//0x04);
   SX1278_SPIWrite(module, LR_RegSymbTimeoutLsb, 0xFF);//0x08); //RegSymbTimeoutLsb Timeout = 0x3FF(Max)
   SX1278_SPIWrite(module, LR_RegPreambleMsb, 0x00); //RegPreambleMsb
   SX1278_SPIWrite(module, LR_RegPreambleLsb, 8); //RegPreambleLsb 8+4=12byte Preamble
   SX1278_SPIWrite(module, REG_LR_DIOMAPPING2, 0x00); //RegDioMapping2 DIO5=00, DIO4=01
   module->readBytes = 0;
   SX1278_standby(module); //Entry standby mode
}

int SX1278_LoRaEntryRx(SX1278_t *module, uint8_t length) {
   SX1278_standby(module);
   SX1278_SPIWrite(module, LR_RegFifoAddrPtr, 0);
   SX1278_SPIWrite(module, LR_RegFifoRxBaseAddr, 0);
   SX1278_SPIWrite(module, LR_RegSymbTimeoutLsb, 0);
   
   SX1278_SPIWrite(module, LR_RegIrqFlagsMask, 0x3F);
   SX1278_SPIWrite(module, REG_LR_DIOMAPPING1, 0x00);
   SX1278_SPIWrite(module, LR_RegOpMode, 0x8d);
}

void SX1287_GetRxPacket(SX1278_t *module)
{
   uint8_t tmp;
   uint8_t nByte = 0;
   tmp = SX1278_SPIRead(module, LR_RegIrqFlags);
   if(((tmp & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0))
   {
      nByte = SX1278_SPIRead(module, LR_RegRxNbBytes);
      
      SX1278_SPIBurstRead(module, 0x00, module->rxBuffer, nByte);
   }
   SX1278_clearLoRaIrq(module);
}

int SX1278_LoRaTxPacket(SX1278_t *module, uint8_t *txBuffer, uint8_t length,
      uint32_t timeout) {
   SX1278_SPIWrite(module, LR_RegPayloadLength, length);
   SX1278_SPIWrite(module, LR_RegFifoTxBaseAddr, 0);
   SX1278_SPIWrite(module, LR_RegFifoAddrPtr, 0);
   
   SX1278_standby(module);
   
   SX1278_SPIBurstWrite(module, 0x00, txBuffer, length);
   SX1278_SPIWrite(module, LR_RegIrqFlagsMask, 0xF7);
   SX1278_SPIWrite(module, REG_LR_DIOMAPPING1, 0x40);
   
   SX1278_SPIWrite(module, LR_RegOpMode, 0x8b);
   
   SX1278_SPIRead(module, LR_RegIrqFlags);
   
   while (1) {
      if (SX1278_hw_GetDIO0()) { //if(Get_NIRQ()) //Packet send over
         SX1278_SPIRead(module, LR_RegIrqFlags);
         SX1278_clearLoRaIrq(module); //Clear irq
         SX1278_standby(module); //Entry Standby mode
         return 1;
      }

      if (--timeout == 0) {
         SX1278_hw_Reset();
         SX1278_config(module);
         return 0;
      }
      SX1278_hw_DelayMs(1);
   }
}

void SX1278_init(SX1278_t *module, uint64_t frequency, uint8_t power,
      uint8_t LoRa_SF, uint8_t LoRa_BW, uint8_t LoRa_CR,
      uint8_t LoRa_CRC_sum, uint8_t packetLength) {
   
   module->frequency = frequency;
   module->power = power;
   module->LoRa_SF = LoRa_SF;
   module->LoRa_BW = LoRa_BW;
   module->LoRa_CR = LoRa_CR;
   module->LoRa_CRC_sum = LoRa_CRC_sum;
   module->packetLength = packetLength;
   SX1278_config(module);
}

uint8_t SX1278_RSSI_LoRa(SX1278_t *module) {
   uint32_t temp = 10;
   temp = SX1278_SPIRead(module, LR_RegRssiValue); //Read RegRssiValue, Rssi value
   temp = temp + 127 - 137; //127:Max RSSI, 137:RSSI offset
   return (uint8_t) temp;
}

uint8_t SX1278_RSSI(SX1278_t *module) {
   uint8_t temp = 0xff;
   temp = SX1278_SPIRead(module, RegRssiValue);
   temp = 127 - (temp >> 1);   //127:Max RSSI
   return temp;
}

#endif /* _SX1278_C_ */







