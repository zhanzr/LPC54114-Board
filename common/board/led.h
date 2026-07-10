#ifndef _LED_H_
#define _LED_H_

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

#include "clock_config.h"
#include "fsl_common.h"
#include "fsl_gpio.h"

void LED_RED_INIT(void);
void LED_RED_ON(void);
void LED_RED_OFF(void);
void LED_RED_TOGGLE(void);
void LED_GREEN_INIT(void);
void LED_GREEN_ON(void);
void LED_GREEN_OFF(void);
void LED_GREEN_TOGGLE(void);
void LED_BLUE_INIT(void);
void LED_BLUE_ON(void);
void LED_BLUE_OFF(void);
void LED_BLUE_TOGGLE(void);


#if defined(__cplusplus)
}
#endif /* __cplusplus */

#endif /* _LED_H_ */
