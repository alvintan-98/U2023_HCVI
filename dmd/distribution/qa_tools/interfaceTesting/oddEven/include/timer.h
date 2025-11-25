#ifndef __DMDCPUTIMER_H__
#define __DMDCPUTIMER_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <time.h>



#define CPU_INFO_FILE      "/proc/cpuinfo"

// assembly code instruction Macro to get the cpu tick count

#define GET_CPU_CNT(X)  x = CpuTickTime::readCpuClockCount();  // 32_to_64_porting
//#define GET_CPU_CNT(X) __asm__ volatile (".byte 0xf, 0x31" : "=A" (X))

// Macro reads cpu frequency of host machine from /proc/cpuinfo

#define GET_CPU_MHZ(FREQ)                                               \
{                                                                       \
    FREQ = -1;                                                          \
    double cpuMhz;                                                      \
    FILE *f;                                                            \
    char buffer[1024],*c;                                               \
    if (!(f=fopen(CPU_INFO_FILE,"r")))                                  \
    {                                                                   \
       printf("\nERROR: cannot open file %s\n", CPU_INFO_FILE);         \
    }                                                                   \
    while (!feof(f))                                                    \
    {                                                                   \
       c = fgets(buffer,1024,f);                                        \
       if (strncmp(buffer,"cpu MHz",7) == 0)                            \
       {                                                                \
           while (*c != ':')                                            \
              c++;                                                      \
           while (!isdigit(*c))                                         \
              c++;                                                      \
           cpuMhz = atof(c);                                            \
           if (cpuMhz < 1)                                              \
           {                                                            \
              printf("\nERROR: cannot determine cpu frequency\n");      \
           }                                                            \
           else                                                         \
           {                                                            \
              FREQ = cpuMhz / 1000.0;                                   \
	       }                                                        \
           break;                                                       \
       }                                                                \
    }                                                                   \
    fclose(f);                                                          \
} 

// Macro returns time in NS

#define CPU_CNT_TO_NS( NS, FREQ, CNT)                                   \
{                                                                       \
   NS = (unsigned long long) ((long double)CNT / FREQ);                 \
}

#endif

// timer.h

#ifndef __TIMER_H_
#define __TIMER_H_

#include <sys/time.h>
#include <stdlib.h>


#define TIMER_ARRAY (100)
#define ON 1
#define OFF 0

#if 0

// user must include the variables below in the user_main() function
// in the global space before user_main()

int TimerMode;	                // set this to ON or OFF in your main() function
static double cpuFreqStatic;    // this variable holds the cpu frequency
double cpuFreq;
unsigned long long cpuCnt;
unsigned long long startCnt [TIMER_ARRAY];
unsigned long long stopCnt;
unsigned long long elapsedCnt;
unsigned long long elapsedTime;

// the Macro call below must be inserted in the user_main() function before the timer Macros
// only needs to be called once...

GET_CPU_MHZ(cpuFreq);

#endif

// timer variables
// must declare these non-extern in the file with user_main() - see above... 

extern int TimerMode;	// set this to ON or OFF in your main() function
extern double cpuFreq;
extern unsigned long long cpuCnt;
extern unsigned long long startCnt [TIMER_ARRAY];
extern unsigned long long stopCnt;
extern unsigned long long elapsedCnt;
extern unsigned long long elapsedTime;

#define FUNC_TIMER_ON	1

#define START_FUNC_TIMER(index) 									\
            if (TimerMode == ON) {                  							\
			    GET_CPU_CNT (cpuCnt);		        				\
                startCnt[index] = cpuCnt;	        						\
            }
		
#define STOP_FUNC_TIMER(func,index) 			    						\
            if (TimerMode == ON) {                  							\
                GET_CPU_CNT (cpuCnt);		        						\
			    stopCnt = cpuCnt;		            					\
                elapsedCnt = stopCnt - startCnt[index];                                     		\
                CPU_CNT_TO_NS (elapsedTime, cpuFreq, elapsedCnt);                           		\
                if (elapsedTime < 1000) {                                                		\
                    printf ("\nFunc: %s\tElapsed Time = %lldns\n", func, elapsedTime);      		\
                }                                                                           		\
                else if (elapsedTime < 1000000){                                                	\
                    printf ("\nFunc: %s\tElapsed Time = %lldus\n", func, elapsedTime/1000); 		\
                }                                                                           		\
                else {                                                					\
                    printf ("\nFunc: %s\tElapsed Time = %lldms\n", func, elapsedTime/1000000); 		\
                }											\
            }
                
#define STOP_FUNC_TIMER_AVG(func,index,iterations) 							\
            if (TimerMode == ON) {                  							\
                GET_CPU_CNT (cpuCnt);		        						\
			    stopCnt = cpuCnt;		            					\
                elapsedCnt = stopCnt - startCnt[index];                                                 \
                CPU_CNT_TO_NS (elapsedTime, cpuFreq, elapsedCnt);                                       \
                if (elapsedTime < 1000) {                                                            	\
                    printf ("\nFunc: %s\tElapsed Time = %lldns\n", func, elapsedTime/iterations);       \
                }                                                                                       \
                else if (elapsedTime < 1000000){                                                	\
                    printf ("\nFunc: %s\tElapsed Time = %lldus\n", func, 				\
                    					(elapsedTime/1000)/iterations);			\
                }											\
                else {                                                                                  \
                    printf ("\nFunc: %s\tElapsed Time = %lldms\n", func, 				\
                    					(elapsedTime/1000000)/iterations);		\
                }                                                                                       \
            }            
#endif
