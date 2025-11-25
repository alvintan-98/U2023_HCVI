//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: VIS16Type.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence-SZ System GmbH
//
// Version: 1.0
//
// Date:	November 21, 2003
//
// Author: Raimund Baltin
//
// Description: VIS16 register address definitons and enum types
//
// Revision
//
//
//
//-------------------------------------------------------------------


#ifndef __VIS16REGDEF_H__
#define __VIS16REGDEF_H__

#include "CSCInstrumentTypes.h"
#include "CSCBasicTypes.h"

namespace vis16 {
    // For VIS16Type
   //##ModelId=411BF2540252
   enum CSCVIS16Timing {VerySlow, Slow, Fast, VeryFast};
   //##ModelId=411BF25402F2
   enum CSCVIS16TriggerEdge {Raising, Falling, Both};
//##ModelId=411BF254005D
   enum CSCVIS16MeasMode  {Voltage, Current, DiffVM, ST_MUX};

   enum CSCVIS16VRange {V2, V6, V20, V60, InvalidVRng};

   enum CSCVIS16VDiffRange {DiffV20m, DiffV200m, DiffV2, DiffV10, InvalidVDiffRng};
   //##ModelId=411BF2510117
   enum CSCVIS16IRange {I300n, I3u, I300u, I3m, I30m, I300m, I100m, InvalidIRng};

//##ModelId=411BF25400FD
   enum CSCVIS16StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};
//##ModelId=411BF254014D
   enum CSCVIS16StMux {StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
                       StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
                       StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
                       StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
                       StN6V0_CH12_15, StREF3V0};

   enum CSCVIS16ExtTriggerLine {Trig_In0, Trig_In1, Trig_In2, Trig_In3, Trig_In4, Trig_In5, Trig_In6, Trig_In7,
                             Trig_Out0=100, Trig_Out1, Trig_Out2, Trig_Out3, Trig_Out4, Trig_Out5, Trig_Out6, Trig_Out7,
                             Trig_OutNone=1000};
   enum CSCVIS16TriggerStates {TS_0 = 2000, TS_1};
//##ModelId=411BF2540298
   enum CSCVIS16Trigger {TrigVGate=1, TrigIGate=2, TrigMGate=4, TrigOGateLow=8,
                         TrigOGateHigh = 16, TrigAll=127};

//##ModelId=411BF25400AD
   enum CSCVIS16ShadowRegisters { SupplyEnableShadowReg, CalToDMMShadowReg,
                                  LSCalChannel1ShadowReg, LSCalChannel2ShadowReg,
                                  LSCalChannel3ShadowReg, LSCalLoadsShadowReg,
                                  CalToCalSShadowReg, IFSumAlarmEnableShadowReg, 
                                  IFStoreAlarmEnableShadowReg, LastShadowReg};

   enum CSCVIS16CompState {CompV1=1, CompV2=2, CompI1=4, CompI2=8};

//##ModelId=411D0D990074
   enum GangMode {SingleMode=1, DualMode=2};


   typedef enum CSCVIS16MeasMode CSCVIS16ModulationMode;

   //enum CSCVIS16KelvinResult {Passed, FailedLow, FailedHigh, Failed};
   //typedef CSC::DMD::CSCOpenShortResult CSCVIS16KelvinResult;
   
   enum CSCVIS16RetriggerMode {Rt_None, Rt_All, Rt_Pulse };

   // For DPS16CardImp
   const int sysInitSigGroup = 0;
   // system init signal ID
   const csc::SignalID sysInitSigID = csc::keInstrumentType_VIS16 << 24 | sysInitSigGroup;

   // load init reserved signal group number
   const int loadInitSigGroup = 4095;

   const unsigned long VIS16MaxSignals = 4095;
   // load init signal ID
   const csc::SignalID loadInitSigID = csc::keInstrumentType_VIS16 << 24 | loadInitSigGroup;
   const csc::UINT32 numPhysicalVIS16 = 16;
   const csc::UINT32 ChannelMap[] = { 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
                                 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
                                 0x3, 0xc, 0x30, 0xc0, 0x300, 0xc00, 0x3000, 0xc000};
   const csc::UINT32 GangCount[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                  2, 2, 2, 2, 2, 2, 2, 2};
   const csc::UINT32 FirstRawChannel[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
                                          14, 15, 0, 2, 4, 6, 8, 10, 12, 14};

   const csc::UINT32 EvenChannel[] = { 0, 0, 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12,
                                          14, 14, 0, 2, 4, 6, 8, 10, 12, 14};

   const csc::UINT32 CommonChannel = 0x170000;
   const csc::UINT32 ChannelBaseAddr[] = { 0x180000, 0x188000, 0x190000, 0x198000,
                                           0x1a0000, 0x1a8000, 0x1b0000, 0x1b8000,
                                           0x1c0000, 0x1c8000, 0x1d0000, 0x1d8000,
                                           0x1e0000, 0x1e8000, 0x1f0000, 0x1f8000};
   // Special addresses
   const csc::UINT32 DirectAddr           = 0x1000;
   const csc::UINT32 MessageAddr          = 0x2000;

   // common registers

   const csc::UINT32 BoardVersionReg      = 0x30;
   const csc::UINT32 IfPldRevisionReg     = 0x34;
   const csc::UINT32 SelftestReg          = 0x38;
   const csc::UINT32 SupplyEnableReg      = 0x3c;
                              // Voltages        0V    25V   30V   40V   45V   65V   70V   75V
//   const csc::UINT32 SupplyEnableValuesPON[] = {0x00, 0x08, 0x08, 0x04, 0x04, 0x0c, 0x0c, 0x0c, 0};
//   const csc::UINT32 SupplyEnableValuesNON[] = {0x00, 0x02, 0x02, 0x01, 0x01, 0x03, 0x03, 0x03, 0};
//   const csc::UINT32 SupplyEnableValuesPDN[] = {0x00, 0x04, 0x00, 0x00, 0x01, 0x04, 0x00, 0x01, 0};
//   const csc::UINT32 SupplyEnableValuesNDN[] = {0x00, 0x08, 0x00, 0x00, 0x02, 0x08, 0x00, 0x02, 0};
//   const csc::UINT32 SupplyEnableSetReg   = 0x40; obsolete in 16CH
                              // Voltages        0V    12V   24V   36V   72V
   const csc::UINT32 SupplyEnableValuesPON[] = {0x00, 0x10, 0x30, 0x70, 0xf0, 0};
   const csc::UINT32 SupplyEnableValuesNON[] = {0x00, 0x01, 0x03, 0x07, 0x0f, 0};


//   const csc::UINT32 CalRelayReg          = 0x44;obsolete in 16CH

   const csc::UINT32 CalToDMMReg          = 0x44;
   const csc::UINT32 CalToCalSReg         = 0x48;

   const csc::UINT32 CalEepromModeReg     = 0x50;
   const csc::UINT32 CalEepromAddressReg  = 0x54;
   const csc::UINT32 CalEepromDataReg     = 0x58;
   const csc::UINT32 CalEepromStatusReg   = 0x5c;
//   const csc::UINT32 SupplyModifyReg      = 0x70; obsolete in 16CH
   const csc::UINT32 ResetReg             = 0x74;

   const csc::UINT32 IFReadAlarmReg       = 0x80;
   const csc::UINT32 IFReadStoredAlarmReg = 0x84;
   const csc::UINT32 IFSumAlarmEnableReg  = 0x88;
   const csc::UINT32 IFSumStoreEnableReg  = 0x8c;
   const csc::UINT32 IFStoreAlarmEnableReg= 0x90;
   const csc::UINT32 IFClearAlarmReg      = 0x94;
   const csc::UINT32 IFClearAllAlarmsReg  = 0x98;
   
   const csc::UINT32 ClkShiftTstReg       = 0xf4;
   const csc::UINT32 ClkCountTstReg       = 0xf8;
   const csc::UINT32 TestPinSelReg        = 0xfc;

   const csc::UINT32 TempSensor1Reg       = 0x100;
   const csc::UINT32 TempConfig1Reg       = 0x104;
   const csc::UINT32 TempLowLimit1Reg     = 0x108;
   const csc::UINT32 TempHighLimit1Reg    = 0x10c;
   const csc::UINT32 TempSensor2Reg       = 0x110;
   const csc::UINT32 TempConfig2Reg       = 0x114;
   const csc::UINT32 TempLowLimit2Reg     = 0x118;
   const csc::UINT32 TempHighLimit2Reg    = 0x11c;
   const csc::UINT32 TempSensor3Reg       = 0x120;
   const csc::UINT32 TempConfig3Reg       = 0x124;
   const csc::UINT32 TempLowLimit3Reg     = 0x128;
   const csc::UINT32 TempHighLimit3Reg    = 0x12c;
   const csc::UINT32 TempSensor4Reg       = 0x130;
   const csc::UINT32 TempConfig4Reg       = 0x134;
   const csc::UINT32 TempLowLimit4Reg     = 0x138;
   const csc::UINT32 TempHighLimit4Reg    = 0x13c;
   const csc::UINT32 OverTempReg          = 0x140;

   const csc::UINT32 JtagStatusReg        = 0x200;
   const csc::UINT32 JtagTckReg           = 0x204;
   const csc::UINT32 JtagTmsReg           = 0x208;
   const csc::UINT32 JtagTdiReg           = 0x20c;
   const csc::UINT32 JtagTdoReg           = 0x210;
   const csc::UINT32 JtagClkIncReg        = 0x214;

   const csc::UINT32 SiteMaskReg0         = 0x3a0;
   const csc::UINT32 SiteMaskReg1         = 0x3a4;
   const csc::UINT32 SiteMaskReg2         = 0x3a8;
   const csc::UINT32 SiteMaskReg3         = 0x3ac;
   const csc::UINT32 SiteMaskReg4         = 0x3b0;
   const csc::UINT32 SiteMaskReg5         = 0x3b4;
   const csc::UINT32 SiteMaskReg6         = 0x3b8;
   const csc::UINT32 SiteMaskReg7         = 0x3bc;
   const csc::UINT32 SiteMaskReg8         = 0x3c0;
   const csc::UINT32 SiteMaskReg9         = 0x3c4;
   const csc::UINT32 SiteMaskReg10        = 0x3c8;
   const csc::UINT32 SiteMaskReg11        = 0x3cc;
   const csc::UINT32 SiteMaskReg12        = 0x3d0;
   const csc::UINT32 SiteMaskReg13        = 0x3d4;
   const csc::UINT32 SiteMaskReg14        = 0x3d8;
   const csc::UINT32 SiteMaskReg15        = 0x3dc;
   //const csc::UINT32 GroupTabIndexReg     = 0x3f0;
   const csc::UINT32 ChannelMaskReg       = 0x3f4;
   //const csc::UINT32 SiteTable            = 0x400;
   //const csc::UINT32 SiteTableSize        = 512;
   //const csc::UINT32 GroupTable           = 0x4000;
   //const csc::UINT32 GroupTableSize       = 4096;

   //const csc::UINT32 SramBaseAddress      = 0x200000;
   //const csc::UINT32 SramSize             = 256 * 16;
   const csc::UINT32 ExtTriggerEnableReg  = 0xa00;
   const csc::UINT32 TriggerSetDirectReg  = 0xa04;
   const csc::UINT32 TriggerReadDirectReg = 0xa08;
   const csc::UINT32 TriggerReadStoredReg = 0xa0c;
   

   // Level Shift regeisters, base= 0x178000
   const csc::UINT32 LSPLDVersionReg        = 0x178034;
   const csc::UINT32 LSSelftestReg          = 0x178038;
   //const csc::UINT32 LSCalLoadRelayReg      = 0x178040;
   //const csc::UINT32 LSCalOutRelayReg       = 0x178044;

   const csc::UINT32 LSCalChannel1Reg       = 0x178040;
   const csc::UINT32 LSCalChannel2Reg       = 0x178044;
   const csc::UINT32 LSCalChannel3Reg       = 0x178048;
   const csc::UINT32 LSCalLoadsReg          = 0x17804c;
   const csc::UINT32 LSCalFSLinkReg         = 0x178050;
   const csc::UINT32 LSStMuxOutReg          = 0x178060;
   const csc::UINT32 LSStMux1Reg            = 0x178064;
   const csc::UINT32 LSStMux2Reg            = 0x178068;
   const csc::UINT32 LSSupplyCheckReg       = 0x178070;
   
   const csc::UINT32 LSTriggerReadDirectReg = 0x1780b4;
   const csc::UINT32 LSTriggerTxCntReg      = 0x1780b8;
   const csc::UINT32 LSTriggerRxCntReg      = 0x1780bc;
   
   const csc::UINT32 LSTestPinSelCRReg      = 0x1780f8;
   const csc::UINT32 LSTestPinSelTOReg      = 0x1780fc;
   const csc::UINT32 LSTempSensor1Reg       = 0x178100;
   const csc::UINT32 LSTempConfig1Reg       = 0x178104;
   const csc::UINT32 LSTempLowLimit1Reg     = 0x178108;
   const csc::UINT32 LSTempHighLimit1Reg    = 0x17810c;
   const csc::UINT32 LSTempSensor2Reg       = 0x178110;
   const csc::UINT32 LSTempConfig2Reg       = 0x178114;
   const csc::UINT32 LSTempLowLimit2Reg     = 0x178118;
   const csc::UINT32 LSTempHighLimit2Reg    = 0x17811c;
   const csc::UINT32 LSTempSensor3Reg       = 0x178120;
   const csc::UINT32 LSTempConfig3Reg       = 0x178124;
   const csc::UINT32 LSTempLowLimit3Reg     = 0x178128;
   const csc::UINT32 LSTempHighLimit3Reg    = 0x17812c;
   const csc::UINT32 LSTempSensor4Reg       = 0x178130;
   const csc::UINT32 LSTempConfig4Reg       = 0x178134;
   const csc::UINT32 LSTempLowLimit4Reg     = 0x178138;
   const csc::UINT32 LSTempHighLimit4Reg    = 0x17813c;
   const csc::UINT32 LSTriggerDirBaseReg    = 0x178a00; // - 0x178a3c, 16 registers
   const csc::UINT32 LSTriggerInMuxBaseReg  = 0x178a40; // - 0x178a7c, 16 registers
   const csc::UINT32 LSTriggerOutMuxBaseReg = 0x178a80; // - 0x178abc, 8 registers
   


   // Per channel registers
   // addresses are relative to channel base address
   const csc::UINT32 CHPLDVersionReg      = 0x34;
   const csc::UINT32 CHSelftestReg        = 0x38;
   const csc::UINT32 KelvinSwitchReg      = 0x3c;
   const csc::UINT32 FsLinkReg            = 0x40;
   const csc::UINT32 StReg                = 0x44;
   const csc::UINT32 CalHiGuardReg        = 0x48;
   const csc::UINT32 SrReg                = 0x4c;
   const csc::UINT32 FsClampReg           = 0x50;
   const csc::UINT32 St2IntReg            = 0x54;
   const csc::UINT32 ReadAlarmReg         = 0x60;
   const csc::UINT32 ReadStoredAlarmReg   = 0x64;
   const csc::UINT32 SumAlarmEnableReg    = 0x68;
   const csc::UINT32 SumStoreEnableReg    = 0x6c;
   const csc::UINT32 StoreAlarmEnableReg  = 0x70;
   const csc::UINT32 ClearAlarmsReg       = 0x74;
   const csc::UINT32 IRangeReg            = 0x80;
   const csc::UINT32 IRangeValues[] = {0x0004, 0x0008, 0x0020, 0x0040, 0x0080, 0x0100, 0x0100};
   const csc::UINT32 VRangeReg            = 0x84;
   const csc::UINT32 VRangeValues[] = {0x0, 0x0002, 0x0004, 0x0008};
   const csc::UINT32 HoldReg              = 0x88;
   const csc::UINT32 ModulationModeReg    = 0x8c;
   const csc::UINT32 PowerSupplyReg       = 0x90;
   const csc::UINT32 KelvinReadReg        = 0x94;
   const csc::UINT32 CompReadReg          = 0x98;
   const csc::UINT32 KelvinLatchReg       = 0x9c;


   const csc::UINT32 SourceValueDACReg    = 0xa0;
   const csc::UINT32 ClampPosDACReg       = 0xa4;
   const csc::UINT32 ClampNegDACReg       = 0xa8;


   //const csc::UINT32 ADDataBeforeCalReg   = 0xf4;
   //const csc::UINT32 ADDataAfterCalReg    = 0xf8;
   //const csc::UINT32 TestPinSelReg        = 0xfc;


  // const csc::UINT32 ExtTrigValues[]      = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
  //                                           0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d,
  //                                           0x0e, 0x0f};
   // new values with board version 4
   const csc::UINT32 ExtTrigValues[]      = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
                                             0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d,
                                             0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x14,
                                             0x15, 0x16, 0x17};
   
   const csc::UINT32 ExtSelectOffset      = 0x00;
   const csc::UINT32 SelectOffset         = 0x04;
                                            // DNC   On    Off   Ext   Timer ~Ext ~Timer
   const csc::UINT32 SelectValues[]       = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 SelectValuesOld[]    = {0x00, 0x01, 0x00, 0x03, 0x02};  // old (pre V4) layout
   const csc::UINT32 TimerInOffset        = 0x08;
   const csc::UINT32 TimerPulseLowOffset  = 0x0c;
   const csc::UINT32 TimerPulseHighOffset = 0x10;
   const csc::UINT32 TimerDelayLowOffset  = 0x14;
   const csc::UINT32 TimerDelayHighOffset = 0x18;
   const csc::UINT32 TimerPolarityOffset  = 0x1c;
   
      
   const csc::UINT32 SgtBase              = 0x100;
   const csc::UINT32 SgtExtSelectReg      = 0x100;
   const csc::UINT32 SgtSelectReg         = 0x104;
                                          // DNC   On    Off   Ext   Timer ~Ext ~Timer
   const csc::UINT32 SgtSelectValues[]    = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
 //const csc::UINT32 SgtSelectValues[]    = {0x00, 0x01, 0x00, 0x03, 0x02};  // old (pre V4) layout
   const csc::UINT32 SgtTimerInReg        = 0x108;
   const csc::UINT32 TimerSgtPulseLowReg  = 0x10c;
   const csc::UINT32 TimerSgtPulseHighReg = 0x110;
   const csc::UINT32 TimerSgtDelayLowReg  = 0x114;
   const csc::UINT32 TimerSgtDelayHighReg = 0x118;
   const csc::UINT32 SgtPolarityReg       = 0x11c;
   const csc::UINT32 SoftTriggerReg       = 0x200;
   const csc::UINT32 SoftTriggerStopReg   = 0x204;
   const csc::UINT32 TimerStatusReg       = 0x20c;

   const csc::UINT32 CgtBase              = 0x120;
   const csc::UINT32 CgtExtSelectReg      = 0x120;
   const csc::UINT32 CgtSelectReg         = 0x124;
   const csc::UINT32 CgtSelectValues[]    = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 CgtTimerInReg        = 0x128;
   const csc::UINT32 TimerCgtPulseLowReg  = 0x12c;
   const csc::UINT32 TimerCgtPulseHighReg = 0x130;
   const csc::UINT32 TimerCgtDelayLowReg  = 0x134;
   const csc::UINT32 TimerCgtDelayHighReg = 0x138;
   const csc::UINT32 CgtPolarityReg       = 0x13c;

   const csc::UINT32 MgtBase              = 0x140;
   const csc::UINT32 MgtExtSelectReg      = 0x140;
   const csc::UINT32 MgtSelectReg         = 0x144;
   const csc::UINT32 MgtSelectValues[]    = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 MgtTimerInReg        = 0x148;
   const csc::UINT32 TimerMgtPulseLowReg  = 0x14c;
   const csc::UINT32 TimerMgtPulseHighReg = 0x150;
   const csc::UINT32 TimerMgtDelayLowReg  = 0x154;
   const csc::UINT32 TimerMgtDelayHighReg = 0x158;
   const csc::UINT32 MgtPolarityReg       = 0x15c;

   const csc::UINT32 OgtLBase             = 0x160;
   const csc::UINT32 OgtLExtSelectReg     = 0x160;
   const csc::UINT32 OgtLSelectReg        = 0x164;
   const csc::UINT32 OgtLSelectValues[]   = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 OgtLTimerInReg       = 0x168;
   const csc::UINT32 TimerOgtLPulseLowReg = 0x16c;
   const csc::UINT32 TimerOgtLPulseHighReg= 0x170;
   const csc::UINT32 TimerOgtLDelayLowReg = 0x174;
   const csc::UINT32 TimerOgtLDelayHighReg= 0x178;
   const csc::UINT32 OgtLPolarityReg      = 0x17c;
   const csc::UINT32 OgtSelftestReg       = 0x208;

   const csc::UINT32 OgtHBase             = 0x180;
   const csc::UINT32 OgtHExtSelectReg     = 0x180;
   const csc::UINT32 OgtHSelectReg        = 0x184;
   const csc::UINT32 OgtHSelectValues[]   = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 OgtHTimerInReg       = 0x188;
   const csc::UINT32 TimerOgtHPulseLowReg = 0x18c;
   const csc::UINT32 TimerOgtHPulseHighReg= 0x190;
   const csc::UINT32 TimerOgtHDelayLowReg = 0x194;
   const csc::UINT32 TimerOgtHDelayHighReg= 0x198;
   const csc::UINT32 OgtHPolarityReg      = 0x19c;





   const csc::UINT32 TimerInReg           = 0x18;
   const csc::UINT32 TimerExternDelayReg  = 0x24;

   // calibration registers
   const csc::UINT32 CalSourceOffsetReg   = 0x30;
   const csc::UINT32 CalSourceGainReg     = 0x31;
   const csc::UINT32 CalPosClampOffsetReg = 0x32;
   const csc::UINT32 CalPosClampGainReg   = 0x33;
   const csc::UINT32 CalNegClampOffsetReg = 0x34;
   const csc::UINT32 CalNegClampGainReg   = 0x35;
   const csc::UINT32 CalVADCOffetReg      = 0x36;
   const csc::UINT32 CalVADCGainReg       = 0x37;
   const csc::UINT32 CalIADCOffsetReg     = 0x38;
   const csc::UINT32 CalIADCGainReg       = 0x39;
   const csc::UINT32 CalDDSOffsetReg      = 0x3a;
   const csc::UINT32 CalDDSGainReg        = 0x3b;
   const csc::UINT32 CalCurrentCMRRReg    = 0x3c;
   const csc::UINT32 CalVoltageCMRRReg    = 0x3d;

   // Measurement
   const csc::UINT32 MeasDataLowReg       = 0x300;
   const csc::UINT32 MeasDataHighReg      = 0x304;
   const csc::UINT32 ADCInSelectReg       = 0x308;
   const csc::UINT32 ADCInSelectValues[]  = {0x00, 0x01, 0x02, 0x03};
   const csc::UINT32 FilterSelectReg      = 0x30c;
   const csc::UINT32 NumSamplesReg        = 0x310;
   const csc::UINT32 DigitizerStatusReg   = 0x314;
   const csc::UINT32 MeasFrequLoReg       = 0x318;
   const csc::UINT32 MeasFrequHiReg       = 0x31c;
   const csc::UINT32 ActSamplesReg        = 0x320; // Actual number of samples, during measurement
   const csc::UINT32 ResetSampleAddrReg   = 0x324;
   const csc::UINT32 MeasRAMPosReg        = 0x328;
   const csc::UINT32 DigRAMPosReg         = 0x32c;
   const csc::UINT32 DiffVMRangeReg       = 0x340;
   const csc::UINT32 DiffVMRangeValues[]  = {0x3, 0x2, 0x1, 0x0};
   
   const csc::UINT32 MeasBase             = 0x360;
   const csc::UINT32 MeasExtSelectReg     = 0x360;
   const csc::UINT32 MeasTimerReg         = 0x368;
   const csc::UINT32 MeasDelayLowReg      = 0x374;
   const csc::UINT32 MeasDelayHighReg     = 0x378;
   
   // Sample mem no longer exists in this way with board
   // version 4 and newer, it is still used to support
   // older versions
   const csc::UINT32 SampleMemStart       = 0x4000;
   const csc::UINT32 SampleMemSize        = 2048;


   // Generator
   const csc::UINT32 GenModulationModeReg = 0x08c;
   const csc::UINT32 GenFreqLowReg        = 0x400;
   const csc::UINT32 GenFreqHighReg       = 0x404;
   const csc::UINT32 GenStartValueReg     = 0x408;
   const csc::UINT32 GenStopValueReg      = 0x40c;  // default=0xffff
   const csc::UINT32 GenAmplitudeReg      = 0x410;
   const csc::UINT32 GenInitialPosReg     = 0x414;
   const csc::UINT32 GenModeReg           = 0x418;
   const csc::UINT32 GenInclrementReg     = 0x41c;
   const csc::UINT32 GenLoopCntLowReg     = 0x420;
   const csc::UINT32 GenLoopCntHighReg    = 0x424;
  
   const csc::UINT32 GenBase              = 0x440;
   const csc::UINT32 GenExtSelectReg      = 0x440;
   const csc::UINT32 GenSelectReg         = 0x444;
   const csc::UINT32 GenSelectValues[]    = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 GenTimerInReg        = 0x448;
   const csc::UINT32 TimerGenPulseLowReg  = 0x44c;
   const csc::UINT32 TimerGenPulseHighReg = 0x450;
   const csc::UINT32 TimerGenDelayLowReg  = 0x454;
   const csc::UINT32 TimerGenDelayHighReg = 0x458;
   const csc::UINT32 GenPolarityReg       = 0x45c;
   
   const csc::UINT32 GenClkBase           = 0x460;
   const csc::UINT32 GenExtGenClkReg      = 0x460;
   const csc::UINT32 GenExtUpDnReg        = 0x480;

   
   // RAM Interface
   const csc::UINT32 RamAddrReg           = 0x4A0;
   const csc::UINT32 RamDataReg           = 0x4A4;
   const csc::UINT32 RamDataHighReg       = 0x4A8;
   const csc::UINT32 RamConfigurationReg  = 0x4Ac;
   enum RamTypes  {RTSample=0x00, RTMeas=0x01, RTGenerator=0x02, RTTMU=0x03};
   const csc::UINT32 RamGenAddrOffsReg    = 0x4B0;
   const csc::UINT32 RamTMUAddrOffsReg    = 0x4B4;
   

   // Comperator
   const csc::UINT32 CompV1DACReg         = 0x500;
   const csc::UINT32 CompV2DACReg         = 0x504;
   const csc::UINT32 CompI1DACReg         = 0x508;
   const csc::UINT32 CompI2DACReg         = 0x50c;


   const csc::UINT32 TmuStatusReg         = 0x600;
   const csc::UINT32 TmuSetupReg          = 0x600;
   const csc::UINT32 TmuStartStopSelReg   = 0x604;
   const csc::UINT32 TmuDataHighReg       = 0x608;
   const csc::UINT32 TmuDataLowReg        = 0x60c;
   
   const csc::UINT32 TmuBase              = 0x640;
   const csc::UINT32 TmuExtSelectReg      = 0x640;
   const csc::UINT32 TmuSelectReg         = 0x644;
   const csc::UINT32 TmuSelectValues[]    = {0x00, 0x01, 0x00, 0x04, 0x02, 0x05, 0x03};
   const csc::UINT32 TmuTimerInReg        = 0x648;
   const csc::UINT32 TimerTmuPulseLowReg  = 0x64c;
   const csc::UINT32 TimerTmuPulseHighReg = 0x650;
   const csc::UINT32 TimerTmuDelayLowReg  = 0x654;
   const csc::UINT32 TimerTmuDelayHighReg = 0x658;
   const csc::UINT32 TmuPolarityReg       = 0x65c;
   
   const csc::UINT32 ChannelLastReg       = 0x660;

   
   const csc::UINT32 TriggerDirReadReg    = 0xa00;
   const csc::UINT32 TriggerMuxBaseReg    = 0xa40; // - 0xa7c 16 registers
   
   // CalMaskBits
   // channels 0-15 are directly mapped to bits 0-15 so no constants are necessary
   const csc::UINT32 CalMaskCommon = 0x80000000;

   // calibration memory addresses
   const int CalRange2V    = 0;
   const int CalRange6V    = 1;
   //const int CalRange10V   = 1;
   const int CalRange20V   = 2;
   const int CalRange60V   = 3;
   const int CalRange300nA = 0;
   const int CalRange3uA   = 1;
   const int CalRange300uA = 2;
   const int CalRange30mA  = 3;
   const int CalRange300mA = 4;
   const int CalRange3mA   = 5;
   const int CalRangeDiff10V   = 0;
   const int CalRangeDiff2V    = 1;
   const int CalRangeDiff200mV = 2;
   const int CalRangeDiff20mV  = 3;

   // per channel cal data
   const csc::UINT32 ChannelCalDataBase   = 0x800;
   const csc::UINT32 ChannelCalDataSize   = 64; // 64 entries = 256 byte, 10 bit
                                                // per entry are used
   const csc::UINT32 ClampPOffset[]       = {0x800, 0x804, 0x808, 0x80c, 0x810, 0x814};
   const csc::UINT32 ClampNOffset[]       = {0x820, 0x824, 0x828, 0x82c, 0x830, 0x834};
   const csc::UINT32 ClampPGain[]         = {0x840, 0x844, 0x848, 0x84c, 0x850, 0x854};
   const csc::UINT32 ClampNGain[]         = {0x860, 0x864, 0x868, 0x86c, 0x870, 0x874};

   const csc::UINT32 ForceOffset[]        = {0x880, 0x884, 0x888, 0x88c};
   const csc::UINT32 ForceGain[]          = {0x890, 0x894, 0x898, 0x89c};
   const csc::UINT32 UMeasOffset[]        = {0x8a0, 0x8a4, 0x8a8, 0x8ac};
   const csc::UINT32 UMeasGain[]          = {0x8b0, 0x8b4, 0x8b8, 0x8bc};
   const csc::UINT32 IMeasOffset[]        = {0x8c0, 0x8c4, 0x8c8, 0x8cc, 0x8d0, 0x8d4};
   const csc::UINT32 IMeasGain[]          = {0x8e0, 0x8e4, 0x8e8, 0x8ec, 0x8f0, 0x8f4};

   // common cal data (in level shift)
   const csc::UINT32 CommonCalDataBase    = 0x900;
   const csc::UINT32 CommonCalDataSize    = 48;
   const csc::UINT32 CompV1Offset[]       = {0x900, 0x904, 0x908, 0x90c};
   const csc::UINT32 CompV2Offset[]       = {0x910, 0x914, 0x918, 0x91c};
   const csc::UINT32 CompI1Offset[]       = {0x920, 0x924, 0x928, 0x92c, 0x930, 0x934};
   const csc::UINT32 CompI2Offset[]       = {0x940, 0x944, 0x948, 0x94c, 0x950, 0x954};
   const csc::UINT32 CompV1Gain[]         = {0x960, 0x964, 0x968, 0x96c};
   const csc::UINT32 CompV2Gain[]         = {0x970, 0x974, 0x978, 0x97c};
   const csc::UINT32 CompI1Gain[]         = {0x980, 0x984, 0x988, 0x98c, 0x990, 0x994};
   const csc::UINT32 CompI2Gain[]         = {0x9a0, 0x9a4, 0x9a8, 0x9ac, 0x9b0, 0x9b4};

   const csc::UINT32 VDiffOffset[]        = {0x9c0, 0x9c4, 0x9c8, 0x9cc};
   const csc::UINT32 VDiffGain[]          = {0x9d0, 0x9d4, 0x9d8, 0x9dc};

   const csc::UINT32 VoltageCMRR          = 0x9e0; 
   const csc::UINT32 CurrentCMRR          = 0x9e4; 
   const csc::UINT32 DiffAmpCMRR          = 0x9e8;  // 100pV/V
   
   

   // You must also alter the valid address range in CSCVIS16CardImp::writeCalReg()
   // and CSCVIS16CardImp::readCalReg() if you add new entries here !!!
   
   
   enum CSCVIS16EepromData {EepromVersion, CalDateHigh, CalDateLow,
                    BoardVersionHigh, BoardVersionLow,
                    CalR1=BoardVersionLow+2, CalR2, CalR3, CalR4, CalR5,
                    CalR6, CalR7, CalR8, CalR9, CalR10, RefValue, EepromDataEnd};
}




#endif // __VIS16REFDEF_H__
