#ifndef TMSMODULE_HXX
#define TMSMODULE_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Includes and definitions for TMS Modules (based on TMSContext)
//  History:     
//    06/29/99 EvB Created
//
//**************************************************************************

#include <tr_typedefs.h>
#include <stddef.h>
#include <tms/DLList.hxx>
#include <tms/TMSGlue.hxx>

#include <evPin.hxx>
#include <evPinMap.hxx>
#include <pin_group.h>

class evTMSModule;
class evGlobalTMSModule;

class evTMSModule {
// Friend Section
		friend class evGlobalTMSModule;

// Data Section
	private:
        int              site_number;    // Site number this applies to
		char            *module_name;    // Name of the module
		evTMSModuleExt  *module_ext;     // Context Extension

// Private Function Section
	private:
		// Member functions (shouldn't be able to be set external to the class)

// Public Interface
	public:
		// Constructor: clear out values (this is useless unless you're evGlobalTMSContext)
		evTMSModule(void);

		// Destructor: remove ourself 
		~evTMSModule(void);

		void SetSiteNumber(int site_num);
		void SetModuleName(char *name);

		int GetSiteNumber(void);
		char *GetModuleName(void);

		void ZapModule(void);

		evTMSModuleExt& ModuleExtension(void);
};


// This is a slight misnomer, this is in fact only global to a context
class evGlobalTMSModule {
// Data Section
	private:
		static evTMSModule   null_module;
		evTMSModule        **module_list;
		int                  list_len;
		evTMSModule         *module;

		// Invalidate the copy constructor
		evGlobalTMSModule(evGlobalTMSModule&);

// Public Interface
	public:
		// Constructor: Make a NULL context list
		evGlobalTMSModule();

		// Destructor: Nuke the whole context list
		~evGlobalTMSModule();

		// Return the current context
		evTMSModule *Module();

		// Test for NULL context
		int NullModule();

		// Find a context in our list based on it's reload id
		evTMSModule *FindModule(int reload_id);

		// Set the context (only allow setting by reload id  so that we don't run the
		//   risk of getting foreign evTMSModules's)
		evTMSModule *SetModule(int reload_id);

		// Create a new module (after this, the module should be configured
		//   and then set)
		evTMSModule *NewModule(int reload_id);

		// Remove the Module
		void DeleteModule(int reload_id);

		// Interface for the module
		void SetSiteNumber(int site_num) { module->SetSiteNumber(site_num); }
		void SetModuleName(char *name) { module->SetModuleName(name); }

		int GetSiteNumber(void) { return module->GetSiteNumber(); }
		char *GetModuleName(void) { return module->GetModuleName(); }

		void ZapModule(void) { module->ZapModule(); }

		evTMSModuleExt& ModuleExtension(void) { return module->ModuleExtension(); }

		//get max index of reloadID
		int GetMaxReloadIDIndex(void) { return list_len; }

};

#endif /* TMSMODULE_HXX */
