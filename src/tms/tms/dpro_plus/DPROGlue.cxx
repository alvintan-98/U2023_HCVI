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

#include "DPROGlue.hxx"

#ifdef TMS
evTMSContextExt::
evTMSContextExt() {
	error_word[0] = '\0';
}

evTMSContextExt::
~evTMSContextExt() {
	
}

// Functional stubs for creating and deleting the TMS specific Context information
evTMSContextExt *TMSCreateContextExt(void) {
	return new evTMSContextExt;
}

void TMSDeleteContextExt(evTMSContextExt *cxt) {
	delete cxt;
}

// Callback to be run on context switching
void TMSContextSwitchCallback(evTMSContext &new_context) {
	new_context = new_context;    //added to remove compiler warning
	// **NOTE**: If we have a active module, we should set it to that, not NULL
	dpro_cpm_table = NULL;
}

evTMSModuleExt::
evTMSModuleExt() : lowlevel_table(NULL), setup_reload_id(-1) {

}

evTMSModuleExt::
~evTMSModuleExt() {
	RemoveLowlevelTables();
}

// These functions are in DPROSetup.cxx (it made more sense there):
//
// void evTMSModuleExt::
// BuildLowlevelTables(void)
//
// void evTMSModuleExt::
// RemoveLowlevelTables(void)

// Functional stubs for creating and deleting the TMS specific Context information
evTMSModuleExt *TMSCreateModuleExt(void) {
	return new evTMSModuleExt;
}

void TMSDeleteModuleExt(evTMSModuleExt *mod) {
	delete mod;
}

// Callback to be run on context switching
void TMSModuleSwitchCallback(evTMSModule &new_module) {
	// Set the top level pointer to the new tables
	dpro_cpm_table = new_module.ModuleExtension().lowlevel_table;
}
#endif

// Get the Action Packet Server Host IP 
unsigned long TMSServerHostIP(int head) {
	head = head;      //added to removing compiler warning
	return (unsigned long) HFLHIP.Read(0);
}

// Get the Action Packet Server Host Port 
int TMSServerHostPort(int head) {
	if( head == 0 )
		return (int) ( HFLHPORT.Read(0) & 0xFFFF );
	else if( head == 1 )
		return (int) ( ( (unsigned long) ( HFLHPORT.Read(0) ) >> 16 ) & 0xFFFF );
	else
		return 0;
}

// Get the board ID for the TMS
unsigned long TMSBoardID(void) {
    return (unsigned long) HBID.Read(0);
}

//DLListCore is defined in DLList.hxx
DLListCore *DLListCore::Append(DLListCore *node) {
	// Don't append anything if it doesn't exist
	if( node != (DLListCore*) NULL ) {
	DLListCore *end_node = node->Tail();

	// Set the end node to point to the node that was originally after us
	end_node->next = next;

	// Set the previous of the inserted chain to ourself
	node->prev = this;

	// Set the node after us originally (if there is one) to the end of the chain
	if( next != (DLListCore*) NULL ) {
		next->prev = end_node;
	}

	// Insert the chain after ourselves
	next = node;
	
	// Return the end of the inserted chain
	return end_node;
	}

	// Return this node because nothing was appended
	return this;
}

