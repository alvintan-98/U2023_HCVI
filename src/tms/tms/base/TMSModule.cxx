//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Code for TMS Modules (based on TMSContext)
//  History:     
//    06/29/99 EvB Created
//
//**************************************************************************

#include <tms/TMSModule.hxx>

evTMSModule evGlobalTMSModule::null_module;
evGlobalTMSModule TMSModule;

// Constructor: Clear ourself
evTMSModule::
evTMSModule() : site_number(0), module_name(0) {
	// Create an extension, this is done with a pointer so it can be a late binding
	module_ext = TMSCreateModuleExt();
}

// Destructor: remove ourself 
evTMSModule::
~evTMSModule() {
	// Delete the extension
	TMSDeleteModuleExt(module_ext);

	// Delete the module name
	if( module_name )
		delete module_name;
}

// Public ways to access the data (Should be a similar interface in evGlobalTMSModule)
void evTMSModule::
SetSiteNumber(int site_num) {
	site_number = site_num;
}

void evTMSModule::
SetModuleName(char *name) {
	if( module_name )
		delete module_name;

	if( name ) {
		module_name = new char[ strlen(name) + 1 ];
		strcpy(module_name, name);
	} else {
		module_name = NULL;
	}
}

int evTMSModule::
GetSiteNumber(void) {
	return site_number;
}

char *evTMSModule::
GetModuleName(void) {
	return module_name;
}

void evTMSModule::
ZapModule(void) {
	// Delete the extension
	TMSDeleteModuleExt(module_ext);
	
	// Create an extension, this is done with a pointer so it can be a late binding
	module_ext = TMSCreateModuleExt();
}

evTMSModuleExt& evTMSModule::
ModuleExtension(void) {
	return *module_ext;
}

// Constructor: Make a NULL module list
evGlobalTMSModule::
evGlobalTMSModule() : module_list(NULL), list_len(0), module(&null_module) {
	
}

// Destructor: Nuke the whole module list
evGlobalTMSModule::
~evGlobalTMSModule() {
	// If we have a list, walk it deleting the modules and then delete the list
	if( module_list ) {
		for(int iter=0;iter<list_len;iter++) {
			if( module_list[iter] )
				delete module_list[iter];
		}

		delete module_list;
	}
}
// Return the current module
evTMSModule *evGlobalTMSModule::
Module() {
	return module == &null_module ? (evTMSModule*) NULL : module;
}


// Find a module in our list based on it's TCID
evTMSModule *evGlobalTMSModule::
FindModule(int reload_id) {
	// If the list len is lower, return NULL
	if( list_len <= reload_id )
		return (evTMSModule*) NULL;

	// Return the entry (may be NULL)
	return module_list[reload_id];
}

// Set the module (only allow setting by TCID so that we don't run the
//   risk of getting foreign evTMSModule's)
evTMSModule *evGlobalTMSModule::
SetModule(int reload_id) {
	// Find the Module from a TCID
	evTMSModule *mod = FindModule(reload_id);

	// Map the NULL to null_module
	if( mod == NULL ) {
		TMSModuleSwitchCallback(null_module);
		return module = &null_module;
	}
	
	// Send the callback for the new module
	TMSModuleSwitchCallback(*mod);
	
	// Set the module and return a pointer to it
	return module = mod;
};

// Create a new module (after this, the module should be configured
//   and then set)
evTMSModule *evGlobalTMSModule::
NewModule(int reload_id) {
	// Search for the reload id in the module list
	evTMSModule *mod = FindModule(reload_id);

	// If we found the reload id, return the module
	if( mod != NULL ) {
		return mod;
	}

	// Resize the list
	if( reload_id >= list_len ) {
		evTMSModule **new_list = new evTMSModule*[reload_id+1];

		if( module_list )
			memcpy(new_list, module_list, sizeof(evTMSModule*) * list_len );

		memset(&new_list[list_len], 0, sizeof(evTMSModule*) * (reload_id + 1 - list_len) );
		
		if( module_list )
			delete module_list;

		list_len = reload_id + 1;
		module_list = new_list;
	}

	// Return the new module pointer
	return module_list[reload_id] = new evTMSModule;
}


