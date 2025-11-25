#ifndef PVI_OPCODES_H
#define PVI_OPCODES_H

/*  pvi_opcodes.h
 *
 *  Revision:
 *                   
 *      03/12/92    pk  add PVI_MIN_R_LOAD
 *      01/13/92   tga  added PVI_MEAS_RAW_POINTS,PVI_MEAS_RAW_AVG.  
 *      01/09/92   tga  added PVI_CHAN_ILOOP_RMIN, PVI_CHAN_ILOOP_NO_RMIN.
 *      08/12/91    pk  add PVI_CHAN_IMAX, PVI_CHAN_VMAX, PVI_CHAN_NO_MAX
 *      08/09/91    pk  add PVI_NO_DATA_VAL
 *      07/19/91    pk  add PVI_LOAD_ON_CHAN
 *      07/17/91    pk  add PVI_BIPOLAR, PVI_UNIPOLAR
 *      06/11/91    pk  move PVI_SET_CHAN_*_CLAMP to here from pvi_fcttab.h
 *      06/10/91    pk  move PVI_CH_WORD, _CH_SET, _CH_CLIST, _CH_VLIST
 *                          to pvi_fcttab.h as real op codes
 *      06/03/91    pk  add PVI_REMOTE_SENSE, PVI_LOCAL_SENSE, PVI_NO_STATE
 *      05/31/91    pk  add chan expression opcodes
 *       5/16/91    tga Created this file from 5/16/91 design spec.
 */

/*   FUNCTION OPERANDS  */ 

#define PVI_INTERNAL                      0x0001    /* set pvi chan <i> control to internal */
#define PVI_EXTERNAL                      0x0002    /* set pvi chan <i> control to external */
#define PVI_EXT_INT                       0x0003    /* set pvi chan <i> control to ext_int  */
#define PVI_GROUND                        0x0004    /* set pvi chan <i> control to ground   */

/************************************************************************************************************/

#define PVI_MIN_RISE_TIME                 0x0001    /* set pvi chan <i> voltage loop for minimum rise time     */
#define PVI_MIN_SETTLING_TIME             0x0002    /* set pvi chan <i> voltage loop for minimum settling time */
#define PVI_MIN_OVERSHOOT                 0x0003    /* set pvi chan <i> voltage loop for minimum overshoot     */
#define PVI_MIN_R_LOAD                    0x0004    /* set pvi chan <i> current loop for minimum r load        */

/************************************************************************************************************/

#define PVI_LPF_OFF                       0x0001    /* set pvi chan <i> loop ... with cap load ... lpf100K */
#define PVI_LPF_1KHZ                      0x0002    

/***********************************************************************************************************/

#define PVI_FLAG_HIGH                     0x0001    /* set pvi flag high */
#define PVI_FLAG_LOW                      0x0002    /* set pvi flag low  */

/***********************************************************************************************************/

#define PVI_ON                        0x0001    /* power pvi on  */
#define PVI_OFF                       0x0002    /* power pvi off */ 

/***********************************************************************************************************/

#define PVI_SENSE_LOCAL                   0x0001    /* connect pvi chan <i> ls/hs/ms local  */
#define PVI_SENSE_REMOTE                  0x0002    /* connect pvi chan <i> ls/hs/ms remote */ 

/***********************************************************************************************************/

#define PVI_NOMINAL_CALS                  0x0001    /* load pvi nominal cal factors */
#define PVI_ACTUAL_CALS                   0x0002    /* load pvi cal factors */ 

/***********************************************************************************************************/

#define PVI_USED_SEQ_MEM                  0x0001    /* read pvi used   sequencer memory into <lwexpr> */
#define PVI_UNUSED_SEQ_MEM                0x0002    /* read pvi unused sequencer memory into <lwexpr> */

/***********************************************************************************************************/

#define PVI_SINGLE_MEAS                   0x0001    /* measure pvi chan <i> into */
#define PVI_AVG_MEAS                      0x0002    /* measure pvi chan <i> average <wexpr>into */
#define PVI_INDEXED_MEAS                  0x0003    /* measure pvi chan <i> indexed into local  */

/***********************************************************************************************************/

#define PVI_CHAN_VMAX_CLAMP           0x0001
#define PVI_CHAN_VMIN_CLAMP           0x0002
#define PVI_CHAN_IMAX_CLAMP           0x0003

/***********************************************************************************************************/

#define PVI_UNIPOLAR                  0x0001
#define PVI_BIPOLAR                   0x0002

/***********************************************************************************************************/

#define PVI_LOAD_ON_CHAN              0x0001

/***********************************************************************************************************/

#define PVI_CHAN_IMAX                   0x0001
#define PVI_CHAN_VMAX                   0x0002
#define PVI_CHAN_NO_MAX                 0x0003

/***********************************************************************************************************/
                                            
#define PVI_CHAN_ILOOP_RMIN             0x0001
#define PVI_CHAN_ILOOP_NO_RMIN          0x0002

/***********************************************************************************************************/
                                            
#define PVI_MEAS_RAW_POINTS             0x0001
#define PVI_MEAS_RAW_AVG                0x0002

/***********************************************************************************************************/
#define PVI_NO_DATA_VAL                   0x0000
#define PVI_BYTE_VAL                      0x0001
#define PVI_BYTE_ARRAY_VAL                0x0002
#define PVI_WORD_VAL                      0x0003
#define PVI_WORD_ARRAY_VAL                0x0004
#define PVI_LWORD_VAL                     0x0005
#define PVI_LWORD_ARRAY_VAL               0x0006
#define PVI_FLOAT_VAL                     0x0007
#define PVI_FLOAT_ARRAY_VAL               0x0008
#define PVI_DBLE_VAL                      0x0009
#define PVI_DBLE_ARRAY_VAL                0x000A

#endif  /* PVI_OPCODES_H */
