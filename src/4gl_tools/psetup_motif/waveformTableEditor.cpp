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
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h>
#include <Xm/Scale.h>

#ifndef WF_FORMATS_HXX
#endif

#ifndef VIRTARRAY_HXX
#endif

#ifndef _tool_frames_hxx_
#endif

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

#include <algorithm>
#include <sstream>
#include "ToolManager.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
using namespace LTXC::GUI;

ToolManager::LaunchPoint GetCharToolLaunchPoint()
{
    ToolManager* manager = ToolManager::GetInstance();
    if (!manager)
        throw std::runtime_error("No tool manager");

    manager->LoadConfigFiles();
    try
    {
        return manager->GetLaunchPoints("char_tool_launcher").front();
    }
    catch (std::exception &)
    {
    }
    return ToolManager::LaunchPoint("", "", "", "", "");
}

ToolManager::LaunchPoint myCharToolLaunchPoint = GetCharToolLaunchPoint();

WFRInheritanceDlg *pWFRInheritanceDlg = NULL;

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

extern void SetNumExtendedCycles(int); // 120890 06-13-2008 AE 

// sbadalya 152167 03-12-2014
extern void GetValidNames(ConstCharPtrArray &, std::vector<std::string> &, int items = -1);

void init_trans_map();
void draw_state( Display *dpy, Window win, GC gc, UTL_StateType state, int left,
                 long long int x1, long long int x2, int Hi, int Tri, int Lo, int fg );
void draw_transition ( Display *dpy, Window win, GC gc, GC dashgc, UTL_StateType before, 
                       UTL_StateType after, int center_x, int hi, int tri, int lo, 
                       int trans_width, int fg  );
void  draw_verticle(Display *dpy, Window win, GC gc, int x1, int Hi, int Lo, int fg ) ;

const char *WAVEFORM_TABLE_TITLE = "Waveform Table";

const std::string WAVEFORM_TABLE_TITLE_INHERIT = "Waveform Tables";

static PSET_CHOICE_STRING *gWFT_DIRECTION_STR = NULL;
static PSET_CHOICE_STRING *gWFT_ENTRY_STATES_STR = NULL;
static PSET_CHOICE_STRING *gWFT_DRV_STATES_STR = NULL;
static PSET_CHOICE_STRING *gWFT_CMP_STATES_STR = NULL;

static PSET_CHOICE_STRING *gTIMING_SHOW_EXPR_STR = NULL;
static PSET_CHOICE_STRING *gTIMING_SHOW_VALUE_STR = NULL;

static std::set<std::string> wftTimingCmdList; // ev_ShowExpr
static std::set<std::string> wftTimingValList; // ev_ShowValue

// pattern list's column number defines -- order is important!
const char WFT_ROW_HEADING_COL = 0;
const char WFT_ROW_NUMBER_COL = WFT_ROW_HEADING_COL+1;
const char WFT_PINS_COL = WFT_ROW_NUMBER_COL+1;
const char WFT_ALIAS_COL = WFT_PINS_COL+1;
const char WFT_DIRECTION_COL = WFT_ALIAS_COL+1;
const char WFT_FORMAT_COL = WFT_DIRECTION_COL + 1;

const char WFT_BEGIN_TIMING = WFT_FORMAT_COL+1;

const int WFT_DEFAULT_ROW_HEIGHT = 30;

// item number for the dynamic menus in the Format menu
// sbadalya 152167 03-10-2014
const int WFT_ALL_DRV_FORMAT_ITEM = 11;
const int WFT_ALL_CMP_FORMAT_ITEM = 18;

// static menus
const int WFT_NUM_MENU = 0;
const int WFT_TAG_MENU = WFT_NUM_MENU + 1;
const int WFT_PINS_MENU = WFT_TAG_MENU + 1;
const int WFT_ALIAS_MENU = WFT_PINS_MENU + 1;
const int WFT_DIRECTION_MENU = WFT_ALIAS_MENU + 1;
const int WFT_FORMAT_MENU = WFT_DIRECTION_MENU + 1;
const int WFT_TIMING_MENU = WFT_FORMAT_MENU + 1;
const int WFT_EVENT_STATES_MENU = WFT_TIMING_MENU + 1;
// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
//const int WFT_QUICKSHMOO_MENU = WFT_EVENT_STATES_MENU + 1;

// static submenus
const int WFT_ALIAS_SECTION_SUB_MENU = WFT_EVENT_STATES_MENU + 1; // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item. Changed from " = WFT_QUICKSHMOO_MENU + 1;" to " = WFT_EVENT_STATES_MENU + 1;"

// dynamic format menus
const int WFT_ALL_DRV_FORMATS_MENU = WFT_ALIAS_SECTION_SUB_MENU + 1;
const int WFT_ALL_CMP_FORMATS_MENU = WFT_ALL_DRV_FORMATS_MENU + 1;

// dynamic event states menu
const int WFT_ENTRY_STATES_MENU = WFT_ALL_CMP_FORMATS_MENU + 1;
const int WFT_DRIVE_STATES_MENU = WFT_ENTRY_STATES_MENU + 1;
const int WFT_COMPARE_STATES_MENU = WFT_DRIVE_STATES_MENU + 1;

const int DEFAULT_H_WFT_PERCENTAGE = 12;
const int DEFAULT_V_WFT_PERCENTAGE = 50;
const int DEFAULT_GRAHICS_WIDTH = 250;

const int WFT_CONTROL_SHEET_SIDE = 0;
const int WFT_MAIN_SHEETS_SIDE = 1;

const int WFT_SHEET_SIDE = 0;
const int WFT_GRAPHICS_SIDE = 1;

const int WFT_DEFAULT_MAX_COLUMNS = 13;
const int WFT_NUM_STATIC_COLS = 6;

// 120890 07-09-2008 AE begin
const int  C0_DASH_OFFSET = 4;
const int  T0C0_LABEL2_OFFSET = 11; 
const int  T0C0_HDR_Y_PADDING = (T0C0_LABEL2_OFFSET+1)/2;
// 120890 07-09-2008 AE end

/// \todo have to hook these up when the API is available
PSET_CHOICE_STRING * gTS_DRIVE_STR = NULL;
PSET_CHOICE_STRING * gTS_COMPARE_STR = NULL;

char trans_map[MAX_TRANS_VALUE + 1];
static int init_done = 0;

void DestroyWaveformTableChoice(PSET_CHOICE_STRING * choices)
{
    if(choices)
    {
        for(int ii = 0; ii < choices->num_strings; ii++)
        {
            if(choices->strings && choices->strings[ii])
            {
                delete [] choices->strings[ii];
            }
        }
        delete [] choices->strings;
        delete choices;
    }

}

int GetGraphicsRowHeight()
{
    if(graphicsRowHeight)
        return(graphicsRowHeight->GetValue());
    return(WFT_DEFAULT_ROW_HEIGHT);
}

int GetNumSections(UNO_WaveformTable *wft, int mainRow, int subRow = -1)
{
    int numSections = 0;

    if(wft)
    {
        SharedMemory::lock shmLock;

        for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
        {
            if(wft->HasSection(mainRow, subRow, (WS_Component)section))
            {
                numSections++;
            }
        }
    }

    return numSections;
}

WS_Component GetNextAvailableSection(UNO_WaveformTable *wft,
                                     int mainRow, int subRow = -1,
                                     WS_Component start_from = UNO_WaveformRow::WSC_FIRST_FMT)
{
    if(wft)
    {
        SharedMemory::lock shmLock;

        for(int section = start_from; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
        {
            if(wft->HasSection(mainRow, subRow, (WS_Component)section))
            {
                return (WS_Component)section;
            }
        }
    }

    return UNO_WaveformRow::WSC_LAST_FMT;
}

bool IsEventBased(UNO_WaveformTable *wft, int mainRow, int subRow)
{
    if(wft)
    {
        SharedMemory::lock shmLock;

        // check for both sections (DRV and CMP)
        for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
        {
            if(wft->HasSection(mainRow, subRow, (WS_Component)section))
            {
                const char *name = wft->GetRowCell(UNO_WaveformRow::WS_FORMAT, mainRow, subRow,
                                                   (WS_Component)section);
                if(name && strcmp(name, UNO_WaveformRow::EventBasedFormat()) == 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool IsCoorectVal(const char* pStr)
{
    return (pStr && *pStr != '\0' && *pStr != '?' && *pStr != ' ');
}

bool AddExprToTimingLists(const Expr *ee)
{
    bool bRet = false;

    if(ee)
    {
        std::pair<std::set<std::string>::iterator, bool> ret;

        const char *cmd_str = ee->DisplayCell(ev_ShowExpr);
        const char *val_str = ee->DisplayCell(ev_ShowValue);

        if(IsCoorectVal(cmd_str))
        {
            ret = wftTimingCmdList.insert(std::string(cmd_str));
            bRet |= ret.second;
        }

        if(IsCoorectVal(val_str))
        {
            ret = wftTimingValList.insert(std::string(val_str));
            bRet |= ret.second;
        }
    }

    return bRet;
}

void RebuildTimingChoiceList(std::set<std::string> &timingList, PSET_CHOICE_STRING **choice)
{
    DestroyWaveformTableChoice(*choice);

    std::set<std::string>::iterator it;

    *choice = new PSET_CHOICE_STRING;
    memset(*choice, 0, sizeof(PSET_CHOICE_STRING));

    (*choice)->num_strings = timingList.size();
    if((*choice)->num_strings > 0)
    {
        (*choice)->strings = new char *[(*choice)->num_strings + 1];
        memset((*choice)->strings, 0, sizeof(char*)*(*choice)->num_strings + 1);

        int counter = 0;

        for( it = timingList.begin(); it != timingList.end(); ++it)
        {
            (*choice)->strings[counter] = SHStrDup((*it).c_str());
            ++counter;
        }
    }
}

void FillTimingLists(UNO_WaveformTable *wft)
{
    DestroyWaveformTableChoice(gTIMING_SHOW_EXPR_STR);
    gTIMING_SHOW_EXPR_STR = NULL;
    DestroyWaveformTableChoice(gTIMING_SHOW_VALUE_STR);
    gTIMING_SHOW_VALUE_STR = NULL;

    wftTimingCmdList.clear();
    wftTimingValList.clear();

    if(wft == NULL) { return; }

    SharedMemory::lock shmLock;
    int m_num_main_rows = wft->GetNumMainRows();

    for(int main_row = 0; main_row < m_num_main_rows; main_row++)
    {
        for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
        {
            if(wft->HasSection(main_row, -1, (WS_Component)section))
            {
                int max_edges = wft->GetNumMarkerEvents(main_row, -1, (WS_Component)section);
                for(int edge_idx = 0; edge_idx < max_edges; edge_idx++)
                {
                    AddExprToTimingLists(wft->GetTimingExpr(main_row, -1,
                                                            (WS_Component)section, edge_idx));
                }
            }
        }

        if(wft->ContainsPinGroup(main_row))
        {
            int num_sub_rows = wft->GetNumSubRows(main_row);

            for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
            {
                for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
                {
                    if(wft->HasSection(main_row, sub_row, (WS_Component)section))
                    {
                        int max_edges = wft->GetNumMarkerEvents(main_row, sub_row, (WS_Component)section);
                        for(int edge_idx = 0; edge_idx < max_edges; edge_idx++)
                        {
                            AddExprToTimingLists(wft->GetTimingExpr(main_row, sub_row,
                                                                    (WS_Component)section, edge_idx));
                        }
                    }
                }
            } // for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
        } // if(wft->ContainsPinGroup(main_row))
    }// for(int main_row = 0; main_row < m_num_main_rows; main_row++)

    // T0, C0...Cn
    for(int clk_idx = Clocking::T0; clk_idx < Clocking::MaxClock; clk_idx++)
    {
        AddExprToTimingLists(wft->GetPeriodExpr(Clocking::Clock(clk_idx), PeriodInfo::Base));
    }

    RebuildTimingChoiceList(wftTimingCmdList, &gTIMING_SHOW_EXPR_STR);
    RebuildTimingChoiceList(wftTimingValList, &gTIMING_SHOW_VALUE_STR);
}

/// returns True if cell doesn't exist or is read only. Otherwise, false.
Boolean isReadOnly(CacheCell * cell)
{
    if(cell == NULL){return True;}

    const SHStyleData * style = cell->FetchCellStyle();
    if(style == NULL){return False;}

    return style->flags & SH_READ_ONLY;
}

// M2 mouse wheel support for graphics sheet
// as far as XSendEvent doesn't work (mouse_event_handler), for temp solution
// copy/paste from ev_motif_comon.cxx
static void mouseScroll(Widget, XtPointer client_data, XEvent *event)
{
  Widget scrollbar = (Widget)client_data;
  int value_return = 0;
  int slider_size_return = 0;
  int increment_return = 0;
  int page_increment_return = 0;
  int count = 0;
  int step = 0;
  
  // protect our pointers a little.
  if ( scrollbar == NULL || event == NULL ) return; 
  if ( !XmIsScrollBar(scrollbar) ) return; 
  
  // get values for the scrollbar state
  XmScrollBarGetValues ( scrollbar,           // widget
                         &value_return,        // Returns the ScrollBars slider position 
                         &slider_size_return,  // size of the slider 
                         &increment_return,    // amount of increment and decrement
                         &page_increment_return); // amount of page increment and decrement 
  
  // calculate the step wide according to the pressed keys 
  if ( event->xbutton.state & ShiftMask ) // shift == single step
      step = 1; 
  else if ( event->xbutton.state & ControlMask ) // ctrl = page
      step = page_increment_return; 
  else // without a pressed key, the scrollwidth is 1/2 page...
  {
      // step = page_increment_return >> 1;  (yeah, under ideal conditions...)
      step = (page_increment_return/4);  // may want to adjust this number
      if (step == 0) step = 1; // fallback for calculation failure
  }
  
  if ( event->xbutton.button == Button4 )
  {
      value_return -= step;
      if ( value_return < 0 )
          value_return = 0;
  }
  else if ( event->xbutton.button == Button5 )
  { // and the max value for increment
      XtVaGetValues(scrollbar, XmNmaximum, &count, NULL);
      value_return += step;
      if ( value_return > count - slider_size_return )
          value_return = count - slider_size_return;
  }

  // finally perform scrolling with the calculated step
  if ( event->xbutton.button == Button4
       || event->xbutton.button == Button5 )
  {
      XmScrollBarSetValues (scrollbar,              // widget
                            value_return,           // value
                            slider_size_return,     // slider_size
                            increment_return,       // increment
                            page_increment_return,  // page increment
                            True);                  // call notify callbacks 
  }
}

/**********************************************************
* *
* *
* *       W A V E F O R M T A B L E    S H E E T  I N T E R F A C E
* *
* *
**********************************************************/
const int WFTCONTROL_CLK_MENU = 0;
// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
//const int WFTCONTROL_QUICKSHMOO_MENU = WFTCONTROL_CLK_MENU + 1;

WFTControlSheet::WFTControlSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                               int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, WFT_CTRL_COLS_NUMBER), m_adapter(NULL), m_spec_finder(NULL)
{
    m_adapter = new  ViewSheetAdapter();

    // an override the user's settings or you might not see a change
    //SetColMinWidth(40, True, 0,INT_MAX, False,True);
    SetBestGuessColWidths();

    m_paste_handler = new SHPasteHandler(this);
    SetPasteHandler(m_paste_handler);

    SetScrollRow(1);

    m_popup_menu = create_popup_menu();
}

WFTControlSheet::~WFTControlSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}

void WFTControlSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

void WFTControlSheet::SetBestGuessColWidths()
{
    int * minWidths = new int[WFT_CTRL_COLS_NUMBER + 1];
    memset(minWidths, 0, sizeof(int)*(WFT_CTRL_COLS_NUMBER + 1));

    minWidths[WFT_CTRL_CLK_T0_COL] = minWidths[WFT_CTRL_CLK_Cn_COL] = 35;
    minWidths[WFT_CTRL_UVALUE_T0_COL] = minWidths[WFT_CTRL_FREQ_T0_COL] =
        minWidths[WFT_CTRL_PERIOD_T0_COL] = minWidths[WFT_CTRL_UVALUE_Cn_COL] =
        minWidths[WFT_CTRL_FREQ_Cn_COL] = minWidths[WFT_CTRL_PERIOD_Cn_COL] = 90;

    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, True,True);
}

Boolean WFTControlSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    if(entry_id == OUTLINE_CUT_MENU_ID  || entry_id == OUTLINE_COPY_MENU_ID || entry_id == OUTLINE_PASTE_MENU_ID)
    {
        return False;
    }

    int selection_type = HasSelection();
    // fprintf (stderr, "selection_type = %d ", selection_type);
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WFTControlSheet::IsAllowed(%d) selection_type = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(toRow != fromRow || toCol != fromCol)
    {
        return False;
    }
    ss_row = fromRow;
    ss_col = fromCol;

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "WFTControlSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WFTControlSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);


    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = spare1 & PS_IS_READ_ONLY;

    if (entry_id == COPY_MENU_ID && !bEmpty)
    {
        return True;
    }

    if (!bReadOnly)
    {
        if (entry_id == PASTE_MENU_ID || (entry_id == CUT_MENU_ID && !bEmpty))
        {
            return True;
        }
    }

    return False;
}

evm_multimenu * WFTControlSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 2 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( WFTCONTROL_CLK_MENU, "wftClockMenu", (XtCallbackProc)WFTControlSheet::do_t0_menu);
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu( WFTCONTROL_QUICKSHMOO_MENU, "quickshmoo", (XtCallbackProc)WFTControlSheet::menu_shmoo);

    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmTITLE  ); // 0 T0 Operations
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 8 Paste
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );    
    //menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmCASCADEBUTTON, True, False, WFTCONTROL_QUICKSHMOO_MENU, 0 ); // 10 Add to Shmoo Setup

    //menu_control->add_menu_entry( WFTCONTROL_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 0 X
    //menu_control->add_menu_entry( WFTCONTROL_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 1 Y
    //menu_control->add_menu_entry( WFTCONTROL_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 2 Z

    return menu_control;
}
/***
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmTITLE  ); // 0 Timing Operations
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 8 Paste
*/
void WFTControlSheet::do_t0_menu( Widget w, XtPointer client_data, XtPointer)
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WFTControlSheet *page = ( WFTControlSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }

     SharedMemory::lock shmLock;
     TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         case 2: // Find Spec Param...
            page->invokeSpecParamFinder(ss_row, ss_col);
            break;

         case 3: // Expr...
            page->spawnExprTool(ss_row, ss_col);
            break;

         case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 7: // copy Expr Name
             page->CopyExprNameToClipboard(ss_row, ss_col);
            break;

        case 8: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;
    }
}

// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
/*void WFTControlSheet::menu_shmoo(Widget widget, XtPointer client, XtPointer)
{
    SharedMemory::lock shmLock;
    int number = (int)client;
    WFTControlSheet* page = static_cast<WFTControlSheet*>(evm_get_info_pointer(widget));

    TR_DEBUG1(PSET_TOOL, BIT_2, 0, "WFTControlSheet::menu_shmoo(%d)", number);

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }

    Expr * targetExpr = page->getCellExpr(ss_row, ss_col);
    if (!targetExpr)
        return;

    Expr * maxExpr = page->getCellExpr(1, WFT_CTRL_PERIOD_T0_COL);
    if (!maxExpr)
        return;

    std::string targetName = targetExpr->GetName() ? : "";
    std::string maxName = maxExpr->GetName() ? : "";

    std::stringstream charMessage;
    switch (number)
    {
        case 0: charMessage << 'X'; break;
        case 1: charMessage << 'Y'; break;
        case 2: charMessage << 'Z'; break;
    }

    charMessage << "," << targetName
                << ",0s"
                << "," << maxName
                << ",,";

    try
    {
        myCharToolLaunchPoint.LaunchTool();
        myCharToolLaunchPoint.Message(charMessage.str());
    }
    catch(std::exception&)
    {
    }
} 
*/ 

int WFTControlSheet::columnToWFTControlMenu(int mous_col)
{
    if( mous_col == WFT_CTRL_UVALUE_T0_COL || mous_col == WFT_CTRL_UVALUE_Cn_COL )
    {
        return WFTCONTROL_CLK_MENU;
    }

    return MULTIMENU_DEFAULT;
}

/// \todo WFTControlSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo WFTControlSheet::PostBGMenu for now, menus only work on individual columns
void WFTControlSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if((mouse_row != 0 || mouse_col != 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {          
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;              
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;
        }

        // for now until we get a final answer, the column must match - exception the row column
        if(fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToWFTControlMenu(mouse_col);

        if(menu_to_use == WFTCONTROL_CLK_MENU)
        {
            setupMenu(mouse_row, mouse_col);
        }
    }
    if(m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}
/**
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmTITLE  ); // 0 T0 Operations
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( WFTCONTROL_CLK_MENU, XmPUSHBUTTON ); // 8 Paste
*/
void WFTControlSheet::setupMenu(int ss_row, int ss_col)
{
    int menu = WFTCONTROL_CLK_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep
 
    m_popup_menu->disable_menu_entry(menu, 2); //Find
    m_popup_menu->disable_menu_entry(menu, 3); //Expr

    m_popup_menu->disable_menu_entry(menu, 5); // cut
    m_popup_menu->disable_menu_entry(menu, 6); // copy 
    m_popup_menu->disable_menu_entry(menu, 7); // copy Expr Name
    m_popup_menu->disable_menu_entry(menu, 8); // paste
    m_popup_menu->disable_menu_entry(menu, 10); // Add to Shmoo Setup

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = spare1 & PS_IS_READ_ONLY;

    // if you're not empty
    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
        m_popup_menu->enable_menu_entry(menu, 7); // copy Expr Name
        m_popup_menu->enable_menu_entry(menu, 10); // Add to Shmoo Setup
    }

    if(!bReadOnly)
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,5); // Cut
        }

        m_popup_menu->enable_menu_entry(menu, 8); // paste

        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu, 2); //Find
            m_popup_menu->enable_menu_entry(menu, 3); //Expr
        }
    }
}

void WFTControlSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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

// timing relationships to another period
void WFTControlSheet::CtrlMouseLEvent(int ss_row, int ss_col, XEvent *event)
{
    int row = 0, col = 0, tr = 0, tc = 0;
    if ( !SelectedCells(row, col, tr, tc) )
    {
        if ( !EntryCell(row, col) )
        {
            return;
        }

        tr = row;
        tc = col;
    }

    if(tr != row || tc != col ||
       row <=0 || row >= NRows() ||
       (col != WFT_CTRL_UVALUE_T0_COL && col != WFT_CTRL_UVALUE_Cn_COL) ||
       m_adapter == NULL || isReadOnly(m_adapter->GetCell(row, col)))
    {
        return;
    }

    if(ss_row > 0 && ss_row < NRows() &&
       (ss_col == WFT_CTRL_UVALUE_T0_COL || ss_col == WFT_CTRL_UVALUE_Cn_COL))
    {
        SharedMemory::lock shmLock;

        Expr *expr_ptr = getCellExpr(ss_row, ss_col);
        if(expr_ptr && expr_ptr->GetName() )
        {
            SetCellText(row, col, expr_ptr->GetName());
        }
    }
}

int WFTControlSheet::GetNumOfObjectRows()
{
    return  4; // T0/C0, C1, C2, C3
}

int WFTControlSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows() + 1; // add Heading col
}

int WFTControlSheet::GetNumOfObjectCols()
{
    return WFT_CTRL_COLS_NUMBER;
}

int WFTControlSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

const char * WFTControlSheet::getColumnHeading(int ss_col)
{

    switch(ss_col)
    {
        case WFT_CTRL_CLK_T0_COL:
        case WFT_CTRL_CLK_Cn_COL:
            return "Clock";
        case WFT_CTRL_UVALUE_T0_COL:
        case WFT_CTRL_UVALUE_Cn_COL:
            return "User Value";
        case WFT_CTRL_FREQ_T0_COL:
        case WFT_CTRL_FREQ_Cn_COL:
            return "Frequency";
        case WFT_CTRL_PERIOD_T0_COL:
        case WFT_CTRL_PERIOD_Cn_COL:
            return "Period";
        default:
            break;
    }
    return("Unknown column");
}

/// Get the context for the visible spreadsheet row
const EW_Context * WFTControlSheet::getRowContext(int )
{
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view)
    {
        return(view->GetRootContext());
    }
    return(NULL);
}
// callback pulls the data from the spec finder
void WFTControlSheet::spec_finder_cb( Widget, XtPointer client, XtPointer )
{
    PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
    if(activeEd == NULL || activeEd->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR)
    {
        psetToolApp->AlertStatus("The current editor does not support adding parameters to WaveformTables.");
        return; // do nothing
    }
    WaveformTableEditor * wftEd = (WaveformTableEditor*)activeEd;
    WFTControlSheet * page = (WFTControlSheet*)wftEd->GetControlSheet();
    if(page == NULL){return; /* internal error and means something is corrupt... should never happen */}

    spec_finder *sf = (spec_finder*)client;
    char *string = sf->get_spec_value();

    char param[OBJECT_NAME_LENGTH*2], junk[OBJECT_NAME_LENGTH*2];
    memset( param, 0, sizeof(param));
    memset( junk, 0, sizeof(junk));    

    if ( string && *string )
    {
        // break the string into its composite parts
        TR_DEBUG1 ( PSET_TOOL, BIT_22, 0, " spec_finder_cb() = %s", string);
        sscanf ( string, "%512s %512s", param, junk );
    }

    int ss_row = 0, ss_col = 0;
    if(!page->EntryCell(ss_row, ss_col))
    {
        page->UpdateStatus("No cell is selected.");
    }
    else
    {
        page->SetCellText(ss_row, ss_col, param);
    }
    if ( string )
    {
        XtFree(string);
        string = NULL;
    }
}
void WFTControlSheet::invokeSpecParamFinder(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    if ( m_spec_finder == NULL )
    {
        m_spec_finder = new spec_finder;
    }
    m_spec_finder->manage (GetWidget(), expr_ptr, (XtCallbackProc)spec_finder_cb);
}
void WFTControlSheet::AbortDialogs()
{
    if(m_spec_finder)
    {
        Widget dlog = m_spec_finder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtUnmanageChild(dlog);
        }
    }
}

void WFTControlSheet::DisableDialogs(Boolean enable)
{
    if(m_spec_finder)
    {
        Widget dlog = m_spec_finder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtSetSensitive( XmSelectionBoxGetChild( dlog, XmDIALOG_OK_BUTTON), enable);
        }
    }
}

void WFTControlSheet::CopyExprNameToClipboard(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    EV_String evs;
    if(expr_ptr)
    {
        SharedMemory::lock shmLock;

        evs.sprintf("ExprName = %s", EV_NS(expr_ptr->GetName()));
        if(expr_ptr->GetName())
        {
            // Use the XmClipboard routines to copy the text to the clipboard.
            // If errors occur, just give up.
            long itemID = 0;
            XmString s;
            int stat = XmClipboardStartCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                            s=XmStringCreateSimple((char*)"enVisionSpreadsheet"),
                                            XtLastTimestampProcessed(XtDisplay(GetWidget())), (Widget)GetWidget(), NULL,
                                            &itemID);
            XmStringFree(s);

            if (stat != ClipboardSuccess) return;
            if (XmClipboardCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID, (char *)"STRING",
                    (XtPointer)expr_ptr->GetName(), strlen(expr_ptr->GetName()), 0, NULL) != ClipboardSuccess) {
                return;
            }
            XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
        }
    }
    else
    {
        evs.sprintf("No expression was found.");
    }
    UpdateStatus(evs.getSafeString());

}

Expr* WFTControlSheet::getCellExpr(int ss_row, int ss_col)
{
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext *)getRowContext(0);
    UNO_WaveformTable *wft = GetWaveformTableObject(wftRowCxt);
    if(wft)
    {
        DataField field;
        Clocking::Clock type;

        if(getDataField(ss_col, field) && getClockType(ss_row, ss_col, type))
        {
            SharedMemory::lock shmLock;
            return (Expr*)wft->GetPeriodExpr(type, field);
        }
    }

    return NULL;
}

bool WFTControlSheet::getClockType(int ss_row, int ss_col, Clocking::Clock &type)
{
    type = Clocking::NoClock;

    if(ss_row == 1 && ss_col >= WFT_CTRL_CLK_T0_COL && ss_col <= WFT_CTRL_PERIOD_T0_COL)
    {
        type = Clocking::T0;
    }
    else if(ss_row > 0 && ss_col >= WFT_CTRL_CLK_Cn_COL && ss_col <= WFT_CTRL_PERIOD_Cn_COL)
    {
        type = Clocking::Clock(Clocking::T0 + ss_row); // C0...Cn
    }

    return type != Clocking::NoClock;
}

bool WFTControlSheet::getDataField(int ss_col, DataField &field)
{
    bool ret_value = false;

    switch(ss_col)
    {
    case WFT_CTRL_UVALUE_T0_COL:
    case WFT_CTRL_UVALUE_Cn_COL:
        field = PeriodInfo::Base;
        ret_value = true;
        break;
    case WFT_CTRL_FREQ_T0_COL:
    case WFT_CTRL_FREQ_Cn_COL:
        field = PeriodInfo::Freq;
        ret_value = true;
        break;
    case WFT_CTRL_PERIOD_T0_COL:
    case WFT_CTRL_PERIOD_Cn_COL:
        field = PeriodInfo::Period;
        ret_value = true;
        break;
    default:
        break;
    }

    return ret_value;
}

void WFTControlSheet::spawnExprTool(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    EV_String evs;
    if(expr_ptr)
    {
        evs.sprintf("ExprName = %s", EV_NS(expr_ptr->GetName()));
        if ( expr_comm)
        {
            expr_comm->examine_object( expr_ptr );
             psetToolApp->SetWatchCursor(True);
        }
    }
    else
    {
        evs.sprintf("No expression was found.");
    }
    UpdateStatus(evs.getSafeString());
}



// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void WFTControlSheet::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){
        return;
    }
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    // we should get the root w/ this guy
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(0);
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL){return;}

    shJustifyType eJustType = (ss_row == 0) ? SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;

    int spare_1 = PS_IS_DEFAULT;

    if(ss_row == 0)
    {
        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
        Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        spare_1 |= PS_IS_READ_ONLY;
    }
    else if(ss_row > 0 && ss_row < NRows())
    {
        Clocking::Clock type;
        Boolean bSuccess = getClockType(ss_row, ss_col, type);
        if(bSuccess)
        {
            if(ss_col == WFT_CTRL_CLK_T0_COL || ss_col == WFT_CTRL_CLK_Cn_COL)
            {
                EV_String buf;
                if(type == Clocking::T0)
                {
                    buf.sprintf("T0");
                }
                else
                {
                    buf.sprintf("C%d", int(type - Clocking::C0));
                }
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf.getSafeString())));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buf.getSafeString())));

                spare_1 |= PS_IS_READ_ONLY;
            }
            else
            {
                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(EXPR_BUILDER));
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_EXPR_CELL));

                DataField field;
                if(getDataField(ss_col, field))
                {
                    SharedMemory::lock shmLock;
                    const Expr * ee = wft->GetPeriodExpr(type, field);
                    builder.FishExpr((Expr*)ee, app->GetDisplayMode());
                }
            }
        }

        // we're not editable then
        if ((ss_col != WFT_CTRL_UVALUE_T0_COL || ss_row != 1) && ss_col != WFT_CTRL_UVALUE_Cn_COL)
        {
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT|SH_READ_ONLY));

            Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

            spare_1 |= PS_IS_READ_ONLY;
        }

        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
    } // else if(ss_row > 0 && ss_row < NRows())

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

Boolean WFTControlSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent)
{
    evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;

    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if ( got == NULL && text && *text == '\0' ) // object string is NULL, 
    {
        return True; // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) 
        {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    // set up the context of the edit here
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(0);
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return True; }

    if( ss_row > 0 && ss_row < NRows() &&
        (ss_col == WFT_CTRL_UVALUE_T0_COL || ss_col == WFT_CTRL_UVALUE_Cn_COL) )
    {
        Clocking::Clock type;

        if(getClockType(ss_row, ss_col, type))
        {
            // What are we operating on?
            SharedMemory::lock shmLock;

            bool isSuccess = wft->SetPeriodValue(type, text);
            if(!isSuccess)
            {
                EV_String msg;
                msg.sprintf("Failed to set User Value to \"%s\"", text);
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                signal_list *signal_data = NULL;
                WaveformTableEditor* ed = (WaveformTableEditor*)GetEditor();
                if(ed)
                {
                    signal_data = ed->GetSignalList();
                }
                if( signal_data != NULL)
                {
                    /// \todo FIXME this should be fixed to calculate the T0 and Cn from
                    /// the signal data if the expressions haven't been provided.
                    const Expr * ee = wft->GetPeriodExpr(Clocking::T0, PeriodInfo::Period);
                    if(ee && ee->GetValue(siteNumber)> 0.0){          // 120975 06-11-2008 AE - pass in siteNumber
                            signal_data->SetT0(ee->GetValue(siteNumber)); // 120975 06-11-2008 AE - pass in siteNumber
                        }
                        else {
                            signal_data->SetT0(TR_NO_FLOAT);
                        }
                    ed->UpdateMainTable(); // zap, rebuildsignallist, updategraphics
                    //ed->UpdateGraphics(True);
                } // if( signal_data != NULL)
            } // Success
        } // if(getClockType(ss_row, ss_col, type))
    } // ss_col == WFT_CTRL_UVALUE_FIRST_COL || ss_col == WFT_CTRL_UVALUE_SECOND_COL
    zapCache();
    RedrawAll();

    return(True);
}

const char* WFTControlSheet::getCellObjectText(int ss_row, int ss_col, 
                                              ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

/// Get the applications waveform table view data
/// \todo we may have more than 1 view for the waveform tables... haven't dealt w/ that yet
WaveformTableInternalViewData * WFTControlSheet::getWaveformTableViewData()
{
    WaveformTableEditor * ed = (WaveformTableEditor*)GetEditor();
    if(ed == NULL){return NULL;}

    EW_Context * cxt = ed->GetContext();
    if(cxt == NULL){return NULL;}

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return NULL;}

    return (WaveformTableInternalViewData*)app->GetViewData(EW_WAVEFORM_TABLE_EDITOR, cxt->m_name);
}


/**********************************************************
* *
* *
* *       W A V E F O R M T A B L E    S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

WaveformTableSheet::WaveformTableSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                           int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, 1), m_adapter(NULL), m_graphicsSheet(NULL), 
    m_signal_list(NULL), m_spec_finder(NULL), specFinderExpr(NULL), // sbadalya 151314 02-10-2014
    m_mode(-1), m_bFormatChangesSerialization(false), m_pAliasSelector(NULL)
{
    m_adapter = new  TSViewSheetAdapter();
    m_signal_list = new signal_list();

    // an override the user's settings or you might not see a change
    SetColMinWidth(40, True, 0,INT_MAX, False,True);

    adjustRows(False);

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();

    fillStatesSubMenu(WFT_ENTRY_STATES_MENU, getStatesChoice(evwft_InvalidFormat, true));
    fillStatesSubMenu(WFT_DRIVE_STATES_MENU, getStatesChoice(evwft_DriveFormat, false));
    fillStatesSubMenu(WFT_COMPARE_STATES_MENU, getStatesChoice(evwft_CompareFormat, false));

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(1);
}

void WaveformTableSheet::Unhide()
{
    SetRowHeight(GetGraphicsRowHeight(), True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

WaveformTableSheet::~WaveformTableSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    if(m_graphicsSheet)
    {
        Widget wid = m_graphicsSheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_graphicsSheet;
        m_graphicsSheet = NULL;
    }
    if(m_signal_list)
    {
        delete m_signal_list;
        m_signal_list = NULL;
    }

    if(m_pAliasSelector) delete m_pAliasSelector;

    // sbadalya 151314 02-10-2014
    if (specFinderExpr)
    {
        SharedMemory::lock shmLock;
        delete specFinderExpr;
    }
}

/** CanAutoAddRow: virtual function that allows the concrete spreadsheet to 
 * say whether or not it can automatically add a row.
 */
Boolean WaveformTableSheet::CanAutoAddRow(int row, int )
{
    return(row == NRows()-1);
}
/** CanAutoAddCol: virtual function that allows the concrete spreadsheet to 
 * say whether or not it can automatically add a col.
 */
Boolean WaveformTableSheet::CanAutoAddCol(int , int )
{
    return(False);
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int WaveformTableSheet::GetNumOfObjectRows()
{
    WaveformTableInternalViewData * viewData = getWaveformTableViewData();
    if(viewData)
    {
        return(viewData->GetNumVisible());
    }
    return(0);
}


// returns the number of columns in the object. returns 0 if no object found;
int WaveformTableSheet::GetNumOfObjectCols()
{
    WaveformTableInternalViewData * viewData = getWaveformTableViewData();
    if(viewData)
    {
        return(viewData->GetNumColumns());
    }
    return(13);
}

int WaveformTableSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

int WaveformTableSheet::GetNumMainRows()
{
    WaveformTableInternalViewData * viewData = getWaveformTableViewData();
    if(viewData){ return viewData->GetNumMainRows();}
    return(0);
}

// how many categories do we have?
Boolean WaveformTableSheet::calculate_internals()
{
    return(True);
}
evWaveformFormatType WaveformTableSheet::getRowFormatType(int ss_row)
{
    CacheCell * cell = m_adapter->GetCell(ss_row, WFT_FORMAT_COL);
    if(cell && cell->GetSpare1() & PS_IS_DRIVE_TYPE)
    {
        return evwft_DriveFormat;
    }
    return evwft_CompareFormat;
}

PSET_CHOICE_STRING * WaveformTableSheet::getDirectionChoice()
{
    if(gWFT_DIRECTION_STR == NULL)
    {
        gWFT_DIRECTION_STR = new PSET_CHOICE_STRING;
        memset(gWFT_DIRECTION_STR, 0, sizeof(PSET_CHOICE_STRING));

        gWFT_DIRECTION_STR->num_strings = UNWF_LAST - 1; // exclude UNWF_IO_INVALID
        if(gWFT_DIRECTION_STR->num_strings>0)
        {
            gWFT_DIRECTION_STR->strings = new char *[gWFT_DIRECTION_STR->num_strings+1];
            memset(gWFT_DIRECTION_STR->strings, 0, sizeof(char*)*gWFT_DIRECTION_STR->num_strings+1);

            for(int ii = 0; ii < gWFT_DIRECTION_STR->num_strings; ii++)
            {
              gWFT_DIRECTION_STR->strings[ii] =
                    SHStrDup(UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_VARIATION(UNWF_IO_UNIDIRECT + ii)));
            }
        }
    }

    return gWFT_DIRECTION_STR;
}

PSET_CHOICE_STRING * WaveformTableSheet::getTimingChoice()
{
    if(gTIMING_SHOW_EXPR_STR == NULL || gTIMING_SHOW_VALUE_STR == NULL)
    {
        WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(0);
        UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
        FillTimingLists(wft);
    }

    PSET_CHOICE_STRING *ret_value = NULL;

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app)
    {
        ev_ExprDisplayMode displayMode = app->GetDisplayMode();

        switch(displayMode)
        {
            case ev_ShowExpr:
                ret_value = gTIMING_SHOW_EXPR_STR;
                break;
            default:
                ret_value = gTIMING_SHOW_VALUE_STR;
                break;
        }
    }

    return ret_value;
}

PSET_CHOICE_STRING * WaveformTableSheet::getStatesChoice(evWaveformFormatType which, bool bEntry)
{
    PSET_CHOICE_STRING * choices = NULL;

    if(bEntry)
    {
        if(gWFT_ENTRY_STATES_STR == NULL)
        {
            gWFT_ENTRY_STATES_STR = makeFormatChoice(which, bEntry);
        }

        choices = gWFT_ENTRY_STATES_STR;
    }
    else if(which == evwft_DriveFormat)
    {
        if(gWFT_DRV_STATES_STR == NULL)
        {
            gWFT_DRV_STATES_STR = makeFormatChoice(which);
        }

        choices = gWFT_DRV_STATES_STR;
    }
    else if(which == evwft_CompareFormat)
    {
        if(gWFT_CMP_STATES_STR == NULL)
        {
            gWFT_CMP_STATES_STR = makeFormatChoice(which);
        }

        choices = gWFT_CMP_STATES_STR;
    }

    return(choices);
}

/// caller must release memory when done.
PSET_CHOICE_STRING * WaveformTableSheet::makeFormatChoice(evWaveformFormatType which, bool bEntry)
{
    PSET_CHOICE_STRING * choices = NULL;
    std::vector<const char *> state_list;

    if(bEntry)
    {
        UTLEventState::GetEntryStates(state_list, false);
    }
    else if(which == evwft_DriveFormat)
    {
        UTLEventState::GetDriveStates(state_list, false);
    }
    else if(which == evwft_CompareFormat)
    {
        UTLEventState::GetCompareStates(state_list, false);
    }

    int size = state_list.size();

    if(size > 0)
    {
        choices = new PSET_CHOICE_STRING;
        memset(choices, 0, sizeof(PSET_CHOICE_STRING));

        choices->num_strings = size;

        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

        for(int ii = 0; ii < choices->num_strings; ii++)
        {
            choices->strings[ii] = SHStrDup(state_list[ii]);
        }
    }

    return(choices);
}

void WaveformTableSheet::fillStatesSubMenu(int smenu, PSET_CHOICE_STRING *choices)
{
    if(m_popup_menu && choices)
    {
        for(int button = 0; button < choices->num_strings; button++ )
        {
            m_popup_menu->add_menu_entry( smenu, XmPUSHBUTTON, True, False,
                                          -1, 0, choices->strings[button] ); 
        }
    }
}

void WaveformTableSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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

            WS_DataFields field = getWaveformTableField(ss_row, ss_col);
            bool bLabel = isLabelRow(ss_row);

            if(!(cell_style->flagsToSet & SH_READ_ONLY))
            {
                // sbadalya 152167 03-10-2014
                PSET_CHOICE_STRING * choices = NULL;

                if(field == UNO_WaveformRow::WS_IOFORMAT && bLabel)
                {
                    choices = getDirectionChoice();
                }
                else if(field == UNO_WaveformRow::WS_TIMING_EDGE) // type ahead
                {
                    choices = getTimingChoice();
                }
                else if(field == UNO_WaveformRow::WS_TIMING_LABEL)
                {
                    choices = getStatesChoice(getRowFormatType(ss_row), getWaveformTableEdge(ss_col) == 0);
                }

                if(choices && choices->num_strings > 0 && choices->strings)
                {
                    style->changeChoiceList((const char**)choices->strings,
                                            choices->num_strings, False);
                }
            }
        }
    }
}

void WaveformTableSheet::InsertWFTRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        InsertRows(toRow - fromRow, fromRow, False,-1, NULL,True);
        ProcessInsertRows(toRow-fromRow, fromRow);
    }
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
}

void WaveformTableSheet::AppendWFTRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    int nRowsToProcess = toRow - fromRow;
    if(nRowsToProcess > 0)
    {
        InsertRows(nRowsToProcess, NRows()-1, False, -1, NULL,True);
        insertRows(fromRow, fromRow+nRowsToProcess, True);
        UpdateDisplay();
        FlushContents();
    }
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
}

void WaveformTableSheet::DeleteWFTRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        // don't use the built in process to delete and undo as it does tab deliminated undos
        DeleteRows(toRow - fromRow, fromRow, False, -1, NULL, True);
        ProcessDeleteRows(toRow-fromRow, fromRow);
    }

    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
}

// does not include toRow
void WaveformTableSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    WaveformTableRowContext *wftRootCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)getRowContext(fromRow);
    if(wftViewCxt == NULL) { return; }

    psetToolApp->SetWatchCursor(True);

    // only do this on main rows
    if(wftViewCxt == NULL || wftViewCxt->GetSubRow() == -1)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;

            SharedMemory::lock shmLock;
            int atRow = fromMainRow;
            if(atEnd) atRow++;

            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG4( PSET_TOOL, BIT_11, 0, "WaveformTableSheet::insertRows(%d, %d, %d) main_row = (%d)", 
                           fromRow, toRow, atEnd, atRow);   
                wft->InsertRow(atRow);
            }
        }
    }
    view->ReBuildViewData(wft);
    psetToolApp->SetWatchCursor(False);
}

// does not include toRow
void WaveformTableSheet::deleteRows(int fromRow, int toRow)
{
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    WaveformTableRowContext *wftRootCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)getRowContext(fromRow);
    if(wftViewCxt == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    // only do this on main rows
    if(wftViewCxt->GetSubRow() == -1)
    {
        SharedMemory::lock shmLock;

        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            // make sure that we get a least 1 main row
            toMainRow++;

            // we don't need to do this in reverse b/c we keep deleteing
            // the same row over and over since there is no relevant ss row data
            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG3( PSET_TOOL, BIT_11, 0, "WaveformTableSheet::deleteRows(%d, %d) main_row = (%d)", fromRow, toRow, fromMainRow);   
                wft->DeleteRow(fromMainRow);
            }
        }
    }

    view->ReBuildViewData(wft);
    psetToolApp->SetWatchCursor(False);
}

void WaveformTableSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void WaveformTableSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

Boolean WaveformTableSheet::isBlankAndEditableCell(int ss_row, int ss_col)
{
    if (m_adapter)
    {
        CacheCell *pCell = m_adapter->GetCell(ss_row, ss_col);
        if(pCell)
        {
            int spare1 = pCell->GetSpare1();
            return ( spare1 & PS_IS_EMPTY && !(spare1 & PS_IS_READ_ONLY) );
        }
    }

    return False;
}

void WaveformTableSheet::Inherit()
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col) || !isBlankAndEditableCell(ss_row, ss_col))
    {
        UpdateStatus("Select blank cell.");
        return;
    }

    WaveformTableInternalViewData *pView = getWaveformTableViewData();
    if(pView == NULL) { return; }

    // find out what object from our root... incase we don't have any rows yet
    WaveformTableRowContext *pWftRootCxt = (WaveformTableRowContext *) pView->GetRootContext();
    UNO_WaveformTable *pWft = GetWaveformTableObject(pWftRootCxt);
    if(pWft == NULL) { return; }

    SharedMemory::lock shmLock;

    WaveformTableRowContext *pwftRowCxt = (WaveformTableRowContext *) getRowContext(ss_row);
    int main_row = (pwftRowCxt != NULL) ? pwftRowCxt->GetMainRow() : pWft->GetNumMainRows();

    psetToolApp->SetWatchCursor(True);
    if(pWFRInheritanceDlg)
    {
        std::string wft_name;
        std::vector<int> rowList;
        pWFRInheritanceDlg->GetSelectionInfo(wft_name, rowList);

        if(!wft_name.empty() && !rowList.empty())
        {
            int num_before = pWft->GetNumMainRows();

            pWft->InsertInherit(main_row, wft_name.c_str(), rowList);
            //if(pWft->InsertInherit(main_row, wft_name.c_str(), rowList))
            //{
                UndoList * ulist = getUndoList();
                if(ulist) ulist->Clear();

                // remove blank rows
                int num_after = pWft->GetNumMainRows();
                int added_num = num_after - num_before;
                int del_index = main_row + added_num;
                bool bSuccess = true;
                for(int i = 0; i < added_num && bSuccess != false; i++)
                {
                    const char *name =  pWft->GetRowCell(UNO_WaveformRow::WS_PINS, del_index);
                    if(name == NULL || *name == '\0')
                    {
                        bSuccess = pWft->DeleteRow(del_index);
                    }
                }
            //}

            pView->ReBuildViewData(pWft);
            zapCache();
            UpdateDisplay();
            RedrawAll();
        }
    }
    psetToolApp->SetWatchCursor(False);
}

void WaveformTableSheet::MakeLocal()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }

    if(toRow >= fromRow)
    {
        WaveformTableInternalViewData * view = getWaveformTableViewData();
        if(view == NULL){return;}

        // find out what object from our root... incase we don't have any rows yet
        WaveformTableRowContext *wftRootCxt = (WaveformTableRowContext*)view->GetRootContext();
        UNO_WaveformTable * wft = GetWaveformTableObject(wftRootCxt);

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
        {
            psetToolApp->SetWatchCursor(True);

            // make sure that we get a least 1 main row
            toMainRow++;

            bool bClearUndoList = false;

            SharedMemory::lock shmLock;

            for(int row = fromMainRow; row < toMainRow; row++)
            {
                if(!wft->IsLocal(row))
                {
                    bClearUndoList |= wft->MakeLocal(row);
                }
            }

            view->ReBuildViewData(wft);
            UpdateDisplay();
            FlushContents();

            if(bClearUndoList)
            {
                UndoList * ulist = getUndoList();
                if (ulist) ulist->Clear();
            }

            psetToolApp->SetWatchCursor(False);
        }
    }
}

/**
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmTITLE  ); // 0 Row Operations
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 6  Outline Cut
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 11 Append
*     menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 12 Delete
*/
void WaveformTableSheet::do_number_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
    if(page == NULL) { return; }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 6: // Outline Cut             
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_outline_cut_cb(NULL, NULL, NULL);
            break;
         case 7: // Outline Copy              
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_outline_copy_cb(NULL, NULL, NULL);
              break;
         case 8: // Outline Paste              
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_outline_paste_cb(NULL, NULL, NULL);
             break;

        case 10: // Insert row
            page->InsertWFTRow();
            break;

        case 11: // Append row
            page->AppendWFTRow();
            break;

        case 12: // Delete row
            page->DeleteWFTRow();
            break;
    }
}

/***
    // 0 Tag Operations
    // 2 Insert
    // 3 Append
    // 4 Delete
    // 6 Cut
    // 7 Copy
    // 8 Paste
*/
void WaveformTableSheet::do_tag_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 6: // Insert row
            page->InsertWFTRow();
            break;

        case 7: // Append row
            page->AppendWFTRow();
            break;

        case 8: // Delete row
            page->DeleteWFTRow();
            break;

    }
}


/**
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 3 Inherit...
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 4 Make Local
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 5 Examine...
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 7 Cut
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 8 Copy
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 9 Paste
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 11  Outline Cut
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 12 Outline Copy
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 13 Outline Paste
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 15 Insert
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 16 Append
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 17 Delete
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 19 Locate...
*/
void WaveformTableSheet::do_pin_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
    if(page == NULL) { return; }

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Find...
            page->invokePinFinder();
            break;

        case 3: // Inherit...
            page->invokeWFRInheritanceDlg();
            break;

        case 4: // Make Local
            page->MakeLocal();
            break;

         case 5: // Examine...
            {
                int mouserRow = -1;
                int mouserCol = -1;
                page->GetBGMouseCoords(mouserRow, mouserCol);
                ss_row = mouserRow >= 0 ? mouserRow : ss_row;
                ss_col = mouserCol >= 0 ? mouserCol : ss_col;

                page->spawnPackageTool(ss_row, ss_col);
            }
            break;

        case 7: // Cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 8: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 9: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 11: // Outline Cut             
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_outline_cut_cb(NULL, NULL, NULL);
            break;
        case 12: // Outline Copy              
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_outline_copy_cb(NULL, NULL, NULL);
            break;

        case 13: // Outline Paste              
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_outline_paste_cb(NULL, NULL, NULL);
            break;
        case 15: // Insert Row
            page->InsertWFTRow();
            break;

        case 16: // Append Row
            page->AppendWFTRow();
            break;

        case 17: // Delete Row
            page->DeleteWFTRow();
            break;


        case 19: // Locate...
            {
                int mouserRow = -1;
                int mouserCol = -1;
                page->GetBGMouseCoords(mouserRow, mouserCol);
                ss_row = mouserRow >= 0 ? mouserRow : ss_row;
                ss_col = mouserCol >= 0 ? mouserCol : ss_col;

                const char * seed = page->getCellObjectText(ss_row, ss_col, ev_ShowValue, False);
                page->invokePinSearch(seed);
            }
            break;
    }
}

/***
    // 0 Alias Operations 
    // 2 Find 
    // 5 Cut
    // 6 Copy
    // 7 Paste
*/
void WaveformTableSheet::do_alias_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
    if(page == NULL) { return; }

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Find...
            page->invokeAliasFinder(ss_row, ss_col);
            break;

        case 5: // Cut Selected or Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 7: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;
    }
}

/***
    // 0 Direction Operations
    // 2 Cut
    // 3 Copy
    // 4 Paste
*/
void WaveformTableSheet::do_direction_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;
    }
}

// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
/*
void WaveformTableSheet::menu_shmoo(Widget widget, XtPointer client, XtPointer)
{
    SharedMemory::lock shmLock;
    int number = (int)client;
    WaveformTableSheet* page = static_cast<WaveformTableSheet*>(evm_get_info_pointer(widget));
    WaveformTableEditor* ed = static_cast<WaveformTableEditor*>(page->GetEditor());
    WFTControlSheet *sheet = ed->GetControlSheet();

    TR_DEBUG1(PSET_TOOL, BIT_2, 0, "WFTControlSheet::menu_shmoo(%d)", number);

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }

    Expr * targetExpr = page->getCellExpr(ss_row, ss_col);
    if (!targetExpr)
        return;

    Expr * maxExpr = sheet->getCellExpr(1, WFT_CTRL_PERIOD_T0_COL);
    if (!maxExpr)
        return;

    std::string targetName = targetExpr->GetName() ? : "";
    std::string maxName = maxExpr->GetName() ? : "";

    std::stringstream charMessage;
    switch (number)
    {
        case 0: charMessage << 'X'; break;
        case 1: charMessage << 'Y'; break;
        case 2: charMessage << 'Z'; break;
    }

    charMessage << "," << targetName
                << ",0s"
                << "," << maxName
                << ",,";

    try
    {
        myCharToolLaunchPoint.LaunchTool();
        myCharToolLaunchPoint.Message(charMessage.str());
    }
    catch(std::exception&)
    {
    }
}
*/

// callback pulls the data from the spec finder
void WaveformTableSheet::spec_finder_cb( Widget, XtPointer client, XtPointer )
{
    PSetupEditor * activeEd = (PSetupEditor*)psetToolApp->GetActiveEditor();
    if(activeEd == NULL || activeEd->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR)
    {
        psetToolApp->AlertStatus("The current editor does not support adding parameters to WaveformTables.");
        return; // do nothing
    }
    WaveformTableEditor * wftEd = (WaveformTableEditor*)activeEd;
    WaveformTableSheet * page = (WaveformTableSheet*)wftEd->GetSheet();
    if(page == NULL){return; /* internal error and means something is corrupt... should never happen */}

    spec_finder *sf = (spec_finder*)client;
    char *string = sf->get_spec_value();

    char param[OBJECT_NAME_LENGTH], junk[OBJECT_NAME_LENGTH];
    memset( param, 0, sizeof(param));
    memset( junk, 0, sizeof(junk));    

    if ( string && *string )
    {
        // break the string into its composite parts
        TR_DEBUG1 ( PSET_TOOL, BIT_22, 0, " spec_finder_cb() = %s", string);
        sscanf ( string, "%511s %511s", param, junk );
    }

    int ss_row = 0, ss_col = 0;
    if(!page->EntryCell(ss_row, ss_col))
    {
        page->UpdateStatus("No cell is selected.");
    }
    else
    {
        page->SetCellText(ss_row, ss_col, param);
    }
    if ( string )
    {
        XtFree(string);
        string = NULL;
    }
}
void WaveformTableSheet::invokeSpecParamFinder(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    if ( m_spec_finder == NULL )
    {
        m_spec_finder = new spec_finder;
    }

    // sbadalya 151314 02-10-2014
    {
        SharedMemory::lock shmLock;

        if (specFinderExpr == NULL)
        {
            specFinderExpr = new(BASE_SHMINFO) Expr();
        }

        if (expr_ptr)
        {
            *specFinderExpr = *expr_ptr;
        }
        else
        {
            specFinderExpr->Change("");    // reset Expr
        }
    }

    // sbadalya 151314 02-10-2014
    m_spec_finder->manage (GetWidget(), specFinderExpr, (XtCallbackProc)spec_finder_cb);
}

void WaveformTableSheet::invokeAliasFinder(int ss_row, int ss_col)
{
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    if(wftRowCxt == NULL) { return; }

    UNO_WaveformTable *wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return; }

    int mainRow = wftRowCxt->GetMainRow();

    if ( m_pAliasSelector == NULL )
    {
        // sbadalya 152491 03-25-2014
        m_pAliasSelector = new WFTAliasSelectorDlg(this, GetWidget(), aliasSelectorCB);
    }

    SharedMemory::lock shmLock;
    bool multiple;
    // sbadalya 151584 01-31-2014
    UNO_AliasMap *aliasMap = wft->GetRowAliasMap(mainRow, multiple);
    m_pAliasSelector->SetAliasMap(aliasMap, multiple);

    m_pAliasSelector->Show( GetCellText(ss_row, ss_col) );
}

void WaveformTableSheet::invokeWFRInheritanceDlg()
{
    if(pWFRInheritanceDlg == NULL)
    {
        pWFRInheritanceDlg = new WFRInheritanceDlg(wfRowInheritForm, wfRowInheritWorkArea,
                                                   okWFRowInheritButton, applyWFRowInheritButton);
    }

    const char *name = NULL;

    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(0);
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;
        name = wft->GetName();
    }

    pWFRInheritanceDlg->Show(name);
}

void WaveformTableSheet::aliasSelectorCB(Widget, XtPointer clientData, XtPointer call)
{
    WaveformTableSheet *pWaveformTable = (WaveformTableSheet *) clientData;
    if(pWaveformTable == NULL) { return; }

    WFTAliasSelectorDlg *pAliasSelector = pWaveformTable->m_pAliasSelector; // sbadalya 152491 03-25-2014
    if(pAliasSelector == NULL) { return; }

    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if( scb == NULL || (scb->reason != XmCR_APPLY && scb->reason != XmCR_OK) ) { return; }

    int ss_row = -1, ss_col = -1;
    if(!pWaveformTable->EntryCell(ss_row, ss_col))
    {
        pWaveformTable->UpdateStatus("No cell is selected.");
        return;
    }

    if (ss_col != WFT_ALIAS_COL)
    {
        pWaveformTable->UpdateStatus("Select Alias column.");
        return;
    }

    pWaveformTable->SetCellText(ss_row, ss_col, pAliasSelector->GetTextString().c_str());

    //if (scb->reason == XmCR_APPLY)
    //{
    //    pAliasSelector->update_lists();
    //}

    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)pWaveformTable->getRowContext(ss_row);
    if(wftRowCxt)
    {
        pWaveformTable->ChangeEntryCell(ss_row + ((wftRowCxt->GetNumSections() == 2 && wftRowCxt->GetRowSpan() == 4) ? 4 : 2), WFT_ALIAS_COL);
    }
}


void WaveformTableSheet::CopyExprNameToClipboard(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    EV_String evs;
    if(expr_ptr)
    {
        SharedMemory::lock shmLock;

        evs.sprintf("ExprName = %s", EV_NS(expr_ptr->GetName()));
        if(expr_ptr->GetName())
        {
            // Use the XmClipboard routines to copy the text to the clipboard.
            // If errors occur, just give up.
            long itemID = 0;
            XmString s;
            int stat = XmClipboardStartCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                            s=XmStringCreateSimple((char*)"enVisionSpreadsheet"),
                                            XtLastTimestampProcessed(XtDisplay(GetWidget())), (Widget)GetWidget(), NULL,
                                            &itemID);
            XmStringFree(s);

            if (stat != ClipboardSuccess) return;
            if (XmClipboardCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID, (char*)"STRING",
                    (XtPointer)expr_ptr->GetName(), strlen(expr_ptr->GetName()), 0, NULL) != ClipboardSuccess) {
                return;
            }
            XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
        }
    }
    else
    {
        evs.sprintf("No expression was found.");
    }
    UpdateStatus(evs.getSafeString());

}

void WaveformTableSheet::spawnExprTool(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    EV_String evs;
    if(expr_ptr)
    {
        evs.sprintf("ExprName = %s", EV_NS(expr_ptr->GetName()));
        if ( expr_comm)
        {
            expr_comm->examine_object( expr_ptr );
             psetToolApp->SetWatchCursor(True);    
        }
    }
    else
    {
        evs.sprintf("No expression was found.");
    }
    UpdateStatus(evs.getSafeString());
}

/***
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmTITLE  ); // 0 Timing Operations
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 8 Paste
*/
void WaveformTableSheet::do_timing_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
     WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }

     SharedMemory::lock shmLock;
     TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         case 2: // Find Spec Param...
            page->invokeSpecParamFinder(ss_row, ss_col);
            break;

         case 3: // Expr...
            page->spawnExprTool(ss_row, ss_col);
            break;

         case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 7: // copy Expr Name
             page->CopyExprNameToClipboard(ss_row, ss_col);
            break;

        case 8: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;
     }
}

// sbadalya 152167 03-10-2014
/***
    /// \todo FIXME, this is a dynamic menu. we will be quering the object etc.
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmTITLE  ); // 0 Format Operations
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  6 Tmp Drive1
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  7 Tmp Drive2
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  8 Tmp Drive3
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  9 Tmp Drive4
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 10 Tmp Drive5
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmCASCADEBUTTON, True, False, WFT_ALL_DRV_FORMATS_MENU ); // 11 All DRV Formats
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 13 Tmp Compare1
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 14 Tmp Compare2
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 15 Tmp Compare3
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 16 Tmp Compare4
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 17 Tmp Compare5
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmCASCADEBUTTON, True, False, WFT_ALL_CMP_FORMATS_MENU ); // 18 All CMP Formats
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 20 Events
*/
void WaveformTableSheet::do_format_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        // sbadalya 152167 03-10-2014
        case 20: // Events
            page->setFormat(UNO_WaveformRow::EventBasedFormat());
            break;

        default:
            page->setFormat( XtName(widget) );
            break;
    }
}

/***
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmTITLE  ); // 0 Event States Operations
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 4  Paste
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 6 Entry States
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 8 Drive States
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 10 Compare States
*/
void WaveformTableSheet::do_event_states_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( widget );
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;
    }
}

void WaveformTableSheet::setFormat(const char *formatStr)
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
    }

    if(formatStr)
    {
        SetCellText(ss_row, ss_col, formatStr);
        UpdateDisplay();
    }
}
#if 0 // these are commented out b/c after doing the work, it was desided not to do this w/ the used
void WaveformTableSheet::do_used_drv_formats_menu( Widget w, XtPointer client_data, XtPointer )
{
    int item_no = (int) client_data;
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    page->setFormat(item_no, evwft_DriveFormat, EV_USED_FORMATS);
}

void WaveformTableSheet::do_used_cmp_formats_menu( Widget w, XtPointer client_data, XtPointer )
{
    int item_no = (int) client_data;
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    page->setFormat(item_no, evwft_CompareFormat, EV_USED_FORMATS);
}
#endif
void WaveformTableSheet::do_all_drv_formats_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    //fprintf(stderr, "%s\n", XtName (w));
    page->setFormat( XtName (w) );
}

void WaveformTableSheet::do_all_cmp_formats_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    //fprintf(stderr, "%s\n", XtName (w));
    page->setFormat( XtName(w) );
}

void WaveformTableSheet::setEventState(const char *stateStr)
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
        return;
    }

    if(stateStr)
    {
        SetCellText(ss_row, ss_col, stateStr);
        UpdateDisplay();
    }
}

void WaveformTableSheet::deleteAliasSection()
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
        return;
    }

    // delete section
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    if(wftRowCxt == NULL) { return; }

    UNO_WaveformTable *wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return; }

    int mainRow = wftRowCxt->GetMainRow();
    int subRow = wftRowCxt->GetSubRow();
    WS_Component section = wftRowCxt->GetSection();

    SharedMemory::lock shmLock;
    if (wft->DeleteSection(mainRow, subRow, section))
    {
        WaveformTableInternalViewData * view = getWaveformTableViewData();
        {
            view->ReBuildViewData(wft);
        }

        zapCache();
        UpdateDisplay();
        RedrawAll();

        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();
    }
}

void WaveformTableSheet::do_set_state_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    //fprintf(stderr, "%s\n", XtName (w));
    page->setEventState( XtName(w) );
}

void WaveformTableSheet::do_alias_section_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformTableSheet *page = ( WaveformTableSheet *)evm_get_info_pointer ( w );
    if(page == NULL) { return; }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: // Delete Section
            page->deleteAliasSection();
            break;
    }
}

int WaveformTableSheet::columnToWFTMenu(int ss_row, int ss_col)
{
    if(HasSelection() == SH_ROW_SELECTION)
    {
        return WFT_NUM_MENU;
    }

    if(ss_col == WFT_ROW_HEADING_COL){
        return(WFT_NUM_MENU);
    }
    if(ss_col == WFT_ROW_NUMBER_COL)
    {
        return (WFT_TAG_MENU);
    }
    if(ss_col == WFT_PINS_COL) {
        return(WFT_PINS_MENU);
    }
    if(ss_col == WFT_ALIAS_COL) {
        return(WFT_ALIAS_MENU);
    }
    if(ss_col == WFT_DIRECTION_COL) {
        return(WFT_DIRECTION_MENU);
    }
    if(ss_col == WFT_FORMAT_COL){
        return (WFT_FORMAT_MENU);
    }
    if(ss_col >= WFT_BEGIN_TIMING && ss_col < NCols() && ss_row >= 0 && ss_row < NRows()){
        return (isLabelRow(ss_row) ? WFT_EVENT_STATES_MENU : WFT_TIMING_MENU);
    }
    return(MULTIMENU_DEFAULT);
}
/**
    menu_control->add_menu_entry( WFT_NUM_MENU, XmTITLE  ); // 0 Row Operations
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 6  Outline Cut
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 11 Append
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 12 Delete
*/
void WaveformTableSheet::setupNumMenu(int , int )
{
    // although the behavior is the same as pin modes, the code
    // is different b/c we have empty row headings.
    int menu = WFT_NUM_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,5); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,6); // Outline Cut
    m_popup_menu->disable_menu_entry(menu,7); // Outline Copy
    m_popup_menu->disable_menu_entry(menu,8); // Outline Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,9); // sep
                                              //
    m_popup_menu->disable_menu_entry(menu,10); // Insert
    m_popup_menu->disable_menu_entry(menu,11); // Append
    m_popup_menu->disable_menu_entry(menu,12); // Delete

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    SelectedCells(fromRow, fromCol, toRow, toCol);

    int selection_type = HasSelection();
    if(selection_type != SH_ROW_SELECTION)
    {
        // leave everything disabled.
        return;
    }

    // this means that there is a row selction. continue to add services
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(fromRow, WFT_PINS_COL);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    if(bMainRow)
    {
        if(!bEmpty)
        {
            if(!bReadOnly)
            {
                m_popup_menu->enable_menu_entry(menu,2); // Cut
                m_popup_menu->enable_menu_entry(menu,6); // Outline Cut
            }

            m_popup_menu->enable_menu_entry(menu,10); // Insert

            WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(fromRow);
            if(wftRowCxt && wftRowCxt->GetSubRow() == -1 && wftRowCxt->GetMainRow() < GetNumMainRows() - 1)
            {
                m_popup_menu->enable_menu_entry(menu,11); // Append
            }
        }

        m_popup_menu->enable_menu_entry(menu,12); // Delete
    }

    if(!bReadOnly)
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
        m_popup_menu->enable_menu_entry(menu,8); // Outline Paste
    }

    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy
        m_popup_menu->enable_menu_entry(menu,7); // Outline Copy
    }
}

void WaveformTableSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = WFT_PINS_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Inherit...
    m_popup_menu->disable_menu_entry(menu,4); // Make Local
    m_popup_menu->disable_menu_entry(menu,5); // Examine...
    m_popup_menu->disable_menu_entry(menu,6); // sep
    m_popup_menu->disable_menu_entry(menu,7); // Cut
    m_popup_menu->disable_menu_entry(menu,8); // Copy
    m_popup_menu->disable_menu_entry(menu,9); // Paste
    m_popup_menu->disable_menu_entry(menu,10); // sep
    m_popup_menu->disable_menu_entry(menu,11); // Outline Cut
    m_popup_menu->disable_menu_entry(menu,12); // Outline Copy
    m_popup_menu->disable_menu_entry(menu,13); // Outline Paste
    m_popup_menu->disable_menu_entry(menu,14); // sep
    m_popup_menu->disable_menu_entry(menu,15); // Insert
    m_popup_menu->disable_menu_entry(menu,16); // Append
    m_popup_menu->disable_menu_entry(menu,17); // Delete
    m_popup_menu->disable_menu_entry(menu,18); // sep
    m_popup_menu->disable_menu_entry(menu,19); // Locate...

    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,6); // sep
    m_popup_menu->enable_menu_entry(menu,10); // sep
    m_popup_menu->enable_menu_entry(menu,14); // sep
    m_popup_menu->enable_menu_entry(menu,18); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for Append
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::setupNameMenu got spare1 %0X", spare1);

    if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,5); // Examine...
            m_popup_menu->enable_menu_entry(menu,19); // Locate...
        }
        else
        {
            if(!bReadOnly)
            {
                m_popup_menu->enable_menu_entry(menu,3); // Inherit...
            }
        }
        
        if(!bReadOnly && (bMainRow || bEmpty))
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find...
        }
    }

    if (bMainRow)
    {
        if (!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,8); // Copy

            if (spare1 & PS_IS_INHERITED)
            {
                m_popup_menu->enable_menu_entry(menu,4); // Make Local
            }

            if (!bReadOnly)
            {
                m_popup_menu->enable_menu_entry(menu,7); // Cut
                m_popup_menu->enable_menu_entry(menu,11); // Outline Cut
            }
            m_popup_menu->enable_menu_entry(menu,12); // Outline Copy
            m_popup_menu->enable_menu_entry(menu,15); // Insert

            WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
            if(wftRowCxt && wftRowCxt->GetSubRow() == -1 && wftRowCxt->GetMainRow() < GetNumMainRows() - 1)
            {
                m_popup_menu->enable_menu_entry(menu,16); // Append
            }
        }

        m_popup_menu->enable_menu_entry(menu,17); // Delete
    }

    if(!bReadOnly && (bEmpty || bMainRow))
    {
        m_popup_menu->enable_menu_entry(menu,9); // Paste
        m_popup_menu->enable_menu_entry(menu,13); // Outline Paste
    }
}

/**
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmTITLE  ); // 0 Alias Operations
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmCASCADEBUTTON,
*           True, False, WFT_ALIAS_SECTION_SUB_MENU, 0, "Section Operations" ); // 3
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 7 Paste
*/
void WaveformTableSheet::setupAliasMenu(int ss_row, int ss_col)
{
    int menu = WFT_ALIAS_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find
    m_popup_menu->disable_menu_entry(menu,3); // Section Operations ...
    m_popup_menu->disable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // cut
    m_popup_menu->disable_menu_entry(menu,6); // copy
    m_popup_menu->disable_menu_entry(menu,7); // paste
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::setupAliasMenu got spare1 %0X", spare1);

    // if you're not empty
    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }

    if(!bReadOnly)
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,5); // Cut
        }

        m_popup_menu->enable_menu_entry(menu,7); // Paste

        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find
            m_popup_menu->enable_menu_entry(menu,3); // Section Operations ...
        }
    }
}

/**
*     menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmTITLE  ); // 0 Direction Operations
*     menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 4 Paste
*/
void WaveformTableSheet::setupDirectionMenu(int ss_row, int ss_col)
{
    int menu = WFT_DIRECTION_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::setupDirectionMenu got spare1 %0X", spare1);

    // if you're not empty
    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy
    }

    if(!bReadOnly)
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }
}

/**
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmTITLE  ); // 0 Tag Operations
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 8 Delete
*/
void WaveformTableSheet::setupTagMenu(int ss_row, int ss_col)
{
    int menu = WFT_TAG_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::setupTagMenu got spare1 %0X", spare1);

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    // if you're not empty
    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        if(bMainRow)
        {
            m_popup_menu->enable_menu_entry(menu,6); // Insert
            m_popup_menu->enable_menu_entry(menu,7); // Append
            m_popup_menu->enable_menu_entry(menu,8); // Delete
        }
    }

    if(!bReadOnly)
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }
}

void WaveformTableSheet::setup_menu(int menu, int ss_row, int ss_col)
{
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bLabel = spare1 & PS_IS_LABEL_ROW;

    // sbadalya 152167 03-10-2014
    // move (menu == WFT_FORMAT_MENU) to setupFormatMenu(...)
    if(menu == WFT_EVENT_STATES_MENU)
    {
        m_popup_menu->disable_menu_entry(menu, 2); // cut
        m_popup_menu->disable_menu_entry(menu, 3); // copy 
        m_popup_menu->disable_menu_entry(menu, 4); // paste
        m_popup_menu->disable_menu_entry(menu, 6); // Entry States
        m_popup_menu->disable_menu_entry(menu, 8); // Drive States
        m_popup_menu->disable_menu_entry(menu, 10); // Compare States

        // if we are on heading row without selection
        if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
        {
            return;
        }

        // either nothing is selected or only a single cell is selected (or its text)
        int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
        SelectedCells(fromRow, fromCol, toRow, toCol);

        // also can't be a label.
        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            if (!bReadOnly)
            {
                if(getWaveformTableEdge(ss_col) == 0)
                {
                    m_popup_menu->enable_menu_entry(menu, 6); // Entry States
                }
                else
                {
                    evWaveformFormatType format = getRowFormatType(ss_row);
                    if(format == evwft_DriveFormat)
                    {
                        m_popup_menu->enable_menu_entry(menu, 8); // Drive States
                    }
                    else if(format == evwft_CompareFormat)
                    {
                        m_popup_menu->enable_menu_entry(menu, 10); // Compare States
                    }
                }

                if(!bEmpty)
                {
                    m_popup_menu->enable_menu_entry(menu, 2); // cut
                }

                m_popup_menu->enable_menu_entry(menu, 4); // paste
            }

            if(!bEmpty)
            {
                m_popup_menu->enable_menu_entry(menu, 3); // copy 
            }
        }
    }
    else if(menu == WFT_TIMING_MENU)
    {
        m_popup_menu->disable_menu_entry(menu, 2); //Find
        m_popup_menu->disable_menu_entry(menu, 3); //Expr
                                                   
        m_popup_menu->disable_menu_entry(menu, 5); // cut
        m_popup_menu->disable_menu_entry(menu, 6); // copy 
        m_popup_menu->disable_menu_entry(menu, 7); // copy Expr Name
        m_popup_menu->disable_menu_entry(menu, 8); // paste

        m_popup_menu->disable_menu_entry(menu, 10); // Add to Shmoo Setup

        // if we are on heading row without selection
        if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
        {
            return;
        }

        // either nothing is selected or only a single cell is selected (or its text)
        int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
        SelectedCells(fromRow, fromCol, toRow, toCol);

        // also can't be a label.
        if (!bLabel && ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) ) )
        {
            if (!bReadOnly)
            {
                if(!bEmpty)
                {
                    m_popup_menu->enable_menu_entry(menu, 5); // cut
                }

                m_popup_menu->enable_menu_entry(menu, 2); //Find
                m_popup_menu->enable_menu_entry(menu, 8); // paste
            }

            if(!bEmpty)
            {
                m_popup_menu->enable_menu_entry(menu, 3); //Expr
                m_popup_menu->enable_menu_entry(menu, 6); // copy 
                m_popup_menu->enable_menu_entry(menu, 7); // copy Expr Name
                m_popup_menu->enable_menu_entry(menu, 10); // Add to Shmoo Setup
            }
        }
    }
}

// sbadalya 152167 03-10-2014
void WaveformTableSheet::setupFormatMenu(int row, int col)
{
    int menu = WFT_FORMAT_MENU;

    CacheCell *cell = m_adapter->GetCell(row, col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bLabel = spare1 & PS_IS_LABEL_ROW;

    m_popup_menu->disable_menu_entry(menu, 2); // cut
    m_popup_menu->disable_menu_entry(menu, 3); // copy 
    m_popup_menu->disable_menu_entry(menu, 4); // paste
    m_popup_menu->disable_menu_entry(menu, WFT_ALL_DRV_FORMAT_ITEM); // 11
    m_popup_menu->disable_menu_entry(menu, WFT_ALL_CMP_FORMAT_ITEM); // 18
    m_popup_menu->disable_menu_entry(menu, 20); // Events

    // either nothing is selected or only a single cell is selected (or its text)
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    SelectedCells(fromRow, fromCol, toRow, toCol);

    bool noSelection = ( HasSelection() == SH_NO_SELECTION );
    bool singleSelection = ( fromRow == toRow && fromCol == toCol );

    FillFirstFormats(row, bReadOnly || bLabel || !(noSelection || singleSelection));

    // if we are on heading row without selection
    if(noSelection && row == 0)
    {
        return;
    }

    // also can't be a label.
    if (!bLabel  && ( noSelection || singleSelection ) )
    {
        if (!bReadOnly)
        {
            evWaveformFormatType format = getRowFormatType(row);
            if(format == evwft_CompareFormat)
            {
                m_popup_menu->enable_menu_entry(menu, WFT_ALL_CMP_FORMAT_ITEM);
                rebuildAllFormatsMenu(row, evwft_CompareFormat);
            }
            else if(format == evwft_DriveFormat)
            {
                m_popup_menu->enable_menu_entry(menu, WFT_ALL_DRV_FORMAT_ITEM);
                rebuildAllFormatsMenu(row, evwft_DriveFormat);
            }

            m_popup_menu->enable_menu_entry(menu, 20); // Events

            if(!bEmpty)
            {
                m_popup_menu->enable_menu_entry(menu, 2); // cut
            }

            m_popup_menu->enable_menu_entry(menu, 4); // paste
        }

        if (!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu, 3); // copy 
        }
    }
}

// sbadalya 152167 03-10-2014
void WaveformTableSheet::FillFirstFormats(int row, bool readOnly)
{
    if(m_popup_menu == NULL) { return; }

    int menu = WFT_FORMAT_MENU;

    static const int drvShift = 6; // drv1...drv5 => 6...10

    // hide drv1...drv5 menu items
    for (int i = drvShift; i < (drvShift + 5); i++)
    {
        m_popup_menu->hide_menu_entry(menu, i);
    }

    static const int cmpShift = 13; // cmp1...cmp5 => 13...17

    // hide cmp1...cmp5 menu items
    for (int i = cmpShift; i < (cmpShift + 5); i++)
    {
        m_popup_menu->hide_menu_entry(menu, i);
    }

    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext *) getRowContext(row);
    if(wftRowCxt == NULL) { return; }

    UNO_WaveformTable *wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return; }

    int mainRow = wftRowCxt->GetMainRow();

    SharedMemory::lock shmLock;
    if(mainRow >= wft->GetNumMainRows()) { return; }

    evWaveformFormatType formatType = getRowFormatType(row);
    ConstCharPtrArray formatNames;
    std::vector<std::string> formatNamesVector;
    UNO_WaveformTable::RowFormatSetStatus status;

    // drive formats
    status = wft->GetFormatSelections(mainRow, evwft_DriveFormat, EV_ALL_FORMATS, formatNames);
    if (status == UNO_WaveformTable::Valid)
    {
        // use only first 5 strings
        GetValidNames(formatNames, formatNamesVector, 5);

        int size = formatNamesVector.size();
        for(int button = 0; button < size; button++ )
        {
            //fprintf(stderr, "drive_%i: %s\n", button, formatNamesVector[button].c_str());
            m_popup_menu->show_menu_entry(menu, button + drvShift);
            if (readOnly || formatType == evwft_CompareFormat)
            {
                m_popup_menu->disable_menu_entry(menu, button + drvShift);
            }
            else
            {
                m_popup_menu->enable_menu_entry(menu, button + drvShift);
            }

            m_popup_menu->set_menu_label(menu, button + drvShift, formatNamesVector[button].c_str());
        }
    }

    // compare formats
    status = wft->GetFormatSelections(mainRow, evwft_CompareFormat, EV_ALL_FORMATS, formatNames);
    if (status == UNO_WaveformTable::Valid)
    {
        // use only first 5 strings
        GetValidNames(formatNames, formatNamesVector, 5);

        int size = formatNamesVector.size();
        for(int button = 0; button < size; button++ )
        {
            //fprintf(stderr, "compare_%i: %s\n", button, formatNamesVector[button].c_str());
            m_popup_menu->show_menu_entry(menu, button + cmpShift);
            if (readOnly || formatType == evwft_DriveFormat)
            {
                m_popup_menu->disable_menu_entry(menu, button + cmpShift);
            }
            else
            {
                m_popup_menu->enable_menu_entry(menu, button + cmpShift);
            }

            m_popup_menu->set_menu_label(menu, button + cmpShift, formatNamesVector[button].c_str());
        }
    }
}

/// \todo WaveformTableSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo WaveformTableSheet::PostBGMenu for now, menus only work on individual columns
void WaveformTableSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if((mouse_row != 0 || mouse_col != 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {          
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;              
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;

                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;

            if ( mouse_col == 0  )
            {
                SelectRows(mouse_row, mouse_row);
            }
        }

        // for now until we get a final answer, the column must match - exception the row column
        if(fromCol != WFT_ROW_HEADING_COL && fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToWFTMenu(mouse_row,mouse_col);
        switch(menu_to_use)
        {
            case WFT_NUM_MENU:
                setupNumMenu(mouse_row, mouse_col);
                break;
            case WFT_PINS_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case WFT_ALIAS_MENU:
                setupAliasMenu(mouse_row, mouse_col);
                break;
            case WFT_DIRECTION_MENU:
                setupDirectionMenu(mouse_row, mouse_col);
                break;
            case WFT_TAG_MENU:
                setupTagMenu(mouse_row, mouse_col);
                break;
            // sbadalya 152167 03-10-2014
            case WFT_FORMAT_MENU:
                setupFormatMenu(mouse_row, mouse_col);
                break;
            default:
                setup_menu(menu_to_use, mouse_row, mouse_col);
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

void WaveformTableSheet::adjustRows(Boolean suppressRedraw)
{
    SetRowHeight(GetGraphicsRowHeight(), True, 0, INT_MAX, suppressRedraw, True);
}

void WaveformTableSheet::rebuildAllFormatsMenu(int ss_row, evWaveformFormatType which)
{
    if(m_popup_menu == NULL) { return; }

    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    if(wftRowCxt == NULL) { return; }

    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return; }

    int main_row = wftRowCxt->GetMainRow();

    if(main_row >= wft->GetNumMainRows()) { return; }

    // sbadalya 152167 03-12-2014
    int menu;
    const char *menuName = NULL;
    XtCallbackProc cb = NULL;
    if (which == evwft_DriveFormat)
    {
        menu = WFT_ALL_DRV_FORMATS_MENU;
        menuName = "wftAllDrvFormatsMenu";
        cb = (XtCallbackProc)WaveformTableSheet::do_all_drv_formats_menu;
    }
    else if (which == evwft_CompareFormat)
    {
        menu = WFT_ALL_CMP_FORMATS_MENU;
        menuName = "wftAllCmpFormatsMenu";
        cb = (XtCallbackProc)WaveformTableSheet::do_all_cmp_formats_menu;
    }
    else
    {
        return;
    }

    m_popup_menu->remove_menu(menu);
    m_popup_menu->add_menu( menu, menuName, cb);

    SharedMemory::lock shmLock;

    ConstCharPtrArray formatNames;
    // sbadalya 151584 01-31-2014
    UNO_WaveformTable::RowFormatSetStatus status =
        wft->GetFormatSelections(main_row, which, EV_ALL_FORMATS, formatNames);
    if (status != UNO_WaveformTable::Valid)
    {
        EV_String label;
        label.sprintf("%s FormatSet selection", status == UNO_WaveformTable::NotDefined ? "Missing" : "Ambiguous");
        m_popup_menu->add_menu_entry( menu, XmPUSHBUTTON, False, False, -1, 0, label.getSafeString() );

        return;
    }

    std::vector<std::string> formatNamesVector;
    // sbadalya 152167 03-12-2014
    GetValidNames(formatNames, formatNamesVector);

    // sbadalya 151584 01-31-2014
    if (formatNamesVector.size() == 0)
    {
        EV_String label;
        label.sprintf("No %s Format available", which == evwft_CompareFormat ? "Compare" : "Drive");
        m_popup_menu->add_menu_entry( menu, XmPUSHBUTTON, False, False, -1, 0, label.getSafeString() );

        return;
    }

    extern void SplitToSubMenus(std::vector<std::string> &, int, evm_multimenu *, int, XtCallbackProc);
    SplitToSubMenus(formatNamesVector, WFT_COMPARE_STATES_MENU + 1, m_popup_menu, menu, cb);
}

evm_multimenu * WaveformTableSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), WFT_COMPARE_STATES_MENU + 1 + MULTIMENU_ARG_SIZE ); // sbadalya 152167 03-10-2014
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( WFT_NUM_MENU, "wftNumMenu", (XtCallbackProc)WaveformTableSheet::do_number_menu);
    menu_control->add_menu( WFT_TAG_MENU, "wftTagMenu", (XtCallbackProc)WaveformTableSheet::do_tag_menu);
    menu_control->add_menu( WFT_PINS_MENU, "wftPinMenu", (XtCallbackProc)WaveformTableSheet::do_pin_menu);
    menu_control->add_menu( WFT_ALIAS_MENU, "wftAliasMenu", (XtCallbackProc)WaveformTableSheet::do_alias_menu);
    menu_control->add_menu( WFT_DIRECTION_MENU, "wftDirectionMenu", (XtCallbackProc)WaveformTableSheet::do_direction_menu);
    menu_control->add_menu( WFT_FORMAT_MENU, "wftFormatMenu", (XtCallbackProc)WaveformTableSheet::do_format_menu);
    menu_control->add_menu( WFT_TIMING_MENU, "wftTimingMenu", (XtCallbackProc)WaveformTableSheet::do_timing_menu);
    menu_control->add_menu( WFT_EVENT_STATES_MENU, "wftEventStatesMenu", (XtCallbackProc)WaveformTableSheet::do_event_states_menu);
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu( WFT_QUICKSHMOO_MENU, "quickshmoo", (XtCallbackProc)WaveformTableSheet::menu_shmoo);

    // submenus that fluctuate...
    menu_control->add_menu( WFT_ALL_DRV_FORMATS_MENU, "wftAllDrvFormatsMenu", (XtCallbackProc)WaveformTableSheet::do_all_drv_formats_menu);
    menu_control->add_menu( WFT_ALL_CMP_FORMATS_MENU, "wftAllCmpFormatsMenu", (XtCallbackProc)WaveformTableSheet::do_all_cmp_formats_menu);

    menu_control->add_menu( WFT_ENTRY_STATES_MENU, "wftEntryStatesMenu", (XtCallbackProc)WaveformTableSheet::do_set_state_menu);
    menu_control->add_menu( WFT_DRIVE_STATES_MENU, "wftDriveStatesMenu", (XtCallbackProc)WaveformTableSheet::do_set_state_menu);
    menu_control->add_menu( WFT_COMPARE_STATES_MENU, "wftCompareStatesMenu", (XtCallbackProc)WaveformTableSheet::do_set_state_menu);

    menu_control->add_menu( WFT_ALIAS_SECTION_SUB_MENU, "wftAliasSectionSubMenu", (XtCallbackProc)WaveformTableSheet::do_alias_section_menu);

    menu_control->add_menu_entry( WFT_NUM_MENU, XmTITLE  ); // 0 Row Operations
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 6  Outline Cut
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
    menu_control->add_menu_entry( WFT_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 11 Append
    menu_control->add_menu_entry( WFT_NUM_MENU, XmPUSHBUTTON ); // 12 Delete

    menu_control->add_menu_entry( WFT_TAG_MENU, XmTITLE  ); // 0 Tag Operations
    menu_control->add_menu_entry( WFT_TAG_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_TAG_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( WFT_TAG_MENU, XmPUSHBUTTON ); // 8 Delete

    menu_control->add_menu_entry( WFT_PINS_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 3 Inherit...
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 4 Make Local
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 5 Examine...
    menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 7 Cut
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 8 Copy
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 9 Paste
    menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 11  Outline Cut
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 12 Outline Copy
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 13 Outline Paste
    menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 15 Insert
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 16 Append
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 17 Delete
    menu_control->add_menu_entry( WFT_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_PINS_MENU, XmPUSHBUTTON ); // 19 Locate...

    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmTITLE  ); // 0 Alias Operations
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmCASCADEBUTTON,
                                  True, False, WFT_ALIAS_SECTION_SUB_MENU, 0, "Section Operations" ); // 3
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFT_ALIAS_MENU, XmPUSHBUTTON ); // 7 Paste

    menu_control->add_menu_entry( WFT_ALIAS_SECTION_SUB_MENU, XmPUSHBUTTON, True, False, -1, 0, "Delete" );

    menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmTITLE  ); // 0 Direction Operations
    menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_DIRECTION_MENU, XmPUSHBUTTON ); // 4 Paste

    // sbadalya 152167 03-10-2014
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmTITLE  ); // 0 Format Operations
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  6 Tmp Drive1
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  7 Tmp Drive2
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  8 Tmp Drive3
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); //  9 Tmp Drive4
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 10 Tmp Drive5
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmCASCADEBUTTON, True, False, WFT_ALL_DRV_FORMATS_MENU ); // 11 All DRV Formats
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 13 Tmp Compare1
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 14 Tmp Compare2
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 15 Tmp Compare3
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 16 Tmp Compare4
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 17 Tmp Compare5
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmCASCADEBUTTON, True, False, WFT_ALL_CMP_FORMATS_MENU ); // 18 All CMP Formats
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_FORMAT_MENU, XmPUSHBUTTON ); // 20 Events
 
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmTITLE  ); // 0 Event States Operations
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmCASCADEBUTTON, True, False, WFT_ENTRY_STATES_MENU ); // 6 Entry States
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmCASCADEBUTTON, True, False, WFT_DRIVE_STATES_MENU ); // 8 Drive States
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_EVENT_STATES_MENU, XmCASCADEBUTTON, True, False, WFT_COMPARE_STATES_MENU ); // 10 Compare States

    menu_control->add_menu_entry( WFT_TIMING_MENU, XmTITLE  ); // 0 Timing Operations
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( WFT_TIMING_MENU, XmPUSHBUTTON ); // 8 Paste
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( WFT_TIMING_MENU, XmSEPARATOR );    
    //menu_control->add_menu_entry( WFT_TIMING_MENU, XmCASCADEBUTTON, True, False, WFT_QUICKSHMOO_MENU, 0 ); // 10 Add to Shmoo Setup

    //menu_control->add_menu_entry( WFT_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 0 X
    //menu_control->add_menu_entry( WFT_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 1 Y
    //menu_control->add_menu_entry( WFT_QUICKSHMOO_MENU, XmPUSHBUTTON ); // 2 Z

    return(menu_control);
}

void WaveformTableSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, WFT_ROW_NUMBER_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[WFT_ROW_HEADING_COL] = PSET_DEFAULT_MIN_COL_WIDTH/3; // no data so something small
    minWidths[WFT_ROW_NUMBER_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = WFT_ROW_NUMBER_COL; cc < num_cols; cc++  )
    {
        int textWidth = 20;// by default I'm not going smaller than this
        Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set 
        // everything to the default
        if(first_visible_row >= 0)

        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }
                    last_chance = True;
                }
    
                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);
    
                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { 
                        rowWidth += LEVEL_QUANTA;
                    }
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc == WFT_PINS_COL) {
            textWidth += LEVEL_QUANTA;
            textWidth =  textWidth > PSET_MAX_PIN_COL_WIDTH ? PSET_MAX_PIN_COL_WIDTH : textWidth;
        }
        minWidths[cc] = textWidth+5;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, True,True);
}


const char * WaveformTableSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= WFT_BEGIN_TIMING && ss_col < NCols())
    {
        return("Timing");
    }

    switch(ss_col)
    {
        case WFT_ROW_HEADING_COL: return("");
        case WFT_ROW_NUMBER_COL: return("Tag");
        case WFT_PINS_COL: return("Pins");
        case WFT_ALIAS_COL: return("Alias");
        case WFT_DIRECTION_COL: return("Direction"); // sbadalya 151751 11-18-2014
        case WFT_FORMAT_COL: return("Format");
    }

    return("Unknown column");
}

WS_DataFields WaveformTableSheet::getWaveformTableField(int ss_row, int ss_col)
{
    if(ss_col >= WFT_BEGIN_TIMING && ss_col < NCols())
    {
        return (isLabelRow(ss_row) ? UNO_WaveformRow::WS_TIMING_LABEL : UNO_WaveformRow::WS_TIMING_EDGE);
    }

    switch(ss_col)
    {
        case WFT_ROW_NUMBER_COL: return UNO_WaveformRow::WS_ROW_NAME;
        case WFT_PINS_COL: return UNO_WaveformRow::WS_PINS;
        case WFT_ALIAS_COL: return UNO_WaveformRow::WS_ALIAS;
        case WFT_DIRECTION_COL: return UNO_WaveformRow::WS_IOFORMAT;
        case WFT_FORMAT_COL: return UNO_WaveformRow::WS_FORMAT;
    }

    return UNO_WaveformRow::WS_LAST_FIELD; // no good
}

int  WaveformTableSheet::getWaveformTableEdge(int ss_col)
{
    int edge_index = -1;

    if(ss_col >= WFT_BEGIN_TIMING && ss_col < NCols())
    {
        return (ss_col - WFT_BEGIN_TIMING);
    }

    return(edge_index);
}

Expr * WaveformTableSheet::getCellExpr( int ss_row, int ss_col )
{
    if(  m_adapter == NULL ){return NULL;}
    int max_rows = GetNumOfDisplayRows();

    // we should get the root w/ this guy
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    if(wftRowCxt == NULL){return NULL;}

    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    if(wft == NULL) { return NULL; }

    WS_DataFields field = getWaveformTableField(ss_row, ss_col);
    if(field == UNO_WaveformRow::WS_LAST_FIELD) { return NULL; }

    SharedMemory::lock shmLock;

    int main_row = wftRowCxt->GetMainRow();
    int sub_row = wftRowCxt->GetSubRow();
    WS_Component section = wftRowCxt->GetSection();

    int edge_index = getWaveformTableEdge(ss_col);
    int max_edges = wft->GetNumMarkerEvents(main_row, sub_row, section);
    if(edge_index >= max_edges) { return NULL; }

    switch(field)
    {
        case UNO_WaveformRow::WS_PINS:
            return (Expr*) wft->GetPinsExpr(main_row, sub_row);
        case UNO_WaveformRow::WS_TIMING_EDGE:
            return (Expr*) wft->GetTimingExpr(main_row, sub_row,
                                              section, edge_index);
        default:
            break;
    }

    return NULL;
}

void WaveformTableSheet::spawnPackageTool(int ss_row, int ss_col)
{
    Expr *expr_ptr = getCellExpr( ss_row, ss_col );
    if ( expr_ptr )
    {
        EV_Comm *comm = get_ev_comm (EV_LOADBOARD);
        if ( comm != NULL )
        {
            comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
            comm->set_custom_data ( expr_ptr );
            if ( comm->examine_object( ) )
            {
                 psetToolApp->SetWatchCursor(True);
            }
            return;
        }
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void WaveformTableSheet::makeCell(int ss_row, int ss_col)
{
    bool bCombo = false;
    bool bReadOnly = false;
    bool bTopAlignment = false;

    if(  m_adapter == NULL ){return;}
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
                    
    int max_rows = GetNumOfDisplayRows();

    // we should get the root w/ this guy
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    UNO_WaveformTable * wft = GetWaveformTableObject(wftRowCxt);
    WS_DataFields field = getWaveformTableField(ss_row, ss_col);
 
    if(ss_row == 0)
    {
        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(
           ss_col >= WFT_BEGIN_TIMING ? SH_LEFT_JUSTIFY: SH_CENTER_JUSTIFY)); // sbadalya 151635 01-29-2014
    }
    else if(ss_col == 0)
    {
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_ROW_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
        spare_1 |= PS_IS_READ_ONLY;


        Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    }
    // some other row
    else if(ss_row >= max_rows-1 && field != UNO_WaveformRow::WS_PINS)
    {
        // I'm putting this back to allow the spreadsheet to know where to advance
        bReadOnly = true;
        spare_1 |= PS_IS_EMPTY;
    }
    else if(wftRowCxt != NULL && wft != NULL)
    {
        bool bIsLabel = isLabelRow(ss_row);

        SharedMemory::lock shmLock;

        const char *name = NULL;
        int main_row = wftRowCxt->GetMainRow();
        int sub_row = wftRowCxt->GetSubRow();
        WS_Component section = wftRowCxt->GetSection();
        evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
        ev_ExprDisplayMode displayMode = app->GetDisplayMode();

        evWaveformFormatType wfType = wft->GetSectionFormatType(section);
        spare_1 |= (wfType == evwft_DriveFormat)? PS_IS_DRIVE_TYPE : spare_1;

        bool bIsEventBased = IsEventBased(wft, main_row, sub_row);

        spare_1 |= (sub_row == -1)? PS_IS_MAIN_ROW : spare_1;

        Boolean checkCellStatus = False; // this just allows us to have some cleaner code...

        if(field == UNO_WaveformRow::WS_ROW_NAME)
        {
            name =  wft->GetRowCell(field, main_row, sub_row, &cellStatus);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            
            bTopAlignment = true;
        }
        else if(field == UNO_WaveformRow::WS_PINS)
        {
            name =  wft->GetRowCell(field, main_row, sub_row, &cellStatus);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            if(name == NULL || *name == '\0')
            {
                spare_1 |= PS_IS_EMPTY;
            }

            // since we've got a tree model, what level is this row at, but we abandon
            // the root level -- hence the -1 (internal to the getRowNodeLevel)
            int level = getRowNodeLevel(ss_row);
            level = level < 0? 0: level;

            // we want the folders (which are level 0) and the contents of the
            // folders (which are level 1) to be indented. 
            if(getRowNodeType(ss_row) == TF_TREE_FOLDER || level > 0)
            {
                // make it a mixed so that we can draw the boxes
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + 2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }

            // I turned center alignment off b/c there is a lot of work involved getting the text + the square box
            // + the Mouse clicks agreeing -- see if the user's can deal with it this way before bang 
            // head any more
            bTopAlignment = true;
            if(cellStatus & EV_PS_CELL_NONEDITABLE)
            {
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
                spare_1 |= PS_IS_READ_ONLY;

                Pixel newColor = _gcm->get_color(EDITABLE_BG_COLOR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }

            // change both back ground and foreground for the error condition
            if(cellStatus & EV_PS_CELL_ERROR )
            {
                Pixel newColor = _gcm->get_color(GCM_CELL_ERROR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                newColor = _gcm->get_color(CELL_ERROR_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
        }
        else if(field == UNO_WaveformRow::WS_ALIAS)
        {
            const char * display_string = wft->GetRowCell(field, main_row, sub_row, section, -1, &cellStatus);
            const char * cmd_string = wft->GetRowCell(field, main_row, sub_row, &cellStatus);
            const char * val_string = display_string;

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

            if(display_string == NULL || *display_string == '\0')
            {
                spare_1 |= PS_IS_EMPTY;
            }

            bTopAlignment = true;

            if(sub_row >= 0)
            {
                bReadOnly = true;
            }
        }
        else if(field == UNO_WaveformRow::WS_IOFORMAT)
        {
            if(bIsLabel && !bIsEventBased)
            {
                checkCellStatus = True;
                name = wft->GetRowCell(field, main_row, sub_row, section, -1, &cellStatus);
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                bTopAlignment = true;
            }
            else
            {
                // I'm putting this back to allow the spreadsheet to know where to advance
                bReadOnly = true;
            }

            if(bIsLabel && !bReadOnly)
            {
                //builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
                bCombo = true;
            }
        }
        else if(field == UNO_WaveformRow::WS_FORMAT)
        {
            name = NULL;
            if(bIsLabel)
            {
                spare_1 |= PS_IS_LABEL_ROW;

                if(wfType == evwft_DriveFormat)
                {
                    name = "Drive";
                }
                else if(wfType == evwft_CompareFormat)
                {
                    name = "Compare";
                }

                // I'm putting this back to allow the spreadsheet to know where to advance
                bReadOnly = true;
            }
            else
            {
                checkCellStatus = True;
                name = wft->GetRowCell(field, main_row, sub_row, section, -1, &cellStatus);
                if(name == NULL || *name == '\0')
                {
                    spare_1 |= PS_IS_EMPTY;
                }

                // sbadalya 152167 03-10-2014
                if(!GetNumSections(wft, main_row))
                {
                    bReadOnly = true;
                }
            }

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            bTopAlignment = true;
        }
        else if(field == UNO_WaveformRow::WS_TIMING_LABEL || field == UNO_WaveformRow::WS_TIMING_EDGE)
        {
            int edge_index = getWaveformTableEdge(ss_col);
            int max_edges = wft->GetNumMarkerEvents(main_row, sub_row, section);

            evWaveformFormatType wfType = wft->GetSectionFormatType(section);
            spare_1 |= (wfType == evwft_DriveFormat)? PS_IS_DRIVE_TYPE : spare_1;

            bTopAlignment = true;
            name = NULL;

            if(field == UNO_WaveformRow::WS_TIMING_LABEL)
            {
                if(edge_index < max_edges)
                {
                    name = wft->GetRowCell(field, main_row, sub_row, section, edge_index, &cellStatus);

                    if(!bIsEventBased)
                    {
                        bReadOnly = true;
                    }
                    else
                    {
                        //builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
                        bCombo = true;
                    }
                }
                else if(edge_index == max_edges && bIsEventBased)
                {
                    //builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
                    bCombo = true;
                }
                else
                {
                    bReadOnly = true;
                }

                if(name == NULL || *name == '\0')
                {
                    spare_1 |= PS_IS_EMPTY;
                }

                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            }
            else // UNO_WaveformRow::WS_TIMING_EDGE
            {
                // for EventBased formats first event is "Entry state" without timing expression
                if(edge_index < max_edges && (!bIsEventBased || edge_index != 0))
                {
                    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(EXPR_BUILDER));
                    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_EXPR_CELL));
                    checkCellStatus = True;

                    const Expr * ee = wft->GetTimingExpr(main_row, sub_row, section, edge_index, &cellStatus);
                    builder.FishExpr((Expr *) ee, app->GetDisplayMode());

                    if(ee == NULL)
                    {
                        spare_1 |= PS_IS_EMPTY;
                    }
                }
                else if(bIsEventBased && edge_index != 0 && edge_index == max_edges)
                {
                    spare_1 |= PS_IS_EMPTY;
                }
                else
                {
                    bReadOnly = true;
                }

                if(!bReadOnly)
                {
                    // TYPE_AHEAD
                    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TA_TEXT_BOX));
                }
            }
        } // WS_TIMING_LABEL or WS_TIMING_EDGE

        bool bInherited = !wft->IsLocal(main_row);
        if(bInherited)
        {
            spare_1 |= ( PS_IS_READ_ONLY | PS_IS_INHERITED );
            if(ss_col != WFT_ROW_HEADING_COL)
            {
                Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }

            // we still want to be able to do the double click on the cell b/c of the
            // pattern icon. However, I have to shut off editing b/c of the undo is
            // way more complicated than ROI would dictate.
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));

            // no combo boxes in readonly
            bCombo = false;
        }

        if(checkCellStatus && !bInherited)
        {
            // only foreground colors are changed
            if(cellStatus & EV_PS_CELL_NONHOMOGENEOUS)
            {
                Pixel newColor = _gcm->get_color(MIXED_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
            // update the colors here...
            else if(cellStatus & EV_PS_CELL_USER_DEFINED)
            {
                Pixel newColor = _gcm->get_color(USER_DEF_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
            else
            {
                Pixel newColor = _gcm->get_color(INHERIT_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }

            if(cellStatus & EV_PS_CELL_NONEDITABLE)
            {
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
                spare_1 |= PS_IS_READ_ONLY;

                Pixel newColor = _gcm->get_color(EDITABLE_BG_COLOR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }

            // change both back ground and foreground for the error condition
            if(cellStatus &  EV_PS_CELL_ERROR)
            {
                Pixel newColor = _gcm->get_color(GCM_CELL_ERROR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                newColor = _gcm->get_color(CELL_ERROR_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
        } // if(checkCellStatus)
    } // if(wftRowCxt != NULL && wft != NULL)
    else
    {
        spare_1 |= PS_IS_EMPTY;
    }

    if(bReadOnly)
    {
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT|SH_READ_ONLY));
        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    }

    if (bCombo)
    {
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
    }

    if(bTopAlignment)
    {
        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

/// b/c we are using row 0 as the heading row, the labels are odd 
/// numbered rows
Boolean WaveformTableSheet::isLabelRow(int ss_row)
{
    return ((ss_row % 2) != 0);
}

void WaveformTableSheet::DrawCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) return;

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 

    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) return;

    char node_type = getRowNodeType(ss_row);
    EW_TYPE editor_type = getRowEditorType(ss_row);
    char folder_state = getRowFolderState(ss_row);
    // since we've got a tree model, what level is this row at, but we abandon
    // the root level -- hence the -1
    int level = getRowNodeLevel(ss_row);
    level = level < 0? 0: level;

    // fprintf(stderr, "drawcell::string(%d) @ level(%d) = %s\n", 
    //         ss_row,level, EV_NS(cell->FetchCellDisplayStr()));
    TR_DEBUG3 ( PSET_TOOL, BIT_6, 0,"drawcell::string(%d) @ level(%d) = %s", 
                ss_row, level, EV_NS(cell->FetchCellDisplayStr()));

    // erase the current background
    Pixel bg;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL); 

    // set up our line drawing stuff
    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );

    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);

    //   fprintf(stderr, "getToggleArea(%d, %d) from_x = %d from_y = %d to_x = %d to_y = %d \n",
    //           ss_row, ss_col, from_x,  from_y, to_x, to_y);

    int v_center_pt = top + LEVEL_QUANTA/2;

    if(node_type == TF_TREE_FOLDER)
    {
        XDrawRectangle( display, window, gc,  
                        from_x, from_y, to_x - from_x, to_y - from_y);

        if(folder_state == TF_TREE_FOLDER_OPENED)
        {
            XDrawString(display, window, gc, 
                        left + 4 + (LEVEL_QUANTA * level), 
                        v_center_pt+3, "-", strlen("-"));      

        }
        else if(folder_state == TF_TREE_FOLDER_CLOSED)
        {
            XDrawString(display, window, gc, 
                        left + 4 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "+", strlen("+"));          
        }
    }
    // ignore the otheres... we'll come here if the pin is inside a group. We had to
    // make the cell mixed in order to indent the text.
}

Boolean WaveformTableSheet::getSelectRegion(int fromRow, int toRow, int &fromMainRow, int&toMainRow)
{
    // this is going to need some object info as the sub rows may not be visible
    WaveformTableRowContext *fromRowContext = (WaveformTableRowContext*)getRowContext(fromRow);
    if(fromRowContext == NULL) { return False; }

    fromMainRow = fromRowContext->GetMainRow();

    WaveformTableRowContext *toRowContext = (WaveformTableRowContext*)getRowContext(toRow);
    toMainRow = (toRowContext != NULL)? toRowContext->GetMainRow() : GetNumMainRows() - 1;

    return fromMainRow <= toMainRow;
}

// will make an undo record of the whole block. and then remove the row.
void WaveformTableSheet::DeepClear(int ss_row, int groupId, const char * label)
{
    // there is a difference between cell entry and undo/paste. cell entry can leave kruft
    SetMode(0); // 0 or 1
    // b/c we set the mode to 0 or 1, SetCellText will first store a copy of the current
    // data and then it will call wft->CutRow which gets rid of the data that was there
    SetCellText(ss_row, WFT_PINS_COL, "", groupId, label);
    SetMode(-1);
}

void WaveformTableSheet::reverseDeleteSelected()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if (! SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
    {
        UpdateStatus("No rows are selected");
        return;
    }
        toRow = fromRow;
        toCol = fromCol;
    }
    
    // make inclusive
    toRow++;
    toCol++;

    if((fromCol <= WFT_ROW_HEADING_COL && toCol > WFT_ROW_HEADING_COL) || fromCol == WFT_PINS_COL)
    {
        clearDeepSelection(fromRow, toRow-1, "Cut" );
    }
    else 
    {
    int groupId = undoList->GetUndoGroupID();

        for(int rr = fromRow; rr < toRow; rr++)
        {
            for (int cc = fromCol; cc < toCol; cc++)
        {
                SetCellText(rr, cc, "", groupId, "Cut" ,True);
            }
        }
    }
    RedrawAll();
}

// wftrows rows get squished so reverse the delete, we only
// use this for row cut NOT for cell cuts
Boolean WaveformTableSheet::DoCustomCut()
{
    int row = 0, col = 0, tr=0, tc=0;
    if(!SelectedCells(row, col, tr, tc))
    {
        if(!EntryCell(row, col))
        {
            return False; // we'll not do anything w/ this
        }
        tr = row;
        tc = col;
    }

    // reverseDeleteSelected will recalculate the selected.
    if ( col <= WFT_PINS_COL && tc >= WFT_PINS_COL)  
    {
        // because the section table squeezes, we can't use the standard cut, so
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb
        reverseDeleteSelected(); // deletes in reverse
        return True; // don't let it do the standard cut!!
    }
    return False; // don't let it do the standard cut!!
}


void WaveformTableSheet::InsertMainRow(int main_row)
{
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    WaveformTableRowContext *wftRootCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRootCxt);
    if(wft == NULL){return;}

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "WaveformTableSheet::InsertMainRow(%d)", main_row);   
    wft->InsertRow(main_row);
    view->ReBuildViewData(wft);
}

PSetXMLEvtHandler * WaveformTableSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new WaveformTableXmlParser(this);
}

EV_String * WaveformTableSheet::serialize(int ss_row, int main_row, int mode)
{
    int row_start_idx = -1, row_end_idx = -1;

    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0){ return rtval;}

    // this is going to need some object info as the sub rows may not be visible
    WaveformTableRowContext *rowContext = (WaveformTableRowContext*)getRowContext(0);
    if(rowContext == NULL){ return rtval;}

    UNO_WaveformTable * wft = GetWaveformTableObject(rowContext);
    if(wft== NULL){ return rtval;}

    const char * pinString = ( main_row >= wft->GetNumMainRows() ) ? "" : wft->GetRowCell(UNO_WaveformRow::WS_PINS, main_row);
    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n";
    if(!m_bFormatChangesSerialization)
    {
        output += "<Pins>";
        output += pinString;
        output += "</Pins>\n";

        // alias chars for both sections
        const char *pAlias = wft->GetRowCell(UNO_WaveformRow::WS_ALIAS, main_row, -1);

        output += "<Alias>\n";
        output += ( pAlias ? pAlias : "" );
        output += "</Alias>\n";

        // first sub_row should start out as -1 to catch the main row's data
        row_start_idx = -1;
        row_end_idx =  (main_row >= wft->GetNumMainRows())? -1 : wft->GetNumSubRows(main_row);
    }
    else
    {
        WaveformTableRowContext *pRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
        if(pRowCxt)
        {
            row_start_idx = pRowCxt->GetSubRow();
            if(main_row < wft->GetNumMainRows())
            {
                row_end_idx = row_start_idx + 1;
            }
        }
    }

    
    for(int sr = row_start_idx; sr < row_end_idx; sr++)
    {
        char sub_row_string[32];
        sprintf(sub_row_string, "%d", sr);

        output += "<SubRow>\n<Index>";
        output += sub_row_string;
        output += "</Index>\n";

        if(!m_bFormatChangesSerialization)
        {
            const char * tag =  wft->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main_row, sr);
            output += "<Tag>\n";
            output += tag;
            output += "</Tag>\n";

            const char *ioFormat =  wft->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main_row, sr);
            if(ioFormat)
            {
                output += "<IOFormat>\n";
                output += ioFormat;
                output += "</IOFormat>\n";
            }
        }

        for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
        {
            if(!wft->HasSection(main_row, sr, (WS_Component)section))
            {
                continue;
            }

            output += "<Section>\n";
            sprintf(buff, "%d", section);
            output += buff;
            output += "</Section>\n";

            evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;

            const char * format = wft->GetRowCell(UNO_WaveformRow::WS_FORMAT, main_row, sr,
                                                  (WS_Component)section, -1, &cellStatus);
            // if the mode is paste or the cell is user defined, then copy it.
            //if(format && *format != '\0' && (mode==1 || cellStatus & EV_PS_CELL_USER_DEFINED))
            if(format && *format != '\0')
            {
                output += "<Format>\n";
                output += format;
                output += "</Format>\n";
            }

            int max_edges = wft->GetNumMarkerEvents(main_row, sr, (WS_Component)section);

            //is current section event based
            bool bEventBased = (format && strcmp(format, UNO_WaveformRow::EventBasedFormat()) == 0);

            for(int edge_index=0; edge_index < max_edges; edge_index++)
            {
                const char * cell_string = NULL;

                const Expr * ee = wft->GetTimingExpr(main_row, sr, (WS_Component)section, edge_index, &cellStatus);
                cell_string = get_expr_string((Expr *) ee);

                // if the mode is paste or the cell is user defined, then copy it.
                if(cell_string && (mode==1 || cellStatus & EV_PS_CELL_USER_DEFINED))
                {
                    char col_id[32];
                    sprintf(col_id, "<Edge%d>",edge_index);
                    output += col_id;
                    output += cell_string;
                    sprintf(col_id, "</Edge%d>\n",edge_index);
                    output += col_id;
                }

                if(bEventBased)
                {
                    const char * lbl_string =
                        wft->GetRowCell(UNO_WaveformRow::WS_TIMING_LABEL, main_row, sr,
                                        (WS_Component)section, edge_index);
                    if(lbl_string)
                    {
                        char col_id[32];
                        sprintf(col_id, "<Labl%d>", edge_index);
                        output += col_id;
                        output += lbl_string;
                        sprintf(col_id, "</Labl%d>\n", edge_index);
                        output += col_id;
                    }
                }
            }
        }
        output += "</SubRow>\n";
    }
    output += "</MainRow>\n";
    return(rtval);
}

int WaveformTableSheet::getMaxMainRows()
{
    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return -1;}

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft == NULL){return -1;}

    SharedMemory::lock shmLock;

    // What are we operating on?
    return wft->GetNumMainRows(); // if we're on an empty row, then we'll append
}

int WaveformTableSheet::getMainRow(int ss_row)
{
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    if(wftRowCxt)
    {
        return wftRowCxt->GetMainRow();
    }
    return -1;
}

void WaveformTableSheet::setMainRow(int main_row)
{
    for(int ss_row = 0; ss_row < NRows()-1; ss_row++)
    {
        WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
        if(wftRowCxt && wftRowCxt->GetMainRow() == main_row)
        {
            ChangeEntryCell(ss_row, WFT_PINS_COL);
            break;
        }
    }
}

void WaveformTableSheet::VScrolledEvent()
{
    Widget vsb = NULL;
    WFTGraphicsView * graphicsSheet = GetGraphics();
    XtVaGetValues(GetWidget(), spreadsheetNvScrollBar, &vsb, NULL);
    if(vsb == NULL){return;}

    int position = 0;
    XmScrollBarGetValues (vsb, &position,NULL,NULL,NULL);

    if(graphicsSheet)
    {
        // adjust GraphicsSheet Rows heights (set the same as in WaveformTableSheet)
        static int numRows = 0;
        static int *row_heights = NULL;

        numRows = NRows();
        if(numRows > 0 && numRows == graphicsSheet->NRows())
        {
            row_heights = new int[numRows + 1];
            if(row_heights)
            {
                memset(row_heights, 0, sizeof(int)* numRows);
                GetRowHeights(row_heights);

                for (int i = 0; i < numRows; i++)
                    row_heights[i] = (row_heights[i] > 0 ? row_heights[i] : 0);

                graphicsSheet->SetRowHeights(row_heights, True, 0, numRows - 1, False, True);

                delete [] row_heights;
                row_heights = NULL;
            }
        }

        graphicsSheet->ScrollVertically(position + 1, False); // +1 for correct synchronization. ???
    }
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a Browser MouseEvent. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean WaveformTableSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch( event->type ) {
        case ButtonPress:
            {
                if( event->xbutton.button == 1 ) {

                    int main_row = getMainRow(ss_row);
                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                            Unselect(); // clear any selection
                            // we have to dump the cache and redraw
                            UpdateDisplay(); // we want to see the new structure
                            FlushContents(); // we need new data in the cache
                            setMainRow(main_row);
                            break;
                        case WAS_DOUBLE_CLICKED:
                            break;
                        case WAS_SELECTED:
                            break;
                        default:
                            break;

                    }
                }
            }
            break;
    }
    return(TRUE);
}

// timing relationships to another edge
void WaveformTableSheet::CtrlMouseLEvent(int ss_row, int ss_col, XEvent *event)
{
    int row = 0, col = 0, tr = 0, tc = 0;
    if ( !SelectedCells(row, col, tr, tc) )
    {
        if ( !EntryCell(row, col) )
        {
            return;
        }

        tr = row;
        tc = col;
    }

    if(tr != row || tc != col ||
       row <=0 || row >= NRows() ||
       col < WFT_BEGIN_TIMING || col >= NCols() ||
       isLabelRow(row) || m_adapter == NULL ||
       isReadOnly(m_adapter->GetCell(row, col)))
    {
        return;
    }

    if(ss_row > 0 && ss_row < NRows() &&
       ss_col >= WFT_BEGIN_TIMING && ss_col < NCols() &&
       !isLabelRow(ss_row))
    {
        SharedMemory::lock shmLock;

        Expr *expr_ptr = getCellExpr(ss_row, ss_col);
        if(expr_ptr && expr_ptr->GetName() )
        {
            SetCellText(row, col, expr_ptr->GetName());
        }
    }
}

void WaveformTableSheet::SelectionChange()
{
    static int change_in_process = 0;
    if(HasSelection() == SH_ROW_SELECTION && !change_in_process)
    {
        change_in_process = 1;
        int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;

        if (SelectedCells(fromRow, fromCol, toRow, toCol))
        {
            WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(toRow);
            if(wftRowCxt)
            {
                int spanning = wftRowCxt->GetRowSpan();

                // if possitive, then this row spans other rows.
                if(spanning > 0)
                {
                    toRow += spanning -1;
                }
            }

            SelectRows(fromRow, toRow);
        }
        change_in_process = 0;
    }
}


// only applies to row 0 or columns 0 && 1
// Column WFT_FORMAT_NAME_COL overlaps WFT_FORMAT_DATA_COL
// Column WFT_BEGIN_TIMING overlaps anything greater.
Boolean WaveformTableSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                       int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;    

    // are we in the ball park?
    if( m_adapter && ss_row == 0 && ss_col >= WFT_BEGIN_TIMING && ss_col < NCols() )
    {
        // timing spanning here
        if(ss_col == WFT_BEGIN_TIMING)
        {
            toRow = ss_row;
            toCol = NCols()-1;
        }
        else if(ss_col > WFT_BEGIN_TIMING && ss_col < NCols())
        {
            hideit = True;
            obscuringRow = ss_row;
            obscuringCol = WFT_BEGIN_TIMING;
        }
    }
    else if(ss_col <= WFT_DIRECTION_COL && m_adapter && ss_row > 0 && ss_row < NRows()-1)
    {
        WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
        if(wftRowCxt)
        {
            int num_sections = wftRowCxt->GetNumSections();
            int spanning = wftRowCxt->GetRowSpan();
            int obj_row = ss_row - 1; // without header

            toCol = ss_col;
            obscuringCol = ss_col;

            if(ss_col <= WFT_PINS_COL)
            {
                // if possitive, then this row spans other rows.
                if(spanning > 0)
                {
                    toRow = ss_row + spanning -1;
                }
                // if negative, then it tells the offset from ss_row of who is hiding it
                else if(spanning < 0)
                {
                    hideit = True;
                    obscuringRow = ss_row + spanning;
                }
            } // (ss_col <= WFT_PINS_COL)
            else if(ss_col == WFT_ALIAS_COL)
            {
                if( obj_row % 2 == 0 )
                {
                    toRow = ss_row+1;
                }
                else
                {
                    hideit = True;
                    obscuringRow = ss_row-1;
                }
            } // (ss_col == WFT_ALIAS_COL)
            else if(ss_col == WFT_DIRECTION_COL && num_sections > 1 && spanning < 0)
            {
                if(spanning == -1)
                {
                    toRow = ss_row + 2;
                }
                else
                {
                    hideit = True;
                    obscuringRow = ss_row + spanning + 1;
                }
            } // (ss_col == WFT_DIRECTION_COL)
        }// if(wftRowCxt)
    }

    return(hideit);
}

void WaveformTableSheet::EntryCellChange(int row, int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    if (col == WFT_PINS_COL)
    {
        // look for pin finder, if they switch cells, re-map it.
        if(app->IsPinFinderEnabled())
        {
            invokePinFinder();
        }

        if(pWFRInheritanceDlg && pWFRInheritanceDlg->IsManaged())
        {
            invokeWFRInheritanceDlg();
        }
    }
    else if (col == WFT_ALIAS_COL && m_pAliasSelector && m_pAliasSelector->IsManaged())
    {
        invokeAliasFinder(row, col);
    }

    WaveformTableEditor * ed = (WaveformTableEditor*)GetEditor();
    if(ed == NULL){return;}

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)  {return;}

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID, value._sensistive, True);
}

Boolean WaveformTableSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WaveformTableEditor::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION || 
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "WaveformTableEditor::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = ( spare1 & PS_IS_READ_ONLY ) || ( spare1 & PS_IS_INHERITED );
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WaveformTableEditor::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if (entry_id == COPY_MENU_ID && !bEmpty)
    {
        return True;
    }

    // this column is a little special 
    if(ss_col == WFT_PINS_COL || selection_type == SH_ROW_SELECTION)
    {
        if(!bEmpty && bMainRow)
        {
            if ( (entry_id == OUTLINE_CUT_MENU_ID && !bReadOnly) ||
                 entry_id == OUTLINE_COPY_MENU_ID )
            {
                return True;
            }
        }
        if(entry_id == OUTLINE_PASTE_MENU_ID && !bReadOnly)
        {
            return True;
        }
    }

    if (!bReadOnly)
    {
        if (entry_id == PASTE_MENU_ID || (entry_id == CUT_MENU_ID && !bEmpty))
        {
            return True;
        }
    }

    return False;
}

void WaveformTableSheet::UpdateDisplay()
{
    SetObject(True);
    UpdateGraphics();
}

void WaveformTableSheet::UpdateGraphics()
{
    WFTGraphicsView * graphicsView = GetGraphics();
    if(graphicsView) {
        graphicsView->UpdateDisplay();
    }
}

// zap the cache
void WaveformTableSheet::zapCache()
{
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}

    adapter->Zap();
    rebuildSignalList();
}


/**
 * Zap the cache. If suppressRedraw is true, then we don't do a redraw after and we
 * don't UpdateGraphics. If you need to update the graphics then make sure you 
 * either allow the default or set suppressRedraw to false.
 * 
 * @param suppressRedraw -- by default, suppressRedraw == False
 */
void WaveformTableSheet::FlushContents(Boolean suppressRedraw) 
{
    zapCache(); // causes a signal list rebuild

    DestroyWaveformTableChoice(gTIMING_SHOW_EXPR_STR);
    gTIMING_SHOW_EXPR_STR = NULL;
    DestroyWaveformTableChoice(gTIMING_SHOW_VALUE_STR);
    gTIMING_SHOW_VALUE_STR = NULL;

    if( !suppressRedraw ){
        RedrawAll();
        UpdateGraphics();    
    }
}


/// Get the applications waveform table view data
/// \todo we may have more than 1 view for the waveform tables... haven't dealt w/ that yet   o have we??
WaveformTableInternalViewData * WaveformTableSheet::getWaveformTableViewData()
{
    WaveformTableEditor * ed = (WaveformTableEditor*)GetEditor();
    if(ed == NULL){return NULL;}

    EW_Context * cxt = ed->GetContext();
    if(cxt == NULL){return NULL;}

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return NULL;}

    return (WaveformTableInternalViewData*)app->GetViewData(EW_WAVEFORM_TABLE_EDITOR, cxt->m_name);
}

void WaveformTableSheet::SearchPins(boolean /*bGoToFirst*/, boolean /*bWrapOk*/, boolean /*bGoDown*/, EV_Pgid /*pgid*/)
{
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    WaveformTableRowContext *wftRootCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable * wft = GetWaveformTableObject(wftRootCxt);

    if (wft == NULL) {
        return;      //don't report, this would be a programming error  
    }

    SharedMemory::lock shmLock;
#if 0 /// \todo finish WaveformTableSheet::SearchPins
    EVM_PinModes * pm_pointer = wft->GetPin();
    if (pm_pointer == NULL) {
        return;      //don't report, this would be a programming error  
    }

    const EVM_PinModesRow * pmRow = NULL;
    int main_row = 0;

    // We're only looking for the first occurance of the pgid.
    if (bGoToFirst) {
        
        // get row which contains at least one pin of Pgid passed 
        // in and return that row position (start the find from
        // 'row_index')             
        pmRow = pm_pointer->FindRow (pgid, main_row, TRUE);  
    }
    else {
        int ignore_col = 0;
        int inc = bGoDown ? +1 : -1;
        int ss_row = 0;

        // in the invokation, I verify that the sheet has had an entrycell set. If I'm wrong, then 
        // we'll go to row = 0, col = 0. so EVS
        EntryCell(ss_row, ignore_col);

        // figure out where do we go from here?
        ss_row+= inc; // increment past were we are now
        if (bWrapOk && (ss_row >= NRows()-1)) {
            ss_row = 0;
            UpdateStatus("Search wrapped around to the top.");
        }
        else if (bWrapOk && (ss_row < 0)) {
            ss_row = NRows()-1;
            UpdateStatus("Search wrapped around to the bottom.");
        }

        // set up the context of the edit here, if NULL, then we're on the empty row
        WaveformTableRowContext *pinRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
        if(pinRowCxt != NULL)
        {
            main_row = pinRowCxt->GetMainRow();
        }
        
        // get row which contains at least one pin of Pgid passed 
        // in and return that row position (start the find from
        // 'main_row')
        pmRow = pm_pointer->FindRow (pgid, main_row, bGoDown); 

        if ((pmRow == NULL) && (bWrapOk)) 
        {
            // if we didn't find it, wrap and try again
            // figure out where do we go from here?
            if (inc == 1) {
                main_row = 0;
                UpdateStatus("Search wrapped around to the top.");
            }
            else  {
                main_row = psetup->GetNumPinModesRows()-1;
                UpdateStatus("Search wrapped around to the bottom.");
            }
            pmRow = pm_pointer->FindRow (pgid, main_row, bGoDown); 
        }
    }
    // if we found something, then highlight it for the user
    if (pmRow != NULL) 
    {
        int ss_row = 0;

        Unselect();
        // main_row will be pointing at a main row where it was found
        for(ss_row = 0; ss_row < NRows()-1; ss_row++)
        {
            WaveformTableRowContext *tmpCxt = (WaveformTableRowContext*)getRowContext(ss_row);
            if(tmpCxt != NULL && main_row == tmpCxt->GetMainRow())
            {
                break;
            }
        }

        SelectCells(ss_row, WFT_PINS_COL, ss_row, WFT_PINS_COL);
        ChangeEntryCell(ss_row, WFT_PINS_COL);
        ScrollVertically(ss_row, False);
        UpdateStatus("Found pin or pin group.");
    }
    else {
        Unselect();
        AlertStatus("Pin or pin group not found.");
    }
#endif   
}

extern void ManageDialogCenteredOnPointer(Widget dialogChild);
/**
 * Creates and displays the Locate Pin dialog (do not confuse
 * this with its sub Pin Finder dialog.... sheesh
 * 
 * @param seed   String to start searching for.
 */
void WaveformTableSheet::invokePinSearch(const char * seed)
{
    Widget searchPinsBox = psetToolApp->GetPinSearchDlog(seed);
    if (searchPinsBox) ManageDialogCenteredOnPointer(searchPinsBox);
}



Boolean WaveformTableSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                     Boolean isCellOp, SHUndoEvent * doEvent)
{
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if ( got == NULL && text && *text == '\0' ) // object string is NULL, 
    {
        return True; // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) 
        {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    // set up the context of the edit here
    UNO_WaveformTable * wft = NULL;

    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return(True); }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(ss_row);
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    wft = GetWaveformTableObject(wftViewCxt);

    if(wft)
    {
        SharedMemory::lock shmLock;
        // What are we operating on?
        // set up the main row to be something useful if we are on the last row.
        int main_row = wft->GetNumMainRows();
        int sub_row = -1;
        WS_Component section = UNO_WaveformRow::WSC_LAST_FMT;

        if(wftRowCxt)
        {
            main_row = wftRowCxt->GetMainRow();
            sub_row = wftRowCxt->GetSubRow();
            section = wftRowCxt->GetSection();
        }

        if(ss_col == WFT_ALIAS_COL)
        {
            // before set
            int num_sections = GetNumSections(wft, main_row, sub_row);

            if(!wft->SetRowCell(UNO_WaveformRow::WS_ALIAS, text, main_row, sub_row))
            {
                EV_String msg;
                msg.sprintf("Failed to set the Alias to \"%s\"", text ? text : "empty string");
                UpdateStatus(msg.getSafeString());

                if (doEvent) doEvent->SetDone(True);
            }
            else
            {
                // if section number changed, clear undo/redo
                if (num_sections != GetNumSections(wft, main_row, sub_row))
                {
                    UndoList * ulist = getUndoList();
                    if (ulist) ulist->Clear();

                    if (doEvent) doEvent->SetDone(True);
                }

                view->ReBuildViewData(wft);
                zapCache();
                UpdateDisplay();
                RedrawAll();
            }
        }
        else if(ss_col == WFT_DIRECTION_COL)
        {
            if(!wft->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, text, main_row, sub_row, section))
            {
                EV_String msg;
                msg.sprintf("Failed to set the Direction to \"%s\"", text ? text :"empty string");
                UpdateStatus(msg.getSafeString());

                if (doEvent) 
                {
                    doEvent->SetDone(True);
                }
            }
            else
            {
               view->ReBuildViewData(wft);
               FlushContents();
            }
        }
        else if(ss_col == WFT_PINS_COL)
        {
            // we should never use the default ss entry undo for this sheet.
            if (doEvent) 
            {
                doEvent->SetDone(True);
            }

            psetToolApp->SetWatchCursor(True);

            int num_main_rows = wft->GetNumMainRows();
            EV_String * undoData = serialize(ss_row, main_row);

            // are we adding or changing?
            if(text && *text != '\0')
            {
                Boolean isNewRow = (main_row >= num_main_rows);
                if(isNewRow)
                {
                    InsertRows(2, ss_row, False, -1, NULL, True);
                    insertRows(ss_row, ss_row+1);// if I use modifyData I have to use the ss tab delimit data 
                }

                if(GetMode() != -1 && !isNewRow)
                {
                    // clear out the innards but leaves the row there
                    wft->CutRow(main_row);
                }

                if(!setPins(wft, main_row, text))
                {
                    EV_String msg;
                    if(isNewRow){
                        msg.sprintf("Failed to add \"%s\" to the pin.", text);
                    }
                    else{
                        msg.sprintf("Failed to set \"%s\" in the pin row.", text);
                    }

                    UpdateStatus(msg.getSafeString());

                    if(isNewRow)
                    {
                        deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                        DeleteRows(2, ss_row, False, -1, NULL, True);
                    }
                }
                else 
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, main_row, -1, undoData, groupId, label));
                    undoData = NULL;

                    view->ReBuildViewData(wft);
                    zapCache();
                    UpdateDisplay();
                    RedrawAll();
                }
            }
            // text is empty or NULL, so we're deleting this row
            else if(num_main_rows >= main_row && sub_row <= 0)
            {
                // in order to recover, we may need to first insert a row and then use the undo data
                // we need to know in advance what it's going to be. So, figure it out here and then
                // have serialize encode it.
                Boolean bInsertToRecover = (main_row == num_main_rows-1)? False: True;

                if(!setPins(wft, main_row, text))
                {
                    if(safe_got)
                    {
                        EV_String msg;
                        msg.sprintf("Failed to delete \"%s\" from the waveform table.", safe_got);
                        UpdateStatus(msg.getSafeString());
                    }
                }
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND, 
                                                       this, main_row, -1, undoData, groupId, label));
                    undoData = NULL;

                    deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                    DeleteRows(2, ss_row, False, -1, NULL, True);

                    view->ReBuildViewData(wft);
                    zapCache();
                    UpdateDisplay();
                    RedrawAll();
                }
            }

            // we didn't do anything... don't add an undo then
            if(undoData)
            {
                delete undoData;
                undoData = NULL;
            }
            psetToolApp->SetWatchCursor(False);
        }
        else if(ss_col == WFT_ROW_NUMBER_COL)
        {
            // are we adding or changing?
            if(text)
            {
                if(!wft->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, text, main_row, sub_row)) {
                    EV_String msg;
                    msg.sprintf("Failed to set the tag to \"%s\"", text?text:"empty string");
                    UpdateStatus(msg.getSafeString());

                    if (doEvent) 
                    {
                        doEvent->SetDone(True);
                    }
                }

                // not using FlushContents so that we don't change the format string caches.
                zapCache();
                RedrawAll();

                WaveformTableEditor* ed = (WaveformTableEditor*)GetEditor();
                if(ed) ed->UpdateGraphics();
            }
        }
        else // WS_FORMAT, WS_TIMING_LABEL, WS_TIMING_EDGE
        {
            // watch out for error tool, not doing so will bring you the grab
            // of death! This means ungrab the pointer and make sure the request
            // is granted before continuing on. Note that if this is being called
            // as a result of the PostBGMenu (i.e., completeEntry), then when 
            // we call the menu popup, the pointer will be re-grabbed on our 
            // behalf.
            XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);      
            XtUngrabKeyboard(GetWidget(), CurrentTime);
            XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
            XSync(XtDisplay(GetWidget()), False);   // wait until request occurs

            WS_DataFields field = getWaveformTableField(ss_row, ss_col);
            int edge_index = getWaveformTableEdge(ss_col);

            if(field == UNO_WaveformRow::WS_FORMAT)
            {
                // we should never use the default ss entry undo for this sheet.
                if (doEvent)
                {
                    doEvent->SetDone(True);
                }

                psetToolApp->SetWatchCursor(True);

                int num_sections = GetNumSections(wft, main_row, sub_row);
                WS_DataFields field = UNO_WaveformRow::WS_FORMAT;
                WaveformTableInternalViewData *pView = getWaveformTableViewData();

                char *pNewFormat2 = NULL;
                //char *pOldFormat2 = NULL;
                WS_Component section2 = UNO_WaveformRow::WSC_LAST_FMT;
                bool bSuccess = true;

                m_bFormatChangesSerialization = true;
                EV_String * undoData = serialize(ss_row, main_row);
                m_bFormatChangesSerialization = false;

                if(num_sections > 1 && section != UNO_WaveformRow::WSC_LAST_FMT)
                {
                    bool bSwitchToEvents = text && strcmp(text, UNO_WaveformRow::EventBasedFormat()) == 0;
                    bool bSwitchFromEvents = safe_got && strcmp(safe_got, UNO_WaveformRow::EventBasedFormat()) == 0;

                    if(bSwitchToEvents || bSwitchFromEvents)
                    {
                        if(section == UNO_WaveformRow::WSC_DRV)
                        {
                            section2 = UNO_WaveformRow::WSC_CMP;
                        }
                        else
                        {
                            section2 = UNO_WaveformRow::WSC_DRV;
                        }

                        if(bSwitchToEvents)
                        {
                            pNewFormat2 = SHStrDup(UNO_WaveformRow::EventBasedFormat());
                        }
                        /*
                        else
                        {
                            EVO_PatSetup *psetup = NULL;

                            if(pView)
                            {
                                psetup = (EVO_PatSetup *)TR_FindSymbol( pView->GetPSetupName(), EV_PAT_SETUP);
                            }

                            pNewFormat2 = SHStrDup(wft->GetDefaultFormat(main_row, sub_row, section2, psetup));
                        }
                        */

                        //pOldFormat2 = SHStrDup(wft->GetRowCell(field, main_row, sub_row, section2, -1));
                    }
                }

                bSuccess = wft->SetRowCell(field, text, main_row, sub_row, section, -1);
                if(!bSuccess ||
                   (section2 != UNO_WaveformRow::WSC_LAST_FMT &&
                    !wft->SetRowCell(field, pNewFormat2, main_row, sub_row, section2, -1)))
                {
                    if(bSuccess)
                    {
                        // restore
                        wft->SetRowCell(field, safe_got, main_row, sub_row, section, -1);
                    }

                    EV_String msg;
                    msg.sprintf("Failed to set format \"%s\" in the waveform table.", text ? text : "");
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, main_row,
                                                       -1, undoData, groupId, label));
                    undoData = NULL;

                    undoList->AddOp( new sheetUndoOp(this, ss_row, ss_col, text, safe_got, groupId, label));

                    if(pView)
                    {
                        pView->ReBuildViewData(wft);
                    }
                }

                zapCache();
                RedrawAll();

                WaveformTableEditor* ed = (WaveformTableEditor*)GetEditor();
                if(ed) ed->UpdateGraphics();

                if(undoData)
                {
                    delete undoData;
                }
                delete []pNewFormat2;
                pNewFormat2 = NULL;

                //if(pOldFormat2)
                //{
                //    delete pOldFormat2;
                //}

                psetToolApp->SetWatchCursor(False);
            }
            else if(field == UNO_WaveformRow::WS_TIMING_EDGE || field == UNO_WaveformRow::WS_TIMING_LABEL)
            {
                if(!wft->SetRowCell(field, text, main_row, sub_row, section, edge_index))
                {
                    EV_String msg;
                    msg.sprintf("Failed to set field in the waveform table.");
                    UpdateStatus(msg.getSafeString());

                    if (doEvent) 
                    {
                        doEvent->SetDone(True);
                    }
                }
                else
                {
                    view->ReBuildViewData(wft);

                    zapCache();
                    RedrawAll();

                    WaveformTableEditor* ed = (WaveformTableEditor*)GetEditor();
                    if(ed) ed->UpdateGraphics();
                }
            }
        }
    } // if(wft)
    return(True);
}

void ComputeTime(user_wave_defs* wave, double max_time)
{
    for(int stream = DCE_DRIVE; stream < DCE_NUM_STREAMS; stream++)
    {
        int back_fill = 0;
        double last_time = TR_NO_FLOAT;
        int max_event = wave->get_num(stream);
        for(int event = 0; event < max_event; event++)
        {           
            double edge_time = wave->get_time(stream, event);

            if(edge_time != TR_NO_FLOAT)
            {
                double back_time = wave->get_time(stream, back_fill);

                // fill in ghost times
                if(back_time == TR_NO_FLOAT)
                {
                    double chunk = last_time == TR_NO_FLOAT ? (edge_time)/((event - back_fill) + 1)
                                    :(edge_time - last_time)/((event - back_fill) + 1);
                    for(int item = back_fill; item < event; item++)
                    {
                        last_time = last_time == TR_NO_FLOAT ? 0.0 : last_time + chunk;
                        wave->JamComputedTime( stream, item, last_time);
                    }
                }
                back_fill = event;
                last_time = edge_time;
            }
        }

        if(max_event > 0 && back_fill < max_event -1)
        {
            double chunk = last_time == TR_NO_FLOAT ? (max_time)/((max_event - back_fill)+1)
                             :(max_time - last_time)/((max_event - back_fill)+1);
            for(int item = back_fill; item < max_event; item++)
            {
                last_time = last_time == TR_NO_FLOAT ? 0.0 : last_time + chunk;
                // determine the difference between 0th event and a middle event
                if(wave->get_time(stream, item) == TR_NO_FLOAT)
                {
                    wave->JamComputedTime( stream, item, last_time);
                }
            }
        }
#if 0
        fprintf(stderr, "ComputeTime(stream %d max events %d max time %0.12lf)\n",
                stream, max_event, max_time);

        for(int pitem = 0; pitem < max_event; pitem++)
        {
            double ptime = wave->get_time(stream, pitem);
            fprintf(stderr, "\tevent %d time %0.12lf percentege %f)\n",pitem, ptime, (max_time-ptime)/max_time);
        }
#endif
    }
}
// SPR 159569
// this function calculates max data ratio
int getDataRatio(const EVO_PatSetup *psetup)
{

  int maxDataRatio = 1;

  if (psetup == NULL)
  {
    return maxDataRatio;
  }

  SharedMemory::lock shmLock;

  int numDomains = psetup->GetNumDomains();
  for (int domIdx = 0; domIdx < numDomains; ++domIdx)
  {
    int numDR = psetup->GetNumDataRatio(domIdx);
    
    int prevRatio = 1;//sboyajya: SPR166109
    
    for (int domDRIdx = 0;  domDRIdx  < numDR; ++domDRIdx)
    {
      int dataRatio = psetup->GetDataRatio(domIdx, domDRIdx);
        if (dataRatio > maxDataRatio)
        {
          maxDataRatio = dataRatio;
        }

        //sboyajya: SPR166109
        // For not MTD, only if there is 1 segment (numDR is 1) or 
        // data ratios in all segments are the same (for example, numDR is 2,
        // ratio of GX is 8 and ratio of MP is 8), T0 should be deleted to maxDataRatio. 
        // Otherwise it is already deleted to ratio in WaveformData.
        // See usage of ratio in FILL_IN_STUFF function.
        if (numDomains == 1)
        {
            if ((domDRIdx > 0) && (dataRatio != prevRatio))
            {                
                maxDataRatio = 1;
                break;
            }

            prevRatio = dataRatio;
        }
        //
    }
  }

  return maxDataRatio;
}

// SPR 159569
// interface is changed. int & ratio is added
double FILL_IN_STUFF(UNO_WaveformTable *wft, const EVO_PatSetup *psetup, user_wave_defs* wave, signal_row* sigrow,
                     int main_row, int sub_row, WS_Component section, ev_ExprDisplayMode mode,
                     int numDomains, int ratio)
{
    double largest_time = 0.0;

    if(wft)
    {
        SharedMemory::lock shmLock;

        WaveformData waveFormData;
        wft->GetWaveform(main_row, sub_row, section, psetup, waveFormData);

        if(sigrow)
        {
          double T0 = waveFormData.GetT0Value(siteNumber);
          if (T0 != TR_NO_FLOAT)
          {
            Expr *newExprT0 = NULL;
            if (numDomains == 1 && ratio > 1)
            {
              const char *oldT0 = waveFormData.GetT0(ev_ShowExpr);
              if (oldT0)
              {
                // newT0 = oldT0/ratio
                char buf[12];
                sprintf(buf,"/%u", ratio);
                std::string str = std::string(oldT0) + buf;
                const char *exprString = str.c_str();
                newExprT0 = new(BASE_SHMINFO) Expr(exprString);
              }
              if (newExprT0)
              {
                double T0 = newExprT0->GetValue(siteNumber);
                sigrow->set_T0_value(T0);
                sigrow->set_T0_name((char*)newExprT0->DisplayCell(mode));
                largest_time = (largest_time > T0) ? largest_time : T0;
              }
            } //if (numDomains == 1 && ratio > 1)
            if (numDomains > 1 || ratio == 1 || newExprT0 == NULL)
            {
              sigrow->set_T0_value(T0);
              sigrow->set_T0_name((char*)waveFormData.GetT0(mode));
              largest_time = (largest_time > T0) ? largest_time : T0;
            }
            if (newExprT0)
            {
              delete newExprT0;
            }
          } // if (T0 != TR_NO_FLOAT)

          double Cn = waveFormData.GetCnValue(siteNumber);
          if (Cn != TR_NO_FLOAT )
          {
            Expr *newExprCn = NULL;
            if (numDomains == 1 && ratio > 1)
            {
              const char *oldCn = waveFormData.GetCn(ev_ShowExpr);
              if (oldCn)
              {
                // newCn = oldCn/ratio
                char buf[12];
                sprintf(buf,"/%u", ratio);
                std::string str = std::string(oldCn) + buf;
                const char *exprString = str.c_str();
                newExprCn = new(BASE_SHMINFO) Expr(exprString);
              }
              if (newExprCn)
              {
                double Cn = newExprCn->GetValue(siteNumber);
                sigrow->set_Cn_value(Cn);
                sigrow->set_Cn_name((char*)newExprCn->DisplayCell(mode));
                largest_time = (largest_time > Cn) ? largest_time : Cn;
              }
            } //if (numDomains == 1 && ratio > 1)
            if (numDomains > 1 || ratio == 1 || newExprCn == NULL)
            {
              sigrow->set_Cn_value(Cn);
              sigrow->set_Cn_name((char*)waveFormData.GetCn(mode));
              largest_time = (largest_time > Cn) ? largest_time : Cn;
            }
            if (newExprCn)
            {
              delete newExprCn;
            }
          } // if (Cn != TR_NO_FLOAT )
        } // if(sigrow)

        // start on the Drive stream and end w/ the Compare stream
        for(int stream = DCE_DRIVE; stream < DCE_NUM_STREAMS; stream++)
        {
            bool bDrive = (stream == DCE_DRIVE);
            int max_event = bDrive ? waveFormData.GetNumDrive() : waveFormData.GetNumCompare();

            for(int event = 0; event < max_event; event++)
            {
                UTL_StateType state = bDrive ? waveFormData.GetDriveEvent(event) : waveFormData.GetCompareEvent(event);
                const char * time_string = bDrive ? waveFormData.GetDriveTiming(event, mode) : waveFormData.GetCompareTiming(event, mode);
                double edge_time = bDrive ? waveFormData.GetDriveValue(event, siteNumber) : waveFormData.GetCompareValue(event, siteNumber);

                wave->put_event(stream, state, edge_time, time_string );

                if(edge_time != TR_NO_FLOAT)
                {
                    largest_time = (largest_time > edge_time) ? largest_time : edge_time;
                }
            }
        }
    }
    return(largest_time);
}

void WaveformTableSheet::rebuildSignalList()
{
    if(m_signal_list)
    {
        delete m_signal_list;
        m_signal_list = NULL;
    }

    m_signal_list = new signal_list();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return ;
    }
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL){return;}

    const EW_Context *wftViewCxt = view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft == NULL) { return; }

    SharedMemory::lock shmLock;

    //m_signal_list->SetClocksCnt(wft->GetNumClocks());

    int num_rows = view->GetNumVisible();
    int max_edges = wft->GetMaxMarkerEvents();
    max_edges = (max_edges <= 0)?1:max_edges;

    EVO_PatSetup *psetup = (EVO_PatSetup *)TR_FindSymbol( view->GetPSetupName(), EV_PAT_SETUP);
    //fprintf(stderr, "EVO_PatSetup name: %s, ptr: %p\n", EV_NS(view->GetPSetupName()), psetup);
    
    // SPR 159569
    // for FILL_IN_STUFF and m_signal_list->SetT0
    int ratio = 1;
    int numDomains = 1;

    if(psetup)
    {
      numDomains = psetup->GetNumDomains();
      ratio = getDataRatio(psetup);
    }

    for(int row = 0; row < num_rows; row++)
    {
        signal_row * sigrow = m_signal_list->get_signal_row( row );
        user_wave_defs *ww = NULL;
        if(sigrow == NULL)
        {
            m_signal_list->set_row(row);
            sigrow = m_signal_list->get_signal_row ( row );
        }

        // b/c every row will have an associated format, we will do the waves then
        if(sigrow) { 
            ww = sigrow->get_wave();
        }

        if( ww == NULL && sigrow != NULL)
        { 
            ww = new user_wave_defs;
            sigrow-> set_wave ( ww );
        }

        WaveformTableRowContext *wftRowCxt = (WaveformTableRowContext*)getRowContext(row+1);
        if( ww  && wftRowCxt)
        {
            int main_row = wftRowCxt->GetMainRow();
            int sub_row = wftRowCxt->GetSubRow();
            WS_Component section = wftRowCxt->GetSection();

            // SPR 159569
            // interface is changed. int & ratio is added
            double largest_time = FILL_IN_STUFF( wft, psetup, ww, sigrow, 
              main_row, sub_row, section, app->GetDisplayMode(),
              numDomains,ratio);

            m_signal_list->SetLargestTime(largest_time);
        }
    }

    // sbadalya 154516 01-16-2015
    // UNO_WaveformTable::GetMaxPeriod returns T0 if no patSetup or not MTD
    // SPR 159569
    // max period should be devided by ratio
    double maxPeriod = wft->GetMaxPeriod(psetup, siteNumber);
    if (maxPeriod != TR_NO_FLOAT)
    {
      m_signal_list->SetT0(maxPeriod/ratio);
    }
    else
    {
      m_signal_list->SetT0(maxPeriod); // 120975 06-11-2008 AE - pass in siteNumber
    }
}

void WaveformTableSheet::AbortDialogs()
{
    if(m_spec_finder)
    {
        Widget dlog = m_spec_finder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtUnmanageChild(dlog);
        }
    }

    if (m_pAliasSelector)
    {
        m_pAliasSelector->Hide();
    }
}

void WaveformTableSheet::DisableDialogs(Boolean enable)
{
    if(m_spec_finder)
    {
        Widget dlog = m_spec_finder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtSetSensitive( XmSelectionBoxGetChild( dlog, XmDIALOG_OK_BUTTON), enable);
        }
    }

    if (m_pAliasSelector)
    {
        m_pAliasSelector->Disable(enable);
    }
}

const char* WaveformTableSheet::getCellObjectText(int ss_row, int ss_col, 
                                            ev_ExprDisplayMode displayMode,
                                            Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

void WaveformTableEditor::PushContext(EW_Context *cxt)
{
    if(cxt )
    {
    }
}



void WaveformTableEditor::DoZoom(Widget zoomButton)
{
    WFTGraphicsView * graphicsView = GetGraphicsSheet();
    if(zoomButton == NULL || graphicsView == NULL){return;}

    if(zoomButton == _Z1Button)
    {
        graphicsView->ZoomIn();
    }
    else if(zoomButton == _z2Button)
    {
        graphicsView->ZoomOut();
    }
}
void WaveformTableEditor::ZoomGraphics(Widget zoomButton, XtPointer client_data, XtPointer)
{
    WaveformTableEditor * ed = (WaveformTableEditor *)client_data;
    if(ed)
    {
        ed->DoZoom(zoomButton);
    }
}

void WaveformTableEditor::ResetInternals(Boolean suppressRedraw)
{
    // all three sheets that make up this editor must be zapped and flapped
    WaveformTableSheet * tsheet = (WaveformTableSheet*)GetSheet();
    if(tsheet)
    {
        // suppressing redraw in FlushContents here b/c I don't want to redraw the graphics
        // using waveformtablesheet's old structure.
        tsheet->FlushContents(True); // suppress the redraw and the update graphics
        tsheet->UpdateDisplay(); // takes care of both sheet and graphics
        if(!suppressRedraw)
        {
            tsheet->RedrawAll();
        }
    }

    WFTControlSheet * tcontrol = GetControlSheet();
    if (tcontrol)
    { 
        tcontrol->FlushContents(True); // zap the cache
        tcontrol->UpdateDisplay(); // restructure
        if(!suppressRedraw)
         {
             tsheet->RedrawAll();
         }
    }
}

void WaveformTableEditor::SetWatchCursor(Boolean setIt)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->SheetBusy(setIt);
    }

    WFTControlSheet* ctlSheet = GetControlSheet();
    if(ctlSheet)
    {
        ctlSheet->SheetBusy(setIt);
    }
    WFTGraphicsView* grfxSheet = GetGraphicsSheet();
    if(grfxSheet)
    {
        grfxSheet->SheetBusy(setIt);
    }
}

WaveformTableEditor::WaveformTableEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_WAVEFORM_TABLE_EDITOR), m_h_pane_manager(NULL), m_v_pane_manager(NULL)
{
    //  SetTitle(1);
    Cardinal ac = 0;
    Arg      args[256];

    ac = 0;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 173); ac++;
    XtSetArg(args[ac], XmNwidth, 256); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;

    _editorWid = XmCreateForm(parent,(String)"waveformTableForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "WaveformTableTitle", this);
        SetTitleString(WAVEFORM_TABLE_TITLE);
    }

    if(!HasTitle() && _titleBarWid)
        XtUnmanageChild(_titleBarWid);


    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    Widget formulaWidget = NULL;
    if(app)
    {
        EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)app->GetFormulabarManager();
        formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;
    }

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// control spreadsheet widgets here ////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopOffset, 5); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;

    Widget paneHForm = XmCreateForm(_editorWid,(String)"paneHForm",args, ac);
    XtManageChild(paneHForm);

    m_h_pane_manager = new evm_pane_manager(paneHForm, EVM_PANE_HORIZONTAL);
    Widget managerHForm = m_h_pane_manager->get_pane(); // Is NOT the paneHForm we just gave it.

    XtVaSetValues( managerHForm,
                   XmNtopAttachment, XmATTACH_FORM, 
                   XmNrightAttachment, XmATTACH_FORM, 
                   XmNbottomAttachment, XmATTACH_FORM, 
                   XmNleftAttachment, XmATTACH_FORM,  
                   NULL);

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget controlSheetForm = XmCreateForm(managerHForm,(String)"controlSheetForm",args, ac);
    XtManageChild(controlSheetForm);

    ac = 0;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget controlScrolledWindow = XmCreateScrolledWindow(controlSheetForm,
                                                          (String)"controlScrolledWindow",args, ac);
    XtManageChild(controlScrolledWindow);

    ac = 0;
    XtSetArg(args[ac], XmNheight, 50); ac++;
    controlSpreadsheet = XtCreateManagedWidget("controlSpreadsheet", spreadsheetWidgetClass,
                                               controlScrolledWindow,args, ac);    

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget ctrl_vscrollBar = XmCreateScrollBar(controlScrolledWindow,(String)"ctrl_v_scrollBar",args, ac);
    XtManageChild(ctrl_vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  ctrl_hscrollBar = XmCreateScrollBar(controlScrolledWindow,(String)"ctrl_h_scrollBar",args, ac);
    XtManageChild(ctrl_hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, controlSpreadsheet); ac++;
    XtSetValues(controlScrolledWindow, args, ac);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, ctrl_hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, ctrl_vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;
    m_wft_control_sheet = new WFTControlSheet(this, args, ac, controlSpreadsheet, g_gcm, 2);

    m_h_pane_manager->set_pane_child(WFT_CONTROL_SHEET_SIDE, controlSheetForm);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// pain manager goes here ////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;

    Widget paneVForm = XmCreateForm(managerHForm,(String)"paneVForm",args, ac);
    XtManageChild(paneVForm);

    m_v_pane_manager = new evm_pane_manager(paneVForm, EVM_PANE_VERTICAL);
    Widget managerVForm = m_v_pane_manager->get_pane(); // Is NOT the paneVForm we just gave it.

    XtVaSetValues( managerVForm,
                   XmNtopAttachment, XmATTACH_FORM, 
                   XmNrightAttachment, XmATTACH_FORM, 
                   XmNbottomAttachment, XmATTACH_FORM, 
                   XmNleftAttachment, XmATTACH_FORM,  
                   NULL);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// main waveform table spreadsheet widgets here //////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget sheetForm = XmCreateForm(managerVForm,(String)"sheetForm",args, ac);
    XtManageChild(sheetForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledSheetWindow = XmCreateScrolledWindow(sheetForm,(String)"scrolledSheetWindow",args, ac);
    XtManageChild(scrolledSheetWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("wftSpreadsheet", spreadsheetWidgetClass,
                                        scrolledSheetWindow,args, ac);    
    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, BHGT); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledSheetWindow,(String)"wftSheetHSBar",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledSheetWindow, args, ac);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// graphics waveform table spreadsheet widgets here //////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget graphicsForm = XmCreateForm(managerVForm,(String)"graphicsForm",args, ac);
    XtManageChild(graphicsForm);

#if 0
    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledGraphicsWindow = XmCreateScrolledWindow(graphicsForm,(String)"scrolledGraphicsWindow",args, ac);
    XtManageChild(scrolledGraphicsWindow);
#endif
    ac = 0;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightOffset, RWID+2); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomOffset, BHGT+2); ac++;
//    XtSetArg(args[ac], XmNwidth, 649); ac++;
//    XtSetArg(args[ac], XmNheight, 471); ac++;
    Widget graphicsSpreadsheet = XtCreateManagedWidget("graphicsSpreadsheet", spreadsheetWidgetClass,
                                                       graphicsForm,args, ac);    

    ac = 0;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomOffset, BHGT+2); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNwidth, RWID); ac++;
    Widget vscrollBar = XmCreateScrollBar(graphicsForm,(String)"vscrollBar",args, ac);
    XtManageChild(vscrollBar);

    XmString tmp;

    ac = 0;
    XtSetArg(args[ac], XmNwidth, RWID); ac++;
    XtSetArg(args[ac], XmNheight, BHGT+1); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
    XtSetArg(args[ac], XmNlabelString, (tmp=XmStringCreateLtoR(
               (char*)"Z", XmSTRING_DEFAULT_CHARSET))); ac++;
    XtSetArg(args[ac], XmNtraversalOn, False ); ac++;
    _Z1Button = XmCreatePushButton( graphicsForm, (String)"Z1Button",args, ac);
    XmStringFree( tmp );
    XtManageChild(_Z1Button);

    XtAddCallback(_Z1Button, XmNactivateCallback, WaveformTableEditor::ZoomGraphics, (XtPointer)this);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, RWID); ac++;
    XtSetArg(args[ac], XmNheight, BHGT+1); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNrightOffset, RWID+1); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_NONE ); ac++;
    XtSetArg(args[ac], XmNlabelString, (tmp=XmStringCreateLtoR(
       (char*)"z", XmSTRING_DEFAULT_CHARSET))); ac++;
    XtSetArg(args[ac], XmNtraversalOn, False ); ac++;
    _z2Button = XmCreatePushButton( graphicsForm, (String)"z2Button",args, ac);
    XmStringFree( tmp );
    XtManageChild(_z2Button);

    XtAddCallback(_z2Button, XmNactivateCallback, WaveformTableEditor::ZoomGraphics, (XtPointer)this);


    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  //  XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightWidget, _z2Button); ac++;
    XtSetArg(args[ac], XmNrightOffset, 1); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNheight, BHGT); ac++;
    Widget  wftGraphicHSBar = XmCreateScrollBar(graphicsForm,(String)"wftGraphicHSBar",args, ac);
    XtManageChild(wftGraphicHSBar);

    // associate the spreadsheet to the scrollwindow
 //   ac = 0;
 //   XtSetArg(args[ac], XmNworkWindow, graphicsSpreadsheet); ac++;
 //   XtSetValues(scrolledGraphicsWindow, args, ac);

    ///////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// Now create the ss interfaces and add to paneVForm ////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;
    m_waveform_table_sheet = new WaveformTableSheet(this, args, ac, spreadsheet, g_gcm, 1);

    // insert the sheetForm into the pane manager
    m_v_pane_manager->set_pane_child(WFT_SHEET_SIDE, sheetForm);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, wftGraphicHSBar); ac++;
    //XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;
    m_graphics_view = new WFTGraphicsView(this, m_waveform_table_sheet, args, ac, graphicsSpreadsheet, g_gcm, 1);

    // insert the sheetForm into the pane manager
    m_v_pane_manager->set_pane_child(WFT_GRAPHICS_SIDE, graphicsForm);

    m_h_pane_manager->set_pane_child(WFT_MAIN_SHEETS_SIDE, paneVForm);

    m_waveform_table_sheet->SetGraphics(m_graphics_view);
}

void WaveformTableEditor::Unhide()
{
    WaveformTableSheet * sheet = (WaveformTableSheet*)GetSheet();
    if(sheet){sheet->Unhide();}

    WFTControlSheet * ctlSheet = GetControlSheet();
    if(ctlSheet){ctlSheet->Unhide();}

    WFTGraphicsView * graphicsSheet = GetGraphicsSheet();
    if(graphicsSheet){graphicsSheet->Unhide();}

    EW_Context * cxt = GetContext();
    if(cxt == NULL){return;}

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}

    WaveformTableInternalViewData * view = (WaveformTableInternalViewData*)app->GetViewData(EW_WAVEFORM_TABLE_EDITOR, cxt->m_name);
    if(view)
    {
        view->StoreView(this);
    }

    if(pWFRInheritanceDlg && pWFRInheritanceDlg->IsManaged())
    {
        pWFRInheritanceDlg->UnhideSheetsCols();
    }
}

char * WaveformTableEditor::GetActivePinString()
{
    int ss_row = -1, ss_col = -1;
    if(m_waveform_table_sheet->EntryCell(ss_row, ss_col))
    {
        if(ss_row > 1 && ss_col == WFT_PINS_COL)
        {
            return m_waveform_table_sheet->FetchCellText(ss_row, ss_col, False, False);
        }
    }
    return NULL;
}
void WaveformTableEditor::DisableDialogs(Boolean enable)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }

    sheet = GetControlSheet();
    if(sheet)
     {
         sheet->DisableDialogs(enable);
     }
}

void WaveformTableEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    sheet = GetControlSheet();
    if(sheet)
     {
         sheet->AbortDialogs();
     }
}

void WaveformTableEditor::PrepareUnmanage()
{
    DestroyWaveformTableChoice(gWFT_DIRECTION_STR);
    gWFT_DIRECTION_STR = NULL;
    DestroyWaveformTableChoice(gWFT_ENTRY_STATES_STR);
    gWFT_ENTRY_STATES_STR = NULL;
    DestroyWaveformTableChoice(gWFT_DRV_STATES_STR);
    gWFT_DRV_STATES_STR = NULL;
    DestroyWaveformTableChoice(gWFT_CMP_STATES_STR);
    gWFT_CMP_STATES_STR = NULL;

    DestroyWaveformTableChoice(gTIMING_SHOW_EXPR_STR);
    gTIMING_SHOW_EXPR_STR = NULL;
    DestroyWaveformTableChoice(gTIMING_SHOW_VALUE_STR);
    gTIMING_SHOW_VALUE_STR = NULL;

    // sbadalya 153780 06-06-2014
    PSetupEditor::PrepareUnmanage();
}

WaveformTableEditor::~WaveformTableEditor()
{
    if(m_wft_control_sheet)
    {
        Widget wid = m_wft_control_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_wft_control_sheet;
        m_wft_control_sheet = NULL;
    }

    if(m_waveform_table_sheet)
    {
        Widget wid = m_waveform_table_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_waveform_table_sheet;
        m_waveform_table_sheet = NULL;
    }
}

void WaveformTableEditor::UpdateGraphics()
{
    WFTGraphicsView * graphics_sheet = GetGraphicsSheet();
    if(graphics_sheet)
    {
        graphics_sheet->UpdateDisplay();
    }
}

void WaveformTableEditor::UpdateMainTable()
{
    WaveformTableSheet * sheet = (WaveformTableSheet *)GetSheet();
    if(sheet != NULL)
    {
        sheet->FlushContents();
    }
}

// only zapcache and redraw. To resize, you must call UpdateDisplay
void WaveformTableEditor::FlushContents(Boolean suppressRedraw)
{
    WFTControlSheet * control_sheet = GetControlSheet();
    if(control_sheet) { 
        control_sheet->FlushContents(suppressRedraw);
    }
    WaveformTableSheet * sheet = (WaveformTableSheet *)GetSheet();
    if(sheet != NULL){ 
        sheet->FlushContents(suppressRedraw);
    }
}

void WaveformTableEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);
    WaveformTableSheet * sheet = (WaveformTableSheet *)GetSheet();
    if(sheet == NULL){
        return;
    }
    sheet->UpdateDisplay();

    // control sheet doesn't change it's shape or size
    WFTControlSheet * control_sheet = GetControlSheet();
    if(control_sheet) { 
        control_sheet->FlushContents();
    }

    UpdateGraphics();
}


signal_list * WaveformTableEditor::GetSignalList()
{
    WaveformTableSheet *sheet = (WaveformTableSheet *)GetSheet();
    return(sheet?sheet->GetSignalList():NULL);
}


void WaveformTableEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == EXTENDED_PERIODS_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == EXPAND_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == COLLAPSE_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
   else if(value->_entry_id == COPY_MENU_ID
            || value->_entry_id == CUT_MENU_ID
            || value->_entry_id == PASTE_MENU_ID
            || value->_entry_id == OUTLINE_COPY_MENU_ID
            || value->_entry_id == OUTLINE_CUT_MENU_ID
            || value->_entry_id == OUTLINE_PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }

}
Boolean WaveformTableEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    EditorSheet * sheet = (EditorSheet *)GetLastSheet();
    WaveformTableSheet * wftSheet = (WaveformTableSheet *)GetSheet();
    WFTControlSheet * controlSheet = (WFTControlSheet *)GetControlSheet();
    if(sheet == wftSheet)
    {
        return wftSheet->IsAllowed(entry_id);
    }
    if(sheet == controlSheet)
     {
         return controlSheet->IsAllowed(entry_id);
     }
    return False;
}

void WaveformTableEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL)
        {
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL)
        {
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL)
        {
            return;
        }

        WaveformTableSheet * sheet = (WaveformTableSheet *)GetSheet();
        if(sheet == NULL)
        {
            return;
        }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "WaveformTableEditor::onToolbarSelect got event %d", entry_id);
            //fprintf(stderr, "WaveformTableEditor::onToolbarSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;            
            }
        }
    }
}
void WaveformTableEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL)
        {
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL)
        {
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL)
        {
            return;
        }

        WaveformTableSheet * sheet = (WaveformTableSheet *)GetSheet();
        if(sheet == NULL)
        {
            return;
        }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( SPEC_TOOL, BIT_10, 0, "WaveformTableEditor::onMenuSelect got event %d", entry_id);
            //fprintf(stderr, "WaveformTableEditor::onMenuSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;        
                case EXTENDED_PERIODS_MENU_ID:
                    ShowExtendedDlog();
                    break;
            }
        }
    }
}
EW_Editor* waveformTableBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;

    // allows the WaveformTableEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if(parent && context && context->m_editor_type == EW_WAVEFORM_TABLE_EDITOR && molo && gcm)
    {
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL){
            return(NULL);
        }

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){
            return(NULL);
        }

        WaveformTableEditor * ed = new WaveformTableEditor(molo,parent, context, gcm); 
        WaveformTableSheet * sheet = (WaveformTableSheet *)ed->GetSheet();
        sheet->SetUndoList(appTool->GetUndoList());
        sheet->UpdateDisplay();
        sheet->FlushContents();

        WFTControlSheet * controlSheet = ed->GetControlSheet();
        if(controlSheet)
        {
            controlSheet->SetUndoList(appTool->GetUndoList());
            controlSheet->FlushContents();
            controlSheet->UpdateDisplay();
        }

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager =appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        int value = 1; 
        if (extendedPeriodScale)
        {
            XmScaleGetValue ( extendedPeriodScale, &value );

            WFTGraphicsView * graphicsView = (WFTGraphicsView*)ed->GetGraphicsSheet();
            if(graphicsView)
            {
                graphicsView->SetExtendedPeriods(value);
            }
        }

        return(ed);    
    }
    return(NULL);
}


//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
static Boolean keyMatches(const char * key1, const char * key2)
{
    if(key1 && key2)
    {
        return (strcmp(key1, key2) == 0);
    }
    return False;
}

WFTKeyMap::WFTKeyMap(const char * key, WaveformTableInternalViewData * viewData)
: _view_data(viewData)
{
    m_key = SHStrDup(key);
}
WFTKeyMap::~WFTKeyMap()
{
    if(m_key){delete [] m_key;}
    m_key = NULL;
    _view_data = NULL;
}

/// derived from pointer_base to contain an expandable list of waveform table view data.
/// creates a new WFTKeyMap
WFTKeyMap * WFTMapBase::alloc_map(const char * key, WaveformTableInternalViewData * viewData)
{
    if(key && viewData && GetKeyMap(key) == NULL)
    {
        return new WFTKeyMap(key, viewData);
    }
    return NULL;
}

int WFTMapBase::getKeyMapIndex(const char * key)
{   
    int index = -1;
    if(key)
    {
        int max_index = GetNumMaps();
        for(int loop = 0; loop < max_index; loop++)
        {
            WFTKeyMap * map = GetKeyMap(loop);
            if(map && keyMatches(key, map->GetKey()))
            {
                index = loop;
                break;
            }
        }
    }
    return index;
}

/// deletes the key found and returns the viewData pointer for the app
/// to delete it. returns NULL if nothing was found at that index.
/// if remove_nulls is true, then the pointer_base is squished
void WFTMapBase::dealloc_map(int index, Boolean remove_nulls)
{
    if(index > -1)
    {
        WFTKeyMap * keyMap = GetKeyMap(index);
        if(keyMap)
        {
            delete keyMap;
            clear_index(index);
        }

        if(remove_nulls)
        {
            house_keep(); // compresses array and calculates_internals

        }
    }
}

WFTMapBase::WFTMapBase()
{
}

/// deletes the contents of the array, but doesn't delete the view data
WFTMapBase::~WFTMapBase()
{
    int num_maps = GetNumMaps();
    // do it backwards to escape the squish
    for(int index = num_maps - 1; index >= 0; index--)
    {
        ClearView(index);
    }
}

/// deletes the key found and returns the viewData pointer for the app
/// to delete it. returns NULL if nothing was found at that index.
WaveformTableInternalViewData * WFTMapBase::ClearView(int index, int remove_nulls)
{
    WaveformTableInternalViewData * viewData = NULL;
    WFTKeyMap*map = GetKeyMap(index);
    if(map)
    {
        viewData = map->GetViewData();
        dealloc_map(index, remove_nulls); // squishes
    }    
    return viewData;
}
/// helper function to get the number of valid keymaps contained
int WFTMapBase::GetNumMaps()
{ 
    return get_non_null();
}

WFTKeyMap * WFTMapBase::GetKeyMap(const char * key)
{
    int index = getKeyMapIndex(key);
    return GetKeyMap(index);
}

/// insert the key - view data into the map base. b/c the viewData pointer belongs
/// to the app, returns -1 if the key already exists and doesn't create the entry
/// key is copied, but viewData pointer is used (so don't delete it!)
/// although we return the index used, this value can change in the future if other
/// views are deleted (watch for the squish)
int WFTMapBase::SetKeyMap(const char * key, WaveformTableInternalViewData * viewData)
{
    int index = -1;
    WFTKeyMap * keyMap = alloc_map(key, viewData);
    if(keyMap != NULL)
    {
        append_tail(keyMap);
        index = get_last(); // this shouldn't be confused with returning the number entered.
    }
    return index;
}


/// creates the pointer_base WFTMapBase to hold our individual waveform table view data
WaveformTableViewData::WaveformTableViewData(PSetupToolApp *app)
: EditorViewData(app)
{
    m_map_base = new WFTMapBase();
}

/// delete the pointer base (note that the contained WaveformTableInternalViewData* are 
/// not deleted. The application should first iterate through the container, 
/// Clear each view and delete the WaveformTableInternalViewData instance returned.
WaveformTableViewData::~WaveformTableViewData()
{
    if (m_map_base) delete m_map_base;
    m_map_base = NULL;
}

/// using the key, searches through the array of internal waveform tables.
/// returns the corresponding pointer if found, returns NULL on error.
WaveformTableInternalViewData * WaveformTableViewData::GetInternalViewData(const char * key)
{
    WFTKeyMap * keyMap = m_map_base->GetKeyMap(key);
    if(keyMap == NULL) {return NULL;}
    return keyMap->GetViewData();
}

/// using the key, searches through the array of internal waveform table and reloads the found view
/// if key is NULL, then it reloads all of the view's it contains
void WaveformTableViewData::ReLoadViewData(const char * key)
{
    if(key)
    {
        WaveformTableInternalViewData * viewData = GetInternalViewData(key);
        viewData->ReLoadViewData();
    }
    else
    {
        int num_maps = m_map_base->GetNumMaps();

        for(int view = 0; view < num_maps; view++)
        {
            WFTKeyMap*map = m_map_base->GetKeyMap(view);
            if(map)
            {
                WaveformTableInternalViewData *viewData = map->GetViewData();
                if(viewData)
                {
                    viewData->ReLoadViewData();
                }
            }    
        }
    }
}


/// insert the key - view data into the map base. b/c the viewData pointer belongs
/// to the app, returns -1 if the key already exists and doesn't create the entry
/// key is copied, but viewData pointer is used (so don't delete it!)
int WaveformTableViewData::SetInternalViewData(const char * key, WaveformTableInternalViewData * viewData)
{
    return m_map_base->SetKeyMap(key, viewData);
}


WaveformTableInternalViewData::WaveformTableInternalViewData(PSetupToolApp *app)
: TreeEditorViewData(app), m_max_columns(WFT_DEFAULT_MAX_COLUMNS),
    m_h_sash_position(DEFAULT_H_WFT_PERCENTAGE), m_v_sash_position(DEFAULT_V_WFT_PERCENTAGE)
{
    _sharedWaveformTableView = app->GetWaveformTableViewData();

    m_current_entry_row = 1;
    m_current_entry_col = 1;
}
WaveformTableInternalViewData::~WaveformTableInternalViewData()
{
}
EW_Context * WaveformTableInternalViewData::MakeEditorContext() 
{
    // fine - I'm not a genius, but I don't think it's wise to have some many 
    // temporary items calling each other - so use the master waveformtable view data pointer
    // that will be valid through out the life of the program
    return(new WaveformTableRowContext(GetContextName(), GetParentView(), 0));
}

/// helper function to get the waveformtable name from the tree
const char * WaveformTableInternalViewData::GetContextName()
{
    const EW_Context* cxt = GetRootContext();
    if(cxt)
    {
        return(cxt->m_name);
    }
    return(NULL);
}

void WaveformTableInternalViewData::defolder(tree_node *parent, UNO_WaveformTable *wft)
{
    // waveformtable rows look like:
    //  a main row, sections go next to the row they belong to
    //          and sub rows with the same number of section rows per the
    //  main row.
    //  n  pin mode rows and pin groups

    // WaveformTable 
    if(wft && parent && m_context_datasource)
    {
        SharedMemory::lock shmLock;
        m_num_main_rows = wft->GetNumMainRows();
        for(int main_row = 0; main_row < m_num_main_rows; main_row++)
        {
            int num_sub_rows = wft->GetNumSubRows(main_row);
            /// a pin row looks like
            /// type:folder/file  main:main_row, sub:sub_row sections:num_sections
            if (wft->ContainsPinGroup(main_row)) // 117742 04-18-2008 AE 
            {
                // what are the number of sections for the main row?
                int num_sections = GetNumSections(wft, main_row);
                if (num_sections == 0) // 117742 04-21-2008 AE 
                {
                   num_sections = 1;
                }

                const char * name = wft->GetRowCell(UNO_WaveformRow::WS_PINS, main_row);
                int main_offset = 0;
                WS_Component section = GetNextAvailableSection(wft, main_row);
                // create the first one as the folder
                context_node * main_node =
                    (context_node *)m_context_datasource->create_node( TF_TREE_FOLDER,
                                                                       (void*)new WaveformTableRowContext(
                                                                          wft->GetName(), GetParentView(),
                                                                          2*num_sections, name,
                                                                          main_row, -1,
                                                                          section, num_sections) );
                main_node->set_weight(2*num_sections);
                m_context_datasource->into_folder_last( main_node, parent ); 
                main_offset--;
                context_node * dup_node =
                    (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                       (void*)new WaveformTableRowContext(
                                                                          wft->GetName(), GetParentView(),
                                                                          main_offset, name,
                                                                          main_row, -1,
                                                                          section, num_sections) );
                // individual sections are only weighted 1
                dup_node->set_weight(1);
                m_context_datasource->into_folder_last( dup_node, parent ); 
                
                // fprintf(stderr, "Folder Insert \"%s\" MainRow(%d) NumSections(%d)\n",EV_NS(name), main_row,  num_sections);
                TR_DEBUG3( PSET_TOOL, BIT_10, 0, 
                           "WaveformTableViewData::defolder Folder Insert \"%s\" MainRow(%d) NumSections(%d)", 
                           EV_NS(name), main_row,  num_sections);

                // now add the sections for the main row
                for(int section_row = 1; section_row < num_sections; section_row++)
                {
                    section = GetNextAvailableSection(wft, main_row, -1, WS_Component(section + 1));

                    main_offset--;
                    context_node * section_node =
                        (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                           (void*)new WaveformTableRowContext(
                                                                              wft->GetName(), GetParentView(),
                                                                              main_offset, name,
                                                                              main_row, -1,
                                                                              section, num_sections) );
                    // individual sections are only weighted 1
                    section_node->set_weight(1);

                    m_context_datasource->into_folder_last( section_node, parent ); 
                    main_offset--;

                    dup_node =
                        (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                           (void*)new WaveformTableRowContext(
                                                                              wft->GetName(), GetParentView(),
                                                                              main_offset, name,
                                                                              main_row, -1,
                                                                              section, num_sections) );
                    // individual sections are only weighted 1
                    dup_node->set_weight(1);
                    m_context_datasource->into_folder_last( dup_node, parent ); 

                    TR_DEBUG2( PSET_TOOL, BIT_10, 0, 
                               "WaveformTableViewData::defolder --- section[%d] MainRow(%d)", section_row, main_row );
                    //    fprintf(stderr, "--- section[%d] MainRow(%d)\n", section_row, main_row );
                }

                // now do the same for each sub
                for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
                {
                    int sub_offset = 0;
                    WS_Component sub_section = GetNextAvailableSection(wft, main_row, sub_row);
                    const char * sub_name = wft->GetRowCell(UNO_WaveformRow::WS_PINS, main_row, sub_row);
                    // get the number of sections for this sub row
                    int num_ssections = GetNumSections(wft, main_row, sub_row );
                    if (num_ssections == 0)
                    {
                        num_ssections = 1;
                    }
                    context_node * sub_node =
                        (context_node *)m_context_datasource->create_node ( TF_TREE_FILE,
                                                                            (void*)new WaveformTableRowContext(
                                                                               wft->GetName(), GetParentView(),
                                                                               2*num_ssections, sub_name,
                                                                               main_row, sub_row,
                                                                               sub_section, num_ssections) );
                    // just like the main row, the sub row may contain more than 1 section
                    sub_node->set_weight(2*num_ssections);

                    m_context_datasource->into_folder_last( sub_node, main_node );  
                    sub_offset--;

                    dup_node =
                        (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                           (void*)new WaveformTableRowContext(
                                                                              wft->GetName(), GetParentView(),
                                                                              sub_offset, sub_name,
                                                                              main_row, sub_row,
                                                                              sub_section, num_ssections) );
                    // individual sections are only weighted 1
                    dup_node->set_weight(1);
                    m_context_datasource->into_folder_last( dup_node, main_node ); 

                    //  fprintf(stderr, "\tInsert \"%s\" MainRow(%d) SubRow(%d) \n",EV_NS(sub_name), main_row,  sub_row);
                    TR_DEBUG3( PSET_TOOL, BIT_10, 0, 
                               "WaveformTableViewData::defolder \tInsert \"%s\" MainRow(%d) SubRow(%d)",
                               EV_NS(sub_name), main_row,  sub_row);


                    // now add the sections
                    for(int ssection_row = 1; ssection_row < num_ssections; ssection_row++)
                    {
                        sub_section = GetNextAvailableSection(wft, main_row, -1, WS_Component(sub_section + 1));

                        sub_offset--;
                        context_node * section_node =
                            (context_node *)m_context_datasource->create_node ( TF_TREE_FILE,
                                                                                (void*)new WaveformTableRowContext(
                                                                                   wft->GetName(), GetParentView(),
                                                                                   sub_offset, sub_name,
                                                                                   main_row, sub_row,
                                                                                   sub_section, num_ssections) );
                        // individual sections are only weighted 1
                        section_node->set_weight(1);

                        m_context_datasource->into_folder_last( section_node, main_node ); 
                        sub_offset--;
                        dup_node =
                            (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                               (void*)new WaveformTableRowContext(
                                                                                  wft->GetName(), GetParentView(),
                                                                                  sub_offset, sub_name,
                                                                                  main_row, sub_row,
                                                                                  sub_section, num_ssections) );
                        // individual sections are only weighted 1
                        dup_node->set_weight(1);
                        m_context_datasource->into_folder_last( dup_node, main_node ); 

                        //  fprintf(stderr, "\t--- section[%d] MainRow(%d) SubRow(%d)\n", ssection_row,  main_row, sub_row);
                        TR_DEBUG3( PSET_TOOL, BIT_10, 0, 
                                   "WaveformTableViewData::defolder\t--- section[%d] MainRow(%d) SubRow(%d)",
                                   ssection_row,  main_row, sub_row );

                    }
                }
            }
            else
            {
                int num_sections = GetNumSections(wft, main_row);
                const char * name = wft->GetRowCell(UNO_WaveformRow::WS_PINS, main_row);
                int main_offset = 0;
                WS_Component section = GetNextAvailableSection(wft, main_row);
                context_node * main_node =
                    (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                       (void*)new WaveformTableRowContext(
                                                                          wft->GetName(), GetParentView(),
                                                                          num_sections?2*num_sections:2, name,
                                                                          main_row, -1,
                                                                          section, num_sections?num_sections:1) );

                main_node->set_weight(num_sections);

                m_context_datasource->into_folder_last( main_node, parent );  
                //fprintf(stderr, "File Insert \"%s\" MainRow(%d) NumSections(%d)\n",EV_NS(name), main_row,  num_sections);
                TR_DEBUG3( PSET_TOOL, BIT_10, 0, 
                           "WaveformTableViewData::defolder File Insert \"%s\" MainRow(%d) NumSections(%d)", 
                           EV_NS(name), main_row,  num_sections);
                main_offset--;
                context_node * dup_node =
                    (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                       (void*)new WaveformTableRowContext(
                                                                          wft->GetName(), GetParentView(),
                                                                          main_offset, name,
                                                                          main_row, -1,
                                                                          section, num_sections?num_sections:1) );

                // individual sections are only weighted 1
                dup_node->set_weight(1);
                m_context_datasource->into_folder_last( dup_node, parent );

                // now add the sections
                for(int section_row = 1; section_row < num_sections; section_row++)
                {
                    section = GetNextAvailableSection(wft, main_row, -1, WS_Component(section + 1));

                    main_offset--;
                    context_node * section_node =
                        (context_node *)m_context_datasource->create_node ( TF_TREE_FILE,
                                                                            (void*)new WaveformTableRowContext(
                                                                               wft->GetName(), GetParentView(),
                                                                               main_offset, name,
                                                                               main_row, -1,
                                                                               section, num_sections) );
                    // individual sections are only weighted 1
                    section_node->set_weight(1);

                    m_context_datasource->into_folder_last( section_node, parent ); 
                    main_offset--;
                    dup_node =
                        (context_node *)m_context_datasource->create_node( TF_TREE_FILE,
                                                                           (void*)new WaveformTableRowContext(
                                                                              wft->GetName(), GetParentView(),
                                                                              main_offset, name,
                                                                              main_row, -1,
                                                                              section, num_sections) );
                    // individual sections are only weighted 1
                    dup_node->set_weight(1);
                    m_context_datasource->into_folder_last( dup_node, parent );

                    // fprintf(stderr, "--- section[%d] MainRow(%d)\n", section, main_row );
                    TR_DEBUG2( PSET_TOOL, BIT_10, 0, 
                               "WaveformTableViewData::defolder --- section[%d] MainRow(%d)", section, main_row );
                }
            }       
        }
    }
}

void WaveformTableInternalViewData::ReLoadViewData()
{
    UNO_WaveformTable * wft = NULL;
    const char * name = GetContextName();
    if(name)
    {
        wft = (UNO_WaveformTable*)TR_FindSymbol(name, EV_UWAVEFORM_TABLE);
    }
    ReBuildViewData(wft);
}

// we'll create a brand new house and load the object into that.
// when we've got the new house, we'll compare to the old house's visible list and open/close
// folders based on that.
void WaveformTableInternalViewData::ReBuildViewData(UNO_WaveformTable * wft, const EW_Context * ctx)
{
    context_tree_house * new_datasource = new context_tree_house();

    // reset our width
    m_max_columns = WFT_DEFAULT_MAX_COLUMNS;

    new_datasource->rebuild_visible(); // unravel threads.
    new_datasource->close_all_folders(); 

    // replace the current tree house with a new one
    context_tree_house *  old_datasource = GetDataSource();
    SetDataSource(new_datasource);
    new_datasource->Zap();

    SharedMemory::lock shmLock;
    std::string contextName = (wft ? wft->GetName() : (ctx ? ctx->m_name : ""));
    if(wft)
    {
        m_num_main_rows = 0;
        const char * name = wft->GetName() ? wft->GetName() : "";
        tree_node * parent = new_datasource->create_root (name);

        // we need this when the list is empty... other wise we don't know what the view
        // context is.
        parent->set_data((void*)new WaveformTableRowContext(name, GetParentView(), 0));

        if(wft)
        {
            defolder(parent, wft);
        }

        m_max_columns = WFT_NUM_STATIC_COLS + wft->GetMaxMarkerEvents() + 1; // blank col for event based (+1)
#if 0
        // get m_max_columns
        int maxMarkerEvents = 0;
        for(int main_row = 0; main_row < m_num_main_rows; main_row++)
        {
            int tmpMarkerEvents = 0;
            bool bEventBased = IsEventBased(wft, main_row, -1);

            for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
            {
                if(wft->HasSection(main_row, -1, (WS_Component)section))
                {
                    // add aditional col for event based (+1)
                    tmpMarkerEvents =
                        wft->GetNumMarkerEvents(main_row, -1, (WS_Component)section) + int(bEventBased);

                    maxMarkerEvents = (maxMarkerEvents > tmpMarkerEvents ? maxMarkerEvents : tmpMarkerEvents);
                }
            }

            if(wft->ContainsPinGroup(main_row))
            {
                int num_sub_rows = wft->GetNumSubRows(main_row);

                for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
                {
                    bool bEventBased = IsEventBased(wft, main_row, sub_row);

                    for(int section = UNO_WaveformRow::WSC_FIRST_FMT; section < UNO_WaveformRow::WSC_LAST_FMT; section++)
                    {
                        if(wft->HasSection(main_row, sub_row, (WS_Component)section))
                        {
                            // add aditional col for event based (+1)
                            tmpMarkerEvents =
                                wft->GetNumMarkerEvents(main_row, sub_row, (WS_Component)section) + int(bEventBased);

                            maxMarkerEvents = (maxMarkerEvents > tmpMarkerEvents ? maxMarkerEvents : tmpMarkerEvents);
                        }
                    }
                } // for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
            } // if(wft->ContainsPinGroup(main_row))
        }// for(int main_row = 0; main_row < m_num_main_rows; main_row++)

        m_max_columns = WFT_NUM_STATIC_COLS + maxMarkerEvents;
#endif
    }
    else
    {
        tree_node * parent = new_datasource->create_root (contextName.c_str());

        // we need this when the list is empty... other wise we don't know what the view
        // context is.
        parent->set_data((void*)new WaveformTableRowContext(contextName.c_str(), GetParentView(), 0));
    }
    if(old_datasource == NULL)
    {
        // this is the default
        new_datasource->close_all_folders(); 
        // make sure our object is opened it also does the rebuild
        OpenFolder(1);
    }
    else
    {
        // set it to s a known state
        new_datasource->close_all_folders(); 
        OpenFolder(1);

        int old_num = old_datasource->num_folders();
        int new_num = new_datasource->num_folders(); // how many folders are in internal cache

        if(old_num > 0 && new_num > 0)
        {
            for(int ii = 0; ii < new_num ; ii++)
            {
                tree_node * new_folder = new_datasource->get_folder_node( ii ); // returns a folder from internal cache
                if(new_folder)
                {
                    WaveformTableRowContext * cxt = (WaveformTableRowContext*)new_folder->get_data();
                    if(cxt  == NULL)continue;
                    const char * new_pinRowStr = cxt->GetPinRowStr();
                    if(new_pinRowStr  == NULL)continue;

                    for(int jj = 0; jj < old_num; jj++)
                    {
                        tree_node * old_folder = old_datasource->get_folder_node( jj ); // returns a folder from internal cache
                        if(old_folder)
                        {
                            WaveformTableRowContext * old_cxt = (WaveformTableRowContext*)old_folder->get_data();
                            if(old_cxt  == NULL)continue;

                            const char * old_pinRowStr = old_cxt->GetPinRowStr();
                            if(old_pinRowStr  == NULL)continue;


                            if( strcmp(new_pinRowStr,old_pinRowStr) == 0 && cxt->GetMainRow() == old_cxt->GetMainRow())
                            {
                                new_folder->set_state(old_folder->get_state());
                                break; // done w/ this pattern row
                            }
                        }
                    }
                }
            }
        }
        new_datasource->rebuild_visible();

        delete old_datasource;
        old_datasource = NULL;
    }
}

// this is the application's browser data source. So we update the
// data and then tell the browser
void WaveformTableInternalViewData::ContextChanged(const EW_Context * cxt)
{
    m_psetup_name.clear();

    UNO_WaveformTable * wft = NULL;

    if(cxt)
    {
         wft = GetWaveformTableObject(cxt);

         TaggedAttr * tagged = ((EW_Context *) cxt)->GetSessionData(PATTERN_SETUP_NAME);
         if(tagged)
         {
             AData * data = tagged->GetAttributeData();
             if(data && data->GetType() == STRING_DATA)
             {
                 m_psetup_name = (const char *)data->GetBlob();
             }
         }
    }

    ReBuildViewData(wft, cxt);
}

void WaveformTableInternalViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR){
        return;
    }
    WaveformTableEditor * wftEd = (WaveformTableEditor*)ed;

    WaveformTableSheet * sheet = (WaveformTableSheet*)wftEd->GetSheet();
    if(sheet == NULL){
        return;
    }

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;
    m_h_sash_position = DEFAULT_H_WFT_PERCENTAGE;
    m_v_sash_position = DEFAULT_V_WFT_PERCENTAGE;

    if(wftEd)
    {
        Widget vsb = wftEd->GetVSB();
        if(vsb)
        {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) ++m_vsb;
        }
        Widget hsb = wftEd->GetHSB();
        if(hsb)
        {
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        sheet->EntryCell(m_current_entry_row, m_current_entry_col);
        m_num_sheet_rows = sheet->NRows();
        if(m_row_heights)
        {
            delete [] m_row_heights;
            m_row_heights = NULL;
        }
        if(m_num_sheet_rows > 0)
        {
            m_row_heights = new int[m_num_sheet_rows + 1];
            memset(m_row_heights, 0, sizeof(int)* m_num_sheet_rows);
            sheet->GetRowHeights(m_row_heights);
        }
        m_num_sheet_cols = sheet->NCols();
        if(m_col_widths)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }

        // we have to wait for the context to be loaded before
        // we can best guess
        if(m_num_sheet_cols > 0 && !NeedsApply())
        {
            m_col_widths = new int[m_num_sheet_cols + 1];
            memset(m_col_widths, 0, sizeof(int)* m_num_sheet_cols);
            sheet->GetColWidths(m_col_widths);
        }

        evm_pane_manager *pane = wftEd->GetHPaneManager();
        if(pane) m_h_sash_position = pane->get_pane_percentage(WFT_CONTROL_SHEET_SIDE);

        pane = wftEd->GetVPaneManager();
        if(pane) m_v_sash_position = pane->get_pane_percentage(WFT_SHEET_SIDE);
    }
}

void WaveformTableInternalViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR){
        return;
    }
    WaveformTableEditor * wftEd = (WaveformTableEditor*)ed;
    EW_Context * ctx = wftEd->GetContext();
    wftEd->SetContext(ctx);

    WaveformTableSheet * sheet = (WaveformTableSheet*)wftEd->GetSheet();
    if(sheet == NULL){return;}


    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    if(m_current_entry_row != -1 && m_current_entry_col != -1)
    {
        //sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col);
    }
    if(m_num_sheet_rows == sheet->NRows() && m_num_sheet_rows > 0 && m_row_heights != NULL)
    {
       // sheet->adjustRows(False);
    }

    if(!NeedsApply() && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        if (m_col_widths != NULL)
        {
            sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
        }
    }
    else
    {
        sheet->SetBestGuessColWidths();
        SetNeedsApply(False);

        // clear this out since we didn't use it.
        if (m_col_widths != NULL)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }
    }

    if(m_vsb >= 0)
    {
        if(m_num_sheet_rows != sheet->NRows()) m_vsb = 0; // by default
        sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0)
    {
        if(m_num_sheet_cols != sheet->NCols()) m_hsb = 0; // by default
        sheet->ScrollHorizontally(m_hsb);
    }

    evm_pane_manager *pane = wftEd->GetHPaneManager();
    if (pane) 
    {
        static bool first_time = true;
        if (first_time) { // 119130 05-16-2008 AE - don't reset sash after every load!
            first_time = false;
            pane->set_pane_percentage(WFT_CONTROL_SHEET_SIDE, m_h_sash_position);
        }
    }

    pane = wftEd->GetVPaneManager();
    if (pane) 
    {
        static bool first_time = true;
        if (first_time) { // 119130 05-16-2008 AE - don't reset sash after every load!
            first_time = false;
            pane->set_pane_percentage(WFT_SHEET_SIDE, m_v_sash_position);
        }
    }

    // so now rebuild the signal list
    sheet->FlushContents();
}

//******************************************************************************
//
//      W A V E F O R M T A B L E    R O W   C O N T E X T 
//
//******************************************************************************
// this designates the row context for the waveform table and provides the mapping of
// sheet rows to pattern list rows so when we toggle the tree we know.
WaveformTableRowContext::WaveformTableRowContext( const char * name, WaveformTableViewData * sharedWaveformTableView, int num_span,
                                      const char * pin_row_str, int main_row, int sub_row, 
                                      WS_Component section, int num_sections )
: TreeRowContext(name, EV_UWAVEFORM_TABLE, EW_WAVEFORM_TABLE_EDITOR, main_row, sub_row),  _sharedWaveformTableView(sharedWaveformTableView),m_num_span(num_span),
m_section(section),m_num_sections(num_sections), m_pin_row_str(NULL)
{
    m_pin_row_str = SHStrDup(pin_row_str);
}

WaveformTableRowContext::~WaveformTableRowContext()
{
    if(m_pin_row_str)
    {
        delete [] m_pin_row_str;
        m_pin_row_str = NULL;
    }
}


WFTGraphicsView::WFTGraphicsView(EW_Editor* ed, WaveformTableSheet * parentSheet, Arg args[], Cardinal ac, Widget sheet, Gcm *g_gcm, int numRows)
: EditorSheet(ed, args, ac, sheet, g_gcm,  NULL, numRows, 1),
_parentSheet(parentSheet), m_adapter(NULL), m_master_tpp(100.0), m_extended_periods(1), m_cycle_width(1), // sbadalya 153519 06-03-2014
m_zoom_by(0.5), m_zoom_level(1.0)
{
    m_adapter = new  ViewSheetAdapter();

    // an override the user's settings or you might not see a change
    SetColMinWidth(DEFAULT_GRAHICS_WIDTH, True, 0,INT_MAX, False,True);

    adjustRows(False);

    SetScrollRow(1); // so that the column drag cursors show up properly

    // heres the final bit of magic, add the resize handler to keep the column fully expanded
    XtAddEventHandler(sheet, StructureNotifyMask, False,
                      (XtEventHandler)resize_handler, (XtPointer)this);

    // M2 mouse wheel support
    // redirect ButtonReleaseMask to waveformtable sheet
    //XtAddEventHandler(sheet, ButtonReleaseMask, False,
    //                  (XtEventHandler) mouse_event_handler, (XtPointer)parentSheet);
    // XSendEvent in mouse_event_handler doesn't work
    // copy/paste mouseScroll function from ev_motif_common.cxx. Temp solution
    if(parentSheet)
    {
        Widget vscrollBar = None;
        XtVaGetValues(parentSheet->GetWidget(), spreadsheetNvScrollBar, &vscrollBar, NULL); 
        if(vscrollBar)
        {
            XtAddEventHandler(sheet, ButtonReleaseMask, False, (XtEventHandler) mouseScroll, vscrollBar);
        }
    }

    // we don't allow the user to resize the columns
    DisableResizeDragging( True, True );
}

void WFTGraphicsView::adjustRows(Boolean suppressRedraw)
{
    SetRowHeight(GetGraphicsRowHeight(), True, 0, INT_MAX, suppressRedraw, True);
}

WFTGraphicsView::~WFTGraphicsView()
{
    if(m_adapter)
    {
        delete m_adapter;
        m_adapter = NULL;
    }
}
/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
void WFTGraphicsView::resize_handler(Widget , XtPointer client, XEvent *event) 
{
    switch( event->type ) {
        case ConfigureNotify : 
            {
                WFTGraphicsView *graphicsSheet = (WFTGraphicsView *)client;
                if(graphicsSheet) {
                    /// \todo FIXME I probably need to comb through these messages so I don't get hammered!
                    graphicsSheet->autoscale_cycle();
                    graphicsSheet->adjustCanvas(False);
                }
            }
            break;
        default:
            break;
    }
}


void WFTGraphicsView::SetExtendedPeriods(int value)
{
    m_extended_periods = value;

    // now go refresh everything
    UpdateDisplay();
}

// 120890 06-13-2008 AE - begin
void WFTGraphicsView::AdjustExtendedCycles() 
{
   double zoom = getZoomLevel();
   int scaleMin = 0, scaleMax = 0;
   XtVaGetValues(extendedPeriodScale, XmNminimum, &scaleMin, XmNmaximum, &scaleMax, NULL);

   int level = int(1.0/zoom);
   if (level < scaleMin) {
      level = scaleMin;
   } else if (level > scaleMax) {
      level = scaleMax;
   }
   XmScaleSetValue(extendedPeriodScale, level);  // move the slider
   SetNumExtendedCycles(level);                  // store the X defaults value
   this->SetExtendedPeriods(level);              // store into sheet variable
}
// 120890 06-13-2008 AE - end

// there is a hidden sequence of events here. autoscale_cycle must be
// done before adjustCanvas. That's why I'm not using UpdateDisplay.
void WFTGraphicsView::ZoomIn()
{
    incZoomLevel();
 //   fprintf(stderr, "WFTGraphicsView::ZoomIn %e\n", getZoomLevel());
    autoscale_cycle();
    AdjustExtendedCycles(); // 120890 06-13-2008 AE 
    adjustCanvas();
    RedrawAll();
}

// there is a hidden sequence of events here. autoscale_cycle must be
// done before adjustCanvas. That's why I'm not using UpdateDisplay.
void WFTGraphicsView::ZoomOut()
{
    decZoomLevel();
 //   fprintf(stderr, "WFTGraphicsView::ZoomOut %e\n", getZoomLevel());
    autoscale_cycle();
    AdjustExtendedCycles(); // 120890 06-13-2008 AE 
    adjustCanvas();
    RedrawAll();
}

void WFTGraphicsView::UpdateDisplay()
{
    SetObject(True); 
    autoscale_cycle();
    adjustCanvas();
    RedrawAll();
}

#define VIEW_PORT_MARGIN 40 // BSB. was 20 (+20 to show T0 value also)
#define VIEW_PORT_SCROLL_BAR 15

/// how much of the canvas is visible
int WFTGraphicsView::getViewPortWidth()
{
    Dimension width = 0;
    XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);
    return width-VIEW_PORT_SCROLL_BAR-VIEW_PORT_MARGIN;
}
/// wrapper to stay in same nomenclatue
void WFTGraphicsView::setCanvasWidth(int width, Boolean suppressRedraw)
{
    SetColMinWidth(width + VIEW_PORT_MARGIN, True, 0, INT_MAX, suppressRedraw, True);
}

int WFTGraphicsView::getCycleWidth()
{
    // sbadalya 153519 06-03-2014
    m_cycle_width = (int)(getViewPortWidth() * getZoomLevel());
    return  m_cycle_width;
}

// adjusts the image size
void WFTGraphicsView::autoscale_cycle(  )  
{
    double t0 = TR_NO_FLOAT;
    double largest_time = TR_NO_FLOAT;

    signal_list *signal_data = _parentSheet->GetSignalList();
    if( signal_data != NULL) 
    { 
        t0 = signal_data->GetT0();
        largest_time = signal_data->GetLargestTime();
    }

    if ( t0 != TR_NO_FLOAT ) // get cycle time, divide by # of pixels
    {
      SetTimePerPixel ( (double) t0 / getCycleWidth()  );
    }                                    
    else // fallback, or no defined period
    {
        SetTimePerPixel( (double)largest_time/getCycleWidth()  );
    } 
}

// adjusts the canvas size
void WFTGraphicsView::adjustCanvas(Boolean suppressRedraw)
{
    // how many columns
    if(NCols() != 1){return;}

    // set the canvas to the width of the widget * the number of extended cycles you want to see.
    // then adjust this by the zoom level
    /// \todo FIXME make sure that the zoom level never gets to the point that the canvas < viewport.
    setCanvasWidth((int) (getCycleWidth() * GetExtendedPeriods()), suppressRedraw);
}

void WFTGraphicsView::DrawCell(int row, int col)
{
    Widget wid = GetWidget();
    int left = 0, top = 0, right = 0, bottom = 0;

    if(_parentSheet == NULL)
    {return;}

    signal_list *signal_data = _parentSheet->GetSignalList();
    if(signal_data == NULL)
    {return; }

    if(GetCellLocation(row, col, left, top, right, bottom))
    {
        signal_row *rox = signal_data->get_signal_row(row - 1);
        if(rox == NULL) { return; }

        rox->render(XtDisplay(wid), XtWindow(wid), GetGC(row, col),
                    GetTimePerPixel(), left, top, right, bottom, GCM_WHITE);
    }
}

/// b/c we are using row 0 as the heading row, the labels are odd 
/// numbered rows
Boolean WFTGraphicsView::isLabelRow(int ss_row)
{
    return ((ss_row % 2) != 0);
}
Boolean WFTGraphicsView::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                       int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;    

    if(ss_row > 0 && isLabelRow(ss_row))
    {
        toRow = ss_row + 1;
        toCol = ss_col;
    }
    else if(ss_row > 0)
    {
        hideit = True;
        obscuringRow = ss_row - 1;
        obscuringCol = ss_col;
    }
    return(hideit);
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void WFTGraphicsView::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){
        return;
    }

    // we should get the root w/ this guy
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT|SH_READ_ONLY));
    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_GRAPHIC));

    Pixel newColor = _gcm->get_color(WAVE_BG_COLOR);
    builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

int WFTGraphicsView::GetNumOfObjectRows()
{
    if(_parentSheet) { 
        return(_parentSheet->GetNumOfObjectRows());
    }
    return(0);
}

int WFTGraphicsView::GetNumOfObjectCols()
{
    return(1);
}
/// Get the applications waveform table view data
/// \todo we may have more than 1 view for the waveform tables... haven't dealt w/ that yet
WaveformTableInternalViewData * WFTGraphicsView::getWaveformTableViewData()
{
    WaveformTableEditor * ed = (WaveformTableEditor*)GetEditor();
    if(ed == NULL){return NULL;}

    EW_Context * cxt = ed->GetContext();
    if(cxt == NULL){return NULL;}

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return NULL;}

    return (WaveformTableInternalViewData*)app->GetViewData(EW_WAVEFORM_TABLE_EDITOR, cxt->m_name);
}

const char* WFTGraphicsView::getCellObjectText(int ss_row, int ss_col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK)
{
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK)
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

void WFTGraphicsView::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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

                style->changeFont(gcm->get_font(GCM_XDEF_FONT));
            }
        }
    }

void user_wave_defs::create_wave_structures( int scaling_factor ) 
{
    if( scaling_factor < 1 ) scaling_factor = 1;

    destroy_wave_structures();

    m_Drive = new StreamData(DCE_DRIVE, MAX_DRIVE_EVENTS * scaling_factor);
    m_Compare = new StreamData(DCE_COMPARE, MAX_COMPARE_EVENTS * scaling_factor);

}

void user_wave_defs::destroy_wave_structures() 
{
    if(m_Drive)
    {
        delete m_Drive;
        m_Drive = NULL;
    }

    if(m_Compare)
    {
        delete m_Compare;
        m_Compare = NULL;
    }
}

user_wave_defs::user_wave_defs()  
:   m_Drive(NULL), m_Compare(NULL)
{
    create_wave_structures(1);
}

user_wave_defs::~user_wave_defs() 
{ 
    destroy_wave_structures();
}


StreamData * user_wave_defs::get_dce(int dce)
{
    if(dce == DCE_DRIVE){
        return(m_Drive);
    }
    if(dce == DCE_COMPARE){
        return(m_Compare);
    }
    return(NULL);
}
int user_wave_defs::get_num(int dce) 
{ 
    StreamData * data = get_dce(dce);

    if( data) {
        return(data->GetNumEntries());
    }
    return(0);
}

void user_wave_defs::put_event ( int dce, UTL_StateType state, double ntime, const char * time_string ) // set state and built location
{   
    StreamData * data = get_dce(dce);
    if(data == NULL){
        return;
    }

    data->PutEvent(state, ntime, time_string);
}
int user_wave_defs::is_compare(int dce, int locus)
{
    UTL_StateType state = get_state(dce, locus);
    return UTL_HasCompare(state) || UTL_HasDMSDCompare(state);
}

UTL_StateType user_wave_defs::get_state(int dce, int locus )
{
    StreamData * data = get_dce(dce);
    if(data == NULL){
        return(UTL_NO_STATE);
    }

    return(data->GetStateEvent(locus));
}

double user_wave_defs::get_time(int dce,  int locus ) 
{
    StreamData * data = get_dce(dce);
    if(data == NULL || data->GetNumEntries() <= locus){
        return(TR_NO_FLOAT);
    }
    return(data->GetEventTime(locus));
}

const char * user_wave_defs::get_string(int dce,  int locus ) 
{
    StreamData * data = get_dce(dce);
    if(data == NULL){
        return(NULL);
    }

    return(data->GetTimeString(locus));
}

void user_wave_defs::JamComputedTime ( int dce, int  locus,  double computed )
{
    StreamData * data = get_dce(dce);
    if(data == NULL){return;}
    data->JamComputedTime(locus, computed);
}



signal_row::~signal_row()
{
    if( name ) delete [] name;
    if( wave ) delete wave;

    if( T0_name ) delete [] T0_name;
    if( Cn_name ) delete [] Cn_name;
}


void signal_row::set_wave ( user_wave_defs *value )
{
    wave = value;
} 

user_wave_defs *signal_row::get_wave ()
{
    return( wave );
}


void signal_row::set_T0_name(char *value)
{
    if( T0_name )
    {
        delete [] T0_name;
        T0_name = NULL;
    }
    if( value )
    {
        int len = strlen ( value );
        T0_name = new char[len+1];
        strcpy ( T0_name, value );
    }
}


void signal_row::set_T0_value(double value)
{
    T0_value = value;
}


void signal_row::set_Cn_name(char *value)
{
    if( Cn_name )
    {
        delete [] Cn_name;
        Cn_name = NULL;
    }
    if( value )
    {
        int len = strlen ( value );
        Cn_name = new char[len+1];
        strcpy ( Cn_name, value );
    }
}


void signal_row::set_Cn_value(double value)
{
    Cn_value = value;
}

#define OFFSSEETT 1
#define place_for_text 12

extern"C"
{
    static int wave_timesort ( const void *tx1, const void *tx2 )
    {
        WAVE_STRING *t1 = (WAVE_STRING*)tx1;
        WAVE_STRING *t2 = (WAVE_STRING*)tx2;
        return( t1->get_start_pixel() - t2->get_start_pixel() );
    }
}


void signal_row::render( Display *dpy, Window win, GC gc, double time_per_pixel,
                         int left, int top, int right, int bottom, int )
{
    int lo = bottom - OFFSSEETT - place_for_text;
    int hi =  top + OFFSSEETT;
    int tri = hi + (lo-hi)/2;

    // get cell stats....
    if( wave ) // draw the wave generic wave
    {
        bool bT0 = true, bCn = true;
        int wave_string_index = 0;
        long long int x1, x2;

        int total_strings = wave->get_num(DCE_DRIVE) +  wave->get_num(DCE_COMPARE);
        WAVE_STRING *  wave_strings = NULL; 
        
        if (total_strings > 0) 
        {
            wave_strings = new WAVE_STRING[total_strings];
            ComputeTime(wave, time_per_pixel * (right-left) );
        }

        for(int dce = DCE_DRIVE; dce < DCE_NUM_STREAMS; dce++)
        {
            int num_states = wave->get_num(dce);

            if( num_states > 0 )
            {
                int ii = 0;
                x1 = x2 = 0;
                
                for( ii = 0; ii<num_states; ii++ )
                {
                    Boolean IsCompareEvent = wave->is_compare(dce, ii);
                    int fg_color = IsCompareEvent ? COMPARE_FG_COLOR : DRIVE_FG_COLOR;
                    double t1 = wave->get_time(dce,ii);
                    double t2 = (ii < num_states -1) ? wave->get_time(dce,ii+1) : TR_NO_FLOAT;

                    x1 = (long long int)( (t1 == TR_NO_FLOAT)? 0 : t1 / time_per_pixel );
                    x2 = (long long int)( (t2 == TR_NO_FLOAT)? right-left : t2 / time_per_pixel );

                    draw_state ( dpy, win, gc, wave->get_state(dce,ii), left, x1,x2, hi, tri, lo,fg_color); //color

                    const char * time_string = wave->get_string(dce, ii);

                    if (time_string && *time_string) 
                    {
                        wave_strings[wave_string_index].set_sig_time( wave->get_time(dce, ii));
                        wave_strings[wave_string_index].set_start_pixel(left+x1);
                        wave_strings[wave_string_index].set_trans_x(left+x1);
                        wave_strings[wave_string_index].set_trans_y(tri);
                        wave_strings[wave_string_index].set_time_string(time_string);
                        wave_strings[wave_string_index].set_width( XTextWidth(gcm->get_font (GCM_CELL_FONT), time_string, strlen(time_string)));
                        wave_string_index++;

                        if (bT0 && T0_name && strcmp(T0_name, time_string) == 0)
                        {
                            bT0 = false;
                        }

                        if (bCn && Cn_name && strcmp(Cn_name, time_string) == 0)
                        {
                            bCn = false;
                        }
                    }

                    if( ii < num_states - 1  && !IsCompareEvent && x1 != x2)
                    {
                        draw_transition ( dpy, win, gc, gc,
                                          wave->get_state(dce,ii), wave->get_state(dce,ii+1), 
                                          left+x2,hi,tri,lo,left+(x2-x1),fg_color);
                    }
                }
            }
        }

        if(wave_strings)
        {
            // adjust all of the strings
            qsort ( (char*)wave_strings, wave_string_index, sizeof(WAVE_STRING), wave_timesort );  // sort by time 2-9-94 VG
    
            // Don't worry if the start_pixel was < 0 then it means we're scrolled to the right!!!!!
            for(int i=1; i<total_strings; i++ ) // do text collision tests, move right when necessary
            {
                if( wave_strings[i].get_start_pixel() > wave_strings[i-1].get_start_pixel() + wave_strings[i-1].get_width() + 17 )
                    wave_strings[i].set_start_pixel (  wave_strings[i].get_start_pixel()); // can go where it is...
                else wave_strings[i].set_start_pixel ( wave_strings[i-1].get_start_pixel() + wave_strings[i-1].get_width() + 15 ); // move it out 
            }
    
            // draw the sorted strings
            for(int jj = 0; jj < total_strings; jj++)
            {
                const char * time_string = wave_strings[jj].get_time_string();
                if(time_string && *time_string)
                {
                    XSetForeground ( dpy, gc, gcm->get_color( TIME_FG_COLOR ) );

                    XDrawString ( dpy, win, gc, wave_strings[jj].get_start_pixel(), lo + place_for_text, time_string, strlen(time_string) ); 

                    if(wave_strings[jj].get_start_pixel() > wave_strings[jj].get_trans_x())
                    {
                        XSetForeground ( dpy, gc, gcm->get_color( TIME_FG_COLOR ) );
                        XDrawLine ( dpy, win, gc, 
                                    wave_strings[jj].get_trans_x(), tri, 
                                    wave_strings[jj].get_start_pixel(), lo + (place_for_text/2));
                    }
                }
            }
            delete [] wave_strings;
            wave_strings = NULL;
        }

        // draw T0
        x1 = (int)( T0_value / time_per_pixel );
        if (T0_value != TR_NO_FLOAT )
        {
           int xx = left+x1;
           if (x1 > 0)
           {
              while (xx < right) // 120890 06-13-2008 AE -- a "freebie", with this SPR, for Henk
              {
                 draw_verticle(dpy, win, gc, xx, top, bottom, T0_FG_COLOR);
                 xx += x1;
              }
           }
           else
           {
              draw_verticle(dpy, win, gc, xx, top, bottom, T0_FG_COLOR);
           }

           if (bT0 && T0_name && *T0_name) 
           {
               XSetForeground ( dpy, gc, gcm->get_color( T0_FG_COLOR ) );
               XDrawString ( dpy, win, gc, left + x1 + 1, lo + place_for_text, T0_name, strlen(T0_name) );
           }
        }

        // draw Cn
        x1 = (int)( Cn_value / time_per_pixel );
        if (Cn_value != TR_NO_FLOAT )
        {
           int xx = left+x1;
           if (x1 > 0)
           {
              while (xx < right) // 120890 06-13-2008 AE -- a "freebie", with this SPR, for Henk
              {
                 draw_verticle(dpy, win, gc, xx, top, bottom, C0_FG_COLOR);
                 xx += x1;
              }
           }
           else
           {
              draw_verticle(dpy, win, gc, xx, top, bottom, C0_FG_COLOR);
           }

           if (bCn && Cn_name && *Cn_name) 
           {
               XSetForeground ( dpy, gc, gcm->get_color( C0_FG_COLOR ) );
               XDrawString ( dpy, win, gc, left + x1 + 1, lo + place_for_text, Cn_name, strlen(Cn_name) );
           }
        }
    }
}


/////
////  signal_list
////
////

signal_list::signal_list() : pointer_base (), m_largest_time(0.0), m_T0(TR_NO_FLOAT)
{
    last_add = 0; 
    set_grow_size ( 5 ); // sets grow_by sizing
}

signal_list::~signal_list() 
{
    for( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
    last_add = 0;
}

signal_row *signal_list ::alloc_node () 
{
    signal_row *temp = new signal_row;
    return( temp );
}

void signal_list ::SetLargestTime(double value)
{
    m_largest_time = (value > m_largest_time)? value: m_largest_time;
}

void signal_list::dealloc_node ( int at_index ) 
{
    if( get_index ( at_index ) != NULL )
    {
        signal_row* temp = ( signal_row*)get_index ( at_index );
        delete temp;
        temp = NULL;
        clear_index ( at_index );
    }
}

void signal_list::Zap()  // removes contents ( bs_nodes ) in the list
{
    for( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
    calculate_internals();
    last_add = 0;

    m_largest_time = 0.0;
    m_T0 = TR_NO_FLOAT;
}

signal_row* signal_list::get_signal_row( int nn ) 
{
    if( nn >= 0 && nn<void_ptr_length )
    {
        return((signal_row *)void_ptr[nn] );
    }
    return( (signal_row *)NULL );
}


void signal_list::set_row ( int position ) 
{
    if( get_index(position) != NULL )
        dealloc_node ( position );
    set_index ( position, (void*)alloc_node() );
}  

void  draw_verticle(Display *dpy, Window win, GC gc, 
                    int x1, int Hi, int Lo, int fg ) 
{
    XSetLineAttributes ( dpy, gc, 2, LineOnOffDash, CapProjecting, JoinMiter );

    XSetForeground ( dpy, gc, gcm->get_color( fg ) );
    XDrawLine ( dpy, win, gc, x1, Hi, x1, Lo );

    XSetLineAttributes ( dpy, gc, 1, LineSolid, CapProjecting, JoinMiter );
}

//added draw waveform for DPRO strobes - yux
void draw_state ( Display *dpy, Window win, GC gc, UTL_StateType state, int left, long long int x1, 
                  long long int x2, int Hi, int Tri, int Lo, int fg ) 
{
//  int X1 = x1 + 4;  // make room for the transitions 7-22-93 VG
//  int X2 = x2 - 4;

    init_trans_map();  // tag physical characteristics of the states in order to create transition zone

    long long int tscale = FIXED_SLOPE;
    if( (x2-x1) < FIXED_SLOPE ) tscale = x2-x1;  // 4-25-94 VG
    if( tscale < 0 ) tscale = 0;

    long long int X1 = x1 + tscale;  // make room for the transitions 7-22-93 VG
    long long int X2 = x2 - tscale;

    XSetForeground ( gcm->get_display(), gc, gcm->get_color( fg ) );
    //fprintf(stderr, "draw_state(%d) = %s\n", state, EV_NS(UTL_StateName(state)));

    switch( state  ) 
    {
        case UTL_DR_H: //:evme_DriveHigh           /* drive high #WFC# */
            XDrawLine ( dpy, win, gc, left + X1, Hi, left + X2, Hi );  break;
        case UTL_DR_L: //: evme_DriveLow          /* drive low #WFC# */
            XDrawLine ( dpy, win, gc, left + X1, Lo, left + X2, Lo ); break;
        case UTL_DR_D: //:evme_DriveData           /* drive pattern data 0 */
        case UTL_DR_D2:
        case UTL_DR_D3:
            XDrawLine ( dpy, win, gc, left + X1, Hi, left + X2, Hi ); 
            XDrawLine ( dpy, win, gc, left + X1, Hi+3, left + X2, Hi+3 );
            XDrawLine ( dpy, win, gc, left + X1, Lo, left + X2, Lo ); break;
        case UTL_DR_DNOT: //: evme_DriveDataNot       /* drive inverted pattern data 0 */
        case UTL_DR_D2_NOT:
            XDrawLine ( dpy, win, gc, left + X1, Hi, left + X2, Hi ); 
            XDrawLine ( dpy, win, gc, left + X1, Lo-3, left + X2, Lo-3 );
            XDrawLine ( dpy, win, gc, left + X1, Lo, left + X2, Lo ); break;
        case UTL_DR_OFF: //:  UTL_DR_OFF       /* driver off - tristate #WFC# */
            XSetLineAttributes ( dpy, gc, 1, LineOnOffDash, CapProjecting, JoinMiter );
            XDrawLine ( dpy, win, gc, left + X1, Tri, left + X2, Tri ); 
            XSetLineAttributes ( dpy, gc, 1, LineSolid, CapProjecting, JoinMiter );break;
        case UTL_DR_P: // :  evme_IODriveOn         /* drive data from previous cycle */
            XDrawLine ( dpy, win, gc, left + X1, Hi, left + X2, Hi ); 
            XDrawLine ( dpy, win, gc, left + X1, Lo, left + X2, Lo );  break;
        case UTL_NO_STATE: break; // :evme_InvalidEvent  // draw ... nothing ! we can do that.

            /* Snapshot compares (single event - not a window) */
        case UTL_CP_D: //: evme_CompareData                      /* compare for pattern data */
        case UTL_CP_D2:
        case UTL_CP_D3:
            XDrawLine ( dpy, win, gc, left + x1-4, Hi,   left + x1+4, Hi ); 
            XDrawLine ( dpy, win, gc, left + x1-4, Hi+3, left + x1+4, Hi+3 ); // 2hi bars
            XDrawLine ( dpy, win, gc, left + x1,   Hi+3, left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Lo,   left + x1+4, Lo ); break;  // lo bar
        case UTL_CP_DNOT: //: evme_CompareDataNot                   /* compare for inverted pattern data */
            XDrawLine ( dpy, win, gc, left + x1-4, Hi,   left + x1+4, Hi );   // hi bar
            XDrawLine ( dpy, win, gc, left + x1,   Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Lo,   left + x1+4, Lo );   // lo bar
            XDrawLine ( dpy, win, gc, left + x1-4, Lo-3, left + x1+4, Lo-3 ); break;  // lo bar
        case UTL_CP_L: //:    evme_CompareLow               /* compare for a low  4-22-99 VG */
            XDrawLine ( dpy, win, gc, left + x1,   Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Lo,   left + x1+4, Lo ); break;  // lo bar
        case UTL_CP_H: // :evme_CompareHigh                   /* compare for a high  4-22-99 VG  */
            XDrawLine ( dpy, win, gc, left + x1,   Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Hi,   left + x1+4, Hi ); break;  // hi bar
        case UTL_CP_F: //: evme_CompareFloat                      /* compare for float #WFC# */
            XDrawLine ( dpy, win, gc, left + x1,   Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Tri,  left + x1+4, Tri ); break;  // mid bar
        case UTL_CP_FNOT: //: evme_CompareValid: //:                       /* compare for float #WFC# */
            XDrawLine ( dpy, win, gc, left + x1,   Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1-4, Hi,   left + x1+4, Hi );  // hi bar
            XDrawLine ( dpy, win, gc, left + x1-4, Lo,   left + x1+4, Lo ); break;  // lo bar
            /* Window compares (for duration between open and close) */
        case UTL_CP_OPEN_D: //: evme_CompareWindowData                 /* open a window and compare for pattern data */
        case UTL_CP_OPEN_D2:
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x2, Hi ); 
            XDrawLine ( dpy, win, gc, left + x1, Hi+3, left + x2, Hi+3 ); // 2hi bars
            XDrawLine ( dpy, win, gc, left + x1, Lo,   left + x2, Lo ); break;  // lo bar
        case UTL_CP_CLOSE_D: //:  evme_CompareWindowClose                /* close a window */
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );  break;   // vert
        case UTL_CP_OPEN_F: //:    evme_CompareWindowFloat              /* open a window and compare for float #WFC# */
             XDrawLine ( dpy, win, gc, left + x1, Tri,  left + x2, Tri ); // mid line
             XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );  break;   // vert
        case UTL_CP_OPEN_FNOT: //: evme_CompareWindowValid              /* open a window and compare for not float - high or low regardless of pattern data #WFC# */
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x2, Hi ); // hi bar
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1, Lo,   left + x2, Lo );  break;   // lo bar
        case UTL_CP_OPEN_L: //:evme_CompareWindowLow         /* Open extended window low */ 
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1, Lo,   left + x2, Lo );  break;   // lo bar
        case UTL_CP_OPEN_H: //: evme_CompareWindowHigh        /* Open extended window high */
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x1, Lo );   // vert
            XDrawLine ( dpy, win, gc, left + x1, Hi,   left + x2, Hi ); break;  // hi bar
        case UTL_XCARE: // unknown previous
            XSetLineAttributes ( dpy, gc, 1, LineOnOffDash, CapProjecting, JoinMiter );
            XDrawLine ( dpy, win, gc, left + X1, Hi, left + X2, Hi ); 
            XDrawLine ( dpy, win, gc, left + X1, Tri, left + X2, Tri ); 
            XDrawLine ( dpy, win, gc, left + X1, Lo, left + X2, Lo ); 
            XSetLineAttributes ( dpy, gc, 1, LineSolid, CapProjecting, JoinMiter );break;

        default: break;
    }

}

void draw_transition ( Display *dpy, Window win, GC gc, GC dashgc, UTL_StateType before, UTL_StateType after,
                       int center_x, int hi, int tri, int lo, int trans_width, int fg )
{
    int tscale = FIXED_SLOPE; // 4-25-94 VG 
    if( trans_width < FIXED_SLOPE )
        tscale = trans_width;
    if( tscale < 0 ) tscale = 0;

    int left = center_x - tscale;   // key X locations 
    int right = center_x + tscale;
    int mid = center_x;


    XSetForeground ( gcm->get_display(), gc, gcm->get_color( fg ) );

    if( trans_map[before & LOW_EVENTS] == HAS_N ) return;  // bail early, avoid the rush
    if( trans_map[after & LOW_EVENTS] == HAS_N ) return;  // bail early, avoid the rush
    if(before == after){return; } // no transition for same back to back

    switch( trans_map[before & LOW_EVENTS] )
    {
        case 1 : // H before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); 
                    //LTXun04360 can not define 2 of the same state consecutively
                    XDrawLine ( dpy, win, gc, mid, hi, mid, tri );  break;
                case 2 : // L
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, gc, left, hi, mid, tri );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
            }
            break;
        case 2 : // L before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); 
                    //LTXun04360 can not define 2 of the same state consecutively
                    XDrawLine ( dpy, win, gc, mid, lo, mid, tri );  break;
                case 3 : // HL
                    XDrawLine ( dpy, win, gc, left, lo, right, hi );
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, gc, left, lo, mid, tri );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, lo, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, gc, left, lo, right, lo );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, gc, left, lo, right, lo );
                    XDrawLine ( dpy, win, gc, left, lo, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
            }
            break;
        case 3 : // HL before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, gc, left, hi, mid, tri );
                    XDrawLine ( dpy, win, gc, left, lo, mid, tri ); 
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, lo, right, hi );
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, lo, right, lo );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, lo, right, hi );
                    XDrawLine ( dpy, win, dashgc, mid, tri, right, tri ); break;
            }
            break;
        case 4 : // T before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, hi ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, lo ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, lo ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, hi ); break;
                case 4 :  // T
                    {
                        XDrawLine ( dpy, win, dashgc, left, tri, right, tri );
                        //LTXun04360 can not define 2 of the same state consecutively
                        int faked = (( tri-hi)/2 ) > 1 ? ( (tri-hi)/2 ) : 1;
                        XDrawLine ( dpy, win, dashgc, mid, tri - faked, mid, tri + faked  );
                    }
                    break;
                case 5 : // HT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri );
                    XDrawLine ( dpy, win, gc, mid, tri, right, hi ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri );
                    XDrawLine ( dpy, win, gc, mid, tri, right, lo ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, lo );
                    XDrawLine ( dpy, win, gc, mid, tri, right, hi ); break;
            }
            break;
        case 5 : // HT before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, mid, tri, right, hi );
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, gc, left, hi, mid, tri ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, hi, right, hi );
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri );
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
            }
            break;
        case 6 : // LT before state
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, gc, left, tri, mid, lo ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); break;
            }
            break;
        case 7 : // HLT
            switch( trans_map[after & LOW_EVENTS] )
            {
                case HAS_N : return;
                case 1 : // H
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); break;
                case 2 : // L
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); break;
                case 3 : // HL
                    XDrawLine ( dpy, win, dashgc, left, tri, mid, tri ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); break;
                case 4 : // T
                    XDrawLine ( dpy, win, gc, left, hi, mid, tri ); 
                    XDrawLine ( dpy, win, gc, left, lo, mid, tri ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 5 : // HT
                    XDrawLine ( dpy, win, gc, left, hi, right, hi ); 
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 6 : // LT
                    XDrawLine ( dpy, win, gc, left, lo, right, lo ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo ); 
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); break;
                case 7 : // HLT
                    XDrawLine ( dpy, win, dashgc, left, tri, right, tri ); 
                    XDrawLine ( dpy, win, gc, left, hi, right, lo );
                    XDrawLine ( dpy, win, gc, left, lo, right, hi ); break;
            }
            break;
    }
}

void init_trans_map()  // tag physical characteristics of the states in order to create transition zone
{
    if( init_done == 1 ) return;
    trans_map[UTL_FIRST_STATE ] = HAS_N;
    trans_map[UTL_DR_H ] = HAS_H;
    trans_map[UTL_DR_H_IF1 ] = HAS_H + HAS_L;
    trans_map[UTL_DR_H_IFON ] = HAS_H + HAS_T;
    trans_map[UTL_DR_H_IFON_IF1 ] = HAS_H + HAS_T + HAS_L;
    trans_map[UTL_DR_L ] = HAS_L;
    trans_map[UTL_DR_L_IF0 ] = HAS_L + HAS_H;
    trans_map[UTL_DR_L_IFON ] = HAS_L + HAS_T;
    trans_map[UTL_DR_L_IFON_IF0 ] = HAS_L + HAS_T + HAS_H;
    trans_map[UTL_DR_D ] = HAS_H + HAS_L;
    trans_map[UTL_DR_D2 ] = HAS_H + HAS_L;
    trans_map[UTL_DR_D3 ] = HAS_H + HAS_L;
    trans_map[UTL_DR_D_IFON ] = HAS_H + HAS_L + HAS_T;
    trans_map[UTL_DR_DNOT ] = HAS_H + HAS_L;
    trans_map[UTL_DR_D2_NOT ] = HAS_H + HAS_L;
    trans_map[UTL_DR_DNOT_IFON ] = HAS_H + HAS_L + HAS_T;
    trans_map[UTL_DR_OFF ] = HAS_T;
    trans_map[UTL_DR_P ] = HAS_H + HAS_L;
    trans_map[UTL_DR_V ] = HAS_N;
    trans_map[UTL_DR_SET_H ] = HAS_H + HAS_T;
    trans_map[UTL_DR_SET_H_IF1 ] = HAS_H + HAS_T;
    trans_map[UTL_DR_SET_L ] = HAS_L + HAS_T;
    trans_map[UTL_DR_SET_L_IF0 ] = HAS_L + HAS_T;
    trans_map[UTL_DR_SET_D ] = HAS_H + HAS_L + HAS_T;
    trans_map[UTL_DR_SET_DNOT ] = HAS_H + HAS_L + HAS_T;
    trans_map[UTL_CP_D ] = HAS_N;
    trans_map[UTL_CP_D2 ] = HAS_N;
    trans_map[UTL_CP_D3 ] = HAS_N;
    trans_map[UTL_CP_D_HOLD ] = HAS_N;
    trans_map[UTL_CP_DNOT ] = HAS_N;
    trans_map[UTL_CP_FNOT ] = HAS_N;
    trans_map[UTL_CP_H_IF1 ] = HAS_N;
    //trans_map[UTL_CP_H_IF0 ] = HAS_N;
    trans_map[UTL_CP_L_IF0 ] = HAS_N;
    //trans_map[UTL_CP_L_IF1 ] = HAS_N;
    trans_map[UTL_CP_F ] = HAS_N;
    trans_map[UTL_CP_FNOT ] = HAS_N;
    trans_map[UTL_CP_OPEN_D ] = HAS_N;
    trans_map[UTL_CP_OPEN_D2 ] = HAS_N;
    trans_map[UTL_CP_CLOSE_D ] = HAS_N;
    //trans_map[UTL_CP_OPEN_DNOT ] = HAS_N;
    //trans_map[UTL_CP_CLOSE_DNOT ] = HAS_N;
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
    trans_map[UTL_CP_H_HOLD ] = HAS_N;
    trans_map[UTL_CP_L_HOLD ] = HAS_N;
    trans_map[UTL_CP_OPEN_H ] = HAS_N;
    trans_map[UTL_CP_CLOSE_H ] = HAS_N;
    trans_map[UTL_CP_OPEN_L ] = HAS_N;
    trans_map[UTL_CP_CLOSE_L ] = HAS_N;
    trans_map[UTL_CP_CONT_H ] = HAS_N;
    trans_map[UTL_CP_CONT_L ] = HAS_N;
    trans_map[UTL_CP_CONT_F ] = HAS_N;
    trans_map[UTL_CP_CONT_FNOT ] = HAS_N;
    //trans_map[UTL_RESP_XCARE ] = HAS_N;
    trans_map[UTL_EDGE_MARK ] = HAS_N;
    trans_map[UTL_PERIOD_MARK ] = HAS_N;
    trans_map[UTL_CONTINUE ] = HAS_N;
    init_done = 1;
}



StreamData::StreamData(int dce_type, int max_size)
: m_DCEType(dce_type), m_max_size(max_size), m_cursor(0), m_offset(NULL), m_event_flavor(NULL)
{
    m_events_array = new UTL_StateType[m_max_size+1];  // array to copy events into
    memset(m_events_array, 0, sizeof(UTL_StateType)*m_max_size+1);

    m_time_array = new double[m_max_size+1];          // where states end, in pixels
    memset(m_time_array, 0, sizeof(double)*m_max_size+1);

    m_string_array = new char *[m_max_size+1];        // where the timing strings are kept
    memset(m_string_array, 0, sizeof(char *)*m_max_size+1);

    m_offset = new int [m_max_size+1];        // where the timing strings offsets
    memset(m_offset, 0, sizeof(int)*m_max_size+1);

    m_event_flavor = new int [m_max_size+1];        // where the event flavors are stored
    memset(m_event_flavor, 0, sizeof(int)*m_max_size+1);
}    

StreamData::~StreamData()
{    
    if(m_events_array)
    {
        delete [] m_events_array;
        m_events_array = NULL;
    }
    if(m_time_array)
    {
        delete [] m_time_array;
        m_time_array = NULL;
    }
    if(m_offset)
     {
         delete [] m_offset;
         m_offset = NULL;
     }
    if(m_event_flavor)
      {
          delete [] m_event_flavor;
          m_event_flavor = NULL;
      }
    if(m_string_array)
    {
        for(int ii = 0; ii < m_max_size; ii++)
        {
            if(m_string_array[ii])
            {
                delete [] m_string_array[ii];
                m_string_array[ii] = NULL;
            }
        }
        delete [] m_string_array;
        m_string_array = NULL;
    }
}

UTL_StateType StreamData::GetStateEvent(int locus)
{    
    if(locus < m_cursor && locus < m_max_size)
    {
        return(m_events_array[locus]);
    }
    return(UTL_NO_STATE);
}

double StreamData::GetEventTime(int locus)
{
    if(locus < m_cursor && locus < m_max_size)
    {
        return(m_time_array[locus]);
    }
    return(TR_NO_FLOAT);
}



const char *StreamData::GetTimeString(int locus)
{
    if(locus < m_cursor && locus < m_max_size)
    {
        return(m_string_array[locus]);
    }
    return(NULL);
}

void StreamData::JamComputedTime(int locus, double computed)
{
    if(locus < m_cursor && locus < m_max_size)
    {
        m_time_array[locus] = computed;
    }
}

int StreamData::calculate_width(const char * string) 
{ 
    int width = 0;
    if(string)
    {
        width = XTextWidth(gcm->get_font (GCM_CELL_FONT), string, strlen(string));
    }
    return width;
}

int StreamData::setStreamType(UTL_StateType state)
{
    if(UTL_HasCompare(state) || UTL_HasDMSDCompare(state))
    {
        return 1;
    }
    return 0;
}
void StreamData::PutEvent(UTL_StateType state, double ntime, const char * string)
{
    if(m_cursor < m_max_size)
    {
        m_events_array[m_cursor] = state;
        m_time_array[m_cursor] = ntime;
        m_string_array[m_cursor] = string?SHStrDup(string):NULL; // leave as NULL
        m_offset[m_cursor] = calculate_width(m_string_array[m_cursor]);
        m_event_flavor[m_cursor] = setStreamType(state);
        m_cursor++;
    }
}


WAVE_STRING::WAVE_STRING()
{
    sig_time = 0.0L;
    start_pixel = 0;
    width = 0;

    trans_y = -1;
    trans_x = -1;

    time_string = NULL;
}

WAVE_STRING::~WAVE_STRING()
{
    if (time_string)
    {
        delete [] time_string;
        time_string = NULL;
    }
}

void WAVE_STRING::set_time_string(const char * value)
{
    if (time_string)
     {
         delete [] time_string;
         time_string = NULL;
     }
    if(value && *value)
    {
        time_string = SHStrDup(value);
    }
}

bool WaveformTableSheet::setPins(UNO_WaveformTable *wft, int main_row, const char *pin_string)
{
    if(wft == NULL) { return false; }

    SharedMemory::lock shmLock;

    if(main_row >= wft->GetNumMainRows() && !wft->InsertRow(main_row))
        return false;

    return wft->SetRowCell(UNO_WaveformRow::WS_PINS, pin_string, main_row);
}


void WaveformTableSheet::SetField(int main_row, int sub_row, WS_DataFields field, WS_Component section,
                                  int edge, char * field_string)
{
    TR_DEBUG6 ( PSET_TOOL, BIT_9, 0,  "WaveformTableSheet::SetField(%d, %d, %d, %d, %d, %s)",
                main_row, sub_row, field, section, edge, EV_NS(field_string));

    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return; }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;
        int max_edges = NCols() - WFT_NUM_STATIC_COLS;

        wft->SetRowCell(field, field_string, main_row, sub_row, section, edge);
    }
}

void WaveformTableSheet::SetFormat(int main_row, int sub_row, WS_Component section, char * format_string)
{
    TR_DEBUG4 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::SetFormat(%d, %d, %d, %s)", 
                main_row, sub_row, section, EV_NS(format_string));

    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return; }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;

        wft->SetRowCell(UNO_WaveformRow::WS_FORMAT, format_string, main_row, sub_row, section);
    }
}

void WaveformTableSheet::SetAlias(int main_row, char * alias_string)
{
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WaveformTableSheet::SetAlias(%d, %s)", main_row, alias_string);

    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return; }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;

        wft->SetRowCell(UNO_WaveformRow::WS_ALIAS, alias_string, main_row);
        view->ReBuildViewData(wft);
        UpdateDisplay();
    }
}

void WaveformTableSheet::SetDirection(int main_row, int sub_row, char * dir_string)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::SetDirection(%d, %d, %s)",
                main_row, sub_row, EV_NS(dir_string));

    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return; }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;

        wft->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, dir_string, main_row, sub_row);
    }
}

void WaveformTableSheet::SetTag(int main_row, int sub_row, char * tag_string)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0, "WaveformTableSheet::SetTag(%d, %d, %s)",
                main_row, sub_row, EV_NS(tag_string));

    // set up the context of the edit here
    WaveformTableInternalViewData * view = getWaveformTableViewData();
    if(view == NULL) { return; }

    // If wftRowCxt is NULL then, we're on the empty row
    WaveformTableRowContext *wftViewCxt = (WaveformTableRowContext*)view->GetRootContext();
    UNO_WaveformTable *wft = GetWaveformTableObject(wftViewCxt);
    if(wft)
    {
        SharedMemory::lock shmLock;

        wft->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, tag_string, main_row, sub_row);
    }
}

void WaveformTableSheet::MoveCursorDown(bool bSelect)
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, WFT_PINS_COL, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, WFT_PINS_COL);
        if(bSelect)
        {
            SelectCells(toRow+1, WFT_PINS_COL, toRow+1, WFT_PINS_COL);
        }
    }
}


//******************************************************************************
//
//     WaveformTableXmlParser
//
//******************************************************************************

WaveformTableXmlParser::WaveformTableXmlParser(WaveformTableSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_section(UNO_WaveformRow::WSC_LAST_FMT),
    m_pin_string(NULL)
{
}

WaveformTableXmlParser::~WaveformTableXmlParser()
{
  _sheet = NULL;
    if(m_pin_string)
    {
        delete [] m_pin_string;
        m_pin_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void WaveformTableXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    static unsigned int m_status = 0;

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )  
    {   
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        m_sub_row = -1;

        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
    }
    else if (m_element.compare("Alias") == 0)
    {
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if (m_element.compare("Section") == 0)
    {
    }
    else if (m_element.compare("Tag") == 0)
    {
    }
    else if (m_element.compare("IOFormat") == 0)
    {
    }
    else if (m_element.compare("Format") == 0)
    {
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )  
    {
    }
    else if (m_element.compareNChar("Edge", 4)  ==  0)  
    {
    }
    else if (m_element.compareNChar("Labl", 4)  ==  0)
    {
    }
}

/**  
    @param name  element tag name
 */
void WaveformTableXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        m_sub_row = -1;

        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";

        // prepare for the next main row
        WaveformTableSheet * wftSheet = (WaveformTableSheet*)_sheet;
        if (m_mode == 1) wftSheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        if(m_pin_string == NULL)
        {
            WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;

            // there is a difference between cell entry and undo/paste. cell entry can leave kruft
            wftSheet->SetMode(m_mode); // 0 or 1
            // b/c we set the mode to 0 or 1, SetCellText will first store a copy of the current
            // data and then it will call wft->CutRow which gets rid of the data that was there
            wftSheet->SetCellText(m_sheet_row, WFT_PINS_COL, "", m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);

            // turn back on cell entry mode
            wftSheet->SetMode(-1);
        }
        nextElement = "MainRow";
    }
    else if (m_element.compare("Alias") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("Tag") == 0)
    {
        nextElement = "SubRow";
    }
    else if (m_element.compare("IOFormat") == 0)
    {
        nextElement = "SubRow";
    }
    else if (m_element.compare("Section") == 0)
    {
        nextElement = "SubRow";
    }
    else if (m_element.compare("Format") == 0)
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compareNChar("Edge", 4) ==  0 )  
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compareNChar("Labl", 4) ==  0 )
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
        //m_sub_row++;
        nextElement = "MainRow";
    }

    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void WaveformTableXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *wbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) wbuff[nn] = '\0';
  strncpy (wbuff, data, len); // capture the data


  removeWhiteSpace (wbuff); // remove what we dont need ...

  if (strlen (wbuff) == 0 ) 
  {
      delete [] wbuff;
     return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(wbuff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(wbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
        m_pin_string = SHStrDup(wbuff);

        // there is a difference between cell entry and undo/paste. cell entry can leave kruft
        wftSheet->SetMode(m_mode); // 0 or 1

        // b/c we set the mode to 0 or 1, SetCellText will first store a copy of the current
        // data and then it will call wft->CutRow which gets rid of the data that was there
        wftSheet->SetCellText(m_sheet_row, WFT_PINS_COL, wbuff, m_group_id, m_label);
        psetToolApp->SetWatchCursor(True);

        // turn back on cell entry mode
        wftSheet->SetMode(-1);

        // reset the entry cell incase SetCellText changes the row numbers
        wftSheet->ChangeEntryCell(m_sheet_row, WFT_PINS_COL);// reset to the currently active cell
    }    
    else if (m_element.compare("Section") == 0)
    {
        m_section = (WS_Component) atoi(wbuff);
    }
    else if (m_element.compare("Alias") == 0)
    {
        if (m_main_row >= 0 && _sheet)
        {
            WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
            wftSheet->SetAlias(m_main_row, wbuff);
        }
    }
    else if (m_element.compare("Tag") == 0)
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the tag on the row.
        WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
        if (m_main_row >= 0 && m_pin_string != NULL && *m_pin_string != '\0') 
        {
            wftSheet->SetTag(m_main_row, m_sub_row, wbuff);
        }
    }
    else if (m_element.compare("IOFormat") == 0)
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the Direction on the row.
        WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
        if (m_main_row >= 0 && m_pin_string != NULL && *m_pin_string != '\0') 
        {
            wftSheet->SetDirection(m_main_row, m_sub_row, wbuff);
        }
    }
    else if (m_element.compare("Format") == 0)
    {
        if (m_main_row >= 0)
        {
            WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
            wftSheet->SetFormat(m_main_row, m_sub_row, m_section, wbuff);
        }
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Index" ) ==  0 )
    {
        m_sub_row = atoi(wbuff); // directly set sub_row
    }
    else if ( m_element.compareNChar("Edge", 4)  ==  0 || m_element.compareNChar("Labl", 4)  ==  0)
    {
        bool bEdge = (m_element.compareNChar("Edge", 4)  ==  0);

        EV_String id_string = m_element;
        id_string.removeHead(4);
        int edge = atoi(id_string.getSafeString());

        // No matter how much you'd like to, we just can't use the spreadsheet's setcelltext
        // as the cells may not be visible. There is no specific undo record for these entries.
        // it is inferred from the SetCellText above.
        if (m_main_row >= 0)
        {
            WaveformTableSheet* wftSheet = (WaveformTableSheet*)_sheet;
            wftSheet->SetField(m_main_row, m_sub_row,
                               bEdge ? UNO_WaveformRow::WS_TIMING_EDGE : UNO_WaveformRow::WS_TIMING_LABEL,
                               m_section, edge, wbuff);
        }
    }

    delete [] wbuff;
    wbuff = NULL;
}

//******************************************************************************
//
//     WFTAliasSelectorDlg
//
//******************************************************************************
// sbadalya 152491 03-25-2014
#define INPUT_DIR_STR   " In         "
#define OUTPUT_DIR_STR  " Out      "
#define SEL_MIN_HEIGHT  150

static void SelectListAllItems(Widget list_w, Boolean notify = True)
{
    if (list_w == NULL) { return; }

    // change for correct selection
    XtVaSetValues(list_w, XmNselectionPolicy, XmMULTIPLE_SELECT, NULL);

    int n_cnt;
    XtVaGetValues (list_w, XmNitemCount, &n_cnt, NULL);
    for (int pos = 0; pos < n_cnt; pos++)
    {
        XmListSelectPos(list_w, pos, notify);
    }

    // restore selection policy
    XtVaSetValues(list_w, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);
}

void WFTAliasSelectorDlg::ResizeHandler(Widget, XtPointer client, XEvent *event)
{
    WFTAliasSelectorDlg *pSelector = (WFTAliasSelectorDlg *) client;
    if (pSelector == NULL || pSelector->form == NULL) { return; }

    switch( event->type )
    {
        case ConfigureNotify:
            {
                Dimension height = 0;
                XtVaGetValues(pSelector->form, XmNheight, &height, NULL);

                height = ((event->xconfigure.height - SEL_MIN_HEIGHT) > 0) ? event->xconfigure.height - SEL_MIN_HEIGHT : height;
                XtVaSetValues(pSelector->form, XmNheight, height, NULL);
            }
            break;
        default:
            break;
    }
}

void WFTAliasSelectorDlg::GroupSelCallback(Widget, XtPointer client, XtPointer call)
{
    WFTAliasSelectorDlg *pSelector = (WFTAliasSelectorDlg *) client;
    if (pSelector == NULL) { return; }

    char *choice = NULL;
    XmListCallbackStruct *acs=(XmListCallbackStruct*)call;

    if ( XmStringGetLtoR(acs->item, XmSTRING_DEFAULT_CHARSET, &choice) )
    {
        if (choice)
        {
            pSelector->ToggleGroup(choice, XmListPosSelected(pSelector->groupList, acs->item_position));
            XtFree ( (char*)choice );
        }
    }
}

void WFTAliasSelectorDlg::DirSelCallback(Widget, XtPointer client, XtPointer call)
{
    WFTAliasSelectorDlg *pSelector = (WFTAliasSelectorDlg *) client;

    if (pSelector)
    {
        pSelector->ToggleDirection();
    }
}

WFTAliasSelectorDlg::WFTAliasSelectorDlg(WaveformTableSheet *sheet,
                                         Widget parent, XtCallbackProc usercallback) :
    parentSheet(sheet), aliasMap(NULL)
{
    CreateDialog(parent);
    XtUnmanageChild(GetChild(XmDIALOG_HELP_BUTTON));
    XtManageChild(GetChild(XmDIALOG_APPLY_BUTTON));
    XtAddCallback(selectionBox, XmNokCallback, usercallback, XtPointer(parentSheet));
    XtAddCallback(selectionBox, XmNcancelCallback, usercallback, XtPointer(parentSheet));
    XtAddCallback(selectionBox, XmNapplyCallback, usercallback, XtPointer(parentSheet));
}

void WFTAliasSelectorDlg::Show(const char *initStr)
{
    UpdateLists();
    InitSelections(initStr);

    if (selectionBox)
    {
        // Enable/Disable OK & Apply buttons
        XtSetSensitive( XmSelectionBoxGetChild(selectionBox, XmDIALOG_OK_BUTTON), !!aliasMap);
        XtSetSensitive( XmSelectionBoxGetChild(selectionBox, XmDIALOG_APPLY_BUTTON), !!aliasMap);

        XtManageChild(selectionBox);
    }
}

void WFTAliasSelectorDlg::Hide()
{
    if(selectionBox)
    {
        XtUnmanageChild(selectionBox);
    }
}

Boolean WFTAliasSelectorDlg::IsManaged()
{
    return selectionBox && XtIsManaged(selectionBox);
}

void WFTAliasSelectorDlg::Disable(Boolean enable)
{
    if(selectionBox)
    {
       Widget wid = GetChild( XmDIALOG_APPLY_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }

       wid = GetChild( XmDIALOG_OK_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }
    }
}

Widget WFTAliasSelectorDlg::GetChild( unsigned char which )
{
    return selectionBox ? XmSelectionBoxGetChild(selectionBox, which) : None;
}

void WFTAliasSelectorDlg::CreateDialog(Widget parent)
{
    int ac;
    Arg args[52];
    XmString xmstr[5];
    int topOffset = 10;

    ac = 0;
    XtSetArg(args[ac], XmNtitle, "Alias Selector"); ac++;
    // Set min width/height
    XtSetArg(args[ac], XmNminWidth, 350); ac++;
    XtSetArg(args[ac], XmNbaseWidth, 0); ac++;
    XtSetArg(args[ac], XmNminHeight, 300); ac++;
    XtSetArg(args[ac], XmNbaseHeight, 0); ac++;
    Widget selectorShell = XtCreatePopupShell("selectorShell",
                                              xmDialogShellWidgetClass,
                                              parent,
                                              args,
                                              ac);

    ac = 0;
    XtSetArg(args[ac], XmNselectionLabelString, (xmstr[0]=XmStringCreateLtoR(
       (char *)("Alias Selection:"), XmSTRING_DEFAULT_CHARSET))); ac++;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE ); ac++;
    XtSetArg(args[ac], XmNchildPlacement, XmPLACE_TOP); ac++;
    selectionBox = XmCreateSelectionBox(selectorShell,
                                        (String) "selectionBox",
                                        args, 
                                        ac);
    XmStringFree( xmstr[0] );

    XtAddEventHandler ( selectionBox, StructureNotifyMask, False,
                        (XtEventHandler)WFTAliasSelectorDlg::ResizeHandler, (XtPointer) this );

    ac = 0;
    form = XmCreateForm(selectionBox, (String) "form", args, ac);
    XtManageChild(form);

    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    label = XmCreateLabel( form, (String) "label", args, ac );
    XtManageChild(label);

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNtopWidget, label ); ac++;
    XtSetArg(args[ac], XmNtopOffset, topOffset); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    XtSetArg(args[ac], XmNlabelString, (xmstr[0] = XmStringCreateLtoR(
       (char *)("Alias Groups"), XmSTRING_DEFAULT_CHARSET))); ac++;
    Widget groupLabel = XmCreateLabel(form, (String) "groupLabel", args, ac);
    XtManageChild(groupLabel);
    XmStringFree( xmstr[0] );

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNtopWidget, label ); ac++;
    XtSetArg(args[ac], XmNtopOffset, topOffset); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNleftPosition, 50); ac++;
    XtSetArg(args[ac], XmNlabelString, (xmstr[0] = XmStringCreateLtoR(
       (char *)(" Dir"), XmSTRING_DEFAULT_CHARSET))); ac++;
    Widget dirLabel = XmCreateLabel(form, (String) "dirLabel", args, ac);
    XtManageChild(dirLabel);
    XmStringFree( xmstr[0] );

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNtopWidget, label ); ac++;
    XtSetArg(args[ac], XmNtopOffset, topOffset); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNleftWidget, dirLabel ); ac++;
    XtSetArg(args[ac], XmNleftOffset, 30 ); ac++;
    XtSetArg(args[ac], XmNlabelString, (xmstr[0] = XmStringCreateLtoR(
       (char *)("Aliases"), XmSTRING_DEFAULT_CHARSET))); ac++;
    Widget aliasesLabel = XmCreateLabel(form, (String) "aliasesLabel", args, ac);
    XtManageChild(aliasesLabel);
    XmStringFree( xmstr[0] );

    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNtopWidget, groupLabel ); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNrightPosition, 48); ac++;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNselectionPolicy, XmBROWSE_SELECT); ac++;
    XtSetArg(args[ac], XmNlistSizePolicy, XmCONSTANT); ac++;
    groupList = XmCreateScrolledList(form, (String)"groupList", args, ac);
    XtManageChild(groupList);

    XtAddCallback(groupList, XmNbrowseSelectionCallback, WFTAliasSelectorDlg::GroupSelCallback, (XtPointer)this);

    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNleftPosition, 50); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg(args[ac], XmNtopWidget, aliasesLabel ); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNselectionPolicy, XmEXTENDED_SELECT); ac++;
    XtSetArg(args[ac], XmNlistSizePolicy, XmCONSTANT); ac++;
    dirList = XmCreateScrolledList(form, (String)"dirList", args, ac);
    XtManageChild(dirList);

    XtAddCallback(dirList, XmNextendedSelectionCallback, WFTAliasSelectorDlg::DirSelCallback, (XtPointer)this);
    XtAddCallback(dirList, XmNmultipleSelectionCallback, WFTAliasSelectorDlg::DirSelCallback, (XtPointer)this);
    XtAddCallback(dirList, XmNdefaultActionCallback, WFTAliasSelectorDlg::DirSelCallback, (XtPointer)this);
}

void WFTAliasSelectorDlg::UpdateLists()
{
    if(groupList) XmListDeleteAllItems(groupList);
    if(dirList) XmListDeleteAllItems(dirList);

    SetTextString("");

    XmString tmp;
    std::string str;

    SharedMemory::lock shmLock;

    // sbadalya 151584 01-31-2014
    if (aliasMap)
    {
        str = "AliasMap: ";
        str += aliasMap->GetName() ? aliasMap->GetName() : "";
    }
    else if (multipleAliasMaps)
    {
        str = "Ambiguous AliasMap selection";
    }
    else
    {
        str = "Missing AliasMap selection";
    }

    tmp = XmStringCreateLocalized ((char*)str.c_str());
    XtVaSetValues(label, XmNlabelString, tmp, NULL);
    XmStringFree (tmp);

    if (aliasMap == NULL) { return; }

    int groupCount = aliasMap->GetNumberOfGroups();
    for(int groupIndex = 0; groupIndex < groupCount; groupIndex++)
    {
        const char *aliases = aliasMap->GetGroupAliases(groupIndex);
        if (aliases)
        {
            tmp = XmStringCreateLtoR((char *) aliases, XmSTRING_DEFAULT_CHARSET);
            XmListAddItem(groupList, tmp, 0);
            XmStringFree(tmp);
        }
    }
}

void WFTAliasSelectorDlg::ToggleGroup(const char *choice, Boolean isSelected)
{
    XmListDeleteAllItems(dirList);

    if (aliasMap == NULL) { return; }

    SetTextString("");

    if (isSelected == False) { return; }

    std::string inAliases, outAliases, allAliases;
    SplitByCommas(choice, inAliases, outAliases, allAliases);

    XmString tmp;

    if (!inAliases.empty())
    {
        inAliases = INPUT_DIR_STR + inAliases;
        tmp = XmStringCreateLtoR((char *) inAliases.c_str(), XmSTRING_DEFAULT_CHARSET);
        XmListAddItem(dirList, tmp, 0);
        XmStringFree(tmp);
    }

    if (!outAliases.empty())
    {
        outAliases = OUTPUT_DIR_STR + outAliases;
        tmp = XmStringCreateLtoR((char *) outAliases.c_str(), XmSTRING_DEFAULT_CHARSET);
        XmListAddItem(dirList, tmp, 0);
        XmStringFree(tmp);
    }

    SelectListAllItems(dirList);
}

void WFTAliasSelectorDlg::ToggleDirection()
{
    std::string str;

    // get the list of selected items. Then add to text box
    XmStringTable items = NULL;
    int itemCount = 0;
    char *selectedText;
    XtVaGetValues(dirList, XmNselectedItemCount, &itemCount, XmNselectedItems, &items, NULL);
    bool inDirSel = false, outDirSel = false;

    if(itemCount && items)
    {
        for(int index = 0; index < itemCount; index++)
        {
            if (XmStringGetLtoR ( items[index], XmSTRING_DEFAULT_CHARSET, &selectedText ) && selectedText )
            {
                if (strncmp(selectedText, INPUT_DIR_STR, 3) == 0) // inputs
                {
                    inDirSel = true;
                }
                else if (strncmp(selectedText, OUTPUT_DIR_STR, 3) == 0) // outputs
                {
                    outDirSel = true;
                }

                XtFree(selectedText);
            }
        }
    }

    // get group sel
    items = NULL;
    itemCount = 0;
    XtVaGetValues(groupList, XmNselectedItemCount, &itemCount, XmNselectedItems, &items, NULL);

    if(itemCount == 1 && items) // single selection for groups
    {
        if (XmStringGetLtoR ( items[0], XmSTRING_DEFAULT_CHARSET, &selectedText ) && selectedText )
        {
            if (inDirSel || outDirSel)
            {
                std::string inAliases, outAliases, allAliases;
                SplitByCommas(selectedText, inAliases, outAliases, allAliases);

                if (inDirSel && outDirSel) // both
                {
                    str += allAliases;
                }
                else if (inDirSel)
                {
                    str += inAliases;
                }
                else
                {
                    str += outAliases;
                }
            }

            XtFree(selectedText);
        }
    }

    SetTextString(str.c_str());
}

void WFTAliasSelectorDlg::SetTextString(const char *value)
{
    Widget textWidget = GetChild(XmDIALOG_TEXT);
    if (textWidget)
    {
        XmTextSetString(textWidget, (char *) value);
        XmTextSetInsertionPosition(textWidget, XmTextGetLastPosition(textWidget));
    }
}

std::string WFTAliasSelectorDlg::GetTextString()
{
    std::string retValue;

    Widget textWidget = GetChild(XmDIALOG_TEXT);
    if (textWidget)
    {
        char *value = XmTextGetString(textWidget);
        if (value)
        {
            retValue = value;
            XtFree(value);
        }
    }

    return retValue;
}

void WFTAliasSelectorDlg::InitSelections(const char *initStr)
{
    if (initStr == NULL || *initStr == '\0') { return; }

    XmStringTable items = NULL;
    int itemCount = 0;
    XtVaGetValues(groupList, XmNitemCount, &itemCount, XmNitems, &items,NULL);
    int pos = 0, index;
    XmString xms;
    std::string str;
    char *selectedText;

    // select group
    if(itemCount && items)
    {
        for(index = 0; index < itemCount; index++)
        {
            if (XmStringGetLtoR ( items[index], XmSTRING_DEFAULT_CHARSET, &selectedText ) && selectedText)
            {
                str = selectedText;
                XtFree(selectedText);

                if (str.find(*initStr) != std::string::npos)
                {
                    xms = XmStringCreateSimple ( (char *) str.c_str() );
                    pos = XmListItemPos (groupList, xms );
                    XmStringFree ( xms );
                    break;
                }
            } // XmStringGetLtoR
        } // for
    } // itemCount && items

    // select directions (aliases)
    if(pos > 0)
    {
        XmListSelectPos(groupList, pos, True);
        XmListDeselectAllItems(dirList);

        SetTextString("");

        std::string inAliases, outAliases, allAliases;
        SplitByCommas(str.c_str(), inAliases, outAliases, allAliases);

        // change for correct selection
        XtVaSetValues(dirList, XmNselectionPolicy, XmMULTIPLE_SELECT, NULL);

        if (strcmp(allAliases.c_str(), initStr) == 0) // both
        {
            SelectListAllItems(dirList);
        }
        else if (strcmp(inAliases.c_str(), initStr) == 0)
        {
            inAliases = INPUT_DIR_STR + inAliases;
            XmString xms = XmStringCreateSimple((String) inAliases.c_str());
            XmListSelectItem(dirList, xms, True);
            XmStringFree ( xms );
        }
        else if (strcmp(outAliases.c_str(), initStr) == 0)
        {
            outAliases = OUTPUT_DIR_STR + outAliases;
            XmString xms = XmStringCreateSimple((String) outAliases.c_str());
            XmListSelectItem(dirList, xms, True);
            XmStringFree ( xms );
        }

        // restore selection policy
        XtVaSetValues(dirList, XmNselectionPolicy, XmEXTENDED_SELECT, NULL);
    } // pos > 0
}

void WFTAliasSelectorDlg::SplitByCommas(const char *buf, std::string &inAliases,
                                        std::string &outAliases, std::string &allAliases)
{
    inAliases.clear();
    outAliases.clear();
    allAliases.clear();

    if (aliasMap == NULL || buf == NULL || *buf == '\0') { return; }

    int len = strlen(buf);

    SharedMemory::lock shmLock;
    for (int pos = 0; pos < len; pos++)
    {
        switch (aliasMap->GetAliasDirection(buf[pos]))
        {
            case UNAM_DIR_INPUT:
                {
                    if (!inAliases.empty()) inAliases += ", ";
                    inAliases += buf[pos];
                    if (!allAliases.empty()) allAliases += ", ";
                    allAliases += buf[pos];
                }
                break;
            case UNAM_DIR_OUTPUT:
            case UNAM_DIR_MASK:
                {
                    if (!outAliases.empty()) outAliases += ", ";
                    outAliases += buf[pos];
                    if (!allAliases.empty()) allAliases += ", ";
                    allAliases += buf[pos];
                }
                break;
            case UNAM_DIR_BOTH:
                {   
                    if (!inAliases.empty()) inAliases += ", ";
                    inAliases += buf[pos];
                    if (!outAliases.empty()) outAliases += ", ";
                    outAliases += buf[pos];
                    if (!allAliases.empty()) allAliases += ", ";
                    allAliases += buf[pos];
                }
                break;
            default:
                break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
///         Waveform Row Inheritance
////////////////////////////////////////////////////////////////////////////////
UNO_WaveformTable *getWaveformTableObject(const char *pWFT)
{
    if(pWFT && *pWFT)
    {
        SharedMemory::lock shmLock;
        return (UNO_WaveformTable *) TR_FindSymbol(pWFT, EV_UWAVEFORM_TABLE);
    }

    return NULL;
}
//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceRowsSheet ///////////////////////////
//////////////////////////////////////////////////////////////////////////
const int WFR_INHERITANCE_R_NUM_COL = 3; // right spreadsheet (WaveformTable Rows list)
const int WFR_INHERITANCE_R_MIN_WIDTH = 111;

const char WFR_INHERITANCE_R_TAG_COL = 0;
const char WFR_INHERITANCE_R_PINS_COL = WFR_INHERITANCE_R_TAG_COL + 1;
const char WFR_INHERITANCE_R_ALIAS_COL = WFR_INHERITANCE_R_PINS_COL + 1;

const int WFR_INHERITANCE_L_NUM_COL = 1; // left spreadsheet (WaveformTables list)
const int WFR_INHERITANCE_L_MIN_WIDTH = 160;

const int WFR_INHERITANCE_R_MENU = 0;

const Pixel WFR_HEADER_BG_COLOR = 0xD9D6D2;

WFRInheritanceRowsSheet::WFRInheritanceRowsSheet(WFRInheritanceDlg *parent, Widget sheet, Widget HSB, Widget VSB)
: m_adapter(NULL), m_parentDlog(parent), m_popup_menu(NULL)
{
    m_adapter = new WFRInheritanceAdapter();

    Dimension width = 0;
    // determine the size of the sheet. That will be our initial column size
    // if this is too big or we have more than one column, then we'll update it
    // later when we know more. Of course, this measurement is in pixels.
    XtVaGetValues( sheet, XmNwidth, &width, NULL );
    SetDimensions(1, WFR_INHERITANCE_R_NUM_COL);
  
    SetRowHeading( SH_NO_HEADING );

    ScrollHorizontally(0);
    SetColHeading( SH_NO_HEADING );
    SetColMinWidth(WFR_INHERITANCE_R_MIN_WIDTH, True);

    // first associate the spreadsheet interface (this object) 
    // with the sheet widget
    XtVaSetValues( sheet, spreadsheetNinterface, this,  NULL );

    // associate the UI widgets with our column editor
   // XtSetValues( sheet, args, ac);

    XtVaSetValues( sheet,  
                   spreadsheetNhScrollBar, HSB,
                   spreadsheetNvScrollBar, VSB,
                   spreadsheetNheadingFont, gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNboldHeadingFont, gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNselectColor, gcm->get_color (GCM_BLACK),
                   NULL);

    SetScrollRow(1);

    m_popup_menu = create_popup_menu();

    // add M2 mouse wheel support
    xmAddMouseEventHandler( sheet );
}

WFRInheritanceRowsSheet::~WFRInheritanceRowsSheet()
{
    if(m_adapter)
    {
        delete m_adapter;
        m_adapter = NULL;
    }

    if(m_popup_menu)
    {
        delete m_popup_menu;
        m_popup_menu = NULL;
    }
}

void WFRInheritanceRowsSheet::SelectionChange()
{
    if (m_adapter)
    {
        int fromRow = -1, fromCol = -1, toRow = -1, toCol = -1;
        bool bHasSelection = SelectedCells(fromRow, fromCol, toRow, toCol);

        for (int rr = 1; rr < NRows(); rr++) // skip header
        {
            for (int cc = 0; cc <NCols(); cc++)
            {
                CacheCell * cell = m_adapter->GetCell(rr, cc);
                if (cell)
                {
                    SHStyleData * cell_style = (SHStyleData *) cell->FetchCellStyle();
                    if( cell_style )
                    {
                        Pixel newColor = gcm->get_color( ( bHasSelection && rr >= fromRow && rr <= toRow ) ?
                                                         GCM_WHITE : GCM_BLACK );
                        cell_style->changeForeground ( newColor );
                    }
                }
            }
        }

        RedrawAll();
    }
}

evm_multimenu * WFRInheritanceRowsSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 1 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( WFR_INHERITANCE_R_MENU, "wftClockMenu", (XtCallbackProc)WFRInheritanceRowsSheet::do_Rows_menu);

    menu_control->add_menu_entry( WFR_INHERITANCE_R_MENU, XmPUSHBUTTON, True, False, -1, 0, "Select All" );
    menu_control->add_menu_entry( WFR_INHERITANCE_R_MENU, XmPUSHBUTTON, True, False, -1, 0, "Clear All" );
    menu_control->add_menu_entry( WFR_INHERITANCE_R_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFR_INHERITANCE_R_MENU, XmPUSHBUTTON, True, False, -1, 0, "Show All" );

    return menu_control;
}

void WFRInheritanceRowsSheet::do_Rows_menu(Widget w, XtPointer client_data, XtPointer)
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WFRInheritanceRowsSheet *page = ( WFRInheritanceRowsSheet *)evm_get_info_pointer ( w );

    if(page == NULL) { return; }

    switch(item_no)
    {
        case 0: // Select All
            page->SelectAll();
            break;

        case 1: // Clear All
            page->Unselect();
            break;

        case 3: // Show All
            page->Unhide();
            break;
    }
}

const char * WFRInheritanceRowsSheet::getCellText(int ss_row, int ss_col)
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(ev_ShowValue));
    }
    return(NULL);
}

void WFRInheritanceRowsSheet::zapCache()
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }

    m_vRowsRealIndex.clear();
    Unselect();
}

void WFRInheritanceRowsSheet::SelectAll()
{
    SelectRows(1, GetNumOfDisplayRows());
}

const char * WFRInheritanceRowsSheet::getColumnHeading(int ss_col)
{
    switch(ss_col)
    {
        case WFR_INHERITANCE_R_TAG_COL:
            return "Tag";
        case WFR_INHERITANCE_R_PINS_COL:
            return "Pins";
        case WFR_INHERITANCE_R_ALIAS_COL:
            return "Alias";

        default:
            break;
    }

    return NULL;
}

void WFRInheritanceRowsSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetColMinWidth(WFR_INHERITANCE_R_MIN_WIDTH, True, 0, INT_MAX, True, True);
    RedrawAll();
}

Boolean WFRInheritanceRowsSheet::redimension()
{
    Boolean was_redimensioned = False;

    int num_obj = GetNumOfDisplayRows();
    int num_ss = NRows();

    if( num_obj > num_ss )
    {
        // we must grow by adding rows at the end
        int nInsertedRows = num_obj - num_ss;
        InsertRows(nInsertedRows, num_ss, False, 0, NULL, True);
        was_redimensioned = True;
    }
    else if( num_obj < num_ss )
    {
        // we must shrink 
        int nDeletedRows = num_ss - num_obj;

        // be sure to leave at LEAST 1 row:
        nDeletedRows -= (num_obj == 0)?1:0;

        if( nDeletedRows > 0 )
        {
            DeleteRows(nDeletedRows, 0, False, 0, NULL, True);
            was_redimensioned = True;
        }
    }
    // otherwise, there is no need to adjust the spreadsheet
    num_obj = GetNumOfDisplayCols();
    num_ss = NCols();

    if( num_obj > num_ss )
    {
        // we must grow by adding cols at the end
        int nInsertedCols = num_obj - num_ss;
        InsertCols(nInsertedCols, num_ss, False, 0, NULL, True);
        was_redimensioned = True;
    }
    else if( num_obj < num_ss )
    {
        // we must shrink
        int nDeletedCols = num_ss - num_obj;

        // be sure to leave at LEAST 1 col:
        nDeletedCols -= (num_obj == 0)?1:0;

        if( nDeletedCols > 0 )
        {
            DeleteCols(nDeletedCols, 0, False, 0, NULL, True);
            was_redimensioned = True;
        }
    }
    SetColMinWidth(WFR_INHERITANCE_R_MIN_WIDTH, True);

    return was_redimensioned;
}

void WFRInheritanceRowsSheet::makeAllCells()
{
    fillRowsArray();

    int num_rows = GetNumOfDisplayRows();
    int num_cols = GetNumOfDisplayCols();

    for(int row = 0; row < num_rows; row++)
    {
        for(int col = 0; col < num_cols; col++)
        {
            makeCell(row, col);
        }
    }

    redimension();
}

void WFRInheritanceRowsSheet::fillRowsArray()
{
    int index;
    m_vRowsRealIndex.clear();

    if(m_parentDlog && !m_selected_wft_name.empty())
    {
        UNO_WaveformTable *pActiveWFT = getWaveformTableObject(m_parentDlog->GetActiveWFTName());
        if(pActiveWFT)
        {
            SharedMemory::lock shmLock;
            pActiveWFT->GetInheritableRows(m_selected_wft_name.c_str(), m_vRowsRealIndex);
        }
    }
}

void WFRInheritanceRowsSheet::makeCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) { return; }

    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
                    
    int max_rows = GetNumOfDisplayRows();
    int max_cols = GetNumOfDisplayCols();

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    if(ss_row == 0)
    {
        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT | SH_NO_TEXT_EDIT));

        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = WFR_HEADER_BG_COLOR; //gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    }
    else if(ss_row < max_rows && ss_col < max_cols)
    {
        UNO_WaveformTable *pSelectedWFT = getWaveformTableObject(m_selected_wft_name.c_str());
        int objRow = ss_row - 1;
        const char *name = NULL;

        SharedMemory::lock shmLock;

        if(pSelectedWFT && objRow < m_vRowsRealIndex.size() && m_vRowsRealIndex[objRow] < pSelectedWFT->GetNumMainRows())
        {
            WS_DataFields field = UNO_WaveformRow::WS_LAST_FIELD;

            if(ss_col == WFR_INHERITANCE_R_TAG_COL)
            {
                field = UNO_WaveformRow::WS_ROW_NAME;
            }
            else if(ss_col == WFR_INHERITANCE_R_PINS_COL)
            {
                field = UNO_WaveformRow::WS_PINS;
            }
            else if(ss_col == WFR_INHERITANCE_R_ALIAS_COL)
            {
                field = UNO_WaveformRow::WS_ALIAS;
            }

            if(field != UNO_WaveformRow::WS_LAST_FIELD)
            {
                name = pSelectedWFT->GetRowCell(field, m_vRowsRealIndex[objRow]);
            }
        }

        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT | SH_ROW_HEADING_BEHAVIOR));
        spare_1 |= PS_IS_READ_ONLY;
    }

    builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_LEFT_JUSTIFY));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

int WFRInheritanceRowsSheet::GetNumOfObjectRows()
{
    return m_vRowsRealIndex.size();
}

int WFRInheritanceRowsSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows() + 1;
}

int WFRInheritanceRowsSheet::GetNumOfObjectCols()
{
    return WFR_INHERITANCE_R_NUM_COL;
}

int WFRInheritanceRowsSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

void WFRInheritanceRowsSheet::GetSelRealRowsList(std::vector<int> &rowList)
{
    rowList.clear();

    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        fromRow--; toRow--; // exclude header
        for(int index = fromRow; index <= toRow; index++)
        {
            if(index < m_vRowsRealIndex.size()) rowList.push_back(m_vRowsRealIndex[index]);
        }
    }
}

void WFRInheritanceRowsSheet::EntryCellChange(int row, int col)
{
    int fromRow, fromCol, toRow, toCol;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        SelectRows(fromRow, toRow);
    }
    else if(EntryCell(fromRow, fromCol))
    {
        SelectRows(fromRow, fromRow);
    }
}

Boolean WFRInheritanceRowsSheet::CanEntryCellChange(int row, int col)
{
    return row > 0;
}

void WFRInheritanceRowsSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if(mouse_row >= 0 && mouse_col >= 0 && mouse_row < NRows() && mouse_col < NCols())
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {          
            // There is a selection, is our point in the selection?
            if ( (mouse_row < fromRow) || (mouse_row > toRow) 
                 || (mouse_col < fromCol) || (mouse_col > toCol) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;              
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;

                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }
        else
        {
            // EntryCell(fromRow, fromCol); already done in the else if above
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;              
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }

        if(GetNumOfObjectRows()) 
        {
            menu_to_use = WFR_INHERITANCE_R_MENU;

            if (m_popup_menu)
            {
                // setup
                m_popup_menu->disable_menu_entry(menu_to_use, 0); // Select All
                m_popup_menu->disable_menu_entry(menu_to_use, 1); // Clear All

                int fromRow, toRow, fromCol, toCol;
                if (SelectedCells(fromRow, fromCol, toRow, toCol))
                {
                    toRow++;

                    if ((toRow - fromRow) < GetNumOfObjectRows())
                    {
                        m_popup_menu->enable_menu_entry(menu_to_use, 0); // Select All
                    }

                    m_popup_menu->enable_menu_entry(menu_to_use, 1); // Clear All
                }
            }
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

void WFRInheritanceRowsSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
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

char * WFRInheritanceRowsSheet::FetchCellText(int ss_row, int ss_col, Boolean, Boolean)
{
    return SHStrDup(getCellText(ss_row, ss_col));
}

void WFRInheritanceRowsSheet::Refresh(const char *selected_wft_name)
{
    m_selected_wft_name = selected_wft_name ? selected_wft_name : "";

    zapCache();
    makeAllCells();
    RedrawAll();
}

//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceTablesSheet /////////////////////////
//////////////////////////////////////////////////////////////////////////
WFRInheritanceTablesSheet::WFRInheritanceTablesSheet(WFRInheritanceDlg *parent, Widget sheet, Widget HSB, Widget VSB)
: m_adapter(NULL), m_parentDlog(parent)
{
    m_adapter = new WFRInheritanceAdapter();

    Dimension width = 0;
    // determine the size of the sheet. That will be our initial column size
    // if this is too big or we have more than one column, then we'll update it
    // later when we know more. Of course, this measurement is in pixels.
    XtVaGetValues( sheet, XmNwidth, &width, NULL );
    SetDimensions(1, WFR_INHERITANCE_L_NUM_COL);
  
    SetRowHeading( SH_NO_HEADING );

    ScrollHorizontally(0);
    SetColHeading( SH_NO_HEADING );
    SetColMinWidth(WFR_INHERITANCE_L_MIN_WIDTH, True);

    // first associate the spreadsheet interface (this object) 
    // with the sheet widget
    XtVaSetValues( sheet, spreadsheetNinterface, this,  NULL );

    // associate the UI widgets with our column editor
   // XtSetValues( sheet, args, ac);

    XtVaSetValues( sheet,  
                   spreadsheetNhScrollBar, HSB,
                   spreadsheetNvScrollBar, VSB,
                   spreadsheetNheadingFont, gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNboldHeadingFont, gcm->get_font (GCM_CELL_FONT),
                   //spreadsheetNselectColor, gcm->get_color (GCM_BLACK),
                   NULL);

    SetScrollRow(1);

    // add M2 mouse wheel support
    xmAddMouseEventHandler( sheet );
}

WFRInheritanceTablesSheet::~WFRInheritanceTablesSheet()
{
    if(m_adapter)
    {
        delete m_adapter;
        m_adapter = NULL;
    }
}

void WFRInheritanceTablesSheet::makeCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) { return; }

    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
                    
    int max_rows = GetNumOfDisplayRows();
    int max_cols = GetNumOfDisplayCols();

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
    builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_LEFT_JUSTIFY));

    // only 1 col => Waveform Tables
    if(ss_col == 0)
    {
        std::string name = "";

        if(ss_row == 0)
        {
            name = WAVEFORM_TABLE_TITLE_INHERIT;

            Pixel newColor = WFR_HEADER_BG_COLOR; //gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        }
        else if(ss_row < max_rows)
        {
            int objRow = m_adapter->SSRowToObj(ss_row);

            if(objRow >= 0 && objRow < m_vTables.size())
            {
                name = m_vTables[objRow].c_str();
            }

            int row, col;
            bool bSelected = ( EntryCell(row, col) && row == ss_row && col == ss_col );
            Pixel black_color = gcm->get_color(GCM_BLACK), white_color = gcm->get_color(GCM_WHITE);

            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(bSelected ? black_color : white_color));
            builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(bSelected ? white_color : black_color));
        }

        spare_1 |= PS_IS_READ_ONLY;

        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name.c_str())));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name.c_str())));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT | SH_NO_TEXT_EDIT));
    } // ss_col == 0

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

const char * WFRInheritanceTablesSheet::getCellText(int ss_row, int ss_col)
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(ev_ShowValue));
    }
    return(NULL);
}

void WFRInheritanceTablesSheet::zapCache(bool bList)
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }

    if(bList)
    {
        m_vTables.clear();
    }
}

void WFRInheritanceTablesSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetColMinWidth(WFR_INHERITANCE_L_MIN_WIDTH, True, 0, INT_MAX, True, True);
    RedrawAll();
}

Boolean WFRInheritanceTablesSheet::redimension()
{
    Boolean was_redimensioned = False;

    int num_obj = GetNumOfDisplayRows();
    int num_ss = NRows();

    if( num_obj > num_ss )
    {
        // we must grow by adding rows at the end
        int nInsertedRows = num_obj - num_ss;
        InsertRows(nInsertedRows, num_ss, False, 0, NULL, True);
        was_redimensioned = True;
    }
    else if( num_obj < num_ss )
    {
        // we must shrink 
        int nDeletedRows = num_ss - num_obj;

        // be sure to leave at LEAST 1 row:
        nDeletedRows -= (num_obj == 0)?1:0;

        if( nDeletedRows > 0 )
        {
            DeleteRows(nDeletedRows, 0, False, 0, NULL, True);
            was_redimensioned = True;
        }
    }
    // otherwise, there is no need to adjust the spreadsheet
    num_obj = GetNumOfDisplayCols();
    num_ss = NCols();

    if( num_obj > num_ss )
    {
        // we must grow by adding cols at the end
        int nInsertedCols = num_obj - num_ss;
        InsertCols(nInsertedCols, num_ss, False, 0, NULL, True);
        was_redimensioned = True;
    }
    else if( num_obj < num_ss )
    {
        // we must shrink
        int nDeletedCols = num_ss - num_obj;

        // be sure to leave at LEAST 1 col:
        nDeletedCols -= (num_obj == 0)?1:0;

        if( nDeletedCols > 0 )
        {
            DeleteCols(nDeletedCols, 0, False, 0, NULL, True);
            was_redimensioned = True;
        }
    }
    SetColMinWidth(WFR_INHERITANCE_L_MIN_WIDTH, True);

    return was_redimensioned;
}

void WFRInheritanceTablesSheet::makeAllCells()
{
    fillWFTsArray();

    int num_rows = GetNumOfDisplayRows();
    int num_cols = GetNumOfDisplayCols();

    for(int row = 0; row < num_rows; row++)
    {
        for(int col = 0; col < num_cols; col++)
        {
            makeCell(row, col);
        }
    }

    redimension();
}

void WFRInheritanceTablesSheet::fillWFTsArray()
{
    m_vTables.clear();

    SharedMemory::lock shmLock;
    int num = TR_GetNumOfNames ( EV_UWAVEFORM_TABLE );
    if(num > 0)
    {
        char_list_xt * Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
        TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, EV_UWAVEFORM_TABLE );

        Items->sort_list();

        XmStringTable wftList = Items->create_string_table();
        int list_length = Items->list_length();
        if(wftList && list_length)
        {
            for(int index = 0; index < list_length; index++)
            {
                char *name = NULL;
                if(XmStringGetLtoR(wftList[index], XmSTRING_DEFAULT_CHARSET, &name))
                {
                    if(name && *name)
                    {
                        UNO_WaveformTable * wft = nullptr;
                        {
                            SharedMemory::lock shmLock;
                            wft = (UNO_WaveformTable *)TR_FindSymbol( name, EV_UWAVEFORM_TABLE);
                            if (wft && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(wft))
                                wft = nullptr;
                        }
                        // if object is set to private, don't push back name into vector
                        if (wft != nullptr)
                            m_vTables.push_back(name);
                    }

                    XtFree(name);
                }
            }
        }

        delete Items;
    }

    // remove active wft from the list
    const char *pActiveWftName = ( m_parentDlog ? m_parentDlog->GetActiveWFTName() : NULL );
    if(pActiveWftName && *pActiveWftName)
    {
        std::string rem_str(pActiveWftName);
        m_vTables.erase( std::remove( m_vTables.begin(), m_vTables.end(), rem_str ), m_vTables.end() );
    }
}

int WFRInheritanceTablesSheet::GetNumOfObjectRows()
{
    return m_vTables.size();
}

int WFRInheritanceTablesSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows() + 1;
}

int WFRInheritanceTablesSheet::GetNumOfObjectCols()
{
    return WFR_INHERITANCE_L_NUM_COL;
}

int WFRInheritanceTablesSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

Boolean WFRInheritanceTablesSheet::CanEntryCellChange(int row, int col)
{
    return row > 0 && row <= m_vTables.size();
}

void WFRInheritanceTablesSheet::EntryCellChange(int row, int col)
{
    if(m_parentDlog)
    {
        WFRInheritanceRowsSheet *pRowsSheet = m_parentDlog->getRowsSheet();
        if(pRowsSheet)
        {
            pRowsSheet->Refresh(GetCellText(row, col));
        }
    }

    zapCache(false);
    RedrawAll();
}

void WFRInheritanceTablesSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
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

char * WFRInheritanceTablesSheet::FetchCellText(int ss_row, int ss_col, Boolean, Boolean)
{
    return SHStrDup(getCellText(ss_row, ss_col));
}

void WFRInheritanceTablesSheet::Refresh()
{
    zapCache();
    makeAllCells();
    RedrawAll();

    int row, col;

    // select first wft in list by default
    if(!EntryCell(row, col) && m_vTables.size())
    {
        ChangeEntryCell(1, 0);
    }

    if(m_parentDlog)
    {
        WFRInheritanceRowsSheet *pRowsSheet = m_parentDlog->getRowsSheet();
        if(pRowsSheet)
            pRowsSheet->Refresh(EntryCell(row, col) ? (GetCellText(row, col) != WAVEFORM_TABLE_TITLE_INHERIT ? GetCellText(row, col) : "") : "");
    }
}

//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceDlg /////////////////////////////////
//////////////////////////////////////////////////////////////////////////
void WFRInheritanceDlg::finalize_dlog(Widget workArea)
{
    Cardinal ac = 0;
    Arg      args[256];
    Boolean  argok = False;

    // WaveformTables Spreadsheet
    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
    XtSetArg(args[ac], XmNx, 20); ac++;
    XtSetArg(args[ac], XmNy, 10); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomOffset, 10); ac++;
    XtSetArg(args[ac], XmNrightPosition, 35); ac++;
    XtSetArg(args[ac], XmNleftOffset, 20); ac++;
    XtSetArg(args[ac], XmNtopOffset, 10); ac++;


    Widget wfrInheritanceTbsScrolledWindow = XmCreateScrolledWindow(wfRowInheritWorkArea, (String)"wfrInheritanceTbsScrolledWindow",args, ac);
    XtManageChild(wfrInheritanceTbsScrolledWindow);
    
    ac = 0;
    Widget wfrInheritanceTbsVSB = XmCreateScrollBar(wfrInheritanceTbsScrolledWindow,(String)"wfrInheritanceTbsVSB",args, ac);
    XtManageChild(wfrInheritanceTbsVSB);
    
    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    Widget wfrInheritanceTbsHSB = XmCreateScrollBar(wfrInheritanceTbsScrolledWindow,(String)"wfrInheritanceTbsHSB",args, ac);
    XtManageChild(wfrInheritanceTbsHSB);
    
    ac = 0;
    Widget wfrInheritanceTbsSpreadsheet = XtCreateManagedWidget("wfrInheritanceTbsSpreadsheet",spreadsheetWidgetClass,
                                                                 wfrInheritanceTbsScrolledWindow, args, ac);
        
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, wfrInheritanceTbsSpreadsheet); ac++;
    XtSetArg(args[ac], XmNverticalScrollBar, wfrInheritanceTbsVSB); ac++;
    XtSetArg(args[ac], XmNhorizontalScrollBar, wfrInheritanceTbsHSB); ac++;
    XtSetValues(wfrInheritanceTbsScrolledWindow, args, ac);

    m_TablesSheet = new WFRInheritanceTablesSheet(this, wfrInheritanceTbsSpreadsheet, wfrInheritanceTbsHSB, wfrInheritanceTbsVSB);

    // WaveformTable Rows Spreadsheet
    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
    XtSetArg(args[ac], XmNx, 252); ac++;
    XtSetArg(args[ac], XmNy, 10); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomOffset, 10); ac++;
    //XtSetArg(args[ac], XmNleftOffset, 40); ac++;
    XtSetArg(args[ac], XmNrightOffset, 20); ac++;
    XtSetArg(args[ac], XmNtopOffset, 10); ac++;
    XtSetArg(args[ac], XmNleftWidget, wfrInheritanceTbsScrolledWindow); ac++;

    Widget wfrInheritanceRowsScrolledWindow = XmCreateScrolledWindow(wfRowInheritWorkArea, (String)"wfrInheritanceRowsScrolledWindow",args, ac);
    XtManageChild(wfrInheritanceRowsScrolledWindow);
    
    ac = 0;
    Widget wfrInheritanceRowsVSB = XmCreateScrollBar(wfrInheritanceRowsScrolledWindow,(String)"wfrInheritanceRowsVSB",args, ac);
    XtManageChild(wfrInheritanceRowsVSB);
    
    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    Widget wfrInheritanceRowsHSB = XmCreateScrollBar(wfrInheritanceRowsScrolledWindow,(String)"wfrInheritanceRowsHSB",args, ac);
    XtManageChild(wfrInheritanceRowsHSB);
    
    ac = 0;
    Widget wfrInheritanceRowsSpreadsheet = XtCreateManagedWidget("wfrInheritanceRowsSpreadsheet",spreadsheetWidgetClass,
                                                                 wfrInheritanceRowsScrolledWindow, args, ac);
        
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, wfrInheritanceRowsSpreadsheet); ac++;
    XtSetArg(args[ac], XmNverticalScrollBar, wfrInheritanceRowsVSB); ac++;
    XtSetArg(args[ac], XmNhorizontalScrollBar, wfrInheritanceRowsHSB); ac++;
    XtSetValues(wfrInheritanceRowsScrolledWindow, args, ac);

    m_RowsSheet = new WFRInheritanceRowsSheet(this, wfrInheritanceRowsSpreadsheet, wfrInheritanceRowsHSB, wfrInheritanceRowsVSB);
}

WFRInheritanceDlg::WFRInheritanceDlg(Widget mainForm, Widget workArea, Widget okButton, Widget applyButton)
: _wfrInheritanceForm(mainForm), _okButton(okButton), _applyButton(applyButton),  m_RowsSheet(NULL), m_TablesSheet(NULL)
{
    finalize_dlog(workArea);
}

WFRInheritanceDlg::~WFRInheritanceDlg()
{
}

void WFRInheritanceDlg::Refresh(const char *active_wft_name)
{
    m_active_wft_name = active_wft_name ? active_wft_name : "";
    if(m_TablesSheet) { m_TablesSheet->Refresh(); }
}

void WFRInheritanceDlg::Show(const char *active_wft_name)
{
    if(_wfrInheritanceForm)
    {
        Refresh(active_wft_name);
        if(! XtIsManaged(_wfrInheritanceForm))
        {
            XtManageChild(_wfrInheritanceForm);
        }
        else
            UnisonRaiseDialog(XtDisplay(_wfrInheritanceForm), XtWindow(XtParent(_wfrInheritanceForm)));
    }
}

void WFRInheritanceDlg::UnhideSheetsCols()
{
    if(m_TablesSheet)
    {
        m_TablesSheet->Unhide();
    }

    if(m_RowsSheet)
    {
        m_RowsSheet->Unhide();
    }
}

void WFRInheritanceDlg::Hide()
{
    if(_wfrInheritanceForm)
    {
        XtUnmanageChild(_wfrInheritanceForm);
    }
}

void WFRInheritanceDlg::Disable(Boolean enable)
{
    if(_wfrInheritanceForm)
    {
        if(_okButton && XtIsManaged(_okButton))
        {
            XtSetSensitive(_okButton, enable);
        }

        if(_applyButton && XtIsManaged(_applyButton))
        {
            XtSetSensitive(_applyButton, enable);
        }
    }
}

Boolean WFRInheritanceDlg::IsManaged()
{
    return _wfrInheritanceForm && XtIsManaged(_wfrInheritanceForm);
}

void WFRInheritanceDlg::GetSelectionInfo(std::string &sel_wft_name, std::vector<int> &rowList)
{
    sel_wft_name.clear();
    rowList.clear();

    if(m_RowsSheet)
    {
        m_RowsSheet->GetSelRealRowsList(rowList);
        sel_wft_name = m_RowsSheet->GetSelectedWFTName();
    }
}

void wfRowInherit_ok_cb(Widget w, XtPointer clientData, XtPointer call)
{
    extern void wfRowInherit_apply_cb( Widget, XtPointer, XtPointer);
    wfRowInherit_apply_cb(w, clientData, call);

    if(pWFRInheritanceDlg)
    {
        pWFRInheritanceDlg->Hide();
    }
}

void wfRowInherit_apply_cb( Widget, XtPointer, XtPointer)
{
    EW_Editor *pEditor = psetToolApp->GetActiveEditor();
    if(pEditor && pEditor->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR)
    {
        WaveformTableSheet *pSheet = (WaveformTableSheet *) ((WaveformTableEditor *) pEditor)->GetSheet();
        if(pSheet)
        {
            pSheet->Inherit();
        }
    }

    if(pWFRInheritanceDlg)
    {
        // update list and sheet
        pWFRInheritanceDlg->Refresh(pWFRInheritanceDlg->GetActiveWFTName());
    }
}

void wfRowInherit_cancel_cb( Widget, XtPointer, XtPointer)
{
    if(pWFRInheritanceDlg)
    {
        pWFRInheritanceDlg->Hide();
    }
}

