/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
    Module: EV_Comm.cxx  - trillium's answer to IPC
    Created: 10-22-90 Jim Ward
    Purpose: Intertool commumication.
    Example: <show how it is used>
    Performance: ... interesting
    Bugs:   probably...
    Limitations & Side effects: Yes!
    Coding and Maintenance Information: See bugs
    History:
		10-23-90 jrw Initial version.
                09-15-99 jhj LTXun04604: Added Enhanced Test Tool.
                03-01-00 jhj LTXun07690: Moved tcid code to MTPLIB.
                04-09-07 VG  88214 add EV_Comm_Container and structure for object overlay

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <TestProg.hxx>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <mtplib/tcid.hxx>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <Xm/Xm.h>
#include "PatternLV.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

extern int ev_i_am_ghost;
extern Display *DisplayP;

// this is the dummy process to call if execlp ever fails
#define DUMMY_PROCESS "test"	

// this table maps ev_type to toolname_enum
// so we can spawn a tool from the BaseSymbol object
// use the new constructor that takes a WindowID and a BaseSymbol, then call examine()
// the table is in order so it may be indexed by ev_type
// -BB 3/3/2003
static EV_Comm_tool_ref type_to_tool_map[] = {
EVC_null,
EVC_device,		/* Loadboard object */
EVC_device,		/* PinGroup object */
EVC_levels,		/* Levels object */
EVC_pattern,		/* PatternGroup */
EVC_spec,		/* Spec object */
EVC_flow,		/* Flow object */
EVC_spec,		/* Param object */
EVC_device,		/* PinType object */
EVC_null,		/* operator variables */
EVC_plot_data,		/* EVO_Plot object */
EVC_null,		/* EVO_SymbolTable reserved word */
EVC_method,		/* mid test method */
EVC_spec,		/* EVO_Mask object */
EVC_test,		/* EVO_Test object */
EVC_trigger,		/* Trigger object */
EVC_device,		/* EVO_Pin object */
EVC_photo_edit,		/* EVO_Icon */
EVC_log,		/* LOG */
EVC_pseq,		/* EVO_PSeq object */
EVC_null,		/* TestProg object */
EVC_axis,		/* EVO_Axis object */
EVC_wf_capture,		/* EVO_WFCapture object */
EVC_pseq,		/* EVO_Thread object */
EVC_null,		/* evz_ZipperTable object */
EVC_hardware,		/* EVO_Hardware object */
EVC_null,		/* EVO_Search object */
EVC_method,		/* mid user func */
EVC_method,		/* mid dlog format */
EVC_method,		/* mid micro flow */
EVC_method,		/* mid ext intf */
EVC_null,		/* ev_type for object that is used only as a place holder in the symbol table */
EVC_pattern,		/* ev_type for the pattern object (D1/Q1).  */
EVC_pattern,		/* pattern load variation */
EVC_waveform,		/* EVO_WFTable object */
EVC_null,		/* EVO_MicroFlow object */ 
EVC_null,		/* EVO_SignalHeader class */
EVC_wfcell,		/* EVO_WFTable for WFCapture */
EVC_null,		/* EVO_ExtIntf object */
EVC_wafer,		/* EVO_WaferDescriptor */
EVC_flow,         	/* ev_type for the redesign flow object */
EVC_flow,          	/* ev_type for the subflow object */
EVC_flow,   		/* ev_type for the shared subflow object */
EVC_flow,         	/* ev_type for the flownode object */
EVC_flow,  		/* ev_type for the shared flownode object */
EVC_bin,              	/* ev_type for the bin object */
EVC_pinstate,		/* EVO_PinState object */
EVC_bin,		/* EVO_BinMap object */
EVC_break,		/* EVO_Suspend object */
EVC_margin, 		/* EVO_Margin object */
EVC_expr_context, 	/* EVO_ExprContext object */
EVC_null,		/* calibration */
EVC_memory,		/* memory descriptor */
EVC_bitmap,		/* memory bitmap */
EVC_device,		/* connection setup */
EVC_expr,               /* EVO_ExprObject object JT 12-03-98 */
EVC_objectmanager,      /* EVO_ExternalRef object RT 05-03-00 */
EVC_pattern,  	    	/* EVO_PatternMap object */
EVC_null,  		/* EVO_IgenSet, zantman on 8-6-1 */
EVC_etest,              /* EVO_ETest (enhanced test) object, jhj 2-9-01 */
EVC_pattern_debug,      /* EVO_PatternDebug object 5-28-03 VG */
EVC_gdt,                /* EVO_GDT object 6-17-06 VG */   
EVC_psetup,       /* EVO_PatSetup object 11-20-2006 MEM */       
EVC_ide, 		/* EVO_UTest (UTL test object MEM 09-19-2007 */      
EVC_null,		/* end types */
EVC_wfcell		/* waveform cell */	
};


// constructor for the class
EV_Comm_Container::EV_Comm_Container() : 
  BaseSharedObject(), 
  CommArray(BASE_SHMINFO),
  last_save_time(0L),
  last_load_time(0L),
  last_comm_time(0L)
{
  TR_DEBUG1 (COM,BIT_11,0,"EV_Comm_Container ctor = 0x%X", this );
}

// destructor for the class
EV_Comm_Container::~EV_Comm_Container()  
{
    int ii = 0, size = CommArray.GetSize();
    TR_DEBUG1 (COM,BIT_11,0,"EV_Comm_Container destructor = %d elems", size );
    for (ii = 0; ii < size; ii++)
    {
	EV_Comm *comm = CommArray[ii].dref();
	if (comm != NULL)
	{
	    delete comm;
	    comm = NULL;
	    CommArray[ii].SetNull(); 
	}
    }
}

// returns the number of elements in the container
int EV_Comm_Container::num_comm()
{
  return CommArray.LargestDefined() + 1; 
}

// returns the nth EV_Comm pointer in the container
EV_Comm* EV_Comm_Container::get_comm( int num )
{
  if ( num >= 0 && num < num_comm() )
    return (EV_Comm*) CommArray[num].dref();
  return NULL;
}  
 
// returns an EV_Comm that has a specific window id
EV_Comm* EV_Comm_Container::lookup_comm ( signed int inwid ) // find by child window id
{
  EV_Comm* got = NULL;
  int nn=0;
  for ( nn=0; nn<num_comm(); nn++) 
    {
      got = CommArray[nn].dref();
      if ( got )
	{
	  if ( got->get_child_wid() == inwid ) 
	    return got;
	}
    }
  return NULL;
}

// create a comm object for use in enVision tools.
EV_Comm* EV_Comm_Container::alloc_comm( EV_Comm *paren, long parid, EV_Comm_tool_ref typeOtool, BaseSymbol *bs )  
{
  TR_DEBUG4 (COM,BIT_11,0,"EV_Comm_Container::alloc_comm(0x%X, 0x%X, %d, 0x%X, %d)",
      paren, parid, (int)typeOtool, bs );
  EV_Comm *cx = NULL;
  if ( bs == NULL )
    {
      cx = new(BASE_SHMINFO) EV_Comm ( parid );
      if (cx)
	{
	  cx->set_tool_name ( typeOtool ); 
	  cx->set_parent_comm ( paren );
	}
    }
  else
  {
    cx = new(BASE_SHMINFO) EV_Comm ( parid, bs );
    cx->set_parent_comm ( paren ); 
  }
  
  set_comm_time(); // record the time of the latest alloc
  
  // find a spot for the append...
  int where = num_comm();
  CommArray[where] = *cx;
  
  return cx;
}  

// get and add parent to an EV_Comm object, for use where multiple
// parents can share a common child tool.
EV_Comm* EV_Comm_Container::reparent_comm( EV_Comm *newparen, long parid, EV_Comm_tool_ref ectr )  
{
  int nn = 0, num = num_comm();
  EV_Comm* evcm = NULL;
  TR_DEBUG3 (COM,BIT_11,0,"EV_Comm_Container::reparent_comm(0x%X, 0x%X, %d)", newparen, parid, (int)ectr );
  
  for ( nn=0; nn<num; nn++)
    {
      evcm = get_comm(nn);
      if (evcm)
	{
	  // if the parid == 0, then its freekin led again, go fish for the
	  // ev_comm with the 0 parid, and return that one.
	  if ( parid == 0 )
	    {
	      if ( evcm->get_parent_wid() == parid   // parent ids both == 0
		   && evcm->get_tool_name()          // has a tool name
		   && ( strcmp ( evcm->get_tool_name(), EV_Comm::EV_Comm_tool_refName(ectr)) == 0 ) )
		{
		  evcm->inc_usage_count(); // pump it up
		  evcm->reparent_wid (parid);
		  evcm->set_parent_comm ( newparen );
		  return evcm;  // and let it go
		}
	    }
	  else // otherwise...
	    {
	      // find a comm that matches the input spec, and co-parent & return it.
	      if ( evcm->get_parent_wid() != 0   // were not going to share led tools
		   && evcm->get_tool_name()      // has a tool name
		   && ( strcmp ( evcm->get_tool_name(), EV_Comm::EV_Comm_tool_refName(ectr)) == 0 ) )
		{
		  evcm->inc_usage_count(); // pump it up
		  evcm->reparent_wid (parid);
		  evcm->set_parent_comm ( newparen );
		  return evcm;  // and let it go
		}
	    }
	}
    }  
   
  // it may alloc if none match.
  evcm = alloc_comm ( newparen, parid, ectr ); 
  
  return evcm;
}  

// done with comm object 
void EV_Comm_Container::dealloc_comm(EV_Comm *oldcomm ) 
{
  TR_DEBUG1 (COM,BIT_12,0,"EV_Comm_Container::dealloc_comm(0x%X)", oldcomm );
  if (oldcomm == NULL) return; // dont do nothing

  // find it in the list, dec ref count. if its ref count == 0, remove.
  int nn = 0, num = num_comm();
  EV_Comm* parent = NULL;
  EV_Comm* evcm = NULL;

  for ( nn=0; nn<num; nn++) // scan to find it ...
    {
      evcm = get_comm(nn);
      if ( evcm == oldcomm ) // we found the comm we were looking for
	{
 	  if ( evcm->get_parent_comm() == NULL && evcm->get_child_pid() == 0 ) // or closed 0 tool
	    {
	      evcm->dec_usage_count(); // if a tool has been closed, and has no parent, dec again
	      TR_DEBUG4 (COM,BIT_12,0,"EV_Comm_Container::dealloc_comm() pid0 comm[%d] 0x%X, uc=%d, %s",
			  nn, evcm, evcm->get_usage_count(),
			 (char*)evcm->get_tool_name()?evcm->get_tool_name():"NULL" );
 	    }

 	  evcm->dec_usage_count(); // dec usage count
	  parent = oldcomm; // to look for children comms
	  TR_DEBUG4 (COM,BIT_12,0,"EV_Comm_Container::dealloc_comm(0x%X) matched comm[%d] uc=%d, %s",
		     oldcomm, nn, evcm->get_usage_count(), 
		     (char*)evcm->get_tool_name()?evcm->get_tool_name():"NULL" );
	}
    }
  
  for ( nn=0; nn<num; nn++) // scan to look for children of comm to remove
    {
      evcm = get_comm(nn);
      if ( evcm ) // we found a valid comm 
	{
 	  if ( evcm->get_parent_comm() != NULL && evcm->get_parent_comm() == parent ) // look for children
	    {
	      evcm->dec_usage_count(); // if a tool is still up on it, dec again
	      TR_DEBUG5 (COM,BIT_12,0,"EV_Comm_Container::dealloc_comm() comm[%d] 0x%X, uc=%d, %s, childof 0x%X",
			 nn, evcm, evcm->get_usage_count(),
			 (char*)evcm->get_tool_name()?evcm->get_tool_name():"NULL", parent );
 	    }
	}
    }
  
  for ( nn=num; nn>-1; nn--) // scan backwards to remove 0 ref count comms
    {
      evcm = get_comm(nn);  //lookup comm
      if ( evcm             // not NULL and 
	   && (evcm->get_usage_count() < 1 ) ) // usage count less than trip point
	{
	  TR_DEBUG3 (COM,BIT_12,0,"EV_Comm_Container::dealloc_comm() removing comm[%d] 0x%X %s",
		     nn, evcm, (char*)evcm->get_tool_name()?evcm->get_tool_name():"NULL" );
	  evcm->kill_child(); // close the tool hanging onto the ev_comm
	  CommArray[nn].SetNull(); 
	  CommArray.Squeeze(nn);  // squeeze location out of array
	  evcm->destruct_object(); // and remove the comm
	}
    }
}

// sent client message to all EV_Comm objects that have tools spawned.
void EV_Comm_Container::broadcast ( int16 i1, int16 i2, int16 i3, int16 i4)
{
  int nn = 0, num = num_comm();
  EV_Comm* evcm = NULL;
  TR_DEBUG5 (COM,BIT_11,0,"EV_Comm_Container::broadcast (%d,%d,%d,%d) to %d slots", i1,i2,i3,i4,num );

  for ( nn=0; nn<num; nn++)
    {
      evcm = get_comm(nn);
      if ( evcm )
	{
	  evcm->notify_child( i1, i2, i3, i4 );
	}
    }
}

// capture the load time
void EV_Comm_Container::set_load_time ()
{
  last_load_time = time(NULL);
}

//capture the save time
void EV_Comm_Container::set_save_time () 
{
  last_save_time = time(NULL);
}

// capture time of the last alloc request
void EV_Comm_Container::set_comm_time () 
{
  last_comm_time = time(NULL);
}

void EV_Comm_Container::DumpDebug()
{
  int nn = 0, num = num_comm();
  EV_Comm* evcm = NULL;
  struct tm *clock= NULL;
  char *atm = NULL;
  char acb[32];
  tm t;

  fprintf ( stderr, "EV_Comm_Container() 0x%tX, %d elements\n", (uintptr_t)this, num ); // 32_to_64_porting

  clock = localtime_r (&last_load_time, &t );
  if (clock)
    atm = asctime_r(clock, acb);
  if ( last_load_time != 0 && atm)
      fprintf ( stderr, "last_load_time = (%ld) %s",last_load_time, atm ); // 32_to_64_porting
  else fprintf ( stderr, "last_load_time = unset\n" );

  clock = localtime_r (&last_save_time, &t );
  if (clock)
    atm = asctime_r(clock, acb);
  if ( last_save_time  != 0 && atm)
      fprintf ( stderr, "last_save_time = (%ld) %s",last_save_time, atm ); // 32_to_64_porting
  else fprintf ( stderr, "last_save_time = unset\n" );

  clock = localtime_r (&last_comm_time, &t );
  if (clock)
    atm = asctime_r(clock, acb);
  if ( last_comm_time != 0 && atm)
      fprintf ( stderr, "last_comm_time = (%ld) %s",last_comm_time, atm ); // 32_to_64_porting
  else fprintf ( stderr, "last_comm_time = unset\n" );

  for ( nn=0; nn<num; nn++)
    {
      fprintf ( stderr, "[%03d] = ", nn );
      evcm = get_comm(nn);
      if ( evcm )
	evcm->DumpDebug();
      else fprintf ( stderr, "NULL\n" );
    }
}



/////////////////////////////////////////////////////////////////////
EV_Comm::
EV_Comm (long wid) :
  BaseSharedObject(),
  parent_wn(*this), 
  child_wn(*this),
  child_wid(0),
  child_top_wid(0),
  child_pid(0),
  custom_data(),
  dtype(EV_COMM_DTYPE_START),
  object_type( EV_NOTHING),
  pending_child(FALSE),
  uif_arg1(0),
  uif_arg2(0),
  uif_arg3(0),
  uif_optarg1(),
  uif_optarg2(),
  uif_optarg3(),
  view_site (1),
  do_unicon(0),  // mode defaulted to off,  10-22-93 VG
  usage_count(1), // start from 1, begin to use it 
  iparent_comm((EV_Comm*)NULL)
{
  TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::EV_Comm(wid = 0x%X) 0x%X...............", wid, this);
  tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);
  
  if ( wid > 0 ) // allow 2 way communication if parent passes wid.
    {
      parent_top_wid = wid;
      parent_wid = wid;        // assign wid
      parent_wn.Register(wid); // hookup window_notifies
    }
  else // LTXun05502, if no wid is passed, de-feature the 2
    {  // way communication, allow only messages outward.
      parent_top_wid = 0;  
      parent_wid = 0;  // 7-14-99 VG
    }
  custom_data.SetNull();
  tool_name.SetNull();
  object_name.SetNull();
  object_ptr.SetNull();
  
  if ( DisplayP != NULL )
    {
      char *option = XGetDefault ( DisplayP, "enVision", "unIconTools" );
      if ( option )
	if (  option[0] == 'T' ||  option[0] == 't' 
	      || option[0] == 'Y' ||  option[0] == 'y' 
	      ||  option[0] == '1' )
	  do_unicon = 1;  // mode enabled 
    }
  TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::EV_Comm 0x%X...............", this);
}

// a little more convenient... -BB
EV_Comm:: EV_Comm (long wid, BaseSymbol *obj) 
  : 
  BaseSharedObject(), 
  parent_wn(*this), 
  child_wn(*this),
  child_wid(0),
  child_top_wid(0),
  child_pid(0),
  custom_data(),
  tool_name(),
  dtype(EV_COMM_DTYPE_START),
  object_name((obj != NULL ? obj->GetFullName() : NULL),BASE_SHMINFO),
  object_ptr(obj),
  object_type(obj != NULL ? obj->GetType() : (ev_type)NULL ),
  pending_child(FALSE),
  uif_arg1(0),
  uif_arg2(0),
  uif_arg3(0),
  uif_optarg1(),
  uif_optarg2(),
  uif_optarg3(),
  view_site (1),
  do_unicon(0), // mode defaulted to off,  10-22-93 VG
  usage_count(1), // start from 1, begin to use it 
  iparent_comm((EV_Comm*)NULL) 
{
    
  TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::EV_Comm(wid = 0x%X) 0x%X...............", wid, this);
  tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);
  
  if ( wid > 0 ) // allow 2 way communication if parent passes wid.
    {
      parent_top_wid = wid;
      parent_wid = wid;        // assign wid
      parent_wn.Register(wid); // hookup window_notifies
    }
  else // LTXun05502, if no wid is passed, de-feature the 2
    {  // way communication, allow only messages outward.
      parent_top_wid = 0;
      parent_wid = 0;  // 7-14-99 VG
    }
  if ( DisplayP != NULL )
    {
      char *option = XGetDefault ( DisplayP, "enVision", "unIconTools" );
      if ( option )
	if (  option[0] == 'T' ||  option[0] == 't' 
	      || option[0] == 'Y' ||  option[0] == 'y' 
	      ||  option[0] == '1' )
	  do_unicon = 1;  // mode enabled 
    }
  TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::EV_Comm 0x%X...............", this);

  // this is needed for spawn
  if(obj != NULL ) set_tool_name( obj->GetType() );
}

/////////////////////////////////////////////////////////////////////
EV_Comm::
~EV_Comm ()   
{
  TR_DEBUG2 (COM,BIT_1,0,"ENTER EV_Comm::~EV_Comm 0x%X...............%s",
	     this,tool_name.GetStringSafe());
  parent_wn.ClearWindowIdList(); // get rid of pesky window ids.
  child_wn.ClearWindowIdList();
  //////////// DESTRUCT the tool_name ///////////////
  if (!tool_name.IsNull())
    tool_name.free();
  //////////// DESTRUCT the object_name ///////////////
  if (!object_name.IsNull())
    object_name.free();
  TR_DEBUG0 (COM,BIT_1,0,"EXIT EV_Comm::~EV_Comm...............");
}

// static convience function 88214
const char *EV_Comm::EV_Comm_tool_refName(EV_Comm_tool_ref toolname_enum ) 
{
  switch (toolname_enum ) // initialize it 1 time 3-29-95 VG
    {
    case EVC_axis : return "axisTool";
    case EVC_bin :  return "TestTool";   
    case EVC_config : return "configurationTool";   
    case EVC_dataviewer : return "dataViewer";   
    case EVC_device : return "packageTool";   
    case EVC_error : return "errorTool";   
    case EVC_expr : return "expressionTool";  // new one 10-16-94 VG
    case EVC_flow : return "flowTool";  // new name 3-29-95 VG
    case EVC_hardware : return "hardwareTool";  // new name 12-7-95 VG 
    case EVC_levels : return "levelsTool";   
    case EVC_log : return "logTool";   
    case EVC_method : return "methodTool";   
    case EVC_objectmanager : return "objectManagerTool";   
    case EVC_operator : return "operatorTool";   
    case EVC_pattern :  return "patternTool";   
    case EVC_pattern_edit : return "patternTool";   
    case EVC_photo_edit : return "dticon -file";   
    case EVC_plot_data : return "plotDataTool";   
    case EVC_plot_view2d : return "plotViewTool";   
    case EVC_pseq : return "PatternSequenceTool";   
    case EVC_spec : return "specTool";   
    case EVC_test : return "TestTool";   // 97500 03-30-2005 MEM
    case EVC_trigger : return "triggerTool";   
    case EVC_vary : return "varyTool";   
    case EVC_wf_capture : return "captureTool";   
    case EVC_wafer : return "wafermapTool";   
    case EVC_waveform : return "waveformTool";   
    case EVC_wfcell : return "wfcellTool";   
    case EVC_pinstate : return "pinStateTool";
    case EVC_margin : return "marginTool";
    case EVC_expr_context : return "exprContextTool";
    case EVC_break : return "breakTool"; // LTXsj22102, 7-17-98 VG 
    case EVC_memory : return "memoryTool";  // LTXsj22493 9-9-98 VG
    case EVC_bitmap : return "bitmapTool";  // LTXsj22493 9-9-98 VG 
    case EVC_etest : return "TestTool"; // 97500 03-30-2005 MEM
    case EVC_reserved : break; // reserved for xterm 
    case EVC_pattern_debug : return "patternDebugTool"; //74288 5-30-03 VG   
    case EVC_gdt : return "graphicalDebugTool";  
    case EVC_psetup: return "patternSetupTool"; // 111292 11-20-06 MEM
    case EVC_ide : return "TestTool"; // 127124
    case EVC_spare_09 : return "spareTool9";   
    case EVC_spare_10 : return "spareTool10";   
    case EVC_smcplus : return "smcplus"; 
    case EVC_last_tool : return "lastTool";   
    case EVC_null : return "";
    }
 return "";
}

void EV_Comm:: set_tool_name ( EV_Comm_tool_ref toolname_enum ) // sets child tool name (used in spawning child tool)
{                                          // To centralize access to the strings for the toolnames, added 8-11-94 VG
  int tool = (int)toolname_enum; 
  TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_tool_name ( %d )", tool );
  const char *tname = EV_Comm_tool_refName  (toolname_enum ); // initialize it 1 time 3-29-95 VG
  tool_name.strcpy( get_pure_tool(tname), BASE_SHARED_SHMINFO );
  TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_tool_name () = %s", tool_name.GetStringSafe() );
}

// set the tool name based on ev_type
// -BB
void EV_Comm:: set_tool_name ( ev_type type ) 
{
	set_tool_name(type_to_tool_map[type]);
}


/////////////////////////////////////////////////////////////////////
void EV_Comm::
register_child (long wid)   
{
    TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::register_child (wid = %X)", wid);
    //    usage_count++;
    set_child_wid(wid);
    child_wn.Register(wid);	
    if (pending_child)			// clear pending child tool flag.
	pending_child = FALSE;
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::register_child 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
unregister_child (long wid)   
{
    TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::unregister_child(wid = %X)",wid);
    
    child_wn.ClearWindowIdList(); // blast the list, there will only ever be 1 child	
    set_child_wid( 0 );
    set_child_top_wid ( 0 ); // well do this too 6-19-92 VG

    // Do not put any code after here.
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::unregister_child 0x%X...............", this);
}
/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_child_pid (int pid)   
{
  TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_child_pid(pid = %d) uc = %d ", pid, get_usage_count());
  
  if ( pid != child_pid && pid > 0 ) // we got parented
    inc_usage_count();
  
  if ( pid == 0 ) // the child tool has gone away for now, it may come back
    set_child_wids (0,0);
  
  child_pid = pid;
  TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::set_child_pid 0x%X  uc = %d ...............",this, get_usage_count());
}

/////////////////////////////////////////////////////////////////////
int EV_Comm::
get_child_pid()          
{
	TR_DEBUG2 (COM,BIT_0,0,"EV_Comm::get_child_pid() uc=%d RETURNING child_pid = %d", get_usage_count(),child_pid);
	return child_pid;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_child_wid (long wid) 
{
	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_child_wid(wid = %X), was %X", wid, child_wid);
	child_wid = wid;
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_child_wid 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
long EV_Comm::
get_child_wid()
{
	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::get_child_wid() RETURNING child_wid = %X",child_wid);
	return child_wid;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_custom_dtype(ev_comm_dtype type_data)
{
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_custom_dtype (type_data = %d)",type_data);
	dtype = type_data;
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_custom_dtype 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
ev_comm_dtype EV_Comm::
get_custom_dtype()
{
	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::get_custom_dtype() RETURNING dtype = %d",dtype);
	return dtype;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_custom_data (const BaseSharedObject *cdata)
{
	TR_DEBUG0 (COM,BIT_0,0,"ENTER EV_Comm::set_custom_data...............");
	custom_data = cdata;
	TR_DEBUG1 (COM,BIT_0,0,"cdata = %s",custom_data.to_cmd_line());
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_custom_data 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
BaseSharedObject* EV_Comm::  
get_custom_data ()          
{
	TR_DEBUG0 (COM,BIT_0,0,"ENTER EV_Comm::get_custom_data...............");
	TR_DEBUG1 (COM,BIT_0,0,"RETURNED custom_data = %s",custom_data.to_cmd_line());
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::get_custom_data 0x%X...............", this);
	return custom_data.dref();
}


/////////////////////////////////////////////////////////////////////
long EV_Comm::
get_parent_wid ()
{
	TR_DEBUG1(COM,BIT_0,0,"EV_Comm::get_parent_wid RETURNING parent_wid = %X",parent_wid);
	return parent_wid;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_parent_wid (long wid)
{
	if ( parent_wn.AmIRegistered(parent_wid) ) 
		parent_wn.UnRegister(parent_wid);

	if ( wid > 0 )
		parent_wn.Register(wid); 

	parent_top_wid = wid;
	parent_wid = wid;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_tool_name (const char *toolname)
{
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_tool_name(%s)...............",(char *)toolname?toolname:"NULL");
	// (temporary, I will remove after the new pattern tool is tested -- M. Edel)
	if (!strcmp(toolname, "patternTool") && getenv("OLD_PATTERN_TOOL") != NULL)
	    toolname = "oldPatternTool";
	tool_name.strcpy( get_pure_tool( toolname ), BASE_SHARED_SHMINFO);
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_tool_name 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
char *EV_Comm::
get_tool_name ()
{
   TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::get_tool_name %s 0x%X...............", tool_name.GetStringSafe(), this);
   return (char*)tool_name;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_object_name (char *objname)
{
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_object_name (%s)",objname?objname:"NULL");
	object_name.strcpy(objname, BASE_SHARED_SHMINFO);	
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_object_name 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
set_object_type (ev_type objecttype)
{
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_object_type(%d)",objecttype);
	object_type = objecttype;
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_object_type 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
BaseSharedObject* EV_Comm::
get_object_ptr ()
{
	TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::get_object_ptr 0x%X 0x%X ...............",object_ptr.dref(), this );
	return object_ptr.dref();
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
notify_child (int16 p1, int16 p2, int16 p3, int16 p4)
{
	TR_DEBUG5 (COM,BIT_0,0,"ENTER EV_Comm::notify_child 0x%X p1,p2,p3,p4 = %d, %d, %d, %d",this, p1,p2,p3,p4);
	child_wn.Notify(p1,p2,p3,p4);
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::notify_child 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
notify_parent (int16 p1, int16 p2, int16 p3, int16 p4)
{
	TR_DEBUG5 (COM,BIT_0,0,"ENTER EV_Comm::notify_parent 0x%X  p1,p2,p3,p4 = %d, %d, %d, %d",this,p1,p2,p3,p4);
	if ( parent_wid > 0 ) // LTXun05502
	  parent_wn.Notify(p1,p2,p3,p4);
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::notify_parent 0x%X...............", this);
}

/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
spawn_child (char *toolname, char *objectname, ev_type objecttype)
{
  	pid_t return_val = 0;

	TR_DEBUG4(COM,BIT_0,0,"ENTER EV_Comm::spawn_child 0x%X toolname = %s, objectname = %s, objecttype = %d",
			this, toolname?toolname:"NULL",objectname?objectname:"NULL",objecttype);
	if (toolname != NULL)
	{
		set_tool_name(toolname);
		if (objectname != NULL)
		{
			set_object_name (objectname);
			if ((objecttype > EV_NOTHING) && (objecttype < EV_END_TYPES))
			{
				set_object_type (objecttype);
				BaseSymbol *objectptr = (BaseSymbol *)TR_FindSymbol (objectname,objecttype);
				if (objectptr != NULL)
				{
				    return_val = spawn_child(objectptr);
				}
				else
				  return 0; // just deliver the news, dont punish too.
//         			  tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
//                                        0,__FILE__,__LINE__, "EV_Comm::spawn_child Error: objectptr is NULL");
			}
			else
			  return 0; // just deliver the news, dont punish too.
//         		  tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
//                               0,__FILE__,__LINE__, "EV_Comm::spawn_child Error: objecttype is INVALID");
		}
		else
		  return 0; // just deliver the news, dont punish too.
//         	  tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
//                         0,__FILE__,__LINE__, "EV_Comm::spawn_child Error: objectname is NULL");
	}
	else
	  return 0; // just deliver the news, dont punish too.
//           tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
//                         0,__FILE__,__LINE__, "EV_Comm::spawn_child Error: toolname is NULL");
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::spawn_child: return_val = %d",return_val);
	return return_val;	
}

/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
spawn_child_no_obj ()
{
  pid_t return_val = 0;
  char buf[30], intbuf[20], namebuffer[PATH_MAX];
  sprintf( intbuf, "%d", tr_sp->tcid );	/* Must do before the fork (shared memory connections are lost on a fork). */

  TR_DEBUG4 (COM,BIT_1,0,"Enter EV_Comm::spawn_child_no_obj: execlp( %s,-shmptr, %s, +C, %s ) 0x%X",
             tool_name.GetStringSafe(), to_cmd_line(), intbuf, this );
    if ((char*)tool_name != NULL)
    {
    	object_ptr.SetNull();
        int pid = 0;
        {
           SharedMemory::lock shmLock;
           sprintf(buf, "%d", (EV_CURTP->GetProgNumber() & EVX_MAX_KEY_OFFSET));
        }
        if ((pid = (int)fork()) == 0)  {
           if (ev_i_am_ghost)  {  //tools' io should not be the same as ghost's
               int fd = open("/dev/tty", O_RDWR, NULL );
               if (fd > 0) {
                   close(1);
                   dup(fd);
                   close(2);
                   dup(fd);
                   for (int ii = 3; ii < 6; ii++)
                        close(ii);
               }
           }
           if ( TR_DEBUG ( COM, BIT_30, 0 )  ) // 8-12-94 VG
           {
              TR_DEBUG0 ( COM, BIT_30, 0, "\n*************** EV_Comm::spawn_child_no_obj() BIT_30 is turned on! ****************" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* This will cause all tools spawned, to be done so under dbx. You will have to     *" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* paste the following information into the xterm running dbx. Some things will     *" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* not work as usual when this is done. The comm object will spawn a new xterm per  *" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* request, because the child pid is not registered in the EV_Comm. Also no Client  *" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* Messages can be passed between the two tools. You will have to quit dbx manually *" );
              TR_DEBUG0 ( COM, BIT_30, 0, "* And have a nice day, and paste this line...                                      *\n" );
              TR_DEBUG3 ( COM, BIT_30, 0, "run +P %s -shmptr %s +C %s\n", buf, to_cmd_line(), intbuf );
              TR_DEBUG0 ( COM, BIT_30, 0, "************************************************************************************\n\n" );
              sprintf ( namebuffer, "%s", EV_NS(tr_find_file( getenv("PATH"), tool_name )) );
              execlp( "xterm", "xterm", "-e", "dbx", namebuffer, (char *)NULL );
           }
           else {
	      sprintf ( namebuffer, "%s", EV_NS(tr_find_file( getenv("PATH"), tool_name )) );
              execlp( namebuffer, (char*)tool_name, "+P", buf, "-shmptr", to_cmd_line(), "+C", intbuf, (char *)NULL );
           }
	   perror("execl");
	   EV_WARNING1(FALSE,"EV_Comm::spawn_child_no_obj() tool_name(%s) execlp failed!\n", (char *) tool_name);
		// This portion of the code will never be accessed unless something like
		// tool_name not found will this ever be done. In that case, if this routine returns
		// to the parent process and exits, it will confuse the parent process. So 
		// the best way to handle this is to do a dummy execlp() that way it'll never return.
	   set_child_pid(0);
           execlp( DUMMY_PROCESS, DUMMY_PROCESS, (char *)NULL );
        } else {
           set_child_pid(pid);
           return_val = pid;
        }
    }
    else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::spawn_child_no_obj Error: toolname is NULL");
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::spawn_child_no_obj: return_val = %d",return_val);
    return return_val;
}

/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
spawn_child (const BaseSharedObject *object)
{
  pid_t return_val = 0; 
  char buf[30], intbuf[20], namebuffer[PATH_MAX];

  sprintf (intbuf, "%d", tr_sp->tcid) ;	/* Must do before the fork (shared memory connections are lost on a fork). */
  { 
       SharedMemory::lock shmLock;
       sprintf(buf,"%d",(EV_CURTP->GetProgNumber() & EVX_MAX_KEY_OFFSET));
  }

  TR_DEBUG4 (COM,BIT_0,0,"Enter EV_Comm::spawn_child: execlp(%s,-shmptr,%s,+C,%s) 0x%X",
             tool_name.GetStringSafe(), object ? object->to_cmd_line() : "", intbuf, this);

	if ((char*)tool_name != NULL) 
	{
		if (object != NULL)
		{
		     object_ptr = *object;	// store BaseSharedObject pointer
		     int pid = 0;
		     if (pending_child) return TRUE;	// if pending_child just return
		     if ( ( pid = (int)fork() ) == 0 )  
		     {
           		if (ev_i_am_ghost)  {  //tools' io should not be the same as ghost's
               			int fd = open("/dev/tty", O_RDWR, NULL);
               			if (fd > 0) 
				{
               			   close(1);
                   		   dup(fd);
                   		   close(2);
                   		   dup(fd);
                   		   for (int ii = 3; ii < 6; ii++)
                       			 close(ii);
               			}
          		 }

                         if ( TR_DEBUG ( COM, BIT_30, 0 )  ) // 8-12-94 VG
                         {
                            TR_DEBUG1 ( COM, BIT_30, 0, "%c", 7 );
                            TR_DEBUG0 ( COM, BIT_30, 0, "\n****************** EV_Comm::spawn_child() BIT_30 is turned on! ********************" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* This will cause all tools spawned, to be done so under dbx. You will have to     *" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* paste the following information into the xterm running dbx. Some things will     *" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* not work as usual when this is done. The comm object will spawn a new xterm per  *" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* request, because the child pid is not registered in the EV_Comm. Also no Client  *" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* Messages can be passed between the two tools. You will have to quit dbx manually *" );
                            TR_DEBUG0 ( COM, BIT_30, 0, "* And have a nice day, and paste this line...                                      *\n" );
                            TR_DEBUG3 ( COM, BIT_30, 0, "run +P %s -shmptr %s +C %s\n", buf, to_cmd_line(), intbuf );
                            TR_DEBUG0 ( COM, BIT_30, 0, "************************************************************************************\n\n" );
                            TR_DEBUG1 ( COM, BIT_30, 0, "%c", 7 );
                            sprintf ( namebuffer, "%s", EV_NS(tr_find_file( getenv("PATH"), tool_name )) );
                            execlp( "xterm", "xterm", "-e", "dbx", namebuffer, (char *)NULL );
                         }
                         else
			 {
			     sprintf ( namebuffer, "%s", EV_NS(tr_find_file( getenv("PATH"), tool_name )) );
			     execlp( namebuffer, (char*)tool_name, "+P", buf, "-shmptr", to_cmd_line(), "+C", intbuf, (char *)NULL );
			 }
		    	perror("execl");
				EV_WARNING1(FALSE,
					"EV_Comm:: tool_name(%s) execlp failed!\n", 
					(char *) tool_name);
				// This portion of the code will never be accessed 
				// unless something like tool_name not found will 
				// this ever be done. In that case, if this routine 
				// returns to the parent process and exits, it will 
				// confuse the parent process. So the best way to handle 
				// this is to do a dummy execlp() that way it'll never 
				// return.
		       	set_child_pid (0);
		       	execlp( DUMMY_PROCESS, DUMMY_PROCESS, (char *)NULL );
	        } 
		else  
		{
             		set_child_pid (pid); 
			pending_child = TRUE;
        		return_val = pid;
           	}
	    }
	    else
        	tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                    0,__FILE__,__LINE__, 
			"EV_Comm::spawn_child Error: object pointer is NULL");
	}
	else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
           0,__FILE__,__LINE__, "EV_Comm::spawn_child Error: tool_name is NULL");
	TR_DEBUG1 (COM,BIT_0,0,
		"EXIT EV_Comm::spawn_child: return_val = %d",return_val);
	return return_val;
}

/////////////////////////////////////////////////////////////////////
void EV_Comm::
kill_child ()
{
    TR_DEBUG3 (COM,BIT_0,0,"ENTER EV_Comm::kill_child() 0x%X, wid=0x%X pid=%d",
	       this, child_wid, get_child_pid());
    if ( get_child_pid() != 0 )
    {
	if ( kill ( get_child_pid(), 0 ) == 0 ) // child pid exists
	{
	    if ( get_child_wid() != 0 )
	    {
		notify_child(EV_QUIT);
	    }
	}
    }
//     usage_count--;
//     if (usage_count == 0)
// 	destruct_object();
    
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::kill_child() 0x%X", this);
}
/////////////////////////////////////////////////////////////////////
boolean EV_Comm::
set_object_ptr (const BaseSharedObject *objectptr)
{
    boolean return_val = FALSE;
    TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_object_ptr(BaseSharedObject *objectptr = 0x%X)", objectptr);
    if (objectptr != NULL)
    {
	object_ptr = *objectptr;
        return_val = TRUE;
    }
    else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::set_object_ptr Error: objectptr is NULL");
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_object_ptr: return_val = %d",return_val);
    return return_val;
}


/////////////////////////////////////////////////////////////////////
void EV_Comm::
change_object ()
{
    TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::change_object() 0x%X...............",this);
    pop_child(DisplayP);
    notify_child (EV_CHANGE);
    TR_DEBUG0 (COM,BIT_0,0,"EXIT EV_Comm::change_object()................");
}

/////////////////////////////////////////////////////////////////////
boolean EV_Comm::
change_object (char *objectname)
{
 	boolean return_val = FALSE;
	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::change_object (char *objectname = %s) 0x%X",objectname?objectname:"NULL", this);
	if (objectname != NULL)
	{
		set_object_name(objectname);
		BaseSymbol *objectptr = (BaseSymbol *)TR_FindSymbol (objectname,object_type);
		object_ptr = *objectptr;	// convert it to a shmptr and save it
		return_val = TRUE;
    		pop_child(DisplayP);
		notify_child (EV_CHANGE);
	}
	else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::change_object Error: objectname is NULL");
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::change_object: return_val = %d",return_val);
	return return_val;
}

/////////////////////////////////////////////////////////////////////
boolean EV_Comm::
change_object (const BaseSharedObject *objectptr)
{
    boolean return_val = FALSE;
    TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::change_object(BaseSharedObject *objectptr = 0x%X) 0x%X",objectptr,this);
    if (objectptr != NULL)
    {
        set_object_ptr(objectptr);
        return_val = TRUE;
    	pop_child(DisplayP);
        notify_child (EV_CHANGE);
    }
    else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::change_object Error: objectptr is NULL");
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::change_object: return_val = %d",return_val);
    return return_val;
}

/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
examine_object (char *objectname,ev_type obj_type)
{
    pid_t return_val = FALSE;
    TR_DEBUG3 (COM,BIT_0,0,
      "ENTER EV_Comm::examine_object(objectname = %s, obj_type = %d ) 0x%X",
          objectname?objectname:"NULL", obj_type, this);
    if (objectname != NULL)
    {
            // This next section of code was brought to the uif departments
            // attention by Todd Kemmerling, and if it works as expected, will
            // greatly reduce the number of remaining Bad Window Xerrors that
            // enVision still gets. 
            if ( get_child_pid() != 0 ) // pid is alive, check it, 5-16-94 VG
            {
               if ( kill ( get_child_pid(), 0 ) == -1 ) // clean up this mess
               {
                  TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::examine_object(), pid was dead, cleaning up." );
                  set_child_wid ( 0 );
                  set_child_top_wid ( 0 );
                  set_child_pid ( 0 );
               }
            }

            if ( get_child_wid() == 0 ) // test if child tool is already up
            {
		return_val = spawn_child((char*)tool_name,objectname,obj_type);
                if (return_val == 0 )
        			tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::examine_object Error: spawn_child failed");
            }
            else  // child tool was already up so just change object
            {
                if ( change_object(objectname) == TRUE)
                	return_val = get_child_pid();
                else
        			tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                       0,__FILE__,__LINE__, "EV_Comm::examine_object Error: change_object failed");
            }
	}
	else
        tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::examine_object Error: objectname was NULL");

    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::examine_object: return_val = %d",return_val);
    return return_val;
}
/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
examine_object (const BaseSymbol *objectptr)
{
  if (!stgcore::PrivacyWrappers::IsPartialDisplayAccessAllowed(objectptr))
    return 0;
  return examine_object(static_cast<const BaseSharedObject*>(objectptr));
}

pid_t EV_Comm::
examine_object (const Expr *objectptr)
{
  if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(objectptr))
    return 0;
  return examine_object(static_cast<const BaseSharedObject*>(objectptr));
}

pid_t EV_Comm::
examine_object (const PatternLV *objectptr)
{
  return examine_object(static_cast<const BaseSharedObject*>(objectptr));
}

pid_t EV_Comm::
examine_object (const BaseSharedObject *objectptr)
{
    pid_t return_val = FALSE;
    TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::examine_object( objectptr = 0x%X) 0x%X",objectptr, this);
    if ( objectptr != NULL )
    {
            // This next section of code was brought to the uif departments
            // attention by Todd Kemmerling, and if it works as expected, will
            // greatly reduce the number of remaining Bad Window Xerrors that
            // enVision still gets. 
            if ( get_child_pid() != 0 ) // pid is alive, check it, 5-16-94 VG
            {
               if ( kill ( get_child_pid(), 0 ) == -1) // clean up this mess
               {
                  TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::examine_object(), pid was dead, cleaning up." );
                  set_child_wid ( 0 );
                  set_child_top_wid ( 0 );
                  set_child_pid ( 0 );
               }
            }

            if (get_child_wid() == 0) // test if child tool is already up
            {
                return_val = spawn_child(objectptr);
                if (return_val == 0)
        		tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                           0,__FILE__,__LINE__, "EV_Comm::examine_object Error: spawn_child failed");
            }
            else     // child tool was already up so just change object
                if (change_object(objectptr) == TRUE)
                	return_val = get_child_pid();
                else
        	   tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                           0,__FILE__,__LINE__, "EV_Comm::examine_object Error: change_object failed");
	}
	else
           tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
               0,__FILE__,__LINE__, "EV_Comm::examine_object Error: objectptr was NULL");

    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::examine_object: return_val = %d",return_val);
    return return_val;
}


/////////////////////////////////////////////////////////////////////
pid_t EV_Comm::
examine_object ()
{
    pid_t return_val = 0;
    TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::examine_object() 0x%X...............",this);

    // This next section of code was brought to the uif departments
    // attention by Todd Kemmerling, and if it works as expected, will
    // greatly reduce the number of remaining Bad Window Xerrors that
    // enVision still gets. 
    if ( get_child_pid() != 0 ) // pid is alive, check it, 5-16-94 VG
    {
       if ( kill ( get_child_pid(), 0 ) == -1 ) // clean up this mess
       {
          TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::examine_object(), pid was dead, cleaning up." );
          set_child_wid ( 0 );
          set_child_top_wid ( 0 );
          set_child_pid ( 0 );
       }
    }
    if (get_child_wid() == 0) // test if child tool is already up
    {
	return_val = spawn_child_no_obj();
    	if (return_val == 0)
           tr_error_handler( ERR_EVERROR, COM, ERR_TR, "ERROR_1_STR",
                        0,__FILE__,__LINE__, "EV_Comm::examine_object Error: spawn_child failed");
    }
    else  // child tool was already up so just change object
    {
    	change_object();
        return_val = get_child_pid();
    }
    TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::examine_object(): return_val = %d",return_val);
    return return_val;
}

void  EV_Comm::pop_child ( void *dp )  // brings child tool to top of window stack 5-14-92 VG
{
   TR_DEBUG3 (COM,BIT_0,0," EV_Comm::pop_child ( Display = 0x%X) child_top_wid = 0x%X, pid = %d", 
           dp, get_child_top_wid(), get_child_pid() );
   // This next section of code was brought to the uif departments
   // attention by Todd Kemmerling, and if it works as expected, will
   // greatly reduce the number of remaining Bad Window Xerrors that
   // enVision still gets. 
   if ( get_child_pid() != 0 ) // pid is alive, check it, 5-16-94 VG
   {
      if ( kill ( get_child_pid(), 0 ) == -1) // clean up this mess
      {
         TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::examine_object(), pid was dead, cleaning up." );
         set_child_wid ( 0 );
         set_child_top_wid ( 0 );
         set_child_pid ( 0 );
      }
   }

   un_icon_child ();  // unicon it, if necessary, except with NCD local window manager. 6-26-92 VG

   if ( get_child_top_wid() != 0 && child_pid != 0 ) // simple test
   {
       TR_DEBUG2 (COM,BIT_0,0," EV_Comm::pop_child() wid = 0x%X, pid = 0x%X",
         get_child_top_wid() , child_pid );

       Window wid = get_child_top_wid();

       if ( dp != NULL )
	 {
	   UnisonRaiseTool ((Display*)dp, get_child_top_wid()); // 140398 replace XMapRaised
	   
	   XWindowAttributes attr;
	   XGetWindowAttributes((Display*)dp, wid, &attr);

	   if (attr.map_state == IsViewable)
	     XSetInputFocus((Display*)dp, wid, RevertToNone, CurrentTime);
	 }
   }
}

void EV_Comm::pop_parent ( void *dp ) // brings parent tool to top of window stack 5-14-92 VG
{
   TR_DEBUG2 (COM,BIT_0,0," EV_Comm::pop_parent ( Display = 0x%X) parent_top_wid = %d", dp, get_parent_top_wid() );
   if ( get_parent_top_wid() != 0  ) // simple test
   {
       TR_DEBUG1 (COM,BIT_0,0," EV_Comm::pop_parent () wid = 0x%X",
         parent_wid );
       if ( dp != NULL )
	  UnisonRaiseTool ( (Display*)dp, get_parent_top_wid() ); // 140398 replace XRaiseWindow
   }
}

void  EV_Comm::un_icon_child () // un-icons child, if iconed 6-11-92 VG, 6-26-92 VG
{
   TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::un_icon_child(), enter DisplayP = 0x%X ", DisplayP);
   if ( DisplayP != NULL )
     if ( get_child_top_wid() != 0 && child_pid != 0 ) // simple test
       {
	 XWindowAttributes xwa;  // is child iconed ???
	 TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::un_icon_child(), qualified for child wid & pid ");
	 XGetWindowAttributes ( DisplayP, get_child_top_wid(), &xwa );
	 TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::un_icon_child(), child map_state = %d", xwa.map_state );
	 if ( xwa.map_state != IsViewable ) // yes, its iconed(?), hell its at least not viewable!, un-icon it 
	   { 
	     TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::un_icon_child(), child is Iconic, qualified to be processed" );
	     XMapWindow ( DisplayP, get_child_top_wid() );
	   }
       }
   TR_DEBUG0 (COM,BIT_0,0,"EV_Comm::un_icon_child(), exit");
}

void  EV_Comm::set_child_top_wid ( long value ) // 6-11-92 VG
{
	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_child_top_wid ( %X ), was %X", value, child_top_wid );
	child_top_wid = value;
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_child_top_wid 0x%X", this);
}

long  EV_Comm::get_child_top_wid () // 6-11-92 VG
{
    	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::get_child_top_wid () = %X", child_top_wid );
    	return child_top_wid;
}

void EV_Comm::set_child_wids ( long client_wid, long top_wid ) // setm both 6-11-92 VG
{
	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_child_wids ( %X, %X )", client_wid,  top_wid );
	child_wid = client_wid;
	child_top_wid = top_wid;
	TR_DEBUG1(COM,BIT_0,0,"EXIT EV_Comm::set_child_wids 0x%X", this );
}

void EV_Comm::set_parent_top_wid ( long value ) // 6-25-92 VG
{
	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_parent_top_wid ( %X ), was %X", value, parent_top_wid );
	parent_top_wid = value;
	TR_DEBUG1 (COM,BIT_0,0,"EXIT EV_Comm::set_parent_top_wid 0x%X", this);
}

long EV_Comm::get_parent_top_wid () // 6-25-92 VG
{
    	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm::get_parent_top_wid () = %X", parent_top_wid );
   	 return parent_top_wid;
}


void EV_Comm::set_uif1 ( int value )  // uif accessable integer arguments 6-21-93 VG 
{ 
   	 TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_uif1( 0x%X ), was 0x%X", value,  uif_arg1 );
    	uif_arg1 = value;
}
void EV_Comm::set_uif2 ( int value ) // uif accessable integer arguments 6-21-93 VG 
{
    	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_uif2( 0x%X ), was 0x%X", value, uif_arg2  );
    	uif_arg2 = value;
}
void EV_Comm::set_uif3 ( int value ) // uif accessable integer arguments 6-21-93 VG 
{
    	TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::set_uif3( 0x%X ), was 0x%X", value,  uif_arg3 );
   	uif_arg3 = value; 
}

int  EV_Comm::get_uif1 ()// uif accessable integer arguments 6-21-93 VG 
{
    	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm:: = 0x%X", uif_arg1);
    	return uif_arg1;
}

int  EV_Comm::get_uif2 () // uif accessable integer arguments 6-21-93 VG
{
    	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm:: = 0x%X",uif_arg2 );
   	 return uif_arg2;
}

int  EV_Comm::get_uif3 () // uif accessable integer arguments 6-21-93 VG
{
    	TR_DEBUG1 (COM,BIT_0,0,"EV_Comm:: = 0x%X",uif_arg3 );
   	 return uif_arg3;
}


void EV_Comm::set_opt_uif1 ( const char * valueStr )  // uif accessable string arguments
{ 
	TR_DEBUG1 (COM,BIT_0,0,"ENTER EV_Comm::set_opt_uif1 (%s)",valueStr?valueStr:"NULL");
	uif_optarg1.strcpy(valueStr, BASE_SHARED_SHMINFO);	
}

const char * EV_Comm::get_opt_uif1 ()// uif accessable string arguments 
{
	TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::get_opt_uif1 %s 0x%X...............",(char *)uif_optarg1, this);
	return (char *)uif_optarg1;
}

const char *  EV_Comm::get_opt_uif2 () // uif accessable string arguments
{
	TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::get_opt_uif2 %s 0x%X...............",(char *)uif_optarg2, this);
	return (char *)uif_optarg2;
}

const char * EV_Comm::get_opt_uif3 () // uif accessable string arguments
{
	TR_DEBUG2 (COM,BIT_0,0,"EXIT EV_Comm::get_opt_uif3 %s 0x%X...............",(char *)uif_optarg3, this);
	return (char *)uif_optarg3;
}

void  EV_Comm::destruct_object()
{
    // Destruct itself
    TR_DEBUG1 (COM,BIT_1,0,"EV_Comm::destruct the comm object 0x%X", this );

    // this is const
    EV_Comm* this_ptr = (EV_Comm*) this;
    delete this_ptr;
}

// used so that the child can transmit the EV_CHANGE_CURSOR
// to the correct parent tool.
void EV_Comm::reparent_wid (long wid)   
{
  TR_DEBUG2 (COM,BIT_0,0,"ENTER EV_Comm::reparent_wid(wid = %X) 0X%X",wid, this);
  parent_wn.ClearWindowIdList(); // blast list, there will only be 1 at any one time. 
  if ( wid != 0 )
    parent_wn.Register(wid);
  parent_wid = wid;
  parent_top_wid = wid;
}


void EV_Comm::inc_usage_count() { usage_count++; }
void EV_Comm::dec_usage_count() { usage_count--; }
int EV_Comm::get_usage_count() { return usage_count; }

// set parent EV_Comm object, so we know who belongs
// to who when it comes time to remove them as a set.
void EV_Comm::set_parent_comm ( EV_Comm *paren )
{
  iparent_comm = paren;
}

EV_Comm *EV_Comm::get_parent_comm()
{ 
  return iparent_comm.dref(); 
}

void EV_Comm::DumpDebug()
{
  fprintf ( stderr, "EV_Comm 0x%tX, Paren 0x%tX, pid=%4d, ", (uintptr_t)this, (uintptr_t)(EV_Comm*)iparent_comm.dref(), child_pid ); // 32_to_64_porting
  fprintf ( stderr, "UC=%2d, ", usage_count );
  fprintf ( stderr, "C=0x%ld, ", child_wid );
  fprintf ( stderr, "P=0x%ld, ", parent_wid );
  fprintf ( stderr, "UIF=%d,%d,%d, ", uif_arg1, uif_arg2, uif_arg3 );
  fprintf ( stderr, "OPT_UIF= %s, %s, %s, ", get_opt_uif1(), get_opt_uif2(), get_opt_uif3());
  fprintf ( stderr, "%s\n", get_tool_name() ? get_tool_name():"No Tool" );
}
