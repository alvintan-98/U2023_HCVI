/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers for config idrivers for WDSP

#include "WDSPConfigSupport.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace WDSP_DIG;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WDSPConfigSupport
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the 1st channel resource item for the given rsrcItem
// e.g., Input            Output
//       ---------        -------
//       DIG_1_A/B        DIG_1_A
//       DIG_2_A/B        DIG_2_A
//       DIG_3_A/B        DIG_3_A
//       DIG_4_A/B        DIG_4_A
// ---------------------------------------------------------------------------
Core::ResourceItem const &WDSPConfigSupport::getDigChannelFirstRsrcItem(Core::ResourceItem const &rsrcItem)
{
  return ((rsrcItem.getRsrcNum() == -1) ? rsrcItem :
          *(rsrcItem.getInstrument().getResourceItemList()[(rsrcItem.getInstrRelativeId() & ~1) + 1]));
}

// ---------------------------------------------------------------------------
// Support function to return the relative DSP channel id (AWG and DIG together)
// e.g., Input       Output
//       -----      --------
//       DIG_1_A/B        1
//       DIG_2_A/B        2
//       DIG_3_A/B        3
//       DIG_4_A/B        4
//       AWG_1_I          1
//       AWG_1_Q          2
//       AWG_2_I          3
//       AWG_2_Q          4
// ---------------------------------------------------------------------------
int WDSPConfigSupport::getDspRelChannelId(const Core::ResourceItem& rsrcItem)
{
  int rsrcNum = rsrcItem.getRsrcNum();
  if (rsrcNum != -1) {
    int resRelId   = rsrcItem.getInstrRelativeId();
    return WDSPConfigSupport::getDspRelChannelId(resRelId);
  }
  return -1;
}
// ---------------------------------------------------------------------------
// Support function to return the relative DSP channel id from instrRelativeId (AWG and DIG together)
// e.g., Input      Output
//       -----     --------
//         0           1   DIG_1_A
//         1           1   DIG_1_B
//         2           2   DIG_2_A
//         3           2   DIG_2_B
//         4           3   DIG_3_A
//         5           3   DIG_3_B
//         6           4   DIG_4_A
//         7           4   DIG_4_B
// ---------------------------------------------------------------------------
int WDSPConfigSupport::getDspRelChannelId(const int instrRelId)
{
  if (instrRelId >= 0 && instrRelId <= 7) {
    return ((instrRelId / 2) + 1);
  }
  return -1;
}
// ---------------------------------------------------------------------------
// for UT debug only
bool WDSPConfigSupport::IsForceHwRead = false;
std::vector<bool> WDSPConfigSupport::IsCrossSegmentStatus;

// ---------------------------------------------------------------------------
int WDSPConfigSupport::getAdcRsrcStrFromRelId(const int instrRelId, const int slotId, std::string &adcRsrc, std::string &adcRegBus)
{
  int chan = getDspRelChannelId(instrRelId);
  std::stringstream adcRsrcStream;
  adcRsrcStream << "Slot" << slotId << ".DIGADC_" << chan;
  adcRsrc = adcRsrcStream.str();
  if (chan <= 2)
    adcRegBus = "AD9689Seg1";
  else
    adcRegBus = "AD9689Seg2";

  return chan;
}

// ---------------------------------------------------------------------------
int WDSPConfigSupport::getDfaRsrcStrFromRelId(const int instrRelId, const int slotId, std::string &dfaRsrc, std::string &dfaRegBus)
{
  int chan = getDspRelChannelId(instrRelId);
  std::stringstream dfaRsrcStream;
  dfaRsrcStream << "Slot" << slotId << ".DIGDFA_" << chan;
  dfaRsrc = dfaRsrcStream.str();
  if (chan <= 2)
    dfaRegBus = "DFA1";
  else
    dfaRegBus = "DFA2";

  return chan;
}

// ---------------------------------------------------------------------------

#if 0
Core::Resource WDSPConfigSupport::getAdcRsrcStrFromRelId(const Core::Resource groupRsrc, const int slotId, int &chan, std::string &adcRegBus)
{
  int instrRelId = groupRsrc.getFirstResourceItem().getInstrRelativeId();
  chan = getDspRelChannelId(instrRelId); // returns DSP Channel (1-4)
  Core::Resource adcRsrc;
  std::stringstream adcRsrcStream;
  adcRsrcStream << "Slot" << slotId << ".DIGADC_" << chan;
  //adcRsrc = adcRsrcStream.str();
  if (chan <= 2) // Segment 1
  {
    adcRegBus = "AD9689Seg1";
    if(groupRsrc.hasIntersect("DIG_1_A") 
  }
  else
    adcRegBus = "AD9689Seg2";

  return chan;
}
#endif
