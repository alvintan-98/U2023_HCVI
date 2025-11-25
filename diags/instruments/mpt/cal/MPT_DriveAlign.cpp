//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_DriveAlign.cpp
// Description:
//             Implementation of the class for the MPT board drive signal alignment
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_DriveAlign.h"  //class definition.
#include <math.h>

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h" // For instrument table access.

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "common/MPT_CalfileTask.h"
#include "MPT_CalSupport.h"

#include "common/MPT_LevelsUtil.h"

#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  //for MainStreet access.
#include "config/phx_lbrd_mainstreet/MP1_TcalFB.h"  // for MP1_TcalFB
#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "dcvFindLib.h"
#include "MPT_TCalCommon.h"  //for MPT_TCalFreqs

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
    MP1SetPeriod *setPerObj(MP1SetPeriod::instance());

    const signed int FAIL_MAX = (PE_CAL_FAIL_CNT_FAIL_CNT >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET) + 1;
    const signed int HALF_FAIL = FAIL_MAX / 2;

    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB = NULL;

    //Map to store pointers to finger cards, indexed by slot number
    std::map <int, MP1_TcalFB*> fingerMap;

    std::map <int, int>  initTXBitShifts;

    int _stDlyMin = 2000;  //what is the allowable minium STARTUP_DLY in our searches?


 static bool readRegs(Core::Resource &rsrc)
  {
    bool status=true;
    unsigned int regArr[]={PE_TX_FRC_MODE,PE_TX_FRC,VGEN_CSR,TX_T0_OFFSET_PE,RX_CLK_DIV_OS,PE_TX_PHASE,PE_RX_PHASE,RX_CLK_DIV_OS,
                           PE_DRV_CTL,STARTUP_DLY,T0_OFFSET_CM,RX_T0_OFFSET_CM,TX_PORT2PORT_DESKEW,RX_PORT2PORT_DESKEW,PE_TX_BIT_SHIFT,
                           PE_RX_BIT_SHIFT,TX_CLK_DIV_OS,RX_CLK_DIV_OS,TX_CLK_DLY_OS,RX_CLK_DLY_OS,TX_PE_PHASE_ADJ,PE_CH_DA_PATH_CTL,
                           PE_CH_CMP_PATH_CTL,PE_CAL_CTL,CLKDIV_CTL,RX_T0_OFFSET_PE,TGEN_MOON_REF50_CNT,CLKDIV_CTL,REPDEC_RATE, RT_DELAY,
                           TGEN_CTL,TGEN_MOON_DDS_CNT,TGEN_MOON_FAIL_CNT,SEQ_CLK_CSR,REPDEC_RATE,TGEN_MOON_REF50_CNT,TGEN_MOON_CAL_CNT,
                           TX_PIN2PIN_DESKEW,PE_CH_EN_DLY,PE_CH_CMP_DLY,PE_CH_DA_DLY,TX_PE_CLK_DLY_ADJ,RX_PE_CLK_DLY_ADJ,RX_PE_PHASE_ADJ,
                           PE_CEN_FN_DLY_DAC_CTL,PE_CH_EN_PATH_CTL};


    string regArrName[]={"PE_TX_FRC_MODE","PE_TX_FRC","VGEN_CSR","TX_T0_OFFSET_PE","RX_CLK_DIV_OS","PE_TX_PHASE","PE_RX_PHASE","RX_CLK_DIV_OS",
                         "PE_DRV_CTL","STARTUP_DLY","T0_OFFSET_CM","RX_T0_OFFSET_CM","TX_PORT2PORT_DESKEW","RX_PORT2PORT_DESKEW","PE_TX_BIT_SHIFT",
                         "PE_RX_BIT_SHIFT","TX_CLK_DIV_OS","RX_CLK_DIV_OS","TX_CLK_DLY_OS","RX_CLK_DLY_OS","TX_PE_PHASE_ADJ","PE_CH_DA_PATH_CTL",
                         "PE_CH_CMP_PATH_CTL","PE_CAL_CTL","CLKDIV_CTL","RX_T0_OFFSET_PE","TGEN_MOON_REF50_CNT","CLKDIV_CTL","REPDEC_RATE", "RT_DELAY",
                         "TGEN_CTL","TGEN_MOON_DDS_CNT","TGEN_MOON_FAIL_CNT","SEQ_CLK_CSR","REPDEC_RATE","TGEN_MOON_REF50_CNT","TGEN_MOON_CAL_CNT",
                         "TX_PIN2PIN_DESKEW","PE_CH_EN_DLY","PE_CH_CMP_DLY","PE_CH_DA_DLY","TX_PE_CLK_DLY_ADJ","RX_PE_CLK_DLY_ADJ","RX_PE_PHASE_ADJ",
                         "PE_CEN_FN_DLY_DAC_CTL","PE_CH_EN_PATH_CTL" };



    int regArrLength = (sizeof( regArr))/(sizeof(regArr[0]));
    std::cout << " regArrLength"<<regArrLength<<std::endl;
    //----------------------------------------------------
    // ReadRegs
    //----------------------------------------------------
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());
    int slot  =0;
    for (Core::RsrcItemIter  rItr(rsrc); !rItr.atEnd(); ++rItr)
      {
        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        slot  = rItr.getSlotId();
        int chNum = rItr.getInstrRelativeId();

        if ((chNum!=0)&&(chNum!=11))
          continue;

        std::cout << " Slot ="<< slot<< " chNum  ="<<chNum <<std::endl;

        for (int i=0; i<regArrLength; i++){
          int rd = reg.read(regArr[i]);
          std::cout <<regArrName[i]<<" 0x"<<std::hex << regArr[i] <<" = 0x"<< rd  <<std::dec<<std::endl;
        }

      }

    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0 /*seg0*/));
    reg.setRegisterBus( regBus  );
    // Clear the previous Msync data before reading it.  Writing anything
    // to the DAT field should clear LAST.
    int rd1= reg.read(LTXC::PHX_MP1::SEG0::CPIN::EMSYNC_OP);

    std::cout <<" Seg0::EMSYNC_OP= 0x"<<std::hex << rd1  <<std::dec<<std::endl;


    return status;
  }


/************************************************************************
 * Pattern Sequencer Setup:
 ************************************************************************/
static bool SeqSetup(Core::Resource &rsrc)
{
  bool status=true;

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // Disable force mode if in effect
    // reg.write(PE_TX_FRC_MODE, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);

  }

  return status;
}
  // return true if chNum is Atx chan
  bool checkifchAtx(int chNum){
    int atxCh[]={10,11,22,23,34,35,46,47,58,59,70,71,82,83};
    int arrLength = sizeof(atxCh)/sizeof(atxCh[0]);
    for (int i=0; i< arrLength; i++)
      if (chNum ==atxCh[i])
        return true;

    return false;
  }

#if 0
  /************************************************************************
   * change polarity:
   ************************************************************************/
  void changePol(utl_IPinML& iPins, bool isHigh /*false=fea*/)
  {
    //----------------------------------------------------
    // change polarity
    //----------------------------------------------------
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
      {
        Core::Resource thisSegRsrc (*segItr);
        reg.setResource(thisSegRsrc);

        if (isHigh){
          reg.write(PE_CH_DA_PATH_CTL,
                    PE_CH_DA_PATH_CTL_1_2_POL_WE | PE_CH_DA_PATH_CTL_1_2_POL );

           //configure the Drive Data Differential N channels to invert it's pins.
          Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
          diffNegRsrcs &= thisSegRsrc; // only select this segment.
          reg.setResource(diffNegRsrcs);
          // Data Path Ctl
          reg.write(PE_CH_DA_PATH_CTL,
                    PE_CH_DA_PATH_CTL_1_2_POL_WE );
        }//if (isHigh)
        else
          {
          reg.write(PE_CH_DA_PATH_CTL,
                    PE_CH_DA_PATH_CTL_1_2_POL_WE );

           //configure the Drive Data Differential N channels to not invert. Here we are measuring the FEA
          Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
          diffNegRsrcs &= thisSegRsrc; // only select this segment.
          reg.setResource(diffNegRsrcs);
          // Data Path Ctl
          reg.write(PE_CH_DA_PATH_CTL,
                    PE_CH_DA_PATH_CTL_1_2_POL_WE | PE_CH_DA_PATH_CTL_1_2_POL);

          }
      }
}
#endif

  struct dlyDat
  {
      int trefDly;
      int stDly;
      int bitShift;
      double totDly;
  };

    bool _trefSpecial = false;

    std::map <int, dlyDat> txPortDlyDat;
    std::map <int, dlyDat> atxPortDlyDat;


    const int DRIVE_ALIGN_DEBUG_INFO = 0x1;

    const int DRIVE_ALIGN_DEBUG_SEARCH_1 = 0x2;
    const int DRIVE_ALIGN_DEBUG_SEARCH_2 = 0x4;

    const int DRIVE_ALIGN_DEBUG_LEVELS = 0x8;

    const int DRIVE_ALIGN_DEBUG_PORT_ADJ = 0x10;
    const int DRIVE_ALIGN_DEBUG_BITCELL_ADJ = 0x20;

    const int DRIVE_ALIGN_DEBUG_REG_DUMP = 0x40;

    const int DRIVE_ALIGN_VERIFY_DEBUG_1 = 0x80;  //128
    const int DRIVE_ALIGN_VERIFY_DEBUG_2 = 0x100;  //256
    const int DRIVE_ALIGN_VERIFY_PIN_DAT = 0x200;  //512

    bool _logMoreStdfData = false;
    DCV::DLOG_UNIT_ENUM _dlogUnitType = DCV::DLOG_UNIT_INT;

//Fail  TestID  Slot Chan
//     560000000   9   0  Check Finger Board

// HighSpeed reference comparator
//     TestID     Slot Chan    Actual            Lower       Upper
//     560000000   5   0        1494             1300        1700  Binary search
//     560000100   5   0    1.494000 V       1.300000    1.700000  Matching Comp level @ 1.5v

//Subtest: Find Tref using STARTUP_DLY 

//Fail  TestID  Slot Chan     Actual            Lower       Upper
//     560010000   9   0        4438                0       12287  Binary search

//Fail  TestID  Slot Chan     Actual           Target       Lower       Upper
//     560013000   9   0      4436.0           6143.0         0.0     12287.0  STARTUP_DLY delay found to match with Tref
//     560010000   9  10        4847             none           0       12287  Binary search
//     560013000   9  10      4847.0           6143.0         0.0     12287.0  STARTUP_DLY delay found to match with Tref

// Bit cell adjust 
//     560100100   9   0        12.0              7.0         3.0        13.0  Adjust TX Bit Cell Vernier0 whole UI -- Freq = 533MHz (1.875000nS per)
//     560200100   9   0        12.0              7.0         3.0        13.0  Adjust TX Bit Cell Vernier0 whole UI -- Freq = 640MHz (1.562500nS per)
//     560300100   9   0        12.0              7.0         3.0        13.0  Adjust TX Bit Cell Vernier0 whole UI -- Freq = 800MHz (1.250000nS per)
//     560400100   9   0        12.0              7.0         3.0        13.0  Adjust TX Bit Cell Vernier0 whole UI -- Freq = 1066MHz (0.937500nS per)
//     560101100   9  10        12.0              7.0         3.0        13.0  Adjust ALT TX Bit Cell Vernier0 whole UI -- Freq = 533MHz (1.875000nS per)
//     560201100   9  10        12.0              7.0         3.0        13.0  Adjust ALT TX Bit Cell Vernier0 whole UI -- Freq = 640MHz (1.562500nS per)
//     560301100   9  10        12.0              7.0         3.0        13.0  Adjust ALT TX Bit Cell Vernier0 whole UI -- Freq = 800MHz (1.250000nS per)
//     560401100   9  10        11.0              7.0         3.0        13.0  Adjust ALT TX Bit Cell Vernier0 whole UI -- Freq = 1066MHz (0.937500nS per)

//     560010000   9   0        2391             none           0       12287  Binary search
//     560013100   9   0      2387.0           6143.0         0.0     12287.0  Re-check STARTUP_DLY delay match with Tref
//     560010000   9  10        2806             none           0       12287  Binary search
//     560013100   9  10      2804.0           6143.0         0.0     12287.0  Re-check STARTUP_DLY delay match with Tref

//Subtest: Port-To-Port de-skew

//Fail  TestID  Slot Chan     Actual            Lower       Upper
//     560020000   9   0        1349                0        4095  Binary search
//     560020000   9   0      1350.0           2047.0         0.0      4095.0  Adjusting Port2PortDeskew
//     560020000   9   1        1376             none           0        4095  Binary search
//     560020000   9   1      1376.0           2047.0         0.0      4095.0  Adjusting Port2PortDeskew
 
// Calibrate Pin2Pin skew
//     TestID  Slot Chan     Actual            Lower       Upper
//     560020000   5   0        1376                0        4095  Binary search
//     560020100   5   0        1378                0        4095  Adjusting Port2PortDeskew
//     560020000   5   1        1364                0        4095  Binary search
//     560020100   5   1        1362                0        4095  Adjusting Port2PortDeskew

//     560020320   9   0         930             none           0        2000  Delta of all passing Port2Port; MinPin = 16 MinVal= 1222, MaxPin = 59 MaxVal = 2152

//     560100000   9   0        12.0              7.0         3.0        13.0  TX Bit Cell Vernier0 whole UI -- Freq = 533MHz (1.875000nS per)
//     560200000   9   0        12.0              7.0         3.0        13.0  TX Bit Cell Vernier0 whole UI -- Freq = 640MHz (1.562500nS per)
//     560300000   9   0        12.0              7.0         3.0        13.0  TX Bit Cell Vernier0 whole UI -- Freq = 800MHz (1.250000nS per)
//     560400000   9   0        12.0              7.0         3.0        13.0  TX Bit Cell Vernier0 whole UI -- Freq = 1066MHz (0.937500nS per)

//     560101000   9  10        12.0              7.0         3.0        13.0  ALT TX Bit Cell Vernier0 whole UI -- Freq = 533MHz (1.875000nS per)
//     560201000   9  10        12.0              7.0         3.0        13.0  ALT TX Bit Cell Vernier0 whole UI -- Freq = 640MHz (1.562500nS per)
//     560301000   9  10        12.0              7.0         3.0        13.0  ALT TX Bit Cell Vernier0 whole UI -- Freq = 800MHz (1.250000nS per)
//     560401000   9  10        11.0              7.0         3.0        13.0  ALT TX Bit Cell Vernier0 whole UI -- Freq = 1066MHz (0.937500nS per)

//     560020100   9   0      3090.0           2047.0         0.0      4095.0  Saving Port2Port Tx to calStruct -240Lsb 
//     560020400   9  10      3608.0           2047.0         0.0      4095.0  Saving Port2Port Atx to calStruct -240Lsb 


//Subtest: Pin-To-Pin FD de-skew

//Fail  TestID  Slot Chan     Actual            Lower       Upper
//     560020000   9   0         113                0         511  Binary search
//     560021000   9   0       115.0            255.0         0.0       511.0  Pin2Pin skew
//     560020000   9   1         138             none           0         511  Binary search
//     560021000   9   1       141.0            255.0         0.0       511.0  Pin2Pin skew

//     560020340   5   0         114             none           0         200  Delta of all passing Pin2Pin; Pin=82 MinVal= 69, Pin=9 MaxVal=183

//Subtest: Pin-To-Pin FEA de-skew

//Fail  TestID  Slot Chan     Actual           Target       Lower       Upper
//     560022000   9   0        19.0             15.0         0.0        31.0  Pin2Pin skew FEA
//     560022000   9   1        13.0             15.0         0.0        31.0  Pin2Pin skew FEA
//     560022000   9   2         9.0             15.0         0.0        31.0  Pin2Pin skew FEA
//     560022000   9   3        18.0             15.0         0.0        31.0  Pin2Pin skew FEA

//     560020360   9   0          16             none           0          28  Delta of all passing FEA Pin2Pin; MinPin = 2 MinVal = 9, MaxPin = 57 MaxVal = 25

//Subtest: Driver Enable de-skew

//Fail  TestID  Slot Chan     Actual            Lower       Upper
//     560030200   9   0          95                0         511  Binary search
//     560030210   9   0          97                0         511  Enable E_Fd Off to Hi
//     560030200   9   1          82                0         511  Binary search
//     560030210   9   1          82                0         511  Enable E_Fd Off to Hi
//     560030260   9   0          96                0         200  Delta of all passing Pin2Pin Enable E_Fd Off to Hi; Pin=7 MinVal= 56, Pin=12 MaxVal=152

//     560030410   9   0          14                0          31  Enable E_FEA Hi to Off
//     560030410   9   1          12                0          31  Enable E_FEA Hi to Off
//     560030410   9   2          14                0          31  Enable E_FEA Hi to Off
//     560030410   9   3           6                0          31  Enable E_FEA Hi to Off

//     560030460   9   0          17                0          28  Delta of all passing Pin2Pin Enable E_FEA Hi to Off; Pin=30 MinVal= 4, Pin=48 MaxVal=21

//     560030600   9   0          89                0         511  Binary search
//     560030610   9   0          93                0         511  Enable E_Fd Off to Lo
//     560030600   9   1          74                0         511  Binary search
//     560030610   9   1          74                0         511  Enable E_Fd Off to Lo

//     560030660   9   0          96                0         200  Delta of all passing Pin2Pin Enable E_Fd Off to Lo; Pin=4 MinVal= 55, Pin=24 MaxVal=151

//     560030810   9   0          15                0          31  Enable E_FEA Lo to Off
//     560030810   9   1          16                0          31  Enable E_FEA Lo to Off
//     560030810   9   2          17                0          31  Enable E_FEA Lo to Off
//     560030810   9   3          10                0          31  Enable E_FEA Lo to Off

//     560030860   9   0          16                0          28  Delta of all passing Pin2Pin Enable E_FEA Lo to Off; Pin=52 MinVal= 5, Pin=60 MaxVal=21

//     560031000   9   0        95.0            255.0         0.0       511.0  Saving Enable Fd Average between hi and Lo to CalFile
//     560030001   9   0        14.0             15.0         0.0        31.0  Saving Enable FEA Average between hi and Lo to CalFile

//Verify
// Find Tref using STARTUP_DLY 
//     TestID  Slot Chan     Actual            Lower       Upper
//     560010000   5   0          -1               -1       12287  Didn't find edge, incrementing TREF
//     560010000   5   0        1518                0       12287  Binary search
//     560010100   5   0        1518                0       12287  STARTUP_DLY delay found to match with Tref

// Verify Pin2Pin skew
//     TestID  Slot Chan     Actual           Target       Lower       Upper
//     560100000   5   0        41.4 pSec         0.0         0.0       300.0  Linear search usinsg TREF
//     560101000   5   0        32.2 pSec         0.0         0.0       100.0  Port spread
//     560102000   5   0       156.4 pSec         0.0         0.0       200.0  Overall spread

//NOTE: For verify:
//   Per-pin logging for 560100000 add channel
//   Per-port logging for both 560100000 and 560101000 add port # * 100

    const int DRIVE_ALIGN_PORT2PORT_TID = 0;
    const int DRIVE_ALIGN_PIN2PIN_FD_TID = 1000;
    const int DRIVE_ALIGN_PIN2PIN_FEA_TID = 2000;
    const int DRIVE_ALIGN_STARTUP_DLY_SRCH_TID = 3000;

    const int DRIVE_ALIGN_COMP_DAC_CAL_TID = 0;
    const int DRIVE_ALIGN_STARTUP_DLY_TID = 10000;
    const int DRIVE_ALIGN_DRIVE_DESKEW_TID = 20000;
    const int DRIVE_ALIGN_ENABLE_DESKEW_TID = 30000;

    const int DRIVE_ALIGN_VRF_PORT_SPREAD_TID = 1000;
    const int DRIVE_ALIGN_VRF_OVRALL_SPREAD_TID = 2000;

    const int DRIVE_ALIGN_DRIVE_VRF_TID = 1000000;
    const int DRIVE_ALIGN_ENABLE_VRF_TID = 2000000;

    const int DRIVE_ALIGN_BITCELL_ADJ_BASE_TID = 100000; 
    const int DRIVE_ALIGN_BITCELL_ADJ_ATX_TID = 1000; 

    const int DEFAULT_TX_BIT_SHIFT_OFFSET = 0;
    int _txBitShiftOffset = 0;

    enum  driveAlignTasks {
	driveAlignDeSkew = 0,
	driveAlignVerify
    };

    int _driveAlignTaskType = driveAlignDeSkew;

    typedef struct
    {
	int minVal;
	int minChan;
	int maxVal;
	int maxChan;
    } portData;

    bool _logTidByPin = false;
    bool _logTidByPort = false;

    double _tverVernLSB = 4.6e-12;  //based on experience with clock vernier cal values
};  //end of namespace

// Get the Characterization parameter and limits from the xml file.
// also get the slot info
void MPT_DriveAlign::initTest(const utl_IPinML& iPins)
{
  bool tempBool;
  if (DiagSupportLib::GetCharParameter("DriveCalDebug", tempBool))
    debugEnable = (tempBool == true);
  else
    debugEnable = false;

  if (DiagSupportLib::GetCharParameter("LogTestIdByPin", tempBool))
      _logTidByPin = (tempBool == true);
  else
      _logTidByPin = false;

  if (DiagSupportLib::GetCharParameter("LogTestIdByPort", tempBool))
      _logTidByPort = (tempBool == true);
  else
      _logTidByPort = false;

  if (DiagSupportLib::GetCharParameter("LogMoreStdfData", tempBool))
      _logMoreStdfData = (tempBool == true);
  else
      _logMoreStdfData = false;

  if (_logMoreStdfData)
      _dlogUnitType = DCV::DLOG_UNIT_NONE;
  else
      _dlogUnitType = DCV::DLOG_UNIT_INT;

  unsigned int tempInt;
  if (DiagSupportLib::GetCharParameter("CalDebugBits", tempInt))
    DEBUG_BITS = tempInt;
  else
    DEBUG_BITS = 0;

  if (DiagSupportLib::GetCharParameter("DriveAlignTask", tempInt))
    _driveAlignTaskType = tempInt;
  else
    _driveAlignTaskType = driveAlignDeSkew;

  if (DiagSupportLib::GetCharParameter("TxBitShiftOffset", tempInt))
    _txBitShiftOffset = tempInt;
  else
    _txBitShiftOffset = DEFAULT_TX_BIT_SHIFT_OFFSET;

//==============================================

  double tempVal;

  if (DiagSupportLib::GetCharParameter("VComStart", tempVal))
    _vcomStart = tempVal;
  else
    _vcomStart = _charNoVal;

  if (DiagSupportLib::GetCharParameter("VComStop", tempVal))
    _vcomStop = tempVal;
  else
    _vcomStop = _charNoVal;

  if (DiagSupportLib::GetCharParameter("VComInc", tempVal))
    _vcomInc = tempVal;
  else
    _vcomInc = _charNoVal;

  if (DiagSupportLib::GetCharParameter("VSwingStart", tempVal))
    _vswingStart = tempVal;
  else
    _vswingStart = _charNoVal;

  if (DiagSupportLib::GetCharParameter("VSwingStop", tempVal))
    _vswingStop = tempVal;
  else
    _vswingStop = _charNoVal;

  if (DiagSupportLib::GetCharParameter("VSwingInc", tempVal))
    _vswingInc = tempVal;
  else
    _vswingInc = _charNoVal;


  unsigned int exp=0;//, min, max;
  if (DiagSupportLib::GetCharParameter("TREFVal", exp))
    _trefSetting= exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_trefSetting = "<<_trefSetting<<std::endl;

  if (DiagSupportLib::GetCharParameter("TREFVal5nS", exp))
    _trefSetting5nS= exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_trefSetting5nS = "<<_trefSetting5nS<<std::endl;

  if (DiagSupportLib::GetCharParameter("CmpLvlLoSearch", exp))
    _cmpLvlLoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_cmpLvlLoSearch = "<<_cmpLvlLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("CmpLvlHiSearch", exp))
    _cmpLvlHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_cmpLvlHiSearch = "<<_cmpLvlHiSearch<<std::endl;

  if (DiagSupportLib::GetCharParameter("StrtDlyLoSearch", exp))
    _strtDlyLoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_strtDlyLoSearch = "<<_strtDlyLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("StrtDlyHiSearch", exp))
    _strtDlyHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_strtDlyHiSearch = "<<_strtDlyHiSearch<<std::endl;

  if (DiagSupportLib::GetCharParameter("Port2PortLoSearch", exp))
    _port2PortLoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_port2PortLoSearch = "<<_port2PortLoSearch<<std::endl;

  //NOTE: This is the MAX value of TX_PORT2PORT_DESKEW
   if (DiagSupportLib::GetCharParameter("Port2PortHiSearch", exp))
    _port2PortHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_port2PortHiSearch = "<<_port2PortHiSearch<<std::endl;

  DiagSupportLib::GetTaskLimits("Port2PortLimit", exp, _port2PortMin, _port2PortMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"Port2Port exp = "<<exp<<" _port2PortMin  = "<<_port2PortMin<<" _port2PortMax  = "<<_port2PortMax<<std::endl;

  DiagSupportLib::GetTaskLimits("Port2PortDeltaLimit", exp, _port2PortDeltaMin, _port2PortDeltaMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"Port2PortDelta exp = "<<exp<<" _port2PorDeltatMin  = "<<_port2PortDeltaMin<<" _port2PortDeltaMax  = "<<_port2PortDeltaMax<<std::endl;

  if (DiagSupportLib::GetCharParameter("Pin2PinLoSearch", exp))
    _pin2PinLoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_pin2PinLoSearch = "<<_pin2PinLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("Pin2PinHiSearch", exp))
    _pin2PinHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_pin2PinHiSearch = "<<_pin2PinHiSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("LinearSearchRange", exp))
    _linearSearchRange= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<" _linearSearchRange= "<<_linearSearchRange<<std::endl;

  DiagSupportLib::GetTaskLimits("Pin2PinLimit", exp, _pin2PinMin, _pin2PinMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"Pin2Pin exp = "<<exp<<" _pin2PinMin  = "<<_pin2PinMin<<" _pin2PinMax  = "<<_pin2PinMax<<std::endl;

  DiagSupportLib::GetTaskLimits("Pin2PinDeltaLimit", exp, _pin2PinDeltaMin, _pin2PinDeltaMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"Pin2DeltaPin exp = "<<exp<<" _pin2PinDeltaMin  = "<<_pin2PinDeltaMin<<" _pin2PinDeltaMax  = "<<_pin2PinDeltaMax<<std::endl;

  DiagSupportLib::GetTaskLimits("FEADeltaLimit", exp, _FEADeltaMin, _FEADeltaMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"FEADeltaPin exp = "<<exp<<" _FEADeltaMin  = "<<_FEADeltaMin<<" _FEADeltaMax  = "<<_FEADeltaMax<<std::endl;

  if (DiagSupportLib::GetCharParameter("SkipEnable", tempBool ))
    _skipEnable = (tempBool == true);
  else
    _skipEnable = false;

  if (DiagSupportLib::GetCharParameter("EnFDLoSearch", exp))
    _EnFDLoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_EnFDLoSearch = "<<_EnFDLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("EnFDHiSearch", exp))
    _EnFDHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_EnFDHiSearch = "<<_EnFDHiSearch<<std::endl;

  DiagSupportLib::GetTaskLimits("EnFDLimit", exp, _EnFDMin, _EnFDMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"EnFD exp = "<<exp<<" _EnFDMin  = "<<_EnFDMin<<" _EnFDMax  = "<<_EnFDMax<<std::endl;

  if (DiagSupportLib::GetCharParameter("FEALoSearch", exp))
    _FEALoSearch=  exp;
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)     std::cout<<"_FEALoSearch = "<<_FEALoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("FEAHiSearch", exp))
    _FEAHiSearch= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_FEAHiSearch = "<<_FEAHiSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("TCalTermCount", exp))
    _TCalTermCount= exp;
   if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"_TCalTermCount = "<<_TCalTermCount<<std::endl;

  DiagSupportLib::GetTaskLimits("FEALimit", exp, _FEAMin, _FEAMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"FEA exp = "<<exp<<" _FEAMin  = "<<_FEAMin<<" _FEAMax  = "<<_FEAMax<<std::endl;
  //spr179980
  DiagSupportLib::GetTaskLimits("FdFeaMaxLimit", exp, _FdFeaMin, _FdFeaMax, 0, 0, 0);
  if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    std::cout<<"FEA exp = "<<exp<<" _FdFeaMin  = "<<_FdFeaMin<<" _FdFeaMax  = "<<_FdFeaMax<<std::endl;

  //look for loadboard(s) and finger card(s)
  const Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
  for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
      int slot = slotItr.getSlotId();
      int modNum = (slot < 32) ? 0 : 1;
      //printf("slot = %d, modNum = %d\n", slot, modNum);
      switch (modNum)
      {
      case 0:
	  if (lbMod0 == NULL)
	      lbMod0 = Phx_digitalUtils::getMainStreet(0);

	  curLB = lbMod0;
	  break;
      case 1:
 	  if (lbMod1 == NULL)
	      lbMod1 = Phx_digitalUtils::getMainStreet(1);

	  curLB = lbMod1;
	  break;
      }

      if (curLB != NULL)
      {
	  if (fingerMap[slot] == NULL)
	  {
	      fingerMap[slot] = MP1_TcalFB::instance(slot);
	      if (fingerMap[slot] == NULL)
	      {
		  printf ("Cannot find proper finger card for slot %d\n", slot);
	      }
	  }
      }
      else
	  printf("Cannot find LB for slot %d\n", slot);
   }
  Cosmos::MicroSecDelay::wait(300000);   //0.3sec dly for the I2c communication to settle.

  //Load the patterns on all the MPT boards.
  /// std::string fileName = getenv("CUSTOMER_DIR");
  /// fileName += "/unison/dcv/patterns/mpt/DriveAlignCal.pat";
  ///  Core::Resource rsrcs;
  /// Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  /// Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);
  /// SeqSetup(slotRsrc);
  /// loader->load(fileName.c_str(), hwc);
  ///loader->setKAP(hwc, "myKAP");
    ///  loader->start("mySeq1", hwc, 1.0/*timeout*/, true /*doStartBurst*/);

}


MPT_DriveAlign::MPT_DriveAlign()
{
    _charNoVal = -100.0;
    int cnt;
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;

    for (int i=0; i<14; i++){
      _compRef1p5[i] = 1.5;
    }

    debugEnable = false;
};


MPT_DriveAlign::~MPT_DriveAlign()
{
    _charNoVal = -100.0;
    int cnt;
    //Re-null the finger board pointers.
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;
};


void MPT_DriveAlign::getSimVals(int simArr1[], int maxIdx, int chNum, bool isDirectionHi)
{
  if (isDirectionHi)
    {
      for (int i=0; i<maxIdx;i++){
        simArr1[i]=0;

        if ((i>=(maxIdx/4)+4)&&(i<((maxIdx/2)+(chNum&0xf))))
          simArr1[i]=(_TCalTermCount/2)-4;

        if (i==(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2);

        if (i>(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2)+50;
        if (i>=(maxIdx/2)+(chNum&0xf)+4)
          simArr1[i]=_TCalTermCount;
      }
    }
  else
    {
      for (int i=0; i<maxIdx;i++){
        simArr1[i]=_TCalTermCount;

        if ((i>=(maxIdx/4)+4)&&(i<((maxIdx/2)+(chNum&0xf))))
          simArr1[i]=(_TCalTermCount/2)+50;

        if (i==(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2);

        if (i>(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2)-4;
        if (i>=(maxIdx/2)+(chNum&0xf)+4)
          simArr1[i]=0;
      }

    }

#if 0
  if (chNum>1)
    return;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=0; jj<20;jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=(maxIdx/2)-10; jj<((maxIdx/2)+50);jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=(maxIdx)-30; jj<maxIdx;jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
#endif


}

int MPT_DriveAlign::locateEdge(int slot,  int port, int chan,
			       LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc,
                               int lowEnd, int highEnd,
			       int RegAddr, int RegValOffset, int RegVal_we,
			       bool &status, int testId,
			       int simArr[], bool isDirectionHi)
{
    int increment = 0;
    int clkDly = 0;
    int approximation = lowEnd;
    int start = (highEnd - lowEnd);
    // int center = approximation + start;
    short unsigned int detectorCount = 0;
    int linearMidpoint = start/2;
    int minCount=9999, maxCount=-9999;
    bool   skipBinarySearch = (highEnd - lowEnd) < 40; // for small ranges (such as FEA) skip the binary search and only do a linear search.

    if (!skipBinarySearch)
    {
	// Perform successive approximation to find the 50% fail count

	if (debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1)
	    cout << "locateEdge  lowEnd = " << lowEnd << "highEnd  = " << highEnd <<" start = "<< start << endl;

	for(increment = start; increment > 0; increment /= 2)
	{
	    clkDly = approximation + increment; /*offset*/

	    if (clkDly > highEnd) // When this happens it means that we are trying to find the edge past the delay limits.
	    {
		cout<<"*************** Can't find the failing region. detectorCount = "<<detectorCount <<" clkDly ="<< clkDly<<", highEnd  ="<< highEnd<<endl;
		approximation=-1;
		break;
	    }

	    reg.setResource(hwc.getResource());
	    reg.write(RegAddr, (clkDly << RegValOffset)|RegVal_we);

if (RegAddr == STARTUP_DLY)
 {
     if (!simMode)
     { Cosmos::MicroSecDelay::wait(10000); }
 
     MP1SetPeriod::instance()->setCalibrationProgram(false);
     Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
     setPerObj->check4UiSlip(hwc);
     MP1SetPeriod::instance()->setCalibrationProgram(true);
 }

	    if (!simMode)
	    {
		fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
		Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
		fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

		if (detectorCount>_TCalTermCount)
		{
		    cout<<"*****************#######**** CounterVal exeeds limits ="<< detectorCount<<endl;
		}
	    }
	    else
		detectorCount = simArr[clkDly - lowEnd];

	    if (minCount>detectorCount)
	    { minCount = detectorCount; }
	    if (maxCount<detectorCount)
	    { maxCount=detectorCount; }

	    if (debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1)
	    {
		cout<<"detectorCount = "<<detectorCount <<" increment = "<<increment <<" approximation = "<<approximation <<" clkDly = "<<clkDly
		    <<std::hex<<" clkDly =0x"<<clkDly<<std::dec<<endl;

	    }
	    if (debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_2)
	    {
		DCV::GenericDlog::DLog(12349, "locateEdge in BinarySearch After readSingleCounter",  clkDly,
				       0 , 20000, U_INT, "", slot, port);
	    }

	    // If < 50% were high include increment in approximation
	    if ( isDirectionHi)
	    {
		if (detectorCount < (_TCalTermCount/2))
		    approximation += increment;
	    }
	    else
	    {
		if (detectorCount > (_TCalTermCount/2))
		    approximation += increment;
	    }
	}  // binary search loop

	// no transition found, force a fail.
	if ((minCount > (_TCalTermCount / 2)) || // minCount should be below 50% otherwise fail it
	    (maxCount < (_TCalTermCount / 2)))   // maxCount should be above 50% otherwise fail it
	{
	    approximation = -1;
	    clkDly = -1;
	}

	if (_trefSpecial && (clkDly < _stDlyMin))
	{
	    std::string dlogMsg;
	    if (clkDly == -1)
		dlogMsg = "Didn't find edge";
	    else
		dlogMsg = "Search value too low";
	    dlogMsg += ", incrementing TREF";
	    status = DCV::GenericDlog::DLog(testId, dlogMsg.c_str(), clkDly,
					    -1, highEnd, U_INT, "", slot, chan);
	    return (clkDly);
	}
	else
	{
	    status = DCV::GenericDlog::DLog(testId, "Binary search", clkDly,
					    lowEnd, highEnd, U_INT, "", slot, chan);
	}
    }  // if !skipBinarySearch

    // if (!status)//Don't need to do the linear search if the binary failed.
    //  return -1;

    // Perform linear search to find 50% edge position
    const  int MaxLinearSearch(_linearSearchRange); // the area that the linear search will cover
    vector <int> detectedCountArr;
    int  startSearch = approximation - (MaxLinearSearch/2);
    int  stopSearch = approximation + (MaxLinearSearch);
    if (startSearch<0)
	startSearch=0;

    if (stopSearch<0)
	stopSearch =0;

    if (startSearch>highEnd)
	startSearch=highEnd;

    if (stopSearch>highEnd)
	stopSearch = highEnd;

    if (skipBinarySearch)
    {
	startSearch=lowEnd;
	stopSearch=highEnd;
    }

    detectedCountArr.resize(stopSearch);

    if(debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1 )
    {
	std::cout << "begin search" << std::endl;
	std::cout << "  MaxLinearSearch = " << MaxLinearSearch << std::endl;
	std::cout << "  size of detectedCountArr = " << (sizeof(detectedCountArr) / sizeof(int)) << std::endl;
	std::cout << "  approximation = " << approximation << std::endl;
	std::cout << "  startSearch = " << startSearch << std::endl;
	std::cout << "  stopSearch = " << stopSearch << std::endl;
    }

    int searchStep = 0;
    for(int position = startSearch; position < stopSearch; position++) {

	clkDly = position; /*offset*/

	reg.setResource(hwc.getResource());
	reg.write(RegAddr, ( clkDly<< RegValOffset)|RegVal_we);

	if (RegAddr == STARTUP_DLY)
	{
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(10000); }
 
// printf("locateEdge  PE_TX_BIT_SHIFT before check4UiSlip = 0x%X (STARTUP_DLY = %d\n", reg.read(PE_TX_BIT_SHIFT), reg.read(STARTUP_DLY));
	    MP1SetPeriod::instance()->setCalibrationProgram(false);
	    Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
	    setPerObj->check4UiSlip(hwc);
	    MP1SetPeriod::instance()->setCalibrationProgram(true);

	    reg.setResource(hwc.getResource());
// printf("locateEdge  PE_TX_BIT_SHIFT after check4UiSlip = 0x%X (STARTUP_DLY = %d\n", reg.read(PE_TX_BIT_SHIFT), reg.read(STARTUP_DLY));
	}

	if (!simMode)
	{
	    fingerMap[slot]->startCounters(hwc, _TCalTermCount);

	    Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS

	    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

	    if (detectorCount>_TCalTermCount) // this should never happen
		cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
	}
	else
	    detectorCount = simArr[clkDly-lowEnd];

	detectedCountArr[searchStep] = detectorCount;

	if(debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1)
	{
	    cout<<"detectedCountArr["<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position<<" startSearch = "
		<< startSearch<<" stopSearch  = "<<stopSearch<<" clkDly = "<<clkDly <<std::hex<<" clkDly =0x"<<clkDly<<std::dec <<endl;

	    if (debugPrint()& DRIVE_ALIGN_DEBUG_SEARCH_2)
	    {
		DCV::GenericDlog::DLog(12349, "locateEdge:: in linear search", detectorCount ,
				       0 , _TCalTermCount, U_INT, "", slot, port); // used to pause
	    }
	}

	searchStep++;
    }

    if (!status)
	return -1;

#if 0
    // Find latest position where every sample was one
    int latestOne = 0, earliestZero=0;
    for(latestOne = 0; latestOne < searchStep; latestOne++)
    {
	//cout <<" Find Latest One  ="<<latestOne <<" detectedCountArr ="<< detectedCountArr[latestOne]<<endl;

	if(detectedCountArr[latestOne] != MPAT_FAIL_MAX)
	{ break; }
    }

    latestOne -= 1;
    DCV::GenericDlog::DLog(testId+10, "Latest One", latestOne,
			   0 , searchStep, U_INT, "", slot, chan);

    // Find earliest position where every sample was zero
    for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--)
    {
	//cout <<" Find earliestZero  ="<<earliestZero <<" detectedCountArr ="<< detectedCountArr[latestOne]<<endl;
	if(detectedCountArr[earliestZero] != 0)
	{ break; }
    }
    earliestZero += 1;
    DCV::GenericDlog::DLog(testId+20, "Earliest Zero", earliestZero,
			   0, searchStep, U_INT, "", slot, chan);

    int midpoint = (int) (((latestOne + earliestZero) / 2.0) +0.5);

#endif

    int  closestTo50Prct=100000;// some big number
    int stepFound=0;

    //  std::cout << " begin calc: searchStep = " << searchStep << std::endl;
    for(int idx = 0; idx  < searchStep; idx++)
    {
	//      std::cout<<"Find closest One to 256 detectedCountArr["<<idx<<"] ="<<detectedCountArr[idx] <<" closestTo50Prct = "<< closestTo50Prct<< " abs detectedArr-MPATHALF ="<<abs (detectedCountArr[idx] - (int)(_TCalTermCount/2)) << std::endl;

	if (abs (detectedCountArr[idx] - 127) < closestTo50Prct ) // find the closest to 50% fail
	{
	    closestTo50Prct=abs (detectedCountArr[idx] - (int)(_TCalTermCount/2));
	    stepFound = idx;
	}
    }

    linearMidpoint = stepFound + startSearch;

    return linearMidpoint;
}

void MPT_DriveAlign::setCalibratedCompLevel(PinML& pinM, int port, double requestedVal)
{
  double lvlV =  _compRef1p5[port];  // calibrated level at 1.5v
  double requestedValFrom1pt5 =  requestedVal -1.5; // requested value from 1.5v
  lvlV += requestedValFrom1pt5; // add the requested offset off 1.5 to the calibrated 1.5v

  static double savedLvl = -1.0; // only update if the level changes which happens once per port.
  if (lvlV !=savedLvl){
    utl_IPinML iPin=UTL_GetInternalPinML(pinM);
    MPTLevelsUtil::getInstance()->SetDriverLevels(iPin, MPTLevelsUtil::AN_IN, lvlV);
     if (!simMode) Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec to settle.
     if (debugPrint()& DRIVE_ALIGN_DEBUG_LEVELS)
       cout << " MPT_DriveAlign::setCalibratedCompLevel Value changed. savedLvl ="<<savedLvl << " calibrated forced lvlV= "<<lvlV<<endl;
    savedLvl=lvlV;

  }
}

int MPT_DriveAlign::locateCompLevelEdge(utl_IPinML& iPins,
					int slot, int port, int chan,
					LTXC::Core::HWContext & hwc,
                                        int lowEnd, int highEnd,
					bool &status, int testId,
					int simArr[], bool isDirectionHi)
{
  int increment = 0;
  int lvl=0;
  int approximation = lowEnd;
  int start = (highEnd - lowEnd);
  // int center = approximation + start;
   short unsigned int detectorCount = 0;
  int linearMidpoint = start/2;
  int minCount=9999, maxCount=-9999;

  // Perform successive approximation to find the 50% fail count
  for(increment = start; increment > 0; increment /= 2)
    {
      lvl = approximation + increment; /*offset*/

      if (lvl>highEnd){ // When this happens it means that we are trying to find the edge past the delay limits.
        cout<<"*************** Can't find the failing region. detectorCount = "<<detectorCount <<" lvl ="<< lvl<<", highEnd  ="<< highEnd<<endl;
        approximation=-1;
        break;
      }
      MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN,(lvl*1.0e-3));
      Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec to settle.

      if (!simMode){
        fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
        Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
        fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

        if (detectorCount>_TCalTermCount){
          cout<<"*****************#######**** CounterVal exeeds limits ="<< detectorCount<<endl;
        }

      }
      else
        detectorCount = simArr[lvl-lowEnd];

      if (minCount>detectorCount){
        minCount=detectorCount;
      }
      if (maxCount<detectorCount){
        maxCount=detectorCount;
      }

      if(debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1){
        cout<<"detectorCount = "<<detectorCount <<" increment = "<<increment <<" approximation = "<<approximation <<" lvl = "<<lvl
            <<std::hex<<" lvl =0x"<<lvl<<std::dec<<endl;

        if(debugPrint()& DRIVE_ALIGN_DEBUG_SEARCH_2)
          DCV::GenericDlog::DLog(12349, "locateEdge in BinarySearch After readSingleCounter",  lvl,
                                 0 , 10000, U_INT, "", slot, port);
      }

      // If < 50% were high include increment in approximation
      if ( isDirectionHi){
        if(detectorCount < (_TCalTermCount/2))
          approximation += increment;
      }
      else{
        if(detectorCount > (_TCalTermCount/2))
          approximation += increment;
      }

    } // for(increment = start;

  // no transition found, force a fail.
  if ((minCount>(_TCalTermCount/2))|| // minCount should be below 50% otherwise fail it
      (maxCount<(_TCalTermCount/2))){ // maxCount should be above 50% otherwise fail it
    approximation=-1;
    lvl=-1;
  }

  status = DCV::GenericDlog::DLog(testId, "Binary search", lvl,
                                  lowEnd, highEnd, U_INT, "", slot, chan);

  // if (!status)//Don't need to do the linear search if the binary failed.
  //  return -1;

  // Perform linear search to find 50% edge position
  const  int MaxLinearSearch(_linearSearchRange); // the area that the linear search will cover
  int detectedCountArr[MaxLinearSearch];
  int  startSearch = approximation - (MaxLinearSearch/2);
  int  stopSearch = approximation + (MaxLinearSearch/2);

  if (startSearch<0)
    startSearch=0;

  if (stopSearch<0)
    stopSearch =0;

  if (startSearch>highEnd)
    startSearch=highEnd;

  if (stopSearch>highEnd)
    stopSearch = highEnd;

  int searchStep = 0;
  for(int position = startSearch; position < stopSearch; position++) {

    lvl = position; /*offset*/

    MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, (lvl*1.0e-3));
    Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec to settle.

    if (!simMode){
      fingerMap[slot]->startCounters(hwc, _TCalTermCount);

      Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS

      fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
      if (detectorCount>_TCalTermCount) // this should never happen
        cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
    }
    else
      detectorCount = simArr[lvl-lowEnd];

    detectedCountArr[searchStep] = detectorCount;

    if(debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_1){
      cout<<"detectedCountArr["<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position<<" startSearch = "
          << startSearch<<" stopSearch  = "<<stopSearch<<" lvl = "<<lvl <<std::hex<<" lvl =0x"<<lvl<<std::dec <<endl;
      if(debugPrint() & DRIVE_ALIGN_DEBUG_SEARCH_2)
        DCV::GenericDlog::DLog(12349, "locateEdge:: in linear search", detectorCount ,
                               0 , _TCalTermCount, U_INT, "", slot, port); // used to pause
    }

    searchStep++;
  }

  if (!status)
    return -1;

  int  closestTo50Prct=100000;// some big number
  int stepFound=0;
  for(int idx = 0; idx  < searchStep; idx++) {
    //  cout<<"Find closest One to 512 detectedCountArr["<<idx<<"] ="<<detectedCountArr[idx] <<" closestTo50Prct = "<< closestTo50Prct<< " abs detectedArr-MPATHALF ="<<abs (detectedCountArr[idx] - (int)(_TCalTermCount/2)) <<endl;

    if (abs (detectedCountArr[idx] - 127) < closestTo50Prct ){ // find the closest to 50% fail
      closestTo50Prct=abs (detectedCountArr[idx] - (int)(_TCalTermCount/2));
      stepFound = idx;
    }
  }

  linearMidpoint = stepFound + startSearch;

  return linearMidpoint;
}

// routine to find Tref by changing the value of STARTUP_DLY.
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::calCompDac(utl_IPinML& iPins, int testId)
{
  char dlogMsg[128];

  snprintf(dlogMsg, sizeof(dlogMsg), "Find HighSpeed reference comparator level val. for Vih=1.5v ");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool statusOK=true;

  //Create a pingroup of one pin per port
  PinGroupFilter filtGrpBy12(iPins, 12);
  utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  // Core::Resource rsrc;

  //Loop on one pin per port.
  for (utl_IPinMLIter pinIter (pinGrpBy12.Begin()); !pinIter.End(); pinIter++){
    bool status=true;
    int      slot = (*pinIter).GetBoardSlot();
    int chNum= (*pinIter).GetBoardChannel();
    int portNum=chNum/12;

    int maxIdx =(_cmpLvlHiSearch-_cmpLvlLoSearch)+1;
    int simArr[maxIdx];
    int low=_cmpLvlLoSearch, high=_cmpLvlHiSearch; // in milli Volts
    double lowV=low * 1.0e-3, highV=high * 1.0e-3; // in volts

    getSimVals(simArr, maxIdx, (chNum), true /*isDirectionHi*/); // get a sim value per Channel
    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());

    // utl_IPinML tmpPin=(*pinIter);
    PinML  tmpPinMl= UTL_GetPinMLFromPgid((*pinIter).GetPgid());
    utl_IPinML tmpPin=UTL_GetInternalPinML(tmpPinMl);

    int levelValInMv = locateCompLevelEdge( tmpPin,  slot,   portNum, chNum , hwc,
                                            low,  high, status,  testId,  simArr,  true /*isDirectionHi*/);

    _compRef1p5[portNum]= levelValInMv * 1.0e-3;

    snprintf(dlogMsg, sizeof(dlogMsg), "Matching Comp level @ 1.5v");
    status&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  _compRef1p5[portNum],
                                    lowV , highV, U_V, "", slot, chNum);
  }

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}

// ===========================================================================================

void MPT_DriveAlign::adjustAllTxBitShifts(utl_IPinML& iPins, double minDly, bool adjMinDly)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int chNum, /*slot,*/ chanPort, txPortNum, atxPortNum;
    char dlogMsg[128];

    signed int testID = DRIVE_ALIGN_BITCELL_ADJ_BASE_TID;

    if (adjMinDly)
    {
	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    printf("MPT_DriveAlign::adjustAllTxBitShifts : minDly = %f\n", minDly);

	testID += 100;
	//Update bit shifts based off of delta of TREF from min TREF Dly
	for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
	{

	    chNum = (*pinIter).GetBoardChannel();
	    int modChan = chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1;

	    if ((modChan != 0) &&
		(modChan != 10) &&
		(chNum != 69) &&
		(chNum != 81))
		continue;

	    //slot = (*pinIter).GetBoardSlot();
	    chanPort = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;

	    Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	    reg.setResource(rsrc);

	    //if we have port with an earlier TREF then adjust their bitshift
	    int trefBitShiftAdj;
	    double totalDly, dlyDelta;

	    LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(rsrc.getInstrInfo()));

	    if ((modChan == 0) || (chNum == 69) || (chNum == 81))
	    {
		switch (chanPort)
		{
		case 5:
		    if (chNum == 69)
			txPortNum = 6;
		    else
			txPortNum = 5;
		    break;
		case 6:
		    if (chNum == 81)
			txPortNum = 8;
		    else
			txPortNum = 7;
		    break;
		default:
		    txPortNum = chanPort;
		}

		totalDly = txPortDlyDat[txPortNum].totDly;
		dlyDelta = totalDly - minDly;
		trefBitShiftAdj = int(round(dlyDelta / 1.875));

		int &txBitShift = txPortDlyDat[txPortNum].bitShift;
		int hwTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;

		txBitShift = hwTxBitShift;  //save current HW val
		hwTxBitShift += trefBitShiftAdj;
		reg.write(PE_TX_BIT_SHIFT, txBitShift);
		calData.timing.bitCellVern0.tx.accessElement()[0][txPortNum].setD(hwTxBitShift, MP1::BITCELL_VERN0_UI);

		if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
		{
		    printf("TX Port %d (channel %d)\n", txPortNum, chNum);
		    printf("   total TREF delay = %fnS\n", totalDly);
		    printf("   TREF delay delta from min = %fnS\n", dlyDelta);
		    printf("   TREF delay delta in terms of TX bit shift bits = %d\n", trefBitShiftAdj);
		    printf("   orig stored TX bit shift = %g\n", calData.timing.bitCellVern0.tx.accessElement()[0][txPortNum].getD(MP1::BITCELL_VERN0_UI));
		    printf("   orig HW TX bit shift = %d\n", txBitShift);
		    printf("   current HW TX bit shift = %d\n", hwTxBitShift);
		}
	    }
	    else if ((modChan == 10))
	    {
		atxPortNum = chanPort;
		totalDly = atxPortDlyDat[atxPortNum].totDly;
		dlyDelta = totalDly - minDly;
		trefBitShiftAdj = int(dlyDelta / 1.875);

		int &atxBitShift = atxPortDlyDat[atxPortNum].bitShift;
		int hwAtxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;

		atxBitShift = hwAtxBitShift;  //save current HW val
		hwAtxBitShift += trefBitShiftAdj;
		reg.write(PE_TX_BIT_SHIFT, hwAtxBitShift);
		calData.timing.bitCellVern0.atx.accessElement()[0][atxPortNum].setD(hwAtxBitShift, MP1::BITCELL_VERN0_UI);

		if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
		{
		    printf("ATX Port %d (channel %d)\n", atxPortNum, chNum);
		    printf("   total TREF delay = %fnS\n", totalDly);
		    printf("   TREF delay delta from min = %fnS\n", dlyDelta);
		    printf("   TREF delay delta in terms of TX bit shift bits = %d\n", trefBitShiftAdj);
		    printf("   orig stored ATX bit shift = %g\n", calData.timing.bitCellVern0.atx.accessElement()[0][atxPortNum].getD(MP1::BITCELL_VERN0_UI));
		    printf("   orig HW ATX bit shift = %d\n", atxBitShift);
		    printf("   current HW ATX bit shift = %d\n", hwAtxBitShift);
		}
	    }
	    if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
		printf(">>>>> =====================================================\n");
	}  //pin loop
    }
    else
    {
	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    printf("MPT_DriveAlign::adjustAllTxBitShifts\n");
    }

    //Update the TX bit shift values across the upper frequencies based on the partial UI values
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    const signed int TX_BIT_SHIFT_DEFAULT = 7;

    MPT_TCalFreqs freqObj;
    freqList &calFrqs = freqObj.calFreqs();
    //Iterate over all ports - portRsrc has only pins 0, 10, 12, 22, etc
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	//Now iterate over all pins in portItr
	for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	{
	    signed int txBitShiftVal = TX_BIT_SHIFT_DEFAULT;
	    reg.setResource(*rItr);  //Set reg to current resource

	    MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	    //	    signed int simBase = freqNum * 100000 + (m_slot * 1000);
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
	    signed int prevPartUI = -1;
	    signed int prevBitShiftVal = -1;

	    if ((modChan != 0) && (modChan != 10) && (m_chan != 69) && (m_chan != 81))
		continue;

	    if ((m_chan == 69) || (m_chan == 81))
	    {
		if (m_chan == 69)
		    fpgaPortNum = 6;
		else if (m_chan == 81)
		    fpgaPortNum = 8;
	    }
	    else if (modChan != 10)
	    {
		if (portNum == 6)
		    fpgaPortNum = 7;
	    }

	    if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
	    {
		if (modChan == 10)
		    printf("  Calculating ALT TX bit shift for FPGA port %d\n", fpgaPortNum);
		else
		    printf("  Calculating TX bit shift for FPGA port %d\n", fpgaPortNum);
	    }

	    std::map < int, std::map <int,signed int> > partUIs;  //[freq][fpgaPortNum]
	    std::map < int, std::map <int,signed int> > wholeUIs;  //[freq][fpgaPortNum]

	    for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	    {
		int freqNum = (*freqItr).first;
		std::string freqName = (*freqItr).second.freqName;
		double curPer = (*freqItr).second.perVal;
		signed int tmpPartUI;  //, tmpWholeUI;
		if (modChan == 10)
		{
		    txBitShiftVal = calData.timing.bitCellVern0.atx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
		    tmpPartUI = calData.timing.bitCellVern0.atx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
		    {
			printf("ALT TX whole UI for FPGA port %d = %d\n", fpgaPortNum, txBitShiftVal);
			printf("ALT TX partial UI for FPGA port %d = %d\n", fpgaPortNum, tmpPartUI);
		    }
		}  //if ATX
		else
		{
		    txBitShiftVal = calData.timing.bitCellVern0.tx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
		    tmpPartUI = calData.timing.bitCellVern0.tx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
		    {
			printf("TX whole UI for FPGA port %d = %d\n", fpgaPortNum, txBitShiftVal);
			printf("TX partial UI for FPGA port %d @ %s = %d\n", fpgaPortNum, (*freqItr).second.freqName.c_str(), tmpPartUI);
		    }
		}  //if TX

		partUIs[freqNum][fpgaPortNum] = tmpPartUI;
		wholeUIs[freqNum][fpgaPortNum] = txBitShiftVal;

		bool decrUI = false;
		//bool tweakPartUI = false;

		if (freqNum == 0)
		    prevBitShiftVal = txBitShiftVal;  //save current value

		if (prevPartUI != -1)
		{
		    if (freqNum < 3)
		    {
			if (tmpPartUI > prevPartUI)
			{
 			    txBitShiftVal = prevBitShiftVal -1;
			    decrUI = true;
			}
			else
			{
			    txBitShiftVal = prevBitShiftVal;
			}
		    }
		    else  //1066MHz
		    {
			int partui_640 = partUIs[1][fpgaPortNum];
			int partui_800 = partUIs[2][fpgaPortNum];
			int partui_1066 = partUIs[3][fpgaPortNum];
			int ui_640 = wholeUIs[1][fpgaPortNum];
			int ui_800 = wholeUIs[2][fpgaPortNum];
			int partUiDiff_640_800;

			if (ui_640 > ui_800)
			{
			    partUiDiff_640_800 = (partui_640 + 64) - partui_800;
			}
			else
			{
			    partUiDiff_640_800 = partui_640 - partui_800;
			}

			if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
			{ printf("fpgaPortNum %d partUiDiff_640_800 = %d\n", fpgaPortNum, partUiDiff_640_800); }

			if (partUiDiff_640_800 < 28)  //was 25)
			{
			    if (tmpPartUI > prevPartUI)
			    {
				if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
				{ printf("    Only simple bit shift decr needed for pin %d\n", m_chan); }
				txBitShiftVal = prevBitShiftVal -1;
				decrUI = true;
			    }
			    else
			    {
				txBitShiftVal = prevBitShiftVal;
			    }
			}
			else
			{
			    int initPartUI = tmpPartUI;
			    int initTxBitShift = txBitShiftVal;
			    bool allDone(false);

			    txBitShiftVal = prevBitShiftVal;
			    tmpPartUI = partui_800 - partui_1066;
			    if (tmpPartUI > 40)
			    {
				allDone = true;
			    }
			    else
			    {
				do
				{
				    allDone = false;
				    tmpPartUI += 64;
				    txBitShiftVal -= 1;
				    if (tmpPartUI > 40)
					allDone = true;
				} while ((!allDone) && (txBitShiftVal > 4 ));
			    }

			    if (allDone)
			    {
				if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
				{ printf("fpgaPortNum %d new wholeUI = %d\n", fpgaPortNum, txBitShiftVal); }	// 32_to_64_porting
				decrUI = true;
				//tweakPartUI = true;
			    }
			    else
			    {
//				if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
				{ printf(">>>>> fpgaPortNum %d couldn't find optimum TX bit shift value<<<<<\n", fpgaPortNum); }
				tmpPartUI = initPartUI;
				txBitShiftVal = initTxBitShift;
			    }
			}
		    }  //1066MHz

		    if (debugPrint() & DRIVE_ALIGN_DEBUG_BITCELL_ADJ)
		    {
			if (decrUI)
			{
			    if (modChan == 10)
				printf("Decrementing ALT TX bitshift for FPGA port %d @ %s \n", fpgaPortNum, (*freqItr).second.freqName.c_str());
			    else
				printf("Decrementing TX bitshift for FPGA port %d @ %s \n", fpgaPortNum, (*freqItr).second.freqName.c_str());
			}
		    }
		}  //if prevPartUI != -1

		prevBitShiftVal = txBitShiftVal;  //save current value
		prevPartUI = tmpPartUI;

		const signed int VERN0_WHOLE_EXP     = TX_BIT_SHIFT_DEFAULT;
		const signed int VERN0_WHOLE_MIN     = simMode ? 0 : 3;
		const signed int VERN0_WHOLE_MAX     = 25;  //was 17;

		if (modChan == 10)
		{
		    calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].setD(txBitShiftVal, MP1::BITCELL_VERN0_UI);

		    if (adjMinDly)
			snprintf(dlogMsg, sizeof(dlogMsg), "Adjust ALT TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		    else
			snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + DRIVE_ALIGN_BITCELL_ADJ_ATX_TID + (freqNum * DRIVE_ALIGN_BITCELL_ADJ_BASE_TID),
					   m_slot, m_chan,
					   calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
					   VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
					   DCV::DLOG_SCALE_NONE, _dlogUnitType,
					   dlogMsg, 0);
		}
		else
		{
		    calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].setD(txBitShiftVal, MP1::BITCELL_VERN0_UI);

		    if (adjMinDly)
			snprintf(dlogMsg, sizeof(dlogMsg), "Adjust TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		    else
			snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + (freqNum * DRIVE_ALIGN_BITCELL_ADJ_BASE_TID),
					   m_slot, m_chan,
					   calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
					   VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
					   DCV::DLOG_SCALE_NONE, _dlogUnitType,
					   dlogMsg, 0);
		}

		if (freqNum == 0)
		    reg.write(PE_TX_BIT_SHIFT, txBitShiftVal);  //Write 533MHz to HW
	    }  //freq loop
	}  //main resource loop
    }  //port loop
}  //MPT_DriveAlign::adjustAllTxBitShifts

// ===========================================================================================

//MPT_DriveAlign::tweakTxBitShift
//Back up TX bit shift by 4 (if possible) to give TREF / STARTUP_DLY search more range
void MPT_DriveAlign::tweakTxBitShift(utl_IPinMLIter &pinIter, int &txBitShift, int testId)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource pinRsrc ((*pinIter).GetTesterBusResourceItem());
    reg.setResource(pinRsrc);

    char dlogMsg[128];
    int chNum = (*pinIter).GetBoardChannel();
    int slot = (*pinIter).GetBoardSlot();
    snprintf(dlogMsg, sizeof(dlogMsg), "Channel %d TREF needs too much adjustment!  Backing up TX BIT SHIFT 4\n", chNum);
    DCV::GenericDlog::DLog(testId + 1000, dlogMsg,
			   0, 0, 0, U_INT, "", slot, chNum);

    int curTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;

    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	printf ("Channel %d : Backing TX BIT SHIFT off by 4 : current value =  %d", chNum, curTxBitShift);

    if (curTxBitShift >= 4)
    {
	curTxBitShift -= 4;
	reg.write(PE_TX_BIT_SHIFT, curTxBitShift);

	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	{
	    printf (", new value =  %d\n", curTxBitShift);
	    printf("Readback = 0x%X\n", reg.read(PE_TX_BIT_SHIFT));
	}

	MP1SetPeriod::instance()->setCalibrationProgram(false);
	Core::HWContext::ResourcePusher slipPush(hwc, pinRsrc);
	setPerObj->check4UiSlip(hwc);
	MP1SetPeriod::instance()->setCalibrationProgram(true);

	txBitShift = curTxBitShift;
    }
    else
    {
	printf("Cannot back up TX BIT SHIFT enough - current value = %d\n", curTxBitShift);
	txBitShift = 0;  //force error condition
    }
}

// routine to find Tref by changing the value of STARTUP_DLY.
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::findStartUpDly(utl_IPinML& iPins, int testId)
{
    char dlogMsg[128];

    snprintf(dlogMsg, sizeof(dlogMsg), "Find Tref using STARTUP_DLY ");
    DCV::GenericDlog::DLogSubtitle(dlogMsg);
    bool statusOK=true;
    int chNum, slot;
    int chPortNum, txPortNum, atxPortNum;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource allRsrcs(iPins.GetFilteredTesterBusResource());

    initTXBitShifts.clear();
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
    {
	chNum = (*pinIter).GetBoardChannel();

	if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
	    ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
	    (chNum != 69) && (chNum != 81))
	    continue;

	slot = (*pinIter).GetBoardSlot();

	Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	reg.setResource(rsrc);

	initTXBitShifts[chNum] = reg.read(PE_TX_BIT_SHIFT);

	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    printf("Channel %d PE_TX_BIT_SHIFT = %d (0x%X) at the beginning of findStartUpDly\n", chNum, initTXBitShifts[chNum] & PE_TX_BIT_SHIFT_VAL, initTXBitShifts[chNum]);
    }

#if 0
    //======================== SPECIAL DEBUG CODE =======================================
    {
	writeTrefVern(reg, mptVernTRefInt50, _trefSetting5nS);

	std::map <int, int>  curTXBitShifts;

	for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
	{
	    chNum = (*pinIter).GetBoardChannel();

	    if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
		((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
		(chNum != 69) && (chNum != 81))
		continue;
	    curTXBitShifts[chNum] = initTXBitShifts[chNum]& PE_TX_BIT_SHIFT_VAL;
	}

	for (int loopCnt = 0; loopCnt < 100; loopCnt++)
	{
	    Core::Resource firstRsrc = allRsrcs.getFirstResourceItem();
	    reg.setResource(firstRsrc);
	    for (int stDly = 0; stDly < 4000; stDly += 64)
	    {
		reg.write(STARTUP_DLY, stDly);
		Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the loop to stop
	    }

	    MP1SetPeriod::instance()->setCalibrationProgram(false);
	    Core::HWContext::ResourcePusher slipPush(hwc, allRsrcs);
	    setPerObj->check4UiSlip(hwc);
	    MP1SetPeriod::instance()->setCalibrationProgram(true);

	    printf("DEBUG loop %d ", loopCnt);

	    int txDiffVal = 0;

	    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
	    {
		chNum = (*pinIter).GetBoardChannel();

		if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
		    ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
		    (chNum != 69) && (chNum != 81))
		    continue;

		slot = (*pinIter).GetBoardSlot();

		Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
		reg.setResource(rsrc);

		int hwTXBS = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;

		if (curTXBitShifts[chNum] != hwTXBS)
		{
		    txDiffVal = (curTXBitShifts[chNum]) - hwTXBS;
		    printf(" -- Channel %d saw PE_TX_BIT_SHIFT difference of = %d (olde = %d, new = %d)\n",
			   chNum, txDiffVal, initTXBitShifts[chNum] & PE_TX_BIT_SHIFT_VAL, hwTXBS);
		}
		else
		    txDiffVal = 0;

		curTXBitShifts[chNum] = hwTXBS;
	    }

	    if (txDiffVal == 0)
		printf("\n");
	}
    }
    //======================== END SPECIAL DEBUG CODE =======================================
#endif

    Core::Resource firstRsrc = allRsrcs.getFirstResourceItem();
    reg.setResource(firstRsrc);
    int curTREF = _trefSetting5nS;
    writeTrefVern(reg, mptVernTRefInt50, curTREF);

    int maxSTDLY = -1;
    int maxTREF = -1;
    int reTryChan = -1;
    int tryNum = 0;
    //bool allDone = true;
    bool reTry = false;

    maxSTDLY = -1;
    maxTREF = -1;

    //Loop on every selected pin on this instrument to try to find Tref.
    //Keep track of
    //  1) Maximum TREF setting needed (maxTREF)
    //  2) Maximum STARTUP_DLY needed  (maxSTDLY)
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
    {
	bool status = true;
	chNum = (*pinIter).GetBoardChannel();

	if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
	    ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
	    (chNum != 69) && (chNum != 81))
	    continue;

	bool pin10 = ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) == 10);

	int maxIdx = (_strtDlyHiSearch+1);
	int simArr1[maxIdx];
	getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel

	slot = (*pinIter).GetBoardSlot();
	chPortNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	atxPortNum = chPortNum;
	switch (chPortNum)
	{
	case 5:
	    if (chNum == 69)
		txPortNum = 6;
	    else
		txPortNum = 5;
	    break;
	case 6:
	    if (chNum == 81)
		txPortNum = 8;
	    else
		txPortNum = 7;
	    break;
	default:
	    txPortNum = chPortNum;
	}

	Core::Resource pinRsrc ((*pinIter).GetTesterBusResourceItem());
	LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(pinRsrc.getInstrInfo()));

	//Stuff structure with current data
	txPortDlyDat[txPortNum].bitShift = calData.timing.bitCellVern0.tx.accessElement()[0][txPortNum].getD(MP1::BITCELL_VERN0_UI);
	atxPortDlyDat[atxPortNum].bitShift = calData.timing.bitCellVern0.atx.accessElement()[0][atxPortNum].getD(MP1::BITCELL_VERN0_UI);

	PinML tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));  //PinML for DIGITAL driver calls

	DIGITAL.SetVih(tempPinM, 3.0);
	DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);

	setCalibratedCompLevel(tempPinM, chPortNum, 1.50);
	Core::HWContext::ResourcePusher pushit(hwc,pinRsrc);

	int tryNum = 0;
	int startUpDly;

	//turn on special TREF mode so search won't produce fails whilst looking
	//for proper TREF value
	_trefSpecial = true;

	reg.setResource(pinRsrc);
	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    printf("Initial channel %d PE_TX_BIT_SHIFT = 0x%X\n", chNum, reg.read(PE_TX_BIT_SHIFT));
	int tmpTxBitShift = 100;
	do
	{
	    startUpDly = locateEdge(slot, chPortNum, chNum,
				    reg, hwc,
				    _strtDlyLoSearch, _strtDlyHiSearch,
				    STARTUP_DLY , STARTUP_DLY_VAL_OFFSET, 0 /*write protect*/,
				    status, testId, simArr1, true /*isDirectionHi*/);

	    reg.setResource(pinRsrc);
	    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
		printf("startUpDly = %d, try #%d for TREF of %d, PE_TX_BIT_SHIFT = 0x%X\n", startUpDly, tryNum, curTREF, reg.read(PE_TX_BIT_SHIFT));

	    reTry = false;
	    if (startUpDly < _stDlyMin)
	    {
		reTry = true;
		//if the search fails to find an edge increment the 5nS TREF delay vernier.
		int maxTrefVal = (_txBitShiftOffset != 0) ? _trefSetting5nS + 6 : _trefSetting5nS + 3;
//		if (curTREF < (_trefSetting5nS + 3))
		if (curTREF < (maxTrefVal))
		{
		    curTREF++;
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
			printf ("Try # %d :: updating TREF for port %d to %d\n", tryNum, chPortNum, curTREF);
		    reg.setResource(firstRsrc);
		    writeTrefVern(reg, mptVernTRefInt50, curTREF);

		    tryNum++;
		}
		//if we've already gone 3 tics of 5nS TREF delay (15pS or 8UI @ 533MHz) we need
		//decrement the TX bit shift by 4 on the offending pin and start over again.
		else
		{
		    tweakTxBitShift(pinIter, tmpTxBitShift, testId);

		    MP1SetPeriod::instance()->setCalibrationProgram(false);
		    Core::HWContext::ResourcePusher slipPush(hwc, allRsrcs);
		    setPerObj->check4UiSlip(hwc);
		    MP1SetPeriod::instance()->setCalibrationProgram(true);

		    curTREF = _trefSetting5nS;
		    writeTrefVern(reg, mptVernTRefInt50, curTREF);
		    reTryChan = chNum;
		    //allDone = false;
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
			printf ("Channel %d TREF needs too much adjustment!\n", reTryChan);
		}
	    }
	} while ((tmpTxBitShift >= 4) && (startUpDly < _stDlyMin));  // && reTry);

	if (!reTry)
	{
	    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
		printf("tryNum %d, curTREF = %d, startUpDly = %d\n", tryNum, curTREF, startUpDly);

	    if (startUpDly != -1)
	    {
		if (pin10)
		{
		    atxPortDlyDat[atxPortNum].trefDly = curTREF;
		    atxPortDlyDat[atxPortNum].stDly = startUpDly;
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
		    {
			printf("Channel %d: saving TREF of %d, STARTUP_DLY of %d\n",
			       chNum, atxPortDlyDat[atxPortNum].trefDly, atxPortDlyDat[atxPortNum].stDly);
		    }
		}
		else
		{
		    txPortDlyDat[txPortNum].trefDly = curTREF;
		    txPortDlyDat[txPortNum].stDly = startUpDly;
		    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
		    {
			printf("Channel %d: saving TREF of %d, STARTUP_DLY of %d\n",
			       chNum, txPortDlyDat[txPortNum].trefDly, txPortDlyDat[txPortNum].stDly);
		    }
		}

		if (curTREF > maxTREF)
		    maxTREF = curTREF;

		if (startUpDly > maxSTDLY)
		    maxSTDLY = startUpDly;
	    }

	    snprintf(dlogMsg, sizeof(dlogMsg), "STARTUP_DLY delay found to match with TREF value of %d", curTREF);
	    status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_STARTUP_DLY_SRCH_TID,
					    slot, chNum,
					    startUpDly,
					    (_strtDlyHiSearch + _strtDlyLoSearch) / 2,
					    _stDlyMin /*_strtDlyLoSearch*/ , _strtDlyHiSearch,
					    DCV::DLOG_SCALE_NONE, _dlogUnitType,
					    dlogMsg, 0);

	    if (status)
	    { //if this pin found Tref and passed then set STARTUP_DLY value.
		reg.setResource(pinRsrc);
		reg.write(STARTUP_DLY, startUpDly);

		MP1SetPeriod::instance()->setCalibrationProgram(false);
		Core::HWContext::ResourcePusher slipPush(hwc, allRsrcs);
		setPerObj->check4UiSlip(hwc);
		MP1SetPeriod::instance()->setCalibrationProgram(true);

	    }
	    _startUpDly = startUpDly;
	}

	curTREF = _trefSetting5nS;
	writeTrefVern(reg, mptVernTRefInt50, _trefSetting5nS);  //Restore initial TREF for next port

	//restore this pin to terminate to 50%
	//The termination is on when the pin driver is off, and off when the pin driver is on.
	DIGITAL.SetVih(tempPinM, 1.5);
	DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
	statusOK = status;

//?????
//	if (reTry)
//	    break;

    }  //pin loop

    tryNum++;

    _trefSpecial = false;

    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    {
	printf("maxSTDLY = %d\n", maxSTDLY);
	printf("maxTREF = %d\n", maxTREF);
    }

    //Find max delay based off of STARTUP_DLY and TREF delta
    double minDly = 100e6;
    double maxDly = -1;
    //int minPort = -1;
    int minChan = -1;
    int maxChan = -1;
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
    {
	chNum = (*pinIter).GetBoardChannel();
	int modChan = chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1;

	if ((modChan != 0) &&
	    (modChan != 10) &&
	    (chNum != 69) &&
	    (chNum != 81))
	    continue;

	slot = (*pinIter).GetBoardSlot();
	chPortNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	atxPortNum = chPortNum;

	Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	reg.setResource(rsrc);

	//if we have port with an earlier TREF then adjust their bitshift
	int trefDiff;

	if ((modChan == 0) || (chNum == 69) || (chNum == 81))
	{
	    switch (chPortNum)
	    {
	    case 5:
		if (chNum == 69)
		    txPortNum = 6;
		else
		    txPortNum = 5;
		break;
	    case 6:
		if (chNum == 81)
		    txPortNum = 8;
		else
		    txPortNum = 7;
		break;
	    default:
		txPortNum = chPortNum;
	    }

	    trefDiff = maxTREF - txPortDlyDat[txPortNum].trefDly;
	    //Obtain total delay value by multiplying how far we had to move
	    //TREF by 5(nS) and add the STARTUP_DLY value multiplied by its LSB.
	    //NOTE: At 533MHz there are 2.666 UI per TREF delay tic
	    double totalDly = (trefDiff * 5) + (txPortDlyDat[txPortNum].stDly  * 0.001220703125);
	    if (totalDly < minDly)
	    {
		minDly = totalDly;
		minChan = chNum;
		//minPort = txPortNum;
	    }

	    if (totalDly > maxDly)
	    {
		maxDly = totalDly;
		maxChan = chNum;
	    }

	    txPortDlyDat[txPortNum].totDly = totalDly;

	    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    {
		printf("TX Port %d (channel %d) trefDiff = %d, ST_DLY = %d\n", txPortNum, chNum, trefDiff, txPortDlyDat[txPortNum].stDly);
		printf("   totalDly = %fnS\n", txPortDlyDat[txPortNum].totDly);
	    }
	}
	else if ((modChan == 10))
	{
	    trefDiff = maxTREF - atxPortDlyDat[atxPortNum].trefDly;
	    double totalDly = (trefDiff * 5) + (atxPortDlyDat[atxPortNum].stDly  * 0.001220703125);
	    if (totalDly < minDly)
	    {
		minDly = totalDly;
		minChan = chNum;
		//minPort = atxPortNum;
 	    }

	    if (totalDly > maxDly)
	    {
		maxDly = totalDly;
		maxChan = chNum;
	    }

	    atxPortDlyDat[atxPortNum].totDly = totalDly;

	    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    {
		printf("ATX Port %d (channel %d) trefDiff = %d, ST_DLY = %d\n", atxPortNum, chNum, trefDiff, atxPortDlyDat[atxPortNum].stDly);
		printf("   totalDly = %fnS\n", atxPortDlyDat[atxPortNum].totDly);
	    }
	}
    }  //pin loop

    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    {
	printf("Min delay = %fnS on channel %d\n", minDly, minChan);
	printf("Max delay = %fnS on channel %d\n", maxDly, maxChan);
    }

    if (debugPrint() & (DRIVE_ALIGN_DEBUG_INFO || DRIVE_ALIGN_VERIFY_DEBUG_2))
	printf("findStartUpDly::setting STARTUP_DLY to _startUpDly = %d (Orig %d)\n", _startUpDly, maxSTDLY);

    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    {
	for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
	{
	    chNum = (*pinIter).GetBoardChannel();

	    if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
		((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
		(chNum != 69) && (chNum != 81))
		continue;

	    slot = (*pinIter).GetBoardSlot();

	    Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	    reg.setResource(rsrc);

	    int tmpBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
	    int bitShiftDiff = tmpBitShift - (initTXBitShifts[chNum] & PE_TX_BIT_SHIFT_VAL);

	    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
		printf("Channel %d PE_TX_BIT_SHIFT = %d (diff = %d) before adjustAllTxBitShifts\n", chNum, tmpBitShift , bitShiftDiff);
	}
    }


    //Adjust TX bit shift values based on delta from min delay
    if (_driveAlignTaskType == driveAlignDeSkew)
	adjustAllTxBitShifts(iPins, minDly, true);

//  printf("Setting STARTUP_DLY to MAX value of %d\n", maxSTDLY);
//  utl_IPinMLIter tmpPinIter (iPins.Begin());
//  Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
//  reg.setResource(rsrc);
//  reg.write(STARTUP_DLY, maxSTDLY);

    maxSTDLY = -1;
    writeTrefVern(reg, mptVernTRefInt50, maxTREF);

    // Loop again to recheck our TREF is good for all ports with updated TX bit shifts
    // and maxTREF setting
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
    {
	bool status = true;
	int startUpDly;
	chNum = (*pinIter).GetBoardChannel();

	if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
	    ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
	    (chNum != 69) && (chNum != 81))
	    continue;

	int maxIdx = (_strtDlyHiSearch+1);
	int simArr1[maxIdx];
	getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel

	slot = (*pinIter).GetBoardSlot();
	chPortNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;

	Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	PinML tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));

	DIGITAL.SetVih(tempPinM, 3.0);
	DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);

	setCalibratedCompLevel(tempPinM, chPortNum, 1.50);

	Core::HWContext::ResourcePusher pushit(hwc, rsrc);

	reg.setResource(rsrc);
	int saveTXBS = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
	startUpDly = locateEdge(slot, chPortNum, chNum, reg, hwc,_strtDlyLoSearch , _strtDlyHiSearch,
				STARTUP_DLY , STARTUP_DLY_VAL_OFFSET, 0 /*write protect*/,
				status, testId, simArr1, true /*isDirectionHi*/);

	MP1SetPeriod::instance()->setCalibrationProgram(false);
	Core::HWContext::ResourcePusher slipPush(hwc, rsrc);
	setPerObj->check4UiSlip(hwc);
	MP1SetPeriod::instance()->setCalibrationProgram(true);

	snprintf(dlogMsg, sizeof(dlogMsg), "Re-check STARTUP_DLY delay match with Tref");
	status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_STARTUP_DLY_SRCH_TID + 100,
					slot, chNum,
					startUpDly,
					(_strtDlyHiSearch + _strtDlyLoSearch) / 2,
					_strtDlyLoSearch , _strtDlyHiSearch,
					DCV::DLOG_SCALE_NONE, _dlogUnitType,
					dlogMsg, 0);

	//see if TX bit shift changed during search
	reg.setResource(rsrc);
	int currTXBS = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
	if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	    printf("CH %d TX Bit Shift diff = %d (before search = %dafter search = %d\n", chNum, saveTXBS - currTXBS, saveTXBS, currTXBS);

	if (status)
	{ //if this pin found Tref and passed then set STARTUP_DLY value.
	    if (startUpDly > maxSTDLY)
	    {
		maxSTDLY = startUpDly;
	    }
	}

	//restore this pin to terminate to 50%
	//The termination is on when the pin driver is off, and off when the pin driver is on.
	DIGITAL.SetVih(tempPinM, 1.5);
	DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
	statusOK=status;


	//    if (status)//if this pin found Tref and passed then break out of the pin loop.
	//      break;

    }  //pin loop

    _startUpDly = maxSTDLY;

    if (_driveAlignTaskType == driveAlignVerify)
	_startUpDly += 16;  //Move out a bit for verify

      reg.setResource(firstRsrc);
      reg.write(STARTUP_DLY, _startUpDly);

      MP1SetPeriod::instance()->setCalibrationProgram(false);
      Core::HWContext::ResourcePusher slipPush(hwc, allRsrcs);
      setPerObj->check4UiSlip(hwc);
      MP1SetPeriod::instance()->setCalibrationProgram(true);

    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
    {
	for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
	{
	    chNum = (*pinIter).GetBoardChannel();

	    if (((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 0) &&
		((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) != 10) &&
		(chNum != 69) && (chNum != 81))
		continue;

	    slot = (*pinIter).GetBoardSlot();

	    Core::Resource rsrc ((*pinIter).GetTesterBusResourceItem());
	    reg.setResource(rsrc);

	    int tmpBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
	    int bitShiftDiff = tmpBitShift - (initTXBitShifts[chNum] & PE_TX_BIT_SHIFT_VAL);

	    printf("Channel %d PE_TX_BIT_SHIFT = %d (diff = %d) at the end of findStartUpDly\n", chNum, tmpBitShift , bitShiftDiff);
	}
    }

    if (statusOK)
	return (DCVAPI::DIAGSTATUS_PASS);
    else
	return (DCVAPI::DIAGSTATUS_FAIL);
}  // findStartUpDly()

// ===========================================================================================

// routine to calibrate pin to pin Skew.
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::doCalPin2Pin(utl_IPinML& iPins, int testId,
						      CalPerPin calPerPin[], CalPerPort calPerPort[],
						      bool isUsingPort2Port, bool isFEA)
{
  char dlogMsg[128];

  int chNum, slot, portNum;
  bool statusOK=true;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;
  //int  dbgcnt=0;
  //Loop on every pin and find the 50% fail density (as close as possible)
  int prevPorttxAtx=-1, porttxAtx=0;
  int minSkew=999999, maxSkew=-999999;
  int minSkewChNum=0,maxSkewChNum =0;
  int maxPortSkew=-999999/*,maxPortSkewChNum =0*/;
  
  DCV::GenericDlog::setTargetPresent(); //spr179980

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
  {
      bool status=true;
      chNum= (*pinIter).GetBoardChannel();
      int maxIdx =(_pin2PinHiSearch+1);

      if (isUsingPort2Port)
	  maxIdx =_port2PortHiSearch;

      if (isFEA)
	  maxIdx = _FEAHiSearch;

      int simArr1[maxIdx];
      getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel

      slot = (*pinIter).GetBoardSlot();
      portNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
      porttxAtx = portNum * 2;

      //TODO: ???
      if (checkifchAtx (chNum))
	  porttxAtx+=1;

      Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      PinML tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));

      //Set up channel to drive
      DIGITAL.SetVih(tempPinM, 3.0);
      DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);
      setCalibratedCompLevel(tempPinM, portNum, 1.50);

      //Run search
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      reg.setResource(hwc.getResource());
      if (isUsingPort2Port)
      {
	  calPerPin[chNum].val = locateEdge(slot, portNum, chNum, reg, hwc,
					    _port2PortLoSearch , _port2PortHiSearch,
					    TX_PORT2PORT_DESKEW, TX_PORT2PORT_DESKEW_VAL_OFFSET, 0 /*write protect*/,
					    status, testId, simArr1, true /*isDirectionHi*/);

	  snprintf(dlogMsg, sizeof(dlogMsg), "Adjusting Port2PortDeskew");
	  status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_PORT2PORT_TID,
					  slot, chNum,
					  calPerPin[chNum].val,
					  (_port2PortMax + _port2PortMin) / 2,
					  _port2PortMin, _port2PortMax,
					  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
					  dlogMsg, 0);

	  calPerPin[chNum].isPass = status; // keep track of the pass/fail per pin

	  //Within a port keep track of the smallest TX_PORT2PORT_DESKEW of all PASSING pins.
	  //This is stored in calPerPort[PORT_NUM].val
	  //Also keep track of over-all MAX TX_PORT2PORT_DESKEW
	  if (calPerPin[chNum].isPass)
	  {
	      if (prevPorttxAtx != porttxAtx)
	      {
		  //Initialize new port
		  calPerPort[porttxAtx].val = calPerPin[chNum].val;
		  calPerPort[porttxAtx].isPass = calPerPin[chNum].isPass;
		  prevPorttxAtx=porttxAtx;
		  //std::cout <<  "prevPorttxAtx=porttxAtx =" <<porttxAtx<<" Slot ="<< slot<<" chan = "<<chNum <<endl;
	      }

	      if (calPerPort[porttxAtx].val > calPerPin[chNum].val)
	      {
		  // check if we have a smaller value and save it.
		  calPerPort[porttxAtx].val = calPerPin[chNum].val;
		  calPerPort[porttxAtx].isPass = calPerPin[chNum].isPass;
		  //std::cout <<  "calPerPort[porttxAtx].val = "<<  calPerPort[porttxAtx].val <<" calPerPin[chNum].val =" <<calPerPin[chNum].val<<" porttxAtx ="<<porttxAtx <<endl;
	      }

	      //Save min/max per-pin skew
	      if (maxSkew < calPerPin[chNum].val){
		  maxSkew = calPerPin[chNum].val;
		  maxSkewChNum=chNum;
	      }
	      if (minSkew > calPerPin[chNum].val){
		  minSkew = calPerPin[chNum].val;
		  minSkewChNum=chNum;
	      }

	      if (maxPortSkew < calPerPort[porttxAtx].val){
		  maxPortSkew = calPerPort[porttxAtx].val;
		  //maxPortSkewChNum = porttxAtx;
	      }

	  } // if (calPerPin[chNum].isPass){ /

      }  //if isUsingPort2Port 
      else
      {
	  if (isFEA)
	  {
	      calPerPin[chNum].val = locateEdge(slot, portNum, chNum, reg, hwc,
						_FEALoSearch, _FEAHiSearch,
						PE_CH_DA_DLY, PE_CH_DA_DLY_D_FEA_OFFSET, PE_CH_DA_DLY_D_FEA_WE,
						status, testId, simArr1, false /*isDirectionHi*/);

	      snprintf(dlogMsg, sizeof(dlogMsg), "Pin2Pin skew FEA");
	      status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_PIN2PIN_FEA_TID,
					      slot, chNum,
					      calPerPin[chNum].val,
					      (_FEAMax + _FEAMin) / 2,
					      _FEAMin, _FEAMax,
					      DCV::DLOG_SCALE_NONE, _dlogUnitType, //DCV::DLOG_UNIT_NONE,
					      dlogMsg, 0);
    
          //spr179980 save to STDF  
          //DLog again as floating point with wide limit, 
          //to allow us to see long time trends.                    
          snprintf(dlogMsg, sizeof(dlogMsg), "Pin2Pin skew FEA wide limits");
	      status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_PIN2PIN_FEA_TID,
					      slot, chNum,
					      calPerPin[chNum].val,
					      (_FEAMax + _FEAMin) / 2,
					      TR_NO_FLOAT, _FdFeaMax, //spr179980, TR_NO_FLOAT, 5000
					      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, //_dlogUnitType,
					      dlogMsg, 0);
	  }
	  else  //FD
	  {
	      calPerPin[chNum].val = locateEdge(slot, portNum, chNum, reg, hwc,
						_pin2PinLoSearch , _pin2PinHiSearch,
						PE_CH_DA_DLY, PE_CH_DA_DLY_D_FD_OFFSET, PE_CH_DA_DLY_D_FD_WE,
						status, testId, simArr1, true /*isDirectionHi*/);

	      snprintf(dlogMsg, sizeof(dlogMsg), "Pin2Pin skew");
	      status&= DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_PIN2PIN_FD_TID,
					      slot, chNum,
					      calPerPin[chNum].val,
					      (_pin2PinMax + _pin2PinMin) / 2,
					      TR_NO_FLOAT, _pin2PinMax,
					      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
					      dlogMsg, 0);
	  }

	  calPerPin[chNum].isPass = status; // keep track of the pass/fail per pin

	  if(status)
	  {
	      if (maxSkew < calPerPin[chNum].val)
	      {
		  maxSkew = calPerPin[chNum].val;
		  maxSkewChNum=chNum;
	      }

	      if (minSkew > calPerPin[chNum].val)
	      {
		  minSkew = calPerPin[chNum].val;
		  minSkewChNum=chNum;
	      }
	  }
      }  //if pin deskew

      statusOK &=status;

      //restore this pin to terminate to 50%
      DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetVih(tempPinM, 1.5);
  }  //measure pin loop

  if (isUsingPort2Port) {
    snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing Port2Port; MinPin = %d MinVal= %d, MaxPin = %d MaxVal = %d",
	     minSkewChNum, minSkew, maxSkewChNum, maxSkew );

    int   port2PortDelta = maxSkew - minSkew;
    statusOK&= DCV::GenericDlog::DLog(testId+320, dlogMsg, port2PortDelta,
                                      _port2PortDeltaMin, _port2PortDeltaMax, U_INT, "", slot, 0); //ch =+10 for ATX pins
  }
  else{
    if (isFEA){
      snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing FEA Pin2Pin; MinPin = %d MinVal = %d, MaxPin = %d MaxVal = %d",
	       minSkewChNum,minSkew,maxSkewChNum,maxSkew );

      int pin2PinDelta = maxSkew-minSkew;
      statusOK&= DCV::GenericDlog::DLog(testId+360, dlogMsg, pin2PinDelta,
                                        _FEADeltaMin, _FEADeltaMax, U_INT, "", slot, 0); //ch =+10 for ATX pins
    }
    else{
	snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing Pin2Pin; Pin=%d MinVal= %d, Pin=%d MaxVal=%d",minSkewChNum,minSkew,maxSkewChNum,maxSkew );
	int pin2PinDelta = maxSkew-minSkew;
      statusOK&= DCV::GenericDlog::DLog(testId+340, dlogMsg, pin2PinDelta,
                                      _pin2PinDeltaMin, _pin2PinDeltaMax, U_INT, "", slot, 0); //ch =+10 for ATX pins
    }
  }

  // Normalize the Port2Port values. Basically we need to put the values to as max as possible.
  // Having a max value enables us to get more range for Fixture Cal as we subtract fixture cal
  // lengths from our TX offsets.

  // Obtain the difference between over-all maxPortSkew value and _port2PortHiSearch (currently set to MAX possible value of TX_PORT2PORT_DESKEW).
  // Then loop on all ports and add the offset to them.
  if (isUsingPort2Port)
  {
      const Core::Resource allRsrcs(iPins.GetFilteredTesterBusResource());
      Core::Resource firstRsrc = allRsrcs.getFirstResourceItem();

      int offset = _port2PortHiSearch - maxPortSkew;
      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
      {
	  cout << "Adding offset of " << offset << " to all port-to-port cal values ";
	  cout << "(offset = _port2PortHiSearch of " << _port2PortHiSearch << " - maxPortSkew of " << maxPortSkew << endl;
      }

      if (offset > _startUpDly)
      {
	  //We can't put STARTUP_DLY negative so tweak offset accordingly
	  int tweakVal = offset - _startUpDly;
	  offset -= tweakVal;
	  if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
	      cout << "NOTE: offset exceeded our _startUpDly value so adjusting offset by " << tweakVal << endl;
      }

      for (PortRsrcIter portItr(allRsrcs); !portItr.atEnd(); ++portItr) {
	  portNum = portItr.getInstrRelativeId();

	  int portNumTxAtx = (portNum * 2);//Tx
	  if (calPerPort[portNumTxAtx].isPass)
	      calPerPort[portNumTxAtx].val += offset;

	  portNumTxAtx = (portNum * 2) + 1;//ATx
	  if (calPerPort[portNumTxAtx].isPass)
	      calPerPort[portNumTxAtx].val += offset;
      }

      //At this point our global STARTUP_DELAY number is se to the MAX point found during
      //findStartUpDly.  To normalize out our TX delays we need to subtract out our TXOffset.
      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
	  cout << "Subtracting offset of " << offset << " from _startUpDly value of " << _startUpDly << endl;
      _startUpDly -= offset;

      //Find minimum drdive port-2-port number
      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
	  printf("Normalizing drive port-to-port\n");

      signed int minP2P = 1000000;
      for (PortRsrcIter portItr(allRsrcs); !portItr.atEnd(); ++portItr)
      {
	  portNum = portItr.getInstrRelativeId();
	  int portNumTxAtx=  (portNum * 2); //Tx
	  if (calPerPort[portNumTxAtx].isPass)
	  {
	      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
		  printf("Port %d drive TX P2P = %d\n", portNum, calPerPort[portNumTxAtx].val);
	      if (calPerPort[portNumTxAtx].val < minP2P)
		  minP2P = calPerPort[portNumTxAtx].val;
	  }
	  portNumTxAtx=  (portNum * 2) + 1; //ATX
	  if (calPerPort[portNumTxAtx].isPass)
	  {
	      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
		  printf("Port %d drive ATX P2P = %d\n", portNum, calPerPort[portNumTxAtx].val);
	      if (calPerPort[portNumTxAtx].val < minP2P)
		  minP2P = calPerPort[portNumTxAtx].val;
	  }
      }

      //1) Find miminum port-2-port offsets
      //2) Examine all port-2-port offsets.  If the current port is more than 1200 greater
      //   than the min then subtract 1536 (1 UI) from the current port-2-port offset and
      //   incremente the TX bit shift.
      //3) Call function to update TX bit shift for all frequencies.
      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
	  printf("doCalPin2Pin : minimum port-to-port offset = %d\n", minP2P);

      signed int MAX_P2P_DIFF = 1200;
      for (PortRsrcIter portItr(allRsrcs); !portItr.atEnd(); ++portItr)
      {
	  LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference((*portItr).getInstrInfo()));

	  portNum = portItr.getInstrRelativeId();
	  int portNumTxAtx =  (portNum * 2); //TX
	  for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	  {
	      //	    int m_slot = rItr.getSlotId();
	      int m_chan = rItr.getInstrRelativeId();
	      int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;

	      if ((modChan == 0) || (modChan == 10))
	      {
		  if (modChan == 10)
		      portNumTxAtx++;

		  if (calPerPort[portNumTxAtx].isPass)
		  {
		      signed int curP2P = calPerPort[portNumTxAtx].val;
		      signed int p2pDelta = curP2P - minP2P;


		      if (p2pDelta > MAX_P2P_DIFF)
		      {
			  int txBitShift = (modChan == 0) ? calData.timing.bitCellVern0.tx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI) :  calData.timing.bitCellVern0.atx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI);
			  if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
			  {
			      if (modChan == 0)
				  printf("Port %d (delay ref %d), TX ", portNum, portNumTxAtx);
			      else
				  printf("Port %d (delay ref %d), ATX ", portNum, portNumTxAtx);

			      printf("port to port drive offset of %d is %d greater than the min value of %d\n",
				     curP2P, p2pDelta, minP2P);

			      printf("Port %d current", portNum);
			      if (modChan == 0)
				  printf(" TX");
			      else
				  printf(" ATX");

			      printf(" bit shift = %d\n", txBitShift);
			  }

			  calPerPort[portNumTxAtx].val = curP2P - 1536;

			  txBitShift++;

			  if (modChan == 0)
			      calData.timing.bitCellVern0.tx.accessElement()[0][portNum].setD(txBitShift, MP1::BITCELL_VERN0_UI);
			  else
			      calData.timing.bitCellVern0.atx.accessElement()[0][portNum].setD(txBitShift, MP1::BITCELL_VERN0_UI);

			  signed int newP2p = calPerPort[portNumTxAtx].val;
			  int newTxBitShift =  (modChan == 0) ? calData.timing.bitCellVern0.tx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI) : calData.timing.bitCellVern0.atx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI);

			  if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
			  {
			      printf("Port %d new", portNum);
			      if (modChan == 0)
				  printf(" TX bit shift = %d, new port to port offset = %d\n",
					 newTxBitShift, newP2p);
			      else
				  printf(" ATX bit shift = %d, new port to port offset = %d\n",
					 newTxBitShift, newP2p);
			  }

			  reg.setResource(*rItr);  //Set resource for current port
			  int wrVal = (modChan == 0) ? calData.timing.bitCellVern0.tx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI) : calData.timing.bitCellVern0.tx.accessElement()[0][portNum].getD(MP1::BITCELL_VERN0_UI);
			  reg.write(PE_TX_BIT_SHIFT,  wrVal & PE_TX_BIT_SHIFT_VAL);
			  reg.write(TX_PORT2PORT_DESKEW, calPerPort[portNumTxAtx].val & TX_PORT2PORT_DESKEW_VAL);
		      }
		  }
	      }  //if CH0 or CH10
	  }  //rsrc loop
      }  //port loop

      if (_driveAlignTaskType == driveAlignDeSkew)
	  adjustAllTxBitShifts(iPins, 0);  //Update TX bit shifts across all frequencies

      if (debugPrint() & DRIVE_ALIGN_DEBUG_PORT_ADJ)
	  printf("doCalPin2Pin : Setting STARTUP_DLY to %d\n", _startUpDly);
      reg.setResource(firstRsrc);
      reg.write(STARTUP_DLY, _startUpDly);
  }

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}// doCalPin2Pin()

// ===========================================================================================

// routine to calibrate pin to pin Skew.
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::calPin2Pin(utl_IPinML& iPins, int testId)
{
  char dlogMsg[128];
  CalPerPin calPerPin[MAX_CHANNELS_PER_BOARD_MP1];
  int const MaxPortTxAtx=   MAX_PORT_PER_BOARD_MP1*2;
  CalPerPort calPerPort[MaxPortTxAtx];

  snprintf(dlogMsg, sizeof(dlogMsg), "Port-To-Port de-skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool statusOK=true;

  // initialize the arrays:
  for (int i=0; i<MAX_CHANNELS_PER_BOARD_MP1; i++){
    calPerPin[i].val = 0;
    calPerPin[i].isPass = false;
  }

  for (int i=0; i<MaxPortTxAtx; i++){
    calPerPort[i].val = 0x800;
    calPerPort[i].isPass = false;
  }

  //Do TX pin2pin alignments

  //Loop on every pin and find the 50% fail density (as close as possible)

  //This will be done in 2 steps.:
  // First step is to move the port2port delay untill we get the pin aligned to Tref.
  // In this step we are trying to get the smallest delay on the pin and store it in the Port2Port dly.
  // Second step find out which pin has the smallest offset and use it's Port2Port value to program in the port2port (save to cal struct)
  // Third step run the pin to pin skew again but this time move the pin skew only (PE_CH_DA_DLY).
  // Forth Step find the FEA.

  //step1 and 2
  doCalPin2Pin(iPins, testId,  calPerPin, calPerPort, true /* isUsingPort2Port*/); // do it by moving the port2Port dly
  // Loop on every port and save the cal to the structure. If the port failed don't save it.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  //Core::Resource rsrcs;
  //UTLTesterBusTranslator::instance()->getTesterBusResource(iPins, rsrcs);
  const Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
  LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(firstRsrc.getInstrInfo()));

  int /*slot,*/ port, chNum;
  int lowEnd = _port2PortLoSearch;
  int highEnd = _port2PortHiSearch;
  int calVal=0;
  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    port=portItr.getInstrRelativeId();
    Core::RsrcItemIter rItr(*portItr);
    chNum = rItr.getInstrRelativeId();
    //slot = rItr.getSlotId();
    int portNumTxAtx=  (port*2);//Tx

    if (calPerPort[portNumTxAtx].isPass){ // only update the cal if the port passes
      calVal = calPerPort[portNumTxAtx].val - 200; // minus 200 dec so that the normalized pin can find the edge more accurately
      if (calVal<0) calVal=0;
      calData.timing.deskew.drivePort.accessElement()[portNumTxAtx].setD(calVal, Core::InstrCal::COEFF_C0);
      statusOK&= DCV::GenericDlog::DLog(testId+100,
				      m_slot, chNum,
				      calVal,
				      (highEnd + lowEnd) / 2,
					lowEnd, highEnd,
					DCV::DLOG_SCALE_NONE, _dlogUnitType, //DCV::DLOG_UNIT_NONE,
				      "Saving Port2Port Tx to calStruct -240Lsb ", 0);
     }

    portNumTxAtx= ((port*2)+1); //Atx
    if (calPerPort[portNumTxAtx].isPass){ // only update the cal if the port passes
      int calVal = calPerPort[portNumTxAtx].val - 200;// minus 200 dec so that the normalized pin can find the edge more accurately
      if (calVal<0) calVal=0;
      calData.timing.deskew.drivePort.accessElement()[portNumTxAtx].setD(calVal, Core::InstrCal::COEFF_C0);
      statusOK&= DCV::GenericDlog::DLog(testId+400,
				      m_slot, chNum + 10,
				      calVal,
				      (highEnd + lowEnd) / 2,
					lowEnd, highEnd,
					DCV::DLOG_SCALE_NONE, _dlogUnitType, //DCV::DLOG_UNIT_NONE,
				      "Saving Port2Port Atx to calStruct -240Lsb ", 0);
    }
  }

  snprintf(dlogMsg, sizeof(dlogMsg), "Pin-To-Pin FD de-skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);

  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  calData.timing.deskew.drivePort.writeDataToHw(hwc); // save to HW

  //step3
  doCalPin2Pin(iPins, testId,  calPerPin, calPerPort, false /* isUsingPort2Port*/); // do it by moving the pin2 pin Fd dly
  // Loop on every pin and save the cal to the structure. If the channel failed don't save it.
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    int chNum= (*pinIter).GetBoardChannel();
    if (calPerPin[chNum].isPass){ // only update the cal if the pin passes
      int calVal = calPerPin[chNum].val;
      calData.timing.deskew.drive.accessElement()[chNum].setD(calVal, Core::InstrCal::COEFF_C0);
    }
  }
  //Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  calData.timing.deskew.drive.writeDataToHw(hwc); // save to HW

  //step4 Do perPin Drive Fea
  snprintf(dlogMsg, sizeof(dlogMsg), "Pin-To-Pin FEA de-skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);

  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the loop to stop

Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
    printf("Checking UI slip state in calpin2pin before patternstart\n");

MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, rsrc);
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);

  loader->start("mySeq4", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec to settle.

  doCalPin2Pin(iPins, testId,  calPerPin, calPerPort, false /* isUsingPort2Port*/, true /*isFEA*/); // do it by moving the pin2pin Fea dly

  // Loop on every pin and save the cal to the structure. If the channel failed don't save it.
  int const MAX_LVLSWINGXCMM_IDX (128);
  Cosmos::ArrayOfDouble valSwingArr (MAX_LVLSWINGXCMM_IDX);

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    int chNum= (*pinIter).GetBoardChannel();
    if (calPerPin[chNum].isPass){ // only update the cal if the pin passes
      int valFea = calPerPin[chNum].val;
      int   dvSwing=(valFea<< LVL_SWINGXCMM_SW_FEA_PP_OFFSET); // Fd=0 FEA will be copied on all the table.
      for (int idx=0; idx<MAX_LVLSWINGXCMM_IDX; idx++){ // put the same data on all the table
        valSwingArr [idx]=dvSwing;
      }
      calData.timing.deskew.driveLvlSwing.accessElement()[chNum].setDArray(valSwingArr);
    }
  }
  //Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  calData.timing.deskew.driveLvlSwing.writeDataToHw(hwc); // save to HW


  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}// calPin2Pin()

// ===========================================================================================

// routine to verify placement of drive edges after cal using TREF
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::vrfPin2PinDrive(utl_IPinML& iPins, int testId)
{
  int chNum, slot, port, modChan;
  char dlogMsg[128];
  CalPerPin vrfPerPin[MAX_CHANNELS_PER_BOARD_MP1];

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  snprintf(dlogMsg, sizeof(dlogMsg), "Verify Pin2Pin skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);

  bool statusOK=true;//, status=true;
  int curPort = -1;

  std::map <int, portData> portInfo;
  std::map<int, std::vector<int> > failCnts;

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
  {
      slot = (*pinIter).GetBoardSlot();
      chNum  = (*pinIter).GetBoardChannel();
      port = chNum / MAX_CHANNELS_PER_PORT_MP1;
      modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;

      if (modChan > 9)
	  continue;
      int maxIdx =(_pin2PinHiSearch+1);
      int simArr1[maxIdx];
      getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel

      if (port != curPort)
      {
	  portInfo[port].minVal = 10000;
	  portInfo[port].minChan = -1;
	  portInfo[port].maxVal = -1;
	  portInfo[port].maxChan = -1;
	  curPort = port;
      }

      Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      PinML   tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));
      DIGITAL.SetVih(tempPinM, 3.0);
      DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);
      setCalibratedCompLevel(tempPinM, port, 1.50);
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      reg.setResource(hwc.getResource());
      bool transFound = false;

      short unsigned int detectorCount;
      int firstFailCnt;
      vrfPerPin[chNum].val = -1;

      for (int dlyVal = 0; dlyVal < TREF_CLK_DLY_VAL + 1; dlyVal++)
      {
	  reg.write(TREF_CLK_DLY, (dlyVal << TREF_CLK_DLY_VAL_OFFSET));
	  if (!simMode)
	  { Cosmos::MicroSecDelay::wait(5000); }  //5mSec sec to settle.

	  if (!simMode)
	  {
	      fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
	      Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
	      fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

	      failCnts[chNum].push_back(detectorCount);
	      if (dlyVal == 0)
	      {
		  firstFailCnt = detectorCount;
		  if (debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)
		      printf("First fail cnt = %d\n", firstFailCnt);
	      }
	      else
	      {
		  Core::HWContext::ResourcePusher push2(hwc, rsrc);
		  reg.setResource(hwc.getResource());
		  //int dlySet = reg.read(TREF_CLK_DLY) ;
		  int halfVal = 128;  //firstFailCnt / 2;
		  int portNum = chNum / MAX_CHANNELS_PER_PORT_MP1;
		  if (((firstFailCnt > halfVal) && (detectorCount <= halfVal)) ||
		       ((firstFailCnt < halfVal) && (detectorCount >= halfVal)))
		  {
		      if (vrfPerPin[chNum].val == -1)
		      {
			  transFound = true;
			  int tmpTID = testId;
			  if (_logTidByPin)
			  {
			      tmpTID = testId + chNum;
			      snprintf(dlogMsg, sizeof (dlogMsg), "Linear search using TREF, channel %d", chNum);
			  }
			  else if (_logTidByPort)
			  {
			      tmpTID = testId + (portNum * 100);
			      snprintf(dlogMsg, sizeof (dlogMsg), "Linear search using TREF, port %d", portNum);
			  }
			  else
			      snprintf(dlogMsg, sizeof (dlogMsg), "Linear search using TREF");

			  vrfPerPin[chNum].val = dlyVal;
#if 0
			  DCV::GenericDlog::DLog(tmpTID,      //const int testID
						 slot,      //const int slot
						 chNum,      //const int channel
						 vrfPerPin[chNum].val,
						 0,      //expected
						 0,       //loLimit
						 250,      //hiLimit
						 DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						 _dlogUnitType,          //const DCV::DLOG_UNIT_ENUM   baseUnit
						 "Linear search using TREF (raw)" ,  //const char *comment
						 0);  //const int numDigits=6,
#endif

			  DCV::GenericDlog::DLog(tmpTID,      //const int testID
						 slot,      //const int slot
						 chNum,      //const int channel
						 vrfPerPin[chNum].val * _tverVernLSB,
						 0,      //expected
						 TR_NO_FLOAT,  //loLimit - TR_NO_FLOAT tell dlogger this is a 'one-sided' limit
						 300e-12,      //hiLimit
						 DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						 DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						 "Linear search using TREF" ,  //const char *comment
						 0);  //const int numDigits=6,
		      }


		      if ((!(debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)) || ((debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2) && (dlyVal > (vrfPerPin[chNum].val + 4))))
		      {
			  // printf("\nLoop %d measured %fpS (%d) \n", rptNum,  (vrfPerPin[chNum].val * _tverVernLSB) * 1e12, vrfPerPin[chNum].val);
			  break;
		      }

		  }
	      }


	      if (detectorCount>_TCalTermCount)
	      {
		  cout<<"*****************#######**** CounterVal exeeds limits ="<< detectorCount << endl;
		  break;
	      }
	  }
      }  //delay loop

      if (!transFound)
      {
	  DCV::GenericDlog::DLog(testId,      //const int testID
				 slot,      //const int slot
				 chNum,      //const int channel
				 0,
				 1,      //expected
				 1,       //loLimit
				 1,      //hiLimit
				 DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
				 DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
				 "No transition found!" ,  //const char *comment
				 0);  //const int numDigits=6,
      }

      if (vrfPerPin[chNum].val > portInfo[port].maxVal)
      {
	  portInfo[port].maxVal = vrfPerPin[chNum].val;
	  portInfo[port].maxChan = chNum;
//	  printf("Found new max of %fpS on pin %d of port %d\n", vrfPerPin[chNum].val * 4.6, chNum,  port);
      }

      if (vrfPerPin[chNum].val < portInfo[port].minVal)
      {
	  portInfo[port].minVal = vrfPerPin[chNum].val;
	  portInfo[port]. minChan = chNum;
//	  printf("Found new min of %fpS on pin %d of port %d\n", vrfPerPin[chNum].val * 4.6, chNum,  port);
      }

    //restore this pin to terminate to 50%
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.SetVih(tempPinM, 1.5);
  }  //pin loop

  if (debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)
  {
      std::map<int, std::vector<int> >::iterator pinItr(failCnts.begin());
      for ( ; pinItr != failCnts.end(); pinItr++)
      {
	  printf("  %2d  ", (*pinItr).first);
	  std::vector<int>::iterator fCntItr((*pinItr).second.begin());
	  for ( ; fCntItr != (*pinItr).second.end(); fCntItr++)
	      printf("  %3d  ", *fCntItr);
	  printf("\n");
      }
  }

  double overallMin = 1000;
  double overallMax = -1;
  std::map <int, portData>::iterator datItr(portInfo.begin());
  for (; datItr != portInfo.end(); datItr++)
  {
      int portNum = (*datItr).first;
      int baseChan = portNum * MAX_CHANNELS_PER_PORT_MP1;
      double portMin = (*datItr).second.minVal * _tverVernLSB;
      double portMax = (*datItr).second.maxVal * _tverVernLSB;
      double portSpread = portMax - portMin;

      if (portMin < overallMin)
	  overallMin = portMin;
      if (portMax > overallMax)
	  overallMax = portMax;

      if (debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)
      {
	  printf("Port %d\n", portNum);
	  printf("   Min = %d (%fpS) on channel %d\n", (*datItr).second.minVal, portMin * 1e12, (*datItr).second.minChan);
	  printf("   Max = %d (%fpS) on channel %d\n", (*datItr).second.maxVal, portMax * 1e12, (*datItr).second.maxChan);
	  printf("   Spread = %d (%fpS)\n", (*datItr).second.maxVal - (*datItr).second.minVal, portSpread * 1e12);
      }

      int tempTid = testId + DRIVE_ALIGN_VRF_PORT_SPREAD_TID;
      if (_logTidByPort)
	  tempTid = tempTid + portNum;
      DCV::GenericDlog::DLog(tempTid,      //const int testID
			     slot,      //const int slot
			     baseChan,      //const int channel
			     portSpread,
			     0,      //expected
			     TR_NO_FLOAT,  //loLimit - TR_NO_FLOAT tell dlogger this is a 'one-sided' limit
			     100e-12,      //hiLimit
			     DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
			     DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
			     "Port spread" ,  //const char *comment
			     0);  //const int numDigits=6,
  }
  double overallSpread = overallMax - overallMin;

  DCV::GenericDlog::DLog(testId + DRIVE_ALIGN_VRF_OVRALL_SPREAD_TID,      //const int testID
			 slot,      //const int slot
			 0,      //const int channel
			 overallSpread,
			 0,      //expected
			 TR_NO_FLOAT,  //loLimit - TR_NO_FLOAT tell dlogger this is a 'one-sided' limit
			 200e-12,      //hiLimit
			 DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
			 DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
			 "Overall spread" ,  //const char *comment
			 0);  //const int numDigits=6,

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);

}  //vrfPin2Pin

// ===========================================================================================


// Routine to Calibrate Enable FD and FEA.
bool MPT_DriveAlign::doPinEnable(utl_IPinML& iPins, CalPerPin calPerPin[], std::string testName, int lowEnd, int highEnd, int testId)
{
  char dlogMsg[128];
  //CalPerPin calPerPin[MAX_CHANNELS_PER_BOARD_MP1];

  int chNum, slot, port;
  bool statusOK=true, status=true;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;

  //Loop on every pin and find the 50% fail density (as close as possible)
  int minSkew=999999, maxSkew=-999999;
  int minSkewChNum=0,maxSkewChNum =0;
  int deltaLimitsMax = 0, deltaLimitsMin = 0;
  
  DCV::GenericDlog::setTargetPresent(); //spr179980
    
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    chNum= (*pinIter).GetBoardChannel();

    int maxIdx =highEnd+1;
    int simArr1[maxIdx];
    int simArr2[maxIdx];

    getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel
    getSimVals(simArr2, maxIdx, chNum, false /*isDirectionHi*/); // get a sim value per Channel

    slot = (*pinIter).GetBoardSlot();
    port=chNum/12;
    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
    PinML  tempPinM( UTL_GetPinMLFromPgid(pinIter->GetPgid()));

    DIGITAL.SetVih(tempPinM, 3.0);
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    reg.setResource(hwc.getResource());
    ///startAuxMemPat(reg);
    int hiLimits=0, loLimits=0;

    if ("E_Fd Off to Hi"==testName)
      {
        setCalibratedCompLevel(tempPinM, port, 1.5625);

        calPerPin[chNum].val= locateEdge(slot, port, chNum, reg, hwc, lowEnd,  highEnd,
                                         PE_CH_EN_DLY, PE_CH_EN_DLY_EN_FD_OFFSET,
                                         PE_CH_EN_DLY_EN_FD_WE /*write protect*/,
                                         status, testId, simArr1, true /*isDirectionHi*/);
        hiLimits = _EnFDMax; loLimits = _EnFDMin;
        deltaLimitsMax = _pin2PinDeltaMax; deltaLimitsMin = _pin2PinDeltaMin;
      }
    else if (("E_Fd Off to Lo"==testName))
      {
        setCalibratedCompLevel(tempPinM, port, 1.4375);
        calPerPin[chNum].val= locateEdge(slot, port, chNum, reg, hwc, lowEnd,  highEnd,
                                         PE_CH_EN_DLY, PE_CH_EN_DLY_EN_FD_OFFSET,
                                         PE_CH_EN_DLY_EN_FD_WE /*write protect*/,
                                         status, testId, simArr2, false /*isDirectionHi*/);
        // calPerPin[chNum].val= locateEdge(slot, port, chNum, reg, hwc,_port2PortLoSearch , _port2PortHiSearch,
        //                                 TX_PORT2PORT_DESKEW, TX_PORT2PORT_DESKEW_VAL_OFFSET, 0 /*write protect*/,
        //                                status, testId, simArr1, false /*isDirectionHi*/);
        hiLimits = _EnFDMax; loLimits = _EnFDMin;
        deltaLimitsMax = _pin2PinDeltaMax; deltaLimitsMin = _pin2PinDeltaMin;
       }
    else if ("E_FEA Lo to Off" == testName)
      {
        setCalibratedCompLevel(tempPinM, port, 1.4375);
        calPerPin[chNum].val= locateEdge(slot, port, chNum, reg, hwc, lowEnd,  highEnd,
                                         PE_CH_EN_DLY, PE_CH_EN_DLY_EN_FEA_OFFSET,
                                         PE_CH_EN_DLY_EN_FEA_WE /*write protect*/,
                                         status, testId, simArr1, false /*isDirectionHi*/);
        hiLimits = _FEAMax; loLimits = _FEAMin;
        deltaLimitsMax = _FEADeltaMax; deltaLimitsMin = _FEADeltaMin;
      }
    else if ("E_FEA Hi to Off" == testName)
      {
        setCalibratedCompLevel(tempPinM, port, 1.5625);
        calPerPin[chNum].val= locateEdge(slot, port, chNum, reg, hwc, lowEnd,  highEnd,
                                         PE_CH_EN_DLY, PE_CH_EN_DLY_EN_FEA_OFFSET,
                                         PE_CH_EN_DLY_EN_FEA_WE /*write protect*/,
                                         status, testId, simArr2, true /*isDirectionHi*/);
        hiLimits = _FEAMax; loLimits = _FEAMin;
        deltaLimitsMax = _FEADeltaMax; deltaLimitsMin = _FEADeltaMin;
      }

    calPerPin[chNum].isPass=status; // keep track of the pass/fail per pin

    statusOK &=status;

    //Dlog once as intger, with limits representing 
    //the hardware adjustment range
    snprintf(dlogMsg, sizeof(dlogMsg), "Enable %s", testName.c_str());
    status = DCV::GenericDlog::DLog((testId+10), dlogMsg,  calPerPin[chNum].val,
                          loLimits , hiLimits, U_INT, "", slot, chNum);
    //spr179980
    //DLog again as floating point with wide limit, 
    //to allow us to see long time trends.  
    snprintf(dlogMsg, sizeof(dlogMsg), "Enable %s wide limit", testName.c_str());                        
    status&= DCV::GenericDlog::DLog((testId+10),
					      slot, chNum,
					      calPerPin[chNum].val,
					      (_pin2PinMax + _pin2PinMin) / 2,
					      TR_NO_FLOAT, _FdFeaMax,
					      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE ,
					      dlogMsg, 0); 
                          
    calPerPin[chNum].isPass&=status; // keep track of the pass/fail per pin

    if (calPerPin[chNum].isPass){ // only if pass
      if (maxSkew < calPerPin[chNum].val){
        maxSkew = calPerPin[chNum].val;
        maxSkewChNum=chNum;
      }
      if (minSkew > calPerPin[chNum].val){
        minSkew = calPerPin[chNum].val;
        minSkewChNum=chNum;
      }
    }
    statusOK &=status;

    //restore this pin to terminate to 50%
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.SetVih(tempPinM, 1.5);
  }

  int pin2PinDelta = maxSkew-minSkew;
  snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing Pin2Pin Enable %s; Pin=%d MinVal= %d, Pin=%d MaxVal=%d",testName.c_str(),minSkewChNum,minSkew,maxSkewChNum,maxSkew );
  statusOK&= DCV::GenericDlog::DLog(testId+60, dlogMsg, pin2PinDelta,
                                   deltaLimitsMin , deltaLimitsMax, U_INT, "", slot, 0); //ch =+10 for ATX pins

  //Cleanup

  return (statusOK);
}

// ===========================================================================================

// routine to verify placement of drive edges after cal using TREF
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::vrfPin2PinEnable(utl_IPinML& iPins, int testId)
{
    bool statusOK=true;
#if 0
    bool status=true;
  int chNum, slot, port;
  char dlogMsg[128];
  CalPerPin vrfPerPin[MAX_CHANNELS_PER_BOARD_MP1];

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  snprintf(dlogMsg, sizeof(dlogMsg), "Verify Pin2Pin Enable skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);

  //VTT to VIH
  loader->start("mySeq3", hwc, 0.0, true);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec to settle.

  bool statusOK=true, status=true;
  int curPort = -1;

  std::map <int, portData> portInfoVttVih;
  std::map <int, portData> portInfoVttVil;

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
  {
      slot = (*pinIter).GetBoardSlot();
      chNum  = (*pinIter).GetBoardChannel();
      port = chNum / MAX_CHANNELS_PER_PORT_MP1;

      int maxIdx =(_pin2PinHiSearch+1);
      int simArr1[maxIdx];
      getSimVals(simArr1, maxIdx, chNum, true /*isDirectionHi*/); // get a sim value per Channel

      if (port != curPort)
      {
	  portInfoVih[port].minVal = 10000;
	  portInfoVih[port].minChan = -1;
	  portInfoVih[port].maxVal = -1;
	  portInfoVih[port].maxChan = -1;
	  curPort = port;
      }

      Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      PinML   tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));
      DIGITAL.SetVih(tempPinM, 3.0);
      DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);

      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      reg.setResource(hwc.getResource());

      setCalibratedCompLevel(tempPinM, port, 1.5625);

      vrfPerPin[chNum].val = locateEdge(slot, port, chNum, reg, hwc, 0, 1023, //_port2PortLoSearch , _port2PortHiSearch,
                                        TREF_CLK_DLY, TREF_CLK_DLY_VAL_OFFSET, 0 /*write protect*/,
                                        status, testId, simArr1, false /*isDirectionHi*/);

      if (vrfPerPin[chNum].val > portInfo[port].maxVal)
      {
	  portInfo[port].maxVal = vrfPerPin[chNum].val;
	  portInfo[port].maxChan = chNum;
      }

      if (vrfPerPin[chNum].val < portInfo[port].minVal)
      {
	  portInfo[port].minVal = vrfPerPin[chNum].val;
	 portInfo[port]. minChan = chNum;
      }
  }

  std::map <int, portData>::iterator datItr(portInfo.begin());
  for (; datItr != portInfo.end(); datItr++)
  {
      printf("Port %d\n", (*datItr).first);
      printf("   Min = %d (%fpS) on channel %d\n", (*datItr).second.minVal, (*datItr).second.minVal * 5.0, (*datItr).second.minChan);
      printf("   Max = %d (%fpS) on channel %d\n", (*datItr).second.maxVal, (*datItr).second.maxVal * 5.0, (*datItr).second.maxChan);
      printf("   Spread = %d (%fpS)\n", (*datItr).second.maxVal - (*datItr).second.minVal, ((*datItr).second.maxVal - (*datItr).second.minVal) * 5.0);
  }
#endif

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);

}  //vrfPin2PinEnable

// ===========================================================================================

enum {
    calVttVih = 0,
    calVihVtt,
    calVttVil,
    calVilVtt
};


// Routine to Calibrate Enable FD and FEA.
LTXC::DCVAPI::DiagStatus MPT_DriveAlign::calEnable(utl_IPinML& iPins, int testId)
{
  char dlogMsg[128];
  CalPerPin calEnaFd1 [MAX_CHANNELS_PER_BOARD_MP1];
  CalPerPin calEnaFd2 [MAX_CHANNELS_PER_BOARD_MP1];
  CalPerPin calEnaFea1[MAX_CHANNELS_PER_BOARD_MP1];
  CalPerPin calEnaFea2[MAX_CHANNELS_PER_BOARD_MP1];

  //  int chNum, slot, port;
  snprintf(dlogMsg, sizeof(dlogMsg), "Driver Enable de-skew");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool  status=true;

  // initialize the arrays:
  for (int i=0; i<MAX_CHANNELS_PER_BOARD_MP1; i++){
   calEnaFd1[i].val = 0;
   calEnaFd1 [i].isPass = false;
   calEnaFd2[i].val = 0;
   calEnaFd2 [i].isPass = false;
  }

  //  MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, 1.5625);//Warren suggested 1.5625

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Resource firstRsrc(rsrc.getFirstResourceItem());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher slotPush(hwc, rsrc);  //Populate hwc with rsrc contents

  loader->start("mySeq3", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec to settle.

  status = doPinEnable(iPins, calEnaFd1, "E_Fd Off to Hi", _EnFDLoSearch, _EnFDHiSearch, testId+200);

  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the pattern to clear
  loader->start("mySeq6", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec to settle.
  status &= doPinEnable(iPins, calEnaFea1, "E_FEA Hi to Off",  _FEALoSearch, _FEAHiSearch, testId+400);

  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the pattern to start

  //MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, 1.4375);//Warren suggested 1.4375

  loader->start("mySeq2", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time for the pattern to start

  status &= doPinEnable(iPins, calEnaFd2, "E_Fd Off to Lo", _EnFDLoSearch, _EnFDHiSearch, testId+600);

  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the pattern to clear
  loader->start("mySeq5", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec to settle.

  status &= doPinEnable(iPins, calEnaFea2, "E_FEA Lo to Off", _FEALoSearch, _FEAHiSearch, testId+800);

  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the pattern to start

  // Loop on every pin and save the cal to the structure. If the channel failed don't save it.

  LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(firstRsrc.getInstrInfo()));


  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    int slot = (*pinIter).GetBoardSlot();
    int chNum= (*pinIter).GetBoardChannel();
    if ((calEnaFd1[chNum].isPass)&&(calEnaFd2[chNum].isPass)){ // only update the cal if the port passes
      int calValFd = (((calEnaFd1[chNum].val + calEnaFd2[chNum].val)/2.0)+0.5); // get the average of FD.
      // cout <<" Saving Cal calValFd =" <<calValFd<<std::endl;
      calValFd  &= PE_CH_EN_DLY_EN_FD;

      int calValFea = ((calEnaFea1[chNum].val + calEnaFea2[chNum].val)/2)+0.5; // get the average of FEA.
      int calValFeaShifted = (calValFea  << PE_CH_EN_DLY_EN_FEA_OFFSET) & PE_CH_EN_DLY_EN_FEA;
      // cout <<" Saving Cal calValFeaShifted =" <<calValFeaShifted<<std::endl;

      //cout <<" Saving Cal calValFd =0x" << std::hex<<calValFd<<" Saving Cal calValFea =0x" <<calValFea<< std::dec<<std::endl;
      int calVal = calValFeaShifted | calValFd;

     calData.timing.deskew.enable.accessElement()[chNum].setD(calVal, Core::InstrCal::COEFF_C0);

     snprintf(dlogMsg, sizeof(dlogMsg), "Saving Enable Fd Average between hi and Lo to CalFile");
     status&= DCV::GenericDlog::DLog(testId+1000,
				     slot, chNum,
				     calValFd,
				     (_EnFDMax + _EnFDMin) / 2,
				     _EnFDMin, _EnFDMax,
				     DCV::DLOG_SCALE_NONE, _dlogUnitType, //DCV::DLOG_UNIT_NONE,
				     dlogMsg, 0);

     snprintf(dlogMsg, sizeof(dlogMsg), "Saving Enable FEA Average between hi and Lo to CalFile");
     status&= DCV::GenericDlog::DLog(testId+1,
				     slot, chNum,
				     calValFea,
				     (_FEAMax + _FEAMin) / 2,
				     _FEAMin, _FEAMax,
				     DCV::DLOG_SCALE_NONE, _dlogUnitType, //DCV::DLOG_UNIT_NONE,
				     dlogMsg, 0);
    }
  }

  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  calData.timing.deskew.enable.writeDataToHw(hwc); // save to HW

  if (status)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}

//The first step in this process is to precisely calibrate the reference level of the high speed comparators on the finger board.
//1.	All pins of the port being calibrated are set to 1.5 volts. No pins are toggling.
//2.	Using the fail counter on the finger board the level is set on the reference comparator until the fail density closest to 50% is achieved.
//3.	This same process is done on each port and the port reference level is stored and used on all subsequent timing calibrations.
//Note that the reference level is a function of the finger board and the MPT board.

//This step aligns DH and DL edges using the golden comparator.
//One channel drives a 0-3V pulse, while the remaining channels drive a static termination voltage,
//yielding a signal at the common node that is attenuated by a factor of 1/12 at the composite DOTs.
//The following steps are used to align the drivers at the composite DOT. Note that the Timing calibration Finger board is in place for the next four procedures:
//TXCK[0:11] Setup and Calibration (The following describes the setup for calibrating the rising edge of all PEs)
//1.	Set TXCK and ALTXCK to 533 1/3 MHz (full rate) in DIV2mode (RATE_CLKDIV). (Moon count period should equal 1.020 msecond). TREF should be at the default setting.
//2.	Issue sync and rewrite the calibration frequency to realign the moon counters
//3.	Set the pattern to output a 50% duty cycle (17 consecutive 1s followed by 17 consecutive ZEROS) at moon period sourced from pattern memory
//4.	Bypass Falling edge adjust. (SEL_FEA_DA = 0, SEL_FEA_EN = 0)
//5.	Set the AN_IN source DAC to a fixed level of 1.5 volts
//6.	Set PE Comparator levels to -0.5 Volts.
//7.	The LVL_SWINGXCMM lookup table is filled with 0x0
//8.	Set the PE_CH_DA_DLY for all channels to 0x00.
//9.	Set TX_T0_OFFSET_PE and TX_T0_OFFSET_CM to 0x0.
//10.	Set TX_CLK_DIV_OS to 0x00 for both TXCK and ALTXCK
//11.	Set TX_PORT2PORT_DESKEW to 4ns
//12.	Set channels 1 through 11 drivers to a fixed level of 1.5 volts. Static 1.5 is achieved by programming VIH to 1.5 and selecting SEL_DIAG_D = 0, SP_D = 1, SEL_ASYNC_DA = 0, SEL_PAT_DA = 0
//13.	Set 0  3 Volt drive on channel 0 and adjust STARTUP_DLY for Metastability as seen by the Finger board FPGA
//14.	Now adjust PORT2PORT_DESKEW such that all ports are at their optimum Metastability point.
//15.	Do the same for ALTXCK channels.
//16.	Set the TXCK and ALTXCK to full rate (DIV=1) and increment TX_CLK_DIV_OS to re-find Metastability as seen by the Finger board FPGA.
//17.	Now set pins not under test to static 1.5 V and cycle through pins 0 through 11 one at a time to find the minimum value of TX_PORT2PORT_DESKEW for each port
//18.	Once the minimum value of TX_PORT2PORT_DESKEW has been found for each port,
//enable pins one at a time and use the PE verniers to find the metastable point for each channel.
//19.	Repeat this process for each PE. This completes TX_PORT2PORT_DESKEW and Pin-Pin vernier calibration for channels 0-11 for all channels.

//Enable alignment
//Enable alignment is similar to DATA Alignment with the following exceptions:
//1.	TXCK is shared with DATA so that part of the alignment is not repeated
//2.	The TERM to HI and TERM to LO edges are found and the value used is the average of these two values.
//3.	The signal swing for the ENABLE transitions is half the amplitude of the DATA transition.
//4.	The finger board comparator level is set to 1.562.5 mV above the calibrated value
//for the OFF to HI (and  HI to OFF) transition and 1.437562.5 mV below the calibrated value volts for the OFF to low LO transition(and LO to OFF) transition
//5.	For the FEA calibration the comparator levels are the same for HI to OFF transition and LO to OFF transition respectively.

//Drive FEA
//1.	Once FD adjustment is complete for the port the pattern is inverted
//(this may be done by setting the Polarity bit D15 HI in PE_CH DA_PATH_CTL). FEA is enabled (SEL_FEA_DATA = HI)
//2.	TREF is left at the same setting as for FD adjustment.
//3.	Starting with an initial FEA setting of 0x15, adjust FEA until the same fail density is measured for the falling edge as was measured for the rising edge.


DCVAPI::DiagStatus MPT_DriveAlign::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    GenericDlog::useRegistry(MPT_cal_Registry);
    GenericDlog::DLogTestTitle("Drive Align");

    if (debugPrint())
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, _dlogUnitType,
			       "MPT_DriveAlign before init pins", 0);
    initTest(iPins);

    if (debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, _dlogUnitType,
			       "MPT_DriveAlign after init pins", 0);

    if (_driveAlignTaskType == driveAlignDeSkew)
    {
	//Init cal data in calfile structure
	MptInitCalfactors(iPins, MPT_DrivePinDeskew_Cal);
	MptInitCalfactors(iPins, MPT_DrivePortDeskew_Cal);
	MptInitCalfactors(iPins, MPT_EnablePinDeskew_Cal);
    }

    if (debugPrint() & DRIVE_ALIGN_VERIFY_DEBUG_2)
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, _dlogUnitType,
			       "MPT_DriveAlign after init cal factors", 0);

    MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, 1.5);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Loop on all slots - setup HW
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	//
	//Do basic setup of hardware
	//

	int slot = slotItr.getSlotId();
	//	printf("Initializing slot %d\n", slot);

	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource

        if (fingerMap[slot] != NULL)
	    reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3); // turn on the finger card power

        selectTRefSource(reg, mptTrefSrc50);  //Select clkref50 var200  clock for TREF
        //       Set coarse delay for Tref (5nS step)
        writeTrefVern(reg, mptVernTRefInt50, _trefSetting5nS);

        reg.write(TX_T0_OFFSET_PE, 0);  //Make sure that this is 0 to begin with
        reg.write(T0_OFFSET_CM, 0);  //Make sure that this is 0 to begin with
        reg.write(CAL_LOAD_CTL, CAL_LOAD_CTL_CON_TCAL_LVL  |CAL_LOAD_CTL_CON_TCAL_LVL_WE);  //Connect External Dac to Tcal Lvl

        reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);  //Sync Tref

        writeTrefVern(reg, mptVernTRefExt50, _trefSetting);

	//configure the Drive Data Differential N channels to receive the data from the P channels.
        //For example in PE0, pin channel 9 and 11 will get the data from pin channel 8 and 10.
        // This is needed because there is no MemCh for ch9,11,21,.. With the folling setting we will be able to
        // get the pattern out using the patterns from the channels neighbor.(ie: ch9 will get the pattern from ch8)
        Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
        diffNegRsrcs &= hwc.getResource(); // only select this segment.
        reg.setResource(diffNegRsrcs);
        // Data Path Ctl
        reg.write(PE_CH_DA_PATH_CTL,
                  PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                  PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)
                  );
    }

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());

    DIGITAL.SetVref(pins_Ml, 1.5);
    DIGITAL.SetVih(pins_Ml, 1.5);
    DIGITAL.SetVil(pins_Ml, 0.0);
    DIGITAL.SetVoh(pins_Ml, -0.5);

    // DIGITAL_DRV_MODE_PATTERN indicates that the driver is under pattern control.
    //DIGITAL_DRV_MODE_HIGH indicates that the driver is at the high level and that the pattern control is overridden.
    // DIGITAL_DRV_MODE_LOW indicates that the driver is at the low level and that the pattern control is overridden.
    // DIGITAL_DRV_MODE_OFF indicates that the driver is off and that the pattern control is overridden.
    // DIGITAL_DRV_MODE_ON indicates that the driver is on and that the pattern control is overridden.
    DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_HIGH);

    // DIGITAL_LD_MODE_OFF - disables any form of termination. This is the default mode upon initialization.
    // DIGITAL_LD_MODE_ACTIVE_LOAD - enable the programmable load under pattern control. The active load is on when the pin driver is off, and off when the pin driver is on.
    // DIGITAL_LD_MODE_VTT - DUT outputs to be terminated to Vref with a 50 Ohm load under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on.
    // DIGITAL_LD_MODE_HVTT - DUT outputs to be terminated to Vref with a 50 Ohm load under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on. HVTT is valid for FX2 and FX-HS digital only. The user must set a constraint for Vref (in the PackageTool > Pin Types > Show Parameters) greater than 6.5V to use HVTT above 6.5V. The use of transmission clamps is not allowed when HVTT is enabled.
    // DIGITAL_LD_MODE_RLOAD - enable the resistive load termination under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on.
    DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);

    // DIGITAL_DRV_STATE_OFF indicates that the driver is currently off.
    //DIGITAL_DRV_STATE_LOW indicates that the driver is currently at the logic low level (Vil).
    // DIGITAL_DRV_STATE_HIGH indicates that the driver is currently at the logic high level (Vih).
    DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_HIGH);//sets the driver to the logic high level (Vih).

    DIGITAL.Connect(pins_Ml, DIGITAL_DCL_TO_DUT);

    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

    // Loop on slots selected and calibrate the following:
    //Port2Port TX and ATX, Pin2Pin, Enable and FEA

    PinGroupFilter filtGrpBy1(iPins, 1 );
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());


    //Load the patterns on all the MPT boards.
//    fileName += "/unison/dcv/patterns/mpt/DriveAlignCal.pat";
    std::string fileName = GetPatternFilePath("mpt","pinAlign.pat");
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    SeqSetup(rsrc);


    MP1SetPeriod::instance()->setCalibrationProgram(true);
    loader->load(fileName.c_str(), hwc, true);

    if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
	printf("Checking UI slip state after pattern load\n");

//    Core::HWContext::ResourcePusher slipPush(hwc, rsrc);
//    if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
//	printf("Finding initial UI slip state\n");

//    setPerObj->findInitialSlipState(hwc);

    Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
    reg.setResource(hwc.getResource());  //Set reg to current resource
    reg.write(STARTUP_DLY, 0);  //Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

MP1SetPeriod::instance()->setCalibrationProgram(false);
//Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);

    if(debugPrint() & DRIVE_ALIGN_DEBUG_REG_DUMP)
	readRegs(rsrc);

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	int slot = (*slotItr).first;
	utl_IPinML thisSlotIPinMl =((*slotItr).second);
	Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
	Core::HWContext::ResourcePusher pushitForThisSlot(hwc, thisSlotRsrc);

	bool fingerStat=false;
	if ((fingerMap[slot] != NULL) || simMode)
	    fingerStat=true;

	DCV::GenericDlog::DLog(0, "Check Finger Board",  fingerStat,
			       TRUE , TRUE, U_BOOL, "", slot, 0);

	if (fingerStat)
	{
	    calStatus |= calCompDac  (thisSlotIPinMl, DRIVE_ALIGN_COMP_DAC_CAL_TID); // testId forclockDiv is from 0~10,000

	    //EXPERIMENTAL_CODE!!!!!!!!!!!!!
	    if (_txBitShiftOffset != 0)
	    {
		for (PortRsrcIter portItr(thisSlotRsrc); !portItr.atEnd(); ++portItr)
		{
		    Core::RsrcItemIter rItr(*portItr);

		    int m_slot = rItr.getSlotId();
		    int m_chan = rItr.getInstrRelativeId();
		    Core::HWContext::ResourcePusher slotPush(hwc, *rItr);  //Populate hwc with slotItr contents
		    reg.setResource(hwc.getResource());  //Set reg to current resource

		    if (debugEnable)
			printf("Initializing slot %d, channel %d\n", m_slot, m_chan);
		    int initTXbitshift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
		    if (debugEnable)
			printf("    Initial PE_TX_BIT_SHIFT = %d\n", initTXbitshift);
		    reg.write(PE_TX_BIT_SHIFT, initTXbitshift + _txBitShiftOffset);
		    if (debugEnable)
			printf("    New PE_TX_BIT_SHIFT = %d\n", initTXbitshift + _txBitShiftOffset);
		}
	    }
	    //END EXPERIMENTAL_CODE!!!!!!!!!!!!!

	    loader->start("mySeq1", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
	    Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to start

	    calStatus |=  findStartUpDly(thisSlotIPinMl, DRIVE_ALIGN_STARTUP_DLY_TID); // testId for Tref is from 10,000 ~20,000

	    if (_driveAlignTaskType == driveAlignDeSkew)
	    {
		calStatus |= calPin2Pin  (thisSlotIPinMl, DRIVE_ALIGN_DRIVE_DESKEW_TID);
	    }
	    else if (_driveAlignTaskType == driveAlignVerify)
	    {
		calStatus |= vrfPin2PinDrive(thisSlotIPinMl, DRIVE_ALIGN_DRIVE_VRF_TID);
	    }

	    if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
		printf("Checking UI slip state after port-to-port/pin-to-pin cal\n");

	    MP1SetPeriod::instance()->setCalibrationProgram(false);
	    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);
	    setPerObj->check4UiSlip(hwc);
	    MP1SetPeriod::instance()->setCalibrationProgram(true);

	    Core::HWContext::ResourcePusher pushit3(hwc, thisSlotRsrc);// TODO: Don't need to push it again.
	    loader->clearFlag(hwc, 0);
	    Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the loop to stop
	}
    }  //slot loop

    if (!_skipEnable)
    {
	Core::HWContext::ResourcePusher pushit2(hwc, rsrc);// TODO: Don't need to push it again.
	for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
	{
	    int slot = (*slotItr).first;
	    utl_IPinML thisSlotIPinMl =((*slotItr).second);

	    bool fingerStat=false;
	    if ((fingerMap[slot] != NULL)|| (simMode))
		fingerStat=true;

	    if (fingerStat)
	    {
		if (_driveAlignTaskType == driveAlignDeSkew)
		    calStatus |= calEnable (thisSlotIPinMl, DRIVE_ALIGN_ENABLE_DESKEW_TID);
		else if (_driveAlignTaskType == driveAlignVerify)
		    calStatus |= vrfPin2PinEnable(thisSlotIPinMl, DRIVE_ALIGN_ENABLE_VRF_TID);
	    }
	}
    }

    Core::HWContext::ResourcePusher pushit3(hwc, rsrc); // TODO: Don't need to push it again.
    loader->abort(hwc);
    loader->unload(hwc);

    if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
	return (DCVAPI::DIAGSTATUS_FAIL);
    else
	return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_DriveAlign::Execute

void MPT_DriveAlign::TaskCleanup(const utl_IPinML& iPins)
{
    if (debugPrint() & DRIVE_ALIGN_DEBUG_INFO)
	printf("Executing MPT_DriveAlign::TaskCleanup\n");

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Loop on all slots - setup clock divider
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource
	reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3_RESET); // turn Off the finger card power
    }

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    loader->abort(hwc);
    loader->unload(hwc);

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
    DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
    DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);
}
