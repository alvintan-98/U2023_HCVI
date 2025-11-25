=========================================================================
Readme File 
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : Scan
TDL Name                : TopTkSaf
TDL version             : 1.03
TDL File Name           : RAPIDO_v110_Scan_TopTkSaf_debug.tdl.gz

Designer                : Alan Ryan (alan.ryan@nokia.com)
Netlist/Back-Annotation : v1.1_db1.25_ECO6

Version history
-------------------------------------------------------------------------

v1.00   Rapido v1.10 top level logic stuck-at such that a hold violation on chain mcu_125

QC Status
-------------------------------------------------------------------------
QC min      : 1.4V MIN.
QC max      : 1.3V MAX.
VBOX min    : OK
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
TOP Level       Core Level
EDT_Bypass = CBusDa;
EDT_Update = ACIRx;
Scan_Shift_En = USBVM_Clk;
TFT_EN = MMCCmdDir;
TFT_PulseNow = GenIO10;
POWERON = GenIO53, USBRCV_FRX2, USBVO;
ISORET =  GenIO55, GenIO67, GenIO66;
RFCODEC_PURX = GenIO12;
PullPwrdnAct = RX2;
EMU_pins = EMU0, SIMIODa1;
ADPLL_PMT =  GenIO4, GenIO5, GenIO6, GenIO7, GenIO8, GenIO9,  GenIO11;
DFT_JTAG_EN = USBDSyncClk;
Scan_Clks = GenIO0, GenIO1, GenIO2, GenIO3;
EDTScanIn = GenIO13, GenIO14, GenIO15, GenIO16, GenIO17, GenIO18, GenIO19, GenIO20;
EDTScanOut = ETMTraceData3, ETMTraceData4, ETMTraceData5, ETMTraceData6, ETMTraceData7, I2SSD2, VilmaInt, BettyInt;

Scan IP selection pins
// IPSEL MMCDaDir, MMCDa3 : 00 = raptop, 01 = arm, 10 = uma, 11 = stack/yawe.
Note these pins should be tied to select the chosen IP during the whole tdl

For arm scanedt non-tft:
tie low : MMCDaDir, MMCCmdDir, GenIO10, GenIO1, GenIO2, GenIO3, GenIO55, GenIO67, GenIO66, USBDSyncClk
tie high: MMCDa3, GenIO53, USBRCV_FRX2, USBVO, RX2


Information
-------------------------------------------------------------------------
TDL is clean, no Mismatch or conentions.

The following three scan elements may have a scan shift hold violation, these patterns should be clean even with this hold violation.
faulty_chain=mcu_125   #symptoms=1 

symptom=1 #suspects=3
suspect  score  type         value  cell_pathname cell_number 
---------------------------------------------------------------------------
1        8      FAST_TO_RISE 1      /I_rap3gr2_iomux/I_rap3gr2_edt/Inst_rap3gr2_glue/Inst_mcupp/Inst_PulseShaper/CountEnable_reg/D1/ 73
2        8      FAST_TO_FALL 0      /I_rap3gr2_iomux/I_rap3gr2_edt/Inst_rap3gr2_glue/Inst_mcupp/Inst_PulseShaper/Inst_CG/Inst_Flipflop/Inst_DTN10Q/D1/ 72
3        8      FAST_TO_FALL 0      /I_rap3gr2_iomux/I_rap3gr2_edt/Inst_rap3gr2_glue/Inst_mcupp/Inst_PulseShaper/Inst_GOP001/OutputValue_reg_2/D1/ 71
---------------------------------------------------------------------------


