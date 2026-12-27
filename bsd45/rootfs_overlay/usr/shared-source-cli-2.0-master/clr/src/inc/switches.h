

















#define STRESS_HEAP
#define STRESS_THREAD
#define THREAD_DELAY
#define GC_SIZE
#define RETAIN_VM
#define VERIFY_HEAP


#define LOP_FRIENDLY_FRAMES



#define ZAPSTER



#define STUB_DISPATCH




#ifdef _X86_





#endif

#if defined(_X86_)
#define METHOD_PRECODE                          1
#endif




#if defined(_DEBUG) && !defined(DACCESS_COMPILE)
    #define LOGGING
#endif




#define EMIT_FIXUPS


#define USE_INDIRECT_GET_THREAD_APPDOMAIN   1

#if defined(_X86_)
    #define PAGE_SIZE               0x1000
    #define CPU_HAS_FP_SUPPORT      1
    #define USE_UPPER_ADDRESS       0

#elif defined(_PPC_)
    #define PAGE_SIZE               0x1000
    #define CPU_HAS_FP_SUPPORT      1
    #define USE_UPPER_ADDRESS       0

#else
    #error Please add a new #elif clause and define all portability macros for the new platform
#endif

#ifndef OS_PAGE_SIZE
#define OS_PAGE_SIZE PAGE_SIZE
#endif

