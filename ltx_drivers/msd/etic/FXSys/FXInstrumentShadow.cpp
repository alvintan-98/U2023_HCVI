#include "FXInstrumentShadow.h"
#include <EVm_InstrumentShadow.h>
#include <EVm_Exception.h>
#include "FXCPM.h"
#include "FXCPMOverlay.h"
#include <map>
#include "EVm_Iterator.h"

FXInstrumentShadow::FXInstrumentShadow(void* sharedCxtMemStart, void* sharedIndMemStart, bool idCheckOnly, void* sharedTmpCxtMemStart)
{
    Clear();

    SetSharedMemStart(sharedCxtMemStart, sharedIndMemStart, sharedTmpCxtMemStart);
    m_isHeapAllocated = false;

    if (!idCheckOnly)
        m_patternList = new FXPatternList(this);
}

FXInstrumentShadow::FXInstrumentShadow(void* sharedCxtMemStart, int sharedMemSegmentID, 
    int msdID, bool isHeapAllocated, void* sharedIndMemStart, void* sharedTmpCxtMemStart)
{
    Clear();

    SetSharedMemStart(sharedCxtMemStart, sharedIndMemStart, sharedTmpCxtMemStart);
    *m_msdID = msdID;
    *m_sharedCxtMemSegmentID = sharedMemSegmentID;

    m_isHeapAllocated = isHeapAllocated;
    Init();
    SaveChanges();
}

FXInstrumentShadow::~FXInstrumentShadow()
{
    DeleteShadowObjects();

    delete m_patternList;
    delete m_cpm;

    if (m_isHeapAllocated) {
        char* ptr = (char*) m_sharedCxtMemStart;
        delete[] ptr;

        ptr = (char*) m_sharedIndMemStart;
        delete[] ptr;

        ptr = (char*) m_sharedTmpCxtMemStart;
        delete[] ptr;
    }
}

void FXInstrumentShadow::Init()
{
    m_system->Init();
    for (int bpl = 0; bpl < Num_MSD_Backplanes; bpl++) 
        m_backplanes[bpl]->Init();
    for (int pec = 0; pec < Num_MSD_PECs; pec++) 
        m_pecs[pec]->Init();
    for (int chan = 0; chan < Num_MSD_Pins; chan++) 
        m_channels[chan]->Init();
    m_global_timing_status = MSD_UPDATE_NEEDED;
    cached_siteinfo_for_global_timing.Reset ();  // Clear cached_siteinfo_for_global_timing
    registered_siteinfo_for_msfmm.Reset ();

    delete m_patternList;
    m_patternList = new FXPatternList(this);

	delete m_cpm;
	m_cpm = new FXCPM();

}

void FXInstrumentShadow::InitTiming()
{
    m_system->InitTiming();
    for (int pec = 0; pec < Num_MSD_PECs; pec++) 
        m_pecs[pec]->InitTiming();
    for (int chan = 0; chan < Num_MSD_Pins; chan++) 
        m_channels[chan]->InitTiming();
    m_global_timing_status = MSD_UPDATE_NEEDED;
    cached_siteinfo_for_global_timing.Reset ();  // Clear cached_siteinfo_for_global_timing
}

int FXInstrumentShadow::SizeCxt()
{
    int size = 0;
    size += sizeof(int); // Msd object ID
    size += sizeof(int); // shared memory segment ID
    size += sizeof(FX1SystemCxtData);
    size += sizeof(FX1BackplaneCxtData) * Num_MSD_Backplanes;
    size += sizeof(FX1PECCxtData) * Num_MSD_PECs;
    size += sizeof(FX1ChannelCxtData) * Num_MSD_Pins;
    size += sizeof(FXTmuCxtData) * Num_MSD_TMU_Pins;

    return size;
}

int FXInstrumentShadow::SizeInd()
{
    int size = 0;
    size += sizeof(FX1SystemIndData);
    size += sizeof(FX1BackplaneIndData) * Num_MSD_Backplanes;
    size += sizeof(FX1PECIndData) * Num_MSD_PECs;
    size += sizeof(FX1ChannelIndData) * Num_MSD_Pins;
    size += sizeof(FXTmuIndData) * Num_MSD_TMU_Pins;

    return size;
}

void FXInstrumentShadow::Clear()
{
    m_sharedCxtMemStart = 0;
    m_sharedIndMemStart = 0;
    m_isHeapAllocated = false;
    m_msdID = 0;
    m_sharedCxtMemSegmentID = 0;

    m_patternList = 0;
    m_cpm = 0;

    m_global_timing_status = MSD_UPDATE_NEEDED;
    cached_siteinfo_for_global_timing.Reset ();  // Clear cached_siteinfo_for_global_timing
    registered_siteinfo_for_msfmm.Reset ();
    m_system = 0;

	memset(&m_tmus[0], 0, sizeof(m_tmus));
    memset(&m_channels[0], 0, sizeof(m_channels));
    memset(&m_pecs[0], 0, sizeof(m_pecs));
    memset(&m_backplanes[0], 0, sizeof(m_backplanes));
}

void FXInstrumentShadow::DeleteShadowObjects()
{
    delete m_system;
    m_system = NULL;

    int i;
    for (i = 0; i < Num_MSD_Backplanes; i++) {
        delete m_backplanes[i];
        m_backplanes[i] = NULL;
    }

    for (i = 0; i < Num_MSD_PECs; i++) {
        delete m_pecs[i];
        m_pecs[i] = NULL;
    }

    for (i = 0; i < Num_MSD_Pins; i++) {
        delete m_channels[i];
        m_channels[i] = NULL;
    }

	for (i = 0; i < Num_MSD_TMU_Pins; i++) {
		delete m_tmus[i];
		m_tmus[i] = NULL;
	}
}

void FXInstrumentShadow::SetSharedMemStart(void* sharedCxtMemStart, void* sharedIndMemStart, 
                                           void* sharedTmpCxtMemStart)
{
    m_sharedCxtMemStart = sharedCxtMemStart;
    m_sharedIndMemStart = sharedIndMemStart;
    m_sharedTmpCxtMemStart = sharedTmpCxtMemStart;

    char* ptrCxt = (char*) m_sharedTmpCxtMemStart;
    char* ptrInd = (char*) m_sharedIndMemStart;
    m_msdID = (int*) sharedCxtMemStart; // always look at the real segment for MSD object ID
    ptrCxt += sizeof (int); // skip the MSD object ID data field in tmp segment

    m_sharedCxtMemSegmentID = (int*) ptrCxt;
    ptrCxt += sizeof(int);

    if (NULL == m_sharedCxtMemStart)
        return ;

    m_system = new FX1SystemShadow((FX1SystemCxtData*) ptrCxt, (FX1SystemIndData*) ptrInd);
    ptrCxt += sizeof(FX1SystemCxtData);
    ptrInd += sizeof(FX1SystemIndData);

    int i;
    for (i = 0; i < Num_MSD_Backplanes; i++) {
        m_backplanes[i] = new FX1BackplaneShadow((FX1BackplaneCxtData*) ptrCxt, (FX1BackplaneIndData*) ptrInd);
        ptrCxt += sizeof(FX1BackplaneCxtData);
        ptrInd += sizeof(FX1BackplaneIndData);
    }

    for (i = 0; i < Num_MSD_PECs; i++) {
        m_pecs[i] = new FX1PECShadow((FX1PECCxtData*) ptrCxt, (FX1PECIndData*) ptrInd);
        ptrCxt += sizeof(FX1PECCxtData);
        ptrInd += sizeof(FX1PECIndData);
    }
    
    for (i = 0; i < Num_MSD_Pins; i++) {
        m_channels[i] = new FX1ChannelShadow((FX1ChannelCxtData*) ptrCxt, (FX1ChannelIndData*) ptrInd);
        ptrCxt += sizeof(FX1ChannelCxtData);
        ptrInd += sizeof(FX1ChannelIndData);
    }

    for (i = 0; i < Num_MSD_TMU_Pins; i++) {
        m_tmus[i] = new FXTmuShadow((FXTmuCxtData*) ptrCxt, (FXTmuIndData*) ptrInd);
        ptrCxt += sizeof(FXTmuCxtData);
        ptrInd += sizeof(FXTmuIndData);
    }
}

void FXInstrumentShadow::SaveChanges()
{
    int i;
    FXPatternLoadData* pf = (FXPatternLoadData*) 0;
    for (i = 0; i < m_patternList->NumPatternFiles(); i++) {
        pf = (FXPatternLoadData*) m_patternList->GetAtPatternFile(i);
		if (!pf->IsSwappedOut() && !pf->CPMOverlayCreated()) {
			MsdCreateCPMOverlay(pf);
		}
    }

    m_patternList->SaveToSharedMemory();

    memcpy(m_sharedCxtMemStart, m_sharedTmpCxtMemStart, SizeCxt());
}
void FXInstrumentShadow::GetPinClockResolution(const int chan, double& res)
{
    VSegmentID vseg;
    GetPECVSegID ( ((chan / Num_MSD_Pins_per_PEC)&Num_MSD_Slot_Mask), vseg);

    MSD_MCLK mclk;
    GetVSegClock(vseg, mclk);

    double frequency;
    MSD_MCLK_SRC source;
    GetMasterClock (mclk, frequency, source);
    res = (frequency != TR_NO_FLOAT) ? 1 / frequency / 1024 : TR_NO_FLOAT;
}

void FXInstrumentShadow::
SetGlobalTimingStatus (MSD_UPDATE_STATUS status)
{
    m_global_timing_status = status;
    if (status == MSD_UPDATE_NEEDED) {  // If update needed
	cached_siteinfo_for_global_timing.Reset ();  // Clear cached_siteinfo_for_global_timing also.	
    }
    else if (status == MSD_UPDATE_NOT_NEEDED) {  // If update not needed
	cached_siteinfo_for_global_timing.AddSite (MSDGetSiteInfo (MSD_ACTIVE_SITES));  // Update cached_siteinfo_for_global_timing with active site info.
    }
}

MSD_UPDATE_STATUS FXInstrumentShadow::
GetGlobalTimingStatus ()
{
    MSD_UPDATE_STATUS ret_sts = MSD_UPDATE_NEEDED;
    if (m_global_timing_status == MSD_UPDATE_NOT_NEEDED) {  // If update not needed
	ev_SiteInfo active_siteinfo = MSDGetSiteInfo (MSD_ACTIVE_SITES);
	if ((cached_siteinfo_for_global_timing & active_siteinfo) == active_siteinfo)  // Check cached_siteinfo... with active site info.
	    ret_sts = MSD_UPDATE_NOT_NEEDED;  // If they are set, return timing update not needed.
    }

    return ret_sts;
}

// If the current active site is subset or equal to registered_siteinfo_for_msfmm, then return true.
// If not, return false. Active site info always has to be registered into registered_siteinfo_for_msfmm.
bool FXInstrumentShadow::
Check_msfmm_siteinfo_with_active_siteinfo ()
{
    bool same_siteinfos = false;
    ev_SiteInfo active_siteinfo = MSDGetSiteInfo (MSD_ACTIVE_SITES);
    if ((registered_siteinfo_for_msfmm & active_siteinfo) == active_siteinfo)  // Check cached_siteinfo... with active site info.
	same_siteinfos = true;

    // Always register the current active site for msfmm siteinfo
    registered_siteinfo_for_msfmm = MSDGetSiteInfo (MSD_ACTIVE_SITES);

    return same_siteinfos;
}

typedef std::map<int, FXInstrumentShadow*> FXInstrumentShadowMap;

static FXInstrumentShadowMap instShadowMap;

static FXInstrumentShadow* currentFXInstrumentShadow = NULL;

FXInstrumentShadow& fx_inst_shadow()
{
    if (NULL == currentFXInstrumentShadow) {
        msd_connect_inst_shadow();

        if (NULL == currentFXInstrumentShadow) 
            msd_init_inst_shadow();        
    }

    return *currentFXInstrumentShadow;
}

void fx_set_current_shadow(FXInstrumentShadow* shadow)
{
    currentFXInstrumentShadow = shadow;
}

// Find a cached FX shadow object for specified MSD object.
FXInstrumentShadow* fx_lookup_shadow(int msdID)
{
    FXInstrumentShadowMap::iterator i = instShadowMap.find(msdID);
    FXInstrumentShadow* result;

    if (instShadowMap.end() == i) 
        result = NULL;
    else 
        result = i->second;

    return result;
}

// Create FX shadow object for a shared memory segment and cache it.
// If already exists in the cache, use chached object instead.
FXInstrumentShadow* fx_create_shadow_obj(void* sharedCxtMemStart, bool idCheckOnly, void* sharedIndMemStart, void* sharedTmpCxtMemStart)
{
    if (NULL == sharedCxtMemStart || NULL == sharedIndMemStart)
        throw base_msd_exception("Internal instrument shadow error: NULL passed as shared memory address", __FILE__, __LINE__);

    FXInstrumentShadow* result = new FXInstrumentShadow(sharedCxtMemStart, sharedIndMemStart, idCheckOnly, sharedTmpCxtMemStart);

    int id = result->MsdID();

    FXInstrumentShadow* existing = fx_lookup_shadow(id);
    if (NULL == existing) 
        instShadowMap[id] = result;
    else {
        // already have an object cached, return it and discard the new
        delete result;
        result = existing;
    }
        
    return result;
}

// Create FX shadow object for newly allocated and uninitialized shared memory segment and cache it.
// Caller must check for existing shared memory segment and/or shadow object before calling
// this function.
FXInstrumentShadow* fx_create_new_shadow_obj(void* sharedCxtMemStart, int sharedMemSegmentID, int msdID, 
    bool isHeapAllocated, void* sharedIndMemStart, void* sharedTmpCxtMemStart)
{
    if (NULL == sharedCxtMemStart || NULL == sharedIndMemStart)
        throw base_msd_exception("Internal instrument shadow error: NULL passed as shared memory address", __FILE__, __LINE__);

    FXInstrumentShadow* existing = fx_lookup_shadow(msdID);

    if (existing != NULL) {
        if (existing->SharedCxtMemStart() == sharedCxtMemStart) 
            return existing;

        // this means the caller violated the contract and did not check for existing
        // shared memory segment / shadow object with the same MSD id.
        char buff[256];
        sprintf(buff, "Internal instrument shadow error: different shared memory segment exists for MSD object %d", msdID);
        throw base_msd_exception(buff, __FILE__, __LINE__);
    }

    FXInstrumentShadow* result = new FXInstrumentShadow(sharedCxtMemStart, sharedMemSegmentID, 
        msdID, isHeapAllocated, sharedIndMemStart, sharedTmpCxtMemStart);

    instShadowMap[msdID] = result;
    return result;
}

void fx_delete_all_inst_shadows()
{
    FXInstrumentShadowMap::iterator i;
	FXInstrumentShadow* s;
	while (!instShadowMap.empty()) {
		i = instShadowMap.begin();
		s = i->second;
		delete s;
		instShadowMap.erase(i);
	}
    currentFXInstrumentShadow = NULL;
}

MSD_ETIC_API FXPatternList* MSDPatternList()
{
    return fx_inst_shadow().MsdPatternList();
}

