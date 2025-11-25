#ifndef DPRO_GLUE_HXX
#define DPRO_GLUE_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Functional Stub interface for dealing with TMS specific
//               functionality in TMS inspecific code.
//  History:     
//    06/22/99 EvB Created
//
//**************************************************************************

#include "DPROPattern.hxx"
#include "DPROSetup.hxx"

#include <tms/TMSGlue.hxx>
#include <tms/TMSContext.hxx>
#include <tms/TMSModule.hxx>

#ifdef TMS
// This class holds TMS specific Context information
class evTMSContextExt {
	friend void TMSContextSwitchCallback(evTMSContext&);
	private:
		DPROSetupCache        setup_cache;       // The whole cache table
		DPROSetupCacheTable  *current_setup;     // The current setup table
		char                  error_word[2048];  // Error word for???
	public:
		evTMSContextExt();
		~evTMSContextExt();

		inline DPROSetupCache& SetupCache(void) { return setup_cache; }
		inline DPROSetupCacheTable* SetupTable(void) { return current_setup; }
};

// This class holds TMS specific Module information
class evTMSModuleExt {
	friend void TMSModuleSwitchCallback(evTMSModule&);
	private:
		int                setup_reload_id;   // Reload handle of the associated setup
		dpro_cpm_table_st *lowlevel_table;   // Lowlevel tables for downloads
	public:
		evTMSModuleExt();
		~evTMSModuleExt();

		inline int SetupReloadID(void) { return setup_reload_id; }
		inline void SetSetupReloadID(int id) { setup_reload_id = id; }

		void BuildLowlevelTables(void);
		
		void RemoveLowlevelTables(void);
		void RemoveAllLowlevelTables(void);

		void DumpLowlevelTables(void);
		void DumpAllLowlevelTables(void);
};
#endif

#endif /* TMS_GLUE_HXX */

