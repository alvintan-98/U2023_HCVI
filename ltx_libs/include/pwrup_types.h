/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 *
 * include/pwrup_types.h
 *  
 *  Used to build token table 'device_types' used for parsing the user_config
 *  file during system power up.  Format of comments containing -'s are required
 *  since they define the text string to be found while parsing the user_config
 *  file.  Please try to make the names here correspond to those in pwrup.h
 *
 *  Revision History:
 * 
 *  03-05-14    jvf     SPR LTXun25942 - Added new SMS HS2 Pin Card (865-3031)
 *  03-01-29    jvf     SPR LTXun25277 - Added new SMS HS+ Pin Card (865-3036)
 *  01-11-15    jvf     SPR LTXun19128 - Added new SMS Digital board (865-2289)
 *  01-06-07    jvf     SPR LTXun17139 - Added SMS IF Analog Board (865-2241)
 *  01-04-27    dlr     Modified VX4 types
 *  01-03-08    yam     Added TH_HF_MOD_16_MOD
 *  01-01-17    vas     Added CRATE_TH_VX4_HF and VX4 Boards
 *  00-08-16    dlr     Added TH_RFMP_BIDIR_MODULE 
 *  00-07-19    dlr     Added RFMP controller entry
 *  00-06-29    alam    Added Action Bus
 *  00-02-04    jcp     Added VX500 and VX125 crates.
 *  99-10-08    aday    Added SMS_ANALOG_Hx_xO boards for hardware licensing
 *  99-10-04    yam     Added TH_SMHT_64_CRATE as one of  ht head configurations
 *                      to accomodate 64AP/32DP setting.
 *  99-07-29    yam     Added CBITS_64_64 for SCANAII
 *  99-06-21    yam     Added the following crate/board for SCANAII
 *                            SCANAII_CRATE
 *                            PSH_2X_15V
 *                            PSH_12V_5V_2V
 *                            PSH_48V_48V_48V
 *  98-04-23    cheil   Added Fusion HF Test Head crate and cards that go with it.
 *  97-08-24    pk      change RF_3000 -> RF_3G
 *  97-07-28    gjr     added UTH_HT_VMS_MUX card.
 *  97-05-12    pk      add 24/04, 24/16 versions of the CS test head backplane, as well
 *                          as CS User test head cards
 *  97-03-17    pk      add RF/CS controller, PM-GPIB interface defninitions
 *  96-11-21    rtp     For hsdp, changed MASTER_CLK_CIF_PLUS to DEV_MASTER_CLK_CIF_HS 
 *  96-10-13    pk      add Synchro-CS test head backplane, pin cards
 *  96-08-29    jec     For hsdp, added DEV_MASTER_CLK_CIF_PLUS 
 *  96-08-07    gjr     Moved the boards RF02_UTM_CONTROL and
 *                      RF02_AUDIO_IF to the obsoleted list.
 *  96-03-07    gjr     Added all the boards from DEV_AC_TH_AP_CBIT_JUMPER to
 *                            DEV_UTM_DTM_MH_CONTROL to bring this file into
 *                            agreement with the pwrup.h file.
 *  96-02-29    gjr     SPR #8320 - added DEV_UTH_WBS_HT
 *  96-02-29    gjr     SPR #8296 - added DEV_DPS100 
 *  95-06-07    JEC     SPR #6884 - add DEV_TH_VMATRIX
 *  02/07/95    pk      SPR #6280 - add Big Cut Th Crate Changes
 *  02/03/95    pk      add DEV_TH_SM_TMU_MUX
 *  01/19/95    pk      SPR #6185 - add Time Analyzer test head card
 *  08/04/94    pk      SPR #5760 - add new CBX/CIF board types
 *  07/11/94    pk      add TC_CRATE_2, TC_CRATE_2_PSC
 *  04/04/94    pk      SPR #5240 - add  IGEN_CIF_2 support
 *  03/07/94    pk      add Single Bay Digital Crate, SCANA crate definitions
 *  02/14/94    pk      add SYNC_AC_160 test head board types
 *  01/04/94    pk      SPR #4119 - add high voltage ring applications boards
 *  11/23/93  Dan & bkd Added CRATE_AP_96PIN, DEV_AP_OCTAL_SOURCE, & DEV_APC_CIF
 *  11/04/93    pk      SPR #3943 - add TVIF01
 *  11/04/93    pk      SPR #4234 - add UTH_FILTER_AC_1_CHAN, UTH_FILTER_AC_2_CHAN
 *  07-15-93    Dan     Added DEV_TH_SM_VMS320_JUMPER
 *  06-17-93    Dan     Added CRATE_FMT_PLUS for the new Synchro Plus crate to support SSD.
 *                      Also added DEV_PSH_1X_15V & DEV_PSH_0V_24V_15V as legal names.
 *  02-22-93    JEC     Added DEV_DIG_SSD_AB, DEV_DIG_SSD_C, DEV_DIG_SSD_D for SSD.
 *  02-19-93    JEC     Added DEV_TH_DIG_HIPER_PIN for hiper card.
 *  05-04-92    FLB     Added DEV_RF02_UTM_CONTROL, DEV_RF02_AUDIO_IF and 
 *                          DEV_RF02_GEN_IF per SPR 2367.
 *  03-11-92    FLB     Added DEV_TH_DP_TERMINATOR per spr 2143
 *  02-24-92    RTP     Added DEV_DSP_HR_CIF_ANALOG, DEV_TH_DSP_HR_BUFFER, and
 *                          DEV_TH_SM_DSP_HR_BUFFER
 *  01-30-92    FLB     Added DEV_TH_WBS and DEV_WBS_PADDLE per spr 1985
 *  12/12/91    pk      Add DEV_PVI_NMUX_240_50 (merge PVI with 4.4)
 *  91-11-18    jfs     ANSI Conversion.
 *  11-02-91    FLB     Added definition for DEV_DIG_HSC_CIFD
 *  05-03-91    TGA     Added DEV_PVI_CONTROL/PSC/PS/UMUX/TH...etc. and CRATE_OPTION
 *                          for the option crate.
 *  04-11-91    FLB     Changed DEV_TCAL and DEV_TCAL_CIF to DEV_SPG_64K and
 *                          DEV_SPG_CIF respectively per SPR 978 request.
 *  02-08-91    FLB     Added DEV_PSH_29V_24V_15V_HD to support new supply needed
 *                          for HV DP.
 *  02-06-91    FLB     Added support for TH_CBITS to identify the new AC_TH_AP_CBIT
 *                          jumper card in case a new driver is needed.
 *  01-23-91    FLB     Added support for TH_RF01_PIN since it has become a product 
 *                          rather than a user test head board.
 *  12-11-90    FLB     Added DEV_DTM_CIF to support the existance of this new type of
 *                          board which is used for muxing the DTM.
 *  10-22-90    FLB     Added CRATE_FMT_W_CDM and DEV_CDM_CIF in support of new
 *                          formatter crate.
 *  10-03-90    FLB     Added DEV_MISSING and DEV_UNCONFIGURED to help with new
 *                          powerup logic for configuring TMs.
 *  09-25-90    FLB     Added DEV_TH_DIGITAL_HV_PIN.
 *  08-30-90    AMM     Changed DEV_TH_AP_A (obsolete) to DEV_TH_SMHPC_BACKPLANE
 *  08-27-90    AMM     Added new HPC crate types 
 *  11-17-89    FLB     Changed CRATE_TH_HMS to CRATE_TH_48_HMS and added CRATE_TH_72_HMS
 *                          so that these two types of configurations can be 
 *                          distinguished from one another.
 *                      Changed the name text of CRATE_TH_48_HMS and CRATE_TH_96_HMS
 *                          from TH_HMS_CRATE and TH_96_HMS_CRATE to TH_SMHT_48_CRATE
 *                          and TH_SMHT_96_CRATE respectively.
 *  11-08-89    FLB     Added DEV_LASER_IF so that the laser interface can be installed
 *                          in pin crates and cause the laser driver to be initialized.
 *  10-27-89    FLB     Deleted DEV_PSH_CTRL since it has been replaced by 
 *                          DEV_PSH_CONTROL as approved by Doug Kelch.
 *  10-23-89    FLB     Added DEV_TH_POWER_ADAPTER, DEV_TH_DSP_BUFFER, DEV_PSH_CONTROL,
 *                          and DEV_TH_DIGITAL_PIN to support HMS.
 *  10-18-89    FLB     Added CRATE_TH_HMS and CRATE_TH_96_HMS and changed
 *                          MAX_CRATE_TYPE from 10 to 12 to support HMS.
 *  07-26-89    FLB     Changed 'DEV_PM_PLL *- PM_PLL -*' to 
 *                          'DEV_PM_CLK_GEN *- PM_CLK_GEN -*' since it is more than
 *                          just a PLL so its identification has been changed.
 *  07-06-89    FLB     Added CRATE_RF and incremented MAX_CRATE_TYPE by one.
 *                      Added DEV_VMS_08_FMT and DEV_VMS_20_FMT.  DEV_VMS_20_FMT is
 *                          merely a synonym for DEV_DSP_FMT for backward compatability.
 *                      Added DEV_RF01_UTM_CONTROL, DEV_RF01_AUDIO_IF, and DEV_RF01_GEN_IF
 *                          for the RF01 device definitions.
 *                      Added DEV_UTM_DTM_CONTROL, DEV_UTM_DTM_ANA, DEV_UTM_DTM_ANA2,
 *                          DEV_UTH_HSXMIT, DEV_UTH_LSXMIT, DEV_UTH_RECV, DEV_UTH_RF01,
 *                          DEV_UTH_HSDR, DEV_UTH_MATRIX, DEV_UTH_QDCL, DEV_UTH_SAMPVM,
 *                          DEV_UTH_SERVO_CMP, and DEV_UTH_VREF so that these devices
 *                          may be correctly be placed in user_config files.
 *  05-24-89    FLB     Added above comment explaining the need for special comments.
 *                      Added definitions for CRATE_ILLEGAL and DEV_ILLEGAL so that
 *                          there would be something to use during initialization.
 *  03-10-89    Ross    - added DSP_CIF_ANALOG (dsp module)
 *  01-28-89    Ross    - added type for Synchromaster formatter
 *  01-17-89    Ross    - added type for Synchromaster test head
 */


#ifndef PWRUP_TYPES_H
#define PWRUP_TYPES_H

#define CRATE_ILLEGAL            0
#define DEV_ILLEGAL              0
#define DEV_MISSING         0x7fff
#define DEV_UNCONFIGURED    0x7ffe

#define FUSION_CRATE_MIN        80
#define COOLER_CRATE_NUM        80
#define FIRST_DIG_CRATE         81
#define VX250_DIG0_CRATE_NUM    81
#define VX250_DIG1_CRATE_NUM    82
#define VX250_DIG2_CRATE_NUM    83
#define VX250_DIG3_CRATE_NUM    84
#define LAST_DIG_CRATE          84
#define FUSION_CRATE_MAX        84
#define Is_Digital_Crate(cc)    ((cc >= FIRST_DIG_CRATE) && (cc <= LAST_DIG_CRATE))

#define EXTM_MAX_CRATE          	120
#define EXTM_FIRST_CRATE       		 99
#define EXTM_CRATE_NUM         		 99
#define CX_CRATE_NUM            	100
#define CX_TESTHEAD_CRATE_NUM   	101
#define CTMU_3G_CRATE_NUM       	102
#define TMU_CRATE_NUM           	103
#define GENERIC_CRATE_NUM           104
#define GENERIC_TESTHEAD_CRATE_NUM  105
#define EXTM_LAST_CRATE         	105 
#define Is_Extm_Crate(cc)       	((cc >= EXTM_FIRST_CRATE) && (cc <= EXTM_LAST_CRATE))

/* Hss crate.  Keep clear of extm's by going above testheads */
#define HSS_BUS_CRATE           132

#define LAST_FUSION_CRATE       132

#define MAX_POSSIBLE_CRATE   LAST_FUSION_CRATE

#define GENERIC_TESTHEAD_BP_SLOT_NUM  255

#define BP_SLOT_NUM(cr_num) (cr_num == GENERIC_TESTHEAD_CRATE_NUM ? GENERIC_TESTHEAD_BP_SLOT_NUM : 0)

#define TEST_HEAD_INVENTORY "TestHeadInventory"
#define RACK_INVENTORY 		"RackInventory"
#define HSS_INVENTORY 		"HSSInventory"
#define BASELINES 			"Baselines"
#define INFRASTRUCTURE		"Infrastructure"

extern const char* pwrup_config_file();

/*define none pseudo crate, Is_Legal_Crate is defined in cctm_conv.h*/
#define Not_Fusion_Pseudo_Crate(cc)   (Is_Legal_Crate(cc) || Is_Digital_Crate(cc) || Is_Extm_Crate(cc) || (cc == HSS_BUS_CRATE))
#define Is_Fusion_Pseudo_Crate(cc)    (!Not_Fusion_Pseudo_Crate(cc))

/* Reference info: HT head  = "TH_HT..." or "HMS"
                   HiT head = "TH_..."
                   AC head  = "TH_SM..."
                   High Pin Count AC = "TH_SM_HPC..."
*/

/* Crate types. - Note: if there is more than one space between "#define"
                        and "CRATE", the entry won't end up in the token table. 
 */
#define CRATE_TC                        1                       /*- TC_CRATE -*/
#define CRATE_TH                        2                       /*- TH_CRATE -*/
#define CRATE_PIN                       3                       /*- PIN_CRATE -*/
#define CRATE_ANALOG                    4                       /*- ANALOG_CRATE -*/
#define CRATE_TH_96                     5                       /*- TH_96_CRATE -*/
#define CRATE_DPS                       6                       /*- DPS_CRATE -*/
#define CRATE_PAT                       7                       /*- PATTERN_CRATE -*/
#define CRATE_TH_SM                     8                       /*- TH_SM_CRATE -*/
#define CRATE_FMT                       9                       /*- FORMATTER_CRATE -*/
#define CRATE_FMT_W_CDM                10                       /*- FORMATTER_CRATE_W_CDM -*/
#define CRATE_RF                       11                       /*- RF_CRATE -*/
#define CRATE_TH_48_HMS                12                       /*- TH_SMHT_48_CRATE -*/     /* part 1812 var 1 */
#define CRATE_TH_72_HMS                13                       /*- TH_SMHT_72_CRATE -*/     /* part 1812 var 2 */
#define CRATE_TH_96_HMS                14                       /*- TH_SMHT_96_CRATE -*/     /* part 1812 var 3 */
#define CRATE_TH_HPC                   15                       /*- TH_SMHPC_CRATE -*/       /* 288 pins       */
#define CRATE_TH_HPC_240               16                       /*- TH_SMHPC_240_CRATE -*/   /* 240 pins (alt) */
#define CRATE_OPTION                   17                       /*- OPTION_CRATE -*/
#define CRATE_FMT_PLUS                 18                       /*- FORMATTER_CRATE_PLUS -*/
#define CRATE_AP_96PIN                 19                       /*- AP_96PIN_CRATE -*/
#define CRATE_TH_AC_160                20                       /*- TH_AC_160_CRATE -*/
#define CRATE_SCANA                    21                       /*- SCANA_CRATE     -*/
#define CRATE_SBD_DIG_16               22                       /*- SBD_DIG16_CRATE -*/
#define CRATE_SBD_DIG_32               23                       /*- SBD_DIG32_CRATE -*/
#define CRATE_TC_2                     24                       /*- TC_CRATE_2 -*/
#define CRATE_TH_HT_48_BC              25                       /*- TH_SMHT_48_BC_CRATE -*/
#define CRATE_TH_HT_72_BC              26                       /*- TH_SMHT_72_BC_CRATE -*/
#define CRATE_TH_HT_96_BC              27                       /*- TH_SMHT_96_BC_CRATE -*/
#define CRATE_TH_AC_96_BC              28                       /*- TH_SM_BC_CRATE -*/
#define CRATE_TH_AC_160_BC             29                       /*- TH_AC_160_BC_CRATE -*/
#define CRATE_TH_CS_24_04              30                       /*- CRATE_TH_CS_24_04 -*/
#define CRATE_TH_CS_24_16              31                       /*- CRATE_TH_CS_24_16 -*/
#define CRATE_FUSION_VME               32                       /*- FUSION_VME_CRATE -*/
#define CRATE_TH_FUSION_HF             33                       /*- TH_FUSION_HF -*/
#define CRATE_L2L_COOLER               34                       /*- FUSION_L2L_COOLER -*/
#define CRATE_DIG0                     35                       /*- VX250_DIG0 -*/
#define CRATE_DIG1                     36                       /*- VX250_DIG1 -*/
#define CRATE_DIG2                     37                       /*- VX250_DIG2 -*/
#define CRATE_DIG3                     38                       /*- VX250_DIG3 -*/
#define CRATE_TH_HF                    39                       /*- TH_HF -*/
#define CRATE_TH_PROTO_HF              40                       /*- TH_PROTO_HF -*/
#define CRATE_TH_HF_VMS                41                       /*- TH_HF_VMS -*/
#define CRATE_TH_PROTO_HF_VMS          42                       /*- TH_PROTO_HF_VMS -*/
#define CRATE_SMS                      43                       /*- SMS_CRATE -*/
#define CRATE_SCANAII                  44                       /*- SCANAII_CRATE -*/
#define CRATE_TH_64_HMS                45                       /*- TH_SMHT_64_CRATE -*/     /* part 1812 var 4 */
#define CRATE_TH_HT_64_BC              46                       /*- TH_SMHT_64_BC_CRATE -*/
#define CRATE_DIG4                     47                       /*- VX125_DIG0 -*/
#define CRATE_DIG5                     48                       /*- VX125_DIG1 -*/
#define CRATE_DIG6                     49                       /*- VX125_DIG2 -*/
#define CRATE_DIG7                     50                       /*- VX125_DIG3 -*/
#define CRATE_DIG8                     51                       /*- VX500_DIG0 -*/
#define CRATE_DIG9                     52                       /*- VX500_DIG1 -*/
#define CRATE_DIG10                    53                       /*- VX500_DIG2 -*/
#define CRATE_DIG11                    54                       /*- VX500_DIG3 -*/
#define CRATE_TH_HF_VX4                55                       /*- TH_HF_VX4 -*/
#define CRATE_TH_HF_16_MOD             56                       /*- TH_HF_16_MOD -*/
#define CRATE_CX                       57                       /*- CX_CRATE -*/
#define CRATE_CX_TESTHEAD              58                       /*- CX_TESTHEAD -*/
#define CRATE_EXTM                     59                       /*- EXTM_CRATE -*/
#define CRATE_GPIB_OP                  60                       /*- GPIB_OP_CRATE -*/
#define CRATE_HSS_BUS                  61                       /*- HSS_BUS -*/
#define CRATE_TH_HF_VX5                62                       /*- TH_HF_VX5 -*/
#define CRATE_TH_HF_VX4_2              63                       /*- TH_HF_VX4_2 -*/
#define CRATE_TH_HF_VX6                64                       /*- TH_HF_VX6 -*/
#define CRATE_TMU_EXTM                 65                       /*- TMU_CRATE -*/
#define CRATE_TH_HF_VX5_EPC            66                       /*- TH_HF_VX5_EPC -*/
#define CRATE_TH_HF_VX5_EPC            66                       /*- TH_HF_VX5_EPC -*/
#define CRATE_GENERIC                  67                       /*- GENERIC_CRATE -*/
#define CRATE_GENERIC_TESTHEAD         68                       /*- GENERIC_TESTHEAD -*/
#define MAX_CRATE_TYPE                 68
                                      
/* Board names.  - Note: if there is more than one space between "#define"
                        and "DEV", the entry won't end up in the token table. 
                      
 */                                   
#define DEV_AP_CONTROL                  (MAX_CRATE_TYPE + 1)    /*- AP_CONTROL -*/
#define DEV_AP_SOURCE                   (MAX_CRATE_TYPE + 2)    /*- AP_SOURCE -*/
#define DEV_AP_SOURCE_A                 (MAX_CRATE_TYPE + 3)    /*- AP_SOURCE_A -*/
#define DEV_CBITS_64                    (MAX_CRATE_TYPE + 4)    /*- CBITS -*/
#define DEV_CRATE_CONTROL               (MAX_CRATE_TYPE + 5)    /*- CRATE_CONTROL -*/
#define DEV_DBIF                        (MAX_CRATE_TYPE + 6)    /*- DBIF -*/
#define DEV_DPS                         (MAX_CRATE_TYPE + 7)    /*- DPS -*/
#define DEV_DPS_CONTROL                 (MAX_CRATE_TYPE + 8)    /*- DPS_CONTROL -*/
#define DEV_EBIF                        (MAX_CRATE_TYPE + 9)    /*- EBIF -*/
#define DEV_LBIF                        (MAX_CRATE_TYPE + 10)   /*- LBIF -*/
#define DEV_MBIF                        (MAX_CRATE_TYPE + 11)   /*- MBIF -*/
#define DEV_MS_ANALOG                   (MAX_CRATE_TYPE + 12)   /*- MS_ANALOG -*/
#define DEV_MS_RELAY                    (MAX_CRATE_TYPE + 13)   /*- MS_RELAY -*/
#define DEV_MS_CONTROL                  (MAX_CRATE_TYPE + 14)   /*- MS_CONTROL -*/
#define DEV_MS_ACCELERATOR              (MAX_CRATE_TYPE + 15)   /*- MS_ACCELERATOR -*/
#define DEV_PH_CONTROL                  (MAX_CRATE_TYPE + 16)   /*- PH_CONTROL -*/
#define DEV_PIN_MATRIX                  (MAX_CRATE_TYPE + 17)   /*- PIN_MATRIX -*/
#define DEV_PM_COUNT                    (MAX_CRATE_TYPE + 18)   /*- PM_COUNTER -*/
#define DEV_PM_EVENT                    (MAX_CRATE_TYPE + 19)   /*- PM_EVENT -*/
#define DEV_PM_CLK_GEN                  (MAX_CRATE_TYPE + 20)   /*- PM_CLK_GEN -*/ 
#define DEV_DPS_MOD                     (MAX_CRATE_TYPE + 21)   /*- DPS_MOD -*/
#define DEV_PS_CONTROL                  (MAX_CRATE_TYPE + 22)   /*- PS_CONTROL -*/
#define DEV_SPARE                       (MAX_CRATE_TYPE + 23)   /*- SPARE -*/
#define DEV_THI_1                       (MAX_CRATE_TYPE + 24)   /*- THI_1 -*/
#define DEV_TM_MATRIX                   (MAX_CRATE_TYPE + 25)   /*- TM_MATRIX -*/
#define DEV_TMU_ANALOG                  (MAX_CRATE_TYPE + 26)   /*- TMU_ANALOG -*/
#define DEV_TMU_CONTROL                 (MAX_CRATE_TYPE + 27)   /*- TMU_CONTROL -*/
#define DEV_TMU_DIGITAL                 (MAX_CRATE_TYPE + 28)   /*- TMU_DIGITAL -*/
#define DEV_USER_TM                     (MAX_CRATE_TYPE + 29)   /*- USER_TM -*/
#define DEV_USER_TM_CONTROL             (MAX_CRATE_TYPE + 30)   /*- USER_TM_CONTROL -*/
                                      
#define DEV_TH_AP                       (MAX_CRATE_TYPE + 31)   /*- TH_ANALOG_PIN -*/
#define DEV_TH_SMHPC_BACKPLANE          (MAX_CRATE_TYPE + 32)   /*- TH_SMHPC_BACKPLANE -*/
#define DEV_TH_BUS_IF                   (MAX_CRATE_TYPE + 33)   /*- TH_BUS_IF -*/
#define DEV_TH_MATRIX                   (MAX_CRATE_TYPE + 34)   /*- TH_MATRIX -*/
#define DEV_TH_MS_BUFFER                (MAX_CRATE_TYPE + 35)   /*- TH_MS_BUFFER -*/
#define DEV_TH_POWER_BACKPLANE          (MAX_CRATE_TYPE + 36)   /*- TH_POWER_BACKPLANE -*/
#define DEV_TH_TMU                      (MAX_CRATE_TYPE + 37)   /*- TH_TMU -*/
#define DEV_TH_USER_TM                  (MAX_CRATE_TYPE + 38)   /*- TH_USER_TM -*/
                                      
#define DEV_PSK_MSM                     (MAX_CRATE_TYPE + 39)   /*- PSK_MSM -*/ 
#define DEV_PSK_MSM_2                   (MAX_CRATE_TYPE + 40)   /*- PSK_MSM_2 -*/
#define DEV_PSK_MSS                     (MAX_CRATE_TYPE + 41)   /*- PSK_MSS -*/
#define DEV_PSK_MSS_2                   (MAX_CRATE_TYPE + 42)   /*- PSK_MSS_2 -*/
#define DEV_PSK_TC                      (MAX_CRATE_TYPE + 43)   /*- PSK_TC -*/
#define DEV_PSK_TC_A                    (MAX_CRATE_TYPE + 44)   /*- PSK_TC_A -*/
#define DEV_PSK_TH                      (MAX_CRATE_TYPE + 45)   /*- PSK_TH -*/
#define DEV_PSK_USER_TM                 (MAX_CRATE_TYPE + 46)   /*- PSK_USER_TM -*/
#define DEV_PSK_2V_5V                   (MAX_CRATE_TYPE + 47)   /*- PSK_2V_5V -*/
#define DEV_PSK_2V_5V_A                 (MAX_CRATE_TYPE + 48)   /*- PSK_2V_5V_A -*/
#define DEV_PSK_5V_5V                   (MAX_CRATE_TYPE + 49)   /*- PSK_5V_5V -*/
#define DEV_PSK_5V_5V_A                 (MAX_CRATE_TYPE + 50)   /*- PSK_5V_5V_A -*/
#define DEV_PSK_5V_12V                  (MAX_CRATE_TYPE + 51)   /*- PSK_5V_12V -*/
#define DEV_PSK_5V_48V                  (MAX_CRATE_TYPE + 52)   /*- PSK_5V_48V -*/
#define DEV_PSK_5V_48V_2                (MAX_CRATE_TYPE + 53)   /*- PSK_5V_48V_2 -*/
#define DEV_PSK_15V_15V                 (MAX_CRATE_TYPE + 54)   /*- PSK_15V_15V -*/
#define DEV_PSK_40V_40V                 (MAX_CRATE_TYPE + 55)   /*- PSK_40V_40V -*/
#define DEV_PSK_48V_48V                 (MAX_CRATE_TYPE + 56)   /*- PSK_48V_48V -*/
#define DEV_PSK_48V_48V_2               (MAX_CRATE_TYPE + 57)   /*- PSK_48V_48V_2 -*/
#define DEV_PSK_95V_95V                 (MAX_CRATE_TYPE + 58)   /*- PSK_95V_95V -*/
#define DEV_PSK_95V_95V_A               (MAX_CRATE_TYPE + 59)   /*- PSK_95V_95V_A -*/
                                      
#define DEV_APA                         (MAX_CRATE_TYPE + 60)   /*- APA -*/
#define DEV_APA_CIF                     (MAX_CRATE_TYPE + 61)   /*- APA_CIF -*/
#define DEV_APG                         (MAX_CRATE_TYPE + 62)   /*- APG -*/
#define DEV_APG_CIF                     (MAX_CRATE_TYPE + 63)   /*- APG_CIF -*/
#define DEV_DIG_FMT                     (MAX_CRATE_TYPE + 64)   /*- DIG_FMT -*/
#define DEV_DIG_FMT_CBXA                (MAX_CRATE_TYPE + 65)   /*- DIG_FMT_CBXA -*/
#define DEV_DIG_FMT_CBXB                (MAX_CRATE_TYPE + 66)   /*- DIG_FMT_CBXB -*/
#define DEV_DIG_FMT_CBXC                (MAX_CRATE_TYPE + 67)   /*- DIG_FMT_CBXC -*/
#define DEV_DIG_FMT_CBXD                (MAX_CRATE_TYPE + 68)   /*- DIG_FMT_CBXD -*/
#define DEV_DIG_FMT_CIFA                (MAX_CRATE_TYPE + 69)   /*- DIG_FMT_CIFA -*/
#define DEV_DIG_FMT_CIFB                (MAX_CRATE_TYPE + 70)   /*- DIG_FMT_CIFB -*/
#define DEV_DIG_FMT_CIFC                (MAX_CRATE_TYPE + 71)   /*- DIG_FMT_CIFC -*/
#define DEV_DIG_FMT_CIFD                (MAX_CRATE_TYPE + 72)   /*- DIG_FMT_CIFD -*/
#define DEV_DIG_PIN_CTRL                (MAX_CRATE_TYPE + 73)   /*- DIG_PIN_CTRL -*/
#define DEV_DPA                         (MAX_CRATE_TYPE + 74)   /*- DPA -*/
#define DEV_DPA_CIF                     (MAX_CRATE_TYPE + 75)   /*- DPA_CIF -*/
#define DEV_DPC_CIF                     (MAX_CRATE_TYPE + 76)   /*- DPC_CIF -*/
#define DEV_DPC_MODULE                  (MAX_CRATE_TYPE + 77)   /*- DPC_MODULE -*/
#define DEV_DPC_PROTO                   (MAX_CRATE_TYPE + 78)   /*- DPC_PROTO -*/
#define DEV_DSP_FMT                     (MAX_CRATE_TYPE + 79)   /*- DSP_FMT -*/
#define DEV_DSP_CBXA                    (MAX_CRATE_TYPE + 80)   /*- DSP_CBXA -*/
#define DEV_DSP_CBXB                    (MAX_CRATE_TYPE + 81)   /*- DSP_CBXB -*/
#define DEV_DSP_CBXC                    (MAX_CRATE_TYPE + 82)   /*- DSP_CBXC -*/
#define DEV_DSP_CBXD                    (MAX_CRATE_TYPE + 83)   /*- DSP_CBXD -*/
#define DEV_IGEN                        (MAX_CRATE_TYPE + 84)   /*- IGEN -*/
#define DEV_IGEN_CIF                    (MAX_CRATE_TYPE + 85)   /*- IGEN_CIF -*/
#define DEV_MASTER_CLK_CIF              (MAX_CRATE_TYPE + 86)   /*- MASTER_CLK_CIF -*/
#define DEV_MASTER_CLK                  (MAX_CRATE_TYPE + 87)   /*- MASTER_CLK -*/
#define DEV_SM_CRATE_CONTROL            (MAX_CRATE_TYPE + 88)   /*- SM_CRATE_CONTROL -*/
#define DEV_SPG_64K                     (MAX_CRATE_TYPE + 89)   /*- SPG_64K -*/
#define DEV_SPG_CIF                     (MAX_CRATE_TYPE + 90)   /*- SPG_CIF -*/
                                      
#define DEV_TH_SM_ANALOG_PIN           (MAX_CRATE_TYPE + 91)   /*- TH_SM_ANALOG_PIN -*/
#define DEV_TH_SM_AP_JUMPER            (MAX_CRATE_TYPE + 92)   /*- TH_SM_AP_JUMPER -*/
#define DEV_TH_SM_CB                   (MAX_CRATE_TYPE + 93)   /*- TH_SM_CB -*/
#define DEV_TH_SM_DIGITAL_PIN          (MAX_CRATE_TYPE + 94)   /*- TH_SM_DIGITAL_PIN -*/
#define DEV_TH_SM_DP_JUMPER            (MAX_CRATE_TYPE + 95)   /*- TH_SM_DP_JUMPER -*/
#define DEV_TH_SM_DSP_BUFFER           (MAX_CRATE_TYPE + 96)   /*- TH_SM_DSP_BUFFER -*/
#define DEV_TH_SM_MS_BUFFER            (MAX_CRATE_TYPE + 97)   /*- TH_SM_MS_BUFFER -*/
#define DEV_TH_SM_PROTO                (MAX_CRATE_TYPE + 98)   /*- TH_SM_PROTO -*/
#define DEV_TH_SM_THBIF                (MAX_CRATE_TYPE + 99)   /*- TH_SM_THBIF -*/
#define DEV_TH_SM_TMU_BUFFER           (MAX_CRATE_TYPE + 100)   /*- TH_SM_TMU_BUFFER -*/
#define DEV_TH_SM_TMU_DIRECT           (MAX_CRATE_TYPE + 101)   /*- TH_SM_TMU_DIRECT -*/
#define DEV_TH_SM_USER                 (MAX_CRATE_TYPE + 102)   /*- TH_SM_USER -*/
                                      
#define DEV_PSH_CONTROL                 (MAX_CRATE_TYPE + 103)  /*- PSH_CONTROL -*/
#define DEV_PSH_3X_2V                   (MAX_CRATE_TYPE + 104)  /*- PSH_3X_2V -*/
#define DEV_PSH_3X_5V                   (MAX_CRATE_TYPE + 105)  /*- PSH_3X_5V -*/
#define DEV_PSH_3X_8V                   (MAX_CRATE_TYPE + 106)  /*- PSH_3X_8V -*/
#define DEV_PSH_3X_15V                  (MAX_CRATE_TYPE + 107)  /*- PSH_3X_15V -*/
#define DEV_PSH_3X_24V                  (MAX_CRATE_TYPE + 108)  /*- PSH_3X_24V -*/
#define DEV_PSH_3X_6PT5V_HD             (MAX_CRATE_TYPE + 109)  /*- PSH_3X_6PT5V_HD -*/
#define DEV_PSH_3X_10V_HD               (MAX_CRATE_TYPE + 110)  /*- PSH_3X_10V_HD -*/
/***#define  DEV_PSH_15X_15V                 (MAX_CRATE_TYPE + 111) ***/  /*- PSH_15X_15V -*/
#define DEV_PSH_24V_24V_15V             (MAX_CRATE_TYPE + 112)  /*- PSH_24V_24V_15V -*/
#define DEV_PSH_15V_15V                 (MAX_CRATE_TYPE + 113)  /*- PSH_15V_15V -*/
#define DEV_PSH_15V_15V_5V_HD           (MAX_CRATE_TYPE + 114)  /*- PSH_15V_15V_5V_HD -*/
#define DEV_PSH_24V_24V_15V_HD          (MAX_CRATE_TYPE + 115)  /*- PSH_24V_24V_15V_HD -*/
#define DEV_PSH_48V_48V                 (MAX_CRATE_TYPE + 116)  /*- PSH_48V_48V -*/
#define DEV_PSH_48V_48V_15V_HD          (MAX_CRATE_TYPE + 117)  /*- PSH_48V_48V_15V_HD -*/
#define DEV_PSH_V1_V2_V3                (MAX_CRATE_TYPE + 118)  /*- PSH_V1_V2_V3 -*/
#define DEV_PSH_TH_SM_REG               (MAX_CRATE_TYPE + 119)  /*- PSH_TH_SM_REG -*/
                                      
                                      
#define DEV_SP_USER_PIN_CARD            (MAX_CRATE_TYPE + 121)  /*- SP_USER_PIN_CARD -*/
#define DEV_TH_TMU_SOURCE               (MAX_CRATE_TYPE + 122)  /*- TH_TMU_SOURCE -*/
#define DEV_PWR_BOARD                   (MAX_CRATE_TYPE + 123)  /*- POWER_BOARD -*/
#define DEV_DAC_BOARD                   (MAX_CRATE_TYPE + 124)  /*- DAC_BOARD -*/
#define DEV_CAL_BOARD                   (MAX_CRATE_TYPE + 125)  /*- CAL_BOARD -*/
#define DEV_DSP_CIF_ANALOG              (MAX_CRATE_TYPE + 126)  /*- DSP_CIF_ANALOG -*/
                                      
#define DEV_PSH_48V_48V_0V              (MAX_CRATE_TYPE + 127)  /*- PSH_48V_48V_0V -*/
#define DEV_DIG_PIN_CONTROL             (MAX_CRATE_TYPE + 128)  /*- DIG_PIN_CONTROL -*/
#define DEV_TCAL_RMT_CIF                (MAX_CRATE_TYPE + 129)  /*- TCAL_RMT_CIF -*/
                                      
#define DEV_VMS_08_FMT                  (MAX_CRATE_TYPE + 130)  /*- VMS_08_FMT -*/
#define DEV_VMS_20_FMT                  (DEV_DSP_FMT)           /*- VMS_20_FMT -*/
                                      
#define DEV_RF01_UTM_CONTROL            (MAX_CRATE_TYPE + 131)  /*- RF01_UTM_CONTROL -*/
#define DEV_RF01_AUDIO_IF               (MAX_CRATE_TYPE + 132)  /*- RF01_AUDIO_IF -*/
#define DEV_RF01_GEN_IF                 (MAX_CRATE_TYPE + 133)  /*- RF01_GEN_IF -*/
                                      
#define DEV_UTM_DTM_CONTROL             (MAX_CRATE_TYPE + 134)  /*- UTM_DTM_CONTROL -*/
#define DEV_UTM_DTM_ANA                 (MAX_CRATE_TYPE + 135)  /*- UTM_DTM_ANA -*/
#define DEV_UTM_DTM_ANA2                (MAX_CRATE_TYPE + 136)  /*- UTM_DTM_ANA2 -*/
                                      
#define DEV_UTH_HSXMIT                  (MAX_CRATE_TYPE + 137)  /*- UTH_HSXMIT -*/
#define DEV_UTH_LSXMIT                  (MAX_CRATE_TYPE + 138)  /*- UTH_LSXMIT -*/
#define DEV_UTH_RECV                    (MAX_CRATE_TYPE + 139)  /*- UTH_RECV -*/
#define DEV_UTH_RF01                    (MAX_CRATE_TYPE + 140)  /*- UTH_RF01 -*/
#define DEV_UTH_HSDR                    (MAX_CRATE_TYPE + 141)  /*- UTH_HSDR -*/
#define DEV_UTH_MATRIX                  (MAX_CRATE_TYPE + 142)  /*- UTH_MATRIX -*/
#define DEV_UTH_QDCL                    (MAX_CRATE_TYPE + 143)  /*- UTH_QDCL -*/
#define DEV_UTH_SAMPVM                  (MAX_CRATE_TYPE + 144)  /*- UTH_SAMPVM -*/
#define DEV_UTH_SERVO_CMP               (MAX_CRATE_TYPE + 145)  /*- UTH_SERVO_CMP -*/
#define DEV_UTH_VREF                    (MAX_CRATE_TYPE + 146)  /*- UTH_VREF -*/
                                      
#define DEV_TH_POWER_ADAPTER            (MAX_CRATE_TYPE + 147)  /*- TH_POWER_ADAPTER -*/
#define DEV_TH_DSP_BUFFER               (MAX_CRATE_TYPE + 148)  /*- TH_DSP_BUFFER -*/
#define DEV_TH_DIGITAL_PIN              (MAX_CRATE_TYPE + 149)  /*- TH_DIGITAL_PIN -*/
#define DEV_TH_DIGITAL_HV_PIN           (MAX_CRATE_TYPE + 150)  /*- TH_DIGITAL_HV_PIN -*/
                                      
#define DEV_LASER_IF                    (MAX_CRATE_TYPE + 151)  /*- LASER_IF -*/
#define DEV_CDM_CIF                     (MAX_CRATE_TYPE + 152)  /*- CDM_CIF -*/
#define DEV_DTM_CIF                     (MAX_CRATE_TYPE + 153)  /*- DTM_CIF -*/
                                      
#define DEV_TH_RF01_PIN                 (MAX_CRATE_TYPE + 154)  /*- TH_RF01_PIN -*/
#define DEV_TH_CBITS                    (MAX_CRATE_TYPE + 156)  /*- TH_CBITS    -*/
#define DEV_PSH_29V_24V_15V_HD          (MAX_CRATE_TYPE + 157)  /*- PSH_29V_24V_15V_HD -*/
                                      
#define DEV_PVI_CONTROL                 (MAX_CRATE_TYPE + 158)  /*- PVI_CONTROL -*/
#define DEV_PVI_PSC                     (MAX_CRATE_TYPE + 159)  /*- PVI_PSC -*/
#define DEV_PVI_PS_CH_240_50            (MAX_CRATE_TYPE + 160)  /*- PVI_PS_CH_240_50 -*/
#define DEV_PVI_PS_120_25               (MAX_CRATE_TYPE + 161)  /*- PVI_PS_120_25 -*/
#define DEV_PVI_UMUX_240_50             (MAX_CRATE_TYPE + 162)  /*- PVI_UMUX_240_50 -*/
#define DEV_TH_PVI_BUS_IF               (MAX_CRATE_TYPE + 163)  /*- TH_PVI_BUS_IF -*/
#define DEV_TH_LEFT_PVI_BP              (MAX_CRATE_TYPE + 164)  /*- TH_LEFT_PVI_BP -*/
#define DEV_TH_RIGHT_PVI_BP             (MAX_CRATE_TYPE + 165)  /*- TH_RIGHT_PVI_BP -*/
#define DEV_TH_PVI_20A_PIN              (MAX_CRATE_TYPE + 166)  /*- TH_PVI_20A_PIN -*/
#define DEV_TH_PVI_RET_AMP              (MAX_CRATE_TYPE + 167)  /*- TH_PVI_RET_AMP -*/
                                      
#define DEV_PSK_12V_12V                 (MAX_CRATE_TYPE + 168)  /*- PSK_12V_12V -*/
#define DEV_DIG_HSC_CIFD                (MAX_CRATE_TYPE + 169)  /*- DIG_HSC_CIFD -*/
#define DEV_PVI_NMUX_240_50             (MAX_CRATE_TYPE + 170)  /*- PVI_NMUX_240_50 -*/
                                      
#define DEV_TH_WBS                      (MAX_CRATE_TYPE + 171)  /*- TH_WBS -*/
#define DEV_WBS_PADDLE                  (MAX_CRATE_TYPE + 172)  /*- WBS_PADDLE -*/
                                      
#define DEV_DSP_HR_CIF_ANALOG           (MAX_CRATE_TYPE + 173)  /*- DSP_HR_CIF_ANALOG -*/
#define DEV_TH_DSP_HR_BUFFER            (MAX_CRATE_TYPE + 174)  /*- TH_DSP_HR_BUFFER -*/
#define DEV_TH_SM_DSP_HR_BUFFER         (MAX_CRATE_TYPE + 175)  /*- TH_SM_DSP_HR_BUFFER -*/
#define DEV_TH_DP_TERMINATOR            (MAX_CRATE_TYPE + 176)  /*- TH_DP_TERMINATOR -*/
                                      
#define DEV_RF_UTM_CONTROL              (MAX_CRATE_TYPE + 177)  /*- RF_UTM_CONTROL -*/
#define DEV_RF_AUDIO_IF                 (MAX_CRATE_TYPE + 178)  /*- RF_AUDIO_IF -*/
#define DEV_RF02_GEN_IF                 (MAX_CRATE_TYPE + 179)  /*- RF02_GEN_IF -*/
                                      
#define DEV_TH_DIG_HIPER_PIN            (MAX_CRATE_TYPE + 180)  /*- TH_DIG_HIPER_PIN -*/
                                      
#define DEV_DIG_SSD_AB                  (MAX_CRATE_TYPE + 181)  /*- DIG_SSD_AB -*/
#define DEV_DIG_SSD_C                   (MAX_CRATE_TYPE + 182)  /*- DIG_SSD_C -*/
#define DEV_DIG_SSD_D                   (MAX_CRATE_TYPE + 183)  /*- DIG_SSD_D -*/
                                      
#define DEV_PSH_1X_15V                  (MAX_CRATE_TYPE + 184)  /*- PSH_1X_15V -*/
#define DEV_PSH_0V_24V_15V              (MAX_CRATE_TYPE + 185)  /*- PSH_0V_24V_15V -*/
#define DEV_TH_SM_VMS320_JUMPER         (MAX_CRATE_TYPE + 186)  /*- TH_SM_VMS320_JUMPER -*/
#define DEV_UTH_FILTER_AC_1_CH          (MAX_CRATE_TYPE + 187)  /*- TH_SM_UTH_FILT_AC_1 -*/
#define DEV_UTH_FILTER_AC_2_CH          (MAX_CRATE_TYPE + 188)  /*- TH_SM_UTH_FILT_AC_2 -*/
                                      
#define DEV_TVIF01_CONTROL              (MAX_CRATE_TYPE + 189)  /*- TVIF01_CONTROL -*/
#define DEV_TVIF01_PSK                  (MAX_CRATE_TYPE + 190)  /*- TVIF01_PSK -*/       
                                      
#define DEV_HVR_UTM_CONTROL             (MAX_CRATE_TYPE + 191)  /*- HVR_UTM_CONTROL -*/
#define DEV_HVR_UTM_ANALOG              (MAX_CRATE_TYPE + 192)  /*- HVR_UTM_ANALOG -*/
#define DEV_HVR_UTH                     (MAX_CRATE_TYPE + 193)  /*- HVR_UTH -*/
                                        
#define DEV_AP_OCTAL_SOURCE             (MAX_CRATE_TYPE + 194)  /*- AP_OCTAL_SOURCE -*/
#define DEV_APC_CIF                     (MAX_CRATE_TYPE + 195)  /*- APC_CIF -*/
                                        
#define DEV_TH_AC_160_PWR_BACKPLANE     (MAX_CRATE_TYPE + 196)  /*- TH_AC_160_PWR_BACKPLANE -*/
#define DEV_PSH_3X_24H                  (MAX_CRATE_TYPE + 197)  /*- PSH_3X_24H -*/
#define DEV_PSH_3X_17H                  (MAX_CRATE_TYPE + 198)  /*- PSH_3X_17H -*/
#define DEV_PSH_3X_6PT5H_HD             (MAX_CRATE_TYPE + 199)  /*- PSH_3X_6PT5H_HD -*/
#define DEV_PSH_SM_TH_REG_160           (MAX_CRATE_TYPE + 200)  /*- PSH_SM_TH_REG_160 -*/
                                        
#define DEV_PSK_5V_12V_2                (MAX_CRATE_TYPE + 201)  /*- PSK_5V_12V_2 -*/
#define DEV_IGEN_CIF_2                  (MAX_CRATE_TYPE + 202)  /*- IGEN_CIF_2 -*/
#define DEV_TC_CRATE_2_PS_CONTROL       (MAX_CRATE_TYPE + 203)  /*- TC_CRATE_2_PSC -*/
                                        
#define DEV_CBX_CIF_AB                  (MAX_CRATE_TYPE + 204)  /*- FMT_CBX_CIF_AB -*/
#define DEV_CBX_CIF_C                   (MAX_CRATE_TYPE + 205)  /*- FMT_CBX_CIF_C -*/
#define DEV_CBX_CIF_D                   (MAX_CRATE_TYPE + 206)  /*- FMT_CBX_CIF_D -*/
                                        
#define DEV_TH_TIME_ANALYZER            (MAX_CRATE_TYPE + 207)  /*- TH_TIME_ANALYZER -*/
                                        
                                        
#define DEV_TH_SM_TMU_MUX               (MAX_CRATE_TYPE + 208)  /*- TH_SM_TMU_MUX -*/
                                        
#define DEV_TH_LAMBDA_PWR_BP            (MAX_CRATE_TYPE + 209) /*- TH_LAMBDA_PWR_BP -*/
#define DEV_TH_PDC_25_25_CL             (MAX_CRATE_TYPE + 210) /*- TH_PDC_25_25_CL -*/
#define DEV_TH_PDC_15_15_CL             (MAX_CRATE_TYPE + 211) /*- TH_PDC_15_15_CL -*/
#define DEV_TH_PDC_5P3_5P1_CL           (MAX_CRATE_TYPE + 212) /*- TH_PDC_5P3_5P1_CL -*/
#define DEV_TH_PDC_12_4P8_CL            (MAX_CRATE_TYPE + 213) /*- TH_PDC_12_4P8_CL -*/
#define DEV_TH_PDC_25_25                (MAX_CRATE_TYPE + 214) /*- TH_PDC_25_25 -*/
#define DEV_TH_PDC_15_15                (MAX_CRATE_TYPE + 215) /*- TH_PDC_15_15 -*/
#define DEV_TH_PDC_5P1                  (MAX_CRATE_TYPE + 216) /*- TH_PDC_5P1 -*/
#define DEV_TH_PDC_11P8_5P2             (MAX_CRATE_TYPE + 217) /*- TH_PDC_11P8_5P2 -*/
#define DEV_TH_PDC_12_14                (MAX_CRATE_TYPE + 218) /*- TH_PDC_12_14 -*/
#define DEV_TH_PDC_5P3                  (MAX_CRATE_TYPE + 219) /*- TH_PDC_5P3 -*/
#define DEV_TH_PDC_11P7_5P1             (MAX_CRATE_TYPE + 220) /*- TH_PDC_11P7_5P1 -*/
#define DEV_TH_PDC_24_24                (MAX_CRATE_TYPE + 221) /*- TH_PDC_24_24 -*/
#define DEV_TH_PDC_5P3_5P3              (MAX_CRATE_TYPE + 222) /*- TH_PDC_5P3_5P3 -*/
#define DEV_LAMBDA_PS_CTRL              (MAX_CRATE_TYPE + 223) /*- LAMBDA_PS_CTRL -*/
                                        
#define DEV_PSK_15V_15V_HD              (MAX_CRATE_TYPE + 224) /*- PSK_15V_15V_HD -*/
#define DEV_TH_VMATRIX                  (MAX_CRATE_TYPE + 225) /*- TH_VMATRIX -*/
                                        
#define DEV_DPS100                      (MAX_CRATE_TYPE + 226) /*- DPS100 -*/
#define DEV_UTH_WBS_HT                  (MAX_CRATE_TYPE + 227) /*- UTH_WBS_HT -*/
                                        
#define DEV_AC_TH_AP_CBIT_JUMPER        (MAX_CRATE_TYPE + 228) /*- AC_TH_AP_CBIT_JUMPER -*/
#define DEV_AC_TH_TIME_ANA              (MAX_CRATE_TYPE + 229) /*- AC_TH_TIME_ANA -*/
#define DEV_AC_TH_WBS                   (MAX_CRATE_TYPE + 230) /*- AC_TH_WBS -*/
#define DEV_DIG_FMT_CIFD_DTM            (MAX_CRATE_TYPE + 231) /*- DIG_FMT_CIFD_DTM -*/
#define DEV_HMS_TH_AP                   (MAX_CRATE_TYPE + 232) /*- HMS_TH_AP -*/
#define DEV_HMS_TH_BUS_IF               (MAX_CRATE_TYPE + 233) /*- HMS_TH_BUS_IF -*/
#define DEV_HMS_TH_DP                   (MAX_CRATE_TYPE + 234) /*- HMS_TH_DP -*/
#define DEV_HMS_TH_DP_HV                (MAX_CRATE_TYPE + 235) /*- HMS_TH_DP_HV -*/
#define DEV_HMS_TH_DP_TERMINATOR        (MAX_CRATE_TYPE + 236) /*- HMS_TH_DP_TERMINATOR -*/
#define DEV_HMS_TH_DSP_BUFFER           (MAX_CRATE_TYPE + 237) /*- HMS_TH_DSP_BUFFER -*/
#define DEV_HMS_TH_DSP_HR_BUFFER        (MAX_CRATE_TYPE + 238) /*- HMS_TH_DSP_HR_BUFFER -*/
#define DEV_HMS_TH_HIPER_DIG_PIN        (MAX_CRATE_TYPE + 239) /*- HMS_TH_HIPER_DIG_PIN -*/
#define DEV_HMS_TH_MATRIX               (MAX_CRATE_TYPE + 240) /*- HMS_TH_MATRIX -*/
#define DEV_HMS_TH_PWR_ADAPTER_A        (MAX_CRATE_TYPE + 241) /*- HMS_TH_PWR_ADAPTER_A -*/
#define DEV_HMS_TH_WBS                  (MAX_CRATE_TYPE + 242) /*- HMS_TH_WBS -*/
#define DEV_HPC_TH_AP_JUMPER            (MAX_CRATE_TYPE + 243) /*- HPC_TH_AP_JUMPER -*/
#define DEV_IGEN_64K                    (MAX_CRATE_TYPE + 244) /*- IGEN_64K -*/
#define DEV_SM_HPC_TH_BUS_IF            (MAX_CRATE_TYPE + 245) /*- SM_HPC_TH_BUS_IF -*/
#define DEV_SM_TH_BUS_IF                (MAX_CRATE_TYPE + 246) /*- SM_TH_BUS_IF -*/
#define DEV_SYNC_AC_160_TH_PWR_BKPLN    (MAX_CRATE_TYPE + 247) /*- SYNC_AC_160_TH_PWR_BKPLN -*/
#define DEV_TCAL_RMT                    (MAX_CRATE_TYPE + 248) /*- TCAL_RMT -*/
#define DEV_TH_AP_A                     (MAX_CRATE_TYPE + 249) /*- TH_AP_A -*/
#define DEV_HT_RF02                     (MAX_CRATE_TYPE + 250) /*- HT_RF02 -*/
#define DEV_HT_USER_TEST                (MAX_CRATE_TYPE + 251) /*- HT_USER_TEST -*/
#define DEV_TH_HT_RF02                  (MAX_CRATE_TYPE + 252) /*- TH_HT_RF02 -*/
#define DEV_TH_SM_ATTEN_GAIN            (MAX_CRATE_TYPE + 253) /*- TH_SM_ATTEN_GAIN -*/
#define DEV_TH_SM_HIPER_DIG_PIN         (MAX_CRATE_TYPE + 254) /*- TH_SM_HIPER_DIG_PIN -*/
#define DEV_TH_SM_HPC_ANALOG_PIN        (MAX_CRATE_TYPE + 255) /*- TH_SM_HPC_ANALOG_PIN -*/
#define DEV_TH_SM_HPC_AP_JUMPER         (MAX_CRATE_TYPE + 256) /*- TH_SM_HPC_AP_JUMPER -*/
#define DEV_TH_SM_HPC_DIGITAL_PIN       (MAX_CRATE_TYPE + 257) /*- TH_SM_HPC_DIGITAL_PIN -*/
#define DEV_TH_SM_HPC_MTX_32            (MAX_CRATE_TYPE + 258) /*- TH_SM_HPC_MTX_32 -*/
#define DEV_TH_SM_HPC_USER              (MAX_CRATE_TYPE + 259) /*- TH_SM_HPC_USER -*/
#define DEV_TH_SM_HPC_VMS_MTX_16        (MAX_CRATE_TYPE + 260) /*- TH_SM_HPC_VMS_MTX_16 -*/
#define DEV_TH_SM_PROTO_BIG             (MAX_CRATE_TYPE + 261) /*- TH_SM_PROTO_BIG -*/
#define DEV_TH_SM_RF01                  (MAX_CRATE_TYPE + 262) /*- TH_SM_RF01 -*/
#define DEV_TH_SM_RF02                  (MAX_CRATE_TYPE + 263) /*- TH_SM_RF02 -*/
#define DEV_TH_SM_USER_TEST             (MAX_CRATE_TYPE + 264) /*- TH_SM_USER_TEST -*/
#define DEV_UTH_ATTEN_GAIN              (MAX_CRATE_TYPE + 265) /*- UTH_ATTEN_GAIN -*/
#define DEV_UTH_FILTER                  (MAX_CRATE_TYPE + 266) /*- UTH_FILTER -*/
#define DEV_UTH_TRIM_LOAD               (MAX_CRATE_TYPE + 267) /*- UTH_TRIM_LOAD -*/
#define DEV_UTH_VREF_SERVO              (MAX_CRATE_TYPE + 268) /*- UTH_VREF_SERVO -*/
#define DEV_UTM_DTM_MH_CONTROL          (MAX_CRATE_TYPE + 269) /*- UTM_DTM_MH_CONTROL -*/
#define DEV_PSH_24V_0V_15V              (MAX_CRATE_TYPE + 270) /*- PSH_24V_0V_15V -*/
#define DEV_MASTER_CLK_CIF_HS           (MAX_CRATE_TYPE + 271) /*- MASTER_CLK_CIF_HS -*/

/* Synchro-CS Test Head BP, pin cards */
#define DEV_SYNC_CS_TH_BP               (MAX_CRATE_TYPE + 272)  /*- SYNCH_CS_TH_BP  -*/ 
#define DEV_SYNC_CS_TH_OCTAL_AP         (MAX_CRATE_TYPE + 273)  /*- TH_OCTAL_AP  -*/ 
#define DEV_SYNC_CS_TH_RF_SOURCE        (MAX_CRATE_TYPE + 274)  /*- SYNCH_CS_TH_RF_SOURCE  -*/ 
#define DEV_SYNC_CS_TH_RF_MEASURE       (MAX_CRATE_TYPE + 275)  /*- SYNCH_CS_TH_RF_MEASURE  -*/ 

/* RF/CS controller, PM-GPIB interface */
#define DEV_RF3G_CONTROL                (MAX_CRATE_TYPE + 276)  /*- RF_3G_CONTROL  -*/
#define DEV_RF_PM_GPIB_INTFC            (MAX_CRATE_TYPE + 277)  /*- RF_PM_GPIB_INTFC  -*/ 

/* Rf/CS User Test Head Cards */
#define DEV_CS_TH_USER_1                (MAX_CRATE_TYPE + 278)  /*- CS_TH_USER_1 -*/
#define DEV_CS_TH_USER_2                (MAX_CRATE_TYPE + 279)  /*- CS_TH_USER_2 -*/

/* PPC 603 base board controller */
#define DEV_PPC603_CONTROL              (MAX_CRATE_TYPE + 280)  /*- TM_PPC603_CONTROL -*/

#define DEV_UTH_HT_VMS_MUX              (MAX_CRATE_TYPE + 281)  /*- UTH_HT_VMS_MUX -*/

/* FUSION VME Cards */
#define DEV_GLBIF                       (MAX_CRATE_TYPE + 282)  /*- GLBIF -*/
#define DEV_FUSION_VME_PS_CONTROL       (MAX_CRATE_TYPE + 283)  /*- FUSION_VME_PS_CONTROL -*/

#define DEV_PM_COMBO                    (MAX_CRATE_TYPE + 284)  /*- PM_COMBO -*/
#define DEV_FUSION_VME_PM_COMBO_CIF     (MAX_CRATE_TYPE + 285)  /*- PM_COMBO_CIF -*/
#define DEV_PM_CLK_DISTRIBUTION         (MAX_CRATE_TYPE + 286)  /*- PM_CLK_DISTRIBUTION -*/

/* Fusion HF Test Head Cards */
#define DEV_HF_TH_DIGITAL_BP            (MAX_CRATE_TYPE + 287)  /*- TH_HF_DIGITAL_BP -*/
#define DEV_HF_TH_THBDHF                (MAX_CRATE_TYPE + 288)  /*- THBDHF -*/
#define DEV_TH_SMS_HS_BUFFER            (MAX_CRATE_TYPE + 289)  /*- TH_SMS_HS_BUFFER -*/
#define DEV_TH_SMS_HR_BUFFER            (MAX_CRATE_TYPE + 290)  /*- TH_SMS_HR_BUFFER -*/
#define DEV_HF_TH_BUS_IF                (MAX_CRATE_TYPE + 291)  /*- TH_HF_BUS_IF -*/
#define DEV_UTH_HF_AWS1000              (MAX_CRATE_TYPE + 292)  /*- UTH_HF_AWS1000 -*/

/* Fusion HF Test Head Power Cards */
#define DEV_TH_PDC_5P3_5P1              (MAX_CRATE_TYPE + 293)  /*- TH_PDC_5P3_5P1 -*/
#define DEV_TH_PDC_12_75W               (MAX_CRATE_TYPE + 294)  /*- TH_PDC_12_75W -*/
#define DEV_TH_PDC_15_15_10A            (MAX_CRATE_TYPE + 295)  /*- TH_PDC_15_15_10A -*/
#define DEV_TH_PDC_5P1_75W              (MAX_CRATE_TYPE + 296)  /*- TH_PDC_5P1_75W -*/
#define DEV_TH_PDC_15_15_20A            (MAX_CRATE_TYPE + 297)  /*- TH_PDC_15_15_20A -*/

/* SMS related boards - SMS IF created below          (MAX_CRATE_TYPE + 359) 
                        New SMS Digital created below (MAX_CRATE_TYPE + 363) */
#define DEV_SMS_DIGITAL                 (MAX_CRATE_TYPE + 301)  /*- SMS_DIGITAL -*/
#define DEV_SMS_ANALOG_HS               (MAX_CRATE_TYPE + 302)  /*- SMS_ANALOG_HS -*/
#define DEV_SMS_ANALOG_HR               (MAX_CRATE_TYPE + 303)  /*- SMS_ANALOG_HR -*/
#define DEV_SMS_CLK_DIST                (MAX_CRATE_TYPE + 304)  /*- SMS_CLK_DIST -*/
#define DEV_PSH_24V_17V_0V              (MAX_CRATE_TYPE + 305)  /*- PSH_24V_17V_0V -*/
#define DEV_PSH_2X_2V                   (MAX_CRATE_TYPE + 306)  /*- PSH_2X_2V -*/
#define DEV_PSH_2X_5_3                  (MAX_CRATE_TYPE + 307)  /*- PSH_2X_5_3 -*/
#define DEV_TH_SMS_AC_HS                (MAX_CRATE_TYPE + 308)  /*- TH_SMS_AC_HS -*/
#define DEV_TH_SMS_HT_HS                (MAX_CRATE_TYPE + 309)  /*- TH_SMS_HT_HS -*/

#define DEV_PPS_CONTROL                 (MAX_CRATE_TYPE + 310)  /*- PPS_CONTROL -*/
#define DEV_PPS_PMPC                    (MAX_CRATE_TYPE + 311)  /*- PPS_PMPC -*/

#define DEV_PPS_PS_QUAD_100V            (MAX_CRATE_TYPE + 312)  /*- PPS_PS_QUAD_100V -*/
#define DEV_TH_PPS_5A_PIN               (MAX_CRATE_TYPE + 313)  /*- TH_PPS_5A_PIN -*/

#define DEV_CPS_PS_QUAD_10V             (MAX_CRATE_TYPE + 314)  /*- CPS_PS_QUAD_10V -*/
#define DEV_TH_CPS_5A_PIN               (MAX_CRATE_TYPE + 315)  /*- TH_CPS_5A_PIN -*/

/* devices */
#define DEV_PTS310                      (MAX_CRATE_TYPE + 316)  /*- PTS310 -*/
#define DEV_PTS320                      (MAX_CRATE_TYPE + 317)  /*- PTS320 -*/
#define DEV_PTS1000                     (MAX_CRATE_TYPE + 318)  /*- PTS1000 -*/
#define DEV_PTS3200                     (MAX_CRATE_TYPE + 319)  /*- PTS3200 -*/
#define DEV_REF_10MHZ                   (MAX_CRATE_TYPE + 320)  /*- REF_10MHZ -*/

/* user_config pseudo inventory DEVICES' TAGS */
/* tag is a slot in the 'devices' pseudo crate */
#define DEVTAG_FREQ_SRC1                1                   /*- FREQ_SRC1 -*/
#define DEVTAG_FREQ_SRC2                2                   /*- FREQ_SRC2 -*/
#define DEVTAG_FREQ_STD                 3                   /*- FREQ_STD -*/
#define DEVTAG_RFMP_QUAD_SCM_1          4                   /*- QUAD_SCM_HD1 -*/
#define DEVTAG_RFMP_QUAD_SCM_2          5                   /*- QUAD_SCM_HD2 -*/
#define DEVTAG_CTMU                     6                   /*- CTMU -*/
#define DEVTAG_ACMUX                    7                   /*- ACMUX -*/
#define DEVTAG_FREQ_SRC_VX_DIG          8                   /*- FREQ_SRC_VX_DIG -*/
/* Device Reference - will be completely ignored */
#define DEVTAG_DEV_REF                  9                   /*- DEV_REF -*/
#define DEVTAG_RF_GEN_1                 10                  /*- RF_GEN_1 -*/
#define DEVTAG_RF_GEN_2                 11                  /*- RF_GEN_2 -*/
#define DEVTAG_RF_GEN_3                 12                  /*- RF_GEN_3 -*/
#define DEVTAG_RF_GEN_4                 13                  /*- RF_GEN_4 -*/
#define DEVTAG_AUX_GEN                  14                  /*- AUX_GEN -*/
#define DEVTAG_LOCAL_OSC                15                  /*- LOCAL_OSC -*/
#define DEVTAG_CLK_GEN_1                16                  /*- CLK_GEN_1 -*/
#define DEVTAG_CLK_GEN_2                17                  /*- CLK_GEN_2 -*/
#define DEVTAG_RFMP_QUAD_6GHZ_SCM       18                  /*- QUAD_6GHZ_SCM -*/
#define DEVTAG_SIMULATOR                9999                /*- SIMULATOR -*/

/* RFP TM boards */
#define DEV_RFP_CONTROL                 (MAX_CRATE_TYPE + 321)  /*- RFP_CONTROL  -*/
#define DEV_RFP_4PORT_BIDIR_MODULE      (MAX_CRATE_TYPE + 322)  /*- TH_RF3500_BIDIR_MODULE -*/

/* PPS HT DVM backplane */
#define DEV_TH_PPS_DVM_EEBIF            (MAX_CRATE_TYPE + 323)  /*- TH_PPS_DVM_EEBIF  -*/

/* New rf02 pincard */
#define DEV_TH_RF02_AC_PLUS_PIN         (MAX_CRATE_TYPE + 324)  /*- TH_RF02_AC_PLUS_PIN -*/

/* New CPS controller */
#define DEV_CPS_CONTROL                 (MAX_CRATE_TYPE + 325)  /*- CPS_CONTROL -*/

/* SCANAII related boards */
#define DEV_PSH_2X_15V                  (MAX_CRATE_TYPE + 326)  /*- PSH_2X_15V -*/
#define DEV_PSH_12V_5V_2V               (MAX_CRATE_TYPE + 328)  /*- PSH_12V_5V_2V -*/
#define DEV_PSH_48V_48V_48V             (MAX_CRATE_TYPE + 328)  /*- PSH_48V_48V_48V -*/

#define DEV_RF_CNTRL_PPC603             (MAX_CRATE_TYPE + 329)  /*- TM_RF_CNTRL_PPC603 -*/

#define DEV_CBITS_64_64                 (MAX_CRATE_TYPE + 330)    /*- CBITS_64_64 -*/
#define DEV_DC100                       (MAX_CRATE_TYPE + 331)    /*- DC100 -*/

    /* new SMS analog boards for Hardware Licensing ( Source only and Measure only ) */

#define DEV_SMS_ANALOG_HS_SO            (MAX_CRATE_TYPE + 332)  /*- SMS_ANALOG_HS_SO -*/
#define DEV_SMS_ANALOG_HS_MO            (MAX_CRATE_TYPE + 333)  /*- SMS_ANALOG_HS_MO -*/
#define DEV_SMS_ANALOG_HR_SO            (MAX_CRATE_TYPE + 334)  /*- SMS_ANALOG_HR_SO -*/
#define DEV_SMS_ANALOG_HR_MO            (MAX_CRATE_TYPE + 335)  /*- SMS_ANALOG_HR_MO -*/


#define DEV_TH_PDC_2P1                  (MAX_CRATE_TYPE + 337)  /*- TH_PDC_2P1 -*/
#define DEV_UTH_SMS_WBFE_HF             (MAX_CRATE_TYPE + 338)  /*- UTH_SMS_WBFE_HF -*/
#define DEV_ACTION_BUS_DIST_BOARD       (MAX_CRATE_TYPE + 339)  /*- ACTION_BUS_DIST_BOARD -*/

/* RFMP TM board - We encode the 2 TH modules as the same number cause we dont care */
#define DEV_RFMP_CONTROL                (MAX_CRATE_TYPE + 340)  /*- RFMP_CONTROL  -*/
#define DEV_RFMP_4PORT_BIDIR_MODULE     (MAX_CRATE_TYPE + 341)  /*- TH_RFMP_BIDIR_MODULE -*/
#define DEV_RF_6GHZ_BIDIR_MODULE        (MAX_CRATE_TYPE + 341)  /*- TH_RF_6GHZ_BIDIR_MODULE -*/
#define DEV_RFMP_QUAD_PORT_SCM          (MAX_CRATE_TYPE + 342)  /*- TH_RF_QUAD_PORT_SCM -*/

/* obvious */
#define DEV_HF_TH_PWR_ADAPTER           (MAX_CRATE_TYPE + 343)  /*- HF_TH_PWR_ADAPTER -*/

/* CTMU boxes */
#define DEV_DTS2070                     (MAX_CRATE_TYPE + 344)  /*- DTS2070 -*/
#define DEV_DTS2075                     (MAX_CRATE_TYPE + 345)  /*- DTS2075 -*/
#define DEV_DTS2077                     (MAX_CRATE_TYPE + 346)  /*- DTS2077 -*/

/* Fusion HF VX4 Test Head Boards */
#define DEV_TH_HF_VX4_DIGITAL_BP        (MAX_CRATE_TYPE + 347)  /*- TH_HF_VX4_DIGITAL_BP -*/
#define DEV_TH_VXBUF                    (MAX_CRATE_TYPE + 348)  /*- TH_VXBUF -*/
#define DEV_TH_FACB                     (MAX_CRATE_TYPE + 349)  /*- TH_FACB -*/
#define DEV_TH_PECVX                    (MAX_CRATE_TYPE + 350)  /*- TH_PECVX -*/
#define DEV_TH_TMBD                     (MAX_CRATE_TYPE + 351)  /*- TH_TMBD -*/
#define DEV_TH_FTBP                     (MAX_CRATE_TYPE + 352)  /*- TH_FTBP -*/

/* Fusion HF VX4 VME Boards */
#define DEV_VX4_TLBD3                   (MAX_CRATE_TYPE + 353)  /*- VX4_TLBD3 -*/

/* ACMUX box */
#define DEV_ACMUX                       (MAX_CRATE_TYPE + 354)  /*- ACMUX -*/

/* another device */
#define DEV_PTS310_DUAL                 (MAX_CRATE_TYPE + 355)  /*- PTSD310 -*/

 /*Fusion HF vx4 THBIF */
#define DEV_TH_VX4_THBIF                (MAX_CRATE_TYPE + 356)  /*- TH_VX4_THBIF -*/

#define DEV_TH_POWER_BD                 (MAX_CRATE_TYPE + 357)  /*- TH_POWER_BD -*/
#define DEV_LAMBDA_VX4_PS_CTRL          (MAX_CRATE_TYPE + 358)  /*- LAMBDA_VX4_PS_CTRL -*/


/* SMS IF Analog Board */
#define DEV_SMS_ANALOG_IF               (MAX_CRATE_TYPE + 359)  /*- SMS_ANALOG_IF -*/
#define DEV_SMS_ANALOG_IF_SO            (MAX_CRATE_TYPE + 360)  /*- SMS_ANALOG_IF_SO -*/
#define DEV_SMS_ANALOG_IF_MO            (MAX_CRATE_TYPE + 361)  /*- SMS_ANALOG_IF_MO -*/

/* EXTM Any Board */
#define DEV_EXTM_BOARD                  (MAX_CRATE_TYPE + 362)  /*- EXTM_BOARD -*/

/* New SMS Digital Board */
#define DEV_SMS_DIGITAL_PPMC750         (MAX_CRATE_TYPE + 363)  /*- SMS_DIGITAL_PPMC750 -*/

/* Fusion Digital Boards In VME Crate Definitions */
#define DEV_TPAT2       		(MAX_CRATE_TYPE + 364)  /*- TPAT2A -*/
#define DEV_TPAT2A                      (MAX_CRATE_TYPE + 365)  /*- TPAT2A -*/
#define DEV_TPATHF       		(MAX_CRATE_TYPE + 366)  /*- TPATHF -*/
#define DEV_TPATNT       		(MAX_CRATE_TYPE + 367)  /*- TPATNT -*/
#define DEV_TLBD        		(MAX_CRATE_TYPE + 368)  /*- TLBD -*/
#define DEV_TLBD2			(MAX_CRATE_TYPE + 369)  /*- TLBD2 -*/

/* Fusion Digital Boards in HF Test Head */
#define DEV_PECCT       		(MAX_CRATE_TYPE + 370)  /*- PECCT -*/ 
#define DEV_PECHF       		(MAX_CRATE_TYPE + 371)  /*- PECHF -*/ 
#define DEV_PECHV       		(MAX_CRATE_TYPE + 372)  /*- PECHV -*/ 
#define DEV_HSDC			(MAX_CRATE_TYPE + 373)  /*- HSDC -*/

/* Fusion Digital Boards in Digital Crates */
#define DEV_CTMUX                       (MAX_CRATE_TYPE + 374)  /*- CTMUX -*/
#define DEV_CBIFNT                      (MAX_CRATE_TYPE + 375)  /*- CBIFNT -*/
#define DEV_CBIFGL2                     (MAX_CRATE_TYPE + 376)  /*- CBIFGL2 -*/
#define DEV_DWBFCT                      (MAX_CRATE_TYPE + 377)  /*- DWBFCT -*/
#define DEV_DWBFNT                      (MAX_CRATE_TYPE + 378)  /*- DWBFNT -*/
#define DEV_DWBFNTa                     (MAX_CRATE_TYPE + 379)  /*- DWBFNTa -*/
#define DEV_FARMNT                      (MAX_CRATE_TYPE + 380)  /*- FARMNT -*/
#define DEV_FARMCT                      (MAX_CRATE_TYPE + 381)  /*- FARMCT -*/
#define DEV_FARM500                     (MAX_CRATE_TYPE + 382)  /*- FARM500 -*/
#define DEV_FLMYHF                      (MAX_CRATE_TYPE + 383)  /*- FLMYHF -*/
#define DEV_FLMYDB                      (MAX_CRATE_TYPE + 384)  /*- FLMYDB -*/
#define DEV_TRIGNT                      (MAX_CRATE_TYPE + 385)  /*- TRIGNT -*/
#define DEV_DPRO                        (MAX_CRATE_TYPE + 386)  /*- DPRO -*/
#define DEV_DPROL                       (MAX_CRATE_TYPE + 387)  /*- DPROL -*/
#define DEV_TSI500                      (MAX_CRATE_TYPE + 388)  /*- TSI500 -*/
#define DEV_TSICT                       (MAX_CRATE_TYPE + 389)  /*- TSICT -*/
#define DEV_TSINTa                      (MAX_CRATE_TYPE + 390)  /*- TSINTa -*/
#define DEV_TSINT                       (MAX_CRATE_TYPE + 391)  /*- TSINT -*/
#define DEV_TSI3                        (MAX_CRATE_TYPE + 392)  /*- TSI3 -*/


#define DEV_VX4_VME_PS_CONTROL          (MAX_CRATE_TYPE + 393)  /*- VX4_VME_PS_CONTROL -*/
#define DEV_TH_TMBD2                    (MAX_CRATE_TYPE + 394)  /*- TH_TMBD2 -*/

/* GPIB Related Stuff */
#define DEV_GPIB_HP3458A                (MAX_CRATE_TYPE + 395)  /*- GPIB_HP3458A -*/
#define DEV_GPIB_HP3457A                (MAX_CRATE_TYPE + 396)  /*- GPIB_HP3457A -*/        
#define DEV_GPIB_RE122                  (MAX_CRATE_TYPE + 397)  /*- GPIB_RE122 -*/           
#define DEV_GPIB_RF_GEN_SMHU            (MAX_CRATE_TYPE + 398)  /*- GPIB_RF_GEN_SMHU -*/     
#define DEV_GPIB_QUAD_POWER_SUP         (MAX_CRATE_TYPE + 399)  /*- GPIB_QUAD_POWER_SUP -*/  
#define DEV_GPIB_URV_5                  (MAX_CRATE_TYPE + 400)  /*- GPIB_URV_5 -*/           
#define DEV_GPIB_RF_GEN_SME03           (MAX_CRATE_TYPE + 401)  /*- GPIB_RF_GEN_SME03 -*/    
#define DEV_GPIB_LOC_OSC_ANRITSU        (MAX_CRATE_TYPE + 402)  /*- GPIB_LOC_OSC_ANRITSU -*/ 
#define DEV_GPIB_AWS_800                (MAX_CRATE_TYPE + 403)  /*- GPIB_AWS_800 -*/         
#define DEV_GPIB_AWS_1000               (MAX_CRATE_TYPE + 404)  /*- GPIB_AWS_1000 -*/        
#define DEV_GPIB_KEITHLEY_237           (MAX_CRATE_TYPE + 405)  /*- GPIB_KEITHLEY_237 -*/    
#define DEV_GPIB_RF_GEN_SMIQ            (MAX_CRATE_TYPE + 406)  /*- GPIB_RF_GEN_SMIQ -*/     
#define DEV_GPIB_AWS_2000               (MAX_CRATE_TYPE + 407)  /*- GPIB_AWS_2000 -*/     
/* New ECPS Board */
#define DEV_TH_ECPS_60A_PIN             (MAX_CRATE_TYPE + 408)  /*- TH_ECPS_60A_PIN -*/
#define DEV_TH_ECPS_PROTO_PIN           (MAX_CRATE_TYPE + 408)  /*- TH_ECPS_PROTO_PIN -*/

/* New TH_VX4_PS_CTRL */
#define DEV_LAMBDA_VX4_PS_CTRL_2        (MAX_CRATE_TYPE + 409)  /*- LAMBDA_VX4_PS_CTRL_2 -*/


/* New VX5 Javelin HF Cards */
#define DEV_TH_HF_VX5_DIGITAL_BP        (MAX_CRATE_TYPE + 410)  /*- TH_HF_VX5_DIGITAL_BP -*/
#define DEV_TH_JPEC                     (MAX_CRATE_TYPE + 411)  /*- TH_JPEC -*/

/* New SMS HS2 Pin Card */                                                            
#define DEV_TH_SMS_HT_HS2               (MAX_CRATE_TYPE + 412)  /*- TH_SMS_HT_HS2 -*/
#define DEV_TH_SMS_HS2_BUFFER           (MAX_CRATE_TYPE + 413)  /*- TH_SMS_HS2_BUFFER -*/

/* New Lambda CE compliant supplies */
#define DEV_TH_PDC_25_25_CE             (MAX_CRATE_TYPE + 414)  /*- TH_PDC_25_25_CE -*/
#define DEV_TH_PDC_15_15_CE             (MAX_CRATE_TYPE + 415)  /*- TH_PDC_15_15_CE -*/
#define DEV_TH_PDC_5P3_5P1_CE           (MAX_CRATE_TYPE + 416)  /*- TH_PDC_5P3_5P1_CE -*/
#define DEV_TH_PDC_12_75W_CE            (MAX_CRATE_TYPE + 417)  /*- TH_PDC_12_75W_CE -*/
#define DEV_TH_PDC_15_15_10A_CE         (MAX_CRATE_TYPE + 418)  /*- TH_PDC_15_15_10A_CE-*/
#define DEV_TH_PDC_5P1_75W_CE           (MAX_CRATE_TYPE + 419)  /*- TH_PDC_5P1_75W_CE -*/
#define DEV_TH_PDC_5P1_CE               (MAX_CRATE_TYPE + 420)  /*- TH_PDC_5P1_CE -*/
#define DEV_TH_PDC_5P3_CE               (MAX_CRATE_TYPE + 421)  /*- TH_PDC_5P3_CE -*/

/* DEVICES ENTRY FOR SIMULATOR */
#define DEV_SIMULATOR                   (MAX_CRATE_TYPE + 422)  /*- SIMULATOR -*/

/* New SMS HS+ Pin Card */                                                            
#define DEV_TH_SMS_HT_IF                (MAX_CRATE_TYPE + 423)  /*- TH_SMS_HT_IF -*/
#define DEV_TH_SMS_IF_BUFFER            (MAX_CRATE_TYPE + 424)  /*- TH_SMS_IF_BUFFER -*/

/*  new Fusion HF board not defined before */
#define DEV_DPROPL                      (MAX_CRATE_TYPE + 425)  /*- DPROPL -*/

/* New VX6 Crossbow HF Cards */
#define DEV_TH_HF_VX6_DIGITAL_BP        (MAX_CRATE_TYPE + 426)  /*- TH_HF_VX6_DIGITAL_BP -*/
#define DEV_TH_CPEC                     (MAX_CRATE_TYPE + 427)  /*- TH_CPEC -*/
#define DEV_TH_FAXB                     (MAX_CRATE_TYPE + 428)  /*- TH_FAXB -*/
#define DEV_TH_TMXB                     (MAX_CRATE_TYPE + 429)  /*- TH_TMXB -*/

/* DEVICES FOR RFP/RFMP GENERATORS */
#define DEV_RF_GENERATOR                (MAX_CRATE_TYPE + 430)  /*- RF_GENERATOR -*/

/* New TMU instrument SIA3000 */
#define DEV_SIA3000                     (MAX_CRATE_TYPE + 431)  /*- SIA3000 -*/

#define DEV_TH_FTBPX_POWER_BD           (MAX_CRATE_TYPE + 432)  /*- TH_FTBPX_POWER_BD -*/
#define DEV_TH_FTBPX                    (MAX_CRATE_TYPE + 433)  /*- TH_FTBPX -*/

/* New GTO_ML HF Cards */
#define DEV_TH_GTO_ML_PIN               (MAX_CRATE_TYPE + 434)  /*- TH_GTO_ML_PIN -*/
#define DEV_TH_GTO_ML_JPEC              (MAX_CRATE_TYPE + 435)  /*- TH_GTO_ML_JPEC -*/
#define DEV_TH_GTO_ML_PECVX             (MAX_CRATE_TYPE + 436)  /*- TH_GTO_ML_PECVX -*/

/* New GPCB Cards */
#define DEV_TH_GPCB                     (MAX_CRATE_TYPE + 437)  /*- TH_GPCB -*/

/* New CPS/PPC CONTROLLERS */
#define DEV_CPS_CONTROL_800             (MAX_CRATE_TYPE + 438)  /*- CPS_CONTROL_800 -*/
#define DEV_PPS_CONTROL_800             (MAX_CRATE_TYPE + 439)  /*- PPS_CONTROL_800 -*/

/* vx5_epc support */
#define DEV_TH_VXBUF_EPC                (MAX_CRATE_TYPE + 440)  /*- TH_VXBUF_EPC -*/
#define DEV_TH_FACB_EPC                 (MAX_CRATE_TYPE + 441)  /*- TH_FACB_EPC -*/
#define DEV_TH_TMBD_EPC                 (MAX_CRATE_TYPE + 442)  /*- TH_TMBD_EPC -*/
#define DEV_TH_DBP_1                    (MAX_CRATE_TYPE + 443)  /*- TH_DBP_1 -*/
#define DEV_TH_DBP_2                    (MAX_CRATE_TYPE + 444)  /*- TH_DBP_2 -*/

/* New RFMP6400 QUAD PORT 6GHZ SCM */
#define DEV_RFMP_QUAD_PORT_6GHZ_SCM     (MAX_CRATE_TYPE + 445)  /*- TH_RF_QUAD_PORT_6GHZ_SCM -*/

#define DEV_UTH_AUXGEN_JMP              (MAX_CRATE_TYPE + 446)  /*- UTH_AUXGEN_JMP -*/

/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/
/*****************************************************************************************/
/* obsoleted, but still working names & device numbers */
#define DEV_RF02_UTM_CONTROL            (MAX_CRATE_TYPE + 177)  /*- RF02_UTM_CONTROL -*/
#define DEV_RF02_AUDIO_IF               (MAX_CRATE_TYPE + 178)  /*- RF02_AUDIO_IF -*/

/*                                      
*************************************************************************
* RENEGADE, OR NOT YET PLACED BOARDS     
* These boards are legal names, yet have no part number to go with them in 
* pwrup.h.  (We are trying here to keep pwrup.h and this file synchronized).
* This means that there is more than 1 board name per part number.
*************************************************************************
The following boards/crates are the offenders:

NAME                        COMMENT

PSH_1X_15V
PSH_0V_24V_15V              Same part number as PSH_24V_24V_15V
RF02_AUDIO_IF               This is the same as RF_AUDIO_IF
RF02_UTM_CONTROL            This is the same as RF_UTM_CONTROL
SBD_DIG16_CRATE             Same part number as SB_DIG_CRATE
SBD_DIG32_CRATE             Same part number as SB_DIG_CRATE
TH_AC_160_BC_CRATE          
TH_AC_160_PWR_BACKPLANE
TH_CBITS
TH_DIG_HIPER_PIN
TH_DIGITAL_HV_PIN
TH_DIGITAL_PIN
TH_DP_TERMINATOR
TH_DSP_BUFFER
TH_DSP_HR_BUFFER
TH_POWER_ADAPTER
TH_SM_BC_CRATE
TH_SM_THBIF
TH_SM_UTH_FILT_AC_1
TH_SM_UTH_FILT_AC_2
TH_SMHPC_240_CRATE
TH_SMHPC_BACKPLANE
TH_SMHT_48_BC_CRATE
TH_SMHT_48_CRATE
TH_SMHT_72_BC_CRATE
TH_SMHT_72_CRATE
TH_SMHT_96_BC_CRATE
TH_SMHT_96_CRATE
TH_WBS
THI_1



**************************************************************************
* BOARDS THAT SHOULD BE
* These boards are not in either file, but perhaps should be
**************************************************************************
Name                    part    var

AP_96PIN_CRATE_SPLIT	2137	1
HMS_TH_48_48_CRATE      1812	1
HMS_TH_72_24_CRATE      1812	2
HMS_TH_96_CRATE         1812	3
SB_DIG32_CRATE          2209	1
QDCL2                   1649	2




*/                                      
                                        
                                        
#endif /* PWRUP_TYPES_H */
