
/*************************************************************************\
 * (c) Copyright 2013, LTX-Credence Corporation                            *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_DiffCompVrf.cpp
//
// Purpose: Contains MPT Differential Comparator Test definition.
//
// History:
//          04/01/2013 Ming Fu.  Rev. 1.0  Created
//          01/06/2015 Adel S.   Refactored to use the generic search.
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "Unison.h"
#include "libdiags/DcvUtils/DcvUtils.h"  // for DCV generic search
#include "libdiags/DcvUtils/DcvZoneSearch.h"  // for DCV generic search
#include "MPT_DiffCompVrf.h"           // class definition.
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "MPT_Verify_TestID_Registry.h"
#include "check/MPT_CheckerSupport.h"
#include "vi/diag/VIDiag.h"
#include "common/MptPpmuTestSupport.h"  //DC specs and global vars

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_MP1::SEG1;
using namespace DCV;

namespace 
{
  ChkUtils chkUtils;

  const unsigned SAMPLES(10);             // number of smaples for linear search 
  bool debugSearchEnable=false;
  double forceVSet=0; // keep track of the voltage set. For debug purposes.

  double loLimit;                   // low limit for search dlog
  double hiLimit;                   // high limit for search dlog
  double exptVal   ( 0.0);          // expect value
  double allowLimit( 0.1);          // 10% of expected value
  double startVal  (-1.0);          // search start point
  double stopVal   (+1.0);          // search stop point
  static const int LINEAR_STEP_ZONE_PADDING	 = 9; // add some padding steps to the linear search to search 9 wider steps further than the hotzone.
 
  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  const double FULL_SCALE_VOLT(6.0);
  const double MID_VOLT(1.5);
  const double MIN_VOLT(MID_VOLT - FULL_SCALE_VOLT / 2);
  unsigned int const SIGNED_BIT_16(0x00008000);

  double convertToVF(int hwVal)
  {
    bool neg(false);
    if (hwVal & SIGNED_BIT_16) {
      hwVal = ~hwVal + 1;
      neg = true;
    }
    double fVal((hwVal & PAT::PMU_FV_REF_VAL) * PAT::PMU_FV_REF_VAL_LSB);
    if (neg)
      fVal = -fVal;
    return fVal;
  }

  unsigned int convertFromVF(double val)
  {
    unsigned int hwVal(0);
    if (val >= 0) {
      hwVal = static_cast<unsigned int>(static_cast<int>(val/PAT::PMU_FV_REF_VAL_LSB + 0.5)) & PAT::PMU_FV_REF_VAL;
    } else {
      hwVal = static_cast<unsigned int>(static_cast<int>(fabs(val)/PAT::PMU_FV_REF_VAL_LSB + 0.5)) &  PAT::PMU_FV_REF_VAL;
      hwVal = ~hwVal + 1;
    }
    return hwVal;
  }

};

//----------------------------------------------------------
// DiffCompSearchStep
//   This is an intermediate base class derived from DCV::DcvSearchStep
//   Derived class must implement the DcvSearchStep pure-virtual method:
//     SetupStep(utl_IPinML &iPins, int zoneVal)
//   

class DiffCompSearchStep : public DCV::DcvSearchStep
{
private:

  const utl_IPinML      &theSliceRef;
  int   samplesPerExecRef;
public:
  //----------------------------------
  // Constructor parameters:
  //   theSlice           - pins to be searched
  //   pins_per_hotzone   - pin grouping:
  //                          0 = all pins in one hotzone
  //                          non-zero = one zone per slot == 1 for timing cal purposes
  //   samples_per_exec   - set this to the register value which will occur
  //   lsb                - the LSB of the start/stop (searched) values

  DiffCompSearchStep(
                     const utl_IPinML               &theSlice,
                     unsigned int                    pins_per_hotzone,
                     unsigned int                    samples_per_exec,
                     double                          LSB
                     )
    : DcvSearchStep(theSlice, pins_per_hotzone, samples_per_exec, LSB, LINEAR_STEP_ZONE_PADDING)
    , theSliceRef(theSlice)
    , samplesPerExecRef(samples_per_exec)
  {
  };

  //----------------------------------
  virtual ~DiffCompSearchStep() {};

  //----------------------------------
  // SetupStep() is called to Use PPMU to force voltage.
  // Implements the mandatory pure-virtual method of the base class.
  bool SetupStep(const utl_IPinML &iPins, int hwVal)
  {
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    double dVal (convertToVF(hwVal));
    forceVSet=dVal; // Save this value for debug purposes.

    VIDIAG.ForceVDCV(pins, dVal);
    TIME.Wait(200e-6); // 200 uSecs settling time.

    return true;
  }

  // ExecuteStep() -.
  // Implements the non-mandatory plain-virtual method of the base class.
  bool ExecuteStep(void)
  {
    return true; // nothing to do here.
  }

  // Implements the mandatory pure-virtual method of the base class.
  void GetSampleCounts(const utl_IPinML &iPins, UnsignedS1D &passCounts)
  {
    unsigned int nPins = iPins.GetNumSRecs();
    UnsignedS1D rdData(nPins, 0);
    passCounts.Resize(nPins, 0);

    for (int cnt = 0; cnt < samplesPerExec; cnt++)
      {
        DcvUtils::DmaRead(iPins, PAT::PE_CH_FLG_STAT, rdData);
      
        int index = 0;
        for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
          passCounts[index] += ((rdData[index] >> PAT::PE_CH_FLG_STAT_RAW_DIFF_C_OFFSET) & 0x1);
          ++index;
        }
      }

    if (debugSearchEnable){
      int index = 0;
      for (utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); pIter++) {     // transfer length offsets
        int slot   = (*pIter).GetBoardSlot();
        int chan   = (*pIter).GetBoardChannel();
        cout<<"GetSampleCounts: slot= "<<slot<<" chNum= "<<chan<<" forceVSet= " <<forceVSet<<" passCnt= "<<  passCounts[index]<<" index= "<<index<<endl;
        ++index;
      }
    }
  }

}; // end class DiffCompSearchStep


//*************************************************************************
  // MPT_DiffCompVrf::Execute()
  //*************************************************************************
  LTXC::DCVAPI::DiagStatus MPT_DiffCompVrf::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("Differential Comparator Vrf");
  DiagSupportLib::GetCharParameter("Start",   startVal);
  DiagSupportLib::GetCharParameter("Stop",    stopVal);
  DiagSupportLib::GetCharParameter("DebugSearchEnable", debugSearchEnable);  

  // Init PEs
  chkUtils.SetPeToDefaultValues(iPins);
  chkUtils.InitPEsForDiffComp(iPins);

  if (debugSearchEnable)
    PERegisterDump(iPins);

  // Get Odd & Even pins: 
  PinGroupFilter filtGrpByEven(iPins, EvenPins);
  PinGroupFilter filtGrpByOdd(iPins, OddPins); 

  utl_IPinML evenPins(filtGrpByEven.PinMLGroup());
  utl_IPinML oddPins (filtGrpByOdd.PinMLGroup());

  exptVal = (stopVal+startVal)/2;
  loLimit = exptVal - allowLimit;
  hiLimit = exptVal + allowLimit;
  double midpoint = (startVal + stopVal)/2;

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  PinML oddpinsMl = UTL_GetPinMLFromPgid(iPins.GetPgid());

  VIDIAG.ConnectDCV(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.SetMeasureIRange(pins, 4e-6);  //replace bit pushing
  VI.SetMeasureVRange(pins, 3.5);
  VIDIAG.ForceVDCV(oddpinsMl, midpoint); // basically the odd pins will drive a 0. This is the other side of the comparator.
  TIME.Wait(1e-3);

  //find zones Top and Bottom.
  // Instantiate the SearchStep object
  DiffCompSearchStep search_step(
                                 evenPins,
                                 /* pins_per_hotzone    */ (unsigned int) 1,     // One hotzone per board
                                 /* samples_per_exec    */ (unsigned int) SAMPLES,   
                                 /* LSB                 */ PAT::PMU_FV_REF_VAL_LSB
                                 );

  unsigned int  searchBegin (convertFromVF(startVal));  // must result in the "lo" (minimum count) state
  unsigned int  searchEnd (convertFromVF(stopVal));    // must result in the "hi" (maximum count) state

  IntS1D zoneBottoms;
  IntS1D zoneTops;
  FloatS1D     searchResults;

  status = DcvSearchFindZoneBoundaries(
                                       /* DcvSearchStep    &search_step      */ search_step,
                                       /* unsigned int      startValue       */ searchBegin,  // NOTE: unsigned int, not int
                                       /* unsigned int      stopValue        */ searchEnd,    // NOTE: unsigned int, not int
                                       /* unsigned int      resolution       */ 0x0001,
                                       /* unsigned int      num_samples      */ search_step.samplesPerExec, // See NOTEA
                                       /* IntS1D           &bottom_result    */ zoneBottoms,
                                       /* IntS1D           &top_result       */ zoneTops);

  if (debugSearchEnable){
    unsigned int  numHotZones(search_step.zoneList.size());
    for (int i=0; i<numHotZones; i++){
      utl_IPinMLIter pinIter ( search_step.searchPins.Begin()); // just get the first slot
      int slot = (*pinIter).GetBoardSlot();
      std::ostringstream logMsg;
      logMsg << " SRCH: LinearStep HotZone= "<< i <<" Start Zone= "<< zoneBottoms[i]<<", Stop Zone= "<<zoneTops[i];
      GenericDlog::DLogPassMessage(slot, 0, 8, " Before Linear Search ", logMsg.str().c_str());
    }
  }

  status &= DcvLinearSearch (
                             /* DcvSearchStep    &search_step      */ search_step,
                             /* IntS1D            startValue       */ zoneBottoms,
                             /* IntS1D            stopValue        */ zoneTops,
                             /* unsigned int      step_size        */ 1,
                             /* unsigned int      num_samples      */ search_step.samplesPerExec, // See NOTEA 
                             /* FloatS1D         &result           */ searchResults);

  if (debugSearchEnable)
    std::cout << "\t    linear search results: " << searchResults << std::endl;

  char   strMsg[256];  
  double measVal;

  int index = 0;
  for (utl_IPinMLIter pIter=evenPins.Begin(); !pIter.End(); ++pIter)
    {
      int slot   = (*pIter).GetBoardSlot();
      int chan = (*pIter).GetBoardChannel();

      measVal = searchResults[index];
      if (isSim()) {
        measVal = exptVal;
      }
      snprintf(strMsg, sizeof(strMsg), "Search Range: %0.1fV -> %0.1fV",
               startVal, stopVal);
      status &= DCV::GenericDlog::DLog(0, strMsg, measVal, loLimit,
                                       hiLimit, U_MV, NULL, slot, chan);
      ++index;
    }

  VIDIAG.DisconnectDCV(pins);

  if (!status) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  return DCVAPI::DIAGSTATUS_PASS;
}


void MPT_DiffCompVrf::TaskCleanup(const utl_IPinML& iPins)
{
  // Restore PE's
  chkUtils.RestorePEsAfterDiffComp(iPins);
}


