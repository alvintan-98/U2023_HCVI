/* structures and defines for hardware status display     */

/*             Copyright 1984-1998, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *
 *  05-03-15    mrl     Added support for EXTM26 (DIGHSB)
 *  05-03-15    mrl     Added support for EXTM25 (HCOVI)
 *  02-05-16    ming    Changed P_LIST to use LL. -- ALIGNMENT project
 *  01-07-06    aday    Added DPRO 3GLP support
 *  00-08-02    dlr     Added rfmp support
 *  00-01-05    dlr     Added RFP modulation ltx_only support
 *  99-01-04    rjn     Added RFP support.
 *  98-05-06    cheil   added support for mclk status display.
 *  98-05-07    rice    Added SMS support.
 *  97-08-26    rice    Added RF3G support.
 *  97-05-01    ctucker added TMU_PLUS to "hardware id's"
 *  97-03-14    rtp     Added DP_CLK_SW_SOURCE
 *  96-10-11    ctucker  Added AWS to "hardware id's".
 *  96-01-15    bkd     Added TMUX to "hardware id's".
 *  95-10-24    jfs     Changed switches again per Bob Ring discussion (removed -none).
 *  95-10-16    jfs     Changed rf01/2 switch defs per Bob Woolslayer''s documents
 *                       for rf01 (ver 4.0) and rf02 (ver 5.0) dated 95-10-11.
 *  95-08-11    jfs     Added new prototypes for is_nanf () and is_nand() spr6975.
 *  95-07-26    jfs     Added hw_to_tmid (), removed RF01_1/2 in favor of
 *                      RF01 and RF02 for SPR6975.
 *  03/17/95    pk      SPR #6152 - add DPS_SW_CONN definition
 *  08/02/94    jfs     Completed structure typedefs with tags to help in debugging with
 *                        gdb on SUN. 
 *  11/18/93    pk      SPR #2807 - add ALARMS_LNG_CHAN
 *  07/14/93    alb     Make  MAX_NO_LINES multiple of NO_APS
 *  05/05/93    Dan     Changed the name of DP_CHAN_SW_NO_HSC to DP_CHAN_SW_NO_HSX since
 *                      this switch now works for both the HSC and the SSD.
 *  03/30/92    wendy   Added DP_CHAN_SW_NO_HSC for displaying background ppf
 *                      info while debugging when there is an HSC enabled
 *  03/02/92    wendy   Added vms20 switch for control
 *  02/12/92    wendy   Deleted all references in VMS8 for pat, raw and dsp raw status pages.
 *                      Added control option to vms8
 *  02/12/92    wendy   Deleted all references to dp_chan_tmarks_ref status page it will not
 *                      be implemented.
 *  01-20-92    Wendy   Added definition for DP_SPG so that it can be supported by
 *                          add and delete, and NO_SPGS = 4, added prototype
 *                          for parse_dp_spg_switches
 *  92-Jan-20   RTP     added include/dp.h
 *  92-Jan-14   RTP     moved NO_VMS20, NO_VMS8, and MAX_VMS8_VMS20 to dp.h
 *  91-Oct-30   RTP     Added definitions for maximum VMS's and offsets into the
 *                      VMS id information.
 *  10/07/91    DRE     Updated hardware status display type for LX100
 *  09/24/91    REC     Fixed prototypes for hardware pin list stuff.
 *  08/04/91    pk      add PVI Status page support
 *  01/30/91    Ruth    modified for ansi
 *  12-14-90    LMA     Added definition for DP_VMS8 so that it can be supported by
 *                           add and delete
 *  11-01-90    FLB     Added definition for TH_MATRIX so that it can be supported
 *                          by add and delete.
 *  10-05-90    JHP     - changed NO_APS to 144 for HPC
 *  05-15-90    FLB     Added PM_SW_CLOCKS and PM_SW_LINES so these new PM switches
 *                          can be supported.
 *                      Added PM_SW_ALL so that the logic in the parse_pm_switches
 *                          routine could be simplified.
 *  11/06/89    ajb     - added LASER
 *  09/29/89    ajb     - added RF01_1 and RF01_2
 *  01/26/89    JRH     - add digital pin for internal use.
 *  07/21/88    JRH     - add Cbits to status display.
 */

#ifndef HSD_INC_H
#define HSD_INC_H

#include <util/ltx_trans_path.h>
#include "include/statpage.h"
#include "include/set_defs.h"
#include "include/dp.h"


#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Hardware status display types */

#define HSD_FLOAT       0x00000001
#define HSD_BOOL        0x00000002
#define HSD_ENUM        0x00000004
#define HSD_INT         0x00000008
#define HSD_NONE        0x00000010
#define HSD_LONG        0x00000020
#define HSD_MULT        0x00000040
#define HSD_BIT_MTX     0x00000080
#define HSD_SARR        0x00000100
#define HSD_LARR        0x00000200 
#define HSD_BYTE        0x00000400
#define HSD_HDR         0x00000800
#define HSD_BENUM       0x00001000
#define HSD_BENUM_VAL   0x00002000
#define HSD_WORD_VAL    0x00004000
#define HSD_BYTE_VAL    0x00008000 
#define HSD_NONE_VAL    0x00010000
#define HSD_LWORD_VAL   0x00020000
#define HSD_LST         0x00040000
#define HSD_FLT_VAL     0x00080000 
#define HSD_ENUM_VAL    0x00100000
#define HSD_INT_VAL     0x00200000
#define HSD_FILL        0x00400000
#define HSD_RNG_VAL     0x00800000

#define HSD_ALL_VAL     (HSD_ENUM_VAL + HSD_INT_VAL + HSD_BENUM_VAL + HSD_FLT_VAL + HSD_LWORD_VAL + HSD_RNG_VAL + HSD_WORD_VAL + HSD_BYTE_VAL + HSD_NONE_VAL)

#define MAX_TAB_ENTRIES 100
#define MTX_SIZE        16 
#define NO_APS          144
#define NO_CTLRS        4
#define NO_IPGS         2
#define NO_SPGS         4   

/* For printing out line1 and line2 */
#define MAX_NO_CHARS    256
#define MAX_NO_LINES    NO_APS
#define SHORT_END_LINE  50
#define LONG_END_LINE   70
#define CBITS_END_LINE  47
#define DP_RAW_END_LINE 80
#define DP_IPG_END_LINE 71
                  
/* Hardware ids */
#define     GENERAL         99
#define     CAR             1
#define     RS232           2
#define     UGPIB           3
#define     PM              4
#define     PHPP            5
#define     PHOCS           6
#define     PHGPIB          7
#define     PHRS232         8
#define     PHCNTRL         9 
#define     WM              10
#define     WS              11
#define     AP              12    
#define     TMU             13
#define     DPS             14
#define     ALARMS          15
#define     ALARMS_LNG      16
#define     CBITS           17
#define     UTM_BASE        18
#define     UTM1            19
#define     UTM2            20
#define     UTM3            21
#define     UTM4            22
#define     UTM5            23
#define     UTM6            24
#define     UTM7            25
#define     UTM8            26
#define     UTM_REG_SZ      27
#define     UTM_VAR_SZ      28
#define     UTM_REG_D       29
#define     UTM_VAR_D       30
#define     UTM_UTM_SZ      31
#define     DP_CLK          32
#define     DP_IPG          33
#define     DP_CHAN         34
#define     DP_VMS20        35 
#define     DP_VMS8         36
#define     DP_TIMELINE     37
#define     RF01            38
#define     RF01_1          39
#define     RF01_2          40
#define     LASER           41
#define     TH_MATRIX       42
#define	    PVI		    43
#define     DP_SPG          44
#define     ALARMS_LNG_CHAN 45
#define     RF02            46
#define     RF02_1          47
#define     RF02_2          48
#define     TMUX            49
#define     AWS             50
#define     TMU_PLUS        51
#define     RF3G            52
#define     SMS             53                  /* hardware id for TM_SMS */
#define     SMS_PAT         54                  /* hardware id for TM_SMS */
#define     SMS_COMP        55                  /* hardware id for TM_SMS */
#define     SMS_DIST        56                  /* hardware id for TM_SMS_DIST */ 
#define     PPS             57
#define     CPS             58
#define     MCLK            59
#define     RFP             60
#define     DC100           61
#define     RFMP            62
#define     RFMP_QUAD_PORT  63
#define     EXTM1           64          /* EXTM's need to be consecutive for indexing */
#define     EXTM2           65
#define     EXTM3           66
#define     EXTM4           67
#define     EXTM5           68
#define     EXTM6           69
#define     EXTM7           70
#define     EXTM8           71
#define     EXTM9           72
#define     EXTM10          73
#define     EXTM11          74
#define     EXTM12          75
#define     EXTM13          76
#define     EXTM14          77
#define     EXTM15          78
#define     EXTM16          79
#define     EXTM17          80
#define     EXTM18          81
#define     EXTM19          82
#define     EXTM20          83
#define     EXTM21          84
#define     EXTM22          85
#define     EXTM23          86 
#define     EXTM24          87 
#define     EXTM25          88 
#define     EXTM26          89 
#define     EXTM27          90
#define     EXTM28          91
#define     EXTM29          92
#define     EXTM30          93
#define     EXTM31          94
#define     EXTM32          95
#define     EXTM33          96
#define     EXTM34          97
#define     EXTM35          98
#define     EXTM36          99
#define     EXTM37         100
#define     EXTM38         101
#define     EXTM39         102
#define     EXTM40         103
#define     EXTM41         104
#define     EXTM42         105
#define     EXTM43         106
#define     EXTM44         107
#define     EXTM45         108
#define     EXTM46         109
#define     EXTM47         110
#define     EXTM48         111
#define     EXTM49         112
#define     EXTM50         113
#define     EXTM51         114
#define     EXTM52         115
#define     EXTM53         116
#define     EXTM54         117
#define     EXTM55         118
#define     EXTM56         119
#define     EXTM57         120
#define     EXTM58         121
#define     EXTM59         122
#define     EXTM60         123
#define     EXTM61         124
#define     EXTM62         125
#define     EXTM63         126
#define     EXTM64         127

#define     ACTIONS        128
#define     DPRO           129                  /* hardware id for TM_DPRO */
#define     DPRO_PAT       130                  /* hardware id for TM_DPRO */
#define     DPRO_COMP      131                  /* hardware id for TM_DPRO */

    
typedef     WORD        HW_SWITCH;          /* ap switch type   */

/* defines for which AP switches have been set */
#define     AP_SW_NONE      0x0000          /* no switches      */
#define     AP_SW_F         0x0001          /* force            */
#define     AP_SW_CL        0x0002          /* clamps           */
#define     AP_SW_OP        0x0004          /* output relay     */
#define     AP_SW_CB        0x0008          /* cbits            */
#define     AP_SW_PAT       0x0010          /* VHI/VLO          */
#define     AP_SW_M         0x0020          /* measure          */ 

/* defines for which DPS switches have been set */
#define     DPS_SW_NONE     0x0000          /* no switches      */
#define     DPS_SW_F        0x0001          /* force            */
#define     DPS_SW_M        0x0002          /* measure          */
#define     DPS_SW_CL       0x0004          /* clamps           */
#define     DPS_SW_CONN     0x0008          /* connect relays   */

/* defines for DC100 switches from command line */
#define     DC100_SW_NONE     0x0000       /* cleared switch word     */
    
/* defines for which DP_CLK switches have been set */
#define     DP_CLK_SW_NONE         0x0000  /* no switches      */
#define     DP_CLK_SW_MASTER       0x0001  /* master clock     */
#define     DP_CLK_SW_PLL          0x0002  /* pll clock        */
#define     DP_CLK_SW_IPG          0x0004  /* ipg clock        */
#define     DP_CLK_SW_SYNC         0x0008  /* syncronize clock */
#define     DP_CLK_SW_SOURCE       0x0010  /* source clock     */

/* defines for which DP_IPG switches have been set */
#define     DP_IPG_SW_NONE         0x0000  /* no switches      */

/* defines for which DP_CHAN switches have been set */
#define     DP_CHAN_SW_NONE         0x0000  /* no switches      */
#define     DP_CHAN_SW_RAW          0x0001  /* raw              */
#define     DP_CHAN_SW_TMARKS       0x0002  /* timing markers   */
#define     DP_CHAN_SW_RAIL         0x0008  /* rails            */
#define     DP_CHAN_SW_CONNECT      0x0010  /* (relay) connections */
#define     DP_CHAN_SW_MODE         0x0020  /* function & format modes */
#define     DP_CHAN_SW_NO_HSX       0x0040  /* background config info */

/* defines for which DP_SPG switches have been set */
#define     DP_SPG_SW_NONE          0x0000  /* no switches      */
#define     DP_SPG_SW_SEND          0x0001  /* send channels    */
#define     DP_SPG_SW_RECV          0x0002  /* recv channels    */
#define     DP_SPG_SW_FLAGS         0x0004  /* status flags     */

/* defines for which DP_VMS20 switches have been set */
#define     DP_VMS20_SW_NONE        0x0000  /* no switches      */
#define     DP_VMS20_SW_SOURCE      0x0001  /* vms20 source     */
#define     DP_VMS20_SW_MEASURE     0x0002  /* vms20 measure    */
#define     DP_VMS20_SW_CONTROL     0x0004  /* vms20 control     */

/* defines for which DP_VMS8 switches have been set */
#define     DP_VMS8_SW_NONE        0x0000  /* no switches      */
#define     DP_VMS8_SW_SOURCE      0x0001  /* vms8 source      */
#define     DP_VMS8_SW_MEASURE     0x0002  /* vms8 measure     */
#define     DP_VMS8_SW_CONTROL     0x0004  /* vms8 control     */
#define     DP_VMS8_SW_DSP         0x0010  /* vms8 dsp         */

/* defines for which DP_TIMELINE switches have been set */
#define     DP_TIMELINE_SW_NONE     0x0000  /* no switches      */

/* defines for which PM switches have been set */
#define     PM_SW_NONE      0x0000          /* no switches      */

#define     PM_SW_EVENT     0x0001          /* events           */
#define     PM_SW_CLK_GEN   0x0002          /* clock gen.       */
#define     PM_SW_CLOCKS    0x0004          /* clocks           */
#define     PM_SW_LINES     0x0008          /* lines            */

#define     PM_SW_ALL       0x000f          /* all switches     */

/* defines for which LASER switches have been set */
#define     LASER_SW_NONE      0x0000       /* no switches      */
#define     LASER_SW_BEAM_85   0x0001       /* LX85 beam data        */
#define     LASER_SW_COND      0x0002       /* operating cond.       */
#define     LASER_SW_DATA_85   0x0004       /* LX85 laser data       */
#define     LASER_SW_MANUAL_85 0x0008       /* LX85 manual functions */
#define     LASER_SW_BEAM_100  0x0010       /* LX100 beam data       */
#define     LASER_SW_DATA_100  0x0020       /* LX100 laser data      */
#define     LASER_SW_WAFER_100 0x0040       /* LX100 wafer data      */

/* defines for which PVI switches have been set */
#define	       PVI_SW_NONE     	   0x0000		/* no switches 		*/
#define	       PVI_SW_RAILS        0x0001       /* raw power supply */
#define	       PVI_SW_MODE     	   0x0002       /* mode - V or I    */
#define	       PVI_SW_CLAMPS       0x0004       /* V/I clamps		*/
#define	       PVI_SW_FORCE        0x0008       /* Forcing value	*/
#define	       PVI_SW_MEAS     	   0x0010       /* Measure value	*/
#define	       PVI_SW_CBITS        0x0020       /* PVI Cbits		*/
#define	       PVI_SW_SEQ      	   0x0040       /* PVI sequencer	*/
#define	       PVI_SW_ALL      	   0x00ff       /* all switches		*/

/* defines for which PPS switches have been set */
#define	            PPS_SW_NONE       0x0000     /* no switches */
#define	            PPS_SW_CONNS      0x0001     /* connections */
#define	            PPS_SW_FORCE      0x0002     /* Forcing value */
#define	            PPS_SW_MEAS       0x0004     /* Measure value */
#define	            PPS_SW_CLAMPS     0x0008     /* V/I clamps */
#define             PPS_SW_GLOBAL     0x0010     /* Global values */
#define	            PPS_SW_CBITS      0x0020     /* PPS Cbits */
#define             PPS_SW_CAL        0x0040     /* PPS Cal connections */
#define             PPS_SW_INTERNAL   0x0080     /* print ltx internal use */
#define             PPS_SW_SEQ        0x0100     /* PPS sequencer status */
#define             PPS_SW_SEQ_NAMES  0x0200     /* PPS sequence names */
#define             PPS_SW_ALL        0x01ff     /* all switches customer */
#define             PPS_SW_EVERY      0x03ff     /* Del: all for both */

/* defines for RF01 switches from command line */
#define     RF01_SW_NONE       0x0000       /* cleared switch word     */
#define     RF01_SW_PR_1       0x1000       /* print info for RF01_1   */
#define     RF01_SW_PR_2       0x2000       /* print info for RF01_2   */
#define     RF01_SW_PR_ALL     RF01_SW_PR_1 | RF01_SW_PR_2
#define     RF01_SW_UNITS      0xF000       /* mask for units          */
#define     RF01_SW_SRC_1      0x0001       /* print source info 1     */
#define     RF01_SW_MEAS_1     0x0002       /* print measure info 1    */
#define     RF01_SW_GEN_1      0x0004       /* print generator info 1  */
#define     RF01_SW_CAL_1      0x0008       /* print calfactor info 1  */
#define     RF01_SW_FLAGS_1    0x000F       /* mask for flags for 1    */
#define     RF01_SW_SRC_2      0x0010       /* print source info 2     */
#define     RF01_SW_MEAS_2     0x0020       /* print measure info 2    */
#define     RF01_SW_GEN_2      0x0040       /* print generator info 2  */
#define     RF01_SW_CAL_2      0x0080       /* print calfactor info 1  */
#define     RF01_SW_FLAGS_2    0x00F0       /* mask for flags for 2    */
#define     RF01_SW_FLAGS      0x00FF       /* mask for flags          */
#define     RF01_SW_DEFAULT    RF01_SW_FLAGS_1 /* All for RF01 1       */
#define     RF01_SW_DEL_DEF    0x30FF       /* Del: all for both       */

/* defines for RF02 switches from command line */
#define     RF02_SW_NONE       0x0000       /* cleared switch word     */
#define     RF02_SW_PR_1       0x1000       /* print info for RF02_1   */
#define     RF02_SW_PR_2       0x2000       /* print info for RF02_2   */
#define     RF02_SW_PR_ALL     RF02_SW_PR_1 | RF02_SW_PR_2
#define     RF02_SW_UNITS      0xF000       /* mask for units          */
#define     RF02_SW_SRC_1      0x0001       /* print source info 1     */
#define     RF02_SW_MEAS_1     0x0002       /* print measure info 1    */
#define     RF02_SW_MIN_1      0x0004       /* print minimum    info 1 */
#define     RF02_SW_GEN_1      0x0008       /* print generator info  1 */
#define     RF02_SW_CAL_1      0x0010       /* print cal factor info 2 */
#define     RF02_SW_FLAGS_1    0x001F       /* mask for flags for 1    */
#define     RF02_SW_SRC_2      0x0020       /* print source info 2     */
#define     RF02_SW_MEAS_2     0x0040       /* print measure info 2    */
#define     RF02_SW_MIN_2      0x0080       /* print minimum info 2    */
#define     RF02_SW_GEN_2      0x0100       /* print generator info 2  */
#define     RF02_SW_CAL_2      0x0200       /* print cal factor info 2 */
#define     RF02_SW_FLAGS_2    0x03E0       /* mask for flags for 2    */
#define     RF02_SW_FLAGS      0x03FF       /* mask for flags          */
#define     RF02_SW_DEFAULT    0x001F       /* Everything for RF02 1   */
#define     RF02_SW_DEL_DEF    0x03FF       /* Del: all for both       */

/* defines for RF3G switches from command line */
#define     RF3G_SW_NONE       0x0000       /* cleared switch word     */
#define     RF3G_SW_SOURCE     0x0001       /* print source ports      */
#define     RF3G_SW_MEASURE    0x0002       /* print measure ports     */
#define     RF3G_SW_PM         0x0004       /* print pm lines          */
#define     RF3G_SW_CAL        0x0008       /* print cal factor        */
#define     RF3G_SW_STATE      0x0010       /* print loaded state      */
#define     RF3G_SW_ALL        0x001F       /* print all customer      */
#define     RF3G_SW_INTERNAL   0x1000       /* print ltx internal use  */
#define     RF3G_SW_DEL_ALL    0x101F       /* Del: all for both       */

/* defines for MCLK switches from command line */
#define     MCLK_SW_NONE       0x0000       /* cleared switch word     */
#define     MCLK_SW_SRC1       0x0001       /* only source1 to display */    
#define     MCLK_SW_SRC2       0x0002       /* only source2 to display */    
#define     MCLK_SW_ALL        0x000F       /* all switches            */    

/* defines for SMS switches from command line */
#define     SMS_SW_NONE       0x0000       /* cleared switch word     */
#define     SMS_SW_COMPILER   0x0001       /* print source ports      */
#define     SMS_SW_PATTERNS   0x0002       /* print measure ports     */
#define     SMS_SW_PM         0x0004       /* print pm lines          */
#define     SMS_SW_CAL        0x0008       /* print cal factor        */
#define     SMS_SW_STATE      0x0010       /* print loaded state      */
#define     SMS_SW_GENERAL    0x0020       /* print general info      */
#define     SMS_SW_ACTION     0x0040       /* print action line info  */
#define     SMS_SW_ALL        0x007F       /* print all customer      */
#define     SMS_SW_INTERNAL   0x1000       /* print ltx internal use  */
#define     SMS_SW_EVERY      0x107F       /* Del: all for both       */

/* defines for DPRO switches from command line */
#define     DPRO_SW_NONE      0x0000       /* cleared switch word     */
#define     DPRO_SW_COMPILER  0x0001       /* print source ports      */
#define     DPRO_SW_PATTERNS  0x0002       /* print measure ports     */
//#define     DPRO_SW_GENERAL   0x0004       /* print general info      */
//#define     DPRO_SW_ALL       0x0007       /* print all customer      */
#define     DPRO_SW_PAT_CPM   0x0008       /* show cpm for patterns   */
#define     DPRO_SW_PAT_CALC  0x0010       /* show calcs for patterns */

/* defines for RFp switches from command line */
#define     RFP_SW_NONE       0x0000       /* cleared switch word     */
#define     RFP_SW_PORTS      0x0001       /* print port info         */
#define     RFP_SW_GENS       0x0002       /* print gen info          */
#define     RFP_SW_MEAS_MODE  0x0004       /* print measure info      */
#define     RFP_SW_CALFACTORS 0x0008       /* print calfactor info    */
#define     RFP_SW_INVENTORY  0x0010       /* print gen inventory     */
#define     RFP_SW_TESTHEAD   0x0020       /* print testhead modules  */
#define     RFP_SW_REGISTERS  0x0040       /* print registers         */
#define     RFP_SW_MODULATION 0x0080       /* print modulation        */    
#define     RFP_SW_USER_ALL   (RFP_SW_PORTS | RFP_SW_GENS | RFP_SW_MEAS_MODE | \
                               RFP_SW_CALFACTORS | RFP_SW_INVENTORY | RFP_SW_MODULATION) 
#define     RFP_SW_LTX_ONLY   (RFP_SW_TESTHEAD | RFP_SW_REGISTERS )
#define     RFP_SW_LTX_ALL    (RFP_SW_USER_ALL | RFP_SW_LTX_ONLY)

/* defines for RFmp switches from command line */
#define     RFMP_SW_NONE       0x0000       /* cleared switch word     */
#define     RFMP_SW_PORTS      0x0001       /* print port info         */
#define     RFMP_SW_GENS       0x0002       /* print gen info          */
#define     RFMP_SW_MEAS_MODE  0x0004       /* print measure info      */
#define     RFMP_SW_CALFACTORS 0x0008       /* print calfactor info    */
#define     RFMP_SW_INVENTORY  0x0010       /* print gen inventory     */
#define     RFMP_SW_TESTHEAD   0x0020       /* print testhead modules  */
#define     RFMP_SW_REGISTERS  0x0040       /* print registers         */
#define     RFMP_SW_MODULATION 0x0080       /* print modulation        */    
#define     RFMP_SW_USER_ALL   (RFMP_SW_PORTS | RFMP_SW_GENS | RFMP_SW_MEAS_MODE | \
                               RFMP_SW_CALFACTORS | RFMP_SW_INVENTORY | RFMP_SW_MODULATION) 
#define     RFMP_SW_LTX_ONLY   (RFMP_SW_TESTHEAD | RFMP_SW_REGISTERS )
#define     RFMP_SW_LTX_ALL    (RFMP_SW_USER_ALL | RFMP_SW_LTX_ONLY)

/* Stores a specified range for a status value */

typedef struct _rngs
    {
    FLOAT   low;
    FLOAT   high;
    } RNGS;

/* Stores the format for both the specific value and its header- 
        as used by 'printf' */

typedef struct _htfmt
    {
    const char *top_hdr;   /* the format for the first line of the header for the value */
    const char *bot_hdr;   /* the format for the second line of the header for the value */
    const char *value;     /* the format for the value itself */
    const char *error;     /* the format used to hold the field (with spaces) when value
                            is out of range */
    } HTFMT; 

/* Contains prepared unit modifier or one that is sent in the status structure */
 
typedef struct _units
    {
    const char *str;       /* the prepared string */
    struct httab    *mtch_val;  /* the value out of status structure.. an enumerated type */
    } UNITS;
         
/* Structure of an element of the driving table */

struct httab
    {
    COUNT   id;             /* id of hardware                                      */
    LWORD   type;           /* Type of the value                                   */
    COUNT   offset;         /* Offset, in bytes, of the value in the status struct */
    const char *hdr1;        /* The text of the first line of header for value      */
    const char *hdr2;          /* The text of the second line of header for value     */
    RNGS    *range;         /* The value's range                                   */
    struct httab   *val_tab;       /* Additional info. provided with the value            */
    HTFMT   *format;        /* The output format                                   */
    UNITS   *unit_mod;      /* The unit modifier, if any                           */
    }; 

typedef struct pin_list PIN_LIST;
struct pin_list
    {
    PIN_LIST    *next;
    WORD        pin_no;
    }; 

#ifdef _LTX_PROTOTYPES  

extern COUNT    accum_line (HTTAB *tab, BYTE *ret_val, BOOL dashes);
extern VOID     add_to_plst (WORD value, P_LIST_LL *plst);
extern VOID     combine_plst (P_LIST_LL *oplst, P_LIST_LL *nplst);
extern VOID     combine_del_plst (P_LIST_LL *new_list, P_LIST_LL *old_list);
extern BOOL     check_val (LWORD type, RNGS *range, TYPES *value);
extern VOID     chng_ln_cnt (COUNT ln1, COUNT ln2, COUNT ln3,  ... );
extern VOID     convert_to_mtx (COUNT , BYTE *);
extern VOID     cdel_from_plst (TOK_LINE *line, P_LIST_LL *nplst, P_LIST_LL *oplst, COUNT hw_id);
extern VOID     find_and_del (WORD , P_LIST_LL *);
extern HTTAB   *find_hw (TEXT *str, TOK_LINE *line);
extern P_LIST  *find_pin (WORD , P_LIST_LL *);
extern const char    *get_hw_name (HTTAB *s);
extern VOID     get_val (LWORD type, COUNT offset, TYPES *, BYTE *ret_val);
extern COUNT    hw_to_tmid (COUNT hw_id);
extern VOID     interpret (COUNT , COUNT , BYTE *);
extern BOOL     is_nand (DOUBLE *);
extern BOOL     is_nanf (FLOAT *);
extern BOOL     is_on (LWORD , TYPES *);
extern BOOL     make_plst (TOK_LINE *line, P_LIST_LL *plst, P_LIST_LL **mark_pin, COUNT hw_id);
extern VOID     update_master_switch_value (STA_TYP *s, HW_SWITCH switch_value);
extern WORD     update_switch_value (WORD , WORD hdwr_switch, HW_SWITCH switch_value);
extern BOOL     parse_rf01_switches (TOK_LINE *line, LWORD *sw, STA_TYP *st);
extern BOOL     parse_rf02_switches (TOK_LINE *line, LWORD *sw, STA_TYP *st);
extern BOOL     parse_ap_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_dp_clk_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_dp_ipg_switches (TOK_LINE *line);
extern BOOL     parse_dp_spg_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_dp_chan_switch (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_dp_vms20_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_dp_timeline_switches (TOK_LINE *line);
extern BOOL     parse_dps_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_pm_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_laser_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_th_matrix_switches (TOK_LINE *line);
extern VOID     parse_plst (TOK_LINE *line, P_LIST_LL *plst, TOK_VAL *val, BOOL add_flag, COUNT hw_id);
extern VOID     parse_chan_set (TOK_LINE *line, TOK_VAL *, SET_TYPE_T **set_ptr, WORD max_chan, BOOL add);
extern VOID     make_chan_set (TOK_LINE *line, SET_TYPE_T **set_ptr, WORD max_chan);
extern VOID     del_from_chan_set (TOK_LINE *line, SET_TYPE_T **set_ptr, WORD max_chan);
extern VOID     print_hwval (const char *string, const char *str2, TYPES *value, LWORD type, HTFMT *form, BOOL dashes, const char *unit_mod);
extern VOID     set_end_line (COUNT len); 
extern BOOL     parse_dp_vms8_switches (TOK_LINE *line, STA_TYP *s);
extern BOOL     parse_mclk_switches (TOK_LINE *line, STA_TYP *s);


#else /* not_LTX_PROTOTYPES */ 
extern COUNT    accum_line ();
extern VOID     add_to_plst ();
extern VOID     combine_plst ();
extern VOID     combine_del_plst ();
extern BOOL     check_val ();
extern VOID     chng_ln_cnt ();
extern VOID     convert_to_mtx ();
extern VOID     del_plst ();
extern VOID     cdel_from_plst ();
extern VOID     find_and_del ();
extern HTTAB   *find_hw ();
extern P_LIST  *find_pin ();
extern TEXT    *get_hw_name ();
extern VOID     get_val ();
extern COUNT    hw_to_tmid ();
extern VOID     interpret ();
extern BOOL     is_nand ();
extern BOOL     is_nanf ();
extern BOOL     is_on ();
extern BOOL     make_plst ();
extern VOID     update_master_switch_value ();
extern WORD     update_switch_value ();
extern BOOL     parse_ap_switches ();
extern BOOL     parse_dp_clk_switches ();
extern BOOL     parse_dp_ipg_switches ();
extern BOOL     parse_dp_spg_switches ();
extern BOOL     parse_dp_chan_switch ();
extern BOOL     parse_dp_vms20_switches ();
extern BOOL     parse_dp_timeline_switches ();
extern BOOL     parse_dps_switches ();
extern BOOL     parse_rf01_switches ();
extern BOOL     parse_rf02_switches ();
extern BOOL     parse_pm_switches ();
extern BOOL     parse_laser_switches ();
extern BOOL     parse_th_matrix_switches ();
extern VOID     parse_plst ();
extern VOID     parse_chan_set ();
extern   VOID make_chan_set ();
extern   VOID del_from_chan_set ();
extern VOID     print_hwval ();
extern VOID     set_end_line ();
extern BOOL     parse_dp_vms8_switches ();
extern BOOL     parse_mclk_switches ();
                                                                   

#endif 

#ifdef  _LTX_CXX
    }
#endif

#endif
