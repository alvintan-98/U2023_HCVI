=========================================================================
Readme File
=========================================================================

TDL Information
-------------------------------------------------------------------------
Program                 : RAPIDO
Program Version         : 1.00
TI_PART_NUMBER          : F761820C

TDL Group               : MemoryBIST
TDL Name                : RETENTION
TDL version             : 0.02
TDL File Name           : RAPIDO_v110_MemoryBIST_RETENTION_v002.tdl

Designer                : simon.d.jones@nokia.com
Netlist/Back-Annotation : ECO5

Version history
-------------------------------------------------------------------------
RAPIDO v1.0 0.01   28th October  2005  The first release
RAPIDO v1.0 0.02   1st  November 2005  Removed unwanted strobes within each of the Retention ASIC_TEST RUNP loops
                                       TXQP, TQQN, TXIP & TXIN changed from z to 0 in preceeding vector.
RAPIDO v1.0 0.03   3rd  November 2005  USBPUEn, BettyInt and MMCDa2 masked between vectors 400 and 463 -
                                       I/O direction changes to input in MBIST mode.
RAPIDO v1.0 0.04   14th November 2005  Split Retention/IDDQ into two TDLs. Additional masks added.
                                       All clock dividers reset to max speed to decrease TDL run time
RAPIDO v1.0 0.05   21st November 2005  TAP controller set-up for JTAG results shift-out sequence at 4th retention point corrected
                                       TDL vector numbers re-sequenced.
RAPIDO v1.0 0.05   28th November 2005  Final RUNP loop (4th RP to All done) increased to allow for FDD3GR2(0) & (10) controllers to complete 


RAPIDO v1.1 0.01   23rd February 2006  Copied from RAPIDO v1.0 and modified for RAPIDO v1.1
				       ECO4 used for QC but ECO5 re-run at start of TDL to validate RX2 etc for SMT errors - none found

RAPIDO v1.1 0.02   27th February 2006  Removed 'Z' strobes at Retention Point stops
				       Added START and STOP Free Running Clock statements around each RP run


QC Status (Tester Loads)
-------------------------------------------------------------------------
QC min      : N/A
QC max      : N/A
VBOX min    : N/A
VBOX max    : N/A
Burn-In min : N/A
Burn-In max : N/A
LV min      : N/A
LV max LT   : N/A

Comments
-------------------------------------------------------------------------
The TDL checks runs
Pattern count =  3690830 
Period        =  200.0000 ns
Test time     =  738.166001 ms 


Test Flow
-------------------------------------------------------------------------
1. Initialize testmode
2. Wait for eFuseFarmReady
3. Initiate MBIST via GenIO14  - MBIST Clock from AccDPLL in bypass mode (at RFClk speed)
4. Run until 1st Retention point is reached
5. Memory Sleep mode entered
6. ASIC_TEST = "IDDQ RUNP loop available for IDDQ current measurement
7. Exit from Memory Sleep mode
8. Resume to next Retention point
9. 5-8 Repeated for Retention point 2, 3 & 4 
   Test on MBIST-FAIL performed at retention point 2,3 & 4 to validate memory retention.


Clock information
-------------------------------------------------------------------------
PERIOD = 200.0000 NS;
RFClkN
RFClkP


Pin Muxing
-------------------------------------------------------------------------
TESTMODE
Inputs:
    TMAct          -- Testmode activation signal
    GenIO67        -- Testmodesel(0)
    GenIO66        -- Testmodesel(1)
    GenIO55        -- Testmodesel(2)
    GenIO53        -- Testmodesel(3)
    USBDSyncClk    -- 
    GenIO72        -- TestModeResetAX
    JTrst          -- JTRSTN (STACK_EN during TestModeSelection - 0 = NOT STACKED DIE)
    JTDI           -- JTDI
    JTMS           -- JTMS
    EMU0           -- TIF_EMU0In
    SimIODa1       -- TIF_EMU1In
    GenIO12        -- RFCODEC_PURX
    RX2            -- PullPwrdn (also used to configure device at start-up '1' = VLCT tester I/O config)

MBIST
Inputs:
    GenIO13	   -- MBIST_RST_L 
    GenIO14	   -- MBIST_EN_ALL 
    GenIO18	   -- MBIST_HOLD_L
    GenIO20	   -- MBIST_DEBUG_H
    MMCDa	   -- MBIST_RESUME 
    MMCDaDir       -- Burnin
    GenIO1         -- MemBISTClk (MBIST clock from pin, not AccPLL - enabled by JTAG_DFT_REG[31] = '1' - default = '0')

Outputs:

    GenIO53	   -- MBIST_SIGNATURE_SECROM
    GenIO55	   -- MBIST_SIGNATURE_PUBROM
    GenIO66	   -- MBIST_DONE_SECROM
    GenIO67	   -- MBIST_DONE_PUBROM


EFUSE
Inputs:
    GenIO2	   -- EFUSE_TCK
    MMCCmd	   -- EFUSE_TMS
    MMCClk	   -- EFUSE_TDI

Outputs:

    MMCDa2	   -- EFUSE_TDO
    MMCDa3	   -- EFUSE_TCK_Out
    GenIO3	   -- EFUSE_Ready




NOTES:
The following pins are special cases:-

Row/Colomn    Pin	       Case
3/24	      TXIN	       defaults to '0' - Analogue output (ACODEC)
3/26	      TXIP	       defaults to '0' - Analogue output (ACODEC)
3/28	      TXQN	       defaults to '0' - Analogue output (ACODEC)
3/31	      TXQP	       defaults to '0' - Analogue output (ACODEC)
3/62	      SDRCLK	       clock output toggling
4/5	      VSENSE	       enabled analogue output with 'x' 
5/43	      SysClk	       enabled output toggling
6/15	      SPECIALIO0       
6/16	      SPECIALIO1       
6/17	      SPECIALIO2       
6/18	      SPECIALIO3       
6/19	      SPECIALIO4       
6/20	      SPECIALIO5       
6/21	      SPECIALIO6       
6/22	      SPECIALIO7

The above pins have been set 'Z'.




1/59	      MMCDa2	       eFuseTDO (output enabled but data is 'x'
4/5	      VSENSE	       VSENSE (output enabled but data is 'x'
5/43	      SysClk	       SysClk (output enabled but data is a running clock)
3/62	      SDRCLK	       SDRCLK (output enabled but data is a running clock)
2/6	      USBPUEn	       YAWEM_BIST_DONE - YAWE not configured
1/69	      BettyInt	       YAWE_DPLL_LOCK  - YAWE not configured
1/63	      ETMTraceData3    AccPLL PMT TCLKOUT
6/29	      ETMTraceCtl      .
1/14	      JTDO	       Z most of the time 

5/9	      SDRLDQS
5/24	      SDRUDQS
5/37	      SDRLDQS2
5/40	      SDRUDQS2
5/52	      YAWETDO

The above pins have been set 'M' to mask, this will cause TDL checker to fail the TDL.     



--------------------------------------------------------------------the end


