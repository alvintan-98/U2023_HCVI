/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * sti_bus.h -- Header file for access to STI bus
 *
 *
 *
 * Revision history:
 *
 *
 * 2002-04-08   dlr    created
 *******************************************************************************
 */



#ifndef STI_BUS_H
#define STI_BUS_H

#ifdef __cplusplus
      extern "C" {
#endif
          
 /* Sti Control Functions*/ 

typedef struct
{
    int  (*SbiOpen)(); 
    int  (*SbiClose)(); 
    int  (*OemTesterPresent)(); 
}STEP_BUS_CONTROL;   

  /* Sti Bus Functions*/ 
 
 typedef struct
 {      
    
     /* New API STUFF  Version 1.6 CX */
    unsigned int (*WriteBoxRegister)(unsigned short box,  unsigned short module, unsigned short offset,  unsigned short data);
    unsigned int (*ReadBoxRegister) (unsigned short box,  unsigned short module, unsigned short offset,  unsigned short *data);
    unsigned int (*WriteRegister)(unsigned short slot, unsigned short offset,  unsigned short data);
    unsigned int (*ReadRegister) (unsigned short slot, unsigned short offset,  unsigned short *data, bool doPreRead );
    unsigned int (*WriteBlock)   (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data, unsigned short inc);
    unsigned int (*ReadBlock)    (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data);
    unsigned int (*SetBits)      (unsigned short slot, unsigned short offset,  unsigned short data);
    unsigned int (*ClearBits)    (unsigned short slot, unsigned short offset,  unsigned short data);
    unsigned int (*WriteDutBusRegister)(unsigned short offset,  unsigned short data);
    unsigned int (*ReadDutBusRegister) (unsigned short offset,  unsigned short *data, bool doPreRead );
 }STI_BUS_PTRS;  


#ifdef __cplusplus
    }
#endif

#endif

