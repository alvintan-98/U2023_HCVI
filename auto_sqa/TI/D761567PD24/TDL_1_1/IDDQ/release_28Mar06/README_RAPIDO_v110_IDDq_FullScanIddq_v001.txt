=========================================================================
Readme File 
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : SCAN, ICCQ
TDL Name                : FullScanIddq
TDL version             : 0.01
TDL File Name           : RAPIDO_v110_IDDq_FullScanIddq_v001.tdl

Designer                : Alan Ryan (alan.ryan@nokia.com)
Netlist/Back-Annotation : 1.25 ECO6_fast

Version History
-------------------------------------------------------------------------
27 Mar 2006 0.01 re-issued for Rapido 1.1

Rapido 1.0 Version history
-------------------------------------------------------------------------
24 Jan 2006 1.10 changed JTDO Z's to M's at pm stops.

24 Jan 2006 New fastscan pattern set with iddq constraints on RNGV31GS50 to stop the ocs from running

10 Jan 2006 UMA slpz_pmt_control_ta set high such that the uma slpzvdd & slpzvss signals become enabled.
	    Also JTMS held low for the duration of the TDL after setup.

09 Jan 2006 1.06 was junk, 1.07 corrects this and is as 1.06 is described.

06 Jan 2006 Update USBDSyncClk to be L during scan load so sleep signals are enabled, change USBDSyncClk to H at ICCQ Points

05 Jan 2006 Update RFCODEC PURX to be L, change JTMS to L after Update occurs

14 Dec 2005 Same pattern set as 1.03 but with USBPUEn, USBOEX, USBSE0_FTX corrected as outputs during the pm stops.

13 Dec 2005 New patterns set with IO pulls off, previous patterns sets had them on.

02 Dec 2005 New patterns set & init to reset uma correctly & control EMU pins

21 Oct 2005 strobe time changed within cycle.

13 Oct 2005 Full Scan Iddq patterns, inc ARM & UMA + Rapido logic

patterns 0 - 9

QC Status
-------------------------------------------------------------------------
QC min      : 1.4V MIN. ongoing
QC max      : 1.3V MAX. ongoing
VBOX min    : Not Tested
VBOX max    : Not Tested
Burn-In min : N/A
Burn-In max : N/A
LV min      : Not Tested
LV max LT   : Not Tested

Clock information
-------------------------------------------------------------------------
- Scan clock at 80ns (GenIO0, GenIO1, GenIO2, GenIO3)
Top level scan clocks:
// Scan clock pins : scan clock domains:
// GenIO0 :  rfclk & sleep.
// GenIO1 :  sdram & acc & hsusb.
// GenIO2 :  mcu.
// GenIO3 :  dsp.

Pin Muxing
-------------------------------------------------------------------------

POWERON = GenIO53, USBRCV_FRX2, USBVO;
ISORET =  GenIO55, GenIO67, GenIO66;
RFCODEC_PURX = GenIO12;
PullPwrdnAct = RX2;
DFT_JTAG_EN = USBDSyncClk;
Scan_Clks = GenIO0, GenIO1, GenIO2, GenIO3;

Scan_Shift_En = USBVM_Clk;
POWERON = GenIO53, USBRCV_FRX2, USBVO;
ISORET =  GenIO55, GenIO67, GenIO66;
RFCODEC_PURX = GenIO12;
PullPwrdnAct = RX2;
EMU_pins = EMU0, SIMIODa1;
DFT_JTAG_EN = USBDSyncClk;
Scan_Clks = GenIO0, GenIO1, GenIO2, GenIO3;

IddqScanIn = GenIO4, GenIO5, GenIO6, GenIO7, GenIO8, GenIO9, GenIO10, GenIO11, GenIO13, GenIO14, GenIO15, GenIO16, GenIO17, GenIO18, GenIO19, GenIO20, MMCClk, MMCDa, MMCCmd, MMCDa1, MMCDa2, MMCDa3, MMCDaDir, MMCCmdDir;

IddqScanOut = I2SSCLK, I2SWS, ULPINxt, GenIO21, GenIO22, GenIO23, GenIO24, GenIO68, GenIO33, GenIO34, GenIO29, GenIO50, GenIO52, GenIO56, GenIO57, SleepX, TxCDa, RXDATACLK, DISPC_DATA_LCD16, DISPC_DATA_LCD17;

Stack scan no used in this TDL.
StackScanIn = ETMTraceData3, ETMTraceData4, ETMTraceData5, ETMTraceData6, ETMTraceData7, I2SSD2, VilmaInt, BettyInt;

Misc_Pins = APESleepX, AuxTxPDM, DISPC_ACBIAS, DISPC_DATA_LCD0, DISPC_DATA_LCD1, DISPC_DATA_LCD10, DISPC_DATA_LCD11, DISPC_DATA_LCD12, DISPC_DATA_LCD13, DISPC_DATA_LCD14, DISPC_DATA_LCD15, DISPC_DATA_LCD2, DISPC_DATA_LCD3, DISPC_DATA_LCD4, DISPC_DATA_LCD5, DISPC_DATA_LCD6, DISPC_DATA_LCD7, DISPC_DATA_LCD8, DISPC_DATA_LCD9, DISPC_HSYNC, DISPC_PCLK, DISPC_VSYNC, FlsClk, FlsWaitX, GenIO25, GenIO26, GenIO27, GenIO28, GenIO30, GenIO31, GenIO32, GenIO35, GenIO36, GenIO37, GenIO38, GenIO39, GenIO40, GenIO41, GenIO42, GenIO43, GenIO44, GenIO45, GenIO46, GenIO47, GenIO48, GenIO49, GenIO51, GenIO54, GenIO58, GenIO59, GenIO60, GenIO69, GenIO70, GenIO71, GenIO73, I2SSCLK_2, I2SSD1_2, I2SSD2_2, I2SWSa_2, MMCLSShutDn, MicData, RFBusDa, RX1,  RXDa0, SDRCLK, SDRDa0, SDRDa1, SDRDa10, SDRDa11, SDRDa12, SDRDa13, SDRDa14, SDRDa15, SDRDa16, SDRDa17, SDRDa18, SDRDa19, SDRDa2, SDRDa20, SDRDa21, SDRDa22, SDRDa23, SDRDa24, SDRDa25, SDRDa26, SDRDa27, SDRDa28, SDRDa29, SDRDa3, SDRDa30, SDRDa31, SDRDa4, SDRDa5, SDRDa6, SDRDa7, SDRDa8, SDRDa9, SDRLDQS, SDRLDQS2, SDRUDQS, SDRUDQS2, SpecialIO0, SpecialIO1, SpecialIO2, SpecialIO3, SpecialIO4, SpecialIO5, SpecialIO6, SpecialIO7, TXA, TxCClk, TxCDaCtrl, ULPIClock, ULPIDir, USBFSE0_FTX, USBOEX, USBPUEn, USBVP_FRX, YaweAddrData0, YaweAddrData1, YaweAddrData10, YaweAddrData11, YaweAddrData12, YaweAddrData13, YaweAddrData14, YaweAddrData15, YaweAddrData2, YaweAddrData3, YaweAddrData4, YaweAddrData5, YaweAddrData6, YaweAddrData7, YaweAddrData8, YaweAddrData9, YaweMCmd0, YaweMCmd1, YaweRxPads11, YaweRxPads15, YaweRxPads16, YaweRxPads17, YaweRxPads18, YaweRxPads19, YaweRxPads20, YaweRxPads21, YaweRxPads22, YaweRxPads23, YaweTxPads7, GenIO61, GenIO62, GenIO63, GenIO64, GenIO65;


Information
-------------------------------------------------------------------------

Most pins are driven as outputs and all IO pulls disabled (except for as stated below).

Known bugs:
-----------
Pulls: all pulls are disabled except for the following pins (due to design bugs)

YaweTDO : pull down active, GZ high -> is an input.  No drive as is a non octal site pin.
YaweRxTesterEn : pull down active GZ high -> is an input.  No drive as is a non octal site pin.

USBVP_FRX : pull down active, set as an output with output driven low.
USBFSE0_FTX : pull down active, is an octal-site output for UMA_POWERGOOD (usually high).
USBOEX : pull up active, is an octal-site output for ARM_POWERGOOD (usually high).
USBPUEn : pull down active, is an octal-site output for ARM_MEMPOWERGOOD (usually high).

Result is that both USBFSE0_FTX & USBPUEn are driven shch that the pull draws current.



SleepVDDZ, SleepVSSZ & adpll_tinitz control.
-------------------------------------------

These signals are set using a jtag sequence as specified in the pass-through comments in the TDL.
The start and end of this sequence is indicated and can be copied and pasted if these values need be changed
during the TDL run.

The TDL comments list each signal in turn at the correct cycle, the signal value being set to the JTDI input value
during the two cycles when JTClk transitions low to high.

The initial values set up by this TDL are:

DSP_MCSlpZPMTControl   L
STACKSLEEPVSSZ	       L
STACKSLEEPVDDZ	       L
DSP_MCSlpZVSSTestX     L
DSP_MCSlpZVDDTestX     L
DSPSLEEPVSSZ	       L
DSPSLEEPVDDZ	       L
MCUSLEEPVSSZ	       L
MCUSLEEPVDDZ	       L
TOPSLEEPVSSZ	       L
TOPSLEEPVDDZ	       L
adpll_tinitz	       L

The Sleep configuration is only selected when USBDSyncClk is high. When this signal is low the sleep signals
are in the inactive state. The ICCQ points aer the only position to change to the sleep configuration.



TDLCHKR issues:
---------------

Pins : TXIN, TXIP, TXQN, TXQP, VSENSE :- have a mask, these are analogue pins and not well understood by 
fastscan.

Pin : SysClk :- is X due to efuse, this pin will be a defined value during iddq but due to efuse model issues is not given a defined value by fastscan.

