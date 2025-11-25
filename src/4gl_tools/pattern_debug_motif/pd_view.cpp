////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation. Yes, that means you.                                           //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <cinttypes> //32_to_64_porting
#ifndef PD_VIEW_HXX
#endif
#include <Xm/DialogS.h>
#include <tool_globals.hxx>
#include "include/ev_motif_common.hxx"
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"
#include "4gl_tools/pattern_debug_motif/globalWid.hxx"

static int init_done = 0; // for waveform generation
static int transroom = 0; // how wide waveform transitions are
extern int reh_mode; // bob huston-logicwaveform mode 4-16-94 VG
char trans_map[MAX_TRANS_VALUE]; // for building waveforms
Widget pd_pingroup_box = NULL;

extern Gcm *gcm;
extern header_frame *hfx;
extern scope_frame *scope_sheet;
extern sug_frame *global_sheet;
extern Cursor paneHc;
extern UndoList SharedUndoList;
extern int_resource *AutoBestSize;  // 121194
extern int_resource *AutoVectorMode;  // 121194



const char* icolnames ( EVD_SetupColTypes );
void app_kickit();
void set_watch_cursor();
void spawn_us_config();
void spawn_sh_config();
extern const char *color_to_dspreg(int); // 118778 02-22-2008 AE
void sendReadFlags( EVO_PatternDebug * pdd );
void reloadHwmsDialog();

void show_activity( int )
{
//   if ( statex )
//     XtVaSetValues ( accessLabel, XmNbackground, gcm->get_color(12), NULL );
//   else
//   {
//     Pixel bg =0;
//     XtVaGetValues ( XtParent(accessLabel), XmNbackground, &bg, NULL );
//     XtVaSetValues ( accessLabel, XmNbackground, bg , NULL );
//   }
}

int default_col_size ( EVD_SetupColTypes ctypen )
{
  if ( ctypen == EVD_ShowCount ) return 60;
  else if ( ctypen == EVD_ShowVector ) return 60;
  else if ( ctypen == EVD_ShowEVOLine ) return 40;
  else if ( ctypen == EVD_ShowLabel ) return 80;
  else if ( ctypen == EVD_ShowWFTRef ) return 40;
  else if ( ctypen == EVD_ShowUInst ) return 80;
  else if ( ctypen == EVD_ShowEvent ) return 80;
  else if ( ctypen == EVD_ShowComment ) return 80;
  else if ( ctypen == EVD_ShowPeriod ) return 50;
  else if ( ctypen == EVD_ShowCTime ) return 70;
  else if ( ctypen == EVD_ShowPatName ) return 80;
  else return 40; // there should be an elegant formula here
  // but instead, it just returns 40 (pins) :(
}

void pd_pingroup_map( Widget wid, XtPointer, XtPointer)
{
  int groups = 0;
  char_list_xt *Groupz = NULL;
  SharedMemory::lock shmLock;
  groups = TR_GetNumOfNames ( EV_PIN_GROUP );
  Widget listx = XmSelectionBoxGetChild ( wid, XmDIALOG_LIST );
  XmListDeleteAllItems ( listx );
  if ( groups > 0 )
  {
     Groupz = new char_list_xt ( groups, 80 );   // create str container
     TR_GetNameList ( Groupz->get_list(), groups, 80, EV_PIN_GROUP );
  }
  XmListAddItems (listx, Groupz->create_string_table(), groups, 0 );
  delete Groupz;
}

void spawn_pd_pg_finder()
{
  if ( pd_pingroup_box == NULL ) // make on demand
    {
      pd_pingroup_box = XmCreateSelectionDialog( mainWindow, (String)"FindPingroup", NULL, 0 );
      XtAddCallback ( pd_pingroup_box, XmNmapCallback, (XtCallbackProc) pd_pingroup_map, hfx );
      XtAddCallback ( pd_pingroup_box, XmNokCallback, (XtCallbackProc) pin_bus_frame::got_pg2bus, hfx );
      XtUnmanageChild ( XmSelectionBoxGetChild ( pd_pingroup_box, XmDIALOG_SELECTION_LABEL ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( pd_pingroup_box, XmDIALOG_TEXT ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( pd_pingroup_box, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( pd_pingroup_box, XmDIALOG_APPLY_BUTTON ));
    }
  if ( XtIsManaged (pd_pingroup_box))
    XtCallCallbacks ( pd_pingroup_box, XmNmapCallback, 0 );
  else XtManageChild (pd_pingroup_box);
}

evm_pdname::evm_pdname( Widget toplevel_widget ) : evm_noname (toplevel_widget )
{
}

evm_pdname::~evm_pdname()
{
   if ( noname_dialog != NULL)
     {
       XtUnrealizeWidget (noname_dialog);
       noname_dialog = NULL;
     }
   object_ptr = NULL;
   new_object_ptr = NULL;
   old_object_ptr = NULL;  // 2-19-95 VG
}

void evm_pdname::process_exit () // only ask for obj name if there are saved setups
{
  if ( alert_noname () == False )   // immediate quit
    {
      if ( evm_noname_tool_exit_function )
	(*evm_noname_tool_exit_function )();
    }
  else // allow for user to name object before quitting
    {
      if ( pdbug_has_setups() )
	{
	  tool_exit_confirm = True;
	  XtManageChild ( noname_dialog );  // popup the noname dialog box
	}
      else
	{
	  // delete the anon patterndebug object
	  EVO_PatternDebug *pdo = (EVO_PatternDebug *)object_ptr;
	  if (pdo)
	  if (pdo->GetName() == NULL )
	    {
	      SharedMemory::lock shmLock;
	      if ( pdo->AmIRegistered() )
		pdo->UnRegister();
	      pdo->Destruct();
	      pdo = NULL;
	    }

	  // and exit without yappin
	  if ( evm_noname_tool_exit_function )
	    (*evm_noname_tool_exit_function )();
	}
    }
}

int evm_pdname::pdbug_has_setups() // return true if there are saved setups
{
  EVO_PatternDebug *pdo = (EVO_PatternDebug *)object_ptr;
  if (pdo)
    {
      if ( pdo->NumSetups() > 0 )
	return True;
    }
  return False;
}

void evm_pdname::process_object_change ( BaseSymbol *basesymbol_ptr, int owner )
{
  if ( basesymbol_ptr != NULL )
    {
      if ( ( object_ptr != basesymbol_ptr ) && alert_noname() && pdbug_has_setups() ) // object requires naming
	{
	  new_object_owner = owner;
	  new_object_ptr = basesymbol_ptr;
	  XtManageChild ( noname_dialog );  // popup the noname dialog box
	}
      else // were going to waste the current anonymous object
	{
	  EVO_PatternDebug *pdo = (EVO_PatternDebug *)object_ptr;
	  if (pdo)
	  if (pdo->GetName() == NULL)
	    {
	      SharedMemory::lock shmLock;
	      if ( pdo->AmIRegistered() )
		pdo->UnRegister();
	      pdo->Destruct();
	      pdo = NULL;
	    }
	  object_owner = owner;
	  old_object_ptr = NULL;  // cache pointer for evm_noname_tool_load_function 2-19-95 VG
	  object_ptr = basesymbol_ptr;
	  if ( evm_noname_tool_load_function )
            (*evm_noname_tool_load_function) ( object_ptr );
	  old_object_ptr = NULL;  // clear pointer.
	}
    }
  else  // add this case, specifically to handle deletes, 8-26-93 VG
    {
      object_owner = owner;
      object_ptr = basesymbol_ptr;
    }
}

//  #####   #####           #    #     #    ######  #    #           ####    ####
//  #    #  #    #          #    #     #    #       #    #          #    #  #    #
//  #    #  #    #          #    #     #    #####   #    #          #       #    #
//  #####   #    #          #    #     #    #       # ## #          #       #    #
//  #       #    #           #  #      #    #       ##  ##          #    #  #    #
//  #       #####  #######    ##       #    ######  #    # #######   ####    ####
#define RWID 18
#define BHGT 18

pd_view_control::pd_view_control()
  : screen_start_time(0),
    screen_end_time(1),
    pixel_time(1),
    container(NULL),
    dra(NULL),
    vsb(NULL),
    hsb(NULL),
    orientation(PDORIENT_PATTERN),
    lock_scroll_time(0),
    lock_scale(0),
    twin (NULL),
    flipper(NULL), // arrow button to change orientation
    lock1(NULL), lock2(NULL), // toggle buttons to lock scrolling
    z1(NULL), Z1(NULL), z2(NULL), Z2(NULL), // pushbuttons that do zooming
    wc1(NULL), wc2(NULL), // wildcard buttons - can be best fit depending on dimension
    lstatus(NULL), editorTextField(NULL)  // local status label?
{
}

pd_view_control::~pd_view_control()
{
  if (twin)
    {
      delete twin;
      twin = NULL;
    }

  Widget parent = XtParent (container);
  if (parent)
    {
      if ( XmIsPanedWindow(parent) )
	XtDestroyWidget (container);
      else
	XtDestroyWidget (parent );
    }

  container = NULL;
  dra = NULL;
  vsb = NULL;
  hsb = NULL;
  flipper = NULL;
  lock1 = NULL;
  lock2 = NULL;
  z1 = NULL;
  Z1 = NULL;
  z2 = NULL;
  Z2 = NULL;
  wc1 = NULL;
  wc2 = NULL;
  lstatus = NULL;
  editorTextField  = NULL;
}

void pd_view_control::DebugDump()
{
  fprintf ( stderr, "pd_view_control::DebugDump() 0x%tX\n", (uintptr_t)this );//32_to_64 porting
  if (orientation == PDORIENT_PATTERN )
    fprintf ( stderr, "pd_vector_control::DebugDump() orient = PATVIEW\n" );
  else if (orientation == PDORIENT_VECTOR )
    fprintf ( stderr, "pd_vector_control::DebugDump() orient = VECVIEW\n" );
  else if (orientation == PDORIENT_CAPTURE )
    fprintf ( stderr, "pd_vector_control::DebugDump() orient = CAPVIEW\n" );
  fprintf ( stderr, "  times s%" __PRI64_PREFIX "d, e%" __PRI64_PREFIX "d, p%" __PRI64_PREFIX "d ... %" __PRI64_PREFIX "d %" __PRI64_PREFIX "d %" __PRI64_PREFIX "d\n",
	    screen_start_time,
	    screen_end_time,
	    pixel_time,
	    get_sst(),
	    get_set(),
	    get_pt()
	    );//32_to_64_porting

  if ( twin )
    {
      fprintf ( stderr, "  frame window_width = %d, window_height = %d\n",
		twin->getWindowWidth(), twin->getWindowHeight() );
    }
}

void pd_view_control::set_sst ( int64 value )
{
  //fprintf ( stderr, "  pd_view_control::set_sst ( %lld ) %lld \n", value, screen_start_time );
  screen_start_time = value;
}

void pd_view_control::set_set ( int64 value )
{
  //fprintf ( stderr, "  pd_view_control::set_set ( %lld ) %lld \n", value, screen_end_time );
  screen_end_time = value;
}
void pd_view_control::set_pt ( int64 value )
{
    pixel_time = value;
}

int64 pd_view_control::get_sst () { return screen_start_time; }
int64 pd_view_control::get_set () { return screen_end_time; }
int64 pd_view_control::get_pt () { return  pixel_time; }

void pd_view_control::set_lock_time ( int value ){ lock_scroll_time = value; }
void pd_view_control::set_lock_scale ( int value ){ lock_scale  = value; }
void pd_view_control::set_frame ( orientation_frame *value ) { twin = value; }
void pd_view_control::set_orientation ( int value )
{
  orientation = value;
  // fix the embedded arrow button
  Widget arrowb = get_widget ( VCW_FLIP );
  if (arrowb)
    {
      if ( orientation == PDORIENT_PATTERN )
	{
	  XtVaSetValues( arrowb, XmNarrowDirection, XmARROW_DOWN, NULL);
  	  XtUnmanageChild (lock2);
	  XtUnmanageChild (z2);
	  XtUnmanageChild (Z2);
	  XtUnmanageChild (wc2);
          XtVaSetValues( vsb, XmNtopOffset, BHGT+2,  XmNbottomOffset, (BHGT*4)+2, NULL );
	  XtVaSetValues( hsb, XmNrightOffset, RWID+2, XmNleftOffset, 2, NULL );
 	  XtManageChild (lock1);
	  XtManageChild (z1);
	  XtManageChild (Z1);
	  XtManageChild (wc1);
	  XtSetSensitive (z1, true );  // 121194
	  XtSetSensitive (Z1, true );
	  XtSetSensitive (wc1, true );
	}
      else if ( orientation == PDORIENT_VECTOR )
	{
	  XtVaSetValues( arrowb, XmNarrowDirection, XmARROW_UP, NULL);
  	  XtUnmanageChild (lock2);
	  XtUnmanageChild (z2);
	  XtUnmanageChild (Z2);
	  XtUnmanageChild (wc2);
          XtVaSetValues( vsb, XmNtopOffset, BHGT+2,  XmNbottomOffset, (BHGT*4)+2, NULL );
	  XtVaSetValues( hsb, XmNrightOffset, RWID+2, XmNleftOffset, 2, NULL );
 	  XtManageChild (lock1);
	  XtManageChild (z1);
	  XtManageChild (Z1);
	  XtManageChild (wc1);
	  XtSetSensitive (z1, false );  // 121194
	  XtSetSensitive (Z1, false );  // some (minimal) clue that were in a different mode...
	  XtSetSensitive (wc1, false );
	}
       else if ( orientation == PDORIENT_CAPTURE )
	{
	  XtVaSetValues( arrowb, XmNarrowDirection, XmARROW_RIGHT, NULL);
 	  XtUnmanageChild (lock1);
	  XtUnmanageChild (z1);
	  XtUnmanageChild (Z1);
	  XtUnmanageChild (wc1);
	  XtVaSetValues( hsb, XmNrightOffset, (RWID*4)+2, XmNleftOffset, RWID+2, NULL );
	  XtVaSetValues( vsb, XmNtopOffset, 2, XmNbottomOffset, BHGT, NULL );
	  XtManageChild (lock2);
	  XtManageChild (z2);
	  XtManageChild (Z2);
	  XtManageChild (wc2);
	}
    }
}

void pd_view_control::set_widget ( int num, Widget wid )
{
  switch ( num )
    {
    case VCW_CONTAINER:container = wid; break;
    case VCW_DRAW:dra = wid; break;
    case VCW_FLIP:flipper = wid; break;
    case VCW_LOCK1:lock1 = wid; break;
    case VCW_SB1:vsb = wid; break;
    case VCW_z1:z1 = wid; break;
    case VCW_Z1:Z1 = wid; break;
    case VCW_WC1:wc1 = wid; break;
    case VCW_LOCK2:lock2 = wid; break;
    case VCW_SB2:hsb = wid; break;
    case VCW_z2:z2 = wid; break;
    case VCW_Z2:Z2 = wid; break;
    case VCW_WC2:wc2 = wid; break;
    case VCW_LABEL:lstatus = wid; break;
    case VCW_TEXT:editorTextField = wid; break;
    }
}

Widget pd_view_control::get_widget ( int num )
{
  switch ( num )
    {
    case VCW_CONTAINER: return container;
    case VCW_DRAW: return dra;
    case VCW_FLIP: return flipper;
    case VCW_LOCK1: return lock1;
    case VCW_SB1: return vsb;
    case VCW_z1: return z1;
    case VCW_Z1: return Z1;
    case VCW_WC1: return wc1;
    case VCW_LOCK2: return lock2;
    case VCW_SB2: return hsb;
    case VCW_z2: return z2;
    case VCW_Z2: return Z2;
    case VCW_WC2: return wc2;
    case VCW_LABEL: return lstatus;
    case VCW_TEXT: return editorTextField;
    default: return (Widget)NULL;
    }
}

Widget pd_view_control::create_framework ( Widget parent )
{
  int nn = 0;
  short curHeight = 0;
  Widget widx = NULL, lastPane = NULL;
  Widget m_appShell = NULL;
  Widget loc_cont = NULL, creatw = NULL;
  //  int def_orientation = PDORIENT_PATTERN;
  Arg al[20];
  int ac = 0;
  XmString xmstr[2];

  ac = 0;
  XtSetArg(al[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  container = XmCreateForm ( parent, (String)"patdbgWindow", al, ac );

  XtVaSetValues ( container, XmNnavigationType, XmEXCLUSIVE_TAB_GROUP, NULL );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID ); ac++;
  XtSetArg(al[ac], XmNheight, BHGT ); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  flipper = XmCreateArrowButton(container, (String)"flipperButton", al, ac);

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNbottomOffset, BHGT*1 ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR(
		 (char*)"B", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  wc1 = XmCreatePushButton( container, (String)"wc1Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID ); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightOffset, RWID*1 ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR(
		  (char*)"B", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  wc2 = XmCreatePushButton( container, (String)"wc2Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNbottomOffset, BHGT*2 ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR((char*)
		"Z", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  Z1 = XmCreatePushButton( container, (String)"Z1Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightOffset, RWID*2 ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR((char*)
		"Z", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  Z2 = XmCreatePushButton( container, (String)"Z2Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNbottomOffset, BHGT*3 ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR((char*)
		"z", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  z1 = XmCreatePushButton( container, (String)"z1Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightOffset, RWID*3 ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNlabelString, (xmstr[0]=XmStringCreateLtoR((char*)
		"z", XmSTRING_DEFAULT_CHARSET))); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  z2 = XmCreatePushButton( container, (String)"z2Button", al, ac);
  XmStringFree( xmstr[0] );

  ac = 0;
  XtSetArg(al[ac], XmNindicatorSize, 14); ac++;
  XtSetArg(al[ac], XmNwidth, RWID ); ac++;
  XtSetArg(al[ac], XmNheight, BHGT ); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  lock1 = XmCreateToggleButton( container, (String)"lock1Button", al, ac);

  ac = 0;
  XtSetArg(al[ac], XmNindicatorSize, 14); ac++;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNheight, BHGT); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_NONE ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNtraversalOn, False ); ac++;
  lock2 = XmCreateToggleButton( container, (String)"lock2Button", al, ac);

  ac = 0;
  XtSetArg(al[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(al[ac], XmNheight, RWID); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightOffset, (RWID*4)+2 ); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNleftOffset, RWID+2 ); ac++;
  hsb = XmCreateScrollBar( container, (String)"pdHsb", al, ac );

  ac = 0;
  XtSetArg(al[ac], XmNwidth, RWID); ac++;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNtopOffset, BHGT+2 ); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNbottomOffset, (BHGT*4)+2 ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
  vsb = XmCreateScrollBar( container, (String)"pdVsb", al, ac );

  ac = 0;
  XtSetArg(al[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(al[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
  XtSetArg(al[ac], XmNbottomOffset, 20); ac++;
  XtSetArg(al[ac], XmNrightOffset, 20); ac++;
  dra = XmCreateDrawingArea( container, (String)"waveArea", al, ac);
  ac = 0;
  lstatus = XmCreateLabel( container, (String)"lstatusLabel", al, ac);

  // This is a sick hack for an awful design flaw in Motif, that you can't
  // stop the bulletin-board widget from installing it's own translations
  // for return and cancel on its child widgets.  As far as I know, there is
  // no way to tell it not to install these translations.  It appears to
  // install them blindly on any widget which is not an XmText.
  // ...And now its even SICKER, hehehe 1-16-03 VG
  static XtTranslations table = NULL;
  static const char *translations =
    "Shift<KeyPress>Return: DrawingAreaInput()\n\
<KeyPress>Tab: DrawingAreaInput()\n\
Shift<KeyPress>Tab: DrawingAreaInput()\n\
<KeyPress>Return: DrawingAreaInput() \n\
<KeyPress>osfCancel: DrawingAreaInput()\n";
  if (table == NULL)
    table = XtParseTranslationTable(translations);
  XtOverrideTranslations( dra, table);

  XtAddEventHandler ( dra, // catch events OD style
		      ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
		      | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
		      | EnterWindowMask | LeaveWindowMask | KeyPressMask,
		      False, // handle non-maskable events
		      (XtEventHandler)x_events,
		      (XtPointer)this );
  XtAddCallback ( vsb, XmNvalueChangedCallback,  // hook up cb too!
		  (XtCallbackProc) pd_view_control::scroll_vert, (XtPointer)this );
  XtAddCallback ( vsb, XmNdragCallback,
		  (XtCallbackProc) pd_view_control::drag_vert, (XtPointer)this );

  XtAddCallback ( hsb, XmNvalueChangedCallback,  // hook up cb too!
		  (XtCallbackProc) pd_view_control::scroll_horizon, (XtPointer)this );
  XtAddCallback ( hsb, XmNdragCallback,
		  (XtCallbackProc) pd_view_control::drag_horizon, (XtPointer)this );

  XtAddCallback( z1, XmNactivateCallback, z1_callback, (XtPointer)this);
  XtAddCallback( Z1, XmNactivateCallback, Z1_callback, (XtPointer)this);
  XtAddCallback( wc1, XmNactivateCallback, wc1_callback, (XtPointer)this);
  XtAddCallback( z2, XmNactivateCallback, z2_callback, (XtPointer)this);
  XtAddCallback( Z2, XmNactivateCallback, Z2_callback, (XtPointer)this);
  XtAddCallback( wc2, XmNactivateCallback, wc2_callback, (XtPointer)this);
  XtAddCallback( flipper, XmNactivateCallback, flip_callback, (XtPointer)this);

  XtAddCallback(lock1, XmNvalueChangedCallback, lock1_callback, (XtPointer)this);
  XtAddCallback(lock2, XmNvalueChangedCallback, lock2_callback, (XtPointer)this);

  for ( ac=VCW_CONTAINER; ac<VCW_LABEL+1; ac++ ) // manage please
    XtManageChild( get_widget(ac) );

  return container;
}

int pd_view_control::get_orientation () { return orientation; }
int pd_view_control::get_lock_time () { return lock_scroll_time; }
int pd_view_control::get_lock_scale () { return lock_scale; }
orientation_frame *pd_view_control::get_frame() { return twin; }

void pd_view_control::x_events ( Widget dav, XtPointer lframe, XEvent *event )
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe && dav )
	 oframe->ox_events ( dav, (XtPointer) oframe, event );
    }
}

void pd_view_control::scroll_vert(Widget sbx, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc)
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	 oframe->oscroll_vert ( sbx, (XtPointer) oframe, acs );
    }
}

void pd_view_control::drag_vert(Widget sbx, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc)
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	 oframe->odrag_vert ( sbx, (XtPointer) oframe, acs );
    }
}

void pd_view_control::scroll_horizon( Widget sbx, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc)
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	 oframe->oscroll_horz ( sbx, (XtPointer) oframe, acs );
    }
}

void pd_view_control::drag_horizon (Widget sbx, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc)
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	 oframe->odrag_horz ( sbx, (XtPointer) oframe, acs );
    }
}



void pd_view_control::lock2_callback(Widget, XtPointer lframe, XtPointer cbx)
{
  XmToggleButtonCallbackStruct *acs = (XmToggleButtonCallbackStruct *)cbx;
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    {
	      contx->lock_time_view( instx, acs->set );
	    }
	}
    }
}

void pd_view_control::lock1_callback(Widget, XtPointer lframe, XtPointer cbx)
{
  XmToggleButtonCallbackStruct *acs = (XmToggleButtonCallbackStruct *)cbx;
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    {
	      contx->lock_time_view( instx, acs->set );
	    }
	}
    }
}

void pd_view_control::flip_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->flip_segframe (instx); // controller tells you to flip
	}
    }

}

void pd_view_control::z1_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->zoom_in_view (instx); // controller tells you to flip
	}
    }
}

void pd_view_control::z2_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->zoom_in_view (instx); // controller tells you to flip
	}
    }
}

void pd_view_control::Z1_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->zoom_out_view (instx); // controller tells you to flip
	}
    }
}

void pd_view_control::Z2_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->zoom_out_view (instx); // controller tells you to flip
	}
    }
}

void pd_view_control::wc2_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->bestsize_view(instx); // controller tells you to flip
	}
    }
}

void pd_view_control::wc1_callback(Widget, XtPointer lframe, XtPointer)
{
  pd_view_control *pvc = (pd_view_control*)lframe;
  if ( pvc )
    {
      orientation_frame *oframe = pvc->get_frame();
      if ( oframe )
	{
	  int instx = oframe->myself(); // which view are we?
	  pd_controller *contx = oframe->get_controller(); // get pointer to controller
	  if (contx)
	    contx->bestsize_view(instx); // controller tells you to flip
	}
    }
}


//   ####   #####      #    ######  #    #   #####    ##     #####     #     ####
//  #    #  #    #     #    #       ##   #     #     #  #      #       #    #    #
//  #    #  #    #     #    #####   # #  #     #    #    #     #       #    #    #
//  #    #  #####      #    #       #  # #     #    ######     #       #    #    #
//  #    #  #   #      #    #       #   ##     #    #    #     #       #    #    #
//   ####   #    #     #    ######  #    #     #    #    #     #       #     ####

orientation_frame::orientation_frame()
  : matrix_frame(),
    autoscroll_reason(0),
    scroll_wpid(0),
    key_modifier (0),
    controller1(NULL),
    sheet_view (NULL),
    scroll_pos(0),
    scroll_page(1),
    scroll_max(2),
    blaster_pixmap(None),
    blaster(True),
    bpmap_w(0),
    bpmap_h(0),
    instance_number(-1),
    pd_wft_box( (Widget)0 ),          // 89294
    pd_uinst_box( (Widget)0 ),        // 89294
    pd_label_box( (Widget)0 ),        // 89294
    pd_comment_box ( (Widget)0 ),      // 89294
    pd_event_box ( (Widget)0 ),
    pd_tset_box((Widget)0) // 117266
{
}

orientation_frame::~orientation_frame()
{
  if ( blaster_pixmap != None )
    {
      XFreePixmap( XtDisplay(sheet_view->get_widget(VCW_DRAW)), blaster_pixmap );
      blaster_pixmap = None;
      bpmap_w = 0;
      bpmap_h = 0;
    }
}

void orientation_frame::set_myself( int value )  // sheet/engine instance number
{
  instance_number = value;
}

int orientation_frame::myself()   // sheet/engine instance number
{
  return instance_number;
}


void orientation_frame::stuff_bgo ( bgo_frame* )
{
}

void orientation_frame::load_or_execute() // tells the capview that a pseudo_load or pseudo_exec happened
{
}

int orientation_frame::find_pgid ( int pgid_num, int *dim1, int *dim2, int *seg, int, int64 ) // 89294
{
  *dim1 = -1;
  *dim2 = -1;
  *seg = -1;
  return pgid_num; // -1 = success, if bad, passes back the pgid it cant find
}

void orientation_frame::scroll_rc ( int ) { } // scroll the non-time axis
int orientation_frame::get_scroll_rc () { return 0; } // get scroll value for the non-time axis

void orientation_frame::set_view ( pd_view_control *viewx )
{
  sheet_view = viewx;
}

pd_view_control* orientation_frame::get_view()
{
  return sheet_view;
}

int orientation_frame::is_rc_visible( int ) { return 0; } // is the r/c on the screen? 7-7-04 VG
void orientation_frame::update_scrollbars() { }
void orientation_frame::scroll_itime ( int ) { }
void orientation_frame::goto_itime ( int64 ) { }
void orientation_frame::goto_ipin ( int coln, int pos, int cnt, int seg ) { } // SPR 135236 MEM similar to goto_itime but the pin dimension

int orientation_frame::get_blaster () { return blaster; }

int orientation_frame::resize_bpixmap ( int wid, int hgt )
{
  Widget dra = NULL;

  pd_view_control *vc = get_view();
  if (vc)
    dra = vc->get_widget(VCW_DRAW);

  if ( blaster == True && dra != NULL )
    {
      //fprintf ( stderr, "orientation_frame::resize_bpixmap (%d,%d)\n",  wid,  hgt );
      if ( bpmap_w == wid && bpmap_h == hgt )
	{
	  ;  // do nothing, its already created and sized properly
	}
      else // size changed - need to remake the pixmap
	{
	  if (blaster_pixmap != None) // were resizing, dump it
	    {
	      XFreePixmap( XtDisplay(dra), blaster_pixmap );
	      blaster_pixmap = None;
	      bpmap_w = 0;
	      bpmap_h = 0;
	    }

	  if ( wid == 0 || hgt == 0 ) // not valid inputs
	    {
	      blaster_pixmap = None; // leave the pixmap uninitialized.
	      bpmap_w = 0;
	      bpmap_h = 0;
	      return 1; // there are issues
	    }
	}
      if ( blaster_pixmap <= 0 ) // uninitailized
	{
	  int depth = 0;
	  XtVaGetValues ( dra, XtNdepth, &depth, NULL ); // get info out of widget
	  blaster_pixmap = XCreatePixmap( XtDisplay(dra), XtWindow(dra), wid, hgt, depth );
	  bpmap_w = wid;
	  bpmap_h = hgt;
	}
      //   fprintf ( stderr, "set_widgets () blaster_pixmap = 0x%X\n", blaster_pixmap );
      if ( blaster_pixmap <= 0 ) // there is a problem, revert to unbuffered mode
	{
	  blaster = False;
	  bpmap_w = 0;
	  bpmap_h = 0;
	  return 1; // there are issues
	  // fprintf ( stderr, "XCreatePixmap (0x%X,%d,%d,%d) failed\n",
	  //    XtWindow(iwidget), width, height, depth );
	}
      else // were fine, allow it to draw though, genius
	{
	  XRectangle clipit[1];
	  clipit[0].x = 0;
	  clipit[0].y = 0;
	  clipit[0].width = wid;
	  clipit[0].height = hgt;
	  XSetClipRectangles( XtDisplay(dra), (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
	  XSetClipRectangles( XtDisplay(dra), (GC)gcm->get_GC(GCM_4), 0, 0, clipit, 1, Unsorted );
	  XSetClipRectangles( XtDisplay(dra), (GC)gcm->get_GC(GCM_5), 0, 0, clipit, 1, Unsorted );
	  XSetClipRectangles( XtDisplay(dra), (GC)gcm->get_GC(GCM_6), 0, 0, clipit, 1, Unsorted );
	  XSetForeground ( XtDisplay(dra), (GC)gcm->get_GC(GCM_3), 1 );
	  XFillRectangle( XtDisplay(dra), blaster_pixmap, (GC)gcm->get_GC(GCM_3), 0, 0, wid, hgt );
	}
      return 0; // everything is OK
    }
  return -1; // we arent double buffering
}

Pixmap orientation_frame::get_bpixmap()
{
  return blaster_pixmap;
}


// this function will draw an xor box relative to the anchor point 2-5-03 VG
void orientation_frame::draw_funky_box ( Window win, int anchorx, int anchory, int movex, int movey )
{
  XRectangle Rc[1];
  Rc[0].x = Rc[0].y = 0; Rc[0].width = Rc[0].height = 32000; // allow drawing everywhere
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );

  Rc[0].x = anchorx;
  if ( movex < anchorx ) Rc[0].x = movex;  // find the lowest value for origin of X rectangle
  Rc[0].y = anchory;
  if ( movey < anchory ) Rc[0].y = movey;// find the lowest value for origin of X rectangle
  Rc[0].width = abs (movex - anchorx);  // find abs sizes
  Rc[0].height = abs (movey - anchory);
  XFillRectangles( gcm->get_display(), win, (GC)gcm->get_GC(5), Rc, 1 ); // do it.
}

void orientation_frame::update_rc ( int num )  // for incremental updates
{
  fprintf ( stderr, "orientation_frame::update_rc (%d) unimplemented in base class\n", num );
}

pd_controller *orientation_frame::get_controller()
{
  return controller1; // rest of the MVC system
}

void orientation_frame::set_controller(pd_controller *value)
{
  controller1 = value;
}

pd_model *orientation_frame::get_model()
{
  if (controller1)
    return controller1->get_model();
  return NULL;
}

EVD_SetupDef *orientation_frame::get_user_setup()
{
  pd_model *pmod = get_model();
  if ( pmod )
    {
      return pmod->get_user_setup();
    }
  return NULL;
}

EVD_SetupColTypes orientation_frame::get_us_coltype( int native_colnum )
{
  EVD_SetupDef *us = get_user_setup();
  if (us)
    {
      const EVD_SetupColumn_t *cdn = us->GetColumns();
      // column_def *cdn = us->get_col (native_colnum );
      if ( cdn )
	{
	  return cdn[native_colnum].Type;
	}
    }
  return EVD_NoColumnType;
}

int orientation_frame::get_us_colseg( int native_colnum )
{
  EVD_SetupDef *us = get_user_setup();
  if (us)
    {
      const EVD_SetupColumn_t *cdn = us->GetColumns();
      if ( cdn )
	return cdn[native_colnum].Seg;
    }
  return -1;
}

// void orientation_frame::scroll_horz(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
// {
//   orientation_frame *frame = (orientation_frame *)xframe;
//   switch ( acs->reason )
//     {
//     case XmCR_VALUE_CHANGED: case XmCR_DRAG:
//       frame->setScrollCol( acs->value );
//       break;
//     default : break;
//     }
//   frame->update();
//   frame->draw_list_str( "of::scroll_horz");
// }

// void orientation_frame::scroll_vert(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
// {
//   orientation_frame *frame = (orientation_frame *)xframe;
//   switch ( acs->reason )
//     {
//     case XmCR_VALUE_CHANGED: case XmCR_DRAG:
//       frame->setScrollRow( acs->value );
//       break;
//     default : break;
//     }
//   frame->update();
//   frame->draw_list_str( "of::scroll_horz");
// }


void orientation_frame::change_key_modifier ( int set, KeySym symx )
{
  if ( set )
    {
      switch (symx)
	{
	case XK_Control_R :
	case XK_Control_L : //  0xffe3  Control_L
	  key_modifier |= HAS_CTRL; break;
	case XK_Alt_R :
	case XK_Alt_L : // 0xffe9  Alt_L
	  key_modifier |= HAS_ALT; break;
	case XK_Shift_L : // 0xffe1: // Shift_L
	case XK_Shift_R : // 0xffe2: // Shift_R
	  key_modifier |= HAS_SHFT; break;
	case XK_Meta_R :
	case XK_Meta_L : // 0xffe7: // Meta_L
	  key_modifier |= HAS_META; break;
	default : break;
	}
    }
  else
    {
      switch (symx)
	{
	case XK_Control_R :
	case XK_Control_L :
	  key_modifier &= ~HAS_CTRL; break;
	case XK_Alt_R :
	case XK_Alt_L :
	  key_modifier &= ~HAS_ALT; break;
	case XK_Shift_L :
	case XK_Shift_R :
	  key_modifier &= ~HAS_SHFT; break;
	case XK_Meta_R :
	case XK_Meta_L :
	  key_modifier &= ~HAS_META; break;
	default : break;
	}
    }
}

void orientation_frame::clear_key_modifiers ()
{
  key_modifier = 0;
}

int orientation_frame::get_key_modifier ()
{
  return key_modifier;
}

void orientation_frame::key_press_handler ( XEvent *event )   // modular key handler for xevent loop
{
  char xkey[21];
  KeySym keysym;
  int i,len;
  len = XLookupString( (XKeyEvent *)event, xkey, sizeof(xkey) - 1, &keysym, NULL );

  if ( len > 0 ) /* process printable chars */
    {
      for (i = 0; i < len; i++) /* process normal ( accii printable ) keys */
	{
	  if ( xkey[i] == 0x09 )    // move focus after tab pops it out. HELP
	    {
	      pd_view_control *vc = get_view();
	      if (vc)
		ev_ProcessTraversal( XtParent(vc->get_widget(VCW_DRAW)), XmTRAVERSE_CURRENT ); // reget focus
	    }
	}
    }
  else /* process raw key codes */
    {
      change_key_modifier ( True, keysym );
    }
}

void orientation_frame::key_release_handler ( XEvent *event )  // modular key handler for xevent loop
{
  char xkey2[21];
  KeySym keysym2;
  int i2,len2;
  len2 = XLookupString( (XKeyEvent *)event, xkey2, sizeof(xkey2) - 1, &keysym2, NULL );
  if ( len2 > 0 ) /* process printable chars */
    {
      for (i2 = 0; i2 < len2; i2++) /* process normal ( accii printable ) keys */
	{
	  key_actions ( xkey2[i2] );
	}
    }
  else /* process raw key codes */
    {
      change_key_modifier ( False, keysym2 );
      key_actions ( keysym2 );
    }
}

void orientation_frame::key_actions ( char   ) // this is for 'printable' characters
{
 #ifdef HACKHACKHACK
  int our_row = 0, our_col = 0;
  sheet_locale* sml = NULL;
  if ( global_selection ) ///find the 1st thing selected
    {
      if ( sml = global_selection->get_selection (0, sheet_handle) )
	{
	  our_row = sml->get_start_row ();
	  our_col = sml->get_start_col ();
	}
      else
	{
	  fprintf ( stderr, "key_actions(char) nothing selected. \n" );
	  return;
	}
    }
  switch ( akey )
    {
    case 0x0D : // Down
    case 0x0A : // Down
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}
      if ( get_key_modifier() & HAS_SHFT ) // no its modified - go up!!!
	move_to ( our_row-1, our_col );
      else
	move_to ( our_row+1, our_col ); // down
      break;
    case 0x09 : // tabbing Right
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}
      if ( get_key_modifier() & HAS_SHFT ) // no its modified - go left
	move_to ( our_row, our_col-1 );
      else
	move_to ( our_row, our_col+1 );
      ev_ProcessTraversal( XtParent(getDa()), XmTRAVERSE_CURRENT ); // reget focus

      break;
    case 0x08 : //remove a char
    case 0x7F :
      interactive_compose.set_row ( our_row );
      interactive_compose.set_col ( our_col );
      interactive_compose.remove_char();
      if ( interactive_compose.get_itext() )
	{
	  if ( global_selection )
	    global_selection->send_string ( sheet_handle, our_row, our_col, interactive_compose.get_itext() );
	}
      break;
    default:
      // create or interact with the interactive_compose
      interactive_compose.set_row ( our_row );
      interactive_compose.set_col ( our_col );
      interactive_compose.append_char ( akey );
      if ( interactive_compose.get_itext() )
	{
	  if ( global_selection )
	    global_selection->send_string ( sheet_handle, our_row, our_col, interactive_compose.get_itext() );
	}
      //       fprintf (stderr, "key_actions(char) %c 0x%X unhandled.\n", akey, akey  );
      break;
    }
#endif
}

void orientation_frame::key_actions ( KeySym   ) // this is for keys that are not printable.
{
 #ifdef HACKHACKHACK
  int our_row = 0, our_col = 0;
  sheet_locale* sml = NULL;
  if ( global_selection ) // find out where I am now...
    {
      if ( sml = global_selection->get_selection (0, sheet_handle) ) // find out if there is a selected region
	{
	  if ( get_key_modifier() & HAS_SHFT ) // extend key selection
	    {
	      our_row = sml->get_end_row ();
	      our_col = sml->get_end_col ();
	    }
	  else
	    {
	      our_row = sml->get_start_row ();
	      our_col = sml->get_start_col ();
	    }
	}
      else
	{
	  fprintf ( stderr, "key_actions (KeySym)nothing selected. \n" );
	  return;
	}
    }

  switch ( symx )
    {
    case XK_KP_Down :
    case XK_Down : // 0xFF54 Down
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}

      if ( get_key_modifier() & HAS_SHFT ) // extend key selection
	{   // assumes a selection exists, it is the 1st selection,
	  // the sentinal has been set, each operation also closes
	  // the selection. lets do it.
	  key_goto ( our_row+1, our_col );
	}
      else if ( get_key_modifier() & HAS_CTRL ) move_to ( getLocalRows(), our_col );
      else move_to ( our_row+1, our_col );
      break;
    case XK_KP_Left :
    case XK_Left : // 0xFF51 Left
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}

      if ( get_key_modifier() & HAS_SHFT ) key_goto ( our_row, our_col-1 );
      else if ( get_key_modifier() & HAS_CTRL ) move_to ( our_row, 0 );
      else move_to ( our_row, our_col-1 );
      break;
    case XK_KP_Up :
    case XK_Up : // 0xFF52  Up
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}

      if ( get_key_modifier() & HAS_SHFT ) key_goto ( our_row-1, our_col );
      else if ( get_key_modifier() & HAS_CTRL ) move_to ( 0, our_col );
      else move_to ( our_row-1, our_col );
      break;
    case XK_KP_Right :
    case XK_Right : // 0xFF53 Right
      if ( interactive_compose.get_itext() ) // commit changes
	{
	  isingle_enter ( interactive_compose.get_row(),
			  interactive_compose.get_col(),
			  interactive_compose.get_itext() );
	  interactive_compose.Zap();
	}

      if ( get_key_modifier() & HAS_SHFT ) key_goto ( our_row, our_col+1 );
      else if ( get_key_modifier() & HAS_CTRL ) move_to ( our_row, getLocalCols() );
      else move_to ( our_row, our_col+1 );
      break;
    case XK_Escape : // 0xFF1B   Escape
      if ( interactive_compose.get_itext() ) // clear changes
	{
	  interactive_compose.set_row ( -2 );
	  interactive_compose.set_col ( -2 );
	  interactive_compose.change_itext( NULL );
	  if ( global_selection )
	    global_selection->send_string (sheet_handle, our_row, our_col, "" );
	}
      isingle_cancel ( our_row, our_col ); // edit is canceled
      move_to ( our_row, our_col ); // move bask to cell
      break;
    case XK_KP_Home :
    case XK_Home : // 0xFF50 home
      if ( get_key_modifier() & HAS_SHFT ) key_goto ( 0,0 ); // continue selection
      else move_to (0,0);
      break;
    case XK_KP_End :
    case XK_End : // 0xFF57 end
      if ( get_key_modifier() & HAS_SHFT ) key_goto (  getLocalRows(), getLocalCols() ); // continue selection
      else move_to ( getLocalRows(), getLocalCols() );
      break;
    case XK_KP_Page_Up :
    case XK_Page_Up : // 0xFF55  Prior (pageup)
     if ( get_key_modifier() & HAS_SHFT ) key_goto (  our_row-created_rows, our_col ); // continue selection
      else if ( get_key_modifier() & HAS_ALT ) move_to ( our_row, our_col-created_cols );
      else move_to ( our_row-created_rows, our_col );
      break;
    case XK_KP_Page_Down :
    case XK_Page_Down :  // 0xFF56 Next (pagedown)
      if ( get_key_modifier() & HAS_SHFT ) key_goto ( our_row+created_rows, our_col ); // continue selection
      else if ( get_key_modifier() & HAS_ALT ) move_to ( our_row, our_col+created_cols );
      else move_to ( our_row+created_rows, our_col );
      break;
    case XK_Undo : // undo
    case XK_F14 : //0xFFCB sun undo, F14
      do_undo();
      break;
    case XK_F16 : // 0xFFCD copy sun  F16
      do_copy();
      break;
    case XK_F18 : // 0xFFCF paste sun F18
      do_paste();
      break;
    case XK_F20 : // 0xFFD1 cut sun  F20
      do_cut();
      break;
    case XK_F22 : // 0xFFD3 printscreen sun F22
    default:
      //    fprintf (stderr, "key_actions (keysym) %s 0x%X unhandled.\n", XKeysymToString(symx), symx  );
      break;
    }
#endif
}

void orientation_frame::isingle_edit ( int  , int   )   // send cell text to command line
{
#ifdef HACKHACKHACK
//   if ( get_command_txt() == NULL ) return;
    escape_b.set_row (row);
    escape_b.set_col (col);
    escape_b.change_itext (get_string ( row, col,getExprDisplay(),getSiteDisplay () )); // incase they hit escape to cancel the edit
    if ( global_selection)
      global_selection->send_string ( sheet_handle, row, col,
				      get_string ( row, col,getExprDisplay(),getSiteDisplay()) );
#endif
}

void orientation_frame::isingle_enter ( int  , int  , const char *  )  // edit is accepted
{
#ifdef HACKHACKHACK
  undo_b.set_row (row);  // fill the undo buffer
  undo_b.set_col (col);
  undo_b.change_itext ( get_string ( row, col, getExprDisplay(), getSiteDisplay() )); // capture the former value
//   fprintf ( stderr, "orientation_frame::orientation_frame::isingle_enter (%d,%d, %s) sh = %d \n",
// 	  row, col, str?str:"", sheet_handle );
  set_string ( row, col, str ); // tell the datasource
  escape_b.set_row (-1);  // disable the escape
  escape_b.set_col (-1);
  escape_b.change_itext (NULL);
#endif
}

void orientation_frame::isingle_cancel ( int  , int   )  // edit is canceled
{
#ifdef HACKHACKHACK

  if ( escape_b.get_row() > -1 &&  escape_b.get_col() > -1 )
    if ( global_selection)
      global_selection->send_string ( sheet_handle, row, col, escape_b.get_itext()?escape_b.get_itext():"" );
  escape_b.set_row (-1);
  escape_b.set_col (-1);
  escape_b.change_itext (NULL); // incase they hit escape to cancel the edit
#endif
}

void orientation_frame::icmd_update( const char *  )   // interactive command line focus update
{

}

void orientation_frame::icmd_move( int   )  // command line move request
{
#ifdef HACKHACKHACK
  int our_row = 0, our_col = 0;
  sheet_locale* sml = NULL;
  if ( global_selection ) // find out where I am now...
    {
      if ( sml = global_selection->get_selection (0, sheet_handle) )
	{
	  our_row = sml->get_start_row ();
	  our_col = sml->get_start_col ();
	}
      else
	{
	  fprintf ( stderr, "key_actions (KeySym)nothing selected. \n" );
	  return;
	}
    }
  switch ( traverse_direction )
    {
    case MOVE_DIR_LEFT:   move_to ( our_row, our_col-1 ); break;
    case MOVE_DIR_RIGHT:  move_to ( our_row, our_col+1 ); break;
    case MOVE_DIR_UP:     move_to ( our_row-1, our_col );  break;
    case MOVE_DIR_DOWN:   move_to ( our_row+1, our_col ); break;
    case MOVE_DIR_NONE:
    default:
      break;
    }
  // refocus on sheet
  ev_ProcessTraversal( XtParent(getDa()), XmTRAVERSE_CURRENT );
#endif
}

void orientation_frame::icmd_accept( const char * , int   )  // accept command line focus string
{
  int our_row = 0, our_col = 0;
#ifdef HACKHACKHACK
  sheet_locale* sml = NULL;
  if ( global_selection ) // find out where I am now...
    {
      if ( sml = global_selection->get_selection (0, sheet_handle) )
	{
	  our_row = sml->get_start_row ();
	  our_col = sml->get_start_col ();
	}
      else
	{
	  fprintf ( stderr, "key_actions (KeySym)nothing selected. \n" );
	  return;
	}
    }
  undo_b.set_row (our_row);  // fill the undo buffer
  undo_b.set_col (our_col);
  undo_b.change_itext ( get_string ( our_row, our_col, getExprDisplay(), getSiteDisplay() ));
  set_string ( our_row, our_col, string ); // tell the datasource
  // now traverse
  switch ( traverse_direction )
    {
    case MOVE_DIR_LEFT:   move_to ( our_row, our_col-1 ); break;
    case MOVE_DIR_RIGHT:  move_to ( our_row, our_col+1 ); break;
    case MOVE_DIR_UP:     move_to ( our_row-1, our_col );  break;
    case MOVE_DIR_DOWN:   move_to ( our_row+1, our_col ); break;
    case MOVE_DIR_NONE:
    default:
      break;
    }
  // refocus on sheet
  ev_ProcessTraversal( XtParent(getDa()), XmTRAVERSE_CURRENT );
#endif
}

void orientation_frame::mouse_select_start ( int xpixel, int ypixel )
{
  bgo_frame* whereami = (bgo_frame*)findBgo ( xpixel, ypixel ); //lookup the cell
  //  fprintf ( stderr, "mouse_select_start(%d,%d) = 0x%X\n", xpixel, ypixel, whereami  );
#ifdef HACKHACKHACK
  int xrow, xcol, handle;
  if (whereami)
    {
      xrow = whereami->getAppRow();
      xcol = whereami->getAppCol();
      // fprintf ( stderr, "mouse_select_start(%d,%d) = %d, %d\n", xpixel, ypixel, xrow, xcol );

      if ( xrow == -1  && xcol == -1 ) // select all!!!
	{
	  select_all_sheet();
	  return;  // do nothing in the corner... NO! select all/row/col!!!
	}
      if ( xrow == -1 || xcol == -1 ) // select whole rows / cols
	{
	  if (! (get_key_modifier() & HAS_CTRL) )
	    clear_select_range (); // clear old selections if ctrl isnt pressed.
	  if ( global_selection )
	    {
	      if ( xrow == -1 ) // were doing columns....
		{
		  global_selection->start_a_selection ( 0, xcol, sheet_handle );  // from row 0, even if hidden.
		  handle = global_selection->get_current_selection_handle(sheet_handle); // get handle, we may be doing extended selections
		  global_selection->complete_a_selection (handle, getLocalRows(), xcol ); // to the last row
		}
	      else if ( xcol == -1 ) // were doing columns....
		{
		  global_selection->start_a_selection ( xrow, 0, sheet_handle );  // from col 0, even if hidden.
		  handle = global_selection->get_current_selection_handle(sheet_handle); // get handle, we may be doing extended selections
		  global_selection->complete_a_selection (handle, xrow, getLocalCols() ); // to the last col
		}
	    }
	  return;
	}

      // handle control = extended mode - it can only come in as selected.
      // handle shift = continue selection
      // handle selected + hotspots for selection ops

      if (! (get_key_modifier() & HAS_CTRL) )
	clear_select_range (); // clear old selections
      if ( global_selection )
	global_selection->start_a_selection ( xrow, xcol, sheet_handle );  // append new selection location
      isingle_edit ( xrow, xcol );  // send the 1st selected cell text to command line

      update();    // update the display, weve had changes.
      draw_list_str("of::mouse_select_start");
    }
#endif
}

void orientation_frame::mouse_select_continue ( int xpixel, int ypixel )
{
  int xrow= -1, xcol = -1;
  bgo_frame* whereami = (bgo_frame*)findBgo ( xpixel, ypixel ); //lookup the cell
#ifdef HACKHACKHACK
  if (whereami)
    {
      xrow = whereami->getAppRow();
      xcol = whereami->getAppCol();

      //   fprintf ( stderr, "mouse_select_continue (%d,%d) = %d, %d\n", xpixel,ypixel, xrow, xcol );

      if ( global_selection )
	{
	  int handle = global_selection->get_current_selection_handle(sheet_handle);
	  global_selection->continue_a_selection ( handle, xrow, xcol );
	}
      update();
      draw_list_str("of::mouse_select_continue");
    }
#endif
}

void orientation_frame::mouse_select_end ( int xpixel, int ypixel )
{
  int xrow = -1, xcol = -1;
  bgo_frame* whereami = (bgo_frame*)findBgo ( xpixel, ypixel ); //lookup the cell
#ifdef HACKHACKHACK
  if (whereami)
    {
      xrow = whereami->getAppRow();
      xcol = whereami->getAppCol();

      //     fprintf ( stderr, "mouse_select_end (%d,%d) = %d, %d\n", xpixel,ypixel, xrow, xcol );

      if ( global_selection )
	{
	  int handle = global_selection->get_current_selection_handle(sheet_handle);
	  global_selection->complete_a_selection (handle, xrow, xcol);
	}
      update();
      draw_list_str("of::mouse_select_end");
    }
#endif
}


void orientation_frame::key_goto( int row, int col ) // for key extend selection
{
  if ( row < 0 ) row = 0;
  else if ( row > getLocalRows() )
     row = getLocalRows();
  if ( col < 0 ) col = 0;
  else if ( col > getLocalCols() )
    col = getLocalCols() ;
#ifdef HACKHACKHACK
  if ( global_selection )
    {
      global_selection ->continue_a_selection ( 0, row, col );

      if ( is_cell_visible ( row, col ) == False ) // is this cell location visible
	make_cell_visible ( row, col );

      update();
      draw_list_str("of::key_goto");
    }
#endif
}

void orientation_frame::auto_size ( int , int which ) // derived to get to get_string
{
  int width, max_width = -1; // default value
  int row, rows = getLocalRows(); // may need to change this to getAppRows();
  int slen =0;
  char *str = NULL;

  for ( row = 0; row < rows; row++ )
    {
#ifdef HACKHACKHACK
      str = (char*) get_string ( row, which, getExprDisplay(), getSiteDisplay() );
#endif
      if ( str ) // dont do nulls.
	{
	  slen = strlen(str);
	  width = XTextWidth (local_gcm->get_font(GCM_0), str, slen ); // may need to pick font# used
	  if ( width > max_width )
	    max_width = width;
	}
    }
  if ( max_width > 0 )
    {
      setWidth ( which, max_width );
    }

}

int orientation_frame::is_cell_visible ( int row, int col )  // is this cell location visible
{
  if ( row >= scroll_row && row < scroll_row + created_rows
       && col >= scroll_col && col < scroll_col + created_cols ) return True;
  return False;
}

void orientation_frame::move_to( int row, int col )   // traverse move
{
  ////// wrapping around at ends is NOT excel behavior
  // if ( row < 0 ) row = getLocalRows(); // do row/col limit checks...
  // else if ( row > getLocalRows() ) row = 0;
  // if ( col < 0 ) col = getLocalCols();
  // else if ( col > getLocalCols() ) col = 0;

  if ( row < 0 ) row = 0;
  else if ( row > getLocalRows() )
    row = getLocalRows();
  if ( col < 0 ) col = 0;
  else if ( col > getLocalCols() )
    col = getLocalCols() ;

  // is the new location visible???
  if ( is_cell_visible ( row, col ) == False ) // is this cell location visible
    make_cell_visible ( row, col );
#ifdef HACKHACKHACK

  clear_select_range (); // clear old selections

  if ( global_selection )
    {
      global_selection ->single_selection  ( row, col, sheet_handle ); // append new selection location
      isingle_edit ( row, col );  // send cell text to command line
      update();
      draw_list_str("of::move_to");
    }
#endif
}


void orientation_frame::make_cell_visible ( int row, int col ) // make cell location visible
{
  //int did_row = False;
  //int did_col = False;

  // whats it take to make it visible ??
  // we know these things:
  //  -what the scroll position is == scroll_row, scroll_col
  //  -how wide the titles are == col0_width, row0_height
  //  -how wide the r/c are == getWidth(nn), getHeight(nn)
  //  -how wide the window is == window_width, window_height
  //  -how many cells are on the screen == created_rows, created_cols
  //  -where we want want to move to.

  // if its on the left or top relative to the current position, then
  // we have to scroll towards 0. we should be able to just scroll
  // the damn thing and be done with it.
  pd_view_control *vc = get_view();
  if (vc)
    {
      if ( scroll_row > row ) // this works
	{
	  setScrollRow(row);
	  EVM_position_scrollbar ( vc->get_widget(VCW_SB1), row, False ); // update scrollbar too.
	  //did_row = True;
	}

      if ( scroll_col > col ) // this works
	{
	  setScrollCol(col);
	  EVM_position_scrollbar ( vc->get_widget(VCW_SB2), col, False );// update scrollbar too.
	  //did_col = True;
	}
    }
  // if its on the bottom or right, we have to scroll when the cell in
  // question is either offscreen entirely, or partiall off screen,
  // and then that cell is place at the last fully visible row or column

  int target_col = col;
  int target_row = row;
  int locked_cols_width = 0; // this will be used in the future
  int locked_rows_height = 0; // this will be used in the future

#ifdef HACKHACKHACK

  if ( did_row == False )
    {
      int row_work_area = /* window_height -*/ row0_height - locked_rows_height;
      // now calc which scroll position will put the requested col FULLY
      // on the bottom of the window.

      // fprintf ( stderr, "is_cell_visible(%d,%d) need row adjustment scroll = %d,%d \n",
      // row, col, scroll_row, scroll_col);
      // fprintf ( stderr, "== wh = %d, rwa = %d\n", window_height, row_work_area );


      while ( row_work_area <= window_height )
	{
	  row_work_area += getHeight ( target_row );
	  // fprintf ( stderr, "===  rwa = %d, tr = %d, trh = %d\n",
	  // row_work_area, target_row, getHeight ( target_row ) );
	  target_row--;
	}

      target_row++; // we went too far.

      if ( target_row > -1 )
	if ( scroll_row != target_row )
	  {
	    // fprintf ( stderr, "==== ends up  rwa = %d, tr = %d\n",
	    // row_work_area, target_row );
	    setScrollRow(target_row);
	    EVM_position_scrollbar ( getVsb(), target_row, False ); // update scrollbar too.
	  }
    }
  if ( did_col == False )
    {
      int col_work_area = /* window_width - */ col0_width - locked_cols_width;
      // now calc which scroll position will put the requested col FULLY
      // on the right side of the window.
      while ( col_work_area < window_width )
	{
	  col_work_area += getWidth ( target_col );
	  target_col--;
	}
      target_col++;
      if ( target_col > -1 )
	if ( scroll_col != target_col )
	  {
	    setScrollCol( target_col );
	    EVM_position_scrollbar ( getHsb(), target_col, False ); // update scrollbar too.
	  }
    }
#endif
}

void orientation_frame::draw_list_str ( const char *string )
{
  if (string )
    {
      fprintf ( stderr, "of::draw_list_str(%s)\n", string );
    }
  draw_list();
}

void orientation_frame::mouse_double_click ( int, int )  // 89294
{
  fprintf ( stderr, "orientation_frame::mouse_double_click\n" );
}

void orientation_frame::ox_events ( Widget, XtPointer, XEvent * ) { }
void orientation_frame::oscroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct * ) { }
void orientation_frame::odrag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ){ }
void orientation_frame::oscroll_horz(Widget, XtPointer, XmScrollBarCallbackStruct * ) { }
void orientation_frame::odrag_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ) { }


void orientation_frame::spawn_editor (  EVD_SetupColTypes which )  // 89294
{
  XmString label = NULL;
  int num = 0;
  Cardinal ac = 0;
  Arg args[25];

  switch ( which )
    {
    case EVD_ShowWFTRef:
      {
          // if this pdo is in patsetup mode, then we'll look/store
          // timeset objects.
           if( pd_tset_box == NULL ) // make on demand
                {
		  //label = XmStringCreate((char*)"Select a TimeSet", XmSTRING_DEFAULT_CHARSET);
		  label = XmStringCreate((char*)"Select a WFTRef", XmSTRING_DEFAULT_CHARSET);
                    ac = 0;
                    XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
                    //XtSetArg(args[ac], XmNtitle, "Change TimeSet"); ac++;
                    XtSetArg(args[ac], XmNtitle, "Change WaveformTable Reference"); ac++;
                    pd_tset_box = XmCreateSelectionDialog( mainWindow, (String)"FindWFTRef", args, ac );
                    XtAddCallback ( pd_tset_box, XmNmapCallback, (XtCallbackProc) orientation_frame::map_tset_box, this );
                    XtAddCallback ( pd_tset_box, XmNokCallback, (XtCallbackProc) orientation_frame::got_tset_change, this );
                    XtUnmanageChild ( XmSelectionBoxGetChild ( pd_tset_box, XmDIALOG_HELP_BUTTON ));
                    XtUnmanageChild ( XmSelectionBoxGetChild ( pd_tset_box, XmDIALOG_APPLY_BUTTON ));
                    XmStringFree(label);
                }
                if( XtIsManaged (pd_tset_box))
                    XtCallCallbacks ( pd_tset_box, XmNmapCallback, 0 );
                else XtManageChild (pd_tset_box);
        }
    break;
    case EVD_ShowUInst:
      {
	if (pd_uinst_box == NULL )
	  {
	    label = XmStringCreate((char*)"Enter a MicroInstruction", XmSTRING_DEFAULT_CHARSET);
	    ac = 0;
	    XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
	    XtSetArg(args[ac], XmNtitle, "MicroInstruction"); ac++;
	    pd_uinst_box = XmCreatePromptDialog( mainWindow, (String)"ChangeUinst", args, ac );
	    XtUnmanageChild( XmSelectionBoxGetChild(  pd_uinst_box, XmDIALOG_APPLY_BUTTON));
	    XtUnmanageChild( XmSelectionBoxGetChild(  pd_uinst_box, XmDIALOG_HELP_BUTTON));
	    XtAddCallback ( pd_uinst_box, XmNmapCallback, (XtCallbackProc) orientation_frame::map_uinst_box, this );
	    XtAddCallback ( pd_uinst_box, XmNokCallback, (XtCallbackProc) orientation_frame::got_uinst_change, this );
	    XmStringFree(label);
 	  }
	if ( !XtIsManaged (pd_uinst_box ))
	  XtManageChild (pd_uinst_box );
      }
    break;
    case EVD_ShowEvent:
    break;
    case EVD_ShowComment:
      {
	if (pd_comment_box == NULL )
	  {
	    label = XmStringCreate((char*)"Enter a Comment", XmSTRING_DEFAULT_CHARSET);
	    ac = 0;
	    XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
	    XtSetArg(args[ac], XmNtitle, "Comment"); ac++;
	    pd_comment_box  = XmCreatePromptDialog( mainWindow, (String)"ChangeComment", args, ac );
	    XtUnmanageChild( XmSelectionBoxGetChild( pd_comment_box, XmDIALOG_APPLY_BUTTON));
	    XtUnmanageChild( XmSelectionBoxGetChild( pd_comment_box, XmDIALOG_HELP_BUTTON));
	    XmStringFree(label);
	    XtAddCallback ( pd_comment_box, XmNmapCallback, (XtCallbackProc) orientation_frame::map_comment_box, this );
	    XtAddCallback ( pd_comment_box, XmNokCallback, (XtCallbackProc) orientation_frame::got_comment_change, this );
	  }
	if ( !XtIsManaged (pd_comment_box ))
	  XtManageChild ( pd_comment_box);
      }
    break;
    case EVD_ShowLabel:
      {
	if (pd_label_box == NULL )
	  {
	    label = XmStringCreate((char*)"Enter a Label", XmSTRING_DEFAULT_CHARSET);
	    ac = 0;
	    XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
	    XtSetArg(args[ac], XmNtitle, "Label"); ac++;
	    pd_label_box = XmCreatePromptDialog( mainWindow, (String)"ChangeLabel", args, ac );
	    XtUnmanageChild( XmSelectionBoxGetChild( pd_label_box, XmDIALOG_APPLY_BUTTON));
	    XtUnmanageChild( XmSelectionBoxGetChild( pd_label_box, XmDIALOG_HELP_BUTTON));
	    XmStringFree(label);
	    XtAddCallback ( pd_label_box, XmNmapCallback, (XtCallbackProc) orientation_frame::map_label_box, this );
	    XtAddCallback ( pd_label_box, XmNokCallback, (XtCallbackProc)  orientation_frame::got_label_change, this );
	  }
	if ( !XtIsManaged (pd_label_box ))
	  XtManageChild (pd_label_box );
      }
    break;
    default : break; // no other editors...
    }
}


void orientation_frame::got_tset_change( Widget, XtPointer xframe, XmSelectionBoxCallbackStruct * cbs) // 117266
{
    orientation_frame *oframe = (orientation_frame *)xframe;
    if(oframe)
    {
        pd_controller *pcon = oframe->get_controller();
        char *wftname = NULL;
        xselect *epoint = NULL;
        pd_model *pmod = oframe->get_model();
        if(pmod && pcon )
        {
            epoint = pmod->get_edit_point();
            if(epoint) // find out what type column this is from the epoint
            {
                if( epoint->selecttype() == SEL_RC_DATA ) // stay on target
                {
                    if( (EVD_SetupColTypes)epoint->coltype() == EVD_ShowWFTRef ) // were still on track
                    {
                        if( XmStringGetLtoR ( cbs->value, XmSTRING_DEFAULT_CHARSET, &wftname ) )
                        {
                            pcon->string_at_cursor ( oframe, wftname );
                            if( wftname ) XtFree ( wftname );
                        }
                    }
                }
            }
        }
    }
}

void orientation_frame::map_tset_box( Widget wid, XtPointer xframe, XmSelectionBoxCallbackStruct * )// 117266
{
    // are we at a breakpoint ??? I dont care.
    orientation_frame *oframe = (orientation_frame *)xframe;
    SharedMemory::lock shmLock;
    EVO_PatSetup *pset = EV_CURTP->GetActivePatSetup();
    if(pset && oframe )
    {
        pd_model *pmod = oframe->get_model();
        xselect *epoint = NULL;
        time_farm *tfn = NULL;
        int seg = 0, ndx = 0, numt = 0; // get this from the epoint?
        int ww= 0,wfts = 0;
        char_list_xt *Wftz = NULL;

        if(pmod) // get seg from epoint
        {
            epoint = pmod->get_edit_point();
            if(epoint )
            {
                seg = epoint->segment();
                tfn = pmod->get_seg_timefarm (0, seg );
                if(tfn) numt = tfn->get_count(0) - 1;
                ndx = (epoint->start_count() - 1) - numt;
            }
        }
        //wfts =  pset->GetNumTimeSets();
        wfts =  pset->GetNumWaveformRefs();
        Widget listx = XmSelectionBoxGetChild ( wid, XmDIALOG_LIST );
        XmListDeleteAllItems ( listx );
        if( wfts > 0 )
        {
            Wftz = new char_list_xt ( wfts, 80 );   // create str container
            for(ww=0; ww<wfts; ww++)
            {
                //Wftz->set_entry (ww, pset->GetWaveformRefCellString (ww, Clocking::T0, EV_TS_USER_NAME, ev_ShowValue));
                Wftz->set_entry (ww, pset->GetWaveformRef(ww));
            }
        }
        XmListAddItems (listx, Wftz->create_string_table(), wfts, 0 );
        delete Wftz;

        const char *wtf_str = pmod->get_wft(0, seg, ndx );
        // and jam it into the text field.
        Widget textfield = XmSelectionBoxGetChild ( wid, XmDIALOG_TEXT);
        if( textfield )
        {
            XmTextFieldSetString ( textfield, (char*)(wtf_str?wtf_str:"") );
            XmTextFieldSetSelection( textfield, 0, XmTextGetLastPosition(textfield), CurrentTime);
        }
    }
    else
    {
        Widget listx = XmSelectionBoxGetChild ( wid, XmDIALOG_LIST );
        XmListDeleteAllItems ( listx );
    }
}



void orientation_frame::map_label_box( Widget wid, XtPointer xframe, XmSelectionBoxCallbackStruct * ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  SharedMemory::lock shmLock;
  if ( oframe )
    {
      pd_model *pmod = oframe->get_model();
      xselect *epoint = NULL;
      time_farm *tfn = NULL;
      int seg = 0; // get this from the epoint?
      int ndx = 0,  numt = 0;
      if (pmod) // get seg from epoint
	{
	  epoint = pmod->get_edit_point();
	  if (epoint)
	    {
 	      // get the current string from here...
	      seg = epoint->segment();
	      tfn = pmod->get_seg_timefarm (0, seg );
	      if (tfn) numt = tfn->get_count(0) - 1;
	      ndx = (epoint->start_count() - 1) - numt; // subtract 1 to get to the real iNDeX AND subtract off the scroll index
 	      const char *label_str = pmod->get_label(0, seg, ndx );
	      // and jam it into the text field.
	      Widget textfield = XmSelectionBoxGetChild ( wid, XmDIALOG_TEXT);
	      if ( textfield )
		{
		  XmTextFieldSetString ( textfield, (char*)(label_str?label_str:"") );
		  XmTextFieldSetSelection( textfield, 0, XmTextGetLastPosition(textfield), CurrentTime);
		}
	    }
	}
    }
}

void orientation_frame::got_label_change(Widget, XtPointer xframe, XmSelectionBoxCallbackStruct *cbs ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  if (oframe)
    {
      pd_controller *pcon = oframe->get_controller();
      char *wftname = NULL;
      xselect *epoint = NULL;
      pd_model *pmod = oframe->get_model();
      if (pmod && pcon )
	{
	  epoint = pmod->get_edit_point();
	  if (epoint) // find out what type column this is from the epoint
	    {
	      if ( epoint->selecttype() == SEL_RC_DATA ) // stay on target
		{
		  if ( (EVD_SetupColTypes)epoint->coltype() == EVD_ShowLabel ) // were still on track
		    {
		      if ( XmStringGetLtoR ( cbs->value, XmSTRING_DEFAULT_CHARSET, &wftname ) )
			{
			  pcon->string_at_cursor ( oframe, wftname );
			  if ( wftname ) XtFree ( wftname );
			}
		    }
		}
	    }
	}
    }
}

void orientation_frame::map_comment_box( Widget wid, XtPointer xframe, XmSelectionBoxCallbackStruct * ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  SharedMemory::lock shmLock;
  if ( oframe )
    {
      pd_model *pmod = oframe->get_model();
      xselect *epoint = NULL;
      time_farm *tfn = NULL;
      int seg = 0; // get this from the epoint?
      int ndx = 0, numt = 0;
      if (pmod) // get seg from epoint
	{
	  epoint = pmod->get_edit_point();
	  if (epoint)
	    {
 	      // get the current string from here...
	      seg = epoint->segment();
	      tfn = pmod->get_seg_timefarm (0, seg );
	      if (tfn) numt = tfn->get_count(0) - 1;
	      ndx = (epoint->start_count() - 1) - numt; // subtract 1 to get to the real iNDeX AND subtract off the scroll index
 	      const char *comment_str = pmod->get_comment(0, seg, ndx );
	      // and jam it into the text field.
	      Widget textfield = XmSelectionBoxGetChild ( wid, XmDIALOG_TEXT);
	      if ( textfield )
		{
		  XmTextFieldSetString( textfield, (char*)(comment_str?comment_str:"") );
		  XmTextFieldSetSelection( textfield, 0, XmTextGetLastPosition(textfield), CurrentTime);
		}
	    }
	}
    }
}

void orientation_frame::got_comment_change( Widget, XtPointer xframe, XmSelectionBoxCallbackStruct *cbs ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  if (oframe)
    {
      pd_controller *pcon = oframe->get_controller();
      char *wftname = NULL;
      xselect *epoint = NULL;
      pd_model *pmod = oframe->get_model();
      if (pmod && pcon )
	{
	  epoint = pmod->get_edit_point();
	  if (epoint) // find out what type column this is from the epoint
	    {
	      if ( epoint->selecttype() == SEL_RC_DATA ) // stay on target
		{
		  if ( (EVD_SetupColTypes)epoint->coltype() == EVD_ShowComment ) // were still on track
		    {
		      if ( XmStringGetLtoR ( cbs->value, XmSTRING_DEFAULT_CHARSET, &wftname ) )
			{
			  pcon->string_at_cursor ( oframe, wftname );
			  if ( wftname ) XtFree ( wftname );
			}
		    }
		}
	    }
	}
    }
}

void orientation_frame::map_uinst_box( Widget wid, XtPointer xframe, XmSelectionBoxCallbackStruct * ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  if ( oframe )
    {
      pd_model *pmod = oframe->get_model();
      xselect *epoint = NULL;
      time_farm *tfn = NULL;
      int seg = 0; // get this from the epoint?
      int ndx = 0, numt = 0;
      if (pmod) // get seg from epoint
	{
	  epoint = pmod->get_edit_point();
	  if (epoint)
	    {
 	      // get the current string from here...
	      seg = epoint->segment();
	      tfn = pmod->get_seg_timefarm (0, seg );
	      if (tfn) numt = tfn->get_count(0) - 1;
	      ndx = (epoint->start_count() - 1) - numt; // subtract 1 to get to the real iNDeX AND subtract off the scroll index
 	      const char *ucode_str = pmod->get_ucode(0, seg, ndx);
	      // and jam it into the text field.
	      Widget textfield = XmSelectionBoxGetChild ( wid, XmDIALOG_TEXT);
	      if ( textfield )
		{
		  XmTextFieldSetString( textfield, (char*)(ucode_str?ucode_str:"") );
		  XmTextFieldSetSelection( textfield, 0, XmTextGetLastPosition(textfield), CurrentTime);
		}
	    }
	}
    }
}

void orientation_frame::got_uinst_change( Widget, XtPointer xframe, XmSelectionBoxCallbackStruct *cbs ) // 89294
{
  orientation_frame *oframe = (orientation_frame *)xframe;
  if (oframe)
    {
      pd_controller *pcon = oframe->get_controller();
      char *uinstname = NULL;
      xselect *epoint = NULL;
      pd_model *pmod = oframe->get_model();
      if (pmod && pcon )
	{
	  epoint = pmod->get_edit_point();
	  if (epoint) // find out what type column this is from the epoint
	    {
	      if ( epoint->selecttype() == SEL_RC_DATA ) // stay on target
		{
		  if ( (EVD_SetupColTypes)epoint->coltype() == EVD_ShowUInst ) // were still on track
		    {
		      if ( XmStringGetLtoR ( cbs->value, XmSTRING_DEFAULT_CHARSET, &uinstname ) )
			{
			  pcon->string_at_cursor ( oframe, uinstname );
			  if ( uinstname ) XtFree ( uinstname );
			}
		    }
		}
	    }
	}
    }
}


// 119017 04-30-2008 AE
// Update the status line after moving the cursor with the arrow keys.
void orientation_frame::update_status_bar_after_rc_change (int rc)
{

   char sel_report[2048];
   sel_report[0] = char(0);

   SharedMemory::lock shmLock;

   pd_model *pmod = get_model(); // get model for conversion data, select log
   if ( pmod )
   {
      xselect *epoint = pmod->get_edit_point();  // get alias editing going
      if (epoint)
      {
         EVD_SetupColTypes section = (EVD_SetupColTypes)epoint->coltype();
         switch (section)
         {
           case EVD_ShowEvent:
             {
                int colseg = get_us_colseg(rc);
                int ufpd_pos = epoint->start_char();
                int count = epoint->start_count();
                sprintf (sel_report, "Count[%d] TriggerRef[%s]",
                         count, pmod->get_triggerref_name (ufpd_pos) );
                break;
             }

           case EVD_ShowPinRefs:
             {
                int colseg = 0;
                // SPR 160572 adjust previous fix
                EVD_SetupDef *usn = pmod->get_user_setup();
                EVD_PatDebugDataSet *eng0 = NULL;
                if ( usn )
                {
                  const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
                  if (rd_cols)
                  {
                    eng0 = pmod->get_pattern_engine( myself() );
                    if ( eng0 ) // get an eng, this info is common to all
                    {
                      colseg = rd_cols[rc].Seg;
                    }
                  }
                }

                int ufpd_pos = epoint->start_char();
                int count = epoint->start_count();
                //sprintf (sel_report, "Count[%d] PinRef[%s]",
                //           count, pmod->get_dspref_name (ufpd_pos) );

                // check SPR 154965
                //const char* pmod->get_uc_dsp( int enginenum, int iseg, int ndx, int dspnum );
                //const char *pd_model::get_col_string ( int enginenum, EVD_SetupColTypes col, int seg, int ndx )
                //std::string refCom = "";
                //refCom = pmod->get_col_string (myself(), EVD_ShowPinRefs, colseg, iindex);

                std::string pinRefName = "";
                if (eng0)
                {
                  pinRefName = pmod->findPinRefName(eng0,colseg);
                }
                else
                {
                  pinRefName = pmod->findPinRefName(0,colseg);
                }
                if (rc > 0)
                {
                  if (count == 0)
                  {
                    // it is a header and all pin refs are displayed into info bar
                    sprintf (sel_report, "Count[%d] PinRef[%s]", count, pinRefName.c_str() );
                  }
                }
                else
                {
                  //sprintf (sel_report, "Count[%d] DspRef[%s]",
                  sprintf (sel_report, "Count[%d] PinRef[%s]",
                           count, pmod->get_dspref_name (ufpd_pos) );
                }

                break;
             }
           case EVD_ShowPins:
             {
                unfolded_pindef *upx = pmod->get_fpindef ( rc );
                if ( upx )
                {
                   int iindex = epoint->start_char();
                   int count = epoint->start_count();
                   p_head *ph1 = upx->get_phead(iindex);  // look up pin stats
                   if ( ph1 )
                   {
                      if ( ph1->get_type() == 'p' || ph1->get_type() == 'b' )  // ph1->DebugDump();
                      {
                         // we know what col we are - can we determine the time frame used?
                         // if we know the timefarm, we can find the count by pixel value
                         // fprintf ( stderr, "patterna_bgo start_selection(%3d,%3d) = pgid %d at count %d, seg %d\n",
                         //    butx, buty, ph1->get_id(), count,  ph1->get_seg() );
                         EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all

                         // keyd by column/count/position/(pgid)/(seg)
                         if ( ph1->get_type() == 'p' )
                         {
                            if ( eng0 )
                            {
                               int bgc = pmod->get_uc_bcolor( 0, rc, iindex, count );
                               sprintf (sel_report, "Count[%d] Pin[%s]%s%s %s",
                                        count, pmod->pinname( ph1->get_pgid()),
                                        eng0->GetNumSlice() > 1 ? " Segment " : "",
                                        eng0->GetNumSlice() > 1
                                        ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                                        : "", color_to_dspreg(bgc) );
                            }
                            else
                               sprintf (sel_report, "Count[%d] Pin[%s]",
                                        count, pmod->pinname( ph1->get_pgid()));
                         }
                         else if ( ph1->get_type() == 'b' )
                         {
                            if ( eng0 )
                            {
                               sprintf (sel_report, "Count[%d]%s%s",
                                        count,
                                        eng0->GetNumSlice() > 1 ? " Segment " : "",
                                        eng0->GetNumSlice() > 1
                                        ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                                        : "" );
                            }
                            else
                               sprintf (sel_report, "Count[%d]",
                                        count );
                         }
                         else
                         {
                            *sel_report = '\0';
                         }
                      }
                   }
                }
                break;
             }
           case EVD_ShowLabel:
           case EVD_ShowWFTRef: // timeset, too
           case EVD_ShowUInst:
           case EVD_ShowComment:
             {
                EVD_SetupDef *usn = pmod->get_user_setup(); // get the user setup object
                if ( usn )
                {
                   const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
                   if (rd_cols)
                   {
                      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine( myself() );
                      int count = epoint->start_count();
                      if ( eng0 ) // get an eng, this info is common to all
                      {
                         char colcon[2048];
                         colcon[0] = char(0);

                         int seg = rd_cols[rc].Seg;

                         int first_count = get_first_visible_count(myself(), seg);

                         sprintf ( colcon, "%s[%s]", EV_NS(icolnames(section)),
                                   EV_NS(pmod->get_col_string ( myself(),
                                                                section,
                                                                seg,
                                                                count-first_count)));

                         TR_DEBUG2(LWF_TOOL, BIT_24, 0,
                                   "orientation_frame::update_status_bar_after_rc_change(rc=%d):    scroll_row=%d",
                                   rc, scroll_row);
                         TR_DEBUG4(LWF_TOOL, BIT_24, 0,
                                   "... count=%d, first_count=%d, diff=%d, colcon=%s",
                                   count, first_count, count-first_count, colcon);

                         bool bMultiSeg = eng0->GetNumSlice() > 1;
                         char *segLabel = (char*)(bMultiSeg ? " Segment " : "");
                         char *segName = (char*)(bMultiSeg ? eng0->GetDomainName(seg) : "");
                         if (!segName) segName = (char*)"";

                         snprintf (sel_report, sizeof(sel_report), "Count[%d] %s%s%s",
                                  count, colcon, segLabel, segName);
                      }
                      else
                      {
                         snprintf (sel_report, sizeof(sel_report), "Count[%d] Column[%s]",
                                  count, EV_NS(icolnames(section)));
                      }
                   }
                }
                break;
             }
           default:
             break;
         }
      }
   }
   if (sel_report[0]) {
      UpdateStatus (sel_report);
   }
}

// 119017 05-02-2008 AE
int orientation_frame::get_first_visible_count(int enginenum, int seg)
{
   pd_model *pmod = get_model();
   if (pmod)
   {
      time_farm *tfn = pmod->get_seg_timefarm (enginenum, seg);
      if (tfn) // unpack timefarm & strings
      {
         xselect *epoint = pmod->get_edit_point();
         if ( epoint )
         {
            int numt = tfn->get_num();
            for (int ll = 0; ll < numt; ++ll)
            {
               if (epoint->start_count() >=  tfn->get_count(ll))
               {
                  return tfn->get_count(ll);
               }
            }
         }
      }
   }
   return 0;
}

//  #    #  ######    ##    #####   ######  #####           ######  #####     ##
//  #    #  #        #  #   #    #  #       #    #          #       #    #   #  #
//  ######  #####   #    #  #    #  #####   #    #          #####   #    #  #    #
//  #    #  #       ######  #    #  #       #####           #       #####   ######
//  #    #  #       #    #  #    #  #       #   #           #       #   #   #    #
//  #    #  ######  #    #  #####   ######  #    # #######  #       #    #  #    #


tree_node_luti::tree_node_luti( char ntype, void* ndata )
  : tree_node( ntype, ndata )
{
}

// Provides means to delete the contents of the tree node properly
// without this, we can't delete the stuff inside, ie LEAKed
tree_node_luti::~tree_node_luti()
{
  level = 0;
  folder_state = TF_TREE_FOLDER_NONE;
  selection=TF_SELECT_NO;
  style_set = 0;
  if ( data )
    {
      datablob *dbx = (datablob *)data;
      luti *lx = (luti *)dbx->get_base();
      if ( lx )
	{
	  delete lx;
	  lx = NULL;
	}
      delete ( datablob *)data;
    }
  data = NULL;
  data = NULL;
  child = NULL;
  next = NULL;
  parent = NULL;
}

void tree_node_luti::report()
{
  fprintf ( stderr, "Node data = 0x%tX , TYp%c, LeV%d, STa%d SEL%d ",
	     (uintptr_t)data,
	    (node_type == TF_TREE_FILE) ? 'n' : 'F',
	    level,
	    folder_state, selection );//32_to_64_porting

  if ( parent ) fprintf ( stderr, "Pa=0x%tX, ", (uintptr_t)parent->get_data() );//32_to_64_porting
  else  fprintf ( stderr, "Pa=NULL, " );
  if ( next )   fprintf ( stderr, "Nx=0x%tX, ", (uintptr_t)next->get_data() );//32_to_64_porting
  else  fprintf ( stderr, "Nx=NULL, " );
  if ( child )  fprintf ( stderr, "Ch=0x%tX", (uintptr_t)child->get_data() );//32_to_64_porting
  else  fprintf ( stderr, "Ch=NULL" );

  if ( data )
    {
      luti *d1 = ( luti *)data;
      fprintf ( stderr, "\tluti 0x%tX ", (uintptr_t)d1 );//32_to_64_porting
    }

  fprintf ( stderr, "\n" );
}

tree_node *tree_house_luti::create_node ( char ntype, void* ndata )
{
  tree_node_luti *tn = new tree_node_luti ( ntype, ndata );
  add_folder ( (tree_node*)tn ); // add it to the pile.
  return (tree_node*)tn;
}




#define HCOLS 4
 #define LEVEL_QUANTA  16
#define TOGGLE_WIDTH  20
#define NUMBER_WIDTH  34
#define TEXT_WIDTH   120

const char *setup_headings[] = {
  "Hide",
  "Domain",//"Seg", //AA. 17.05.2013
  "Column Type",
  "Width",
  NULL
};

int icolWidths[] = {
  TOGGLE_WIDTH,
  NUMBER_WIDTH,
  TEXT_WIDTH,
  NUMBER_WIDTH
};



//  #    #  ######    ##    #####   ######  #####           ######  #####     ##
//  #    #  #        #  #   #    #  #       #    #          #       #    #   #  #
//  ######  #####   #    #  #    #  #####   #    #          #####   #    #  #    #
//  #    #  #       ######  #    #  #       #####           #       #####   ######
//  #    #  #       #    #  #    #  #       #   #           #       #   #   #    #
//  #    #  ######  #    #  #####   ######  #    # #######  #       #    #  #    #


header_frame::header_frame() :
  SpreadsheetInterface(),
  datasource(NULL),
  m_menu_control(NULL),
  pin_editor(NULL),
  copy_paste (NULL),
  num_paste(0)
{

  // SetColHeading( SH_NUMBERED );
  SetDimensions( 1, HCOLS );

  // SetRowHeading( SH_NO_HEADING );
  SetRowHeading( SH_NUMBERED );
  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings((const char **)setup_headings );

  EnableRowDragging(0);
  SetColMinWidths( icolWidths, True, 0, HCOLS, True, True);
  SetUndoList(&SharedUndoList); // 7-26-04
  resync_size();
}

header_frame::~header_frame()
{
  datasource=NULL;
  pin_editor=NULL;
  if (m_menu_control)
    delete m_menu_control;
  m_menu_control = NULL;
  if ( copy_paste )
    delete [] copy_paste;
  copy_paste = NULL;
  num_paste = 0;
}

pd_model *header_frame::get_pmod()  // scarfs it from pin_bus_frame
{
  if (pin_editor)
    return pin_editor->get_pmod();
  return NULL;
}

void header_frame::set_pin_editor ( pin_bus_frame *pbfx )
{
  pin_editor = pbfx;
}

pin_bus_frame *header_frame::get_pin_editor ()
{
  return pin_editor;
}

void header_frame::set_level_editor ( scope_frame *sfx )
{
   levels_editor = sfx;
}


void header_frame::set_global_editor ( sug_frame *sfx )
{
   globals_editor = sfx;
}


void header_frame::set_object ( EVD_SetupDef *xx )
{
  datasource=xx; // we should check if its the same object.

  if (levels_editor)
      levels_editor->set_object ( datasource ); // fan out
  if (globals_editor )
      globals_editor->set_object ( datasource );
  if (pin_editor)
      pin_editor->set_object ( datasource, -1 );

  if ( datasource == NULL ) return;

  datasource->AdjustSetupForPatternMode();

  int /*nc = 0,*/ nn = 0;
  //const EVD_SetupColumn_t *colx = NULL;
  // how many cols
  /*nc =*/ datasource->NumColumns(False);
  // colx = datasource->GetColumns(False);
  resync_size();


  if (levels_editor)
      levels_editor->RedrawAll();
  if (globals_editor )
      globals_editor->RedrawAll();
  if (pin_editor)
      pin_editor->RedrawAll();
  RedrawAll();
}


EVD_SetupDef *header_frame::get_object()
{
  return datasource;
}

Boolean header_frame::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent* )
{
  EVD_SetupColumn_t *colx = NULL; // we'll be writing
  if ( datasource )
    {
      colx = datasource->GetColumns(False); // get all cols
      if (colx)
	{
	  // SharedMemory::lock shmLock;
	  switch ( col )
	    {
	    case 0: // hide
	      if ( strcmp( str, "on" ) == 0 )
		colx[row].SetBit ( EVD_AttrHidden );
	      else colx[row].ResetBit ( EVD_AttrHidden );
	      break;
	    case 1: // seg
	      colx[row].Seg = atoi(str); // should we cap this to valid seg nums?
	      break;
	    case 2: // col names
	      // are read-only-ish
	      break;
	    case 3: // width
	      colx[row].Width = atoi(str);
	      break;
	    default :
	      break;
	    }
	}
    }
  return True;
}

char *header_frame::FetchCellText (int row, int col, Boolean, Boolean )
{
  const EVD_SetupColumn_t *colx = NULL;
  EVD_SetupPinDef *pdef = NULL;
  const EVD_SetupPinrec_t *pins = NULL;
  char conv[88];

  if ( datasource )
    {
      colx = datasource->GetColumns(False);
      if (colx)
	{
	  SharedMemory::lock shmLock;
	  switch ( col )
	    {
	    case 0: // hide
	      if (colx[row].IsHidden() && colx[row].IsAvailable() ) return SHStrDup("on");
          else if (colx[row].IsAvailable()) return SHStrDup("off"); // it's really a toggle button
	      else return SHStrDup("");// if !IsAvailable, then we won't show it as a toggle so don't return text
	    case 1: //seg
	      sprintf ( conv, "%d", colx[row].Seg );
	      return SHStrDup( conv);
	    case 2: // tree - names
	      return SHStrDup(  icolnames( colx[row].Type) );
 	    case 3: // width
	      sprintf ( conv, "%d", colx[row].Width );
	      return SHStrDup(conv);
	    default :
	      return SHStrDup("" );
	    }
	}
    }
  return SHStrDup( "" );
}

//#define G_RO 4

void header_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if (datasource)
    {
      int visible_rows = datasource->NumColumns(False);

      if ( row >= 0 && row < visible_rows )
	  {
           Boolean isAvailable = True;

           // check if this "row" is available.
           EVD_SetupColumn_t *cols = datasource->GetColumns(False);
           if (cols)
           {
               isAvailable = cols[row].IsAvailable();
           }

           if (!isAvailable)
           {
                style->changeBaseStyle(SH_STY_READ_ONLY);
                style->changeBackground( gcm->get_color(G_RO) );
           }
           else if (col == 0)
           {
                style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
           }
	  }
      else if (row >= visible_rows)
	  {
	       style->changeBaseStyle(SH_STY_READ_ONLY);
	       style->changeBackground( gcm->get_color(G_RO) );
	  }
  }
  else // no object
  {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( gcm->get_color(G_RO) );
  }
}

/*
 * FUNCTION:    EntryCellChange
 * PURPOSE:     Make sure that when we changed the selected cell, we change
 *				to the proper editor
 */
void header_frame::EntryCellChange(int row, int ) // 7-15-02 VG
{
  if (pin_editor)
    {
      int wuz_row = pin_editor->get_target_col();
      pin_editor->set_object ( datasource, row );
      if (wuz_row!= row)
	pin_editor->RedrawAll();
    }
}

Boolean header_frame::MouseEvent (int ss_row, int ss_col, XEvent *event)
{
  int ds_row = ss_row, ds_col = ss_col;

  switch ( event->type )
    {
    case ButtonPress:
       if ( event->xbutton.button == 3)
	{
	  PostBGMenu(ss_row, ss_col, event);
	}
      break;
    }
  return True;
}


void header_frame::PostBGMenu(int row, int col, XEvent *event)
{
  int nn = 0;
  if( m_menu_control == NULL )
    {
      m_menu_control = new evm_multimenu ( GetWidget(), 4 );
      m_menu_control->set_info_pointer ( (XtPointer)this );
      m_menu_control->add_menu( 0, "General", (XtCallbackProc)header_frame::do_menu1 );
      m_menu_control->add_menu( 1, "Cols", (XtCallbackProc)header_frame::do_menu2 );
      m_menu_control->add_menu( 2, "Toggle", (XtCallbackProc)header_frame::do_menu3 );

      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Paste" );

      // make insert col menu dynamically
      for ( nn=0; nn< (int)EVD_MaxSetupType-1; nn++)
	{
	  m_menu_control->add_menu_entry( 1, XmPUSHBUTTON,
					  True, True, -1, 0,
					  icolnames((EVD_SetupColTypes)(nn+1)) );
	}

      m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "Set" );
      m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "UnSet" );
      //  m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "Toggle" );
      m_menu_control->add_menu_entry( 3, XmPUSHBUTTON, True, True, -1, 0, "Set" );
      m_menu_control->add_menu_entry( 3, XmPUSHBUTTON, True, True, -1, 0, "UnSet" );
      //  m_menu_control->add_menu_entry( 3, XmPUSHBUTTON, True, True, -1, 0, "Toggle" );
      m_menu_control->add_menu_entry( 4, XmPUSHBUTTON, True, True, -1, 0, "Set" );
      m_menu_control->add_menu_entry( 4, XmPUSHBUTTON, True, True, -1, 0, "UnSet" );
      //  m_menu_control->add_menu_entry( 4, XmPUSHBUTTON, True, True, -1, 0, "Toggle" );
      m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "UnSet" );
    }

  if( m_menu_control )
    {
      if ( row >= 0 && col == 0 )
	m_menu_control->popup_menu( 2, (XButtonPressedEvent*)event );
      else if ( row >= 0 )
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}


void header_frame::do_insert_column ( int num )
{
  int row = 0, select_row = -1, select_col = -1, tor=0, toc=0;
  int nn = HasSelection();
  int placed = -1;
  if ( nn == SH_CELL_SELECTION )
    {
      SelectedCells( select_row, select_col, tor, toc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      EntryCell ( select_row, select_col );
      tor = select_row;
      toc = select_col;
    }

  if ( select_row == -1 ) return; // nothing to do

  if ( datasource )
    {
      EVD_SetupColumn_t *cols = datasource->GetColumns(False);
      placed = datasource->InsertColumn (
					 (EVD_SetupColTypes)(EVD_ShowCount+num),
					 0,
					 num );

      // go find the column == placed, and give it a size
      if ( placed > -1 )
	{
	  cols = datasource->GetColumns(False);
	  cols[placed].Width = default_col_size ( cols[placed].Type );

	  // if its a new pins column, add in the default set of pins
	  if ( cols[placed].Type == EVD_ShowPins )
	    {
	      int np=0, npins=0; // pin counters
	      pd_model *ipmod = get_pmod();
	      if (ipmod)
		{
		  EVD_PatDebugDataSet *ipdds = ipmod->get_pattern_engine( cols[placed].Seg ); // rev it up
		  if (ipdds)
		    {
		      const EV_Pgid *booya = ipdds->GetDisplayPinList ( cols[placed].Seg, npins);
		      for ( np = 0; np<npins; np++ ) // go get the chars!
			cols[placed].PinDef->InsertPin ( booya[np] );
		    }
		}
	    }
	  set_object (datasource);
	  RedrawAll();
	}
    }
}

void header_frame::clear_paste_buffer()
{
  if ( copy_paste )
    delete [] copy_paste;
  copy_paste = NULL;
  num_paste = 0;
}


void header_frame::cut_paste_buffer( int from_r, int to_r )   //89294 7-26-04 VG
{
  copy_paste_buffer( from_r, to_r ); // copy off info 1st...
  // then dump it
  if ( datasource )
    {
      int nn = 0, num = to_r - from_r;
      if ( num > 0 )
	{
	  for ( nn = from_r; nn<to_r; nn++ )
	    {
	      datasource->DeleteColumn(from_r); // keep deleting the same index ?
 	    }
	}
    }
}


void header_frame::copy_paste_buffer( int from_r, int to_r )
{
  if (copy_paste) clear_paste_buffer(); // clear it 1st

  if ( datasource )
    {
      int nn = 0, num = to_r - from_r;
      if ( num > 0 )
	{
	  num_paste = num;
	  copy_paste = new column_paste_info_t [num]; // make the paste buffer
	  const EVD_SetupColumn_t *cols = datasource->GetColumns(False);
	  for ( nn = from_r; nn< to_r; nn++ )
	    {
	      copy_paste[nn - from_r].Type = cols[nn].Type;
	      copy_paste[nn - from_r].Seg = cols[nn].Seg;
	    }
	}
    }
}

void header_frame::paste_paste_buffer( int where )
{
  if ( datasource && copy_paste )
    {
      int nn = 0, num = num_paste;
      int got = 0;
      if ( num > 0 )
	{
	  EVD_SetupColumn_t *cols2 = NULL;
	  EVD_SetupColumn_t *cols = datasource->GetColumns(False);
	  for ( nn = 0; nn<num; nn++ )
	    {
	     got = datasource->InsertColumn( copy_paste[nn].Type, copy_paste[nn].Seg, where+nn );
	     // go find the column == got, and give it a default width
	     if ( got != -1 )
	       {
		 cols2 = datasource->GetColumns(False);
		 cols2[got].Width = default_col_size ( cols2[got].Type );
		 if ( cols2[got].Type == EVD_ShowPins ) // add filled out pindef
		   {
		     int np=0, npins=0; // pin counters
		     pd_model *ipmod = get_pmod();
		     if (ipmod)
		       {
			 EVD_PatDebugDataSet *ipdds = ipmod->get_pattern_engine( cols2[got].Seg );
			 if (ipdds)
			   {
			     const EV_Pgid *booya = ipdds->GetDisplayPinList ( cols2[got].Seg, npins);
			     for ( np = 0; np<npins; np++ ) // go get the chars!
			        cols2[got].PinDef->InsertPin ( booya[np] );
			   }
		       }
		   }
 	       }
	    }
	}
        resync_size();
    }
}

void header_frame::process_toggles ( int col, int from_row, int to_row, int tstate )  // 89294
{
  if ( col == 0 ) // dont attemp to toggle if not in the right col
    {
      int row = 0;
      for ( row = from_row; row< to_row; row++ ) // walk'm
	{
	  if ( datasource )
	    {
	      if ( tstate == 1 ) // set
		{
		  StoreCellText( row, col, "on", False, NULL);
		}
	      else if ( tstate == 0 ) // unset
		{
		  StoreCellText( row, col, "off", False, NULL);
		}
 	    }
	}
    }
}



void header_frame::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  header_frame *page = ( header_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  int count = 0;
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
      tr++;
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row+1;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0:   //cut
      {
	page->cut_paste_buffer( select_row, tr );
	page->Unselect();    // then clear the selection
	page->resync_size(); // fix the size of the sheet
	page->RedrawAll();

      }
    break;
    case 1:   //copy
      page->copy_paste_buffer( select_row, tr );
      break;
    case 2:   //paste
      page->paste_paste_buffer( select_row );
      page->Unselect();    // then clear the selection
      page->resync_size(); // fix the size of the sheet
      page->RedrawAll();
      break;
    default:
      break;
    }
}

// ins col
void header_frame::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  header_frame *page = ( header_frame *)evm_get_info_pointer ( wid );
  page->do_insert_column(item_no);
}

//hide
void header_frame::do_menu3 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  header_frame *page = ( header_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
      tr++;
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row+1;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0:
      page->process_toggles ( select_col, select_row, tr, 1 ); // 89294
      break;
    case 1:
      page->process_toggles ( select_col, select_row, tr, 0 ); // 89294
      break;
    }
  page->RedrawAll();

}


shDragResult header_frame::ProcessRowDrag(int fromRow, int /* toRow */, int targetRow ) // 11-18-02 VG
{
  if ( datasource )
    {
      //int got = -1;
      int norm_fr = fromRow-1;
      int norm_tr = targetRow-1;
      if (fromRow > targetRow )
	norm_tr = targetRow-1; // 2;

      /*got =*/ datasource->MoveColumn ( norm_fr, norm_tr );

//       fprintf ( stderr, "header_frame::ProcessRowDrag(%d,%d) normalized %d,%d got %d\n",
// 		fromRow, targetRow, norm_fr, norm_tr,  got );

      RedrawAll();
      return SH_DRAG_CUSTOM_OK;
    }
  else return SH_DRAG_TYPICAL; // move via the spreadsheet moving of data
}

void header_frame::resync_size()
{
  int obj_rows = 1, obj_cols = HCOLS;

  if ( datasource )
    {
      obj_rows = datasource->NumColumns(FALSE);
    }

  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  int total_rows = obj_rows;
  if (total_rows > ss_rows)
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  else if (ss_rows > total_rows)
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from
}



#define PINCOLS 9

const char *pin_bus_headings[] = {
  "Hide", // hide pin
  "Name", // name of pin
  "Fail", // show if failing
  "+Spc", // preceeding space
  "BE", // bus enable
  "Bus Name", // name of bus
  //  "Bit",  // bus bit - removed 7-1-04 VG
  "Merge",  // what to do with the waveforms
  "Scope",  // enable scope else response
  "Scope Levels", // levels on the scop pin
  NULL
};

int pbusWidths[] = {
  TOGGLE_WIDTH,
  TEXT_WIDTH,
  TOGGLE_WIDTH,
  TOGGLE_WIDTH,
  TOGGLE_WIDTH,
  TEXT_WIDTH,
  //  NUMBER_WIDTH, - removed 7-1-04 VG
  TEXT_WIDTH,
  TOGGLE_WIDTH,
  TEXT_WIDTH
};

static char ** WFMergeStrings = NULL;
static EVD_WaveformMergeType pd_convert(const char * str)
{
    if (str) {
        for (int ii = 0; ii < EVD_WaveformMergeTypeNum; ii++) {
            if (strcmp(str, EVD_WaveformMergeTypeName(ii)) == 0) {
                return (EVD_WaveformMergeType)ii;
            }
        }
    }
    return EVD_MergeNone;
}

//  #####      #    #    #          #####   #    #   ####           ######  #####
//  #    #     #    ##   #          #    #  #    #  #               #       #    #
//  #    #     #    # #  #          #####   #    #   ####           #####   #    #
//  #####      #    #  # #          #    #  #    #       #          #       #####
//  #          #    #   ##          #    #  #    #  #    #          #       #   #
//  #          #    #    # #######  #####    ####    ####  #######  #       #    #
// pin_bus_frame

pin_bus_frame::pin_bus_frame() :
  SpreadsheetInterface(),
  datasource(NULL),
  m_menu_control(NULL),
  pinsource(NULL),
  datasource_col(-1),
  ipmod(NULL),
  PinlistBox(NULL),
  ScopelistBox(NULL),
  BuslistBox (NULL),
  BusnameBox (NULL),
  BuscreateBox (NULL)
{

  // SetColHeading( SH_NUMBERED );
  SetDimensions( 1, PINCOLS );

  // SetRowHeading( SH_NO_HEADING );
  SetRowHeading( SH_NUMBERED );
  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings((const char **)pin_bus_headings );

  EnableRowDragging(0);
  SetColMinWidths( pbusWidths, True, 0, PINCOLS, True, True);

  if ( WFMergeStrings == NULL )
    {
      WFMergeStrings = new char*[EVD_WaveformMergeTypeNum+1];
      for (int ii = 0; ii < EVD_WaveformMergeTypeNum; ii++)
	{
	  WFMergeStrings[ii] = SHStrDup(EVD_WaveformMergeTypeName(ii));
	}
      WFMergeStrings[EVD_WaveformMergeTypeNum] = NULL;
    }
  SetUndoList(&SharedUndoList); // 7-26-04
  resync_size();
}

pin_bus_frame::~pin_bus_frame()
{
  datasource=NULL;
  pinsource = NULL;
  ipmod = NULL;
  if (m_menu_control)
    delete m_menu_control;
  m_menu_control = NULL;
  if (WFMergeStrings)
    {
      for (int ii = 0; ii < EVD_WaveformMergeTypeNum; ii++) {
	if (WFMergeStrings[ii]) delete [] WFMergeStrings[ii];//104427 10-18-2005 MEM
      }
      delete [] WFMergeStrings;//104427 10-18-2005 MEM
    }
  WFMergeStrings = NULL;
}


void pin_bus_frame::set_pmod( pd_model *value )
{
  ipmod = value;
}

pd_model *pin_bus_frame::get_pmod()
{
  return ipmod;
}

EVD_SetupPinDef *pin_bus_frame::get_pindef()
{
  return pinsource;
}

void pin_bus_frame::set_object ( EVD_SetupDef *xx, int ncol )
{
  datasource=xx; // we should check if its the same object.
  datasource_col = ncol;

  if ( datasource == NULL )
    {
      datasource_col = -1;
      pinsource = NULL;
      resync_size();
      RedrawAll();
      return;
    }

  int nc = 0, nn = 0;
  const EVD_SetupColumn_t *colx = NULL;

  // how many cols
  pinsource = NULL;
  nc = datasource->NumColumns(False);
  colx = datasource->GetColumns(False);
  if (colx  )
  {
      // FIXME: Show this fix to val to verify this is desired.
      if (datasource_col >=0  &&  datasource_col < nc
            && colx[datasource_col].Type == EVD_ShowPins )
	  {
	       pinsource = colx[datasource_col].PinDef;
	  }
      else // not the right kind of column
	  {
	       datasource_col = -1;
	       pinsource = NULL;
	 }
      resync_size();
    }
}

EVD_SetupDef *pin_bus_frame::get_object()
{
  return datasource;
}

int pin_bus_frame::get_target_col()
{
  return datasource_col;
}

void pin_bus_frame::resync_size()
{
  int obj_rows = 1, obj_cols = PINCOLS;

  if ( pinsource )
    {
      obj_rows = pinsource->NumPins(False);
    }

  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  int total_rows = obj_rows;
  if (total_rows > ss_rows)
    InsertRows(total_rows - ss_rows, 0, False); // add them at row 0.
  else if (ss_rows > total_rows)
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from
}

Boolean pin_bus_frame::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent* )
{
  EVD_SetupColumn_t *colx = NULL;
  EVD_SetupPinrec_t *pins = NULL;

  if ( datasource && pinsource ) // are we good out of the gate?
    {
      SharedMemory::lock shmLock;
      pins = pinsource->GetPins ( False ); // get unfiltered pinlist
      switch ( col ) // what ui column are we asking for?
	{
	case 0: // hide column
	  if (pins)  // talk to the pin.
	    {
	      if ( strcmp( str, "on" ) == 0 )
		pins[row].SetBit ( EVD_AttrHidden );
	      else pins[row].ResetBit ( EVD_AttrHidden );
	    }
	  break;
	case 1: // pin name
	  break;
	case 2: // onfail
	  if (pins)
	    {
	      if ( strcmp( str, "on" ) == 0 )
		pins[row].SetBit( EVD_AttrOnFail );
	      else
		pins[row].ResetBit( EVD_AttrOnFail );
	    }
	  break;
	case 3: // pspace
	  if (pins)
	    {
	      if ( strcmp( str, "on" ) == 0 )
		pins[row].PreceedingSpace = True;
	      else pins[row].PreceedingSpace = False;
	    }
	  break;
 	case 4: // bus enable
	  if (pins)  // talk to the pin.
	    {
	      if ( pins[row].BusNum > 0 && pins[row].BusBit == 0 )
		{
		  if ( strcmp( str, "on" ) == 0 )
		    pinsource->SetBusBits ( row, EVD_AttrBus );
		  else
		    pinsource->ResetBusBits ( row, EVD_AttrBus );
		}
	    }
	  break;
	case 5: // bus name (number)
	  if (pins)
	    {
	      if ( pins[row].BusNum > 0 ) // its a bus alright...
		{
		  pinsource->RenameBus ( pins[row].BusNum, str);
		}
	    }
	  break;
// 	case 6: // bus bit
// 	  if (pins)  // talk to the pin.
// 	    {
// 		pins[row].BusBit = atoi(str);
// 	    }
//  	  break;
	case 6: // merge
	  if (pins)
	    {
	      pins[row].Merge = pd_convert(str);
	    }
	  break;
	case 7: // scope enable
	  if ( strcmp( str, "on" ) == 0 )
	    pinsource->SetPinScopeMode (row, EVD_ScopeModeScope);
	  else
	    pinsource->SetPinScopeMode ( row,EVD_ScopeModeResponse);
	  break;
	case 8: // scope levels
	  {
	    int numl = -1;
	    // convert name of level into an l index...
	    if ( str )
	      {
		numl = datasource->GetGlobalLevelIndex (str);
	      }
	    pinsource->SetPinScopeLevel ( row, numl );
	  }
	break;
	default :
	  break;
	}
    }
  return True;
}

char *pin_bus_frame::FetchCellText (int row, int col, Boolean, Boolean )
{
  const EVD_SetupPinrec_t *pins = NULL;

  if ( datasource && pinsource ) // cant see the forset for the tree
    {
      SharedMemory::lock shmLock;
      pins = pinsource->GetPins ( False ); // get flat pin array
      switch ( col ) // ui column
	{
	case 0: // hide attribute
	  if (pins) // go after our pins index
	    if (pins[row].Attribute & EVD_AttrHidden ) return SHStrDup("on");
	    else return SHStrDup("off");
	  break;
	case 1: // tree names, both pin and bus names are front encoded?
	  if (pins && ipmod) // go after our pins index
	    return SHStrDup(ipmod->pinname (pins[row].Pgid) );
	  break;
 	case 2:  // onfail
	  if (pins)
	    if (pins[row].Attribute & EVD_AttrOnFail ) return SHStrDup("on");
	    else return SHStrDup("off");
	  break;
	case 3: // add preceeding space
	  if (pins)
	    if (pins[row].PreceedingSpace ) return SHStrDup("on");
	    else return SHStrDup("off");
	  break;
 	case 4:// bus enable
	  if (pins)
	    if ( pins[row].BusNum > 0 && pins[row].BusBit == 0 )
	      {
		if (pins[row].Attribute & EVD_AttrBus ) return SHStrDup("on");
		else return SHStrDup("off");

	      }
	  break;
	case 5: // bus name
	  if (pins)
	    {
	      if ( pins[row].BusNum > 0 )
		{
 		   return SHStrDup( pinsource->BusName(pins[row].BusNum) );
		}
	    }
	  break;
// 	case 6: // bus bit
// 	  if (pins)
// 	    {
// 	      if ( pins[row].BusNum > 0 ) // only shown if in a bus
// 		{
// 		  char busbit[10];
// 		  sprintf ( busbit, "%d", pins[row].BusBit );
// 		  return SHStrDup(busbit);
// 		}
// 	    }
// 	  break;
	case 6: // Merge  80737 12-18-03 MEM
	  if (pins)
	    return SHStrDup(EVD_WaveformMergeTypeName(pins[row].Merge));
	  break;
	case 7: // Scope enable
         // if this is an MSD object, then we disable the scope levels
        {
           // what kind is this?
	       if (pins)
	       if (pins[row].Scope == EVD_ScopeModeScope )
	           return SHStrDup("on");
	       else
	           return SHStrDup("off");
        }
	  break;
	case 8: // Scope  Levels
    	   if (pins)
    	   {
    	      int gsli = pins[row].ScopeLevel; // get the global scope levels index
    	      if (gsli < 0 )
    		      return SHStrDup("");
    	      // look up tag of the levels at index
    	      else
    		  {
    		      const EVD_ScopeLevels *sln = datasource->GetGlobalLevel (gsli);
    		      if (sln)
    		          return SHStrDup( sln->GetTag());
    		  }
    	   }
	  break;
	default :
	  return SHStrDup("" );
	}
    }
  return SHStrDup( "" );
}

//#define G_RO 4
//#define G_SS_HEADINGS 26

void pin_bus_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
  const EVD_SetupPinrec_t *pins = NULL;

  style->baseStyle = SH_STY_PLAIN;
  if (pinsource )
    {
      int visible_rows = pinsource->NumPins(False); // get number of expanded datasource rows
      if ( row >= 0 && row < visible_rows )
	{
	  if ( col == 0 ) // hide
	    {
	      style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	    }
	  else if ( col == 1 ) //pin names
	    {
	      // string
	    }
	  else if ( col == 2 || col == 3 ) // pspace, onfail
	    {
	      style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	    }
	  else if ( col == 4 ) //  bus enable only on bit 0 of the bus...
	    {
	      pins = pinsource->GetPins (False); // get flat pin array
	      if (pins)
		{
		  if ( pins[row].BusNum > 0 && pins[row].BusBit == 0 )
		    {
		      style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
		    }
		  else
		    {
		      style->changeBaseStyle(SH_STY_READ_ONLY);
		      style->changeBackground( gcm->get_color(G_RO) );
		    }
		}
	      else
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground( gcm->get_color(G_RO) );
		}
	    }
	  else if ( col == 5 ) // bus names
	    {
	      // string
	    }
// 	  else if ( col == 6 ) // bus number
// 	    {
// 	      // number string
// 	    }
	  else if ( col == 6 ) // merge
	    {
	      style->changeBaseStyle(SH_STY_COMBO_BOX);
	      style->changeChoiceList((const char**)WFMergeStrings,
				      EVD_WaveformMergeTypeNum,
				      False);
 	    }
	  else if ( col == 7 ) // scope
	    {
           // if this is an MSD object, then we disable the scope levels
           // what kind is this?
           SharedMemory::lock shmLock;
                style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	    }
	  else if ( col == 8 ) // scope levels name
	    {
	    }
	  else
	    {
	      style->changeBaseStyle(SH_STY_READ_ONLY);
	      style->changeBackground( gcm->get_color(G_RO) );

	    }
	}
      else if (row >= visible_rows)
	{
	  style->changeBaseStyle(SH_STY_READ_ONLY);
	  style->changeBackground( gcm->get_color(G_RO) );
	}
    }
}

void pin_bus_frame::PostBGMenu(int row, int col, XEvent *event)
{
  int nn = 0;
  if( m_menu_control == NULL )
    {
      m_menu_control = new evm_multimenu ( GetWidget(), 16 );
      m_menu_control->set_info_pointer ( (XtPointer)this );
      m_menu_control->add_menu( 0, "Pins", (XtCallbackProc)pin_bus_frame::do_menu1 );
      m_menu_control->add_menu( 1, "Bus", (XtCallbackProc)pin_bus_frame::do_menu2 );
      m_menu_control->add_menu( 2, "Level", (XtCallbackProc)pin_bus_frame::do_menu3 );
      m_menu_control->add_menu( 3, "Toggle", (XtCallbackProc)pin_bus_frame::do_menu4 );

      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Find Pins..." );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Paste" );
//       m_menu_control->add_menu_entry( 0, XmSEPARATOR );
//       m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Create Pin List..." );

      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Create Bus from Pingroup..." );      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Invert Bus Order" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Insert Pins into Bus..." );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Remove Pins From Bus" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Delete Bus" );

      m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "Find Scope Level..." );
      m_menu_control->add_menu_entry( 2, XmPUSHBUTTON, True, True, -1, 0, "Clear" );

      m_menu_control->add_menu_entry( 3, XmPUSHBUTTON, True, True, -1, 0, "Set" );
      m_menu_control->add_menu_entry( 3, XmPUSHBUTTON, True, True, -1, 0, "UnSet" );
  }

  if( m_menu_control )
    {
      if ( row >= 0 && col == 0 )
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col == 1 )
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col == 2 )
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col == 3 )
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col == 4 )
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col >  4 && col < 6 )
	m_menu_control->popup_menu( 1, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col == 7 )
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
       else if ( row >= 0 && col == 8 )
	m_menu_control->popup_menu( 2, (XButtonPressedEvent*)event );
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void pin_bus_frame::process_toggles ( int col, int from_row, int to_row, int tstate )  // 89294
{
  if ( col == 0 ||col == 2 ||col == 3 || col== 4 || col== 7) // dont attemp to toggle if not in the right col
    {
      int row = 0;
      for ( row = from_row; row< to_row; row++ ) // walk'm
	{
	  if ( datasource )
	    {
	      if ( tstate == 1 ) // set
		{
		  StoreCellText( row, col, "on", False, NULL);
		}
	      else if ( tstate == 0 ) // unset
		{
		  StoreCellText( row, col, "off", False, NULL);
		}
 	    }
	}
    }
}

int pin_bus_frame::move_pin ( int from_pos, int to_pos )
{
  // need to add bus constraints here too?

  int got = pinsource->MovePin ( from_pos, to_pos );
  if ( got != -1 )
    RedrawAll();
  return True;
}

shDragResult pin_bus_frame::ProcessRowDrag(int fromRow, int /*toRow */, int targetRow ) // 11-18-02 VG
{
  int norm_fr = fromRow-1;
  int norm_tr = targetRow-1;
  if (fromRow > targetRow )
    norm_tr = targetRow-1; //2;

  move_pin( norm_fr, norm_tr );

//   fprintf ( stderr, "pin_bus_frame::ProcessRowDrag(%d,%d) normalized %d,%d\n",
// 	    fromRow, targetRow, norm_fr, norm_tr  );
  RedrawAll();

  return SH_DRAG_CUSTOM_OK;
}


void pin_bus_frame::spawn_pinlist()
{
  if ( PinlistBox == NULL )
    {
      XmString label = NULL;
      int num = 0;
      Cardinal ac = 0;
      Arg args[25];

      label = XmStringCreate((char*)"Pins:", XmSTRING_DEFAULT_CHARSET);
      ac = 0;
      XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
      XtSetArg(args[ac], XmNlistVisibleItemCount, 8 ); ac++;
      XtSetArg(args[ac], XmNtitle, "Add Pins"); ac++;
      PinlistBox  = XmCreateSelectionDialog( GetWidget(), (String)"pinlistBox", args, ac );
      XtUnmanageChild( XmSelectionBoxGetChild( PinlistBox, XmDIALOG_HELP_BUTTON));
      XmStringFree(label);
      XtAddCallback ( PinlistBox, XmNokCallback, (XtCallbackProc) got_pb_pin, this );

      Widget listw = XmSelectionBoxGetChild( PinlistBox, XmDIALOG_LIST);
      if (listw)
	  XtVaSetValues(listw, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);//32_to_64_porting
    }

  Widget list = XmSelectionBoxGetChild( PinlistBox, XmDIALOG_LIST);
  XmListDeleteAllItems( list );
  char_list_xt *Allpin = new char_list_xt ( 1, 80 );   // create str container

  // fill box with correct pin list for the segment...
  // how do we get that????
  // int EVD_PatDebugDataSet::GetNumPins (int SegId);
  //  const EV_Pgid* EVD_PatDebugDataSet::GetPinList(int SegId, int &num_pins);

  if ( ipmod && datasource )
    {
      // find out the seg number
      int sseg = 0;
      const EVD_SetupColumn_t *colx = datasource->GetColumns(False);
      if (colx)
	{
	  sseg = colx[datasource_col].Seg;
	}

      EVD_PatDebugDataSet *ipdds = ipmod->get_pattern_engine(sseg); // rev it up
      if (ipdds)
	{
	  int nn, npins = 0;
	  const EV_Pgid* pinz = ipdds->GetPinList ( sseg, npins );
	  if (pinz)
	    {
	      for ( nn=0; nn<npins; nn++)
		{
		  Allpin->set_entry ( nn, ipmod->pinname( pinz[nn] ) );
		}
	    }
	}
    }

  XmListAddItems ( list, Allpin->create_string_table(), Allpin->list_length(), 0 );
  delete Allpin;
  Allpin = NULL;


  XtManageChild (PinlistBox);

}

void pin_bus_frame::spawn_scopelist()
{
  if ( ScopelistBox == NULL )
    {
      XmString label = NULL;
      int num = 0;
      Cardinal ac = 0;
      Arg args[25];

      label = XmStringCreate((char*)"Scope Levels:", XmSTRING_DEFAULT_CHARSET);
      ac = 0;
      XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
      XtSetArg(args[ac], XmNtitle, "Find Scope Levels"); ac++;
      ScopelistBox = XmCreateSelectionDialog( GetWidget(), (String)"scopelevelBox", args, ac );
      XtUnmanageChild( XmSelectionBoxGetChild( ScopelistBox, XmDIALOG_HELP_BUTTON));
      XmStringFree(label);
      XtAddCallback ( ScopelistBox, XmNokCallback, (XtCallbackProc)got_pb_scope, this );
      XtAddCallback ( ScopelistBox, XmNapplyCallback, (XtCallbackProc)got_pb_scope, this ); // 122086
    }

  Widget list = XmSelectionBoxGetChild( ScopelistBox, XmDIALOG_LIST);
  XmListDeleteAllItems( list );
  char_list_xt *Allscope = new char_list_xt ( 1, 80 );   // create str container

// fill box with scope level names
  const EVD_ScopeLevels *levn = NULL;

  int count = 0, nn= 0, nums = datasource->NumGlobalLevels();
  for ( nn=0; nn<nums; nn++)
  {
    levn = datasource->GetGlobalLevel (nn);
    if ( levn != NULL )
      {
	Allscope->set_entry ( count, levn->GetTag() );
	count++;
      }
  }

  XmListAddItems ( list, Allscope->create_string_table(),  Allscope->list_length(), 0 );
  delete Allscope;
  Allscope = NULL;

  XtManageChild (ScopelistBox );
}

void pin_bus_frame::spawn_buslist()
{
  if ( BuslistBox == NULL )
    {
      XmString label = NULL;
      int num = 0;
      Cardinal ac = 0;
      Arg args[25];

      label = XmStringCreate((char*)"Bus:", XmSTRING_DEFAULT_CHARSET);
      ac = 0;
      XtSetArg(args[ac], XmNselectionLabelString, label ); ac++;
      XtSetArg(args[ac], XmNtitle, "Find Bus"); ac++;
      BuslistBox = XmCreateSelectionDialog( GetWidget(), (String)"busBox", args, ac );
      XtUnmanageChild( XmSelectionBoxGetChild( BuslistBox, XmDIALOG_HELP_BUTTON));
      XmStringFree(label);
      XtAddCallback ( BuslistBox, XmNokCallback, (XtCallbackProc)got_pb_bus, this );
    }

  Widget list = XmSelectionBoxGetChild( BuslistBox, XmDIALOG_LIST);
  XmListDeleteAllItems( list );
  char_list_xt *Allbus = new char_list_xt ( 1, 80 );   // create str container

  // fill box with bus names
  int count = 0, nn= 0, numb = pinsource->NumBusses();
  for ( nn=1; nn< numb; nn++) // start at index 1, 0 is reserved.
  {
    if ( pinsource-> BusName(nn) != NULL )
      {
	Allbus->set_entry ( count, pinsource->BusName(nn) );
	count++;
      }
  }

  XmListAddItems ( list, Allbus->create_string_table(), count, 0 );
  delete Allbus;
  Allbus = NULL;

  XtManageChild ( BuslistBox );
}


void pin_bus_frame::clear_paste_buffer()  // api to access paste buffer
{
  // dump the elements
  // dump the pointer array
  int nn = 0;
  if ( copy_paste )
    {
      for ( nn=0; nn<num_paste; nn++ )
	{
	  delete copy_paste[nn];
	  copy_paste[nn] = NULL;
	}
      delete [] copy_paste;
    }
  copy_paste = NULL;
  num_paste = 0;
}

void pin_bus_frame::cut_paste_buffer(EVD_SetupPinDef *pdefx, int startrow, int endrow )
{
  EVD_SetupPinrec_t *pins = NULL;
  int nn = 0;
  if ( pdefx )
    {
      copy_paste_buffer( pdefx, startrow, endrow );
      pins = pdefx->GetPins ( False ); // get unfiltered pinlist
      if ( pins )
	{
	  for ( nn=startrow; nn<=endrow; nn++)
	    {
	      // remove it from whatever bus it is in.
	      pdefx->DeletePin( startrow ); //pp);
	      // be warned that the structure under it re-adjusts itself
	      // after each delete, thats why I keep deleteing the same
	      // position, instead of incrementing down... 6-29-04 VG
	    }
	}
    }
}

void pin_bus_frame::copy_paste_buffer( EVD_SetupPinDef *pdefx, int startrow, int endrow )
{
  clear_paste_buffer(); // clear out old contents, if any
  EVD_SetupPinrec_t *pins = NULL;
  int nn = 0;
  if ( pdefx )
    {
      clear_paste_buffer(); // 89294 cutting pin pin area twice crashes tool
      num_paste = endrow - startrow + 1; // how many pins do we copy
      copy_paste = new EVD_SetupPinrec_t *[num_paste]; // make the space
      for ( nn=0; nn<num_paste; nn++ )
	copy_paste[nn] = NULL; // clear it
      pins = pdefx->GetPins ( False ); // get unfiltered pinlist
      if ( pins )
	{
	  for ( nn=0; nn<num_paste; nn++) // deep copy pins ?
	    copy_paste[nn] = new EVD_SetupPinrec_t( pins[nn+startrow]);
	}
    }
}


void pin_bus_frame::paste_paste_buffer( EVD_SetupPinDef *pdefx, int atrow )
{
  int nn= 0;
  if (pdefx)
    {
      for ( nn = num_paste-1; nn>-1; nn--) // unload strings in rev order, so it
	{                            // matches what they selected in the box
	  pdefx->InsertPin ( copy_paste[nn]->Pgid, atrow );
	}
    }
}


void pin_bus_frame::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  pin_bus_frame *page = ( pin_bus_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=-2, tc=-2;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }


  switch ( item_no )
    {
    case 0: // find pins...
      // bring up pin finder for noew....
       page->spawn_pinlist();
      break;
    case 1:   // cut / remove
      {
	if ( page->get_pindef() )
	  {
	    page->cut_paste_buffer( page->get_pindef(), select_row, tr );
	    page->Unselect();    // then clear the selection
	    page->resync_size(); // fix the size of the sheet
	    page->RedrawAll();   // and redraw
	  }
      }
    break;
    case 2: // copy
      {
	if ( page->get_pindef() )
	  {
	    page->copy_paste_buffer( page->get_pindef(), select_row, tr );
	    page->RedrawAll();   // and redraw
	  }
      }
    break;
    case 3: // paste
      {
	if ( page->get_pindef() )
	  page->paste_paste_buffer( page->get_pindef(), select_row );
	page->Unselect();    // then clear the selection
	page->resync_size(); // fix the size of the sheet
	page->RedrawAll();   // and redraw
      }
    break;
    case 5 : // create pin list 5-18-06 VG
//       if (!XtIsRealized(selectPinListBox)) {
// 	XtUnmanageChild(XmSelectionBoxGetChild(selectPinListBox, XmDIALOG_HELP_BUTTON));
// 	XtUnmanageChild(XmSelectionBoxGetChild(selectPinListBox, XmDIALOG_APPLY_BUTTON));
// 	XtUnmanageChild(XmSelectionBoxGetChild(selectPinListBox, XmDIALOG_TEXT));
// 	XtUnmanageChild(XmSelectionBoxGetChild(selectPinListBox, XmDIALOG_SELECTION_LABEL));
//       }
//       XtManageChild (selectPinListBox);
      break;
    }
}

// bus menu
void pin_bus_frame::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  pin_bus_frame *page = ( pin_bus_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=-2, tc=-2;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  int pp = 0, dumpbus = -1;
  EVD_SetupPinrec_t *pins = NULL;
  EVD_SetupPinDef *pdef = NULL;
  switch ( item_no )
    {
    case 0 : // create bus from pingroup 7-16-04 VG
      {
	spawn_pd_pg_finder();	// bring up a selection box full of pingroup names.
      }
    break;
    case 1:  // invert bus (reverse pin order)
      {
	pdef = page->get_pindef();
	if ( pdef )
	  {
	    pins = pdef->GetPins ( False ); // get unfiltered pinlist
	    if ( pins )
	      {
		for ( pp=0; pp< tr-select_row; pp++)
		  {
		    pdef->MovePin ( tr, select_row+pp );
 		  }
		page->RedrawAll();
	      }
	  }
      }
    break;
    case 2:  // insert into bus...
      page->spawn_buslist();
      break;
    case 3:  // remove selected pins from any bus
      pdef = page->get_pindef();
      if ( pdef )
	{
	  pins = pdef->GetPins ( False ); // get unfiltered pinlist
	  if ( pins )
	    {
	      // if a pin is selected ( select_row to tr )
	      // for ( pp=select_row; pp<=tr; pp++)
	      // {
	      //    // remove it from whatever bus it is in.
	      //    pdef->RemoveBusPin (pp);
	      //  }

	      // if a pin is selected, find and remove
	      // the higher bit numbers 1st, at the present
	      // time that is the higher pin index...
  	      for ( pp=tr; pp>select_row-1; pp--)
  		{
  		  pdef->RemoveBusPin (pp); // remove it from whatever bus it is in.
  		}
	      page->RedrawAll();
	    }
	}
      break;
    case 4:  // delete bus
      {
	// find the bus on the select_row, delete it
	pdef = page->get_pindef();
	if ( pdef )
	  {
	    pins = pdef->GetPins ( False ); // get unfiltered pinlist
	    if ( pins )
	      {
		dumpbus = pins[select_row].BusNum;
		if ( dumpbus > 0 )
		  {
		    if ( pdef->DeleteBus (dumpbus) != -1 )
		      {
			page->RedrawAll();
		      }
		  }
	      }
	  }
      }
    break;
    }
}

// scope level menu
void pin_bus_frame::do_menu3 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  pin_bus_frame *page = ( pin_bus_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0:
      page->spawn_scopelist();
      break;
    case 1:
      // page->StoreCellText( row, 8, "", False, NULL);
      break;
    }
}

void pin_bus_frame::do_menu4 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  pin_bus_frame *page = ( pin_bus_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
      tr++;
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row+1;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0:
      page->process_toggles ( select_col, select_row, tr, 1 ); // 89294
      break;
    case 1:
      page->process_toggles ( select_col, select_row, tr, 0 ); // 89294
      break;
    }
  page->RedrawAll();
}

// now supports multiple pins 6-29-04 VG
void pin_bus_frame::got_pb_pin( Widget wid, XtPointer client, XmSelectionBoxCallbackStruct * ) // callback_data )
{

  char *text = NULL;
  XmString *str_list = NULL;
  int nn = 0, nsi = 0;
  Widget mlist = XmSelectionBoxGetChild ( wid, XmDIALOG_LIST );
  XtVaGetValues( mlist, XmNselectedItems, &str_list, XmNselectedItemCount, &nsi, NULL );

//   char *string = NULL;
//   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

  pin_bus_frame *page = ( pin_bus_frame *)client;
  int row = 0, select_row = -1, select_col = -1, tor=0, toc=0;
  int hsel = page->HasSelection();
  if ( hsel == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tor, toc);
      tor++;
    }
  else if ( hsel == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tor = select_row+1;
    }
  else
    {
      select_row = -1; // append
    }

  if (page == NULL) return;

  EVD_SetupPinDef *pindef = page->get_pindef();
  if (pindef)
    {
      if ( nsi > 0 ) // pins were selected
	{
	  for ( nn = nsi-1; nn>-1; nn--) // unload strings in rev order, so it
	    {                            // matches what they selected in the box
	      if ( XmStringGetLtoR ( str_list[nn], XmSTRING_DEFAULT_CHARSET, &text) )
		{
		  EV_Pgid pinx = 0;
		  pd_model *pmod = page->get_pmod();
		  if (pmod)
		    pinx = pmod->pinname_pgid ( text ); // convert name to pgid ...
		  pindef->InsertPin ( pinx, select_row );
		  XtFree (text);
		}
	    }
	}

      page->Unselect();    // then clear the selection
      page->resync_size(); // factor in new pins
      page->RedrawAll();   // and display
    }

  //   if (string) XtFree ( string );

}

void pin_bus_frame::got_pb_scope( Widget, XtPointer client, XmSelectionBoxCallbackStruct *cdata )
{
  pin_bus_frame *page = ( pin_bus_frame *)client;
  int row = 0, select_row = -1, select_col = -1, tor=0, toc=0;
  int nn = page->HasSelection(), levnum = -1;;
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tor, toc);
      tor++;
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tor = select_row+1;
    }
  // get the name of the scopelevel
  char *text = NULL;
  if ( XmStringGetLtoR ( cdata->value, XmSTRING_DEFAULT_CHARSET, &text ) )
    {
      if (*text)
	{
	  EVD_SetupDef *sdef = page->get_object();
	  EVD_SetupPinDef *pdef = page->get_pindef();
	  if (pdef && sdef)
	    {
	      // see if name is a scope level and at what index.
	      levnum = sdef->GetGlobalLevelIndex (text );
	      if ( levnum != -1 ) // its good, apply it to the selected pin rows.
		{
		  for ( nn=0; nn< tor-select_row; nn++)
		    {
		      pdef->SetPinScopeLevel ( select_row+nn, levnum );
		    }
		  page->RedrawAll();
		}
	    }
	}
    }
  if ( text ) XtFree ( text );


}

void pin_bus_frame::got_pb_bus( Widget, XtPointer client, XmSelectionBoxCallbackStruct *cdata )
{
  pin_bus_frame *page = ( pin_bus_frame *)client;
  int row = 0, select_row = -1, select_col = -1, tor=0, toc=0;
  int nn = page->HasSelection();
  int busnum = -1;
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tor, toc);
      tor++;
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tor = select_row+1;
    }

  // get the name of the bus
  char *text = NULL;
  if ( XmStringGetLtoR ( cdata->value, XmSTRING_DEFAULT_CHARSET, &text ) )
    {
      if (*text)
	{
	  EVD_SetupPinDef *pdef = page->get_pindef();
	  if (pdef)
	    {
	      busnum = pdef->FindBus(text); // find a bus by name,returns -1 on fail.
	      if ( busnum == -1 )// if the name isnt a bus, alloc a bus with that name
		busnum = pdef-> AllocateBus ( text ); // create bus
	      if ( busnum != -1 ) // its good, apply it to the selected pin rows.
		{
		  int *access_row = NULL; // store pin indexes
		  int max_row = tor-select_row; // flip bus numbering around 6-29-04 VG
		  access_row = new int [max_row]; // make the buffer

		  for ( nn=0; nn<max_row; nn++) // insert pin indexes
		    access_row[nn] = select_row + nn; // (max_row - 1 ) - nn;

  		  for ( nn=0; nn<max_row; nn++)
		    {
  		      pdef->InsertBusPin( access_row[nn], busnum, 0 );
		    }
		  delete [] access_row;

		  page->Unselect();    // then clear the selection
		  page->RedrawAll();
		}
	    }
	}
    }
  if ( text ) XtFree ( text );
}



void pin_bus_frame::got_pg2bus( Widget , XtPointer xframe, XmSelectionBoxCallbackStruct *cbs  )
{
  EVO_PinGroup *ping = NULL;
  EVD_SetupPinDef *pdef = NULL;
  char *pgname = NULL;
  header_frame* oframe = ( header_frame *) xframe;
  if (oframe)
    {
      pin_bus_frame *pbf = oframe->get_pin_editor();
      if (pbf)
	{
 	  if ( XmStringGetLtoR ( cbs->value, XmSTRING_DEFAULT_CHARSET, &pgname ) )
	    {
	      SharedMemory::lock shmLock;
	      ping = (EVO_PinGroup*)TR_FindSymbol( pgname, EV_PIN_GROUP);
	      if (ping) // found it.
		{
		  EV_Pgid pins = ping->GetGroupID();
		  pdef = pbf->get_pindef();
		  if (pdef)
		    {
		      int scan=0, maxscan = pdef->NumPins(False);
		      int targetpgid[1], my_row = 0;
		      int busnum = 0, pp = 0, nPins = pins.NumPins();
		      busnum = pdef->AllocateBus(pgname);

		      // get the array of pins so we can xref row index to pgid
		      const EVD_SetupPinrec_t *pinrows = pdef->GetPins(False);

 		      // make a bus the same name is the pingroup
 		      for ( pp=0; pp<nPins; pp++)
			{
			  for ( scan=0; scan<maxscan; scan++)
			    if ( pinrows[scan].Pgid == pins.GetPin(pp) )
			      my_row = scan;

			  targetpgid[0] = my_row;

			  //fprintf ( stderr, "Insert[%d] pin %s [%d] into bus %s\n",
			  //   pp, ((EV_Pgid)pins.GetPin(pp)).GetName(), my_row, pgname );

                         pdef->InsertBusPin( targetpgid[0], busnum, 0 ); // works of pin nidexes NOT pgids.
			}
		    }
		}
	      if ( pgname ) XtFree ( pgname );
	    }
	  pbf->Unselect();    // then clear the selection
	  pbf->RedrawAll();
	}
    }
}





//  #####   ######          ######  #####     ##    #    #  ######
//  #    #  #               #       #    #   #  #   ##  ##  #
//  #    #  #####           #####   #    #  #    #  # ## #  #####
//  #####   #               #       #####   ######  #    #  #
//  #       #               #       #   #   #    #  #    #  #
//  #       ###### #######  #       #    #  #    #  #    #  ######


#define PROWS 16 // initially - depends on num segs or just do max segs
#define PCOLS 4

pe_frame::pe_frame() : SpreadsheetInterface(), pdd(NULL), enableSingleRowExec(False)
{
  SetDimensions( PROWS, PCOLS );
  EnableRowDragging(0); // 11-18-02 VG

  int minWidths[PCOLS];

  Dimension width = 550;
  //  XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );
  minWidths[0] = width/4;
  minWidths[1] = width/4;
  minWidths[2] = width/4;
  minWidths[3] = width/4;
  SetColMinWidths(minWidths, True, 0, PCOLS, True, True);

 // int Seps[] = {4, 5};
//  SetRowSeparators(Seps, XtNumber(Seps));

  SetUndoList(&SharedUndoList); // 7-26-04

}

pe_frame::~pe_frame()
{
  pdd = NULL;
}

Boolean pe_frame::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;

    // only the first row contains overlaps
    if( ss_row == PE_ROW_TITLE)
    {
        if (ss_col == 0)
        {
            toRow = ss_row;
            toCol = NCols();
        }
        else
        {
            hideit = True;
            obscuringRow = ss_row;
            obscuringCol = 0;
        }
    }
    return hideit;
}

void pe_frame::set_object ( EVO_PatternDebug *pdx )
{
  pdd = pdx;
  // get num segs
  // adjust row count
}

EVO_PatternDebug *pe_frame::get_object()
{
  return pdd;
}

// hnalband: SPR157790 - removed "if(row == PE_ROW_RUN_TO_END && col== 0)" block.
Boolean pe_frame::StoreCellText(int row, int col, const char *str, Boolean , SHUndoEvent*)
{
  if ( pdd ) // do the real data
    {
      SharedMemory::lock shmLock;
      Expr *wr_me = NULL;
      EVD_ExecStatus *ees = pdd->GetExecStatus();
      if ( ees )
	  {
	   if ( row == PE_ROW_NUMBER && col == 1 )
	   {
	      wr_me = ees->GetExpr(EVD_EX_NumFails, True);
	      if ( wr_me )
		  wr_me->Change ( str );
	    }
	  if ( row == PE_ROW_EXEC && col == 1 )
	    {
	      wr_me = ees->GetExpr( EVD_EX_ExecLimit, True );
	      if ( wr_me )
		wr_me->Change ( str );
	    }
	  /*if ( row == PE_ROW_REF_SEG && col == 1 )
	    {
	      wr_me = ees->GetExpr(EVD_EX_RefSeg , True);
	      if ( wr_me )
		wr_me->Change ( str );
	    }*///AA.
	  if ( row == PE_ROW_COUNTS && col == 1 )
	    {
	      wr_me = ees->GetExpr(EVD_EX_IgnoreFail, True );
	      if ( wr_me )
		wr_me->Change ( str );
	    }
	  if ( row == PE_ROW_COUNTS && col == 3 )
	    {
	      wr_me = ees->GetExpr(EVD_EX_StopCount, True);
	      if ( wr_me )
		wr_me->Change ( str );
	    }
	  if ( row == PE_ROW_NUMBER && col == 3 )
	    {
	      wr_me = ees->GetExpr(EVD_EX_PatternRow, True );
	      if ( wr_me )
		wr_me->Change ( str );
	    }

	}
    }
  return True;
}

// hnalband: SPR157790 - removed "if ( row == PE_ROW_RUN_TO_END && col == 1)" block.
// hnalband: SPR157790 - removed "if (row == PE_ROW_RUN_TO_END  && col == 0)" block.
char *pe_frame::FetchCellText (int row, int col, Boolean, Boolean )//AA.
{
    if ( row == PE_ROW_TITLE) return SHStrDup("Execution Setup");

    if ( row == PE_ROW_EXEC && col == 0 ) return SHStrDup("Execution Limit");
    if ( row == PE_ROW_EXEC && col == 2 ) return SHStrDup("# Executions");

    if ( row == PE_ROW_NUMBER && col == 0 ) return SHStrDup("Number Fails");
    if ( row == PE_ROW_NUMBER && col == 2 ) return SHStrDup("Single Row Execution");  // hnalband: SPR149390 - renamed "Pattern Row" field to "Single Row Execution"

    if ( row == PE_ROW_COUNTS && col == 0 ) return SHStrDup("Ignore Count");
    if ( row == PE_ROW_COUNTS && col == 2 ) return SHStrDup("Stop Count");

    //if ( row == PE_ROW_REF_SEG && col == 0 ) return SHStrDup("Ref Segment"); //for tornado
    //if ( row == PE_ROW_REF_SEG && col == 2 ) return SHStrDup("# Segments");

    if ( pdd ) // read the real data
    {
      SharedMemory::lock shmLock;
      char buff[1024];
      const Expr *readme = NULL;
      EVD_ExecStatus *ees = pdd->GetExecStatus();
      if ( ees )
	  {
        if ( row == PE_ROW_EXEC )
         {
            if ( col == 1)
            {
                readme = ees->GetExpr(EVD_EX_ExecLimit);
            }
            else if (col == 3)
            {
               sprintf ( buff, "%d", ees->GetNumExecs() );
               return SHStrDup(buff );
            }
            // now fish out the actual string
            if ( readme )
            {
                return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
            }
         }
	       if ( row == PE_ROW_NUMBER && col ==1 )
	       {
	           readme = ees->GetExpr(EVD_EX_NumFails);
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
 	       }
	       /*if ( row == PE_ROW_EXEC && col == 1 )
	       {
	           readme = ees->GetExpr(EVD_EX_NumLoops);
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
	       }

	       if ( row == PE_ROW_EXEC && col == 3 )
	       {
	           sprintf ( buff, "%d", ees->GetNumExecs() );
	           return SHStrDup(buff );
	       }*/ //AA. cmntd. // changed to MSDI exec limits

	      /* if ( row == PE_ROW_REF_SEG && col == 3 )
	       {
	           sprintf ( buff, "%d", ees->GetNumSlice() );
	           return SHStrDup(buff );
	       }

	       if ( row == PE_ROW_REF_SEG && col == 1 )
	       {
	           readme = ees->GetExpr( EVD_EX_RefSeg);
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
	       }*/

	       if ( row == PE_ROW_COUNTS && col == 1 )
	       {
	           readme = ees->GetExpr( EVD_EX_IgnoreFail);
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
	       }

	       if ( row == PE_ROW_COUNTS && col == 3 )
	       {
	           readme = ees->GetExpr(EVD_EX_StopCount );
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
	       }

	       if ( row == PE_ROW_NUMBER && col == 3 )
	       {
	           readme = ees->GetExpr(EVD_EX_PatternRow );
	           if ( readme )
		          return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
	       }

	       /*if ( row > PE_ROW_SEG_HEADING )// seg status city
	       {
	           if ( col == 0 ) return SHStrDup( ees->GetStatusStr( row-PE_ROW_SEGMENTS, EVD_ES_Segment) );
	           if ( col == 1 ) return SHStrDup( ees->GetStatusStr( row-PE_ROW_SEGMENTS, EVD_ES_Count ) );
	           if ( col == 2 ) return SHStrDup( ees->GetStatusStr( row-PE_ROW_SEGMENTS, EVD_ES_Location ) );
	           if ( col == 3 ) return SHStrDup( ees->GetStatusStr( row-PE_ROW_SEGMENTS, EVD_ES_NFails ) );
	       }*/
	   }
    }
   return SHStrDup("" );
}

// hnalband: SPR157790 - removed "if (row == PE_ROW_RUN_TO_END && col == 0)" block and modified condition in other if statement.
void pe_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN;

    if( row == PE_ROW_NUMBER && col == 3) // hnalband: SPR149779 - changes "Single Row Execution" field's state.
    {
        if (!enableSingleRowExec)
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(G_RO));
        }
    }

    if ( row == PE_ROW_TITLE )//AA. cmntd. //|| row == PE_ROW_SEG_HEADING)
    {
      Pixel bg = gcm->get_color( G_SSHEAD );
      style->setFlags(SH_HEADING_SHADOWS);
      style->changeBackground( bg );
      style->changeBaseStyle(SH_STY_READ_ONLY);

      if (row == PE_ROW_TITLE)
      {
        style->changeTextJustify(SH_CENTER_JUSTIFY);
      }
      return; // no more can be done.
    }

    /*
    if (( row < PE_ROW_SEG_HEADING  && ( col == 0 || col == 2 ))
      || ( row >= PE_ROW_SEG_HEADING )
      || ( row == PE_ROW_REF_SEG && col == 3 )
      || ( row == PE_ROW_EXEC && col == 3))
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( gcm->get_color(G_RO) );
    }*/
    // hnalband: SPR157790 - modified conditions not to use PE_ROW_RUN_TO_END.
    if (( row <= PE_ROW_COUNTS  && ( col == 0 || col == 2 ))
      || ( row == PE_ROW_EXEC && col == 3)
      || ( row > PE_ROW_COUNTS ))
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( gcm->get_color(G_RO) );
    }

}

//  #     #  ######          ######  #####     ##    #    #  ######
//  ##   ##  #               #       #    #   #  #   ##  ##  #
//  # # # #  #####           #####   #    #  #    #  # ## #  #####
//  #  #  #  #               #       #####   ######  #    #  #
//  #     #  #               #       #   #   #    #  #    #  #
//  #     #  ###### #######  #       #    #  #    #  #    #  ######

// for testing....
//static EVD_ExecMSDCollectMode mylene_mode = EVD_EX_MSDCollectFromStart;

me_frame::me_frame() : SpreadsheetInterface(), pdd(NULL)
{
  SetDimensions( 12, 4 );
  EnableRowDragging(0); // 11-18-02 VG

  int minWidths[4];

  Dimension width = 550;
  //  XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );
  minWidths[0] = width/4;
  minWidths[1] = width/4;
  minWidths[2] = width/4;
  minWidths[3] = width/4;
  SetColMinWidths(minWidths, True, 0, PCOLS, True, True);

 // int Seps[] = {4, 5};
 // SetRowSeparators(Seps, XtNumber(Seps));

  SetUndoList(&SharedUndoList); // 7-26-04
}

me_frame::~me_frame()
{
}


Boolean me_frame::FetchCellOverlap( int ss_row, int ss_col, int &toRow, int &toCol,
                                    int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;

    // only the first row contains overlaps
    switch( ss_row)
    {
        case MSD_PE_ROW_TITLE:
        {
            if (ss_col == 0)
            {
                toRow = ss_row;
                toCol = NCols();
            }
            else
            {
                hideit = True;
                obscuringRow = ss_row;
                obscuringCol = 0;
            }
        }
        break;
        case MSD_PE_ROW_TRIGGER:
        {
            if (ss_col == 0)
            {
                toRow = ss_row;
                toCol = NCols();
            }
            else
            {
                hideit = True;
                obscuringRow = ss_row;
                obscuringCol = 0;
            }
        }
        break;
    }
    return hideit;
}


Boolean me_frame::StoreCellText(int row, int col, const char *str, Boolean , SHUndoEvent*)
{
  if ( pdd ) // do the real data
  {
      SharedMemory::lock shmLock;
      Expr *wr_me = NULL;
      EVD_ExecStatus *ees = pdd->GetExecStatus();
      if ( ees )
      {
        if ( row == MSD_PE_ROW_NUMBER && col == 1 )
        {
            wr_me = ees->GetExpr(EVD_EX_NumFails, True);
            if ( wr_me )
            {
                wr_me->Change ( str );
            }
        }
        if ( row == MSD_PE_ROW_EXEC && col == 1 )
        {
            wr_me = ees->GetExpr( EVD_EX_ExecLimit, True );
            if ( wr_me )
            {
                wr_me->Change ( str );
            }
        }

        if ( row == MSD_PE_ROW_COUNTS )
        {
            if (col == 1 )
            {
                wr_me = ees->GetExpr(EVD_EX_IgnoreFail, True );
            }
            else if (col == 3)
            {
                wr_me = ees->GetExpr(EVD_EX_StopCount, True);
            }
            if ( wr_me )
            {
                wr_me->Change ( str );
            }
        }

        if (row == MSD_PE_ROW_LABEL  && col == 0)
        {
            boolean set = false;
            if (str && strcmp(str, "on") == 0)
            {
                set = true;
            }
            ees->SetStartLabelEnabled(set);
        }
        if (row == MSD_PE_ROW_RUN_TO_END && col== 0)
        {
        	boolean set = false;
        	if (str && strcmp(str, "on") == 0)
        	{
        		set = true;
        	}
            ees->SetRunToEnd(set);
        }
        if (row == MSD_PE_ROW_LABEL && col == 2)
        {
            ees->SetStartLabel(str);
        }
        if (row == MSD_PE_ROW_AT_COUNT && col == 2)
        {
            ees->SetCollectCount(str);
        }
        if (row == MSD_PE_ROW_AT_LABEL && col == 2)
        {
            ees->SetCollectLabel(str);
        }
     }
  }
  return True;
}
 Boolean me_frame::MouseEvent(int row, int col, XEvent *event)
 {
    // have to deal with the setting of the radio buttons here
    switch ( event->type )
    {
        case ButtonPress:
            if ( event->xbutton.button == 1 && col == 0)
            {
                if ( pdd ) // read the real data
                {
                    SharedMemory::lock shmLock;
                    EVD_ExecStatus *ees = pdd->GetExecStatus();

                    if (row == MSD_PE_ROW_START)
                    {
                        if ( ees ) ees->SetCollectMode(EVD_EX_MSDCollectFromStart);
                    }
                    else if (ees && row == MSD_PE_ROW_END)
                    {
                        if ( ees ) ees->SetCollectMode(EVD_EX_MSDCollectFromEnd);
                    }
                    else if (ees && row ==MSD_PE_ROW_AT_COUNT)
                    {
                        if ( ees ) ees->SetCollectMode(EVD_EX_MSDCollectFromCount);
                    }
                    else if (ees && row ==MSD_PE_ROW_AT_LABEL)
                    {
                        if ( ees ) ees->SetCollectMode(EVD_EX_MSDCollectFromLabel);
                    }
                    RedrawCell( MSD_PE_ROW_START, 0);
                    RedrawCell( MSD_PE_ROW_END , 0);
                    RedrawCell( MSD_PE_ROW_AT_COUNT, 0);
                    RedrawCell( MSD_PE_ROW_AT_COUNT, 2);
                    RedrawCell( MSD_PE_ROW_AT_LABEL, 0);
                    RedrawCell( MSD_PE_ROW_AT_LABEL, 2);
                }
            }
        break;
    }
    return True;
}

char *me_frame::FetchCellText (int row, int col, Boolean, Boolean )
{
  if ( row == MSD_PE_ROW_TITLE) return SHStrDup("Execution Setup");

  if ( row == MSD_PE_ROW_EXEC && col == 0 ) return SHStrDup("Execution Limit");
  if ( row == MSD_PE_ROW_EXEC && col == 2 ) return SHStrDup("# Executions");

  if ( row == MSD_PE_ROW_NUMBER && col == 0 ) return SHStrDup("Number Fails");
  if ( row == MSD_PE_ROW_NUMBER && col == 2 ) return SHStrDup("");

  if ( row == MSD_PE_ROW_COUNTS && col == 0 ) return SHStrDup("Ignore Fail");
  if ( row == MSD_PE_ROW_COUNTS && col == 2 ) return SHStrDup("Stop On");

  if ( row == MSD_PE_ROW_LABEL && col == 1 ) return SHStrDup("Start At Label");
  if ( row == MSD_PE_ROW_RUN_TO_END && col == 1) return SHStrDup("Run To End");

  if ( row == MSD_PE_ROW_TRIGGER ) return SHStrDup("Trigger Setup");

  if ( row == MSD_PE_ROW_START && col == 1 ) return SHStrDup("Collect Start");
  if ( row == MSD_PE_ROW_END && col == 1 ) return SHStrDup("Collect End");
  if ( row == MSD_PE_ROW_AT_COUNT && col == 1 ) return SHStrDup("Collect At Count");
  if ( row == MSD_PE_ROW_AT_LABEL && col == 1 ) return SHStrDup("Collect At Label");

  if ( pdd ) // read the real data
  {
      SharedMemory::lock shmLock;
      char buff[1024];
      const Expr *readme = NULL;

      // const EVD_ExecStatus *ees = pdd->GetExecStatus();
      EVD_ExecStatus *ees = pdd->GetExecStatus();
      if ( ees )
      {
         // Fetch row exect values
         if ( row == MSD_PE_ROW_EXEC )
         {
            if ( col == 1)
            {
                readme = ees->GetExpr(EVD_EX_ExecLimit);
            }
            else if (col == 3)
            {
               sprintf ( buff, "%d", ees->GetNumExecs() );
               return SHStrDup(buff );
            }
            // now fish out the actual string
            if ( readme )
            {
                return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
            }
         }

        // Fetch row number value
         if ( row == MSD_PE_ROW_NUMBER && col == 1 )
         {
            readme = ees->GetExpr(EVD_EX_NumFails);
            if ( readme )
            {
              return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
            }
         }
        // Fetch row count values
         if ( row == MSD_PE_ROW_COUNTS)
         {
            if (col == 1 )
            {
                readme = ees->GetExpr( EVD_EX_IgnoreFail );
            }
            else if (col == 3)
            {
                readme = ees->GetExpr( EVD_EX_StopCount );
            }
            // now fish out the actual string
            if ( readme )
            {
                return SHStrDup(readme->DisplayCell( ev_ShowValue )); // hack hack hack
            }
         }
         // Fetch start row label row
         if (row == MSD_PE_ROW_LABEL)
         {
            if (col == 0)
            {
                const char * toggleString = "off";
                if ( ees->IsStartLabelEnabled() )
                {
                    toggleString = "on";
                }
                return SHStrDup(toggleString);
            }
            else if (col == 2)
            {
                return SHStrDup(ees->GetStartLabel());
            }
         }
         // Fetch run to end toggle
         if (row == MSD_PE_ROW_RUN_TO_END  && col == 0)
         {
            const char * toggleString = "off";
            if ( ees->IsRunToEnd() )
            {
                toggleString = "on";
            }
            return SHStrDup(toggleString);
         }
         // Fetch collect at count value
         if (row == MSD_PE_ROW_AT_COUNT && col == 2)
         {
            int count = ees->GetCollectCount();
            sprintf(buff, "%d", count);
            return SHStrDup( buff );
         }
         if (row == MSD_PE_ROW_AT_LABEL && col == 2)
         {
            return SHStrDup(ees->GetCollectLabel());
         }
       }
    }
   return SHStrDup("" );
}

void me_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
   style->baseStyle = SH_STY_PLAIN;

    if ( row == MSD_PE_ROW_TITLE || row == MSD_PE_ROW_TRIGGER)
    {
      Pixel bg = gcm->get_color( G_SSHEAD );
      style->setFlags(SH_HEADING_SHADOWS);
      style->changeBackground( bg );
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeTextJustify(SH_CENTER_JUSTIFY);

      return; // no more can be done.
    }

    if ((row < MSD_PE_ROW_LABEL && col == 1)
        || ( row == MSD_PE_ROW_COUNTS && col == 3))
    {
        return;
    }

    if ( row == MSD_PE_ROW_AT_COUNT && col == 2)
    {
        // if EVD_EX_MSDCollectFromCount then enable the user count otherwise
        // disable it
        EVD_ExecMSDCollectMode mode = EVD_EX_MSDCollectFromStart;
        {
           SharedMemory::lock shmLock;
           if ( pdd )
           {
                EVD_ExecStatus *ees = pdd->GetExecStatus();
                if (ees) mode = ees->GetCollectMode();
           }
        }
        if (mode != EVD_EX_MSDCollectFromCount)
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->setFlags(SH_NO_SELECT);
            style->changeBackground( gcm->get_color(G_RO) );
        }
        return;
    }
    if (row == MSD_PE_ROW_AT_LABEL && col == 2)
    {
        // if EVD_EX_MSDCollectFromLabel then enable the user label otherwise
        // disable it
        EVD_ExecMSDCollectMode mode = EVD_EX_MSDCollectFromStart;
        {
           SharedMemory::lock shmLock;
           if ( pdd )
           {
                EVD_ExecStatus *ees = pdd->GetExecStatus();
                if (ees) mode = ees->GetCollectMode();
           }
        }
        if (mode != EVD_EX_MSDCollectFromLabel)
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->setFlags(SH_NO_SELECT);
            style->changeBackground( gcm->get_color(G_RO) );
            return;
        }
        // otherwise go on to create the label combo box
    }
    if ((row == MSD_PE_ROW_LABEL && col == 0)
    	|| (row == MSD_PE_ROW_RUN_TO_END && col == 0))
    {
        style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
        return;
    }
    if ((row == MSD_PE_ROW_LABEL && col == 2)
    	|| (row == MSD_PE_ROW_AT_LABEL && col == 2))
    {
        style->changeBaseStyle(SH_STY_COMBO_BOX);

        if ( pdd )
        {
            SharedMemory::lock shmLock;
            EVD_ExecStatus *ees = pdd->GetExecStatus();
            if (ees)
            {
                int num_labels = ees->GetNumLabels();
                const char** label_array = ees->GetLabelArray();

                if (num_labels && label_array)
                {
                    style->changeChoiceList(label_array, num_labels);
                }
            }
        }

        return;
    }

    // if this is one of the radio buttons, then make it a graphics
    // cell so we can draw it.
    if ((col == 0)
        && (row >= MSD_PE_ROW_START && row <= MSD_PE_ROW_AT_LABEL ))
    {
        style->changeBaseStyle(SH_STY_GRAPHIC);
        return;
    }
    style->changeBaseStyle(SH_STY_READ_ONLY);
    style->changeBackground( gcm->get_color(G_RO) );
}

Boolean me_frame::modeMatch(EVD_ExecMSDCollectMode mode, int ss_row)
{
    return ((mode == EVD_EX_MSDCollectFromStart && ss_row == MSD_PE_ROW_START)
            || (mode == EVD_EX_MSDCollectFromEnd && ss_row == MSD_PE_ROW_END)
            || (mode == EVD_EX_MSDCollectFromCount && ss_row == MSD_PE_ROW_AT_COUNT)
            || (mode == EVD_EX_MSDCollectFromLabel && ss_row == MSD_PE_ROW_AT_LABEL));
}

void me_frame::DrawCell(int ss_row, int ss_col)
{
    if (ss_col != 0) return;
    Widget wid = GetWidget();
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, False);
    int width = 0, height = 0;
    int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
    if (!GetCellClipping(ss_row, ss_col, left, top, right, bottom)) return;

    Pixel bg,ctlTop,ctlBottom;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,
                    spreadsheetNcontrolTopShadowColor, &ctlTop,
                    spreadsheetNcontrolBottomShadowColor, &ctlBottom,
                    NULL);

       // erase what's there
    XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );
    XSetForeground(display, gc, bg);
    XFillRectangle(display, window, gc, left, top, (right-left), (bottom-top));

    EVD_ExecMSDCollectMode mode = EVD_EX_MSDCollectFromStart;
    {
       SharedMemory::lock shmLock;
       if ( pdd )
       {
            EVD_ExecStatus *ees = pdd->GetExecStatus();
            if (ees) mode = ees->GetCollectMode();
       }
    }

    int start = 35;
    int end = 170;
    int radius = 7;

    // Drawing circles means to start at the top left corner.
    // so that we can be at the middle vertically, find the middle point
    // of the cell and then put the subtract radius of the circle so that
    // the middle of our circle will be at the middle of the cell.
    int adjusted_top = top + (bottom-top)/2 - radius;
    adjusted_top = adjusted_top < top ? top : adjusted_top;

     if (pdd && modeMatch(mode, ss_row))
   //  if (pdd && modeMatch(mylene_mode, ss_row))
     {
        XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);

        XSetForeground (display, gc, ctlTop ); // draw the full bottom
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                    adjusted_top,  radius*2, radius*2,  0, 360 * 64 );

        XSetForeground (display, gc, ctlBottom ); // draw the upper hilite
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                    adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

        XSetForeground (display, gc, bg ); // draw the inner portion
        XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
                    adjusted_top+1,  11, 11,  0, 360 * 64 );

        XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) ); // draw dot
        XFillArc ( display, window, gc,  left + (right-left)/2-5,
                    adjusted_top+3,  8, 8,  0, 360 * 64 );
    }
    else
    {
        XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);
        XSetForeground (display, gc, ctlBottom ); // draw color
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                    adjusted_top, radius*2, radius*2,  0, 360 * 64 );

        XSetForeground (display, gc, ctlTop ); // draw outline
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8,
                adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

        XSetForeground (display, gc, bg ); // draw outline
        XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
                adjusted_top+1,  11, 11,  0, 360 * 64 );
    }
}

//   ####    ####    ####   #####   ######          ######  #####     ##    #    #
//  #       #    #  #    #  #    #  #               #       #    #   #  #   ##  ##
//   ####   #       #    #  #    #  #####           #####   #    #  #    #  # ## #
//       #  #       #    #  #####   #               #       #####   ######  #    #
//  #    #  #    #  #    #  #       #               #       #   #   #    #  #    #
//   ####    ####    ####   #       ###### #######  #       #    #  #    #  #    #

const char *scope_headings[] = {
  "Name", // tag
  "Low Level",
  "High Level",
  NULL
};

int scolWidths[] = {
  TEXT_WIDTH,
  NUMBER_WIDTH*2,
  NUMBER_WIDTH*2
};

#define SCP_COLS 3

scope_frame::scope_frame() :
  SpreadsheetInterface(),
  datasource(NULL),
  m_menu_control(NULL)
{
  // SetColHeading( SH_NUMBERED );
  SetDimensions( 1, SCP_COLS );

  SetRowHeading( SH_NO_HEADING );

  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings((const char **)scope_headings );

  EnableRowDragging(0);
  SetColMinWidths( scolWidths, True, 0, SCP_COLS, True, True);
  SetUndoList(&SharedUndoList); // 7-26-04

  resync_size();
}

scope_frame::~scope_frame()
{
  datasource=NULL;
  if (m_menu_control)
    delete m_menu_control;
  m_menu_control = NULL;
}

void scope_frame::set_object ( EVD_SetupDef *setdef )
{

  datasource = setdef;
  resync_size();
}

void scope_frame::resync_size()
{
  int obj_rows = 1/*, obj_cols = SCP_COLS*/;
  EVD_PatternDebugMode mode = EVD_PDMode_PatSetup;

  // if this is an MSD object, then we disable the SS widget
  // otherwise the SS widget is enabled.
  {
        SharedMemory::lock shmLock;

        // what kind is this?
        obj_rows = 0;
        //obj_cols = 0;
  }
  if (datasource)
    {
      obj_rows = datasource->NumGlobalLevels() + 1; // add the magic input row...
    }

  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  int total_rows = obj_rows;
  if (total_rows > ss_rows)
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  else if (ss_rows > total_rows)
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from
}

void scope_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  if (col != 0 && row >= ss_rows-1)
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( gcm->get_color(G_RO) );
    }
}

char *scope_frame::FetchCellText (int row, int col, Boolean, Boolean )
{
  if (datasource )
    {
      const EVD_ScopeLevels *sln = datasource->GetGlobalLevel (row);
      if (sln)
	{
	  if ( col == 0 ) return SHStrDup( sln->GetTag() );
	  if ( col == 1 ) return SHStrDup( sln->GetLow() );
	  if ( col == 2 ) return SHStrDup( sln->GetHigh() );
	}
     }
  return SHStrDup("");
}

Boolean scope_frame::StoreCellText(int row, int col, const char *str, Boolean , SHUndoEvent*)
{
  if ( datasource ) // need an object to input
    {
      EVD_ScopeLevels *sln = datasource->GetGlobalLevel (row); // get writeable sl
      if (sln) // edit a scopelevel
	{
	  char inst_value[1024];
	  double inst_volts = 2e-9;
	  ExprType etype;
	  etype.SetType("V");

	  if ( col == 0 ) sln->SetTag(str);
	  if ( col == 1 )
	    {
	      if ((str != NULL) && (str[0] != '\0'))
		{
		  SharedMemory::lock shmLock;
 		  if ( InstantExpr( (const char *)str, etype, inst_volts, inst_value ) )
		    {
		      sln->SetLow(str);
		    }
		  else // no set, give warning instead
		    {
		      sprintf ( inst_value, "%s is not a valid Low Level expression.", str );
		      UpdateStatus(inst_value);
		    }
		}
	      else
	       sln->SetLow(str);
	    }
	  if ( col == 2 )
	    {
	      SharedMemory::lock shmLock;
	      if ((str != NULL) && (str[0] != '\0'))
		{
 		  if ( InstantExpr( (const char *)str, etype, inst_volts, inst_value ) )
		    {
		      sln->SetHigh(str);
		    }
		  else // no set, give warning instead
		    {
		      sprintf ( inst_value, "%s is not a valid High Level expression.", str );
		      UpdateStatus(inst_value);
		    }
		}
	      else
		sln->SetHigh(str);
	    }

	}
      else if ( row >= datasource->NumGlobalLevels() ) // magic input cell to create a new tag/scopelevel
	{
	  if ( col == 0 )
	    {
	      if ( datasource->AddGlobalLevel (str) != -1 )
		resync_size(); // add was successful.
	    }
	}
    }
  return True;
}

void scope_frame::PostBGMenu(int row, int col, XEvent *event)
{
  int nn = 0;
  if( m_menu_control == NULL )
    {
      m_menu_control = new evm_multimenu ( GetWidget(), 4 );
      m_menu_control->set_info_pointer ( (XtPointer)this );
      m_menu_control->add_menu( 0, "Scope", (XtCallbackProc) scope_frame::do_menu1 );
      m_menu_control->add_menu( 1, "Value", (XtCallbackProc) scope_frame::do_menu2 );

      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Delete" );

      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Paste" );
  }

  if( m_menu_control )
    {
      if ( row >= 0 && col == 0 )
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
      else if ( row >= 0 && col > 0 )
	m_menu_control->popup_menu( 1, (XButtonPressedEvent*)event );
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void scope_frame::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  scope_frame *page = ( scope_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0: // Delete scope setup
      {
	EVD_SetupDef *sdef = page->get_object();
	if ( sdef )
	  {
	    sdef->DeleteGlobalLevel ( select_row );
	    page->resync_size();
	    page->RedrawAll();

	    // break modularity and update pin sheets scope level column too.
	    if ( hfx )
	      {
		pin_bus_frame *pef = hfx->get_pin_editor();
		if ( pef )
		  {
		    if ( XtIsManaged(pef->GetWidget()) )
		      pef->RedrawAll(); // scope levels
		  }
	      }
	  }
      }
      break;
    }
}

void scope_frame::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  scope_frame *page = ( scope_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0: //cut
      {
	evm_cut( page->GetWidget() );
      }
    break;
    case 1: //copy
      {
	evm_copy( page->GetWidget());
      }
    break;
    case 2://paste
      {
	evm_paste( page->GetWidget());
      }
    break;
    }
}


//   ####   #    #   ####           ######  #####     ##    #    #  ######
//  #       #    #  #    #          #       #    #   #  #   ##  ##  #
//   ####   #    #  #               #####   #    #  #    #  # ## #  #####
//       #  #    #  #  ###          #       #####   ######  #    #  #
//  #    #  #    #  #    #          #       #   #   #    #  #    #  #
//   ####    ####    ####  #######  #       #    #  #    #  #    #  ######


static char ** WFDisplayStrings = NULL;
static char ** WFMergeSug = NULL; // same as WFMergeStrings with out the 'Default'
static EVD_WaveformDisplayMode wd_convert(const char * str)
{
  if (str) {
    for (int ii = 0; ii < EVD_WaveformDisplayModeNum; ii++) {
      if (strcmp(str, EVD_WaveformDisplayModeName (ii)) == 0) {
	return (EVD_WaveformDisplayMode )ii;
      }
    }
  }
  return EVD_DisplayWaveform;
}



#define GBL_COLS 2
int gcolWidths[] = {
  TEXT_WIDTH,
  TEXT_WIDTH
};

sug_frame::sug_frame() :
  SpreadsheetInterface(),
  datasource(NULL),
  m_menu_control(NULL)
{
  int ii = 0;
  // SetColHeading( SH_NUMBERED );
  SetDimensions( 4, GBL_COLS );
  SetRowHeading( SH_NO_HEADING );
  SetColHeading( SH_NO_HEADING);
  EnableRowDragging(0);
  SetColMinWidths( gcolWidths, True, 0, GBL_COLS, True, True);

  WFDisplayStrings = new char*[EVD_WaveformDisplayModeNum+1];
  for ( ii = 0; ii < EVD_WaveformDisplayModeNum; ii++)
    {
      WFDisplayStrings[ii] = SHStrDup( EVD_WaveformDisplayModeName(ii));
    }
  WFDisplayStrings[EVD_WaveformDisplayModeNum] = NULL;

  // this is like the WFMergeString, except, "Default" is removed,
  // because this is where the default value comes from.
  if ( WFMergeSug == NULL )
    {
       WFMergeSug = new char*[EVD_WaveformMergeTypeNum];
      for ( ii = 0; ii < EVD_WaveformMergeTypeNum-1; ii++)
	{
	   WFMergeSug[ii] = SHStrDup(EVD_WaveformMergeTypeName(ii+1));
	}
       WFMergeSug[EVD_WaveformMergeTypeNum-1] = NULL;
    }
  SetUndoList(&SharedUndoList); // 7-26-04
}

sug_frame::~sug_frame()
{
  datasource=NULL;
 if (m_menu_control)
    delete m_menu_control;
  m_menu_control = NULL;
  if (WFDisplayStrings )
    {
      for (int ii = 0; ii < EVD_WaveformDisplayModeNum; ii++) {
	if ( WFDisplayStrings[ii]) delete [] WFDisplayStrings [ii];//104427 10-18-2005 MEM
      }
      delete [] WFDisplayStrings;//104427 10-18-2005 MEM
    }
   WFDisplayStrings = NULL;
  if (WFMergeSug)
    {
      for (int ii = 0; ii < EVD_WaveformMergeTypeNum-1; ii++) {
	if (WFMergeSug[ii]) delete [] WFMergeSug[ii];//104427 10-18-2005 MEM
      }
      delete [] WFMergeSug;//104427 10-18-2005 MEM
    }
  WFMergeSug = NULL;
}

void sug_frame::set_object ( EVD_SetupDef * setdef )
{
  datasource = setdef;
  if (datasource )
    {
    }

}

void sug_frame::FetchCellStyle( int row, int col, SHStyleData *style)
{
    SharedMemory::lock shmLock;
    // what kind is this?

    style->baseStyle = SH_STY_PLAIN;
    if ( col == 0 )
    {
        style->changeBaseStyle(SH_STY_READ_ONLY);
        style->changeBackground( gcm->get_color(G_RO) );
    }
    else if (row == SUG_ROW_MERGE && col == 1)
    {
        if ( datasource )
        {
	       style->changeBaseStyle(SH_STY_COMBO_BOX);
	       style->changeChoiceList((const char**)WFMergeSug,
				                EVD_WaveformMergeTypeNum-1,
				                False);
        }
        else // no object
        {
	       style->changeBaseStyle(SH_STY_READ_ONLY);
	       style->changeBackground( gcm->get_color(G_RO) );
        }
    }
    else if (row == SUG_ROW_DISPLAY && col == 1)
    {
        if ( datasource )
        {
	       style->changeBaseStyle(SH_STY_COMBO_BOX);
	       style->changeChoiceList((const char**)WFDisplayStrings,
				            EVD_WaveformDisplayModeNum,
				            False);
        }
        else // no object
        {
	       style->changeBaseStyle(SH_STY_READ_ONLY);
	       style->changeBackground( gcm->get_color(G_RO) );
        }
    }
}

char *sug_frame::FetchCellText (int row, int col, Boolean, Boolean )
{
  if ( row == SUG_ROW_RESOLUTION && col == 0 ) return SHStrDup("Resolution");
  if ( row == SUG_ROW_VOLT_STEP && col == 0 ) return SHStrDup("Voltage Step");
  if ( row == SUG_ROW_MERGE && col == 0 ) return SHStrDup("Merge");
  if ( row == SUG_ROW_DISPLAY && col == 0 ) return SHStrDup("Display");

  if (datasource)
    {
      if ( row == SUG_ROW_RESOLUTION && col == 1 ) return SHStrDup( datasource->GetResolution()); // "Resolution"
      if ( row == SUG_ROW_VOLT_STEP && col == 1 ) return SHStrDup( datasource->GetVoltageStep()); // "Voltage Step"
      if ( row == SUG_ROW_MERGE && col == 1 )
	  {
	       EVD_WaveformMergeType mtx = datasource->GetGlobalMerge();
	       return SHStrDup( EVD_WaveformMergeTypeName(mtx) ); // "Merge"
	  }
      if ( row == SUG_ROW_DISPLAY && col == 1 )
	  {
	       EVD_WaveformDisplayMode mdx = datasource->GetGlobalDMode();
	       return SHStrDup( EVD_WaveformDisplayModeName (mdx) ); // "Display"
	   }
    }
    return SHStrDup("");
}

Boolean sug_frame::StoreCellText(int row, int col, const char *str, Boolean , SHUndoEvent*)
{
  if ( datasource )
    {
      char inst_value[1024];
      double inst_volts = 2e-9;
      ExprType etype;
      if ( row == 0 && col == 1 ) // "Resolution"
	{
	  etype.SetType("s");
	  if ((str != NULL) && (str[0] != '\0'))
	    {
	      SharedMemory::lock shmLock;
	      if ( InstantExpr( (const char *)str, etype, inst_volts, inst_value ) )
		{
		  datasource->SetResolution(str);
		}
	      else // no set, give warning instead
		{
		  sprintf ( inst_value, "%s is not a valid Resolution expression.", str );
		  UpdateStatus(inst_value);
		}
	    }
	  else
	    datasource->SetResolution(str);
	}
      if ( row == 1 && col == 1 ) // "Voltage Step"
	{
	  etype.SetType("V");
	  if ((str != NULL) && (str[0] != '\0'))
	    {
	      SharedMemory::lock shmLock;
	      if ( InstantExpr( (const char *)str, etype, inst_volts, inst_value ) )
		{
		  datasource->SetVoltageStep(str);
		}
	      else // no set, give warning instead
		{
		  sprintf ( inst_value, "%s is not a valid Voltage Step expression.", str );
		  UpdateStatus(inst_value);
		}
	    }
	  else
	  datasource->SetVoltageStep (str);
	}
      if ( row == 2 && col == 1 )
	{
	  datasource-> SetGlobalMerge ( pd_convert(str) );
 	}
      if ( row == 3 && col == 1 )
	{
	  datasource->SetGlobalDMode( wd_convert(str));
	}
    }
  return True;
}

void sug_frame::PostBGMenu(int row, int col, XEvent *event)
{
  int nn = 0;
  if( m_menu_control == NULL )
    {
      m_menu_control = new evm_multimenu ( GetWidget(), 4 );
      m_menu_control->set_info_pointer ( (XtPointer)this );
      m_menu_control->add_menu( 0, "Res", (XtCallbackProc) sug_frame::do_menu1 );
      m_menu_control->add_menu( 1, "volt", (XtCallbackProc) sug_frame::do_menu2 );

      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Paste" );

      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
      m_menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Paste" );
  }

  if( m_menu_control )
    {
      if ( row == 0 && col == 1 )
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
      else if ( row == 1 && col ==1 )
	m_menu_control->popup_menu( 1, (XButtonPressedEvent*)event );
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void sug_frame::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  sug_frame *page = ( sug_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0: //cut
      {
	evm_cut( page->GetWidget() );
      }
    break;
    case 1: //copy
      {
	evm_copy( page->GetWidget());
      }
    break;
    case 2://paste
      {
	evm_paste( page->GetWidget());
      }
    break;
    }
}

void sug_frame::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  sug_frame *page = ( sug_frame *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
      tr = select_row;
      tc = select_col;
    }

  switch ( item_no )
    {
    case 0: //cut
      {
	evm_cut( page->GetWidget() );
      }
    break;
    case 1: //copy
      {
	evm_copy( page->GetWidget());
      }
    break;
    case 2://paste
      {
	evm_paste( page->GetWidget());
      }
    break;
    }
}


//  #    #    ##    #    #  ######           ####   ######  #    #
//  #    #   #  #   #    #  #               #    #  #       ##   #
//  #    #  #    #  #    #  #####           #       #####   # #  #
//  # ## #  ######  #    #  #               #  ###  #       #  # #
//  ##  ##  #    #   #  #   #               #    #  #       #   ##
//  #    #  #    #    ##    ###### #######   ####   ######  #    #
// moved from wf_capture_motif and modified. 1/12/04 VG

UTL_StateType dtowfs ( const EVD_DriveStruct drvx )
{
  // if ( drvx.Event >  EVD_D_PERIOD_MARK )
  // fprintf ( stderr, "dtowfs(%d,%s)\n", (int)drvx.Event, EVD_DriveEventString(drvx.Event) );

  switch (drvx.Event)
    {
    case EVD_D_NO_ACTION : return (UTL_NO_STATE);
    case EVD_D_LOW :return (UTL_DR_L);
    case EVD_D_HIGH :return (UTL_DR_H);
    case EVD_D_PREV :return (UTL_DR_P); // UTL_XCARE);
    case EVD_D_UNKNOWN: return (UTL_XCARE);
    case EVD_D_OFF : return (UTL_DR_OFF);
    case EVD_D_PERIOD_MARK :return (UTL_PERIOD_MARK);
    case EVD_D_ERROR  :return (UTL_FIRST_STATE );
    case EVD_D_MAX_DRIVE :return (UTL_FIRST_STATE );
    }
  return UTL_FIRST_STATE;
}

UTL_StateType rtowfs ( const EVD_ResponseStruct rrvx )
{
  // if ( drvx.Event >  EVD_D_PERIOD_MARK )
  // fprintf ( stderr, "dtowfs(%d,%s),", (int)drvx.Event, EVD_DriveEventString(drvx.Event) );

  switch (rrvx.Event)
    {
    case EVD_R_LOW :return (UTL_DR_L);
    case EVD_R_HIGH :return (UTL_DR_H);
    case EVD_R_FLOAT : return (UTL_DR_OFF);
    case EVD_R_ERROR  : return (UTL_FIRST_STATE);
    case EVD_R_MAX_RESPONSE :return (UTL_FIRST_STATE);
    }
  return UTL_FIRST_STATE;
}

UTL_StateType ctowfs ( const EVD_CompareStruct cmpx )
{
//   if (cmpx.Event > EVD_C_PERIOD_MARK)
//   fprintf ( stderr, "ctowfs(%d,%s), ", (int)cmpx.Event,  EVD_CompareEventString(cmpx.Event) );
  switch ( cmpx.Event )
    {
    case EVD_C_NO_STATE : return (UTL_NO_STATE);
    case EVD_C_HIGH : return (UTL_CP_H);
    case EVD_C_LOW : return (UTL_CP_L);
    case EVD_C_FLOAT : return (UTL_CP_F);
    case EVD_C_VALID : return (UTL_CP_FNOT);
    case EVD_C_WIN_HIGH : return (UTL_CP_OPEN_H);
    case EVD_C_WIN_LOW : return (UTL_CP_OPEN_L);
    case EVD_C_WIN_FLOAT : return (UTL_CP_OPEN_F);
    case EVD_C_WIN_VALID : return (UTL_CP_OPEN_FNOT);
    case EVD_C_WIN_CONT_HIGH : return (UTL_CP_CONT_H);
    case EVD_C_WIN_CONT_LOW : return (UTL_CP_CONT_L);
    case EVD_C_WIN_CONT_FLOAT : return (UTL_CP_CONT_F);
    case EVD_C_WIN_CONT_VALID : return (UTL_CP_CONT_FNOT);
    case EVD_C_WIN_CLOSE : return (UTL_CP_CLOSE_L);
    case EVD_C_PERIOD_MARK : return (UTL_PERIOD_MARK);
    case EVD_C_MAX_COMPARE : return(UTL_FIRST_STATE);
      }
  return UTL_FIRST_STATE;
}


void set_transition_slope ( int value )  // 4-14-94 VG
{
   transroom = value;
}

void draw_arrow ( captureo_bgo *bgo, int X1, int Y1, int dir )
{
   int h = DATALINE;
   int h2 = h * 2;
   int color = 0;
   if ( dir == GO_UP ) // point up
   {
      bgo->add_line ( color, False, X1+h2, Y1+h, X1+h2+h2, Y1+h ); // bottom
      bgo->add_line ( color, False, X1+h2, Y1+h, X1+h2+h, Y1-h2 ); // left
      bgo->add_line ( color, False, X1+h2+h, Y1-h2, X1+h2+h2, Y1+h ); // right
   }
   else // get down !
   {
      bgo->add_line ( color, False, X1+h2, Y1-h, X1+h2+h2, Y1-h ); // top
      bgo->add_line ( color, False, X1+h2, Y1-h, X1+h2+h, Y1+h2 ); // left
      bgo->add_line ( color, False, X1+h2+h, Y1+h2, X1+h2+h2, Y1-h ); // right
   }
}




int draw_htext ( captureo_bgo *bgo, const char *text, int color, int y1, int minx, int x1, int x2 ) // header text 9-19-02 VG
{ // 1-10-97 VG
    TR_DEBUG4 ( LWF_TOOL, BIT_18, 0, "draw_htext() = %s, xes = %d, %d, %d",
         text == NULL ? "NULL" : text, x1, x2, minx );
//     fprintf ( stderr, "draw_htext() = %s, %d xes = %d, %d, %d \n",
//          text == NULL ? "NULL" : text, y1, x1, x2, minx );
    if ( text == NULL ) return 0;
    if ( text[0] == '\0' ) return 0; // trap empty strings too.
    if ( x2 < MINIMUM_HEADER_DISPLAY ) return 0;  // we'll do something different for headers
    bgo->add_text ( text, ( x1 < minx ) ? minx : x1, y1+PROFILE_TEXT_OFFSET, color, x2 );
    return ( XTextWidth ( gcm->get_font(GCM_FONT_1), text, strlen(text) ) ); // text width
}


void draw_hperiod ( captureo_bgo *bgo, int x1, int , int Hi, int , int Lo, int color  )
{
  // if ( !evnt_period ) return;
  if ( reh_mode )
    {
      bgo->add_line ( color, True, x1, Hi-5, x1, Lo+5 );
    }
  else
    {
      bgo->add_line ( color, False, x1, Hi-3, x1, Hi-5 );
      bgo->add_line ( color, False, x1, Lo+3, x1, Lo+5 );
    }
}


void draw_state ( captureo_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color  )
{
  int tscale = transroom;
  if ( (x2-x1) < transroom ) tscale = x2-x1;  // 4-17-94 VG
  int X1 = x1 + tscale;  // make room for the transitions 7-22-93 VG
  int X2 = x2 - tscale;
  int C1 = x1 + COMPARELINE;  // keep compare thingies 4-16-94 VG
  int C2 = x1 - COMPARELINE;
  init_trans_map();  // tag physical characteristics of the states in order to create transition zone
  switch ( state & 0x3f )
  {
    case UTL_DR_H:           /* drive high #WFC# */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); break;
    case UTL_DR_H_IF1:       /* drive high if the pattern data is a one */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_H_IFON:      /* drive high if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_H_IFON_IF1:  /* drive high if the driver is on and the pattern data is a one */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, False, X1, Lo, X2,  Lo );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Hi, X2,  Hi );  break;
    case UTL_DR_L:           /* drive low #WFC# */
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_L_IF0:       /* drive low if the pattern data is a zero */
         draw_arrow ( bgo, X1, Lo, GO_DOWN );
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_L_IFON:      /* drive low if the driver is on */
         bgo->add_line ( color, False, X1, Lo, X2,  Lo );
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_L_IFON_IF0:  /* drive low if the driver is on and the pattern data is a zero */
         draw_arrow ( bgo, X1, Hi, GO_DOWN );
         bgo->add_line ( color, False, X1, Lo, X2,  Lo );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Hi, X2,  Hi );  break;
    case UTL_DR_D:           /* drive pattern data 0 */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Hi+DATALINE, X2, Hi+DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_D_IFON:      /* drive pattern data if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Hi+DATALINE, X2, Hi+DATALINE );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_DNOT:        /* drive inverted pattern data 0 */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_DNOT_IFON:   /* drive inverted pattern data if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_OFF:         /* driver off - tristate #WFC# */
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_P:           /* drive data from previous cycle */
         bgo->add_line ( color, False, X1, Hi, X2, Hi );
         bgo->add_line ( color, False, X1, Lo, X2, Lo );  break;
    case UTL_XCARE:
         bgo->add_line ( color, True, X1, Hi,  X2, Hi );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo );  break;
    case UTL_DR_V:           /* drive a specific voltage level - currently unimplimented */
         draw_arrow ( bgo, X1, Tri, GO_DOWN ); break;
    case UTL_DR_SET_H:       /* set driver to high even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Hi,  X2, Hi ); break;
    case UTL_DR_SET_H_IF1:   /* set driver to high if the pattern data is a one even though the driver is off - a latent state */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Hi,  X2, Hi ); break;
    case UTL_DR_SET_L:       /* set driver to low even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo ); break;
    case UTL_DR_SET_L_IF0:   /* set driver to low if the pattern data is a zero even though the driver is off - a latent state */
         draw_arrow ( bgo, X1, Lo, GO_DOWN );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo ); break;
    case UTL_DR_SET_D:       /* set driver to pattern data even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Lo,   X2, Lo );
         bgo->add_line ( color, True, X1, Tri,  X2, Tri );
         bgo->add_line ( color, True, X1, Hi,   X2, Hi );
         bgo->add_line ( color, True, X1, Hi+DATALINE, X2, Hi+DATALINE ); break;
    case UTL_DR_SET_DNOT:    /* set driver to inverted pattern data even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri,  X2, Tri );
         bgo->add_line ( color, True, X1, Hi,   X2, Hi );
         bgo->add_line ( color, True, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, True, X1, Lo,   X2, Lo ); break;

    case UTL_NO_STATE : break;  // draw ... nothing ! we can do that.

        /* Snapshot compares (single event - not a window) */

    case UTL_CP_D :                       /* compare for pattern data */
         bgo->add_line ( color, False, C1, Hi,   C2, Hi );
         bgo->add_line ( color, False, C1, Hi+DATALINE, C2, Hi+DATALINE ); // 2hi bars
         bgo->add_line ( color, False, x1, Hi+DATALINE, x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar
    case UTL_CP_DNOT :                    /* compare for inverted pattern data */
         bgo->add_line ( color, False, C1, Hi,   C2, Hi );   // hi bar
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo );   // lo bar
         bgo->add_line ( color, False, C1, Lo-DATALINE, C2, Lo-DATALINE ); break;  // lo bar
    case UTL_CP_H_IF1 :                   /* compare for a high if the pattern data is a one */
         draw_arrow ( bgo, x1-6, Hi, GO_UP );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); break;  // hi bar
         /*case EVW_CP_H_IF0 :                   // compare for a high if the pattern data is a zero
         draw_arrow ( bgo, x1-6, Lo, GO_UP );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); break;  // hi bar */
    case UTL_CP_L_IF0 :                   /* compare for a low if the pattern data is a zero */
         draw_arrow ( bgo, x1-6, Lo, GO_DOWN );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar
         /*case EVW_CP_L_IF1 :                   // compare for a low if the pattern data is a one
         draw_arrow (bgo, x1-6, Hi, GO_DOWN );
         bgo->add_line ( color, False, x1,   Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar */
    case UTL_CP_F :                       /* compare for float #WFC# */
         if ( reh_mode )
         {
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   // bgo->add_line ( color, False, x1, Tri-1, x1, Tri+1 );
	   //bgo->add_line ( color, False, x1, Tri-3, x1, Tri+3 ); // make head&tail longer
	   bgo->add_line ( color, False, x1, Tri-1, x1, Tri+1 ); // make head&tail longer
	   bgo->add_line ( color, False, x1-1, Tri-1, x1-1, Tri+1 );
	   bgo->add_line ( color, False, x1+1, Tri-1, x1+1, Tri+1 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Tri,  C2, Tri );  // mid bar
         }
         break;
    case UTL_CP_FNOT :                    /* compare for not float - high or low regardless of pattern data #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x1, Hi+3 );
            bgo->add_line ( color, False, x1-1, Hi, x1-1, Hi+3 );
            bgo->add_line ( color, False, x1+1, Hi, x1+1, Hi+3 );
            bgo->add_line ( color, False, x1, Lo, x1, Lo-3 );
            bgo->add_line ( color, False, x1-1, Lo, x1-1, Lo-3 );
            bgo->add_line ( color, False, x1+1, Lo, x1+1, Lo-3 );
         } else
         {
           bgo->add_line ( color, False, C1, Hi,   C2, Hi );   // hi bar
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Lo,   C2, Lo );  // lo bar
         }
         break;


   // missing states 4-16-94 VG

    case UTL_CP_H :                   /* compare for a high 4-16-94 VG */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Hi, x1, Hi+3 );
	   // bgo->add_line ( color, False, x1-1, Hi, x1-1, Hi+3 );
	   // bgo->add_line ( color, False, x1+1, Hi, x1+1, Hi+3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Hi, x1-1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1+1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1, Tri );   // fix tail 9-4-03 VG
	   bgo->add_line ( color, False, x1, Hi-2, x1-2, Hi+3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Hi-2, x1+2, Hi+3 );

         }
	 else
         {
            bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
            bgo->add_line ( color, False, C1, Hi, C2, Hi );
         }
         break;  // hi bar
    case UTL_CP_L:                   /* compare for a low */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Lo, x1, Lo-3 );
	   // bgo->add_line ( color, False, x1-1, Lo, x1-1, Lo-3 );
	   // bgo->add_line ( color, False, x1+1, Lo, x1+1, Lo-3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Lo, x1-1, Lo-2 );
	   bgo->add_line ( color, False, x1, Lo, x1+1, Lo-2 );
           bgo->add_line ( color, False, x1, Tri, x1, Lo ); // fix tail 9-4-03 VG
	   bgo->add_line ( color, False, x1, Lo+2, x1-2, Lo-3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Lo+2, x1+2, Lo-3 );
         }
	 else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Lo, C2, Lo );
         }
         break;  // lo bar
    case UTL_CP_OPEN_L:     // 	"CompareOpenLow",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         }
         break;
    case UTL_CP_CLOSE_L:    // 	"CompareCloseLow",
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
         break;
    case UTL_CP_OPEN_H :    //	"CompareOpenHigh",
         /// test mode 1-13-96 VG
         ///   bgo->add_frect ( color, False, x1, Hi, x2, Lo );
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
         }
         break;
    case UTL_CP_CLOSE_H :   //	"CompareCloseHigh",
         if ( ! reh_mode )
            bgo->add_line ( color, False, x1, Hi, x1, Lo );
         break;
    case UTL_CP_CONT_H :    //	"CompareContinueHigh",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
         } else
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
         break;
    case UTL_CP_CONT_L :    // 	"CompareContinueLow",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         break;
    case UTL_CP_CONT_FNOT : // 	"CompareContinueNotFloat",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         }
         break;
    case UTL_CP_CONT_F :    // 	"CompareContinueFloat",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Tri, x2, Tri );
            bgo->add_line ( color, False, x1, Tri-1, x2, Tri-1 );
            bgo->add_line ( color, False, x1, Tri+1, x2, Tri+1 );
         } else
           bgo->add_line ( color, False, x1, Tri, x2, Tri );
         break;

    /* Window compares (for duration between open and close) */
    case UTL_CP_OPEN_F :                  /* open a window and compare for float #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Tri,   x2, Tri );
            bgo->add_line ( color, False, x1, Tri-1, x2, Tri-1 );
            bgo->add_line ( color, False, x1, Tri+1, x2, Tri+1 );
         } else
         {
           bgo->add_line ( color, False, x1, Tri,  x2, Tri ); // mid line
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         }
          break;
    case UTL_CP_CLOSE_F :                 /* close a float window #WFC# */
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
         break;   // vert
    case UTL_CP_OPEN_FNOT :               /* open a window and compare for not float - high or low regardless of pattern data #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
            bgo->add_line ( color, False, x1, Hi,   x2, Hi ); // hi bar
            bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
            bgo->add_line ( color, False, x1, Lo,   x2, Lo );   // lo bar
         }
         break;
    case UTL_CP_CLOSE_FNOT :              /* close a not float window #WFC# */
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );
         break;   // vert

    case UTL_CP_OPEN_D :                  /* open a window and compare for pattern data */
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, x1, Hi,   x2, Hi );
         bgo->add_line ( color, False, x1, Hi+DATALINE, x2, Hi+DATALINE ); // 2hi bars
         bgo->add_line ( color, False, x1, Lo,   x2, Lo );

         break;  // lo bar

    case UTL_CP_CLOSE_D :                 /* close a pattern data window */
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );  break;   // vert
         /*case EVW_CP_OPEN_DNOT :               // open a window and compare for inverted pattern data
         bgo->add_line ( color, False, x1, Hi,   x2, Hi );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, x1, Lo,   x2, Lo );   // lo bar
         bgo->add_line ( color, False, x1, Lo-DATALINE, x2, Lo-DATALINE ); break;  // lo bar
         case EVW_CP_CLOSE_DNOT :              // close an inverted pattern data window
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );  break;   // vert*/
    default : break;
  }

  if ( state & UTL_EDGE_MARK )
         bgo->add_line ( color, True, X1, Hi, X1, Lo );

  if ( state & UTL_PERIOD_MARK )
  {
    // if ( !evnt_period ) return; // this is for globally swatting period markers
     if ( reh_mode )
     {
       bgo->add_line ( color , True, x1, Hi-5, x1, Lo+5 );
     }
     else
     {
//      bgo->add_line ( color, False, x1, Hi-3, x1, Hi+2 );
//      bgo->add_line ( color, False, x1, Lo, x1, Lo+4 );
        bgo->add_line ( color, False, x1, Hi-3, x1, Hi-5 );
        bgo->add_line ( color, False, x1, Lo+3, x1, Lo+5 );
     }
  }

}

void draw_transition ( captureo_bgo *bgo, UTL_StateType before, UTL_StateType after, int center_x,
     int hi, int tri, int lo, int color, int trans_width  )
{
   int tscale = transroom;

   if ( trans_width < transroom )  // 4-17-94 VG
      tscale = trans_width;

// fprintf ( stderr, "draw_transition(%X) before = %s, after = %s \n", bgo,
// 	  UTL_StateName(before),  UTL_StateName(after) );

   int left = center_x - tscale;   // key X locations
   int right = center_x + tscale;
   int mid = center_x;
   if ( trans_map[ before & 0x3f ] == HAS_N ) return;  // bail early, avoid the rush
   switch ( trans_map[before & 0x3f ] )
   {
      case 1 : // H before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 2 : // L before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, lo, mid, tri );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 3 : // HL before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, False, left, lo, mid, tri );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 4 : // T before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, mid, tri, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, mid, tri, right, lo );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 4 :  // T
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 6 : // LT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, mid, tri, right, lo ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, mid, tri, right, lo );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
         }
         break;
      case 5 : // HT before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, mid, tri, right, hi );
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
         }
         break;
      case 6 : // LT before state
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, tri, mid, lo );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, left, lo, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
         }
         break;
      case 7 : // HLT
         switch ( trans_map[after & 0x3f ] )
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, False, left, lo, mid, tri );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
         }
         break;
   }
}

void init_trans_map()  // tag physical characteristics of the states in order to create transition zone
{
   if ( init_done == 1 ) return;
   trans_map[UTL_FIRST_STATE ] = HAS_N;
   trans_map[UTL_DR_H ] = HAS_H;
   trans_map[UTL_DR_H_IF1 ] = HAS_H + HAS_L;
   //   trans_map[EVW_DR_H_IF0 ] = HAS_H + HAS_L;
   trans_map[UTL_DR_H_IFON ] = HAS_H + HAS_T;
   trans_map[UTL_DR_H_IFON_IF1 ] = HAS_H + HAS_T + HAS_L;
   //   trans_map[EVW_DR_H_IFON_IF0 ] = HAS_H + HAS_T + HAS_L;
   trans_map[UTL_DR_L ] = HAS_L;
   trans_map[UTL_DR_L_IF0 ] = HAS_L + HAS_H;
   //   trans_map[EVW_DR_L_IF1 ] = HAS_L + HAS_H;
   trans_map[UTL_DR_L_IFON ] = HAS_L + HAS_T;
   trans_map[UTL_DR_L_IFON_IF0 ] = HAS_L + HAS_T + HAS_H;
   //   trans_map[EVW_DR_L_IFON_IF1 ] = HAS_L + HAS_T + HAS_H;
   trans_map[UTL_DR_D ] = HAS_H + HAS_L;
   trans_map[UTL_DR_D_IFON ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_DNOT ] = HAS_H + HAS_L;
   trans_map[UTL_DR_DNOT_IFON ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_OFF ] = HAS_T;
   trans_map[UTL_DR_P ] = HAS_H + HAS_L;
   trans_map[UTL_DR_V ] = HAS_N;
   trans_map[UTL_DR_SET_H ] = HAS_H + HAS_T;
   trans_map[UTL_DR_SET_H_IF1 ] = HAS_H + HAS_T;
   //   trans_map[EVW_DR_SET_H_IF0 ] = HAS_H + HAS_T;
   trans_map[UTL_DR_SET_L ] = HAS_L + HAS_T;
   trans_map[UTL_DR_SET_L_IF0 ] = HAS_L + HAS_T;
   //   trans_map[EVW_DR_SET_L_IF1 ] = HAS_L + HAS_T;
   trans_map[UTL_DR_SET_D ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_SET_DNOT ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_CP_D ] = HAS_N;
   trans_map[UTL_CP_DNOT ] = HAS_N;
   trans_map[UTL_CP_H_IF1 ] = HAS_N;
   //trans_map[EVW_CP_H_IF0 ] = HAS_N;
   trans_map[UTL_CP_L_IF0 ] = HAS_N;
   //trans_map[EVW_CP_L_IF1 ] = HAS_N;
   trans_map[UTL_CP_F ] = HAS_N;
   trans_map[UTL_CP_FNOT ] = HAS_N;
   trans_map[UTL_CP_OPEN_D ] = HAS_N;
   trans_map[UTL_CP_CLOSE_D ] = HAS_N;
   //trans_map[EVW_CP_OPEN_DNOT ] = HAS_N;
   //trans_map[EVW_CP_CLOSE_DNOT ] = HAS_N;
   trans_map[UTL_CP_OPEN_F ] = HAS_N;
   trans_map[UTL_CP_CLOSE_F ] = HAS_N;
   trans_map[UTL_CP_OPEN_FNOT ] = HAS_N;
   trans_map[UTL_CP_CLOSE_FNOT ] = HAS_N;
   trans_map[UTL_XCARE ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_NO_STATE ] = HAS_N;
   trans_map[UTL_ECP_OPEN_L ] = HAS_N;
   trans_map[UTL_ECP_OPEN_D ] = HAS_N;
   trans_map[UTL_ECP_OPEN_H ] = HAS_N;
   trans_map[UTL_ECP_CLOSE ] = HAS_N;
   trans_map[UTL_CP_H ] = HAS_N;
   trans_map[UTL_CP_L ] = HAS_N;
   trans_map[UTL_CP_OPEN_H ] = HAS_N;
   trans_map[UTL_CP_CLOSE_H ] = HAS_N;
   trans_map[UTL_CP_OPEN_L ] = HAS_N;
   trans_map[UTL_CP_CLOSE_L ] = HAS_N;
   trans_map[UTL_CP_CONT_H ] = HAS_N;
   trans_map[UTL_CP_CONT_L ] = HAS_N;
   trans_map[UTL_CP_CONT_F ] = HAS_N;
   trans_map[UTL_CP_CONT_FNOT ] = HAS_N;
   trans_map[UTL_RESP_XCARE ] = HAS_N;

   trans_map[UTL_EDGE_MARK ] = HAS_N;
   trans_map[UTL_PERIOD_MARK ] = HAS_N;
   trans_map[UTL_CONTINUE ] = HAS_N;
   init_done = 1;
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//                      H w m s     S h e e t
//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
HwmsSheet::HwmsSheet() : m_adapter(NULL), _pdd(NULL)
{
  m_adapter = new SheetAdapter();
  SetDimensions(GetNumOfDisplayRows(), GetNumOfDisplayCols());
  SetColMinWidth(120, true,0, 1);
  SetColMinWidth(70, true,1, 5);
}

HwmsSheet::~HwmsSheet()
{
  if(m_adapter)
   {
     delete m_adapter;
     m_adapter = NULL;
   }
}

void HwmsSheet::makeCell(int ss_row, int ss_col)
{
  if(  m_adapter == NULL || _pdd == NULL){return;}
  SharedMemory::lock shmLock;

  CacheCellBuilder builder;

  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

  EVD_PatternFlagCellType cellType = _pdd->GetPatternFlagCellType(ss_row,(EVD_PatternFlagColumnTypes)ss_col);
  const char *cellString = NULL;

  /// update the string to show the value if this is a user data cell
  if(cellType == EVD_PDCellUserDefined)
  {
    // Returns a boolean value for the given row and column
    cellString = _pdd->GetPatternFlag (ss_row, (EVD_PatternFlagColumnTypes)ss_col) ? "on" : "off";
  }
  else if(cellType == EVD_PDCellLabel)
  {
    // get the label string
    cellString = _pdd->GetPatternFlagCellString (ss_row, (EVD_PatternFlagColumnTypes)ss_col);
  }
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cellString)));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(cellString)));


  if( cellType == EVD_PDCellUserDefined)
  {
    // by default, the ss style will be SH_STY_PLAIN. b/c this is a settable flag, it
    // should be changed to SH_STY_MIXED
    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_GRAPHIC));
  }
  else
  {
    Pixel newColor = gcm->get_color(G_RO);
    int style_flags = SH_READ_ONLY | SH_NO_SELECTION;
    if(ss_row == HWMS_HEADER_ROW)
    {
      newColor = gcm->get_color(G_SSHEAD);
      style_flags |= SH_HEADING_SHADOWS;
    }
    // if nothing else, then read only
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
    builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
  }

  CacheCell * cell = builder.MakeCacheCell();
  if( cell )
  {
      m_adapter->SetCell(cell, ss_row, ss_col);
  }
}

void HwmsSheet::makeAllCells(bool /*readPatternFlagState */)
{
  int num_cols = GetNumOfDisplayCols();
  int num_rows = GetNumOfDisplayRows();

  for(int rr = 0; rr < num_rows; rr++)
  {
    for(int cc = 0; cc < num_cols; cc++)
    {
      makeCell(rr, cc);
    }
  }
}

void HwmsSheet::flushCache()
{
  if(m_adapter)
  {
    m_adapter->Zap();
  }
}

// in response to a read flags done message or just refreshing the virtual side
void HwmsSheet::Reload()
{
  flushCache();
  if(_pdd)
  {
    makeAllCells();
  }
  RedrawAll();
}

void HwmsSheet::set_object ( EVO_PatternDebug * pdd)
{
  _pdd = pdd;
  sendReadFlags(_pdd);
}

EVO_PatternDebug *HwmsSheet::get_object()
{
 return _pdd;
}

Boolean HwmsSheet::StoreCellText(int, int, const char *, Boolean , SHUndoEvent*)
{
 // don't do anything with a text entry
  return True;
}

char *HwmsSheet::FetchCellText (int ss_row, int ss_col, Boolean, Boolean  )
{
  const char * cellString = NULL;
  if(m_adapter)
  {
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell)
    {
      cellString = cell->FetchCellDisplayStr();
    }
  }
  return SHStrDup(cellString);
}

void HwmsSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN; // start by setting the default style
  CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
  if( cell == NULL )
  {
    // make cell here since we're doing lazy caching
    makeCell(ss_row, ss_col);

    // see if we can get it now
    cell = m_adapter->GetCell(ss_row, ss_col);
  }
  if( cell )
  {
    const SHStyleData * cell_style = cell->FetchCellStyle();
    if( cell_style )
    {
      *style = *cell_style;
    }
  }
}

Boolean HwmsSheet::MouseEvent(int row, int col, XEvent *event)
 {
  // have to deal with the setting of the radio buttons here
  switch ( event->type )
  {
    case ButtonPress:
      if ( event->xbutton.button == 1 && col > 1 && row > 0)
      {
        if ( _pdd ) // read the real data
        {
          SharedMemory::lock shmLock;

          // Sets the pattern flag state for the given column to TRUE (there is no reset method).
          // Row index starts at 1 for data rows. This method returns TRUE for valid addressing, FALSE otherwise.
          _pdd->SetPatternFlag (row, (EVD_PatternFlagColumnTypes)col);

          // SetPatternFlag doesn't go to evtc, so just reload the tool's copy
          Reload();
        }
      }
    break;
  }
  return True;
}


void HwmsSheet::DrawCell(int ss_row, int ss_col)
{
  if (ss_col < (int)EVD_PDFLagOnColumn || ss_row < 1 || m_adapter == NULL) return;
  Widget wid = GetWidget();
  Display *display = XtDisplay( wid );
  Window window = XtWindow(wid);
  GC gc = GetGC(ss_row, ss_col, False);
  int width = 0, height = 0;
  int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
  if (!GetCellClipping(ss_row, ss_col, left, top, right, bottom)) return;

  Pixel bg,ctlTop,ctlBottom;
  XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,
                  spreadsheetNcontrolTopShadowColor, &ctlTop,
                  spreadsheetNcontrolBottomShadowColor, &ctlBottom,
                  NULL);

     // erase what's there
  XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );
  XSetForeground(display, gc, bg);
  XFillRectangle(display, window, gc, left, top, (right-left), (bottom-top));

  // determine what to draw
  CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
  const char * cellString = NULL;
  if(cell)
  {
    cellString = cell->FetchCellDisplayStr();
  }

  int start = 35;
  int end = 170;
  int radius = 7;

  // Drawing circles means to start at the top left corner.
  // so that we can be at the middle vertically, find the middle point
  // of the cell and then put the subtract radius of the circle so that
  // the middle of our circle will be at the middle of the cell.
  int adjusted_top = top + (bottom-top)/2 - radius;
  adjusted_top = adjusted_top < top ? top : adjusted_top;

   if (_pdd && cellString && strcmp(cellString, "on") == 0)
   {
    XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);

    XSetForeground (display, gc, ctlTop ); // draw the full bottom
    XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                adjusted_top,  radius*2, radius*2,  0, 360 * 64 );

    XSetForeground (display, gc, ctlBottom ); // draw the upper hilite
    XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

    XSetForeground (display, gc, bg ); // draw the inner portion
    XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
                adjusted_top+1,  11, 11,  0, 360 * 64 );

    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) ); // draw dot
    XFillArc ( display, window, gc,  left + (right-left)/2-5,
                adjusted_top+3,  8, 8,  0, 360 * 64 );
  }
  else
  {
    XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);
    XSetForeground (display, gc, ctlBottom ); // draw color
    XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
                adjusted_top, radius*2, radius*2,  0, 360 * 64 );

    XSetForeground (display, gc, ctlTop ); // draw outline
    XFillArc ( display, window, gc,  left + (right-left)/2 - 8,
            adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

    XSetForeground (display, gc, bg ); // draw outline
    XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
            adjusted_top+1,  11, 11,  0, 360 * 64 );
  }
}

