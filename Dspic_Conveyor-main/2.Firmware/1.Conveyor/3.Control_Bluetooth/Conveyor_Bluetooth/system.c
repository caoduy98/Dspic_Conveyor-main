#ifndef __SYSTEM_C__
#define __SYSTEM_C__

#include <string.h>

#include "system.h"

#include "analog.c"
#include "digital.c"
#include "lcd_4bit.c"

#define INPUT_AUTO              DI00
#define INPUT_MAIN              DI01

#define BTN_START               DI02
#define BTN_STOP                DI03
#define BTN_RESET               DI04

#define BTN_CTR_CYCL_1          DI05
#define BTN_CTR_CYCL_2          DI06

#define SS_FIRST_CONVEYOR       DI07
#define SS_MAGNETIC             DI10
#define SS_TRAY                 DI11
#define SS_CYLINDER_MAGNETIC    DI12
#define SS_CYLINDER_NORMAL      DI13
#define SS_MOTOR_CC             DI14
#define SS_MOTOR_CW             DI15

#define OUTPUT_CTR_CYLINDER_MAGNETIC    DO03
#define OUTPUT_CTR_CYLINDER_NORMAL      DO04
#define OUTPUT_CTR_LAMP_START           DO05
#define OUTPUT_CTR_LAMP_STOP            DO06
#define OUTPUT_CTR_LAMP_RESET           DO07

#define OUTPUT_CTR_MOTOR_CW             DO02

#define OUTPUT_CTR_MOTOR_CC             PIN_E1

#define ANALOG_CHANNEL_CTR_MOTOR        0x00

extern uint16_t speed_conveyor;
uint16_t distance = 0;
extern uint16_t all_object;
extern uint16_t magnetic_object;

static uint16_t vtarget_magnetic[MAX_SIZE_TARGET] = {0};
static uint16_t vtarget_tray_normal[MAX_SIZE_TARGET] = {0};
static uint16_t vtarget_tray_magnetic[MAX_SIZE_TARGET] = {0};

static target_run_t target_magnetic;
static target_run_t target_tray_normal;
static target_run_t target_tray_magnetic;

uint8_t last_state_ss_first = 0;
uint8_t last_state_ss_magnetic = 0;
uint8_t count_full_tray = 0;
bool is_full_tray = false;

void SYSTEM_Init(void)
{
    ANALOG_Init();
    DIGITAL_Init();

    target_init(&target_magnetic, vtarget_magnetic, MAX_SIZE_TARGET);
    target_init(&target_tray_normal, vtarget_tray_normal, MAX_SIZE_TARGET);
    target_init(&target_tray_magnetic, vtarget_tray_magnetic, MAX_SIZE_TARGET);

    LCD_Init();
    LCD_Clear();


    // intro
    strcpy(lcd_line1, "MO HINH BANG TAI");
    strcpy(lcd_line2, "       DEMO     ");
    LCD_Process();
    delay_ms(1000);

    strcpy(lcd_line1, "STA:STO  SP:0000");
    strcpy(lcd_line2, "All:000  MAG:000");
    LCD_Process();
    delay_ms(1000);

    // dieu khien sang den RUN
    DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_START, 0);
    DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_STOP, 1);
    DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_RESET, 0);
    DIGITAL_SetOutputState(OUTPUT_CTR_MOTOR_CW, 0);
    output_high(PIN_E1);
    DIGITAL_UpdateOutputState();
    
    last_state_ss_first = DIGITAL_GetInputState(SS_FIRST_CONVEYOR);
    last_state_ss_magnetic = DIGITAL_GetInputState(SS_MAGNETIC);
    is_full_tray = false;
    count_full_tray = 0;
}

void SYSTEM_Process10ms(void)
{
    /*distance = qei_get_count();
    if(distance >= 30000)
    {
      distance = distance - 30000;
    }
    else if(distance <= 30000)
    {
      distance = 30000 - distance;
    }
    
    target_UpdateDistance(&target_magnetic ,distance);
    target_UpdateDistance(&target_tray_normal ,distance);
    target_UpdateDistance(&target_tray_magnetic ,distance);

    if (target_CheckGoal(&target_magnetic))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0);
        ANALOG_UpdateOutputValue();

        delay_ms(100);
        DIGITAL_UpdateInputState();

        if(DIGITAL_GetInputState(SS_MAGNETIC))
        {
            magnetic_object++;
            target_Add(&target_tray_magnetic, 1500);
        }
        else
        {
            target_Add(&target_tray_normal, 1500);
        }

        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_magnetic);
    }

    if (target_CheckGoal(&target_tray_magnetic))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0),
        ANALOG_UpdateOutputValue();

        // Thuc hien day cylin
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0x00);
        DIGITAL_UpdateOutputState();
        delay_ms(1000);
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0x01);
        DIGITAL_UpdateOutputState();

        // Thuc thien chay lai dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_tray_magnetic);
    }

    if (target_CheckGoal(&target_tray_normal))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0);
        ANALOG_UpdateOutputValue();

        // Thuc hien day cylin
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0x00);
        DIGITAL_UpdateOutputState();
        delay_ms(1000);
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0x01);
        DIGITAL_UpdateOutputState();

        // Thuc thien chay lai dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_tray_normal);
    }*/
    static uint8_t count = 0;
    if(count++ >= 4){
      count = 0;
      DIGITAL_UpdateInputState();
      ANALOG_UpdateInputValue();
    }
}

extern bool run_state;
extern volatile uint32_t systick;
extern bool set_speed;

uint8_t state_auto = 0;
bool auto_detect_item = false;
bool auto_detect_item_magnetic = false;
bool auto_detect_ss_tray = false;
uint32_t auto_last_time_detect_item = 0;
uint32_t auto_wait_tray_item = 0;
uint32_t time_wait = 0;

void system_control_auto(void)
{
   switch(state_auto)
   {
      /* Wait signal dectect item */
      case 0:
         if(auto_detect_item)
         {
            state_auto = 1;
            auto_last_time_detect_item = systick;
            auto_detect_item_magnetic = false;
            
            if(speed_conveyor <= 200)
            {
               time_wait = 3500;
            }
            else if(speed_conveyor <= 300)
            {
               time_wait = 2500;
            }
            else if(speed_conveyor <= 400)
            {
               time_wait = 1500;
            }
            else 
            {
               time_wait = 1200;
            }
         }
         break;
      
      /* Wait signal magnetic */
      case 1:
         if((systick - auto_last_time_detect_item) >= time_wait)
         {
            state_auto = 2;
            DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 1);
            DIGITAL_UpdateOutputState();
            auto_wait_tray_item = systick;
            
            if(speed_conveyor <= 200)
            {
               time_wait = 4000;
            }
            else if(speed_conveyor <= 300)
            {
               time_wait = 3500;
            }
            else if(speed_conveyor <= 400)
            {
               time_wait = 2500;
            }
            else 
            {
               time_wait = 2000;
            }
         }
         
         if(auto_detect_item_magnetic)
         {
            state_auto = 2;
            DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 1);
            DIGITAL_UpdateOutputState();
            auto_wait_tray_item = systick;
            if(speed_conveyor <= 200)
            {
               time_wait = 4500;
            }
            else if(speed_conveyor <= 300)
            {
               time_wait = 3500;
            }
            else if(speed_conveyor <= 400)
            {
               time_wait = 2500;
            }
            else 
            {
               time_wait = 2000;
            }
         }
         break;
       /* Wait signal tray */
       
     case 2:
       if((systick - auto_wait_tray_item) >= time_wait)
       {
         DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0);
         DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0);
         DIGITAL_UpdateOutputState();
         state_auto = 0;
         auto_detect_item = false;
       }
       
       if(auto_detect_ss_tray)
       {
         DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0);
         DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0);
         DIGITAL_UpdateOutputState();
         state_auto = 0;
         auto_detect_item = false;
       }
       break;
   }
}

void SYSTEM_Process100ms(void)
{
   if(set_speed)
   {
      
      setup_motor_pwm(1, MPWM_FREE_RUN, 1, 0, 700 - speed_conveyor);
      set_motor_pwm_duty(1, 1, 700 - speed_conveyor);
      set_speed = false;
   }
    
    // thu hien dem co vat hay khong o day
    if(last_state_ss_first != DIGITAL_GetInputState(SS_FIRST_CONVEYOR))
    {
      last_state_ss_first = DIGITAL_GetInputState(SS_FIRST_CONVEYOR);
      if(DIGITAL_GetInputState(SS_FIRST_CONVEYOR))
      {
         all_object++;
         auto_detect_item = true;
      }
      
    }
    
    if(last_state_ss_magnetic != DIGITAL_GetInputState(SS_MAGNETIC))
    {
      last_state_ss_magnetic = DIGITAL_GetInputState(SS_MAGNETIC);
      if(DIGITAL_GetInputState(SS_MAGNETIC))
      {
         magnetic_object++;
         auto_detect_item_magnetic = true;
      }
    }
    
    // thu hien kiem tra cam bien full tray
    if(DIGITAL_GetInputState(SS_TRAY))
    {
      if(count_full_tray++ >= 10) is_full_tray = true;
      auto_detect_ss_tray = true;
    }
    else
    {
      count_full_tray = 0;
      is_full_tray = false;
      auto_detect_ss_tray = false;
    }
    
    // xu ly trong che do dieu khien auto
    if(DIGITAL_GetInputState(INPUT_AUTO))
    {
        system_control_auto();
        
        // hien thi lcd
        if(is_full_tray)
         {
            set_motor_pwm_duty(1, 1, 0);
            
            sprintf(lcd_line1, " ERROR FULL TRAY ");
            sprintf(lcd_line2, "                 ");
            
            LCD_Process();
            
         }
         else
         {
            
            if(run_state) 
            {
              sprintf(lcd_line1, "STA:RUN  SP:%4d", speed_conveyor);
              set_motor_pwm_duty(1, 1, 700 - speed_conveyor);
            }
            else
            {
              sprintf(lcd_line1, "STA:STO  SP:%4d", speed_conveyor);
              set_motor_pwm_duty(1, 1, 0);
            }
            sprintf(lcd_line2, "All:%3d  MAG:%3d", all_object, magnetic_object);
            
            LCD_Process();
         }
        
    }
    else if(DIGITAL_GetInputState(INPUT_MAIN)) /* che do dieu khien bang tay*/
    {
         if(is_full_tray)
         {
            set_motor_pwm_duty(1, 1, 0);
            
            sprintf(lcd_line1, " ERROR FULL TRAY ");
            sprintf(lcd_line2, "                 ");
            
            LCD_Process();
            
         }
         else
         {
            
            if(run_state) 
            {
               set_motor_pwm_duty(1, 1, 700 - speed_conveyor);
              sprintf(lcd_line1, "STA:RUN  SP:%4d", speed_conveyor);
            }
            else
            {
              sprintf(lcd_line1, "STA:STO  SP:%4d", speed_conveyor);
              set_motor_pwm_duty(1, 1, 0);
            }
            sprintf(lcd_line2, "All:%3d  MAG:%3d", all_object, magnetic_object);
            
            LCD_Process();
         }
    }
}

void SYSTEM_Process500ms(void)
{
    if(1)
    {
        // Update Input State
        if(DIGITAL_GetInputState(BTN_START))
        {
            if(!run_state)
            {
                run_state = true;
                set_speed = true;
                speed_conveyor = 200;
                DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_START, 1);
                DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_STOP, 0);
                DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_RESET, 0);
            }
        }

        if(DIGITAL_GetInputState(BTN_STOP))
        {
            speed_conveyor = 0;
            run_state = false;
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_START, 0);
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_STOP, 1);
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_RESET, 0);
        }

        if(DIGITAL_GetInputState(BTN_RESET))
        {
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_START, 0);
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_STOP, 0);
            DIGITAL_SetOutputState(OUTPUT_CTR_LAMP_RESET, 1);
            speed_conveyor = 0;
            all_object = 0;
            magnetic_object = 0;
            run_state = false;
            state_auto = 0;
            auto_detect_item = false;
            auto_detect_item_magnetic = false;
            auto_detect_ss_tray = false;
            auto_last_time_detect_item = 0;
            auto_wait_tray_item = 0;
        }

        // Update Output State
        DIGITAL_UpdateOutputState();
        ANALOG_UpdateOutputValue();
    }
}

void SYSTEM_Process1000ms(void)
{

}

#endif /* __SYSTEM_C__ */

