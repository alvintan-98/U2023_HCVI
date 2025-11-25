/*
**   This source file is the property of LTX Corporation.
**             Copyright 1985-1994, LTX Corporation
**
** event_seq.h - is the header file for the event sequencer
**
** Revision History:
**  
**  06-24-94    bkd     Put in explicit WORD typecasts for ENABLE_ALU, DISABLE_ALU,
**                          DS_DECODER, EN_DECODER, MAX_COUNT to unconfuse GNU compiler.
**  01-22-91    AMM     Added constant TL_1MS_WAIT for use in default timeline.
**  07-18-90    FLB     Added definition of ES_CTR_MASK so that is would be globally
**                          known that event sequencer counter addresses need to be 
**                          masked when read back from the hardware.
**  02-26-90    FLB     Moved definitions of MAX_LOOP, MAX_LABEL and MAX_UND to 
**                          to file pm_defs.h because thay are main configuration
**                          constants which are needed more publicly.
**                      Deleted definition of MAX_UND since it should always equal
**                          MAX_LABEL it is not needed.
**                      Deleted the structure ES_ID since it has been merged into
**                          PM_READBACK_DATA_UNION.
**                      Moved the private structure UNDEF_LBL
**  09-29-89    YUR     Added LABEL_ADD, LABEL_JUMP, ABS_JUMP and CONDITION.
**                      Changed DATA from 0x07ffffff to 0x000fffff since no more
**                          than this can contain significant data.
**              ???     Original file.
*/

/*  
**  When the Event Sequencer Address is read from the r_es_ctr it must be masked
**  since on ly 12 bits are implemented in hardware.
*/
#define ES_CTR_MASK 0x0FFF

/*
**  Instructions for the 2910 
*/
#define CONTINUE      0x00BC
#define JUMP_ZERO     0x8084       
#define UNC_RETURN    0x00AC   /* unconditional return */
#define RETURN        0x0028   /* conditional     */
#define CJUMP         0x0060   /* conditional     */
#define JUMP          0x00E4   /* unconditional   */
#define JSB           0x00C4   /* unconditional   */

/*
**  Instructions for the 29116
*/                
#define INC_RAM       0x06BB   
#define LOAD_RAM      0x031B
#define LOAD_Y_BUS    0x021B
#define SAVE_STATUS   0x02F7
#define NOOP          0x028E
#define RAM1          0x8000

/*
**  constants  for event_status word
*/
#define DISABLE_CTR       0xFFFE
#define ENABLE_CTR       ~DISABLE_CTR

#define ENABLE_ALU        (WORD)0xFFFD
#define DISABLE_ALU       (WORD)(~ENABLE_ALU)

#define MS1_MODE          0x0004

#define EN_EVENT_GEN      0x0008
#define DIS_EVENT_GEN    ~EN_EVENT_GEN

#define RUN_ON            0x0020
#define RUN_OFF          ~RUN_ON

#define FORCE_1           0x0040
#define FORCE_2           0x0080
#define FORCE_3           0x0100
                                     
#define DS_RAM            0x1000
#define EN_RAM           ~DS_RAM

#define COUNT_ALL         0xFBFF
#define COUNT_EACH       ~COUNT_ALL    

#define READ_RAM          0x800

#define DS_DECODER        (WORD)0xFDFF
#define EN_DECODER        (WORD)(~DS_DECODER)


/*
**  CC mux conditional constants 
*/
#define CLK_1         0x0000   /* conditional on clock line 1  */
#define CLK_2         0x0001   /* conditional on clock line 2  */
#define CLK_3         0x0002   /* conditional on clock line 3  */
#define CLK_4         0x0003   /* conditional on clock line 4  */
#define CC_PASS       0x0004   /* bring  cc* low               */
#define CC_FAIL       0x0005   /* bring  cc* high              */
#define ZERO_29116    0x0006   /* conditional on 29116 zero    */
#define CT_29116      0x0007   /* conditional test on 29116    */

#define MAX_COUNT       (WORD)0xFFFF

#define ODD_ADDR        0x0001
#define EVEN_ADDR       ODD_ADDR + 1
#define DELAY_SUB_ADDR  EVEN_ADDR + 1


#define Z_BIT           1

/*
**  Timeline entries
*/
#define TIME_WAIT           0xC0000000 
#define OTHER               0x80000000
#define EVENT               0x40000000
#define EOR                 0x00000000

#define TL_1MS_WAIT         0xC0000000 | 0x000003E8 /* =1ms wait */
                                      
/*
**  Timeline other subfield entries
*/
#define LABEL_ADD           0X08000000      /*yur*/
#define CLOCK_WAIT          0x10000000 
#define LABEL_JUMP          0x18000000      /*yur*/
#define ABS_JUMP            0x1C000000      /*yur*/
#define LOOP_START          0x20000000
#define CON_LOOP_START      0x28000000
#define LOOP_END            0x30000000 
#define CON_LOOP_END        0x38000000  

#define CLK_LO              0x00000000
#define CLK_HI              0x00100000
#define CLK_NO              0x00e00000

#define CONDITION           0x00f00000      /* for when conditional jumps are added */
#define DATA                0x000fffff                              
#define TIME_DATA           0x3fffffff



  
