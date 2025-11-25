#include "FXPatternLoadData.h"
#include "FXCPMOverlayStubs.h"
#include <EVm_Trace.h>
#include <EVm_Exception.h>
#include <vector>
#include <algorithm>
#include <EVm_Profile.h>


void MsdCreateCPMOverlay(FXPatternLoadData* pf)
{
    PROFILE_IN(31, "MsdCreateCPMOverlay()");
    if (pf->CPMOverlayCreated()) 
        return;

    int32 cpmStart = pf->GetSVMBase();
    int32 cpmEnd = pf->GetSVMBase() + pf->GetSVMNumVectors() - 1;
    if (cpmStart %4 != 0) {
        sprintf(traceBuf, "Internal loader error: block for CPM overlay must be at 4-vector boundary. CPM start addr = %d", cpmStart);
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
    cpmEnd |= 0x03; // pad to the next 4-vector block

    int32 cpmOverlayID = ev_MSD_AllocCPMOverlayId ();
    if (ev_MSD_CreateCPMOverlay (cpmOverlayID, cpmStart, cpmEnd, pf->ExecutionMode())) {
        pf->SetCPMOverlayID(cpmOverlayID);
    }
    else {
        ev_MSD_DeallocCPMOverlayId (cpmOverlayID);
        sprintf(traceBuf, "Internal error: failed to create CPM overlay for pattern \"%s\", overlay ID = %d, CPM start addr = %d, CPM end addr = %d", pf->GetName(), cpmOverlayID, cpmStart, cpmEnd);
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
    PROFILE_OUT(31);
}

void MsdDeleteCPMOverlay(FXPatternLoadData* pf)
{
    if (!pf->CPMOverlayCreated()) 
        return;

    int32 cpmOverlayID = pf->GetCPMOverlayID();
    ev_MSD_DeallocCPMOverlayId (cpmOverlayID);
}


