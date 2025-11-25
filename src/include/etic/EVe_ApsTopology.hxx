//
// Author: Gerald Chan
// Module: EVe_ApsTopology.hxx
// Created: June 1998
// Description: This is an internal etic used by the system software for loading                         
//              up the scambler RAM on hardware with the APG option.
//

#include <etic/BaseEtic.hxx>


#define APS_SCRAMBLER_RAM_SIZE 4096
#define APS_SCRAMBLER_RAM_BANK 2

#if TPA
class evW_TS_APS_ReloadRec;
class evW_TS_APS_Reload;
#endif

/*****************************************************************************
			EVe_ApsTopology
	This is an internal etic used by the system software for loading
	up the scambler RAM on hardware with the APG option.
 ****************************************************************************/
class EVe_ApsTopology : public EVe_BaseEtic {
    public:
	enum TC_TPA_SyncFlag {
		CLEAR,
		READY,
		DONE
	};
	EVe_ApsTopology (int32 reload_id, int32 mode, int *x_addresses, int x_bus_depth,  
				int *y_addresses, int y_bus_depth, 
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file = __FILE__, unsigned32 line_num = __LINE__);
#if !TPA


#endif
	
    private:
	int32 		reload_id;		//Reload id, this will be checked against the existing
						//reload ids that occupy the banks of the scrambler RAMs.
	int32 		loader_mode;		//Whether to generate/regenerate/delete stored state ids.
	int32 		buffer[APS_SCRAMBLER_RAM_SIZE];
						//Content for the scrambler RAM.
	int32		buffer_depth;
	int32		*x_address_ptr;		
	int32 		x_bus_depth;		//Depth of the content up to 64K deep.
	int32		*y_address_ptr;		
	int32 		y_bus_depth;		//Depth of the content up to 64K deep.
	int32		current_depth;
	TC_TPA_SyncFlag TCSyncFlag;
	TC_TPA_SyncFlag TPASyncFlag;
#if TPA
	void Load (evW_TS_APS_Reload *);
	boolean LoadBank (evW_TS_APS_ReloadRec *);
	void LoadScramblerRam (evW_TS_APS_ReloadRec *);
#endif
	ETIC_DECLARATIONS (EVe_ApsTopology);
};


#if !TPA



#endif
