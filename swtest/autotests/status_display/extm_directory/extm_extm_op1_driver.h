/************************************************************************************/
/* Copyright 2001-2010 LTX Corporation, Westwood, MA USA                            */
/*                                                                                  */
/* extm_extm_op1_driver.h                                                           */
/*                                                                                  */
/* Header file for the example EXTM driver "extm_op1"                               */
/*                                                                                  */
/* Revision history:                                                                */
/*                                                                                  */
/* 2001-12-02 Shah Alam Created                                                     */
/************************************************************************************/
#ifndef EXTM_EXTM_OP1_DRIVER_H
#define EXTM_EXTM_OP1_DRIVER_H



/*Need to make sure if can handle status page*/
#define EXTM_OP1_BUFF_SIZE 32000 
#define EXTM_OP1_MAX_CHANS 16

#define FALSE 0
#define TRUE 1

#define EXTM_OP1_FIRST_OPCODE 5000

#define EXTM_OP1_CONN_LOCAL              EXTM_OP1_FIRST_OPCODE
#define EXTM_OP1_CONN_REMOTE             EXTM_OP1_CONN_LOCAL+1
#define EXTM_OP1_CONN_VM                 EXTM_OP1_CONN_REMOTE+1
#define EXTM_OP1_CONN_MODULATION         EXTM_OP1_CONN_VM+1

#define EXTM_OP1_SETV                    EXTM_OP1_FIRST_OPCODE+100
#define EXTM_OP1_SETI                    EXTM_OP1_SETV+1
#define EXTM_OP1_SETCBITS                    EXTM_OP1_SETI+1

#define EXTM_OP1_MEASV                    EXTM_OP1_FIRST_OPCODE+200
#define EXTM_OP1_MEASI                    EXTM_OP1_MEASV+1
#define EXTM_OP1_MEASV_DIFF               EXTM_OP1_MEASI+1

#define EXTM_OP1_DISCONN_OUTPUT           EXTM_OP1_FIRST_OPCODE+300
#define EXTM_OP1_DISCONN_MODULATION       EXTM_OP1_DISCONN_OUTPUT+1
#define EXTM_OP1_GATE_ON                  EXTM_OP1_DISCONN_MODULATION+1
#define EXTM_OP1_GATE_OFF                 EXTM_OP1_GATE_ON+1
#define EXTM_OP1_OPEN                     EXTM_OP1_GATE_OFF+1
#define EXTM_OP1_CLOSE                    EXTM_OP1_OPEN+1
#define EXTM_OP1_SET_REGISTER             EXTM_OP1_CLOSE+1
#define EXTM_OP1_READ_REGISTER            EXTM_OP1_SET_REGISTER+1

/* CONNECT FLAGS */
#define EXTM_OP1_CONN_INVERT             0x1
#define EXTM_OP1_CONN_ANALOG_BUS         0x2
#define EXTM_OP1_CONN_HOTSWITCH          0x4

/* SET FLAGS */
#define EXTM_OP1_SET_LARGECAP       0x1



typedef enum{
  EXTM_OP1_LOBAND,
  EXTM_OP1_HIBAND,
}EXTM_OP1_CONTROL_MODE;



typedef struct
{
    unsigned short slot;
    unsigned short pin;
    int present;
}EXTM_OP1_MAP;


typedef struct
{
    int pin;
    unsigned short connection;
    unsigned long connection_flag;
    unsigned short modulation;
    unsigned long modulation_flag;
    unsigned short gate;
    unsigned short mode;
    unsigned long mode_flag;
    float force;
    float force_max;
    int meas_type;
    float last_meas;
    int last_average;
    float last_sample;
    float clamp_max;
    float clamp_min;
}EXTM_OP1_STATUS;

extern EXTM_OP1_STATUS extm_op1_status[EXTM_OP1_MAX_CHANS];

#endif
