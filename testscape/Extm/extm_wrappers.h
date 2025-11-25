/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * Author: Bob Nardi
 * extm_wrappers.h  --  
 * 
 *******************************************************************************
 */
#ifndef EXTM_WRAPPERS_H
#define EXTM_WRAPPERS_H

#ifdef __cplusplus
      extern "C" {
#endif

#define EXTM_PASS 0
#define EXTM_FAULT 1
    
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
    unsigned int len;
    EXTM_PTR ptr;
    unsigned char data[1];
}EXTM_BUFF;

typedef struct
{
    int (*apdisp)(unsigned short *, unsigned short);
    EXTM_BUFF *(*get_data)();
    void (*data_space)(void);
    void (*init_status)(void);
    void (*init_data_buffer)(void);
}WRAPPER_PTRS;

typedef struct
{
    int (*apdisp)(unsigned short *, unsigned short);
    EXTM_BUFF *(*get_data)();
    void (*data_space)(void);
    void (*init_status)(void);
    void (*init_data_buffer)(void);
}WRAP_PTR;

extern WRAPPER_PTRS* wrapper_init(unsigned short tmid, char *extm_path, char *tester, unsigned int *extm_abort_flag, unsigned short sim);
extern void write_to_tester(char *buff);
extern void read_from_tester(char *buff);

#ifdef __cplusplus
    }
#endif

#endif

