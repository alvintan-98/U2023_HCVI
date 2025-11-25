#ifndef TPA_TEST_CONTEXT_H
#define TPA_TEST_CONTEXT_H

/**************************************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

 **************************************************************************************************/


/**************************************************************************************************
		Requesite #include files.
 **************************************************************************************************/

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#ifndef TR_PIN_GROUPS
#include <pin_group.h>
#endif

#ifndef RTLS_BIT_CODES_H
#include <rtls_bit_codes.h>
#endif
#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif
#ifndef TR_MAGIC_H
#include <tr_magic.h>
#endif

#ifndef EVRESOURCE_HXX
#include <EVResource.hxx>
#endif

#ifndef EVE_CAPACITANCE_HXX
#include <etic/EVe_Capacitance.hxx>
#endif

#ifndef __EV_ID_H__
#include <ev_id.h>
#include "include/debug_statement.h"
#endif

#ifndef __EV_BFT_H__
#include <ev_bft.h>
#endif

#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

#ifndef STSUPPORT_HXX
#include <STSupport.hxx>
#endif

#ifndef REG_HANDLER_HXX
#include <RegHandler.hxx>
#endif

#ifndef VFLATARRAY_HXX
#include <VFlatArray.hxx>
#endif

#ifndef FAILINFODATABASE_HXX
#include <FailInfoDatabase.hxx>
#endif

#ifndef FAILS_CACHE_HXX
#include <FX1/FailsCache.hxx>
#endif

#if !defined(PAR_SEARCH_DATA_HXX)
#include <par_search_data.hxx>
#endif

#if !defined(MEMORY_PAGE_DESCRIPTOR_HXX)
#include <MemoryPageDescriptor.hxx>
#endif

#include <map>

#ifdef __m88k   /* this is only to satisfy 88K C++ compiler */
void * operatornew (int sz); /* MMS - this is non-mangled */
void operatordelete (void *thing);
#define HACK88K_OPERATOR_STATIC static
#else
#define HACK88K_OPERATOR_STATIC 
#endif


/* ***************************************************************************** */

class PSeqBoardsPerSiteSegment;
class tp_rec_t_list;

/**************************************************************************************************
		The Test Program Record
 **************************************************************************************************/

class tp_rec_t {

    friend class tp_rec_t_list; 	

    /* This class contains the information that makes up a test program context. There is a
       separate test program context struct for each test program environment that uses this TPA.
       (Test program context is a Configuration Manager context that links related test tools and
       processes together, along with the shared memory in the TC).  (For example when 2 different
       users share the same tester by each using a different test head, each user has his own test
       program context.) */

    private:
	int32 magic1;
	const int32 tcid;			/* Test program context id */
	tp_rec_t_list *owner;			/* list owner of this test context, if any */

	/************************ Constructors and Destructor  ************************/
	/* only tp_rec_t_list can create and destroy a tp_rec_t */

	tp_rec_t(int32 TCID, int32 tpa_num, int32 Head=0, tp_rec_t_list *Owner = (tp_rec_t_list *) NULL );
	~tp_rec_t();

	/* keep some data public as a result of coming from a C-structure */
    public:
	const int32 this_tpa;		       	       /* Logical TPA number */

	int32 test_head;		       /* Test head this program runs on */
	int32 s_tpa;				/* bitmap of TPA (tr_sp->s_tpa) */
	int32 first_pin;		       /* First logical device pin on this TPA */
	int first_installed_channel;
	/************************* Pins ***************************************/
	evMultiPinMap	Pins;		/* class of pin arrays */
	ev_PinGrpArray	PinGroup;	/* dynamic array of pin groups */

	/************************* MultiSite info ***************************************/
	ev_PackedSiteInfo	LoadedSites;
	ev_PackedSiteInfo	ActiveSites;
	ev_PackedSiteInfo	EnableSites;
    private:
	ev_PackedSiteInfo	EnableSiteSet;  /* Used by VSITEEN to identify which sites segments to enable together */
    public:

	/************************* Segment info ***************************************/
        std::map<int, ev_SegmentConfig> SegmentConfig;
        std::map<int, ev_SegmentTrigObj> SegmentTrigObj;

	VIntArray           PhysicalSegmentId;                /* indexed by virtual segment id, contains physical segment id */
	int32               VirtualSegmentId[ev_MaxSegment];  /* indexed by physical segment id, contains virtual segment id */
	int32               SegmentMasterPin[ev_MaxSegment];  /* indexed by physical segment id, contains the master pin for that segment */

	VFlatArray          SegmentContext;                   /* indexed by context setup index, contains ev_VSegmentInfo_struct */
	int                 SegmentContextId;                 /* current index into SegmentContext */
	int		    CachedPhysicalSegmentData;	      /* Used for caching binary value of SEGEN for current physical context */

	VFlat2dArray        DomainSegmentConfig;              /* indexed by [DomainId][site] (when VSegId == 0), contains board configuration */
	VFlatArray          DomainSegmentTrigObj;             /* indexed by DomainId (when VSegId == 0), contains triggers */
	VInt2dArray         DomainPhysicalSegmentId;          /* indexed by [Site][DomainId] (when VSegId == 0), contains physical segment id */
	VFlatArray	    TestDomainSets;		      /* indexed by TestDomainId, contains DomainIds */
	int                 TestSegmentSetId;                 /* current index into TestDomainSets */

	/************************* Stored States ***************************************/
	ev_id *stored_state_id;		/* array of stored state id's */

	/************************* Focus Calibrations *********************************/

	ev_bft_array FocusCal;	/* the focus cal tables for this test context */
	ev_bft *CurrentFocusCal;/* the current focus cal table */

				/* run-time config variables */
	int32 pmu_config[MAX_PMU];		/* vi to quad configuration */

				/* Spare space for now */
        int32 spare_words[9];

	int32 FLMYRes;			/* FLMY resource channel */
	ev_ParSearchArray SearchArr;	/* caching for SPC parallel search */

	ev_AWF_array AWFidArr;		/* ev_AWFid array */
	ev_AWF_array AWFidArrSend;	/* ev_AWFid array for send patterns */

	ev_PT_map_holder MapHolder;

	/* Load board stuff for focus cal */
        ev_cal_type LoadBoardOffset[PINS_PER_TPA];

				/* pattern usage table for test program */

	ev_def_pin_type_t def_pin_types;	/* pointer to pin_type definitions */
	int32 def_type_size;		/* size of pin_type array */

	ev_block_array init_dma_block;	/* tester_start DMA block */
	int32 init_dma_size;		/* size of dma block */
	int32 init_dcl_pins;		/* pin_group for all needed DCL connections */
	int32 init_dps_pins;		/* pin_group for all needed DPS connections */
	int32 init_dc_ref_pins;         /* pin_group for all need DCRef connections */

	int32 num_valid_dcl_tch;	/* Number of valid dcl tester channels */
	VIntArray used_dcl_tch;		/* Indexed by dcl pins tester channels. Contains TRUE if it's a used. */
	boolean used_dc_ref_tch[EV_MAX_POSSIBLE_TESTER_PINS];	/* Array for DCRef tester channels */
	VIntArray GpidArray;		/* Indexed by pid. Contains corresponding Gpid. */
	VInt2dArray ThreadIdPatIdArray;	/* Indexed by ThreadId. Contains correspoinding CPM Pids. */

	VInt2dArray ThreadIdPatIdAddressArray;	/* Indexed by ThreadId. Contains corresponding CPM Pid Addresses (always in sync with ThreadIdPatIdArray). */
    // 32_to_64_porting
	VIntPtrArray ExecSetupArrayPerThreadId;	/* Indexed by ThreadId. Contains pointer to ExecSetupPerSegments */
	VIntArray PidArray;             /* Indexed by PatternId. Used to Free the DPM, CPM memory and GpidObjects */ 
	VIntArray ContigPidArray;       /* Indexed by ContigPatternId. Used to free DPM, CPM memory and GpidObjects */
	std::map<int, int> VirtualSegmentExecModes;	/* indexed by virtual segment id, contains ExecMode */

	EVP_ExecutionMode GetVSegmentExecMode (int32 VSegId) const;
	void SetVSegmentExecMode (int32 VSegId, EVP_ExecutionMode VSegExecMode);
	VIntArray DomainExecModes;		/* indexed by domain id, contains ExecMode */
	EVP_ExecutionMode GetDomainExecMode (int32 domain_id) const;
	void SetDomainExecMode (int32 domain_id, EVP_ExecutionMode DomainExecMode);
	void AddContextPid(int pid);            /* Index pid to PidArray */
	void AddContextContigPid(int ContigPid);/* Index ContigPid to ContigPidArray */
	void RemoveContextPid(int Pid);         /* Zaps PidArray for specific Pid */
	void RemoveContextContigPid(int ContigPid);    /* Zaps ContigPidArray for specific ContigPid */
	VFlatArray PSeqBoardsSetups;            /* Cached database of which boards are used for a PSeqId for all Segments and loaded Sites */
	PSeqBoardsPerSiteSegment *GetPSeqBoards (int32 pseq_id, ev_SiteNumber site, int32 vseg_id, boolean lCreateIfNotFound = FALSE) const;
	FailInfoDatabase FailInfoDatas;		/* Used by PatternExecution to manage the Fail Information */
	FailInfoSiteRecord *GetFailInfoSiteRecord (ev_SiteNumber site, int32 VSegId, boolean CreateIfNotFound = FALSE) const;

	// DPRO4 support
	boolean   DPROEnabled;
	boolean   DPROPresent;
	void      SetDPROEnabled( boolean state ) { DPROEnabled = state; }
	void      SetDPROPresent( boolean state ) { DPROPresent = state; }
	boolean   DPROIsEnabled ( void ) const { return DPROEnabled; }
	boolean   DPROIsPresent ( void ) const { return DPROPresent; }
	VIntArray FastMarkerPId;	/* Pattern IDs for Fast Marker Reload indexed by FlowNodeID */

	VInt2dArray ScanShiftLoadData;
	int32       CurrenScanLoadId;


	char PE_pin_types[PINS_PER_TPA / PINS_PER_PE];  /* Base type of pins by Pin Electronics. */


	int32 magic2;

	int32 CompositeDps[DPS12 - DPS1 + 1];
	int32 CompositeCps[CPS32 - CPS1 + 1];

	/* see tr_pin_map.cxx, used by DNT only */
	int32 PinToSite[PINS_PER_TPA];		/* indexed by channel number, content is site */
	boolean FarmUsed[PINS_PER_TPA / 8];	/* farm board used by test program? */
	int32 PinToSiteSSIds[ev_MaxSite + 1];	/* pin to site selection register writes */

	evResourceMap ResMap;

	/**************************** Capacitance Calibration **********************************/
	ev_CapacitanceCal CapCal;      /* device pin capacitance calibration values */

	float DpsMaxVClamp[DPS12 - DPS1 + 1]; /* Cache Dps Max Voltage Clamp */
	float DpsMinVClamp[DPS12 - DPS1 + 1]; /* Cache Dps Min Voltage Clamp */

	EV_BaseTSArray FLMCache;		/* Stores the PerPin FLMY run-time info */
	EV_BaseTSArray MTOFLMCache;		/* Stores the PerPin MTOFLMY run-time info */
	EV_BaseTSArray RegCapFLMCache;		/* Stores the PerPin RegCapFLMY run-time info */
	EV_BaseTSArray MTOPageCache;		/* Stores the PerPin MTO Page run-time info */
	EV_BaseTSCachePtr CollectFailsPtr;

        boolean           IsDiag;               // Current load enVision Program is a diag
                                                // when true.

	int CompositePowerVI[HCOVI640 - HCOVI1 + 1];
	int ManagedPower;    /* bit field to indicate ecps in managed power mode */

	/******************************* Member functions **************************************/

	int32 TCID() {
		return(tcid);
	}
		

	int32 TestHead() {
		return(test_head);
	}

	EV_BaseTSCachePtr &GetFailsPtr () {
		return CollectFailsPtr;
	}

        evC_PinResourceType GetPEType(int t_pin) const {
            if ((t_pin >= 0) && (t_pin < PINS_PER_TPA))
                return evC_PinResourceType (PE_pin_types[t_pin / PINS_PER_PE]);
            return EVc_LogicPin;
        }
 
        void SetPEType(int t_pin, evC_PinResourceType type) {
            if ((t_pin >= 0) && (t_pin < PINS_PER_TPA))
                PE_pin_types[t_pin / PINS_PER_PE] = char (type);
        }
 
        void ResetPEType () {
            memset (PE_pin_types, char (EVc_LogicPin), sizeof (PE_pin_types));
        }
        int32 *PmuConfig() {
           return(pmu_config);
	}

	void InitCompositeDps();                     /* Initialize CompositeDps to all 1s */
	void InitCompositeCps();                     /* Initialize CompositeCps to all 1s */
	void InitCompositePowerVI();                 /* Initialize PowerVI to all 1s */
	int  GetNumDps(int dps);                     /* return the number of DPSs (inclusive) slaved to dps */
	int  GetNumCps(int cps);                     /* return the number of CPSs (inclusive) slaved to dps */
	int  SetCompositeDps(int Dps, int numDps);   /* calculate/mask DPSs required to force amps current*/
	int  SetCompositeCps(int Cps, int numCps);   /* calculate/mask CPSs required to force amps current*/
	int  SetCompositePowerVI(int vi, int numvi);

	void SetDpsMaxVClamp(int Dps, float Clamp, int numDps);
	void SetDpsMinVClamp(int Dps, float Clamp, int numDps);
	
	float GetDpsMaxVClamp(int Dps) const {
		return DpsMaxVClamp[Dps - 1];
	}

	float GetDpsMinVClamp(int Dps) const {
		return DpsMinVClamp[Dps - 1];
	}

	float GetDpsVRange(int Dps) const;

	int32 TpaNum() {
		return(this_tpa);
	}
		

	evMultiPinMap &PinMap() {
		return(Pins);
	}

	boolean ValidSSID() const {	/* return TRUE if there is a valid stored_state_id */
		return ((boolean) (stored_state_id != (ev_id *) NULL));
	}
		
	void CreateSSID();	/* create the StoredState ID array */
	

	ev_id &StoredStateID() {
		EV_ASSERT0(ValidSSID(),"Trying to get address of empty stored_state_id!");
		return(*stored_state_id);
	}

	void SetActiveSites(const ev_PackedSiteInfo &site);
	ev_PackedSiteInfo& GetActiveSites()
	{
		return ActiveSites;
	}
	void SetLoadedSites(const ev_PackedSiteInfo &site, int FLMYRes = -1);
	ev_PackedSiteInfo& GetLoadedSites()
	{
		return LoadedSites;
	}
	void SetEnableSiteSet(const ev_PackedSiteInfo &site)
	{
		EnableSiteSet = site;
	}
	const ev_PackedSiteInfo& GetEnableSiteSet() const
	{
		return EnableSiteSet;
	}

	void SetSegmentConfig (int vseg_id, const ev_SegmentConfig &config, int domain_id = 0); /* sets the segment config for a given virtual seg id */
	ev_SegmentConfig *GetSegmentConfig (int vseg_id, int site = ev_AllSites);              /* retuns a ptr to the segment config class given virtual segment id */
	void SetDomainSegmentConfig (int domain_id, const ev_SegmentConfig &config);           /* sets the segment config for a given DomainId */
	ev_SegmentConfig *GetDomainSegmentConfig (int domain_id, int site);                    /* retuns a ptr to the segment config class given DomainId */

	ev_SegmentTrigObj *GetSegmentTrigObj (int vseg_id);			 /* returns a ptr to the segment trigger object given virtual segid */
	ev_SegmentTrigObj *GetDomainSegmentTrigObj (int domain_id);              /* returns a ptr to the segment trigger object given DomainId */
	ev_TestSectionInfo *GetTestDomainSet (int id) const;		     /* returns TestDomainSets[id] */
	void SetTestSegmentSetId (int id);
	int GetTestSegmentSetId () const;

	void SetSegmentContext (int id, ev_VSegmentInfo_struct &info, boolean lSetAllSegments = FALSE);       /* caches the info into the SegmentContext array */
	ev_VSegmentInfo_struct *GetSegmentContext (int id);                  /* returns SegmentContext[id] */
	ev_VSegmentInfo_struct *GetSegmentContext (int id) const;            /* returns SegmentContext[id] */
	ev_VSegmentInfo_struct *GetSegmentContext () const;                  /* returns SegmentContext[SegmentContextId] */
	void SetSegmentContextId (int id);
	int GetSegmentContextId () const;
	void ResetVirtualAndPhysicalIdMap ();                                /* Clears the mapping between physical_id and virtual_id (and the otherway) */
	void ResetSegmentContextCache ();                                    /* Clears the segment context based cache */

	void SetSegmentMasterPin (int physical_id, int tester_ch);
	int GetSegmentMasterPin (int physical_id) const;
        void ClearVirtualSegmentId ();                                       /* Clears the mapping between physical_id to virtual_id */
        int GetPhysicalSegmentId (int virtual_id, int site = ev_AllSites) const;       /* returns hardware segment id given a virtual segment id */
	void ClearPhysicalSegmentId ();                                      /* Clears the mapping between virtual_id to physical_id */

	int GetDomainPhysicalSegmentId (int domain_id, int site = ev_AllSites) const;  /* returns hardware segment id given a domain_id (for VSegId = 0) */
	void ClearDomainPhysicalSegmentId ();                                /* Clears the mapping between virtual_id to physical_id for domain_id (for VSegId = 0) */

	void SetCachedPhysicalSegmentData (int32 segen_data);		     /* Set the CachedPhysicalSegmentData */
	int GetCachedPhysicalSegmentData () const;			     /* Get the CachedPhysicalSegmentData */

	boolean IsDCRefPinUsed (int t_pin);				     /* returns true if tester pin is used for a DCRef pins*/	

	VIntArray& GetScanLoadData(int scanloadid) {
	    return ScanShiftLoadData[scanloadid];
	}

	int GetCurrentScanLoadId() const {
	    return CurrenScanLoadId;
	}

	void SetCurrentScanLoadId(int scanloadid) {
	    CurrenScanLoadId = scanloadid;
	}

 private:
	ev_FailsCache fc;
 public:
	ev_FailsCache &GetFailsCache() { return fc; }
	

 private:
	VIntArray IsAttenuatorRlyOn;
	ev_SiteManager SiteManger;
 public:
	void SetAttenuatorRlyOnFlag(int channel, int value, boolean doSS = FALSE);
	int32 GetAttenuatorRlyOnFlag(int channel);
	ev_SiteManager &GetSiteManager()                                   { return SiteManger; }
};

inline void tp_rec_t::SetTestSegmentSetId (int id)                         { TestSegmentSetId = id; }
inline int  tp_rec_t::GetTestSegmentSetId () const                         { return TestSegmentSetId; }
inline void tp_rec_t::SetSegmentContextId (int id)                         { SegmentContextId = id; }
inline int  tp_rec_t::GetSegmentContextId () const                         { return SegmentContextId; }
inline void tp_rec_t::SetCachedPhysicalSegmentData (int32 segen_data)      { CachedPhysicalSegmentData = segen_data; }
inline int  tp_rec_t::GetCachedPhysicalSegmentData () const                { return CachedPhysicalSegmentData; }
inline void tp_rec_t::SetSegmentMasterPin (int physical_id, int tester_ch) { if (physical_id < ev_MaxSegment) SegmentMasterPin[physical_id] = tester_ch; }
inline int  tp_rec_t::GetSegmentMasterPin (int physical_id) const          { return (physical_id < ev_MaxSegment) ? SegmentMasterPin[physical_id] : 0; }
    
/**************************************************************************************************
		Extern Definitions
 **************************************************************************************************/

extern tp_rec_t *cxt;	       /* The present context (for a test program) */

#endif
