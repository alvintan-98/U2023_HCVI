/*XS_ExecSupport_EXEC.cpp
 *XS_ExecSupport.cpp
 *
 *  Created on: Feb 24, 2011
 *      Author: cjones
 */


#include <string.h>
#include <alloca.h>
#include <sched.h>
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <XS_ExecSupport.h>
/* ***************************************************************************** */
/* ComputeLogs will figure out what to datalog based of the segment info, failing
   counts, and the datalog count. It will return the number of datalog records to
   generate along with a array of fail counts to log for each datalog record. */

//+ extern "C"
//+ {
//+ static int SegCompare(const void *from, const void *to)
//+ {
//+     ev_SegSortStruct *From = (ev_SegSortStruct *) from;
//+     ev_SegSortStruct *To = (ev_SegSortStruct *) to;
//+     double compare = From -> time - To -> time;
//+     if ((compare > -1e-12) && (compare < 1e-12))
//+         return 0;
//+     if (compare > 0.0)
//+         return 1;
//+     return -1;
//+ }
//+ }

//+ int XS_PatExecComm::ComputeLogs(int NSegs, int DatalogCount, boolean FailOnly, VIntArray &SegList, VIntArray &NumFails, VInt2dArray &FailCounts, VInt2dArray &FailC, VInt2dArray& Addrs, int site)
//+ {
//+     return 0;
//+ }

//+ boolean XS_PatExecComm::evLogPosFailing(int NSegs, VIntArray &FailS)
//+ {
//+     ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) FailS.GetArray();
//+     for (int ii = 0; ii < NSegs; ii++)
//+         if (dlsetup[ii].Status == FALSE)
//+             return TRUE;
//+     return FALSE;
//+ }

//+ static int ev_GetFailLevel(int fail)
//+ {
//+     for (int ii = 0; ii < EV_DIM(evFailLevels); ii++)
//+         if (evFailLevels[ii] == fail)
//+             return ii;
//+     return -1;
//+ }

boolean XS_PatExecComm::GenHeader(int burstID, int site, UTLDigitalDlogSiteCache* dlogSiteCache, VIntArray &segs, VIntArray &Info, VIntArray& Addrs, int NSegs)
{
    ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) Info.GetArray();
    if (dlsetup == NULL)
        return FALSE;
    
    int32* addrs = Addrs.GetArray();
    if (addrs == NULL)
        return FALSE;
    
    int order[ev_MaxSegment + 1];
    int ind = 0;
    for (int zz = 0; zz < NSegs; zz++)
        if (dlsetup[zz].Status == FALSE)
            order[ind++] = zz;
    
    int comp_failtype = PATTERN_EXECUTION_PASS;
    boolean status = TRUE;
    
    ev_SiteInfo SaveVSites = EV_CURTP -> GetViewableSites();
    EV_CURTP -> SetViewableSites(site);
    const ev_SegmentExecModes &GlobalSegmentExecModes = EV_CURTP -> GetSegmentExecModes();
    int seg_n = 0;
    for (seg_n = 0; seg_n < NSegs; seg_n++) {
        int seg_s = order[seg_n];
    
        if ((dlsetup[seg_s].SegData == FALSE)) {
            int dataRatio = 1;
            ev_DpmCpmInfo dcInfo;
            ProcessHeader(dcInfo, site, segs[seg_s], dlsetup[seg_s].Count, addrs[seg_s * 2], addrs[seg_s * 2 + 1], dataRatio);
    
            //if (dlsetup[seg_s].Status == FALSE)
            if(dlsetup[seg_s].Count >= 0)
                status = FALSE;
    
            int CpmPid = 0, CpmOffs = 0;
            CpmPid = dcInfo.cpmPid;
            CpmOffs = dcInfo.cpmOffs;
    
            int DpmPid = 0, DpmOffs = 0;
            DpmPid = dcInfo.dpmPid;
            DpmOffs = dcInfo.dpmOffs;

            int ScanBit = -1;
            int ScanRegister = -1;
            int ScanCycle = -1;
    
            //int32 IntVal = 0;
            //IntVal = dcInfo.count;
    
            UTL::Pattern failPat;
            int SourceLine = 0;
            int SourceVector = -1;
            int modVec = (DpmOffs > 0) ? DpmOffs % dataRatio : CpmOffs % dataRatio;
            DpmOffs /= dataRatio;
            CpmOffs /= dataRatio;

            if (dcInfo.generic == true) {
              // the data in dcInfo is already in terms of the generic pattern
              // CpmPid is the PatternLVID for the Generic PatternLV object
              // cpmOffs is the vector offset of the generic pattern.

		XS_PatternLV* patlv = XS_PatternLVManager::Instance()->GetPatternPid(CpmPid);
    		failPat = UTL::Pattern(patlv->GetName());
		SourceLine = dcInfo.source_line;
            }
            else
            {
                SourceVector = XS_Pattern::GetGenericPatternInfo(failPat, SourceLine, CpmPid, DpmPid, CpmOffs, DpmOffs);
	        if (dataRatio >= 2) 
                    SourceVector = SourceVector * dataRatio + modVec;

		XS_PatternLV* patlv = XS_PatternLVManager::Instance()->GetPatternPid(DpmPid);
                int slice = (patlv != NULL) ? patlv->GetDigitalSlice() : -1;
                
                XS_Pattern::GetScanInfo(DpmPid, DpmOffs, dcInfo.count, ScanBit, ScanRegister, slice);
             }

            //if(status == TRUE)//pattern PASS-ed
            //{
            //     //this block is necessary to make SetPatternInfo work correct (a bug) for PASS-ed patterns.
            //    UTLBurstExecSupport BurstSupport_new(burstID);
            //    BurstSupport_new.SetLastBurstCycleCount((UTL::SITE)site, dcInfo.count);
            //}

            if (UTL_DRIVER_MANAGER::isSimulator())
                dlogSiteCache -> SetPatternInfo(true, 0, UTL::Pattern(), 0, dataRatio);
            else
            {
                dlogSiteCache -> SetPatternInfo((dcInfo.failType == XS_STOP_MICRO_INST_FAIL) ? false : status, dcInfo.count, failPat, SourceVector, SourceLine, dataRatio);
                dlogSiteCache -> SetScanInfo(ScanRegister, ScanBit);
            }
        }
    }
    
    EV_CURTP -> SetViewableSites(SaveVSites);

    return TRUE;
}



