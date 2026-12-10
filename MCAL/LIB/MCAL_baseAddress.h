/*
 * 	MCAL_baseAddress.h
 *
 *  Created on: Nov, 2026
 *      Author: SaadanyOmar
 *      Last Update:     03:09 PM, Wednesday, December 9, 2026
 */

#ifndef		MCAL_baseAddress_H
#define		MCAL_baseAddress_H

#define		NVIC_BASE_ADDRESS		(0xE000E100)
#define		SCB_BASE_ADDRESS		(0xE000ED00)
#define		SYSTICK_BASE_ADDRESS	(0xE000E010)
#define		FLASH_BASE_ADDRESS		(0x40022000)
#define		RCC_BASE_ADDRESS		  (0x40021000)
#define		DMA1_BASE_ADDRESS	  	(0x40020000)
#define		TIM11_BASE_ADDRESS		(0x40015400)
#define		TIM10_BASE_ADDRESS		(0x40015000)
#define		TIM9_BASE_ADDRESS		  (0x40014C00)
#define		ADC3_BASE_ADDRESS		  (0x40013C00)
#define		USART1_BASE_ADDRESS		(0x40013800)
#define		TIM8_BASE_ADDRESS		  (0x40013400)
#define		SPI1_BASE_ADDRESS		  (0x40013000)
#define		TIM1_BASE_ADDRESS		  (0x40012C00)
#define		ADC2_BASE_ADDRESS		  (0x40012800)
#define		ADC1_BASE_ADDRESS		  (0x40012400)
#define		GPIOD_BASE_ADDRESS		(0x40011400)
#define		GPIOC_BASE_ADDRESS		(0x40011000)
#define		GPIOB_BASE_ADDRESS		(0x40010C00)
#define		GPIOA_BASE_ADDRESS		(0x40010800)
#define		EXTI_BASE_ADDRESS		  (0x40010400)
#define		AFIO_BASE_ADDRESS	  	(0x40010000)
#define		DAC_BASE_ADDRESS		  (0x40007400)
#define		PWR_BASE_ADDRESS		  (0x40007000)
#define		IWDG_BASE_ADDRESS		  (0x40003000)
#define		CAN1_BASE_ADDRESS		  (0x40006400)
#define		CAN2_BASE_ADDRESS		  (0x40006800)
#define		I2C2_BASE_ADDRESS		  (0x40005800)
#define		I2C1_BASE_ADDRESS		  (0x40005400)
#define		USART3_BASE_ADDRESS		(0x40004800)
#define		USART2_BASE_ADDRESS		(0x40004400)
#define		RTC_BASE_ADDRESS	  	(0x40002800)
#define		TIM14_BASE_ADDRESS		(0x40002000)
#define		TIM13_BASE_ADDRESS		(0x40001C00)
#define		TIM12_BASE_ADDRESS		(0x40001800)
#define		TIM7_BASE_ADDRESS		  (0x40001400)
#define		TIM6_BASE_ADDRESS  		(0x40001000)
#define		TIM5_BASE_ADDRESS		  (0x40000C00)
#define		TIM4_BASE_ADDRESS		  (0x40000800)
#define		TIM3_BASE_ADDRESS		  (0x40000400)
#define		TIM2_BASE_ADDRESS		  (0x40000000)


typedef struct
{
	volatile uint32_t   CR;
	volatile uint32_t   CFGR;
	volatile uint32_t   CIR;
	volatile uint32_t   APB2RSTR;
	volatile uint32_t   APB1RSTR;
	volatile uint32_t   AHBENR;
	volatile uint32_t   APB2ENR;
	volatile uint32_t   APB1ENR;
	volatile uint32_t   BDCR;
	volatile uint32_t   CSR;

}  RCC_Register_t;


typedef struct
{
	volatile uint32_t 	CR;
	volatile uint32_t 	CSR;

}PWR_Registers_t;


typedef struct
{
	volatile uint32_t 	KR;
	volatile uint32_t 	PR;
	volatile uint32_t 	RLR;
	volatile uint32_t 	SR;

}IWDG_Registers_t;


typedef struct
{
	volatile uint32_t 	CR[2];
	volatile uint32_t 	IDR;
    volatile uint32_t	ODR;
    volatile uint32_t	BSRR;
    volatile uint32_t	BRR;
    volatile uint32_t	LCKR;

}GPIO_Registers_t;


typedef struct
{
	volatile uint32_t EVCR;
	volatile uint32_t MAPR;
	volatile uint32_t EXTICR[4];

}AFIO_Registers_t;


typedef struct
{
	volatile uint32_t	ACR;
	volatile uint32_t	KEYR;
	volatile uint32_t	OPTKEYR;
	volatile uint32_t	SR;
	volatile uint32_t	CR;
	volatile uint32_t	AR;
	volatile uint32_t	RESERVED;
	volatile uint32_t	OBR;
	volatile uint32_t	WRPR;

}FLASH_Registers_t;


typedef struct
{
	volatile uint32_t	CTRL;
	volatile uint32_t	LOAD;
	volatile uint32_t	VAL;
	volatile uint32_t	CALIB;

}SYSTICK_Registers_t;


typedef struct
{
	volatile uint32_t	CPUID;
	volatile uint32_t	ICSR;
	volatile uint32_t	VTOR;
	volatile uint32_t	AIRCR;
	volatile uint32_t	SCR;
	volatile uint32_t	CCR;
	volatile uint8_t	SHPR[12];	/* one byte per handler, handler number 4 is SHPR[0] */
	volatile uint32_t	SHCSR;
	volatile uint32_t	CFSR;
	volatile uint32_t	HFSR;
	volatile uint32_t	DFSR;
	volatile uint32_t	MMFAR;
	volatile uint32_t	BFAR;
	volatile uint32_t	AFSR;

}SCB_Registers_t;


typedef struct
{
	volatile uint32_t	ISER[8];		
	uint32_t			RESERVED0[24];
	volatile uint32_t	ICER[8];		
	uint32_t			RESERVED1[24];
	volatile uint32_t	ISPR[8];		
	uint32_t			RESERVED2[24];
	volatile uint32_t	ICPR[8];		
	uint32_t			RESERVED3[24];
	volatile uint32_t	IABR[8];		
	uint32_t			RESERVED4[56];
	volatile uint8_t	IP[240];		

}NVIC_Registers_t;


typedef struct
{
	volatile uint32_t	IMR;
	volatile uint32_t	EMR;
	volatile uint32_t	RTSR;
	volatile uint32_t	FTSR;
	volatile uint32_t	SWIER;
	volatile uint32_t	PR;

}EXTI_Registers_t;


typedef struct
{
	volatile uint32_t	SR;
	volatile uint32_t	DR;
	volatile uint32_t	BRR;
	volatile uint32_t	CR1;
	volatile uint32_t	CR2;
	volatile uint32_t	CR3;
	volatile uint32_t	GTPR;

}USART_Registers_t;





#define RCC 	((volatile RCC_Register_t*)(RCC_BASE_ADDRESS))
#define PWR		((volatile PWR_Registers_t*) (PWR_BASE_ADDRESS))
#define IWDG	((volatile IWDG_Registers_t*) (IWDG_BASE_ADDRESS))

#define GPIOA	((volatile GPIO_Registers_t*) (GPIOA_BASE_ADDRESS))
#define GPIOB	((volatile GPIO_Registers_t*) (GPIOB_BASE_ADDRESS))
#define GPIOC	((volatile GPIO_Registers_t*) (GPIOC_BASE_ADDRESS))
#define GPIOD	((volatile GPIO_Registers_t*) (GPIOD_BASE_ADDRESS))

#define AFIO	((volatile AFIO_Registers_t*) AFIO_BASE_ADDRESS)

#define FLASH	((volatile FLASH_Registers_t*)(FLASH_BASE_ADDRESS))

#define SYSTICK	((volatile SYSTICK_Registers_t*)(SYSTICK_BASE_ADDRESS))

#define SCB		((volatile SCB_Registers_t*)(SCB_BASE_ADDRESS))

#define NVIC	((volatile NVIC_Registers_t*)(NVIC_BASE_ADDRESS))

#define EXTI		((volatile EXTI_Registers_t*)(EXTI_BASE_ADDRESS))

#define USART1	((volatile USART_Registers_t*)(USART1_BASE_ADDRESS))
#define USART2	((volatile USART_Registers_t*)(USART2_BASE_ADDRESS))
#define USART3	((volatile USART_Registers_t*)(USART3_BASE_ADDRESS))

#endif
