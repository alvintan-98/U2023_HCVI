=========================================================================
Readme File
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : FUNC_AC
TDL Name                : Analog2SDRCCAL
TDL version             : 0.01
TDL File Name           : RAPIDO_v110_IPInit_Analog2SDRCCAL_v001.tdl

Designer                : richard.sproul@nokia.com
Netlist/Back-Annotation : db1.24_ECO5

Version history
-------------------------------------------------------------------------
0.01   3rd March  The first release

QC Status (Tester Loads)
-------------------------------------------------------------------------
1.4QC min   : OK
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
Pattern count =  853
Period        =  100.0ns
Test time     =  853.0 us


Test Flow
-------------------------------------------------------------------------
1. Initialize testmode
2. Program JTAG Registers  SDRC_OE H, DCC H, SEL H, CAL H, PMTMODE H
   Default conditions for SDRC inputs
   	RESETN		H
	DCBISEL		L
	PMT_WE		L
	DCBClki		L
	DLLPHASE	L
   	CONFIGW 0-7	LLLLLLLL
   	DCBI 0-7   	LLLLLLLL
3. TOGGLE SDRDQS signals HLHL for 1200 cycles
4. Program JTAG Registers  SDRC_OE H, DCC H, SEL H, CAL H, PMTMODE L
   Default conditions for SDRC inputs
   	RESETN		H
	DCBISEL		L
	PMT_WE		L
	DCBClki		L
	DLLPHASE	L
   	CONFIGW 0-7	LLLLLLLL
   	DCBI 0-7   	LLLLLLLL
5. TOGGLE SDRDQS signals HLHL for 1200 cycles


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

SDRC
Inputs:
    USBDSyncClk		-- SDRC_PMT_RESETN
    DISPC_LCD_DATA17	-- SDRC_PMT_DCBISEL  'L'
    ULPINxt		-- SDRC_PMT_DLLPHASE 'L'
    GenIO68		-- SDRC_PMT_DCBClki  'L'
    I2SSCLK		-- SDRC_PMT_WE       'L'
    GenIO64		-- SDRC_PMT_CONFIGW0 'L'
    GenIO65		-- SDRC_PMT_CONFIGW1 'L'
    GenIO62		-- SDRC_PMT_CONFIGW2 'L'
    GenIO21	        -- SDRC_PMT_CONFIGW3 'L'
    GenIO22	        -- SDRC_PMT_CONFIGW4 'L'
    GenIO23	        -- SDRC_PMT_CONFIGW5 'L'
    GenIO24	        -- SDRC_PMT_CONFIGW6 'L'
    GenIO29	        -- SDRC_PMT_CONFIGW7 'L'
    GenIO56	        -- SDRC_PMT_DCBI0    'L'
    GenIO57	        -- SDRC_PMT_DCBI1    'L'
    SleepX	        -- SDRC_PMT_DCBI2    'L'
    USBVP_FRX	        -- SDRC_PMT_DCBI3    'L'
    TXCDa	        -- SDRC_PMT_DCBI4    'L'
    I2SWS	        -- SDRC_PMT_DCBI5    'L'
    GenIO61	        -- SDRC_PMT_DCBI6    'L'
    TxCDaCtrl	        -- SDRC_PMT_DCBI7    'L'
		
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
    ETMTraceClk         -- SDRC_PMT_DCBO0
    ETMTraceCtl         -- SDRC_PMT_DCBO1
    ETMTraceData0       -- SDRC_PMT_DCBO2
    ETMTraceData1       -- SDRC_PMT_DCBO3
    ETMTraceData2       -- SDRC_PMT_DCBO4
    ETMTraceData8       -- SDRC_PMT_DCBO5
    I2SSD1	        -- SDRC_PMT_DCBO6
    GenIO63	        -- SDRC_PMT_DCBO7
    SMPSClk	 	-- SDRC_PMT_DCBOB0
    MMCLSShutDn  	-- SDRC_PMT_DCBOB1
    CBusClk	 	-- SDRC_PMT_DCBOB2
    CBusEn1X	 	-- SDRC_PMT_DCBOB3
    MicData	 	-- SDRC_PMT_DCBOB4
    AudioClk	 	-- SDRC_PMT_DCBOB5
    ULPIStp	 	-- SDRC_PMT_DCBOB6
    ACITx	 	-- SDRC_PMT_DCBOB7

CLOCKSLICER
Inputs:
   GenIO33  		-- Slicer PWRDNZ   'H'
   GenIO52  		-- Slicer BYPASS   'H'
   GenIO34  		-- Slicer PWRSEL   'H'
   GenIO50  		-- Slicer TEST     'L'
   DISPC_DATA_LCD16     -- Slicer RFCLKOut Inv Sel 'L'
Outputs:
   SIMClk1 		-- Slicer ClkOut (Y Output of Clockslicer)
   SIMIOCtrl1		-- Slicer STEADY


CSIRXFE
Inputs:
    MMCDa3		-- CSIRX_RESETAZ     'L'
    MMCDaDir		-- CSIRX_MUXSEL(0)   'L'
    MMCCmdDir		-- CSIRX_MUXSEL(1)   'L'
    USBRCV_FRX2		-- CSIRX_TESTCLK     'L'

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

JTAG Instruction Data Bits         Init Default
   CSIRXFE0_CAL      <= JTAG(0) ;     'L'
   CSIRXFE0_FAST     <= JTAG(1) ;     'L'
   CSIRXFE0_INV      <= JTAG(2) ;     'L'
   CSIRXFE0_PWRDNZ   <= JTAG(3) ;     'L'
   CSIRXFE0_SELFORM  <= JTAG(4) ;     'L'
   CSIRXFE0_BYPASS   <= JTAG(5) ;     'L'  
   CSIRXFE1_CAL      <= JTAG(6) ;     'L'
   CSIRXFE1_FAST     <= JTAG(7) ;     'L'
   CSIRXFE1_INV      <= JTAG(8) ;     'L'
   CSIRXFE1_PWRDNZ   <= JTAG(9) ;     'L'
   CSIRXFE1_SELFORM  <= JTAG(10) ;    'L'
   CSIRXFE1_BYPASS   <= JTAG(11) ;    'L'  

   SDRC_PMT_CAL      <= JTAG(12) ;    'H'
   SDRC_PMT_DCC      <= JTAG(13) ;    'H'
   SDRC_PMT_SEL      <= JTAG(14) ;    'H'
   SDRC_PMT_OE       <= JTAG(15) ;    'H'

   CSIRXFE0_GZ       <= JTAG(16) ;    'L'
   CSIRXFE1_GZ       <= JTAG(17) ;    'L'
   CSIRXFE0_ID       <= JTAG(18) ;    'H'
   CSIRXFE0_IS       <= JTAG(19) ;    'H'
   CSIRXFE1_ID       <= JTAG(20) ;    'H'
   CSIRXFE1_IS       <= JTAG(21) ;    'H'

   ClockSlicer_PWRDWN <= JTAG(22);    'L'
   ClockSlicer_PWRSEL <= JTAG(23);    'L'
   ClockSlicer_BYPASS <= JTAG(24);    'L'
   ClockSlicer_TEST   <= JTAG(25);    'L'

   SDRC_PMT_MODE     <= JTAG(30) ;    'H'

--------------------------------------------------------------------the end



