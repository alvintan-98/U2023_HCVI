////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
//  History :                                                                     //
//                                                                                //
//  Sr.  Date    Author      Description of change made                           //
//  ---  ------  -------     -------------------------------                      //
//  01   082097   Niro       Changed the datatypes of variables "next_time",      //
//                           "last_time", "screen_time" from float to double.     //
//                           Added "break" statement in the 3rd CASE statement    //
//                           of function dlog_stream_menu(...).                   //
//                           Ref Nr : LTXtr09287.                                 //
//  02   081897   Niro       Added logical variable to findout whether            //
//                           "row_counter" needs any increment or not.            //
//                           SPR Ref. Nr : LTXtr12490                             //
//  03   022300   EHua       Added AnalogWaveform                                 //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// support for datalog objects 2-28-94 VG

#include <tool_globals.hxx>
#include "include/evm_messagebox.hxx"
#include "4gl_tools/wf_capture_motif/wfdlog_matrix.hxx"

#ifndef __sys_unistd_h
#include <unistd.h>  // for access 4-19-94 VG
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
#ifndef EVO_TIMESET_HXX
#endif

#ifndef MAX
#define MAX(x,y)	((x)>(y)?(x):(y))
#endif

#define GWID_ZERO 0
static int genNameCount = 0; // 4-16-94 VG
Widget headerSelectBox = NULL, headerList = NULL;  // 4-19-94 VG
Widget CCellBox = NULL;
extern time_share_base *global_tsb;
extern EV_DialogContext *idialogcontext; // 86643

void UpdateStatus(const char *msg);
void reset_tool_cursor();
void set_watch_cursor();
//extern capture_frame *waveFrame;
extern EV_Comm *pat_comm;  // 4-12-94 VG
extern EV_Comm *pst_comm;  // 115542 03-21-2008 AE 
extern EV_Comm *wft_comm;  // 4-18-94 VG
extern EV_Comm *wfc_comm;  // 2-10-97 Niro
extern int info_width; // 9-15-94 VG
extern double LastScaleGlobal; // for back zooming as per DVO request 4-1-97 VG
void fix_menu_toolbars ( int which_editor );
void show_wfdatalog_editor ( Widget, XtPointer, XtPointer );
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

// 115542 01-29-2008 AE begin
//
// The need has arisen to be able to create header selection menus that are
// an arbitrary subset of the complete list of headers, depending on which
// mode, i.e., VLSI, MSD, or MSDI, is currently operative.
//
// In order to keep the maintenance of this code as simple as possible,
// only the basic data is hard-coded.
// 
// Adding an additional mode would entail adding another entry to the
// digital_controls[] array below.
// 
// Adding a new menu item would mean adding it to headerMenuTab[] array.
// Note that the order of the array determines the order in the header
// menu and in the CaptureTool window.
//
// The routine rowhead_bgo::connect_header uses the names in headerMenuTab
// to generate each header row's row header.  (Clear as mud, huh?)  
// Currently, HDR_BIT_NAME is special-cased in that code.
// 
// The routine capture_frame::print_header_line draws the header row's data.
// 
struct headerTabEntry {
   int bit;
   const char *name;
};

typedef struct headerTabEntry HeaderTabEntry;

// *The* table of header entries.  Adding a new entry should probably be done at its end.
static HeaderTabEntry headerMenuTab[] = {
   //{ HDR_BIT_NAME,       "Name"},//AA. SPR148536
   { HDR_BIT_CTIME,      "Cumulative Time"},
   { HDR_BIT_CYCLE,      "Cycle Number"},
   // GEO
   //{ HDR_BIT_CPM,        "Pattern Address"},
   //{ HDR_BIT_CPMO,       "Pattern Offset"},
   //{ HDR_BIT_DPM,        "DPM Address"},     // obsolete
   //{ HDR_BIT_DPMO,       "DPM Offset"},      // obsolete
   
   { HDR_BIT_PERIOD,     "Period Time"},
   { HDR_BIT_RESULT,     "Pass/Fail"},
   { HDR_BIT_WFTREF,     "WaveformTable"},
   // GEO
   //{ HDR_BIT_TIMSET,     "TimeSet"},
   
   { HDR_BIT_SCAN,       "Scan Bit"},
   //{ HDR_BIT_ACTIONENA,  "ActionInit"}, //AA. SPR148536
   //{ HDR_BIT_ACTIONBUS,  "ActionBus"}, //AA. SPR148536
   { HDR_BIT_PAT,        "Pattern Address"},
   { HDR_BIT_PATO,       "Pattern Offset"}
};

// These are the invalid bits for each mode.
//
// 115542 04-15-2008 AE - exclude name, scan, action init, action bus from MSD/I.
// GEO
static const int VLSI_DISABLED_HEADER_BITS = 0;
                //HDR_BIT_DPM | 
                //HDR_BIT_DPMO | 
                //HDR_BIT_PAT | 
                //HDR_BIT_PATO; 
                //HDR_BIT_TIMSET;

static const int MSDI_DISABLED_HEADER_BITS = 0;
                //HDR_BIT_NAME ;//AA. SPR148536
                //HDR_BIT_CPM | 
                //HDR_BIT_CPMO |
                //HDR_BIT_DPM | 
                //HDR_BIT_DPMO |
                //HDR_BIT_WFTREF | //AA. 31.05.2013
                //HDR_BIT_SCAN | //AA. 31.05.2013
                //HDR_BIT_ACTIONENA | //AA. SPR148536
                //HDR_BIT_ACTIONBUS;//AA. SPR148536

// GEO
//static const int MSD_DISABLED_HEADER_BITS  = MSDI_DISABLED_HEADER_BITS | HDR_BIT_TIMSET;
static const int MSD_DISABLED_HEADER_BITS  = MSDI_DISABLED_HEADER_BITS;

// Computed number of entries in the header table
static const int HEADER_TABLE_SIZE = sizeof(headerMenuTab)/sizeof(HeaderTabEntry);

// The two directions of index translation.
enum _TransTableDir {
   MENU_IDX_TO_TABLE_IDX = 0,
   TABLE_IDX_TO_MENU_IDX,
   NUM_MASTER_TRANSLATION_TABLES
};

typedef enum _TransTableDir TransTableDir;

// forward declarations...

void wfc_create_translation_tables();
void wfc_destroy_translation_tables();
const char *wfc_header_table_name(int idx);
int wfc_header_table_bit(int idx);
int wfc_header_table_size();
int get_enabled_header_bits(int dgtl_ctrl);
int mask_out_disabled_header_bits(int hdr_bits, int dgtl_ctrl);
int mi2ti(int mi, int dgtl_ctrl);
int ti2mi(int ti, int dgtl_ctrl);
int mp2ti(int mp, int dgtl_ctrl);
int ti2mp(int ti, int dgtl_ctrl);
int get_digital_control(EVW_WFDataLog *dataLog=NULL);
Boolean is_vlsi(int dgtl_ctrl);
Boolean is_msd(int dgtl_ctrl);
Boolean is_msdi(int dgtl_ctrl);

static int *create_translation_table(int dgtl_ctrl, TransTableDir direction);
static int *create_mi2ti_table(int dgtl_ctrl);
static int *create_ti2mi_table(int dgtl_ctrl);
static int get_menu_size(int dgtl_ctrl);
static int count_ones(int mask);
static void add_header_selection_box_items(Widget box);
static int *create_dc2tn_table();

// The entire translation table, a triply indexed integer array.
// 
// Given WFCTransTable[ii][jj][kk], with
//   ii:  digital_control_index (currently digital_control_number-1)
//   jj:  translation direction (menu to table is 0, table to menu is 1)
//   kk:  menu/table index
// 
//   WFCTransTable[ii][jj][kk]:
//        is the corresponding table/menu index for the
//        given digital control and translation direction
//
//  Note that menu index is 0-based, while the actual menu is 1-based.
//  This is taken care of by the utility routines mi2ti, ti2mi, mp2ti, and ti2mp.
//
//  Note also that all third-level tables are of HEADER_TABLE_SIZE.
//
static int ***WFCTransTable = NULL;

// Header table bit field accessor
int wfc_header_table_bit(int idx)
{
   return (idx < 0 || idx >= HEADER_TABLE_SIZE) ? HDR_BIT_NONE : headerMenuTab[idx].bit;
}

// Header table bit name accessor
const char *wfc_header_table_name(int idx)
{
   return (idx < 0 || idx >= HEADER_TABLE_SIZE) ? "" : headerMenuTab[idx].name;
}

// The array of digital controls.  (ev_Dig_PatSetup refers to MSDI)
static int digital_controls[] = { ev_Dig_VLSI, ev_Dig_MSD, ev_Dig_PatSetup }; 

static const int NUM_DIGITAL_CONTROLS = sizeof(digital_controls)/sizeof(int);

// For index manipulation inside the translation tables
static int dgtlCtrl2TabNum(int val)
{
   static int *tab = create_dc2tn_table();

   if (tab) {
      return tab[val];
   } else {
      return val-1; // just in case
   }
}

// For index manipulation inside the translation tables
static int tabNum2DgtlCtrl(int num)
{
   return digital_controls[num];
}

// For translating digital control number to translation table index
static int *create_dc2tn_table()
{
   int *tab = NULL;
   int top = 0;
   int ii = 0, jj = 0;

   for (ii = 0; ii < NUM_DIGITAL_CONTROLS; ++ii)
   {
      top = MAX(top, digital_controls[ii]);
   }
   if (top > 0)
   {
      int sz = top+1;
      tab = new int [sz];

      for (jj = 0; jj < sz; ++jj)
      {
         tab[jj] = 0;
      }
      for (ii = 0; ii < NUM_DIGITAL_CONTROLS; ++ii)
      {
         int dc = digital_controls[ii];
         tab[dc] = ii;
      }
   }

   return tab;
}

// Create the menu <--> header table translation tables
void wfc_create_translation_tables()
{
   if (!WFCTransTable) { 
      WFCTransTable = new int ** [NUM_MASTER_TRANSLATION_TABLES];
      for (int ii = 0; ii < NUM_MASTER_TRANSLATION_TABLES; ++ii) {
         WFCTransTable[ii] = new int * [NUM_DIGITAL_CONTROLS];
         for (int jj = 0; jj < NUM_DIGITAL_CONTROLS; ++jj) {
            WFCTransTable[ii][jj] = create_translation_table(tabNum2DgtlCtrl(jj), TransTableDir(ii));
         }
      }
   }
}

// Destroy the translation tables
void wfc_destroy_translation_tables()
{
   if (WFCTransTable) {
      for (int ii = 0; ii < NUM_MASTER_TRANSLATION_TABLES; ++ii) {
         for (int jj = 0; jj < NUM_DIGITAL_CONTROLS; ++jj) {
            delete [] WFCTransTable[ii][jj];
            WFCTransTable[ii][jj] = NULL;
         }
         delete [] WFCTransTable[ii];
         WFCTransTable[ii] = NULL;
      }
      delete [] WFCTransTable;
      WFCTransTable = NULL;
   }
}


// Create a single translation table
static int *create_translation_table(int dgtl_ctrl, TransTableDir direction)
{
   int *tbl = NULL;

   if (is_vlsi(dgtl_ctrl) || is_msd(dgtl_ctrl) || is_msdi(dgtl_ctrl))
   {
      if (direction == MENU_IDX_TO_TABLE_IDX)
      {
         tbl = create_mi2ti_table(dgtl_ctrl);
      }
      else if (direction == TABLE_IDX_TO_MENU_IDX)
      {
         tbl = create_ti2mi_table(dgtl_ctrl);
      }
   }
   return tbl;
}

// Create a single menu-index-to-table-index translation table
static int *create_mi2ti_table(int dgtl_ctrl)
{

   int idx = 0;
   int max_sz = wfc_header_table_size();
   int menu_sz = get_menu_size(dgtl_ctrl);
   int menu_bits = get_enabled_header_bits(dgtl_ctrl);
   int *tbl = new int[max_sz];

   for (idx = 0; idx < max_sz; ++idx) {
      tbl[idx] = UINT_MAX;
   }
   idx = 0;
   for (int nn = 0; nn < max_sz; ++nn) {
      if ((menu_bits >> nn) & 1) {
         tbl[idx++] = nn;			
      }
   }

   if (idx != menu_sz) {
      return NULL;
   }

   return tbl;
}

// Create a single table-index-to-menu-index translation table
static int *create_ti2mi_table(int dgtl_ctrl)
{
   int menu_sz = get_menu_size(dgtl_ctrl);
   int max_sz = wfc_header_table_size();
   int *tbl = new int[max_sz];

   int idx = 0;
   int menu_bits = get_enabled_header_bits(dgtl_ctrl);

   for (int nn = 0; nn < max_sz; ++nn) {
      if ((menu_bits >> nn) & 1) {
         tbl[nn] = idx++;			
      } else {
         tbl[nn] = UINT_MAX; // denotes "invalid"
      }
   }

   if (idx != menu_sz) {
      return NULL;
   }

   return tbl;
}

// Number of entries in the header table
int wfc_header_table_size()
{
   return HEADER_TABLE_SIZE;
}

// Number of entries in the header menu for a given digital control
static int get_menu_size(int dgtl_ctrl)
{
   int bits = get_enabled_header_bits(dgtl_ctrl);

   return count_ones(bits);
}

// Count the number of bits set in the mask.
// (Wish I could remember the clever, faster subtraction algorithm!)
static int count_ones(int mask)
{
	int count = 0;

	for (int bits = mask; bits != 0; bits >>= 1) {
		if (bits & 1) {
			++count;
		}
	}
	return count;
}


// Get a mask of those header bits that are enabled for the given digital control
int get_enabled_header_bits(int dgtl_ctrl)
{
   if (is_vlsi(dgtl_ctrl)) {
      return HDR_BIT_ALL & ~VLSI_DISABLED_HEADER_BITS;
   }
   if (is_msdi(dgtl_ctrl)) {
      return HDR_BIT_ALL & ~MSDI_DISABLED_HEADER_BITS;
   }
   if (is_msd(dgtl_ctrl)) {
      return HDR_BIT_ALL & ~MSD_DISABLED_HEADER_BITS;
   }
   return HDR_BIT_ALL;
}

// Mask out (set to 0) those bits that are not legal for the given digital control
int mask_out_disabled_header_bits(int hdr_bits, int dgtl_ctrl)
{
   int enabled_bits = get_enabled_header_bits(dgtl_ctrl);
   int bits = hdr_bits & enabled_bits;

   return bits;
}

// Is this the VLSI digital control?
Boolean is_vlsi(int dgtl_ctrl)
{
   return dgtl_ctrl == ev_Dig_VLSI;
}

// Is this the MSD digital control?
Boolean is_msd(int dgtl_ctrl)
{
   return dgtl_ctrl == ev_Dig_MSD;
}

// Is this the MSDI digital control?
Boolean is_msdi(int dgtl_ctrl)
{
   return dgtl_ctrl == ev_Dig_PatSetup;
}

// 115542 01-29-2008 AE end

void spawn_goto_cycle ( Widget, XtPointer, XtPointer )
{
  XtManageChild(gotoCycleBox);
}


// 115542 03-25-2008 AE - rewrote to use tables
void header_select_map ( Widget, XtPointer, XtPointer  )
{
   if ( headerList )
   {
      int dgtl_ctrl = get_digital_control();
      if (dgtl_ctrl >= 0) 
      {
         XmListDeselectAllItems( headerList );
         for (int nn = 0; nn < HEADER_TABLE_SIZE; ++nn)
         {
            int bit = wfc_header_table_bit(nn);
            if ( global_tsb->get_header_flag(bit, dgtl_ctrl) )
            {
               int menu_pos = ti2mp(nn, dgtl_ctrl);
               XmListSelectPos(headerList, menu_pos, True);
            }
         }
      }
   }
}

// 115542 03-04-2008 AE - rewrote to use tables
void header_select_ok ( Widget widget, XtPointer, XmAnyCallbackStruct *callback_data )
{
  if ( callback_data && callback_data->reason == XmCR_OK )
  {
     int dgtl_ctrl = get_digital_control();
     if (dgtl_ctrl >= 0)
     {
        global_tsb->clear_header_flag();
        int sz = 0;
        int *selected = NULL;
        if ( XmListGetSelectedPos ( headerList, &selected, &sz ) )   
        {
           for (int row = 0; row < sz; ++row)
           {
              int selection = selected[row];
              int table_idx = mp2ti(selection, dgtl_ctrl);
              int table_bit = wfc_header_table_bit(table_idx);
              global_tsb->set_header_flag(table_bit);
           }
        }
     }
  }

  global_tsb->app_update_draw_list(LOCK_N_LOAD);
  XtUnmanageChild(widget);
}


void invoke_header_select()  // 4-19-94 VG
{
  if ( headerSelectBox == NULL )
  {
      int num = 0;
      char_list_xt *Items = NULL;
      headerSelectBox = XmCreatePromptDialog( mainWindow, (String)"headerSelectBox", NULL, 0 );
      XtUnmanageChild( XmSelectionBoxGetChild( headerSelectBox, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( headerSelectBox, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( headerSelectBox, XmDIALOG_TEXT) );
      XtUnmanageChild( XmSelectionBoxGetChild( headerSelectBox, XmDIALOG_SELECTION_LABEL ));
   }
   if ( headerList == NULL ) // 115542 03-25-2008 AE 
   {
      Cardinal ac = 0;
      Arg args[25];

      XtSetArg(args[ac], XmNselectionPolicy, XmMULTIPLE_SELECT ); ac++;
      XtSetArg(args[ac], XmNvisibleItemCount, 8 ); ac++;

      headerList = XmCreateScrolledList( headerSelectBox, (String)"headerList", args, ac );
      XtManageChild( headerList );
      XtAddCallback ( headerSelectBox, XmNokCallback,    (XtCallbackProc)header_select_ok, (XtPointer)NULL );
      XtAddCallback ( headerSelectBox, XmNmapCallback,   (XtCallbackProc)header_select_map, (XtPointer)NULL );
      XtAddCallback ( headerSelectBox, XmNcancelCallback, (XtCallbackProc)header_select_ok, (XtPointer)NULL );
      // XtAddCallback( headerList, XmNdefaultActionCallback, (XtCallbackProc)NULL, (XtPointer)NULL );

   }
   add_header_selection_box_items(headerList); // 115542 03-25-2008 AE 
   XtManageChild( headerSelectBox );
}

// 115542 03-25-2008 AE begin

// One ring to rule them all... (everything goes through me!  mmmmwahahahaha!)
int get_digital_control(EVW_WFDataLog *dataLog)
{
   if (dataLog) {
      return dataLog->GetDigCtrl();
   }

   int dc = -1;

   if (global_tsb)
   {
      int sel_sheet = global_tsb->app_selected_sheet_num();
      capture_frame *frame = global_tsb->app_get_sheet(MAX(0, sel_sheet));
      if (frame)
      {
         dc = frame->get_dgtl_ctrl();
      }
   }

   return dc;
}

// Use table lookups
static void add_header_selection_box_items(Widget box)
{
   static int dgtl_ctrl = -1;
   
   int bits = HDR_BIT_ALL;

   int dc = get_digital_control();
   if (dgtl_ctrl == dc) {
      return;
   } else {
      dgtl_ctrl = dc;
      XmListDeleteAllItems(box);
   }
   bits = mask_out_disabled_header_bits(bits, dgtl_ctrl);
   
   char_list_xt Items( 2, 80 );

   int num = 0;
   for (int nn = 0; nn < HEADER_TABLE_SIZE; ++nn)
   {
      int bit = wfc_header_table_bit(nn);
      if (bit & bits)
      {
         const char *name = wfc_header_table_name(nn);
         Items.set_entry(num, (char*)name);
         ++num;
      }
   }
   XmListAddItems ( box, Items.create_string_table(), num, 0 );  
}

// Menu index to table index
int mi2ti(int mi, int dgtl_ctrl)
{
   int sz = get_menu_size(dgtl_ctrl);
   if (0 <= mi && mi < sz) {
      int *tbl = WFCTransTable[MENU_IDX_TO_TABLE_IDX][dgtlCtrl2TabNum(dgtl_ctrl)];
      return tbl[mi];
   }
   return 0;
}

// Table index to menu index
int ti2mi(int ti, int dgtl_ctrl)
{
   int sz = HEADER_TABLE_SIZE;
   if (0 <= ti && ti < sz) {
      int *tbl = WFCTransTable[TABLE_IDX_TO_MENU_IDX][dgtlCtrl2TabNum(dgtl_ctrl)];
      return tbl[ti];
   }
   return 0;
}

// Menu position to table index
int mp2ti(int mp, int dgtl_ctrl)
{
   return mi2ti(mp-1, dgtl_ctrl);
}

// Table index to menu position
int ti2mp(int ti, int dgtl_ctrl)
{
   return ti2mi(ti, dgtl_ctrl) + 1;
}

// 115542 03-05-2008 AE end

void spawn_header_info( Widget, XtPointer, XtPointer )
{
  invoke_header_select();
}


void establish_datalog_context ( char *new_name )
{
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "establish_context(%s)", new_name );
   EVW_WFDataLog* wfc = NULL;

   if ( wfc = (EVW_WFDataLog*) TR_FindSymbol ( new_name, EV_WFC_TABLE ) )
      datalog_holder->object_change_tool_own ( (BaseSymbol *)wfc );
   else // name dont exist
   {
     EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
     EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
     XFlush(gcm->get_display());            // now flush that message out quickly

      wfc = new(BASE_SHMINFO) EVW_WFDataLog( new_name, 0, NULL, NULL);
      datalog_holder->object_change_tool_own ( (BaseSymbol *)wfc );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
   }
}

void load_datalog ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
   SharedMemory::lock shmLock;
   char buffer[1024];
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "load_datalog ( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = datalog_holder->get_object();
   if ( current_obj )
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_datalog ( 0x%X ) current_wft = 0x%X",
          basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }
   ////   waveFrame->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx
   if ( basesymbol_ptr == NULL )  // no context, clear everything
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_datalog ( 0x%X ) current_obj = 0x%X, clearing context",
             basesymbol_ptr, current_obj );
      current_obj = NULL;
      if ( XtIsManaged(datalogForm) )
	XmTextFieldSetString( ActiveObject, (char*)"" );

      global_tsb->app_load_object ( NULL );
      XFlush( gcm->get_display() );
      global_tsb->app_update_draw_list();
      global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
      UpdateStatus ( "Cleared Waveform Datalog object" );  // 8-4-93 VG
   }
   else // new context
   {
      EVW_WFDataLog *wfc = ( EVW_WFDataLog* )basesymbol_ptr;
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, 
         "load_datalog ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, wfc );
      if ( XtIsManaged(datalogForm) )
	XmTextFieldSetString( ActiveObject, (char*) (wfc->GetName()?wfc->GetName():"") );
      if ( wfc )
	 wfc->Register();  // register object
      global_tsb->app_load_object ( wfc );
      XFlush( gcm->get_display() );
      global_tsb->app_update_draw_list();
      global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
     
      // generate a better report of the action. 10-3-02 VG
      int nrow = wfc->NumRows();
      int nstr = wfc->NumStreams();
      
      if (wfc->GetName())
	sprintf ( buffer, "Loaded WFDataLog %s, %d rows, %d streams",
		   EV_NS(wfc->GetName()), nrow, nstr );
      else sprintf ( buffer, "Loaded anonymous WFDataLog, %d rows, %d streams",
		     nrow, nstr );
      fix_menu_toolbars ( 1 );
      UpdateStatus ( buffer );  // 8-4-93 VG
  }
  TR_DEBUG0 ( LWF_TOOL, BIT_8, 0, "exit load_datalog()" );
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_datalog_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   gcm->change_window_cursor( XtWindow(waveformCapture), GCM_CURSOR_0 );  // 8-6-93 VG
   establish_datalog_context ( string );
   if ( XtIsManaged(datalogForm) )
     XmTextFieldSetString( ActiveObject, string );

   if ( XtIsManaged(setupForm) )
     show_wfdatalog_editor ( NULL, NULL, NULL );

   XtFree ( string );
   reset_tool_cursor ();
}

void dlog_corner_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *waveFrame = global_tsb->app_selected_sheet();
  TR_DEBUG1 ( LWF_TOOL, BIT_22, 0, "dlog_corner_menu (%d)", number );
  if (waveFrame == NULL ) 
    {
      UpdateStatus ( "Select in sheet." );  // 8-4-93 VG
      return;
    }
  SharedMemory::lock shmLock;
  EVW_WFDataLog *wfdlog = waveFrame->get_data_source(); 
  if ( wfdlog == NULL )
    {
     establish_datalog_context ( NULL );
     wfdlog = global_tsb->get_object();
  }
  int row = waveFrame->getSelectRow();  // returns select obj row
  int col = waveFrame->getSelectCol();  // returns select obj col
  switch ( number )
    {
    case 0 :  
      waveFrame->set_locked_header ( -1);
      break;
    default: break;
    }
  waveFrame->reload_data_source();
  waveFrame->update();
  waveFrame->draw_list();
}

#ifndef CPGID_HXX
#endif
#ifndef PATTERNLV_HXX
#endif



 
// get wftref name by cycle 147730 utility function
const char *GetWFTRefNameByCycle ( EVW_WFDataLog* data_source, int count )
{
  if (data_source == NULL ) return NULL;
  if ( count < 0 ) return NULL;
  SharedMemory::lock shmLock;
  EVW_WFPatternType activep = EVW_WF_CPM; // hnalband: SPR154256 - replaced "data_source->GetHeaderCycleActivePattern(count)" with "EVW_WF_CPM"
  EVO_TIPattern *lv = data_source->GetHeaderCyclePattern( count, activep ); // 4-18-94 VG
  if ( lv )
    {    
      int countn = data_source->GetHeaderCycleOffset( count, activep );
// PAR - this will need to be updated with whatever replaces exec mode
//      EVO_PSeq *Seq = data_source->ActivePatternSequence();
//      EVP_ExecutionMode ExecMode = (Seq != NULL) ? Seq->SequenceType() : EVP_ExecuteNormal;
      EVP_ExecutionMode ExecMode = EVP_ExecuteNormal;
      int dest_start = 0;
      int dest_end = 0;
      ExecutionContextSet ExecCxt (ExecMode); // tool might not be at breakpoint
      PatternLV *patternlv = lv->GetGenericPatternLVI();
      int countn2 = countn;
      if (countn2 < 0) countn2 = 0;
      int NumVecs = patternlv -> GetPatternSize ();
      if (countn2 >= NumVecs) countn2 = NumVecs - 1;
      return ( patternlv->GetWaveformRef(countn2) );
    }
  else
    {
      const char* BasePatWFTable = NULL;
      if (activep == EVW_WF_CPM) // case of autogen pattern
	{   
	  EV_PWTBase *autogen = data_source -> GetHeaderCyclePWTBase ( count, EVW_WF_CPM);
	  if (autogen != NULL)
	    {
	      EV_WFTNameId BasePatNameID = autogen -> GetWFTNameID ( data_source->GetHeaderCycleOffset (count, EVW_WF_CPM));
	      BasePatWFTable = BasePatNameID.GetName ();
	    }
	}
      return ( BasePatWFTable);
    }
}


// get wf_index from wftref name 147730 utility functions
int GetIndexForWFTRefName( EVO_PatSetup* psetup, const char *wftrefname )
{
  if ( psetup == NULL ) return -1;
  if ( wftrefname  == NULL ) return -1;
  SharedMemory::lock shmLock;
  int nn = 0, num = psetup->GetNumWaveformRefs(); // returns the number of WaveformRefs in the Clocking object
  for ( nn=0; nn<num; nn++)
    {
      if ( psetup->GetWaveformRef (nn) ) // get WaveformRef name 'wf_index' location.
	if ( strcmp (wftrefname, psetup->GetWaveformRef (nn)) == 0 )
	  return nn;
    }
  return -1; // fail
}





// LTXun25794 note, this is a copy of the dlog_header_menu(), because
// there was no elegant way of merging the two. 2-21-03 VG 
void dlog_sticky_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *waveFrame = global_tsb->app_selected_sheet();
  if (waveFrame == NULL ) 
    {
      UpdateStatus ( "Select in sheet." );  // 8-4-93 VG
      return;
    }
  int row = waveFrame->getSelectRow();  // returns select obj row
  int col = waveFrame->getSelectCol();  // returns select obj col
  /* 082097, Niro : Change datatype from float to double. */
  double last_time = 0.0, next_time = 0.0, screen_time = 0.0;  // find the cycle we are in ...
  int i = 0, cycles = 0, pixel = 0;
  int vsid = -1; // which vsid ??
  int cycle = -1; // find cycle
  IntArray row_streams(BASE_SHMINFO);
  int max_strm = 0;
  char buffer[1024];
   
  TR_DEBUG1 ( LWF_TOOL, BIT_22, 0, " dlog_sticky_menu(%d)", number );
  SharedMemory::lock shmLock;
  EVW_WFDataLog *wfdlog = global_tsb->get_object(); 
  if ( wfdlog == NULL )
    {
      establish_datalog_context ( NULL );
      wfdlog = global_tsb->get_object();
    }
  switch ( number )
    {
    case 0 : case 1 : break; // unused...
    case 2 : // hide header  
      waveFrame->set_locked_header ( -1);
      global_tsb->app_update_draw_list( 7 ); // reload, update, dl
      break;
    case 3 : // info
      //LTXtr04768 CaptureTool cant change header data 5-21-96 VG
      invoke_header_select();  // 4-19-94 VG
      break;
    case 4 : // goto_cycle
      XtManageChild(gotoCycleBox);
      break;
    case 5 : // pattern...
      {
	if ( pat_comm )  // 4-12-94 VG
	  {
	    if ( waveFrame->get_locked_header() > -1 )
	      {
		row_streams[0] = waveFrame->get_locked_header();
		max_strm = 1;
	      }
	    if (max_strm > 0)
	      { 
		vsid = wfdlog->GetVSegID ( row_streams[0] );  // get 1st streams header, time cache
		cycle = global_tsb->app_time_in_cycle (vsid, global_tsb->app_select_time() );
		
        EVW_WFPatternType ActivePat = EVW_WF_CPM; // hnalband: SPR154256 - replaced "wfdlog->GetHeaderCycleActivePattern(cycle)" with "EVW_WF_CPM"
		int vector_nr = wfdlog->GetHeaderCycleOffset(cycle, ActivePat); // hnalband: SPR154256 - replaced second argument "wfdlog->GetHeaderCycleActivePattern(cycle)" argument with "ActivePat"
		EVO_TIPattern *tipat = wfdlog->GetHeaderCyclePattern(cycle, ActivePat);
		if (tipat) {
		  PatternLV *patlv = tipat->GetGenericPatternLVI();
		  if (vector_nr >= patlv ->GetPatternSize()) 
		    {
		      sprintf ( buffer, "Offset %d is beyond end of the pattern %s which has %d vectors. Aborting.",
				vector_nr, EV_NS(patlv->GetName()), patlv->GetPatternSize());
		      AlertStatus (buffer);
		      return;
		    }
		}
		//pat_comm->set_uif1(cycle);      // hard code cycle ref number
		pat_comm->set_uif2(vector_nr);  // hard code vector ref number
		//pat_comm->set_uif3(vsid);  // add vsid 7-16-03 MEM
		if ( pat_comm->examine_object( (BaseSymbol *)tipat ) )
		  set_watch_cursor();
		return;
	      }
	    else
	      UpdateStatus ("No header stream found.");
	  }
      }
    break;
    case 6 : // waveformTable...
    {
      if ( pst_comm ) //waveformTables are found in patternsetuptool now
	{
	  if ( waveFrame->get_locked_header() > -1 )
	      {
		row_streams[0] = waveFrame->get_locked_header();
		max_strm = 1;
	      }
	  
	  if (max_strm > 0)
	    { 
	      vsid = wfdlog->GetVSegID ( row_streams[0] );  // get 1st streams header, time cache
	      cycle = global_tsb->app_time_in_cycle (vsid, global_tsb->app_select_time() );
	      const char *wftrefname = GetWFTRefNameByCycle ( wfdlog, cycle);

	      if ( row < 0 ) // do we have a previously selected row?
		row = waveFrame->GetLastRow(); // no, use the 1st row instead
	      
	      EV_Pgid pgId;
	      if ( row > -1 ) // do we even care about pins now?
		{
		  EV_PgidArray pgids(BASE_SHMINFO); // get the pgids in the target row...
		  int px = wfdlog->GetPgids(row, pgids); // px is a size of pgids array
		  pgId = pgids[0];		  
		  EVO_PatSetup* aps = EV_CURTP->GetActivePatSetup();
		  TR_DEBUG3 ( LWF_TOOL, BIT_22, 0, "dlog_sticky_menu() EV_CURTP()->GetActivePatSetup() %X = %s, wftrefname = %s \n",
			      aps, aps->GetName()?aps->GetName() :"NULL",  wftrefname?wftrefname:"NULL" );
		  if (aps)
		    {
		      int wf_index = GetIndexForWFTRefName( aps, wftrefname ); 
		      if (wf_index > -1)
			{
			  const char *wftname = aps->GetWaveformTableByPin ( wf_index, pgId );
			  TR_DEBUG3 ( LWF_TOOL, BIT_22, 0, "dlog_sticky_menu(), aps->GetWaveformTableByPin(%d,%d) wftname = %s\n",
				      cycle, (int)pgId, wftname? wftname: "NULL");
			  
			  sprintf ( buffer, "%s %s for cycle %d and pin %s", wftname?"Examine WavefromTable ":"", wftname?wftname:"No waveformTable", cycle, pgId.GetName() );
			  AlertStatus (buffer);
			  
			  if ( wftname ) 
			    {
			      BaseSymbol *freddy = TR_FindSymbol (wftname);
			      if ( freddy )
				{
				  if ( pst_comm->examine_object( (BaseSymbol *)freddy ) )
				    set_watch_cursor();
				  return;  
				}
			      // else // fred is dead
			      //  UpdateStatus ("WaveformTable not found, no tools will be spawned.");
			    } 
			}	  
		    }
		}
	    } 
	}
    }
      break;
    case 7 : // TimeSet...   115542 03-21-2008 AE 
      break;
    default : break;
    }
}


void dlog_header_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *waveFrame = global_tsb->app_selected_sheet();
  if (waveFrame == NULL ) 
    {
      UpdateStatus ( "Select in sheet." );  // 8-4-93 VG
      return;
    }
  int row = waveFrame->getSelectRow();  // returns select obj row
  int col = waveFrame->getSelectCol();  // returns select obj col
  /* 082097, Niro : Change datatype from float to double. */
  double last_time = 0.0, next_time = 0.0, screen_time = 0.0;  // find the cycle we are in ...
  int i = 0, cycles = 0, pixel = 0;
  int vsid = -1; // which vsid ??
  int cycle = -1; // find cycle
  IntArray row_streams(BASE_SHMINFO);
  int max_strm = 0;
  char buffer[1024];
  
  TR_DEBUG4 ( LWF_TOOL, BIT_22, 0, "dlog_header_menu (%d)  row=%d,col=%d,max_strm=%d ", number, row, col, max_strm );

  //check to see if the sem is already taken, if so, bounce out.

  SharedMemory::lock shmLock;
  EVW_WFDataLog *wfdlog = global_tsb->get_object(); 
  if ( wfdlog == NULL )
  {
     establish_datalog_context ( NULL );
     wfdlog = global_tsb->get_object();
  }
  if (wfdlog)
     wfdlog->ResetPointers();

  switch ( number )
  {
      case 0 : case 1 : break; // unused...
      case 2 : // info
         //LTXtr04768 CaptureTool cant change header data 5-21-96 VG
         invoke_header_select();  // 4-19-94 VG
        break;
      case 3 : // goto_cycle
        XtManageChild(gotoCycleBox);
        break;
      case 4 : // pattern...
        {
	  if ( pat_comm )  // 4-12-94 VG
	    {
	      if ( row == -1 ) // handle row -1 LTXun25794
		{
		  if ( waveFrame->get_locked_header() > -1 )
		    {
		      row_streams[0] = waveFrame->get_locked_header();
		      max_strm = 1;
		    }
		}
	      else
		max_strm = wfdlog->GetStreams( row, row_streams ); // get array of streams ...
	      if (max_strm > 0)
		{ 
		  vsid = wfdlog->GetVSegID ( row_streams[0] );  // get 1st streams header, time cache
		  cycle = global_tsb->app_time_in_cycle (vsid, global_tsb->app_select_time() );
		  
          EVW_WFPatternType ActivePat = EVW_WF_CPM; // hnalband: SPR154256 - replaced "wfdlog->GetHeaderCycleActivePattern(cycle)" with "EVW_WF_CPM"
		  int vector_nr = wfdlog->GetHeaderCycleOffset(cycle, ActivePat); // hnalband: SPR154256 - replaced second argument "wfdlog->GetHeaderCycleActivePattern(cycle)" argument with "ActivePat"
		  EVO_TIPattern *tipat = wfdlog->GetHeaderCyclePattern(cycle, ActivePat);
		  if (tipat) {
		      PatternLV *patlv = tipat->GetGenericPatternLVI();
                      if (patlv == NULL) {
                      	  return; //  72585   06/13/03 MEM
                      }                            
		      if (vector_nr >= patlv ->GetPatternSize()) {
			sprintf ( buffer, "Offset %d is beyond end of the pattern %s which has %d vectors. Aborting.",
				  vector_nr, EV_NS(patlv->GetName()), patlv->GetPatternSize());
			AlertStatus (buffer);
			return;
		      }

		  //pat_comm->set_uif1(cycle);      // hard code cycle ref number
		  pat_comm->set_uif2(vector_nr);  // hard code vector ref number
		  //pat_comm->set_uif3(vsid);       // add vsid 7-16-03 MEM
		  //std::cout<<"cycle="<<cycle<<", vector_nr="<<vector_nr<<std::endl; //AA.
		  if ( pat_comm->examine_object( (BaseSymbol *)tipat ) )
		    set_watch_cursor();
		  return;
		  }
		}
	    }
        }
      break;
  case 5 : // waveformTable...
    {
      if ( pst_comm ) //waveformTables are found in patternsetuptool now
	{
	  if ( waveFrame->get_locked_header() > -1 )
	      {
		row_streams[0] = waveFrame->get_locked_header();
		max_strm = 1;
	      }
	  
	  if (max_strm > 0)
	    { 
	      vsid = wfdlog->GetVSegID ( row_streams[0] );  // get 1st streams header, time cache
	      cycle = global_tsb->app_time_in_cycle (vsid, global_tsb->app_select_time() );
	      const char *wftrefname = GetWFTRefNameByCycle ( wfdlog, cycle);

	      if ( row < 0 ) // do we have a previously selected row?
		row = waveFrame->GetLastRow(); // no, use the 1st row instead
	      
	      EV_Pgid pgId;
	      if ( row > -1 ) // do we even care about pins now?
		{
		  EV_PgidArray pgids(BASE_SHMINFO); // get the pgids in the target row...
		  int px = wfdlog->GetPgids(row, pgids); // px is a size of pgids array
		  pgId = pgids[0];		  
		  EVO_PatSetup* aps = EV_CURTP->GetActivePatSetup();
		  TR_DEBUG3 ( LWF_TOOL, BIT_22, 0, "dlog_header_menu() EV_CURTP()->GetActivePatSetup() %X = %s, wftrefname = %s \n",
			      aps, aps->GetName()?aps->GetName() :"NULL",  wftrefname?wftrefname:"NULL" );
		  if (aps)
		    {
		      int wf_index = GetIndexForWFTRefName( aps, wftrefname ); 
		      if (wf_index > -1)
			{
			  const char *wftname = aps->GetWaveformTableByPin ( wf_index, pgId );
			  TR_DEBUG3 ( LWF_TOOL, BIT_22, 0, "dlog_header_menu(), aps->GetWaveformTableByPin(%d,%d) wftname = %s\n", 
				      cycle, (int)pgId, wftname? wftname: "NULL");
			  
			  sprintf ( buffer, "%s %s for cycle %d and pin %s", wftname?"Examine WavefromTable ":"", wftname?wftname:"No waveformTable", cycle, pgId.GetName() );
			  AlertStatus (buffer);
			  
			  if ( wftname ) 
			    {
			      BaseSymbol *freddy = TR_FindSymbol (wftname);
			      if ( freddy )
				{
				  if ( pst_comm->examine_object( (BaseSymbol *)freddy ) )
				    set_watch_cursor();
				  return;  
				}
			      // else // fred is dead
			      //  UpdateStatus ("WaveformTable not found, no tools will be spawned.");
			    } 
			}	  
		    }
		}
	    } 
	}
    }
    break;
  case 6 : // TimeSet...   115542 03-21-2008 AE 
    break;
  default : break;       
  }
}

void dlog_row_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *waveFrame = global_tsb->app_selected_sheet();
  if (waveFrame == NULL ) 
    {
      UpdateStatus ( "Select in sheet." );  // 8-4-93 VG
      return;
    }
  int row = waveFrame->getSelectRow();  // returns select obj row
  int col = waveFrame->getSelectCol();  // returns select obj col
  TR_DEBUG1 ( LWF_TOOL, BIT_22, 0, "dlog_row_menu (%d)", number );
  SharedMemory::lock shmLock;
  EVW_WFDataLog *wfdlog = global_tsb->get_object(); 
  if ( wfdlog == NULL )
  {
     establish_datalog_context ( NULL );
     wfdlog = global_tsb->get_object();
  }
  switch ( number )
  {
      case 0 : case 1 : break; // unused...
      case 2 : // add row to datalog object ...
	{
	  
	  if ( wfdlog->NumRows() > 0 )	  // add row in empty wfdatalog = fast exit
	    {
	      wfdlog->PasteStream( row, (boolean)TRUE );
	      global_tsb->app_update_draw_list( 7 ); // reload, update, dl
	      global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
	    }
	}
        break;
      case 3 : // merge
        XtManageChild(streamBox);
        break;
      case 4 : // unmerge
        XtManageChild(unmergeBox);
        break;
        // 70826 01-27-2004 MEM Removed Row Height support from the capture
    //  case 5 : // row height
    //    XtManageChild(rowHeightBox);
    //    break;
      case 5 : // cut 
        {
           IntArray row_streams(BASE_SHMINFO);
           int max_strm = wfdlog->GetStreams( row, row_streams ); // get array of streams ...
           bool bCutLastStream = max_strm == 1;//AA.
           if ( max_strm > 0 )
              wfdlog->CutStream( row, row_streams[0] );

           if(bCutLastStream)//AA.
           {
             waveFrame->setAppSelect(-1,-1);
           }


	   global_tsb->app_update_draw_list( 7 ); // reload, update, dl
	   global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
        }
        break;
      case 6 : // copy
        {
           IntArray row_streams(BASE_SHMINFO);
           int max_strm = wfdlog->GetStreams( row, row_streams ); // get array of streams ...
           if ( max_strm > 0 )
             wfdlog->CopyStream( row_streams[0] );
        }
        break;
      case 7 : // paste
        {
           wfdlog->PasteStream( row );
	  global_tsb->app_update_draw_list( 7 ); // reload, update, dl
	  global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
        }
        break;
      case 8 : // goto row  4-19-94 VG
        XtManageChild(gotoRowBox);
        break;
      case 9: // delete row  10-11-02 VG Happy Birthday Connie :)
        {
	  IntArray row_streams(BASE_SHMINFO);
	  int nn=0, max_strm = wfdlog->GetStreams( row, row_streams ); // get array of streams ...
	  for ( nn=0; nn<max_strm; nn++)
	    wfdlog->CutStream( row, row_streams[nn] );
      
      waveFrame->setAppSelect(-1,-1);//AA.
      
	  global_tsb->app_update_draw_list(7);
	  global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
        }
      break;
  default:
    break;
  }

  waveFrame->ResetLastSelPRow();//AA.
}

void dlog_stream_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *waveFrame = global_tsb->app_selected_sheet();
  if (waveFrame == NULL ) 
    {
      UpdateStatus ( "Select in sheet." );  // 8-4-93 VG
      return;
    }
  int row = waveFrame->getSelectRow();  // returns select obj row
  int col = waveFrame->getSelectCol();  // returns select obj col
  TR_DEBUG1 ( LWF_TOOL, BIT_22, 0, "dlog_stream_menu (%d)", number );
  SharedMemory::lock shmLock;
  switch ( number )
  {
      case 0 : case 1 : break; // unused...
      case 2 : // examine...
        {
	  EVW_WFDataLog *wfdlog = global_tsb->get_object(); 
	  if (( wfdlog ) && ( wfc_comm )) // do it.
            {
	      // which row ?? == row
              //int vsid = -1; // which vsid ??
	      int cycle = -1; // find cycle
	      char buffer[80];
	      IntArray row_streams(BASE_SHMINFO);
	      int max_strm = wfdlog->GetStreams( row, row_streams ); // get array of streams ...
	      if ( max_strm > 0 )  
		{
		  /*vsid =*/ wfdlog->GetVSegID ( row_streams[0] );  // get 1st streams header, time cache
                  sprintf ( buffer, "No Composite WaveformCell at row %d, cycle %d, no tools will be spawned.",
                            row, cycle );
                  UpdateStatus (buffer);
		}
	    }
	}
      break;    // Niro : Added missing break statement.
        case 3:  // backtrack scaling 4-1-97 VG
        {
           global_tsb->app_change_tpp( LastScaleGlobal ); 
	   global_tsb->app_update_draw_list();
	   global_tsb->horz_scrollbar_to_current_stats();  // 10-16-93 VG
        }
        break;
      case 4 : // Take as time @ cursor 4-13-94 VG
        {
            info_width = 0;
            if ( XtIsManaged ( rowInfoBox ) )
               XtCallCallbacks( rowInfoBox, XmNmapCallback, NULL );
            XtManageChild ( rowInfoBox );
        }
        break;
      case 5 : // all events
        {
            info_width = 1;  // all in stream ! 9-15-94 VG
            if ( XtIsManaged ( rowInfoBox ) )
               XtCallCallbacks( rowInfoBox, XmNmapCallback, NULL );
            XtManageChild ( rowInfoBox );
        }
        break;
      case 6 : // lock select marker to nearest event in the underlying stream.
        break;
      case 7 : XtManageChild ( markerBox );  break; // marker cascade box
      case 8:
	global_tsb->app_reset_user_markers( -1 ); // select markers
	global_tsb->app_update_draw_list( 2 );        
	break;
      case 9:
	global_tsb->app_reset_user_markers( 0); // all markers
	global_tsb->app_update_draw_list(2);        
	break;
      default: break;
  }
}

void cache_in ( char *filename )  // load a wfdatalog cache
{
   set_watch_cursor();

   SharedMemory::lock shmLock;

   int check_access = access ( filename, R_OK );
   if ( check_access == -1 )
   {
      char error_buff[2048];
      sprintf ( error_buff, "Can not read file %s, verify read permissions.", EV_NS(filename ));
      AlertStatus ( error_buff );
      return;  
   } 
   
   show_wfdatalog_editor ( NULL, NULL, NULL );  // switch the display

   char buffer[2047], name[48], path[1024], file[256];  // for seperation of file and path 
   int i = 0, length = 0, filestart = 0;

   for ( i=0; i<256; i++ ) file[i] = '\0';  // initialize 4-18-94 VG
   for ( i=0; i<1024; i++ ) path[i] = '\0';

   length = strlen (filename); 
   filestart = length-1;  // the starting point
   while ( filename[filestart] != '/' && filestart >= 0 ) filestart--;
   for ( i=0; i<filestart; i++ ) 
      path[i] = filename[i];     
   path[i] = '\0';

   for ( i=filestart+1; i<length; i++ )
     file[i - (filestart+1) ] = filename[i];
   file[i] = '\0';

   EVW_WFDataLog *Obj = NULL;

   sprintf ( name, "WFDataLog%03d", genNameCount++ );  // autogen object name

   while ( TR_SymbolExists ( name ) ) // 4-18-94 VG
   {
      sprintf ( name, "WFDataLog%03d", genNameCount++ );  // keep incrementing !!
   }

   sprintf ( buffer, "Loading Datalog Cache %s [%s] as %s", EV_NS(path), EV_NS(file), EV_NS(name ));
   UpdateStatus ( buffer ); // 8-4-93 VG

   EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
   EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
   XFlush(gcm->get_display());            // now flush that message out quickly

   Obj = new(BASE_SHMINFO) EVW_WFDataLog ( name, file, path );
   if ( Obj ){
     Obj->SetDigCtrl(ev_Dig_PatSetup);//AA. SPR148823
     datalog_holder->object_change_tool_own ( (BaseSymbol *)Obj );
   }

   EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
   EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                       // Note that we're sort of hacking this but, we want the flow tool
                                                       // to reread the subflow when this message is recieved
   XFlush(gcm->get_display());            // now flush that message out quickly
}

void cache_out ( char *filename )  // save a wfdatalog cache
{
   set_watch_cursor();
   int check_access = False;
   int has_contents = False;
   FILE *fp = NULL;

   fp = fopen( filename, "r" ); // 9-15-94 VG
   if ( fp )
   {
      has_contents = True;
      fclose(fp);
   }   

   if ( has_contents )
   {
      char error_buff[2048];
      sprintf ( error_buff, "file %s Exists.\nDo you want to overwrite it?", EV_NS(filename ));

      if (idialogcontext)
	if ( idialogcontext->QuestionDialog( error_buff, 2, "Yes", "No" ) == 1 )
	  {
	    UpdateStatus ( "Cancelling save of datalog file" );
	    return;  
	  }
   }

   fp = fopen( filename, "wb" );
   if ( fp )
   {
      check_access = True;
      fclose(fp);
   }   

   if ( check_access == False )
   {
      char error_buff[2048];
      sprintf ( error_buff, "Can not create file %s, verify write permissions.", EV_NS(filename ));
      AlertStatus ( error_buff  );
      return;  
   } 

   SharedMemory::lock shmLock;
   char path[1024], file[256];  // for seperation of file and path 
   int i = 0, length = 0, filestart = 0;

   for ( i=0; i<256; i++ ) file[i] = '\0';  // initialize 4-18-94 VG
   for ( i=0; i<1024; i++ ) path[i] = '\0';

   length = strlen (filename); 
   filestart = length-1;  // the starting point
   while ( filename[filestart] != '/' && filestart >= 0 ) filestart--;
   for ( i=0; i<filestart; i++ ) 
      path[i] = filename[i];     
   path[i] = '\0';

   for ( i=filestart+1; i<length; i++ )
     file[i - (filestart+1) ] = filename[i];
   file[i] = '\0';
   
   EVW_WFDataLog *wfdlog = global_tsb->get_object(); 
   if ( wfdlog && wfdlog->NumRows () > 0)
   {
      wfdlog->SaveToCache( file, path );
   }
}

void cancel_cache_ok ( Widget widget, XtPointer, XmFileSelectionBoxCallbackStruct * )  // 3-28-94 VG
{
   XtUnmanageChild ( widget );
}

void save_cache_ok ( Widget widget, XtPointer, XmFileSelectionBoxCallbackStruct *callback )
{
  char *text = NULL;
  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     SharedMemory::lock shmLock;
     if (*text) 
     {
	if ( evm_need_to_evaluate(text) ) 
        {
	    char *new_filename = evm_evaluate(text);
          cache_out ( new_filename );
	}
	else cache_out ( text );
     }
  }
  if ( text ) XtFree ( text );
  reset_tool_cursor ();
  XtUnmanageChild ( widget );
}

void load_cache_ok ( Widget widget, XtPointer, XmFileSelectionBoxCallbackStruct *callback )
{
  char *text = NULL;
  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     SharedMemory::lock shmLock;
     if (*text) 
     {
	if ( evm_need_to_evaluate(text) ) 
        {
	    char *new_filename = evm_evaluate(text);
            cache_in ( new_filename );
	}
	else cache_in ( text );
     }
  }
  if ( text ) XtFree ( text );
  reset_tool_cursor ();
  XtUnmanageChild ( widget );
}



