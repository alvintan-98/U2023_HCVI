/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// TailorDriver.cpp
//-----------------------------------------------------------------------------

#include "TailorDriver.h"
#include "target_name.h"
#include "tailor/support/TailorProperties.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Tailor::TAILOR_DRIVER;

TAILOR_DRIVER::TAILOR_DRIVER(char const *driverName, char const *typeName, UTL_RESOURCE_BOARD_INFO_LIST &boardInfos, UTL_RESOURCE_DESCRIPTOR *const rsrcDesc) :
  UTL_DRIVER(driverName, "tailor", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL),
  hwType(UTL_INVALID_HARDWARE_TYPE),
  typeName(typeName),
  rsrcDesc(rsrcDesc), boardInfos(boardInfos),
  propMgr(0)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(typeName);
  propMgr = GetPropertyManager();
}

TAILOR_DRIVER::~TAILOR_DRIVER() 
{
  if (rsrcDesc)
    delete rsrcDesc;
}

void TAILOR_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  Core::Resource tailorTophatRsrc("LTXC_TAILOR_TOPHAT");
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  // no tester type found (when no or not listed in unison_config) or not supported here
  if (!testerType.empty())
    for (UTL_RESOURCE_BOARD_INFO_LIST::iterator itr(boardInfos.begin()), iEnd(boardInfos.end()); itr != iEnd; ++itr)
      UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, itr->BoardName.c_str());
  if (UTL_DRIVER_MANAGER::IsUDSProgram() && (!tailorTophatRsrc.empty())) {
    // If a Tophat of any kind is present, do not unload the idriver.  For
    // example, if UCST is present as an instrument, do not unload the Clipon
    // physical driver.  This is needed to define all the necessary hardware
    // types for SMC+ to operate correctly.
    OkayToUnload = false;
  }
}

void TAILOR_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == mode && rsrcDesc) {
    // Register the resource descriptor:
    for (UTL_RESOURCE_BOARD_INFO_LIST::iterator itr(boardInfos.begin()), iEnd(boardInfos.end()); itr != iEnd; ++itr) {
      UTL_RESOURCE_BOARD_INFO &boardInfo(*itr);
      boardInfo.HardwareType = hwType;
      rsrcDesc->AddHardwareType(hwType, boardInfo);
    }
    rsrcDesc->SetPrefix(typeName);
    RegisterResource(rsrcDesc);
  }

  // Register properties here.
  // calbus
  RegisterProperty(new Tailor::UTL_TAILOR_PR_ABUS_CONNECT_QUERY(propMgr));
  RegisterProperty(new Tailor::UTL_TAILOR_PR_ABUS_CONNECT_SETUP(propMgr));
}

void TAILOR_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // no cache, no hw reset, thus noop
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED:
  default:
    break;
  }
}
