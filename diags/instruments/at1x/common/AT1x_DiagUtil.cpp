
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*                                                                         *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_DiagUtil.cpp
//
// Purpose: Utility functions for use by AT1x diags.
//
// History:
//   10/26/2016 Anthony T.     Created
//
//////////////////////////////////////////////////////////////////////////



// Linux system header files
#include <math.h>
#include <ostream>
#include <sstream>
#include <map>
#include <set>
#include <string.h>   // memcmp
#include <iostream>
#include <iomanip>

// Unison & LTXC header files
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.
#include "common/AT1x_DiagUtil.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                  // for GenericDlog::
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"         // for RsrcItemIter
#include "phx_at1x/at1xGlobals.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "instrument_generic/i2c/I2cGpio.h" // for GPIO device (supports PCA9501 GPIO section).

using std::vector;
using namespace LTXC;
using namespace LTXC::Core;
using namespace DCV;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using LTXC::Cosmos::MicroSecDelay;

namespace {
  Core::Instrument *lbMod0 = NULL;
  Core::Instrument *lbMod1 = NULL;
Core::Instrument *curLB(NULL);
};

AT1xDcvUtil::AT1xDcvUtil()
{
  dcvHwAccess = AT1x::AT1xDcvHwAccess::getInstance();
}

AT1xDcvUtil *AT1xDcvUtil::getInstance()
{
    static AT1xDcvUtil *instance = 0;

    if (instance == 0) {
        instance = new AT1xDcvUtil();
    }
    return instance;
}

AT1xDcvUtil::~AT1xDcvUtil()
{
    // Do not delete the singleton instance in the destructor (nor from anywhere
    // else).  As a singleton, it is not a significant memory leak.  More
    // importantly, I suspect that deleting it is not thread-safe.
}

bool AT1xDcvUtil::connectDutRly(
  utl_IPinML const & iPins,
  int dutConn,
  LTXC::AT1x::AT1xSwitchState state)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  
  return dcvHwAccess->connectDutRly(hwc, dutConn, state);
}

bool AT1xDcvUtil::connectSlmsRly(
  utl_IPinML const & iPins,
  AT1x::AT1xSlmsType slmsType,
  AT1x::AT1xSwitchState state)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  
  return dcvHwAccess->connectSlmsRly(hwc, slmsType, state);
}

bool AT1xDcvUtil::connectSlmsRly(
  LTXC::Core::Resource const & rsrc,
  AT1x::AT1xSlmsType slmsType,
  AT1x::AT1xSwitchState state)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc);
  return dcvHwAccess->connectSlmsRly(hwc, slmsType, state);
}

bool AT1xDcvUtil::connectMechaRly(
  utl_IPinML const & iPins,
  int mechaRly,
  AT1x::AT1xSwitchState state,
  bool fixViolation)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  
  std::vector<AT1x::ErrorMsg> errorMsgs;
  bool status(dcvHwAccess->connectMechaRly(hwc, mechaRly, state, errorMsgs, fixViolation));
  if (!status) {
    for (std::vector<AT1x::ErrorMsg>::iterator itr(errorMsgs.begin()); itr != errorMsgs.end(); ++itr) {
      GenericDlog::DLogFailMessage(itr->slot, itr->chan, 0, itr->buff1.c_str(), itr->buff2.c_str());
    }
  }
  
  return status;
}

bool AT1xDcvUtil::connectPerBoardPhotoRly(
  LTXC::Core::Resource const & rsrc,
  int photoRly,
  AT1x::AT1xSwitchState state)
{
  return dcvHwAccess->connectPerBoardPhotoRly(rsrc, photoRly, state);
}

bool AT1xDcvUtil::connectPhotoRly(
  utl_IPinML const & iPins,
  int photoRly,
  AT1x::AT1xSwitchState  state)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  
  return dcvHwAccess->connectPhotoRly(hwc, photoRly, state);
}

void AT1xDcvUtil::displayAllRly(utl_IPinML const & iPins, std::string const & msg)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  
  dcvHwAccess->displayAllRly(hwc, msg);
}

bool AT1xDcvUtil::disconnectAll(utl_IPinML const & iPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

  return dcvHwAccess->disconnectAll(hwc);
}

void AT1xDcvUtil::minimizeCrosstalkFromTdComparator(utl_IPinML const & iPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

  return dcvHwAccess->minimizeCrosstalkFromTdComparator(hwc);
}

void AT1xDcvUtil::getPerBoardFirstSegRsrcMap(std::map<int, Core::Resource> & perBoardFirstSegRsrcMap)
{
  dcvHwAccess->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

void AT1xDcvUtil::getPerBoardRsrcMap(std::map<int, Core::Resource> & perBoardRsrcMap)
{
  dcvHwAccess->getPerBoardRsrcMap(perBoardRsrcMap);
}

void AT1xDcvUtil::SetVil(utl_IPinML const & iPins, double value)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  dcvHwAccess->SetVil(hwc, value);
}

void AT1xDcvUtil::SetDriveMode(utl_IPinML const & iPins, AT1x_DIGITAL_DRV_MODE drvMode)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  dcvHwAccess->SetDriveMode(hwc, drvMode);
}

void AT1xDcvUtil::MeasureWaveform(
  utl_IPinML const & iPins,
  double riseVol,
  double riseVmid,
  double riseVoh,
  double fallVol,
  double fallVmid,
  double fallVoh,
  double period,
  double resolution,
  double invalidValue,
  int timeout, // in usec
  std::map<int, double> & wfDataMap)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
  dcvHwAccess->MeasureWaveform(
    hwc,
    riseVol,
    riseVmid,
    riseVoh,
    fallVol,
    fallVmid,
    fallVoh,
    period,
    resolution,
    invalidValue,
    timeout, // in usec
    wfDataMap
  );
}

int AT1xDcvUtil::getPinsPerSegMap(
  utl_IPinML const & iPins,
  std::map <int, utl_IPinML> & iPinsPerSegMap,
  std::map <int, PinML> & pinsPerSegMap)
{
  int numOfSegs(0);
  double const filterRatio((double)MAX_RESOURCES_PER_SEGMENT/MAX_RESOURCES_PER_BOARD);
  for (int dacIdx = 0; dacIdx < PHX_AT1x::NUM_SEGMENTS; ++dacIdx) {
    // get pins per dac
    PinGroupFilter filtPinsPerSeg(iPins, PHX_AT1x::MAX_RESOURCES_PER_BOARD, filterRatio, dacIdx);
    SlotIPinMLMap slotPinsGrpBySegMap(filtPinsPerSeg.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    for (slotItr = slotPinsGrpBySegMap.begin(); slotItr!= slotPinsGrpBySegMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSeg =((*slotItr).second); // this contains all the pins for this DAC
      iPinsPerSegMap[dacIdx] = iPinsPerSeg;
      pinsPerSegMap[dacIdx] = UTL_GetPinMLFromPgid(iPinsPerSeg.GetPgid());
      if (iPinsPerSeg.GetNumPins() > 0)
        ++numOfSegs;
    }
  }
  return numOfSegs;
}

void AT1xDcvUtil::getPinsPerAdcBankMap(
  utl_IPinML const & iPins,
  std::map <int, utl_IPinML> & iPinsPerSegMap,
  std::map <int, PinML> & pinsPerSegMap)
{
  int const numOfAdcBanks(PHX_AT1x::NUM_SEGMENTS * 2);
  double const filterRatio((double)numOfAdcBanks/MAX_RESOURCES_PER_BOARD);
  for (int dacIdx = 0; dacIdx < numOfAdcBanks; ++dacIdx) {
    // get pins per dac
    PinGroupFilter filtPinsPerSeg(iPins, PHX_AT1x::MAX_RESOURCES_PER_BOARD, filterRatio, dacIdx);
    SlotIPinMLMap slotPinsGrpBySegMap(filtPinsPerSeg.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    for (slotItr = slotPinsGrpBySegMap.begin(); slotItr!= slotPinsGrpBySegMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSeg =((*slotItr).second); // this contains all the pins for this DAC
      iPinsPerSegMap[dacIdx] = iPinsPerSeg;
      pinsPerSegMap[dacIdx] = UTL_GetPinMLFromPgid(iPinsPerSeg.GetPgid());
    }
  }
}

void AT1xDcvUtil::getPinsAcrossSlmsMap(
  utl_IPinML const & iPins,
  std::map < int, utl_IPinML > & iPinsAcrossSlmsMap,
  std::map < int, UTL::PinML > & pinsAcrossSlmsMap)
{
  double const filterRatio((double)NUM_SEGMENTS / MAX_RESOURCES_PER_BOARD); // 4.0 / 64.0
  for (int idx(0); idx < MAX_RESOURCES_PER_SEGMENT; ++idx) {
    PinGroupFilter filtPinsGroupBy4(iPins, PHX_AT1x::MAX_RESOURCES_PER_BOARD, filterRatio, idx);
    SlotIPinMLMap slotPinsGrpAcrossSlmsMap(filtPinsGroupBy4.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    for (slotItr = slotPinsGrpAcrossSlmsMap.begin(); slotItr!= slotPinsGrpAcrossSlmsMap.end(); ++slotItr) {
      int const grpIdx(idx % NUM_SEGMENTS);
      utl_IPinML iPinsAcrossSlms =((*slotItr).second);
      std::map < int, UTL::PinML >::iterator itr(pinsAcrossSlmsMap.find(grpIdx));
      if (itr == pinsAcrossSlmsMap.end()) {
        pinsAcrossSlmsMap[grpIdx] = UTL_GetPinMLFromPgid(iPinsAcrossSlms.GetPgid());
      } else {
        pinsAcrossSlmsMap[grpIdx] += UTL_GetPinMLFromPgid(iPinsAcrossSlms.GetPgid());
      }
#if 0
      std::cout << "grpIdx: " << grpIdx << ", channels:";
      for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr) {
        int const chan(pinItr->GetBoardChannel());
        std::cout << " " << chan;
      }
      std::cout << std::endl;
#endif
    }
    //std::cout << std::endl;
  }
  for (std::map < int, UTL::PinML >::iterator itr(pinsAcrossSlmsMap.begin()); itr != pinsAcrossSlmsMap.end(); ++itr) {
    iPinsAcrossSlmsMap[(*itr).first] = UTL_GetInternalPinML((*itr).second);
  }
}

void AT1xDcvUtil::getPinsAcrossSegMap(
  utl_IPinML const & iPins,
  std::map < int, utl_IPinML > & iPinsAcrossSegMap,
  std::map < int, UTL::PinML > & pinsAcrossSegMap)
{
  double const filterRatio((double)MAX_RESOURCES_PER_SEGMENT / MAX_RESOURCES_PER_BOARD); // 16.0 / 64.0
  for (int idx(0); idx < NUM_SEGMENTS; ++idx) {
    PinGroupFilter filtPinsGroupBy4(iPins, PHX_AT1x::MAX_RESOURCES_PER_BOARD, filterRatio, idx);
    SlotIPinMLMap slotPinsGrpAcrossSegMap(filtPinsGroupBy4.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    for (slotItr = slotPinsGrpAcrossSegMap.begin(); slotItr!= slotPinsGrpAcrossSegMap.end(); ++slotItr) {
      utl_IPinML iPinsAcrossSeg =((*slotItr).second);
      for (utl_IPinMLIter pinItr = iPinsAcrossSeg.Begin(); !pinItr.End(); ++pinItr) {
        int const chan(pinItr->GetBoardChannel());
        int const grpIdx(chan % MAX_RESOURCES_PER_SEGMENT);
        std::map < int, UTL::PinML >::iterator itr(pinsAcrossSegMap.find(grpIdx));
        if (itr == pinsAcrossSegMap.end()) {
          pinsAcrossSegMap[grpIdx] = UTL_GetPinMLFromPgid(pinItr->GetPgid());
        } else {
          pinsAcrossSegMap[grpIdx] += UTL_GetPinMLFromPgid(pinItr->GetPgid());
        }
      }
    }
  }
  for (std::map < int, UTL::PinML >::iterator itr(pinsAcrossSegMap.begin()); itr != pinsAcrossSegMap.end(); ++itr) {
    iPinsAcrossSegMap[(*itr).first] = UTL_GetInternalPinML((*itr).second);
  }
}

// Build a pin group that has first channel of each ADC bank for 8 banks:
// pin group:  0  9 16 24 32 40 48 56
void AT1xDcvUtil::getFirstPinsAcrossAdcBanks(
  utl_IPinML const & iPins,
  utl_IPinML & iPinsAcrossAdcBanks,
  UTL::PinML & pinsAcrossAdcBanks)
{
  int const numOfChannelsPerAdcBank(MAX_RESOURCES_PER_SEGMENT/2);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    if ((chan % numOfChannelsPerAdcBank) == 0) {
      pinsAcrossAdcBanks += UTL_GetPinMLFromPgid(pinItr->GetPgid());
    }
  }
  iPinsAcrossAdcBanks = UTL_GetInternalPinML(pinsAcrossAdcBanks);
}

bool AT1xDcvUtil::ensureOddEvenPinPairs(
    utl_IPinML const & iPins,
    LTXC::Core::Resource const & slotRsrc,
    int slot,
    utl_IPinML & iOutputPins,
    UTL::PinML & outputPins,
    std::string const & msg,
    bool displayMsg)
{
  bool status(true);
  if (iPins.GetNumPins() == MAX_RESOURCES_PER_BOARD) {
    // all channels of this slot are in the pin group
    iOutputPins = iPins;
    outputPins = UTL_GetPinMLFromPgid(iOutputPins.GetPgid());
  } else {
    // Since some channels are not in the pin group, ensure the CAN or differential pin pairs (ex. 1-2, 3-4, ...)
    std::vector <int> iPinsVec;
    std::map <int, int> iPinsPgidMap;
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
      int const chan(pinItr->GetBoardChannel());
      int const pgid(pinItr->GetPgid());
      //std::cout << "board chan=" << (chan+1) << ", pgid=" << pgid << std::endl;
      iPinsVec.push_back(chan);
      iPinsPgidMap[chan] = pgid;
    }
    std::map <int, int> slotRsrcPgidMap;
    for (Core::RsrcItemIter rItr(slotRsrc); !rItr.atEnd(); ++rItr) {
      int const chan((*rItr).getInstrRelativeId());
      utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
      int const pgid(pinRec.GetPgid());
      //std::cout << "rel chan-" << (chan+1) << ", pgid=" << pgid << std::endl;
      slotRsrcPgidMap[chan] = pinRec.GetPgid();
    }

    // fill in the missing CAN or differential channel pair
    for (std::vector<int>::iterator vItr(iPinsVec.begin()); vItr != iPinsVec.end(); ++vItr) {
      int const chan(*vItr);
      int const pairChan((chan % 2) == 0 ? (chan+1) : (chan-1)); 
      std::map<int, int>::iterator mItr(iPinsPgidMap.find(pairChan));
      if (mItr == iPinsPgidMap.end()) {
        if (displayMsg)
          std::cout << "Warning: add a channel (" << (pairChan+1)
            << ") to the pin group to make a "
            << msg
            << " channel pair for an input channel (" << (chan+1)
            << ") on slot (" << slot << ")."
            << std::endl;
        iPinsPgidMap[pairChan] = slotRsrcPgidMap[pairChan];
        //std::cout << "pairChan=" << (pairChan+1) << ", pgid=" << iPinsPgidMap[pairChan] << std::endl;
        status = false;
      }
    }

    // create a PinML from the iPinsPgidMap
    for (std::map<int, int>::iterator itr(iPinsPgidMap.begin()); itr != iPinsPgidMap.end(); ++itr) {
      //std::cout << "chan=" << (itr->first+1) << ", pgid=" << (itr->second) << std::endl;
      outputPins += UTL_GetPinMLFromPgid(itr->second);
    }
    iOutputPins = UTL_GetInternalPinML(outputPins);
  }

  return status;
}

int AT1xDcvUtil::getTotalNumPinsOfCanPinPairs(
  utl_IPinML const & iPins,
  std::map<int, LTXC::Core::Resource> & perBoardRsrcMap)
{
  int totalNumOfPins(0);
  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN", false);
      totalNumOfPins += iPinsPerSlot.GetNumPins();
    }
  }

  return totalNumOfPins;
}

bool AT1xDcvUtil::ensureMvPreCalPinPairs(
    utl_IPinML const & iPins,
    LTXC::Core::Resource const & slotRsrc,
    int slot,
    utl_IPinML & iOutputPins,
    UTL::PinML & outputPins,
    bool displayMsg)
{
  bool status(true);
  if (iPins.GetNumPins() == MAX_RESOURCES_PER_BOARD) {
    // all channels of this slot are in the pin group
    iOutputPins = iPins;
    outputPins = UTL_GetPinMLFromPgid(iOutputPins.GetPgid());
  } else {
    std::map <int, int> iPinsPgidMap;
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
      int const chan(pinItr->GetBoardChannel());
      int const pgid(pinItr->GetPgid());
      //std::cout << "board chan=" << (chan+1) << ", pgid=" << pgid << std::endl;
      iPinsPgidMap[chan] = pgid;
    }

    std::map <int, int> slotRsrcPgidMap;
    for (Core::RsrcItemIter rItr(slotRsrc); !rItr.atEnd(); ++rItr) {
      int const chan((*rItr).getInstrRelativeId());
      utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
      int const pgid(pinRec.GetPgid());
      //std::cout << "rel chan-" << (chan+1) << ", pgid=" << pgid << std::endl;
      slotRsrcPgidMap[chan] = pinRec.GetPgid();
    }

    // Since some channels are not in the pin group, ensure the MV PreCal pin pairs (ex. 1-9), 2-10, ...)
    std::map <int, utl_IPinML> iPinsPerSegMap;
    std::map <int, PinML> pinsPerSegMap;
    getPinsPerSegMap(iPins, iPinsPerSegMap, pinsPerSegMap);
    for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
      utl_IPinML iPinsPerSeg(iPinsPerSegMap[segIdx]);
      if (iPinsPerSeg.GetNumPins() == 0)
        continue;
      utl_IPinMLIter pinItr(iPinsPerSeg.Begin());
      for (utl_IPinMLIter pinItr = iPinsPerSeg.Begin(); !pinItr.End(); ++pinItr) {
        int const slot(pinItr->GetBoardSlot());
        int const chan(pinItr->GetBoardChannel());
        // find other channel to make a pair
        // (1,9), (2,10), (3,11), (4,12), ... (55,63), (56,64)
        int const numChanPerAdc(MAX_RESOURCES_PER_SEGMENT/2);
        int const halfWayChan(numChanPerAdc + segIdx * MAX_RESOURCES_PER_SEGMENT);
        int pairChan(chan);
        if (chan < halfWayChan) {
          pairChan += numChanPerAdc;
        } else {
          pairChan -= numChanPerAdc;
        }

        // fill in the missing MV PreCal channel pair
        std::map<int, int>::iterator mItr(iPinsPgidMap.find(pairChan));
        if (mItr == iPinsPgidMap.end()) {
          if (displayMsg)
            std::cout << "Warning: add a channel (" << (pairChan+1)
              << ") to the pin group to make a MV PreCal channel pair for an input channel (" << (chan+1)
              << ") on slot (" << slot << ")."
              << std::endl;
          iPinsPgidMap[pairChan] = slotRsrcPgidMap[pairChan];
          //std::cout << "pairChan=" << (pairChan+1) << ", pgid=" << iPinsPgidMap[pairChan] << std::endl;
          status = false;
        }
      }
    }

    // create a PinML from the iPinsPgidMap
    for (std::map<int, int>::iterator itr(iPinsPgidMap.begin()); itr != iPinsPgidMap.end(); ++itr) {
      //std::cout << "chan=" << (itr->first+1) << ", pgid=" << (itr->second) << std::endl;
      outputPins += UTL_GetPinMLFromPgid(itr->second);
    }
    iOutputPins = UTL_GetInternalPinML(outputPins);
  }

  return status;
}

void AT1xDcvUtil::MeasureVSamples(
  utl_IPinML const & iPins,
  MeasDataMap& results,
  double simVal,
  int samples,
  std::map<int, double> * measRefMap)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

  utl_IPinMLIter pinItr;

  HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  int pinIdx(0);
  for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    int const chan(pinItr->GetBoardChannel());
    double const measRef(measRefMap ? (*measRefMap)[chan] : 0.0);
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    reg.setResource(hwc.getResource().getFirstResourceItem()); 

    for (int measIdx(0); measIdx < samples; ++measIdx) {
      int const hwVal(reg.read(DBG_WF_SAMP_CAL));
      double wfmsMeas = dcvHwAccess->convertSignInt2Double(
        hwVal,
        DBG_WF_SAMP_CAL_VAL_LSB,
        DBG_WF_SAMP_CAL_VAL,
        DBG_WF_SAMP_CAL_SIGN_BIT);
      //std::cout << std::hex << "WFMS: regVal=0x" << hwVal << std::dec << ", wfmsMeas=" << wfmsMeas << std::endl;
      if (TesterBusIf::isSimMode())
        wfmsMeas = simVal + measRef;
      results[pinIdx].push_back(wfmsMeas);
    }
  }
}

void AT1xDcvUtil::MeasureVSamplesUnCal(
  utl_IPinML const & iPins,
  MeasDataMap& results,
  double simVal,
  int samples,
  std::map<int, double> * measRefMap)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

  utl_IPinMLIter pinItr;

  HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  int pinIdx(0);
  for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    int const chan(pinItr->GetBoardChannel());
    double const measRef(measRefMap ? (*measRefMap)[chan] : 0.0);
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    reg.setResource(hwc.getResource().getFirstResourceItem()); 

    for (int measIdx(0); measIdx < samples; ++measIdx) {
      int const hwVal(reg.read(DBG_WF_SAMP_UNCAL));
      double wfmsMeas = dcvHwAccess->convertSignInt2Double(
        hwVal,
        DBG_WF_SAMP_UNCAL_VAL_LSB,
        DBG_WF_SAMP_UNCAL_VAL,
        DBG_WF_SAMP_UNCAL_SIGN_BIT);
      //std::cout << std::hex << "WFMS: regVal=0x" << hwVal << std::dec << ", wfmsMeas=" << wfmsMeas << std::endl;
      if (TesterBusIf::isSimMode())
        wfmsMeas = simVal + measRef;
      results[pinIdx].push_back(wfmsMeas);
    }
  }
}

void AT1xDcvUtil::parseCommaSepString(const char * paramName, std::vector<double> & values)
{
  const char * tmpStr(0);
  char valStr[1024];
  DiagSupportAPI::GetTaskParameter(paramName, tmpStr, "");
  strncpy(valStr, tmpStr, sizeof(valStr));
  std::string input(valStr);
  std::istringstream ss(input);
  std::string token;
  while (std::getline(ss, token, ',')) {
    values.push_back(atof(token.c_str()));
  }
}

//****************************************************************
// Connect loadboard switches on the timing cal finger board
//****************************************************************
//  lbConBits:
//  DIG_TERM_ENABLE        = 0x0001,
//  DIG_TERM_GND_DISABLE   = 0x0002,
//  CLK_FORCE_DISABLE      = 0x0004,
//  CLK_FORCE_STATE        = 0x0008,
//  CLK_OUTPUT_ENABLE      = 0x0010,
//  DC_TERM_GND_DISABLE    = 0x0020,
//  OUT_TERM_GND_DISABLE   = 0x0040
void AT1xDcvUtil::connectLoadboard(utl_IPinML const & iPins, int segment, int lbConBits)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  PinGroupFilter filterAllPinPerSlot(iPins, 1); // Select all channels on the slot
  SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

  SlotIPinMLMap::iterator slotItr;
  for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ ) {
    int const slot(slotItr->first);
    int slot_per_cage = (slot < 32)? slot: slot - 32;;
    std::ostringstream sname;
    sname<<"Slot"<<slot_per_cage;
    int modNum = (slot < 32) ? 0 : 1;

    switch (modNum) {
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

    CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));
    if (!mainStreet) {
      printf("mainstreet not found %d\n", slot);
      continue;
    }
                
    //printf("sname=%s\n", sname.str().c_str());
    Core::I2C_Bus *fbBus(mainStreet->getBus().findI2cBus(sname.str().c_str()));
    if (!fbBus) {
      printf("finger board not found %d\n", slot);
      continue; // should not happen
    }

    Core::I2C_Gpio gpio(*fbBus, 0x30);		 		 
    gpio.setGpio(hwc, lbConBits);
  }
}

//*************************************************************************
// Check Finger board
//*************************************************************************
bool AT1xDcvUtil::checkFingerBoard(utl_IPinML const & iPins)
{
  std::string const fbName("LTXC_AT1_Finger_Board");
  std::string const altFbName("LTXC_FB_AT1x");

  if (TesterBusIf::isSimMode()) {
    return true;
  }

  // Get Slot of the board being tested
  std::vector<int> vSlot;
  std::map<int, std::string> fbsInstalled;
  DiagSupportLib::GetTargetLocation(vSlot);
  if (vSlot.size() < 1) {
    GenericDlog::DLogFailMessage(-1,0,0,"No slot found","");
    return false;
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  // Loop on all slots of the board being tested
  for (int i=0; i <vSlot.size(); ++i) {
    int iSlot = vSlot[i];
    int module;
    translator.systemSlot2physicalCageSlot(iSlot, module);

    vector<std::string> fbNameList = { fbName, altFbName };
    if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::
        getMainStreet(module), iSlot, fbNameList) == false) 
    {
      std::ostringstream buff;
      buff << " " << fbName.c_str() << " or " << altFbName.c_str() << " PN 974-1725.";
      GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
        "match what the test expects", buff.str().c_str());
      return false;
    }
  }
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Register &reg(hwc.getRegister());
  hwc.usDelay().wait(reg.getTag((int)(MAIN_STREET_DELAY * 1e6)).get());

  return true;
}

//******************************************************
//* Support binary and linear searches
//******************************************************

//******************************************************
//*
//******************************************************
bool ThresholdStep::SetupStep(utl_IPinML const & zonePin, int hwVal)
{
  bool  waitStatus;
  PinML pins = UTL_GetPinMLFromPgid(zonePin.GetPgid());

  vThreshold = LSB * hwVal;

#if 0
      if (isVclampTestThctl)
        GenericDlog::DLog(
          0,
          4,
          1,
          0.0,
          29.0,
          20.0,
          32.0,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_VOLT,
          "testing before setting threshold");
#endif

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //if (verbose & SWITCH_STATE_INFO)
  //  dcvUtil->displayAllRly(zonePin, "before VI.SetTransientLimits"); 

  if (tripTarget == 0) { // trig high
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, vThreshold, vThreshold);
  } else {
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, vThreshold, vThreshold);
  }

  //if (verbose & SWITCH_STATE_INFO)
  //  dcvUtil->displayAllRly(zonePin, "after VI.SetTransientLimits");

#if 0
      if (isVclampTestThctl)
        GenericDlog::DLog(
          0,
          4,
          1,
          0.0,
          29.0,
          20.0,
          32.0,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_VOLT,
          "testing after setting threshold");
#endif

  if (isTdTest) {
    // connect SLMS and transient for all search channel.
    dcvUtil->connectSlmsRly(zonePin, SLMS_HV, CONNECT);
    dcvUtil->connectPhotoRly(zonePin, CHSW_TRANSIENT, CONNECT);
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
  } else if (isLeakageTestRef) {
    // connect SLMS and disconnect transient for all search channels
    dcvUtil->connectSlmsRly(zonePin, SLMS_HV, CONNECT);
    dcvUtil->connectPhotoRly(zonePin, CHSW_TRANSIENT, DISCONNECT);
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
  } else if (isLeakageTestSlms) {
    // connect transient detect and disconnect SLMS for all search channels
    dcvUtil->connectPhotoRly(zonePin, CHSW_TRANSIENT, CONNECT);
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
    dcvUtil->connectSlmsRly(zonePin, SLMS_HV, DISCONNECT);
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
    // note: SLMS_LV will be opened at the end of test per slot in runtest()
  } else if (isVclampTestSlms) {
    // connect K_AX, SLMS_LV, TRANSIENT, and SLMS for voltage clamp test using SLMS
    dcvUtil->connectSlmsRly(zonePin, SLMS_HV, CONNECT);
    dcvUtil->connectMechaRly(zonePin, CHSW_K_AC, CONNECT, true);
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
    dcvUtil->connectPhotoRly(zonePin, CHSW_TRANSIENT, CONNECT);
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
  } else if (isVclampTestThctl) {
    // connect K_AC, K_DC, and TRANSIENT for voltage clamp test using THCTL
    dcvUtil->connectMechaRly(zonePin, CHSW_K_AC | CHSW_K_DC, CONNECT, true);
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
    dcvUtil->connectPhotoRly(zonePin, CHSW_TRANSIENT, CONNECT);
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }

#if 0
      if (isVclampTestThctl)
        GenericDlog::DLog(
          0,
          4,
          1,
          0.0,
          29.0,
          20.0,
          32.0,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_VOLT,
          "testing after reconnecting switches");
#endif

# if (DISPLAY_VTHRESHOLD_VALUE)
  char ss[128];
  sprintf(ss, "SetupStep: VTH=%X val=%e", hwVal, vThreshold);
  GenericDlog::DLog(50000, ss, 0, 0, 0, U_INT, "", 0, 0); // Debug statement
# endif

  return true;
}

//******************************************************
//* Use default
//******************************************************
bool ThresholdStep::ExecuteStep()
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(reg.getTag(5).get());

  return true;
};

//******************************************************
//*
//******************************************************
void ThresholdStep::GetSampleCounts(utl_IPinML const & zonePin, UTL::UnsignedS1D &count)
{
  //  Cosmos::CpuTickTime exec_time;
  int const pinCount(zonePin.GetNumPins());
  PinML pins = UTL_GetPinMLFromPgid(zonePin.GetPgid());

  count.Resize(pinCount, 0);

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

  for (int execIdx(0); execIdx < samplesPerExec; ++execIdx) {
    int pinIdx(0);
    for (utl_IPinMLIter pinItr = zonePin.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
      utl_PinSRec const & pinRec(*pinItr);
      Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource()); 
      int zeroCount(0);
      int oneCount(0);
      for (int idx(0); idx < tdReadAvgCount; ++idx) {
        int const tdTransient(reg.read(SEG1::CHEZ::TD_TRANSIENT) & SEG1::CHEZ::TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT);
        if (tdTransient == 0)
          ++zeroCount;
        else
          ++oneCount;
      }
      int const tripStatus((zeroCount > oneCount) ? 0 : 1);
      if (tripStatus == tripTarget) {
        ++count[pinIdx];
      }
#     if (DISPLAY_VTHRESHOLD_VALUE)
      {
        std::cout << "chan=" << (pinItr->GetBoardChannel()+1)
          << ", tripTarget=" << tripTarget
          << ", vThreshold (DAC_ref)=" << vThreshold
          << ", tripStatus=" << tripStatus
          << ", count[" << pinIdx << "]=" << count[pinIdx]
          << std::endl;
      }
#     endif
    }
  }

# if (FILT_OUT_SEARCH_DATA)
  // In order to speed up searching speed, this aproach may reduce the linear search range
  int pinIdx = 0;
  int llim  = SEARCH_SAMPLE_COUNT * SEARCH_FILT_RATE;
  int ulim  = SEARCH_SAMPLE_COUNT * (1 - SEARCH_FILT_RATE);

  for (utl_IPinMLIter pIter=zonePin.Begin(); !pIter.End(); ++pIter, ++pinIdx) {
    if (count[pinIdx] <= llim) {
      count[pinIdx] = 0;
    } else if (count[pinIdx] >= ulim) {
      count[pinIdx] = SEARCH_SAMPLE_COUNT;
    }
  }
# endif // FILT_OUT_SEARCH_DATA

  return;
}
