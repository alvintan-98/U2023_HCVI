/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 *
 *
 * include/pwrup.h
 * 
 *  Revision History:
 * 
 *  03-05-14    jvf     SPR LTXun25942 - Added new SMS HS2 Pin Card (865-3031)
 *  03-01-29    jvf     SPR LTXun25277 - Added new SMS HS+ Pin Card (865-3036)
 *  01-11-15    jvf     SPR LTXun19128 - Added new SMS Digital board (865-2289)
 *  01-06-07    jvf     SPR LTXun17139 - Added new SMS IF analog board (865-2241)
 *  01-04-27    dlr     Added new CLK and Enable lines for VX4 Test Head
 *  01-03-08    yam     Added TH_HF_16_MOD
 *  01-01-07    vas     Added VX4 Test Head Boards and 
 *                      TEMPORARY defines of D_CLKx EEPROM lines for debug
 *  00-08-16    dlr     Added TH_RFMP_BIDIR_MODULE
 *  00-07-19    dlr     Added RFMP Controller
 *  00-06-29    alam    Added Action Bus
 *  99-10-08    aday    Added SMS_ANALOG_Hx_xO boards for hardware licensing
 *  99-10-04    yam     Added TH_SMHT_64_CRATE as one of  ht head configurations
 *                      to accomodate 64AP/32DP setting.
 *  99-07-29    yam     Added TYPE_CBITS_64_64 for SCANAII     
 *  99-06-21    yam     Added the following crate/board for SCANAII
 *                            TYPE_SCANAII_CRATE                    
 *                            TYPE_PSH_2X_15V   
 *                            TYPE_PSH_12V_5V_2V   
 *                            TYPE_PSH_48V_48V_48V   
 *  98-05-03    cheil   Added HF Test Head power supply boards.
 *  98-04-23    cheil   Added HF Test Head.
 *  97-07-28    gjr     Added board TYPE_UTH_HT_VMS_MUX part 2596
 *  97-05-12    gjr     Added inventory pseudo boards
 *  97-05-12    pk      add 24/04, 24/16 versions of the CS test head backplane, as well
 *                          as CS User test head cards
 *  97-04-23    gjr     added inventory pseudo crates
 *  97-03-17    pk      add RF/CS controller, PM-GPIB interface defninitions
 *  96-11-21    rtp     For hsdp, added TYPE_MASTER_CLK_CIF_HS
 *                      removed YPE_MASTER_CLK_CIF_PLUS
 *  96-10-13    pk      add Synchro-CS test head backplane, pin cards
 *  96-08-28    jec     For hsdp, added TYPE_MASTER_CLK_CIF_PLUS
 *  96-03-25    gjr     Obsoleted TH_HT_USER_TEST.  Replaced with HT_USER_TEST
 *
 *  96-03-15    gjr     Made the following adjustments to bring this
 *                           file into agreement with pwrup_types.h:
 *                            Obsoleted board/crate       New/Added board/crate
 *                            ---------------------       ---------------------
 *                            TYPE_RF01_UTM_CONTROL_II    TYPE_RF_UTM_CONTROL
 *                            TYPE_RF01_AUDIO_IF_II       TYPE_RF_AUDIO_IF   
 *                            TYPE_RF01_GEN_IF_II         TYPE_RF02_GEN_IF          
 *                            -                           TYPE_HT_USER_TEST            
 *                            -                           TYPE_TH_SM_BC_CRATE
 *                            -                           TYPE_PSH_1X_15V              
 *                            -                           TYPE_TH_AC_160_BC_CRATE      
 *                            -                           TYPE_TH_AC_160_PWR_BACKPLANE 
 *                            -                           TYPE_TH_DIGITAL_HV_PIN       
 *                            -                           TYPE_TH_DIGITAL_PIN          
 *                            -                           TYPE_TH_DIG_HIPER_PIN        
 *                            -                           TYPE_TH_DSP_BUFFER           
 *                            -                           TYPE_TH_DSP_HR_BUFFER        
 *                            -                           TYPE_TH_POWER_ADAPTER        
 *                            -                           TYPE_TH_SMHPC_240_CRATE      
 *                            -                           TYPE_TH_SMHPC_BACKPLANE      
 *                            -                           TYPE_TH_SMHT_48_BC_CRATE     
 *                            -                           TYPE_TH_SMHT_72_BC_CRATE     
 *                            -                           TYPE_TH_SMHT_96_BC_CRATE     
 *                            -                           TYPE_TH_SM_CRATE             
 *                            -                           TYPE_TH_WBS                  
 *                            -                           TYPE_TH_DP_TERMINATOR 
 *                            -                           TYPE_TH_CBITS         
 *                            -                           TYPE_HT_RF02          
 *
 *  96-03-12    gjr     Added the following for compatibility with pwrup_types.h
 *                      TYPE_PSH_0V_24V_15V     
 *                      TYPE_PSH_24V_0V_15V     
 *                      TYPE_TH_SM_THBIF        
 *                      TYPE_TH_SM_UTH_FILT_AC_1   - oblsoleted -> TYPE_UTH_FILTER_AC_1_CHAN
 *                      TYPE_TH_SM_UTH_FILT_AC_2   - oblsoleted -> TYPE_UTH_FILTER_AC_2_CHAN
 *                      
 *  96-03-07    gjr     Made the following adjustments to bring this
 *                           file into agreement with pwrup_types.h:
 *                            Obsoleted board/crate       New board/crate
 *                            ---------------------       ---------------
 *                            TYPE_CBITS_64               TYPE_CBITS              
 *                            TYPE_DIG_FMT_CIFD_HSC       TYPE_DIG_HSC_CIFD
 *                            TYPE_DIG_FMT_CRATE          TYPE_FORMATTER_CRATE         
 *                            TYPE_DIG_FMT_CRATE_W_CDM    TYPE_FORMATTER_CRATE_W_CDM
 *                            TYPE_DIG_FMT_PLUS_CRATE     TYPE_FORMATTER_CRATE_PLUS
 *                            TYPE_PM_COUNT               TYPE_PM_COUNTER              
 *                            TYPE_PWR_BOARD              TYPE_POWER_BOARD
 *                            TYPE_SM_CRATE_CTRL          TYPE_SM_CRATE_CONTROL
 *                            TYPE_TH_RF01                TYPE_TH_RF01_PIN
 *                            TYPE_TH_SM_HPC_CRATE        TYPE_TH_SMHPC_CRATE
 *                            TYPE_TVIF01_CTRL            TYPE_TVIF01_CONTROL           
 *                            TYPE_TH_AP                  TYPE_TH_ANALOG_PIN
 *                            TYPE_SB_DIG_CRATE           TYPE_SBD_DIG_16_CRATE
 *                                                        TYPE_SBD_DIG_32_CRATE
 *                            TYPE_SYNCH_CS_TH_BP         TYPE_TH_CS_24_04_CRATE
                                                          TYPE_TH_CS_24_16_CRATE
 *
 *
 *                       Also added the following:
 *                         TYPE_TH_SMHT_48_CRATE
 *                         TYPE_TH_SMHT_72_CRATE
 *                         TYPE_TH_SMHT_96_CRATE
 *                         
 *  96-02-29    gjr     SPR #8320 - added TYPE_UTH_WBS_HT
 *  96-02-29    gjr     SPR #8296 - added TYPE_DPS100 
 *  95-06-07    JEC     SPR #6884 - add TYPE_TH_VMATRIX
 *  02/07/95    pk      SPR #6280 - add Big Cut Th Crate Changes
 *  02/03/95    pk      add TYPE_TH_SM_TMU_MUX
 *  01/19/95    pk      SPR #6185 - add Time Analyzer test head card
 *  08/04/94    pk      SPR #5760 - add new CBX/CIF board types
 *  07/11/94    pk      add TC_CRATE_2, TC_CRATE_2_PSC
 *  06/10/94    JEC     Changed definition of NO_CRATE from (0xffff) to (-1).  This
 *                      was done to allow comparison with type signed short using 
 *                      gnu compiler.  Yes, I checked all uses of NO_CRATE, and it 
 *                      will work.
 *  04/04/94    pk      SPR #5240 - add  IGEN_CIF_2 support
 *  03/07/94    pk      add Single Bay Digital Crate, SCANA crate definitions
 *  02/14/94    pk      add SYNC_AC_160 test head board types                       
 *  01/04/94    pk      SPR #4119 - add high voltage ring applications boards
 *  11/23/93  Dan & bkd Added TYPE_AP_96PIN_CRATE, TYPE_AP_OCTAL_SOURCE & TYPE_APC_CIF
 *  11/04/93    pk      SPR #3943 - add TVIF01
 *  11/04/93    pk      SPR #4234 - add UTH_FILTER_AC_1_CHAN, UTH_FILTER_AC_2_CHAN
 *  07-15-93    Dan     Added TYPE_TH_SM_VMS320_JUMPER
 *  06-17-93    Dan     Added TYPE_DIG_FMT_PLUS_CRATE for the Synchro Plus.
 *  02-22-93    JEC     Added Hiper pin and SSD cards
 *  05-05-92    FLB     Added TYPE_AC_TH_TIME_ANA card per spr2385.
 *  05-04-92    FLB     Changed TYPE_TH_SM_RF02 from 2020 to 2067 per spr2147.
 *  03-11-92    FLB     Added TYPE_HMS_TH_DP_TERMINATOR.
 *  01-01-92    RTP     Added TYPE_DSP_HR_CIF_ANALOG, TYPE_TH_SM_DSP_HR_BUFFER, and TYPE_HMS_TH_DSP_HR_BUFFER
 *  01-30-92    FLB     Added TYPE_AC_TH_WBS, TYPE_HMS_TH_WBS and TYPE_WBS_PADDLE
 *                          per spr 1964.
 *  12/12/91    pk      Add TYPE_PVI_NMUX_240_50 (merge PVI into 4.4)
 *  91-11-18    jfs     ANSI Conversion.
 *  11-02-91    FLB     Added new definition for TYPE_DIG_FMT_CIFD_HSC
 *  10-01-91    FLB     Added new HT UTH boards TYPE_UTH_VREF_SERVO and TYPE_UTH_FILTER
 *                          per spr1544 and conversation with Eric Norton.
 *  08-21-91    FLB     Added new HPC board TYPE_HPC_TH_AP_JUMPER.
 *                      Added new user boards TYPE_TH_SM_USER_TEST & TYPE_TH_HT_USER_TEST
 *                      Added new RF boards TYPE_RF01_GEN_IF_II, TYPE_TH_HT_RF02
 *                          and TYPE_TH_SM_RF02
 *  05-14-91    AMM     Added TYPE_UTH_ATTEN_GAIN and TYPE_UTH_TRIM_LOAD.
 *  05-03-91    TGA     Added part numbers for option crate and pvi boards
 *                          including PSK_12V_12V.
 *  04-11-91    FLB     Changed TYPE_TCAL and TYPE_TCAL_CIF to TYPE_SPG_64K and
 *                          TYPE_SPG_CIF respectively per SPR 978 request.
 *  02-19-91    FLB     Added new board TYPE_DIG_FMT_CIFD_DTM.
 *  02-06-91    FLB     Added new AC board TYPE_AC_TH_AP_CBIT_JUMPER.
 *  01-31-91    FLB     Added new HPC boards TYPE_TH_SM_HPC_MTX_32 and 
 *                          TYPE_TH_SM_HPC_VMS_MTX_16.
 *  01-23-91    FLB     Added new HPC boards TYPE_TH_SM_HPC_USER and 
 *                          TYPE_TH_SM_HPC_DIGITAL_PIN because new part numbers have
 *                          been created for HPC.
 *                      Added new RF01 TH boards TYPE_TH_RF01 and TYPE_TH_SM_RF01 so
 *                          that they can be made legal in test heads.
 *  12-11-90    FLB     Added new DTM boards TYPE_UTM_DTM_MH_CONTROL and TYPE_DTM_CIF
 *                          so that they can be made legal in the analog crate.
 *  11-12-90    FLB     Added new supply TYPE_PSH_29V_24V_15V_HD which is needed by
 *                          the High Voltage Digital Pin cards.
 *  10-22-90    FLB     Added TYPE_DIG_FMT_CRATE_W_CDM and TYPE_CDM_CIF in support of
 *                          new formatter crate.
 *  09-25-90    FLB     Added definition for TYPE_HMS_TH_DP_HV.
 *  08-27-90    AMM     Added new SMHPC crate and board definitions
 *  06-19-90    FLB     Added definition for TYPE_RF_TH_96_CRATE which is the correct
 *                          backplane for a HiT with RF01 option.
 *                      Deleted definitions obsoleted 11-07-89, 10-18-89 and 06-09-89
 *  05-08-90    FLB     Added definition for TYPE_RF01_AUDIO_IF_II and 
 *                          TYPE_RF01_UTM_CONTROL_II.
 *  03-06-90    FLB     Added TYPE_TH_SM_ATTEN_GAIN so that this new board can
 *                          be configured into the test heads.
 *  12-07-89    FLB     Added TYPE_TH_SM_PROTO_BIG so that this new board can be
 *                          configured into the test heads.
 *  11-27-89    FLB     Added TYPE_IGEN_64K since there are now two part numbers for
 *                          IGEN boards.
 *  11-08-89    FLB     Added TYPE_LASER_IF so that it can legally be installed in
 *                          a pin crate.
 *                      Changed CRATE_TYPE_CT from 8 to 9 to accomodate 
 *                          TYPE_HMS_TH_CRATE.
 *  11-07-89    FLB     Obsoleted the definitions of HIT_SOCKET_ADAPTER, 
 *                          HIT_SWAP_BLOCK, SM_SOCKET_ADAPTER and SM_SWAP_BLOCK
 *                          since they have been placed in the pwrup_tabs so that
 *                          less work is required when a new type of head is added to
 *                          the system.
 *  10-18-89    FLB     Added definitions for TYPE_HMS_TH_AP, TYPE_HMS_TH_DSP_BUFFER,
 *                          TYPE_HMS_TH_MATRIX, TYPE_HMS_TH_CRATE, TYPE_HMS_TH_BUS_IF,
 *                          TYPE_HMS_TH_PWR_ADAPTER_A and TYPE_HMS_TH_DP
 *                          to support HMS.
 *                      Deleted individual alpha rev definitions obsoleted 06-09-89.
 *                      Obsoleted "BOARD / POWER SOURCE COUNTS" since the tables in
 *                          tcif_pwrup_tabs.c contain these numbers in a way that is
 *                          guaranteed to always be properly maintained.
 *                      Obsoleted TMID_TABLE_SIZE and CRATE_TYPE_CT 
 *                          since they are not needed, and require
 *                          extra maintenance to ensure that they always reflect
 *                          the definitions made elsewhere.
 *                      Changed TYPE_TH_SM_THBIF to TYPE_SM_TH_BUS_IF so that it 
 *                          would be consistent with the other definitions for boards
 *                          serving the same purpose.
 *                      Changed TYPE_PSH_CTRL to TYPE_PSH_CONTROL to match the name
 *                          used for other control boards.
 *  09-26-89    FLB     Changed TYPE_RF01_AUDIO_IF from 1770 to 1730 as it should be.
 *  07-26-89    FLB     Changed TYPE_PM_PLL to TYPE_PM_CLK_GEN since it is more than
 *                          just a PLL so its identification has been changed.
 *  07-24-89    FLB     Changed SM_TH_BD_CT from 82 to 81 because there are 82 entries
 *                          in the tables, the backplane is not supposed to be counted.
 *                          This was causing the REV_A synchromaster head to not allow
 *                          a card in slot 30.
 *  07-06-89    FLB     Added definitions RF_BD_CT, RF_SRC_CT, TYPE_RF_CRATE,
 *                          TYPE_RF01_UTM_CONTROL, TYPE_RF01_AUDIO_IF, TYPE_RF01_GEN_IF,
 *                          and TYPE_UTH_RF01 to support new RF crate.
 *                      Added definitions TYPE_VMS_20_FMT and TYPE_VMS_08_FMT so
 *                          that it can be made legal to install a VMS_08_FORMATTER
 *                          in a synchromaster when the time comes.  TYPE_VMS_20_FMT
 *                          is synonomous with TYPE_DSP_FMT since that is what it has
 *                          been called since the beginning.
 *                      Added definitions TYPE_UTH_MATRIX, TYPE_UTH_HSXMIT, 
 *                          TYPE_UTH_LSXMIT, TYPE_UTH_RECV, TYPE_UTH_HSDR, 
 *                          TYPE_UTH_QDCL, TYPE_UTH_SAMPVM, TYPE_UTH_SERVO_CMP, and 
 *                          TYPE_UTH_VREF so that they can be made legal in a test head.
 *                      Made the definition for TYPE_THI_1 the same as TYPE_UTH_MATRIX
 *                          since that is what it actually is.
 *                      Added definitions TYPE_UTM_DTM_CONTROL, TYPE_UTM_DTM_ANA and 
 *                          TYPE_UTM_DTM_ANA2 so that they will be legal in the analog crate.
 *  06-09-89    FLB     Moved the definitions of REV_LEVEL_CT, REV_A, REV_B, REV_C,
 *                          and REV_ONE from just before the EEPROM definitions to
 *                          the bottom with the LEGAL REV LEVEL definitions where
 *                          they more logically belong.  Then changed them from
 *                          a simple enumeration of values to match the major_rev_level
 *                          of the previous set of defines.
 *                      Added ALPHA_REV_MASK and NUM_REV_MASK to take the place of
 *                          REV_MASK since numeric and alpha rev's must be masked
 *                          differently or else rev's 1..9 would become NULL.
 *                      Obsoleted the definitions of REV_LEVEL_CT since it was not
 *                          incremented when the fourth rev level was added, it is
 *                          not likely that it is being used.
 *                      Obsoleted all individual alpha rev definitions since they are
 *                          not likely to be of use, and the existance of such definitions
 *                          which are not all-inclusive can make for maintenance
 *                          problems.  They are left as obsolete so that if there are
 *                          integration problems, they can easily be reinstated if that
 *                          is what is best.  The use of REV_ONE should probably also be
 *                          obsoleted.
 *                      Added definitions of REV_06 through REV_09 to ensure that an
 *                          inclusive set of numeric definitions existed to the maximum
 *                          which currently exists.
 *  06-07-89    FLB     Added definition for TKN_BAD_HEAD_COUNT.
 *  06-05-89    FLB     Added definition for TKN_BAD_HEAD_ASSIGNMENT.
 *  05-22-89    FLB     Moved definitions for MAX_CRATE_NUM, TC_CRATE_NUM, and
 *                          TH_BASE_NUM to cctm_conv.h so that they can be shared 
 *                          across the system.  TH_BASE_NUM became TH_CC_BASE.
 *                      Moved definition for MAX_HEAD_NUM to head_util.h where
 *                          it can be shared system wide.
 *                      Deleted definitions for TH_CRATE_NUM, and TH2_CRATE_NUM 
 *                          since they are no longer needed.  The file cctm_conv.h
 *                          now exports macros to provide the functionality which
 *                          they provided.
 *                      Added definition of SNUM_MASK to ensure that it is consistant
 *                          with that of WILDCARD.
 *                      Moved special slot definitions SLOT_BP, SLOT_SB, and SLOT_SA
 *                          to pwrup_slots.h where all other slot definitions reside.
 *                      Added the Clock and Enable definitions for the Test Head Card 
 *                          Bus.
 *                      Changed definitions for legal rev levels 0 through 10 from
 *                          numeric to ASCII.  Names for 0..5 were changed to reflect
 *                          the string expected.
 *  04-20-89    Ross    Added REV_C definition
 *  03-10-89    Ross    Added DSP_CIF_ANALOG (dsp module)
 *  01-28-89    Ross    Added types for Synchromaster Formatter
 *  01-17-89    Ross    Added types for Synchromaster
 *  09-26-88    Dean    Added PSH_3X_2V
 *  08-28-88    Sumi    Added second test head crate.
 *  08-04-88    Sumi    Added Pattern Crate Data
 */
                                        
#ifndef PWRUP_H
#define PWRUP_H

#define  NO_EN                  (-1)
#define  REQ                    (YES)
#define  OPT                    (NO)
#define  GRD                    0
     
#define  TKN_D_COLON            0x0010
#define  TKN_D_DASH             0x0011
#define  TKN_D_EQUAL            0x0012
#define  WILDCARD               0xffffffff
#define  SNUM_MASK              0x00ffffff

#define  EMPTY_SLOT             0xffff
#define  NO_CRATE               (-1)

#define  PSCTRL_SRC             0
#define  PS_SRC                 1

/************************************************************************************
 *      EEPROM DATA
 ************************************************************************************
 */

/* Eeprom commands.
 */
#define  EE_WRDS                0x80   /* Disable writes and stores */
#define  EE_WREN                0x84   /* Enable writes and stores */
#define  EE_STORE               0x81   /* Store RAM in eeproms */
#define  EE_SLEEP               0x82   /* Enter sleep mode */
#define  EE_WRITE               0x83   /* Write data into RAM */
#define  EE_RECALL              0x85   /* Recall eeprom data into RAM */
#define  EE_READ                0x86   /* Read data from RAM */

#define  READ_MODE              0x02
                       
/* Eeprom addresses : bits 6:3
 */
#define  BOARD_ID               0x00   /* Loc 0: board id */
#define  REV_LEVEL              0x08   /* Loc 1: board rev level */
#define  SERIAL_NUM_HI          0x10   /* Loc 2: serial number[1] */
#define  SERIAL_NUM_LO          0x18   /* Loc 3: serial number[2] */
#define  VARIATION              0x20   /* Loc 4: (upper) variation */
#define  CHECKSUM               0x20   /*        (lower) checksum */
#define  STORE_COUNT            0x28   /* Loc 5: store count */
#define  TRANS_NUM_HI           0x30   /* Loc 6: transmittal number[1] */
#define  TRANS_NUM_LO           0x38   /* Loc 7: transmittal number[2] */
#define  MANUF_DATE             0x40   /* Loc 8: manufacturing date */
#define  EE_SPARE_1             0x48   /* Loc 9: spare */
#define  EE_SPARE_2             0x50   /* Loc A: spare */ 
#define  LTX_ERROR_HI           0x58   /* Loc B: LTX error code [1] */
#define  LTX_ERROR_LO           0x60   /* Loc C: LTX error code [2] */
#define  ERROR_DATE             0x68   /* Loc D: Last error date */
#define  SOFTWARE_REV           0x70   /* Loc E: software version/rev */
#define  EE_CHECKSUM            0x78   /* Loc F: rework/checksum */
   
/* Eeprom clock and enable line masks for all crates other than
 * the Test Head crate.
 */
#define  CLK0                   0x0001
#define  CLK1                   0x0002
#define  CLK2                   0x0004
#define  CLK3                   0x0008
#define  CLK4                   0x0010
#define  CLK5                   0x0020
#define  CLK6                   0x0040
#define  CLK7                   0x0080
#define  EN0                    0x0100
#define  EN1                    0x0200
#define  EN2                    0x0400
#define  EN3                    0x0800
#define  EN4                    0x1000
#define  EN5                    0x2000
#define  EN6                    0x4000
#define  EN7                    0x8000
#define  EE_BACKPLANE           (CLK7 + EN7)

/* Eeprom clock and enable line masks for Test Head crate cards.
 */                                     /* Bits 7..4 - TH Clock lines */
#define  TH_CLK0                0x00    /*  0000 xxxx */
#define  TH_CLK1                0x10    /*  0001 xxxx */
#define  TH_CLK2                0x20    /*  0010 xxxx */
#define  TH_CLK3                0x30    /*  0011 xxxx */
#define  TH_CLK4                0x40    /*  0100 xxxx */
#define  TH_CLK5                0x50    /*  0101 xxxx */
#define  TH_CLK6                0x60    /*  0110 xxxx */
#define  TH_CLK7                0x70    /*  0111 xxxx */
#define  TH_CLK8                0x80    /*  1000 xxxx */
#define  TH_CLK9                0x90    /*  1001 xxxx */
#define  TH_CLK10               0xA0    /*  1010 xxxx */
#define  TH_CLK11               0xB0    /*  1011 xxxx */
#define  TH_CLK12               0xC0    /*  1100 xxxx */
#define  TH_CLK13               0xD0    /*  1101 xxxx */
#define  TH_CLK14               0xE0    /*  1110 xxxx */
#define  TH_CLK15               0xF0    /*  1111 xxxx */

/* Extra VX4 THBIF clocks */             /* Bits 9:8 - Extra TH clock lines */
#define  TH_CLK16               0x100    /*  xx01 0000 xxxx */
#define  TH_CLK17               0x110    /*  xx01 0001 xxxx */
#define  TH_CLK18               0x120    /*  xx01 0010 xxxx */
#define  TH_CLK19               0x130    /*  xx01 0011 xxxx */
#define  TH_CLK20               0x140    /*  xx01 0100 xxxx */
#define  TH_CLK21               0x150    /*  xx01 0101 xxxx */
#define  TH_CLK22               0x160    /*  xx01 0110 xxxx */
#define  TH_CLK23               0x170    /*  xx01 0111 xxxx */
#define  TH_CLK24               0x180    /*  xx01 1000 xxxx */
#define  TH_CLK25               0x190    /*  xx01 1001 xxxx */
#define  TH_CLK26               0x1A0    /*  xx01 1010 xxxx */
#define  TH_CLK27               0x1B0    /*  xx01 1011 xxxx */

/* Extra Clk  lines for VX5_EPC Bif */
#define  TH_CLK28               0x1C0    /*  xx01 1100 xxxx */
#define  TH_CLK29               0x1D0    /*  xx01 1101 xxxx */

                                        /* Bits 3:2 - Enable lines. */
#define  TH_EN0                 0x00    /*  xxxx 00xx */
#define  TH_EN1                 0x04    /*  xxxx 01xx */
#define  TH_EN2                 0x08    /*  xxxx 10xx */
#define  TH_EN3                 0x0C    /*  xxxx 11xx */

/*VX4 Extra TH_EN lines */                /* Bit 12 - Extra enable line*/
#define  TH_EN4                 0x1000    /*  xxx1 xxxx xxxx 00xx */
#define  TH_EN5                 0x1004    /*  xxx1 xxxx xxxx 01xx */
#define  TH_EN6                 0x1008    /*  xxx1 xxxx xxxx 10xx */
#define  TH_EN7                 0x100C    /*  xxx1 xxxx xxxx 11xx */


                                        /* Bits 2:1 - Data lines. */
#define  TH_DATA0               0x00    /*  0xxx xx00 */
#define  TH_DATA1               0x01    /*  0xxx xx01 */
#define  TH_DATA2               0x02    /*  0xxx xx10 */
#define  TH_DATA3               0x03    /*  0xxx xx11 */
#define  TH_BACKPLANE           (TH_CLK6 + TH_EN0 + TH_DATA2)

/***********************************************************************************
 *      Clock and Enable definitions for the Test Head Card Bus
 ***********************************************************************************
 */
#define  THC_CLK0               0x00    /* x000 xxx0 */
#define  THC_CLK1               0x10    /* x001 xxx0 */
#define  THC_CLK2               0x20    /* x010 xxx0 */
#define  THC_CLK3               0x30    /* x011 xxx0 */
#define  THC_CLK4               0x40    /* x100 xxx0 */
#define  THC_CLK5               0x50    /* x101 xxx0 */
#define  THC_CLK6               0x60    /* x110 xxx0 */
#define  THC_CLK7               0x70    /* x111 xxx0 */
#define  THC_EN0                0x00    /* 0xxx 000x */
#define  THC_EN1                0x02    /* 0xxx 001x */
#define  THC_EN2                0x04    /* 0xxx 010x */
#define  THC_EN3                0x06    /* 0xxx 011x */
#define  THC_EN4                0x08    /* 0xxx 100x */
#define  THC_EN5                0x0A    /* 0xxx 101x */
#define  THC_EN6                0x0C    /* 0xxx 110x */
#define  THC_EN7                0x0E    /* 0xxx 111x */

/***********************************************************************************
 *      TYPES  (PART NUMBERS)
 ***********************************************************************************
 */

/* Reference info: HT head  = "TH_HT..." or "HMS"
                   HiT head = "TH_..."
                   AC head  = "TH_SM..."
                   High Pin Count AC = "TH_SM_HPC..."
*/
/* backplanes */
#define TYPE_ANALOG_CRATE                    931                    
#define TYPE_DPS_CRATE                      1450                    
#define TYPE_PIN_CRATE                       930                    
#define TYPE_TC_CRATE                        932                    
#define TYPE_TC_CRATE_2                     2615
#define TYPE_FUSION_VME_CRATE               2590
#define TYPE_TH_CRATE                        937                    
#define TYPE_TH_96_CRATE                    1047                    
#define TYPE_PATTERN_CRATE                  1470                    
#define TYPE_TH_SM_BC_CRATE                 1560                    
#define TYPE_TH_SM_CRATE                    1560     /* can't tell these apart */               
#define TYPE_FORMATTER_CRATE                1463                    
#define TYPE_TH_SMHPC_CRATE                 1883                    
#define TYPE_TH_SMHPC_240_CRATE             1883     /* can't tell these apart */                  
#define TYPE_TH_SMHPC_BACKPLANE             1883     /* can't tell these apart */                 
#define TYPE_FORMATTER_CRATE_W_CDM          1935                    
#define TYPE_FORMATTER_CRATE_PLUS           2149                    
#define TYPE_AP_96PIN_CRATE                 2137                    
#define TYPE_RF_CRATE                       1769     /* var 0 */
#define TYPE_OPTION_CRATE                   1769     /* var 1 */
#define TYPE_RF_TH_96_CRATE                 1837     /* There is no corresponding crate in pwrup_types */               
#define TYPE_TH_AC_160_CRATE                2184                    
#define TYPE_TH_AC_160_BC_CRATE             2184     /* can not distinguish from ac 160 */

#define TYPE_SBD_DIG16_CRATE                2209     /* var 0 */    
#define TYPE_SBD_DIG32_CRATE                2209     /* var 1 */                   
#define TYPE_SCANA_CRATE                    2213                    
#define TYPE_TH_SMHT_48_CRATE               1812     /* var 1 */                  
#define TYPE_TH_SMHT_48_BC_CRATE            1812     /* var 1 - can't tell these apart */ 
#define TYPE_TH_SMHT_72_CRATE               1812     /* var 2 */               
#define TYPE_TH_SMHT_72_BC_CRATE            1812     /* var 2 - can't tell these apart */
#define TYPE_TH_SMHT_96_CRATE               1812     /* var 3 */               
#define TYPE_TH_SMHT_96_BC_CRATE            1812     /* var 3 - can't tell these apart */ 
#define TYPE_TH_SMHT_64_CRATE               1812     /* var 4 */               
#define TYPE_TH_SMHT_64_BC_CRATE            1812     /* var 4 - can't tell these apart */ 
#define TYPE_TH_CS_24_04_CRATE              2525    /* var 01 */
#define TYPE_TH_CS_24_16_CRATE              2525    /* var 02 */
#define TYPE_TH_FUSION_HF_CRATE             2758
#define TYPE_TH_FUSION_HF_DIGITAL_BP        7409
#define TYPE_TH_FUSION_HF_VX4_DIGITAL_BP    7476
#define TYPE_TH_FUSION_HF_16_MOD_CRATE       698    /* TH_HF_16_MOD */

#define TYPE_DRVR_PSEUDO_CRATE               780    /* Drivers pseudo-crate for inventory      */
#define TYPE_GPIB_PSEUDO_CRATE               781    /* gpib pseudo-crate for inventory         */
#define TYPE_GPIB_OP_CRATE                   781    /* also used for the OP type gpib devices  */
#define TYPE_NON_EE_PSEUDO_CRATE             782    /* non_eepromed pseudo-crate for inventory (var = 0 ) */
#define TYPE_DEVICES_PSEUDO_CRATE            782    /* user_config devices pseudo crate. */
                                                    /* It differs from NON_EE_PSEUDO_CRATE in variation field (var = 1 ) */
#define TYPE_DIGITAL_CRATE                   782    /* var 02 - 05 for 4 digital crates*/
#define TYPE_SBUS_GPIB_PSEUDO_CRATE          782    /* var 06 */
#define TYPE_HSS_BUS_CRATE                   782    /* var 07 */

/*Put extm crate defintiions here */
#define TYPE_CX_CRATE                        161    /* EXTM  CX crate for inventory     */
#define TYPE_CX_TESTHEAD                     164    /* EXTM  CX Testhead for inventory     */
#define TYPE_DMX_TESTHEAD                    260    
#define TYPE_AMX_TESTHEAD                    249    /* var 0 */
#define TYPE_EX_TESTHEAD                     249    /* var 1 */
#define TYPE_MX_TESTHEAD                    1030    /*var 0*/
#define TYPE_MX20C_TESTHEAD                 1030    /*var 20*/
#define TYPE_GENERIC_TESTHEAD               9997      
#define TYPE_GENERIC_CRATE                  9998      
#define TYPE_EXTM_CRATE                     9999      

/* boards */
#define TYPE_ANY_BOARD_OK                 0xffff

#define TYPE_AP_CONTROL                      915                    
#define TYPE_AP_SOURCE                      1032                    
#define TYPE_AP_SOURCE_A                     912                    
#define TYPE_AP_OCTAL_SOURCE                2135                    
#define TYPE_CBITS                           917                    
#define TYPE_CRATE_CONTROL                   914                    
#define TYPE_DBIF                            992                    
#define TYPE_DPS                             920                    
#define TYPE_DPS100                         1545                    
#define TYPE_DPS_CONTROL                     915     /* this was part 0 */
#define TYPE_EBIF                            925
#define TYPE_FUSION_VME_PS_CONTROL          2735
#define TYPE_VX4_VME_PS_CONTROL             2267
#define TYPE_GLBIF                          2593
#define TYPE_LBIF                            924
#define TYPE_MBIF                            939                    
#define TYPE_MS_ANALOG                       908                    
#define TYPE_MS_RELAY                        909                    
#define TYPE_MS_CONTROL                      910                    
#define TYPE_MS_ACCELERATOR                  911                    
#define TYPE_PH_CONTROL                      918                    
#define TYPE_PIN_MATRIX                      916
#define TYPE_PM_CLK_DISTRIBUTION            2739
#define TYPE_PM_CLK_GEN                      929
#define TYPE_PM_COMBO                       2738
#define TYPE_PM_COMBO_CIF                   2759
#define TYPE_PM_COUNTER                      926
#define TYPE_PM_EVENT                        927                    
#define TYPE_DPS_MOD                        1026                    
#define TYPE_PS_CONTROL                      948

#define TYPE_SPARE                             0                   
#define TYPE_TM_MATRIX                       921                    
#define TYPE_TMU_ANALOG                      922                    
#define TYPE_TMU_CONTROL                     997                    
#define TYPE_TMU_DIGITAL                     923                    
#define TYPE_USER_TM                         919                    
#define TYPE_USER_TM_CONTROL                 913                    
#define TYPE_APC_CIF                        2175                    
                                                                    
#define TYPE_LASER_IF                       1832                    
                                                                    
#define TYPE_TH_ANALOG_PIN                  1033                    
#define TYPE_TH_AP_A                         903                    
#define TYPE_TH_BUS_IF                       936                    
#define TYPE_TH_MATRIX                       933                    
#define TYPE_TH_MS_BUFFER                    907                    
#define TYPE_TH_POWER_BACKPLANE             1591                    
#define TYPE_TH_TMU                          935                    
#define TYPE_TH_USER_TM                      934  
#define TYPE_UTH_AUXGEN_JMP                 6893                
#define TYPE_TH_VMATRIX                     6996                    
#define TYPE_TH_SMS_HS_BUFFER               2742
#define TYPE_TH_SMS_HR_BUFFER               2061
#define TYPE_TH_SMS_IF_BUFFER               3036
#define TYPE_TH_SMS_HS2_BUFFER              3031
                                                                    
#define TYPE_UTH_FILTER                     1891                    
#define TYPE_UTH_VREF_SERVO                 1892                    
                                                                    
#define TYPE_UTH_ATTEN_GAIN                 1950                    
#define TYPE_UTH_TRIM_LOAD                  1952                    

#define TYPE_HT_USER_TEST                   2003 
#define TYPE_TH_SM_USER_TEST                2012                    
                                                                    
#define TYPE_UTH_MATRIX                     1513                    
#define TYPE_THI_1                          1513  /* same as TYPE_UTH_MATRIX  */
#define TYPE_UTH_HSXMIT                     1617                    
#define TYPE_UTH_LSXMIT                     1589                    
#define TYPE_UTH_RECV                       1587                    
#define TYPE_UTH_HSDR                       1538                    
#define TYPE_UTH_QDCL                       1649                    
#define TYPE_UTH_SAMPVM                     1658                    
#define TYPE_UTH_SERVO_CMP                  1583                    
#define TYPE_UTH_VREF                       1757                    
                                                                    
#define TYPE_UTH_RF01                       1568                    
#define TYPE_TH_RF01_PIN                    1794                    
#define TYPE_TH_SM_RF01                     1878                    
#define TYPE_TH_HT_RF02                     1961                    
#define TYPE_TH_SM_RF02                     2067                    
#define TYPE_TH_RF02_AC_PLUS_PIN            2834


#define TYPE_UTM_DTM_MH_CONTROL             1869                    
#define TYPE_UTM_DTM_CONTROL                1590                    
#define TYPE_UTM_DTM_ANA                    1588                    
#define TYPE_UTM_DTM_ANA2                   1810                    
#define TYPE_DTM_CIF                        1919                    
                                                                    
#define TYPE_PSK_MSM                        1014                    
#define TYPE_PSK_MSM_2                      1045                    
#define TYPE_PSK_MSS                        1015                    
#define TYPE_PSK_MSS_2                      1044                    
#define TYPE_PSK_TC                         1016                    
#define TYPE_PSK_TC_A                        981                    
#define TYPE_PSK_TH                         1017                    
#define TYPE_PSK_USER_TM                    1018                    
#define TYPE_PSK_2V_5V                      1007                    
#define TYPE_PSK_2V_5V_A                     951                    
#define TYPE_PSK_5V_5V                      1012                    
#define TYPE_PSK_5V_5V_A                     952                    
#define TYPE_PSK_5V_12V                     1010                    
#define TYPE_PSK_5V_48V                     1011                    
#define TYPE_PSK_5V_48V_2                   1043                    
#define TYPE_PSK_15V_15V                    1006                    
#define TYPE_PSK_40V_40V                    1008                    
#define TYPE_PSK_48V_48V                    1009                    
#define TYPE_PSK_48V_48V_2                  1042                    
#define TYPE_PSK_95V_95V                    1013                    
#define TYPE_PSK_95V_95V_A                   975                    
#define TYPE_PSK_12V_12V                    1615                    
                                                                    
#define TYPE_APA                            1628                    
#define TYPE_APA_CIF                        1629                    
#define TYPE_APG                            1473                    
#define TYPE_APG_CIF                        1480                    
#define TYPE_DIG_FMT                        1465                    
#define TYPE_DIG_FMT_CBXA                   1491                    
#define TYPE_DIG_FMT_CBXB                   1492                    
#define TYPE_DIG_FMT_CBXC                   1493                    
#define TYPE_DIG_FMT_CBXD                   1494                    
#define TYPE_DIG_FMT_CIFA                   1466                    
#define TYPE_DIG_FMT_CIFB                   1467                    
#define TYPE_DIG_FMT_CIFC                   1468                    
#define TYPE_DIG_FMT_CIFD                   1469                    
#define TYPE_DIG_FMT_CIFD_DTM               1954                    
#define TYPE_DIG_HSC_CIFD                   1998                    
#define TYPE_DIG_PIN_CTRL                   1471                    
#define TYPE_DIG_PIN_CONTROL                1471                    
#define TYPE_DPA                            1472                    
#define TYPE_DPA_CIF                        1479                    
#define TYPE_DPC_CIF                        1478                    
#define TYPE_DPC_MODULE                     1499                    
#define TYPE_DPC_PROTO                      1650                    
                                                                    
#define TYPE_DSP_FMT                        1476                    
#define TYPE_VMS_20_FMT                     1476        /* same as TYPE_DSP_FMT */
#define TYPE_VMS_08_FMT                     1716                    
                                                                    
#define TYPE_DSP_CBXA                       1483                    
#define TYPE_DSP_CBXB                       1484                    
#define TYPE_DSP_CBXC                       1485                    
#define TYPE_DSP_CBXD                       1486                    
#define TYPE_IGEN                           1474                    
#define TYPE_IGEN_64K                       1841                    
#define TYPE_IGEN_CIF                       1481                    
#define TYPE_MASTER_CLK_CIF                 1627                    
#define TYPE_MASTER_CLK_CIF_HS              2523                    
#define TYPE_MASTER_CLK                     1477                    
#define TYPE_SM_CRATE_CONTROL               1624                    
#define TYPE_SPG_64K                        1475                    
#define TYPE_SPG_CIF                        1482                    
#define TYPE_TCAL_RMT_CIF                   1640                    
#define TYPE_TCAL_RMT                       1464                    
#define TYPE_CDM_CIF                        1934                    
                                                                    
#define TYPE_TH_SM_ANALOG_PIN               1533                    
#define TYPE_TH_SM_AP_JUMPER                1708                    
#define TYPE_TH_SM_CB                       1559                    
#define TYPE_TH_SM_DIGITAL_PIN              5579                    
#define TYPE_TH_SM_DP_JUMPER                1709                    
#define TYPE_TH_SM_DSP_BUFFER               1532                    
#define TYPE_TH_SM_DSP_HR_BUFFER            2060                    
#define TYPE_TH_SM_MS_BUFFER                1535                    
#define TYPE_TH_SM_PROTO                    1707                    
#define TYPE_TH_SM_PROTO_BIG                1822                    
#define TYPE_SM_TH_BUS_IF                   1531                    
#define TYPE_SM_HPC_TH_BUS_IF               1888                    
#define TYPE_TH_SM_TMU_BUFFER               1529                    
#define TYPE_TH_SM_TMU_DIRECT               1530                    
#define TYPE_TH_SM_USER                     1534                    
#define TYPE_TH_SM_ATTEN_GAIN               1838                    
#define TYPE_TH_SM_HPC_ANALOG_PIN           1881                    
#define TYPE_TH_SM_HPC_AP_JUMPER            1534    /* same as (TYPE_TH_SM_USER) but maybe the same as part 2040??? */
#define TYPE_TH_SM_HPC_DIGITAL_PIN          1926                    
#define TYPE_TH_SM_HPC_USER                 1929                    
#define TYPE_TH_SM_HPC_MTX_32               1930                    
#define TYPE_TH_SM_HPC_VMS_MTX_16           1936                    
#define TYPE_AC_TH_AP_CBIT_JUMPER           1957                    
#define TYPE_HPC_TH_AP_JUMPER               2040                    
#define TYPE_TH_SM_VMS320_JUMPER            2170                    
                                                                    
#define TYPE_PSH_CONTROL                    1558                    
#define TYPE_PSH_3X_2V                      1657                    
#define TYPE_PSH_3X_5V                      1459                    
#define TYPE_PSH_3X_8V                      1656                    
#define TYPE_PSH_3X_15V                     1460                    
#define TYPE_PSH_1X_15V                     1460    /* variation 1 */                   
#define TYPE_PSH_3X_24V                     1595                    
#define TYPE_PSH_3X_6PT5V_HD                1547                    
#define TYPE_PSH_3X_10V_HD                  1655                    
#define TYPE_PSH_15V_15V                    1461                    
#define TYPE_PSH_24V_24V_15V                1541                    
#define TYPE_PSH_15V_15V_5V_HD              1593                    
#define TYPE_PSH_24V_24V_15V_HD             1654                    
#define TYPE_PSH_29V_24V_15V_HD             1917                    
#define TYPE_PSH_48V_48V                    1462                    
#define TYPE_PSH_48V_48V_15V_HD             1592                    
#define TYPE_PSH_V1_V2_V3                   1626                    
#define TYPE_PSH_TH_SM_REG                  1546                    
                                                                    
#define TYPE_DSP_CIF_ANALOG                 1685                    
#define TYPE_DSP_HR_CIF_ANALOG              2059                    
                                                                    
#define TYPE_RF01_UTM_CONTROL               1779                    
#define TYPE_RF01_AUDIO_IF                  1730                    
#define TYPE_RF01_GEN_IF                    1795                    

#define TYPE_RF_UTM_CONTROL                 1864   /* replacement for TYPE_RF01_UTM_CONTROL_II because it applies to both rf01 and rf02 */
#define TYPE_RF_AUDIO_IF                    1863   /* replacement for TYPE_RF01_AUDIO_IF_II because it applies to both rf01 and rf02 */                 
#define TYPE_RF02_GEN_IF                    2019   /* replacement for TYPE_RF01_GEN_IF_II because it only applies to rf02 */                 

#define TYPE_PVI_PSC                        1939                    
#define TYPE_PVI_CONTROL                    1947                    
#define TYPE_PVI_PS_CH_240_50               1987                    
#define TYPE_PVI_PS_120_25                  1986                    
#define TYPE_PVI_NMUX_240_50                1971                    
#define TYPE_PVI_UMUX_240_50                1983                    
#define TYPE_TH_PVI_BUS_IF                  1972                    
#define TYPE_TH_LEFT_PVI_BP                 1968                    
#define TYPE_TH_RIGHT_PVI_BP                1969                    
#define TYPE_TH_PVI_20A_PIN                 1967                    
#define TYPE_TH_PVI_RET_AMP                 1938                    

#define TYPE_CPS_CONTROL                    2896
#define TYPE_PPS_CONTROL                    2796
#define TYPE_CPS_CONTROL_800                3180 
#define TYPE_PPS_CONTROL_800                3181 
#define TYPE_CPS_PMPC                        222
#define TYPE_PPS_PMPC                       2823
#define TYPE_TH_PPS_5A_PIN                  2794
#define TYPE_TH_CPS_5A_PIN                  2792
#define TYPE_TH_ECPS_PROTO_PIN              1088
#define TYPE_TH_ECPS_60A_PIN                3054
#define TYPE_TH_PPS_DVM_EEBIF                  7

#define TYPE_TVIF01_CONTROL                 6778                    
#define TYPE_TVIF01_PSK                     6776                    
                                                                    
#define TYPE_HMS_TH_AP                      1802                    
#define TYPE_HMS_TH_DP                      5868                    
#define TYPE_TH_DIGITAL_HV_PIN              5868    /* variation 1 */                
#define TYPE_TH_DIGITAL_PIN                 5868    /* variation 1 - same as above */                
#define TYPE_HMS_TH_DP_HV                   5980                    
#define TYPE_HMS_TH_DSP_BUFFER              1806                    
#define TYPE_TH_DSP_BUFFER                  1806    /* can't tell these apart */                  
#define TYPE_HMS_TH_DSP_HR_BUFFER           2061                    
#define TYPE_TH_DSP_HR_BUFFER               2061    /* can't tell these apart */                  
#define TYPE_HMS_TH_MATRIX                  1814                    
#define TYPE_HMS_TH_BUS_IF                  1807
#define TYPE_TH_POWER_ADAPTER               1817                
#define TYPE_HMS_TH_PWR_ADAPTER_A           1817    /* can't tell these apart */                  
#define TYPE_HMS_TH_DP_TERMINATOR           2069                    
                                                                    
#define TYPE_AC_TH_WBS                      1990                    
#define TYPE_TH_WBS                         1990                    
#define TYPE_HMS_TH_WBS                     1963                    
#define TYPE_UTH_WBS_HT                     2714                    
#define TYPE_WBS_PADDLE                     2050                    
                                                                    
#define TYPE_AC_TH_TIME_ANA                 2055                    
                                                                    
#define TYPE_HMS_TH_HIPER_DIG_PIN           2157                    
#define TYPE_TH_SM_HIPER_DIG_PIN            2080                    
#define TYPE_TH_DIG_HIPER_PIN               2080  /* can't tell these apart */                 
                                                                    
#define TYPE_DIG_SSD_AB                     2068                    
#define TYPE_DIG_SSD_C                      2120                    
#define TYPE_DIG_SSD_D                      2121                    
                                                                    
                                                                    
#define TYPE_HVR_UTM_CONTROL                2076                    
#define TYPE_HVR_UTM_ANALOG                 2077                    
#define TYPE_HVR_UTH                        2002                    
                                                                    
#define TYPE_TH_SM_TMU_MUX                  2682                    

#define TYPE_UTH_HT_VMS_MUX                 2596

#define TYPE_SYNC_AC_160_TH_PWR_BKPLN       2228                                                    
#define TYPE_TH_AC_160_PWR_BACKPLANE        2228  /* can not distinguish between these two */

#define TYPE_PSH_3X_24H                     2612                                                    
#define TYPE_PSH_3X_6PT5H_HD                2613                                                    
#define TYPE_PSH_3X_17H                     2614                                                    
#define TYPE_PSH_SM_TH_REG_160              2201                                                    
                                                                                                    
#define TYPE_PSK_5V_12V_2                   2224                                                    
                                                                                                    
#define TYPE_IGEN_CIF_2                     2216                                                    
#define TYPE_TC_CRATE_2_PSC                 2625                                                    
                                                                                                    
#define TYPE_FMT_CBX_CIF_AB                 2660                                                    
#define TYPE_FMT_CBX_CIF_C                  2661                                                    
#define TYPE_FMT_CBX_CIF_D                  2662                                                    

#define TYPE_TH_TIME_ANALYZER               2672                                                    

/* add new Big Cut power supply, th power crate backplane part #'s  */

#define TYPE_TH_LAMBDA_PWR_BP               2683    /* Lambda TH Power Backplane */                 
                                                                                                    
#define TYPE_TH_PDC_25_25_CL                1381    /* 25V,25V Current Limiting */                  
#define TYPE_TH_PDC_15_15_CL                1382    /* 15V,15V Current Limiting */                  
#define TYPE_TH_PDC_5P3_5P1_CL              1383    /* 5.3V,5.1V Current Limiting */                
#define TYPE_TH_PDC_12_4P8_CL               1384    /* 12V,4.8V Current Limiting */                 
#define TYPE_TH_PDC_25_25                   1385    /* 25V,25V */                                   
#define TYPE_TH_PDC_15_15                   1386    /* 15V,15V */                                   
#define TYPE_TH_PDC_5P1                     1387    /* 5.1V */                                      
#define TYPE_TH_PDC_11P8_5P2                1388    /* 11.8V,5.2V */                                
#define TYPE_TH_PDC_12_14                   1389    /* 12V,14V */                                   
#define TYPE_TH_PDC_5P3                     1390    /* 5.3V */                                      
#define TYPE_TH_PDC_11P7_5P1                1391    /* 11.7V,5.1V*/                                 
#define TYPE_TH_PDC_24_24                   1392    /* 24V,24V*/                                    
#define TYPE_TH_PDC_5P3_5P3                 1393    /* 5.3V,5.3V*/

#define TYPE_TH_PDC_5P3_5P1                 2301    /* 5.3V,5.1V */
#define TYPE_TH_PDC_12_75W                  2302    /* 12V/75W */
#define TYPE_TH_PDC_15_15_10A               2303    /* 15V, 15V - 10A */
#define TYPE_TH_PDC_5P1_75W                 2304    /* 5.1V/75W */
#define TYPE_TH_PDC_15_15_20A               2305    /* 15V, 15V - 20A */

#define TYPE_LAMBDA_PS_CTRL                 2684    /* Obvious */                                   

#define TYPE_PSK_15V_15V_HD                 2697    /* Heavy duty psk_15v_15v for AP96 crate */     

/* Add CE compliant Lambda supplies */

#define TYPE_TH_PDC_25_25_CE                  80    /* 25V,25V_CE */    
#define TYPE_TH_PDC_15_15_CE                  81    /* 15V,15V_CE */                                   
#define TYPE_TH_PDC_5P3_5P1_CE                82    /* 5.3V,5.1V_CE */
#define TYPE_TH_PDC_12_75W_CE                 83    /* 12V/75W_CE */
#define TYPE_TH_PDC_15_15_10A_CE              84    /* 15V, 15V - 10A_CE */
#define TYPE_TH_PDC_5P1_75W_CE                85    /* 5.1V/75W_CE */
#define TYPE_TH_PDC_5P1_CE                    86    /* 5.1V_CE */                                      
#define TYPE_TH_PDC_5P3_CE                    88    /* 5.3V_CE */                                      


/* these are defined for compatibility with pwrup_types.h */
#define TYPE_PSH_0V_24V_15V                 1541   /* variation 2 */
#define TYPE_PSH_24V_0V_15V                 1541   /* variation 1 */
#define TYPE_TH_SM_THBIF                    1531   /* same as TYPE_SM_TH_BUS_IF */
#define TYPE_TH_SM_UTH_FILT_AC_1            2161   /* same as UTH_FILTER_AC_1_CHAN */
#define TYPE_TH_SM_UTH_FILT_AC_2            2162   /* same as UTH_FILTER_AC_2_CHAN */

/* I DON'T KNOW PART NUMBERS FOR THESE! */
#define TYPE_SP_USER_PIN_CARD                0
#define TYPE_TH_TMU_SOURCE                   0
#define TYPE_POWER_BOARD                     0
#define TYPE_DAC_BOARD                       0
#define TYPE_CAL_BOARD                       0
#define TYPE_PSH_48V_48V_0V                  0                                            
#define TYPE_TH_DP_TERMINATOR                0
#define TYPE_TH_CBITS                        0                                              
#define TYPE_HT_RF02                         0

#define TYPE_TH_PDC_2P1                      (2307)     /* 2.1V power supply for WBS pincards */
#define TYPE_UTH_SMS_WBFE_HF                 ( 307)     /* WBS HF Test Head pin cards */



/*********************************************************************/
/* Digital Crate and test head boards part numbers                   */
/*********************************************************************/
#define TYPE_DPRO_BD         7461
#define TYPE_HSDC_BD         7439
#define TYPE_TLBD_BD         7419
#define TYPE_TSI3_BD         7495 
#define TYPE_CTMUX_BD        7449
#define TYPE_DPROL_BD        7438
#define TYPE_PECCT_BD        7435
#define TYPE_PECHF_BD        7393
#define TYPE_PECHV_BD        207
#define TYPE_TLBD2_BD        7477
#define TYPE_TPAT2_BD        7219
#define TYPE_TSICT_BD        7462
#define TYPE_TSINT_BD        7368
#define TYPE_CBIFNT_BD       7305
#define TYPE_DPROPL_BD       2393
#define TYPE_DWBFCT_BD       7463
#define TYPE_DWBFNT_BD       7284
#define TYPE_FARMCT_BD       7441
#define TYPE_FARMNT_BD       7313
#define TYPE_FLMYDB_BD       7448
#define TYPE_FLMYHF_BD       7410
#define TYPE_TPAT2A_BD       7335
#define TYPE_TPATHF_BD       7335
#define TYPE_TPATNT_BD       7310
#define TYPE_TRIGNT_BD       7455  
#define TYPE_TSI500_BD       7445
#define TYPE_TSINTa_BD       7467
#define TYPE_CBIFGL2_BD      7478
#define TYPE_DWBFNTa_BD      7468
#define TYPE_FARM500_BD      7446

/************************************************************************************
 *      ERRORS
 ************************************************************************************
 */

/* User configuration errors.
 */
#define  TKN_INVALID_LINE       10
#define  TKN_UNKNOWN_CRATE      11
#define  TKN_UNKNOWN_SLOT       12
#define  TKN_BAD_CRATE_NUMBER   13
#define  TKN_BAD_HEAD_NUMBER    14
#define  TKN_BAD_CRATE_TYPE     15
#define  TKN_BAD_SLOT_TYPE      16
#define  TKN_BAD_DEV_TYPE       17
#define  TKN_BAD_BOARD_ID       18
#define  TKN_BAD_BOARD_VAR      19
#define  TKN_BAD_BOARD_REV      20
#define  TKN_BAD_BOARD_SNUM     21
#define  TKN_BAD_CTRL_NUM       22     
#define  TKN_MULTDEF_CTRL_NUM   23
#define  TKN_MULTDEF_SLOT       24
#define  TKN_MULTDEF_CRATE      25
#define  TKN_BAD_HEAD_ASSIGNMENT 26
#define  TKN_BAD_HEAD_COUNT     27
#define  TKN_UNKNOWN_DEVICE_TAG 28
#define  TKN_UNKNOWN_DEVICE     29
#define  TKN_BAD_PN_PFX         30
#define  TKN_MULTDEF_TAG        31
#define  TKN_BAD_BASELINE_NAME  32
#define  TKN_BAD_HVDP_FARM      33
#define  TKN_MULT_DEF_DRVR      34
#define  TKN_MULT_DEF_FIRSTCHAN 35
#define  TKN_MULT_DEF_HSSBOX    36

#define  TKN_HEAD_2_NO_SUPPORT  37

/* Send command related error */
#define  TKN_BAD_SEND_CMD       40
#define  TKN_BAD_SEND_STS       41
#define  TKN_BAD_SEND_OPT       42
#define  TKN_BAD_SEND_HEX       43
#define  TKN_BAD_SEND_WORD      44
#define  TKN_BAD_SEND_LWORD     45
#define  TKN_BAD_SEND_FLT       46
#define  TKN_BAD_SEND_DBL       47
#define  TKN_BAD_SEND_FILE      48
#define  TKN_BAD_SEND_TM        49
#define  TKN_BAD_SEND_DATA      50
#define  TKN_SEND_CMD_ERR       51


#define  PU_BAD_CRATE_NUMBER        1      /* pwrup_fail */
#define  PU_UNCONFIGURED_CRATE      2      /* fail */
#define  PU_CRATE_NOT_PRESENT       3      /* fail */
#define  PU_ILLEGAL_BOARD           4      /* fail */
#define  PU_BAD_POWER_LEVEL         5      /* fail */
#define  PU_UNEXPECTED_CRATE_TYPE   6      /* fail */
#define  PU_RESOURCE_TABLE_ERR      7      /* pwrup_fail */
#define  PU_UNCONFIGURED_SLOT       8
#define  PU_WRONG_BOARD_ID          9
#define  PU_BAD_BOARD              10
#define  PU_NO_PH_CTRL             11

/* Synchro-CS Test Head Cards */
#define TYPE_CS_TH_OCTAL_AP                 2524
#define TYPE_CS_TH_RF_SOURCE                2717
#define TYPE_CS_TH_RF_MEASURE               2716
#define TYPE_CS_TH_USER_1                   2566
#define TYPE_CS_TH_USER_2                   2567

/* RF/CS option crate boards */
#define TYPE_RF_PM_GPIB_INTFC               2579
#define TYPE_RF_CNTRL_PPC603                2580
#define TYPE_RFMP_CNTRL_PPC603               645
#define TYPE_PPC603_CONTROL                 2592   /* PPC603 base design controller */      
#define TYPE_TH_RF3500_BIDIR_MODULE         2838
#define TYPE_TH_RFMP_BIDIR_MODULE            649
#define TYPE_TH_RF_6GHZ_BIDIR_MODULE         706

/* Fusion HF Test Head Cards */
#define TYPE_HF_TH_PWR_ADAPTER              2769
#define TYPE_HF_TH_THBDHF                   7401
#define TYPE_HF_TH_BUS_IF                   2783
#define TYPE_UTH_HF_AWS1000                 2787
#define TYPE_PPC603_CONTROL                 2592   /* PPC603 base design controller */      
#define TYPE_TH_HF_PECVX                    7493
#define TYPE_TH_HF_TMBD                     7475
#define TYPE_TH_HF_TMBD2                    2330
#define TYPE_TH_HF_FACB                     7474
#define TYPE_TH_HF_FTBP                     7472
#define TYPE_TH_HF_VXBUF                    7482
#define TYPE_TH_HF_VX4_THBIF                 709
#define TYPE_TH_HF_POWER_BD                 2851
 
#define TYPE_LAMBDA_VX4_PS_CTRL              669
#define TYPE_LAMBDA_VX4_PS_CTRL_2           3007
                                     
/*VX4 tlbd3 card */ 
#define TYPE_VX4_TLBD3                      7479

/*VX5 Specific boards */ 
#define TYPE_TH_FUSION_HF_VX5_DIGITAL_BP    3030
#define TYPE_TH_HF_JPEC                     3038

/*VX5_EPC Specific Boards */
#define TYPE_TH_HF_VX5_EPCBIF_BP            7777   /*Temp # dlr */
#define TYPE_TH_DBP_1                       3152
#define TYPE_TH_DBP_2                       3153
#define TYPE_TH_HF_VXBUF_EPC                3170
#define TYPE_TH_HF_TMBD_EPC                 3171
#define TYPE_TH_HF_FACB_EPC                 3172

/* GTO_ML Specific Board */
#define TYPE_TH_HF_GTO_ML                   3136
#define TYPE_TH_HF_GTO_ML_JPEC              3157
#define TYPE_TH_HF_GTO_ML_PECVX             3202

/* GPCB Specific Board */
#define TYPE_TH_HF_GPCB                     3262

/*VX6 Specific boards */ 
/* #define TYPE_TH_FUSION_HF_VX6_DIGITAL_BP    3081    Originally for 32 chan CPEC */
/* #define TYPE_TH_HF_CPEC                     3033    Originally for 32 chan CPEC */
/* #define TYPE_TH_HF_FAXB                     3037    Originally for 32 chan CPEC */
/* #define TYPE_TH_HF_TMXB                     3068    Originally for 32 chan CPEC */

/*FX1 (974) Boards we reference in pwrup*/
#define TYPE_TH_TMBDFX                        1010
#define TYPE_TH_TMBDFX_TMU                    1011  
#define TYPE_TH_TMBDFX_REFCLK                 1012
#define TYPE_TH_TMBDFX_TMU_REFCLK              500
#define TYPE_TH_TMBDFX_DIR                    1107
#define TYPE_TH_TMBDFX_DIR_TMP                1108  
#define TYPE_TH_TMBDFX_DIR_REFCLK             1109
#define TYPE_TH_TMBDFX_DIR_TMP_REFCLK         1110

/* CPEC16 Specific Boards */
#define TYPE_TH_HF_FTBPX                      3111
#define TYPE_TH_FUSION_HF_VX6_DIGITAL_BP      3112
#define TYPE_TH_HF_TMXB                       3113
#define TYPE_TH_HF_FAXB                       3114
#define TYPE_TH_HF_FTBPX_POWER_BOARD          3115
#define TYPE_TH_HF_CPEC                       3118

/* Inventory Virtual Board additions */

/* gpib boards */
#define TYPE_GPIB_HP3458A                   (5193)   // 783
#define TYPE_GPIB_HP3457A                   (9669)   // 784
#define TYPE_GPIB_RE122                     (9782)   // 785
#define TYPE_GPIB_RF_GEN_SMHU                (443)   // 786
#define TYPE_GPIB_QUAD_POWER_SUP            (1232)   // 787
#define TYPE_GPIB_URV_5                     (9749)   // 788
#define TYPE_GPIB_RF_GEN_SME03               (526)   // 789
#define TYPE_GPIB_LOC_OSC_ANRITSU            (444)   // 790
#define TYPE_GPIB_AWS_800                   (9982)   // 791
#define TYPE_GPIB_AWS_1000                  (9982)   // 792
#define TYPE_GPIB_KEITHLEY_237              (1225)   // 793
#define TYPE_GPIB_RF_GEN_SMIQ                (530)   // 794
#define TYPE_GPIB_AWS_2000                  (9982)   // 

#define TYPE_ACMUX                          (7263)

                                                
/* Non_Ee boards */                             
#define TYPE_NON_EE_TMU_PLUS_DTS_RECV       1823
#define TYPE_NON_EE_TMU_PLUS_GPIB           2561 
#define TYPE_NON_EE_TMU_PLUS_DTS             795
#define TYPE_NON_EE_PTS                      797                        
#define TYPE_NON_EE_VP_SKY_I                 798
#define TYPE_NON_EE_VP_SKY_II                799
#define TYPE_NON_EE_VP_SIM                   722
#define TYPE_NON_EE_VP_CSPI_8M               723
#define TYPE_NON_EE_VP_CSPI_64M              724
#define TYPE_NON_EE_VP_SUNTC                 725
/* #define TYPE_NON_EE_TMU_PLUS_DTS_RECV        796 */
/* #define TYPE_NON_EE_TMU_PLUS_GPIB            794 */

/***********************************************************************************
 *      LEGAL REV LEVELS
 ***********************************************************************************
 */
/* The ALPHA_REV_MASK guarantees upper case
 */
#define ALPHA_REV_MASK      0xdf00
#define NUM_REV_MASK        0xffff

#define  REV_A                  0x4100
#define  REV_B                  0x4200
#define  REV_C                  0x4300
#define  REV_AA                 0x4141

#define  REV_ONE                REV_01

#define  REV_00                 0x3030
#define  REV_01                 0x3031
#define  REV_02                 0x3032
#define  REV_03                 0x3033
#define  REV_04                 0x3034
#define  REV_05                 0x3035
#define  REV_06                 0x3036
#define  REV_07                 0x3037
#define  REV_08                 0x3038
#define  REV_09                 0x3039
#define  REV_10                 0x3130


/***********************************************************************************
 * OBSOLETED BOARD/CRATE NAMES
 * These don't agree with pwrup_types.h, so I'll keep them working,
 * but take them out of the mainstream.  Eventually, they should be cleared out of 
 * the system completely.  
 ***********************************************************************************
 */
/* crates */

#define  TYPE_DIG_FMT_CRATE                 1463                    
#define  TYPE_DIG_FMT_CRATE_W_CDM           1935                    
#define  TYPE_DIG_FMT_PLUS_CRATE            2149                    
#define  TYPE_TH_SM_HPC_CRATE               1883                    
#define  TYPE_HMS_TH_CRATE                  1812  
#define  TYPE_SB_DIG_CRATE                  2209                    
#define TYPE_SYNCH_CS_TH_BP                 2525
 
/* boards */

#define  TYPE_CBITS_64                       917                    
#define  TYPE_DIG_FMT_CIFD_HSC              1998                    
#define  TYPE_PM_COUNT                       926                    
#define  TYPE_PWR_BOARD                     0
#define  TYPE_SM_CRATE_CTRL                 1624                    
#define  TYPE_TH_RF01                       1794                    
#define  TYPE_TVIF01_CTRL                   6778                    
#define  TYPE_TH_AP                         1033                    
#define  TYPE_UTH_FILTER_AC_1_CHAN          2161                    
#define  TYPE_UTH_FILTER_AC_2_CHAN          2162                    
#define  TYPE_TH_HT_USER_TEST               2003 
#define  TYPE_RF01_UTM_CONTROL_II           1864                    
#define  TYPE_RF01_AUDIO_IF_II              1863                    
#define  TYPE_RF01_GEN_IF_II                2019                    

#define TYPE_SMS_CRATE                      2726 /* sms crate              */
#define TYPE_SMS_DIGITAL                    2728 /* sms digital board      */
#define TYPE_SMS_DIGITAL_PPMC750            2289 /* sms digital board      */
#define TYPE_SMS_ANALOG_HS                  2743 /* sms analog board - hs  */
#define TYPE_SMS_ANALOG_HS_SO               2743 /* sms analog board - hs - source only  */
#define TYPE_SMS_ANALOG_HS_MO               2743 /* sms analog board - hs - source only  */
#define TYPE_SMS_ANALOG_HR                  2749 /* sms analog board - hr  */
#define TYPE_SMS_ANALOG_HR_SO               2749 /* sms analog board - hr - source only  */
#define TYPE_SMS_ANALOG_HR_MO               2749 /* sms analog board - hr - source only  */
#define TYPE_SMS_ANALOG_IF                  2241 /* sms analog board - if  */
#define TYPE_SMS_ANALOG_IF_SO               2241 /* sms analog board - if - source only  */
#define TYPE_SMS_ANALOG_IF_MO               2241 /* sms analog board - if - source only  */
#define TYPE_SMS_CLK_DIST                   2595 /* sms distribution board */
#define TYPE_PSH_24V_17V_0V                 2752
#define TYPE_PSH_2X_5_3                     2727
#define TYPE_TH_SMS_AC_HS                   2741
#define TYPE_PSH_2X_2V                      1657
#define TYPE_TH_SMS_HT_HS                   2742
#define TYPE_TH_SMS_HT_IF                   3036
#define TYPE_TH_SMS_HT_HS2                  3031
#define TYPE_PSH_2X_2V                      1657

/* SCANAII CRATE */
#define TYPE_SCANAII_CRATE                  2831 
#define TYPE_CBITS_64_64                    2833 
#define TYPE_DC100                          2826
#define TYPE_PSH_2X_15V                       92
#define TYPE_PSH_12V_5V_2V                    94
#define TYPE_PSH_48V_48V_48V                  91


/* the following types are used in the CTMU inventory */
#define TYPE_WAVE_DTS2070                   5224
#define TYPE_WAVE_DTS2075                   5282

/* Action Bus Distribution Board */
#define TYPE_ACTION_BUS_DIST_BOARD           626

/* EX to HF adapter board */
#define TYPE_TH_MSRF_EX_HF_ADAPTER          3230 /* Back to original */

#define TYPE_TH_RASP_EX_HF_ADAPTER          1047  
#define TYPE_TH_BAPS_EX_HF_ADAPTER          1048
#define TYPE_TH_USR1_EX_HF_ADAPTER          1049
#define TYPE_TH_USR2_EX_HF_ADAPTER          1050
#define TYPE_TH_USR3_EX_HF_ADAPTER          1051
#define TYPE_TH_USR4_EX_HF_ADAPTER          1052
#define TYPE_TH_USR5_EX_HF_ADAPTER          1053
#define TYPE_TH_USR6_EX_HF_ADAPTER          1054
#define TYPE_TH_USR7_EX_HF_ADAPTER          1055
#define TYPE_TH_USR8_EX_HF_ADAPTER          1056
       
#endif /* PWRUP_H */

