/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, 1987, LTX Corporation
 *
 *
 * UTM.H -- defines for the User TM driver
 *
 *  Assumes include/tm_util.h
 *
 *  Revision:   ??/??/??    JFS     created.
 *              14-Jul-87   DB      move opcodes to utm_fcttab.h
 *              29-Jul-87   JEZ     generic driver modifications.
 *              15-Dec-87   JEZ     updated interrupt constants
 *              28-Dec-87   JEZ     added tm_var and hw reg.
 *              04-Feb-88   JEZ     added stored states.
 *              31-Mar-88   BLK     added two new constants 
 *              15-Apr-88   BLK     added staus page structures 
 *              20-Apr-88   BLK     broke utm.h into two seperate files UTM.H includes 
 *                                  all structures used by the UTM and UTM_MACRO.h which
 *                                  includes all defines and macros.
 *              25-May-88   JEZ     added timer mode and clk input defines.
 *              17-Oct-88   BLK     Broke file into two seperate files UTM.H includes 
 *                                  structures used by the UTM and UTM_STATUS_PAGE.H 
 *                                  includes all status page related info.
 *              11-09-94    Ken     Changed bool to bool_val in struct
 */

/*-------------------------------------------------------*/
/*-------------- INTERNAL UTM DATA TYPES ----------------*/
/*-------------------------------------------------------*/

typedef union
    {
    LWORD   wd;      /* data in lsw */
    LWORD   lwd;
    FLOAT   flt;
    INT     integ;
    LWORD   bool_val;    /* data in lsw */
    }UTM_DATA;     

/*
 * Define data types for compiler.
 */                        

#define UTM_UNDEFINED    0x00      
#define UTM_WORD         0x01
#define UTM_LWORD        0x02
#define UTM_FLOAT        0x03   /* valid for tm vars only */
#define UTM_INTEGER      0x04   /* valid for tm vars only */
#define UTM_BOOLEAN      0x05   /* valid for tm vars only */
#define UTM_LITERAL      0x06    

/*
 * Define constants.
 */                        

#define UTM_CAST_WORD    0x00ff    
#define UTM_CAST_LWORD   0xffff 

/*-------------------------------------------------------*/
/*--------------- Move Data structures ------------------*/
/*-------------------------------------------------------*/

typedef struct
    {
    WORD        type;           /* data type      */
    UTM_DATA    value;          /* data value     */
    }UTM_MOVE_DATA;

