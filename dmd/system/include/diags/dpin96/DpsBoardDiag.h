#ifndef DpsBoardDiag_h
#define DpsBoardDiag_h

#define dpsCountPerBoard            16
#define dpsSerializerMappingConst   8

#if 0
const double OneBitResolution = 0.0008; // 8mV=6.6/(2^13)

// DPS MESSAGE OPCODES
const unsigned int dpsOnOpcode=0x1;
const unsigned int dpsIRangeOpcode=0x3;
const unsigned int dpsFilterSelectOpcode=0x4;
const unsigned int dpsMeasureSourceOpcode=0x5;
const unsigned int dpsSetVoltageOpcode=0x6;
const unsigned int dpsSetILimitOpcode=0x7;
const unsigned int dpsSetADCDelayOpcode=0x8;
const unsigned int dpsSetADCRateOpcode=0x9;
const unsigned int dpsSetADCCountOpcode=0xA;
const unsigned int dpsSelTrigSourceOpcode=0xB;
const unsigned int dpsSelTrigOutputOpcode=0xC;
const unsigned int dpsCmdSeqWrPterOpcode=0xD;
const unsigned int dpsCmdSeqReadPterOpcode=0xE;
const unsigned int dpsWrConfigOpcode=0xF;
const unsigned int dpsWaitOpcode=0x10;
const unsigned int dpsCalControlOpcode=0x11;
const unsigned int dpsCalDACTableWriteOpcode=0x1E;
const unsigned int dpsCalHiCurrentOpcode=0x12;
const unsigned int dpsCalLoCurrentOpcode=0x13;
const unsigned int dpsMiscOpcode=0x14;
const unsigned int dpsADCConvertOpcode=0x16;
const unsigned int dpsRunCmdSeqOpcode=0x15;
const unsigned int dpsSrcFlagOpcode=0x17;
const unsigned int dpsSinkFlagOpcode=0x18;
const unsigned int dpsSrcAndSinkFlagOpcode=0x19;
const unsigned int dpsSrcLatchOpcode=0x1A;
const unsigned int dpsSinkLatchOpcode=0x1B;
const unsigned int dpsSrcAndSinkLatchOpcode=0x1C;
const unsigned int dpsSetSiteOpcode=0x40;
const unsigned int dpsWriteStaticMemOpcode=0x41;
const unsigned int dpsWriteEEMemOpcode=0x42;
const unsigned int dpsSetTempDetectors=0x44;



/**************************************************************************************/
// DPS MESSAGE REGISTERS
// SECTION 2.1 : ADDRESS 0 - 99 : Correpsond to Xilinx1 : Run time bus registers
// connected to  PLX chip.
const unsigned int dpsRArrayRevReg=0x0;
const unsigned int dpsWRResetStatusReg=0x8; //7bits
const unsigned int dpsWRIICDataReg=0x10; //16bits
const unsigned int dpsRCmdWritePterReg=0x20; //18
const unsigned int dpsRReadPterReg=0x28; //18
const unsigned int dpsRTrigSrcOutputSelectReg=0x30; //3
const unsigned int dpsWRBusCheckReg=0x38; //32
const unsigned int dpsRSequencerReadBackReg=0x40; //32
const unsigned int dpsRLastCRCErrReg=0x48; //32?
const unsigned int dpsWRCurConfigReg=0x90; //30 3methods: Message, Register-Dir, and this
const unsigned int dpsRShadowReg=0x98; // 10bits
const unsigned int dpsWRCurrSiteEnableReg=0xA0; //30bits
const unsigned int dpsWRCurrElementReg=0xA8; //5 used only for reading shadow reg
const unsigned int dpsRMessageCountReg=0xB0; //12
const unsigned int dpsWRMessageStackReadPter=0xB8;
const unsigned int dpsADCWritePter=0xC0; //17bits
const unsigned int dpsRMemoryToBusPterReadBackReg=0xC8;//18
const unsigned int dpsRLastGrpIndexReg=0xD0; //12
const unsigned int dpsRGroupCacheReg=0xD8; //30
const unsigned int dpsWRMasterStatusReg=0x50; //16
const unsigned int dpsWRMasterHostDataBaseAddressReg=0x58; //16
const unsigned int dpsWHostDataSize=0x60; //15
const unsigned int dpsWRMasterHostMessageBaseHighReg=0x68; //16
const unsigned int dpsWMasterHostMessageBaseLowReg=0x70; //32
const unsigned int dpsWMasterCtrlReg=0x78;//10
const unsigned int dpsRMasterSequenStateReadBackReg=0x80; //32
const unsigned int dpsWRSystemSupplyTempReg=0xF8; //22
const unsigned int dpsWCmdWriteSerializer=0x100; //to 1f8
const unsigned int dpsWCmdReadSerializer=0x200; // to 2f8
const unsigned int dpsRCmdReadResultSerializer=0x300; //to 3f8

// Memory
const unsigned int dpsWREeprom=0x4000; //to 7fffe by 16
const unsigned int dpsWRStaticMemADC=0x100000; //to 17fffc by 16
const unsigned int dpsWRStaticMemGrpMem=0x180000; //to 181ffc by 16
const unsigned int dpsWRStaticMemSiteMem=0x184000; //to 1847fc by 16
const unsigned int dpsWRStaticMemCmdSeqMem=0x1C0000; //to 1ffffc by 16


// SECTION 2.2 : ADDRESS 1000 - 1999 : Correpsond to Xilinx1 : REally an intermediate
// stage to the serializer.
const unsigned int  dpsResetAndStatus=0x8;
const unsigned int  dpsOnReg=0x1008;
const unsigned int  dpsIRangeReg=0x1018;
const unsigned int  dpsFilterSelectReg=0x1020;
const unsigned int  dpsMeasureSourceReg=0x1028;
const unsigned int  dpsSetVoltageReg=0x1030;
const unsigned int  dpsSetILimitReg=0x1038;
const unsigned int  dpsSetADCDelayReg=0x1040;
const unsigned int  dpsSetADCRateReg=0x1048;
const unsigned int  dpsSetADCCountReg=0x1050;
const unsigned int  dpsSelTrigSourceReg=0x1058;
const unsigned int  dpsSelTrigOutputReg=0x1060;
const unsigned int  dpsCmdSeqWrPterReg=0x1068;
const unsigned int  dpsCmdSeqReadPterReg=0x1070;
const unsigned int  dpsWrCofigReg=0x1078;
const unsigned int  dpsWaitReg=0x1080;
const unsigned int  dpsCalControlReg=0x1088;
const unsigned int  dpsCalDACTableWriteReg=0x10F0;
const unsigned int  dpsCalHiCurrentReg=0x1090;
const unsigned int  dpsCalLoCurrentReg=0x1098;
const unsigned int  dpsMiscReg=0x10A0;
const unsigned int  dpsADCConvertReg=0x10B0;
const unsigned int  dpsSrcFlagReg=0x1100;
const unsigned int  dpsSinkFlagReg=0x1108;
const unsigned int  dpsSrcAndSinkFlagReg=0x1110;
const unsigned int  dpsSrcLatchReg=0x1118;
const unsigned int  dpsSinkLatchReg=0x1120;
const unsigned int  dpsSrcAndSinkLatchReg=0x1128;



// SECTION 3.1 : ADDRESS 0x0 - 0x1A : Correspond to Command Serializer
// Write/Read/Read Result.
const unsigned int dpsWVIRegisterDac=0x1;
const unsigned int dpsWGeneralCtrlReg=0x2;
const unsigned int dpsWRLoadCalCtrlReg=0x12;
const unsigned int dpsWRMiscControlReg=0x17;


#endif  // 0

#endif
