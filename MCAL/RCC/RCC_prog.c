/***************************************************************************************************
 * @file:           RCC_prog.c
 * @brief:			This file contains the implementation of the RCC driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           17-11-2026
 * Last Update:     09:46 AM, Thursday, December 10, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "RCC_prv.h"
#include "RCC_cfg.h"
#include "RCC_interface.h"

#include "PWR_interface.h"


							/*********************** prv functions  ***********************/
static RCC_ErrorState_t RCC_eWaitFlag(volatile uint32_t * Copy_pu32Reg, uint8_t Copy_u8Bit, uint32_t Copy_u32TimeoutUs);







/**
 * 	Description:                This Function is used to initialize the RCC peripheral at one pass
 * 	Parameters:                 RCC_Configs_t * Copy_pConfigs
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState The return state of the function
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The RCC driver is initialized
 * 	Sync/Async:               	Sync.
 */
RCC_ErrorState_t RCC_eInit(RCC_Configs_t * Copy_pConfigs)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;

	if(Copy_pConfigs != NULL)
	{

		/*Config PLL*/

		/*must be off before PLL is configed*/
		Local_eErrorState = RCC_eSetClckState(RCC_PLL, RCC_Clk_OFF);

		/*PLL cfg is ignored by hw while PLLON is set*/
		if(Local_eErrorState == RCC_Exit_OK)
		{
			/*XTPRE config*/
			if((Copy_pConfigs->PllXTPRE))
			{
				SET_BIT((RCC->CFGR), CFGR_PLL_XTPRE);
			}
			else
			{
				CLR_BIT((RCC->CFGR), CFGR_PLL_XTPRE);
			}
			/*PLL Clk Src config*/
			if((Copy_pConfigs->PllClkSrc))
			{
				SET_BIT((RCC->CFGR), CFGR_PLL_SRC);
			}
			else
			{
				CLR_BIT((RCC->CFGR), CFGR_PLL_SRC);
			}
			/*PLL multiplier*/
			CLR_BITS((RCC->CFGR), CFGR_PLLMUL0, CFGR_PLLMUL_MASK);
			SET_BITS((RCC->CFGR), CFGR_PLLMUL0, (Copy_pConfigs->PllMul));



			/*config the prescalers*/

			/*AHB Presc*/
			CLR_BITS((RCC->CFGR), CFGR_HPRE0, CFGR_HPRE_MASK);
			SET_BITS((RCC->CFGR), CFGR_HPRE0, (Copy_pConfigs->AHBpresc));
			/*APB1 Presc*/
			CLR_BITS((RCC->CFGR), CFGR_PPRE10, CFGR_PPRE1_MASK);
			SET_BITS((RCC->CFGR), CFGR_PPRE10, (Copy_pConfigs->APB1presc));
			/*APB2 Presc*/
			CLR_BITS((RCC->CFGR), CFGR_PPRE20, CFGR_PPRE2_MASK);
			SET_BITS((RCC->CFGR), CFGR_PPRE20, (Copy_pConfigs-> APB2presc));
			/*ADC Presc*/
			CLR_BITS((RCC->CFGR), CFGR_ADC_PRE0, CFGR_ADC_PRE_MASK);
			SET_BITS((RCC->CFGR), CFGR_ADC_PRE0, (Copy_pConfigs-> ADCpresc));
			/*USB Presc*/
			CLR_BIT((RCC->CFGR), CFGR_OTGSPRE);
			SET_BITS((RCC->CFGR), CFGR_OTGSPRE, (Copy_pConfigs-> USBpresc));
			/*RTC Clk src*/
			/*BDCR is write protected: PWR clk + DBP first*/
			SET_BIT((RCC->APB1ENR), APB1ENR_PWR_EN);
			PWR_eBDCRsetAccess(PWR_BDCR_Access_Enabled);
			CLR_BITS((RCC->BDCR), BDCR_RTCSEL0, BDCR_RTCSEL_MASK);
			SET_BITS((RCC->BDCR), BDCR_RTCSEL0, (Copy_pConfigs->RTCclkSrc));
			PWR_eBDCRsetAccess(PWR_BDCR_Access_Disabled);

			/*RCC CCS config*/
			CLR_BIT((RCC->CR), CR_CSSON);
			SET_BITS((RCC->CR), CR_CSSON, (Copy_pConfigs->ClkSecurity));

			/*MCO select*/
			CLR_BITS((RCC->CFGR), CFGR_MCO0, CFGR_MCO_MASK);
			SET_BITS((RCC->CFGR), CFGR_MCO0, (Copy_pConfigs->MCOselect));


			/*Setting up clk states, stop at the first fail*/
			Local_eErrorState = RCC_eSetClckState(RCC_HSI, (Copy_pConfigs->HSIstate));
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetClckState(RCC_HSE, (Copy_pConfigs->HSEstate));
			}
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetClckState(RCC_PLL, (Copy_pConfigs->PLLstate));
			}
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetClckState(RCC_LSI, (Copy_pConfigs->LSIstate));
			}
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetClckState(RCC_LSE, (Copy_pConfigs->LSEstate));
			}
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetClckState(RCC_RTC, (Copy_pConfigs->RTCstate));
			}

			/*Setting up sys clk*/
			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_eErrorState = RCC_eSetSysClck((Copy_pConfigs->SysClkSrc));
			}
		}

	}

	else
	{
		Local_eErrorState = RCC_NULL_Ptr_Err;
	}


	return Local_eErrorState;

}




/**
 * 	Description:                This Function is used to set the switched state of each clk type
 * 	Parameters:                 - RCC_SysClk_t Copy_eClk
 * 								- RCC_ClkState_t Copy_eClkState
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState The return state of the function
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The clk state is setted and ensured by waiting on its flag
 * 	Sync/Async:               	Sync.
 */
RCC_ErrorState_t RCC_eSetClckState(RCC_SysClk_t Copy_eClk, RCC_ClkState_t Copy_eClkState)
{

	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;

		switch(Copy_eClkState)
		{
			case RCC_Clk_OFF:
			{
				if(((GET_BITS((RCC->CFGR), CFGR_SW0, CFGR_SW_MASK)) != Copy_eClk) && ((GET_BITS((RCC->CFGR), CFGR_SWS0, CFGR_SWS_MASK)) != Copy_eClk))
				{
					switch(Copy_eClk)
					{
						/*making sure you don't shut a selected or running clk*/
						case RCC_HSI:
						{
							CLR_BIT((RCC->CR), CR_HSION);
							break;
						}

						case RCC_HSE:
						{
							CLR_BIT((RCC->CR), CR_HSEON);
							break;
						}

						case RCC_PLL:
						{
							/*USB must be cleared before PLLON is disabled*/
							CLR_BIT((RCC->AHBENR), AHBENR_OTGFS_EN);
							CLR_BIT((RCC->CR), CR_PLLON);
							break;
						}

						case RCC_LSE:
						{
							/*BDCR is write protected: PWR clk + DBP first*/
							SET_BIT((RCC->APB1ENR), APB1ENR_PWR_EN);
							PWR_eBDCRsetAccess(PWR_BDCR_Access_Enabled);
							CLR_BIT((RCC->BDCR), BDCR_LSE_ON);
							PWR_eBDCRsetAccess(PWR_BDCR_Access_Disabled);
							break;

						}

						case RCC_LSI:
						{
							CLR_BIT((RCC->CSR), CSR_LSI_ON);
							break;
						}

						case RCC_RTC:
						{
							/*BDCR is write protected: PWR clk + DBP first*/
							SET_BIT((RCC->APB1ENR), APB1ENR_PWR_EN);
							PWR_eBDCRsetAccess(PWR_BDCR_Access_Enabled);
							CLR_BIT((RCC->BDCR), BDCR_RTC_EN);
							PWR_eBDCRsetAccess(PWR_BDCR_Access_Disabled);
							break;
						}

						default: Local_eErrorState = RCC_Invalid_ClkType; break;

						}

			}


			else
			{
				Local_eErrorState = RCC_Shut_SelectedClk;
			}

				break;

		}


			case RCC_Clk_ON:
			{
				switch(Copy_eClk)
				{
					case RCC_HSI:
					{
						SET_BIT((RCC->CR), CR_HSION);
						Local_eErrorState = RCC_eWaitFlag(&(RCC->CR), CR_HSIRDY, RCC_HSI_TIMEOUT_US);

						break;
					}

					case RCC_HSE:
					{
						SET_BIT((RCC->CR), CR_HSEON);
						Local_eErrorState = RCC_eWaitFlag(&(RCC->CR), CR_HSERDY, RCC_HSE_TIMEOUT_US);

						break;
					}

					case RCC_PLL:
					{
						SET_BIT((RCC->CR), CR_PLLON);
						Local_eErrorState = RCC_eWaitFlag(&(RCC->CR), CR_PLLRDY, RCC_PLL_TIMEOUT_US);

						break;
					}

					case RCC_LSE:
					{

						SET_BIT((RCC->APB1ENR), APB1ENR_PWR_EN);
						PWR_eBDCRsetAccess(PWR_BDCR_Access_Enabled);

						SET_BIT((RCC->BDCR), BDCR_LSE_ON);
						Local_eErrorState = RCC_eWaitFlag(&(RCC->BDCR), BDCR_LSE_RDY, RCC_LSE_TIMEOUT_US);

						PWR_eBDCRsetAccess(PWR_BDCR_Access_Disabled);


						break;
					}

					case RCC_LSI:
					{
						SET_BIT((RCC->CSR), CSR_LSI_ON);
						Local_eErrorState = RCC_eWaitFlag(&(RCC->CSR), CSR_LSI_RDY, RCC_LSI_TIMEOUT_US);

						break;
					}

					case RCC_RTC:
					{
						SET_BIT((RCC->APB1ENR), APB1ENR_PWR_EN);
						PWR_eBDCRsetAccess(PWR_BDCR_Access_Enabled);
						SET_BIT((RCC->BDCR), BDCR_RTC_EN);
						PWR_eBDCRsetAccess(PWR_BDCR_Access_Disabled);

						break;

					}

					default: Local_eErrorState = RCC_Invalid_ClkType;break;

				}


				break;

			}

			default: Local_eErrorState = RCC_Invalid_ClkState; break;

		}



	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to calc the sysclk freq of the selected clk src
 * 	Parameters:                 - RCC_SysClk_t Copy_eSysClk
 * 	Returns:                    - uint32_t Local_u32Freq The sysclk freq in Hz
 * 	Preconditions:              - PLL cfg is already written in CFGR
 * 	Side effects:               No side effects
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static uint32_t RCC_u32GetSysClkFreq(RCC_SysClk_t Copy_eSysClk)
{
	uint32_t Local_u32Freq = RCC_HSI_FREQ_HZ;
	uint32_t Local_u32PllMul;

	if(Copy_eSysClk == RCC_HSE)
	{
		Local_u32Freq = RCC_HSE_FREQ_HZ;
	}

	else if(Copy_eSysClk == RCC_PLL)
	{
		/*PLL input*/
		if(GET_BIT((RCC->CFGR), CFGR_PLL_SRC) == RCC_HSE_PllXTPRE)
		{
			Local_u32Freq = RCC_HSE_FREQ_HZ;
			if(GET_BIT((RCC->CFGR), CFGR_PLL_XTPRE) == RCC_PlLXTPRE_HSE_DIV_2)
			{
				Local_u32Freq /= RCC_PLL_XTPRE_DIV;
			}
		}

		else
		{
			Local_u32Freq = (RCC_HSI_FREQ_HZ / RCC_PLL_HSI_DIV);
		}

		/*PLL multiplier, 1111 is x16 too*/
		Local_u32PllMul = (GET_BITS((RCC->CFGR), CFGR_PLLMUL0, CFGR_PLLMUL_MASK) + RCC_PLLMUL_OFFSET);
		if(Local_u32PllMul > RCC_PLLMUL_MAX)
		{
			Local_u32PllMul = RCC_PLLMUL_MAX;
		}
		Local_u32Freq *= Local_u32PllMul;
	}

	return Local_u32Freq;
}



/**
 * 	Description:                This Function is used to get the flash latency needed for a sysclk freq
 * 	Parameters:                 - uint32_t Copy_u32Freq
 * 	Returns:                    - uint32_t Local_u32Latency The flash latency
 * 	Preconditions:              - Copy_u32Freq is not above RCC_SYSCLK_MAX_HZ
 * 	Side effects:               No side effects
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static uint32_t RCC_u32GetFlashLatency(uint32_t Copy_u32Freq)
{
	uint32_t Local_u32Latency = FLASH_LATENCY_0WS;

	if(Copy_u32Freq > RCC_FLASH_1WS_MAX_HZ)
	{
		Local_u32Latency = FLASH_LATENCY_2WS;
	}

	else if(Copy_u32Freq > RCC_FLASH_0WS_MAX_HZ)
	{
		Local_u32Latency = FLASH_LATENCY_1WS;
	}

	return Local_u32Latency;
}



/**
 * 	Description:                This Function is used to calc the wait loops for a timeout at the running sysclk
 * 	Parameters:                 - uint32_t Copy_u32TimeoutUs
 * 	Returns:                    - uint32_t The wait loops
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static uint32_t RCC_u32GetWaitLoops(uint32_t Copy_u32TimeoutUs)
{
	/*the running sysclk (SWS), not the selected one*/
	RCC_SysClk_t Local_eSysClk = (RCC_SysClk_t)GET_BITS((RCC->CFGR), CFGR_SWS0, CFGR_SWS_MASK);
	uint32_t Local_u32FreqMHz = (RCC_u32GetSysClkFreq(Local_eSysClk) / RCC_HZ_PER_MHZ);

	return ((Local_u32FreqMHz * Copy_u32TimeoutUs) / RCC_WAIT_LOOP_MIN_CYCLES);
}



/**
 * 	Description:                This Function is used to wait on a rdy flag with a timeout in us
 * 	Parameters:                 - volatile uint32_t * Copy_pu32Reg
 * 								- uint8_t Copy_u8Bit
 * 								- uint32_t Copy_u32TimeoutUs
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState (RCC_Timeout if the flag is not set in time)
 * 	Preconditions:              - None
 * 	Side effects:               Blocks up to the timeout, longer if the loop is slower than RCC_WAIT_LOOP_MIN_CYCLES
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static RCC_ErrorState_t RCC_eWaitFlag(volatile uint32_t * Copy_pu32Reg, uint8_t Copy_u8Bit, uint32_t Copy_u32TimeoutUs)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;
	uint32_t Local_u32WaitLoops = RCC_u32GetWaitLoops(Copy_u32TimeoutUs);
	uint32_t Local_u32TimeOutCounter = 0;

	while(!(GET_BIT((*Copy_pu32Reg), Copy_u8Bit)) && (Local_u32TimeOutCounter < Local_u32WaitLoops))
	{
		Local_u32TimeOutCounter++;
	}

	/*flag checked, not the counter: it may be set on the last loop*/
	if(!(GET_BIT((*Copy_pu32Reg), Copy_u8Bit)))
	{
		Local_eErrorState = RCC_Timeout;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to check that a sysclk src is rdy
 * 	Parameters:                 - RCC_SysClk_t Copy_eClk
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState (RCC_Clk_Not_Ready if its rdy flag is not set)
 * 	Preconditions:              - Copy_eClk is RCC_HSI, RCC_HSE or RCC_PLL
 * 	Side effects:               No side effects
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static RCC_ErrorState_t RCC_eCheckClkRdy(RCC_SysClk_t Copy_eClk)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Clk_Not_Ready;
	uint8_t Local_u8RdyBit = CR_HSIRDY;

	if(Copy_eClk == RCC_HSE)
	{
		Local_u8RdyBit = CR_HSERDY;
	}

	else if(Copy_eClk == RCC_PLL)
	{
		Local_u8RdyBit = CR_PLLRDY;
	}

	if(GET_BIT((RCC->CR), Local_u8RdyBit))
	{
		Local_eErrorState = RCC_Exit_OK;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to select which clk type is the sysclk
 * 	Parameters:                 RCC_SysClk_t Copy_eSysClk
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState The return state of the function
 * 								  (RCC_Invalid_Config if the sysclk is above 72 MHz, RCC_Clk_Not_Ready if the src is not rdy,
 * 								   RCC_Timeout if SWS is not set)
 * 	Preconditions:              - The selected clk must be on and stable
 * 	Side effects:               Flash latency is changed to match the sysclk
 * 	Post Conditions:            The sysclk is switched, ensured by waiting on SWS, and the flash latency matches it
 * 	Sync/Async:               	Sync.
 */
RCC_ErrorState_t RCC_eSetSysClck(RCC_SysClk_t Copy_eSysClk)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;
	uint32_t Local_u32Freq;
	uint32_t Local_u32NewLatency;
	uint32_t Local_u32OldLatency;
	uint32_t Local_u32WaitLoops;
	uint32_t Local_u32TimeOutCounter = 0;


	if((Copy_eSysClk >=  RCC_HSI) && (Copy_eSysClk <= RCC_PLL))
	{
		Local_u32Freq = RCC_u32GetSysClkFreq(Copy_eSysClk);

		/*max sysclk 72 MHz*/
		if(Local_u32Freq <= RCC_SYSCLK_MAX_HZ)
		{
			/*src must be rdy: SW to a not rdy src stays pending and switches later on its own*/
			Local_eErrorState = RCC_eCheckClkRdy(Copy_eSysClk);

			if(Local_eErrorState == RCC_Exit_OK)
			{
				Local_u32NewLatency = RCC_u32GetFlashLatency(Local_u32Freq);
				Local_u32OldLatency = GET_BITS((FLASH->ACR), ACR_LATENCY0, ACR_LATENCY_MASK);

				/*must be raised before switching to a faster clk*/
				if(Local_u32NewLatency > Local_u32OldLatency)
				{
					CLR_BITS((FLASH->ACR), ACR_LATENCY0, ACR_LATENCY_MASK);
					SET_BITS((FLASH->ACR), ACR_LATENCY0, Local_u32NewLatency);
				}

				/*loops from the clk running before the switch*/
				Local_u32WaitLoops = RCC_u32GetWaitLoops(RCC_SWS_TIMEOUT_US);

				/*Setting up sys clk*/
				CLR_BITS((RCC -> CFGR), CFGR_SW0, CFGR_SW_MASK);
				SET_BITS((RCC -> CFGR), CFGR_SW0, (Copy_eSysClk));

				/*waiting on SWS*/
				while((GET_BITS((RCC -> CFGR), CFGR_SWS0, CFGR_SWS_MASK) != (uint32_t)Copy_eSysClk) &&
					  (Local_u32TimeOutCounter < Local_u32WaitLoops))
				{
					Local_u32TimeOutCounter++;
				}

				/*SWS checked, not the counter: it may be set on the last loop*/
				if(GET_BITS((RCC -> CFGR), CFGR_SWS0, CFGR_SWS_MASK) != (uint32_t)Copy_eSysClk)
				{
					/*switch not done, higher latency kept*/
					Local_eErrorState = RCC_Timeout;
				}

				/*must be lowered only after the switch is done*/
				else if(Local_u32NewLatency < Local_u32OldLatency)
				{
					CLR_BITS((FLASH->ACR), ACR_LATENCY0, ACR_LATENCY_MASK);
					SET_BITS((FLASH->ACR), ACR_LATENCY0, Local_u32NewLatency);
				}
			}
		}

		else
		{
			Local_eErrorState = RCC_Invalid_Config;
		}
	}

	else
	{
		Local_eErrorState = RCC_Invalid_ClkType;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to read the existing sysclk
 * 	Parameters:                 RCC_SysClk_t* Copy_eSysClk
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState The return state of the function
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The current sysclk is stored in the param
 * 	Sync/Async:               	Sync.
 */
RCC_ErrorState_t RCC_eGetSysClck(RCC_SysClk_t* Copy_eSysClk)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;

	if(Copy_eSysClk != NULL)
	{
		*Copy_eSysClk = (RCC_SysClk_t) (GET_BITS((RCC -> CFGR), CFGR_SWS0, CFGR_SWS_MASK));
	}

	else
	{
		Local_eErrorState = RCC_NULL_Ptr_Err;
	}

	return Local_eErrorState;
}


/**
 * 	Description:                This Function is used to read the running clk freq of a bus in Hz
 * 	Parameters:                 - RCC_Bus_t Copy_eBus
 * 								- uint32_t * Copy_pu32FreqHz
 * 	Returns:                    - RCC_ErrorState_t Local_eErrorState The return state of the function
 * 								  (RCC_NULL_Ptr_Err, RCC_Invalid_ClkType if the bus is unknown)
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The bus freq is stored in the param, left untouched on error
 * 	Sync/Async:               	Sync.
 */
RCC_ErrorState_t RCC_eGetBusClkFreq(RCC_Bus_t Copy_eBus, uint32_t * Copy_pu32FreqHz)
{
	RCC_ErrorState_t Local_eErrorState = RCC_Exit_OK;
	uint32_t Local_u32Freq;
	uint32_t Local_u32ApbDiv;

	if(Copy_pu32FreqHz != NULL)
	{
		/*the running sysclk (SWS), not the selected one*/
		Local_u32Freq = RCC_u32GetSysClkFreq((RCC_SysClk_t)GET_BITS((RCC->CFGR), CFGR_SWS0, CFGR_SWS_MASK));

		switch(Copy_eBus)
		{
			case RCC_Bus_SysClk:
			{
				break;
			}

			case RCC_Bus_AHB:
			{
				Local_u32Freq /= RCC_u16AHBPrescDiv[GET_BITS((RCC->CFGR), CFGR_HPRE0, CFGR_HPRE_MASK)];
				break;
			}

			case RCC_Bus_APB1:
			case RCC_Bus_APB1_Timer:
			{
				Local_u32Freq /= RCC_u16AHBPrescDiv[GET_BITS((RCC->CFGR), CFGR_HPRE0, CFGR_HPRE_MASK)];
				Local_u32ApbDiv = RCC_u8APBPrescDiv[GET_BITS((RCC->CFGR), CFGR_PPRE10, CFGR_PPRE1_MASK)];
				Local_u32Freq /= Local_u32ApbDiv;

				/*timers run at x2 PCLK whenever the APB presc is not 1*/
				if((Copy_eBus == RCC_Bus_APB1_Timer) && (Local_u32ApbDiv != 1u))
				{
					Local_u32Freq *= RCC_TIMER_CLK_MULT;
				}
				break;
			}

			case RCC_Bus_APB2:
			case RCC_Bus_APB2_Timer:
			{
				Local_u32Freq /= RCC_u16AHBPrescDiv[GET_BITS((RCC->CFGR), CFGR_HPRE0, CFGR_HPRE_MASK)];
				Local_u32ApbDiv = RCC_u8APBPrescDiv[GET_BITS((RCC->CFGR), CFGR_PPRE20, CFGR_PPRE2_MASK)];
				Local_u32Freq /= Local_u32ApbDiv;

				/*timers run at x2 PCLK whenever the APB presc is not 1*/
				if((Copy_eBus == RCC_Bus_APB2_Timer) && (Local_u32ApbDiv != 1u))
				{
					Local_u32Freq *= RCC_TIMER_CLK_MULT;
				}
				break;
			}

			default: Local_eErrorState = RCC_Invalid_ClkType; break;
		}

		if(Local_eErrorState == RCC_Exit_OK)
		{
			*Copy_pu32FreqHz = Local_u32Freq;
		}
	}

	else
	{
		Local_eErrorState = RCC_NULL_Ptr_Err;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to read the cause of the last reset from RCC_CSR
 * 	Parameters:                 - void
 * 	Returns:                    - RCC_ResetCause_t The most specific cause, checked in the order
 * 								  LowPower, WWDG, IWDG, Software, PowerOn, Pin (the flags stack,
 * 								  a power-on or IWDG reset also sets the pin flag)
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            No change, the flags stay until RCC_vClearResetFlags
 * 	Sync/Async:               	Sync.
 */
RCC_ResetCause_t RCC_eGetResetCause(void)
{
	RCC_ResetCause_t Local_eCause = RCC_Reset_Unknown;

	if (GET_BIT((RCC->CSR), CSR_LPWR_RSTF))
	{
		Local_eCause = RCC_Reset_LowPower;
	}
	else if (GET_BIT((RCC->CSR), CSR_WWDG_RSTF))
	{
		Local_eCause = RCC_Reset_WWDG;
	}
	else if (GET_BIT((RCC->CSR), CSR_IWDG_RSTF))
	{
		Local_eCause = RCC_Reset_IWDG;
	}
	else if (GET_BIT((RCC->CSR), CSR_SFT_RSTF))
	{
		Local_eCause = RCC_Reset_Software;
	}
	else if (GET_BIT((RCC->CSR), CSR_POR_RSTF))
	{
		Local_eCause = RCC_Reset_PowerOn;
	}
	else if (GET_BIT((RCC->CSR), CSR_PIN_RSTF))
	{
		Local_eCause = RCC_Reset_Pin;
	}

	return Local_eCause;
}



/**
 * 	Description:                This Function is used to clear all the reset flags in RCC_CSR
 * 	Parameters:                 - void
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               The previous reset cause is lost, read it first
 * 	Post Conditions:            All reset flags read 0
 * 	Sync/Async:               	Sync.
 */
void RCC_vClearResetFlags(void)
{
	SET_BIT((RCC->CSR), CSR_RMVF);
}



/**
 * 	Description:                This Function is used to enable the clk of an AHB periph
 * 	Parameters:                 RCC_AHBperiphs_t Copy_eAHBperiph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected perihp clk is enabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAHBperiphEnable(RCC_AHBperiphs_t Copy_eAHBperiph)
{
	SET_BIT((RCC->AHBENR), Copy_eAHBperiph);
}





/**
 * 	Description:                This Function is used to disable the clk of an AHB periph
 * 	Parameters:                 RCC_AHBperiphs_t Copy_eAHBperiph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected perihp clk is disabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAHBperiphDisable(RCC_AHBperiphs_t Copy_eAHBperiph)
{
	CLR_BIT((RCC->AHBENR), Copy_eAHBperiph);
}


/**
 * 	Description:                This Function is used to enable the clk of an APB1 periph
 * 	Parameters:                 RCC_APB1periphs_t Copy_eAPB1periph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected perihp clk is enabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAPB1periphEnable(RCC_APB1periphs_t Copy_eAPB1periph)
{
	SET_BIT((RCC->APB1ENR), Copy_eAPB1periph);

}




/**
 * 	Description:                This Function is used to disable the clk of an APB1 periph
 * 	Parameters:                 RCC_APB1periphs_t Copy_eAHBperiph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected perihp clk is disabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAPB1periphDisable(RCC_APB1periphs_t Copy_eAPB1periph)
{
	CLR_BIT((RCC->APB1ENR), Copy_eAPB1periph);
}







/**
 * 	Description:                This Function is used to enable the clk of an APB2 periph
 * 	Parameters:                 RCC_APB2periphs_t Copy_eAPB2periph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected perihp clk is enabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAPB2periphEnable(RCC_APB2periphs_t Copy_eAPB2periph)
{
	SET_BIT((RCC->APB2ENR), Copy_eAPB2periph);
}




/**
 * 	Description:                This Function is used to disable the clk of an APB2 periph
 * 	Parameters:                 RCC_APB2periphs_t Copy_eAPB2periph
 * 	Returns:                    - void
 * 	Preconditions:              - None
 * 	Side effects:               No side effects
 * 	Post Conditions:            The selected periph clk is disabled
 * 	Sync/Async:               	Sync.
 */
void RCC_eAPB2periphDisable(RCC_APB2periphs_t Copy_eAPB2periph)
{
	CLR_BIT((RCC->APB2ENR), Copy_eAPB2periph);
}




