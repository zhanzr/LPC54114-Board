/*
* Copyright (c) 2015-2016, Freescale Semiconductor, Inc.
* All rights reserved.
*
* Redistribution and use in source and binary forms, with or without modification,
* are permitted provided that the following conditions are met:
*
* o Redistributions of source code must retain the above copyright notice, this list
*   of conditions and the following disclaimer.
*
* o Redistributions in binary form must reproduce the above copyright notice, this
*   list of conditions and the following disclaimer in the documentation and/or
*   other materials provided with the distribution.
*
* o Neither the name of Freescale Semiconductor, Inc. nor the names of its
*   contributors may be used to endorse or promote products derived from this
*   software without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
* ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
* WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
* DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
* ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
* (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
* LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
* (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
* SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include "fsl_common.h"
#include "fsl_debug_console.h"

#ifndef NDEBUG
#if (defined(__CC_ARM)) || (defined(__ICCARM__))
void __aeabi_assert(const char *failedExpr, const char *file, int line)
{
    PRINTF("ASSERT ERROR \" %s \": file \"%s\" Line \"%d\" \n", failedExpr, file, line);
    for (;;)
    {
        __asm("bkpt #0");
    }
}
#elif(defined(__GNUC__))
void __assert_func(const char *file, int line, const char *func, const char *failedExpr)
{
    PRINTF("ASSERT ERROR \" %s \": file \"%s\" Line \"%d\" function name \"%s\" \n", failedExpr, file, line, func);
    for (;;)
    {
        __asm("bkpt #0");
    }
}
#endif /* (defined(__CC_ARM)) ||  (defined (__ICCARM__)) */
#endif /* NDEBUG */

#include <stdint.h>

// 假设这些类型已在其他地方定义
// typedef int IRQn_Type;

void InstallIRQHandler(IRQn_Type irq, uint32_t irqHandler)
{
#if defined(USE_RAM_VECT_TAB)
    // ============================================================
    // 1. 正常情况：RAM向量表已启用
    // ============================================================

    // --- 外部符号声明（根据你的编译器选择）---
    #if defined(__CC_ARM) || defined(__ARMCC_VERSION)
        // ARM Compiler 5/6
        extern uint32_t Image$$VECTOR_ROM$$Base[];
        extern uint32_t Image$$VECTOR_RAM$$Base[];
        extern uint32_t Image$$RW_IRAM1$$Base[];  // 使用你Scatter中的RW_IRAM1区域

        #define __VECTOR_TABLE Image$$VECTOR_ROM$$Base
        #define __VECTOR_RAM Image$$VECTOR_RAM$$Base
        #define __RAM_VECTOR_TABLE_SIZE (((uint32_t)Image$$RW_IRAM1$$Base - (uint32_t)Image$$VECTOR_RAM$$Base))
    #elif defined(__ICCARM__)
        // IAR 编译器
        extern uint32_t __RAM_VECTOR_TABLE_SIZE[];
        extern uint32_t __VECTOR_TABLE[];
        extern uint32_t __VECTOR_RAM[];
        #define __RAM_VECTOR_TABLE_SIZE ((uint32_t)__RAM_VECTOR_TABLE_SIZE)
    #elif defined(__GNUC__) || defined(__clang__)
        // GCC / ARMCLANG
        extern uint32_t Image$$VECTOR_ROM$$Base[];
        extern uint32_t Image$$VECTOR_RAM$$Base[];
        extern uint32_t Image$$RW_IRAM1$$Base[];

        #define __VECTOR_TABLE Image$$VECTOR_ROM$$Base
        #define __VECTOR_RAM Image$$VECTOR_RAM$$Base
        #define __RAM_VECTOR_TABLE_SIZE (((uint32_t)Image$$RW_IRAM1$$Base - (uint32_t)Image$$VECTOR_RAM$$Base))
    #else
        #error "Unsupported compiler"
    #endif

    // --- 核心功能实现 ---
    uint32_t n;

    __disable_irq();

    if (SCB->VTOR != (uint32_t)__VECTOR_RAM)
    {
        // 将向量表从 ROM 复制到 RAM
        for (n = 0; n < ((uint32_t)__RAM_VECTOR_TABLE_SIZE) / sizeof(uint32_t); n++)
        {
            __VECTOR_RAM[n] = __VECTOR_TABLE[n];
        }
        // 将 VTOR 指向 RAM 中的向量表
        SCB->VTOR = (uint32_t)__VECTOR_RAM;
    }

    // 在 RAM 向量表中安装中断处理函数
    __VECTOR_RAM[irq + 16] = irqHandler;

    __enable_irq();

#else /* !defined(USE_RAM_VECT_TAB) */
    // ============================================================
    // 2. 回退情况：RAM向量表未启用，仅生成警告
    // ============================================================

    // 使用 #warning 预处理器指令，在编译时生成警告
    // 注意：某些编译器可能需要特定的编译选项才能显示 #warning
    #warning "USE_RAM_VECT_TAB is not defined. InstallIRQHandler() will do nothing."

    // 函数体为空，不做任何事情

#endif /* defined(USE_RAM_VECT_TAB) */
}

#ifndef CPU_QN908X
#if (defined(FSL_FEATURE_SOC_SYSCON_COUNT) && (FSL_FEATURE_SOC_SYSCON_COUNT > 0))

void EnableDeepSleepIRQ(IRQn_Type interrupt)
{
    uint32_t index = 0;
    uint32_t intNumber = (uint32_t)interrupt;
    while (intNumber >= 32u)
    {
        index++;
        intNumber -= 32u;
    }

    SYSCON->STARTERSET[index] = 1u << intNumber;
    EnableIRQ(interrupt); /* also enable interrupt at NVIC */
}

void DisableDeepSleepIRQ(IRQn_Type interrupt)
{
    uint32_t index = 0;
    uint32_t intNumber = (uint32_t)interrupt;
    while (intNumber >= 32u)
    {
        index++;
        intNumber -= 32u;
    }

    DisableIRQ(interrupt); /* also disable interrupt at NVIC */
    SYSCON->STARTERCLR[index] = 1u << intNumber;
}
#endif /* FSL_FEATURE_SOC_SYSCON_COUNT */
#else
void EnableDeepSleepIRQ(IRQn_Type interrupt)
{
    uint32_t index = 0;
    uint32_t intNumber = (uint32_t)interrupt;
    while (intNumber >= 32u)
    {
        index++;
        intNumber -= 32u;
    }

    /*   SYSCON->STARTERSET[index] = 1u << intNumber; */
    EnableIRQ(interrupt); /* also enable interrupt at NVIC */
}

void DisableDeepSleepIRQ(IRQn_Type interrupt)
{
    uint32_t index = 0;
    uint32_t intNumber = (uint32_t)interrupt;
    while (intNumber >= 32u)
    {
        index++;
        intNumber -= 32u;
    }

    DisableIRQ(interrupt); /* also disable interrupt at NVIC */
                           /*   SYSCON->STARTERCLR[index] = 1u << intNumber; */
}
#endif /*CPU_QN908X */
