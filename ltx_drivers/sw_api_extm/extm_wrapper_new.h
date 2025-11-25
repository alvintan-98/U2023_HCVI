/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * extm_wrapper_new.h -- Header file for EXTM
 *
 *
 *
 * Revision history:
 *
 *
 * 2001-08-10   duan    created
 *******************************************************************************
 */

 
#ifndef EXTM_WRAPPERS_NEW_H
#define EXTM_WRAPPERS_NEW_H

#ifdef __cplusplus
      extern "C" {
#endif

#define EXTM_PASS 0
#define EXTM_FAULT 1

class OP_BUS;
class STI_BUS;
    
typedef union
{
    unsigned char * c;
    unsigned short * w;
    unsigned int * l;
    float * f;
    double * d;
}EXTM_PTR;

typedef struct
{
    int (*apdisp)(unsigned short *);
    unsigned int *(*get_data)();
    void (*data_space)(void);
    void (*init_status)(void);
    void (*init_data_buffer)(void);
}WRAPPER_PTRS;

typedef struct
{
#define EXTM_USEABLE_FUNC_STAR
#include "extm_useable_func.h"
}EXTM_USEABLE_FUNC_PTRS;

extern WRAPPER_PTRS* wrapper_init(unsigned short tmid, char *extm_path, char *tester, unsigned short sim, OP_BUS *gpib_bus, EXTM_USEABLE_FUNC_PTRS *func_ptrs, STI_BUS *sti_bus);
extern void write_to_tester(char *buff);
extern void read_from_tester(char *buff);

#ifdef __cplusplus
    }
#endif

#endif

