
#include "vis72_vi_SetupAndCleanUp.h"
#include "VIS72CalData.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC::DCVAPI;

LTXC::DCVAPI::DiagStatus vis72_vi_Setup::RunTask()
{
    PinML pins;
    
    // write default cal to hardware
    DLOG::DLogTestTitle("Initialize verification", 0, 1);
    
    for (LTXC::Core::SlotRsrcIter slotItr(DCVTaskPins().GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr)
    {
        LTXC::PHX_VIS72::VIS72CalData::reference(slotItr.getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL, true);
    }
    
    // load default cal factors to hardware
    VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML((UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid()))));
    // call a full initialize to set the system in a known safe state
    FullInitialize();
    
    DCVSelectMode(SELECT_PER_BOARD);
    DCVSelectFirstPins(pins);

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) 
    {
        DLOG::DLogPassMessage(
                    (*pinIter).GetBoardSlot(),
                    (*pinIter).GetBoardChannel(), 
                    0,
                    "Initialize verification done.","");
    }
    
    return DIAGSTATUS_PASS;
}

LTXC::DCVAPI::DiagStatus vis72_vi_CleanUp::RunTask()
{
    PinML pins;
    DCVSelectMode(SELECT_PER_BOARD);
    DCVSelectFirstPins(pins);
    
    // write default cal to hardware
    DLOG::DLogTestTitle("Cleanup verification", 0, 1);
    
    // call a full initialize to leave the system in a known safe state
    FullInitialize();

    VI.SetTimeout(1.0);

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
    {
        DLOG::DLogPassMessage(
                    (*pinIter).GetBoardSlot(),
                    (*pinIter).GetBoardChannel(), 
                    0,
                    "Cleanup verification done.","");
    }
    
    return DIAGSTATUS_PASS;
}
