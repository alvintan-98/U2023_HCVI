// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Tool.cxx                                              *
// *                                                                               *
// *  Created:  04/23/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library TOOL menu API.      *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R10.9 01/16/02  ming   LTXun17141: remove_cadence_process()        *
// *                                   modified to make sure that dataviewer       *
// *                                   gets killed.                                *
// *            R10.6 04/06/00  alam   Modified EAL_spawn_tool() to handle objects *
// *            R10.4 09/15/99  JHJ    LTXun04604: Added Enhanced Test Tool.       *
// *            R10   04/23/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *********************************************************************************

#include <enVaccessLib.hxx>
#include "strings.h"
#include "sys/types.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "X11/Intrinsic.h"
#include "Xm/Xm.h"
#include "Xm/List.h"
#include "Xm/FileSB.h"
#include "Xm/SelectioB.h"
#include <evxa/EVXA.hxx>

#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>

const  int MAX_CADENCE_PROCESS   = 50;
static int cadence_process_pid[ MAX_CADENCE_PROCESS ];
static int total_cadence_process = 0;

void initialize_cadence_pid( void )
{
  int ii;
   for( ii = 0; ii < MAX_CADENCE_PROCESS; ii++ )
      cadence_process_pid[ii] = 0;

} // initialize_cadence_pid */

//------------------------------------------------------------------------------
void add_cadence_process_pid( int the_pid )
{
   cadence_process_pid[ total_cadence_process ] = the_pid;
   total_cadence_process++;
} // add_cadence_process_pid */

//------------------------------------------------------------------------------
int get_cadence_process_pid( int the_index )
{
   if(( 0 <= the_index ) && ( the_index < MAX_CADENCE_PROCESS ))
      return cadence_process_pid[ the_index ];
   return 0;
} // get_cadence_process_pid */

//------------------------------------------------------------------------------
void remove_cadence_process( void )
{
   for( int ii = 0; ii < MAX_CADENCE_PROCESS; ii++ )
   {
      int pid = get_cadence_process_pid( ii );
      if( pid > 0 )
          if (kill(( pid_t )pid, SIGINT ))
              if ( errno != ESRCH ) // no such process; already killed by optool.
                  if (kill(( pid_t )pid, SIGQUIT ))
                      (kill(( pid_t )pid, SIGKILL )); // LTXun17141: make sure it gets killed.
   }
} // remove_cadence_process */

// This matches an enVision object type to a specific tool
// if new objects are referenced, this function will have
// to be updated, 5-1-00 VG ( Mayday!  Mayday!  Mayday! )
static EV_Comm_tool_ref ObjectTypeToTool ( ev_type typex ) // 4-27-00 VG
{
  switch ( typex )
    {
    case EV_LOADBOARD : return EVC_device;			/* Loadboard object */
    case EV_PIN_GROUP : return EVC_device;			/* PinGroup object */
    case EV_LEVELS : return EVC_levels;				/* Levels object */
    case EV_PATTERN_GROUP : return EVC_last_tool;		/* PatternGroup */
    case EV_SPEC : return EVC_spec;				/* Spec object */
    case EV_FLOW : return EVC_last_tool;			/* Flow object */
    case EV_PARAM : return EVC_spec;				/* Param object */
    case EV_PIN_TYPE : return EVC_last_tool;			/* PinType object */
    case EV_TEST_OPTIONS : return EVC_last_tool;
    case EV_PLOT : return EVC_plot_data;			/* EVO_Plot object */
    case EV_RESERVED_WORD : return EVC_last_tool;		/* EVO_SymbolTable reserved word */
    case EV_MID_TEST_METHOD : return EVC_method;
    case EV_MASK : return EVC_spec;				/* EVO_Mask object */
    case EV_ETEST : return EVC_etest;				/* EVO_ETest object */
    case EV_TRIGGER : return EVC_trigger;			/* Trigger object */
    case EV_PIN : return EVC_device;				/* EVO_Pin object */
    case EV_ICON : return EVC_photo_edit;
    case EV_LOG : return EVC_log;
    case EV_PAT_SEQ : return EVC_pseq;				/* EVO_PSeq object */
    case EV_TEST_PROG : return EVC_last_tool;			/* TestProg object */
    case EV_AXIS : return EVC_axis;				/* EVO_Axis object */
    case EV_WFCAPTURE : return EVC_wf_capture;			/* EVO_WFCapture object */
    case EV_THREAD : return EVC_last_tool;			/* EVO_Thread object */
    case EV_HARDWARE : return EVC_hardware;			/* EVO_Hardware object */
    case EV_SEARCH : return EVC_last_tool;			/* EVO_Search object */
    case EV_MID_USER_FUNC : return EVC_method;
    case EV_MID_DLOG_FORMAT : return EVC_method;
    case EV_MID_EXT_INTF : return EVC_method;
    case EV_NULL_SYMBOL : return EVC_last_tool;			/* place holder in the symbol table */
    case EV_TI_PATTERN : return EVC_pattern;			/* ev_type for the pattern object */
    case EV_PATTERN_LV : return EVC_pattern;			/* pattern load variation */
    case EV_WAVEFORM_TABLE : return EVC_waveform;		/* EVO_WFTable object */
    case EV_SIGNAL_HEADER : return EVC_pattern;	         	/* EVO_SignalHeader class */
    case EV_WFC_TABLE : return EVC_last_tool;			/* EVO_WFTable for WFCapture */
    case EV_EXTINTF : return EVC_last_tool;			/* EVO_ExtIntf object */
    case EV_WAFER_DESCRIPTOR : return EVC_wafer;		/* EVO_WaferDescriptor */
    case EV_NEW_FLOW : return EVC_flow;				/* redesign flow object */
    case EV_SUBFLOW : return EVC_flow;			        /* subflow object */
    case EV_SHARED_SUBFLOW : return EVC_last_tool;		/* shared subflow object */
    case EV_FLOWNODE : return EVC_test;                         /* flownode object */
    case EV_SHARED_FLOWNODE : return EVC_last_tool;		/* shared flownode object */
    case EV_BIN : return EVC_bin;				/* ev_type for the bin object */
    case EV_PIN_STATE : return EVC_pinstate;			/* EVO_PinState object */
    case EV_BIN_MAP : return EVC_last_tool;			/* EVO_BinMap object */
    case EV_SUSPEND : return EVC_last_tool;			/* EVO_Suspend object */
    case EV_MARGIN : return EVC_margin;				/* EVO_Margin object */
    case EV_EXPR_CONTEXT : return EVC_expr_context;		/* EVO_ExprContext object */
    case EV_CALIBRATION : return EVC_last_tool;
    case EV_MEMORY_DESCRIPTOR : return EVC_memory;
    case EV_MEMORY_BITMAP : return EVC_bitmap;
    case EV_PATTERN_DEBUG : return EVC_pattern_debug;
    case EV_CONNECTION_SETUP : return EVC_last_tool;
    case EV_EXPR_OBJECT : return EVC_last_tool;			/* EVO_ExprObject */
    case EV_GDT : return EVC_gdt;                               /* EVO_GDT  */
    case EV_PAT_SETUP: return EVC_psetup;  /* EVO_PatSetup */
    case EV_UTEST: return EVC_ide;			     /* spawn the IDE if we get the unison test object */
    default : return EVC_last_tool;
    }
  return EVC_last_tool; // get past the "insure" test
}

BaseSymbol *test_helper ( BaseSymbol *basssym ) // a complex behavior for FN/Tests
{  // 5-3-00 VG
  if ( basssym )
    {
      if ( EVT_OBJ_IS_TEST(basssym) ) // need to find an ancestor FN to send to TestTool
	{
	  BaseSymbol *parent_fn = NULL;
	  int nn, num_ancestors = basssym->NumAncestors();  // find a parent flownode
	  for ( nn=0; nn<num_ancestors; nn++) // otherwise the Test button wont ungray
	    {                                       
	      parent_fn = (BaseSymbol *)basssym->GetAncestor(nn);
	      if (parent_fn) 
		{
		  if ( parent_fn->GetType() == EV_FLOWNODE ) //found one!
		    return (parent_fn); // hope the context dont matter!
		}   // and becareful what you ask for, you might get it.
	    }
	}
      else if ( basssym->GetType() == EV_FLOWNODE ) // find out what's inside
	{
	  EVO_FlowNode *fnx = (EVO_FlowNode *)basssym; // cast it.
	  if ( fnx->GetExecuteObj() ) // what we got ?
	    {
	      ev_type xtype = fnx->GetExecuteObj()->GetType();
	      switch ( xtype )
		{
		case EV_ETEST : // send this FN at testTool, so do nothing.
		  break;
		case EV_SUBFLOW :  // send subflow at flowTool 
		  return ( fnx->GetExecuteObj() );
		case EV_BIN : // .. send bin to bintool
		  return (fnx->GetExecuteObj());
		default : break; // do dookie ?
		}
	    }
	  
	}
    }
  return (basssym);
}

// this function hides the led comm caching mechanism, and allows
// optool to spawn multiples of the same type tools. As part of
// the led-spawn-tools project, it was requested that only a single
// type of each tool be used. The led comm cache generates a key
// based on wid+displayname+tooltype and keeps a comm when the
// tool type is requested. 
// -NOTE- Based on experimentation, it was found that optool
// bothers to pass it's window ID, and led does not. I was planning
// to look up led's windowId and use that in the key, but that value
// is not accessable, SO, I am assuming that when I get a window id
// of 0, it is led making the request, and caching these comm objects.
// so much for designs! LTXun10843 5-11-00 VG
EV_Comm *get_comm ( long WindowId, const char *displayn, EV_Comm_tool_ref usetool )
{  
  EV_Comm_Container *commholder = NULL;
  
  {
    SharedMemory::lock shmLock; 
    commholder = EV_CURTP->GetCommContainer(); // 88214 9/21/04 VG
  }
  
  TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"EAL get_comm( 0x%X, %s, %d )",
	    WindowId, displayn == NULL ? "NULL" : displayn?displayn:"NULL", (int)usetool  );

  if ( WindowId == 0 ) // not optool, cache this comm object
    {                  // we'll have to assume it's led!
      SharedMemory::lock shmLock; 
      if (commholder)
	return commholder->reparent_comm ( NULL, WindowId, usetool );
    }
  else // is optool, create one and pass it back
    {
      if( ! DisplayP ) 
	EVM_reopen_display( displayn );
      // EV_Comm *new_comm = new(BASE_SHMINFO) EV_Comm(WindowId );
      // new_comm->set_tool_name( usetool );
      // ev_type object_type = EV_EXPR_OBJECT; //default
      // return new_comm; // send it home
      SharedMemory::lock shmLock; 
      if (commholder)
	return commholder->alloc_comm ( NULL, WindowId, usetool );
    }
  return NULL; // fallback to squat.
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// toolname can be used to pass arguments to the tool...
pid_t EAL_spawn_tool( EVX_Tool, const char* toolname, const char* display_name,
                     int the_tester = 1 )
{
   if(( toolname == NULL ) && ( toolname[0] == 0 ))
   {
     TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL_spawn_tool() Toolname is not given" );
     return 0;
   }

   char program[ PATH_MAX ] = "";
   strcpy( program, toolname );

   char* argv[ 20 ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   int   argc = 0;

   char* arguments = strchr( program, ' ' );
   if( arguments && arguments[0] )
   {
      strcpy( arguments, "" );

      argv[ argc ] = new char[ strlen( program ) + 1 ];
      strcpy( argv[ argc ], program );
      argc++;

      char argv_list[ PATH_MAX ] = "";
      strcpy( argv_list, strchr( toolname, ' ' ));
      char* arguments_inner = argv_list;
      char* argv_ptr;
      char* l;
      while(( argv_ptr = strtok_r( arguments_inner, " ", &l )) != 0 )
      {
         arguments_inner = 0;
         argv[ argc ] = new char[ strlen( argv_ptr ) + 1 ];
         strcpy( argv[ argc ], argv_ptr );
         argc++;
      }
   }
   else
   {
      argv[ argc ] = new char[ strlen( program ) + 1 ];
      strcpy( argv[ argc ], program );
      argc++;
   }

   if( display_name && display_name[0] )
   {
     // not sure what this is, so I'm going to ignore it.
     //I wont ignore it, it's my job! LTXun11066, 5-10-00 VG
     EVM_reopen_display( display_name );
   }

   if( the_tester )
   {
      argv[ argc ] = new char[ 8 ];
      strcpy( argv[ argc ], "-tester" );
      argc++;
      argv[ argc ] = new char[ strlen( tr_sp->tester_name ) + 1 ];
      strcpy( argv[ argc ], tr_sp->tester_name );
      argc++;
   }

   argv[ argc ] = 0;
   pid_t pid;
   EVXAStatus status = EVXA::startTool( argv, &pid );
   if( status != EVXA::OK )
     {
       TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"Can't spawn %s", program );
     }
   if( pid ) add_cadence_process_pid(( int )pid );

   for( int ii = 0; ii < argc; ii++ )
      if( argv[ii] )
      {
         delete[] argv[ii];
         argv[ii] = 0;
      }
   return pid;
}

// =================================================================================
// =                                                                               =
// =                            Tool Menu Operations                               =
// =                                                                               =
// =================================================================================

// ***********************************************************************************
// *  Function:    void EAL_spawn_tool ( EVX_Tool tool, long int, char *, char * )   *
// *                                                                                 *
// *  Created:     04/27/98 for enVision++ OS by Clifford Audinet                    *
// *                                                                                 *
// *  Purpose:     This function spawns the tool specified by the type EVX_Tool.     *
// *                                                                                 *
// *  Arguements:  EVX_Tool representing the tool to spawn, a long int representing  *
// *               the windowID of the parent window spawing the tool, a const       *
// *               char * representing the name of a tool NOT contained in           *
// *               EVX_Tool, a const char * representing the display name where the  *
// *               tool is to appear.                                                *
// *                                                                                 *
// *  Returns:     void.                                                             *
// *                                                                                 *
// *  History:     Rev     Date      Intls  Comments                                 *
// *               ----    --------  -----  ---------------------------------------- *
// *               R10.6.0 04/26/00  VG     Added support for spawning tools from led*
// *               R10.6.0 04/06/00  alam   Added support for object_name            *
// *               R10     04/27/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                        for EVX development.                     *
// ***********************************************************************************
extern void addEnvifChildPid(int pid);
pid_t EAL_spawn_tool ( EVX_Tool tool, long int windowID, const char *toolname,const char *display_name,const char *object_name  )
{
  EV_Comm *use_comm = NULL;
  EV_Comm_tool_ref toolx = EVC_last_tool;
  pid_t pid = 0; 
  TR_DEBUG5(OPERATOR_TOOL,BIT_2,0,"EAL_spawn_tool(%d,%X,%s,%s,%s)",
	    tool, windowID,
	    toolname?toolname:"NULL", 
	    display_name?display_name:"NULL",
	    object_name?object_name:"NULL"  );
  
  if( tool == EVX_dataviewer )
    {
        // TODO: Maybe look into a way to raise the qt developer dataviewer application to the front from an external application
        // TODO Cont.: Such as smc+
        // spawn developer in dataviewer mode as legacy dataviewer is deprecated
        // as of the MIU project
        std::string arguments = "developer -sim ";
        if (tr_sp && tr_sp->tester_name)
            arguments += tr_sp->tester_name;
        arguments += " --dataviewer";
        pid_t dataviewerPid = EAL_spawn_tool(tool, arguments.c_str(), display_name, 0);
        // special case for developer in dataviewer mode does not have a signal event handler
        // so, instead, add it to the utlrtmain envif manager
        addEnvifChildPid(dataviewerPid);
        return dataviewerPid;
    }
  
  if( tool == EVX_reserved )
    {
      return EAL_spawn_tool( tool, "xterm -name TestMethods -e csh -f", "", 0 );
    }

  if( tool == EVX_awt ) // 128415
    {
      return EAL_spawn_tool( tool, "awt", display_name, 0 ); 
    }

  if( tool == EVX_rts ) // 136707 MEM Only used when program is loaded
  {
    return EAL_spawn_tool(tool, "realTimeStats", display_name, 1);
  }
  
  //ev_type object_type = EV_EXPR_OBJECT; //default
  
  switch ( tool )
    {
    case EVX_axis : toolx = EVC_axis; break;
    case EVX_bin : toolx = EVC_bin; break; // As of the MIU project, binTool is deprecated and EVX_bin/EVC_bin spawns TestTool active BinMap document
    case EVX_config : toolx = EVC_config; break;
    case EVX_dataviewer : break;
    case EVX_device : toolx = EVC_device; break;
    case EVX_expr : toolx = EVC_expr; 
      //object_type = EV_EXPR_OBJECT;
      break;
    case EVX_flow : toolx = EVC_flow;
      //object_type = EV_FLOWNODE;
      break;
    case EVX_hardware : toolx = EVC_hardware; break;
    case EVX_levels : toolx = EVC_levels; break;
    case EVX_log : toolx = EVC_log; break;
    case EVX_method : toolx = EVC_method; break;
    case EVX_objectmanager : toolx = EVC_objectmanager; break;
    case EVX_operator : break;
    case EVX_pattern : toolx = EVC_pattern; break;
    case EVX_pattern_edit : toolx = EVC_pattern_edit; break;
    case EVX_photo_edit : toolx = EVC_photo_edit; break;
    case EVX_plot_data : toolx = EVC_plot_data; break;
    case EVX_plot_view2d : toolx = EVC_plot_view2d; break;
    case EVX_pseq : toolx = EVC_pseq; break;
    case EVX_spec : toolx = EVC_spec; break;
    case EVX_test : 
    {
      toolx = EVC_test; 
   
      // I didn't add  SharedMemory::lock shmLock; here b/c line 447 doesn't have it,
      // and I don't want to do any more to distrurb this code then I have to
      EVX_SESSION_TYPE s_type = EV_CURTP->getSessionType();
      if(s_type == EVX_UNISON_SESSION_TYPE)
      {
        toolx = EVC_ide; 
      }
    }
    break;
    case EVX_trigger : toolx = EVC_trigger; break;
    case EVX_vary : toolx =  EVC_vary; break;
    case EVX_wf_capture : toolx = EVC_wf_capture; break;
    case EVX_wafer : toolx = EVC_wafer; break;
    case EVX_waveform : toolx = EVC_waveform; break;
    case EVX_wfcell : toolx = EVC_wfcell; break;
    case EVX_pinstate : toolx = EVC_pinstate; break;
    case EVX_margin : toolx = EVC_margin; break;
    case EVX_expr_context : toolx = EVC_expr_context; break;
    case EVX_break : toolx = EVC_break; break;  // breakTool, LTXsj22102, 7-17-98 VG 
    case EVX_memory : toolx = EVC_memory; break;
    case EVX_smcplus : toolx = EVC_smcplus; break;
    case EVX_bitmap : toolx = EVC_bitmap; break;
    case EVX_etest : 
    {
      toolx = EVC_etest; 

       // I didn't add  SharedMemory::lock shmLock; here b/c line 447 doesn't have it,
      // and I don't want to do any more to distrurb this code then I have to
      EVX_SESSION_TYPE s_type = EV_CURTP->getSessionType();
      if(s_type == EVX_UNISON_SESSION_TYPE)
      {
        toolx = EVC_ide; 
      }
    }
   break;
    case EVX_reserved : break; // enum for xterm
    case EVX_pattern_debug : toolx = EVC_pattern_debug; break;
    case EVX_gdt : toolx = EVC_gdt; break;
    case EVX_psetup : toolx = EVC_psetup; break;
    case EVX_ide : toolx = EVC_ide; break;
    case EVX_spare_10 : toolx = EVC_spare_10; break;
    case EVX_last_tool :  break;
    default :// do nothing. new_comm->set_tool_name( toolname );
      break;
    }
  
  if ( 
      tool != EVX_objectmanager 
      && tool != EVX_config 
      && tool != EVX_break       // break added 01-03-00 VG
      && tool != EVX_wafer       // output only
      && tool != EVX_log         // output only
      && tool != EVX_dataviewer  // output ( mainly ) handled above
      && tool != EVX_reserved    // xterm handled above
      )
    {                                 // //added config for LTXtr09023, 7-28-97 VG just pass on this value to
      EV_CURTP->changed = ev_True;   // ObjectManagerTool.  This allows
    }                                 // tool to load in programs.
  
  if (tool != EVX_error)
    {
      SharedMemory::lock shmLock; 
      if (object_name && object_name[0])
	{
	  // look at string - if it's got "dots" in it, don't search
	  // symbol table for it, we'll assume it's not an object name.
	  BaseSymbol *bs = NULL;
	  Expr *ex = NULL;
	  char tname[1024];
	  int is_special = 0;
	  int nn, len = strlen (object_name);
	  ev_type otype; 
	  
	  for ( nn=0; nn<len; nn++) // dot check!
	    if ( object_name[nn] == '.' ) is_special++;
	  
	  if ( is_special == 0 ) // we can safely search symbol table, no dots!
	    {
	      if ( bs = TR_FindSymbol (object_name ) ) // found a valid enVision object name
		{
		  bs = test_helper ( bs );                 // do the right thing for tests!
		  otype = bs->GetType();              // get ev_type of object
		  if ( tool != EVX_expr )
		    {  
			toolx = ObjectTypeToTool ( otype ); // What tool can display this object?
			if ( toolx != EVC_last_tool )       // did we find a valid one?
			  { 
			      use_comm = get_comm ( windowID, display_name, toolx ); 
			      if ( use_comm )
			        {
				    if ( toolx == EVC_bin ) // do exception processing for bins
				      {
					  EVO_Bin *binn1 = ( EVO_Bin *) bs; // cast to a bin
					  use_comm->set_uif1 ( 1 ); // tell binTool to bring up the spreadsheet
					  use_comm->set_uif2 ( binn1->GetSoftBinNumber() ); // tell binTool what softbin to scroll to
				      }
				    else if ( toolx == EVC_device )
				    {
					use_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
				    }
				    pid = use_comm->examine_object( bs );    // bam, and Jam.
				}
			  }
		    }
		}
	    }
	  else // get out the expr string decoder, where going to decompose the expr some.
	    {  
	      for ( nn=0; nn<1024; nn++) tname[nn] = '\0'; // can we figure out any object reference ?
	      for ( nn=0; nn<len; nn++) // scarf the string upto the 1st dot
		{
		  if ( object_name[nn] == '.' )  break;
		  else tname[nn]= object_name[nn]; // copy 1st part of name
		}
	      
	      if ( bs = TR_FindSymbol (tname) ) // found a valid enVision object name
		{
		  test_helper ( bs );     // do the right thing for tests!
		  otype = bs->GetType();  // get ev_type
		  if ( tool != EVX_expr ) // non-expression tool spawn request came in
		    {
		      toolx = ObjectTypeToTool ( otype ); // find the correct tool
		      if ( toolx != EVC_last_tool )       // was it a valid tool ?
			{
			  use_comm = get_comm ( windowID, display_name, toolx ); 
			  if (use_comm)
			    {
			      if ( toolx == EVC_bin ) // do exception processing for bins
				{
				  EVO_Bin *binn2 = ( EVO_Bin *) bs; // cast to a bin
				  use_comm->set_uif1 ( 1 ); // tell binTool to bring up the spreadsheet
				  use_comm->set_uif2 ( binn2->GetSoftBinNumber() ); // tell binTool what softbin to scroll to
				}
			      else if ( toolx == EVC_device )
				{
				  use_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
				}
			       pid = use_comm->examine_object( bs ); // bam, and Jam.
			    }
			}
		    }
		  
		}
	    }
	  
	  // fall back, nothing converted so far, try to get 
	  Expr *our_expression = BaseSymbol::ExprLookup( object_name );
	  if( our_expression != NULL )
	    {
	      /*double xx =*/ our_expression->GetValue(1); // make it resolve, magic!
	      use_comm = get_comm ( windowID, display_name, toolx ); 
	      if ( use_comm )
		pid = use_comm->examine_object(our_expression );
	      //xx = 0.0; // quiet, stupid compilier, I KNOW what I'm doing! genius.
	    }
	  else 
	    {
	      use_comm = get_comm ( windowID, display_name, toolx ); 
	      if ( use_comm )
              pid = use_comm->spawn_child_no_obj();
	    }
	}
      else
	{
	  use_comm = get_comm ( windowID, display_name, toolx ); 
	  if ( use_comm )
	  pid = use_comm->spawn_child_no_obj();
	}
    }
    return pid;
}

