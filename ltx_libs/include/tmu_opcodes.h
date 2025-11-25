/*  tmu_opcodes.h
**
**  This file depends on tmu_fcttab.h to get TMU_LST_SIZE!
**
** Revision History:
**
**  95-07-06   bkd   added TMU_CONN_INP_MUXED, TMUX_DBG_OUT, and TMUX_OUT.
**  94-01-28    pk   add TMU_ST_MODE_IMM_AVG, TMU_ST_MODE_GATED_ONCE_AVG,
**                      and TMU_ST_MODE_GATED_AVG
**  92-04-17    pk   add TMU_GATED_ONCE, TMU_GATED_ALWAYS for
**                      tmu averaging support
**
*/
 
#define   TMU_LST_SIZE                    DUMMY_TMU_OPCODE

/*   FUNCTION OPERANDS  */ 

#define TMU_CONN_COMP_A                   0x0000    /* conn comp a to chan */
#define TMU_CONN_COMP_B                   0x0001    /* conn comp b to chan */
#define TMU_CONN_COMP_C                   0x0002    /* conn comp c to chan */

#define TMU_CONN_COMP_CH1                 0x0000    /* conn comp to chan 1 */
#define TMU_CONN_COMP_CH2                 0x0001    /* conn comp to chan 2 */
#define TMU_CONN_COMP_CH3                 0x0002    /* conn comp to chan 3 */

/************************************************************************************/

#define TMU_CONN_FILT_CHAN1               0x0000    /* conn filter on chan 1 */
#define TMU_CONN_FILT_CHAN2               0x0001    /* conn filter on chan 2 */
#define TMU_CONN_FILT_CHAN3               0x0002    /* conn filter on chan 3 */
                                 
#define TMU_CONN_FILT_LPF100K             0x0000    /* conn lpf100k on chan  */
#define TMU_CONN_FILT_LPF1M               0x0001    /* conn lpf1m on chan  */
#define TMU_CONN_FILT_LPF10M              0x0002    /* conn lpf10m on chan  */
#define TMU_CONN_FILT_LPF100M             0x0003    /* conn lpf100m on chan  */

/************************************************************************************/

#define TMU_CONN_INP_CH_1                 0x0000    /* conn chan input */
#define TMU_CONN_INP_CH_2                 0x0001    /* conn chan input */
#define TMU_CONN_INP_CH_3                 0x0002    /* conn chan input */
                                                                     
#define TMU_CONN_INP_BUF                  0x0000    /* conn th buffer  */
#define TMU_CONN_INP_DIRECT               0x0001    /* conn direct     */
#define TMU_CONN_INP_MATRIX               0x0002    /* conn matrix     */
#define TMU_CONN_INP_MUXED                0x0003    /* conn muxed      */

#define TMUX_OUT                          0x0000    /* conn tmux to SA */
#define TMUX_DBG_OUT                      0x0001    /* OR'd conn TMUX to SA */

/************************************************************************************/

#define TMU_CONN_MAX_CHAN_1               0x0000    /* set relays for max */
#define TMU_CONN_MAX_CHAN_2               0x0001    /* set relays for max */
#define TMU_CONN_MAX_CHAN_3               0x0002    /* set relays for max */

/************************************************************************************/

#define TMU_CONN_HYST_COMP_A              0x0000    /* set comp a hyst */
#define TMU_CONN_HYST_COMP_B              0x0001    /* set comp b hyst */
#define TMU_CONN_HYST_COMP_C              0x0002    /* set comp c hyst */

/************************************************************************************/

#define TMU_CONN_LEVEL_A                  0x0000    /* set comp a level */
#define TMU_CONN_LEVEL_B                  0x0001    /* set comp b level */
#define TMU_CONN_LEVEL_C                  0x0002    /* set comp c level */

/************************************************************************************/

#define TMU_CONN_ST                       0x0000    /* conn start */
#define TMU_CONN_SP                       0x0001    /* conn stop */
#define TMU_CONN_GA                       0x0002    /* conn gate */

#define TMU_CONN_SSG_COMP_A               0x0000    /* conn start, stop or gate to comp a   */
#define TMU_CONN_SSG_COMP_B               0x0001    /* conn start, stop or gate to comp b   */
#define TMU_CONN_SSG_COMP_C               0x0002    /* conn start, stop or gate to comp c   */
#define TMU_CONN_SSG_PM_CLK               0x0003    /* conn start, stop or gate to pm clock */
#define TMU_CONN_SSG_PM_EVT               0x0004    /* conn start, stop or gate to pm event */

/************************************************************************************/

#define TMU_CONN_ST_SLOPE                 0x0000    /* conn start */
#define TMU_CONN_SP_SLOPE                 0x0001    /* conn stop */
#define TMU_CONN_GA_SLOPE                 0x0002    /* conn gate */

#define TMU_CONN_SLOPE_NEG                0x0000    /* conn negative slope   */
#define TMU_CONN_SLOPE_POS                0x0001    /* conn positive slope   */

/************************************************************************************/

#define TMU_CONN_HW_CLK_OP1_COMP_C        0x0004    /* conn holdoff/window clock to comp c      */
#define TMU_CONN_HW_CLK_OP1_COMP_B        0x0004    /* conn holdoff/window clock to comp b      */
#define TMU_CONN_HW_CLK_OP1_COMP_A        0x0004    /* conn holdoff/window clock to comp a      */
#define TMU_CONN_HW_CLK_OP1_PM_EVT        0x0004    /* conn holdoff/window clock to pm evt      */
#define TMU_CONN_HW_CLK_OP1_PM_CLK        0x0004    /* conn holdoff/window clock to pm clk      */
#define TMU_CONN_HW_CLK_OP1_EXTERNAL      0x0004    /*  holdoff/window clock to an external clk */
#define TMU_CONN_HW_CLK_OP1_CLK16NS       0x0003    /* conn holdoff/window clock to 16ns clock  */
#define TMU_CONN_HW_CLK_OP1_CLK32NS       0x0002    /* conn holdoff/window clock to 32ns clock  */
#define TMU_CONN_HW_CLK_OP1_CLK64NS       0x0001    /* conn holdoff/window clock to 64ns clock  */
#define TMU_CONN_HW_CLK_OP1_CLK128NS      0x0000    /* conn holdoff/window clock to 128ns clock */

#define TMU_CONN_HW_CLK_OP2_COMP_C        0x0002    /* conn holdoff/window clock to comp c      */
#define TMU_CONN_HW_CLK_OP2_COMP_B        0x0001    /* conn holdoff/window clock to comp b      */
#define TMU_CONN_HW_CLK_OP2_COMP_A        0x0000    /* conn holdoff/window clock to comp a      */
#define TMU_CONN_HW_CLK_OP2_PM_EVT        0x0003    /* conn holdoff/window clock to pm evt      */
#define TMU_CONN_HW_CLK_OP2_PM_CLK        0x0004    /* conn holdoff/window clock to pm clk      */

/************************************************************************************/

#define TMU_CONN_HW_CLK_SLOPE_OP1_POS     0x0010    /* conn holdoff/window clock pos slope */
#define TMU_CONN_HW_CLK_SLOPE_OP1_NEG     0x0000    /* conn holdoff/window clock neg slope */

/************************************************************************************/

#define TMU_CONN_HW_CLK_REPEAT_OP1_ON     0x0000    /* conn holdoff/window repeat     */
#define TMU_CONN_HW_CLK_REPEAT_OP1_OFF    0x0008    /* conn holdoff/window repeat off */

/************************************************************************************/

#define TMU_MODE_INTERVAL                 0x0000    /* interval measurement mode */
#define TMU_MODE_DIGITIZE                 0x0001    /* digitizer mode           */
#define TMU_MODE_COUNT                    0x0002    /* counter mode             */

/************************************************************************************/

#define TMU_HW_MODE_INIT                  0x0000    /* initial mode -- inactive */
#define TMU_HW_MODE_USER_CONN             0x0001    /* user defined connection  */
#define TMU_HW_MODE_TIME                  0x0002    /* time mode                */

/************************************************************************************/

#define TMU_MODE_NEG_TIME_EN              0x0008    /* enable negative time     */
#define TMU_MODE_NEG_TIME_DIS             0x0000    /* disable negative time    */

/************************************************************************************/

#define TMU_MODE_COUNT_START              0x0085    /* count mode using start     */
#define TMU_MODE_COUNT_STOP               0x0086    /* count mode using stop      */

/************************************************************************************/

#define TMU_ST_MODE_DEF                   0x0000    /* default start mode */
#define TMU_ST_MODE_HW                    0x0001    /* start tmu hw       */
#define TMU_ST_MODE_GATED                 0x0002    /* start tmu gated    */
#define TMU_ST_MODE_HW_GATED              0x0003    /* start tmu hw gated */
#define TMU_ST_MODE_IMM_AVG               0x0004    /* start tmu average */
#define TMU_ST_MODE_GATED_ONCE_AVG        0x0005    /* start tmu gated once average */
#define TMU_ST_MODE_GATED_AVG             0x0006    /* start tmu gated average */

/************************************************************************************/

#define TMU_DIG_TRIG_OP1_ST_POS_ENABLE    0x0001    /* use start pos as digitizer strobe */
#define TMU_DIG_TRIG_OP1_ST_POS_DISABLE   0x0000    /* do not use start pos as digitizer strobe */

#define TMU_DIG_TRIG_OP2_ST_NEG_ENABLE    0x0001    /* use start neg as digitizer strobe */
#define TMU_DIG_TRIG_OP2_ST_NEG_DISABLE   0x0000    /* do not use start neg as digitizer strobe */

#define TMU_DIG_TRIG_OP3_SP_POS_ENABLE    0x0001    /* use stop pos as digitizer strobe */
#define TMU_DIG_TRIG_OP3_SP_POS_DISABLE   0x0000    /* do not use stop pos as digitizer strobe */

#define TMU_DIG_TRIG_OP4_SP_NEG_ENABLE    0x0001    /* use stop neg as digitizer strobe */
#define TMU_DIG_TRIG_OP4_SP_NEG_DISABLE   0x0000    /* do not use stop neg as digitizer strobe */

/************************************************************************************/

#define TMU_CONN_DIG_CLK_OP1_COMP_C       0x0040    /* conn digitizer clock to comp c      */
#define TMU_CONN_DIG_CLK_OP1_COMP_B       0x0040    /* conn digitizer clock to comp b      */
#define TMU_CONN_DIG_CLK_OP1_COMP_A       0x0040    /* conn digitizer clock to comp a      */
#define TMU_CONN_DIG_CLK_OP1_PM_EVT       0x0040    /* conn digitizer clock to pm evt      */
#define TMU_CONN_DIG_CLK_OP1_PM_CLK       0x0040    /* conn digitizer clock to pm clk      */
#define TMU_CONN_DIG_CLK_OP1_EXTERNAL     0x0040    /*  digitizer clk to an external clock */
#define TMU_CONN_DIG_CLK_OP1_CLK16NS      0x0030    /* conn digitizer clock to 16ns clock  */
#define TMU_CONN_DIG_CLK_OP1_CLK32NS      0x0020    /* conn digitizer clock to 32ns clock  */
#define TMU_CONN_DIG_CLK_OP1_CLK64NS      0x0010    /* conn digitizer clock to 64ns clock  */
#define TMU_CONN_DIG_CLK_OP1_CLK128NS     0x0000    /* conn digitizer clock to 128ns clock */

#define TMU_CONN_DIG_CLK_OP2_COMP_C       0x0002    /* conn digitizer clock to comp c      */
#define TMU_CONN_DIG_CLK_OP2_COMP_B       0x0001    /* conn digitizer clock to comp b      */
#define TMU_CONN_DIG_CLK_OP2_COMP_A       0x0000    /* conn digitizer clock to comp a      */
#define TMU_CONN_DIG_CLK_OP2_PM_EVT       0x0003    /* conn digitizer clock to pm evt      */
#define TMU_CONN_DIG_CLK_OP2_PM_CLK       0x0004    /* conn digitizer clock to pm clk      */

/************************************************************************************/

#define TMU_CONN_DIG_CLK_SLOPE_OP1_POS    0x0010    /* conn digitizer clock pos slope */
#define TMU_CONN_DIG_CLK_SLOPE_OP1_NEG    0x0000    /* conn digitizer clock neg slope */

/************************************************************************************/

#define TMU_CONN_RLY_OPEN                 0x0000    /* conn chan input */
#define TMU_CONN_RLY_CLOSED               0x0001    /* conn relay to th */
#define TMU_CONN_RLY_PG_CAL               0x0002    /* conn relay to th */
#define TMU_CONN_RLY_DC_CAL               0x0044    /* conn relay to th */
#define TMU_CONN_RLY_AC_CAL               0x0084    /* conn relay to th */
#define TMU_CONN_RLY_TH_INIT              0x0031    /* conn relay to th */
                                                                     
#define TMU_CONN_RLY_CH_1                 0x0000    /* conn chan relay */
#define TMU_CONN_RLY_CH_2                 0x0001    /* conn chan relay */
#define TMU_CONN_RLY_CH_3                 0x0002    /* conn chan relay */

/************************************************************************************/

#define TMU_DRV_CLK_DIVIDE_1              0x0000    /* comp a drives pm clk line directly */
#define TMU_DRV_CLK_DIVIDE_8              0x0001    /* comp a divided by 8 drives pm clk line */

/************************************************************************************/

#define TMU_MEAS_INTO                     0x0001    /* measure tmu value(s) */
#define TMU_NO_INTO                       0x0000    /* no values this statement */
#define TMU_EVENT_COUNT                   0x0002    /* read tmu digitizer count */
#define TMU_NO_COUNT                      0x0000    /* no count this statement */
#define TMU_READ_STATUS                   0x0003    /* read tmu digitizer status */
#define TMU_NO_STATUS                     0x0000    /* no status this statement */

/************************************************************************************/

#define TMU_GATED_ONCE      0x0001
#define TMU_GATED_ALWAYS    0x0002

/* clearable alarms */

#define TMU_TOI_ALARM_ID                  0x00      /* tmu timeout alarm */
#define TMU_TOD_ALARM_ID                  0x01      /* tmu timeout_d alarm */

/* permanant alarms */

#define TMU_PMC_ALARM_ID                  0x00      /* tmu clock alarm */
#define TMU_PME_ALARM_ID                  0x01      /* tmu event alarm */
#define TMU_HWT_ALARM_ID                  0x02      /* tmu holdoff alarm */
#define TMU_DGN_ALARM_ID                  0x03      /* tmu digitize_n alarm */
#define TMU_MAX_ALARM_ID                  0x04      /* tmu range alarm */
#define TMU_LVL_ALARM_ID                  0x05      /* tmu level alarm */
#define TMU_HYS_ALARM_ID                  0x06      /* tmu hyst alarm */
#define TMU_FLT_ALARM_ID                  0x07      /* tmu filter alarm */

#define TMU_MEAS_INT_ALARM_BIT            (0x0001 << TMU_TOI_ALARM_ID)
#define TMU_MEAS_DIG_ALARM_BIT            (0x0001 << TMU_TOD_ALARM_ID)

#define TMU_PM_CLK_ERROR_BIT              (0x0001 << TMU_PMC_ALARM_ID)
#define TMU_PM_EVT_ERROR_BIT              (0x0001 << TMU_PME_ALARM_ID)
#define TMU_H_TIME_ERROR_BIT              (0x0001 << TMU_HWT_ALARM_ID)
#define TMU_DIG_NUM_ERROR_BIT             (0x0001 << TMU_DGN_ALARM_ID)
#define TMU_MAX_ALARM_BIT                 (0x0001 << TMU_MAX_ALARM_ID)
#define TMU_LEVEL_ALARM_BIT               (0x0001 << TMU_LVL_ALARM_ID)
#define TMU_HYST_ALARM_BIT                (0x0001 << TMU_HYS_ALARM_ID)
#define TMU_FILT_ALARM_BIT                (0x0001 << TMU_FLT_ALARM_ID)

#define TMU_ALARM_MSK                     0x000000FF

#define TMU_PERM_ALARM_MSK                TMU_ALARM_MSK
#define TMU_TEMP_ALARM_MSK                0x00000003

/************************************************************************************/

#define DRV_CLK_TMU_DIVIDE_1              TMU_DRV_CLK_DIVIDE_1
#define DRV_CLK_TMU_DIVIDE_8              TMU_DRV_CLK_DIVIDE_8

