/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1989, LTX Corporation, Westwood, MA.
 */

/*
 *  LASER_DEFS.H  ---  header file for laser.
 *  
 *  assumes laser_opcodes.h
 *
 *
 *  Revision History:
 *  
 *  12-11-91    FLB     Modified ASSIGN_DATA_PTR to use .bptr section of new union in
 *                          DEV_ENT's base field.
 *                      Added multiple inclusion protection.
 *                      Changed struct DTAB to LAS_DTAB and added (DEV_ENT *) as
 *                          routine argument because that is the correct prototype.
 *                          Moved definition to laser_fct.ph.
 *  10-23-91    DRE     Added pm_local_drvr to LASER_REG_STR definition
 *                          of laser interface board.
 */

#ifndef LASER_DEFS_H
#define LASER_DEFS_H

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
#define  MAX_VEL            300.0e-3         
#define  CLEAR              0x0000
#define  MEM_SIZE           0x7ff
#define  LASER_TIMEOUT      4000000    
#define  TM_WORD            0x0001
#define  TM_FLOAT           0x0003

/* 
 *  tm status bit defs
 */

#define  INTR               0x0400
#define  NMI                0x0200
#define  ALARM              0x0100

/* 
 *  nmi status bit defs
 */

#define  TRIM_TERM          1
#define  STOP               2
#define  UNDEF_EVENT        3
#define  BUFF_LOCKED        4


/*
 *  handshake bit defs
 */

#define  GIVE_DATA          0x8000
#define  NEED_BUF           0x4000
#define  ADDR_RESET         0x2000
#define  NMI_CLR            0x0080
#define  INTR_CLR           0x0040
#define  RESET_DATA_BUFF    0x0004
#define  RESET_FIFO         0x0002
#define  RESET_VME110       0x0001

#define  BUF_BUSY           0x8000
#define  LAS_REQ_BUF        0x4000
#define  START_LASER        0x0080
#define  DATA_READY         0x0001

#define  ENABLE_EVENTS      0x0080

/*
 *  Laser bit defs
 */


typedef struct
    {
    WORD        tm_status;              /* 00 - w    */
    WORD        laser_int;              /* 02 - w    */
    WORD        vector_rd;              /* 04 - w    */
    WORD        cbus_int_m;             /* 06 - w    */      
    WORD        reset;                  /* 08 - w    */
    WORD        vector_rd_mode;         /* 0a - w    */
    WORD        enb_alarms;             /* 0c - w    */
    WORD        dis_alarms;             /* 0e - w    */
    WORD        clr_alarms;             /* 10 - w    */
    BYTE        pad_1[0x2e];            /* 12        */
    VOLATILE WORD        hs;                     /* 40 - w/r  */
    VOLATILE WORD        pm_event_ctl;           /* 42 - w/r  */
    VOLATILE WORD        event_ram_data;         /* 44 - w/r  */
    VOLATILE WORD        event_ram_addr;         /* 46 - w/r  */
    VOLATILE WORD        event_clk_data;         /* 48 - w/r  */
    VOLATILE WORD        buffer_ram_addr;        /* 4a - w/r  */
    VOLATILE WORD        buffer_ram_data;        /* 4c - w/r  */
    VOLATILE WORD        diagnostic;             /* 4e - w/r  */
    VOLATILE WORD        pm_local_drvr;          /* 50 - w/r  */
    } LASER_REG_STR;


/*
 *  laser read back data buffer
 */



typedef union
    {
    LASER_STATUS        laser_status;
    READ_LASER_ALARMS   laser_alms;
    READ_LASER_STAT     laser_state;
    READ_LASER_OFFSET   laser_offset;
    READ_LASER_POS      laser_pos;
    READ_LASER_TRACK    laser_track;
    LASER_READ_ADR      laser_rd_adr;
    READ_LASER_ENERGY   laser_energy;
    READ_LASER_WAFER    laser_wafer;
    READ_GALVO_LIMITS   laser_galvo_lims;
    READ_STAGE_LIMITS   laser_stage_lims;
    READ_PROBE_PARAM    laser_probe_param;
    READ_FOCUS_DATA     laser_focus_data;
    READ_SML_ALIGN_DATA laser_sml_align_data;   /* array of 5 floats */
    READ_BIG_ALIGN_DATA laser_big_align_data;   /* array of 2000 floats */
    } READ_BACK_DATA;



typedef struct
    {
    LWORD           size;
    READ_BACK_DATA  data;
    } LASER_DATA_BUF;

/*
 *  Copy of EEPROM data read out of laser BOOTROM during initialization.
 *
 *  The format for the manuf_date field is:
 *      Bits 15-9       year - 1980
 *      Bits 8-5        month ( 1..12 )
 *      Bits 4-0        day   ( 1..31 )
 */ 

typedef struct
    {
    WORD            board_id;             /* binary 85 or 100 */
    WORD            board_rev_lvl;
    LWORD           board_serial_num;
    BYTE            board_var_num;
    BYTE            tc_checksum;
    WORD            store_count;
    LWORD           transmittal_num;
    WORD            manuf_date;           /* when BOOTROM was built */
    LWORD           spare;
    LWORD           ltx_error_code;
    WORD            last_error_date;
    BYTE            software_version;     /* BOOTROM version */
    BYTE            software_revision;    /* BOOTROM revision */
    BYTE            rework_center;
    BYTE            eeprom_checksum;
    } LASER_EEPROM;

/*
 *  laser shadow data space
 */                               


typedef struct
    {
    WORD            tm_status;       
    WORD            laser_int;       
    WORD            vector_rd;       
    WORD            cbus_int_m;      
    WORD            reset;           
    WORD            vector_rd_mode;  
    WORD            enb_alarms;      
    WORD            dis_alarms;      
    WORD            clr_alarms;      
    LASER_DATA_BUF  read_data_buf;
    WORD            laser_type;           /* LX85_TYPE or LX100_TYPE */
    LASER_EEPROM    eeprom_data;
    LASER_DIAG_ID   diag_id_ap;           /* reserve space for a LASER_DIAG_ID AP */
    LASER_DIAG_DNLD diag_dnld_ap;         /* reserve space for a LASER_DIAG_DNLD AP */
    LASER_INIT      init_ap;              /* reserve space for a LASER_INIT AP */
    LASER_DIAG_LOAD diag_load;            /* reserve space for a LASER_DIAG_LOAD */
    } LASER_DATA_SPACE;    

/*  
 *  Laser Macros
 */             

#define GET_FLOAT(flt,port)                     \
        {                                       \
        FAST    WORD    *dp;                    \
        dp      = (WORD *)&(flt);               \
        *dp++   = *(WORD *)(port);              \
        *dp     = *(WORD *)(port);              \
        }

#define ASSIGN_DATA_PTR()       (data = (LASER_REG_STR *)( dev->base.bptr ))
#define RESET_BUFFER()          (data->hs = RESET_DATA_BUFF)


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* LASER_DEFS_H */

