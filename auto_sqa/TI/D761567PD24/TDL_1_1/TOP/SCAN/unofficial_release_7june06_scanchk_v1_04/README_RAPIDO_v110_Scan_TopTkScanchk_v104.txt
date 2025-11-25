=========================================================================
Readme File 
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : Scan
TDL Name                : TopTkScanchk
TDL version             : 1.04
TDL File Name           : RAPIDO_v110_Scan_TopTkScanchk_v104.tdl.gz

Designer                : Alan Ryan (alan.ryan@nokia.com)
Netlist/Back-Annotation : v1.1_db1.24_ECO5

Version history
-------------------------------------------------------------------------
v1.04   debug scan checker seven sub-chains masked as detailed
v1.03   debug patterns sub-chain mcu_125 masked
v0.02   Updated for ECO5 
v0.01   Rapido v1.10 top level logic EDT scan check 

QC Status
-------------------------------------------------------------------------
QC min      : 1.4V MIN.
QC max      : 1.3V MAX.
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
TDL will run for 47952 tdl cycles (3836161 ns)

sub chains masked are:
mcu_131
mcu_130
mcu_125
mcu_109
mcu_81
mcu_79
mcu_76


