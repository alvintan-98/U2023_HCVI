=========================================================================
Readme File 
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : SCAN_AC
TDL Name                : ARMScanInit
TDL version             : 0.01
TDL File Name           : RAPIDO_v100_IPInit_ARMScanInit_v103.tdl.gz

Designer                : ALan Ryan (alan.ryan@nokia.com)
Netlist/Back-Annotation : v3.19_linux64_ECO7_2607

Version history
-------------------------------------------------------------------------
Rapido 0.01 05 Feb 2006 Init from Rapido V1.0. Contentions masked.


QC Status
-------------------------------------------------------------------------
QC min      : running
QC max      : running.
VBOX min    : Not Tested
VBOX max    : Not Tested
Burn-In min : N/A
Burn-In max : N/A
LV min      : Not Tested
LV max LT   : Not Tested

Clock information
-------------------------------------------------------------------------
- ARM Scan clock GenIO2

Top level scan clocks:
// Scan clock pins : scan clock domains:
// GenIO0 :  rfclk & sleep.
// GenIO1 :  sdram & acc & hsusb.
// GenIO2 :  mcu.
// GenIO3 :  dsp.


// TFT related  signals
// MMCCmdDir : tft enable : 0 = non-tft capture, 1 = tft scan capture enabled
// GenIO10 : pulsenow : tft capture pulse release, 0 = no pulse, 1 = release tft capture pulses (two clk cycles from master pll).
For TFT patterns pin MMCCmdDir would need to be tied high.  For capture first USBVM_Clk (Scan_Shift_En) would need to go low for at least one cycle then GenIO10 (pulsenow) go high for a cycle to release the two at speed launch-capture adpll clock pulses.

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

For arm scan edt non-tft:
tie low : MMCDaDir, MMCCmdDir, GenIO10, GenIO1, GenIO2, GenIO3, GenIO55, GenIO67, GenIO66, USBDSyncClk
tie high: MMCDa3, GenIO53, USBRCV_FRX2, USBVO, RX2

Information
-------------------------------------------------------------------------
Some arm ip ports in the canned tdl are either not available at rapido top level or multiple pins are mapped to the same top level pin as follows:


GD2 ARM1136 ports	 RAPIDO PIN

HRESETIRWN		 GenIO72
NRESETIN		 GenIO72
NPORESETIN		 GenIO72
HRESETPDN		 GenIO72
BISTRSTL		 GenIO72
HRESETETBN		 GenIO72
NTRST			 JTrst
ETBTRST			 JTrst

GD2MUXINSEL		 not mapped, set by testmode
GD2MUXOUTSEL		 not mapped, set by testmode
SCANMODE		 not mapped, set by testmode
SCANMUC[1:0]		 not mapped, set by testmode


*********************************************************
 IP name        : SCV2_ARM1136JF_ETK11_C0270
 Deliverable    : TOPOFF TDLs
 Revision       : V1.0-06
 Date           : 17/01/2006
*********************************************************

History:
--------
1.0-06.This package contains TDL's generated after ARM1136JF-S r0p4 Metal Fix
Overlay.
1.0-05.This package contains TDL's with extra signals removed from CONNECTP
statement. Also all the TDL's are generated with pin equivalence added on
all the resets. 
1.0-04.This package contains TDL generated with pin equivalences added on the
Reset pin of GD2. This is specific to OMAP2430C program and should not be used
by RAPIDO.
1.0-03.Updated readme file.
1.0-02.Updated TDL headers.
1.0-01.This is the final release of GD2 Stuck at TDLs with the updated readme
containing coverage information and simulation status

Release Contents:
-----------------
1.README_SCV2_ARM1136JF_ETK11_C0270.GS50.TEST.TDL_TFTTOPOFF.FINAL.V1.0-06.txt -Readme
2.SCV2_ARM1136JF_ETK11_C0270.GS50.TEST.TDL_TFTTOPOFF.FINAL.V1.0-06
  |
  |   
   -------
	    |
         | 
          ---tk -contains the following files
         |         gd2_tk_topff.bin -- Binary file
         |         gd2_stuck_tk_scanchk.tdl.chain.gz -- Chain TDL
         |         gd2_1.ascii.gz --Ascii file
         |         gd2_2.ascii.gz
         |         gd2_3.ascii.gz
         |         gd2_tk_topoff_1.tdl.gz -- TDL
         |         gd2_tk_topoff_2.tdl.gz
         |         gd2_tk_topoff_3.tdl.gz
	    |
         |
        
          ---------------------------------------  
 
Description:
------------
The Transition fault model is a super set of stuck-at fault model. So all the
TFT tdls also detect a large percentage of stuck at faults. The topoff TDLs
are incremental TDL's that detect the remaining stuck -at faults which could
not be detected by the TFT TDLs. This considerably reduces the test time as
the top-off TDLs are only few in number.

Note of caution:
---------------
The Topoff TDLs should be used for production testing along with the TFT
TDL's. If the TFT TDLs are not being used, TDLs delivered in TDL_SCAN package
should be used other wise 95% of stuck at faults go undetected

Technical Details:
-----------------
a. Clocks :
----------- 
   -- CLKIN
b. Resets :
-----------
   -- NRESETIN, BISTRSTL, HRESETIRWN, NPORESETIN, HRESETPDN,
      NTRST, ETBTRST, HRESETETBN

c.Pin constraints:
------------------
1. TK mode:
  GD2MUXINSEL = 1
  GD2MUXOUTSEL = 0
  SCANMUX[1] = 0
  SCANMODE = 1
  EDTBYPASS = 0


d.Tied
 -------
1.TK mode

 ISORET = 0
 BOUNDISORET  = 0
 BYPASSSCANIN = 0
 BYPASSSCANOUT = 0
 BYPASSLOCKUPLATCH = 1
 BISTMODE = 0
 SELECTMEMEMUCLK = 0



d. Pattern count:
----------------
   TK mode        : 1344

e. Pin equivalences:
--------------------
1. NRESETIN NPORESETIN HRESETPDN HRESETIRWN HRESETETBN BISTRSTL NTRST ETBTRST

f. Coverage :
-------------
1. TK mode stuck at coverage report

            Statistics report
-------------------------------------------
                          #faults   #faults
fault class               (coll.)   (total)
-----------------------   -------   -------
FU (full)                 1169616   2152976
-----------------------   -------   -------
UC (uncontrolled)              6         9
UO (unobserved)             1716      2231
DS (det_simulation)       917473   1781138
DI (det_implication)      221984    296125
PU (posdet_untestable)      1364      1899
PT (posdet_testable)         503       866
UU (unused)                 7931     45638
TI (tied)                   8157      9248
BL (blocked)                 767       994
RE (redundant)              2105      2989
AU (atpg_untestable)        7610     11839
-----------------------   -------   -------
test_coverage              99.11%    99.26%
fault_coverage             97.50%    96.55%
atpg_effectiveness         99.83%    99.88%
-------------------------------------------
#test_patterns                          22
    #basic_patterns                     17
    #clock_sequential_patterns           5
#simulated_patterns                    160
CPU_time (secs)                     9255.4
-------------------------------------------


Note : The above coverage number is with TK vectors and fault grading the
remaining faults in Extest mode. This incremental coverage is acheived by
atleast one vector that puts GD2 in Extest mode.  The TK vectors alone 
give 99.05 % Test coverage and 96.62% fault coverage. 


f.Pattern count vs Coverage
---------------------------
 
1. TK  mode
 
 32         97.73%        
 64         97.99%    
 96         98.12%    
 128        98.25%    
 160        98.31%    
 192        98.35%    
 224        98.39%    
 256        98.42%    
 288        98.45%    
 320        98.48%    
 352        98.51%    
 384        98.53%    
 416        98.56%    
 448        98.59%    
 480        98.62%    
 512        98.64%    
 544        98.67%    
 576        98.69%    
 608        98.71%         
 640        98.73%     
 672        98.75%     
 704        98.78%     
 736        98.80%     
 768        98.82%     
 800        98.84%     
 832        98.85%         
 864        98.85%     
 896        98.86%     
 928        98.86%     
 960        98.87%      
 992        98.87%     
 1024       98.88%    
 1056       98.88%     
 1088       98.88%  
 1120       98.89%
 1152       98.90%
 1184       98.91%
 1216       98.91%
 1248       98.92%
 1280       98.92%
 1312       98.92%
 1344       98.92% 


g. Simulation status:
--------------------
All the above TDLs are QC'ed in QCMAX, QCMIN and VBOXMIN corners

h.100 Mhz Shift VLCT Support:
----------------------------
In GD2, the scan shift frequency has been closed at 100Mhz to support the higher
shift speed VLCT. Pipeline stages are inserted on all the scan IO's inside GD2
so that the top level team using these TDL's need not modify the TDL for the
two extra pipeline shifts.
          Furthermore, the top level should have instantiated 2 pipeline
stages on the Scan Input/output path. So while converting the GD2 TDL's the
top level has to just force the two signals - BYPASSSCANIN and BYPASSSCANOUT
to 1(currently they are 0 in the TDL) so that the GD2 internal pipeline stages
are bypassed and the top level's pipeline stages come into picture and the TDL
works just fine. If the above two signals are not forced to '1' there would be
4 pipelines on the Scan I/O paths and the TDLs would not work.
          All the TDL's have been simulated with both 10 ns shift
periods and were all passing

