/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1989, LTX Corporation, Westwood, MA.
 *
 *
 *  LASER_STATUS_PAGE.H  ---  header file for laser.
 *
 *  Revision History:
 *
 *      30-Mar-94 alski Added ALIGN_WORD to structs.
 *      14-Aug-91  DRE  Modified status structures to accomodate addition
 *                      of LX100 laser.
 *      89/11/06 ajb -  cut status struct into four pieces
 */



typedef struct
    {
    FLOAT       position[3] ALIGN_WORD;        /*  laser position (x,y,z) */
    FLOAT       beam_vel[3] ALIGN_WORD;        /*  beam velicity  (x,y,z) */
    FLOAT       trim_vel[3] ALIGN_WORD;        /*  trim velicity  (x,y,z) */
    WORD        galvo_st[3] ALIGN_WORD;        /*  galvo status   (x,y,z) */
    FLOAT       pos_limit[3] ALIGN_WORD;       /*  positive limit (x,y,z) */
    FLOAT       neg_limit[3] ALIGN_WORD;       /*  negative limit (x,y,z) */
    FLOAT       offset[3] ALIGN_WORD;          /*  offset value   (x,y,z) */
    } LASER_BEAM_85_STATUS;





typedef struct
    {
    WORD        trim_term_on ALIGN_WORD;       /*  trim terminated on  */
    WORD        limit_crossing ALIGN_WORD;     /*  lim crossing cond   */
    WORD        alert_cond;                    /*  alert conditions    */
    } LASER_COND_STATUS;





typedef struct
    {
    FLOAT       q_rate ALIGN_WORD;             /*  current q rate      */
    FLOAT       bite_size ALIGN_WORD;          /*  current bite size   */
    WORD        laser_mode ALIGN_WORD;         /*  laser mode and gate */
    FLOAT       pump_pwr ALIGN_WORD;           /*  pump power          */
    FLOAT       laser_eng ALIGN_WORD;          /*  laser energy        */
    FLOAT       laser_temp ALIGN_WORD;         /*  laser temp          */
    } LASER_DATA_85_STATUS;





typedef struct
    {
    INT         x_track_position ALIGN_WORD;   /*  x trackball position*/
    INT         y_track_position ALIGN_WORD;   /*  y trackball position*/
    WORD        man_func_buttons ALIGN_WORD;   /*  manual functions    */
    } LASER_MANUAL_85_STATUS;





typedef struct
    {
    FLOAT       position[2] ALIGN_WORD;        /*  laser position (x,y)       */
    FLOAT       beam_vel[2] ALIGN_WORD;        /*  beam velicity  (x,y)       */
    FLOAT       trim_vel[2] ALIGN_WORD;        /*  trim velicity  (x,y)       */
    FLOAT       galvo_pos[2] ALIGN_WORD;       /*  galvo position (x,y)       */
    FLOAT       stage_pos[2] ALIGN_WORD;       /*  stage position (x,y)       */
    FLOAT       glv_pos_lim[2] ALIGN_WORD;     /*  galvo positive limit (x,y) */
    FLOAT       glv_neg_lim[2] ALIGN_WORD;     /*  galvo negative limit (x,y) */
    FLOAT       stg_pos_lim[2] ALIGN_WORD;     /*  stage positive limit (x,y) */
    FLOAT       stg_neg_lim[2] ALIGN_WORD;     /*  stage negative limit (x,y) */
    FLOAT       offset[2] ALIGN_WORD;          /*  offset value   (x,y)       */
    } LASER_BEAM_100_STATUS;





typedef struct
    {
    FLOAT       q_rate ALIGN_WORD;             /*  current q rate      */
    FLOAT       bite_size ALIGN_WORD;          /*  current bite size   */
    WORD        laser_mode ALIGN_WORD;         /*  laser mode and gate */
    FLOAT       laser_eng ALIGN_WORD;          /*  laser energy        */
    } LASER_DATA_100_STATUS;





typedef struct
    {
    INT         die_pos_x ALIGN_WORD;          /*  X die position      */
    INT         die_pos_y ALIGN_WORD;          /*  Y die position      */
    INT         die_offset_x ALIGN_WORD;       /*  X die offset        */
    INT         die_offset_y ALIGN_WORD;       /*  Y die offset        */
    FLOAT       z_stage_pos ALIGN_WORD;        /*  Z stage position    */
    WORD        edge_sense ALIGN_WORD;         /*  edge sense status   */
    FLOAT       theta_pos ALIGN_WORD;          /*  theta position      */
    FLOAT       theta_offset ALIGN_WORD;       /*  theta offset        */
    FLOAT       chuck_temp ALIGN_WORD;         /*  wafer chuck temp    */
    } LASER_WAFER_100_STATUS;



typedef union
    {
    LASER_BEAM_85_STATUS    laser_beam_85_stat;
    LASER_COND_STATUS       laser_cond_stat;
    LASER_DATA_85_STATUS    laser_data_85_stat;
    LASER_MANUAL_85_STATUS  laser_manual_85_stat;
    LASER_BEAM_100_STATUS   laser_beam_100_stat;
    LASER_DATA_100_STATUS   laser_data_100_stat;
    LASER_WAFER_100_STATUS  laser_wafer_100_stat;
    } LASER_STATUS;             

/* Table ID codes */
#define TID_LASER_BEAM_85_STATUS    0
#define TID_LASER_COND_STATUS       1
#define TID_LASER_DATA_85_STATUS    2
#define TID_LASER_MANUAL_85_STATUS  3
#define TID_LASER_BEAM_100_STATUS   4
#define TID_LASER_DATA_100_STATUS   5
#define TID_LASER_WAFER_100_STATUS  6

/* Bit Maps for LASER_COND_STATUS:alert_cond */
#define LASER_COND_INTERLOCK_BIT    0x0010
#define LASER_COND_ILLUM_LAMP_BIT   0x0008
#define LASER_COND_GALVO_X_BIT      0x0004
#define LASER_COND_GALVO_Y_BIT      0x0002
#define LASER_COND_COLLIMINATOR_BIT 0x0001

/* Bit Maps for LASER_DATA_STATUS:laser_mode */
#define LASER_DATA_MODE_BIT         0x0004
#define LASER_DATA_GATE_BIT         0x0002
#define LASER_DATA_STATUS_BIT       0x0001

/* Bit Maps for LASER_MANUAL_STATUS:man_func_buttons */
#define LASER_MANUAL_LASER_ON_BIT   0x0100
#define LASER_MANUAL_SOFT_KEY1_BIT  0x0080
#define LASER_MANUAL_SOFT_KEY2_BIT  0x0040
#define LASER_MANUAL_SOFT_KEY3_BIT  0x0020
#define LASER_MANUAL_SOFT_KEY4_BIT  0x0010
#define LASER_MANUAL_PROCEED_BIT    0x0008
#define LASER_MANUAL_LOAD_POS_BIT   0x0004
#define LASER_MANUAL_EXIT_BIT       0x0002
#define LASER_MANUAL_FOOT_PED_BIT   0x0001

