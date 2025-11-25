////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// build complex application area 12-12-92

#include "tool_globals.hxx"

void test_prog_map ( Widget, XtPointer, XmAnyCallbackStruct * );
void test_prog_ok ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void find_prog_path( Widget pushbutton, XtPointer client_data, XmPushButtonCallbackStruct *call_data );
void set_message_text ( Widget, const char* );
void set_watch_cursor();
void reset_tool_cursor ();
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

extern obj_frame *lowerArea;

static int what_type = 0;
static ev_type local_type = EV_NOTHING;
static int init_obj_types = 0;
int ev_want[100]; 
BaseSymbol *obj_list[32000];
BaseSymbol *want_list[32000];


int valid_evtype ( ev_type which ) // clean the mother!
{
  switch ( which )
    {
    case EV_LOADBOARD:                       /* Loadboard object */
    case EV_PIN_GROUP:                       /* PinGroup object */
    case EV_LEVELS:                          /* Levels object */
    case EV_PATTERN_GROUP:                   /* PatternGroup */
    case EV_SPEC:                            /* Spec object */
    case EV_FLOW:                            /* Flow object */
    case EV_PARAM:                           /* Param object */
    case EV_PIN_TYPE:                        /* PinType object */
    case EV_TEST_OPTIONS:
    case EV_PLOT:                            /* EVO_Plot object */
    case EV_MASK:                            /* EVO_Mask object */
    case EV_ETEST:                           /* EVO_ETest object */
    case EV_CTEST:                           /* EVO_CTest object */
    case EV_TRIGGER:                         /* Trigger object */
    case EV_PIN:                             /* EVO_Pin object */
    case EV_ICON:
    case EV_LOG:
    case EV_MSD_OBJ:			     /* EVO_MSD object */
    case EV_TEST_PROG:                       /* TestProg object */
    case EV_AXIS:                            /* EVO_Axis object */
    case EV_WFCAPTURE:                       /* EVO_WFCapture object */
    case EV_HARDWARE:                        /* EVO_Hardware object */
    case EV_SEARCH:                          /* EVO_Search object */
    case EV_TI_PATTERN:                      /* ev_type for the pattern object (D1/Q1).  */
    case EV_PATTERN_LV:                      /* pattern load variation */
    case EV_WAVEFORM_TABLE:                  /* EVO_WFTable object */
    case EV_MICRO_FLOW:                      /* EVO_MicroFlow object */ 
    case EV_SIGNAL_HEADER:                   /* EVO_SignalHeader class */
    case EV_WFC_TABLE:                       /* EVO_WFTable for WFCapture */
    case EV_EXTINTF:                         /* EVO_ExtIntf object */
    case EV_WAFER_DESCRIPTOR:                /* EVO_WaferDescriptor */
    case EV_NEW_FLOW:         /* ev_type for the redesign flow object */
    case EV_SUBFLOW:          /* ev_type for the subflow object */
    case EV_SHARED_SUBFLOW:   /* ev_type for the shared subflow object */
    case EV_FLOWNODE:         /* ev_type for the flownode object */
    case EV_SHARED_FLOWNODE:  /* ev_type for the shared flownode object */
    case EV_BIN:              /* ev_type for the bin object */
    case EV_PIN_STATE:                       /* EVO_PinState object */
    case EV_BIN_MAP:                         /* EVO_BinMap object */
    case EV_SUSPEND:                         /* EVO_Suspend object */
    case EV_MARGIN:       /* EVO_Margin object */
    case EV_EXPR_CONTEXT: /* EVO_ExprContext object */
    case EV_CALIBRATION:
    case EV_MEMORY_DESCRIPTOR:
    case EV_MEMORY_BITMAP:
    case EV_CONNECTION_SETUP:
    case EV_EXPR_OBJECT:                     /* EVO_ExprObject object JT 12-03-98 */
    case EV_EXTERNAL_REF:    /* EVO_ExternalRef object RT 05-03-00 */
      return True; 
    case EV_RESERVED_WORD:                   /* EVO_SymbolTable reserved word */
    case EV_MID_USER_FUNC:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    case EV_NULL_SYMBOL:             
    case EV_MID_TEST_METHOD:
      return False;  ///////////////// system objects
    case EV_NOTHING :
    case EV_BEGIN_TYPES:
    case EV_END_TYPES:
    case EV_END_VALUES : 
      return False;  /////////////// obselete object types.
    default : return True;  // new types are assumed to be non-obsolete...
    }
  return True; // new types are assumed to be non-obsolete...
}

int is_system_evtype ( ev_type which ) // clean the mother!
{
  switch ( which )
    {
    case EV_RESERVED_WORD:                   /* EVO_SymbolTable reserved word */
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    case EV_NULL_SYMBOL:             
      return True;
    default : return False;  // new types are assumed to be non-obsolete...
    }
  return False;  
}

void fix_system_objects( int do_sys ) 
{
  int etype = 0; 
  XmString mess = NULL;
  for ( etype = (int)EV_BEGIN_TYPES; etype < (int)EV_END_TYPES; etype++ )
    {
      if ( is_system_evtype( (ev_type)etype ) ) //found one
	{
	  mess = XmStringCreateSimple ( (char*)ev_GetTypeStr((ev_type) etype ) );
	  if ( do_sys ) // add in the system objects to the list
	    {
	      if ( !XmListItemExists( typeList, mess) )// if its not in the list add it.
		XmListAddItem ( typeList, mess, 0 );
	    }
	  else
	    {
	      if ( XmListItemExists( typeList, mess) )// if its not in the list add it.
		XmListDeleteItem ( typeList, mess );
	    }
	  XmStringFree ( mess );
	}
    }
}

void fill_filter_list( int sel_all )
{
  int num = 0, etype = 0; 
  char_list_xt *Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );   // create str container
  for ( etype = (int)EV_BEGIN_TYPES; etype < (int)EV_END_TYPES; etype++ )
    {
      if ( valid_evtype ( (ev_type) etype ) )
	{
	  Items->set_entry ( num, ev_GetTypeStr((ev_type) etype ) );
	  num++;
	}
    }
  Items->sort_list();
  XmListAddItems ( typeList, Items->create_string_table(), num, 0 );        // send it to list widget
  delete Items; // destroy transport data structures

  if ( sel_all )
    {
      for ( etype = 1; etype <= num; etype++ )
	XmListSelectPos ( typeList, etype, False ); // select all of the entries too.
    }
}

void wanted_to_ev_type () // 9-28-00 VG
{
  int ii = 0, eevv = 0;
  for ( ii=0; ii<100; ii++ ) ev_want[ii] = EV_NOTHING; //fix list
  
  int row = 0, count = 0, number = 0;
  int *selected = NULL;
  char *text = NULL;
  XmString *strlist = NULL;
  
  XtVaGetValues( typeList, XmNitemCount, &count, XmNitems, &strlist, NULL );
  if ( XmListGetSelectedPos ( typeList, &selected, &number ) )   
    {
      for ( row = 0; row<number; row ++ )
	{
	  if (XmStringGetLtoR( strlist[ selected[row]-1 ], XmSTRING_DEFAULT_CHARSET, &text))
	    {
	      ev_want[eevv] = ev_GetType((const char *)text );
	      XtFree (text);
	      text = NULL;
	      eevv++;
	    }
	}
    }
  if ( selected ) XtFree ((char*)selected);
}

void load_list () // 9-2-93 VG
{
    SharedMemory::lock shmLock;
    Dimension width = 0, height = 0;
    int size = EV_NumOfTestProgs();
    int NumObjects = 0, numx = 0, nn = 0, mm = 0;
    char string[132];
    set_watch_cursor();
    
    set_message_text ( obj_name_text, EV_CURTP->GetProgName () );  // 7-29-93 VG
    set_message_text ( test_path_text, EV_CURTP->GetDir () ); 
    set_message_text ( defaultpathnameTextField, GetAIODefaultPath() );
    set_message_text ( defaultfilenameTextField, GetAIODefaultFile() );
    Boolean anon = XmToggleButtonGetState ( anon_toggle );
    
    wanted_to_ev_type();
    
    int mode = EVM_get_option ( viewOptionMenu );
    if ( mode == 0 )
      {
	lowerArea->eva_order();
      }
    else if ( mode == 1 )
      {
	char *filter = XmTextGetString ( filterText );
	ev_type ev_loco = EV_NOTHING, ntype = EV_NOTHING;	
	for ( int num = 0; num<32000; num++ )
	  {
	    obj_list[num] = NULL;  // zip list 7-29-93 VG
	    want_list[num] = NULL;
	  }

	NumObjects = EV_GetObjectPtrList( obj_list, 32000, ev_loco, filter, (boolean)anon  );
	
	for ( nn=0; nn<	NumObjects; nn++ ) // post filter object types, 9-28-00 VG
	  {
	    mm=0; 
	    ntype = obj_list[nn]->GetType();
	    while ( ev_want[mm] != EV_NOTHING )
	      {
		if ( ntype == ev_want[mm] )
		  {
		    want_list[numx] = obj_list[nn];
		    numx++;
		    break;
		  }
		mm++;
	      }
	  }
	
	lowerArea->seed_list(  want_list, numx );
	sprintf ( string,"Matched %d items",numx );
	UpdateStatus( string);
	if( filter ) XtFree( filter );
      }
    reset_tool_cursor ();
}

BaseSymbol *lookup_eref_file ( const char *filename ) 
{
  SharedMemory::lock shmLock;
  EVO_ExternalRef *erf = NULL;
  int num = TR_GetNumOfNames( EV_EXTERNAL_REF, NULL, NULL, TRUE );
  if( num > 0 )
    {
      BaseSymbol** list = new BaseSymbol*[ num ];
      memset( list, 0, sizeof( BaseSymbol* ) * num );
      int total = EV_GetObjectPtrList( list, num, EV_EXTERNAL_REF, NULL, TRUE );
      for( int ii = 0; ii < total; ii++ )
	{
	  erf = ( EVO_ExternalRef* )list[ii];
	  if ( strcmp (  filename, EV_NS( erf->get_saved_file(0) ) ) == 0 )
	    {
	      delete [] list;
	      return erf;
	    }
	}
      delete [] list;
    }
  return NULL;
}


#ifndef SYMTAB_HXX
#endif

#ifndef WAVEFORMTABLE_HXX
#endif

#ifndef AXIS_HXX
#include <Axis.hxx>
#endif

/// including Plot.hxx yields this :
//"/vobs/src/include/EVO_Coord.hxx", line 118: Error: No direct declarator preceding "(".
//"/vobs/src/include/EVO_Coord.hxx", line 118: Error: Use ";" to terminate declarations.
//"/vobs/src/include/EVO_Coord.hxx", line 119: Error: Use ";" to terminate declarations.
//"/vobs/src/include/EVO_Coord.hxx", line 119: Error: No direct declarator preceding "(".
//"/vobs/src/include/EVO_Coord.hxx", line 119: Error: Use ";" to terminate declarations.
// #ifndef PLOT_HXX
// #include <Plot.hxx>
// #endif

// #ifndef EVO_MARGIN_HXX   
// #include <EVO_Margin.hxx>
// #endif

#ifndef BIN_HXX
#endif
#ifndef DEVICE_HXX
#endif
#ifndef NEW_FLOW_HXX
#endif
#ifndef HARDWARE_HXX
#include <HWT_Support.hxx> 
#endif
#ifndef LEVELS_HXX
#include <Levels.hxx>
#endif
#ifndef LOG_OBJECT_HXX
#include "Log.hxx"
#endif
#ifndef MEMORY_DESCRIPTOR_HXX
#endif
#ifndef WAFER_DESCRIPTOR_HXX
#include <WaferDescriptor.hxx>
#endif
#ifndef PIN_STATE_HXX
#include <PinState.hxx>
#endif
#ifndef EVO_TRIGGER_HXX
#endif
#ifndef MEMORY_BITMAP_HXX
#include <MemoryBitMap.hxx>
#endif
#ifndef EVO_MSD_HXX
#include  <EVO_Msd.hxx> 
#endif
#ifndef WFCAPTURE_HXX
#include  <WFCapture.hxx>     
#endif
#ifndef EVO_EXPRCONTEXT_HXX
#include <EVO_ExprContext.hxx>
#endif
#ifndef EVO_EXTINTF_HXX
#include <EVO_ExtIntf.hxx>
#endif
#ifndef SUSPEND_STATE_HXX
#include <SuspendState.hxx>
#endif
#ifndef PATTERNGROUP_HXX
#include <PatternGroup.hxx>
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
#ifndef EVO_GDT_HXX
#include <EVO_GDT.hxx>
#endif



int dump_symbol_safe (BaseSymbol *nunu) // in callbacks.cxx
{
  if ( nunu == NULL ) return False;
   SharedMemory::lock shmLock;
  
  switch ( nunu->GetType() )
    {
    case EV_AXIS:
      {
	EVO_Axis *ax = (EVO_Axis*)nunu;
	ax->Destruct();
	ax = NULL;
	return True;
      }
    case EV_BIN:
      {
	EVO_Bin *bn = (EVO_Bin*)nunu;
	bn->Destruct();
	bn = NULL;
	return True;
      }
    case EV_BIN_MAP:
      {
	EVO_BinMap* bm = ( EVO_BinMap*)nunu;
	bm->Destruct ();
	bm = NULL;
	return True;
      }

    case EV_CALIBRATION:
      {
	EVO_Calibration *ca = (EVO_Calibration * )nunu;
	ca->Destruct ();
	ca = NULL;
	return True;
      }
    case EV_CONNECTION_SETUP:
      {
	EVO_SetupConnection *cs = (EVO_SetupConnection*)nunu;
	cs->Destruct();
	cs = NULL;
	return True;
      }
    case EV_EXPR_CONTEXT:
      {
	EVO_ExprContext *ec = (EVO_ExprContext *)nunu;
	ec->Destruct();
	ec = NULL;
	return True;
      }  
    case EV_EXTERNAL_REF:
      {
	EVO_ExternalRef *ref = ( EVO_ExternalRef *)nunu;
	ref->Destruct();
	ref = NULL;
	return True;
      }
    case EV_EXTINTF:
      {
	EVO_ExtIntf *ef = (EVO_ExtIntf*)nunu; 
	ef->Destruct();
	ef = NULL;
	return True;
      }
    case EV_FLOW:
      {
	EVO_Flow *ff = (EVO_Flow*)nunu;
	ff->Destruct();
	ff = NULL;
	return True;
      }
    case EV_FLOWNODE:
      {
	EVO_FlowNode *fn = (EVO_FlowNode*)nunu;
	fn->Destruct();
	fn = NULL;
	return True;
      }
    case EV_HARDWARE:
      {
	EVO_Hardware *hw2 = (EVO_Hardware *)nunu;
	hw2->Destruct();
	hw2 = NULL;
	return True;
      }
    case EV_LEVELS:
      {
	Levels  *lev = (Levels *)nunu;
	lev->Destruct();
	lev = NULL;
	return True;
      }
    case EV_LOADBOARD:
      {
	Loadboard *ab = (Loadboard*)nunu;
	ab->Destruct();
	ab = NULL;
	return True;
      }
    case EV_LOG:
      {
	EVO_Log *log = ( EVO_Log*)nunu;
	log->Destruct();
	log = NULL;
	return True;
      }
    case EV_MARGIN:
//       {
// 	EVO_Margin *ma = ( EVO_Margin *)nunu;
// 	ma->Destruct();
// 	ma = NULL;
// 	return True;
//       }
    case EV_MASK:
      {
	EVO_Mask *ms = (EVO_Mask *)nunu;
	ms->Destruct();
	ms = NULL;
	return True;
      }
    case EV_MEMORY_BITMAP:
      {
	EV_BitMapContainer *bm =  (EV_BitMapContainer *)nunu;
	bm->Destruct();
	bm = NULL;
	return True;
      }
    case EV_MEMORY_DESCRIPTOR:
      {
	EV_MemoryDescriptor *mem = (EV_MemoryDescriptor *)nunu; // a pointer to the top object
	mem->Destruct();
	mem = NULL;
	return True;
      }
    case EV_NEW_FLOW:
      {
	EVO_Flow* ff = (EVO_Flow*)nunu;
	ff->Destruct();
	ff = NULL;
	return True;
      }
    case EV_PARAM:
      {
	EVO_Parameter *param = (EVO_Parameter *)nunu;
	EVO_Spec* spx = param->GetParentSpec(); // find its spec... 
	if (spx)
	  {
	    int px = spx->FindParameterIndex( param );
	    spx->RemoveParameter(px);
	    return True;
	  }
	return False;
      }
    case EV_PATTERN_GROUP:
      {
	EVP_PatternGroup *ptg = (EVP_PatternGroup *)nunu;
 	ptg->Destruct();
 	ptg = NULL;
 	return True;
      }
    case EV_PATTERN_LV:
      {
	PatternLV *plv = (PatternLV *)nunu;
 	plv->Destruct();
 	plv = NULL;
 	return True;
      }
    case EV_MSD_OBJ:
      {
	EVO_MSD *msd = (EVO_MSD *)nunu;
 	msd->Destruct();
 	msd = NULL;
 	return True;
      }
    case EV_PIN:
      {
	EVO_Pin *pp = (EVO_Pin*) nunu;
	pp->Destruct();
	pp = NULL;
	return True;
      }
    case EV_PIN_GROUP:
      {
	EVO_PinGroup *pg = (EVO_PinGroup*) nunu;
	pg->Destruct();
	pg = NULL;
	return True;
      }
    case EV_PIN_STATE:
      {
	EVO_PinState *pst = (EVO_PinState *)nunu;
	pst->Destruct();
	pst = NULL;
	return True;
      }
    case EV_PIN_TYPE:
      {
	EVO_PinType *pt = (EVO_PinType*) nunu;
	pt->Destruct();
	pt = NULL;
	return True;
      }
    case EV_PLOT:
      {
// 	EVO_Plot *pl = (EVO_Plot *) nunu; 
// 	pl->Destruct();
// 	pl = NULL;
// 	return True;
	return False;
      }
    case EV_SHARED_FLOWNODE:
      {
	EVO_SharedFlowNode *sfn = (EVO_SharedFlowNode*) nunu;
	sfn->Destruct();
	sfn = NULL;
	return True;
      }
    case EV_SHARED_SUBFLOW:
      {
	EVO_SharedSubFlow *ssf = (EVO_SharedSubFlow*) nunu;
	ssf->Destruct();
	ssf = NULL;
	return True;  
      }
    case EV_SIGNAL_HEADER:
      {
	EVO_SignalHeader *sh = (EVO_SignalHeader *)nunu; 
	sh->Destruct();
	sh = NULL;
	return True;  
      }
    case EV_SPEC:
      {
	EVO_Spec *sp = (EVO_Spec*) nunu;
	sp->Destruct();
	sp = NULL;
	return True;
      }
    case EV_SUBFLOW:
      {
	EVO_SubFlow *sf = (EVO_SubFlow*) nunu;
	sf->Destruct();
	sf = NULL;
	return True;
      }
    case EV_SUSPEND:
      {
	EVO_SuspendState* ssp = (EVO_SuspendState*) nunu;
	ssp->Destruct();
	ssp = NULL;
	return True;
      }
    case EV_ETEST:
    case EV_CTEST:
      {
	EVO_Test *test = (EVO_Test *)nunu;
	test->Destruct();
	test = NULL;
	return True;
      }
    case EV_TEST_OPTIONS:
      {
	EVO_Option *too = (EVO_Option *)nunu;
	too->Destruct();
	too = NULL;
	return True;
      }
    case EV_TI_PATTERN:
      {
	EVO_TIPattern *pat = (EVO_TIPattern *)nunu;
 	pat->Destruct();
 	pat = NULL;
 	return True;
      }
    case EV_TRIGGER:
      {
	EVO_Trigger *trig = (EVO_Trigger *)nunu;
 	trig->Destruct();
	trig = NULL;
	return True;
      }
    case EV_WAFER_DESCRIPTOR:
      {
	EVO_WaferDescriptor *waif = (EVO_WaferDescriptor *)nunu;
	waif->Destruct();
	waif = NULL;
	return True;
      }
    case EV_WAVEFORM_TABLE:
      {
	EVO_WFTable *wft = (EVO_WFTable *)nunu;
	wft->Destruct();
	wft = NULL;
	return True;
      }
    case EV_WFCAPTURE:
      {
 	EVW_WFCapture *wc = (EVW_WFCapture *)nunu;
 	wc->Destruct();
 	wc = NULL;
 	return True;
      }
    case EV_GDT: // 112919 cant delete gdt object from objectmanagertool
      {
	EVO_GDT *gdt = (EVO_GDT *)nunu;
	gdt->Destruct();
	gdt = NULL;
 	return True;
      }

    // obselete/nondeletable objects - oh my - just shun them.
    case EV_EXPR_OBJECT:
    case EV_SEARCH:
    case EV_ICON:
    case EV_END_TYPES:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_RESERVED_WORD:
    case EV_NULL_SYMBOL:
    case EV_TEST_PROG:
    case EV_WFC_TABLE:
    default :
      break;
    }
  return False;
}

int rename_basesymbol( BaseSymbol *bs, const char *new_name ) 
{
  SharedMemory::lock shmLock;
  if (bs)
    {
      bs->Rename(new_name); 
      return 0;
    }
  return 1;
}

