////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//  03-24-04 JT  remove EVO_CalDataId
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

//SPR143462, tasatrya, 11/19/2013
//defined in findTestGroupSubFlow.h
//#define FLOW_STACK_DEPTH 512

#include "bfWindow.hxx"
#include <FlowSheet.hxx>
#include <CalibrationSheet.hxx>
#include <SpecSheet.hxx>
#include "findTestGroupSubFlow.h"
#include "PrivacyEnum.h"
#include "UtlObjectFinder.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

typedef struct // for popping subflows 2-18-95 VG
{
     EVO_SubFlow *subflow_pointer;
     //baseCanvas  *canvas;
     //IndexTable  *indexToNodeMap;
     //int	  indexToNodeMapSize;

} subflow_tracer;

static subflow_tracer *fstack[FLOW_STACK_DEPTH];  // 2-21-95 VG
static int fstack_top = 0; // 2-21-95 VG
static const char *cal_state_str[] =
{
   "Focus Calibrate, store in Table",
   "Focus Calibrate, Set as Default",
   "Use Existing Standard Calibration",
   "Use Existing Focus Calibration Table",
   "Use Existing Focus Cal Default",
};

utlObjectFinderDialog* subflow_finder = nullptr;
EVO_SubFlow *currentSubflow = NULL;
EVO_SubFlow *lastSubflow = NULL; // LTXtr06546 6-26-96 VG

extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern SpreadSheet * spreadsheet;
extern ResultsSheet *resultsheet;
extern CalibrationSheet *calsheet;
extern SpecSheet * specsheet;
extern int_resource *ViewState;  // 3-2-95 VG
extern ev_SiteNumber siteNumber;  // 2-22-95 VG
extern double_resource *ScaleSize;
extern bfWindow* graphicsObj;
extern FindTestGroupSubFlow gFindTGSF;	//SPR143462, tasatrya, 11/19/2013

void load_subflow_into_tool();  // 1-17-95 VG
extern void load_subflow(PrivacyWrapper<EVO_SubFlow> subflow);
void load_new_subflow ( BaseSymbol *basesymbol_ptr );
void reset_tool_cursor ();
void pan_to ( int xposition, int yposition );  //general purpose pan function  2-16-95 VG
void watch_cursor(); // 1-27-95 VG
void setGraphScale(float);
void setSubFlowScale( EVO_SubFlow *flow, double scale );
double getSubFlowScale( EVO_SubFlow *flow );
void saveSubFlowPos( EVO_SubFlow * );
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void reset_known_flownode (); // caching mechanism 6-9-95 VG

bool isPrivate(BaseSymbol* obj);

// vsargsya 2014_03_13 SPR 152142
std::map< EVO_FlowNode*, TransCounter64> testGroupsEnableExprTransCnt;
void RegisterSubFlowTestGroups(EVO_SubFlow* subflow, std::map< EVO_FlowNode*, TransCounter64>& testGroupsEnableExprTransCnt);
void UnRegisterSubFlowTestGroups(EVO_SubFlow* subflow);

const char *flow_ep_to_name ( evo_flow_entry_point epoint )
{
   EVResource evrx( EV_FLOW );
   return ( evrx.GetResourceLabel ( epoint) );
}


int get_selected_entry_point() // 1-4-94 VG
{
  int number = 0, dump_number = -1;
  int *selected = NULL;
  if ( XmListGetSelectedPos ( subflowList, &selected, &number ) )
    {
      if ( number > 0 ) dump_number = selected[0] - 1;
      XtFree ( (char*)selected );
    }
  return ( dump_number );
}

EVO_SubFlow *get_selected_subflow()
{
  return (currentSubflow);
}


void zap_subflow_stack()   // 2-21-95 VG
{
  subflow_tracer *incoming = NULL;
  for ( int i=0; i<FLOW_STACK_DEPTH; i++ )
    {
      incoming = fstack[i];
      if ( incoming ) {
	//delete incoming->canvas;
	delete incoming;
      }
      fstack[i] = NULL;
    }
  fstack_top = 0;
}

void post_overlay_cleanup () // 88214
{
  TR_DEBUG0( FLOW_TOOL, BIT_9, 0, "post_overlay_cleanup()"  );
  reset_known_flownode(); // caching mechanism 6-9-95 VG
  zap_subflow_stack();
  currentSubflow = NULL;
  lastSubflow = NULL;
}


void backup_subflow() // 2-7-95 VG
{
  int stack_level = fstack_top;
  TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, "backup_subflow() depth = %d", fstack_top );
  subflow_tracer *incoming = NULL;

  if ( fstack_top > 0 )
    incoming = fstack[fstack_top-1];

  if ( incoming )
    {
      SharedMemory::lock shmLock;
      fstack[--fstack_top] = NULL;

      BaseSymbol *current_obj = subflow_holder->get_object();
      EVO_SubFlow *old_new_subflow = ( EVO_SubFlow*) current_obj;
      saveSubFlowPos(old_new_subflow);

      if(incoming->subflow_pointer != old_new_subflow )
	{
	  //graphicsObj->canvas(&(incoming->canvas));
	  //graphicsObj->indexTable(incoming->subflow_pointer, incoming->indexToNodeMap,
	  // incoming->indexToNodeMapSize);
          subflow_holder->object_change_tool_own ( (BaseSymbol *)incoming->subflow_pointer );
          UpdateVerifyBinDisplay();
    // if incoming subflow private, be sure to update subflowname text and icon
    if (incoming->subflow_pointer && stgcore::PrivacyWrappers::IsDisplayAccessAllowed((BaseSymbol *)incoming->subflow_pointer))
    {
        set_motif_text ( subflowNameText, incoming->subflow_pointer->GetDisplayName() );
        isPrivate((BaseSymbol *)incoming->subflow_pointer);
    }
	}
      else
 	{
	  setSubFlowScale( incoming->subflow_pointer, getSubFlowScale( incoming->subflow_pointer));
 	}

      // if the stack has grown back, then zap it.
      if(stack_level == fstack_top )
	{
	  delete fstack[--fstack_top];
	  fstack[fstack_top] = NULL;
	}
      delete incoming;
    }
  else  // report problem 7-28-92 VG
    {
      UpdateStatus( "No SubFlows in the back-track-stack." );  // 8-4-93 VG
    }
}

// called when we open a subflow
void put_sub_on_stack ( EVO_SubFlow *subf )  // 2-18-95 VG
{
  // check to see if we already have an entry
  if (fstack_top && fstack[fstack_top -1])
    {
      subflow_tracer *p = fstack[fstack_top -1];
      //graphicsObj->canvas(p->canvas);
      //graphicsObj->indexTable(p->subflow_pointer, p->indexToNodeMap,
      //		p->indexToNodeMapSize);
      if( p->subflow_pointer == subf )
	{
	  if( subf != NULL )
	    saveSubFlowPos( subf );
	  return;
	}
    }

  subflow_tracer *bombs_away = new subflow_tracer;
  //bombs_away->canvas = NULL;
  if ( bombs_away )
    {
      bombs_away->subflow_pointer = subf;
      if ( subf != NULL )
	{
	  saveSubFlowPos( subf  );
	  if ( fstack_top+1 < FLOW_STACK_DEPTH )
	    {
	      fstack[fstack_top] = bombs_away;
	      fstack_top++;
	    }
	  else // report there is no more room at the inn..
	    {
	      delete bombs_away;
	      UpdateStatus( "the SubFlow back-track-stack is full, can not push anymore on." );
	    }
	}
      //graphicsObj->canvas(&(fstack[fstack_top -1]->canvas));
      //graphicsObj->indexTable(subf,fstack[fstack_top -1]->indexToNodeMap,
      //				fstack[fstack_top -1]->indexToNodeMapSize);
    }
}

bool isPrivate(BaseSymbol* obj)
{
    return (obj ? obj->GetDerivedPrivacy() == stgcore::Privacy::Private : false);
}

void set_selected_subflow ( EVO_SubFlow *subf ) // 1-11-95 VG
{
  currentSubflow = subf;
  MotifCommon::SetPrivacyLabel(privacyLabel, isPrivate(subf));
}

EVO_Flow *get_selected_flow()  // 1-11-95 VG
{
  SharedMemory::lock shmLock;      // get semaphore
  if ( flow_holder )
    return ( ( EVO_Flow*) flow_holder->force_get_object() );
  else return NULL;
}

void map_subflow_list ( EVO_Flow *flow )
{
  SharedMemory::lock shmLock;      // get semaphore
  char_list_xt *Items = NULL;   // char list object for converting char** list to motif
  char buffer[132];
  PrivacyWrapper<EVO_SubFlow> tempSF = NULL;
  int starte = (int)EVOF_ON_START;
  int stope = (int)EVOF_USR_DEF_9;

  XmListDeleteAllItems ( subflowList );
  Items = new char_list_xt ( MAX_FLOW_ENTRY_POINT, 120 );
  for ( int ralph = starte; ralph <=stope; ralph++ )
    {
      if ( flow )
	{
	  tempSF = flow->GetEntryPoint( (evo_flow_entry_point)ralph );
	  if ( tempSF )
	    {
          if ( tempSF->GetDisplayName() )
          {
              if (tempSF->GetDerivedPrivacy() != stgcore::Privacy::Private)
                  sprintf ( buffer, "%-16s %s", EV_NS(flow_ep_to_name((evo_flow_entry_point) ralph )), EV_NS(tempSF->GetDisplayName() ));
              else
                  sprintf ( buffer, "%-16s (P)%s", EV_NS(flow_ep_to_name((evo_flow_entry_point) ralph )), EV_NS(tempSF->GetDisplayName() ));
          }
	      //           else sprintf ( buffer, "%-16s 0x%X",  flow_ep_to_name((evo_flow_entry_point) ralph ), tempSF );
	      else sprintf ( buffer, "%-16s Anonymous", EV_NS(flow_ep_to_name((evo_flow_entry_point) ralph ) )); // 3-28-95 VG
	    }
	  else
	    sprintf ( buffer, "%-16s <none>", EV_NS(flow_ep_to_name( (evo_flow_entry_point)ralph ) ));
	} else
	  sprintf ( buffer, "%-16s <none>", EV_NS(flow_ep_to_name( (evo_flow_entry_point)ralph ) ));
      Items->set_entry ( ralph, buffer );
    }
  XmListAddItems ( subflowList, Items->create_string_table(), MAX_FLOW_ENTRY_POINT, 0 );
  delete Items; // destroy transport data structures
}

EVO_Flow *obtain_flow()  // get or create the current flow
{
  SharedMemory::lock shmLock;
  EVO_Flow *flobee = NULL;
  if ( flow_holder )
    {
      flobee = ( EVO_Flow*) flow_holder->force_get_object();
      if ( flobee  == NULL )
	{
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly
                                           //
	  flobee = new(BASE_SHMINFO) EVO_Flow ();
	  flow_holder->object_change_tool_own ( (BaseSymbol *)flobee );

    XFlush(gcm->get_display());            // now flush that message out quickly
    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we don't want the flow tool
                                                        // to do any further processing when this message is recieved
	}
      return ( flobee );
    }
  return ( NULL );
}

void establish_context ( char *new_name )  // 8-6-93 VG, from pseq_motif
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( FLOW_TOOL, BIT_8, 0, "establish_context(%s)", new_name );
  EVO_Flow *flobee = NULL;

  if ( flobee = (EVO_Flow*) TR_FindSymbol ( new_name, EV_NEW_FLOW ) )
    flow_holder->object_change_tool_own ( (BaseSymbol *)flobee );
  else // name dont exist
    {
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

      flobee = new(BASE_SHMINFO) EVO_Flow ( new_name );
      flow_holder->object_change_tool_own ( (BaseSymbol *)flobee );
      EVO_SubFlow *xsub = establish_subflow ( ""); // 07-31-00 peh allowing addition of new flow
      subflow_holder->object_change_tool_own ( (BaseSymbol *)xsub );
      UpdateVerifyBinDisplay();

      XFlush(gcm->get_display());            // now flush that message out quickly
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we don't want the flow tool
                                                          // to do any further processing when this message is recieved
    }
}

void got_flow ( Widget , XtPointer ,
		XmSelectionBoxCallbackStruct *callback_data )   // in enVisionInit.cxx
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  char buffer[1024];
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  watch_cursor();
  //gcm->change_window_cursor( XtWindow(main_window), GCM_CURSOR_0 );  // 8-6-93 VG
  TR_DEBUG1 ( FLOW_TOOL, BIT_8, 0, "got_flow(%s)", string );
  establish_context ( string );
  set_motif_text ( objNameText, string );
  sprintf ( buffer, "Loaded Flow object %s", EV_NS(string) );  // 8-4-93 VG
  UpdateStatus ( buffer );
  reset_tool_cursor ();
  XtFree ( string );
  EVO_SubFlow * cur_obj = get_selected_subflow();
  if ( ViewState->GetValue() == PORT_FRAME) //SPR143463 LM 27.08.2013
  	spreadsheet->RefreshAll(cur_obj);
  else if ( ViewState->GetValue() == RESULTS_FRAME)
	resultsheet->RefreshAll(cur_obj);
  else if (ViewState->GetValue() == CALIBRATION_FRAME)
	calsheet->RefreshAll(cur_obj);
  else if (ViewState->GetValue() == SPEC_FRAME)
	specsheet->RefreshAll(cur_obj); //05-28-02 peh added to refresh the screen correctly.
  if (XtIsManaged(findTestGroupSubFlowSelectionBox))
  {
	  gFindTGSF.RefreshFindTestGroupSubFlow();   //SPR143462, tasatrya, 11/19/2013
  }
}


void load_subflow_into_tool()   // takes "current" subflow and loads it. 1-17-95 VG
{
  SharedMemory::lock shmLock;
  int slider_size = 0, page_size = 0, view = ViewState->GetValue();  // // find out what type of display is selected....
  EVO_SubFlow *cur_obj = get_selected_subflow();
  if (cur_obj) set_motif_text ( subflowNameText, cur_obj->GetDisplayName()?cur_obj->GetDisplayName():"" );
  else set_motif_text ( subflowNameText, "" );
  TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0, "load_subflow_into_tool()last = 0x%X, obj = 0x%X",
              lastSubflow, cur_obj );
  XtCallCallbacks ( calibrationSelectionBox, XmNmapCallback, NULL ); // 2-7-95 VG
  switch ( view )
    {
    case GRAPHICS_FRAME: /* graphics */
      load_subflow( PrivacyWrapper<EVO_SubFlow>(cur_obj) );
      break;
    case PORT_FRAME:  /* spread */   //SPR143463 LM 27.08.2013
	  // LTXtr06546 FlowTool makes a mistake to display SubFlow when changing View mode.
      // so we'll be adding :                                6-25-96 VG
      // it needs to get qualified so it only does it when the object changes...
      load_subflow( PrivacyWrapper<EVO_SubFlow>(cur_obj) );
      spreadsheet->RefreshAll(cur_obj);
      // spreadsheet->RefreshAll(PrivacyWrapper<EVO_SubFlow>(static_cast<EVO_SubFlow *>(cur_obj)));
      resultsheet->RefreshAll(cur_obj);
      spreadsheet->ScrollHorizontally(0);
      spreadsheet->ScrollVertically(0);
      break;
    case RESULTS_FRAME:  /* results */
	  // LTXtr06546 FlowTool makes a mistake to display SubFlow when changing View mode.
      // so we'll be adding :                                6-25-96 VG
      // it needs to get qualified so it only does it when the object changes...
      load_subflow( PrivacyWrapper<EVO_SubFlow>(cur_obj) );
      resultsheet->RefreshAll(cur_obj);
      resultsheet->ScrollHorizontally(0);
      resultsheet->ScrollVertically(0);
      break;
    case CALIBRATION_FRAME:  /* calibration */
	  // LTXtr06546 FlowTool makes a mistake to display SubFlow when changing View mode.
      // so we'll be adding :                                6-25-96 VG
      // it needs to get qualified so it only does it when the object changes...
      load_subflow( PrivacyWrapper<EVO_SubFlow>(cur_obj) );
      calsheet->RefreshAll(cur_obj);
      calsheet->ScrollHorizontally(0);
      calsheet->ScrollVertically(0);
      break;
    case SPEC_FRAME:  /* spec */
	  // LTXtr06546 FlowTool makes a mistake to display SubFlow when changing View mode.
      // so we'll be adding :                                6-25-96 VG
      // it needs to get qualified so it only does it when the object changes...
      load_subflow( PrivacyWrapper<EVO_SubFlow>(cur_obj) );
      specsheet->RefreshAll(cur_obj);
      specsheet->ScrollHorizontally(0);
      specsheet->ScrollVertically(0);
      break;
    }
  lastSubflow = cur_obj; // LTXtr06546
}

// load the top level flow
void load_new_flow ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( FLOW_TOOL, BIT_8, 0, "load_new_flow ( 0x%X )", basesymbol_ptr );
  BaseSymbol *current_obj = flow_holder->force_get_old_object();
  int load_sf = -1; // LTXun10843
  if ( current_obj )
    {
      TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0, "load_new_flow ( 0x%X ) current_new_flow = 0x%X",
		  basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )  // too much chatter about the same window!  -BB 2/2004
	                                  // put it back because it was causing bad windows without it. peh 06/04
          current_obj->UnRegister (); // unregister object
    }
  zap_subflow_stack();    // 2-21-95 VG
  validate_dialog->ClearContext();

  if ( basesymbol_ptr == NULL ) // no context, clear everything
    {
      TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0, "load_new_flow ( 0x%X ) current_obj = 0x%X, clearing context",
		  basesymbol_ptr, current_obj );
      current_obj = NULL;
      set_motif_text ( objNameText, NULL );
      map_subflow_list ( ( EVO_Flow *)current_obj );
      subflow_holder->object_change_comm_own ( (BaseSymbol *)NULL );
      UpdateVerifyBinDisplay();
      XFlush( gcm->get_display() );
    }
  else // new context
    {
      EVO_Flow *new_flow = ( EVO_Flow* )basesymbol_ptr;
      TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0,
		  "load_new_flow ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, new_flow );
      set_motif_text ( objNameText, new_flow->GetDisplayName() );
      new_flow->Register();  // register object   // too much chatter about the same window!  -BB 2/2004
                                          // put it back because it was causing bad windows without it. peh 06/04
      //diana - We are nuking the ExecBranchPolicy, I removed the API
      // The panel needs to be removed from the menu, for now comment this out
      //EVM_set_radio ( policyOption, (int)new_flow->GetExecBranchPolicy() );  // 1-30-95 VG
      map_subflow_list ( new_flow );
      // select, and attempt to load 1st entry point... please
      if ( parent_comm ) // check parent comm for subflow entrypoint, LTXun10843
	{
	  if ( parent_comm->get_uif1 () > -1 ) // got a real request
	    load_sf = parent_comm->get_uif1();
	  else load_sf = (int)EVOF_ON_START;
	  parent_comm->set_uif1 ( -1 ); // reset comm obj
	}
      else load_sf = (int)EVOF_ON_START;
      XmListSelectPos ( subflowList, load_sf + 1, False ); // select 1st entry
      subflow_holder->object_change_comm_own ( (BaseSymbol *) new_flow->GetEntryPoint ( (evo_flow_entry_point)load_sf  ) );
      UpdateVerifyBinDisplay();
      XFlush( gcm->get_display() );
    }
  TR_DEBUG0 ( FLOW_TOOL, BIT_8, 0, "exit load_new_flow()" );
}

EVO_SubFlow *establish_subflow ( const char *new_name )  // 8-6-93 VG, from pseq_motif
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( FLOW_TOOL, BIT_8, 0, "establish_subflow(%s)", new_name );
  EVO_SubFlow *flobee = NULL;
  const EVO_SharedSubFlow *sharbee = NULL;// 04-10-2012 MEM 142127

  if ( new_name == NULL ) // name dont exist
    {
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

      flobee = new(BASE_SHMINFO) EVO_SubFlow ();

      XFlush(gcm->get_display());            // now flush that message out quickly
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we don't want the flow tool
                                                          // to do any further processing when this message is recieved
      return ( flobee );
    }
  if ( flobee = (EVO_SubFlow*) TR_FindSymbol ( new_name, EV_SUBFLOW ) )
    return ( flobee );

  // 04-10-2012 MEM 142127
  if(sharbee = (const EVO_SharedSubFlow*) TR_FindDisplaySymbol( new_name, EV_SHARED_SUBFLOW))
  {
    return  sharbee->GetFirstSubFlow();
  }
  else // name dont exist
    {
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

      flobee = new(BASE_SHMINFO) EVO_SubFlow ( new_name );
      XFlush(gcm->get_display());            // now flush that message out quickly
       EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
       EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we don't want the flow tool
                                                           // to do any further processing when this message is recieved
      return ( flobee );
    }
}

void got_subflow ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data ) // 2-7-95 VG
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  watch_cursor();
  //gcm->change_window_cursor( XtWindow(main_window), GCM_CURSOR_0 );  // 8-6-93 VG
  EVO_SubFlow *xsub = establish_subflow ( string );
  subflow_holder->object_change_tool_own ( (BaseSymbol *)xsub );
  UpdateVerifyBinDisplay();
  reset_tool_cursor ();
  XtFree ( string );
  if (XtIsManaged(findTestGroupSubFlowSelectionBox))
  {
	  gFindTGSF.RefreshFindTestGroupSubFlow();   //SPR143462, tasatrya, 11/19/2013
  }
}

void assign_subflow ( Widget , XtPointer ,
		      XmSelectionBoxCallbackStruct *callback_data )   // in enVisionInit.cxx
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  watch_cursor();
  //gcm->change_window_cursor( XtWindow(main_window), GCM_CURSOR_0 );  // 8-6-93 VG
  EVO_SubFlow *subf = establish_subflow( string );
  //   set_motif_text ( objNameText, string );

  EVO_Flow *current_obj = (EVO_Flow *)flow_holder->force_get_object();
  if (current_obj)
    {
      evo_flow_entry_point ralph = ( evo_flow_entry_point )get_selected_entry_point();
      if ( ralph == EVOF_NOT_ENTRY_POINT )
	AlertStatus ( "Select a entrypoint before trying to assign a SubFlow." );
      else
	{
	  current_obj->PutEntryPoint ( subf, ralph );
	  map_subflow_list ( current_obj );

	  subflow_holder->object_change_comm_own ( (BaseSymbol *)subf );  // 2-19-95 VG
          UpdateVerifyBinDisplay();
	  //    load_new_subflow ( (BaseSymbol *)subf  );
	  //set_motif_text ( helpMessages,  "Assigned SubFlow to entry point" );  // 8-4-93 VG
	}
    }
  reset_tool_cursor ();
  XtFree ( string );
}

// this is the main entry point for loading a sub-flow
void load_new_subflow ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( FLOW_TOOL, BIT_8, 0, "load_new_subflow ( 0x%X )", basesymbol_ptr );
  BaseSymbol *current_obj = get_selected_subflow();

    if (stgcore::PrivacyWrappers::IsDisplayAccessAllowed(basesymbol_ptr))
    {
        if(current_obj)
        {
            EVO_SubFlow *old_new_subflow = ( EVO_SubFlow*) current_obj;
            if (basesymbol_ptr != current_obj)
            {
                put_sub_on_stack ( old_new_subflow );  // 2-18-95 VG
                TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0, "load_new_SubFlow ( 0x%X ) current_new_subflow = 0x%X", basesymbol_ptr, current_obj );
            }

            // too much chatter about the same window! -BB 2/2004
            // put it back because it was causing bad windows without it. peh 06/04
            if (current_obj->AmIRegistered())
            {
                current_obj->UnRegister (); // unregister object
                UnRegisterSubFlowTestGroups(old_new_subflow); // vsargsya 2014_03_13 SPR 152142
            }
        }

        set_selected_subflow ( (EVO_SubFlow*)basesymbol_ptr  );
        // set the scale value
        // if we have seen this one before, then use the value we saved, otherwise use the default

        setSubFlowScale ( (EVO_SubFlow *)basesymbol_ptr, getSubFlowScale((EVO_SubFlow *)basesymbol_ptr));
        testGroupsEnableExprTransCnt.clear(); // vsargsya 2014_03_13 SPR 152142

        if ( basesymbol_ptr == NULL ) // no context, clear everything
        {
            TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0, "load_new_SubFlow ( 0x%X ) current_obj = 0x%X, clearing context",
            basesymbol_ptr, current_obj );
            current_obj = NULL;
            set_motif_text ( subflowNameText, NULL );
            load_subflow_into_tool ();  // 1-10-95 VG
            XFlush( gcm->get_display() );
        }
        else // new context
        {
            EVO_SubFlow *new_subflow = ( EVO_SubFlow* )basesymbol_ptr;
            TR_DEBUG2 ( FLOW_TOOL, BIT_8, 0,
            "load_new_SubFlow ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, new_subflow );
            set_motif_text ( subflowNameText, new_subflow->GetDisplayName() );
            new_subflow->Register();  // register object  // too much chatter about the same window! -BB 2/2004
                                        // put it back because it was causing bad windows without it. peh 06/04
            RegisterSubFlowTestGroups(new_subflow, testGroupsEnableExprTransCnt); // vsargsya 2014_03_05 SPR 152142
            load_subflow_into_tool ();  // 1-10-95 VG
            XFlush( gcm->get_display() );
        }
    }
    else
    {
        std::string status = (basesymbol_ptr && basesymbol_ptr->GetDisplayName() ? basesymbol_ptr->GetDisplayName() : "");
        status += " SubFlow is set to private and is not accessible.";
        UpdateStatus(status.c_str());

    }
  TR_DEBUG0 ( FLOW_TOOL, BIT_8, 0, "exit load_new_subflow()" );
}

void subflow_menu_action ( Widget, XtPointer action, XtPointer )  // 1-4-94 VG
{
  std::intptr_t actionCast = reinterpret_cast<std::intptr_t>(action);
  switch (actionCast)
    {
    case 0: // Examine...
      {
	SharedMemory::lock shmLock;     // get semaphore
	EVO_Flow *current_obj = (EVO_Flow *)flow_holder->force_get_object();
	if (current_obj)
	  {
	    evo_flow_entry_point ralph = ( evo_flow_entry_point )get_selected_entry_point();
	    if ( ralph == EVOF_NOT_ENTRY_POINT )
	      AlertStatus ( "Select a entrypoint before trying to load a SubFlow." );
	    else
	      {
		subflow_holder->object_change_comm_own ( (BaseSymbol *) current_obj->GetEntryPoint ( ralph ) ); // 2-19-95 VG
                UpdateVerifyBinDisplay();
		//                    load_new_subflow ( (BaseSymbol *) current_obj->GetEntryPoint ( ralph ) );
		// set_motif_text ( helpMessages,  "Now youve gone and done it..." );
	      }
	  }
      }
    break;
    case 1: // Find...
      {
          if (!subflow_finder)
	      subflow_finder = utlCreateObjectFinder(main_window, gcm);
          subflow_finder->ShowFinder(EV_SUBFLOW, (XtCallbackProc)assign_subflow);
      }
    break;
    case 2: // Clone
      break;
    case 3: // Clear
      {
	SharedMemory::lock shmLock;     // get semaphore
	EVO_Flow *current_obj = (EVO_Flow *)flow_holder->force_get_object();
	if (current_obj)
	  {
	    evo_flow_entry_point ralph = ( evo_flow_entry_point )get_selected_entry_point();
	    if ( ralph == EVOF_NOT_ENTRY_POINT )
	      AlertStatus( "Select a entrypoint before trying to clear a SubFlow." );
	    else
	      {
		current_obj->PutEntryPoint ( NULL, ralph );
		map_subflow_list ( current_obj );
		// set_motif_text ( helpMessages,  "Cleared entry point" );  // 8-4-93 VG
	      }
	  }
      }
    break;
    case 4 : // delete
    default :
      break;
    }
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
////                                                                  ////
//// ######  ######    ###   #     # #######          #####   #####   ////
//// #     # #     #    #    ##    #    #            #     # #     #  ////
//// #     # #     #    #    # #   #    #            #       #        ////
//// ######  ######     #    #  #  #    #             #####   #####   ////
//// #       #   #      #    #   # #    #                  #       #  ////
//// #       #    #     #    #    ##    #            #     # #     #  ////
//// #       #     #   ###   #     #    #             #####   #####   ////
////                                                                  ////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define MIN_COL_WIDTH 4
#define MAX_COLUMNS 100
#define PAD_WIDTH 3
#define PER_CENT %

int column_widths [MAX_COLUMNS];  // for on the fly column sizing
int col0width = MIN_COL_WIDTH;
int display_expr = False;
char report_file[8024];
const char *no_input_string = "...";
const char *xstring = NULL;
char PerCent = '%';
FILE *fp = stderr; // 3-1-95 VG

void process_column_width ( int column, int new_value )
{
  if ( column == -1 )
    {
      if ( new_value > col0width )
	col0width = new_value;
    }
  else
    {
      if ( new_value > column_widths[column ] )
	column_widths[column] = new_value;
    }
}

char *get_control_string ( int column )
{
  static char buffer_cx[40];
  if ( column == -1 ) sprintf ( buffer_cx, "%c-%ds", PerCent, col0width + PAD_WIDTH );
  else sprintf ( buffer_cx, "%c-%ds", PerCent, column_widths[column] + PAD_WIDTH );
  return ( (char*)buffer_cx );
}

void generate_report( const char *filename )
{
  SharedMemory::lock shmLock;
  char buffer[1024];
  watch_cursor();  // change_cursor_all ( XC_watch );
  UpdateStatus( "Saving spreadsheet file." );
  if ( ViewState->GetValue() == PORT_FRAME ) {  //SPR143463 LM 27.08.2013
	display_expr = spreadsheet->getExprDisplay();
  }
  else if ( ViewState->GetValue() == RESULTS_FRAME ) {
	display_expr = resultsheet->getExprDisplay();
  }
  else if ( ViewState->GetValue() == CALIBRATION_FRAME )
	display_expr = calsheet->getExprDisplay();
  else if ( ViewState->GetValue() == SPEC_FRAME )
	display_expr = specsheet->getExprDisplay();

  if ( filename ) // in a file or not ?
    {
      if ( filename[0] == '\0' )  fp = stderr;
      else
        {
	  fp = fopen ( filename, "w" );
	  if ( fp == NULL )
            {
	      fp = stderr;
	      sprintf ( buffer, "Cant open file `%s` for output, writing to xterm\n", EV_NS(filename ));
	      AlertStatus (buffer);
            }
        }
    }
  else fp = stderr;

  if ( ViewState->GetValue() == PORT_FRAME) {  //SPR143463 LM 27.08.2013
	if ( spreadsheet )
	{
	  // header info
	  fprintf ( fp, "FlowTool SpreadSheet Report \n" );
	  fprintf ( fp, "Test Program : %s\n", EV_NS(EV_CURTP->GetProgName() ));
	  fprintf ( fp, "Location     : %s\n", EV_NS(EV_CURTP->GetDir() ));
	  EVO_Flow *xflow = get_selected_flow();  // 1-11-95 VG
	  if ( xflow )
	    fprintf ( fp, "Flow         : %s\n", EV_NS(xflow->GetDisplayName() ));
	  time_t the_time = time(NULL);
	  tm t;
          struct tm *clock= localtime_r (&the_time, &t);
          char acb[32];
          char *atm = asctime_r( clock, acb );
	  fprintf ( fp, "Date : %s", EV_NS(atm ));
	  fprintf ( fp, "\n" );

	  // decode setup state, determine output format
	  int row = 0, nrows = spreadsheet->GetNumOfDisplayRows();
	  int ncols = spreadsheet->GetNumOfDisplayCols();
	  int col_count = 0, ilen = 0;

	  for ( col_count = 0; col_count<MAX_COLUMNS;  col_count++ )  // init col widths
	    column_widths[col_count] = MIN_COL_WIDTH;


	  // scan 1, collect, maintain max col widths for all rows.
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols; col_count++ )  // init col widths
	    {
	    	xstring = spreadsheet->get_string( row, col_count, spreadsheet->getExprDisplay() );  // get string lenght or synthesize it.
		if ( xstring ) ilen = strlen ( xstring );
		else ilen = MIN_COL_WIDTH;
		process_column_width ( col_count, ilen );
	    }
	  }

	  // scan 2 - dump the strings
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols;  col_count++ )  // init col widths
	    {
	  	xstring = spreadsheet->get_string( row, col_count, spreadsheet->getExprDisplay() );  // get string lenght or synthesize it.
		if ( xstring == NULL ) xstring = no_input_string;
		fprintf ( fp, get_control_string ( col_count ), xstring );
	    }
	    fprintf ( fp, "\n" );
	  }
	}
  }
  else if ( ViewState->GetValue() == RESULTS_FRAME ) {
    	if ( resultsheet )
	{
	  // header info
	  fprintf ( fp, "FlowTool SpreadSheet Report \n" );
	  fprintf ( fp, "Test Program : %s\n", EV_NS(EV_CURTP->GetProgName() ));
	  fprintf ( fp, "Location     : %s\n", EV_NS(EV_CURTP->GetDir() ));
	  EVO_Flow *xflow = get_selected_flow();  // 1-11-95 VG
	  if ( xflow )
	    fprintf ( fp, "Flow         : %s\n", EV_NS(xflow->GetDisplayName() ));
	  time_t the_time = time(NULL);
	  tm t;
          struct tm *clock= localtime_r (&the_time, &t);
          char acb[32];
          char *atm = asctime_r( clock, acb );
	  fprintf ( fp, "Date : %s", EV_NS(atm ));
	  fprintf ( fp, "\n" );

	  // decode setup state, determine output format
	  int row = 0, nrows = resultsheet->GetNumOfDisplayRows();
	  int ncols = resultsheet->GetNumOfDisplayCols();
	  int col_count = 0, ilen = 0;

	  for ( col_count = 0; col_count<MAX_COLUMNS;  col_count++ )  // init col widths
		column_widths[col_count] = MIN_COL_WIDTH;


	  // scan 1, collect, maintain max col widths for all rows.
	  for ( row = -1; row < nrows; row++ )
	  {
	    	for ( col_count = -1; col_count < ncols; col_count++ )  // init col widths
		{
		  xstring = resultsheet->get_string( row, col_count, resultsheet->getExprDisplay() );  // get string lenght or synthesize it.
		  if ( xstring ) ilen = strlen ( xstring );
		  else ilen = MIN_COL_WIDTH;
		  process_column_width ( col_count, ilen );
		}
	  }

	  // scan 2 - dump the strings
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols;  col_count++ )  // init col widths
	    {
	  	xstring = resultsheet->get_string( row, col_count, resultsheet->getExprDisplay() );  // get string lenght or synthesize it.
		if ( xstring == NULL ) xstring = no_input_string;
		fprintf ( fp, get_control_string ( col_count ), xstring );
	    }
	    fprintf ( fp, "\n" );
	  }
	}
  }
  else if ( ViewState->GetValue() == CALIBRATION_FRAME	 )
  {
	if ( calsheet )
	{
	  // header info
	  fprintf ( fp, "FlowTool SpreadSheet Report \n" );
	  fprintf ( fp, "Test Program : %s\n", EV_NS(EV_CURTP->GetProgName() ));
	  fprintf ( fp, "Location     : %s\n", EV_NS(EV_CURTP->GetDir() ));
	  EVO_Flow *xflow = get_selected_flow();  // 1-11-95 VG
	  if ( xflow )
	    fprintf ( fp, "Flow         : %s\n", EV_NS(xflow->GetDisplayName() ));
	  time_t the_time = time(NULL);
	  tm t;
          struct tm *clock= localtime_r (&the_time, &t);
          char acb[32];
          char *atm = asctime_r( clock, acb );
	  fprintf ( fp, "Date : %s", EV_NS(atm ));
	  fprintf ( fp, "\n" );

	  // decode setup state, determine output format
	  int row = 0, nrows = calsheet->GetNumOfDisplayRows();
	  int ncols = calsheet->GetNumOfDisplayCols();
	  int col_count = 0, ilen = 0;

	  for ( col_count = 0; col_count<MAX_COLUMNS;  col_count++ )  // init col widths
	    column_widths[col_count] = MIN_COL_WIDTH;


	  // scan 1, collect, maintain max col widths for all rows.
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols; col_count++ )  // init col widths
	    {
	  	xstring = calsheet->get_string( row, col_count, calsheet->getExprDisplay() );  // get string lenght or synthesize it.
		if ( xstring ) ilen = strlen ( xstring );
		else ilen = MIN_COL_WIDTH;
		process_column_width ( col_count, ilen );
	    }
	  }

	  // scan 2 - dump the strings
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols;  col_count++ )  // init col widths
	    {
	        xstring = calsheet->get_string( row, col_count, calsheet->getExprDisplay() );  // get string lenght or synthesize it.
		if ( xstring == NULL ) xstring = no_input_string;
		fprintf ( fp, get_control_string ( col_count ), xstring );
	    }
	    fprintf ( fp, "\n" );
	  }
	}
  }
  else
  {
	if ( specsheet )
	{
	  // header info
	  fprintf ( fp, "FlowTool SpreadSheet Report \n" );
	  fprintf ( fp, "Test Program : %s\n", EV_NS(EV_CURTP->GetProgName() ));
	  fprintf ( fp, "Location     : %s\n", EV_NS(EV_CURTP->GetDir() ));
	  EVO_Flow *xflow = get_selected_flow();  // 1-11-95 VG
	  if ( xflow )
	    fprintf ( fp, "Flow         : %s\n", EV_NS(xflow->GetDisplayName() ));
	  time_t the_time = time(NULL);
	  tm t;
      	  struct tm *clock= localtime_r (&the_time, &t);
          char acb[32];
          char *atm = asctime_r( clock, acb );
	  fprintf ( fp, "Date : %s", EV_NS(atm ));
	  fprintf ( fp, "\n" );

	  // decode setup state, determine output format
	  int row = 0, nrows = specsheet->GetNumOfDisplayRows();
	  int ncols = specsheet->GetNumOfDisplayCols();
	  int col_count = 0, ilen = 0;

	  for ( col_count = 0; col_count<MAX_COLUMNS;  col_count++ )  // init col widths
	    column_widths[col_count] = MIN_COL_WIDTH;


	  // scan 1, collect, maintain max col widths for all rows.
	  for ( row = -1; row < nrows; row++ )
	  {
	    for ( col_count = -1; col_count < ncols; col_count++ )  // init col widths
	    {
	      xstring = specsheet->get_string( row, col_count, specsheet->getExprDisplay() );  // get string lenght or synthesize it.
	      if ( xstring ) ilen = strlen ( xstring );
	      else ilen = MIN_COL_WIDTH;
	      process_column_width ( col_count, ilen );
	    }
	  }

	 // scan 2 - dump the strings
	 for ( row = -1; row < nrows; row++ )
	 {
	   for ( col_count = -1; col_count < ncols;  col_count++ )  // init col widths
	   {
	     xstring = specsheet->get_string( row, col_count, specsheet->getExprDisplay() );  // get string lenght or synthesize it.
	     if ( xstring == NULL ) xstring = no_input_string;
	     fprintf ( fp, get_control_string ( col_count ), xstring );
	   }
	   fprintf ( fp, "\n" );
	 }
       }
  }
  if ( fp != stderr ) fclose ( fp );
  reset_tool_cursor ();
  //set_motif_text( helpMessages, "Done saving spreadsheet file." );
}


void setGraphScale(float scale)
{
  //int width, height;  // change drawing area size also !!! 1-5-94 VG
  BaseSymbol *current_obj = subflow_holder->get_object();
  EVO_SubFlow *old_new_subflow = ( EVO_SubFlow*) current_obj;

  setSubFlowScale( old_new_subflow, scale);
  //XmScaleGetValue ( workspacesizexScale, &width );
  //XmScaleGetValue ( workspacesizeyScale, &height );
  //int nwidth = (int ) ( width * scale );
  //int nheight= (int ) ( height * scale );
  //XtVaSetValues ( graphicsDrawingArea, XmNwidth, nwidth, XmNheight, nheight, NULL );
}


// ---------------------------
//  scale management routines  11/96 -BB
// ---------------------------
struct fScale {
  EVO_SubFlow *subflow_ptr;
  double subflow_scale;
  std::shared_ptr<baseCanvas> subflow_canvas;
  int xpos, ypos;
  IndexTable  *indexToNodeMap;
  int indexToNodeMapSize;
  struct fScale *next;
};

static struct fScale *subFlowScaleList;

void clear_scale_canvas( std::shared_ptr<baseCanvas> canvas_out ) // LTXsj22436, 10-23-98 VG
{
  struct fScale *fp_local = subFlowScaleList;   // blind this list to deleted subf
  while( fp_local )
    {
      if(fp_local->subflow_canvas == canvas_out)
	{
	  fp_local->subflow_canvas = NULL;
	  fp_local->subflow_ptr = NULL;
	}
      fp_local = fp_local->next;
    }
}

// get the scale value for a flow
double getSubFlowScale( EVO_SubFlow *sflow )
{
  struct fScale *fp_local = subFlowScaleList;

  while( fp_local )
    {
      if( fp_local->subflow_ptr == sflow )
	{
	  if ( fp_local->subflow_canvas ) return fp_local->subflow_canvas->currentScale();
	  else return( fp_local->subflow_scale );
	}
      fp_local = fp_local->next;
    }
  return ScaleSize->GetValue();
}


// set the scale and pos of a sub flow
// also set the current canvas
void setSubFlowScale( EVO_SubFlow *sflow, double scale )
{
  struct fScale *fp_local = subFlowScaleList;
  struct fScale *tp = subFlowScaleList;
  Widget horz_sb, vert_sb;
  int xpos = 0, ypos = 0;

  XtVaGetValues ( mainGraphicsWindow, XmNhorizontalScrollBar, &horz_sb, XmNverticalScrollBar, &vert_sb, NULL );
  XtVaGetValues ( horz_sb, XmNvalue, &xpos, NULL );
  XtVaGetValues ( vert_sb, XmNvalue, &ypos, NULL );

  graphicsObj->canvas()->clearCanvas();

  while( fp_local )
    {
      if( fp_local->subflow_ptr == sflow )
	{
	  if( fp_local->subflow_scale != scale )
	    {
	      fp_local->subflow_scale = scale;
	    }
	   graphicsObj->canvas( fp_local->subflow_canvas); // use cached canvas
	  if ( fp_local->subflow_canvas ) // uncache canvas 5-30-01 VG
	    {
	      fp_local->subflow_canvas.reset();
	      // < canvas amnesia? canvas amnesia?canvas amnesia?canvas amnesia?
	    }
	  graphicsObj->canvas( NULL );
	  graphicsObj->indexTable(sflow, fp_local->indexToNodeMap, fp_local->indexToNodeMapSize);
	  graphicsObj->setScaleSize(scale);
	  if(( fp_local->xpos != xpos ) || ( fp_local->ypos != ypos ))
	    {
	      pan_to( fp_local->xpos, fp_local->ypos );
	    }

	  return;  // found it, get out
	}
      tp = fp_local;
      fp_local = fp_local -> next;
    }
  fp_local = new fScale;
  fp_local -> subflow_scale = scale;
  fp_local -> subflow_ptr = sflow;
  fp_local -> next = NULL;
  fp_local -> xpos = 0;
  fp_local -> ypos = 0;
  fp_local -> indexToNodeMap = 0;
  fp_local->subflow_canvas = graphicsObj->canvas(NULL);
  graphicsObj->indexTable(sflow,fp_local->indexToNodeMap, fp_local->indexToNodeMapSize);
  if( tp ) tp->next = fp_local;
  else subFlowScaleList = fp_local;
  graphicsObj->setScaleSize(scale);
  graphicsObj->canvas()->paintCanvas();
  if ( xpos || ypos ) pan_to ( 0, 0 );

}

// record scrollbar positions
void saveSubFlowPos( EVO_SubFlow *sflow )
{
  int xpos = 0, ypos = 0;
  Widget horz_sb, vert_sb;

  XtVaGetValues ( mainGraphicsWindow, XmNhorizontalScrollBar, &horz_sb, XmNverticalScrollBar, &vert_sb, NULL );
  XtVaGetValues ( horz_sb, XmNvalue, &xpos, NULL );
  XtVaGetValues ( vert_sb, XmNvalue, &ypos, NULL );

  struct fScale *fp_local = subFlowScaleList;

  while( fp_local )
    {
      if( fp_local->subflow_ptr == sflow )
	{
	  fp_local->xpos = xpos;
	  fp_local->ypos = ypos;
	  return;
	}
      fp_local = fp_local -> next;
    }
}

// vsargsya 2014_03_05 SPR 152142
void RegisterSubFlowTestGroups(EVO_SubFlow* subflow, std::map< EVO_FlowNode*, TransCounter64>& testGroupsEnableExprTransCnt)
{
	if ( subflow )
	{
		SharedMemory::lock shmLock;

		const EVO_FlowNodeArray* fred = subflow->GetFlowNodeArray();
		if ( fred )
		{
			int node_count = fred->GetSize();

			for ( int fn = 0; fn < node_count;  fn++ )
			{
				EVO_FlowNode *holder_fn = subflow->GetFlowNode(fn);
				if ( holder_fn )
				{
					EVO_SharedFlowNode* shflonode = holder_fn->GetSharedFlowNode();
					if ( shflonode )
					{
						BaseSymbol *object = shflonode->GetExecuteObj();
						if ( object )
						{
							ev_type xtype = object->GetType();
							if ( EVT_IS_TEST(xtype) )
							{
								if ( !shflonode->AmIRegistered())
								{
									shflonode->Register();
									const Expr& exp = holder_fn->GetEnableExpr();
									testGroupsEnableExprTransCnt[holder_fn] = exp.GetTransactionCount();
								}
								if ( !object->AmIRegistered())
									object->Register();
							}
						}
					}
				}
			}
		}
	}
}

// vsargsya 2014_03_05 SPR 152142
void UnRegisterSubFlowTestGroups(EVO_SubFlow* subflow)
{
	if ( subflow )
	{
		SharedMemory::lock shmLock;

		const EVO_FlowNodeArray* fred = subflow->GetFlowNodeArray();
		if ( fred )
		{
			int node_count = fred->GetSize();

			for ( int fn = 0; fn < node_count;  fn++ )
			{
				EVO_FlowNode *holder_fn = subflow->GetFlowNode(fn);
				if ( holder_fn )
				{
					EVO_SharedFlowNode* shflonode = holder_fn->GetSharedFlowNode();
					if ( shflonode )
					{
						BaseSymbol *object = shflonode->GetExecuteObj();
						if ( object )
						{
							ev_type xtype = object->GetType();
							if ( EVT_IS_TEST(xtype) )
							{
								if ( shflonode->AmIRegistered())
									shflonode->UnRegister();

								if ( object->AmIRegistered())
									object->UnRegister();
							}
						}
					}
				}
			}
		}
	}
}

