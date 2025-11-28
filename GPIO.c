/***********************************************************************
文件名称：LED.C
功    能：led  IO初始化
编写时间：2013.4.25
编 写 人：
注    意：以下代码仅供参考
***********************************************************************/
#include "stm32f10x.h"
#include "sys.h"

#define RCC_APB2ENR         (*((volatile unsigned int*)0x40021018))   // APB2 外设时钟使能寄存器
#define GPIOE_CRH           (*((volatile unsigned int*)0x40011804))   // 端口配置高寄存器
#define GPIOE_BSRR          (*((volatile unsigned int*)0x40011810))   // 端口位设置/复位寄存器
#define GPIOE_IDR           (*((volatile unsigned int*)0x40011808))   // 端口输入数据寄存器	
#define GPIOE_ODR           (*((volatile unsigned int*)0x4001180C))   // 端口输出数据寄存器
	
#define GPIOB_CRL           (*((volatile unsigned int*)0x40010C00))   // 端口配置低寄存器
#define GPIOB_IDR           (*((volatile unsigned int*)0x40010C08))   // 端口输入数据寄存器	
#define GPIOB_BSRR          (*((volatile unsigned int*)0x40010C10))   // 端口位设置/复位寄存器	
// ??????
extern uint8_t LED_Mode;
extern uint8_t LED_Step;
extern uint32_t Get_Tick(void);

void LED_Init(void)
{
	RCC_APB2ENR |= 1<<6;          //使能PORTE时钟	
//	GPIOE_CRH &=0XFFFFFFF0;       //清除PE8引脚原来设置  
//	GPIOE_CRH |=0x3;			        //设置CNF8[1:0]为0x00：通用推挽输出模式，MODE8[1:0]为0x11：输出模式
	GPIOE_CRH &= 0xFFFF0000;   // ?? PE8~PE11 ????
GPIOE_CRH |= 0x00003333;   // ?? PE8~PE11 ?????
	//GPIOE_BSRR = 1<<8;           //第8bit置1，则设置对应的ODR8位为1，即PE8引脚输出高电平  
	GPIOE_BSRR = (1 << 8) | (1 << 9) | (1 << 10) | (1 << 11);
}




void Delay(unsigned int nCount)
{ 
  while(nCount > 0)
  { 
  	  nCount --;   
  }
}

// ????LED??
void LED_Tick(void)
{
   // static uint32_t last_time = 0;
    
    // ?300ms????LED??
    //if(Get_Tick() - last_time < 100)
  //      return;
    
    //last_time = Get_Tick();
    
    // ?????LED
    GPIOE_BSRR = (1 << 8) | (1 << 9) | (1 << 10) | (1 << 11);
    
    switch (LED_Mode){
			case 0:
    
        switch(LED_Step )
        {
            case 0: GPIOE_BSRR = 1 << 24;  break;  // PE8
            case 1: GPIOE_BSRR = 1 << 25;  break;  // PE9  
            case 2: GPIOE_BSRR = 1 << 26; break;  // PE10
            case 3: GPIOE_BSRR = 1 << 27; break;  // PE11
        }
				delay_ms2(100);
				break;
    
					case 1:
    
        switch(LED_Step )
        {
            case 0: GPIOE_BSRR = 1 << 27; break;  // PE11
            case 1: GPIOE_BSRR = 1 << 26; break;  // PE10
            case 2: GPIOE_BSRR = 1 << 25;  break;  // PE9
            case 3: GPIOE_BSRR = 1 << 24;  break;  // PE8
        }
				delay_ms2(100);
				break;
    
     case 2:
            switch(LED_Step)
            {
        case 0:  // ???: PE9 + PE10
            GPIOE_BSRR = (1 << (9+16)) | (1 << (10+16));
            break;

        case 1:  // ???: PE8 + PE11
            GPIOE_BSRR = (1 << (8+16)) | (1 << (11+16));
            break;

        case 2:  // ????
            GPIOE_BSRR = (1 << (9+16)) | (1 << (10+16));
            break;

        case 3:  // ????
            GPIOE_BSRR = (1 << (8+16)) | (1 << (11+16));
            break;
            }
						delay_ms2(100);
            break;
		
		}
		
    LED_Step = (LED_Step + 1) % 4;
}
void LED_Turn(void)
{
	
	while(1)
	{

		GPIOE_BSRR = 1<<24;        //????????ODR8??0????PE8???????????
//		GPIOE_BRR = 1<<8; 
//		Delay(0xfffff);
//		Delay(0xfffff);
	
//	  GPIOE_BSRR = 1<<8; 
		
//		Delay(0xfffff);
//		Delay(0xfffff);
		delay_ms(500);
		GPIOE_BSRR = (1 << (9 + 16));  // ??D3
    delay_ms(300);
    GPIOE_BSRR = (1 << (10 + 16)); // ??D4
    delay_ms(300);
    GPIOE_BSRR = (1 << (11 + 16)); // ??D5
    delay_ms(300);
	   GPIOE_BSRR = (1 << 8) | (1 << 9) | (1 << 10) | (1 << 11);
    delay_ms(500);
        
	}
}

void LED_L2R(void)
{
    // D2 -> D3 -> D4 -> D5
    GPIOE_BSRR = (1 << (8 + 16));  // ?? D2
    delay_ms(300);
    GPIOE_BSRR = (1 << (9 + 16));  // ?? D3
    delay_ms(300);
    GPIOE_BSRR = (1 << (10 + 16)); // ?? D4
    delay_ms(300);
    GPIOE_BSRR = (1 << (11 + 16)); // ?? D5
    delay_ms(300);

    // ???? LED
    GPIOE_BSRR = (1 << 8)|(1 << 9)|(1 << 10)|(1 << 11); // ??
    delay_ms(500);
}

void LED_R2L(void)
{
    // D5 -> D4 -> D3 -> D2
    GPIOE_BSRR = (1 << (11 + 16)); // ?? D5
    delay_ms(300);
    GPIOE_BSRR = (1 << (10 + 16)); // ?? D4
    delay_ms(300);
    GPIOE_BSRR = (1 << (9 + 16));  // ?? D3
    delay_ms(300);
    GPIOE_BSRR = (1 << (8 + 16));  // ?? D2
    delay_ms(300);

    // ???? LED
    GPIOE_BSRR = (1 << 8)|(1 << 9)|(1 << 10)|(1 << 11); // ??
    delay_ms(500);
}

void LED_M2LR(void)
{
    // ???????:D3 -> D4 -> D2 -> D5
    GPIOE_BSRR = (1 << (9 + 16));  // ?? D3
    GPIOE_BSRR = (1 << (10 + 16)); // ?? D4
    delay_ms(300);
    GPIOE_BSRR = (1 << (8 + 16));  // ?? D2
    GPIOE_BSRR = (1 << (11 + 16)); // ?? D5
    delay_ms(300);

    // ???? LED
    GPIOE_BSRR = (1 << 8)|(1 << 9)|(1 << 10)|(1 << 11); // ??
    delay_ms(500);
}



// ???,????
void LED_L2R_step(u8 s)
{
    // ???? LED
    GPIOE_BSRR = (1<<8)|(1<<9)|(1<<10)|(1<<11);

    switch(s)
    {
        case 0: GPIOE_BSRR = 1<<(8+16); break;  // D2
        case 1: GPIOE_BSRR = 1<<(9+16); break;  // D3
        case 2: GPIOE_BSRR = 1<<(10+16); break; // D4
        case 3: GPIOE_BSRR = 1<<(11+16); break; // D5
    }
}

// ???,????
void LED_R2L_step(u8 s)
{
    // ???? LED
    GPIOE_BSRR = (1<<8)|(1<<9)|(1<<10)|(1<<11);

    switch(s)
    {
        case 0: GPIOE_BSRR = 1<<(11+16); break; // D5
        case 1: GPIOE_BSRR = 1<<(10+16); break; // D4
        case 2: GPIOE_BSRR = 1<<(9+16);  break; // D3
        case 3: GPIOE_BSRR = 1<<(8+16);  break; // D2
    }
}

// ?????,????
// ????:D3 -> D4 -> D2 -> D5
void LED_M2LR_step(u8 s)
{
    // ???? LED
    GPIOE_BSRR = (1<<8)|(1<<9)|(1<<10)|(1<<11);

    switch(s%2)
    {   case 0: 
            GPIOE_BSRR = (1<<9)|(1<<10);  // ??????
            break;
        case 1: 
            GPIOE_BSRR = (1<<8)|(1<<11);  // ??????
            break;
    }
}

void KEY_Init(void)
{
		RCC_APB2ENR |=1<<3;    //使能PORTB时钟	
	  GPIOB_CRL &=~(0xf<<24);// PB.6上拉输入	
		GPIOB_CRL |=(0x08<<24);// PB.6上拉输入	
		GPIOB_BSRR = (1<< 6);
}
//需要长按按钮才能改变灯闪烁的状态，而不是按一下就改变，如何修改？目标参考Demo-SysTick
u8 KEY_Scan(void)
{	 

	u8 key_1= 0;
	if(GPIOB_IDR & 0x40)
			key_1=0;
	else 
  		key_1=1;
	if(key_1==1)
	{
		delay_ms(10);//去抖动 
		if(GPIOB_IDR & 0x40)
			key_1=0;

			
		if(key_1==1)
			return 1;
	} 
 	return 0;// 无按键按下
}






