/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 * DP_CHAN_REGISTERS.H -- defines for the Formatter registers 
 *
 *  Revision:
 *              97-02-07    ero     Added MAX_WPM, memory size for waveform pattern memory.
 *              97-01-31    RTP     HSDP added DP_CIF_TYPE_HSD
 *              96-08-13    RTP     SPR 9176 Added 100uv head room to the hiper card simulation
 *                                  limits for signal guard SGH_MAX, SGH_MIN, SGL_MAX, SGL_MIN
 *              95-07-27    RTP     SPR 7106/7111 add CRATE_FMT_W_CDM_SW5 & CRATE_FMT_W_CDM_SW5_OFFSET
 *                                  for channels 241 through 288
 *              18-Nov-93   JEC     SPR 4295 (2nd try) added new constants MAX_HIPER_DELTA_V, 
 *                                  MIN_DELTA_V for use in simulator, also modified DVL_LMAX,
 *                                  DVH_LMIN, and DVH_HMIN to be consistant with real driver.
 *              16-Sep-93   Dan     Added EDGES_PER_SSD
 *              26-Aug-93   Dan     Replaced SSD_DDLY_OVER_ERR with SSD_T0_MARKER_ERR.
 *              29-Jul-93   Dan     Added SSD_LD_DRV_PAT & SSD_LD_CMP_PAT for pattern loads.
 *              25-Jun-93   JEC     Changed constants HIPER_SGL_INIT and HIPER_SGH_INIT to
 *                                  conform with hardware.
 *              02-Jun-93   Dan     Added the new fault bit, HSX_TRIGGER_ERR.
 *              31-Mar-93   Dan     Added SSD_DDLY_OVER_ERR & SSD_VERN_OVER_ERR in order for 
 *                                  easier debugging in case the hardware is limited.
 *                                  Also redefined HSX_HARDWARE_ERR to HSX_SEGMENT_ERR 
 *                                  since it is used only for segment violations. 
 *                                  HSX_HARDWARE_ERR is now the OR of all 3.
 *              23-Mar-93   Dan     Added the SSD_DATA_SCLR_ERR bit for invalid data scalers.
 *              18-Mar-93   JEC     More constants for HSC, SSD, HSC.
 *              26-Feb-93   JEC     Added constants for configuration of hiper card, SSD,
 *                                  and HSC.
 *              10-Feb-93   JEC     Added constants for hiper pin card.
 *              08-Jan-93   Dan     Renamed all HSC_ faults to HSX_ label names
 *              20-May-92   Dan     Added HSC_HARDWARE_ERR fault constant. (spr 2501)
 *              07-May-92   SKIP    Changed value of MAX_FRM from 0xfff to 0x1000. This
 *                                  constant represents the formatter log size, which
 *                                  is 4096 not 4095. It is used when formatter log
 *                                  data is requested, and did not allow returning
 *                                  full log information. For SPR# 1534.
 *              26-Mar-92  Dan      Added HSC PRESENT_ERR & HSC_SCALER_ERR fault constants
 *              03-Mar-92  Dan      Added HSC fault constants
 *      SKIP    11/14/91    ANSI TASK FORCE
 *              08-May-91  jec      Added CONFIG_DRIVER_CHIP and CONFIG_DRIVER_CHIP_DRV.
 *              23-Apr-91  jec      Added definition of GATE22_XTAL_MODE.
 *              14-Apr-91  SKIP     Commented out the absolute defines for the shadow 
 *                                  register definitions. The address are all wrong due
 *                                  to the change in CHAN_SERVO_LEN. Uncommented the
 *                                  relative defines that had been commented out for
 *                                  Microtek 3.3 compiler.
 *              12-Apr-91  SKIP     Changed CHAN_SERVO_LEN from 0x0E to 0x0F which is the
 *                                  actual size of the register.
 *              06-Dec-90  wendy    Added TH_CHAN_DP_RLY, TH_CHAN_AP_RLY, TH_CHAN_CAL_RLY,
 *                                  TH_CHAN_DC_CAL, to be used with dp_quick
 *              11-Oct-90  wendy    Added the constants for the types of pin cards
 *                                      available DP_TYPE_LO_VOLT or DP_HI_TYPE_VOLT 
 *              09-Oct-90  wendy    Added constants for high voltage pin card
 *              25-sep-90   ejg     Changes for 144 pins           
 *              04-May-90   ejg     Updates for microtek compiler
 *              19-Mar-90   Ross    Changed CHAN_FRM_START_ADR from 0x600000 --> 0x680000
 *                                          CHAN_DRM_START_ADR from 0x640000 --> 0x600000
 *                                          CHAN_DSM_START_ADR from 0x680000 --> 0x640000
 *                                  Removed CHAN_AFM_START_ADR 0x600000
 *              15-Mar-90   Ross    Changed PPF_REV_B from NO to 2 
 *              09-Jan-90   JEZ     Updated ISNK/ISRC nominal and other defines.
 *              13-Dec-89   JEZ     remove dependency on dp_ap_const.h            
 *              02-Aug-89   JEZ     Added MAX_WCM.                                
 *              25-Jul-89   JEZ     Removed S2 from GATE21_S3_S2_S1_S0_ST_FMT.
 *              07-Jul-89   JEZ     Added constants for fail recording, quick fail const.            
 *              06-Jul-89   JEZ     Modified fail line enables to reflect real PPF.
 *              14-Jun-89   JEZ     edge cal offset now drive/cmp dependent.
 *              10-JAN-89   JEZ     Changes per 09-Jan-89 update of register spec.
 *              23-DEC-88   JEZ     Created.
 */
#ifndef DP_CHAN_REGISTERS_H 
#define DP_CHAN_REGISTERS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*-------------------------------------------------------*/
/*---------------- PPF Revision Defines -----------------*/
/*-------------------------------------------------------*/

#define PPF_REV_A   1
#define PPF_REV_B   2

/*-------------------------------------------------------*/
/*---------------- Formatter Memory Map -----------------*/
/*-------------------------------------------------------*/
            
#define CHAN_CAL_FACTOR_ADR      0x000000
#define CHAN_LCL_DATA_ADR        0x100000
#define CHAN_SHDW_REG_START_ADR  0x100000
#define CHAN_CPM_START_ADR       0x400000
#define CHAN_WCM_START_ADR       0x500000
#define CHAN_DRM_START_ADR       0x600000  /* DATA RECORD  (LEARN) */
#define CHAN_DSM_START_ADR       0x640000  /* DATA SOURCE  (TEACH) */
#define CHAN_FRM_START_ADR       0x680000
#define CHAN_ACM_START_ADR       0x700000
#define CHAN_DPM_START_ADR       0x800000

/*-------------------------------------------------------*/
/*--------------- Formatter Memory Widths ---------------*/
/*-------------------------------------------------------*/

#define STATIC_MEM_WIDTH        1
#define WCM_DATA_WIDTH         12
#define CPM_DATA_WIDTH          1
#define FRM_DATA_WIDTH          4
#define DRM_DATA_WIDTH          2
#define DSM_DATA_WIDTH          2
#define ACM_DATA_WIDTH          4
#define DPM_DATA_WIDTH          1

/*-------------------------------------------------------*/
/*---------------- Formatter Memory Max Sizes -----------*/
/*-------------------------------------------------------*/

#define MAX_WCM                  0xFFF
#define MAX_FRM                  0x1000
/*#define MAX_FRM                  0xFFF*/
#define MAX_CPM                  0xFFFF
#define MAX_WPM                  0xFFFF


/******* FORMATTER REGISTERS ADDRESS ******/
/*                                            
 *       REGISTER                 SRA     ACCESS  CONTROL  FUNCTION
 *       --------                 ---     ------  -------  --------                      */
#define CHAN_TH_DATA_ADR          0x00  /*  R/W     CHAN   TEST HEAD RELAY & PIN REG     */
#define CHAN_TH_INTF_ADR          0x01  /*  W       CHAN   SELECT TH RLY(1) PIN REG(0)   */
                                       
#define CHAN_QUICK_FAIL_ADR       0x10  /*  R       PPF    PPF QUICK FAIL                */
#define CHAN_TGA_ADR              0x10  /*  W       PPF    PPF TIMING GENERATOR A        */
#define CHAN_TGB_ADR              0x11  /*  W       PPF    PPF TIMING GENERATOR B        */
#define CHAN_TGC_ADR              0x12  /*  W       PPF    PPF TIMING GENERATOR C        */
#define CHAN_TGD_ADR              0x13  /*  W       PPF    PPF TIMING GENERATOR D        */
#define CHAN_VERN1_ADR            0x14  /*  W       PPF    PPF PRIMARY VERNIER 1         */
#define CHAN_VERN2_ADR            0x15  /*  W       PPF    PPF PRIMARY VERNIER 2         */
#define CHAN_VERN3_ADR            0x16  /*  W       PPF    PPF PRIMARY VERNIER 3         */
#define CHAN_VERN4_ADR            0x17  /*  W       PPF    PPF PRIMARY VERNIER 4         */
#define CHAN_PPFCMD_ADR           0x18  /*  W       PPF    PPF COMMAND REGISTER          */
#define CHAN_GATE21_ADR           0x19  /*  W       PPF    PPF GATE 21 REGISTER          */
#define CHAN_GATE22_ADR           0x1a  /*  W       PPF    PPF GATE 22 REGISTER          */
#define CHAN_GATE23_ADR           0x1b  /*  W       PPF    PPF GATE 23 REGISTER          */
#define CHAN_SERVO_ADR            0x1c  /*  W       PPF    PPF SERVO OSCILLATOR          */
#define CHAN_TRIM1_2_ADR          0x1d  /*  W       PPF    PPF TRIM VERNIER 1 & 2        */
#define CHAN_TRIM3_ADR            0x1e  /*  W       PPF    PPF TRIM VERNIER 3            */
#define CHAN_TRIM4_ADR            0x1f  /*  W       PPF    PPF TRIM VERNIER 4            */
                                       
#define CHAN_DRV_RANGE_ADR        0x20  /*  W       CHAN   RAIL DVH & DVL RANGE          */
#define CHAN_CMP_RANGE_ADR        0x21  /*  W       CHAN   RAIL CVH, CVL & VREF RANGE    */
#define CHAN_ISRC_RANGE_ADR       0x22  /*  W       CHAN   RAIL ISRC RANGE               */
#define CHAN_ISNK_RANGE_ADR       0x23  /*  W       CHAN   RAIL ISNK RANGE               */

#define CHAN_CLEAR_DACS_ADR       0x24  /*  W       CHAN   STROBE TO RESET DACS          */
#define CHAN_UPDATE_DACS_ADR      0x25  /*  W       CHAN   STROBE TO CLK IN DAC VALUES   */

#define CHAN_DVH_DATA_ADR         0x29  /*  W       CHAN   RAIL DVH DAC                  */
#define CHAN_DVL_DATA_ADR         0x28  /*  W       CHAN   RAIL DVL DAC                  */
#define CHAN_CVH_DATA_ADR         0x2d  /*  W       CHAN   RAIL CVH DAC                  */
#define CHAN_CVL_DATA_ADR         0x2c  /*  W       CHAN   RAIL CVL DAC                  */
#define CHAN_VREF_DATA_ADR        0x2e  /*  W       CHAN   RAIL VREF DAC                 */
#define CHAN_ISRC_DATA_ADR        0x2b  /*  W       CHAN   RAIL ISRC DAC                 */
#define CHAN_ISNK_DATA_ADR        0x2a  /*  W       CHAN   RAIL ISNK DAC                 */
                                       
#define CHAN_DC_GATE_ADR          0x30  /*  W       MSTR   GATE ON(1) / GATE OFF(0)      */
#define CHAN_AGND_DZ_THGND_ADR    0x31  /*  W       MSTR   DZ(0)/ TH_GND(1)              */
#define CHAN_THB_MUX_ADR          0x32  /*  W       MSTR   CONNECT TEST HEAD B           */
#define CHAN_THA_MUX_ADR          0x33  /*  W       MSTR   CONNECT TEST HEAD A           */
#define CHAN_PINMODE_SEL_ADR      0x34  /*  W       CHAN   ECL GATE ARRAY C0NTR0L REG    */
                                                 
#define CHAN_THB_THA_ADR          0x40  /*  W       MSTR   ???????                       */
#define CHAN_PG2_PG1_ADR          0x41  /*  W       MSTR   CONNECT IPG1(0) IPG2(1)       */
#define CHAN_DSM_SEND_ADR         0x42  /*  W       MSTR   SELECT TEACH(1)/SEND(0) MUX   */
#define CHAN_CRF_WRF_ADR          0x43  /*  W       MSTR   FAIL MODE CRATE(1)/WRITE(0)   */
#define CHAN_SEND_MUX_ADR         0x44  /*  W       PPF    SELECT SERIAL PIN CONNECT     */
                                       
#define CHAN_SHFT_OFF_ADR         0x48  /*  W       MSTR   STROBE TO TURN OFF TH SELECT  */
#define CHAN_SHFT_CIF_ADR         0x49  /*  W       MSTR   STROBE TO SELECT TH = CIF     */
#define CHAN_SHFT_THB_ADR         0x4a  /*  W       MSTR   STROBE TO SELECT TH + THB     */
#define CHAN_SHFT_THA_ADR         0x4b  /*  W       MSTR   STROBE TO SELECT TH + THA     */
#define CHAN_SYNC_OFF_ADR         0x4c  /*  W       MSTR   STROBE TO TURN OFF SYNC SEL   */
#define CHAN_SYNC_FTP_ADR         0x4e  /*  W       MSTR   STROBE TO SELECT SYNC FTPOS   */
#define CHAN_SYNC_FTN_ADR         0x4f  /*  W       MSTR   STROBE TO SELECT SYNC FTNEG   */
                                       
#define CHAN_XFR_OFF_ADR          0x50  /*  W       MSTR   STROBE TO GET MEM IN PAT MODE */
#define CHAN_XFR_ACM_ADR          0x53  /*  W       MSTR   STROBE TO ACCESS EXT. WCM     */
#define CHAN_XFR_WRM_ADR          0x55  /*  W       MSTR   STROBE TO ACCESS DATA SCOPE   */
                                       
#define CHAN_XFR_CPMA_ADR         0x58  /*  W       MSTR   STROBE TO ACCESS CPM MODE A   */
#define CHAN_XFR_CPMB_ADR         0x59  /*  W       MSTR   STROBE TO ACCESS CPM MODE B!! */
#define CHAN_XFR_DPM_ADR          0x5a  /*  W       MSTR   STROBE TO ACCESS DPM          */
#define CHAN_XFR_WCM_ADR          0x5b  /*  W       MSTR   STROBE TO ACCESS WCM          */
#define CHAN_XFR_CPMC_ADR         0x5c  /*  W       MSTR   STROBE TO ACCESS CPM MODE C   */
#define CHAN_XFR_FRM_ADR          0x5d  /*  W       MSTR   STROBE TO ACCESS FAIL MEM     */
#define CHAN_XFR_DSM_ADR          0x5e  /*  W       MSTR   STROBE TO ACCESS TEACH MEM    */
#define CHAN_XFR_DRM_ADR          0x5f  /*  W       MSTR   STROBE TO ACCESS LEARN MEM    */
                                       
#define CHAN_TIME1_ADR            0x60  /*  W       MSTR   CONNECT TIME LINE A           */
#define CHAN_TIME2_ADR            0x61  /*  W       MSTR   CONNECT TIME LINE B           */
#define CHAN_TIME3_ADR            0x62  /*  W       MSTR   CONNECT TIME LINE C           */
                                       
#define CHAN_TRACK1_ADR           0x64  /*  W       MSTR   CONNECT TRACK LINE 1          */
#define CHAN_TRACK2_ADR           0x65  /*  W       MSTR   CONNECT TRACK LINE 2          */
                                       
#define CHAN_RECVHI1_ADR          0x68  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVHI2_ADR          0x69  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVHI3_ADR          0x6a  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVHI4_ADR          0x6b  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVLO1_ADR          0x6c  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVLO2_ADR          0x6d  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVLO3_ADR          0x6e  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
#define CHAN_RECVLO4_ADR          0x6f  /*  W       MSTR   CONNECT TO SERIAL PIN (REC)   */
                                       
#define CHAN_ID_CLASS_ADR         0xf8  /*  R       CHAN   BOARD TYPE                    */
#define CHAN_ID_CARD_ADR          0xf9  /*  R       CHAN   CRATE AND SLOT NUMBER         */
#define CHAN_ID_CODE_ADR          0xfa  /*  R       CHAN   BOARD INDEX                   */
#define CHAN_EVENT_ADR            0xfe  /*  ???     ????   ????                          */
#define CHAN_CLR_SYS_ADR          0xff  /*  ???     ????   ????                          */


/******* FORMATTER REGISTERS SIZES ******/
                                            /* access mechanism*/
                                            /* ----------------*/
#define CHAN_TH_DATA_LEN         0x09      /* SRSP9/SRPP      */
#define CHAN_TH_INTF_LEN         0x01      /* SRPP            */
                                  
#define CHAN_QUICK_FAIL_LEN      0x01      /*                 */
#define CHAN_TGA_LEN             0x17      /* SRSP23/SRPP     */
#define CHAN_TGB_LEN             0x17      /* SRSP23/SRPP     */
#define CHAN_TGC_LEN             0x17      /* SRSP23/SRPP     */
#define CHAN_TGD_LEN             0x17      /* SRSP22/SRPP     */
#define CHAN_VERN_LEN            0x10      /* SRSP15          */
#define CHAN_VERN1_LEN           0x10      /* SRSP15          */
#define CHAN_VERN2_LEN           0x10      /* SRSP15          */
#define CHAN_VERN3_LEN           0x10      /* SRSP15          */
#define CHAN_VERN4_LEN           0x10      /* SRSP15          */
#define CHAN_PPFCMD_LEN          0x0A      /* SRSP10/SRPP     */
#define CHAN_GATE_LEN            0x1C      /* SRSP28/SRPP     */
#define CHAN_GATE21_LEN          0x1C      /* SRSP28/SRPP     */
#define CHAN_GATE22_LEN          0x1C      /* SRSP28/SRPP     */
#define CHAN_GATE23_LEN          0x1C      /* SRSP28/SRPP     */
#define CHAN_SERVO_LEN           0x0F      /* SRSP15          */
#define CHAN_TRIM1_2_LEN         0x28      /* SRSP40          */
#define CHAN_TRIM3_LEN           0x28      /* SRSP40          */
#define CHAN_TRIM4_LEN           0x28      /* SRSP40          */
                                  
#define CHAN_CLEAR_DACS_LEN      0x01      /* SRSP1           */
#define CHAN_UPDATE_DACS_LEN     0x01      /* SRPP            */
                                  
#define CHAN_DAC_RANGE_LEN       0x01        
#define CHAN_DRV_RANGE_LEN       0x01      /* SRSP1           */
#define CHAN_CMP_RANGE_LEN       0x01      /* SRSP1           */
#define CHAN_ISRC_RANGE_LEN      0x01      /* SRSP1           */
#define CHAN_ISNK_RANGE_LEN      0x01      /* SRSP1           */
#define CHAN_DAC_LEN             0x0C        
#define CHAN_DVH_DATA_LEN        0x0C      /* SRSP12/SRPP     */
#define CHAN_DVL_DATA_LEN        0x0C      /* SRSP12/SRPP     */
#define CHAN_CVH_DATA_LEN        0x0C      /* SRSP12/SRPP     */
#define CHAN_CVL_DATA_LEN        0x0C      /* SRSP12/SRPP     */
#define CHAN_VREF_DATA_LEN       0x0C      /* SRSP12/SRPP     */
#define CHAN_ISRC_DATA_LEN       0x0C      /* SRSP12/SRPP     */
#define CHAN_ISNK_DATA_LEN       0x0C      /* SRSP12/SRPP     */
                                  
#define CHAN_DC_GATE_LEN         0x01      /* SRSP1           */
#define CHAN_AGND_DZ_THGND_LEN   0x01      /* SRSP1           */
#define CHAN_THB_MUX_LEN         0x01      /* SRSP1           */
#define CHAN_THA_MUX_LEN         0x01      /* SRSP1           */
#define CHAN_PINMODE_SEL_LEN     0x04      /* SRSP4           */
                                  
#define CHAN_THB_THA_LEN         0x01      /* SRSP1           */
#define CHAN_PG2_PG1_LEN         0x01      /* SRSP1           */
#define CHAN_DSM_SEND_LEN        0x01      /* SRSP1           */
#define CHAN_CRF_WRF_LEN         0x01      /* SRSP1           */
#define CHAN_SEND_MUX_LEN        0x02      /* SRSP2           */
                                  
#define CHAN_SHFT_OFF_LEN        0x01      /* SRSP1           */
#define CHAN_SHFT_CIF_LEN        0x01      /* SRSP1           */
#define CHAN_SHFT_THB_LEN        0x01      /* SRSP1           */
#define CHAN_SHFT_THA_LEN        0x01      /* SRSP1           */
#define CHAN_SYNC_OFF_LEN        0x01      /* SRSP1           */
#define CHAN_SYNCH_FTP_LEN       0x01      /* SRSP1           */
#define CHAN_SYNCH_FTN_LEN       0x01      /* SRSP1           */
                                  
#define CHAN_XFR_LEN             0x01      /* SRSP1           */
#define CHAN_XFR_OFF_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_ACM_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_WRM_LEN         0x01      /* SRSP1           */
                                  
#define CHAN_XFR_CPMA_LEN        0x01      /* SRSP1           */
#define CHAN_XFR_CPMB_LEN        0x01      /* SRSP1           */
#define CHAN_XFR_DPM_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_WCM_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_CPMC_LEN        0x01      /* SRSP1           */
#define CHAN_XFR_FRM_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_DSM_LEN         0x01      /* SRSP1           */
#define CHAN_XFR_DRM_LEN         0x01      /* SRSP1           */
                                  
#define CHAN_TIME1_LEN           0x04      /* SRSP4           */
#define CHAN_TIME2_LEN           0x04      /* SRSP4           */
#define CHAN_TIME3_LEN           0x04      /* SRSP4           */
                                  
#define CHAN_TRACK1_LEN          0x04      /* SRSP4           */
#define CHAN_TRACK2_LEN          0x04      /* SRSP4           */
                                  
#define CHAN_RECVHI1_LEN         0x04      /* SRSP4           */
#define CHAN_RECVHI2_LEN         0x04      /* SRSP4           */
#define CHAN_RECVHI3_LEN         0x04      /* SRSP4           */
#define CHAN_RECVHI4_LEN         0x04      /* SRSP4           */
#define CHAN_RECVLO1_LEN         0x04      /* SRSP4           */
#define CHAN_RECVLO2_LEN         0x04      /* SRSP4           */
#define CHAN_RECVLO3_LEN         0x04      /* SRSP4           */
#define CHAN_RECVLO4_LEN         0x04      /* SRSP4           */
                                  
#define CHAN_ID_LEN              0x10      /* SRSP16/SRPP     */
#define CHAN_ID_CLASS_LEN        0x10      /* SRSP16/SRPP     */
#define CHAN_ID_CARD_LEN         0x10      /* SRSP16/SRPP     */
#define CHAN_ID_CODE_LEN         0x10      /* SRSP16/SRPP     */
#define CHAN_EVENT_LEN           0x00      /* ???????         */
#define CHAN_CLR_SYS_LEN         0x00      /* ???????         */ 

/******* FORMATTER REGISTER SHADOWS ******/
/* Commented out because the sixe of CHAN_SERV_LEN changed and now the address
are all wrong !!!!! 4/14/91 SKIP
#define CHAN_TH_DATA_RLY_SHDW_ADR   0x100000
#define CHAN_TH_DATA_PIN_SHDW_ADR   0x100009
#define CHAN_TH_INTF_SHDW_ADR       0x100012
#define CHAN_A_TGA_SHDW_ADR         0x100013
#define CHAN_A_TGB_SHDW_ADR         0x10002a
#define CHAN_A_TGC_SHDW_ADR         0x100041
#define CHAN_A_TGD_SHDW_ADR         0x100058
#define CHAN_A_VERN1_SHDW_ADR       0x10006f
#define CHAN_A_VERN2_SHDW_ADR       0x10007f
#define CHAN_A_VERN3_SHDW_ADR       0x10008f
#define CHAN_A_VERN4_SHDW_ADR       0x10009f
#define CHAN_A_PPFCMD_SHDW_ADR      0x1000af
#define CHAN_A_GATE21_SHDW_ADR      0x1000b9
#define CHAN_A_GATE22_SHDW_ADR      0x1000d5
#define CHAN_A_GATE23_SHDW_ADR      0x1000f1
#define CHAN_A_SERVO_SHDW_ADR       0x10010d
#define CHAN_A_TRIM1_2_SHDW_ADR     0x10011b
#define CHAN_A_TRIM3_SHDW_ADR       0x100143
#define CHAN_A_TRIM4_SHDW_ADR       0x10016b
#define CHAN_B_TGA_SHDW_ADR         0x100193
#define CHAN_B_TGB_SHDW_ADR         0x1001aa
#define CHAN_B_TGC_SHDW_ADR         0x1001c1
#define CHAN_B_TGD_SHDW_ADR         0x1001d8
#define CHAN_B_VERN1_SHDW_ADR       0x1001ef
#define CHAN_B_VERN2_SHDW_ADR       0x1001ff
#define CHAN_B_VERN3_SHDW_ADR       0x10020f
#define CHAN_B_VERN4_SHDW_ADR       0x10021f
#define CHAN_B_PPFCMD_SHDW_ADR      0x10022f
#define CHAN_B_GATE21_SHDW_ADR      0x100239
#define CHAN_B_GATE22_SHDW_ADR      0x100255
#define CHAN_B_GATE23_SHDW_ADR      0x100271
#define CHAN_B_SERVO_SHDW_ADR       0x10028d
#define CHAN_B_TRIM1_2_SHDW_ADR     0x10029b
#define CHAN_B_TRIM3_SHDW_ADR       0x1002c3
#define CHAN_B_TRIM4_SHDW_ADR       0x1002eb
#define CHAN_DRV_RANGE_SHDW_ADR     0x100313
#define CHAN_CMP_RANGE_SHDW_ADR     0x100314
#define CHAN_ISRC_RANGE_SHDW_ADR    0x100315
#define CHAN_ISNK_RANGE_SHDW_ADR    0x100316
#define CHAN_DVH_DATA_SHDW_ADR      0x100317
#define CHAN_DVL_DATA_SHDW_ADR      0x100323
#define CHAN_CVH_DATA_SHDW_ADR      0x10032f
#define CHAN_CVL_DATA_SHDW_ADR      0x10033b
#define CHAN_VREF_DATA_SHDW_ADR     0x100347
#define CHAN_ISRC_DATA_SHDW_ADR     0x100353
#define CHAN_ISNK_DATA_SHDW_ADR     0x10035f
#define CHAN_DC_GATE_SHDW_ADR       0x10036b
#define CHAN_AGND_DZ_THGND_SHDW_ADR 0x10036c
#define CHAN_THB_MUX_SHDW_ADR       0x10036d
#define CHAN_THA_MUX_SHDW_ADR       0x10036e
#define CHAN_PINMODE_SEL_SHDW_ADR   0x10036f
#define CHAN_THB_THA_SHDW_ADR       0x100373
#define CHAN_PG2_PG1_SHDW_ADR       0x100374
#define CHAN_DSM_SEND_SHDW_ADR      0x100375
#define CHAN_CRF_WRF_SHDW_ADR       0x100376
#define CHAN_A_SEND_MUX_SHDW_ADR    0x100377
#define CHAN_B_SEND_MUX_SHDW_ADR    0x100379
#define CHAN_TIME1_SHDW_ADR         0x10037b
#define CHAN_TIME2_SHDW_ADR         0x10037f
#define CHAN_TIME3_SHDW_ADR         0x100383
#define CHAN_TRACK1_SHDW_ADR        0x100387
#define CHAN_TRACK2_SHDW_ADR        0x10038b
#define CHAN_RECVHI1_SHDW_ADR       0x10038f
#define CHAN_RECVHI2_SHDW_ADR       0x100393
#define CHAN_RECVHI3_SHDW_ADR       0x100397
#define CHAN_RECVHI4_SHDW_ADR       0x10039b
#define CHAN_RECVLO1_SHDW_ADR       0x10039f
#define CHAN_RECVLO2_SHDW_ADR       0x1003a3
#define CHAN_RECVLO3_SHDW_ADR       0x1003a7
#define CHAN_RECVLO4_SHDW_ADR       0x1003ab
#define CHAN_ID_CLASS_SHDW_ADR      0x1003af
#define CHAN_ID_CARD_SHDW_ADR       0x1003bf
#define CHAN_ID_CODE_SHDW_ADR       0x1003cf
#define CHAN_EVENT_SHDW_ADR         0x1003df
#define CHAN_CLR_SYS_SHDW_ADR       0x1003df

*/

/******* FORMATTER REGISTER SHADOWS ******/ 

#define CHAN_TH_DATA_RLY_SHDW_ADR   CHAN_SHDW_REG_START_ADR
#define CHAN_TH_DATA_PIN_SHDW_ADR   CHAN_TH_DATA_RLY_SHDW_ADR   + CHAN_TH_DATA_LEN         
#define CHAN_TH_INTF_SHDW_ADR       CHAN_TH_DATA_PIN_SHDW_ADR   + CHAN_TH_DATA_LEN         
                                                              
#define CHAN_A_TGA_SHDW_ADR         CHAN_TH_INTF_SHDW_ADR       + CHAN_TH_INTF_LEN
#define CHAN_A_TGB_SHDW_ADR         CHAN_A_TGA_SHDW_ADR         + CHAN_TGA_LEN             
#define CHAN_A_TGC_SHDW_ADR         CHAN_A_TGB_SHDW_ADR         + CHAN_TGB_LEN             
#define CHAN_A_TGD_SHDW_ADR         CHAN_A_TGC_SHDW_ADR         + CHAN_TGC_LEN             
#define CHAN_A_VERN1_SHDW_ADR       CHAN_A_TGD_SHDW_ADR         + CHAN_TGD_LEN             
#define CHAN_A_VERN2_SHDW_ADR       CHAN_A_VERN1_SHDW_ADR       + CHAN_VERN1_LEN           
#define CHAN_A_VERN3_SHDW_ADR       CHAN_A_VERN2_SHDW_ADR       + CHAN_VERN2_LEN           
#define CHAN_A_VERN4_SHDW_ADR       CHAN_A_VERN3_SHDW_ADR       + CHAN_VERN3_LEN           
#define CHAN_A_PPFCMD_SHDW_ADR      CHAN_A_VERN4_SHDW_ADR       + CHAN_VERN4_LEN           
#define CHAN_A_GATE21_SHDW_ADR      CHAN_A_PPFCMD_SHDW_ADR      + CHAN_PPFCMD_LEN          
#define CHAN_A_GATE22_SHDW_ADR      CHAN_A_GATE21_SHDW_ADR      + CHAN_GATE21_LEN          
#define CHAN_A_GATE23_SHDW_ADR      CHAN_A_GATE22_SHDW_ADR      + CHAN_GATE22_LEN          
#define CHAN_A_SERVO_SHDW_ADR       CHAN_A_GATE23_SHDW_ADR      + CHAN_GATE23_LEN          
#define CHAN_A_TRIM1_2_SHDW_ADR     CHAN_A_SERVO_SHDW_ADR       + CHAN_SERVO_LEN           
#define CHAN_A_TRIM3_SHDW_ADR       CHAN_A_TRIM1_2_SHDW_ADR     + CHAN_TRIM1_2_LEN         
#define CHAN_A_TRIM4_SHDW_ADR       CHAN_A_TRIM3_SHDW_ADR       + CHAN_TRIM3_LEN           

#define CHAN_B_TGA_SHDW_ADR         CHAN_A_TRIM4_SHDW_ADR       + CHAN_TRIM4_LEN
#define CHAN_B_TGB_SHDW_ADR         CHAN_B_TGA_SHDW_ADR         + CHAN_TGA_LEN             
#define CHAN_B_TGC_SHDW_ADR         CHAN_B_TGB_SHDW_ADR         + CHAN_TGB_LEN             
#define CHAN_B_TGD_SHDW_ADR         CHAN_B_TGC_SHDW_ADR         + CHAN_TGC_LEN             
#define CHAN_B_VERN1_SHDW_ADR       CHAN_B_TGD_SHDW_ADR         + CHAN_TGD_LEN             
#define CHAN_B_VERN2_SHDW_ADR       CHAN_B_VERN1_SHDW_ADR       + CHAN_VERN1_LEN           
#define CHAN_B_VERN3_SHDW_ADR       CHAN_B_VERN2_SHDW_ADR       + CHAN_VERN2_LEN           
#define CHAN_B_VERN4_SHDW_ADR       CHAN_B_VERN3_SHDW_ADR       + CHAN_VERN3_LEN           
#define CHAN_B_PPFCMD_SHDW_ADR      CHAN_B_VERN4_SHDW_ADR       + CHAN_VERN4_LEN           
#define CHAN_B_GATE21_SHDW_ADR      CHAN_B_PPFCMD_SHDW_ADR      + CHAN_PPFCMD_LEN          
#define CHAN_B_GATE22_SHDW_ADR      CHAN_B_GATE21_SHDW_ADR      + CHAN_GATE21_LEN          
#define CHAN_B_GATE23_SHDW_ADR      CHAN_B_GATE22_SHDW_ADR      + CHAN_GATE22_LEN          
#define CHAN_B_SERVO_SHDW_ADR       CHAN_B_GATE23_SHDW_ADR      + CHAN_GATE23_LEN          
#define CHAN_B_TRIM1_2_SHDW_ADR     CHAN_B_SERVO_SHDW_ADR       + CHAN_SERVO_LEN           
#define CHAN_B_TRIM3_SHDW_ADR       CHAN_B_TRIM1_2_SHDW_ADR     + CHAN_TRIM1_2_LEN         
#define CHAN_B_TRIM4_SHDW_ADR       CHAN_B_TRIM3_SHDW_ADR       + CHAN_TRIM3_LEN           
                                                              
#define CHAN_DRV_RANGE_SHDW_ADR     CHAN_B_TRIM4_SHDW_ADR       + CHAN_TRIM4_LEN
#define CHAN_CMP_RANGE_SHDW_ADR     CHAN_DRV_RANGE_SHDW_ADR     + CHAN_DRV_RANGE_LEN       
#define CHAN_ISRC_RANGE_SHDW_ADR    CHAN_CMP_RANGE_SHDW_ADR     + CHAN_CMP_RANGE_LEN       
#define CHAN_ISNK_RANGE_SHDW_ADR    CHAN_ISRC_RANGE_SHDW_ADR    + CHAN_ISRC_RANGE_LEN      
#define CHAN_DVH_DATA_SHDW_ADR      CHAN_ISNK_RANGE_SHDW_ADR    + CHAN_ISNK_RANGE_LEN      
#define CHAN_DVL_DATA_SHDW_ADR      CHAN_DVH_DATA_SHDW_ADR      + CHAN_DVH_DATA_LEN        
#define CHAN_CVH_DATA_SHDW_ADR      CHAN_DVL_DATA_SHDW_ADR      + CHAN_DVL_DATA_LEN        
#define CHAN_CVL_DATA_SHDW_ADR      CHAN_CVH_DATA_SHDW_ADR      + CHAN_CVH_DATA_LEN        
#define CHAN_VREF_DATA_SHDW_ADR     CHAN_CVL_DATA_SHDW_ADR      + CHAN_CVL_DATA_LEN        
#define CHAN_ISRC_DATA_SHDW_ADR     CHAN_VREF_DATA_SHDW_ADR     + CHAN_VREF_DATA_LEN       
#define CHAN_ISNK_DATA_SHDW_ADR     CHAN_ISRC_DATA_SHDW_ADR     + CHAN_ISRC_DATA_LEN       
                                                              
#define CHAN_DC_GATE_SHDW_ADR       CHAN_ISNK_DATA_SHDW_ADR     + CHAN_ISNK_DATA_LEN                                 
#define CHAN_AGND_DZ_THGND_SHDW_ADR CHAN_DC_GATE_SHDW_ADR       + CHAN_DC_GATE_LEN         
#define CHAN_THB_MUX_SHDW_ADR       CHAN_AGND_DZ_THGND_SHDW_ADR + CHAN_AGND_DZ_THGND_LEN   
#define CHAN_THA_MUX_SHDW_ADR       CHAN_THB_MUX_SHDW_ADR       + CHAN_THB_MUX_LEN         
#define CHAN_PINMODE_SEL_SHDW_ADR   CHAN_THA_MUX_SHDW_ADR       + CHAN_THA_MUX_LEN
                                                                
#define CHAN_THB_THA_SHDW_ADR       CHAN_PINMODE_SEL_SHDW_ADR   + CHAN_PINMODE_SEL_LEN                               
#define CHAN_PG2_PG1_SHDW_ADR       CHAN_THB_THA_SHDW_ADR       + CHAN_THB_THA_LEN         
#define CHAN_DSM_SEND_SHDW_ADR      CHAN_PG2_PG1_SHDW_ADR       + CHAN_PG2_PG1_LEN         
#define CHAN_CRF_WRF_SHDW_ADR       CHAN_DSM_SEND_SHDW_ADR      + CHAN_DSM_SEND_LEN        
#define CHAN_A_SEND_MUX_SHDW_ADR    CHAN_CRF_WRF_SHDW_ADR       + CHAN_CRF_WRF_LEN
#define CHAN_B_SEND_MUX_SHDW_ADR    CHAN_A_SEND_MUX_SHDW_ADR    + CHAN_SEND_MUX_LEN
                                                                
#define CHAN_TIME1_SHDW_ADR         CHAN_B_SEND_MUX_SHDW_ADR    + CHAN_SEND_MUX_LEN     
#define CHAN_TIME2_SHDW_ADR         CHAN_TIME1_SHDW_ADR         + CHAN_TIME1_LEN           
#define CHAN_TIME3_SHDW_ADR         CHAN_TIME2_SHDW_ADR         + CHAN_TIME2_LEN           
                                                                  
#define CHAN_TRACK1_SHDW_ADR        CHAN_TIME3_SHDW_ADR         + CHAN_TIME3_LEN                                     
#define CHAN_TRACK2_SHDW_ADR        CHAN_TRACK1_SHDW_ADR        + CHAN_TRACK1_LEN          
                                                                  
#define CHAN_RECVHI1_SHDW_ADR       CHAN_TRACK2_SHDW_ADR        + CHAN_TRACK2_LEN                                    
#define CHAN_RECVHI2_SHDW_ADR       CHAN_RECVHI1_SHDW_ADR       + CHAN_RECVHI1_LEN         
#define CHAN_RECVHI3_SHDW_ADR       CHAN_RECVHI2_SHDW_ADR       + CHAN_RECVHI2_LEN         
#define CHAN_RECVHI4_SHDW_ADR       CHAN_RECVHI3_SHDW_ADR       + CHAN_RECVHI3_LEN         
#define CHAN_RECVLO1_SHDW_ADR       CHAN_RECVHI4_SHDW_ADR       + CHAN_RECVHI4_LEN         
#define CHAN_RECVLO2_SHDW_ADR       CHAN_RECVLO1_SHDW_ADR       + CHAN_RECVLO1_LEN         
#define CHAN_RECVLO3_SHDW_ADR       CHAN_RECVLO2_SHDW_ADR       + CHAN_RECVLO2_LEN         
#define CHAN_RECVLO4_SHDW_ADR       CHAN_RECVLO3_SHDW_ADR       + CHAN_RECVLO3_LEN         
                                                                
#define CHAN_ID_CLASS_SHDW_ADR      CHAN_RECVLO4_SHDW_ADR       + CHAN_RECVLO4_LEN                                   
#define CHAN_ID_CARD_SHDW_ADR       CHAN_ID_CLASS_SHDW_ADR      + CHAN_ID_CLASS_LEN        
#define CHAN_ID_CODE_SHDW_ADR       CHAN_ID_CARD_SHDW_ADR       + CHAN_ID_CARD_LEN         
#define CHAN_EVENT_SHDW_ADR         CHAN_ID_CODE_SHDW_ADR       + CHAN_ID_CODE_LEN         
#define CHAN_CLR_SYS_SHDW_ADR       CHAN_EVENT_SHDW_ADR         + CHAN_EVENT_LEN 

/*-------------------------------------------------------*/
/*-------------- PPFCMD bit field defines ---------------*/
/*-------------------------------------------------------*/

#define PPFCMD_CLEAR            BIT9
#define PPFCMD_CLEAR_FAIL       BIT8
#define PPFCMD_CLEAR_DATA_SCP   BIT7
#define PPFCMD_START_CAL        BIT6
#define PPFCMD_START_T0         BIT5
#define PPFCMD_FTICK_PULSE      BIT4
#define PPFCMD_DHI_PULSE        BIT3
#define PPFCMD_DLO_PULSE        BIT2
#define PPFCMD_DAH_PULSE        BIT1
#define PPFCMD_DAL_PULSE        BIT0

#define PPFCMD_DRV_INIT         (PPFCMD_CLEAR | PPFCMD_DAH_PULSE)
#define PPFCMD_CMP_INIT         (PPFCMD_CLEAR)

#define PPFCMD_NO_PULSE         0
#define PPFCMD_PULSES           ( PPFCMD_DHI_PULSE | PPFCMD_DLO_PULSE \
                                | PPFCMD_DAH_PULSE | PPFCMD_DAL_PULSE )

/*-------------------------------------------------------*/
/*------------- GATE 21 bit field defines ---------------*/
/*-------------------------------------------------------*/

#define GATE21                      1
#define GATE21_PER_GEN              (BIT27)
#define GATE21_ENB_CAL              (BIT26)
#define GATE21_PIN                  (BIT25 | BIT 24 | BIT23)
#define GATE21_HALF_TICK            (BIT22)
#define GATE21_FT_SEL               (BIT21 | BIT20)
#define GATE21_TZERO_SEL            (BIT19 | BIT18 | BIT17)
#define GATE21_TZERO_PIPE           (BIT16 | BIT15 | BIT14)
#define GATE21_ENB_FL1              (BIT13)
#define GATE21_ENB_FL2              (BIT12)
#define GATE21_ENB_FL3              (BIT11)
#define GATE21_ENB_FL4              (BIT10)
#define GATE21_ENB_CFL              (BIT9)
#define GATE21_EXT_PH_DET           (BIT8)
#define GATE21_SERVO_ON             (BIT7)
#define GATE21_STATIC_DATA_SEL      (BIT6 | BIT5 | BIT4)
#define GATE21_S3                   (BIT3)
#define GATE21_S2                   (BIT2)
#define GATE21_S1                   (BIT1)
#define GATE21_S0                   (BIT0)
#define GATE21_S3_S2_S1_S0          (GATE21_S3 | GATE21_S2 | GATE21_S1 | GATE21_S0)

#define GATE21_DRV_INIT             0x2000080
#define GATE21_CMP_INIT             0x2160080
                        
#define GATE21_WCM_READ_11          (GATE21_ENB_CAL | GATE21_SERVO_ON | GATE21_S2 | GATE21_S0)
#define GATE21_WCM_READ_MASK        (GATE21_WCM_READ_11 | GATE21_S3)

#define GATE21_STATIC_DATA_SEL_SHIFT 4

#define GATE21_TZERO_PIPE_SHIFT     14
#define GATE21_TZERO_PIPE_DRVT01    0
#define GATE21_TZERO_CAL            100E-9

#define GATE21_FT_SEL_DRVFTI        (0 << 20)
#define GATE21_FT_SEL_CMPFTI        (1 << 20)
#define GATE21_FT_SEL_XTLFTI        (2 << 20)

#define GATE21_TZERO_SEL_DRVT01         (0 << 17)
#define GATE21_TZERO_SEL_CMPT01         (2 << 17)
#define GATE21_TZERO_SEL_XTAL           (4 << 17)
#define GATE21_TZERO_SEL_DRVT01_DELAY   (1 << 17)
#define GATE21_TZERO_SEL_CMPT01_DELAY   (3 << 17)
#define GATE21_TZERO_SEL_XTAL_DELAY     (5 << 17)

#define GATE21_S3_S2_S1_S0_PAT_CTRL     (0 << 0)
#define GATE21_S3_S2_S1_S0_ST_FMT       ((GATE21_S1 | GATE21_S0) << 0)

#define GATE21_STATIC_MODE_MASK         (0xFFFFF80)
#define GATE21_SET_MODE_MASK            (0xFCFFFF0)

/*-------------------------------------------------------*/
/*------------- GATE 22 bit field defines ---------------*/
/*-------------------------------------------------------*/

#define GATE22  2
#define GATE22_DRIVER_CHIP      (BIT27)
#define GATE22_STU              (BIT26 | BIT25 | BIT24)
#define GATE22_LMN              (BIT23 | BIT22 | BIT21)
#define GATE22_VWXY             (BIT20 | BIT19 | BIT18 | BIT17)
#define GATE22_HIJK             (BIT16 | BIT15 | BIT14 | BIT13)
#define GATE22_G                (BIT12)
#define GATE22_Z                (BIT11)
#define GATE22_ZDA              (BIT10)
#define GATE22_INV_D            (BIT9)
#define GATE22_INV_DA           (BIT8)
#define GATE22_2BS              (BIT7)
#define GATE22_IBM              (BIT6)
#define GATE22_DATA_SCP_ENABLE  (BIT5)
#define GATE22_DATA_SCP_SEL     (BIT4 | BIT3 | BIT2 | BIT 1 | BIT 0)

#define GATE22_DRV_INIT                     0x8C00000
#define GATE22_CMP_INIT                     0x0000000
#define GATE22_XTAL_MODE                    0xD000000
                                                     
#define GATE22_STU_SHIFT            24
#define GATE22_LMN_SHIFT            21
#define GATE22_VWXY_SHIFT           17
#define GATE22_HIJK_SHIFT           14

#define GATE22_WCM_READ                     GATE22_DRIVER_CHIP

#define GATE22_DRIVER_CHIP_DRV              (1 << 27)
#define GATE22_DRIVER_CHIP_CMP              (0 << 27)
#define CONFIG_DRIVER_CHIP                  (BIT3)
#define CONFIG_DRIVER_CHIP_DRV              0x0008

#define GATE22_STU_EDGE                     0 
#define GATE22_STU_WINDOW                   1 
#define GATE22_STU_DOUBLET                  2 
#define GATE22_STU_IO_PIN                   0 
#define GATE22_STU_INPUT_PIN                2 
#define GATE22_STU_ST_FMT                   4 

#define GATE22_STU_EDGE_CMP                 (GATE22_STU_EDGE          << GATE22_STU_SHIFT)                   
#define GATE22_STU_WINDOW_CMP               (GATE22_STU_WINDOW        << GATE22_STU_SHIFT)                   
#define GATE22_STU_DOUBLET_CMP              (GATE22_STU_DOUBLET       << GATE22_STU_SHIFT)                   
#define GATE22_STU_IO_PIN_DRV               (GATE22_STU_IO_PIN        << GATE22_STU_SHIFT)                   
#define GATE22_STU_INPUT_PIN_DRV            (GATE22_STU_INPUT_PIN     << GATE22_STU_SHIFT)                   
#define GATE22_STU_ST_FMT_DRV               (GATE22_STU_ST_FMT        << GATE22_STU_SHIFT)     
                                                                      
#define GATE22_LMN_DRVNRZ4                  0
#define GATE22_LMN_DRVNRZ34                 1
#define GATE22_LMN_ARZ34                    2
#define GATE22_LMN_FRZ34                    3
#define GATE22_LMN_ACTIVE_ZERO34            4
#define GATE22_LMN_ACTIVE_ONE34             5
#define GATE22_LMN_ON                       6
#define GATE22_LMN_OFF                      7
#define GATE22_LMN_ON_OPT_MRK               8

#define GATE22_LMN_DONT_CARE                (GATE22_LMN_DRVNRZ4       << GATE22_LMN_SHIFT)                       
#define GATE22_LMN_TRI_DRVNRZ4              (GATE22_LMN_DRVNRZ4       << GATE22_LMN_SHIFT)
#define GATE22_LMN_TRI_DRVNRZ34             (GATE22_LMN_DRVNRZ34      << GATE22_LMN_SHIFT)
#define GATE22_LMN_TRI_ARZ34                (GATE22_LMN_ARZ34         << GATE22_LMN_SHIFT)
#define GATE22_LMN_TRI_FRZ34                (GATE22_LMN_FRZ34         << GATE22_LMN_SHIFT)
#define GATE22_LMN_TRI_ACTIVE_ZERO34        (GATE22_LMN_ACTIVE_ZERO34 << GATE22_LMN_SHIFT)
#define GATE22_LMN_TRI_ACTIVE_ONE34         (GATE22_LMN_ACTIVE_ONE34  << GATE22_LMN_SHIFT)
#define GATE22_LMN_DRV_ON                   (GATE22_LMN_ON            << GATE22_LMN_SHIFT)
#define GATE22_LMN_DRV_OFF                  (GATE22_LMN_OFF           << GATE22_LMN_SHIFT)

#define GATE22_VWXY_DONT_CARE               0
#define GATE22_VWXY_HIGH                    0
#define GATE22_VWXY_LOW                     1
#define GATE22_VWXY_CLKHI12                 2
#define GATE22_VWXY_CLKLO12                 3
#define GATE22_VWXY_CLKHI34                 4
#define GATE22_VWXY_CLKLO34                 5
#define GATE22_VWXY_CLKHI1234               6
#define GATE22_VWXY_CLKLO1234               7
  
#define GATE22_VWXY_STATIC_FMT_HIGH         ( GATE22_VWXY_HIGH        << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_LOW          ( GATE22_VWXY_LOW         << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKHI12      ( GATE22_VWXY_CLKHI12     << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKLO12      ( GATE22_VWXY_CLKLO12     << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKHI34      ( GATE22_VWXY_CLKHI34     << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKLO34      ( GATE22_VWXY_CLKLO34     << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKHI1234    ( GATE22_VWXY_CLKHI1234   << GATE22_VWXY_SHIFT)
#define GATE22_VWXY_STATIC_FMT_CLKLO1234    ( GATE22_VWXY_CLKLO1234   << GATE22_VWXY_SHIFT)

#define GATE22_STATIC_MODE_MASK             (0xFE013FF)
#define GATE22_SET_MODE_MASK                (0x01FFFFF)
#define GATE22_SET_MODE_ST_FMT_MASK         (0x001FFFF)

#define PPF_DRIVER                  0
#define PPF_COMPARITOR              1

/*-------------------------------------------------------*/
/*------------- GATE 23 bit field defines ---------------*/
/*-------------------------------------------------------*/

#define GATE23  3

#define GATE23_COUNTSIG_ENABLE              BIT27
#define GATE23_COUNTSIG_SEL                 ((BIT26) | (BIT25) | (BIT24))
#define GATE23_TEST_TMIN                    BIT23
#define GATE23_DIS_FAIL                     BIT22
#define GATE23_TEST_TRIM_VERN               ((BIT21) | (BIT20) | (BIT19) | (BIT18))
#define GATE23_TEST_PRIM_VERN               ((BIT17) | (BIT16) | (BIT15) | (BIT14))
#define GATE23_TEST_DRV                     (BIT13)
#define GATE23_FAIL_PIPE_SEL                ((BIT12) | (BIT11) | (BIT10))
#define GATE23_RUN_PIPE_SEL                 ((BIT9)  | (BIT8)  | (BIT7))
#define GATE23_EXP_DATA_PIPE                ((BIT6)  | (BIT5)  | (BIT4))
#define GATE23_FAST_CHIP                    BIT3
#define GATE23_FAIL_BUS_CONFIG              ((BIT2)  | (BIT1))
#define GATE23_TEST_CNTR                    BIT0
                                                     
#define GATE23_FAIL_PIPE_SEL_6              (0x0 << 10)
#define GATE23_FAIL_PIPE_SEL_7              (0x1 << 10)
#define GATE23_FAIL_PIPE_SEL_8              (0x2 << 10)
#define GATE23_FAIL_PIPE_SEL_9              (0x3 << 10)
#define GATE23_FAIL_PIPE_SEL_10             (0x4 << 10)
#define GATE23_FAIL_PIPE_SEL_11             (0x5 << 10)
#define GATE23_FAIL_PIPE_SEL_12             (0x6 << 10)
#define GATE23_FAIL_PIPE_SEL_13             (0x7 << 10)

#define GATE23_RUN_PIPE_SEL_6               (0x0 << 7)
#define GATE23_RUN_PIPE_SEL_7               (0x1 << 7)
#define GATE23_RUN_PIPE_SEL_8               (0x2 << 7)
#define GATE23_RUN_PIPE_SEL_9               (0x3 << 7)
#define GATE23_RUN_PIPE_SEL_10              (0x4 << 7)
#define GATE23_RUN_PIPE_SEL_11              (0x5 << 7)
#define GATE23_RUN_PIPE_SEL_12              (0x6 << 7)
#define GATE23_RUN_PIPE_SEL_13              (0x7 << 7)

#define GATE23_EXP_DATA_PIPE_7              (0x0 << 4)
#define GATE23_EXP_DATA_PIPE_8              (0x1 << 4)
#define GATE23_EXP_DATA_PIPE_9              (0x2 << 4)
#define GATE23_EXP_DATA_PIPE_10             (0x3 << 4)
#define GATE23_EXP_DATA_PIPE_11             (0x4 << 4)
#define GATE23_EXP_DATA_PIPE_12             (0x5 << 4)
#define GATE23_EXP_DATA_PIPE_13             (0x6 << 4)
#define GATE23_EXP_DATA_PIPE_14             (0x7 << 4)

#define GATE23_FAIL_BUS_CONFIG_ORG_CMP      0
#define GATE23_FAIL_BUS_CONFIG_DRV_HMS      1
#define GATE23_FAIL_BUS_CONFIG_EDGE_WDW     2
#define GATE23_FAIL_BUS_CONFIG_DOUBLET      3

#define GATE23_INIT                         ((GATE23_FAIL_PIPE_SEL_8) | (GATE23_RUN_PIPE_SEL_7) | \
                                             (GATE23_EXP_DATA_PIPE_8) | (GATE23_FAST_CHIP))

#define GATE23_WCM_WRITE                    GATE22_FAST_CHIP
#define GATE23_CPM_WRITE                    GATE22_FAST_CHIP

/*-------------------------------------------------------*/
/*------------- TEST_HEAD Related defines ---------------*/
/*-------------------------------------------------------*/

#define THA                     1
#define THB                     0
                         
#define TH_DISCONNECT           0
#define TH_CONNECT              1
                      
#define TH_DATA_SEL             BIT0
#define TH_RELAY_DP             BIT1
#define TH_RELAY_AP             BIT2
#define TH_RELAY_CAL            BIT3
#define TH_RELAY_AC_DC_CAL      BIT4

#define TH_CHAN_DP_RLY         BIT0
#define TH_CHAN_AP_RLY         BIT1
#define TH_CHAN_CAL_RLY        BIT2
#define TH_CHAN_DC_CAL         BIT3

#define TH_RELAY_SELECT         TH_DATA_SEL
#define TH_RELAY_INIT           TH_RELAY_SELECT

#define TH_REG_CLSEL            0x10              /* bit 4 */
#define TH_REG_OFF              0x4
#define TH_REG_NORM             0x2
#define TH_REG_ON               0x6
#define TH_REG_TERM_LO          0xA
#define TH_REG_TERM_HI          0xE

#define TH_REG_INIT             TH_REG_OFF

#define DC_GATE_ON              0
#define DC_GATE_OFF             1

#define RECORD_ALWAYS           0
#define RECORD_CRATE_FAILS      1 

/*-------------------------------------------------------*/
/*-------- EXTENDED_TEST_HEAD Related defines -----------*/
/*----------- (also called hiper pin card ---------------*/
/*-------------------------------------------------------*/

#define HIPER_SGL_ADDR              0x0000
#define HIPER_SGH_ADDR              0x0001
#define HIPER_ENB_HIGH_SLEW         0x0102
#define HIPER_DISAB_HIGH_SLEW       0x0002
#define HIPER_CMP_LO_STATUS_EXT     0x0004
#define HIPER_CMP_HI_STATUS_EXT     0x0005
#define HIPER_CMP_LO_REF_EXT        0x0106
#define HIPER_CMP_LO_REF_INT        0x0006
#define HIPER_CMP_HI_REF_EXT        0x0107
#define HIPER_CMP_HI_REF_INT        0x0007

/* These 2 only needed until sig guard driver statements complete */
#define HIPER_SGL_INIT              0xff00
#define HIPER_SGH_INIT              0x0001

/* These are used in hiper card simulation */
#define SGH_MAX  7.0001
#define SGH_MIN  2.3999
#define SGL_MAX  1.6001
#define SGL_MIN  -3.0001
#define SLEW_RATE_LOW  0x0000


/*-------------------------------------------------------*/
/*---------- PIN MODE (ECL GATE ARRAY defines -----------*/
/*-------------------------------------------------------*/

#define PINMODE_SEL_CMPA        BIT5
#define PINMODE_SEL_CMPB        BIT4
#define PINMODE_SEL_DRIVERA     BIT3
#define PINMODE_SEL_DRIVERB     BIT2
#define PINMODE_SEL_LTFRTN      BIT1
#define PINMODE_SEL_SLIVERN     BIT0

#define PINMODE_SEL_NORMAL      ( PINMODE_SEL_DRIVERB |  PINMODE_SEL_CMPB)

/*-------------------------------------------------------*/
/*---------------- RAIL (DAC)  defines ------------------*/
/*-------------------------------------------------------*/
                                           
#define DRV_RANGE                0
#define CMP_RANGE                1
#define ISRC_RANGE               2
#define ISNK_RANGE               3

#define DVH_DATA                 0
#define DVL_DATA                 1
#define CVH_DATA                 2
#define CVL_DATA                 3
#define VREF_DATA                4
#define ISRC_DATA                5
#define ISNK_DATA                6

#define MAX_DAC                  (ISNK_DATA + 1)  
#define DAC_RNG                  2  

#define CHAN_RAIL_LOW_RNG        0
#define CHAN_RAIL_HIGH_RNG       1

#define MAX_VRAIL_PROG          6.5
#define MIN_VRAIL_PROG         -2.0
#define MIN_VRAIL_HW           -2.5
#define MAX_VRAIL_LO_RNG_LMT    2.0
#define VDAC_LOW_RNG            1.25e-3 
#define VDAC_HIGH_RNG           2.50e-3

#define MAX_IRAIL               0.030
#define MIN_IRAIL               0.000
#define MAX_IRAIL_LO_RNG_LMT    0.003
#define MIN_IRAIL_LO_RNG_LMT    0.000
#define IDAC_LOW_RNG            8.0E-7 
#define IDAC_HIGH_RNG           8.0E-6

/* NEW CONSTANTS ADDED WITH HVPC */

#define CLAMP_BND               6.5

#define DVH_LMIN               -2.0      
#define DVH_LMAX                6.5
#define DVL_LMIN               -2.0
#define DVL_LMAX                6.5      

#define DVH_HMIN               -2.0     
#define DVH_HMAX               21.0
#define DVL_HMIN               -2.0
#define DVL_HMAX               14.0    

#define VRNG_LBND               2.0
#define VRNG_HBND              10.0

#define CMP_LMIN               -2.0
#define CMP_LMAX                6.5

#define CMP_HMIN               -2.0
#define CMP_HMAX               21.0

#define I_MIN                   0.000
#define I_MAX                   0.030
#define IRNG_BND                0.003

#define MAX_HIPER_DELTA_V       6.9999 /* should be 7.0, sloppy to eliminate precision errors.*/
#define MIN_DELTA_V             0.3




/*-------------------------------------------------------*/
/*------------- TIMING EDGE GENERATOR -------------------*/
/*-------------------------------------------------------*/
#define FMT_A_TG            BIT0
#define FMT_B_TG            BIT1
#define IPG_TG              BIT2
#define DP_MAX_EDGE         8
#define EDGES_PER_PPF       4
#define EDGES_PER_SSD       2
#define FIRST_FMT_A_EDGE    0
#define FIRST_FMT_B_EDGE    (FIRST_FMT_A_EDGE + EDGES_PER_PPF)
#define END_BIT             BIT6
#define LOW_ONE_COUNT       2
#define LOW_TWO_COUNT       1
#define LOW_THREE_COUNT     0
#define LOW_TGCOUNT_PLUS_4  3
#define CHAN_32_1           0
#define CHAN_64_33          1
#define CHAN_96_65          2
#define CHAN_128_97         3
#define CHAN_160_129        4

/*---------------------------------------------------------*/
/*------------- HSC/SSD FAULT DEFINITIONS -----------------*/
/*---------------------------------------------------------*/
#define HSC_MARKER_ERR      BIT0      /* Both marker err's NEED to */
#define SSD_MARKER_ERR      BIT1      /* be contiguous             */
#define HSX_ENABLED_ERR     BIT2
#define HSX_PRESENT_ERR     BIT3
#define HSX_SCALER_ERR      BIT4
#define HSX_2_ENABLED_ERR   BIT5
#define SSD_DATA_SCLR_ERR   BIT6
#define SSD_T0_MARKER_ERR   BIT7
#define HSX_VERN_OVER_ERR   BIT8
#define HSX_SEGMENT_ERR     BIT9
#define HSX_TRIGGER_ERR     BIT10
#define SSD_PERIOD_ERR      BIT11
#define HSD_PERIOD_ERR      BIT12

/* HSX_HARDARE_ERR now includes all 3 possibilities */
#define HSX_HARDWARE_ERR    (HSX_VERN_OVER_ERR | HSX_SEGMENT_ERR)

#define SSD_LD_DRV_PAT      1
#define SSD_LD_CMP_PAT      0

/*-------------------------------------------------------*/
/*---------- DP CIF AND PIN CONFIGURATION ---------------*/
/*-------------------------------------------------------*/

/** These are the different type digital pin cards available **/
#define DP_TYPE_LO_VOLT          BIT0 
#define DP_HI_TYPE_VOLT          BIT1 
#define DP_TYPE_HIPER            BIT2 

/** These are the different type digital cif cards available **/
#define DP_CIF_TYPE_STD          BIT0

/* pass these bits to the smart sequence to define the type of cif */
#define DP_CIF_TYPE_HSC                                                  BIT1
#define DP_CIF_TYPE_SSD                                             BIT2
#define DP_CIF_TYPE_HSD                                       BIT3
#define DP_CIF_TYPE_HSX_ALL                            (DP_CIF_TYPE_HSD|DP_CIF_TYPE_SSD|DP_CIF_TYPE_HSC)

/** These are the channel assignments for dig formatter crates type 1463 **/
#define CRATE_FMT_5_CHAN_OFFSET    0   /* crate  5, ch   1 through  48 */
#define CRATE_FMT_8_CHAN_OFFSET   48   /* crate  8, ch  49 through  96 */
#define CRATE_FMT_41_CHAN_OFFSET  96   /* crate 41, ch  97 through 144 */
#define CRATE_FMT_42_CHAN_OFFSET 144   /* crate 42, ch 145 through 192 */
#define CRATE_FMT_43_CHAN_OFFSET 192   /* crate 43, ch 193 through 240 */
#define CRATE_FMT_44_CHAN_OFFSET 240   /* crate 44, ch 241 through 288 */

/** These are the channel assignments for dig formatter crates with switches
    readable by the TC.  The switch settings specify the channel assignments
    to the config software. Backplane type 1935 workks this way, and it is
    assumed that future backplanes will use backward-compatable switch settings
**/
#define CRATE_FMT_W_CDM_SW0_OFFSET   0   /* sw reading 0, ch   1 through  48 */
#define CRATE_FMT_W_CDM_SW1_OFFSET  48   /* sw reading 1, ch  49 through  96 */
#define CRATE_FMT_W_CDM_SW2_OFFSET  96   /* sw reading 2, ch  97 through 144 */
#define CRATE_FMT_W_CDM_SW3_OFFSET 144   /* sw reading 3, ch 145 through 192 */
#define CRATE_FMT_W_CDM_SW4_OFFSET 192   /* sw reading 4, ch 193 through 240 */
#define CRATE_FMT_W_CDM_SW5_OFFSET 240   /* sw reading 5, ch 241 through 288 */

/** These are the crate switch settings defined so far **/
#define CRATE_FMT_W_CDM_SW0   0xAC90     /* sw reading 0, ch   1 through  48 */
#define CRATE_FMT_W_CDM_SW1   0xAC91     /* sw reading 1, ch  49 through  96 */
#define CRATE_FMT_W_CDM_SW2   0xAC92     /* sw reading 2, ch  97 through 144 */
#define CRATE_FMT_W_CDM_SW3   0xAC93     /* sw reading 3, ch 145 through 192 */
#define CRATE_FMT_W_CDM_SW4   0xAC94     /* sw reading 4, ch 193 through 240 */
#define CRATE_FMT_W_CDM_SW5   0xAC95     /* sw reading 5, ch 241 through 288 */


#ifdef _LTX_CXX
    }
#endif

#endif /* DP_CHAN_REGISTERS_H  */

