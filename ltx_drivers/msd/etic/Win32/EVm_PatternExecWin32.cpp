#include "EVm_PatternExec.h"
#include "EVm_Exception.h"
#include "EVm_WriteReg.h"
#include "EVm_ReadReg.h"
#include <EVm_Iterator.h>
#include <EVm_Trace.h>
#include <tr_reg_bit_values.h>
#include <PatternList.h>
#include <FXRegCache.h>
#include <IDriver.h>
#include <EVm_Profile.h>
#include <FXInstrumentShadow.h>
#include <StepBusIo.h> // for WaituSec()

MSD_STATUS EVm_BurstWait(MSD_PATTERN_WAIT_MODE mode, const EV_Pgid& pins, double timeout, ev_multi_boolean* stopped)
{
    PROFILE_IN(4, "EVm_BurstWait(multisite)");
    if (!MSDPatternList()->CurPatternFile()) {
        if (stopped) {
            *stopped = true;
        }

        return MSD_OK;
    }

    MSD_TRY
        double	timeF1, timeF2, timeElapsed;
        timeF1=StiIDriver::GetSystemTimeInSeconds();
    
        ev_multi_boolean isRunningMS;
        boolean isRunning = true;
        timeElapsed = 0.0;
    
        EV_Pgid pgid;
        if (pins == EV_Pgid::NIL || (int)pins == TR_NULL_PIN) 
            const FXPatternLoadData& pf = MSDCurrentPatternData(); 
            pgid = pf.BurstWaitPins();
        else
            pgid = pins;

        int numPins = pgid.NumPins();
        ev_multi_int32* tsstatValues = new ev_multi_int32[numPins];
        RegReadCache tsstat(TSSTAT, 16);
        try {
            MsdChannelIterator i(pgid);   
        while (isRunning && (timeElapsed < timeout)) {
                tsstat.Read(pgid, tsstatValues);
    
                isRunningMS = false;
                isRunning = false;
                for (i.Start(); !i.Done(); i.Next()) {
                    if (tsstatValues[i.PinIndex()][i.Site()] & MSD_TSSTAT_BUSY_BIT) {
                        // if busy bit is up, we are not done
    
                        if ((mode & MSD_WAIT_KA)  && (tsstatValues[i.PinIndex()][i.Site()] & MSD_TSSTAT_KA_BUSY_BIT)) {
                            // except when we are waiting to switch to keep alive
                            // and keep alive bit is also up
                            continue;
                        }
                        else {
                            isRunningMS[i.Site()] = true;
                            isRunning = true;
                        }
                    }
                }
    
            if (isRunning) {
                timeF2 = StiIDriver::GetSystemTimeInSeconds();
                timeElapsed = timeF2- timeF1;
                    tsstat.Clear();
            }
        }
        }
        catch (...) {
            delete [] tsstatValues;
            throw;
        }
        delete [] tsstatValues;
    
        if (stopped) {
            ev_SiteIterator siteIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
            for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next())
                (*stopped)[site] = !isRunningMS[site];
        }

        if (!isRunning) {
  	    // to shut down patgens on inactive sites
            EVm_ForceIdle();
        }

        EVm_SetShadowPatternAborted(!isRunning);
    MSD_CATCH(EVm_BurstWait)

    PROFILE_OUT(4);
    return MSD_OK;
}


