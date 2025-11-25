=========================================================================
Readme File
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : FUNC_AC
TDL Name                : Analog2CLOCK
TDL version             : 0.03
TDL File Name           : RAPIDO_v110_IPInit_Analog2CLOCK_v003.tdl

Designer                : richard.sproul@nokia.com
Netlist/Back-Annotation : Netlist 1.24_ECO5_fast

Version history
-------------------------------------------------------------------------
0.03   2nd  March   2006: Further masking for ECO5
0.02   26th January 2006: Formal release only: v0.01 re-presented.
0.01   18th January 2006: Spawned from 1.0 TDL

QC Status (Tester Loads)
-------------------------------------------------------------------------
1.4QC min   : N/A
1.3QC max   : OK
VBOX min    : N/A
VBOX max    : N/A
Burn-In min : N/A
Burn-In max : N/A
LV min      : N/A
LV max LT   : N/A

Comments
-------------------------------------------------------------------------
The TDL checks runs
Pattern count =  896
Period        =  200.0ns
Test time     =  179.2 us

Can only check Y channel of ACS001 and the inverted Y in the ACRC

Test Flow
-------------------------------------------------------------------------
1. Initialize testmode
 

Clock information
-------------------------------------------------------------------------
PERIOD = 100 NS;
RFClkN
RFClkP             -- Main RAPIDO Clock
JTCLK		   -- JTAG Clock
USBRCV_FRX2 	   -- CSIRXFE TestClk

Pin Muxing
-------------------------------------------------------------------------
Analogue2 FUSION

TESTMODE
Inputs:
    TMAct          -- Testmode activation signal
    GenIO67        -- Testmodesel(0)
    GenIO66        -- Testmodesel(1)
    GenIO55        -- Testmodesel(2)
    GenIO53        -- Testmodesel(3)
    USBDSyncClk    -- CONCURRENT_TestmodeIn
    GenIO72        -- TestModeResetAX
    JTrst          -- JTRSTN
    JTDI           -- JTDI
    JTMS           -- JTMS
    EMU0           -- TIF_EMU0In
    SimIODa1       -- TIF_EMU1In
    GenIO12        -- RFCODEC_PURX
    RX2            -- PullPwrdn
    SleepClk       -- Sleep Clock
    PURX           -- RESET

CLOCKSLICER
Inputs:
   RFCLKP  		-- Slicer A
   RFCLKN  		-- Slicer AZ
   GenIO33  		-- Slicer PWRDNZ
   GenIO52  		-- Slicer BYPASS
   GenIO34  		-- Slicer PWRSEL
   GenIO50  		-- Slicer TEST
   DISPC_DATA_LCD16     -- Slicer RFCLKOut Inv Sel
   			-- L -> SIMClk1 = Y
			-- H -> SIMClk1 = NOT Y

Outputs:
   SIMClk1 		-- Slicer ClkOut (Y or NOT Y)
   SIMIOCtrl1		-- Slicer STEADY



SDRC
Inputs:
    USBDSyncClk		-- SDRC_PMT_RESETN

Outputs:
    GenIO0		-- SDRC_PMT_PSTART
    GenIO1		-- SDRC_PMT_PSTARTB
    GenIO2		-- SDRC_PMT_PFBK
    GenIO3		-- SDRC_PMT_PFBKB
    CBusDa		-- SDRC_PMT_DSI(0)
    ACIRx		-- SDRC_PMT_DSI(1)
    USBVM_Clk		-- SDRC_PMT_DSI(2)
    MMCClk		-- SDRC_PMT_DSI(3)
    MMCDa		-- SDRC_PMT_DSI(4)
    MMCCmd		-- SDRC_PMT_DSI(5)
    MMCDa1		-- SDRC_PMT_DSI(6)
    MMCDa2		-- SDRC_PMT_DSI(7)
    USBVO		-- SDRC_PMT_DSO(0)
    USBFSE0_FTX		-- SDRC_PMT_DSO(1)
    USBOEX		-- SDRC_PMT_DSO(2)
    USBPUEn		-- SDRC_PMT_DSO(3)
    GenIO53		-- SDRC_PMT_DSO(4)
    GenIO55		-- SDRC_PMT_DSO(5)
    GenIO66		-- SDRC_PMT_DSO(6)
    GenIO67		-- SDRC_PMT_DSO(7)

CSIRXFE
Inputs:
    MMCDa3		-- CSIRX_RESETAZ
    MMCDaDir		-- CSIRX_MUXSEL(0)
    MMCCmdDir		-- CSIRX_MUXSEL(1)
    USBRCV_FRX2		-- CSIRX_TESTCLK

Outputs:
    GenIO4		-- CSIRX_DataOut0(0)
    GenIO5		-- CSIRX_DataOut0(1)
    GenIO6		-- CSIRX_DataOut0(2)
    GenIO7		-- CSIRX_DataOut0(3)
    GenIO8		-- CSIRX_DataOut0(4)
    GenIO9		-- CSIRX_DataOut0(5)
    GenIO10		-- CSIRX_DataOut0(6)
    GenIO11		-- CSIRX_DataOut0(7)
    GenIO13 		-- CSIRX_DataOut1(0)
    GenIO14 		-- CSIRX_DataOut1(1)
    GenIO15 		-- CSIRX_DataOut1(2)
    GenIO16 		-- CSIRX_DataOut1(3)
    GenIO17 		-- CSIRX_DataOut1(4)
    GenIO18 		-- CSIRX_DataOut1(5)
    GenIO19 		-- CSIRX_DataOut1(6)
    GenIO20 		-- CSIRX_DataOut1(7)
    ETMTraceData3	-- Test CSIRX YDP0
    ETMTraceData4	-- Test CSIRX SDP0
    ETMTraceData5	-- Test CSIRX YDP1
    ETMTraceData6	-- Test CSIRX SDP1
    ETMTraceData7	-- Test CSIRX SyncTog0
    I2SSD2		-- Test CSIRX DataTog0
    VilmaInt		-- Test CSIRX DataTog1
    BettyInt		-- Test CSIRX SyncTog1

JTAG Instruction Data Bits
   CSIRXFE0_CAL      <= JTAG(0) ;
   CSIRXFE0_FAST     <= JTAG(1) ;
   CSIRXFE0_INV      <= JTAG(2) ;
   CSIRXFE0_PWRDNZ   <= JTAG(3) ;
   CSIRXFE0_SELFORM  <= JTAG(4) ;
   CSIRXFE0_BYPASS   <= JTAG(5) ;   
   CSIRXFE1_CAL      <= JTAG(6) ;
   CSIRXFE1_FAST     <= JTAG(7) ;
   CSIRXFE1_INV      <= JTAG(8) ;
   CSIRXFE1_PWRDNZ   <= JTAG(9) ;
   CSIRXFE1_SELFORM  <= JTAG(10) ;
   CSIRXFE1_BYPASS   <= JTAG(11) ;   

   SDRC_PMT_CAL      <= JTAG(12) ;
   SDRC_PMT_DCC      <= JTAG(13) ;
   SDRC_PMT_SEL      <= JTAG(14) ;
   SDRC_PMT_OE       <= JTAG(15) ;

   CSIRXFE0_GZ       <= JTAG(16) ;
   CSIRXFE1_GZ       <= JTAG(17) ;
   CSIRXFE0_ID       <= JTAG(18) ;
   CSIRXFE0_IS       <= JTAG(19) ;
   CSIRXFE1_ID       <= JTAG(20) ;
   CSIRXFE1_IS       <= JTAG(21) ;

   ClockSlicer_PWRDWN <= JTAG(22);
   ClockSlicer_PWRSEL <= JTAG(23);
   ClockSlicer_BYPASS <= JTAG(24);
   ClockSlicer_TEST   <= JTAG(25);

--------------------------------------------------------------------the end



