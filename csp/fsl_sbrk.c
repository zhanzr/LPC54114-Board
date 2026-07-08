#include <errno.h>
#include <stdint.h>
#include <stdio.h>

#ifndef _CADDR_T_DEFINED
#define _CADDR_T_DEFINED
typedef char *caddr_t;
#endif

#if defined(__clang__) || defined(__GNUC__)

// ARM_LIB_HEAP ?????
// ?????????? scatter ??????
extern uint32_t Image$$ARM_LIB_HEAP$$Base;
extern uint32_t Image$$ARM_LIB_HEAP$$Limit;

caddr_t _sbrk(int incr)
{
    static char *heap_end = NULL;
    char *prev_heap_end;
    
    // ?? ARM_LIB_HEAP ???????
    char *heap_start = (char*)&Image$$ARM_LIB_HEAP$$Base;
    char *heap_limit = (char*)&Image$$ARM_LIB_HEAP$$Limit;

    if (heap_end == NULL) {
        heap_end = heap_start;
    }

    prev_heap_end = heap_end;

    // ?????????
    if (heap_end + incr > heap_limit) {
        errno = ENOMEM;
        return (caddr_t)-1;
    }

    heap_end += incr;
    return (caddr_t)prev_heap_end;
}

#endif /* __clang__ || __GNUC__ */
