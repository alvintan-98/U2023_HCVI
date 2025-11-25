//-----------------------------------------------------------------------------
// viHSI2xPpmuHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the hsi2x_ppmu driver.
// Requires a tester with at least 1 HSI2x board, in order to pass.
// 
// This is a 3 site program.
//
//   Pins                                 Unison Channels          
//                                        site1    site2    site3
//   --------------------------------------------------------------------------------
//   port1_T1p                            TX_1_P,  TX_7_P,  TX_10_P
//   port1_T1n                            TX_1_N,  TX_7_N,  TX_10_N
//   port1_R1p                            RX_1_P,  RX_7_P,  RX_10_P
//   port1_R1n                            RX_1_N,  RX_7_N,  RX_10_N
//
//   port1_T2p                            TX_2_P,  TX_8_P,  TX_12_P
//   port1_T2n                            TX_2_N,  TX_8_N,  TX_12_N
//   port1_R2p                            RX_2_P,  RX_8_P,  RX_12_P
//   port1_R2n                            RX_2_N,  RX_8_N,  RX_12_N
//
//   port1_T3p                            TX_3_P,  TX_9_P,  TX_14_P
//   port1_T3n                            TX_3_N,  TX_9_N,  TX_14_N
//   port1_R3p                            RX_3_P,  RX_9_P,  RX_14_P
//   port1_R3n                            RX_3_N,  RX_9_N,  RX_14_N
//
//   port2_T1p                            TX_17_P, TX_15_P, TX_31_P
//   port2_T1n                            TX_17_N, TX_15_N, TX_31_N
//   port2_R1p                            RX_17_P, RX_15_P, RX_31_P
//   port2_R1n                            RX_17_N, RX_15_N, RX_31_N
//
//   port2_T2p                            TX_18_P, TX_24_P, TX_28_P
//   port2_T2n                            TX_18_N, TX_24_N, TX_28_N
//   port2_R2p                            RX_18_P, RX_24_P, RX_28_P
//   port2_R2n                            RX_18_N, RX_24_N, RX_28_N
//
//   port2_T3p                            TX_20_P, TX_25_P, TX_29_P
//   port2_T3n                            TX_20_N, TX_25_N, TX_29_N
//   port2_R3p                            RX_20_P, RX_25_P, RX_29_P
//   port2_R3n                            RX_20_N, RX_25_N, RX_29_N
//
//   PinGroups         Pins/PinGroups
//   --------------------------------------------------------------------------------
//   TXp               "port1_T1p+port1_T2p+port1_T3p+port2_T1p+port2_T2p+port2_T3p"
//   TXn               "port1_T1n+port1_T2n+port1_T3n+port2_T1n+port2_T2n+port2_T3n"
//   RXp               "port1_R1p+port1_R2p+port1_R3p+port2_R1p+port2_R2p+port2_R3p"
//   RXn               "port1_R1n+port1_R2n+port1_R3n+port2_R1n+port2_R2n+port2_R3n"
//   AllPins           "TXp+TXn+RXp+RXn"
// 
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include "include/dev/UTLDelayManager.h"

#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>

#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"            // register definitions.
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument

#include "../hsi2x_ppmu.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

#define ENABLE_Config                           1
#define ENABLE_Connect                          1
#define ENABLE_Force                            1
#define ENABLE_ForceNearZeroAmp                 1
#define ENABLE_PERPIN_FVMV                      1
#define ENABLE_VM                               1
#define ENABLE_IFRangeIMRangeIClampDependency   1
#define ENABLE_CurrentClamps                    1
#define ENABLE_VoltageClamps                    1
#define ENABLE_FVMV_FIMI                        1
#define ENABLE_FVMI_FIMV                        1
#define ENABLE_MSITE_FIMV                       1
#define ENABLE_MSITE_FVMI                       1
#define ENABLE_FVMV_DC                          1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  enum { loopSize = 4, rangeSize = 5 };
  double const hwReadPct(0.15);

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_PERPIN_FVMV = 0x0001, // dec = 1 
    DBG_VM          = 0x0002, // dec = 2 
    DBG_ICLAMP      = 0x0004, // dec = 4
    DBG_VCLAMP      = 0x0008, // dec = 8
    DBG_FVMV_FIMI   = 0x0010, // dec = 16
    DBG_FVMI_FIMV   = 0x0020, // dec = 32
    DBG_MSITE_FIMV  = 0x0040, // dec = 64
    DBG_MSITE_FVMI  = 0x0080, // dec = 128
    DBG_DC          = 0x0100, // dec = 256
    DBG_IFR_IMR_IC  = 0x0200, // dec = 512
    DBG_ALL         = DBG_PERPIN_FVMV | // dec = 1023
                      DBG_VM          | 
                      DBG_ICLAMP      |
                      DBG_VCLAMP      |
                      DBG_FVMV_FIMI   |
                      DBG_FVMI_FIMV   |
                      DBG_MSITE_FIMV  |
                      DBG_MSITE_FVMI  |
                      DBG_DC                                    |
                      DBG_IFR_IMR_IC
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  const int PMU_CHANNEL_MAP [] = {
  //PMUs  Ch0  Ch1 Ch2  Ch3 Ch4  Ch5 Ch6  Ch7 Ch8  Ch9 Ch10 Ch11
  /*P0*/   0,  64,  1,  65,  2,  66,  3,  67,  4,  68,   5,  69,
  /*P1*/   6,  70,  7,  71,  8,  72,  9,  73, 10,  74,  11,  75,
  /*P2*/  12,  76, 13,  77, 14,  78, 15,  79, 16,  80,  17,  81,
  /*P3*/  18,  82, 19,  83, 20,  84, 21,  85, 22,  86,  23,  87,
  /*P4*/  24,  88, 25,  89, 26,  90, 27,  91, 28,  92,  29,  93,
  /*P5*/  30,  94, 31,  95, -1,  -1, -1,  -1, -1,  -1,  -1,  -1,    //This PMU chip only uses 4 channels
  /*P6*/  32,  96, 33,  97, 34,  98, 37, 101, 38, 102,  39, 103,
  /*P7*/  40, 104, 41, 105, 42, 106, 43, 107, 45, 109,  46, 110,
  /*P8*/  48, 112, 49, 113, 51, 115, 52, 116, 54, 118,  55, 119,
  /*P9*/  56, 120, 57, 121, 58, 122, 59, 123, 60, 124,  62, 126
  };

  //This function takes the passed channel and returns a channel number relative on the PMU Chip ( 0-11)
  int getPpmuChan(int channel)
  {
    if( 127 < channel || channel < 0)
      std::cout << "channel number " << channel << " not valid " << std::endl;
    
    int modChan = channel%64;
    int pmuPort = 0;

    if( 0 <= modChan && modChan < 32 )
      pmuPort = modChan/6;
    else
      pmuPort = modChan/8 + 2;

    const int offset = Helios::MAX_DUTCHANNELS_PER_PORT*pmuPort;

    for(int chanIdx = 0; chanIdx < Helios::MAX_DUTCHANNELS_PER_PORT ; chanIdx++)
    {
      if (channel == PMU_CHANNEL_MAP[chanIdx + offset])
        return chanIdx;
    }
    
    //chanel not found
    return -1;
  }

  void dbgDump(const PinML & pins)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const chan((pinItr->GetTesterBusResourceItem()).getInstrRelativeId());
      unsigned int const pmuChan(getPpmuChan(chan));
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const dutCon(reg.read(DUT_CONNECT));
      unsigned const dbgDutCon(reg.read(DBG_DUT_CONNECT));
      std::cout << "pin=" << (*pinItr).GetResourceName() << ", chan=" << chan;
      if ((dutCon & DUT_CONNECT_DRV_CON) == DUT_CONNECT_DRV_CON)
        std::cout << "  Con Drv=On";
      else
        std::cout << "  Con Drv=Off";

      if ((dutCon & DUT_CONNECT_VCOM_MODE) == DUT_CONNECT_VCOM_MODE)
        std::cout << "  Con Vcom=On";
      else
        std::cout << "  Con Vcom=Off";

      unsigned const pmuDutCon((dutCon & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);
      if (pmuDutCon != 0) {
        if (pmuDutCon == 1)
          std::cout << "  Pmu=Vm";
        else if (pmuDutCon == 2)
          std::cout << "  Pmu=Local";
        else if (pmuDutCon == 3)
          std::cout << "  Pmu=Remote";
      } else {
        std::cout << "  Pmu=Off";
      }
       
      if ((dutCon & DUT_CONNECT_DUT_SAFE) == DUT_CONNECT_DUT_SAFE)
        std::cout << "  Con DutSafe=On";
      else
        std::cout << "  Con DutSafe=Off";
      if ((dbgDutCon & DBG_DUT_CONNECT_DUT_SAFE) == DBG_DUT_CONNECT_DUT_SAFE)
        std::cout << "  DbgCon DutSafe=On";
      else
        std::cout << "  DbgCon DutSafe=Off";
      std::cout << std::endl;

      unsigned pmuCfg(reg.read(PMU_CFG));
      unsigned chPmuCtl(reg.read(PE_CH_PMU_CTL));
      unsigned dutConnect((reg.read(DUT_CONNECT) & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);

      // Connect
      std::cout << "  Connect: ";
      if (dutConnect == 0)
        std::cout << "Disconnect";
      else if (dutConnect == 1) 
        std::cout << "VM";
      else if (dutConnect == 2)
        std::cout << "LOCAL";
      else if (dutConnect == 3) 
        std::cout << "REMOTE";
      else
        std::cout << "Disconnect";
      std::cout << std::endl;

      // Clamp
      if (pmuCfg & PMU_CFG_FVFI) { // force current, vclamp
        int const hwVal(reg.read(PMU_VC_REF));
        double const vClampVch(convertSignInt2Double(
          (hwVal & PMU_VC_REF_VCH) >> PMU_VC_REF_VCH_OFFSET,
          PMU_VC_REF_VCH_LSB,
          PMU_VC_REF_VCH >> PMU_VC_REF_VCH_OFFSET));
        double const vClampVcl(convertSignInt2Double(
          (hwVal & PMU_VC_REF_VCL) >> PMU_VC_REF_VCL_OFFSET,
          PMU_VC_REF_VCL_LSB,
          PMU_VC_REF_VCL >> PMU_VC_REF_VCL_OFFSET));
        std::cout << "  ClampHi: ";
	std::cout << vClampVch << " V";
        std::cout << "  ClampLo: ";
	std::cout << vClampVcl << " V";
      } else { // force voltage, iclamp
        double const imRange(getIMeasRange((reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_IM) >> PE_CH_ANALOG_CTL_IM_OFFSET));
        double iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
        std::cout << "  Clamp: ";
        std::cout << iClamp << " A";
      }
      std::cout << ", ";
      unsigned int pmuFv((chPmuCtl & PE_CH_PMU_CTL_SEL_PMU_FV) >> PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET);
      if (pmuFv == 0)
        std::cout << "PMU FV: F-Gnd";
      else if (pmuFv == 1)
        std::cout << "PMU FV: F0";
      else if (pmuFv == 2)
        std::cout << "PMU FV: F1";
      else if (pmuFv == 3)
        std::cout << "PMU FV: CV";
      else if (pmuFv == 4)
        std::cout << "PMU FV: Sense";
      else if (pmuFv == 5)
        std::cout << "PMU FV: Clamp-N";
      else if (pmuFv == 6)
        std::cout << "PMU FV: Clamp-P";
      else if (pmuFv == 7)
        std::cout << "PMU FV: AN_IN";
      std::cout << ", ";
      unsigned int iclSink((chPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) >> PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET);
      if (iclSink == 0)
        std::cout << "ICL SINK: Clamp-N";
      else if (iclSink == 1)
        std::cout << "ICL SINK: F2";
      else if (iclSink == 2)
        std::cout << "ICL SINK: FI-Zero";
      else if (iclSink == 3) 
        std::cout << "ICL SINK: VEE";
      std::cout << ", ";
      unsigned int iclSource((chPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) >> PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET);
      if (iclSource == 0)
        std::cout << "ICL SOURCE: Clamp-P";
      else if (iclSource == 1)
        std::cout << "ICL SOURCE: CV(F2)";
      else if (iclSource == 2)
        std::cout << "ICL SOURCE: FI-Zero (Clamp=0)";
      else if (iclSource == 3) 
        std::cout << "ICL SOURCE: VCC (Clamp off)";
      std::cout << std::endl;

      // Force 
      std::cout << "  Force: ";
      if (pmuCfg & PMU_CFG_FVFI) { // force current
        double iRange(getIForceRange(reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_SEL_MI_0_4));
        double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
        double iForce(convertSignInt2Double(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL));
        std::cout << iForce << " A";
      } else { // force voltage
        double vForce(convertSignInt2Double(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
        std::cout << vForce << " V";
      }
      std::cout << std::endl;

      // Measure 
      std::cout << "  Measure: ";
      if (pmuCfg & PMU_CFG_MVMI) {
        unsigned int iRangeSel((reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_IM) >> PE_CH_ANALOG_CTL_IM_OFFSET);
        std::cout << "IRange=" << getIMeasRange(iRangeSel);
      } else {
        std::cout << "VRange=" << DEFAULT_VMEAS_RANGE;
      }
      std::cout << ", ";
      unsigned int measSamples(((reg.read(ADC_CSR) & ADC_CSR_SMPL) >> ADC_CSR_SMPL_OFFSET) + DEFAULT_MEASURE_SAMPLES);
      std::cout << "MeasSamples=" << measSamples;
      std::cout << ", ";
      unsigned int const cenMonCtl(reg.read(PE_CEN_MON_CTL));
      if (cenMonCtl & PE_CEN_MON_CTL_AUX_MON_OE)
        std::cout << "AuxMonOe=Active";
      else
        std::cout << "AuxMonOe=HiZ";
      std::cout << ", ";
      unsigned int chMonCtl(reg.read(PE_CH_MON_CTL));
      unsigned int chAuxMonCtlN((chMonCtl & PE_CH_MON_CTL_SEL_AUX_MON_N) >> PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);
      unsigned int chAuxMonCtlP((chMonCtl & PE_CH_MON_CTL_SEL_AUX_MON_P) >> PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET);
      if (chAuxMonCtlN == 0)
        std::cout << "AuxMonN=DG";
      else if (chAuxMonCtlN == 1)
        std::cout << "AuxMonN=An-V-Ref";
      else if (chAuxMonCtlN == 2)
        std::cout << "AuxMonN=An-V-Ref";
      else if (chAuxMonCtlN == 3)
        std::cout << "AuxMonN=MI-0-04-Raw-N";
      else if (chAuxMonCtlN == 4)
        std::cout << "AuxMonN=S-Gnd";
      else if (chAuxMonCtlN == 5)
        std::cout << "AuxMonN=F-Gnd";
      else if (chAuxMonCtlN == 6)
        std::cout << "AuxMonN=Int-ES";
      else if (chAuxMonCtlN == 7)
        std::cout << "AuxMonN=Ref-Gnd";

      std::cout << ", ";
      if (chAuxMonCtlP == 0)
        std::cout << "AuxMonP=Sense";
      else if (chAuxMonCtlP == 1)
        std::cout << "AuxMonP=MI4";
      else if (chAuxMonCtlP == 2)
        std::cout << "AuxMonP=MI-0-4";
      else if (chAuxMonCtlP == 3)
        std::cout << "AuxMonP=MI-0-4-Raw-P";
      else if (chAuxMonCtlP == 4)
        std::cout << "AuxMonP=N/A";
      else if (chAuxMonCtlP == 5)
        std::cout << "AuxMonP=N/A";
      else if (chAuxMonCtlP == 6)
        std::cout << "AuxMonP=Int-EF";
      else if (chAuxMonCtlP == 7)
        std::cout << "AuxMonP=An-Diag";

      std::cout << ", ";
      unsigned int chMonCtlN((chMonCtl & PE_CH_MON_CTL_SEL_MON_N) >> PE_CH_MON_CTL_SEL_MON_N_OFFSET);
      unsigned int chMonCtlP((chMonCtl & PE_CH_MON_CTL_SEL_MON_P) >> PE_CH_MON_CTL_SEL_MON_P_OFFSET);
      if (chMonCtlN == 0)
        std::cout << "MonN=DG";
      else if (chMonCtlN == 1)
        std::cout << "MonN=An-V-Ref";
      else if (chMonCtlN == 2)
        std::cout << "MonN=An-V-Ref";
      else if (chMonCtlN == 3)
        std::cout << "MonN=MI-0-04-Raw-N";
      else if (chMonCtlN == 4)
        std::cout << "MonN=S-Gnd";
      else if (chMonCtlN == 5)
        std::cout << "MonN=F-Gnd";
      else if (chMonCtlN == 6)
        std::cout << "MonN=Int-ES";
      else if (chMonCtlN == 7)
        std::cout << "MonN=Ref-Gnd";

      std::cout << ", ";
      if (chMonCtlP == 0)
        std::cout << "MonP=Sense";
      else if (chMonCtlP == 1)
        std::cout << "MonP=MI4";
      else if (chMonCtlP == 2)
        std::cout << "MonP=MI-0-4";
      else if (chMonCtlP == 3)
        std::cout << "MonP=MI-0-4-Raw-P";
      else if (chMonCtlP == 4)
        std::cout << "MonP=N/A";
      else if (chMonCtlP == 5)
        std::cout << "MonP=N/A";
      else if (chMonCtlP == 6)
        std::cout << "MonP=Int-EF";
      else if (chMonCtlP == 7)
        std::cout << "MonP=An-Diag";
      std::cout << std::endl;

      unsigned int const fvCorVal(reg.read(PMU_FV_COR) & PMU_FV_COR_VAL);
      double const fvCorDbl(convertSignInt2Double(fvCorVal, PMU_FV_REF_VAL_LSB, PMU_FV_COR_VAL));
      unsigned int const fiCorVal(reg.read(PMU_FI_COR) & PMU_FI_COR_VAL);
      unsigned int const vcCorVal(reg.read(PMU_VC_COR) & PMU_VC_COR_VAL);
      unsigned int const icCorVal(reg.read(PMU_IC_COR) & PMU_IC_COR_VAL);
      std::cout << "  Spi: ";
      std::cout << "fvCorDbl=" << fvCorDbl;
      std::cout << std::hex;

      std::cout << ", FvCor=0x" << fvCorVal;
      unsigned int const spiFvCmd(0x0E000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiFvCmd);
      unsigned int const fvVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", fv=0x" << fvVal;

      std::cout << ", VcCor=0x" << vcCorVal;
      unsigned int const spiVcCmd(0x0F000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiVcCmd);
      unsigned int const vcVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", vc=0x" << vcVal;

      std::cout << ", FiCor=0x" << fiCorVal;
      unsigned int const spiFiCmd(0x10000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiFiCmd);
      unsigned int const fiVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", fi=0x" << fiVal;

      std::cout << ", IcCor=0x" << icCorVal;
      unsigned int const spiIcCmd(0x11000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiIcCmd);
      unsigned int const icVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", ic=0x" << icVal;

      unsigned int const spiAnaCmd(0x01000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiAnaCmd);
      unsigned int const anaVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", ana=0x" << anaVal;

      unsigned int const spiPmuCmd(0x02000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiPmuCmd);
      unsigned int const pmuVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", pmu=0x" << pmuVal;

      unsigned int const spiMonCmd(0x03000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiMonCmd);
      unsigned int const monVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", mon=0x" << monVal;

      unsigned int const spiAuxMonCmd(0x16000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiAuxMonCmd);
      unsigned int const auxMonVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", auxMon=0x" << auxMonVal;

      unsigned int const spiDiagCmd(0x17000 | (1 << (pmuChan % 12)));
      reg.write(DBG_PE_SPI_CMD, spiDiagCmd);
      unsigned int const diagVal(reg.read(DBG_PE_SPI_DATA));
      std::cout << ", diag=0x" << diagVal;

      std::cout << std::dec;
      std::cout << std::endl;
    }
  }

  bool dbgPrintResults(
    PinML const & pins,
    FloatM1D const & results,
    UTL::VI_MEASURE_TYPE measType,
    FloatM1D expects,
    FloatM1D resolutions,
    int dbgBits)
  {
    bool anyFail(false);
    if (getDebugBits() & dbgBits) {
      std::string const unitStr(measType == VI_MEASURE_V ? " V" : " A");
      utl_IPinML ipins = UTL_GetInternalPinML(pins);
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter resultItr(results, pinItr);
      utl_IRFloatM1DIter expectItr(expects, pinItr);
      utl_IRFloatM1DIter resoluItr(resolutions, pinItr);
      for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
        double const meas(*resultItr);
        double const expect(*expectItr);
        double const res(*resoluItr);
        double const loLimit(expect - res);
        double const hiLimit(expect + res);
        bool const failStatus(meas > hiLimit || meas < loLimit);
        if (failStatus)
          anyFail = true;
        std::string const statusStr(failStatus ? " Fail" : " Pass");
        int const inst((*pinItr).GetInstance());
        std::cout << "inst=" << inst
          << " pin=" << (*pinItr).GetResourceName()
          << " site=" << (*pinItr).GetSite()
          << " expect=" << expect
          << " reso=" << res
          << " loLimit=" << loLimit
          << " meas=" << (*resultItr)
          << " hiLimit=" << hiLimit
          << unitStr 
          << statusStr
          << std::endl;
        if (failStatus)
          Breakpoint("FailMeasure");
      }
    }
    return anyFail;
  }

  void setVoltage(
    PinML const & pins,
    int numOfPins,
    const double vForces[],
    FloatM1D & vExpectM1D,
    FloatM1D & vfResoM1D)
  {
    utl_IPinMLIter ipinItr;
    int pinIdx(0);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IRWFloatM1DIter vExpectItr(vExpectM1D, ipinItr);
    utl_IRWFloatM1DIter vfResoItr(vfResoM1D, ipinItr);
    iPins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numOfPins; ++ipinItr, ++pinIdx) {
      *vExpectItr = isSim() ? 0.0 : vForces[pinIdx];
      *vfResoItr = fabs(*vExpectItr) * hwReadPct;
#if 0
      std::cout << "site=" << ipinItr->GetSite()
        << ", forcePin=" << (*ipinItr).GetResourceName()
        << ", irsrc=" << (*ipinItr).GetTesterBusResourceItem()
        << ", vForce=" << (*vExpectItr) << std::endl;
#endif
      const Core::Resource &rsrc(ipinItr->GetTesterBusResourceItem());
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());

      unsigned int iClampHwVal(convertFromIC(MAX_ICLAMP, ICLAMP_LSB, PMU_IC_REF_VAL));
      reg.write(PMU_IC_REF, iClampHwVal);

      unsigned int vForceHwVal(convertDouble2Int(*vExpectItr, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
      reg.write(PMU_FV_REF, vForceHwVal);
      reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
    }
  }

  void readPmuConnect(const PinML & pins, VIConnectPathM1D & connectPathM1D, VIConnectModeM1D & connectModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
    utl_IRWEnumM1DIter connectModeM1DItr(connectModeM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const dutCon((reg.read(DUT_CONNECT) & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);
      *connectModeM1DItr = VI_MODE_LOCAL; // default to local in case of the path is disconnted
      if (dutCon != 0) {
        *connectPathM1DItr = VI_TO_DUT;
        if (dutCon == 1)
          *connectModeM1DItr = VI_MODE_VM;
        else if (dutCon == 2)
          *connectModeM1DItr = VI_MODE_LOCAL;
        else if (dutCon == 3)
          *connectModeM1DItr = VI_MODE_REMOTE;
      } else {
        *connectPathM1DItr = VI_DISCONNECTED;
      }
    }
  }

  void readPmuVForce(
    const PinML & pins,
    FloatM1D & forceM1D,
    FloatM1D & iClampM1D,
    BoolM1D & iSinkEnableM1D,
    BoolM1D & iSrcEnableM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    utl_IRWFloatM1DIter iClampM1DItr(iClampM1D, pinItr);
    utl_IRWBoolM1DIter iSinkEnableM1DItr(iSinkEnableM1D, pinItr);
    utl_IRWBoolM1DIter iSrcEnableM1DItr(iSrcEnableM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      *forceM1DItr = convertSignInt2Double(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL);
      *iClampM1DItr = (reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB;
      *iSinkEnableM1DItr = !((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK);
      *iSrcEnableM1DItr = !((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC);
    }
  }

  void readPmuVForce(const PinML & pins, FloatM1D & forceM1D, FloatM1D & iClampM1D)
  {
    int const numPins(pins.GetNumPins());
    BoolM1D iSinkEnableM1D(numPins);
    BoolM1D iSrcEnableM1D(numPins);

    readPmuVForce(
      pins,
      forceM1D,
      iClampM1D,
      iSinkEnableM1D,
      iSrcEnableM1D);
  }

  void readPmuIForce(
    const PinML & pins,
    FloatM1D & forceM1D,
    FloatM1D & rangeM1D,
    FloatM1D & vClampLoM1D,
    FloatM1D & vClampHiM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    utl_IRWFloatM1DIter rangeM1DItr(rangeM1D, pinItr);
    utl_IRWFloatM1DIter vClampLoM1DItr(vClampLoM1D, pinItr);
    utl_IRWFloatM1DIter vClampHiM1DItr(vClampHiM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      double iRange(getIForceRange(reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_SEL_MI_0_4));
      *rangeM1DItr = iRange;
      double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
      *forceM1DItr = convertSignInt2Double(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL);
      int const vClampVal(reg.read(PMU_VC_REF));
      *vClampHiM1DItr = convertSignInt2Double(
        (vClampVal & PMU_VC_REF_VCH) >> PMU_VC_REF_VCH_OFFSET,
        PMU_VC_REF_VCH_LSB,
        PMU_VC_REF_VCH >> PMU_VC_REF_VCH_OFFSET);
      *vClampLoM1DItr = convertSignInt2Double(
        (vClampVal & PMU_VC_REF_VCL) >> PMU_VC_REF_VCL_OFFSET,
        PMU_VC_REF_VCL_LSB,
        PMU_VC_REF_VCL >> PMU_VC_REF_VCL_OFFSET);
    }
  }

  void readPmuIrange(const PinML & pins, FloatM1D & frangeM1D, FloatM1D & mrangeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter frangeM1DItr(frangeM1D, pinItr);
    utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      int const hwVal(reg.read(PE_CH_ANALOG_CTL));
      double frange(getIForceRange((hwVal & PE_CH_ANALOG_CTL_SEL_MI_0_4) >> PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      *frangeM1DItr = frange;
      double mrange(getIMeasRange((hwVal & PE_CH_ANALOG_CTL_IM) >> PE_CH_ANALOG_CTL_IM_OFFSET));
      *mrangeM1DItr = mrange;
    }
  }
}

#if ENABLE_Config
// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  std::cout << "Running Config ..." << std::endl;

  // run both on simulator and tester
  // test using pinlist
  PinML pins("AllPins");

  VI.SetConfig(pins, MAX_VOLTAGE, MAX_IRANGE, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}
#endif

#if ENABLE_Connect
// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  std::cout << "Running Connect ..." << std::endl;

  // run both on simulator and tester
  // test using pinlist
  PinML pins("AllPins");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 4 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_LOCAL };
  VI_CONNECT_MODE expModes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_LOCAL };

  VI.Initialize(pins);

  const int numPins(pins.GetNumPins());
  VIConnectPathM1D connectPathM1D(numPins);
  VIConnectModeM1D connectModeM1D(numPins);
  readPmuConnect(pins, connectPathM1D, connectModeM1D);
  CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
  CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);

  FloatM1D iForceM1D(numPins);
  FloatM1D iRangeM1D(numPins);
  FloatM1D vClampLoM1D(numPins);
  FloatM1D vClampHiM1D(numPins);
  readPmuIForce(pins, iForceM1D, iRangeM1D, vClampLoM1D, vClampHiM1D);
  double const ifReso(fabs(DEFAULT_IRANGE) * hwReadPct);
  CHECK_CLOSE(DEFAULT_CURRENT, iForceM1D, ifReso);
  CHECK_CLOSE(DEFAULT_IRANGE, iRangeM1D, DEFAULT_IRANGE * hwReadPct);
  double const vcLoReso(fabs(MIN_VCLAMP) * hwReadPct);
  CHECK_CLOSE(DEFAULT_MIN_VCLAMP, vClampLoM1D, vcLoReso);
  double const vcHiReso(fabs(MAX_VCLAMP) * hwReadPct);
  CHECK_CLOSE(DEFAULT_MAX_VCLAMP, vClampHiM1D, vcHiReso);

  FloatM1D vForceM1D(numPins);
  FloatM1D iClampM1D(numPins);
  readPmuVForce(pins, vForceM1D, iClampM1D);
  double const vfReso(fabs(DEFAULT_VFORCE_RANGE) * hwReadPct);
  CHECK_CLOSE(DEFAULT_VOLTAGE, vForceM1D, vfReso);
  double const icReso(fabs(DEFAULT_ICLAMP) * hwReadPct);
  CHECK_CLOSE(DEFAULT_ICLAMP, iClampM1D, icReso);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      Breakpoint("Before_Connect");
      VI.Connect(pins, paths[pdx], modes[mdx]);
      Breakpoint("After_Connect");
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(expModes[mdx], VI.GetConnectMode(pins));

      readPmuConnect(pins, connectPathM1D, connectModeM1D);
      CHECK_EQUAL(paths[pdx], connectPathM1D);
      CHECK_EQUAL(expModes[mdx], connectModeM1D);

      // test VI.ConnectDZ(PinML, mode)
      if (modes[mdx] != VI_MODE_VM) {
        VI.ConnectDZ(pins, modes[mdx]);
        CHECK_EQUAL(expModes[mdx], VI.GetConnectDZMode(pins));
      }
      if (mdx == 0) {
        VI.Disconnect(pins);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
      }
    }
  }

  // test Disconnect
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  readPmuConnect(pins, connectPathM1D, connectModeM1D);
  CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
  CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);

  // Test multiple site values
  VIConnectPathM1D pathM1D(pins.GetNumPins());
  VIConnectModeM1D modeM1D(pins.GetNumPins());
  VIConnectModeM1D modeDzM1D(pins.GetNumPins());
  VIConnectModeM1D expModeM1D(pins.GetNumPins());
  VIConnectModeM1D expModeDzM1D(pins.GetNumPins());
  SITE firstSite = ActiveSites.Begin().GetValue();
  pathM1D[firstSite] = VI_TO_DUT;
  pathM1D[(SITE)(firstSite+1)] = VI_TO_DUT;
  pathM1D[(SITE)(firstSite+2)] = VI_TO_DUT;
  modeM1D[firstSite] = VI_MODE_LOCAL;
  modeM1D[(SITE)(firstSite+1)] = VI_MODE_VM;
  modeM1D[(SITE)(firstSite+2)] = VI_MODE_REMOTE;
  modeDzM1D[firstSite] = VI_MODE_LOCAL;
  modeDzM1D[(SITE)(firstSite+1)] = VI_MODE_REMOTE;
  modeDzM1D[(SITE)(firstSite+2)] = VI_MODE_REMOTE;
  expModeM1D[firstSite] = VI_MODE_LOCAL;
  expModeM1D[(SITE)(firstSite+1)] = VI_MODE_VM;
  expModeM1D[(SITE)(firstSite+2)] = VI_MODE_LOCAL;
  expModeDzM1D[firstSite] = VI_MODE_LOCAL;
  expModeDzM1D[(SITE)(firstSite+1)] = VI_MODE_LOCAL;
  expModeDzM1D[(SITE)(firstSite+2)] = VI_MODE_LOCAL;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  // test VI.ConnectDZ(PinM, mode) for multiple site values
  VI.ConnectDZ(pins, modeDzM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));
  CHECK_EQUAL(expModeDzM1D, VI.GetConnectDZMode(pins));

  readPmuConnect(pins, connectPathM1D, connectModeM1D);
  CHECK_EQUAL(pathM1D, connectPathM1D);
  CHECK_EQUAL(expModeM1D, connectModeM1D);

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  Breakpoint("After_Disconnect");
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  readPmuConnect(pins, connectPathM1D, connectModeM1D);
  CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
  CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
}
#endif

#if ENABLE_Force
// Test the Clamp/Force routines
TEST(Force)
{
  std::cout << "Running Force ..." << std::endl;

  // run both on simulator and tester

  // test using pinlist
  PinML pins("AllPins");

  int const forceControlLen(6);
  VIForceControlS forceControls[forceControlLen] = {
    VI_FORCE_APPLY,
    VI_FORCE_CONNECT,
    VI_FORCE_ENABLE,
    VI_FORCE_REMOVE,
    VI_FORCE_DISABLE,
    UTL_VOID};

  int const numPins(pins.GetNumPins());
  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM1D vForceReadM1D(numPins);
  FloatM1D iClampReadM1D(numPins);
  double icReso(0.0);
  FloatM1D iForceReadM1D(numPins);
  FloatM1D iRangeReadM1D(numPins);
  FloatM1D vClampLoReadM1D(numPins);
  FloatM1D vClampHiReadM1D(numPins);
  double ifReso(0.0);
  double vclReso(0.0);
  double vchReso(0.0);
  SITE firstSite = ActiveSites.Begin().GetValue();
  // Test forcing voltage for scalar values
  {
    int const vrangeLen = 3;
    double vforces[vrangeLen] =   {-1.0, 0.0,  3.0 };
    double vrangeshw[vrangeLen] = { 3.5, 3.5,  3.5 };
    int const iclampLen = 1;
    double iclamps[iclampLen] = {MAX_ICLAMP};
    double iclampshw[iclampLen] = {MAX_ICLAMP};
    double iclampsExp[iclampLen] = {DEFAULT_ICLAMP};
    double iclampshwExp[iclampLen] = {DEFAULT_ICLAMP};

    for (int vdx = 0; vdx < vrangeLen; ++vdx) {
      double force = vforces[vdx];
      double const range(fabs(force) + 0.4);
      double rangehw = vrangeshw[vdx];
      VI.SetClampsI (pins, iclamps[0]);
      VI.ForceV(pins, force);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclampsExp[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclampsExp[0], VI.GetClampImin(pins));

      readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
      double vfReso(fabs(force) * hwReadPct);
      CHECK_CLOSE(force, vForceReadM1D, vfReso);
      icReso = fabs(iclampsExp[0]) * hwReadPct;
      CHECK_CLOSE(iclampsExp[0], iClampReadM1D, icReso);

      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));

        readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
        CHECK_CLOSE(-force, vForceReadM1D, vfReso);
        CHECK_CLOSE(iclampsExp[0], iClampReadM1D, icReso);
      }

      // Test ForceV(PinML, FloatM1D, FloatM1D)
      VI.SetClampsI (pins, iclamps[0], -iclamps[0]);
      VI.ForceV(pins, force, range);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclampsExp[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclampsExp[0], VI.GetClampImin(pins));

      readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
      CHECK_CLOSE(force, vForceReadM1D, vfReso);
      CHECK_CLOSE(iclampsExp[0], iClampReadM1D, icReso);

      // since the force range is not symetrical, we only can test a negative
      // force if the force is bigger than 0 and less than or equal to 4.4.
      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force, -force - 0.4);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));

        readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
        CHECK_CLOSE(force, vForceReadM1D, vfReso);
        CHECK_CLOSE(iclampsExp[0], iClampReadM1D, icReso);
      }

      for (int idx = 0; idx < iclampLen; ++idx) {
	
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx]);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampshwExp[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampshwExp[idx], VI.GetClampImin(pins));

        readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
        CHECK_CLOSE(force, vForceReadM1D, vfReso);
        icReso = fabs(iclampshwExp[idx]) * hwReadPct;
        CHECK_CLOSE(iclampshwExp[idx], iClampReadM1D, icReso);

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclampshwExp[idx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclampshwExp[idx], VI.GetClampImin(pins));

          readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
          CHECK_CLOSE(force, vForceReadM1D, vfReso);
          icReso = fabs(iclampshwExp[idx]) * hwReadPct;
          CHECK_CLOSE(iclampshwExp[0], iClampReadM1D, icReso);

          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VI.Force(
              pins,
              VI_FORCE_V,
              force,
              range, // voltage force range
              MAX_IRANGE, // current measure range
              iclamps[idx],
              -iclamps[jdx],
              forceControls[kdx]);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
            CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

            readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
            CHECK_CLOSE(force, vForceReadM1D, vfReso);
            icReso = fabs(MAX_ICLAMP) * hwReadPct;
            CHECK_CLOSE(MAX_ICLAMP, iClampReadM1D, icReso);
          }
          // restore back the default irange before the next loop
          VI.Force(
            pins,
            VI_FORCE_V,
            force,
            range, // voltage force range
            DEFAULT_IRANGE, // current measure range
            iclamps[idx],
            -iclamps[jdx],
            forceControls[0]);

          readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
          CHECK_CLOSE(force, vForceReadM1D, vfReso);
          icReso = fabs(DEFAULT_ICLAMP) * hwReadPct;
          CHECK_CLOSE(DEFAULT_ICLAMP, iClampReadM1D, icReso);
        }
      }
    }
  }

  // Test forcing voltage for multisite values
  {
    FloatM1D vforceM1D(pins.GetNumPins());
    FloatM1D vrangeM1D(pins.GetNumPins());
    FloatM1D irangeM1D(pins.GetNumPins());
    FloatM1D iclampM1D(pins.GetNumPins());
    vforceM1D[firstSite] = 1.5;
    vforceM1D[(SITE)(firstSite+1)] = 3.5;
    vforceM1D[(SITE)(firstSite+2)] = 2.5;
    vrangeM1D[firstSite] = 3.2;
    vrangeM1D[(SITE)(firstSite+1)] = 3.5;
    vrangeM1D[(SITE)(firstSite+2)] = 3.3;
    irangeM1D[firstSite] = 0.023;
    irangeM1D[(SITE)(firstSite+1)] = 0.025;
    irangeM1D[(SITE)(firstSite+2)] = 0.024;
    iclampM1D[firstSite] = 0.023;
    iclampM1D[(SITE)(firstSite+1)] = 0.025;
    iclampM1D[(SITE)(firstSite+2)] = 0.024;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

    readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
    CHECK_CLOSE(vforceM1D, vForceReadM1D, vforceM1D * hwReadPct);
    CHECK_CLOSE(iclampM1D, iClampReadM1D, iclampM1D * hwReadPct);

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

    readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
    CHECK_CLOSE(vforceM1D, vForceReadM1D, vforceM1D * hwReadPct);
    CHECK_CLOSE(iclampM1D, iClampReadM1D, iclampM1D * hwReadPct);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

    readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
    CHECK_CLOSE(vforceM1D, vForceReadM1D, vforceM1D * hwReadPct);
    CHECK_CLOSE(iclampM1D, iClampReadM1D, iclampM1D * hwReadPct);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

    readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
    CHECK_CLOSE(vforceM1D, vForceReadM1D, vforceM1D * hwReadPct);
    CHECK_CLOSE(iclampM1D, iClampReadM1D, iclampM1D * hwReadPct);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_V,
      vforceM1D,
      vrangeM1D, // voltage force range
      irangeM1D, // current measure range
      iclampM1D,
      -iclampM1D,
      forceControl);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

    readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
    CHECK_CLOSE(vforceM1D, vForceReadM1D, vforceM1D * hwReadPct);
    CHECK_CLOSE(iclampM1D, iClampReadM1D, iclampM1D * hwReadPct);
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {2e-6,     22e-6,    240e-6,   3e-3,     18e-3};
    double irangeshw[irangeLen] = {4.096e-6, 40.96e-6, 409.6e-6, 4.096e-3, MAX_IRANGE};
    double expectForces[irangeLen] = {IMIN_4p096mA, IMIN_4p096mA, 240e-6,   3e-3,     18e-3};
    double expectRanges[irangeLen] = {4.096e-3,     4.096e-3,     4.096e-3, 4.096e-3, MAX_IRANGE};
    for (int idx = 0; idx < irangeLen; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];
      double expectForce = expectForces[idx];
      double expectRange = expectRanges[idx];

      // Test SetClampsV and ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, DEFAULT_MAX_VCLAMP, DEFAULT_MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
      ifReso = fabs(expectForce) * hwReadPct;
      CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
      CHECK_CLOSE(expectRange, iRangeReadM1D, fabs(expectRange) * hwReadPct);
      vclReso = fabs(DEFAULT_MIN_VCLAMP) * hwReadPct;
      CHECK_CLOSE(DEFAULT_MIN_VCLAMP, vClampLoReadM1D, vclReso);
      vchReso = fabs(DEFAULT_MAX_VCLAMP) * hwReadPct;
      CHECK_CLOSE(DEFAULT_MAX_VCLAMP, vClampHiReadM1D, vchReso);

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, 2.5, UTL_VOID);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
      ifReso = fabs(expectForce) * hwReadPct;
      CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
      CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
      vclReso = fabs(DEFAULT_MIN_VCLAMP) * hwReadPct;
      CHECK_CLOSE(DEFAULT_MIN_VCLAMP, vClampLoReadM1D, vclReso);
      vchReso = fabs(2.5) * hwReadPct;
      CHECK_CLOSE(2.5, vClampHiReadM1D, vchReso);

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, UTL_VOID, -1.1);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      readPmuIForce(pins, iForceReadM1D, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
      ifReso = fabs(expectForce) * hwReadPct;
      CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
      CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
      vclReso = fabs(-1.1) * hwReadPct;
      CHECK_CLOSE(-1.1, vClampLoReadM1D, vclReso);
      vchReso = fabs(2.5) * hwReadPct;
      CHECK_CLOSE(2.5, vClampHiReadM1D, vchReso);

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
      ifReso = fabs(expectForce) * hwReadPct;
      CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
      CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
      vclReso = fabs(-1.1) * hwReadPct;
      CHECK_CLOSE(-1.1, vClampLoReadM1D, vclReso);
      vchReso = fabs(2.5) * hwReadPct;
      CHECK_CLOSE(2.5, vClampHiReadM1D, vchReso);

      Breakpoint("After_ForceI_ClampV");

      if (force) { // no need to test -0, it is the same as 0
        VI.ForceI(pins, -force);
        CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(-expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-1.1) * hwReadPct;
        CHECK_CLOSE(-1.1, vClampLoReadM1D, vclReso);
        vchReso = fabs(2.5) * hwReadPct;
        CHECK_CLOSE(2.5, vClampHiReadM1D, vchReso);
      }
      for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        rangehw = irangeshw[jdx];
        double expectForce = expectForces[jdx];
        double expectRange = expectRanges[jdx];

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 1.0);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(1.0, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1.0, VI.GetClampVmin(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-1.0) * hwReadPct;
        CHECK_CLOSE(-1.1, vClampLoReadM1D, vclReso);
        vchReso = fabs(1.0) * hwReadPct;
        CHECK_CLOSE(1.0, vClampHiReadM1D, vchReso);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.9, -0.9);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.9, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-0.9) * hwReadPct;
        CHECK_CLOSE(-0.9, vClampLoReadM1D, vclReso);
        vchReso = fabs(0.9) * hwReadPct;
        CHECK_CLOSE(0.9, vClampHiReadM1D, vchReso);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.5, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-0.9) * hwReadPct;
        CHECK_CLOSE(-0.9, vClampLoReadM1D, vclReso);
        vchReso = fabs(0.5) * hwReadPct;
        CHECK_CLOSE(0.5, vClampHiReadM1D, vchReso);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, -0.6);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-0.6) * hwReadPct;
        CHECK_CLOSE(-0.6, vClampLoReadM1D, vclReso);
        vchReso = fabs(0.5) * hwReadPct;
        CHECK_CLOSE(0.5, vClampHiReadM1D, vchReso);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        ifReso = fabs(expectForce) * hwReadPct;
        CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
        CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
        vclReso = fabs(-0.6) * hwReadPct;
        CHECK_CLOSE(-0.6, vClampLoReadM1D, vclReso);
        vchReso = fabs(0.5) * hwReadPct;
        CHECK_CLOSE(0.5, vClampHiReadM1D, vchReso);

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.5,           // voltage measure range
            3.4,
            UTL_VOID,
            forceControls[kdx]);

          CHECK_EQUAL(expectForce, VI.GetForceI(pins));
          CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
          CHECK_EQUAL(3.4, VI.GetClampVmax(pins));
          CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

          readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
          ifReso = fabs(expectForce) * hwReadPct;
          CHECK_CLOSE(expectForce, iForceReadM1D, ifReso);
          CHECK_CLOSE(expectRange, iRangeReadM1D, expectRange * hwReadPct);
          vclReso = fabs(-0.6) * hwReadPct;
          CHECK_CLOSE(-0.6, vClampLoReadM1D, vclReso);
          vchReso = fabs(3.4) * hwReadPct;
          CHECK_CLOSE(3.4, vClampHiReadM1D, vchReso);
        }
      }
    }
  }

  // Test forcing current for multsite values
  {
    int const numOfPins(pins.GetNumPins());
    FloatM1D iforceM1D(numOfPins);
    FloatM1D irangeM1D(numOfPins);
    FloatM1D vrangeM1D(numOfPins);
    FloatM1D vclampM1D(numOfPins);
    iforceM1D[firstSite] = 2.2e-6;
    iforceM1D[(SITE)(firstSite+1)] = 25e-3;
    iforceM1D[(SITE)(firstSite+2)] = 2.2e-6;
    irangeM1D[firstSite] = 4.096e-6;
    irangeM1D[(SITE)(firstSite+1)] = MAX_IRANGE;
    irangeM1D[(SITE)(firstSite+2)] = 4.096e-6;
    vrangeM1D[firstSite] = MAX_VFORCE_RANGE;
    vrangeM1D[(SITE)(firstSite+1)] = MAX_VFORCE_RANGE;
    vrangeM1D[(SITE)(firstSite+2)] = MAX_VFORCE_RANGE;
    vclampM1D[firstSite] = 1.06;
    vclampM1D[(SITE)(firstSite+1)] = 1.09;
    vclampM1D[(SITE)(firstSite+2)] = 1.06;
    FloatM1D iExpectForceM1D(numOfPins);
    FloatM1D iExpectRangeM1D(numOfPins);
    iExpectForceM1D[firstSite] = IMIN_4p096mA;
    iExpectForceM1D[(SITE)(firstSite+1)] = 25e-3;
    iExpectForceM1D[(SITE)(firstSite+2)] = IMIN_4p096mA;
    iExpectRangeM1D[firstSite] = IRANGE_4p096mA;
    iExpectRangeM1D[(SITE)(firstSite+1)] = MAX_IRANGE;
    iExpectRangeM1D[(SITE)(firstSite+2)] = IRANGE_4p096mA;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);
    VI.ForceI(pins, iforceM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
    CHECK_CLOSE(iExpectForceM1D, iForceReadM1D, iExpectForceM1D * hwReadPct);
    CHECK_CLOSE(iExpectRangeM1D, iRangeReadM1D, iExpectRangeM1D * hwReadPct);
    CHECK_CLOSE(-vclampM1D, vClampLoReadM1D, vclampM1D * hwReadPct);
    CHECK_CLOSE(vclampM1D, vClampHiReadM1D, vclampM1D * hwReadPct);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));

    readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
    CHECK_CLOSE(iExpectForceM1D, iForceReadM1D, iExpectForceM1D * hwReadPct);
    CHECK_CLOSE(iExpectRangeM1D, iRangeReadM1D, iExpectRangeM1D * hwReadPct);
    CHECK_CLOSE(-vclampM1D, vClampLoReadM1D, vclampM1D * hwReadPct);
    CHECK_CLOSE(vclampM1D, vClampHiReadM1D, vclampM1D * hwReadPct);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
    CHECK_CLOSE(iExpectForceM1D, iForceReadM1D, iExpectForceM1D * hwReadPct);
    CHECK_CLOSE(iExpectRangeM1D, iRangeReadM1D, iExpectRangeM1D * hwReadPct);
    CHECK_CLOSE(-vclampM1D, vClampLoReadM1D, vclampM1D * hwReadPct);
    CHECK_CLOSE(vclampM1D, vClampHiReadM1D, vclampM1D * hwReadPct);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_I,
      iforceM1D,
      irangeM1D, // voltage force range
      vrangeM1D, // current measure range
      vclampM1D,
      -vclampM1D,
      forceControl);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    readPmuIForce(pins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
    CHECK_CLOSE(iExpectForceM1D, iForceReadM1D, iExpectForceM1D * hwReadPct);
    CHECK_CLOSE(iExpectRangeM1D, iRangeReadM1D, iExpectRangeM1D * hwReadPct);
    CHECK_CLOSE(-vclampM1D, vClampLoReadM1D, vclampM1D * hwReadPct);
    CHECK_CLOSE(vclampM1D, vClampHiReadM1D, vclampM1D * hwReadPct);
  }

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
}
#endif

#if ENABLE_ForceNearZeroAmp
TEST(ForceNearZeroAmp)
{
  std::cout << "Running ForceNearZeroAmp ..." << std::endl;

  // test using pinlist
  PinML pins("AllPins");

  int const irangeLen = 5;
  int const iforcePerRangeLen = 7; 
  double irangeshw[irangeLen] = {
     4.096e-6,
     40.96e-6,
     409.6e-6,
     4.096e-3,
     MAX_IRANGE};
  double iExpectRanges[irangeLen] = {
     4.096e-3,
     4.096e-3,
     4.096e-3,
     4.096e-3,
     MAX_IRANGE};
  double iforces[irangeLen][iforcePerRangeLen] = {
    {-2e-6,   -102.4e-9, -10.24e-9,  0.0,      10.24e-9,  102.4e-9, 2e-6  },
    {-22e-6,  -1.024e-6, -0.1024e-6, 0.0,      0.1024e-6, 1.024e-6, 22e-6 },
    {-240e-6, -10.24e-6, -1.024e-6,  0.0,      1.024e-6,  10.24e-6, 240e-6},
    {-3e-3,   -102.4e-6, -10.24e-6,  0.0,      10.24e-6,  102.4e-6, 3e-3  },
    {-18e-3,  -1.024e-3, -0.1024e-3, 0.0,      0.1024e-3, 1.024e-3, 18e-3 }};
  double iexpects[irangeLen][iforcePerRangeLen] = {
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-240e-6,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 240e-6   },
    {-3e-3,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 3e-3  },
    {-18e-3,  -1.024e-3, -1.024e-3,  1.024e-3, 1.024e-3,  1.024e-3, 18e-3 }};

  const int numPins(pins.GetNumPins());
  for (int rangeIdx = 0; rangeIdx < irangeLen; ++rangeIdx) {
    double rangehw = irangeshw[rangeIdx];
    double expectRange = iExpectRanges[rangeIdx];
    for (int forceIdx = 0; forceIdx < iforcePerRangeLen; ++forceIdx) {
      double force = iforces[rangeIdx][forceIdx];
      double expect = iexpects[rangeIdx][forceIdx];

      // Test ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, MAX_VCLAMP, MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_CLOSE(expect, VI.GetForceI(pins), 1e-10);
      CHECK_CLOSE(expectRange, VI.GetForceIRange(pins), 1e-10);

      FloatM1D forceM1D(numPins);
      FloatM1D rangeM1D(numPins);
      FloatM1D vClampLoM1D(numPins);
      FloatM1D vClampHiM1D(numPins);
      readPmuIForce(pins, forceM1D, rangeM1D, vClampLoM1D, vClampHiM1D);
      double const ifReso(fabs(expect) * hwReadPct);
      CHECK_CLOSE(expect, forceM1D, ifReso);
      CHECK_CLOSE(expectRange, rangeM1D, expectRange * hwReadPct);
      double const vcLoReso(fabs(MIN_VCLAMP) * hwReadPct);
      CHECK_CLOSE(MIN_VCLAMP, vClampLoM1D, vcLoReso);
      double const vcHiReso(fabs(MIN_VCLAMP) * hwReadPct);
      CHECK_CLOSE(MAX_VCLAMP, vClampHiM1D, vcHiReso);
    }
  }
}
#endif

#if ENABLE_PERPIN_FVMV
// Test per pin force and measure voltage
TEST(PERPIN_FVMV)
{
  std::cout << "Running PERPIN_FVMV ..." << std::endl;

  PinML pins("AllPins");

  enum { forceSize = 2, numOfPins = 18, measMethodSize = 2 }; 

  const char * forcePinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const double vForces [forceSize][numOfPins] = {
    {3.5,  3.25, 3.0,  2.75, 2.5,  2.25, 2.0,  1.75, 1.5,  1.25, 1.0,  0.75, 0.5,  0.25, 3.38, 3.12, 2.38, 2.12},
    {2.12, 2.38, 3.12, 3.38, 0.25, 0.5,  0.75, 1.0,  1.25, 1.5,  1.75, 2.0,  2.25, 2.5,  2.75, 3.0,  3.25, 3.5 }
  };
  const double vEnds [forceSize][numOfPins] = {
    {0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0},
    {0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0}
  };
  double const vRange(3.5);
  int const measSample(2);
  const double resolution(0.200);
  MEASURE_METHOD const measMethods[measMethodSize] = { MEASURE_PARALLEL, MEASURE_SERIAL};

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Measure/Clamp/Force
  VI.InitializeMeasure(pins);
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  // Initialize imeasure range to max range
  VI.SetMeasureIRange(pins, MAX_IRANGE);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const forcePins(forcePinNames[loopIdx]);
    int const forceNumPins(forcePins.GetNumPins());

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

      bool accumAnyFail(false);
      for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {

#if 1
        if (accumAnyFail)
        {
          utl_IPinML iPins = UTL_GetInternalPinML(forcePins);
          iPins.DisableInvalidPins();
          Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource());
          reg.write(LTXC::PHX_HSI2x::SEG1::CPIN::GPIO, 0x7);
        }
#endif

        // use for debugging
        if (getDebugBits() & DBG_PERPIN_FVMV) {
          std::cout << "PERPIN_FVMV"
            << ": forcePins=" << forcePins
            << ", vRange="  << vRange
            << ", loopIdx=" << loopIdx
            << ", methodIdx=" << methodIdx
            << std::endl;
        }

        FloatM1D vExpectM1D(forceNumPins);
        FloatM1D vfResoM1D(forceNumPins);
        FloatM1D resolutionM1D(forceNumPins);
        resolutionM1D = resolution;

        VI.Gate(forcePins, VI_GATE_OFF_LOZ);
        VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(forcePins, VI_GATE_ON);

        setVoltage(forcePins, numOfPins, vForces[forceIdx], vExpectM1D, vfResoM1D);
        TIME.Wait(10e-3);

        FloatM1D vForceReadM1D(forceNumPins);
        FloatM1D ifClampReadM1D(forceNumPins);
        readPmuVForce(forcePins, vForceReadM1D, ifClampReadM1D);
        CHECK_CLOSE(vExpectM1D, vForceReadM1D, vfResoM1D);
        double ifcReso(fabs(MAX_ICLAMP) * hwReadPct);
        CHECK_CLOSE(MAX_ICLAMP, ifClampReadM1D, ifcReso);

        // start measure
        VI.StartMeasure(
          forcePins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vRange,
          measSample,
          10e-6);
        CHECK_EQUAL(false, VI.Wait(forcePins));

        Breakpoint("Before_ReadMeasure");

        // read measure on force pins
        FloatM1D fUtlVoidM1D(forceNumPins);
        fUtlVoidM1D = UTL_VOID;
        FloatM1D fResults;
        UnsignedM1D fUnsignedResults;
        VI.ReadMeasureCount(forcePins, fUnsignedResults, fUtlVoidM1D);
        CHECK_EQUAL(1, fUnsignedResults );
        VI.ReadMeasureAverage(forcePins, fResults, fUtlVoidM1D);
        bool fAnyFail = (dbgPrintResults(forcePins, fResults, VI_MEASURE_V, vExpectM1D, resolutionM1D, DBG_PERPIN_FVMV));
        CHECK_CLOSE(vExpectM1D, fResults, resolution);
#if 1
        if (fAnyFail) {
          dbgDump(forcePins);
          accumAnyFail = true;
        }
#endif

        setVoltage(forcePins, numOfPins, vEnds[forceIdx], vExpectM1D, vfResoM1D);
        TIME.Wait(10e-3);
        readPmuVForce(forcePins, vForceReadM1D, ifClampReadM1D);
        CHECK_CLOSE(vExpectM1D, vForceReadM1D, vfResoM1D);

        // start measure
        VI.StartMeasure(
          forcePins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vRange,
          measSample,
          10e-6);
        CHECK_EQUAL(false, VI.Wait(forcePins));
        VI.ReadMeasureCount(forcePins, fUnsignedResults, fUtlVoidM1D);
        CHECK_EQUAL(1, fUnsignedResults );
        VI.ReadMeasureAverage(forcePins, fResults, fUtlVoidM1D);
        CHECK_CLOSE(vExpectM1D, fResults, resolution);

        VI.Disconnect(forcePins);
        VI.Gate(forcePins, VI_GATE_OFF_LOZ);

#if 1
        if (accumAnyFail)
        {
          utl_IPinML iPins = UTL_GetInternalPinML(forcePins);
          iPins.DisableInvalidPins();
          Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource());
          reg.write(LTXC::PHX_HSI2x::SEG1::CPIN::GPIO, 0x6);
          TIME.Wait(10e-3);
        }
#endif
      }
    }
  }
}
#endif

#if ENABLE_VM
// Test the Measure Rountines: voltage meter with CPU trigger
TEST(VM)
{
  std::cout << "Running VM ..." << std::endl;

  PinML pins("AllPins");

  enum { forceSize = 3, measMethodSize = 2 }; 

  const char * forcePinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * measPinNames [loopSize] = {"RXp", "RXn", "TXp", "TXn"};

  const double vForces     [forceSize] = { 0.0,    3.3,    0.0   };
  const double vExpects    [forceSize] = { 0.0,    3.3,    0.0   };
  const double resolutions [forceSize] = { 200e-3, 500e-3, 200e-3};
  double const vRange(3.5);
  int const measSample(512);
  MEASURE_METHOD const measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL};

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Measure/Clamp/Force
  VI.InitializeMeasure(pins);
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  // Initialize imeasure range to max range
  VI.SetMeasureIRange(pins, MAX_IRANGE);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const forcePins(forcePinNames[loopIdx]);
    PinML const measPins(measPinNames[loopIdx]);
    PinML const bothPins(forcePins + measPins);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

      for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
        const double vForce(vForces[forceIdx]);
        const double vExpect(isSim() ? 0.0 : vExpects[forceIdx]);
        const double resolution(resolutions[forceIdx]);

        FloatM1D vExpectM1D(measPins.GetNumPins());
        vExpectM1D = isSim() ? 0.0 : vExpect;
        FloatM1D resolutionM1D(measPins.GetNumPins());
        resolutionM1D = resolution;

        VI.Gate(bothPins, VI_GATE_OFF_LOZ);
        VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
        VI.Gate(bothPins, VI_GATE_ON);

        VI.Force(forcePins, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);

        int const forceNumPins(forcePins.GetNumPins());
        FloatM1D vForceReadM1D(forceNumPins);
        FloatM1D ifClampReadM1D(forceNumPins);
        readPmuVForce(forcePins, vForceReadM1D, ifClampReadM1D);
        double vfReso(fabs(vForce) * hwReadPct);
        CHECK_CLOSE(vForce, vForceReadM1D, vfReso);
        double ifcReso(fabs(MAX_ICLAMP) * hwReadPct);
        CHECK_CLOSE(MAX_ICLAMP, ifClampReadM1D, ifcReso);

        int const measNumPins(measPins.GetNumPins());
        FloatM1D vMeasReadM1D(measNumPins);
        FloatM1D imClampReadM1D(measNumPins);
        readPmuVForce(measPins, vMeasReadM1D, imClampReadM1D);
        double vmReso(fabs(MAX_VFORCE_RANGE) * hwReadPct);
        CHECK_CLOSE(0.0, vMeasReadM1D, vmReso);
        double imcReso(fabs(MAX_ICLAMP) * hwReadPct);
        CHECK_CLOSE(MAX_ICLAMP, imClampReadM1D, imcReso);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vRange,
          measSample,
          10e-6);
        CHECK_EQUAL(false, VI.Wait(measPins));

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D Results;
        UnsignedM1D UnsignedResults;

        Breakpoint("Before_ReadMeasure");

        // read measure
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults );
        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
        dbgPrintResults(measPins, Results, VI_MEASURE_V, vExpectM1D, resolutionM1D, DBG_VM);
        CHECK_CLOSE(vExpect, Results, resolution);

        VI.Force(forcePins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);
        VI.Disconnect(bothPins);
        VI.Gate(bothPins, VI_GATE_OFF_LOZ);
      }
    }
  }
}
#endif

#if ENABLE_IFRangeIMRangeIClampDependency
TEST(IFRangeIMRangeIClampDependency)
{
  std::cout << "Running IFRangeIMRangeIClampDependency ..." << std::endl;

  PinML const testPins("TXp");
  PinML const loadPins("RXp");
  PinML const bothPins("TXp+RXp");

  // Invalid measure value
  VI.SetInvalidMeasureValue(bothPins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(bothPins));

  FloatM1D utlVoidM1D(testPins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Measure/Clamp/Force
  VI.InitializeMeasure(bothPins);
  VI.Force(bothPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(bothPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(bothPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(bothPins, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);

  // force current mode:
  // meas current range must be the same as force current range
  // current clamps must be determined from the meas current range
  double const percent(0.35); // 35 % of expected value
  double const traceRes(10.0); // trace resistance from TX to Rx path is around 10 Ohms
  double force = 3e-3; // 3 mA
  double frange = IRANGE_4p096mA;
  double iClamp(MAX_ICLAMP);
  double clamp = 1.85; // 1.85 V
  double mrange = 3.5; // 3.5 V
  double vLoad(30e-3); // need to confirm on what a voltage load
  double iLoad(3e-3);
  unsigned int samples = 512;
  double expectedVal(isSim() ? 0.0 : (vLoad + traceRes * force));
  double resolutionVal(fabs(expectedVal) * percent);
  FloatM1D Results;
  int numPins(testPins.GetNumPins());
  FloatM1D vExpectM1D(numPins);
  vExpectM1D = expectedVal;
  FloatM1D resolutionM1D(numPins);
  resolutionM1D = resolutionVal;

  VI.SetMeasureIRange(loadPins, IRANGE_25mA);
  VI.Force(loadPins, VI_FORCE_V, vLoad, MAX_VFORCE_RANGE, MAX_ICLAMP);

  int const numLoadPins(loadPins.GetNumPins());
  FloatM1D vForceLoadM1D(numLoadPins);
  FloatM1D iClampLoadM1D(numLoadPins);
  readPmuVForce(loadPins, vForceLoadM1D, iClampLoadM1D);
  CHECK_CLOSE(vLoad, vForceLoadM1D, fabs(vLoad) * hwReadPct);
  CHECK_CLOSE(MAX_ICLAMP, iClampLoadM1D, fabs(MAX_ICLAMP) * hwReadPct);

  // Clamp/Force setup
  VI.Force(
    testPins,
    VI_FORCE_I,
    force,
    frange,
    clamp,
    UTL_VOID);
  delayMgr.Wait(0.001);
  // since a force current mode, imeas range must be equaled to iforce range
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  int const numTestPins(testPins.GetNumPins());
  FloatM1D iForceTestM1D(numTestPins);
  FloatM1D ifRangeTestM1D(numTestPins);
  FloatM1D imRangeTestM1D(numTestPins);
  FloatM1D vClampLoTestM1D(numTestPins);
  FloatM1D vClampHiTestM1D(numTestPins);
  readPmuIForce(testPins, iForceTestM1D, ifRangeTestM1D, vClampLoTestM1D, vClampHiTestM1D);
  CHECK_CLOSE(force, iForceTestM1D, fabs(force) * hwReadPct);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(MIN_VCLAMP, vClampLoTestM1D, fabs(MIN_VCLAMP) * hwReadPct);
  CHECK_CLOSE(clamp, vClampHiTestM1D, fabs(clamp) * hwReadPct);
  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  VI.StartMeasure(
    testPins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(testPins));
  // since a force current mode, imeas range must be equaled to iforce range
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  FloatM1D vForceM1D(numTestPins);
  FloatM1D iClampM1D(numTestPins);
  BoolM1D iSinkEnableM1D(numTestPins);
  BoolM1D iSrcEnableM1D(numTestPins);

  readPmuVForce(testPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
  CHECK_CLOSE(iClamp, iClampM1D, iClamp * percent);
  bool iClampExpect(true); // iclamp enable when forcing current
  if (force < 0.0) {
    CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
  } else {
    CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
  }
  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  VI.ReadMeasureAverage(testPins, Results, utlVoidM1D);
  dbgPrintResults(testPins, Results, VI_MEASURE_V, vExpectM1D, resolutionM1D, DBG_IFR_IMR_IC);
  CHECK_CLOSE(expectedVal, Results, resolutionVal);
  // since a force current mode, imeas range must be equaled to iforce range
  // set imrange to 4mA
  // expect: imrange = ifrange = 4 mA
  VI.SetMeasureIRange(testPins, IRANGE_4p096mA);
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  // since a force current mode, imeas range must be equaled to iforce range
  // set imrange to 25mA
  // expect: imrange = ifrange = 4 mA
  mrange = IRANGE_25mA;
  VI.StartMeasure(
    testPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  // since a force current mode, imeas range must be equaled to iforce range
  // set imrange to 400uA
  // expect: imrange = ifrange = 4 mA
  VI.SetMeasureIRange(testPins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  // force voltage mode:
  // meas current range can be different from force current range
  force = 1.75; // 1.75 V
  frange = 3.0; // 3.0 V
  clamp = 25e-3; // 25 mA
  expectedVal = (isSim() ? 0.0 : -(iLoad));
  resolutionVal = fabs(expectedVal) * percent;
  vExpectM1D = expectedVal;
  resolutionM1D = resolutionVal;

  VI.SetMeasureVRange(loadPins, MAX_VFORCE_RANGE);
  VI.Force(loadPins, VI_FORCE_I, iLoad, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  FloatM1D iForceLoadM1D(numTestPins);
  FloatM1D iRangeLoadM1D(numTestPins);
  FloatM1D vClampLoLoadM1D(numTestPins);
  FloatM1D vClampHiLoadM1D(numTestPins);
  readPmuIForce(loadPins, iForceLoadM1D, iRangeLoadM1D, vClampLoLoadM1D, vClampHiLoadM1D);
  CHECK_CLOSE(iLoad, iForceLoadM1D, fabs(iLoad) * hwReadPct);
  CHECK_CLOSE(MAX_IRANGE, iRangeLoadM1D, MAX_IRANGE * hwReadPct);
  CHECK_CLOSE(MIN_VCLAMP, vClampLoLoadM1D, fabs(MIN_VCLAMP) * hwReadPct);
  CHECK_CLOSE(MAX_VCLAMP, vClampHiLoadM1D, fabs(MAX_VCLAMP) * hwReadPct);

  VI.Force(
    testPins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  iClamp = clamp;
  delayMgr.Wait(0.001);
  // since a force voltage mode, imeas range can be different from iforce range
  // meas current range has not been changed yet at this point
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(testPins), 1e-10);

  // since a force voltage mode, imeas range can be different from iforce range
  // set imrange to 25mA
  // cache: ifrange = 4 mA, imrange = 25mA
  // hw: ifrange = imrange = 25mA
  mrange = IRANGE_25mA;
  // change meas current range here
  VI.StartMeasure(
    testPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(testPins));
  // since a force voltage mode, imeas range can be different from iforce range
  // meas current range has been changed but the force current range is still the same
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(mrange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(testPins), 1e-10);

  FloatM1D vForceTestM1D(numTestPins);
  FloatM1D iClampTestM1D(numTestPins);
  readPmuVForce(testPins, vForceTestM1D, iClampTestM1D, iSinkEnableM1D, iSrcEnableM1D);
  CHECK_CLOSE(force, vForceTestM1D, fabs(force) * hwReadPct);
  CHECK_CLOSE(iClamp, iClampTestM1D, fabs(iClamp) * hwReadPct);
  iClampExpect = (mrange <= IRANGE_4p096mA ? false : true);
  if (force < 0.0) {
    CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
  } else {
    CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
  }
  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(mrange, ifRangeTestM1D, fabs(mrange) * hwReadPct);
  CHECK_CLOSE(mrange, imRangeTestM1D, fabs(mrange) * hwReadPct);

  // set imrange to 4mA
  // cache: ifrange = 4 mA, imrange = 4mA
  // hw: ifrange = imrange = 4mA
  mrange = IRANGE_4p096mA;
  VI.StartMeasure(
    testPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);

  VI.ReadMeasureAverage(testPins, Results, utlVoidM1D);
  dbgPrintResults(testPins, Results, VI_MEASURE_I, vExpectM1D, resolutionM1D, DBG_IFR_IMR_IC);
  CHECK_CLOSE(expectedVal, Results, resolutionVal);
  // since a force voltage mode, imeas range can be different from iforce range
  // set imrange to 400uA
  // cache: ifrange = 4 mA, imrange = 400uA
  // hw: ifrange = imrange = 400uA
  VI.SetMeasureIRange(testPins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(IRANGE_409p6uA, ifRangeTestM1D, fabs(IRANGE_409p6uA) * hwReadPct);
  CHECK_CLOSE(IRANGE_409p6uA, imRangeTestM1D, fabs(IRANGE_409p6uA) * hwReadPct);

  // default conditions:
  // cache: ifrange = imrange = 4mA
  // hw: ifrange = imrange = 4mA
  VI.Initialize(testPins);
  iClamp = DEFAULT_ICLAMP;
  // after initialize, force and measure current ranges are set to a default range 
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(DEFAULT_IRANGE, ifRangeTestM1D, fabs(DEFAULT_IRANGE) * hwReadPct);
  CHECK_CLOSE(DEFAULT_IRANGE, imRangeTestM1D, fabs(DEFAULT_IRANGE) * hwReadPct);

  VI.Force(
    testPins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  iClamp = clamp;
  delayMgr.Wait(0.001);
  // since a force voltage mode, imeas range can be different from iforce range
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(testPins), 1e-10);

  // since a force voltage mode, imeas range can be different from iforce range
  // set imrange to 400uA
  // cache: ifrange = 4mA imrange = 400uA, 
  // hw: ifrange = 400uA, imrange = 400uA (ifrange follow imrange)
  double imrange = IRANGE_409p6uA;
  VI.SetMeasureIRange(testPins, imrange);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(imrange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(testPins), 1e-10);

  readPmuVForce(testPins, vForceTestM1D, iClampTestM1D, iSinkEnableM1D, iSrcEnableM1D);
  CHECK_CLOSE(force, vForceTestM1D, fabs(force) * hwReadPct);
  CHECK_CLOSE(iClamp, iClampTestM1D, fabs(iClamp) * hwReadPct);
  iClampExpect = ((imrange > IRANGE_4p096mA || isSim()) ? true : false);
  if (force < 0.0) {
    CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
  } else {
    CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
  }
  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(imrange, ifRangeTestM1D, fabs(imrange) * hwReadPct);
  CHECK_CLOSE(imrange, imRangeTestM1D, fabs(imrange) * hwReadPct);

  VI.InitializeMeasure(testPins);

  // after measure initialize, the measure current range is set to a default current range
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(testPins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(testPins), 1e-10);

  VI.Force(bothPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  iClamp = MAX_ICLAMP;
  VI.Force(bothPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(bothPins, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);

  // force current mode:
  // meas currnet range must be the same as the force current range
  force = 3e-3; // 3 mA
  frange = IRANGE_4p096mA;
  mrange = 3.5; // 3.5 V
  expectedVal = isSim() ? 0.0 : (vLoad + traceRes * force);
  resolutionVal = fabs(expectedVal) * percent;
  vExpectM1D = expectedVal;
  resolutionM1D = resolutionVal;

  VI.SetMeasureIRange(loadPins, IRANGE_25mA);
  VI.Force(loadPins, VI_FORCE_V, vLoad, MAX_VFORCE_RANGE, MAX_ICLAMP);
  iClamp = MAX_ICLAMP;

  readPmuVForce(loadPins, vForceLoadM1D, iClampLoadM1D);
  CHECK_CLOSE(vLoad, vForceLoadM1D, fabs(vLoad) * hwReadPct);
  CHECK_CLOSE(iClamp, iClampLoadM1D, iClamp * hwReadPct);

  VI.Force(
    testPins,
    VI_FORCE_I,
    force,
    frange,
    2.0,
    -1.2);
  delayMgr.Wait(0.001);
  // since a force current mode, imeas range must be equaled to iforce range
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  readPmuIForce(testPins, iForceTestM1D, ifRangeTestM1D, vClampLoTestM1D, vClampHiTestM1D);
  CHECK_CLOSE(force, iForceTestM1D, fabs(force) * hwReadPct);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(-1.2, vClampLoTestM1D, fabs(-1.2) * hwReadPct);
  CHECK_CLOSE(2.0, vClampHiTestM1D, fabs(2.0) * hwReadPct);
  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  VI.StartMeasure(
    testPins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(testPins));
  // since a force current mode, imeas range must be equaled to iforce range
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  VI.ReadMeasureAverage(testPins, Results, utlVoidM1D);
  dbgPrintResults(testPins, Results, VI_MEASURE_V, vExpectM1D, resolutionM1D, DBG_IFR_IMR_IC);
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  VI.SetMeasureIRange(testPins, IRANGE_4p096mA);
  // since a force current mode, imeas range must be equaled to iforce range
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(testPins));
  CHECK_CLOSE(frange, VI.GetForceIRange(testPins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(testPins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(testPins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(testPins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(testPins), 1e-10);

  readPmuIrange(testPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(frange, ifRangeTestM1D, fabs(frange) * hwReadPct);
  CHECK_CLOSE(frange, imRangeTestM1D, fabs(frange) * hwReadPct);

  VI.ForceI(testPins, 0.0);
  VI.ForceV(loadPins, 0.0);
  VI.Disconnect(bothPins);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ);
}
#endif

#if ENABLE_CurrentClamps
// Test the current clamps:
TEST(CurrentClamps)
{
  std::cout << "Running CurrentClamps ..." << std::endl;

  PinML pins("AllPins");

  enum { vforceSize = 5, iclampSize = 2, measMethodSize = 2 };

  const char * fimvPinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * fvmiPinNames[loopSize] = {"RXp", "RXn", "TXp", "TXn"};

  double vForces[vforceSize]              =  {  1.75,   1.0,    0.5,       0.0,       0.0   };
  double vfRanges[vforceSize]             =  {  2.4,    2.4,    2.4,       3.4,       3.4   };
  double iForces[vforceSize]              =  { -20e-3, -15e-3, -4e-3,      3e-3,      8e-3  };
  double ifRanges[vforceSize]             =  {  25e-3,  20e-3,  4.0e-3,    3.1e-3,    22e-3 };
  double imRanges[vforceSize]             =  {  22e-3,  18e-3,  4.0e-3,    3.3e-3,    18e-3 };
  double iClamps[iclampSize][vforceSize]  = {{  30e-3,  30e-3,  30e-3,     30e-3,     30e-3 },
                                             {  15e-3,  10e-3,  2e-3,      1e-3,      6e-3  }};
  double iExpects[iclampSize][vforceSize] = {{  20e-3,  15e-3,  4e-3,     -3e-3,     -8e-3  },
                                             {  15e-3,  10e-3,  4e-3,     -3e-3,     -6e-3  }};
  double iRangeExpects[vforceSize]        =  {  25e-3,  25e-3,  4.096e-3,  4.096e-3,  25e-3 };

  int const measSample = 128;
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const percent(0.50); // 50 % of expected value

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP, -MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const fimvPins(fimvPinNames[loopIdx]);
    PinML const fvmiPins(fvmiPinNames[loopIdx]);
    PinML const bothPins(fimvPins + fvmiPins);

    FloatM1D vUtlVoidM1D(fimvPins.GetNumPins());
    vUtlVoidM1D = UTL_VOID;
    FloatM1D iUtlVoidM1D(fvmiPins.GetNumPins());
    iUtlVoidM1D = UTL_VOID;

    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
    VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(bothPins, VI_GATE_ON);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int iclampIdx = 0; iclampIdx < iclampSize; ++iclampIdx) {
        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          const double vForce(vForces[forceIdx]);
          const double vfRange(vfRanges[forceIdx]);
          const double iForce(iForces[forceIdx]);
          const double ifRange(ifRanges[forceIdx]);
          const double imRange(imRanges[forceIdx]);
          const double iRangeExpect(iRangeExpects[forceIdx]);
          const double iClamp(iClamps[iclampIdx][forceIdx]);

          // use for debugging
          if (getDebugBits() & DBG_ICLAMP) {
            std::cout << "IClamp"
              << ": fimvPins=" << fimvPins
              << ", fvmiPins=" << fvmiPins
              << ", vForce="   << vForce
              << ", vfRange="  << vfRange
              << ", iForce="   << iForce
              << ", ifRange="  << ifRange
              << ", imRange="  << imRange
              << ", iRangeExpect=" << iRangeExpect
              << ", iClamp="   << iClamp
              << std::endl;
          }
          VI.InitializeMeasure(bothPins);
          // Clamp/Force setup
          VI.Force(fvmiPins, VI_FORCE_I, (vForce < 0.0 ? -1 : 1) * (ifRange*2.5/100.0), ifRange, MAX_VCLAMP, MIN_VCLAMP);
          VI.Force(fimvPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP, MIN_VCLAMP);
          VI.Force(fvmiPins, VI_FORCE_V, vForce, vfRange, iClamp, -iClamp);
          delayMgr.Wait(0.1);
          FloatM1D vExpect(fvmiPins.GetNumPins());
          vExpect = isSim() ? 0.0 : vForce;
          FloatM1D iExpect(fimvPins.GetNumPins());
          iExpect = isSim() ? 0.0 : iExpects[iclampIdx][forceIdx];

          // start measure voltage
          VI.StartMeasure(
            fvmiPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            ifRange,
            measSample,
            10e-6);
          CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(fvmiPins));
          CHECK_EQUAL(false, VI.Wait(fvmiPins));

          int const numVForcePins(fvmiPins.GetNumPins());
          FloatM1D vForceM1D(numVForcePins);
          FloatM1D ifRangeM1D(numVForcePins);
          FloatM1D imRangeM1D(numVForcePins);
          FloatM1D iClampM1D(numVForcePins);
          BoolM1D iSinkEnableM1D(numVForcePins);
          BoolM1D iSrcEnableM1D(numVForcePins);

          readPmuVForce(fvmiPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          CHECK_CLOSE(vForce, vForceM1D, fabs(vForce) * percent);
          CHECK_CLOSE(iClamp, iClampM1D, iClamp * percent);
          bool iClampExpect((ifRange > IRANGE_4p096mA || isSim()) ? true : false);
          if (vForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuVForce(fimvPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          iClampExpect = true;
          if (iForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuIrange(fvmiPins, ifRangeM1D, imRangeM1D);
          CHECK_CLOSE(iRangeExpect, ifRangeM1D, fabs(iRangeExpect) * hwReadPct);
          CHECK_CLOSE(iRangeExpect, imRangeM1D, fabs(iRangeExpect) * hwReadPct);

          // 50% of the force current
          FloatM1D iResolution(fimvPins.GetNumPins());
          iResolution = fabs(iForce) * percent;

          FloatM1D iResults;
          UnsignedM1D iResultsUnsigned;

          // read measure current
          VI.ReadMeasureCount(fvmiPins, iResultsUnsigned, iUtlVoidM1D);
          CHECK_EQUAL(1, iResultsUnsigned);
          VI.ReadMeasureAverage(fvmiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fvmiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_ICLAMP);
          CHECK_CLOSE(iExpect, iResults, iResolution);

          VI.Force(fvmiPins, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
          VI.Force(fimvPins, VI_FORCE_I, 0.0, ifRange, MAX_VCLAMP, MIN_VCLAMP);
        }
      }
    }
    VI.Disconnect(bothPins);
    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  }
}
#endif

#if ENABLE_VoltageClamps
// Test the Measure Rountines: force current and measure voltage to test voltage clamps
TEST(VoltageClamps)
{
  std::cout << "Running VoltageClamps ..." << std::endl;

  PinML pins("AllPins");

  enum { vforceSize = 5, measSampleSize = 1, measMethodSize = 1, vcRangeSize = 2 };

  const char * forceMeasPinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * refPinNames      [loopSize] = {"RXp", "RXn", "TXp", "TXn"};
  double iForces[vcRangeSize][vforceSize]  = {
    { 22e-3,   20e-3,   10e-3,  -10e-3,  -15e-3  },
    { 3.5e-3,  2e-3,    1e-3,   -1e-3,   -1.5e-3 }
    };
  double ifRanges[vcRangeSize][vforceSize] = {
    { 25e-3,   25e-3,   25e-3,   25e-3,   25e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3   }};
  double maxVClamps[vforceSize] =
    { 1.0,     0.6,     0.3,     3.65,    3.65   };
  double minVClamps[vforceSize] = 
    {-1.5,    -1.5,    -1.5,    -0.3,    -0.45   };
  // iforce >= 0, expect = maxVClamp
  // iforce < 0, expect = minVClamp
  double vExpects[vforceSize] =
    { 1.0,     0.6,     0.3,    -0.3,    -0.45   };
  double const resolutionVal(2 * 100e-3); // 2 times the spec
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,     3.5,     3.5,     3.5     };

  int measSamples[measSampleSize] = { 51 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const forceMeasPins(forceMeasPinNames[loopIdx]);
    PinML const refPins(refPinNames[loopIdx]);
    for (int rangeIdx = 0; rangeIdx < vcRangeSize; ++rangeIdx) { 
      VI.Disconnect(refPins);

      FloatM1D utlVoidM1D(forceMeasPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
  
      VI.Gate(forceMeasPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(forceMeasPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.Gate(forceMeasPins, VI_GATE_ON);

      VI.InitializeMeasure(forceMeasPins);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);
        double const maxVClamp(maxVClamps[forceIdx]);
        double const minVClamp(minVClamps[forceIdx]);
        double const vExpect(vExpects[forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VCLAMP) {
          std::cout << "\nVoltageClamps: forceMeasPins = " << forceMeasPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << maxVClamp
            << ", minVClamp = " << minVClamp
            << ", loopIdx = " << loopIdx 
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          forceMeasPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          maxVClamp,
          minVClamp);
        delayMgr.Wait(0.1);

        int const numPins(forceMeasPins.GetNumPins());
        FloatM1D iForceReadM1D(numPins);
        FloatM1D iRangeReadM1D(numPins);
        FloatM1D vClampLoReadM1D(numPins);
        FloatM1D vClampHiReadM1D(numPins);
        readPmuIForce(forceMeasPins, iForceReadM1D, iRangeReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        CHECK_CLOSE(iForce, iForceReadM1D, fabs(iForce) * hwReadPct);
        CHECK_CLOSE(ifRange, iRangeReadM1D, fabs(ifRange) * hwReadPct);
        CHECK_CLOSE(minVClamp, vClampLoReadM1D, fabs(minVClamp) * hwReadPct);
        CHECK_CLOSE(maxVClamp, vClampHiReadM1D, fabs(maxVClamp) * hwReadPct);

        Breakpoint("After_ForceI");

        //double const expectedVal(isSim() ? 0.0 : vExpect);
        FloatM1D vExpectM1D(forceMeasPins.GetNumPins());
        vExpectM1D = isSim() ? 0.0 : vExpect;
        FloatM1D resolutionM1D(forceMeasPins.GetNumPins());
        resolutionM1D = resolutionVal;

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            //Breakpoint("Before_StartMeasure");

            VI.StartMeasure(
              forceMeasPins,
              VI_MEASURE_V,
              VI_MEASURE_AVERAGE,
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(forceMeasPins));
            CHECK_EQUAL(vmRanges[forceIdx], VI.GetMeasureVRange(forceMeasPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D UnsignedResults;

            // read measure
            VI.ReadMeasureCount(forceMeasPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults );
            VI.ReadMeasureAverage(forceMeasPins, Results, utlVoidM1D);

            // use for debugging
            dbgPrintResults(forceMeasPins, Results, VI_MEASURE_V, vExpectM1D, resolutionM1D, DBG_VCLAMP);
            CHECK_CLOSE(vExpectM1D, Results, resolutionM1D);
          }
        }
      }
      VI.ForceI(forceMeasPins, 0.0);
      VI.Disconnect(forceMeasPins);
      VI.Gate(forceMeasPins, VI_GATE_OFF_LOZ);
    }
  }
}
#endif

#if ENABLE_FVMV_FIMI
// Test the Measure Rountines:
// - force voltage and measure voltage with CPU trigger
// - force current and measure current with CPU Trigger
TEST(FVMV_FIMI)
{
  std::cout << "Running FVMV_FIMI ..." << std::endl;

  PinML pins("AllPins");

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2 };

  const char * fvmvPinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * fimiPinNames[loopSize] = {"RXp", "RXn", "TXp", "TXn"};

  double vForces[vforceSize]        = {  1.75,  1.0,   0.5,      0.0,      0.0   };
  double vfRanges[vforceSize]       = {  2.4,   2.4,   2.4,      3.4,      3.4   };
  double vmRanges[vforceSize]       = {  2.4,   2.4,   2.4,      3.4,      3.5   };
  double vmRangesChange[vforceSize] = {  3.4,   3.4,   3.5,      3.5,      3.5   };

  double iForces[vforceSize]        = { -6e-3, -5e-3, -3e-3,     1e-3,     4e-3  };
  double ifRanges[vforceSize]       = {  25e-3, 20e-3, 3.0e-3,   3.5e-3,   22e-3 };
  double imRanges[vforceSize]       = {  22e-3, 18e-3, 3.2e-3,   3.6e-3,   18e-3 };
  double imRangesChange[vforceSize] = {  24e-3, 19e-3, 3.5e-3,   3.7e-3,   20e-3 };
  double imExpectRanges[vforceSize] = {  25e-3, 25e-3, 4.096e-3, 4.096e-3, 25e-3 };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const percent(hwReadPct); // 15 % of expected value

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const fvmvPins(fvmvPinNames[loopIdx]);
    PinML const fimiPins(fimiPinNames[loopIdx]);
    PinML const bothPins(fvmvPins + fimiPins);

    FloatM1D vUtlVoidM1D(fvmvPins.GetNumPins());
    vUtlVoidM1D = UTL_VOID;
    FloatM1D iUtlVoidM1D(fimiPins.GetNumPins());
    iUtlVoidM1D = UTL_VOID;

    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
    VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(bothPins, VI_GATE_ON);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        const double vForce(vForces[forceIdx]);
        const double vfRange(vfRanges[forceIdx]);
        const double vmRange(vmRanges[forceIdx]);
        const double vmRangeChange(vmRangesChange[forceIdx]);
        const double iForce(iForces[forceIdx]);
        const double ifRange(ifRanges[forceIdx]);
        const double imRange(imRanges[forceIdx]);
        const double imRangeChange(imRangesChange[forceIdx]);
        const double imExpectRange(imExpectRanges[forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_FVMV_FIMI) {
          std::cout << "FVMV_FIMI"
            << ": fvmvPins = " << fvmvPins
            << ", fimiPins = " << fimiPins
            << ", vForce = "   << vForce
            << ", vfRange = "  << vfRange
            << ", vmRange = "  << vmRange
            << ", iForce = "   << iForce
            << ", ifRange = "  << ifRange
            << ", imRange = "  << imRange
            << std::endl;
        }
        VI.InitializeMeasure(bothPins);
        // Clamp/Force setup
        VI.Force(fvmvPins, VI_FORCE_I, (vForce < 0.0 ? -1 : 1) * (ifRange*2.5/100.0), ifRange, MAX_VCLAMP, MIN_VCLAMP);
        VI.Force(fimiPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP, MIN_VCLAMP);
        VI.Force(fvmvPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
        delayMgr.Wait(0.1);
        FloatM1D vExpect(fvmvPins.GetNumPins());
        vExpect = isSim() ? 0.0 : vForce;
        FloatM1D iExpect(fimiPins.GetNumPins());
        iExpect = isSim() ? 0.0 : iForce;

        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          int const measSample(measSamples[sampleIdx]);
          int const measSampleChange(measSamplesChange[sampleIdx]);

          // start measure voltage
          VI.StartMeasure(
            fvmvPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vmRange,
            measSample,
            10e-6);
          CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fvmvPins));
          CHECK_EQUAL(false, VI.Wait(fvmvPins));

          // start measure voltage
          VI.StartMeasure(
            fimiPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            ifRange,
            measSample,
            10e-6);
          CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(fimiPins));
          CHECK_EQUAL(false, VI.Wait(fimiPins));

          CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(bothPins));

          FloatM1D vResolution(fvmvPins.GetNumPins());
          // if the voltage force is less than 200 mV, set the resoluation to 200 mV
          vResolution = fabs(vForce) < 0.200 ? 0.200 : fabs(vForce) * percent;
          FloatM1D iResolution(fimiPins.GetNumPins());
          iResolution = fabs(iForce) * percent;

          FloatM1D vResults;
          UnsignedM1D vResultsUnsigned;
          FloatM1D iResults;
          UnsignedM1D iResultsUnsigned;

          Breakpoint("Before_ReadMeasure");

          int const numVForcePins(fvmvPins.GetNumPins());
          FloatM1D vForceM1D(numVForcePins);
          FloatM1D iClampM1D(numVForcePins);
          BoolM1D iSinkEnableM1D(numVForcePins);
          BoolM1D iSrcEnableM1D(numVForcePins);
          int const numIForcePins(fimiPins.GetNumPins());
          FloatM1D iForceM1D(numIForcePins);
          FloatM1D iRangeM1D(numIForcePins);
          FloatM1D ifRangeM1D(numIForcePins);
          FloatM1D imRangeM1D(numIForcePins);
          FloatM1D vClampLoM1D(numIForcePins);
          FloatM1D vClampHiM1D(numIForcePins);

          readPmuVForce(fvmvPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          CHECK_CLOSE(vForce, vForceM1D, fabs(vForce) * percent);
          CHECK_CLOSE(MAX_ICLAMP, iClampM1D, MAX_ICLAMP * percent);
          bool iClampExpect((ifRange > IRANGE_4p096mA || isSim()) ? true : false);
          if (vForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuVForce(fimiPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          iClampExpect = true;
          if (iForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuIForce(fimiPins, iForceM1D, iRangeM1D, vClampLoM1D, vClampHiM1D);
          CHECK_CLOSE(iForce, iForceM1D, fabs(iForce) * hwReadPct);
          CHECK_CLOSE(imExpectRange, iRangeM1D, fabs(imExpectRange) * hwReadPct);
          CHECK_CLOSE(MIN_VCLAMP, vClampLoM1D, fabs(MIN_VCLAMP) * hwReadPct);
          CHECK_CLOSE(MAX_VCLAMP, vClampHiM1D, fabs(MAX_VCLAMP) * hwReadPct);

          readPmuIrange(fimiPins, ifRangeM1D, imRangeM1D);
          CHECK_CLOSE(imExpectRange, ifRangeM1D, fabs(imExpectRange) * hwReadPct);
          CHECK_CLOSE(imExpectRange, imRangeM1D, fabs(imExpectRange) * hwReadPct);

          // read measure voltage
          VI.ReadMeasureCount(fvmvPins, vResultsUnsigned, vUtlVoidM1D);
          CHECK_EQUAL(1, vResultsUnsigned);
          VI.ReadMeasureAverage(fvmvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fvmvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // read measure current
          VI.ReadMeasureCount(fimiPins, iResultsUnsigned, iUtlVoidM1D);
          CHECK_EQUAL(1, iResultsUnsigned);
          VI.ReadMeasureAverage(fimiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fimiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(iExpect, iResults, iResolution);

          // start auto measure
          VI.StartMeasure(fvmvPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
          CHECK_EQUAL(false, VI.Wait(fvmvPins));
          // read measure voltage
          VI.ReadMeasureAverage(fvmvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fvmvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // start auto measure
          VI.StartMeasure(fimiPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
          CHECK_EQUAL(false, VI.Wait(fimiPins));
          // read measure current
          VI.ReadMeasureAverage(fimiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fimiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(iExpect, iResults, iResolution);

          // change voltage measure range 
          VI.SetMeasureVRange(fvmvPins, vmRangeChange);
          CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(fvmvPins));

          VI.SetMeasureSamples(fvmvPins, measSampleChange);
          CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fvmvPins));
         
          // start and read measure voltage
          VI.MeasureVAverage(fvmvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fvmvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // change current measure range 
          VI.SetMeasureIRange(fimiPins, imRangeChange);
          CHECK_EQUAL(imExpectRange, VI.GetMeasureIRange(fimiPins));

          VI.SetMeasureSamples(fimiPins, measSampleChange);
          CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fimiPins));
         
          // start and read measure voltage
          VI.MeasureIAverage(fimiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fimiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMV_FIMI);
          CHECK_CLOSE(iExpect, iResults, iResolution);
        }
        VI.Force(fvmvPins, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
        VI.Force(fimiPins, VI_FORCE_I, 0.0, ifRange, MAX_VCLAMP, MIN_VCLAMP);
      }
    }
    VI.Disconnect(bothPins);
    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  }
}
#endif

#if ENABLE_FVMI_FIMV
// Test the Measure Rountines:
// - force voltage and measure current with CPU Trigger
// - force current and measure voltage with CPU trigger
TEST(FVMI_FIMV)
{
  std::cout << "Running FVMI_FIMV ..." << std::endl;

  PinML pins("AllPins");

  enum { vforceSize = 6, measSampleSize = 2, measMethodSize = 2 };

  const char * fimvPinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * fvmiPinNames[loopSize] = {"RXp", "RXn", "TXp", "TXn"};

  // fail: fv=-0.4V & fi=2mA or fv=-0.6V & fi=2mA
  // pass: fv=-0.4V & fi=1mA or fv=-0.2V & fi=2mA

  double vForces[vforceSize]        = {  1.75,   1.0,    0.5,      0.0,      2.5,      0.0   };
  double vfRanges[vforceSize]       = {  2.4,    2.4,    2.4,      3.4,      2.6,      3.4   };
  double vmRanges[vforceSize]       = {  2.4,    2.4,    2.4,      3.4,      2.8,      3.5   };
  double vmRangesChange[vforceSize] = {  3.4,    3.4,    3.5,      3.5,      3.3,      3.5   };

  double iForces[vforceSize]        = { -6e-3,  -5e-3,  -3e-3,     2e-3,    -400e-6,   5e-3  };
  double ifRanges[vforceSize]       = {  25e-3,  20e-3,  3.0e-3,   3.1e-3,   3.0e-3,   22e-3 };
  double imRanges[vforceSize]       = {  22e-3,  18e-3,  3.2e-3,   3.3e-3,   400e-6,   18e-3 };
  double imRangesChange[vforceSize] = {  24e-3,  19e-3,  3.5e-3,   3.6e-3,   408e-6,   20e-3 };
  double ifExpectRanges[vforceSize] = {  25e-3,  25e-3,  4.096e-3, 4.096e-3, 4.096e-3, 25e-3 };
  double imExpectRanges[vforceSize] = {  25e-3,  25e-3,  4.096e-3, 4.096e-3, 409.6e-6, 25e-3 };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const percent(0.30); // 30 % of expected value

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const fimvPins(fimvPinNames[loopIdx]);
    PinML const fvmiPins(fvmiPinNames[loopIdx]);
    PinML const bothPins(fimvPins + fvmiPins);

    FloatM1D vUtlVoidM1D(fimvPins.GetNumPins());
    vUtlVoidM1D = UTL_VOID;
    FloatM1D iUtlVoidM1D(fvmiPins.GetNumPins());
    iUtlVoidM1D = UTL_VOID;

    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
    VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(bothPins, VI_GATE_ON);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        const double vForce(vForces[forceIdx]);
        const double vfRange(vfRanges[forceIdx]);
        const double vmRange(vmRanges[forceIdx]);
        const double vmRangeChange(vmRangesChange[forceIdx]);
        const double iForce(iForces[forceIdx]);
        const double ifRange(ifRanges[forceIdx]);
        const double imRange(imRanges[forceIdx]);
        const double imRangeChange(imRangesChange[forceIdx]);
        double const ifExpectRange(ifExpectRanges[forceIdx]);
        const double imExpectRange(imExpectRanges[forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_FVMI_FIMV) {
          std::cout << "FVMI_FIMV"
            << ": fimvPins = " << fimvPins
            << ", fvmiPins = " << fvmiPins
            << ", vForce = "   << vForce
            << ", vfRange = "  << vfRange
            << ", vmRange = "  << vmRange
            << ", iForce = "   << iForce
            << ", ifRange = "  << ifRange
            << ", imRange = "  << imRange
            << std::endl;
        }
        VI.InitializeMeasure(bothPins);
        // Clamp/Force setup
        VI.Force(fvmiPins, VI_FORCE_I, (vForce < 0.0 ? -1 : 1) * (ifRange*2.5/100.0), ifRange, MAX_VCLAMP, MIN_VCLAMP);
        VI.Force(fimvPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP, MIN_VCLAMP);
        VI.Force(fvmiPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
        delayMgr.Wait(0.1);
        FloatM1D vExpect(fvmiPins.GetNumPins());
        vExpect = isSim() ? 0.0 : vForce;
        FloatM1D iExpect(fimvPins.GetNumPins());
        iExpect = isSim() ? 0.0 : -iForce;

        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          int const measSample(measSamples[sampleIdx]);
          int const measSampleChange(measSamplesChange[sampleIdx]);

          // start measure voltage
          VI.StartMeasure(
            fimvPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vmRange,
            measSample,
            10e-6);
          CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fimvPins));
          CHECK_EQUAL(false, VI.Wait(fimvPins));

          // start measure voltage
          VI.StartMeasure(
            fvmiPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            imRange,
            measSample,
            10e-6);
          CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(fvmiPins));
          CHECK_EQUAL(false, VI.Wait(fvmiPins));

          CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(bothPins));

          int const numVForcePins(fvmiPins.GetNumPins());
          FloatM1D vForceM1D(numVForcePins);
          FloatM1D iClampM1D(numVForcePins);
          BoolM1D iSinkEnableM1D(numVForcePins);
          BoolM1D iSrcEnableM1D(numVForcePins);
          int const numIForcePins(fimvPins.GetNumPins());
          FloatM1D iForceM1D(numIForcePins);
          FloatM1D iRangeM1D(numIForcePins);
          FloatM1D ifRangeM1D(numIForcePins);
          FloatM1D imRangeM1D(numIForcePins);
          FloatM1D vClampLoM1D(numIForcePins);
          FloatM1D vClampHiM1D(numIForcePins);

          readPmuVForce(fvmiPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          CHECK_CLOSE(vForce, vForceM1D, fabs(vForce) * percent);
          CHECK_CLOSE(MAX_ICLAMP, iClampM1D, MAX_ICLAMP * percent);
          bool iClampExpect((ifRange > IRANGE_4p096mA || isSim()) ? true : false);
          if (vForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuIrange(fvmiPins, ifRangeM1D, imRangeM1D);
          CHECK_CLOSE(imExpectRange, ifRangeM1D, fabs(imExpectRange) * hwReadPct);
          CHECK_CLOSE(imExpectRange, imRangeM1D, fabs(imExpectRange) * hwReadPct);

          readPmuVForce(fimvPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
          iClampExpect = true;
          if (iForce < 0.0) {
            CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
          } else {
            CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
          }

          readPmuIForce(fimvPins, iForceM1D, iRangeM1D, vClampLoM1D, vClampHiM1D);
          CHECK_CLOSE(iForce, iForceM1D, fabs(iForce) * hwReadPct);
          // ifrange is same as imrange for this setup
          CHECK_CLOSE(ifExpectRange, iRangeM1D, fabs(ifExpectRange) * hwReadPct);
          CHECK_CLOSE(MIN_VCLAMP, vClampLoM1D, fabs(MIN_VCLAMP) * hwReadPct);
          CHECK_CLOSE(MAX_VCLAMP, vClampHiM1D, fabs(MAX_VCLAMP) * hwReadPct);

          // 15% of the force voltage
          FloatM1D vResolution(fimvPins.GetNumPins());
          // if the voltage force is less than 200 mV, set the resoluation to 200 mV
          vResolution = fabs(vForce) < 0.200 ? 0.200 : fabs(vForce) * percent;
          // 15% of the force current
          FloatM1D iResolution(fimvPins.GetNumPins());
          iResolution = fabs(iForce) * percent;

          FloatM1D vResults;
          UnsignedM1D vResultsUnsigned;
          FloatM1D iResults;
          UnsignedM1D iResultsUnsigned;

          // read measure voltage
          VI.ReadMeasureCount(fimvPins, vResultsUnsigned, vUtlVoidM1D);
          CHECK_EQUAL(1, vResultsUnsigned);
          VI.ReadMeasureAverage(fimvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fimvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // read measure current
          VI.ReadMeasureCount(fvmiPins, iResultsUnsigned, iUtlVoidM1D);
          CHECK_EQUAL(1, iResultsUnsigned);
          VI.ReadMeasureAverage(fvmiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fvmiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(iExpect, iResults, iResolution);

          // start auto measure
          VI.StartMeasure(fimvPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
          CHECK_EQUAL(false, VI.Wait(fimvPins));
          // read measure voltage
          VI.ReadMeasureAverage(fimvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fimvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // start auto measure
          VI.StartMeasure(fvmiPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
          CHECK_EQUAL(false, VI.Wait(fvmiPins));
          // read measure current
          VI.ReadMeasureAverage(fvmiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fvmiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(iExpect, iResults, iResolution);

          // change voltage measure range 
          VI.SetMeasureVRange(fimvPins, vmRangeChange);
          CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(fimvPins));

          VI.SetMeasureSamples(fimvPins, measSampleChange);
          CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fimvPins));
         
          // start and read measure voltage
          VI.MeasureVAverage(fimvPins, vResults, vUtlVoidM1D);
          dbgPrintResults(fimvPins, vResults, VI_MEASURE_V, vExpect, vResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(vExpect, vResults, vResolution);

          // change current measure range 
          VI.SetMeasureIRange(fvmiPins, imRangeChange);
          CHECK_EQUAL(imExpectRange, VI.GetMeasureIRange(fvmiPins));

          VI.SetMeasureSamples(fvmiPins, measSampleChange);
          CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fvmiPins));
         
          // start and read measure voltage
          VI.MeasureIAverage(fvmiPins, iResults, iUtlVoidM1D);
          dbgPrintResults(fvmiPins, iResults, VI_MEASURE_I, iExpect, iResolution, DBG_FVMI_FIMV);
          CHECK_CLOSE(iExpect, iResults, iResolution);
        }
        VI.Force(fvmiPins, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
        VI.Force(fimvPins, VI_FORCE_I, 0.0, ifRange, MAX_VCLAMP, MIN_VCLAMP);
      }
    }
    VI.Disconnect(bothPins);
    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  }
}
#endif

#if ENABLE_MSITE_FIMV
TEST(MSITE_FIMV)
{
  std::cout << "Running MSITE_FIMV ..." << std::endl;

  // smaller pin group is used for debugging
#if 0
  PinML const forcePins("port1_T1p");
  PinML const measPins ("port1_R1p");
  PinML const bothPins ("port1_T1p + port1_R1p");
#endif
#if 1
  PinML const forcePins("TXp");
  PinML const measPins ("RXp");
  PinML const bothPins ("TXp+RXp");
#endif

  int numImas(SYS.GetNumberOfIMAModules());
  int numSites(numImas > 1 ? 6 : 3);
  double *forces = new double[numSites];
  for (int si = 0; si < numSites; ++si)
  {
      switch (si % 3)
      {
          case 0: forces[si] = 0.5; break;
          case 1: forces[si] = 1.0; break;
          case 2: forces[si] = 1.1; break;
          default: break;
      }
  }
  FloatM forceM;
  double const ifRange(IRANGE_4p096mA);
 
  double const resolutionVal(hwReadPct * MAX_VMEAS_RANGE); // 15% of voltage range
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    if (getDebugBits() & DBG_MSITE_FIMV)
      std::cout << "Site=" << site << " force=" << forceM[site] << std::endl;
  }
    
  VI.InitializeMeasure(bothPins);
  VI.SetMeasureSamples(bothPins, 5);

  VI.SetMeasureIRange(forcePins, MAX_IRANGE);
  VI.SetMeasureVRange(measPins, MAX_VMEAS_RANGE);
  
  VI.SetClampsI(forcePins, MAX_ICLAMP, MIN_ICLAMP);
  VI.SetClampsV(measPins, MAX_VCLAMP, MIN_VCLAMP);

  VI.ForceV(forcePins, forceM, MAX_VFORCE_RANGE);
  VI.ForceI(measPins, 1e-6, ifRange);
    
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(VI.GetForceV(forcePins));
  VI.MeasureVAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_V, expectM1D, hwReadPct * expectM1D, DBG_MSITE_FIMV); 
  CHECK_CLOSE(expectM1D, resultM1D, hwReadPct * expectM1D);

  VI.StartMeasure(
    measPins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    MAX_VMEAS_RANGE,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(measPins));

  int const numPins(forcePins.GetNumPins());
  FloatM1D vForceM1D(numPins);
  FloatM1D iClampM1D(numPins);
  BoolM1D iSinkEnableM1D(numPins);
  BoolM1D iSrcEnableM1D(numPins);

  readPmuVForce(forcePins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
  CHECK_CLOSE(expectM1D, vForceM1D, expectM1D * hwReadPct);
  CHECK_CLOSE(MAX_ICLAMP, iClampM1D, MAX_ICLAMP * hwReadPct);
  // iclamps = MAX_ICLAMP
  bool iClampExpect(true);
  for (int siteIdx = 0; siteIdx < numSites; ++siteIdx) {
    double const vForce(forces[siteIdx]);
    if (vForce < 0.0) {
      CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
    } else {
      CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
    }
  }

  VI.ReadMeasureAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_V, expectM1D, hwReadPct * expectM1D, DBG_MSITE_FIMV);
  CHECK_CLOSE(expectM1D, resultM1D, hwReadPct * expectM1D);

  VI.ForceV(forcePins, 0.0, MAX_VFORCE_RANGE);
  VI.ForceI(measPins, 0.0, IRANGE_25mA);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(bothPins);
}
#endif

#if ENABLE_MSITE_FVMI
TEST(MSITE_FVMI)
{
  std::cout << "Running MSITE_FVMI ..." << std::endl;

  // smaller pin group is used for debugging
#if 0 
  PinML const forcePins("port1_T1p");
  PinML const measPins ("port1_R1p");
  PinML const bothPins ("port1_T1p + port1_R1p");
#endif
#if 1
  PinML const forcePins("TXp");
  PinML const measPins ("RXp");
  PinML const bothPins ("TXp+RXp");
#endif

  int numImas(SYS.GetNumberOfIMAModules());
  int numSites(numImas > 1 ? 6 : 3);
  double *forces = new double[numSites];
  double *ranges = new double[numSites];
  for (int si = 0; si < numSites; ++si)
  {
      switch (si % 3)
      {
          case 0: forces[si] = 400e-6; ranges[si] = IRANGE_409p6uA; break;
          case 1: forces[si] = 5e-3; ranges[si] = IRANGE_25mA; break;
          case 2: forces[si] = 1e-3; ranges[si] = IRANGE_4p096mA; break;
          default: break;
      }
  }
  FloatM forceM;
  FloatM rangeM;
    
  unsigned int const numPins(measPins.GetNumPins());
  FloatM1D resolutionM1D(numPins);
  FloatM1D imExpectRangeM1D(numPins);
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    rangeM[site] = ranges[j];
    for (int i = 0; i < numPins; ++i) {
      resolutionM1D[site][i] = hwReadPct * rangeM[site]; // 15% of the current range
      imExpectRangeM1D[site][i] = rangeM[site];
    }
    if (getDebugBits() & DBG_MSITE_FVMI)
      cout << "Site=" << site << " force=" << forceM[site]
        << " forceRange=" << rangeM[site] << endl;
  }
    
  VI.InitializeMeasure(bothPins);
  VI.SetMeasureSamples(bothPins, 5);

  VI.SetMeasureVRange(forcePins, MAX_VFORCE_RANGE);
  VI.SetMeasureIRange(measPins, IRANGE_25mA);
  
  VI.SetClampsV(forcePins, MAX_VCLAMP, MIN_VCLAMP);
  VI.SetClampsI(measPins, MAX_ICLAMP, MIN_ICLAMP);

  VI.ForceI(forcePins, forceM, rangeM);
  VI.ForceV(measPins, 1e-6, MAX_VFORCE_RANGE);
    
    
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);

  VI.SetMeasureIRange(measPins, rangeM);
  CHECK_CLOSE(imExpectRangeM1D, VI.GetMeasureIRange(measPins), 1e-10);

  FloatM1D ifRangeTestM1D(numPins);
  FloatM1D imRangeTestM1D(numPins);
  readPmuIrange(measPins, ifRangeTestM1D, imRangeTestM1D);
  CHECK_CLOSE(imExpectRangeM1D, imRangeTestM1D, imExpectRangeM1D * hwReadPct);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(-1 * VI.GetForceI(forcePins));
  FloatM1D ifExpectM1D(VI.GetForceI(forcePins));
  FloatM1D ifExpectRangeM1D(VI.GetMeasureIRange(forcePins));
  VI.MeasureIAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_I, expectM1D, resolutionM1D, DBG_MSITE_FVMI); 
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.StartMeasure(
    measPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    rangeM,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(measPins));

  FloatM1D iForceM1D(numPins);
  FloatM1D iRangeM1D(numPins);
  FloatM1D vClampLoM1D(numPins);
  FloatM1D vClampHiM1D(numPins);

  readPmuIForce(forcePins, iForceM1D, iRangeM1D, vClampLoM1D, vClampHiM1D);
  CHECK_CLOSE(ifExpectM1D, iForceM1D, ifExpectM1D * hwReadPct);
  CHECK_CLOSE(ifExpectRangeM1D, iRangeM1D, ifExpectRangeM1D * hwReadPct);
  CHECK_CLOSE(MIN_VCLAMP, vClampLoM1D, fabs(MIN_VCLAMP) * hwReadPct);
  CHECK_CLOSE(MAX_VCLAMP, vClampHiM1D, MAX_VCLAMP * hwReadPct);

  VI.ReadMeasureAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_I, expectM1D, resolutionM1D, DBG_MSITE_FVMI);
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.ForceI(forcePins, 0.0, IRANGE_25mA);
  VI.ForceV(measPins, 0.0, MAX_VFORCE_RANGE);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(bothPins);
}
#endif

#if ENABLE_FVMV_DC
TEST(FVMV_DC) 
{
  std::cout << "Running FVMV_DC ..." << std::endl;

  if (getDebugBits() & DBG_DC)
    printf ("\nVFVM DC Test...\n");

  PinML pins("AllPins");

  const char * fvmvPinNames[loopSize] = {"TXp", "TXn", "RXp", "RXn"};
  const char * fimiPinNames[loopSize] = {"RXp", "RXn", "TXp", "TXn"};
  double const vForce(1.75 V);
  double const iForce(-6e-3);
  double const ifRange(25e-3);
  double const iClamp(30e-3);
  double const resolutionVal(hwReadPct * vForce);
  double const highLimit(vForce + resolutionVal);
  double const lowLimit(vForce - resolutionVal);

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Disconnect(pins);
    
  // Setup an initial condition
  VI.SetMeasureIRange (pins, 25e-3);
  VI.ForceV(pins, 0.0);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  for (int loopIdx = 0; loopIdx < loopSize; ++loopIdx) {
    PinML const fvmvPins(fvmvPinNames[loopIdx]);
    PinML const fimiPins(fimiPinNames[loopIdx]);
    PinML const bothPins(fvmvPins + fimiPins);

    // set up test pins to force a small bias current and the the load pins force a load current
    VI.Force(fvmvPins, VI_FORCE_I, (ifRange*2.5/100.0), ifRange, MAX_VCLAMP, MIN_VCLAMP);
    VI.Force(fimiPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP, MIN_VCLAMP);

    // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, 
    //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
    DCTEST.Setup (
      fvmvPins,
      VI_FORCE_V, 
      vForce,
      3 V, 
      VI_MEASURE_V,
      3 V,
      iClamp,
      -iClamp, 
      highLimit,
      lowLimit);

    // Test parallel:
    // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, 
    //             MeasureDelay, Average, Results, SimulatedValue
    FloatM1D measurements;
    DCTEST.Measure (
      fvmvPins,
      MEASURE_PARALLEL,
      OPTIMIZE_FOR_SPEED,
      VI_NO_BREAK, 
      0 sec,
      UTL_VOID,
      512,
      measurements,
      vForce);                  

    int const numPins(fvmvPins.GetNumPins());
    FloatM1D vForceM1D(numPins);
    FloatM1D iClampM1D(numPins);
    BoolM1D iSinkEnableM1D(numPins);
    BoolM1D iSrcEnableM1D(numPins);
    readPmuVForce(fvmvPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
    CHECK_CLOSE(vForce, vForceM1D, fabs(vForce) * hwReadPct);
    CHECK_CLOSE(iClamp, iClampM1D, iClamp * hwReadPct);
    bool iClampExpect(true); // iclamp enable when forcing current
    if (vForce < 0.0) {
      CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
    } else {
      CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
    }

    if (getDebugBits() & DBG_DC)
      IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(fvmvPins) && measurements < DCTEST.GetHighLimits(fvmvPins));

    // Test serial: 
    DCTEST.Measure (
      fvmvPins,
      MEASURE_SERIAL,
      OPTIMIZE_FOR_ACCURACY,
      VI_NO_BREAK, 
      0 sec,
      UTL_VOID,
      512,
      measurements,
      vForce);                  
	
    if (getDebugBits() & DBG_DC)
      IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(fvmvPins) && measurements < DCTEST.GetHighLimits(fvmvPins));

    VI.Gate(fvmvPins, VI_GATE_OFF_LOZ);

    VI.Disconnect(fvmvPins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (fvmvPins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(1.75 V, info.ForceValues, 1 uV);
    CHECK_CLOSE(3 V, info.ForceRanges, 1 uV);
    CHECK_CLOSE(3 V, info.MeasureRanges, 1 uV);
    CHECK_CLOSE(-30 mA, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(-30 mA, VI.GetClampImin(fvmvPins), 1 uA);
    CHECK_CLOSE(30 mA, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(30 mA, VI.GetClampImax(fvmvPins), 1 uA);
    CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
  }
}
#endif

