// History:
//    04-08-97  RST  Added AutoProfiler.
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

#include <etic/EVe_ApsTopology.hxx>
#include <MemoryDescriptor.hxx>

ETIC_DEFINITIONS (EVe_ApsTopology);

#if !defined(TPA)
#if !defined(PATTERN_LOAD_H)
#endif
#else
#if !defined(STORED_STATE_HXX__)
#endif
#if !defined(TPA_CONTEXT_H)
#endif
#if !defined(TPA_TEST_CONTEXT_H)
#endif
#if !defined(TPA_BUS_H)
#endif

enum evW_bus_type {
	evW_primary_address,
	evW_secondary_address,
	evW_last_bus_type
};
 
struct evW_cached_topology {
	int32   reload_id;
	boolean reload_needed;
	int32	test_head;
};
 
/*
 * Snap shot of the current resource usages.
 * The old reload id was registered and will be compared with
 * the new reload id from any subsequent loading and execution
 * request. This is used to determine if reloading of resource 
 * is needed. If reload is needed, we want to be stealing bank
 * from the other test head. This is due to the fact that only
 * one test program on one test head is active at any one time, 
 * and this strategy will limit the reloading hit on the current 
 * active test program.
 */
/* "test_head" field is not utilized currently */
static evW_cached_topology evW_generator[APS_SCRAMBLER_RAM_BANK] = {
	{-1, TRUE, -1}, {-1, TRUE, -1}
};
 
/*
 * A scheme to pick which bank to release if
 * resource reuse is necessary.
 */
static int evW_bank_to_release = 0;

void EVMD_TopoReinstateBank (int32 bank);
void EVMD_TopoReloadBank (int32 reload_id, int32 bank);
#if NEEDS_MOVED_TO_XS_DRIVER
void EVMD_TopoResetReloadInfo (int32 reload_id = -1);
boolean EVMD_TopoNeedReloading (int32 reload_id, int32 bank = -1);
int32 EVMD_TopoNextAvailableBank ();
#endif // NEEDS_MOVED_TO_XS_DRIVER
#endif

#if !defined(TPA)






#else

/*****************************************************************************
			EVMD_TopoReinstateBank
	Make bank the active bank for either the X or Y address bus.
	A read modify write is performed for preserving the bank selection
	of the other address bus.
 ****************************************************************************/
void
EVMD_TopoReinstateBank (int32)
{
   Region_Timer rt( "EVMD_TopoReinstateBank", __FILE__, __LINE__, 0 );
}

/*****************************************************************************
			EVMD_TopoReloadBank
	Set a flag to signify that reloading of the scrambler RAM is 
	necessary for the given bank.
 ****************************************************************************/
void 
EVMD_TopoReloadBank (int32 reload_id, int32 bank)
{
   Region_Timer rt( "EVMD_TopoReloadBank", __FILE__, __LINE__, 0 );
	evW_generator[bank].reload_id = reload_id;
	evW_generator[bank].reload_needed = TRUE;

	EVMD_TopoReinstateBank (bank);
}
#if NEEDS_MOVED_TO_XS_DRIVER
/*****************************************************************************
			EVMD_TopoResetReloadInfo
	Signify that loading is completed.
 ****************************************************************************/
void 
EVMD_TopoResetReloadInfo (int32 reload_id)
{
   Region_Timer rt( "EVMD_TopoResetReloadInfo", __FILE__, __LINE__, 0 );
	if (reload_id != -1) {
		for (int l_bank = 0; l_bank < APS_SCRAMBLER_RAM_BANK; l_bank++) {
			if (evW_generator[l_bank].reload_id == reload_id) {
				evW_generator[l_bank].reload_needed = FALSE;
				break;
			}
		}
	} else {
		evW_generator[evW_bank_to_release].reload_needed = FALSE;
	}
	evW_bank_to_release++;
	evW_bank_to_release = evW_bank_to_release % APS_SCRAMBLER_RAM_BANK;
}

/*****************************************************************************
			EVMD_TopoNeedReloading
	Check whether realoding is need for a certain resource.
 ****************************************************************************/
boolean
EVMD_TopoNeedReloading (int32 reload_id, int32 bank)
{
   Region_Timer rt( "EVMD_TopoNeedReloading", __FILE__, __LINE__, 0 );
	if (bank != -1) {
		return (boolean) (evW_generator[bank].reload_id != reload_id);
	}

	for (int l_bank = 0; l_bank < APS_SCRAMBLER_RAM_BANK; l_bank++) {
		if (evW_generator[l_bank].reload_id == reload_id) {
			return evW_generator[l_bank].reload_needed;
		}
	}
	return TRUE;
}

/*****************************************************************************
			EVMD_TopoNextAvailableBank
 ****************************************************************************/
int32
EVMD_TopoNextAvailableBank ()
{
   Region_Timer rt( "EVMD_TopoNextAvailableBank", __FILE__, __LINE__, 0 );
	return evW_bank_to_release;
}
#endif // NEEDS_MOVED_TO_XS_DRIVER
#endif

/*****************************************************************************
			EVe_ApsTopology::EVe_ApsTopology
	This is an internal etic used by the system software for loading
	up the scambler RAM on hardware with the APG option.
 ****************************************************************************/
#if !TPA
EVe_ApsTopology::EVe_ApsTopology (int32 rid, 
					int32 mode, 
                                	int *x_addrs, 
					int x_size, 
                                	int *y_addrs, 
					int y_size, 
					const ev_MinorId& minor_id, 
					const char *source_file, 
					unsigned32 line_num)
		: EVe_BaseEtic (TPA_EticId, LocalEticName, source_file, line_num, minor_id),
		reload_id (rid), loader_mode (mode), buffer_depth (0),
		x_address_ptr (x_addrs), x_bus_depth (x_size),
		y_address_ptr (y_addrs), y_bus_depth (y_size),
		TCSyncFlag (EVe_ApsTopology::CLEAR),
		TPASyncFlag (EVe_ApsTopology::CLEAR)
{
	SetStatusBits (EVe_BaseEtic::InternalEtic);

	int bus_depth = (x_bus_depth > y_bus_depth) ? x_bus_depth : y_bus_depth;
	current_depth = (bus_depth > APS_SCRAMBLER_RAM_SIZE) ? APS_SCRAMBLER_RAM_SIZE : bus_depth;

	if ((x_address_ptr != NULL) || (y_address_ptr != NULL)) {
		for (buffer_depth = 0; buffer_depth < current_depth; buffer_depth++) {
			int x_data = (buffer_depth < x_bus_depth) ? x_address_ptr[buffer_depth] : 0;
			int y_data = ((buffer_depth < y_bus_depth) ? y_address_ptr[buffer_depth] : 0) 
						<< EVMD_MAX_ADDRESS_BIT;
			buffer[buffer_depth] = x_data | y_data;
		}
	}

	COPY_ETIC_DATA (EVe_ApsTopology);
}
#endif

/* ***************************************************************************** */

#if defined(TPA)

/*****************************************************************************
			EVe_ApsTopology::Execute
	If mode is EVw_WLM_EXECUTE, just execute from the ssids if the bank
	location was reused.
	If mode is EVw_WLM_DELETE, clear out the ssids.
	Otherwise, load from the new data and create ssids if mode is 
	EVw_WLM_GEN_REC.
 ****************************************************************************/
void EVe_ApsTopology::
Execute ()
{
   Region_Timer rt( "EVe_ApsTopology::Execute", __FILE__, __LINE__, this );
	TR_DEBUG1 (APG_SELECT, BIT_4, 0,
		"Aps Topo. Execute with loader mode %d", loader_mode & EVw_WLM_MODE_MASK);
	evW_TS_APS_Reload *IdRec = (evW_TS_APS_Reload *) evW_APS_ReloadId::GetIdRec (reload_id);
	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "Aps Topo. Execute <ReloadId, IdRec> = <%d, %x>", reload_id, IdRec);
	switch (loader_mode & EVw_WLM_MODE_MASK) {
	   case EVw_WLM_EXECUTE:
	   	{
	   	Region_Timer rt1( "EVe_ApsTopology::Execute -- EVw_WLM_EXECUTE",
				__FILE__, __LINE__, this );
                        /*
                         * In case of reloading from stored state, if the data had not changed,
                         * we need only to reinstate the active bank.
                         */
			if ((IdRec != NULL) && (IdRec -> GetRec () != NULL) && LoadBank (IdRec -> GetRec ())) {
				IdRec -> Execute ();
			}
	   	}
	   	break;
	   case EVw_WLM_DELETE:
	   	{
	   	Region_Timer rt1( "EVe_ApsTopology::Execute -- EVw_WLM_DELETE",
				__FILE__, __LINE__, this );
			if (IdRec != NULL)
				IdRec -> Reset ();
	   	}
	   	break;
	   case EVw_WLM_RELOAD:
	   case EVw_WLM_GEN_REC:
	   	{
	   	Region_Timer rt1( "EVe_ApsTopology::Execute -- EVw_WLM_RELOAD "
				"& EVw_WLM_GEN_REC", __FILE__, __LINE__, this );
			if (IdRec != NULL)
				Load (IdRec);
	   	}
	   	break;
	   default:
	   	break;
	}
}

/*****************************************************************************
			EVe_ApsTopology::Load
	Select bank and load the scrambler ram.
 ****************************************************************************/
void EVe_ApsTopology::
Load (evW_TS_APS_Reload *IdRec)
{
   Region_Timer rt( "EVe_ApsTopology::Load", __FILE__, __LINE__, this );
	tr_assert (IdRec != NULL);
	evW_TS_APS_ReloadRec *Rec = IdRec -> GetRec ();
	EVw_WID_LDR_MODES lmode = EVw_WID_LDR_MODES (loader_mode & EVw_WLM_MODE_MASK);
 
	if ((Rec == NULL) && (lmode == EVw_WLM_GEN_REC)) {
		Rec = new evW_TS_APS_ReloadRec ();
		tr_assert (Rec != NULL);
		IdRec -> SetRec (Rec);
	}

	/*
	 * The logic here is to always load the scramber ram even for EVw_WLM_RELOAD.
	 * Since this condition means that the users want to force a reloading of the
	 * scrambler ram even though nothing had changed, or they might have hand written
	 * the value of some location of the scrambler ram via the hardware tool, and now
	 * they want to reload with their original data.
	 */
	(void) LoadBank (Rec);
	LoadScramblerRam (Rec);
}

/*****************************************************************************
			EVe_ApsTopology::LoadBank
	If mode is EVw_WLM_GEN_REC, generate a new record and select the
	next available bank.
	Otherwise, if mode is EVw_WLM_RELOAD, check if the bank was reused.
	If bank was reused, pick the next available bank.
 ****************************************************************************/
static int32
EVMD_AddNewBank (evW_TS_APS_ReloadRec *Rec, int32 reload_id)
{ 
	int dummy_addr_type = 0; //not currently used.
	if (Rec -> IsBankDone () == FALSE) {
		Rec -> AddId (EVw_TOPOLOGY_BANK_NUMBER, 
					dummy_addr_type, reload_id, evW_bank_to_release);
		EVMD_TopoReloadBank (reload_id, evW_bank_to_release);
		return (Rec -> GetNumIds () - 1);
	}
	return -1;
}

boolean EVe_ApsTopology::
LoadBank (evW_TS_APS_ReloadRec *Rec)
{
   Region_Timer rt( "EVe_ApsTopology::LoadBank", __FILE__, __LINE__, this );
	EVw_WID_LDR_MODES lmode = EVw_WID_LDR_MODES (loader_mode & EVw_WLM_MODE_MASK);
	int32 new_id = -1;
	/*
	 * Make a new bank selection for the first time.
	 */
	if (lmode == EVw_WLM_GEN_REC) {
		new_id = EVMD_AddNewBank (Rec, reload_id);
	}

	/*
	 * Reload mode or execute from stored state mode. 
	 * Retrieve the old bank selection. Check if that
	 * spot is now occupied by a different data set. If so, make a 
	 * new bank selection and mark that newly selected spot as 
	 * needing reload.
	 */
	if (new_id == -1) {
		evW_TS_APS_SSIdData *ids = Rec -> GetIds ();
		int32 num_ids = Rec -> GetNumIds ();
		for (new_id = 0; new_id < num_ids; new_id++) {
			if ((ids[new_id].Type == EVw_TOPOLOGY_BANK_NUMBER) && 
			    (ids[new_id].ReloadId == reload_id)) {
				break;
			}
		}
		if (new_id < num_ids) {
			int32 old_bank = ids[new_id].DataId;
			if (evW_generator[old_bank].reload_id != reload_id) {
				/*
				 * Select a new bank since the old one is now occupied by a new set of data.
				 */
				ids[new_id].DataId = evW_bank_to_release;
				EVMD_TopoReloadBank (reload_id, evW_bank_to_release);
			} else {
				EVMD_TopoReloadBank (reload_id, old_bank);
				/*
				 * In case of reloading from stored state, if the data had not changed,
				 * we need only to reinstate the active bank.
				 */
				if (lmode == EVw_WLM_EXECUTE) {
					evW_generator[old_bank].reload_needed = FALSE;
					return FALSE;
				}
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
	return TRUE;
}

/*****************************************************************************
			EVe_ApsTopology::LoadScramblerRam
	If mode is EVw_WLM_GEN_REC, create ssid and start loading the scrambler
	ram, with the assumption that the bank selection was made.
	If mode is EVw_WLM_RELOAD, reload the scrambler ram from the new data.
 ****************************************************************************/
void EVe_ApsTopology::
LoadScramblerRam (evW_TS_APS_ReloadRec *)
{
   Region_Timer rt( "EVe_ApsTopology::LoadScramblerRam", __FILE__, __LINE__, this );
	/*
	 * Set the pointer to the scrambler RAM. Assuming that a bank selection
	 * was made.
	 */
}

#endif
