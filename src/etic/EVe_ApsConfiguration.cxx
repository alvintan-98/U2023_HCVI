// History:
//    04-08-97  RST  Added AutoProfiler.
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

#include <etic/EVe_ApsConfiguration.hxx>

ETIC_DEFINITIONS (EVe_ApsConfiguration);

#if TPA

#ifndef STORED_STATE_HXX__
#endif
#ifndef TPA_CONTEXT_H
#endif
#ifndef TPA_TEST_CONTEXT_H
#endif



/*
 * Snap shot of the current resource usages.
 * The old reload id was registered and will be compared with
 * the new reload id from any subsequent loading and execution
 * request, to determine if reloading of resource is needed.
 */
/* "test_head" field not utilized currently */
struct evW_cached_configuration {
	int32   reload_id;
	boolean reload_needed;
	int32	test_head;
};
static evW_cached_configuration cached_config[APS_NUM_MATRIX_CONFIG_BANKS] = {
	{-1, TRUE, -1}
};
static int32 bank_to_release = 0;
void EVMD_ConfigResetReloadInfo (int32 reload_id = -1);

/*****************************************************************************
			EVMD_ConfigReinstateBank
	Select bank.
 ****************************************************************************/
void
EVMD_ConfigReinstateBank (int32 )
{
   Region_Timer rt( "EVMD_ConfigReinstateBank", __FILE__, __LINE__, 0 );
}

/*****************************************************************************
			EVMD_ConfigReloadBank
	Mark the bank as needing reloading, and state the bank number in
	the appropiate registers.
 ****************************************************************************/
void
EVMD_ConfigReloadBank (int32 reload_id, int32 bank)
{
   Region_Timer rt( "EVMD_ConfigReloadBank", __FILE__, __LINE__, 0 );
	cached_config[bank].reload_id = reload_id;
	cached_config[bank].reload_needed = TRUE;

	EVMD_ConfigReinstateBank (bank);
}

/*****************************************************************************
			EVMD_ConfigResetReloadInfo
	State that further reloading on the same resource by the same
	reload id is not necessary. And start the hardware programming of
	the cross bar matrix.
 ****************************************************************************/
void
EVMD_ConfigResetReloadInfo (int32 reload_id)
{
   Region_Timer rt( "EVMD_ConfigResetReloadInfo", __FILE__, __LINE__, 0 );
	if (reload_id != -1) {
		for (int l_bank = 0; l_bank < APS_NUM_MATRIX_CONFIG_BANKS; l_bank++) {
			if (cached_config[l_bank].reload_id == reload_id) {
				cached_config[l_bank].reload_needed = FALSE;
				break;
			}
		}
	} else {
		cached_config[bank_to_release].reload_needed = FALSE;
		bank_to_release++;
		bank_to_release = bank_to_release % APS_NUM_MATRIX_CONFIG_BANKS;
	}
}

#endif

/* ***************************************************************************** */

/*****************************************************************************
			EVe_ApsConfiguration::EVe_ApsConfiguration
	This is an internal etic for loading up the cross bar matrix for 
	selecting any one of the 64 APG signals into any bit of the 52 bit 
	serial shifter inputs for hardware with the APG option.
 ****************************************************************************/
#if !TPA
EVe_ApsConfiguration::EVe_ApsConfiguration (int32 rid, 
						int32 mode,
						int32 x_bus,
						int32 total_data_size,
					    	int aps_array_size_arg,
					    	int *aps_pin_num_arg,
					    	int *aps_terms_arg,
					    	int *aps_lookup_arg,
						int32 fail_pin,
						int32 flm_pgid,
						int32 mem_id,
						const ev_MinorId& minor_id, 
						const char * source_file, 
						unsigned32 line_num)
		: EVe_BaseEtic (TPA_EticId, LocalEticName, source_file, line_num, minor_id),
		reload_id (rid), loader_mode (mode), x_bus_size (x_bus), data_size (total_data_size),
		aps_array_size (aps_array_size_arg), FailPin (fail_pin), FLMPgid (flm_pgid), MemId (mem_id)
{
	SetStatusBits (EVe_BaseEtic::InternalEtic);

	aps_array_size = aps_array_size_arg;
	for(int index=0; index<aps_array_size; index++) {
	  aps_pin_num[index] = aps_pin_num_arg[index];
	  aps_terms[index] = aps_terms_arg[index];
	  aps_lookup[index] = aps_lookup_arg[index];
	}
     
	COPY_ETIC_DATA (EVe_ApsConfiguration);
}
#endif

#if TPA

/*****************************************************************************
			EVe_ApsConfiguration::Execute
	If mode is EVw_WLM_EXECUTE, just execute from the ssids if the bank
	location was reused.
	If mode is EVw_WLM_DELETE, clear out the ssids.
	Otherwise, load from the new data and create ssids if mode is
	EVw_WLM_GEN_REC.
 ****************************************************************************/
void EVe_ApsConfiguration::
Execute ()
{
   Region_Timer rt( "EVe_ApsConfiguration::Execute", __FILE__, __LINE__, this );
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
		"Aps Config. Execute with loader mode %d", loader_mode & EVw_WLM_MODE_MASK);
	evW_TS_APS_Reload *IdRec = (evW_TS_APS_Reload *) evW_APS_ReloadId::GetIdRec (reload_id);
        TR_DEBUG2 (APG_SELECT, BIT_4, 0, "Aps Config. Execute <ReloadId, IdRec> = <%d, %x>", reload_id, IdRec);
	switch (loader_mode & EVw_WLM_MODE_MASK) {
		case EVw_WLM_EXECUTE:
			{
				Region_Timer rt1( "EVe_ApsConfiguration::Execute -- "
					"EVw_WLM_EXECUTE", __FILE__, __LINE__, this );
				/*
				 * Reloading from stored states always forces the data bank to the same bank.
				 * This is because bank selection is embedded within the stored states.
				 */
				if (IdRec != NULL) {
					IdRec -> Execute ();
				}
			}
	   		break;
		case EVw_WLM_DELETE:
			{
				Region_Timer rt1( "EVe_ApsConfiguration::Execute -- "
					"EVw_WLM_DELETE", __FILE__, __LINE__, this );
				if (IdRec != NULL)
					IdRec -> Reset ();
			}
			break;
		case EVw_WLM_RELOAD:
		case EVw_WLM_GEN_REC:
			{
				Region_Timer rt1( "EVe_ApsConfiguration::Execute -- "
					"EVw_WLM_RELOAD & EVw_WLM_GEN_REC", __FILE__, __LINE__, this );
				if (IdRec != NULL)
					Load (IdRec);
			}
			break;
		default:
			break;
	}
}

/* ***************************************************************************** */

void EVe_ApsConfiguration::
LoadPinsToFLM ()
{

    if ((MemId >= 0) && (data_size > 0)) {
	(void) cxt -> FLMCache[MemId];
	EV_VX6_FLMCache **Arr = (EV_VX6_FLMCache **) cxt -> FLMCache.GetArray ();
	if (Arr[MemId] == NULL)
	    Arr[MemId] = new EV_VX6_FLMCache (MemId);
	Arr[MemId] -> GenCache (FLMPgid, data_size, FailPin);

	// RegCap FLMY
	(void) cxt -> RegCapFLMCache[MemId];
	EV_REGCAP_FLMCache **RArr = (EV_REGCAP_FLMCache **) cxt -> RegCapFLMCache.GetArray ();
	if (RArr[MemId] == NULL) {
	  RArr[MemId] = new EV_REGCAP_FLMCache (MemId);
	}
	// Want to make sure call to GenCache fails at compile time until I know
	// what the args for EV_REGCAP_FLMCache:GenCache() are
	int dummy = 0;
	RArr[MemId] -> GenCache (FLMPgid, data_size);
	
	// MTO FLMY
	(void) cxt -> MTOFLMCache[MemId];
	EV_MTO_FLMCache **MArr = (EV_MTO_FLMCache **) cxt -> MTOFLMCache.GetArray ();
	if (MArr[MemId] == NULL) {
	  MArr[MemId] = new EV_MTO_FLMCache (MemId);
	}
	MArr[MemId] -> GenCache (FLMPgid, data_size);


    }
}

/*****************************************************************************
			EVe_ApsConfiguration::Load
	Select bank and load the cross bar matrix configuration.
 ****************************************************************************/
void EVe_ApsConfiguration::
Load (evW_TS_APS_Reload *IdRec)
{
   Region_Timer rt( "EVe_ApsConfiguration::Load", __FILE__, __LINE__, this );
	tr_assert (IdRec != NULL);
	evW_TS_APS_ReloadRec *Rec = IdRec -> GetRec ();
	EVw_WID_LDR_MODES lmode = EVw_WID_LDR_MODES (loader_mode & EVw_WLM_MODE_MASK);
 
	TR_DEBUG1(APG_SELECT, BIT_4, 0, "Aps Config. loader mode %d", lmode);
	if ((Rec == NULL) && (lmode == EVw_WLM_GEN_REC)) {
		Rec = new evW_TS_APS_ReloadRec ();
		tr_assert (Rec != NULL);
		IdRec -> SetRec (Rec);
	}

	LoadBank (Rec);
	LoadCrossBar (Rec);
	LoadApsToPinAssignment (Rec);
	LoadPinsToFLM ();
	EVMD_ConfigResetReloadInfo ();
}

/*****************************************************************************
			EVe_ApsConfiguration::LoadBank
	If mode is EVw_WLM_GEN_REC, generate a new record and select the
	next available bank.
	Otherwise, if mode is EVw_WLM_RELOAD, check if the bank was reused.
	If bank was reused, pick the next available bank.
 ****************************************************************************/

static int32
EVMD_AddNewBank (evW_TS_APS_ReloadRec *Rec, int32 RId)
{
	if (Rec -> IsBankDone () == FALSE) {
		(void) Rec -> AddId (EVw_MATRIX_CONFIG_BANK_NUMBER, 0, RId, bank_to_release);
		EVMD_ConfigReloadBank (RId, bank_to_release);
		return (Rec -> GetNumIds () - 1);
	}
	return -1;
}

void EVe_ApsConfiguration::
LoadBank (evW_TS_APS_ReloadRec *Rec)
{
   Region_Timer rt( "EVe_ApsConfiguration::LoadBank", __FILE__, __LINE__, this );
	EVw_WID_LDR_MODES lmode = EVw_WID_LDR_MODES (loader_mode & EVw_WLM_MODE_MASK);
	int32 new_id = -1;
	/*
	 * Make a new bank selection for the first time.
	 */
	if (lmode == EVw_WLM_GEN_REC) {
		new_id = EVMD_AddNewBank (Rec, reload_id);
	}
 
	/*
	 * Reload mode. Retrieve the old bank selection. Check if that
	 * spot is now occupied by a different data set. If so, make a
	 * new bank selection and mark that newly selected spot as
	 * needing reload.
	 */
	if (new_id == -1) {
		evW_TS_APS_SSIdData *ids = Rec -> GetIds ();
		int32 num_ids = Rec -> GetNumIds ();
		for (new_id = 0; new_id < num_ids; new_id++) {
			if ((ids[new_id].Type == EVw_MATRIX_CONFIG_BANK_NUMBER) && 
			    (ids[new_id].ReloadId == reload_id)) {
				break;
			}
		}
		if (new_id < num_ids) {
			int32 old_bank = ids[new_id].DataId;
			if (cached_config[old_bank].reload_id != reload_id) {
				ids[new_id].DataId = bank_to_release;
				EVMD_ConfigReloadBank (reload_id, ids[new_id].DataId);
			} else {
				EVMD_ConfigReloadBank (reload_id, old_bank);
			}
		} else {
			/*
		 	 * This condition should not have happened. This implies that
			 * we are doing a reload and yet no bank was selected ever.
			 * Select a bank and continue rather than asserting.
			 */
			(void) EVMD_AddNewBank (Rec, reload_id);
		}
	}
}

/*****************************************************************************
			EVe_ApsConfiguration::LoadCrossBar
 ****************************************************************************/


#define EVMD_OUTPUT_BIT_PER_APSET       32

void EVe_ApsConfiguration::
LoadCrossBar (evW_TS_APS_ReloadRec *)
{
   Region_Timer rt( "EVe_ApsConfiguration::LoadCrossBar", __FILE__,
		    __LINE__, this );
}

void EVe_ApsConfiguration::
LoadApsToPinAssignment (evW_TS_APS_ReloadRec *Rec)
{
        EVw_WID_LDR_MODES lmode = EVw_WID_LDR_MODES (loader_mode & EVw_WLM_MODE_MASK);
	int SSid = EV_SS_ID_INVALID;
	int set_active_sites = FALSE;
	ev_PackedSiteInfo cached_sites;
	ev_PackedSiteInfo loaded_sites;
	
	if (lmode == EVw_WLM_GEN_REC)
	  {
	    cached_sites = cxt->GetActiveSites();
	    loaded_sites  = cxt->GetLoadedSites();
	    if (cached_sites != loaded_sites)
	      {
		cxt->SetActiveSites(loaded_sites);
		set_active_sites = TRUE;
	      }
	    
	    SSid = evW_APS_ReloadId::SSCreate ();
	  }


	// Set BTSL for all pins to Z bit 15.
	// This is a default value so we can tell if BTSL was programmed after this.
	if (aps_array_size != 0) {
	  evReg.Write(CBALL, 0, 3);  // turn ALL PIN Write ON
	  evReg.Write(BTSL, 0, EV_DFLT_APG_BTSL);
	  evReg.Write(CBALL, 0, 2);  // turn ALL PIN Write OFF
	}

        for (int index=0; index<aps_array_size; index++) {
	  	unsigned output_mode = 0;
		switch (aps_terms[index] & (~0xF)) {
			default:
				break;
		}
		/*
		 * APS to channel assignment.
		 */
		
		EV_Pgid pgid(aps_pin_num[index]);
		TPAChannelIterator PinLoop(pgid, TRUE);
	  	int channel = -1;
		while ((channel = PinLoop.Next()) != TR_NULL_PIN) {
		  	// Iterate for Multi-site

			// Here's where we write the scrambler terms and the 
			// lookup table.
			TR_DEBUG4 (APG_SELECT, BIT4, 0, "index=%d channel=%d aps_terms=0x%08X aps_lookup=0x%08X", index, channel, aps_terms[index], aps_lookup[index]); 
			evReg.Write(BTSL, channel, aps_terms[index]);
			evReg.Write(APSCM, channel, aps_lookup[index]);
		}     
        }
	
        if (SSid != EV_SS_ID_INVALID) {
                evW_APS_ReloadId::SSClose ();
                (void) Rec -> AddId (EVw_APS_PIN_ASSIGN, 0, reload_id, SSid);
        }

	if (set_active_sites)
	  cxt->SetActiveSites(cached_sites);
}

#endif
