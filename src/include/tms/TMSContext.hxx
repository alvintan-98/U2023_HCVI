#ifndef TMSCONTEXT_HXX
#define TMSCONTEXT_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Includes and definitions for TMS Contexts.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <tr_typedefs.h>
#include <stddef.h>
#include <tms/DLList.hxx>
#include <tms/TMSGlue.hxx>
#include <tms/TMSModule.hxx>

#include <evPin.hxx>
#include <evPinMap.hxx>
#include <pin_group.h>

#ifndef VXWORKS
#define ERROR	    -1
#define OK	    0
#endif

class evTMSContext;
class evGlobalTMSContext;

extern evGlobalTMSContext TMSContext;

/*
 * Provide synchronization for calc execution.
 */
/* extern sem_t *evTMSCalcSem;
int evTMSSemGrab(sem_t *&sem);
int evTMSSemRelease(sem_t *sem);
*/

class evTMSContext {
// Friend Section
		friend class evGlobalTMSContext;

// Data Section
	private:
		// Hard Data: Data which shouldn't be able to be set externally
		//   Make a Set function in the private section so evGlobalTMSContext
		//   can set it, do NOT read or write the raw variables in evGlobalTMSContext,
		//   use the Sets!
		int32              tcid;
		int32              test_head;

		// Soft Data: Data which is configured dynamicly
		//   Make a set function in the public section.  Still, do NOT read or
		//   write the raw variables in evGlobalTMSContext, use the Sets!
		evMultiPinMap      pins;           // class of pin arrays
		ev_PinGrpArray	   pin_group;      // dynamic array of pin groups
		ev_SiteInfo        active_sites;   // Active sites
		ev_SiteInfo        loaded_sites;   // Loaded sites
		evGlobalTMSModule  module;         // Module context

		evTMSContextExt   *context_ext;    // Context Extension
// Private Function Section
	private:
		// Member functions (shouldn't be able to be set external to the class)
		void SetTCID(int32 tcid_val) { tcid = tcid_val; }
		void SetTestHead(int32 test_head_val) { test_head = test_head_val; }

// Public Interface
	public:
		// Constructor: clear out values (this is useless unless you're evGlobalTMSContext)
		evTMSContext(void);

		// Destructor: remove ourself 
		~evTMSContext(void);

		// Public ways to access the data (Should be a similar interface in evGlobalTMSContext)
		int32 TCID(void);
		int32 TestHead(void);

		evMultiPinMap &PinMap(void);
		ev_PinGrpArray &PinGroup(void);
		ev_SiteInfo& ActiveSites(void);
		ev_SiteInfo& LoadedSites(void);
		evGlobalTMSModule& Module(void);
		evTMSContextExt& ContextExtension(void);
};



class evGlobalTMSContext {
// Data Section
	private:
		static evTMSContext null_context;
		DLList<evTMSContext> *context_list; 
		evTMSContext *context;

		// Invalidate the copy constructor
		evGlobalTMSContext(evGlobalTMSContext&);

// Public Interface
	public:
		// Constructor: Make a NULL context list
		evGlobalTMSContext();

		// Destructor: Nuke the whole context list
		~evGlobalTMSContext();

		// Return the current context
		evTMSContext *Context();

		// Test for NULL context
		int NullContext();

		// Find a context in our list based on it's TCID
		evTMSContext *FindContext(int32 tcid);

		// Set the context (only allow setting by TCID so that we don't run the
		//   risk of getting foreign evTMSContext's)
		evTMSContext *SetContext(int32 tcid);

		// Create a new context (after this, the context should be configured
		//   and then set)
		evTMSContext *NewContext(int32 tcid, int32 test_head = 0);

		// Remove the context
		void DeleteContext(int32 tcid);

		// Interface for the context
		int32 TCID() { return context->TCID(); }
		int32 TestHead() { return context->TestHead(); }
		evMultiPinMap &PinMap() { return context->PinMap(); }
		ev_PinGrpArray &PinGroup() { return context->PinGroup(); }
		ev_SiteInfo& ActiveSites(void) { return context->ActiveSites(); }
		ev_SiteInfo& LoadedSites(void) { return context->LoadedSites(); }
		evGlobalTMSModule& Module(void) { return context->Module(); }
		evTMSContextExt& ContextExtension(void) { return context->ContextExtension(); }
};

#endif /* TMSCONTEXT_HXX */
