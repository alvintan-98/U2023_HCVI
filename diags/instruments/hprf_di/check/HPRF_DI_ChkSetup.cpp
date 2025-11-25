// Copyright (C) LTX-Credence Corporation 2016-2017
//               All Rights Reserved

#include "HPRF_DI_ChkSetup.h"
#include "HPRF_DI_ChkIDRegistry.h"      // for localRegistry[]
#include "genericDlog.h"
#include "UDSDiagSupport.h"

#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/Resource.h"
#include "dev/PinSupport.h"


using namespace std;
using namespace LTXC::DCVAPI;
using namespace DCV;
using namespace LTXC;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void HPRF_DI_ChkSetup::InitParams(const utl_IPinML& pins)
{
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HPRF_DI_ChkSetup::TaskSetup(const utl_IPinML&)
{
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus HPRF_DI_ChkSetup::Execute(const utl_IPinML& ipins)
{   
    GenericDlog::useRegistry(HPRF_DI_ck_Registry);
    GenericDlog::DLogTestTitle(DiagSupportAPI::GetExternalName());

  //  core::Resource rsrc(ipins.GetFilteredTesterBusResource());
  //  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
  //      int slot = sItr.getSlotId();
  //      GenericDlog::DLogPassMessage(slot,0/*chan*/,0/*testId*/,"","");
  //  }


    utl_IPinMLIter piter;
    int slot = 232;
    slot = (*ipins.Begin()).GetBoardSlot();
    GenericDlog::DLogPassMessage(slot,0/*chan*/,0/*testId*/,"","");
    return DIAGSTATUS_PASS;


    return DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void HPRF_DI_ChkSetup::TaskCleanup(const utl_IPinML& iPins)
{
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void HPRF_DI_ChkSetup::UpdateCharParams(const utl_IPinML& iPins)
{
}






