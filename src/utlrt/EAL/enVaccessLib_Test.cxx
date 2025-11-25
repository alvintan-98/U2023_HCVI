// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Test.cxx                                              *
// *                                                                               *
// *  Created:  03/01/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library command area API.   *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R6.0  03/01/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline      *
// *                                   for EVX development.                        *
// *********************************************************************************

#include <enVaccessLib.hxx>
#include "include/GhostExec.hxx"
#include "mtplib/generate_notification.hxx"
#include "include/Breakpoint.h"


static EV_MsgHeader EAL_package_header(ev_action, char *, int, int, int16 );

#define ENVIF_SENDER_ID 5

//extern const char *EV_Name_ev_action(int);
extern int16 sender_id;
extern int16 my_sender_id;
extern int16 my_command_id;


void EAL_test(bool instanceExecution)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_test()." );

   EV_MsgHeader package_header = EAL_package_header( EV_CENTRAL_DOTEST,NULL, 0, EV_CURTP->GetProgNumber(), 0);

   envif_do_test( package_header, instanceExecution);

   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_test()." );
}


void EAL_retest(bool instanceExecution, STS &)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_retest()." );
   
   EV_MsgHeader package_header = EAL_package_header( EV_CENTRAL_DORETEST,NULL, 0, EV_CURTP->GetProgNumber(), 0);

   envif_do_retest( package_header, instanceExecution );

   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_retest()." );
}

void EAL_pause(STS &)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_pause()." );
   
   tr_sp->is_paused = TRUE;
   
   // notify tester paused
   STS sts;
   GenerateStateNotification *notify = EV_CURTP->GetStateNotificationPtr();
   if (notify)
       notify->testerStateChange(EVX_TESTER_PAUSED, sts);
   if (!sts.ok())
       fprintf(stderr, "Error generating EVX_TESTER_PAUSED notification: %s\n", sts.msg());
   
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_pause()." );
}


void EAL_resume(STS &)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_resume()." );
   
   tr_sp->is_paused = FALSE;

   // notify tester resumed
   STS sts;
   GenerateStateNotification *notify = EV_CURTP->GetStateNotificationPtr();
   if (notify)
       notify->testerStateChange(EVX_TESTER_RESUMED, sts);
   if (!sts.ok())
       fprintf(stderr, "Error generating EVX_TESTER_RESUMED notification: %s\n", sts.msg());
           
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_resume()." );
}


void EAL_check_pause(BOOL &result, STS &)
{
   TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_check_pause().");
  
   result = tr_sp->is_paused;
      
   TR_DEBUG1(OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_check_pause() result = %d", result);
}


void EAL_reset(STS &)
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_reset()." );

   EV_MsgHeader package_header = EAL_package_header( EV_CENTRAL_DORESET,NULL, 0, EV_CURTP->GetProgNumber(), 0);

   envif_do_reset( package_header );

   TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_reset()." );
}


void EAL_check_reset(BOOL &resetOccured, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_check_reset().");
  resetOccured = FALSE;
  if((tr_sp->reset_flag == EVs_SOFT_RESET) || (tr_sp->reset_flag == EVs_HARD_RESET))
    resetOccured = TRUE;
  TR_DEBUG1(OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_check_reset() resetOccured=%d", resetOccured);
}



static EV_MsgHeader EAL_package_header(ev_action command,char * /* data */,int size, int progNum,int16 /* command_id */ )
{
//     TR_DEBUG3(EV_CENTRAL,BIT_4,0,"CentralCommand: Sending command=%s,size=%d,command_id=%d\n",
//                EV_Name_ev_action((int)command),size,command_id);
//     if (command == EV_CENTRAL_LOAD)
//         TR_DEBUG1(EV_CENTRAL,BIT_4,0,"                load file = %s", data);
    
//     if (tr_sp->central_port == 0)  {
//        tr_error_handler(CONTINUE,EV_CENTRAL,TR,"NOCENTRAL",0,__FILE__,__LINE__);
//        return FALSE;
//     }
//     static int port = 0;
//     static int fd = 0;
//     if (fd == 0) {
//         fd = get_central_socket();
//         if (fd == -1) return FALSE;
//         port = tr_sp->central_port;
//     }
//     else if (port != tr_sp->central_port)  {
//        close(fd);
//        fd = get_central_socket();
//        if (fd == -1) return FALSE;
//        port = tr_sp->central_port;
//     } 
    EV_MsgHeader header; 
    header.command = command;
    header.tcid = tr_sp->tcid;
    if (progNum < 0)
      header.progno = EV_CURTP->GetProgNumber();
    else
      header.progno = progNum;
    header.size = size;
    header.sender_id = my_sender_id;
    header.command_id = my_command_id;

    // Hardcode sender_id to a value greter than 1
    sender_id = ENVIF_SENDER_ID;

    return header;
//     if (write(fd,(const char *)&header,sizeof(header)) < 0) 
//         return FALSE;
//     if (size != 0)
//         write(fd,data,size);
//     return TRUE;
}



void EAL_set_break ( EVX_Filter value )
{
    SharedMemory::lock shmLock;

   EVX_SESSION_TYPE s_type = EV_CURTP->getSessionType();

   TR_DEBUG2 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_set_break (%d) session = %d", 
	       (int)value, (int)s_type );


   if( s_type == EVX_UNISON_SESSION_TYPE
       ) 
   {

    switch ( value )
    {
      case EVX_FilterOff :
        EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_Off ); 
        break;
  
      case  EVX_FilterTrigger :
      case  EVX_FilterOn :
        EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_On ); 
        break;
  
      case  EVX_FilterFail :
        EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_OnFail ); 
        break;
  
      case EVX_FilterClear :
        EV_CURTP->ClearAllBreakpoints();
    }
  }
}



void EAL_set_trace ( EVX_Filter value )
{
   SharedMemory::lock shmLock;

   switch ( value )
   {
      case EVX_FilterOff :
	EV_CURTP->SetTraceFilter(EV_FILTER_OFF);
	break;

      case  EVX_FilterOn :
	EV_CURTP->SetTraceFilter(EV_FILTER_ON );
	break;

      case  EVX_FilterFail :
	EV_CURTP->SetTraceFilter( EV_FILTER_FAIL_ONLY);
	break;

      case  EVX_FilterTrigger :
	EV_CURTP->SetTraceFilter( EV_FILTER_AS_TRIG);
	break;

   }


}




void EAL_set_datalog ( EVX_Filter value )
{
   SharedMemory::lock shmLock;

   switch ( value )
   {
      case EVX_FilterOff :
	EV_CURTP->SetDlogFilter(EV_FILTER_OFF);
	break;

      case EVX_FilterOn :
	EV_CURTP->SetDlogFilter(EV_FILTER_ON);
	break;

      case EVX_FilterTrigger :
	EV_CURTP->SetDlogFilter(EV_FILTER_AS_TRIG);
	break;

      case EVX_FilterFail :
	EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_ONLY);
	break;

      case EVX_FilterFailFunPat :
	EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_FUNPAT);
	break;

      case EVX_FilterFailFunWave:
	EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_FUNWAV);
	break;

   }
}




void EAL_getBreakpointList( EVX_BREAKPOINT_LIST &blist ) {

    SharedMemory::lock shmLock;
    UTL_BreakpointCore *utl_bcore = EV_CURTP->GetBreakpointCore();
    if(utl_bcore == NULL) return;

    TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_getBreakpointList()" );

    // The Global set of breakpoints can now contain Registered and Used.
    // Used is coming from code that is not in test context (entry points).
    // splice the list together and delete duplicate names.
    UTL_BreakpointList utl_glist = utl_bcore->GetList( UTL_BPL_RegisterAndUsed );

    EVX_BREAKPOINT brk;
    for( UTL_BreakpointList::const_iterator iter = utl_glist.begin();
            iter != utl_glist.end(); iter++ ) {

        brk.name = iter->name;
        brk.selected = iter->flags.selected ? TRUE : FALSE;

        blist.push_back( brk );
    }
}




void EAL_getBreakpointStatus( const char *name, BOOL &selected ) {

  TR_DEBUG2 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_getBreakpointStatus(%s,%d) ",
	      name? name:"", (int)selected );

    SharedMemory::lock shmLock;
    UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();

    selected = FALSE; // 125788 return without setting pass by ref value.

    if( utl_bset == NULL ) return;
    if( name == NULL ) return; // 125788 check this too

    selected = utl_bset->IsSelected( name ) ? TRUE : FALSE;
}




void EAL_setBreakpointStatus( const char *name, BOOL selected )
 {
   TR_DEBUG2 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_setBreakpointStatus (%s,%d)",
	       name?name:"", (int)selected );

    SharedMemory::lock shmLock;
    UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
    UTL_BreakpointCore *utl_bcore = EV_CURTP->GetBreakpointCore();

    if( utl_bset == NULL || utl_bcore == NULL ) return;
    if( name == NULL ) return; // 125788 check this too

    if( selected == TRUE ) {
        utl_bset->Select( name );
    } else {
        utl_bset->Deselect( name );
    }
}


void EAL_getBreakpointState(std::string &state)
{
  TR_DEBUG1 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_getBreakpointState (%s)",
	      (char*) state.c_str() );
  
    SharedMemory::lock shmLock;
    UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();

    if (utl_bset)
      state = utl_bset->GetToolString();
}


void EAL_set_override ( EVX_Filter value )       
{
   SharedMemory::lock shmLock;

   switch ( value )
   {
      case EVX_FilterOff :
	EV_CURTP->SetFailOverRideFilter(EV_FILTER_OFF);
	break;

      case EVX_FilterOn :
	EV_CURTP->SetFailOverRideFilter(EV_FILTER_ON);
	break;

      case EVX_FilterTrigger :
	EV_CURTP->SetFailOverRideFilter(EV_FILTER_AS_TRIG);
	break;

      case EVX_FilterFail :
	EV_CURTP->SetFailOverRideFilter(EV_FILTER_FAIL_ONLY);
	break;

   }
}


EVX_Filter EAL_get_break ()
{
   SharedMemory::lock shmLock;

   EVX_SESSION_TYPE s_type = EV_CURTP->getSessionType();
   TR_DEBUG2 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_get_break () session = %d state = %d ",
	       (int)s_type, (int)EV_CURTP->GetBreakFilter() );

   if( s_type != EVX_NO_SESSION_TYPE ) {
      switch ( EV_CURTP->GetBreakpointCore()->GetMode() )
      {
         case UTL_BPM_Off:
            return EVX_FilterOff;
      
         case UTL_BPM_On:
            return EVX_FilterOn;

         case UTL_BPM_OnFail:
            return EVX_FilterFail;
      }
   }
   return ( EVX_FilterOff);       //Added for Insure++
}



EVX_Filter EAL_get_trace ()
{
   SharedMemory::lock shmLock;

   switch (  EV_CURTP->GetTraceFilter() )
   {
      case EV_FILTER_OFF :
	return ( EVX_FilterOff);

      case EV_FILTER_ON :
	return ( EVX_FilterOn);

      case EV_FILTER_AS_TRIG :
	return ( EVX_FilterTrigger);

      case EV_FILTER_FAIL_ONLY :
	return ( EVX_FilterFail);
   }
   return ( EVX_FilterOff);      //Added for Insure++
}



EVX_Filter EAL_get_datalog ()
{
   SharedMemory::lock shmLock;

   switch (  EV_CURTP->GetDlogFilter() )
   {
      case EV_FILTER_OFF :
	return ( EVX_FilterOff);

      case EV_FILTER_ON :
	return ( EVX_FilterOn);

      case EV_FILTER_AS_TRIG :
	return ( EVX_FilterTrigger);

      case EV_FILTER_FAIL_ONLY :
	return ( EVX_FilterFail);

      case EV_FILTER_FAIL_FUNPAT :
	return ( EVX_FilterFailFunPat);

      case EV_FILTER_FAIL_FUNWAV :
	return ( EVX_FilterFailFunWave);
   }
   return ( EVX_FilterOff);    //Added for Insure++
}



EVX_Filter EAL_get_override ()
{
   SharedMemory::lock shmLock;

   switch ( EV_CURTP->GetFailOverRideFilter()  )
   {
      case EV_FILTER_OFF :
	return ( EVX_FilterOff);

      case EV_FILTER_ON :
	return ( EVX_FilterOn);

      case EV_FILTER_AS_TRIG :
	return ( EVX_FilterTrigger);
   }
   return ( EVX_FilterOff);    //Added for Insure++
}



/*This function is used for Cadence Compatibilty. 
*/
void EAL_execute_flow(evo_flow_entry_point entry_point, bool instanceExecution, STS &)
{
  if(entry_point != EVOF_NOT_ENTRY_POINT) {
    EV_Command(EXEC_FLOW_ENTRYPOINT, BaseSharedObjectPtr::SHMNULL(), entry_point, 0, 0, (instanceExecution)?1:0);
  }
}

/*This function is used for Cadence Compatibilty. 
*/
void EAL_execute_flow_with_reset(evo_flow_entry_point entry_point, STS &)
{
  if(entry_point != EVOF_NOT_ENTRY_POINT) {
    EV_Command(EXEC_FLOW_ENTRYPOINT_WITH_RESET, BaseSharedObjectPtr::SHMNULL(), entry_point, 0, 0, 0);
  }
}


/*This function is used for executing a flow with dlog/binning support
*/
std::optional<std::string_view> EAL_execute_test_flow(evo_flow_entry_point entry_point, bool instanceExecution, STS &)
{
  if(entry_point != EVOF_NOT_ENTRY_POINT) {

    TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Entering EAL_execute_test_flow()." );    

    EV_MsgHeader package_header = EAL_package_header( EV_CENTRAL_DOTEST,NULL, 0, EV_CURTP->GetProgNumber(), 0);    

    auto ret = envif_do_test( package_header, instanceExecution, entry_point);

    TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_execute_test_flow()." );
    return ret;
  }
  return "Invalid entry point";
}

/* This function is used to determine if a program has changed.
 */
void EAL_check_program_changed(BOOL &changeOccured, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_check_program_changed().");
  changeOccured = (BOOL)EV_CURTP->changed;
  ////////////////////////////////////////////////////////////////////////////
  //
  // :HACK:
  // In order to keep users from being harrassed about saving an encrypted 
  // test program (which isn't supported) when they unload a program from 
  // optool, we will say that the program has not changed if it is a
  // protected program. When we get to remote debug mode, make sure to 
  // prompt the user to (legitimately) save an edited program when they 
  // exit remote debug mode.
  //if (EV_CURTP->GetProtectedProgram())
  //    changeOccured = (BOOL)false;
  ///////////////////////////////////////////////////////////////////////////

  TR_DEBUG1(OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_check_program_changed() changeOccured=%d", changeOccured);
}


