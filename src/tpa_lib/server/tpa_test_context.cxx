
/**************************************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

   History:
     04-14-98  vas  Added capacitance calibration data (SPR LTXtr05919)
     06-17-98  vas  Deleted obsolete init_hw_block (SPR LTXsj21499)

 **************************************************************************************************/


/**************************************************************************************************
		Requesite #include files.
 **************************************************************************************************/

#include <tpa_context.h>
#include <ev_stored_state.h>
#include <rtts_stubs.h>

#ifndef TR_REG_BIT_VALUES_H
#endif

#ifndef VX6_PATTERNEXEC_HXX
#include <Vx6_PatternExec.hxx>
#endif


int32 inside_tp_rec_t_destructor = FALSE;


tp_rec_t::
tp_rec_t(int32 TCID, int32 tpa_num, int32 Head, tp_rec_t_list * Owner):
	owner(Owner),
	tcid(TCID),
	magic1(TP_REC_T_MAGIC),
	magic2(TP_REC_T_MAGIC),
	this_tpa(tpa_num),
	Pins(),
	stored_state_id((ev_id *) NULL),
        FocusCal(),
        CurrentFocusCal((ev_bft *) NULL),
	ActiveSites(),
	EnableSites(),
	LoadedSites(),
	EnableSiteSet(),
	PhysicalSegmentId (BASE_SHMINFO, 0xFFFF0000, 16),
	DomainPhysicalSegmentId (BASE_SHMINFO, 0xFFFF0000, 16, ev_MaxSite, 16, 0),
	SegmentContext (sizeof (ev_VSegmentInfo_struct), 4, 4),
	SegmentContextId (-1),
	CachedPhysicalSegmentData (0),
	DomainSegmentConfig (sizeof (ev_SegmentConfig), 16, 16, 16, ev_MaxSite),
	DomainSegmentTrigObj (sizeof (ev_SegmentTrigObj), 16, 16),
	TestDomainSets (sizeof (ev_TestSectionInfo), 4, 4),
	TestSegmentSetId (-1),
	num_valid_dcl_tch(0),
	used_dcl_tch(BASE_SHMINFO, 0, PINS_PER_TPA),
	GpidArray(BASE_SHMINFO, 0, 16),
	ThreadIdPatIdArray(BASE_SHMINFO, 0, 16, 0, 16, 0),
	ThreadIdPatIdAddressArray (BASE_SHMINFO, 0, 16, 0, 16, 0),
	ExecSetupArrayPerThreadId (BASE_SHMINFO, 0, 16),
	VirtualSegmentExecModes (),
	PidArray(BASE_SHMINFO, 0,32,32),
	ContigPidArray(BASE_SHMINFO, 0,32,32),
	DPROEnabled( FALSE ),
	DPROPresent( FALSE ),
	PSeqBoardsSetups (sizeof (PSeqBoardsPerSiteSegment), 10, 10),
	FailInfoDatas (),
	FastMarkerPId (BASE_SHMINFO, 0, 16),
	ScanShiftLoadData(BASE_SHARED_SHMINFO, -1),
	CurrenScanLoadId(-1),
	AWFidArr (16),
	AWFidArrSend (16),
        SegmentConfig(),

	FLMCache (8),
	MTOFLMCache (8),
	RegCapFLMCache(8),
	MTOPageCache (8),
	CollectFailsPtr (),
	MapHolder (),
	CapCal(),
	FLMYRes(-1),
	ResMap (),
	IsAttenuatorRlyOn(BASE_SHMINFO,0, 1, MAX_TESTER_PINS )
{

	TR_DEBUG3(TPA_CXT_INIT, BIT_8, 0,
	   "tp_rec_t::Default Constructor(TCID=%d, tpa_num=%d, Head=%d)",
		  TCID, this_tpa, Head);

	LoadedSites.SetSite(1);
	ActiveSites.SetSite(1);
	EnableSites.SetSite(1);
	EnableSiteSet.SetSite(1);

	for(int cnt = 0; cnt < MAX_PMU ; cnt++) 
	    pmu_config[cnt] = 0;

	first_pin = this_tpa * PINS_PER_TPA;
	first_installed_channel = 0;
	test_head = Head;	/* Head 0 or Head 1 */


	def_pin_types = NULL;
	def_type_size = 0;
	init_dma_block = NULL;
	init_dma_size = 0;
	init_dcl_pins = TR_NULL_GROUP;
	init_dps_pins = TR_NULL_GROUP;
	init_dc_ref_pins = TR_NULL_GROUP;

	for(int ii = 0; ii <EV_MAX_POSSIBLE_TESTER_PINS; ii++)
	    used_dc_ref_tch [ii] = FALSE;

	{ for(int ii = 0; ii < PINS_PER_TPA; ii++) 
		LoadBoardOffset[ii] = 0.0; 
	}

	FocusCal.Finished(0);	/* Create a standard cal */
	CurrentFocusCal= FocusCal.GetBFT(0);	/* use standard cal */
	ResetPEType ();

	InitCompositeDps();    /* Initialize CompositeDps to all 1s */
	InitCompositeCps();    /* Initialize CompositeDps to all 1s */
	InitCompositePowerVI();

	ResetVirtualAndPhysicalIdMap ();

	/* initialize the first record in SegmentContext to contain the default (non segmented) context setting */
	ev_VSegmentInfo_struct default_segment_struct;
	default_segment_struct.Clear();
	default_segment_struct.SetSegment (EVr_PT_SINGLE_SEGMENT_VSEGID);
	SetSegmentContext (0, default_segment_struct, TRUE);
}

tp_rec_t::
~tp_rec_t()
{
	TR_DEBUG1(TPA_CXT_INIT, BIT_8, 0, "tp_rec_t::Destructor - tcid %d", tcid);

	magic1 = 0;
	magic2 = 0;

	/* THIS IS A KLUDGE TO BYPASS THE cxt DEPENDENCES IN THE PATTER DEALLOCATION */
	/* AND NEEDS TO BE REMOVED WHEN THAT OVERSIGHT IS CORRECTED */
	tp_rec_t *saved_rec = (this == cxt) ? NULL : cxt;
	cxt = this;			/* need to set things to point to here as we delete */

	if (ValidSSID()) {	/* have stored states */
		int ssSize = stored_state_id->Size();	/* get the size of the array */
		int32 *ptr = (int32 *) &(*stored_state_id); /* get address of array */
		for(int cnt = 0; cnt < ssSize; cnt++) {	/* walk the array to deallocate the stored states */
			if (Global_SS_Array -> GetSS(*ptr) != (ev_StoredState *) NULL) {
				Global_SS_Array -> DeAllocate(ev_SS_Owner::TestContext, TCID(), cnt, *ptr); /* deallocate it */
			}
			ptr++;
		}
		delete stored_state_id;
		stored_state_id = (ev_id *) NULL;
	}
		
	/* Free any other miscellaneous mallocs here */

	int NumExecSetups = ExecSetupArrayPerThreadId.LargestDefined () + 1;
	for (int ii = 0; ii < NumExecSetups; ii++) {
	    ExecSetupPerSegments *MSExecSetupPtr = (ExecSetupPerSegments *) (ExecSetupArrayPerThreadId[ii]);
	    if (MSExecSetupPtr != NULL) {
		// Delete the ExecSetup object for ThreadId (ii)
		delete MSExecSetupPtr;
		ExecSetupArrayPerThreadId[ii] = 0;
	    }
	}

	// Set the flag before calling ev_PT_dealloc() to skip the time consuming
	// RestoreAllMemory () call, when program is getting unloaded
	inside_tp_rec_t_destructor = TRUE;
	int NumPidArray = PidArray.LargestDefined () + 1;
	int PidArray_DefaultValue = PidArray.GetDefault();
	for (int ii1 = 0; ii1 < NumPidArray; ii1++) {
	    if(PidArray[ii1] != PidArray_DefaultValue) {
		TR_DEBUG1(TPA_CXT_INIT, BIT_25, 0, "Dealloc of pid %d", PidArray[ii1]);
		ev_PT_dealloc(PidArray[ii1]);
	    }
	}
	
	int NumContigPidArray = ContigPidArray.LargestDefined () + 1;
	int ContigPidArray_DefaultValue = ContigPidArray.GetDefault();
	for (int ii2 = 0; ii2 < NumContigPidArray; ii2++) {
	    if(ContigPidArray[ii2] != ContigPidArray_DefaultValue) {
		TR_DEBUG1(TPA_CXT_INIT, BIT_24, 0, "Contig dealloc of pmid %d", ContigPidArray[ii2]);
		ev_PT_dealloc_contig(ContigPidArray[ii2]);
	    }
	}
								/* Clear out pin_type data structures */
	if (def_pin_types != NULL) {
		delete def_pin_types;
		def_pin_types = NULL;
	}
	def_type_size = 0;
	if (init_dma_block != NULL) {
		free( init_dma_block );
		init_dma_block = NULL;
	}
	init_dma_size = 0;
	init_dcl_pins = TR_NULL_GROUP;				/* is deleted by PinGroup destructor */
	init_dps_pins = TR_NULL_GROUP;				/* is deleted by PinGroup destructor */
	init_dc_ref_pins = TR_NULL_GROUP;			/* is deleted by PinGroup destructor */

	num_valid_dcl_tch = 0;

	if (owner != (tp_rec_t_list *) NULL) {	/* if owned by a list member,
						 * that must be killed too */
					/* take it out of the list */
		tp_rec_t_list  *tmp = (tp_rec_t_list *)  owner->Extract();	
		tmp->Context = (tp_rec_t *) NULL;	/* take away the test
							 * context reference */
		delete          tmp;	/* delete the list node */
	}

	/* THIS IS A KLUDGE TO BYPASS THE cxt DEPENDENCES IN THE PATTER DEALLOCATION */
	/* AND NEEDS TO BE REMOVED WHEN THAT OVERSIGHT IS CORRECTED */
	    cxt = saved_rec;
}

void tp_rec_t::
SetActiveSites(const ev_PackedSiteInfo &site)
{
	TR_DEBUG3(TPA_CXT_INIT, BIT_31, 0,
		"context : SetActiveSites(cxt = %x WorkingMap = %x) %d",
		this, evMultiPinMap::WorkingMap, (TRUE ?  site.DebugDump(), 0: -1));

	ActiveSites = site;
	evMultiPinMap::WorkingMap->SetWorkingMap(ActiveSites);

	TR_DEBUG1(TPA_CXT_INIT, BIT_30, 0,
		"context : After SetActiveSites %d",
		(evMultiPinMap::WorkingMap != NULL
		? (evMultiPinMap::WorkingMap->DebugDump(), 0) : -1 ));
}

void tp_rec_t::
SetLoadedSites(const ev_PackedSiteInfo &site, int flmyres)
{
	TR_DEBUG3(TPA_CXT_INIT, BIT_29, 0,
		"context : SetLoadedSites(cxt = %x WorkingMap = %x) %d",
		this, evMultiPinMap::WorkingMap, (TRUE ?  site.DebugDump(), 0: -1));
	
	// Determine if FLMYRes needs to be set
	// Start as FALSE so FLMYRes will get set at least once.
	static boolean FlmyResSet = FALSE;

	// if (LoadedSites != site) {
	// We'll always do it
	if(TRUE) {
		LoadedSites = site;
		EnableSites = site;  // default enabled sites is the loaded sites
		SiteManger.SetLoadedSites(site, flmyres);

		/* default active sites is the loaded sites until */
		/* a set_active_sites() is called */
		SetActiveSites(LoadedSites);

		/* Fill the used_dcl_tch array with used dcl tester channels for all loaded sites */
		if (EV_ValidGroup (init_dcl_pins)) {
			if (num_valid_dcl_tch > 0) {
				// Init the used_dcl_tch to it's default state
				used_dcl_tch.Zap();
				num_valid_dcl_tch = 0;
			}
			TPAChannelIterator ChanLoop (init_dcl_pins);
			int channel = TR_NULL_PIN;
			while ((channel = ChanLoop.Next()) != TR_NULL_PIN) {
				if ((channel >= 0) && (channel < PINS_PER_TPA)) {
					used_dcl_tch [num_valid_dcl_tch] = channel;
					num_valid_dcl_tch++;
				}
			}
			if (num_valid_dcl_tch > 0) {
			    PatternManagement::init_dcl_SegmentConfig.SetData (used_dcl_tch.GetArray (), num_valid_dcl_tch, EVr_PT_SINGLE_SEGMENT_VSEGID);
			    // Add the flmyres directly to the PatternManagement::init_dcl_SegmentConfig
			    if ((flmyres >= 0) && (flmyres < PINS_PER_TPA)) {
				PatternManagement::init_dcl_SegmentConfig.AddChannel (flmyres);
			    } // if ((flmyres >= 0) && ...)
			} // if (num_valid_dcl_tch > 0)
			ev_conf.ResolveFirmwarePoll();
		}
		
		if (EV_ValidGroup (init_dc_ref_pins)) {
		    for(int ii = 0; ii <EV_MAX_POSSIBLE_TESTER_PINS; ii++)
			used_dc_ref_tch [ii] = FALSE;
		    TPAChannelIterator ChanLoop (init_dc_ref_pins);
		    int channel = TR_NULL_PIN;
		    while ((channel = ChanLoop.Next()) != TR_NULL_PIN) {
			if ((channel >= 0) && (channel < PINS_PER_TPA)) {
			    used_dc_ref_tch [channel] = TRUE;
			}
		    }
		} 

		FlmyResSet = FALSE;  // Set FLMYRes again if LoadedSites Changed
	}

	FLMYRes = -1;
	if ((flmyres > -1) && (FlmyResSet == FALSE)) {
	    FlmyResSet = TRUE;
	    FLMYRes = flmyres;
	    /* make sure that this FLMYRes is not in the list */
	    if (used_dcl_tch [num_valid_dcl_tch - 1] != FLMYRes) {
		used_dcl_tch [num_valid_dcl_tch] = FLMYRes;
		num_valid_dcl_tch++;
	    }
	}
	
	MapHolder.SetNumSites (site.NumberOfSites ());

	TR_DEBUG1(TPA_CXT_INIT, BIT_29, 0,
		"context : After SetLoadedSites %d",
		(evMultiPinMap::WorkingMap != NULL
		? (evMultiPinMap::WorkingMap->DebugDump(), 0) : -1 ));
}

void tp_rec_t::
ResetSegmentContextCache ()
{
    TestSegmentSetId = -1;
    SegmentContextId = -1;
}

void tp_rec_t::
SetSegmentConfig (int slice_id, const ev_SegmentConfig &config, int domain_id)
{
    TR_DEBUG4 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::SetSegmentConfig (cxt = %x, slice_id = %d, domain_id = %d) %d", this, slice_id, domain_id, (TRUE ? config.DebugDump(),0 : -1));
    if (slice_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	SetDomainSegmentConfig (domain_id, config);
    }
    else if (slice_id > 0) {
	SegmentConfig[slice_id] = config;
    }
    // Change of config should reset the context cache
    ResetSegmentContextCache ();
}

ev_SegmentConfig *tp_rec_t::
GetSegmentConfig (int slice_id, int site)
{
    ev_SegmentConfig *ret_config = NULL;
    if (slice_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	ret_config = GetDomainSegmentConfig (GetSegmentContextId (), site);
    }
    else {
        auto it1 = SegmentConfig.find(slice_id);
        if (it1 != SegmentConfig.end())
            ret_config = &(it1 -> second);
    }
    return (ret_config);
}

void tp_rec_t::
SetDomainSegmentConfig (int domain_id, const ev_SegmentConfig &config)
{
    int site = config.GetSite ();
    TR_DEBUG4 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::SetDomainSegmentConfig (cxt = %x, domain_id = %d, site = %d) %d", this, domain_id, site, (TRUE ? config.DebugDump(),0 : -1));
    if (domain_id >= 0) {
	if ((site < 0) || (site > ev_MaxSite)) {
	    // site < 0 or > ev_MaxSite, would mean invalid site context.
	    // So instead of not doing anything, save it at DomainSegmentConfig[domain_id][0]
	    // Note : Valid sites start at 1.
	    site = 0;
	} // if ((site < 0) || ...)
	(ev_SegmentConfig &)DomainSegmentConfig[domain_id][site] = config;
    } // if (domain_id >= 0)
} // tp_rec_t::SetDomainSegmentConfig ()

ev_SegmentConfig *tp_rec_t::
GetDomainSegmentConfig (int domain_id, int site)
{
    ev_SegmentConfig *return_config = NULL;	// Default to NULL
    if (domain_id < 0) {
	// domain_id < 0, would mean Context is not set.
	// So instead of returning NULL, try return empty config at Config[0]
	// Note : Valid domain_id start at 1.
	domain_id = 0;
    } // if (domain_id < 0)
    if ((site < 0) || (site > ev_MaxSite)) {
	// site < 0 or > ev_MaxSite, would mean invalid site context.
	// So instead of not doing anything, save it at DomainSegmentConfig[domain_id][0]
	// Note : Valid sites start at 1.
	site = 0;
    } // if ((site < 0) || ...)
    int num_domain_configs = DomainSegmentConfig.GetSize ();
    if ((domain_id >= 0) && (domain_id < num_domain_configs)) {
	return_config = ((ev_SegmentConfig *)&DomainSegmentConfig[domain_id][site]);
    } // if ((domain_id >= 0) && ...)
    return (return_config);
} // tp_rec_t::GetDomainSegmentConfig ()

ev_SegmentTrigObj *tp_rec_t::
GetSegmentTrigObj (int slice_id)
{
    ev_SegmentTrigObj *ret_trig_obj = NULL;
    if (slice_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	ret_trig_obj = GetDomainSegmentTrigObj (GetSegmentContextId ());;
    }
    else {
        auto it1 = SegmentTrigObj.find(slice_id);
        if (it1 != SegmentTrigObj.end())
            ret_trig_obj = &(it1 -> second);
    }
    return (ret_trig_obj);
}
ev_SegmentTrigObj *tp_rec_t::
GetDomainSegmentTrigObj (int domain_id)
{
    ev_SegmentTrigObj *ret_trig_obj = NULL;	// Default to NULL
    if (domain_id < 0) {
	// domain_id < 0, would mean Context is not set.
	// So instead of returning NULL, try return empty segment trigger at [0]
	// Note : Valid domain_id start at 1.
	domain_id = 0;
    }
    int num_domain_segment_triggers = DomainSegmentTrigObj.GetSize ();
    if ((domain_id >= 0) && (domain_id < num_domain_segment_triggers)) {
	ret_trig_obj = ((ev_SegmentTrigObj *)&DomainSegmentTrigObj[domain_id]);
    }
    return (ret_trig_obj);
}

void tp_rec_t::
SetSegmentContext (int context_id, ev_VSegmentInfo_struct &info, boolean )
{
    TR_DEBUG3 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::SetSegmentContext (cxt = %x, contex_id = %d) %d", this, context_id, (TRUE ? info.DebugDump(),0 : -1));
    if (context_id >= 0) {
	(ev_VSegmentInfo_struct&)SegmentContext[context_id] = info;
    }
}

boolean tp_rec_t::
IsDCRefPinUsed (int t_pin)
{
    if ((t_pin >= 0) && t_pin < EV_MAX_POSSIBLE_TESTER_PINS) 
	return ((used_dc_ref_tch[t_pin] == TRUE) ? TRUE : FALSE);
    else
	return FALSE;
}

ev_TestSectionInfo *tp_rec_t::
GetTestDomainSet (int context_id) const
{
    TR_DEBUG2 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::GetTestDomainSet (cxt = %x, contex_id = %d)", this, context_id);
    ev_TestSectionInfo *return_info = NULL;	// Default to NULL
    if ((context_id >= 0) && (context_id < TestDomainSets.GetSize ())) {
	tp_rec_t *non_const_this = (tp_rec_t *) this;
	return_info = ((ev_TestSectionInfo*)&(non_const_this->TestDomainSets)[context_id]);
    }
    return (return_info);
}

ev_VSegmentInfo_struct *tp_rec_t::
GetSegmentContext (int context_id)
{
    ev_VSegmentInfo_struct *return_struct = NULL;	// Default to NULL
    TR_DEBUG2 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::GetSegmentContext (cxt = %x, contex_id = %d)", this, context_id);
    if (context_id >= 0) {
	return_struct = ((ev_VSegmentInfo_struct*)&SegmentContext[context_id]);
    }
    return (return_struct);
}


ev_VSegmentInfo_struct *tp_rec_t::
GetSegmentContext () const
{
    TR_DEBUG1 (TPA_CXT_INIT, BIT_27, 0, "tp_rec_t::GetSegmentContext (cxt = %x)", this);
    ev_VSegmentInfo_struct *return_struct = NULL;	// Default to NULL
    int index = GetSegmentContextId();
    if ((index >= 0) && (index <= SegmentContext.LargestDefined())) {
	tp_rec_t *non_const_this = (tp_rec_t *) this;
	return_struct = ((ev_VSegmentInfo_struct*)&(non_const_this->SegmentContext)[index]);
    }
    return (return_struct);
}

void tp_rec_t::
ResetVirtualAndPhysicalIdMap ()
{
    ClearVirtualSegmentId ();
    ClearPhysicalSegmentId ();
    ClearDomainPhysicalSegmentId ();
    for ( int ii =0; ii < ev_MaxSegment; ii++) {
        SegmentMasterPin[ii] = first_installed_channel;
    }

}
void tp_rec_t::
ClearVirtualSegmentId ()
{
    memset (VirtualSegmentId, (char)-1, sizeof (VirtualSegmentId));
}
int tp_rec_t::
GetPhysicalSegmentId (int virtual_id, int site) const
{
    int return_value = -1;	// Default to -1
    if (virtual_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	return_value = GetDomainPhysicalSegmentId (GetSegmentContextId (), site);
    }
    else if ((virtual_id >= 0) && (virtual_id < PhysicalSegmentId.GetSize ())) {
	return_value = (PhysicalSegmentId[virtual_id] >> 16);
	if ((return_value < 0) || (return_value >= ev_MaxSegment)) {
	    return_value = -1;	// Invalid PhysicalSegmentId (Default to -1)
	}
    }
    return (return_value);
}

void tp_rec_t::
ClearPhysicalSegmentId ()
{
    PhysicalSegmentId.Zap ();
}

int tp_rec_t::
GetDomainPhysicalSegmentId (int domain_id, int site) const
{
    int return_value = -1;	// Default to -1
    if (domain_id < 0) {
	// domain_id < 0, would mean Context is not set.
	// So instead of not doing anything, save it at DomainPhysicalSegmentId[site][0]
	// Note : Valid domain_id start at 1.
	domain_id = 0;
    }
    if ((site < 0) || (site > ev_MaxSite)) {
	// site < 0 or > ev_MaxSite, would mean invalid site context.
	// So instead of not doing anything, save it at DomainPhysicalSegmentId[0][domain_id]
	// Note : Valid sites start at 1.
	site = 0;
    }
    const VIntArray &SiteDomainPhysicalSegmentId = DomainPhysicalSegmentId[site];
    if ((domain_id >= 0) && (domain_id < SiteDomainPhysicalSegmentId.GetSize ())) {
	return_value = (SiteDomainPhysicalSegmentId[domain_id] >> 16);
	if ((return_value < 0) || (return_value >= ev_MaxSegment)) {
	    return_value = -1;	// Invalid DomainPhysicalSegmentId (Default to -1)
	}
    }
    return (return_value);
}

void tp_rec_t::
ClearDomainPhysicalSegmentId ()
{
    // Note: Do not call Zap () on 2D array, as frees the memory, instead clear each site array
    // DomainPhysicalSegmentId.Zap ();
    int num_sites = DomainPhysicalSegmentId.LargestDefined () + 1;
    for (int site = 0; site < num_sites; site++) {
	DomainPhysicalSegmentId[site].Zap (); // sets all data to DefaultValue, does not free memory
    } // for (int site = 0; ...)
} // tp_rec_t::ClearDomainPhysicalSegmentId ()

tp_rec_t_list::
tp_rec_t_list(int32 TCID, int32 tpa_num, int32 TestHead) {
    TR_DEBUG3(TPA_CXT_INIT, BIT_8, 0, "tp_rec_t_list::Constructor(%d,%d,%d)",
	      TCID, tpa_num, TestHead);

    Context = new tp_rec_t (TCID, tpa_num, TestHead, this);
}

tp_rec_t_list::
~tp_rec_t_list() 
{
	TR_DEBUG1(TPA_CXT_INIT, BIT_8, 0, "tp_rec_t_list::Destructor(cxt=%08x)",cxt);
	/* When a node in a list is destructed, the entire list associated */
	/* with this list is destructed! */
	tp_rec_t_list *tmp;
	while ((tmp = (tp_rec_t_list *) Next()) != TP_NULL) { /* more in the list */
		tmp = (tp_rec_t_list *) tmp->Extract();	/* take it out of the list */
		if (tmp->Context != (tp_rec_t *) NULL) {
			tmp->Context->owner = TP_NULL;	/* disown this test context */
			delete tmp->Context;		/* then kill the test context */
		}
		delete tmp;	/* kill the list node */
		/* go on to the next in line */
	}
}
		
tp_rec_t *tp_rec_t_list::
FindContext(int32 TCID) 
{
	TR_DEBUG2(TPA_CXT_INIT, BIT_9, 0, "tp_rec_t_list::FindContext(TCID=%d, cxt=%08x)", 
		TCID, Context);

	if (Context == (tp_rec_t *) NULL || Context->TCID() != TCID) {	
		/* do not match the current one */
		tp_rec_t_list *tmp  = (tp_rec_t_list *) Next();
		if (tmp != TP_NULL) {	/* still more contexts to search */
			return(tmp->FindContext(TCID));	/* return the result of that search */
		} else return((tp_rec_t *) NULL); /* if no more, then return NULL */
	} else return(Context);	/* found, then return it */
}

tp_rec_t *tp_rec_t_list::
AddContext(int32 TCID, int32 tpa_num, int32 TestHead) 
{
	TR_DEBUG4(TPA_CXT_INIT, BIT_10, 0, 
		"tp_rec_t_list::AddContext(TCID=%d, tpa_num=%d, TestHead=%d, cxt=%08x)", 
		TCID, tpa_num, TestHead, Context);
	tp_rec_t_list *tmp = (tp_rec_t_list *) Next();
	if (tmp != TP_NULL) { /* if not end of list */
		if ((tmp->Context)->TCID() > TCID) {
			tp_rec_t_list *NewNode = new tp_rec_t_list(TCID,tpa_num,TestHead);
			Append(NewNode);
			return(NewNode->Context);
		} else if ((tmp->Context)->TCID() != TCID) {
			return(tmp->AddContext(TCID, tpa_num, TestHead));
		} else {	/* already exists, return TP_NULL */
			return((tp_rec_t *) NULL);
		}
	} else {	/* just put it at the end */
		tp_rec_t_list *NewNode = new tp_rec_t_list(TCID,tpa_num,TestHead);
		Append(NewNode);
		return(NewNode->Context);
	}
}


void tp_rec_t_list::
DeleteContext(tp_rec_t *cxt_to_kill) 
{
	TR_DEBUG2(TPA_CXT_INIT, BIT_10, 0, 
		"tp_rec_t_list::DeleteContext(cxt=%08x, Context=%08x)",
		cxt_to_kill, Context);
	if (cxt_to_kill != (tp_rec_t *) NULL) { 
		delete cxt_to_kill;	/* just kill it */
	}
}
				
void tp_rec_t_list::
DeleteContext(int32 TCID) 
{ 	/* delete by the numbers */
	TR_DEBUG2(TPA_CXT_INIT, BIT_10, 0, 
		"tp_rec_t_list::DeleteContext(TCID=%d, Context=%08x)",
		TCID, Context);
	tp_rec_t *tmp = FindContext(TCID);	/* find the requested context */
	DeleteContext(tmp);
}

				
void tp_rec_t_list::
DeleteAllInId(int32 Id) 
{ 	/* delete by the operator tool numbers */
	TR_DEBUG2(TPA_CXT_INIT, BIT_10, 0, 
		"tp_rec_t_list::DeleteAllInId(ID=%d, Context=%08x)",
		Id, Context);
	if (Context != (tp_rec_t *) NULL) {
		
		if (((Context->TCID() >> 16) & 0xFF) == Id) {
			DeleteContext(Context);
		}
	}
	tp_rec_t_list *tmp  = (tp_rec_t_list *) Next();
	if (tmp != TP_NULL) { /* if not end of list */
		tmp->DeleteAllInId(Id);
	}
}

void tp_rec_t::
InitCompositeDps() {
	for (int ii = 0; ii < EV_DIM(CompositeDps); ii++)
		CompositeDps[ii] = 1;
}

void tp_rec_t::
InitCompositeCps() {
	for (int ii = 0; ii < EV_DIM(CompositeCps); ii++)
		CompositeCps[ii] = 1;
}

void tp_rec_t::
InitCompositePowerVI() {
	for (int ii = 0; ii < EV_DIM(CompositePowerVI); ii++)
		CompositePowerVI[ii] = 1;
}




void tp_rec_t::
CreateSSID()
{	/* create the stored state id array */
	stored_state_id = new ev_id(EV_SS_ID_INIT, EV_SS_ID_BLK);
}


PSeqBoardsPerSiteSegment *tp_rec_t::
GetPSeqBoards (int32 pseq_id, ev_SiteNumber site, int32 vseg_id, boolean lCreateIfNotFound) const
{
    PSeqBoardsPerSiteSegment *ReturnPtr = NULL;
    tp_rec_t *non_const_this = (tp_rec_t *) this;
    int NumRecords = PSeqBoardsSetups.LargestDefined () + 1;
    for (int index = 0; index < NumRecords; index++) {
	PSeqBoardsPerSiteSegment &PSeqBoards = (PSeqBoardsPerSiteSegment &)(non_const_this -> PSeqBoardsSetups[index]);
	if ((PSeqBoards.GetPSeqId ()     == pseq_id) &&
	    (PSeqBoards.GetSiteNumber () == site   ) &&
	    (PSeqBoards.GetVSegmentId () == vseg_id)) {
	    ReturnPtr = &PSeqBoards;
	    break;	// Record found, break out of for loop
	}
    }
    // No record for PSeqId, Site and VSegmentId (Create a new one, if asked)
    if ((ReturnPtr == NULL) && (lCreateIfNotFound == TRUE)) {
	PSeqBoardsPerSiteSegment &PSeqBoards = (PSeqBoardsPerSiteSegment &)(non_const_this -> PSeqBoardsSetups[NumRecords]);
	PSeqBoards.Init (pseq_id, site, vseg_id);
	ReturnPtr = &PSeqBoards;
    }
    return (ReturnPtr);
}

FailInfoSiteRecord *tp_rec_t::
GetFailInfoSiteRecord (ev_SiteNumber site, int32 VSegId, boolean CreateIfNotFound) const
{
    return (FailInfoDatas.GetFailInfoSiteRecord (site, VSegId, CreateIfNotFound));
}


EVP_ExecutionMode tp_rec_t::
GetVSegmentExecMode (int32 slice_id) const
{
    EVP_ExecutionMode ret_execmode = EVP_ExecuteNormal;
    if (slice_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	ret_execmode = GetDomainExecMode (GetSegmentContextId ());
    }
    else {
        auto it1 = VirtualSegmentExecModes.find(slice_id);
        if (it1 != VirtualSegmentExecModes.end())
            ret_execmode = it1 -> second;
    }
    return (ret_execmode);
}

void tp_rec_t::
SetVSegmentExecMode (int32 slice_id, EVP_ExecutionMode exec_mode)
{
    if (slice_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
	SetDomainExecMode (GetSegmentContextId (), exec_mode);
    }
    else if (slice_id >= 0) {
	VirtualSegmentExecModes[slice_id] = exec_mode;
    }
}

EVP_ExecutionMode tp_rec_t::
GetDomainExecMode (int32 domain_id) const
{
    EVP_ExecutionMode return_value = EVP_ExecuteNormal;	// Default to EVP_ExecuteNormal
    if (domain_id < 0) {
	// domain_id < 0, would mean Context is not set.
	// So instead of returning EVP_ExecuteNormal, return DomainExecModes[0]
	// Note : Valid domain_id start at 1.
	domain_id = 0;
    }
    if ((domain_id >= 0) && (domain_id < DomainExecModes.GetSize ())) {
	return_value = ((EVP_ExecutionMode)(DomainExecModes[domain_id]));
    }
    return (return_value);
}

void tp_rec_t::
SetDomainExecMode (int32 domain_id, EVP_ExecutionMode DomainExecMode)
{
    if (domain_id < 0) {
	// domain_id < 0, would mean Context is not set.
	// So instead of not doing anything, save it at DomainExecModes[0]
	// Note : Valid domain_id start at 1.
	domain_id = 0;
    }
    if (domain_id >= 0) {
	DomainExecModes[domain_id] = DomainExecMode;
    }
}

void tp_rec_t:: 
AddContextPid (int Pid) 
{
    if(GlobalAllocator::IsContextPidCacheEnabled()) {
	if (PidArray.FindValue(Pid) == -1) {
	    PidArray[PidArray.FindEmpty()] = Pid;
	}
    }
}

void tp_rec_t::
AddContextContigPid (int ContigPid)
{
    if(GlobalAllocator::IsContextPidCacheEnabled()) {
	if(ContigPidArray.FindValue(ContigPid) == -1) {
	    ContigPidArray[ContigPidArray.FindEmpty()] = ContigPid;
	}
    }
}

void tp_rec_t::
RemoveContextPid(int Pid)
{
    int index = PidArray.FindValue(Pid);
    if(index != -1) {
	PidArray.Zap(index);
    }
}

void tp_rec_t::
RemoveContextContigPid (int ContigPid)
{
    int index = ContigPidArray.FindValue(ContigPid);
    if(index != -1) {
	ContigPidArray.Zap(index);
    }
}


void tp_rec_t::
SetAttenuatorRlyOnFlag (int channel, int value, boolean doSS)
{
    if (channel < MAX_TESTER_PINS) {
	IsAttenuatorRlyOn[channel] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    // 32_to_64_porting
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t> (&IsAttenuatorRlyOn[channel]), value);
	}
    }
}

int32 tp_rec_t::
GetAttenuatorRlyOnFlag (int channel)
{
    if (channel < MAX_TESTER_PINS)
	return IsAttenuatorRlyOn[channel];
    else
	return 0;
}
		
/********** Utilities functions used to access the context by C functions ******/


int32 evCxt_TestHead()
{
        return(cxt->TestHead());
}

int32 *evCxt_PmuConfig()
{
	return(cxt->pmu_config);
}


/* ***************************************************************************** */


void evCxt_GetFirstinstalledChannel(int first_tch)
{
  cxt->first_installed_channel  = first_tch ;
  for ( int ii =0; ii < ev_MaxSegment; ii++) {
      cxt->SegmentMasterPin[ii] = cxt->first_installed_channel;
  }
}
