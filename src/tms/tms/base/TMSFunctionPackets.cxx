//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Implementation of TMS global function packets.
//  History:
//
//    03/04/07 apage  Fixed a compiler error that arose as a result of adding
//                    #include <string> to /vobs/src/primitives.h  Moving an
//                    enum declaration to the outermost scope corrected the error
//
//    06/18/01 ll     evt_TMS_ExportVariableFPacket fixed to report an error
//                    if the requested variable not found or if an error in
//                    an index expression
//    03/19/99 EvB    Created
//
//**************************************************************************

/* NOTE: This must remain at the head of the file to avoid include conflicts */
#include <semaphore.h>
extern sem_t *evTMSCalcSem;
extern int evTMSSemGrab(sem_t *&sem);
extern int evTMSSemRelease(sem_t *sem);

#include <stdio.h>

#include <tms/TMSTransport.hxx>
#include <tms/TMSPacket.hxx>
#include <tms/TMS_FunctionPackets.hxx>

#ifdef TMS
#include <tms/TMSContext.hxx>
#include <tms/dsp_supp_compiler.h>
#include <tms/dsp_supp_data_types.h>
#endif

/*
 * SPR112820
 *
 *   Adding #include <string> to /vobs/src/primitives.h
 * caused this compiler failure in the PPC compiler:
 *
 *<pre>
 *   "sorry, not implemented: initializer contains unrecognized tree code"
 *   "operator !=({error} &, {error} &)' must have an argument of class or enumerated type"
 * </pre>
 *  where the test 'if ( status != Good )' was made.  
 *
 *  
 *  
 *  when this enum declaration was within an inner scope.  Moving this to the
 * outermost scope corrects the compilation failure.  
 */
typedef enum {
  Unsupported,	
  SyntaxError,
  Good
} tms_status;


char *evCalcRunTimeErrMsg = NULL;		//a pointer to possible runtime errors

// -----------------------------------------------------------------------------------
// Code to handle Debug Messages
// -----------------------------------------------------------------------------------

#if defined(TMS_DEBUG)
const int tms_function_debug = 1;
#elif defined(TMS_NODEBUG)
const int tms_function_debug = 0;
#else
int tms_function_debug = 0;
#endif

#if defined(TMS) && !defined(TMS_SIM)
extern "C" {
    extern int evDproVerbose;
}
#endif /* TMS */

// -----------------------------------------------------------------------------------
// Code to prevent overlap with downloads
// -----------------------------------------------------------------------------------

#ifdef TMS

#ifdef TMS_SIM
unsigned int evInterBusy = 0;
#else
extern unsigned int evInterBusy;
#endif /* ifdef TMS_SIM */

static int DownloadDone(void) {
#ifndef TMS_SIM	
	struct timespec wait_time;
	wait_time.tv_sec = 0;
	wait_time.tv_nsec = 1000000;

	for(int iter=0;iter<20;iter++) {
		if( evInterBusy == 0 )
			return 1;
		nanosleep(&wait_time, NULL);
	}
	return 0;
#else
	return 1;
#endif
}
#endif /* ifdef TMS */

// -----------------------------------------------------------------------------------
// Variable Handling Code
// -----------------------------------------------------------------------------------

// So we can tell what the variable size is.
int evt_TMS_VariableSize[] = {
		0,
		sizeof(int),
		sizeof(float),
		sizeof(double)
	};

#ifdef TMS
DataVarTypes TMSTypeToDSPInternal(evt_TMS_VariableType type) {
	// Remove the array bit
	int btype = type & ~VTYPE_Array;

	// Convert the rest of the type
	switch( btype ) {
		case VTYPE_Integer:
			return DV_INTEG_VAR;
		case VTYPE_Float:
			return DV_FLOAT_VAR;
		case VTYPE_Double:
			return DV_DOUBLE_VAR;
		default:
			return DataVarTypes (0);
	}
}

evt_TMS_VariableType DSPInternalToTMSType (DataVarTypes type, int len) {
	int abit = ( len > 1 ? VTYPE_Array : 0 );
	switch (type & DV_TYPE_MASK) {
    		case DV_INTEG_VAR:
			return evt_TMS_VariableType( abit | VTYPE_Integer );
    		case DV_FLOAT_VAR:
			return evt_TMS_VariableType( abit | VTYPE_Float );
    		case DV_DOUBLE_VAR:
			return evt_TMS_VariableType( abit | VTYPE_Double );
		default:
			return VTYPE_Invalid;
	}
}
#endif

#ifdef TMS
void CheckForBackgroundCalcErrors( evt_TMSActionPacket &reply_packet )
{
    if( dsp_supp_error_flag[TH] || GetError() || evCalcRunTimeErrMsg ) {
	//calculate total length of the error string
	int total_len = 0;
	if( GetError() ) 
	    total_len += strlen( GetError() );
	if( evCalcRunTimeErrMsg ) 
	    total_len += strlen( evCalcRunTimeErrMsg );
	//allocate memory for error string
	char *buff = (char*)malloc( ( total_len+512) * sizeof(char) );
	//if no memory available report only error in evCalcRunTimeErrMsg
	if( ! buff ) {
	    buff = evCalcRunTimeErrMsg;
	    evCalcRunTimeErrMsg = NULL;
	}
	else {
	    sprintf( buff, "\n**********  Background Calc execution error **********\n"
		           "NOTICE: the error might have happened during execution of different flow node.\n"
		           "See error message contents for details:\n" );
	    //concatenate both strings
	    if( evCalcRunTimeErrMsg ) {
		strcat( buff, evCalcRunTimeErrMsg );
	    }

	    if( GetError() )
		strcat( buff, GetError() );
	}
	//send the error reply
	reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Error, TMS_EC_Compile, buff ) );

	if( tms_function_debug ) {
	    printf( "CheckForBackgroundCalcErrors: outstanding runtime error:\n %s\n", buff );
	}
	//free memory
	if( evCalcRunTimeErrMsg ) {
	    free( evCalcRunTimeErrMsg );
	    evCalcRunTimeErrMsg = NULL;
	}
	if( buff )
	    free( buff );

    }
    //Clear the error log
    ClearError();

}


#endif

// -----------------------------------------------------------------------------------
// evt_TMS_ErrorFPacket
// -----------------------------------------------------------------------------------

evt_TMS_ErrorFPacket::
evt_TMS_ErrorFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code, const char *err) :
	evt_TMS_FunctionPacket( FPID_TMS_Error ), ReplyError(err_lvl, err_code, err) { }

void evt_TMS_ErrorFPacket::
Execute(evt_TMSActionPacket &) {
#if defined(TMS)
	printf("Error: %s\n", (char*) ReplyError );
#else
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_PinMapFPacket
// -----------------------------------------------------------------------------------

evt_TMS_PinMapFPacket::
evt_TMS_PinMapFPacket(int Pgid, int *PinMap, int Len) :
	evt_TMS_FunctionPacket( FPID_TMS_PinMap ), PinMapPgid(Pgid), PinMapArr(PinMap, Len)
	{ 
		printf( "   #################  Pin Map FPacket %d / %d\n", ClassID(), FunctionID() );
	}

void evt_TMS_PinMapFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
	reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
}

// -----------------------------------------------------------------------------------
// evt_TMS_SetContextFPacket
// -----------------------------------------------------------------------------------

evt_TMS_NewContextFPacket::
evt_TMS_NewContextFPacket(int tcid, int test_head) :
	evt_TMS_FunctionPacket( FPID_TMS_NewContext ), ContextTCID( htonl( tcid ) ),
	ContextTestHead( htonl( test_head ) ) 
{
#if 0
	printf( "   #################  New Context FPacket %d / %d\n", ClassID(), FunctionID() ); 
	printf( "               tcid %d / test_head %d\n", tcid, test_head ); 
	printf( "        ContextTCID %d / ContextTestHead %d\n", ContextTCID, ContextTestHead );
#endif
}

void evt_TMS_NewContextFPacket::
Execute(evt_TMSActionPacket &) {
#ifdef TMS
	if( tms_function_debug ) {
		printf("NewContext : (0x%08X)\n\tTCID:     %d\n\tTestHead: %d\n", this,
			ntohl( ContextTCID ), ntohl( ContextTestHead ) );
	}

	// If we don't already have one, create a new context
	if( !( TMSContext.FindContext( ntohl( ContextTCID ) ) ) ) {
		TMSContext.NewContext( ntohl( ContextTCID ), ntohl( ContextTestHead ) );
	}
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_SetContextFPacket
// -----------------------------------------------------------------------------------

evt_TMS_SetContextFPacket::
evt_TMS_SetContextFPacket(int tcid) : evt_TMS_FunctionPacket( FPID_TMS_SetContext ),
	ContextTCID( htonl( tcid ) )
{
#if 0
	printf( "   #################  Set Context FPacket %d / %d\n", ClassID(), FunctionID() ); 
	printf( "               tcid %d\n", tcid ); 
	printf( "        ContextTCID %d\n", ContextTCID );
#endif
}

void evt_TMS_SetContextFPacket::
Execute(evt_TMSActionPacket &) {
#ifdef TMS
	if( tms_function_debug ) {
		printf("SetContext : (0x%08X)\n\tTCID: %d\n", this, ntohl( ContextTCID ) );
	}

	// If we don't already have one, error?
	if( !( TMSContext.FindContext( ntohl( ContextTCID ) ) ) ) {
		if( tms_function_debug ) {
			printf("\t*** No such context exists ***\n");
		}
		// Error?
	}

	// Switch to the context
	TMSContext.SetContext( ntohl( ContextTCID ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_DeleteContextFPacket
// -----------------------------------------------------------------------------------

evt_TMS_DeleteContextFPacket::
evt_TMS_DeleteContextFPacket(int tcid) : evt_TMS_FunctionPacket( FPID_TMS_DeleteContext ),
	ContextTCID( htonl( tcid ) ) 
{ 
#if 0
	printf( "   #################  Set Context FPacket %d / %d\n", ClassID(), FunctionID() ); 
	printf( "               tcid %d\n", tcid ); 
	printf( "        ContextTCID %d\n", ContextTCID );
#endif
}

void evt_TMS_DeleteContextFPacket::
Execute(evt_TMSActionPacket &) {
#ifdef TMS
	if( tms_function_debug ) {
		printf("DeleteContext : (0x%08X)\n\tTCID: %d\n", this, ntohl( ContextTCID ) );
	}

	// If we have one, Delete it.
	if( TMSContext.FindContext( ntohl( ContextTCID ) ) ) {
		// Delete the context
		TMSContext.DeleteContext( ntohl( ContextTCID ) );
	} else {
		if( tms_function_debug ) {
			printf("\t*** No such context exists ***\n");
		}
		// Error?
	}

#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_SetActiveSitesFPacket
// -----------------------------------------------------------------------------------

evt_TMS_SetActiveSitesFPacket::
evt_TMS_SetActiveSitesFPacket(ev_SiteInfo &active_site_info) : 
		evt_TMS_FunctionPacket( FPID_TMS_SetActiveSites ) {
	// Read all the pieces	
	for(int iter=0;iter<SiteArrayWords;iter++) {
		active_site_info.GetSiteBitMask( SiteInfo[iter], iter );
		SiteInfo[ iter ] = htonl( SiteInfo[ iter ] );
	}
}

void evt_TMS_SetActiveSitesFPacket::
#ifndef TMS
Execute(evt_TMSActionPacket &reply_packet)
#else
Execute(evt_TMSActionPacket &)
#endif
{
#ifdef TMS
	if( tms_function_debug ) {
		printf("SetActiveSites: (0x%08X)\n\tActiveSites: 0x", this );
	}

	// Fill out all the peices
	for(int iter=SiteArrayWords-1;iter>=0;iter--) {
		LWORD  currSite = ntohl( SiteInfo[ iter ] );
		TMSContext.ActiveSites().SetSiteBitMask( currSite, iter );
		if( tms_function_debug ) {
			printf("  %08X", ntohl( SiteInfo[iter] ) );
		}
	}

	if( tms_function_debug ) {
		printf("\n");
	}

	// Update all the internals
	TMSContext.ActiveSites().Update();

	// Inform the CalcBlock compiler
	LWORD sites; 
	TMSContext.ActiveSites().GetSiteBitMask(sites);
	evTMSSemGrab(evTMSCalcSem);
	SetActiveSitesWr( sites );
	evTMSSemRelease(evTMSCalcSem);

#else
	reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_SetLoadedSitesFPacket
// -----------------------------------------------------------------------------------

evt_TMS_SetLoadedSitesFPacket::
evt_TMS_SetLoadedSitesFPacket(ev_SiteInfo &loaded_site_info) :
		evt_TMS_FunctionPacket( FPID_TMS_SetLoadedSites ) {
	// Read all the pieces	
	for(int iter=0;iter<SiteArrayWords;iter++) {
		loaded_site_info.GetSiteBitMask( SiteInfo[iter], iter );
		SiteInfo[ iter ] = htonl( SiteInfo[ iter ] );
	}
}

void evt_TMS_SetLoadedSitesFPacket::
#ifndef TMS
Execute(evt_TMSActionPacket &reply_packet)
#else
Execute(evt_TMSActionPacket &)
#endif
{
#ifdef TMS
	if( tms_function_debug ) {
		printf("SetLoadedSites: (0x%08X)\n\tLoadedSites: 0x", this );
	}

	// Fill out all the peices
	for(int iter=SiteArrayWords-1;iter>=0;iter--) {
		LWORD  currSite = ntohl( SiteInfo[ iter ] );
		TMSContext.LoadedSites().SetSiteBitMask( currSite, iter );
		if( tms_function_debug ) {
			printf("  %08X", ntohl( SiteInfo[iter] ) );
		}
	}

	if( tms_function_debug ) {
		printf("\n");
	}

	// Update all the internals
	TMSContext.LoadedSites().Update();

	// Inform the CalcBlock compiler
	LWORD sites; 
	TMSContext.LoadedSites().GetSiteBitMask(sites);
	evTMSSemGrab(evTMSCalcSem);
	SetLoadedSitesWr( sites );
	evTMSSemRelease(evTMSCalcSem);

#else
	reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_LoadModuleFPacket
// -----------------------------------------------------------------------------------

#if defined(TMS)
evt_TMSActionPacket *AP_ModuleCachedEvents;
#endif

evt_TMS_LoadModuleFPacket::
evt_TMS_LoadModuleFPacket(int module_handle, char *module_name, int site_number, char *module_data) 
	: evt_TMS_FunctionPacket( FPID_TMS_LoadModule ),
	ModuleHandle( module_handle ), ModuleName( module_name ),
	SiteNumber( site_number ), ModuleData( module_data ) { }
	
void evt_TMS_LoadModuleFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	int fail_flag = 1;

	if( tms_function_debug ) {
		printf("LoadModule: (0x%08X)\n\tHandle: %d\n\tName:   %s\n\t"
			"Site:   %d\n\tData:\n"
			"------------BEGIN-----------\n%s"
			"-------------END------------\n",
			this, ModuleHandle, (char*) ModuleName, SiteNumber, (char*) ModuleData );
	}

	// Make a new module if we need one
	if( ! TMSContext.Module().FindModule(ModuleHandle) ) {
		TMSContext.Module().NewModule(ModuleHandle);
		TMSContext.Module().SetModule(ModuleHandle);
		TMSContext.Module().SetModuleName(ModuleName);
		TMSContext.Module().SetSiteNumber(SiteNumber);
	} else if( TMSContext.Module().GetModuleName() == NULL ) { 
	   	TMSContext.Module().SetModuleName(ModuleName);
	   	TMSContext.Module().SetSiteNumber(SiteNumber);
	}

	evTMSSemGrab(evTMSCalcSem);

	// Gives the compiler a context of where to put the code (This must be done
	//   FIRST so that everything has the proper context)
	SetCurrentHeadWr( TMSContext.TestHead() );

	// Clear the error log
	ClearError();

	// Add the module
	if( ( BeginModuleWr( ModuleName ) == TRUE ) && ( AddModuleWr( ModuleData ) == TRUE ) &&
			( EndModuleWr() == TRUE ) ) {
		reply_packet.Add( evt_TMS_LoadModuleReplyFPacket() );
		fail_flag = 0;
	}
	else {
	    CompileReset();
	}
	// Execute all the cached events (if we have them)
	if( AP_ModuleCachedEvents ) {
		AP_ModuleCachedEvents->Execute( &reply_packet );

		// Delete the cache now that we're done
		delete AP_ModuleCachedEvents;
		AP_ModuleCachedEvents = NULL;
	}

	// Send back a fail if we got any errors
	if( fail_flag || GetError() ) {
		// We got an error, return it
		reply_packet.Add( evt_TMS_LoadModuleReplyFPacket( TMS_EL_Error, TMS_EC_Compile,
			GetError() ) );
		
		if( tms_function_debug ) {
			printf("\t***** Failed *****\n");
		}
	}

	evTMSSemRelease(evTMSCalcSem);
#else
	// Use a proper reply just so the code get's what it expects
	reply_packet.Add( evt_TMS_LoadModuleReplyFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_LoadModuleReplyFPacket
// -----------------------------------------------------------------------------------

// NOTE: Not sure, just a stub
evt_TMS_LoadModuleReplyFPacket::
evt_TMS_LoadModuleReplyFPacket() : evt_TMS_FunctionPacket( FPID_TMS_LoadModuleReply )
	{ }

evt_TMS_LoadModuleReplyFPacket::
evt_TMS_LoadModuleReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_LoadModuleReply ),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_LoadModuleReplyFPacket::
Execute(evt_TMSActionPacket &) {
#if !defined(TMS)
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}
// -----------------------------------------------------------------------------------
// evt_TMS_ReloadModuleFPacket
// -----------------------------------------------------------------------------------

evt_TMS_ReloadModuleFPacket::
evt_TMS_ReloadModuleFPacket(int module_handle, char *module_name,
	int site_number, char *module_data) : evt_TMS_FunctionPacket( FPID_TMS_ReloadModule ),
	ModuleHandle( module_handle ), ModuleName( module_name ),
	SiteNumber( site_number ), ModuleData( module_data ) { }
	
void evt_TMS_ReloadModuleFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	int fail_flag = 1;

	if( tms_function_debug ) {
		printf("ReloadModule: (0x%08X)\n\tHandle: %d\n\tName:   %s\n\t"
			"Site:   %d\n\tData:\n"
			"------------BEGIN-----------\n%s"
			"-------------END------------\n",
			this, ModuleHandle, (char*) ModuleName, SiteNumber, (char*) ModuleData );
	}

	// Make a new module if we need one
	if( ! TMSContext.Module().FindModule(ModuleHandle) ) {
		TMSContext.Module().NewModule(ModuleHandle);
		TMSContext.Module().SetModule(ModuleHandle);
		TMSContext.Module().SetModuleName(ModuleName);
		TMSContext.Module().SetSiteNumber(SiteNumber);
	} else if( TMSContext.Module().GetModuleName() == NULL ) { 
	   	TMSContext.Module().SetModuleName(ModuleName);
	   	TMSContext.Module().SetSiteNumber(SiteNumber);
	}

	evTMSSemGrab(evTMSCalcSem);

	// Gives the compiler a context of where to put the code (This must be done
	//   FIRST so that everything has the proper context)
	SetCurrentHeadWr( TMSContext.TestHead() );

	// Clear the error log
	ClearError();

	// Add the module
	if( ( BeginModuleWr( ModuleName ) == TRUE ) && ( AddModuleWr( ModuleData ) == TRUE ) &&
			( EndModuleReloadWr() == TRUE ) ) {
		reply_packet.Add( evt_TMS_ReloadModuleReplyFPacket() );
		fail_flag = 0;
	}
	else {
	    CompileReset();
	}
	// Execute all the cached events (if we have them)
	if( AP_ModuleCachedEvents ) {
		AP_ModuleCachedEvents->Execute( &reply_packet );

		// Delete the cache now that we're done
		delete AP_ModuleCachedEvents;
		AP_ModuleCachedEvents = NULL;
	}

	// Send back a fail if we got any errors
	if( fail_flag || GetError() ) {
		// We got an error, return it
		reply_packet.Add( evt_TMS_ReloadModuleReplyFPacket( TMS_EL_Error, TMS_EC_Compile,
			GetError() ) );
		
		if( tms_function_debug ) {
			printf("\t***** Failed *****\n");
		}
	}

	evTMSSemRelease(evTMSCalcSem);
#else
	// Use a proper reply just so the code get's what it expects
	reply_packet.Add( evt_TMS_ReloadModuleReplyFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_ReloadModuleReplyFPacket
// -----------------------------------------------------------------------------------

// NOTE: Not sure, just a stub
evt_TMS_ReloadModuleReplyFPacket::
evt_TMS_ReloadModuleReplyFPacket() : evt_TMS_FunctionPacket( FPID_TMS_ReloadModuleReply )
	{ }

evt_TMS_ReloadModuleReplyFPacket::
evt_TMS_ReloadModuleReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_ReloadModuleReply ),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_ReloadModuleReplyFPacket::
Execute(evt_TMSActionPacket &) {
#if !defined(TMS)
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_ExecCalcFPacket
// -----------------------------------------------------------------------------------

evt_TMS_ExecCalcFPacket::
evt_TMS_ExecCalcFPacket( char *calc_name ) : evt_TMS_FunctionPacket( FPID_TMS_ExecCalc ),
	CalcName( calc_name )	{ }
	
void evt_TMS_ExecCalcFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	int fail_flag = 1;

	if( tms_function_debug ) {
		printf("ExecCalc: (0x%08X)\n\n\tCalcName:   %s\n",
			this, (char*) CalcName );
	}

	evTMSSemGrab(evTMSCalcSem);

	// Gives the compiler a context of where to put the code (This must be done
	//   FIRST so that everything has the proper context)
	SetCurrentHeadWr( TMSContext.TestHead() );

	// Clear the error log
	ClearError();
	
	DownloadDone(); 

        //Set current active sites
	LWORD mask;
	TMSContext.ActiveSites().GetSiteBitMask(mask);
	SetActiveSitesWr( mask );

	fail_flag = ExecCalcWr( (char*)CalcName ) ? FALSE : TRUE; 
	

	// Send back a fail if we got any errors
	if ( fail_flag ) {
		// We got an error, return it
		reply_packet.Add( evt_TMS_ExecCalcReplyFPacket( TMS_EL_Error, TMS_EC_Compile,
			GetError () ) );
		
		if( tms_function_debug ) {
			printf("\t***** Failed *****");
		}
	}

	ClearError();

	evTMSSemRelease(evTMSCalcSem);
#else
	// Use a proper reply just so the code get's what it expects
	reply_packet.Add( evt_TMS_ExecCalcReplyFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_ExecCalcReplyFPacket
// -----------------------------------------------------------------------------------

// NOTE: Not sure, just a stub
evt_TMS_ExecCalcReplyFPacket::
evt_TMS_ExecCalcReplyFPacket() : evt_TMS_FunctionPacket( FPID_TMS_ExecCalcReply )
	{ }

evt_TMS_ExecCalcReplyFPacket::
evt_TMS_ExecCalcReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_ExecCalcReply ),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_ExecCalcReplyFPacket::
Execute(evt_TMSActionPacket &) {
#if !defined(TMS)
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_EnableModuleFPacket
// -----------------------------------------------------------------------------------

evt_TMS_EnableModuleFPacket::
evt_TMS_EnableModuleFPacket(int module_handle) :
	evt_TMS_FunctionPacket( FPID_TMS_EnableModule ), ModuleHandle( htonl( module_handle ) ) { }


// **NOTE**: I don't think this should remain a context, but for now, I use a bogus TCID
//   to fake this out (as a result, different TCIDs will confuse this).
void evt_TMS_EnableModuleFPacket::
Execute(evt_TMSActionPacket &) {
#ifdef TMS

	//	convert to correct endian-ness
	//	it is stored in class in network byte order
	int	enabModHandle = ntohl( ModuleHandle );

	if ( enabModHandle < 0 ) {
		// if a reset of the module is needed, the 1's complement of the 
		// module handle will be passed in.
		int actual_handle = ~enabModHandle;
		
		if( tms_function_debug ) {
			printf("EnableModule: (0x%08X)\n\tZapping Module %d\n", this, actual_handle );
		}

		// Zap the module
		TMSContext.Module().ZapModule();

		// Set it as the active context
		TMSContext.Module().SetModule(actual_handle);
	} else {
		if( tms_function_debug ) {
			printf("EnableModule: (0x%08X)\n\tEnabling Module %d\n", this, enabModHandle );
		}

		// Make a new module if we need one
		if( ! TMSContext.Module().FindModule(enabModHandle) ) {
			TMSContext.Module().NewModule(enabModHandle);
		}

		// Set the module context
		TMSContext.Module().SetModule(enabModHandle);
	}
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_SetVariableFPacket
// -----------------------------------------------------------------------------------

evt_TMS_SetVariableFPacket::
evt_TMS_SetVariableFPacket(char *var_name, int site_num,
		evt_TMS_VariableType var_type, char *data, int length) :
		evt_TMS_FunctionPacket( FPID_TMS_SetVariable ), SiteNumber( site_num ),
		DataLen( length ), VarType( var_type ), VarName( var_name ), Pass(0) {
	
	// Set the pointer and length appropriately	
	VarData.SetPointer(data, evt_TMS_VariableSize[(var_type & ~VTYPE_Array) + 1] *
		length); 
}

void evt_TMS_SetVariableFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	if( tms_function_debug ) {
		printf("SetVariable: (0x%08X)\n\tName: %s\n\tSite: %d\n\tPass: %d\n\t"
			"Len:  %d\n\tType: %d\n", this, (char*) VarName, SiteNumber, Pass, DataLen, VarType );
	}

	CheckForBackgroundCalcErrors( reply_packet );

	evTMSSemGrab(evTMSCalcSem);

	if( Pass ) { 
		// Gives the compiler a context of where to put the code (This must be done
		//   FIRST so that everything has the proper context)
		SetCurrentHeadWr( TMSContext.TestHead() );

	}

	LCOUNT len;
	WORD type;
	(void) GetVariable( SiteNumber, VarName, &len, &type );
	if (len < 1) {
		char buff[256];
		sprintf ( buff, "%s : Variable not found.", (char *) VarName );
		reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Error, TMS_EC_Data, buff ) ); 
	} else {
		tms_status status ;
		status = Unsupported;
		type &= DV_TYPE_MASK;
	// Set the variable
		DataVarTypes dtype = TMSTypeToDSPInternal ( VarType );
		if ( type == dtype) {
		    if ( DataLen == 1 ) {
			if ( type == DV_FLOAT_VAR ) {
			    float tmp;
			    memcpy(&tmp, VarData.Pointer(), sizeof(float));
			    status = SetVariable(SiteNumber, (char *)VarName, &tmp, DataLen, dtype ) 
				     ? Good 
				     : SyntaxError;
			}
			else if ( type = DV_DOUBLE_VAR ) {
			    double tmp;
			    memcpy(&tmp, VarData.Pointer(), sizeof(double) );
			    status = SetVariable(SiteNumber, (char *)VarName, &tmp, DataLen, dtype )
				     ? Good
				     : SyntaxError;
			}
			else {
			    int tmp;
			    memcpy(&tmp, VarData.Pointer(), sizeof(int) );
			    status = SetVariable(SiteNumber, (char *)VarName, &tmp, DataLen, dtype )
				     ? Good
				     : SyntaxError;
			}

		    }
		    else {
			if ( SetVariable(SiteNumber, (char *) VarName, VarData.Pointer(), DataLen, dtype ) )
			    status = Good;
			else
			    status = SyntaxError;
		    }
		}
		else if ((dtype == DV_DOUBLE_VAR) && (type == DV_INTEG_VAR)) {
			if (DataLen == 1) {
				double temp1;
				memcpy (&temp1, VarData.Pointer(), sizeof (double));
				int temp = (int) temp1;
				if ( SetVariable(SiteNumber, (char *) VarName, &temp, DataLen, type ) )
					status = Good;
				else
					status = SyntaxError;
			}
		}
		else if ((dtype == DV_FLOAT_VAR) && (type == DV_INTEG_VAR)) {
			if (DataLen == 1) {
				float temp1;
				memcpy (&temp1, VarData.Pointer(), sizeof (float));
				int temp = (int) temp1;
				if ( SetVariable(SiteNumber, (char *) VarName, &temp, DataLen, type ) )
					status = Good;
				else
					status = SyntaxError;
			}
		}
		else if ((dtype == DV_FLOAT_VAR) && (type == DV_DOUBLE_VAR)) {
			if (DataLen == 1) {
				float temp1;
				memcpy (&temp1, VarData.Pointer(), sizeof (float));
				double temp = temp1;
				if ( SetVariable(SiteNumber, (char *) VarName, &temp, DataLen, type ) )
					status = Good;
				else
					status = SyntaxError;
			}
			else {
				double *temp = new double[DataLen];
				float *arr = (float *) VarData.Pointer();
				if ((temp != NULL) && (arr != NULL)) {
					int dummy = (int) arr;
					if (dummy & 3) {
						float temp1;
						for (int ii = 0; ii < DataLen; ii++) {
							memcpy (&temp1, &arr[ii], sizeof (float));
							temp[ii] = temp1;
						}
					}
					else
						for (int ii = 0; ii < DataLen; ii++)
					    		temp[ii] = arr[ii];
					if ( SetVariable(SiteNumber, (char *) VarName, temp, DataLen, type ) )
						status = Good;
					else
						status = SyntaxError;
				}
				if (temp != NULL)
					delete temp;
			}
		}
		else if ((dtype == DV_DOUBLE_VAR) && (type == DV_FLOAT_VAR)) {
			if (DataLen == 1) {
				double temp1;
				memcpy (&temp1, VarData.Pointer(), sizeof (double));
				float temp = temp1;
				if ( SetVariable(SiteNumber, (char *) VarName, &temp, DataLen, type ) )
					status = Good;
				else
					status = SyntaxError;
			}
			else {
				float *temp = new float[DataLen];
				double *arr = (double *) VarData.Pointer();
				if ((temp != NULL) && (arr != NULL)) {
					int dummy = (int) arr;
					if (dummy & 7) {
						float temp1;
						for (int ii = 0; ii < DataLen; ii++) {
							memcpy (&temp1, &arr[ii], sizeof (double));
							temp[ii] = temp1;
						}
					}
					else
						for (int ii = 0; ii < DataLen; ii++)
					    		temp[ii] = arr[ii];
					if ( SetVariable(SiteNumber, (char *) VarName, temp, DataLen, type ) )
						status = Good;
					else
						status = SyntaxError;
				}
				if (temp != NULL)
					delete temp;
			}
		}
		if ( status != Good ) {
		    	char *dsp_error = GetError ();
		    	if ( (dsp_error != NULL) && (strlen (dsp_error) > 0) )
		    		reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Error, TMS_EC_Data, GetError () ) );
			else {
				char buff[512];
				buff[0] = '\0';
				switch ( status ) {
				case SyntaxError:
					sprintf ( buff, "%s : Incompatible data with variable.",  (char *) VarName );
					break;
				case Unsupported:
					sprintf ( buff, "%s : Unsupported data for variable.",  (char *) VarName );
					break;
				default:
					break;
				}
		    		reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Error, TMS_EC_Data, buff ) );
			}
		}
	}

	evTMSSemRelease(evTMSCalcSem);
#else
	reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_GetVariableFPacket
// -----------------------------------------------------------------------------------

evt_TMS_GetVariableFPacket::
evt_TMS_GetVariableFPacket(char *var_name, int site_number, char *reply_ptr) :
	evt_TMS_FunctionPacket( FPID_TMS_GetVariable ), SiteNumber( site_number),
	VarBlock( reply_ptr ), VarName( var_name ) { }

void evt_TMS_GetVariableFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	void *data_blk;
	LCOUNT len;
	WORD type;

	if( tms_function_debug ) {
		printf("GetVariable: (0x%08X)\n\tName: %s\n\tSite: %d\n\tReplyPtr: 0x%08X\n",
			this, (char*) VarName, SiteNumber, VarBlock );
	}

	//check for any still outstanding calc errors
	CheckForBackgroundCalcErrors( reply_packet );

	evTMSSemGrab(evTMSCalcSem);

	// Gives the compiler a context of where to put the code (This must be done
	//   FIRST so that everything has the proper context)
	SetCurrentHeadWr( TMSContext.TestHead() );

	DownloadDone(); 
    
	    // Read the data block and info
	data_blk = GetVariable( SiteNumber, VarName, &len, &type );
    
	    // Send our respective reply.
	if( data_blk == NULL ) {
	    if( tms_function_debug ) {
		printf("\t*** No variable matched (Error) ***\n");
	    }
	    int msg_len = 0;
	    if( GetError() )
		msg_len += strlen( GetError() );

	    char *msg_buf = (char*)malloc( (msg_len+256)*sizeof(char) );
	    if( !msg_buf )
		reply_packet.Add( evt_TMS_GetVariableReplyFPacket( TMS_EL_Error,
			          TMS_EC_Data, (char *)EV_NS( GetError() ) ) );
	    else {
		sprintf( msg_buf, "Can't find variable '%s', site %d\n", (char*)VarName, SiteNumber);
		
                if( GetError())
		    strcat( msg_buf, GetError());

		reply_packet.Add( evt_TMS_GetVariableReplyFPacket( TMS_EL_Error,
			          TMS_EC_Data, msg_buf ) );
		free(msg_buf);
	    }

            if( GetError())
                ClearError();

	} else {
	    reply_packet.Add( evt_TMS_GetVariableReplyFPacket( SiteNumber, VarBlock, len,
			      DSPInternalToTMSType ( (DataVarTypes) type, len ), data_blk ) );
	}

	evTMSSemRelease(evTMSCalcSem);
#else
	reply_packet.Add( evt_TMS_GetVariableReplyFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_GetVariableReplyFPacket
// -----------------------------------------------------------------------------------

// NOTE: We need to know what Mark needs back.
evt_TMS_GetVariableReplyFPacket::
evt_TMS_GetVariableReplyFPacket(int site_num, char *reply_ptr, int data_len,
		evt_TMS_VariableType var_type, void *data ) :
		evt_TMS_FunctionPacket( FPID_TMS_GetVariableReply ), SiteNumber( site_num ),
		VarBlock( reply_ptr ),
		DataLen( data_len ), VarType( var_type ) {

	// Set the pointer and length appropriately	
	VarData.SetPointer( (char*) data,
		evt_TMS_VariableSize[(var_type & ~VTYPE_Array) + 1] * data_len); 
}

evt_TMS_GetVariableReplyFPacket::
evt_TMS_GetVariableReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_GetVariableReply ), VarBlock( NULL ),
	DataLen( 0 ), VarType( VTYPE_Unknown ), VarData(NULL, 0),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_GetVariableReplyFPacket::
Execute(evt_TMSActionPacket &) {
	// NOTE: Do something, and also process errors	
#ifndef TMS
        if( ReplyError.ErrorLevel() != TMS_EL_None  ) {
	    evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
	}
	else {
	    evt_GetVariableReply (SiteNumber, VarType, VarData, DataLen);
	}
#endif
}


// -----------------------------------------------------------------------------------
// evt_TMS_ExportVariableFPacket
// -----------------------------------------------------------------------------------

evt_TMS_ExportVariableFPacket::
evt_TMS_ExportVariableFPacket(char *var_name, int site_number, int var_type) :
	evt_TMS_FunctionPacket( FPID_TMS_ExportVariable ), SiteNumber( site_number),
	TypeOfVar( var_type ), VarName( var_name ) { }

void evt_TMS_ExportVariableFPacket::
Execute(evt_TMSActionPacket &reply_packet) {
#ifdef TMS
	void *data_blk;
	LCOUNT len;
	WORD type;
	boolean ok = TRUE;
	LWORD bytelen;
        int   ftype;

	if( tms_function_debug ) {
		printf("ExportVariable: (0x%08X)\n\tName: %s\n\tSite: %d\n\tTypeOfVar: 0x%02X\n",
			this, (char*) VarName, SiteNumber, TypeOfVar );
	}

	CheckForBackgroundCalcErrors( reply_packet );
	
	evTMSSemGrab(evTMSCalcSem);

	// Gives the compiler a context of where to put the code (This must be done
	//   FIRST so that everything has the proper context)
	SetCurrentHeadWr( TMSContext.TestHead() );

	DownloadDone(); 

	// Read the data block and info
	data_blk = GetVariable( SiteNumber, VarName, &len, &type );

        ftype = TypeOfVar & ~VAR_VIDX;

	if( data_blk != NULL ) {
	    switch( type ) {

		case DV_FLOAT_VAR:
		    bytelen = len * sizeof(FLOAT);
		    if( ( ftype == VAR_FARR ) || ( ftype == VAR_FVAR && len == 1 ) )
			ok = TRUE;
		    break;

		case DV_DOUBLE_VAR:
		    bytelen = len * sizeof(DOUBLE);
		    if( ( ftype == VAR_DARR ) || ( ftype == VAR_DVAR && len == 1 ) )
			ok = TRUE;
		    break;

		case DV_INTEG_VAR:
		    bytelen = len * sizeof(LCOUNT);
		    if( ( ftype == VAR_IARR ) || ( ftype == VAR_IVAR && len == 1 ) )
			ok = TRUE;
		    break;

		default:
		    ok = FALSE;
		    break;

	    }

	    if( ok ) {
		reply_packet.Add( evt_TMS_ExportVariableReplyFPacket( SiteNumber, bytelen, data_blk ) );
	    }

	}
	else {

	    if( tms_function_debug ) {
		    printf("\t*** No variable matched (Error) ***\n");
	    }
            char *msg_buf = NULL;
            int   msg_len = 256;

            if( GetError())
                msg_len += ( strlen( GetError()) + 1 );

            msg_buf = (char*)malloc( msg_len*sizeof(char));

            if( !msg_buf )
                reply_packet.Add( evt_TMS_ExportVariableReplyFPacket( TMS_EL_Error, TMS_EC_Data, (char*)EV_NS( GetError() ) ) );
            else
                {
                sprintf( msg_buf, "Error while getting variable: '%s', site %d\n", (char*)VarName, SiteNumber );
                if( GetError() )
                    {
                    strcat( msg_buf, GetError());
                    }

                reply_packet.Add( evt_TMS_ExportVariableReplyFPacket( TMS_EL_Error, TMS_EC_Data, msg_buf ) );
                free( msg_buf );
                }
            if( GetError())
                ClearError();
	}

	evTMSSemRelease(evTMSCalcSem);
#else
	reply_packet.Add( evt_TMS_ExportVariableReplyFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
		"No implementation." ) );
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_ExportVariableReplyFPacket
// -----------------------------------------------------------------------------------

// NOTE: We need to know what Mark needs back.
evt_TMS_ExportVariableReplyFPacket::
evt_TMS_ExportVariableReplyFPacket(int site_num, int byte_len, void *data ) :
		evt_TMS_FunctionPacket( FPID_TMS_ExportVariableReply ), SiteNumber( site_num ),
		ByteLen( byte_len ) {

	// Set the pointer and length appropriately	
	VarData.SetPointer( (char*) data, ByteLen );
}

evt_TMS_ExportVariableReplyFPacket::
evt_TMS_ExportVariableReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_ExportVariableReply ), SiteNumber( -1 ),
	ByteLen( 0 ), VarData(NULL, 0), ReplyError(err_lvl, err_code, err) { }

void evt_TMS_ExportVariableReplyFPacket::
Execute(evt_TMSActionPacket &) {
	// NOTE: Do something, and also process errors	
#ifndef TMS
    extern char    *ev_ExportDPROVarBuffer;		//from DPROInterface.cxx
    extern int      ev_ExportDPROVarLen;		//from DPROInterface.cxx

    //free the buffer and set to NULL
    if( ev_ExportDPROVarBuffer ){
	free( ev_ExportDPROVarBuffer );
	ev_ExportDPROVarBuffer = NULL;
	ev_ExportDPROVarLen = 0;
    }

    //if any error - bail out
    if( ReplyError.ErrorLevel() != TMS_EL_None ) {
	evt_ReportError ( ReplyError.ErrorLevel(), ReplyError.ErrorCode(), ReplyError.ErrorString() );
	return;
    }

    ev_ExportDPROVarBuffer = (char*)malloc( ByteLen );
    if( ev_ExportDPROVarBuffer ){
	memcpy(ev_ExportDPROVarBuffer, VarData.Pointer(), ByteLen );
	ev_ExportDPROVarLen = ByteLen;
    }
    else {
	evt_ReportError( TMS_EL_Error, TMS_EC_Data, "evt_TMS_ExportVariableReplyFPacket: Memory allocation error\n" );
    }

#endif
}

evt_TMS_CompileResetFPacket::
evt_TMS_CompileResetFPacket() : evt_TMS_FunctionPacket( FPID_TMS_CompileReset ) { }

void evt_TMS_CompileResetFPacket::
Execute( evt_TMSActionPacket & )
{
#ifdef TMS

    CompileReset();
#endif
}

evt_TMS_RecompileAllFPacket::
evt_TMS_RecompileAllFPacket() : evt_TMS_FunctionPacket( FPID_TMS_RecompileAll ) { }

void evt_TMS_RecompileAllFPacket::
#ifdef TMS
Execute( evt_TMSActionPacket &reply_packet )
#else
Execute( evt_TMSActionPacket & )
#endif
{
#ifdef TMS
    int fail_flag = 0;

    if( tms_function_debug ) {
	printf( "RecompileAll: (0x%08X)\n", this );
    }

    evTMSSemGrab(evTMSCalcSem);

    //set test head
    SetCurrentHeadWr( TMSContext.TestHead() );

    //clear error log
    ClearError();

    if( !RecompileAllWr() ) {
	fail_flag = 1;
    }

    if( fail_flag || GetError() ){
	reply_packet.Add( evt_TMS_RecompileAllReplyFPacket( TMS_EL_Error, TMS_EC_Compile, GetError() ) );

	if( tms_function_debug ) {
	    printf( "\t***** Failed *****");
	}
    }

    evTMSSemRelease(evTMSCalcSem);

#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_RecompileAllReplyFPacket
// -----------------------------------------------------------------------------------

evt_TMS_RecompileAllReplyFPacket::
evt_TMS_RecompileAllReplyFPacket() : evt_TMS_FunctionPacket( FPID_TMS_RecompileAllReply )
	{ }

evt_TMS_RecompileAllReplyFPacket::
evt_TMS_RecompileAllReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_RecompileAllReply ),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_RecompileAllReplyFPacket::
Execute(evt_TMSActionPacket &) {
#if !defined(TMS)
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_CompileModuleFPacket
// -----------------------------------------------------------------------------------
evt_TMS_CompileModuleFPacket::
evt_TMS_CompileModuleFPacket( char *module_name ) : evt_TMS_FunctionPacket( FPID_TMS_CompileModule ),
    ModuleName( module_name ) { }

void evt_TMS_CompileModuleFPacket::
#ifdef TMS
Execute( evt_TMSActionPacket &reply_packet )
#else
Execute( evt_TMSActionPacket & )
#endif
{
#ifdef TMS
    int fail_flag = 0;

    if( tms_function_debug ) {
	printf("CompileModule: (0x%08X)\n\nModuleName:   %s\n", 
	        this, EV_NS( (char*)ModuleName ) );
    }

    evTMSSemGrab(evTMSCalcSem);

    //set current head
    SetCurrentHeadWr( TMSContext.TestHead() );

    //clear error log
    ClearError();

    if( !CompilePattern( (char*)ModuleName ) ) {
	fail_flag = 1;
    }

    if( fail_flag || GetError() ) {
	reply_packet.Add( evt_TMS_CompileModuleReplyFPacket( TMS_EL_Error, TMS_EC_Compile, GetError() ) );

	if( tms_function_debug ) {
	    printf( "\t***** Failed *****");
	}

    }

    evTMSSemRelease(evTMSCalcSem);
#endif
}

// -----------------------------------------------------------------------------------
// evt_TMS_CompileModuleReplyFPacket
// -----------------------------------------------------------------------------------

evt_TMS_CompileModuleReplyFPacket::
evt_TMS_CompileModuleReplyFPacket() : evt_TMS_FunctionPacket( FPID_TMS_CompileModuleReply )
	{ }

evt_TMS_CompileModuleReplyFPacket::
evt_TMS_CompileModuleReplyFPacket(evt_ErrorLevel err_lvl, evt_ErrorCode err_code,
	const char *err) : evt_TMS_FunctionPacket( FPID_TMS_CompileModuleReply ),
	ReplyError(err_lvl, err_code, err) { }

void evt_TMS_CompileModuleReplyFPacket::
Execute(evt_TMSActionPacket &) {
#if !defined(TMS)
	evt_ReportError (ReplyError.ErrorLevel (), ReplyError.ErrorCode (), ReplyError.ErrorString ());
#endif
}

