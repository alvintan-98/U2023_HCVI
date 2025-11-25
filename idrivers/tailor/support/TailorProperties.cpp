/*************************************************************************\
 * (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
///////////////////////////////////////////////////////
// Common Helpers to TAILOR physical idrivers for TAILOR family on Diamondx
///////////////////////////////////////////////////////
#include "TailorProperties.h"
#include "include/dev/UTLConnectionManager.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

namespace {
  enum {
    TAILOR_CALBUS_CONNECTION_LOCAL,
    TAILOR_CALBUS_CONNECTION_REMOTE,
  };
}

using namespace LTXC;
using Tailor::UTL_TAILOR_PR_ABUS_CONNECT_QUERY;
using Tailor::UTL_TAILOR_PR_ABUS_CONNECT_SETUP;

UTL_TAILOR_PR_ABUS_CONNECT_QUERY::UTL_TAILOR_PR_ABUS_CONNECT_QUERY(UTL_PROPERTY_MANAGER *const tailorPM) :
  UTL_PROPERTY_STRUCT_PINML(TAILOR_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY),
  tailorPM(tailorPM)
{
}

void UTL_TAILOR_PR_ABUS_CONNECT_QUERY::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
  UTL_ABUS_CONNECT_QUERY_STRUCT const &query(static_cast<UTL_ABUS_CONNECT_QUERY_STRUCT const &>(value));
 
  // Validate the path. We will do the validation here since this is a
  // Read property and the Validate method is not called.
  if (query.Path != SYS_PATH_INSTRUMENT) {
    // This instrument supports only the instrument-CALBUS path, i.e.
    // the DUT-ABUS path is not supported.
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid connect path specified",
                    *(tailorPM->GetCurrentPins()), NO_SITES,
                    "Path", query.Path, __FILE__, __LINE__);
    return;
  }

  // Report the supported connections:
  utl_IPinMLIter piter;
  for (piter = pins.Begin(); !piter.End(); ++piter) {
    int pinIdx((*piter).GetPinIndex());
    SITE site((*piter).GetSite());
    // Since an ABUS-ABUS connection is preferred, the ABUS connections 
    // are listed first.
    switch (query.Mode) {
    case SYS_TAILOR_MODE_LOCAL: // 4 wires
      query.ConnectionNum[site][pinIdx] = 1; // Number of possible choices
      // Fisrt choice:
      query.ConnectionPoints[site][pinIdx][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
      query.ConnectionID[site][pinIdx][0] = TAILOR_CALBUS_CONNECTION_LOCAL;
      break;
    case SYS_TAILOR_MODE_REMOTE: // 2 wires
      query.ConnectionNum[site][pinIdx] = 1;
      query.ConnectionPoints[site][pinIdx][0] = UTL_CALBUS_HF;
      query.ConnectionID[site][pinIdx][0] = TAILOR_CALBUS_CONNECTION_REMOTE;
      break;
    default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Invalid connect mode specified",  
                      *(tailorPM->GetCurrentPins()), NO_SITES, 
                      "Mode", query.Mode, __FILE__, __LINE__); 
    }        
  }
}

UTL_TAILOR_PR_ABUS_CONNECT_SETUP::UTL_TAILOR_PR_ABUS_CONNECT_SETUP(UTL_PROPERTY_MANAGER *const tailorPM) :
  UTL_PROPERTY_STRUCT_PINML(TAILOR_PR_ABUS_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)),
  tailorPM(tailorPM)
{
}

void UTL_TAILOR_PR_ABUS_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_ABUS_CONNECT_SETUP_STRUCT const &setup(static_cast<UTL_ABUS_CONNECT_SETUP_STRUCT const &>(value));

  if (setup.Path != SYS_PATH_INSTRUMENT) {
    // This instrument supports only the instrument-CALBUS path, i.e.
    // the DUT-ABUS path is not supported.
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid connect path specified",
                    *(tailorPM->GetCurrentPins()), NO_SITES,
                    "Path", setup.Path, __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  using namespace LTXC::CPIN_ONLY::SEG0::CPIN;
  unsigned const regVal4wMask(CALBUS_HF_WE | CALBUS_LF_WE |
                              CALBUS_HS_WE | CALBUS_LS_WE |
                              CALBUS_G_WE);
  unsigned const regVal2wMask(CALBUS_HF_WE | CALBUS_LF_WE |
                              CALBUS_G_WE);
  unsigned const regValConnect(CALBUS_HF | CALBUS_LF |
                               CALBUS_HS | CALBUS_LS |
                               CALBUS_G);
  switch (setup.Task) {
  case UTL_ABUS_CONNECT_TASK:
  case UTL_ABUS_DISCONNECT_TASK: {
    unsigned regVal((UTL_ABUS_CONNECT_TASK == setup.Task) ? regValConnect : 0);
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter idItr(setup.ConnectionID, pinItr);
    for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      utl_IPinML slotPins(pins);
      slotPins.FilterToTesterBusRsrc(*slotItr);
      pinItr = slotPins.Begin(); // assuming same connect state pr slot
      regVal |= ((UTL_ABUS_DISCONNECT_TASK == setup.Task) ? regVal4wMask :
                 (TAILOR_CALBUS_CONNECTION_LOCAL == *idItr) ? regVal4wMask: regVal2wMask);
      reg.setRegisterBus(slotItr.getInstrument().getRegisterBusByIndex(0)); // seg0
      reg.write(CALBUS, regVal);
    }
    // Post relay settling time:
    //TAILORDelayManager->QueueSystemDelay(300e-6); 
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported CALBUS connect task", 
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
}
