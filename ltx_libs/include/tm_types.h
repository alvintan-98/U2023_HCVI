/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988-1998, LTX Corporation, Westwood, MA.
**
**
** tm_types.h - header defining device TMIDs
**
**      The comments following the defines for tm ids define the
**      textual name to be used to identify the TM.  This name
**      should be used consistently so that we always use the same
**      name to identify a TM.
**
**      The routines tmname_to_tmid and tmid_to_tmname translate
**      between the textual names and the ids.  These routines can
**      be found in util/tmid.c and are bound into util.lib
**
**      The table used by these routines is created automatically
**      in util from this file.  The comment format must include
**      the dashes (-) as shown below for the name to be generated.
**      The - notation should only be used for this purpose.
**
** Revision History:
**
**  06-10-04	ptomashe Added TM qfvi
**  06-02-08    cheil   Replaced lib21 with qtmu (TM_EXTM_21)
**  06-02-01    krg     Added EXTM fx_tmu (TM_EXTM_30)
**  05-03-15    mrl     Added TM dighsb
**  05-03-15    mrl     Added TM hcovi
**  02-03-01    jvf     SPR LTXun19945 - Added TM awghr
**  02-02-25    jvf     SPR LTXun19945 - Added TM dighr
**  00-07-19    dlr     Added RFMP tm
**  99-09-01    gjr     Add INVENTORY_TM_LIST
**  98-11-02    gjr     Add RFP tm
**  98-04-28    cheil   Added TM_MCLK.
**  98-04-23    cheil   Added SMS.
**  97-09-22    pk      re install two of the stealth TM ids (needed in dsp_stmts.cxx)
**  97-09-11    pk      remove stealth TM's, add TM_PPC603 (PPC603 base board TM)
**  97-07-03    pk      changed TM id rfcs to rf3g
**  97-05-12    ctucker changed "tmu plus" to "tmu_plus"
**  96-12-05    ken     Added TM_TMU_PLUS
**  96-10-24    pk      Add TM_RFCS
**  96-06-25    ctucker Added TM_AWS to list of TC based TM's.
**  95-07-17    bkd     Added TMUX to list of TC TM's.
**  11/08/93    pk      SPR #3943 - add TM_TVIF01
**  01-08-92    FLB     Added TM_RF02, TM_RF02_1 and TM_RF02_2
**  09-19-91    HCM     Added TM_WBS
**  04-24-91    RTP     Added TM_TEMP_DP_VMS8_READ, TM_TEMP_DP_VMS20_READ
**  04-10-91    pk      add TM_PVI
**  04-02-91    RTP     Added TM_TEMP_DP_VMS8_CAL, TM_TEMP_DP_VMS20_CAL,
**                          TM_SET_DP_VMS8_MODE, and TM_SET_DP_VMS20_MODE
**                          separate but equal dispatch routines for vms8 and vms20
**  03-14-91    RTP     Added a new catagory of virtual hardware for cms calibration
**                          via cadence calling cadence
**  10-15-90    FLB     Added tc as a synonym for the global driver for use by
**                          bifs.
**  09-17-90    FLB     Deleted definition for TM_PM_DUT_MUX since its driver is
**                          being merged with that for the PaceMaker.
**                      Added section for Cadence TM name synonyms.
**                      Changed definitions as follows:
**                              TM_MS    from TM_MS_1          to (MAX_TC_TM + 30)
**                              TM_MS_1  from (MAX_TC_TM + 32) to (MAX_TC_TM + 31)
**                              TM_MS_2  from (MAX_TC_TM + 33) to (MAX_TC_TM + 34)
**                              TM_TMU   from TM_TMU_1         to (MAX_TC_TM + 33)
**                          This allows multiple MS and TMU TMs without the need for
**                          recompile since the definitions for TM_MS and TM_TMU have
**                          not changed.  The other definitions are currently not used.
**                      Moved definitions for TM_WM, TM_WM_1, TM_WM_2, TM_WS, TM_WS_1,
**                          TM_WS_2, and TM_OCS into the Cadence synonym section since
**                          that is where they actually belong.
**                      Changed MTM_CT from 5 to 7 to include the possibility that the
**                          MS and TMU are installed as multiple TMs.
**  06-21-90    FLB     Added TMs AP5 through AP16 to support the new HPC machine.
**  10-03-89    FLB     Changed names of
**                              TM_PM_DUT_MUX   from pm_dut  to pm_dut_mux
**                              TM_TH_MATRIX... from thmx... to th_matrix...
**                              TM_TM_MATRIX    from tm_mtx  to tm_matrix
**                              TM_TC_GLOBAL    from global_drvr to global_driver
**                              TM_DPC          from dpc     to dp
**                          so that they would be as expected in the BIF syntax.
**                      Deleted the name for TM_GLOBAL, is was 'global' since this
**                          is considered an illegal TMid it is best that it remain
**                          unnamed rather than having cadence trip over it as a
**                          possible synonym for TM_TC_GLOBAL.
**  09-29-89    FLB     So that HiT Mixed Signal can have many more TH_MATRIXes
**                          and there is room for additional expansion in the tc-based
**                          TM section:
**
**                              Changed MAX_TC_TM from 15 to 63
**                              Changed TM_MAX_DEVICE_CODE from 63 to 127
**                              Deleted MAX_SGL_TM since it cannot be valid
**                              Changed MTM_CT from 4 to 5 to include RF01
**                              Changed TM_ANALOG_PIN_1... from 16... to (MAX_TC_TM + #)
**                                  so that this type of change will be easier next time
**                              Changed TM_ALL_NO_TC from 63 to TM_MAX_DEVICE_CODE
**                              Changed TM_TC_GLOBAL from 15 to 63
**                              Added TM_TH_MATRIX_03..16 and renumbered most of the
**                                  tc_based TMs to allow for more sensible expansion.
**                          Renumbered all others so that there would be room for 16 APs
**                              and DPSs.  Since they need not be contiguous, this room
**                              can be used for other things as needed.
**  08-23-89    blk     Added laser to the list.
**  07-11-89    JFS     Added TM_RF01_1 and TM_RF01_2 for RF01 drivers to be
**                          multiple
**  06-26-89    JTM     Added TM_RF01 for RF01 driver
**  05-24-89    FLB     Changed TM_TH_MATRIX1 and TM_TH_MATRIX2 to TM_TH_MATRIX_01
**                          and TM_TH_MATRIX_02 respectively since it is expected
**                          that there will be a need for as many as 12 in the future.
**                      Added MTM_CT to expose the number of available multiple TMs.
**                      Changed MAX_MTM_CT to MAX_MTM_MEM_CT so that it would be
**                          more descriptive and less likely confused with MTM_CT.
**  05-19-89    FLB     Added MAX_TM_ALL which has been moved from rrt.h since it
**                          more logically belongs here.
**                      Added MAX_MTM_CT which has been moved from fixrrt.c.
**  05-10-89    FLB     Changed TM_TH_MATRIX2 from 12 to 13 and added TM_TH_MATRIX1
**                          as number 12.  This is to allow support of the new
**                          scheme for controlling the TH matrix cards.  The
**                          TM_TH_MATRIX entry is now considered a multiple TM entry.
**                      Deleted TM_SYNC_PANEL2 (10) and TM_PM_DUT_MUX2 (8) since they
**                          have no meaning and are never used.
*/

#ifndef TM_TYPES_H
#define TM_TYPES_H

/********************************************************************************/
/*  NOTE: There are some tmids that are hard coded as predefined symbols in     */
/*        ltx2/symbol.cxx.  If any change is made to the value of the tmids     */
/*        they must be changed there also                                       */
/********************************************************************************/
#define MAX_TC_TM           100  /* should match TM_TC_GLOBAL */

/*#define MAX_SGL_TM        55 -> 91 but is now obsolete */
#define MAX_MTM_MEM_CT      16
#define MTM_CT               7  /* THMX, AP, DPS, UTM, RF01, MS, TMU */

#define TM_MAX_DEVICE_CODE  255
#define TM_TABLE_SIZE       (TM_MAX_DEVICE_CODE + 1)
#define MAX_TM              TM_TABLE_SIZE
#define MAX_TM_ALL          (2 * MAX_TM)    /* 2 words per entry */
#define TM_ALL              0xFFFF
#define TM_ILLEGAL          0x0000
#define TMID_MAX_NUM        16 /* currently the max number of TMID's is 16 */

#define TM_GLOBAL           0                                    /* No name allowed */
#define TM_SYS_GPIB         1                   /*- sys_gpib     -*/
#define TM_USER_GPIB        2                   /*- gpib         -*/
#define TM_PACEMAKER        3                   /*- pm           -*/
/*define TM_PM_DUT_MUX       4                    pm_dut_mux   -*/
#define TM_SYNC_PANEL       5                   /*- sync         -*/
#define TM_CBITS            8                   /*- cbits        -*/
#define TM_TH_MATRIX        10                  /*- th_matrix    -*/ /* multiple TM */
#define TM_TH_MATRIX_01     11                  /*- th_matrix_01 -*/
#define TM_TH_MATRIX_02     12                  /*- th_matrix_02 -*/
#define TM_TH_MATRIX_03     13                  /*- th_matrix_03 -*/
#define TM_TH_MATRIX_04     14                  /*- th_matrix_04 -*/
#define TM_TH_MATRIX_05     15                  /*- th_matrix_05 -*/
#define TM_TH_MATRIX_06     16                  /*- th_matrix_06 -*/
#define TM_TH_MATRIX_07     17                  /*- th_matrix_07 -*/
#define TM_TH_MATRIX_08     18                  /*- th_matrix_08 -*/
#define TM_TH_MATRIX_09     19                  /*- th_matrix_09 -*/
#define TM_TH_MATRIX_10     20                  /*- th_matrix_10 -*/
#define TM_TH_MATRIX_11     21                  /*- th_matrix_11 -*/
#define TM_TH_MATRIX_12     22                  /*- th_matrix_12 -*/
#define TM_TH_MATRIX_13     23                  /*- th_matrix_13 -*/
#define TM_TH_MATRIX_14     24                  /*- th_matrix_14 -*/
#define TM_TH_MATRIX_15     25                  /*- th_matrix_15 -*/
#define TM_TH_MATRIX_16     26                  /*- th_matrix_16 -*/
#define TM_LASER            27                  /*- laser        -*/
#define TM_TMUX             28                  /*- tmux         -*/
#define TM_AWS              29                  /*- aws          -*/
#define TM_SMS_DIST         30                  /*- sms_dist     -*/
#define TM_MCLK             31                  /*- mclk         -*/
#define TM_AWS_2K           32                  /*- aws2000      -*/
#define TM_EXTM_01          33                  /*- extm_01      -*/
#define TM_EXTM_02          34                  /*- extm_02      -*/
#define TM_EXTM_03          35                  /*- extm_03      -*/
#define TM_EXTM_04          36                  /*- extm_04      -*/
#define TM_EXTM_05          37                  /*- extm_05      -*/
#define TM_EXTM_06          38                  /*- extm_06      -*/
#define TM_EXTM_07          39                  /*- extm_07      -*/
#define TM_EXTM_08          40                  /*- awghs        -*/
#define TM_EXTM_09          41                  /*- hvvi         -*/
#define TM_EXTM_10          42                  /*- fcs          -*/
#define TM_EXTM_11          43                  /*- vx_gto       -*/
#define TM_EXTM_12          44                  /*- dctm         -*/
#define TM_EXTM_13          45                  /*- digital      -*/
#define TM_EXTM_14          46                  /*- dighr        -*/
#define TM_EXTM_15          47                  /*- awghr        -*/
#define TM_EXTM_16          48                  /*- hss          -*/
#define TM_EXTM_17          49                  /*- extm_op1     -*/
#define TM_EXTM_18          50                  /*- dpro         -*/
#define TM_EXTM_19          51                  /*- fx1          -*/
#define TM_EXTM_20          52                  /*- sia          -*/
#define TM_EXTM_21          53                  /*- qtmu         -*/
#define TM_EXTM_22          54                  /*- pp           -*/
#define TM_EXTM_23          55                  /*- ps           -*/
#define TM_EXTM_24          56                  /*- gto_m        -*/
#define TM_EXTM_25          57                  /*- hcovi        -*/
#define TM_EXTM_26          58                  /*- dighsb       -*/
#define TM_EXTM_27          59                  /*- awghsb       -*/
#define TM_EXTM_28          60                  /*- src          -*/
#define TM_EXTM_29          61                  /*- msr          -*/

#define TM_EXTM_30          62                  /*- fx1_tmu      -*/
#define TM_EXTM_31          63                  /*- qfvi	 -*/
#define TM_EXTM_32          64                  /*- cbit         -*/
#define TM_EXTM_33          65                  /*- hsio         -*/
#define TM_EXTM_34          66                  /*- serdes       -*/
#define TM_EXTM_35          67                  /*- available    -*/
#define TM_EXTM_36          68                  /*- available    -*/
#define TM_EXTM_37          69                  /*- available    -*/
#define TM_EXTM_38          70                  /*- available    -*/
#define TM_EXTM_39          71                  /*- available    -*/
#define TM_EXTM_40          72                  /*- available    -*/
#define TM_EXTM_41          73                  /*- available    -*/
#define TM_EXTM_42          74                  /*- available    -*/
#define TM_EXTM_43          75                  /*- available    -*/
#define TM_EXTM_44          76                  /*- available    -*/
#define TM_EXTM_45          77                  /*- available    -*/
#define TM_EXTM_46          78                  /*- available    -*/
#define TM_EXTM_47          79                  /*- available    -*/
#define TM_EXTM_48          80                  /*- available    -*/
#define TM_EXTM_49          81                  /*- available    -*/
#define TM_EXTM_50          82                  /*- available    -*/
#define TM_EXTM_51          83                  /*- available    -*/
#define TM_EXTM_52          84                  /*- available    -*/
#define TM_EXTM_53          85                  /*- available    -*/
#define TM_EXTM_54          86                  /*- available    -*/
#define TM_EXTM_55          87                  /*- available    -*/
#define TM_EXTM_56          88                  /*- available    -*/
#define TM_EXTM_57          89                  /*- available    -*/
#define TM_EXTM_58          90                  /*- available    -*/
#define TM_EXTM_59          91                  /*- available    -*/
#define TM_EXTM_60          92                  /*- available    -*/
#define TM_EXTM_61          93                  /*- available    -*/
#define TM_EXTM_62          94                  /*- available    -*/
#define TM_EXTM_63          95                  /*- available    -*/
#define TM_EXTM_64          96                  /*- available    -*/

/* reserve an alias for the digital driver (formerly vx) */
#define TM_VX_DRIVER        TM_EXTM_13

/*  Would like to keep the extm's as a group since ltx2/extm_stmts.c and
 *  tc-drivers/extmc. have table arrays to support multiple TM's so for
 *  adding more TM_EXTM's try to leave space after TM_EXTM_10.
 *
 *  If you need to add a TC TM, work your way back from TM_RS232 --RJN
 *
 *  Also, if you change the values of any of the TM_EXTM_xx ID's, you also
 *  need to change it in extm_tm_types.h which has copies of these defines
 *  that are used in the extm_syntax_compiler.
 *
 * EXTM_LAST_TM must be set to tha last EXTM #
 */

/* TM_EXTM_01-10 are reserved for RJN style extm_syntax
 * TM_EXTM_11 and beyond are for DUANS new API extm_syntax
 */


#define EXTM_FIRST_TM     TM_EXTM_01
#define EXTM_LAST_TM      TM_EXTM_64
#define NUM_EXTM_DRIVERS (EXTM_LAST_TM - EXTM_FIRST_TM + 1)

/* for new extm API */

#define EXTM_FIRST_NEW_TM     TM_EXTM_11
#define NUM_NEW_EXTM_DRIVERS (EXTM_LAST_TM - EXTM_FIRST_NEW_TM + 1)


#define TM_RFMP_QUAD_PORT   97                  /*- rfmp_quad_port -*/
#define TM_RS232            98                  /*- rs232          -*/
#define TM_TM_MATRIX        99                  /*- tm_matrix      -*/
#define TM_TC_GLOBAL        100                 /*- global_driver  -*/

#define TM_ANALOG_PIN_1     (MAX_TC_TM +  1)    /*- ap1          -*/
#define TM_ANALOG_PIN_2     (MAX_TC_TM +  2)    /*- ap2          -*/
#define TM_ANALOG_PIN_3     (MAX_TC_TM +  3)    /*- ap3          -*/
#define TM_ANALOG_PIN_4     (MAX_TC_TM +  4)    /*- ap4          -*/
#define TM_ANALOG_PIN_5     (MAX_TC_TM +  5)    /*- ap5          -*/
#define TM_ANALOG_PIN_6     (MAX_TC_TM +  6)    /*- ap6          -*/
#define TM_ANALOG_PIN_7     (MAX_TC_TM +  7)    /*- ap7          -*/
#define TM_ANALOG_PIN_8     (MAX_TC_TM +  8)    /*- ap8          -*/
#define TM_ANALOG_PIN_9     (MAX_TC_TM +  9)    /*- ap9          -*/
#define TM_ANALOG_PIN_10    (MAX_TC_TM + 10)    /*- ap10         -*/
#define TM_ANALOG_PIN_11    (MAX_TC_TM + 11)    /*- ap11         -*/
#define TM_ANALOG_PIN_12    (MAX_TC_TM + 12)    /*- ap12         -*/
#define TM_ANALOG_PIN_13    (MAX_TC_TM + 13)    /*- ap13         -*/
#define TM_ANALOG_PIN_14    (MAX_TC_TM + 14)    /*- ap14         -*/
#define TM_ANALOG_PIN_15    (MAX_TC_TM + 15)    /*- ap15         -*/
#define TM_ANALOG_PIN_16    (MAX_TC_TM + 16)    /*- ap16         -*/
#define TM_ANPIN_1          TM_ANALOG_PIN_1     /*- analog_pin_1 -*/
#define TM_ANPIN_2          TM_ANALOG_PIN_2     /*- analog_pin_2 -*/
#define TM_ANPIN_3          TM_ANALOG_PIN_3     /*- analog_pin_3 -*/
#define TM_ANPIN_4          TM_ANALOG_PIN_4     /*- analog_pin_4 -*/
#define TM_DPS_1            (MAX_TC_TM + 17)    /*- dps1         -*/
#define TM_DPS_2            (MAX_TC_TM + 18)    /*- dps2         -*/

#define TM_MS               (MAX_TC_TM + 30)    /*- ms           -*/ /* multiple TM sometimes */
#define TM_MS_1             (MAX_TC_TM + 31)    /*- ms1          -*/
#define TM_MS_2             (MAX_TC_TM + 32)    /*- ms2          -*/

#define TM_TMU              (MAX_TC_TM + 33)    /*- tmu          -*/ /* multiple TM sometimes */
#define TM_TMU_1            (MAX_TC_TM + 34)    /*- tmu1         -*/
#define TM_TMU_2            (MAX_TC_TM + 35)    /*- tmu2         -*/

#define TM_PH_CONTROL       (MAX_TC_TM + 36)    /*- ph           -*/
#define TM_USER_TM_1        (MAX_TC_TM + 37)    /*- utm1         -*/
#define TM_USER_TM_2        (MAX_TC_TM + 38)    /*- utm2         -*/
#define TM_USER_TM_3        (MAX_TC_TM + 39)    /*- utm3         -*/
#define TM_USER_TM_4        (MAX_TC_TM + 40)    /*- utm4         -*/
#define TM_USER_TM_5        (MAX_TC_TM + 41)    /*- utm5         -*/
#define TM_USER_TM_6        (MAX_TC_TM + 42)    /*- utm6         -*/
#define TM_USER_TM_7        (MAX_TC_TM + 43)    /*- utm7         -*/
#define TM_USER_TM_8        (MAX_TC_TM + 44)    /*- utm8         -*/

#define TM_TMU_PLUS         (MAX_TC_TM + 45)    /*- tmu_plus     -*/
#define TM_RF3G             (MAX_TC_TM + 46)    /*- rf3g         -*/
#define TM_PPC603           (MAX_TC_TM + 47)    /*- ppc603        */
#define TM_RFP              (MAX_TC_TM + 48)    /*- rfp          -*/

#define TM_WBS              (MAX_TC_TM + 49)    /*- wbs          -*/ /* should be 59 when STEALTHs are gone */

#define TM_RF02             (MAX_TC_TM + 50)    /*- rf02         -*/ /* multiple TM */
#define TM_RF02_1           (MAX_TC_TM + 51)    /*- rf02_1       -*/
#define TM_RF02_2           (MAX_TC_TM + 52)    /*- rf02_2       -*/

#define TM_RF01             (MAX_TC_TM + 53)    /*- rf01         -*/ /* multiple TM */
#define TM_RF01_1           (MAX_TC_TM + 54)    /*- rf01_1       -*/
#define TM_RF01_2           (MAX_TC_TM + 55)    /*- rf01_2       -*/

#define TM_PVI              (MAX_TC_TM + 56)    /*- pvi          -*/
#define TM_TVIF01           (MAX_TC_TM + 57)    /*- tvif         -*/

#define TM_SET_DP_VMS8_MODE  (MAX_TC_TM + 59)   /*- dp_vms8_mode  -*/ /* set VMS8 mode to instruction  */
#define TM_DPC              (MAX_TC_TM + 60)    /*- dp           -*/
#define TM_ANALOG_PIN       (MAX_TC_TM + 61)    /*- ap           -*/ /* multiple TM */
#define TM_ANPIN            TM_ANALOG_PIN       /*- analog_pin   -*/ /* multiple TM */
#define TM_DPS              (MAX_TC_TM + 62)    /*- dps          -*/ /* multiple TM */
#define TM_USER_TM          (MAX_TC_TM + 63)    /*- utm          -*/ /* multiple TM */
#define TM_SET_DP_VMS20_MODE (MAX_TC_TM + 64)   /*- dp_vms20_mode -*/ /* set VMS20 mode to instruction */

#define TM_SMS              (MAX_TC_TM + 65)    /*- sms          -*/
#define TM_SMS_1            (MAX_TC_TM + 66)    /*- sms1         -*/ /* multiple TM */
#define TM_SMS_2            (MAX_TC_TM + 67)    /*- sms2         -*/ /* multiple TM */
#define TM_SMS_3            (MAX_TC_TM + 68)    /*- sms3         -*/ /* multiple TM */
#define TM_SMS_4            (MAX_TC_TM + 69)    /*- sms4         -*/ /* multiple TM */
#define TM_SMS_5            (MAX_TC_TM + 70)    /*- sms5         -*/ /* multiple TM */
#define TM_SMS_6            (MAX_TC_TM + 71)    /*- sms6         -*/ /* multiple TM */
#define TM_SMS_7            (MAX_TC_TM + 72)    /*- sms7         -*/ /* multiple TM */
#define TM_SMS_8            (MAX_TC_TM + 73)    /*- sms8         -*/ /* multiple TM */
#define TM_SMS_9            (MAX_TC_TM + 74)    /*- sms9         -*/ /* multiple TM */
#define TM_SMS_10           (MAX_TC_TM + 75)    /*- sms10        -*/ /* multiple TM */
#define TM_SMS_11           (MAX_TC_TM + 76)    /*- sms11        -*/ /* multiple TM */
#define TM_SMS_12           (MAX_TC_TM + 77)    /*- sms12        -*/ /* multiple TM */
#define TM_SMS_13           (MAX_TC_TM + 78)    /*- sms13        -*/ /* multiple TM */
#define TM_SMS_14           (MAX_TC_TM + 79)    /*- sms14        -*/ /* multiple TM */
#define TM_SMS_15           (MAX_TC_TM + 80)    /*- sms15        -*/ /* multiple TM */
#define TM_SMS_16           (MAX_TC_TM + 81)    /*- sms16        -*/ /* multiple TM */

#define TM_PPS              (MAX_TC_TM + 82)    /*- pps          -*/
#define TM_CPS              (MAX_TC_TM + 83)    /*- cps          -*/

#define TM_DPRO             (MAX_TC_TM + 84)    /*- dsp_receive  -*/

#define TM_RFMP             (MAX_TC_TM + 85)    /*- rfmp         -*/

/* This is not a TM but is used as a key for 'all_configurator_rules' to indicate
 * a split AP crate. This is done in tcif where-by the 'DRIVER_ap_split_key' IU
 * is added to the board information if an AP split crate is present.
 */
#define TM_AP_SPLIT_KEY     (MAX_TC_TM + 86)    /*- ap_split_key -*/

#define TM_ALL_NO_TC        TM_MAX_DEVICE_CODE  /*- all_no_tc    -*/
#define TM_ALL_HW           TM_ALL_NO_TC        /*- hw_all       -*/

/************************************************/
/* Synonyms used by the Test Statement Compiler */
/************************************************/

#define TM_DUT              TM_PACEMAKER        /*- dut          -*/
#define TM_TH               TM_TH_MATRIX        /*- th           -*/ /* multiple TM */
#define TM_OCS              TM_PH_CONTROL       /*- ocs          -*/

#define TM_WM_1             TM_MS_1             /*- wm1          -*/
#define TM_WM_2             TM_MS_2             /*- wm2          -*/
#define TM_WM               TM_MS               /*- wm           -*/
#define TM_WS_1             TM_MS_1             /*- ws1          -*/
#define TM_WS_2             TM_MS_2             /*- ws2          -*/
#define TM_WS               TM_MS               /*- ws           -*/
/*jrm*/
#define TM_DC100            TM_DPS_1            /*- dc100        -*/
/*jrm*/
#define TM_PHIF             TM_PH_CONTROL       /*- phif         -*/
#define TM_PH_RS232         TM_PH_CONTROL       /*- ph_rs232     -*/
#define TM_SWAP_BLOCK       TM_PH_CONTROL       /*- swap_block   -*/
#define TM_SOCKET_ADAPTER   TM_PH_CONTROL       /*- socket_adapter -*/

#define TM_TC               TM_TC_GLOBAL        /*- tc           -*/

/**********************************************************************************/
/* This is the list of TMs which have the iu_database sent to them (PowerPC only) */
/**********************************************************************************/
#define INVENTORY_TM_LIST  { TM_RFP, TM_SMS, TM_RF3G, TM_PPS, TM_CPS, TM_RFMP }

#endif /* TM_TYPES_H */
