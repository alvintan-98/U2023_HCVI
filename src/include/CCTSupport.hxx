#ifndef CCTSUPPORT_HXX
#define CCTSUPPORT_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:  CCTSupport.hxx

	Created: 01-03-2006 Ravi Kant

	Purpose: Contains support structures for CCTest.

	History:

 ***************************************************************************/
#include "EV_Attr.hxx"
#include "tr_reg_bit_values.h"
#include "FX1/FX1_register_names.h"

#include <tr_typedefs.h>
#include <Segments.hxx>

struct metrics_comm_struct {
    volatile boolean Measure;		/* Indicates if measurement is needed - set by evtc*/
    volatile double WaitTime;		/* Indicates tpa wait time where cpu is not utilized */

    void SetWaitTime(double wait) { WaitTime = wait;}
    double GetWaitTime() { return WaitTime;}

    boolean NeedsMeasurement() { return Measure; }
    void NeedsMeasurement(boolean meas) { Measure = meas; }

    void Reset() { Measure = FALSE; WaitTime = 0.0; }
};

metrics_comm_struct& GetMetricsComm(); /* Returns metrics_comm_struct from the tpa_dpr */

enum EVe_ExecPhase {
    EVe_EXEC_ALL_PHASES = 0,
    EVe_EXEC_PHASE_1    = 1,
    EVe_EXEC_PHASE_3    = 3,
    EVe_EXEC_PHASE_5    = 5,
    EVe_EXEC_PHASE_7    = 7
};

#if defined (PHASE_TPA)

#include <Multisite.hxx>
#include <VFlatArray.hxx>
#include <EV_DigitalBase.hxx>
#include <VX6/FailsCache.hxx>

const int ev_MaxHWSection = ev_MaxSegment;

#define EV_PT_NUM_MAX_PAIRS	1024

/* Info regarding User mask */
struct ev_PT_User_mask {
    unsigned32 ev_PT_mask_addr[EV_PT_NUM_MAX_PAIRS];
    int32      ev_PT_mask_data[EV_PT_NUM_MAX_PAIRS];
    reg_names  ev_PT_mask_reg [EV_PT_NUM_MAX_PAIRS];
    int32      ev_PT_mask_tch [EV_PT_NUM_MAX_PAIRS];
};

/* Info regarding PinMode mask */
struct ev_PT_PM_mask {
    reg_names  ev_PT_pm_mask_reg [EV_PT_NUM_MAX_PAIRS];
    int32      ev_PT_pm_mask_pins[EV_PT_NUM_MAX_PAIRS];
    int32      ev_PT_pm_mask_data[EV_PT_NUM_MAX_PAIRS];
};

/* Common information which is needed while dealing with User mask or PinMode mask. */
struct ev_PT_mask_common {
    int     ev_PT_num_ad_pairs; // = 0
    int     ev_PT_num_pm_pairs; // = 0
    boolean  ev_PT_mask_data_dirty; // = TRUE
};

/* ev_PT_section_ssid - stores ssid information for one section */
struct ev_PT_section_ssid {
    ev_dig_controller_t DigitalControllerType;
    int32 EV_PT_drv_ssids[ev_MaxSite + 1];
    int32 EV_PT_cmp_ssids[ev_MaxSite + 1];
    int32 EV_PT_cmp_off_ssids[ev_MaxSite + 1];
};

struct ev_CachedExecSetup {
    int32 CacheFlags;
    unsigned32 PMDGReg;
    unsigned32 TSSOFReg;
    unsigned32 TSSMODEReg;
    tr_float_t DRet;
    boolean SegStop;
    boolean cache_WasInKeepAlive;       // Caches the current KeepAliveStatus during ev_ExecutePatterns ()
    bool FractionalBusMode;             // Identifies whether current PatternBurst is fractional bus or non-fractional bus.
    tr_float_t Timeout;
    int32 cache_DiscrepancyCounter;
    bool MsdiMode;
    bool CurrentPatternBurstInHWMSMode;
    bool PreviousPatternBurstInHWMSMode;
    int32 NumFailCacheBoardEnabled;
    int32 FailCacheBoardEnabledArray[EV_MAX_HS_BOARDS];
    boolean NeedExecCache () const      { return (CacheFlags & 1) ? TRUE : FALSE; };
    void CacheExec (unsigned32 pmdg, unsigned32 tssof, unsigned32 tssmode);
    boolean NeedBusyCache () const      { return (CacheFlags & 2) ? TRUE : FALSE; };
    void CacheBusy (tr_float_t dret, boolean segstop);

    boolean InNFOMMode () const         { return ((PMDGReg & EVr_DNT_FAIL_ONLY_MODE) == EVr_DNT_NON_FAIL_ONLY_MODE) ? TRUE : FALSE;};
    void SetCache ()                    { CacheFlags = 3; };
    void    WasInKeepAlive (boolean in_kal) { cache_WasInKeepAlive = in_kal; }
    boolean WasInKeepAlive () const         { return cache_WasInKeepAlive; }
    bool IsFractionalBusMode () const        { return FractionalBusMode; }
    void SetFractionalBusMode (bool fb_mode) { FractionalBusMode = fb_mode; }
    void ResetTimeout ()                { Timeout = TR_NO_FLOAT; }
    void SetTimeout (tr_float_t timeout){ Timeout = timeout; }
    tr_float_t GetTimeout ()            { return Timeout; }
    void ClearDiscrepancyCounter ()     { cache_DiscrepancyCounter = 0; }
    void IncrDiscrepancyCounter ()      { cache_DiscrepancyCounter++; }
    int32 GetDiscrepancyCounter ()      { return cache_DiscrepancyCounter; }
    void SetMsdiMode  (bool msdi_mode)  { MsdiMode = msdi_mode; }
    bool IsMsdiMode () const            { return MsdiMode; }
    void SetHWMSMode (bool hwms_mode) {
	PreviousPatternBurstInHWMSMode = CurrentPatternBurstInHWMSMode;
	CurrentPatternBurstInHWMSMode = hwms_mode;
    }
    bool IsHWMSMode () const            { return CurrentPatternBurstInHWMSMode; }
    bool WasHWMSMode () const           { return PreviousPatternBurstInHWMSMode; }
    int32 GetNumFailCacheBoardEnabled () const;
    int32 FailCacheBoardEnabled (const int index) const; // returns the index'th enabled board_index, -1 otherwise
};


//this is a random 'big' number, 8 is enough for dpro lite(at most 4 simutanuous
//parallel capture or 8 serial), but I'm not sure on VX4 dpro
#define EV_PT_MAX_DPRO_PGIDS 20

struct ev_PT_dpro_info {
    //define this to record if dpro is working in 3GL+ mode
    boolean dpro_3glp_mode; // init value is FALSE;
    //this variable record the dpro pins for previos thread
    int32 dpro_prev_pgids[EV_PT_MAX_DPRO_PGIDS];
    int num_dpro_prev_pgids; // init value is 0
    //for current thread
    int32 dpro_curr_pgids[EV_PT_MAX_DPRO_PGIDS];
    int num_dpro_curr_pgids; // init value is 0
};

/* ev_PT_fx2_dvm_fail_info - stores FX2-DVM Fails related information for one section */
struct ev_PT_fx2_dvm_fail_info {
private:
    int32 DvmFailPgid;
    EVP_ExecutionMode CurrentExecMode;
    EVP_ExecutionMode PerSiteMsfmmExecMode[ev_MaxSite + 1];
    int NumDvmFailTChPerSite[ev_MaxSite + 1];
    VInt2dArray DvmFailTChPerSite;
public:
    void SetDvmFailPins (int32 pgid);
    void CheckAndUpdateMsfmm ();
    void SetSiteExecMode (ev_SiteNumber site, EVP_ExecutionMode exec_mode = EVP_END_EXECUTE_MODE);
};

/********************************************************************************
 * Global data structure that stores information for individual sections 
 ********************************************************************************/

class ev_SectionInfo {
private:
    VIntArray UserMaskPerSection;
    VIntArray PMMaskPerSection;
    VIntArray CommonMaskInfoPerSection;
    VIntArray LastActiveSites;
    VFlatArray ev_PT_section_ssid_arr;
    VIntArray PinModeActiveSites;  // stores the active sites when PinMode is executed
    VIntArray ev_ExecCache;
    VIntArray ev_PT_dpro_info_arr;
    VIntArray ev_PT_fx2_dvm_fail_info_arr;
    
public:
    ev_SectionInfo(int step_size = 1, int start_size = 1);
    ~ev_SectionInfo();

    ev_PT_User_mask& GetActiveSectionUserMask();
    ev_PT_PM_mask& GetActiveSectionPMMask();
    ev_PT_mask_common& GetActiveSectionCommonMaskInfo();
    ev_PackedSiteInfo& GetActiveSectionLastActiveSites();
    ev_PT_section_ssid& GetActiveSectionSSID();
    ev_PackedSiteInfo& GetActiveSectionPinModeActiveSites();
    
    ev_PT_section_ssid* GetSectionSSID(int section_id) const;
    int	 NumSsidSections () const;
    ev_CachedExecSetup& GetActiveSectionCachedExecSetup ();
    ev_PT_dpro_info& GetActiveSectionDproInfo();
    ev_PT_fx2_dvm_fail_info &GetFx2DvmFailCheckInfo ();
};

extern ev_SectionInfo GlobalSectionInfo;

#endif // #if defined (PHASE_TPA)

#endif
