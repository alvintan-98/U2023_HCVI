/* exc_sts.h - contains status codes and messages from exception handler
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */

#define EXC_ILL_TM_INT          (EXC_STS + 0x0001)
#define EXC_ILL_TM_INT_M        "illegal tm interrupt (intnl/exc)"  

#define EXC_TM_NMI              (EXC_STS + 0x0002)
#define EXC_TM_NMI_M            "non-maskable tm interrupt (intnl/exc)"    

#define EXC_ILL_VME_INT         (EXC_STS + 0x0003)
#define EXC_ILL_VME_INT_M       "illegal vme interrupt (intnl/exc)"    

#define EXC_ILL_INT             (EXC_STS + 0x0004)
#define EXC_ILL_INT_M           "illegal interrupt (intnl/exc)"    
                          
#define EXC_DMA_ERROR           (EXC_STS + 0x0005)
#define EXC_DMA_ERROR_M         "dma error (intnl/exc)"    

#define EXC_DMA_TIMEOUT         (EXC_STS + 0x0006)
#define EXC_DMA_TIMEOUT_M       "dma timeout (intnl/exc)"    
                          
#define EXC_EBUS_CABLE_INT      (EXC_STS + 0x0007)
#define EXC_EBUS_CABLE_INT_M    "illegal EBUS Cable interrupt (intnl/exc)"

#define EXC_EBUS_TIMEOUT        (EXC_STS + 0x0008)
#define EXC_EBUS_TIMEOUT_M      "illegal EBUS Timeout interrupt (intnl/exc)"

#define EXC_LBIF_GPIB_INT       (EXC_STS + 0x0009)
#define EXC_LBIF_GPIB_INT_M     "illegal System GPIB interrupt (intnl/exc)"
                          
#define EXC_BUS_ARB_ERR         (EXC_STS + 0x000A)
#define EXC_BUS_ARB_ERR_M       "illegal VMEBUS Arb Error interrupt (intnl/exc)"    

#define EXC_LASER_TRIM_TERM     (EXC_STS + 0x000b)
#define EXC_LASER_TRIM_TERM_M   "laser trim terminated (intnl/exc)"    

#define EXC_LASER_STOP          (EXC_STS + 0x000c)
#define EXC_LASER_STOP_M        "laser stop button pushed (intnl/exc)"    

#define EXC_LASER_UNDEF_EVENT   (EXC_STS + 0x000d)
#define EXC_LASER_UNDEF_EVENT_M "laser undefined event recieved (intnl/exc)"    

#define EXC_LASER_BUFF_LOCKED   (EXC_STS + 0x000e)
#define EXC_LASER_BUFF_LOCKED_M  "laser buffer problem check hardware (intnl/exc)"    

