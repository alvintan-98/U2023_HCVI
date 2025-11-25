#ifndef FXINSTRUMENTSHADOW_H
#define FXINSTRUMENTSHADOW_H

#include <FXChannelShadow.h>
#include <FXPECShadow.h>
#include <FXBackplaneShadow.h>
#include <FXSystemShadow.h>
#include <FXTmuShadow.h>


class FXPatternList;
class FXCPM;

class FXInstrumentShadow {
public:
    // to be used with existing and initialized shared memory segment
    // if idCheckOnly is true, initializes only enough to see MSD object ID
    FXInstrumentShadow(void* sharedCxtMemStart, void* sharedIndMemStart, bool idCheckOnly, void* sharedTmpCxtMemStart);

    // to be used with newly allocated, uninitialized memory segment
    // If heap memory was allocated for shadow instead of shared memory,
    // set isHeapAllocated to true. This will cause the memory to be freed in destructor
    FXInstrumentShadow(void* sharedCxtMemStart, int sharedCxtMemSegmentID, int msdID, bool isHeapAllocated, void* sharedIndMemStart, void* sharedTmpCxtMemStart);
    ~FXInstrumentShadow();

    static int SizeCxt(); // shared memory required for context dependent shadow
    static int SizeInd(); // shared memory required for context independent shadow

    void Init();

    void InitTiming ();
    FX1ChannelShadow& Channel(const int chan) { return *(m_channels[chan]); }

    EVm_MsdPinLevels& MsdPinLevels(const int chan) { return Channel(chan).MsdPinLevels(); }

    EVm_MsdPinControl& MsdPinControl(const int chan) { return Channel(chan).MsdPinControl(); }

    EVm_MsdPinTS& MsdPinTimeSets(const int chan, const int timingSet) 
        { return Channel(chan).MsdPinTimeSets(timingSet); }

	FX1SystemShadow& System() { return *m_system; }

    FXPatternList* MsdPatternList() {return m_patternList;}
    FXCPM* CPM() {return m_cpm;}
    FXTmuShadow& Tmu(const int chan) { return *(m_tmus[chan]); }

    void SetMasterClockReference (const MSD_MCLK_REF reference)
        {m_system->SetMasterClockReference(reference);}
    void GetMasterClockReference (MSD_MCLK_REF& reference)
        {m_system->GetMasterClockReference(reference);}

    void SetMasterClock (const MSD_MCLK mclk, const double frequency, const MSD_MCLK_SRC source)
        {m_system->SetMasterClock (mclk, frequency, source);}
    void GetMasterClock (const MSD_MCLK mclk, double& frequency, MSD_MCLK_SRC& source)
        {m_system->GetMasterClock (mclk, frequency, source);}

    void SetInternalMasterClockEnable(const MSD_MCLK mclk, const bool enable)
        {m_system->SetInternalMasterClockEnable(mclk, enable);}
    bool IsInternalMasterClockEnabled(const MSD_MCLK mclk)
        {return m_system->IsInternalMasterClockEnabled(mclk);}
    bool IsInternalMasterClockDisabled(const MSD_MCLK mclk)
        {return m_system->IsInternalMasterClockDisabled(mclk);}

    void SetExternalMasterClockEnable(const MSD_MCLK mclk, const bool enable)
        {m_system->SetExternalMasterClockEnable(mclk, enable);}
    bool IsExternalMasterClockEnabled(const MSD_MCLK mclk)
        {return m_system->IsExternalMasterClockEnabled(mclk);}
    bool IsExternalMasterClockDisabled(const MSD_MCLK mclk)
        {return m_system->IsExternalMasterClockDisabled(mclk);}

    void SetVSegClock(const VSegmentID vseg, const MSD_MCLK clock)
        {m_system->SetVSegClock(vseg, clock);}
    void GetVSegClock(const VSegmentID vseg, MSD_MCLK& clock)
        {m_system->GetVSegClock(vseg, clock);}

    void SetVSegEnable(const VSegmentID vseg, const bool enable)
        {m_system->SetVSegEnable(vseg, enable);}
    bool IsVSegEnabled(const VSegmentID vseg)
        {return m_system->IsVSegEnabled(vseg);}
    bool IsVSegDisabled(const VSegmentID vseg)
        {return m_system->IsVSegDisabled(vseg);}

    void SetPECVSegID(const int pec_num, const VSegmentID vseg)
        {m_pecs[pec_num]->SetVSegID (vseg);}
    void GetPECVSegID(const int pec_num, VSegmentID& vseg)
        {m_pecs[pec_num]->GetVSegID (vseg);}
    void GetPECClock(const int pec_num, MSD_MCLK& mclk)
        {VSegmentID vseg;GetPECVSegID(pec_num, vseg);GetVSegClock(vseg, mclk);}

    void SetPinClock(const int chan, const MSD_TSET_CLK clock, const MSD_SYNC_CLK_MODE sync_mode)
        {m_channels[chan]->SetClock (clock, sync_mode);}
    void GetPinClock(const int chan, MSD_TSET_CLK& clock, MSD_SYNC_CLK_MODE& sync_mode)
        {m_channels[chan]->GetClock (clock, sync_mode);}
    void GetPinClockResolution(const int chan, double& res);

    void SetDriveOffMode(const int chan, const MSD_DRIVE_OFF_MODE mode)
        {m_channels[chan]->SetDriveOffMode (mode);}
    MSD_DRIVE_OFF_MODE GetDriveOffMode(const int chan)
        {return m_channels[chan]->GetDriveOffMode();}

    void SetDriveOffModeStatus(const int chan, const MSD_UPDATE_STATUS sts)
    	{m_channels[chan]->SetDriveOffModeStatus(sts);}
    bool IsDriveOffModeDirty(const int chan)
    	{return m_channels[chan]->IsDriveOffModeDirty();}
    bool IsDriveOffModeValid(const int chan)
    	{return m_channels[chan]->IsDriveOffModeValid();}

    void SetTSetT0Period (const int tset, const double period)
        {m_system->SetTSetT0Period(tset, period);}
    void GetTSetT0Period (const int tset, double& period)
        {m_system->GetTSetT0Period(tset, period);}

    void SetTSetC0Period (const int tset, const double period)
        {m_system->SetTSetC0Period(tset, period);}
    void GetTSetC0Period (const int tset, double& period)
        {m_system->GetTSetC0Period(tset, period);}

    void SetPECA0Period (const int pec_num, const double period)
        {m_pecs[pec_num]->SetA0Period(period);}
    void GetPECA0Period (const int pec_num, double& period)
        {m_pecs[pec_num]->GetA0Period(period);}

    void SetPECA0PeriodStatus(const int pec_num, const MSD_UPDATE_STATUS sts)
    	{m_pecs[pec_num]->SetA0PeriodStatus(sts);}
    bool IsPECA0PeriodDirty(const int pec_num)
    	{return m_pecs[pec_num]->IsA0PeriodDirty();}
    bool IsPECA0PeriodValid(const int pec_num)
    	{return m_pecs[pec_num]->IsA0PeriodValid();}

    void SetGlobalTimingStatus (MSD_UPDATE_STATUS status);
    MSD_UPDATE_STATUS GetGlobalTimingStatus ();

    int MsdID() {return *m_msdID;}
//    int SharedMemSegmentID () {return *m_sharedMemSegmentID;}
    void* SharedCxtMemStart() {return m_sharedCxtMemStart;}

    // Copy data from temporary context shadow to permanent shared memory segment
    void SaveChanges();
    // This member function returns true if the registered msfmm siteinfo is matching 
    // with the current active siteinfo and false if not.
    bool Check_msfmm_siteinfo_with_active_siteinfo ();

protected:
    void Clear();
    void DeleteShadowObjects();
    void SetSharedMemStart(void* sharedCxtMemStart, void* sharedIndMemStart, void* sharedTmpCxtMemStart);

private:
    void* m_sharedCxtMemStart;
    void* m_sharedIndMemStart;
    void* m_sharedTmpCxtMemStart;
    bool m_isHeapAllocated;

    // when adding/removing member pointers to shared memory structure, 
    // also update Size() and SetSharedMemStart() functions
    int* m_msdID;
    int* m_sharedCxtMemSegmentID;

    FX1ChannelShadow* m_channels[Num_MSD_Pins];
    FX1PECShadow* m_pecs[Num_MSD_PECs];
    FX1BackplaneShadow* m_backplanes[Num_MSD_Backplanes];
    FX1SystemShadow* m_system;
    MSD_UPDATE_STATUS m_global_timing_status;
    // cached_siteinfo_for_global_timing is created to support m_global_timing_status.
    // This data member will be updated with the active site info when the m_global_timing_status flag is updated
    // to MSD_UPDATE_NOT_NEEDED. So when GetGlobalTimingStatus () method is executed, it will check the m_global_timing_status
    // with MSD_UPDATE_NOT_NEEDED. If it is true, then it will compare the active site info with cached_siteinfo_for_global_timing
    // and if the hardware already is updated, then it will return MSD_UPDATE_NOT_NEEDED. But if not, then it will return MSD_UPDATE_NEEDED.
    ev_SiteInfo cached_siteinfo_for_global_timing;

    // This data member is used to store the active site information when EVm_SetDriveOffMode(...) is executed.
    // This is required to fix spr117929. The shadow contents for msfmm register should match with hardware condition when the stored-state
    // is executed as a MSD entry object. But because of spr117929 reason, they are not matching and this member introduced to fix the problem.
    // Please refer to spr117929 to understand the testcase situation.
    ev_SiteInfo registered_siteinfo_for_msfmm;
    
    FXPatternList* m_patternList;
    FXCPM* m_cpm;
    FXTmuShadow* m_tmus[Num_MSD_TMU_Pins];
};

FXInstrumentShadow& fx_inst_shadow();

// Find a cached FX shadow object for specified MSD object.
FXInstrumentShadow* fx_lookup_shadow(int msdID);

// Set the shadow as current. No lookups/checking is done
void fx_set_current_shadow(FXInstrumentShadow* shadow);

// Create FX shadow object for an existing and initialized shared memory segment and cache it.
// If already exists in the cache, use chached object instead.
FXInstrumentShadow* fx_create_shadow_obj(void* sharedCxtMemStart, bool idCheckOnly, void* sharedIndMemStart, void* sharedTmpCxtMemStart);

// Create FX shadow object for allocated and uninitialized shared memory segment and cache it.
FXInstrumentShadow* fx_create_new_shadow_obj(void* sharedMemStart, int sharedMemSegmentID, 
    int msdID, bool isHeapAllocated, void* sharedIndMemStart, void* sharedTmpCxtMemStart);

void fx_delete_all_inst_shadows();
#endif
// FXINSTRUMENTSHADOW_H
