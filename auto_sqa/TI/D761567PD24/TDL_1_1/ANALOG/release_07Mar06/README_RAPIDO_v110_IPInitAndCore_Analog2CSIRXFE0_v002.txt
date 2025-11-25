=========================================================================
Readme File
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820

TDL Group               : FUNC_AC
TDL Name                : Analog2CSIRXFEx
TDL version             : 0.02
TDL File Name           : RAPIDO_v110_IPInitAndCore_Analog2CSIRXFEx_v002.tdl

Designer                : Richard Sproul/Philippe Marchay
Netlist/Back-Annotation : 

Version history
-------------------------------------------------------------------------
0.01   1st Feb 2006  The first release
0.02   03/03/2006 Match eco5b
Init used: RAPIDO_v110_IPInit_Analog2CSIRXFEx_v002.tdl

QC Status (Tester Loads)
-------------------------------------------------------------------------
1.4QC min   : OK
1.3QC max   : N/A
VBOX min    : N/A
VBOX max    : N/A
Burn-In min : N/A
Burn-In max : N/A
LV min      : N/A
LV max LT   : N/A

Comments
-------------------------------------------------------------------------
The TDL checks runs
Pattern count =  16115
Period        =  100.0ns
Test time     =  16115.0 us

Test Flow
-------------------------------------------------------------------------
1. Initialize testmode
2. Load DFT Registers
   CSIRXFE1_CAL      <= '1' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '0'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '0'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
3. Run TDL1
4. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '0'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '0'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
5. Run TDL2
6. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '0'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '1'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
7. Run TDL3
8. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '1'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '1'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
9. Run TDL4
10. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '1'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '0'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
11. Run TDL5
12. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '1'
   CSIRXFE1_PWRDNZ   <= '1'
   CSIRXFE1_SELFORM  <= '1'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
13. Run TDL6
14. Load DFT Registers
   CSIRXFE1_CAL      <= '0' 
   CSIRXFE1_FAST     <= '1'
   CSIRXFE1_INV      <= '1'
   CSIRXFE1_PWRDNZ   <= '0'
   CSIRXFE1_SELFORM  <= '1'
   CSIRXFE1_BYPASS   <= '0'  
   CSIRXFE1_GZ       <= '1'
15. Run TDL7

Clock information
-------------------------------------------------------------------------
PERIOD = 100 NS;
RFClkN
RFClkP             -- Main RAPIDO Clock
JTCLK		   -- JTAG Clock
USBRCV_FRX2 	   -- CSIRXFE TestClk
Pin Muxing
-------------------------------------------------------------------------
Analogue2VLCT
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




