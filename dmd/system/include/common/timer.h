#ifndef __DMDCPUTIMER_H__
#define __DMDCPUTIMER_H__




#define CPU_INFO_FILE      "/proc/cpuinfo"

// assembly code instruction Macro to get the cpu tick count

#define GET_CPU_CNT(X) X = LTXC::Cosmos::CpuTickTime::readCpuClockCount();  // 32_to_64_porting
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



#define TIMER_ARRAY (100)
#define TIMER_ON 1
#define TIMER_OFF 0
#define ON TIMER_ON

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
            if (TimerMode == TIMER_ON) {                  							\
			    GET_CPU_CNT (cpuCnt);		        				\
                startCnt[index] = cpuCnt;	        						\
            }
		
#define STOP_FUNC_TIMER(func,index) 			    						\
            if (TimerMode == TIMER_ON) {                  							\
                GET_CPU_CNT (cpuCnt);		        						\
			    stopCnt = cpuCnt;		            					\
                elapsedCnt = stopCnt - startCnt[index];                                     		\
                CPU_CNT_TO_NS (elapsedTime, cpuFreq, elapsedCnt);                           		\
                if (elapsedTime < 1000) {                                                		\
                    cout << "\nQA_PT Func: " << func;      							\
                    cout << "  Elapsed Time = " << elapsedTime << "ns" << endl;      				\
                }                                                                           		\
                else if (elapsedTime < 1000000){                                                	\
                    cout << "\nQA_PT Func: " << func;      							\
                    cout << "  Elapsed Time = " << elapsedTime/1000 <<"us"<< endl;      				\
                }                                                                           		\
                else {                                                					\
                    cout << "\nQA_PT Func: " << func;      							\
                    cout << "  Elapsed Time = " << elapsedTime/1000000 << "ms" << endl;      				\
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
