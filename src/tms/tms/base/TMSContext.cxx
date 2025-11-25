//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Code for TMS Contexts
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

/* NOTE: This must remain at the head of the file to avoid include conflicts */
#include <semaphore.h>
extern sem_t *evTMSCalcSem;
extern int evTMSSemGrab(sem_t *&sem);
extern int evTMSSemRelease(sem_t *sem);

#include <tms/TMSContext.hxx>
#include <tms/dsp_supp_compiler.h>

evTMSContext evGlobalTMSContext::null_context;
evGlobalTMSContext TMSContext;

#ifdef TMS_SIM


DLList<evTMSContext> dummy_list;

#endif

/*
 * Provide synchronization for calc execution.
 */
sem_t *evTMSCalcSem = NULL;

int evTMSSemGrab(sem_t *&sem)
{
sem = sem;      //added to removie compiler warning
#ifdef TMS_SIM
    /* Solaris 2.5 allegedly does not support the Posix semaphore */
    return OK;
#else
    if (sem == NULL)
    {
	/* initialize the semaphore */
	sem = new sem_t;
	if (sem_init(sem, 0, 1) != OK)
	{
	    delete sem;
	    sem = NULL;
	    return ERROR;
	}
    }
    return sem_wait(sem);
#endif
}

int evTMSSemRelease(sem_t *sem)
{
sem = sem;    //added to remove compiler warning
#ifdef TMS_SIM
    /* Solaris 2.5 allegedly does not support the Posix semaphore */
    return OK;
#else
    if (sem == NULL)
	return ERROR;
    return sem_post(sem);
#endif
}

// Constructor: Clear ourself
evTMSContext::
evTMSContext() : tcid(0), test_head(0) {
	// Create an extension, this is done with a pointer so it can be a late binding
	context_ext = TMSCreateContextExt();
}

// Destructor: remove ourself 
evTMSContext::
~evTMSContext() {
	// Delete the extension
	TMSDeleteContextExt(context_ext);
}

// Public ways to access the data (Should be a similar interface in evGlobalTMSContext)
int32 evTMSContext::
TCID() {
	return tcid;
}

int32 evTMSContext::
TestHead() {
	return test_head;
}

evMultiPinMap& evTMSContext::
PinMap() {
	return pins;
}

ev_PinGrpArray& evTMSContext::
PinGroup() {
	return pin_group;
}

ev_SiteInfo& evTMSContext::
ActiveSites(void) {
	return active_sites;
}

ev_SiteInfo& evTMSContext::
LoadedSites(void) {
	return loaded_sites;
}

evGlobalTMSModule& evTMSContext::
Module(void) {
	return module;
}


evTMSContextExt& evTMSContext::
ContextExtension(void) {
	return *context_ext;
}

// Constructor: Make a NULL context list
evGlobalTMSContext::
evGlobalTMSContext() : context_list(NULL), context(&null_context) {
	
}

// Destructor: Nuke the whole context list
evGlobalTMSContext::
~evGlobalTMSContext() {
	// If we have a list, walk it deleting the nodes
	if( context_list != NULL ) {
		DLList<evTMSContext> *node = context_list, *prev;

		while( node->Next() ) {
			prev = node;
			node = node->Next();
			delete prev;
		}
		delete node;
	}
}
// Return the current context
evTMSContext *evGlobalTMSContext::
Context() {
	return context == &null_context ? (evTMSContext*) NULL : context;
}


// Find a context in our list based on it's TCID
evTMSContext *evGlobalTMSContext::
FindContext(int32 tcid) {
	DLList<evTMSContext> *node = context_list;

	// Walk the list, searching for the proper TCID
	while( node ) {
		if( node->Data().TCID() == tcid ) {
			return &( node->Data() );
		}
		node = node->Next();
	}

	return (evTMSContext*) NULL;
}

// Set the context (only allow setting by TCID so that we don't run the
//   risk of getting foreign evTMSContext's)
evTMSContext *evGlobalTMSContext::
SetContext(int32 tcid) {
	// Find the Context from a TCID
	evTMSContext *cxt = FindContext(tcid);

	// We already have this context
	if( cxt == context ) {
		return cxt;
	}

	evTMSSemGrab(evTMSCalcSem);

	// Map the NULL to null_context
	if( cxt == NULL ) {

		// Program to values that will be safe
		SetCurrentHeadWr( 0 );
		SetActiveSitesWr( 0 );
		SetLoadedSitesWr( 0 );

		TMSContextSwitchCallback(null_context);
		evTMSSemRelease(evTMSCalcSem);

		return context = &null_context;
	}

	LWORD sites; 
	
	// Inform the CalcBlock compiler
	SetCurrentHeadWr( cxt->TestHead() );
	cxt->ActiveSites().GetSiteBitMask(sites);
	SetActiveSitesWr( sites );
	cxt->LoadedSites().GetSiteBitMask(sites);
	SetLoadedSitesWr( sites );

	// Send the callback for the new context
	TMSContextSwitchCallback(*cxt);
	
	evTMSSemRelease(evTMSCalcSem);

	// Set the context and return a pointer to it
	return context = cxt;
};

// Create a new context (after this, the context should be configured
//   and then set)
evTMSContext *evGlobalTMSContext::
NewContext(int32 tcid, int32 test_head) {
	// Search for the TCID in the context list
	evTMSContext *cxt = FindContext(tcid);

	// If we found the TCID, return the context
	if( cxt != NULL ) {
		return cxt;
	}

	// Make a new context and stuff it
	DLList<evTMSContext> *new_cxt = new DLList<evTMSContext>;
	new_cxt->Data().SetTCID(tcid);
	new_cxt->Data().SetTestHead(test_head);

	// Insert it as the head of the list
	if( context_list != NULL ) {
		context_list->Append(new_cxt);
	} else {
		context_list = new_cxt;
	}

	// Return the context pointer
	return &( new_cxt->Data() );
}

// Remove the context
void evGlobalTMSContext::
DeleteContext(int32 tcid) {
	DLList<evTMSContext> *node = context_list;

	// Walk the list, searching for the proper TCID
	while( node ) {
		if( node->Data().TCID() == tcid ) {
			break;
		}
		node = node->Next();
	}
	
	// If we didn't find it, just return
	if( node == NULL )
		return;

	// Fix the pointer to the list if this is the first context
	if( node == context_list )
		context_list = node->Next();

	// If the current context is this, NULL it out
	if( &( node->Data() ) == context ) {
		TMSContextSwitchCallback(null_context);
		context = &null_context;
	}

	// Pull the node out of the list and then delete it
	node->Extract();
	delete node;
}

