/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, 1987, LTX Corporation
 *
 *
 * UTM_STATUS_PAGE.H -- defines for the User TM driver
 *
 *  Revision History:
 *  
 *  10-Mar-92   FLB     Moved UTM_ST_HW_REG, UTM_ST_TM_VAR and UTM_STATE to new
 *                          file utm_private.h since they need not be public to
 *                          the status page and other definitions not needed by 
 *                          UTM_STATE are there.
 *  14-Oct-88   BLK     created.
 */




/*
 *  Status page constants
 */                      

#define UTM_USER_1       0X00
#define UTM_USER_2       0X01
#define UTM_USER_3       0X02
#define UTM_TIMER        0X03
#define UTM_EVENT        0X04
#define UTM_OFFSET       0X01
#define UTM_TRUE         0X01
#define UTM_FALSE        0X00
#define UTM_INVALID      0xff
#define UTM_UNDEF_TIMER  0x03


/*-------------------------------------------------------*/
/*------------ Hardware register structures -------------*/
/*-------------------------------------------------------*/

typedef struct              
    {
    WORD        type;           /* hw register type      */
    UTM_DATA    shdw_reg;       /* shadow register value */
    PTR         address;        /* hw register address   */
    }UTM_HW_REG1;
            
/*-------------------------------------------------------*/
/*-------------- TM variables structures ----------------*/
/*-------------------------------------------------------*/

typedef struct
    {
    WORD        type;           /* tm variable type      */
    UTM_DATA    value;          /* tm variable value     */
    }UTM_TM_VAR;

/*-------------------------------------------------------*/
/*------------ UTM Timer status structures --------------*/
/*-------------------------------------------------------*/

/*
 * Define mode types for status page.
 */                        

#define UTM_TMR_INTERVAL_MODE   0x00
#define UTM_TMR_INTERRUPT_MODE  0x01
#define UTM_TMR_WATCHDOG_MODE   0x02

             
#define UTM_TMR_CLK             0x00
#define UTM_TMR_TIN             0x01

typedef struct
    {
    WORD    mode;
    WORD    running;
    FLOAT   tmr_val;
    FLOAT   tim_out_dur;
    WORD    clk_inp;
    FLOAT   clk_freq;
    WORD    no_int;
    }UTM_TMR_STS;

/*-------------------------------------------------------*/
/*------------ UTM Config data state structures ---------*/
/*-------------------------------------------------------*/

typedef struct
    {
    WORD    hw_reg_tbl_sz;
    WORD    tm_var_tbl_sz;
    WORD    proc_tbl_sz;
    WORD    proc_spc_allo;
    WORD    proc_spc_lft;
    }UTM_CONF_STS;

/*-------------------------------------------------------*/
/*------------ UTM stored state structures --------------*/
/*-------------------------------------------------------*/

typedef struct
    {
    WORD   st_load_proc;
    WORD   tm_var_ls_sz;
    }UTM_ST_STS;

/*-------------------------------------------------------*/
/*---------- UTM interrupt status structures ------------*/
/*-------------------------------------------------------*/

typedef struct     
    {
    WORD    enable[5];
    WORD    st_stmts[5];
    }UTM_INT_STS;

/*-------------------------------------------------------*/
/*------------ UTM status page structures ---------------*/
/*-------------------------------------------------------*/

typedef struct     
    {
    UTM_INT_STS     int_sts;
    UTM_TMR_STS     timer_sts;
    UTM_CONF_STS    conf_sts;
    UTM_ST_STS      state_sts;
    }UTM_STAT;

