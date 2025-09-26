#ifndef __LCD_4BIT_C__
#define __LCD_4BIT_C__

#include "lcd_4bit.h"

static void lcd_enable(void);                                // Ham chot
static void lcd_send_4bit_data ( unsigned char cX );         // Ham Gui 4 Bit Du Lieu Ra LCD
static void lcd_send_command (unsigned char cX );            // Ham Gui 1 Lenh Cho LCD
static void lcd_putchar(uint8_t cX);                        // Ham Gui 1 Ky Tu Len LCD
static void lcd_puts (char *s);                              // Ham Gui 1 Chuoi Ky Tu Len LCD
static void lcd_putcharInt(uint16_t val);              // Ham hien thi chu so len LCD


// --------------------------------------------------

void LCD_Init ( void )
{
   //lcd_send_4bit_data ( 0x00 );
   //delay_ms(200);

   output_low(LCD_RS);
   output_low(LCD_RW);
   output_low(LCD_EN);                                                   // che do gui lenh

   lcd_send_4bit_data ( 0x03 );          // ket noi 8 bit
   lcd_enable() ;
   lcd_enable () ;
   lcd_enable () ;
   lcd_send_4bit_data ( 0x02 );               // ket noi 4 bit
   lcd_enable() ;

   lcd_send_command( 0x28 );
   lcd_send_command( 0x06 );
   lcd_send_command( 0x0c );
   lcd_send_command( 0x01 );
   lcd_send_command( 0x08 );
   
   memset(lcd_line1, ' ', MAX_SIZE_LINE);
   memset(lcd_line2, ' ', MAX_SIZE_LINE);
}

// --------------------------------------------------

void LCD_Gotoxy(unsigned char x, unsigned char y)
{
  unsigned char address;
  if(y == 0)address = (0x80+x);
  if(y == 1)address = (0xc0+x);
  if(y == 2)address = (0x90+x);
  if(y == 3)address = (0xd0+x);
  delay_ms(3);
  lcd_send_command(address);
  delay_ms(1);
}
// --------------------------------------------------

void LCD_Clear(void)
{
   lcd_send_command(0x01);
   delay_us(300);
}

void LCD_Process(void)
{
   // Display line 1
   uint8_t i = 0;
   LCD_Gotoxy(0, 0);
   for (i = 0; i < 16; i++)
   {
      lcd_putchar(lcd_line1[i]);
   }

   // Display line 2
   LCD_Gotoxy(0, 1);
   for (i = 0; i < 16; i++)
   {
      lcd_putchar(lcd_line2[i]);
   }
}

// --------------------------------------------------

static void lcd_putchar(uint8_t cX)
{
     output_high(LCD_RS);
     lcd_send_command( cX );
     output_low(LCD_RS);
}

// --------------------------------------------------
static void lcd_putcharInt(uint16_t val)
{
   unsigned char i, j, num[5];
   i = 0;
   while(val > 9)
   {
      num[i] = val%10 + 0x30;
      val = val/10;
      i++;
   }
   num[i] = val + 0x30;
   for(j = 0; j <= i; j++)
   {

      lcd_putchar(num[i - j]);
   }
}

void lcd_puts(char *s)
{
   while (*s)
   {
      lcd_putchar(*s);
      s++;
   }
}

static void lcd_enable(void)
{
   output_high(LCD_EN);
   delay_us(20);
   output_low(LCD_EN);
   delay_us(20);
}
// --------------------------------------------------

static void lcd_send_4bit_data ( unsigned char cX )
{
   output_bit(LCD_D4, (cX & 0x01));
   output_bit(LCD_D5, (cX>>1)&1);
   output_bit(LCD_D6, (cX>>2)&1);
   output_bit(LCD_D7, (cX>>3)&1);
}

// --------------------------------------------------

static void lcd_send_command (unsigned char cX )
{
   lcd_send_4bit_data ( cX >>4 );       // send 4 bit high
   lcd_enable() ;
   lcd_send_4bit_data ( cX  );                // send 4 bit low
   lcd_enable() ;
}

#endif /* __LCD_4BIT_C__ */

