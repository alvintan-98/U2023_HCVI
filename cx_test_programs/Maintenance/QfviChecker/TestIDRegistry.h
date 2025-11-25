//******************************************************************************
//
//  Module : TestIDRegistry.h
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for FX1
//  qfvi cal, verify, or checker.
//
//  Created:  2008-04-10   B. White
//
//******************************************************************************
// 20110527 - SPR 135355 vkurkchi
//    Qfvi test_method to testscape conversion
////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************
#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Title                                                          First     Last+1
// ------------------------------------------                    --------  --------

// QFVI cal/verify
{ "qfvi: Pre-test Tester Configuration Checks",                  10000000, 11000000 },
{ "qfvi: Measure SSBA current sense resistors",                  11000000, 12000000 },
{ "qfvi: Pre-test DUT Configuration checks",                     12000000, 13000000 },
{ "qfvi: Pre-test QFVI safety checks",                           13000000, 14000000 },

{ "qfvi: Current Force And Measure Offset",                      20000000, 30000000 },
{ "qfvi: Current Force and Measure 5A range Offset",             20000000, 30000000 },
{ "qfvi: Current Force and Measure 500mA range Offset",          20000000, 30000000 },
{ "qfvi: Current Force and Measure 50mA range Offset",           20000000, 30000000 },
{ "qfvi: Current Force and Measure 5mA range Offset",            20000000, 30000000 },
{ "qfvi: Current Force and Measure 500uA range Offset",          20000000, 30000000 },
{ "qfvi: Current Force and Measure 50uA range Offset",           20000000, 30000000 },
{ "qfvi: Current Force and Measure 5uA range Offset",            20000000, 30000000 },

{ "qfvi: Current Measure Offset",                                20000000, 30000000 },
{ "qfvi: Current Measure 5A range Offset",                       20000000, 30000000 },
{ "qfvi: Current Measure 500mA range Offset",                    20000000, 30000000 },
{ "qfvi: Current Measure 50mA range Offset",                     20000000, 30000000 },
{ "qfvi: Current Measure 5mA range Offset",                      20000000, 30000000 },
{ "qfvi: Current Measure 500uA range Offset",                    20000000, 30000000 },
{ "qfvi: Current Measure 50uA range Offset",                     20000000, 30000000 },
{ "qfvi: Current Measure 5uA range Offset",                      20000000, 30000000 },

{ "qfvi: Voltage Force and Measure Offset",                      30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 60V range Offset",            30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 25V range Offset",            30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 10V range Offset",            30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 5V range Offset",             30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 2.5V range Offset",           30000000, 40000000 },
{ "qfvi: Voltage Force and Measure 1V range Offset",             30000000, 40000000 },

{ "qfvi: Voltage Force and Measure",                             40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 60V range",                   40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 25V range",                   40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 10V range",                   40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 5V range",                    40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 2.5V range",                  40000000, 50000000 },
{ "qfvi: Voltage Force and Measure 1V range",                    40000000, 50000000 },

{ "qfvi: Current Force Offset",                                  50000000, 60000000 },
{ "qfvi: Current Force 5A range Offset",                         50000000, 60000000 },
{ "qfvi: Current Force 500mA range Offset",                      50000000, 60000000 },
{ "qfvi: Current Force 50mA range Offset",                       50000000, 60000000 },
{ "qfvi: Current Force 5mA range Offset",                        50000000, 60000000 },
{ "qfvi: Current Force 500uA range Offset",                      50000000, 60000000 },
{ "qfvi: Current Force 50uA range Offset",                       50000000, 60000000 },
{ "qfvi: Current Force 5uA range Offset",                        50000000, 60000000 },

{ "qfvi: Current Force and Measure",                             60000000, 70000000 },
{ "qfvi: Current Force and Measure 5A range",                    60000000, 70000000 },
{ "qfvi: Current Force and Measure 500mA range",                 60000000, 70000000 },
{ "qfvi: Current Force and Measure 50mA range",                  60000000, 70000000 },
{ "qfvi: Current Force and Measure 5mA range",                   60000000, 70000000 },
{ "qfvi: Current Force and Measure 500uA range",                 60000000, 70000000 },
{ "qfvi: Current Force and Measure 50uA range",                  60000000, 70000000 },
{ "qfvi: Current Force and Measure 5uA range",                   60000000, 70000000 },

{ "qfvi: Pulsed High Current Force and Self Measure",            70000000, 80000000 },
{ "qfvi: Rail Voltage",                                          80000000, 90000000 },

{ "qfvi: Transient Detect Voltage",                              90000000, 91000000 },

{ "qfvi: Transient Detect Current",                              91000000, 92000000 },
{ "qfvi: Transient Detect Current 5A range",                     91000000, 92000000 },
{ "qfvi: Transient Detect Current 500mA range",                  91000000, 92000000 },
{ "qfvi: Transient Detect Current 50mA range",                   91000000, 92000000 },
{ "qfvi: Transient Detect Current 5mA range",                    91000000, 92000000 },
{ "qfvi: Transient Detect Current 500uA range",                  91000000, 92000000 },
{ "qfvi: Transient Detect Current 50uA range",                   91000000, 92000000 },
{ "qfvi: Transient Detect Current 5uA range",                    91000000, 92000000 },
{ "qfvi: Transient Detect Current 5uA range",                    91000000, 92000000 },
{ "qfvi: 2.5A Continuous Current Force and Measure",             93000000, 98000000 },

{ "qfvi: Voltage Transient Fast Load Impedance Change",			 98000000, 98500000 },
{ "qfvi: Current Transient Fast Load Impedance Change",			 98500000, 99000000 },

{ "qfvi: Contact Resistance",							 		 99000000, 99100000 },
{ "qfvi: Resistance",							 				 99100000, 99200000 },
{ "qfvi: Voltage Transient Detect AC",							 99200000, 99300000 },
{ "qfvi: Transient Detect Voltage Overrange",					 99300000, 99400000 },
{ "qfvi: Transient Detect Current Overrange",					 99400000, 99500000 },

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// QFVI checker
{ "qfvi_ck: Init",                                            1000000,  2000000 },
{ "qfvi_ck: EEProm_Test",                                     2000000,  3000000 },
{ "qfvi_ck: FPGA_ID_Test",                                    3000000,  4000000 },
{ "qfvi_ck: Temperature_Test",                                4000000,  5000000 },
{ "qfvi_ck: SmartMatrix_Tests",                               5000000,  6000000 },
  // Diagnostic_Register (5 subtests):
{ "qfvi_ck: Diagnostic_Register_Test",                        5000000, 10000000 },
{ "qfvi_ck: Initialize board and check Registers values",     5000000,  6000000 },
{ "qfvi_ck: BRD CSR Reset board and check Registers values",  6000000,  7000000 },
{ "qfvi_ck: CH CSR Reset board and check Registers values",   7000000,  8000000 },
{ "qfvi_ck: CSR1 Reset board and check Registers values",     8000000,  9000000 },
{ "qfvi_ck: Test Register Tests",                             9000000, 10000000 },
  // Fifo_Test (4 Subtests):
{ "qfvi_ck: Fifo_Test",                                      11000000, 15000000 },
{ "qfvi_ck: Fifo Pattern test",                              11000000, 12000000 },
{ "qfvi_ck: Fifo Reset test",                                12000000, 13000000 },
{ "qfvi_ck: Fifo Control test",                              13000000, 14000000 },
{ "qfvi_ck: Fifo Burst Read test",                           14000000, 15000000 },
{ "qfvi_ck: Interlock_Fan_Test",                             15000000, 16000000 },
{ "qfvi_ck: Rail_Test",                                      16000000, 17000000 },
  // PrePower_Test (3 Subtests):
{ "qfvi_ck: PrePower_Test",                                  17000000, 20000000 },
{ "qfvi_ck: Amplifier Short test",                           17000000, 18000000 },
{ "qfvi_ck: FVMV test",                                      18000000, 19000000 },
{ "qfvi_ck: Vclamp test",                                    19000000, 20000000 },
{ "qfvi_ck: Gate_Test",                                      20000000, 22000000 },
{ "qfvi_ck: ForceV_MeasureV_DVM_Test",                       22000000, 24000000 },
{ "qfvi_ck: ForceV_MeasureV_Test",                           24000000, 26000000 },
{ "qfvi_ck: ForceV_MeasureV_Auto_Test",                      26000000, 28000000 },
{ "qfvi_ck: MeasureVrange_Test",                             28000000, 30000000 },
{ "qfvi_ck: MeasureAverageVoltage_Test",                     30000000, 32000000 },
{ "qfvi_ck: ForceV_MeasureV_Irange_Test",                    32000000, 34000000 },
{ "qfvi_ck: ForceV_Measure_ZeroI_Test",                      34000000, 36000000 },
{ "qfvi_ck: Vclamp_Test",                                    36000000, 38000000 },
{ "qfvi_ck: Vclamp_Auto_Test",                               38000000, 40000000 },
  // Current Limiter Test (2 Subtests)
{ "qfvi_ck: Current_Limiter_Test",                           40000000, 44000000 },
{ "qfvi_ck: Current_Limiter_Resistance_Test",                40000000, 42000000 },
{ "qfvi_ck: Current_Limiter_Dynamic_Test",                   42000000, 44000000 },
  // Cal_Relay_Test (2 Subtests):
{ "qfvi_ck: Cal_Relay_Test",                                 50000000, 52000000 },
{ "qfvi_ck: Channel to Channel Cal Relay test",              50000000, 51000000 },
{ "qfvi_ck: QFVI Cal Relays to SSBA Cal Bus test",           51000000, 52000000 },
{ "qfvi_ck: Cal_Resistor_Relay_Test",                        52000000, 54000000 },
{ "qfvi_ck: ForceI_MeasureI_DVM_Test",                       54000000, 56000000 },
{ "qfvi_ck: ForceI_MeasureI_Test",                           56000000, 58000000 },
{ "qfvi_ck: ForceI_MeasureI_ChanToChan_Test",                58000000, 60000000 },
{ "qfvi_ck: MeasureAverageCurrent_Test",                     60000000, 62000000 },
{ "qfvi_ck: ForceI_MeasureI_OVI_Test",                       62000000, 64000000 },
{ "qfvi_ck: Iclamp_Func_Test",                               64000000, 66000000 },
{ "qfvi_ck: Iclamp_Test",                                    66000000, 68000000 },
{ "qfvi_ck: Clamp_Alarm_Test",                               68000000, 69000000 },
{ "qfvi_ck: ForceV_MeasureV_Float_Test",                     69000000, 71000000 },
{ "qfvi_ck: Full_Load_Test",                                 71000000, 72000000 },
{ "qfvi_ck: Parallel_Ishare_Test",                           72000000, 74000000 },
{ "qfvi_ck: Vmonitor_Test",                                  74000000, 76000000 },
{ "qfvi_ck: Imonitor_Test",                                  76000000, 77000000 },
{ "qfvi_ck: CreditCheck_Test",                    	         77000000, 79000000 },
  // ForceV_ContinuousI_1P5_Test (8 Subtests):
{ "qfvi_ck: ForceV_ContinuousI_1P5_Test",                    80000000, 88000000 },
{ "qfvi_ck: Normal mode 80mS test",                          80000000, 81000000 },
{ "qfvi_ck: Normal mode 200mS test",                         81000000, 82000000 },
{ "qfvi_ck: FV 0V 1.5A Continuous test",                     82000000, 83000000 },
{ "qfvi_ck: FV 0V -1.5A Continuous test",                    83000000, 84000000 },
{ "qfvi_ck: FV 4V 1.5A Quadrant I Continuous test",          84000000, 85000000 },
{ "qfvi_ck: FV -4V -1.5A Quadrant III Continuous test",      85000000, 86000000 },
{ "qfvi_ck: FV 4V -750mA Quadrant II Continuous test",       86000000, 87000000 },
{ "qfvi_ck: FV -4V 750mA Quadrant IV Continuous test",       87000000, 88000000 },
{ "qfvi_ck: Sync_Bus_Test",                                  90000000, 91000000 },
{ "qfvi_ck: MeasureFilterTest",                              91000000, 92000000 },
{ "qfvi_ck: BandwidthTest",                                  92000000, 93000000 },
{ "qfvi_ck: CompensationTest",                               93000000, 94000000 },
{ "qfvi_ck: NoiseTest",                                      94000000, 95000000 },
// Transient_Detect_Tests
{ "qfvi_ck: Transient_Detect_Tests",                 	     95000000, 96000000 },
  // DutIO and Ripple (includes 3 Subtests):
{ "DutIO and Ripple Tests",                                  96000000, 99000000 },
{   "Sanity Test",                                           96000000, 97000000 },
{   "DutIO Test",                                            97000000, 98000000 },
{   "Ripple Test",                                           98000000, 99000000 },
{   "Contact Resistance Test",                               99000000, 100000000 },
{   "Resistance Test",                                       100000000, 105000000 },
{   "Resistance Factory Test",                               105000000, 110000000 },
{ "qfvi_ck: Checker_cleanup",                               110000000, 120000000 },
// End QFVI checker

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

