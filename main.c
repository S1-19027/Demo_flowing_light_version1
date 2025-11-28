/**
  ******************************************************************************
  * @file InputCaptureMode/main.c 
  * @author   MCD Application Team
  * @version  V3.0.0
  * @date     04/27/2009
  * @brief    Main program body
  ******************************************************************************
  * @copy
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2009 STMicroelectronics</center></h2>
  */ 

/** @addtogroup InputCaptureMode
  * @{
  */ 

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "GPIO.h"
extern void LED_Init(void);
extern void LED_Turn(void);
extern void KEY_Init(void);
extern u8 KEY_Scan(void);
extern void LED_L2R(void);
extern void LED_R2L(void);
extern void LED_M2LR(void);
void BoardInit()
{
  /* System Clocks Configuration */
	SystemInit();
}

extern void LED_L2R_step(u8 s);
extern void LED_R2L_step(u8 s);
extern void LED_M2LR_step(u8 s);
extern void LED_Tick(void);
// ????
volatile unsigned int sys_tick_ms = 0;
u8 t = 0;           // ??:0=L2R, 1=R2L, 2=M2LR
u8 step = 0;        // ????
unsigned int last_led_time = 0;
uint8_t LED_Mode = 0;  // 0:????, 1:????
uint8_t LED_Step = 0;
uint8_t last_key = 0;

void SysTick_Init(void)
{
    // SysTick ??:? 1ms ????
    SysTick->LOAD = 72000 - 1;  // 72MHz / 1000 = 1ms
    SysTick->VAL = 0;           // ?????
    SysTick->CTRL = 0x07;       // ?? SysTick,??????,????
}
unsigned int get_ms(void)
{
    return sys_tick_ms;	
}
uint32_t Get_Tick(void)
{
    return sys_tick_ms;
}
void SysTick_Handler(void)
{
    sys_tick_ms++;
}

int main(void)
{
	// 在这里写初始化代码，例如初始化按键连接的引脚为输入，led连接的引脚为输出
	//可以是函数，也可以直接写代码。建议使用函数调用方式，提高程序主题的可读性。
	LED_Init();
	KEY_Init();
	 //SysTick_Init();   // ? ??!?????!
	
			//在这里写控制代码，例如循环点亮led，按键扫描等
			//回顾第2课时的软件开发方法，巡回方式或前后台方式
		
    while(1)
    {
    
        // ????(?????)
        if(KEY_Scan())
        {
            // ????:0?1?0?1...
            LED_Mode = (LED_Mode + 1) % 3;
            LED_Step = 0;  // ??:????
        }
        
        
        // ???LED??
        LED_Tick();

			}


	return 1;
}



/******************* (C) COPYRIGHT 2009 STMicroelectronics *****END OF FILE****/
