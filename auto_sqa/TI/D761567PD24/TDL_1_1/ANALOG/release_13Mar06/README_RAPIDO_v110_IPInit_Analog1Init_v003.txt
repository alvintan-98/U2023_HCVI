=========================================================================
Readme File
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.10
TI_PART_NUMBER          : F761820C

TDL Group               : FUNC_AC
TDL Name                : Analog1Init
TDL version             : 0.03
TDL File Name           : RAPIDO_v110_IPInit_Analog1Init_v003.tdl

Designer                : richard.sproul@nokia.com
Netlist/Back-Annotation : Netlist 1.25_ECO5_fast

Version history
-------------------------------------------------------------------------
0.03   10th Mar 2006  Updated for ECO5
0.02                  Not released
0.01   12th Jan 2006  Clean the stobes. Match PDN format requested by PE.

QC Status (Tester Loads)
-------------------------------------------------------------------------
QC min      : OK
QC max      : OK
VBOX min    : OK 
VBOX max    : N/A
Burn-In min : N/A
Burn-In max : N/A
LV min      : N/A
LV max LT   : N/A

Comments
-------------------------------------------------------------------------
The TDL checks runs
Pattern count =  764
Period        =  100.00ns
Test time     =  76.4us

Test Flow
-------------------------------------------------------------------------
1. Initialize testmode
2. Load RFCODEC MODE using JTAG to 8585

Clock information
-------------------------------------------------------------------------
PERIOD = 100.00 NS;
RFClkN
RFClkP


Pin Muxing
-------------------------------------------------------------------------
Analogue1pmt

Inputs:
    TMAct          -- Testmode activation signal
    GenIO67        -- Testmodesel(0)
    GenIO66        -- Testmodesel(1)
    GenIO55        -- Testmodesel(2)
    GenIO53        -- Testmodesel(3)
    USBDSyncClk    -- CONCURRENT_TestmodeIn
    USBVP_FRX      -- TestModeResetAX
    JTrst          -- JTRSTN
    JTDI           -- JTDI
    JTMS           -- JTMS
    EMU0           -- TIF_EMU0In
    SimIODa1       -- TIF_EMU1In

    GenIO12        -- RFCODEC_PURX
    RX2            -- PullPwrdn
    ETMTraceData3  -- SYNC_PMT_IN   
    ETMTraceData5  -- TMRFCLkSel    
    GenIO15	   -- TMRFCLK	       
    GenIO17	   -- TXQ_PMT_IN(0) 
    ETMTraceData7  -- TXQ_PMT_IN(1) 
    GenIO18	   -- TXQ_PMT_IN(2) 
    I2ssD2	   -- TXQ_PMT_IN(3) 
    GenIO19	   -- TXQ_PMT_IN(4) 
    Vilmaint	   -- TXQ_PMT_IN(5) 
    GenIO20	   -- TXQ_PMT_IN(6) 
    Bettyint	   -- TXQ_PMT_IN(7) 
    GenIO4	   -- TXI_PMT_IN(0) 
    GenIO5	   -- TXI_PMT_IN(1) 
    GenIO6	   -- TXI_PMT_IN(2) 
    GenIO9	   -- TXI_PMT_IN(3) 
    GenIO8	   -- TXI_PMT_IN(4) 
    GenIO7	   -- TXI_PMT_IN(5) 
    USBFse0_FTX    -- TXI_PMT_IN(6) 
    MMCCmdDir	   -- TXI_PMT_IN(7) 
    MMCClk	   -- PWRDNRXQZ_PMT_IN  
    MMCDa	   -- PWRDNRXIZ_PMT_IN  
    MMCCmd	   -- PWRDNTXIQZ_PMT_IN 
    GenIO13	   -- PWRDNDRXQZ_PMT_IN 
    GenIO14	   -- PWRDNDRXIZ_PMT_IN 

Outputs:

    MMCDaDir       -- RXI_PMT_OUT(0)	
    USBRCV_FRX2    -- RXI_PMT_OUT(1)	
    USBVO	   -- RXI_PMT_OUT(2)	
    USBOEX	   -- RXQ_PMT_OUT(0)	
    USBPUEn        -- RXQ_PMT_OUT(1)	
    GenIO10        -- RXQ_PMT_OUT(2)	
    MMCDa1	   -- DRXI_PMT_OUT(0)	
    MMCDa2	   -- DRXI_PMT_OUT(1)	
    MMCDa3	   -- DRXI_PMT_OUT(2)	
    GenIO11        -- DRXQ_PMT_OUT(0)	
    CBusDa	   -- DRXQ_PMT_OUT(1)	
    ACIRx	   -- DRXQ_PMT_OUT(2)	

--------------------------------------------------------------------the end


