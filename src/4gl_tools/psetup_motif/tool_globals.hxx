
#ifndef TOOL_GLOBALS_HXX
#define TOOL_GLOBALS_HXX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include  <signal.h>

#include <X11/Intrinsic.h>

#include <X11/StringDefs.h>

#include <Xm/Protocols.h>
#include <Xm/Xm.h>

#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/Form.h>
#include <Xm/BulletinB.h>
#include <Xm/PushB.h>

#include <Xm/List.h>

#ifndef Spreadsheet_H
#endif
#ifndef SWTO_HXX
#include "LTXSheetTestObject.hxx"
#endif

#ifndef PAT_SETUP_HXX
#include "PatSetup.hxx"
#endif
#ifndef EVO_SYNCREFERENCE_HXX
#endif

#include "UNO_WaveformTable.h"
#include "UtlObjectFinder.h"

#include <ev_motif_common.hxx>
#include <ev_object_finder.hxx>  
#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#include <MotifEditorworks.hxx>
#endif
#ifndef Spreadsheet_H
#endif
#ifndef EVM_MULTIMENU_HXX
#endif
#ifndef _gcm_enh_hxx_
#endif

#define   EV_OPT_NAME           "-name"
#define   EV_OPT_COMM           "-shmptr"


// magic number defines
#define WAS_NOTHING  0
#define WAS_TOGGLED  WAS_NOTHING+1
#define WAS_DOUBLE_CLICKED  WAS_TOGGLED+1
#define WAS_SELECTED  WAS_DOUBLE_CLICKED+1
// forwards
class PSetupToolApp;
class WFRInheritanceDlg;
class  EditorSheet;

// globals
extern const int LEVEL_QUANTA;
extern const int PSET_DEFAULT_MIN_COL_WIDTH;
extern const int PSET_MAX_PIN_COL_WIDTH;
extern PSetupToolApp * psetToolApp;
extern Pixmap icon_map;
extern Pixmap ltx_map;
extern const char *program_name; 
extern EV_Comm *parent_comm; 
extern EV_Comm *expr_comm;
extern EV_Comm *pt_comm;
extern Display* DisplayP;
extern Window WindowID;
extern Gcm *gcm;
extern int_resource * psetToolMode;
extern int_resource * graphicsRowHeight;
extern int_resource * numExtendedCycles; // 120889 06-12-2008 AE 
extern const char * ProgramName;
extern WFRInheritanceDlg * pWFRInheritanceDlg;

extern ev_SiteNumber siteNumber;

#define NEW_PSET_MENU_ID ((int)NEW_MENU_ID+1)
#define NEW_WFT_MENU_ID ((int)NEW_PSET_MENU_ID+1)
#define NEW_SREF_MENU_ID ((int)NEW_WFT_MENU_ID+1)
#define NEW_AMAP_MENU_ID ((int)NEW_SREF_MENU_ID+1)
#define NEW_FSET_MENU_ID ((int)NEW_AMAP_MENU_ID+1)

#define OPEN_PSET_MENU_ID ((int)OPEN_MENU_ID+1)
#define OPEN_WFT_MENU_ID ((int)OPEN_PSET_MENU_ID+1)
#define OPEN_SREF_MENU_ID ((int)OPEN_WFT_MENU_ID+1)
#define OPEN_AMAP_MENU_ID ((int)OPEN_SREF_MENU_ID+1)
#define OPEN_FSET_MENU_ID ((int)OPEN_AMAP_MENU_ID+1)

#define OUTLINE_CUT_MENU_ID ((int)PASTE_MENU_ID +1)
#define OUTLINE_COPY_MENU_ID ((int)OUTLINE_CUT_MENU_ID +1)
#define OUTLINE_PASTE_MENU_ID ((int)OUTLINE_COPY_MENU_ID +1)

#define BROWSER_MENU_ID ((int)ENABLE_TIPS_MENU_ID+5)
#define EXTENDED_PERIODS_MENU_ID ((int)SITES_MENU_ID+5)

#define OUTPUT_DISPLAY_MENU_ID ((int)EXTENDED_PERIODS_MENU_ID+1)

#define BROWSER_BAR_ID ((int)COMMENTS_MENU_ID+3)

#define TESTER_REPORT_MENU_ID  ((int)EW_SETUP_BAR+10)
#define VALIDATE_MENU_ID ((int)TESTER_REPORT_MENU_ID+1)

#define EW_PATTERN_BAR ((int)EW_SETUP_BAR+200)
#define RECOMPPAT_MENU_ID ((int)EW_PATTERN_BAR+1)
#define RESYNCPAT_MENU_ID ((int)RECOMPPAT_MENU_ID+1)

#define BROWSER_PANEL 0
#define EDITOR_PANEL 1

#define EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR+1)
#define EW_WAVEFORM_TABLE_EDITOR ((int)EW_BROWSER_EDITOR+1)
#define EW_PATTERN_LIST_EDITOR ((int)EW_WAVEFORM_TABLE_EDITOR+1)
#define EW_PIN_MODES_EDITOR ((int)EW_PATTERN_LIST_EDITOR+1)
#define EW_CLOCK_EDITOR ((int)EW_PIN_MODES_EDITOR+1)
#define EW_SYNC_REF_EDITOR ((int)EW_CLOCK_EDITOR+1)
#define EW_ALIAS_MAP_EDITOR ((int)EW_SYNC_REF_EDITOR+1)
#define EW_FORMAT_SET_EDITOR ((int)EW_ALIAS_MAP_EDITOR+1)
#define EW_PBURST_LIST_EDITOR ((int)EW_FORMAT_SET_EDITOR+1)
#define EW_PATTERN_BURST_EDITOR ((int)EW_PBURST_LIST_EDITOR+1)
#define EW_WAVEFORM_FORMAT_SET_EDITOR ((int)EW_PATTERN_BURST_EDITOR+1)
#define EW_WAVEFORM_ALIAS_MAP_EDITOR ((int)EW_WAVEFORM_FORMAT_SET_EDITOR+1)

#define BROWSER_LAYOUT_SPACE 0
#define TIME_SET_LAYOUT_SPACE 0
#define PATTERN_LIST_LAYOUT_SPACE ((int)TIME_SET_LAYOUT_SPACE+1)
#define PIN_MODES_LAYOUT_SPACE ((int)PATTERN_LIST_LAYOUT_SPACE+1)
#define CLOCK_LAYOUT_SPACE ((int)PIN_MODES_LAYOUT_SPACE +1)

// use in "Unhide" operations
#define ROWS_DEFAULT_HEIGHT 13

// The following color are static they are allowed to xdefaultable.
// don't go beyond a total of 63 colors!
enum ToolColors {

/********************************
* #define GCM_WHITE       0
* #define GCM_BLACK       1
* #define TOP_SHADOW      2
* #define BOTTOM_SHADOW       3
* #define GRAPHICS_BG     4
* #define GCM_CELL_FG     5
* #define GCM_CELL_BORDER     6
* #define GCM_CELL_TITLE      7
* #define GCM_CELL_READONLY   8
* #define GCM_CELL_SELECT     9
* #define GCM_CELL_ERROR      10
* #define GCM_CELL_HEADER     11
********************************/
    HEADING_COLUMN_COLOR =GCM_CELL_HEADER+1,
    WAVE_BG_COLOR,
    DRIVE_FG_COLOR,
    COMPARE_FG_COLOR,
    MIXED_FG_COLOR,
    USER_DEF_FG_COLOR,
    INHERIT_FG_COLOR,
    CELL_ERROR_FG_COLOR,
    EDITABLE_FG_COLOR,
    EDITABLE_BG_COLOR,
    T0_FG_COLOR,
    C0_FG_COLOR,
    TIME_FG_COLOR,
    PAT_FG_COLOR,
    BURST_BG_COLOR
};



// allow user to define which mode they want to default
enum TOOL_MODES {
    TOOL_PSET_MODE = 0,
    TOOL_WFT_MODE,
    TOOL_SREF_MODE,
    TOOL_AMAP_MODE,
    TOOL_FSET_MODE
};

#ifndef PSET_TOOL
#define PSET_TOOL PSEQ_TOOL
#endif 

extern Widget siteDlogWidget;
extern Widget comment_dlog;
//extern GuiTestObject *swto;
extern const char *WAVEFORM_SET_XPM[];
extern const char *FORMAT_SET_XPM[];
extern const char *ALIAS_MAP_XPM[];
extern const char *PAT_BURST_XPM[];
extern const char *INSTR_PMODES_XPM[]; // sbadalya 152478 04-03-2014
extern const char *boolean_xpm[];
extern utlObjectFinderDialog *openFinder;

extern const int WAVEFORM_SET_ICON;
extern const int TRUE_FALSE_ICON;
extern const int PSETUP_PATTERN_PIXMAP;
extern const int FORMAT_SET_ICON;
extern const int ALIAS_MAP_ICON;
extern const int PAT_BURST_ICON;
extern const int INSTR_PMODES_ICON; // sbadalya 152478 04-03-2014

extern EVO_PatSetup* GetPSetupObject(const EW_Context *cxt);
extern UNO_WaveformTable* GetWaveformTableObject(const EW_Context *cxt);
extern EVO_SyncReference * GetSyncRefObject(const EW_Context *cxt);
extern UNO_AliasMap * GetAliasMapObject(const EW_Context *cxt);
extern UNO_FormatSet * GetFormatSetObject(const EW_Context *cxt);
extern EV_Comm * get_ev_comm(ev_type objtype);
extern EV_Comm * get_ev_comm(BaseSymbol * setobj);
extern void unhide_cb();
extern EditorSheet * get_sheet_interface( Widget thisSheet );
extern void ShowExtendedDlog();
extern void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer pEvent);
extern ev_SiteNumber getSiteNumber();
extern void ChangeSiteID( ev_SiteNumber newID );
extern void exit_tool_really (int sig );

extern Boolean GetToggle( Widget w);
extern void toolbar_zoom_cb(Boolean zoomIn);
extern void edit_param_cb();
extern void edit_paste_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void processArgs(int argc, char *argv[]);

extern void file_new_cb( EW_ENTRY_ID entry_id);
extern void file_open_cb( EW_ENTRY_ID entry_id);
extern void edit_outline_cut_cb( Widget , XtPointer, XtPointer);
extern void edit_outline_copy_cb( Widget , XtPointer, XtPointer);
extern void edit_outline_paste_cb( Widget , XtPointer, XtPointer);
extern void exit_tool(Widget, XtPointer, XtPointer);
extern void file_exit_cb( );
extern void file_load_cb( );
extern void text_open_cb( EW_ENTRY_ID entry_id, EW_Element * from_element);
extern void browser_button_cb(EW_ENTRY_ID entry_id, EW_Element *from_element);
extern void find_string_ok_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void import_OK_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void report_OK_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void file_clone_cb( );
extern void file_print_cb( );
extern void fileNok( Widget w, XtPointer client_data, XtPointer call_data); // report
extern void file_rename_cb();
extern void file_delete_cb();
extern void mask_list_default( Widget w, XtPointer client_data, XtPointer call_data);
extern void display_mode_cb( EW_ENTRY_ID entry_id, EW_Element * from_element);
extern void spec_report_cb( );
extern void fileN_callback( Widget w, XtPointer client_data, XtPointer call_data); // report
extern void view_toolbar_toggle_cb( EW_ENTRY_ID entry_id, EW_Element * from_element);
extern void open_cancel_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void ok_clone_spec( Widget w, XtPointer client_data, XtPointer call_data);
extern void spec_mask_ok( Widget w, XtPointer client_data, XtPointer call_data);
extern void deletemask_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void report_map_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void view_change_col_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void searchtitle_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void deletespec_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void ok_paramsearch( Widget w, XtPointer client_data, XtPointer call_data);
extern void spec_mask_map( Widget w, XtPointer client_data, XtPointer call_data);
extern void spec_list_default( Widget w, XtPointer client_data, XtPointer call_data);
extern void find_string_cancel_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void import_cancel_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void edit_comments_cb( );
extern void view_show_mintypmax_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void limit_column_setup_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void open_omb_changed_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void mask_list_browse( Widget w, XtPointer client_data, XtPointer call_data);
extern void spec_text_activate( Widget w, XtPointer client_data, XtPointer call_data);
extern void fileN_find_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void file_inherit_cb();
extern void spec_list_browse( Widget w, XtPointer client_data, XtPointer call_data);
extern void help_cb( EW_ENTRY_ID entry_id);
extern void view_site_cb( );
extern void view_output_display( );
extern void spec_mask_apply( Widget w, XtPointer client_data, XtPointer call_data);
extern void map_paramsearch( Widget w, XtPointer client_data, XtPointer call_data);
extern void open_ok_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void options_save_geo_cb( );
extern void change_filter( Widget w, XtPointer client_data, XtPointer call_data);
extern void helpButton_callback( Widget w, XtPointer client_data, XtPointer call_data);
extern void mask_text_activate( Widget w, XtPointer client_data, XtPointer call_data);
extern void fileNcancel( Widget w, XtPointer client_data, XtPointer call_data);
extern void edit_cut_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void edit_copy_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void edit_find_cb( );
extern void options_xdefaults_cb();
extern void new_cancel_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void new_ok_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void clone_ok_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void rename_cancel_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void clone_cancel_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern Boolean create_object(const char* obj_name, ev_type filter);
extern Boolean rename_object(BaseSymbol *bs, XmString text);
extern EW_TYPE DefaultEditor(ev_type bstype);

// sbadalya 151085 02-19-2014
void NonExistingObjMsg(const char *objType, const char *objName);

extern void UpdatePrivacyLabel(EW_MotifToolbarManager*, BaseSymbol*obj = nullptr);
extern void UpdatePrivacyLabel(PSetupToolApp *psetApp);
extern bool IsDisplayAccessAllowed(PSetupToolApp *psetApp);

#endif //TOOL_GLOBALS_HXX
