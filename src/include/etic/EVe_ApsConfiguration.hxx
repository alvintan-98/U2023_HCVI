//
// Author: Gerald Chan
// Module: EVe_ApsConfiguration.hxx
// Created: June 1998
// Description: This is an internal etic for loading up the pin assignment cross bar 
//              matrix for APG options.
//              
//

#include <etic/BaseEtic.hxx>


#define APS_NUM_MATRIX_CONFIG_BANKS     1


#if TPA
#include <Vx6_MemoryDescriptor.hxx>
#endif


/**********************************************************************
			EVe_ApsConfiguration
	This is an internal etic for loading up the cross bar matrix.
 *********************************************************************/
class EVe_ApsConfiguration : public EVe_BaseEtic {
    public:
	EVe_ApsConfiguration (int32 reload_id, int32 mode, int32 x_bus_size, int32 total_data_size,
			        int aps_array_size_arg, int *aps_pin_num_arg, int *aps_terms_arg, 
				int *aps_lookup_arg, int32 fail_pin, int32 fpgid, int32 memid,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file = __FILE__, unsigned32 line_num = __LINE__);

    private:
	int32	reload_id;		//Reload id, this will be checked against the existing
					//reload ids that occupy the banks of the scrambler RAMs.
	int32	loader_mode;		//Whether to generate/delete/execute stored state ids.
  	int 	aps_array_size;		//This is the number of entries in each of the aps arrays.
  					//This is filled in ExecPrep.
  	int	aps_pin_num[EV_MAX_POSSIBLE_TESTER_PINS];
  					//This holds which pin the aps terms and lookup are for.
					//This is filled in ExecPrep.
  	unsigned32 aps_terms[EV_MAX_POSSIBLE_TESTER_PINS];
  					//This holds the aps terms for each pin that is used.
					//This is filled in ExecPrep.
  	unsigned32 aps_lookup[EV_MAX_POSSIBLE_TESTER_PINS];
  					//This holds the aps scramble lookup for each pin that is used.
					//This is filled in ExecPrep.
	int32 	x_bus_size;		//Number of bits for the X generator.
	int32 	data_size;		//Total number of bits for D and E generators.
	int32	FailPin;
	int32	FLMPgid;
	int32 	MemId;

#if TPA
	void Load (evW_TS_APS_Reload *IdRec);
	void LoadBank (evW_TS_APS_ReloadRec *Rec);
	void LoadCrossBar (evW_TS_APS_ReloadRec *Rec);
	void LoadApsToPinAssignment (evW_TS_APS_ReloadRec *Rec);
	void LoadPinsToFLM ();
#endif
	ETIC_DECLARATIONS (EVe_ApsConfiguration);
};
