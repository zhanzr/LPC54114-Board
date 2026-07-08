#include "fsl_device_registers.h"
#include "fsl_debug_console.h"
#include "board.h"

#include "pin_mux.h"

#include "fsl_common.h"
#include "fsl_iocon.h"

#include <stdbool.h>


#include "app_interrupt.h"
#include "app_led.h"
#include "app_adc.h"
#include "app_key.h"
#include "app_dmic.h"
#include "app_spiflash.h"
#include "app_pct2075.h"
#include "app_wm8904.h"
#include "app_usbdmsc.h"
#include "ff.h"
#include "diskio.h"
#include "app_spisd.h"

#include "utils.h"
#include "custom_def.h"
#include "core_portme.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Prototypes
 ******************************************************************************/
volatile float fPCTValue;
static FATFS g_fileSystem; /* File system object */
const TCHAR driverNumberBuffer[3U] = {SDSPIDISK + '0', ':', '/'};

extern void *__Vectors;

extern void portable_init(core_portable *p, int *argc, char *argv[]);
extern void portable_fini(core_portable *p);

void user_loop(void) {
	char ch;
	uint16_t wADCValue = 0;

	led_toggle(0);
	led_toggle(1);
	led_toggle(2);

	led_toggle(4);
	led_toggle(5);
	led_toggle(6);

	// ADC test schedule
	wADCValue = adc_read(ADC_CHANNEL_NUM);

	uint8_t ret = pct2075_i2c_read((float *)&fPCTValue);
	if(fPCTValue>=0)
	{
		PRINTF("Temperature: +%d.%d.\r", (int)(fPCTValue*100)/100, (int)(fPCTValue*100)%100);
	}
	else
	{
		PRINTF("Temperature: -%d.%d.\r", (int)((0-fPCTValue)*100)/100, (int)((0-fPCTValue)*100)%100);
	}

	printf("adcv:%u\r", wADCValue);
	printf("CC: %s\n", COMPILER_NAME);		
	printf("%u Hz, %08X, CM:%d, FPU_USED:%d\n",
		SystemCoreClock, SCB->CPUID,
		__CORTEX_M, __FPU_USED);
	printf("vector: %08X %08X %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(__Vectors), (uint32_t)(&portable_init), (uint32_t)(portable_fini), (uint32_t)(SysTick_Config));		

	HAL_Delay(60 * configTICK_RATE_HZ);
		
	usbdmsc_proc();
	__WFI();	
}

/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief Main function
 */
int original_main(void)
//int main(void)
{
	char ch;
	uint16_t wADCValue = 0;

	uint8_t ret;
	
	/* Init board hardware. */
	/* attach 12 MHz clock to FLEXCOMM0 (debug console) */
	CLOCK_AttachClk(BOARD_DEBUG_UART_CLK_ATTACH);

	BOARD_InitPins();
	BOARD_BootClockHSRUN(96000000);
//	BOARD_BootClockRUN();
	BOARD_InitDebugConsole();
	
	SystemCoreClockUpdate();
	
	SysTick_Config(SystemCoreClock/configTICK_RATE_HZ);
	
  CLOCK_EnableClock(kCLOCK_InputMux);
  CLOCK_EnableClock(kCLOCK_Iocon);
  CLOCK_EnableClock(kCLOCK_Gpio0);
  CLOCK_EnableClock(kCLOCK_Gpio1);
	
	printf("\r\n-------------------------------\r\n\r\n");
	printf("LPC5411x @ %u Hz.\r\n", SystemCoreClock);
	printf("CC: %s\n", COMPILER_NAME);		
	printf("%u Hz, %08X, CM:%d, FPU_USED:%d\n",
		SystemCoreClock, SCB->CPUID,
		__CORTEX_M, __FPU_USED);
	printf("vector: %08X %08X %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(__Vectors), (uint32_t)(&portable_init), (uint32_t)(portable_fini), (uint32_t)(SysTick_Config));		

	led_init();
	key_init();
	adc_init();
	dmic_init();
	ret = spiflash_init();
	printf("spiflash init: %u\n", ret);
	
	pct2075_i2c_init();
	wm8904_i2s_init();
	usbdmsc_init();
	
//	if (f_mount(&g_fileSystem, driverNumberBuffer, 1))
//	{
//			PRINTF("Mount volume failed.\r\n");
//	}
//		
//#if (_FS_RPATH >= 2)
//	if (f_chdrive((char const *)&driverNumberBuffer[0]))
//	{
//		PRINTF("Change drive failed.\r\n");
//		return;
//	}
//#endif	
//	FIL fd;
//	if(f_open(&fd, "4:/readme.txt", FA_READ) )
//	{
//		PRINTF("f_open failed.\r\n");
//		led_off(6);
//	}
//	else
//	{
//		led_on(6);
//	}

	while (0) {				
		user_loop();
	}
}
