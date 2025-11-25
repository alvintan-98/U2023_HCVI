/*
 * XS_ExecSupport.h
 *
 *  Created on: Feb 26, 2011
 *      Author: cjones
 */

#ifndef XS_EXECSUPPORT_H
#define XS_EXECSUPPORT_H

#include <XS_PatternExec.h>
#include "pattern_exec.hxx"

#define EVP_FS_INST_FAIL    0x20000     /* TSFS Instruction Fail */
#define EVP_MAX_TSSOF       0xFFFF      /* maximum TSSOF setting */
#define EVP_BoardBitMask    (NumberOfBitsPerUnsigned32 - 1)

struct ev_DpmCpmInfo {
    int cpmPid;
    int cpmOffs;
    int dpmPid;
    int dpmOffs;
    int count;
    int inhibitCount;
    int failType;
    int scanBit;
    bool generic;
    int  source_line;
};

struct ev_SegDlogSetup {
    unsigned int Status  : 1;
    unsigned int SegData     : 1;        /* Is the segment data filled out? */
    unsigned int FakeFail    : 1;        // used to identfy a phantom fail cycle that was really a pass
    unsigned32 Spare1   : 5;
    unsigned32 Pid  : 24;
    int32 Offset;
    int32 Count;
};



// ********** Temporary declarations

struct ev_SegSortStruct {
    double time;
    double end_time;
    int vsegid;
    int count;
    int cpm_log;
    int dpm_addr;
    int vsegindex;
    int countindex;
};

enum ev_VX6_triggers {
    ev_VX6_collect_fail = 0x1,
    ev_VX6_collect_data = 0x2,
    ev_VX6_collect_all  = (ev_VX6_collect_fail | ev_VX6_collect_data),
    ev_VX6_returns_fail = 0x10,
    ev_VX6_returns_data = 0x20,
    ev_VX6_returns_all  = (ev_VX6_returns_fail | ev_VX6_returns_data),
    ev_VX6_dlog_fail    = 0x100,
    ev_VX6_dlog_data    = 0x200,
    ev_VX6_dlog_all     = (ev_VX6_dlog_fail | ev_VX6_dlog_data),

    ev_VX6_msdi_failonly = 0x4, // flag to indicate msdi etic reset datalog mode to fail only

    ev_VX6_collect_mask = (ev_VX6_collect_fail | ev_VX6_collect_all),
    ev_VX6_returns_mask = (ev_VX6_returns_fail | ev_VX6_returns_all),
    ev_VX6_dlog_mask    = (ev_VX6_dlog_fail | ev_VX6_dlog_all)
};

#define EV_SEGDLOG_SIZE     (sizeof (ev_SegDlogSetup) / sizeof (int32))

static int evFailLevels[] = {
    PATTERN_EXECUTION_PASS,
    PATTERN_EXECUTION_PASS_KAP,
    PATTERN_IN_CONTINUOUS_MODE,
    EXTERNAL_SYNC_TIMEOUT_FAIL,
    STOP_MICRO_INST_FAIL,
    CONTINUOUS_MODE_FAIL,
    PATTERN_EXECUTION_FAIL,
    PATTERN_EXECUTION_FAIL_KAP,
    PATTERN_EXECUTION_KAP_CONFLICT,
    PATTERN_IN_CONTINUOUS_MODE_CONFLICT
};

// ********** End of Temporary declarations

struct proc_fails_struct {
    int32 seg;
    int32 count;
    int32 site;
    int32 nsegs;
    int num_chans;
    unsigned32 bdmaska;
    unsigned32 bdmaskb;
    int32 bdinfo;
    int32 seg_n;
    EVP_ExecutionMode exec_mode;
    int32 *attr;
    int bd_tch;
    int32 cpm_log;
    int32 dpm_addr;

    proc_fails_struct() :
    seg (ev_MaxSegment),
    count (-1),
    site (ev_MaxSite),
    nsegs (0),
    num_chans (0),
    bdmaska (0),
    bdmaskb (0),
    bdinfo (-1),
    seg_n (-1),
    exec_mode (EVP_END_EXECUTE_MODE),
    attr (NULL),
    bd_tch (-1),
    cpm_log(-1),
    dpm_addr(-1)
    {};
};

ev_PattSysStatus XS_CheckToStopPattern (bool lCheckHWMSCxt);
void XS_SyncToActiveSites (boolean IsEntry = FALSE);
void XS_ExecutePatterns (unsigned32 pmdg_value, unsigned32 tssof_value, unsigned tssmode_value);
boolean XS_ResolveBusyLoop ();
void XS_RestoreExecution ();
boolean XS_PatExecExecute (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, evd_ChangeContext Cxt, unsigned32 IFail, XS_ExecPhase Phase, XS_FX_PatternBurstStruct* exec_obj);
boolean XS_PatExecWait (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, XS_ExecPhase Phase, XS_FX_PatternBurstStruct* exec_obj);
boolean XS_evLogPosFailing(int NSegs, VIntArray &FailS);

boolean XS_CollectFailsSVM(ev_ExecInfoData &Info, int DLogCount);
boolean XS_CollectFailsDVM(ev_ExecInfoData &Info, int DLogCount);
boolean XS_CollectFailsHFM(ev_ExecInfoData &Info, int DLogCount);
boolean XS_CollectFails(ev_ExecInfoData &Info, int32 DLogCount);
unsigned32 XS_CollectFailsSVM(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done);
unsigned32 XS_CollectFailsDVM(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done);
unsigned32 XS_CollectFailsHFM(ev_ExecInfoData &Info, int32 numf, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done);
unsigned32 XS_CollectFails(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done);
ev_ExecStatusPolicy XS_GetExecInfo(ev_ExecInfoData &Info);

struct XS_PatExecComm : ev_pattern_exec_comm_struct {

    boolean DoDataLog (const ev_SiteMaskT &sitemask, const UTLDigitalSlice& digSlice, bool cont, int DLogCount, const EVe_TestPatternsResult &res);
    boolean AddFails (int site, const UTLDigitalSlice &slice, UTLDigitalDlogSiteCache* dlogSiteCache, VIntArray &segs, VIntArray &Info, int NSegs,
						const EVe_TestPatternsResult *res, VIntArray &cache, VIntArray& Addrs);

    boolean GenHeader(int burstID, int site, UTLDigitalDlogSiteCache* dlogSiteCache, VIntArray &segs, VIntArray &Info, VIntArray& Addrs, int NSegs);
    boolean ProcessHeader (ev_DpmCpmInfo &dcInfo, int site, int seg, int count, int32 cpm_log, int32 dpm_addr, int& dataRatio);
//+     int ComputeLogs(int NSegs, int DatalogCount, boolean FailOnly, VIntArray &SegList, VIntArray &NumFails, VInt2dArray &FailCounts, VInt2dArray &FailC, VInt2dArray& Addrs, int site);
    boolean evLogPosFailing(int NSegs, VIntArray &FailS);
    int ProcessPhantomCycle(int site, int seg, int count, int32 cpm_log, int32 dpm_addr);

    static XS_PatExecComm &GetXSComm ();
};

#endif // XS_EXECSUPPORT_H
