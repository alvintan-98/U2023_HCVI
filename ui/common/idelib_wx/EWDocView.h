//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: EwDocView.h
// Created: Jun 02, 2005

/** @mainpage
    Editorworks based document/view model classes, they 
    have to take over the whole tree, because the wx docview is
    hardcoded to be file based, and we need it to be LTX-centric
*/

#ifndef EWDOCVIEW
#define EWDOCVIEW

#define WXOFF wxID_HIGHEST+1000 ///< define to get the wx object ids out of the predefined ones...

#ifndef _STDIO_H
#include <stdio.h>
#endif
#ifndef _STDLIB_H
#include <stdlib.h>
#endif
#ifndef _SYS_TIME_H
#include <sys/time.h> 
#endif
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_DEFS_H_
#include <wx/defs.h>
#endif

#ifdef __WXGTK__  // for linux only
#ifdef wxUSE_STD_IOSTREAM
#undef wxUSE_STD_IOSTREAM
#endif
#endif

#include "wx/object.h"
#ifndef   _DYNARRAY_H
#include "wx/dynarray.h"
#endif

///< use wxArray to make an array of handles
WX_DEFINE_ARRAY_INT( int, exIdHandles ); 

#ifndef _WX_LISTH__
#include <wx/list.h>
#endif
#ifndef _WX_CMNDATA_H_BASE_
#include <wx/cmndata.h>
#endif
#ifndef _WX_WXSTRINGH__
#include <wx/string.h>
#endif
#ifndef _WX_FRAME_H_BASE_
#include <wx/frame.h>
#endif
#ifndef _WX_DOCH__
#include <wx/docview.h>
#endif
#ifndef _WX_MDI_H_BASE_
#include <wx/mdi.h>
#endif
#ifndef _WX_PRINT_H_BASE_
#include <wx/print.h>
#endif

#ifndef _WX_DATETIME_H
#include <wx/datetime.h>
#endif
 
#ifndef _WX_FINDREPLACEDLG_H_
#include <wx/fdrepdlg.h>
#endif

#ifndef _POINTER_BASE_
#include "pointer_base.hxx"
#endif

#ifndef EWTOOLBAR_HXX
#include "ewToolBar.h"
#endif
#include <mtplib/ev_type.h>

#include <string>

typedef short int16;

// added to wxDocview Document manager flags.
// where wxDOC_SDI starts at 1, and the 2 we
// do use are wxDOC_NEW(3) and wxDOC_SILENT(4)
// this one is added for clarity.
#define wxDOC_LOAD 0

/// internal ewdocview debug bits
#define EWDV_DEBUG_00 0x00
#define EWDV_DEBUG_01 0x01
#define EWDV_DEBUG_02 0x02
#define EWDV_DEBUG_03 0x04
#define EWDV_DEBUG_04 0x08
#define EWDV_DEBUG_05 0x10
#define EWDV_DEBUG_06 0x20
#define EWDV_DEBUG_07 0x40
#define EWDV_DEBUG_08 0x80

// wx DocView conversions
class wxMenu;
class WXDLLEXPORT ewDocument;
class WXDLLEXPORT ewView;
class WXDLLEXPORT ewDocTemplate;
class WXDLLEXPORT ewDocManager;
class WXDLLEXPORT ewDocHistory;
class WXDLLEXPORT ewDocPrintout;
class WXDLLEXPORT ewDocChildFrame;
class WXDLLEXPORT ewDocParentFrame;
class WXDLLEXPORT ewDocMDIParentFrame;
class WXDLLEXPORT ewDocMDIChildFrame;
class WXDLLEXPORT ewCommand;
class WXDLLEXPORT ewCommandProcessor;

// Editorworks lite(r) modules 
class ex_menubar_manager;
class ex_toolbar_manager;
class ex_contextmenu_manager;


#if wxUSE_STD_IOSTREAM
#include <wx/iosfwrap.h>
#else
#include <wx/stream.h>
#endif

/**
   @enum EX_ENTRY_ID
   A list of all entries in menus and toolbars.
   
   @todo FIXME: EX_ENTRY_ID needs rethinking. We need a way to
   see if the menu items are duplicates, but what this really
   means is display string + widget type bar... perhaps what
   this is really the menu trigger id. but there is still the
   issue of the display string -- and how to deal w/ multiple
   triggers from the same entry as in the text toolbar entry!

   in Editorworks Lite, the EX_ENTRY_ID is (usually) the same 
   as the wxWidgets window id.
 
*/
enum EX_ENTRY_ID { 

  EX_MENU_BAR = WXOFF+66,
  EX_TOOL_BAR,

  /** @warning the id for a separator in a menu MUST
      be -1 or it will short circuit the propagation
      of IDs in the menu system, and may cause some
      buttons not to emit events 3/5/07 VG
  */
  SEPARATOR_MENU_ID = -1,

  EX_FILE_BAR = 20500,      // this is the file menu 
    NEW_MENU_ID = 20510,
    NEW_FILE_MENU_ID = 20511,
    NEW_OBJECT_MENU_ID = 20512,
	OPEN_MENU_ID = 20515, 
    OPEN_FILE_MENU_ID = 20516,
    OPEN_OBJECT_MENU_ID = 20517,
	LOAD_MENU_ID = 20520,
    REVERT_MENU_ID = 20530,
    SAVE_MENU_ID = 20540,
    SAVEAS_MENU_ID = 20542,
    SAVEALL_MENU_ID = 20543,

  OVERLAY_FILE = 20545,
  OVERLAY_SELECTED = 20546,

    IMPORT_MENU_ID = 20548,
    EXPORT_MENU_ID = 20549,
    CLOSE_MENU_ID = 20550,
    CLOSE_ALL_MENU_ID = 20555,
    EXPORT_BINARY_MENU_ID = 20557,	// 144051 vsargsya 2013-07-03
    EXPORT_CSV_MENU_ID = 20558,		// 144051 vsargsya 2013-07-03
    EXPORT_AWAV_MENU_ID = 20559,	// 144051 vsargsya 2013-07-03
    RENAME_MENU_ID = 20560,
    MAKE_LOCAL_MENU_ID = 20565, // 144853 MEM 2012-09-27
    CLONE_MENU_ID = 20570,
    DELETE_MENU_ID = 20580,
    INHERIT_MENU_ID = 20590,
    DISINHERIT_MENU_ID = 20600,
    OVERLAY_MENU_ID = 20650,
    PRINTSETUP_MENU_ID = 20700,
    PRINTPREVIEW_MENU_ID = 20710,
    PRINT_MENU_ID = 20720,
    SCREENSHOT_MENU_ID = 20730,
    EXIT_MENU_ID = 20799, // wxID_EXIT,
    FILE_DYNAMIC_ID = 20800, // application adds recent files/docs after this ID  
    FILE_DYNAMIC1_ID,
    FILE_DYNAMIC2_ID,
    FILE_DYNAMIC3_ID,
    FILE_DYNAMIC4_ID,
    FILE_DYNAMIC5_ID,
    FILE_DYNAMIC6_ID,
    FILE_DYNAMIC7_ID,
    FILE_DYNAMIC8_ID,
    FILE_DYNAMIC9_ID,
    FILE_DYNAMIC10_ID,
    FILE_DYNAMIC11_ID,
    FILE_DYNAMIC12_ID,
    FILE_DYNAMIC13_ID,
    FILE_DYNAMIC14_ID,
    FILE_DYNAMIC15_ID,
    FILE_DYNAMIC16_ID,
    FILE_DYNAMIC1_MAX_ID,

 EX_EDIT_BAR = 21000,      // this is the edit menu 
    UNDO_MENU_ID = 21005,
    REDO_MENU_ID = 21007,
    CUT_MENU_ID = 21010,
    CUT_LINE_MENU_ID = 21012,
    COPY_MENU_ID = 21020,
    COPY_PRIMARY_MENU_ID = 21022,
    COPY_LINE_MENU_ID = 21024,
    DUPLICATE_LINE_MENU_ID = 21026, //135807
    PASTE_MENU_ID = 21030,
    PASTESPECIAL_MENU_ID = 21033,
    PASTERECT_MENU_ID = 21037,
    SELECTALL_MENU_ID = 21060,
    FUNC_LIST_MENU_ID = 21070, 
    FUNC_GOTO_MENU_ID = 21072, 
    FUNC_BEGIN_MENU_ID = 21074, 
    FUNC_END_MENU_ID = 21076, 
    FUNC_COPY_MENU_ID = 21077, 
    FUNC_CUT_MENU_ID = 21028, 
    READONLY_MENU_ID = 21080,  
    COMMENTS_MENU_ID = 21083,
    CLEAR_MENU_ID = 21085,
    EDIT_DYNAMIC_ID, // application adds dynamic content after this ID      

 EX_VIEW_BAR = 21500,      // this is the view menu 
    DISPLAY_MENU_ID = 21505,
    VALUE_MENU_ID = 21506,
    EXPR_MENU_ID = 21507,
    MVALUE_MENU_ID = 21508,
    MRANGE_MENU_ID = 21509,
    LIBRARY_MENU_ID = 21515,
    VALIDATE_MENU_ID = 21516,
    TOOLBAR_MENU_ID = 21520,
    FORMULA_MENU_ID = 21522,
    STATUS_MENU_ID = 21524,
    ENABLE_TIPS_MENU_ID = 21530,
    ENABLE_TAGNAME_MENU_ID = 21531,
    LINENUMBERS_MENU_ID = 21533,
    UNHIDE_MENU_ID = 21535,
    SITES_MENU_ID = 21540,
    RELOAD_MENU_ID = 21545,   // html ops
    FORWARD_MENU_ID = 21546,
    BACK_MENU_ID = 21547,
    HOME_MENU_ID = 21548,
    PREVIOUS_MENU_ID = 21550,
    NEXT_MENU_ID = 21555,
    ZOOMOUT_ID = 21560,
    ZOOMIN_ID = 21561,
    EXPAND_ALL_ID = 21564,
    COLLAPSE_ALL_ID = 21565,
    NEXT_TAB = 21571, // ide navigation
    PREV_TAB = 21572,
    NEXT_NOTEBOOK = 21573,
    PREV_NOTEBOOK = 21574,
    UNDOCK_EDITOR = 21575,
    TOOLBAR_DYNAMIC_ID = 21576, // application adds defined toolbars into submenu after this ID 

  EX_SEARCH_BAR = 21600,
	FINDINFILES_MENU_ID = 21640,
	FIND_MENU_ID = 21642,
	FINDAGAIN_MENU_ID = 21644,
	FINDAGAINBACK_MENU_ID = 21645,//AA.
	FINDPREV_MENU_ID = 21646,
	FINDSELECTIONNEXT_MENU_ID = 21648, //135807
	FINDSELECTIONPREV_MENU_ID = 21649, //135807
	REPLACE_MENU_ID = 21650,
	REPLACEALL_MENU_ID = 21655,
    GOTO_MENU_ID = 21665, 
    SEARCH_DYNAMIC_ID, // application adds dynamic content after this ID      
  
  EX_BUILD_BAR = 21690,    // this is the unso menu 
    PROTECTION_ID,
    BUILD_BUILD_ID,
    BUILD_FORCE_ID,
    BUILD_CANCEL_ID, 
    BUILD_RELOAD_ID,
    BUILD_STOP_ID,
    BUILD_DEBUG_ID,
    BUILD_OPTIMIZE_ID,
    VALIDATE_DUPLICATES_ID,
    GLOBAL_PATH_MENU_ID,
    BUILD_DYNAMIC_ID, // application adds dynamic content after this ID      

  EX_DEBUG_BAR = 21800,      // this is the debug menu 
    DEBUG_START_ID,
    DEBUG_STARTOTHER_ID,
    DEBUG_STARTPROGRAM_ID,
    DEBUG_QUIT_ID,
    DEBUG_STOP_ID,
    DEBUG_RUN_ID,
    DEBUG_STEPOVER_ID,
    DEBUG_STEPINTO_ID,
    DEBUG_STEPOUT_ID,
    DEBUG_STEP_ID,
    DEBUG_NEXT_ID,
    DEBUG_CONT_ID,
    DEBUG_FINISH_ID,
    DEBUG_UNTIL_ID,
    DEBUG_STEPI_ID,
    DEBUG_NEXTI_ID,
    DEBUG_PRINT_ID,
    DEBUG_EXAMINE_ID,
    DEBUG_ADD_BRKPT_ID,
    DEBUG_DEL_BRKPT_ID,
    DEBUG_ENA_BRKPT_ID,
    DEBUG_DIS_BRKPT_ID,
    DEBUG_ADD_WPT_ID,
    DEBUG_DEL_WPT_ID,
    DEBUG_ENA_WPT_ID,
    DEBUG_DIS_WPT_ID,
    DEBUG_WHERE_ID,
    DEBUG_STACK_UP_ID,
    DEBUG_STACK_DOWN_ID,
    DEBUG_THREAD_VIEW_ID,
    DEBUG_BRKPT_VIEW_ID,
    DEBUG_WPT_VIEW_ID,
    DEBUG_CONSOLE_VIEW_ID,
    DEBUG_EDITOR_VIEW_ID,
    DEBUG_ERROR_VIEW_ID,
    DEBUG_DATA_VIEW_ID,
    DEBUG_PLOT_VIEW_ID,
    DEBUG_MEMORY_VIEW_ID,
    DEBUG_STATUSPAGE_ID,
    DEBUG_RUN_PC,  // 126655
    DEBUG_RUN_LINE,
    DEBUG_ACTIVELINE_ID,  //134657
    DEBUG_SURETEST_LOG_ID,
    DEBUG_IMMEDIATE_ID,
    DEBUG_TOOL_PATDEBUG,
    DEBUG_TOOL_PLOT,
    DEBUG_TOOL_MARGIN,
    DEBUG_TOOL_HARDWARE,
    DEBUG_TOOL_LEVELS,
    DEBUG_TOOL_GDT,
    DEBUG_SPARE1_ID,
    DEBUG_SPARE2_ID,
    DEBUG_SPARE3_ID,
    DEBUG_SPARE4_ID,
    DEBUG_SPARE5_ID,
    DEBUG_SPARE6_ID,
    DEBUG_SPARE7_ID,
    DEBUG_SPARE8_ID,
    DEBUG_SPARE9_ID,
    DEBUG_VIEWERS_ID,
    DEBUG_DYNAMIC_ID, // application adds dynamic content after this ID    
    DEBUG_DYNAMIC_MAX_ID = 21899,

  EX_TOOLS_BAR = 21900,      // this is the tools menu 
	TOOLS_SOURCE_FILE_ID = 21904,
	TOOLS_TEST_EDITOR_ID = 21905, 
    TOOLS_FUNC_CALL_EDITOR_ID = 21906, 
    TOOLS_APP_LIB_ID = 21907,
    TOOLS_WAFER_DESCRIPTOR_EDITOR_ID = 21908,
    TOOLS_BIN_EDITOR_ID = 21909,
	TOOLS_LIMITTABLE_EDITOR_ID = 21910,
  TOOLS_CONCURRENT_EDITOR_ID = 21911,
  TOOLS_PRIVACY_EDITOR_ID = 21912,
  TOOLS_DEVICE_SETUP_EDITOR_ID = 21913,
	TOOLS_DYNAMIC_ID = 21950, // application adds dynamic content after this ID  
    TOOLS_DYNAMIC_MAX_ID = 21980,

  SUBMENU_SOURCE_FILE_ID = 22000,
	TOOLS_NEW_SOURCE_ID,
	TOOLS_OPEN_SOURCE_ID,
	TOOLS_SOURCE_DYNAMIC,
    TOOLS_SOURCE_END = TOOLS_SOURCE_DYNAMIC +10,

  SUBMENU_TEST_EDITOR_ID = 22050,
	TOOLS_NEW_TEST_ID, 
	TOOLS_OPEN_TEST_ID, 
	TOOLS_TEST_DYNAMIC,
    TOOLS_TEST_END = TOOLS_TEST_DYNAMIC + 10,

  SUBMENU_FUNC_EDITOR_ID = 22100,
	TOOLS_NEW_FUNC_ID, 
	TOOLS_OPEN_FUNC_ID, 
	TOOLS_FUNC_DYNAMIC,
    TOOLS_FUNC_END = TOOLS_FUNC_DYNAMIC +10,

  SUBMENU_WFDES_EDITOR_ID = 22150,
        TOOLS_NEW_WFDES_ID, 
        TOOLS_OPEN_WFDES_ID, 
        TOOLS_WFDES_DYNAMIC,
    TOOLS_WFDES_END = TOOLS_WFDES_DYNAMIC +10,

  SUBMENU_BIN_EDITOR_ID = 22200,
        TOOLS_NEW_BIN_ID, 
        TOOLS_OPEN_BIN_ID, 
        TOOLS_BIN_DYNAMIC,
    TOOLS_BIN_END = TOOLS_BIN_DYNAMIC +10,

   SUBMENU_APP_LIB_ID= 22230,
   TOOLS_NEW_APP_LIB_ID, 
   TOOLS_OPEN_APP_LIB_ID, 
   TOOLS_APP_LIB_DYNAMIC,
   TOOLS_APP_LIB_END = TOOLS_APP_LIB_DYNAMIC +10,

   SUBMENU_LIMITTABLE_ID = 22250,
	TOOLS_NEW_LIMITTABLE_ID, 
	TOOLS_OPEN_LIMITTABLE_ID, 
	TOOLS_LIMITTABLE_DYNAMIC,
	TOOLS_LIMITTABLE_END = TOOLS_LIMITTABLE_DYNAMIC +10, //22263

  SUBMENU_CONCURRENT_ID = 22270,
 TOOLS_NEW_CONCURRENT_ID, 
 TOOLS_OPEN_CONCURRENT_ID, 
 TOOLS_CONCURRENT_DYNAMIC,
 TOOLS_CONCURRENT_END = TOOLS_CONCURRENT_DYNAMIC +10, //22283

  SUBMENU_DEVICE_SETUP_EDITOR_ID = 22290,
TOOLS_NEW_DEVICE_SETUP_ID,
TOOLS_OPEN_DEVICE_SETUP_ID,
TOOLS_DEVICE_SETUP_DYNAMIC,
TOOLS_DEVICE_SETUP_END = TOOLS_DEVICE_SETUP_DYNAMIC+10,


  LAST_TOOL_PANELS_ID = TOOLS_DEVICE_SETUP_END+1, // Keep this up to date or the panels menus will quork out!


  EX_TEST_BAR = 23000,      // Dynamic Application specific menu with 99 possible entries
	TEST_PARAMCHECK_ID,
	TEST_INITIALIZE_ID,
  TEST_START_ID, // run the test program
	TEST_RESUME_ID,
	TEST_RESET_ID,
	TEST_EXECUTE_ID,
	TEST_MAJORID_ID,
	TEST_SPECCAT_ID,


  EX_APP2_BAR = 23100,      // Dynamic Application specific menu 
  EX_APP3_BAR = 23200,      // Dynamic Application specific menu  
  EX_APP4_BAR = 23300,      // Dynamic Application specific menu 
  EX_APP5_BAR = 23400,      // Dynamic Application specific menu 
 
  EX_OPTIONS_BAR = 23500,    // this is the options menu 
    XDEFAULTS_MENU_ID,
    SAVE_GEO_MENU_ID,
    OPTIONS_IDE_ID,
    OPTIONS_MENU_ID,

   WINDOW_SHOW_BROWSERS = 23520,
   WINDOW_SHOW_IMMEDIATE,
   WINDOW_RESTORE_WINDOWS,
   WINDOW_SAVE_LAYOUT,  // 130678 MEM 2013-11-08

  EX_VC_BAR = 23550,    // this is the version control menu 
    VC_CHECKOUT_ID,  // Checkout sources for editing
    VC_COMMIT_ID,    // Check files into the repository
    VC_STATUS_ID,    // Display status information on checked out files
    VC_CONFIGURE_ID, // setup paths, executables
    VC_LOGIN_ID,     // Prompt for password for authenticating server 
    VC_TEST_ID,      // verify VC is functioning.
    VC_UPDATE_ID,    // Bring work tree in sync with repository
    VC_HELP_ID,      // help on VC commands
    VC_LOG_ID,       // Print out history information for files
    VC_DIFF_ID,      // Show differences between revisions
    VC_HISTORY_ID,   // Show repository access history
    VC_ADD_ID,       // Add a new file/directory to the repository
    VC_ADD_FILE_ID,
    VC_ADD_DIR_ID,
    VC_REMOVE_ID,     // Remove an entry from the repository
    VC_REMOVE_FILE_ID,
    VC_REMOVE_DIR_ID,
    VC_REVERT_ID,     // revert to previous version
    VC_SPARE1_ID,      
    VC_SPARE2_ID,      
    VC_SPARE3_ID,      
    VC_SPARE4_ID,      
    VC_SPARE5_ID,      
    VC_SPARE6_ID,      
    VC_SPARE7_ID,      
    VC_SPARE8_ID,      
    VC_SPARE9_ID,      
    VC_DYNAMIC_ID, // application adds dynamic content after this ID      
 
  EX_WINDOWS_BAR = 23700,    // this is the windows menu 
    WINDOWS_NEW_ID,
    WINDOWS_CLOSE_ID,
    WINDOWS_SPLIT_ID,
    WINDOWS_UNSPLIT_ID,
    WINDOWS_DYNAMIC_ID, // application adds dynamic content after this ID  
    WINDOWS_DYNAMIC_MAX_ID = WINDOWS_DYNAMIC_ID+25,

  EX_HELP_BAR = 24000,      // this is the help menu 
    ON_TOOL_MENU_ID = 24020,
    ON_ENVISION_MENU_ID = 24030,
    ON_SYNTAX_MENU_ID = 24032,
    WHATS_THIS_MENU_ID = 24040,
    VERSION_MENU_ID = 24060,
    HELP_DYNAMIC_ID, // application adds dynamic content after this ID  
    HELP_WXWIDGETS_ID, 
    HELP_MENU_MAX_ID,

    // begin tool bar defines here
    EX_TOOL_BAR_SEPARATOR  = -1,
    EX_TOOL_BAR_DYNAMIC = 24900, // application adds dynamic content after this ID  


  EV_TAB_CONTEXT_BEGIN = 25000,
  EX_TAB_SAVE_FILE_ID,
  EX_TAB_CLOSE_FILE_ID,
  EV_TAB_MAXIMIZE,
  EV_TAB_RESTORE,
  EV_TAB_CONTEXT_END,

    EX_SERVICES_BAR = 25050,
    REMOTE_DEBUG_MENU_ID,
    REMOTE_DEBUG_ENABLE_ID,
    REMOTE_DEBUG_DISABLE_ID,
    SERVICE_EXPORT_ID,
    SERVICE_TEST_METHOD_SPECIFICATION,
    SERVICE_RECORD_DSP_ID,
    SERVICE_RECORD_FFF_ID,
    SERVICE_SET_DEFAULT_OBJ_ID,
    SERVICE_BIF_SERIAL_ID,
    SERVICE_BIF_DEBUG_ID,
    SERVICE_SET_QUALIFIED_ID,// 151889 MEM 2014-04-01
    SERVICE_PERF_TUNE_ID,        // 151024 add performance tuning
    SERVICE_EXTVALIDATION_ID, // 152370 stinger extended validation
    SERVICE_DISCOMPRESSION_ID, //161328 Add Disable All Compression check box
    EX_SERVICES_END,

    EX_END_DEFINE = 25666   // begin application defined ids at +1

};


/** Icon enum for describing document
    characteristics
*/

enum ewViewIcons
  {
    EwIconRegular,
    EwIconModified,
    EwIconReadOnly,
    EwIconCaution,
    EwIconBlack,
    EwIconGreen,
    EwIconBlue,
    EwIconMagenta,
    EwIconHtml,
    EwIconObject,
    EwIconLtx
  }; 

/** ewTemplateType - ew docview template data types
  - ewDOCVIEW_UNKNOWN is for error conditions
  - ewDOCVIEW_FILE is a source code or other file.
  - ewDOCVIEW_OBJECT is an enVision/unison object, looked up by name.
  - ewDOCVIEW_SERVICE is a app service like browser, debugger, transcript. not put in doc history.
  - ewDOCVIEW_ANY is used for some lookup operations
*/
enum ewTemplateType
{
  ewDOCVIEW_UNKNOWN,
  ewDOCVIEW_FILE,
  ewDOCVIEW_OBJECT,
  ewDOCVIEW_SERVICE,
  ewDOCVIEW_ANY
};

/** ewObjectServiceType - ew docview types of objects and service that can be created 
  - ewOS_UNKNOWN -- shouldnt ever get this value, or something is wrong.
  - ewOS_OBJTEST a Unison Test Object
  - ewOS_OBJGDT a Unison GDT
  - ewOS_SERVCONSOLE the stdin, stdout for the ide
  - ewOS_SERVPROJECT the project wrapper
  - ewOS_SERVCOMPILE the compilation process, and raw and categoried output
  - ewOS_SERVDEBUG the (utc) debug process
  - ewOS_SERVTAGS the ctags class browser, autocomplete and calltip generator
  - ewOS_SERVDIR a directory browser
  - ewOS_SERVOBJBRWSR an enVision object browser
  - ewOS_SERVFINDINFILES find in files with clickable output
  - ewOS_SERVSHELLCMD execute a command 
  - ewOS_SERVDOXYGEN execute doxygen command
  - evOS_PRIVACYFLAGS edit Object privacy flags
  - evOS_OBJDEVICE_SETUP edit DEVICE_SETUP object
*/
enum ewObjectServiceType
{
  ewOS_UNKNOWN,
  ewOS_OBJTEST,
  ewOS_OBJCONCURTEST,
  ewOS_OBJAPPLIB,
  ewOS_OBJIMMMODE,
  evOS_OBJFUNCCALL,
  evOS_OBJWAFERDESCRIPTOR,
  evOS_LIMITTABLE,
  ewOS_SERVCONSOLE,
  ewOS_SERVPROJECT,
  ewOS_SERVCOMPILE,
  ewOS_SERVDEBUG,
  ewOS_SERVTAGS,
  ewOS_SERVDIR,
  ewOS_SERVOBJBRWSR,
  ewOS_SERVFINDINFILES,
  ewOS_SERVSHELLCMD,
  ewOS_SERVPLOT,
  ewOS_SERVDOXYGEN,
  evOS_SERVBIN,
  evOS_SERVGLOBALPATH,
  evOS_PRIVACYFLAGS,
  evOS_OBJDEVICE_SETUP,
};


/** ew template bit field flags 
   - ewTEMPLATE_VISIBLE  visible in user interface lists
   - ewTEMPLATE_NONEW    template data can not be new-d  
   - ewTEMPLATE_NOSAVE   template data can not be saved
*/
enum
{
  ewTEMPLATE_VISIBLE = 0x1,  // otherwise ewTEMPLATE_INVISIBLE...
  ewTEMPLATE_NONEW   = 0x2,
  ewTEMPLATE_NOSAVE  = 0x4
};

// use wxNOT_FOUND if should not be logged
// keep this enum matching the panels
enum
{
  ewHISTORY_FILE_APP_LIB =0,  
  ewHISTORY_FILE_SOURCE,
  ewHISTORY_FILE_FUNC_CALL,
  ewHISTORY_FILE_CONCURRENT,
  ewHISTORY_FILE_TEST,
  ewHISTORY_FILE_LIMITTABLE,
  ewHISTORY_FILE_DEVICE_SETUP
};

enum ewFilenameViewType
{
  ewVIEW_FILENAME,  // only show the filename  
  ewVIEW_SHORTPATH, // show the /startingdir/.../lastdir/filename (default)
  ewVIEW_PATHNAME,  // shows pathname
};
   
/**
   @class ewDocHistory

   The ewDocHistory encapsulates a user interface convenience, the list of
   most recently visited files as shown on a menu (usually the File menu). 
   ewDocHistory can manage one or more file menus. More than one menu may be
   required in an MDI application, where the file history should appear on 
   each MDI child menu as well as the MDI parent frame. for unison usage,
   the ewDocHistory has been extended to recogonize file and object names. 
   It has also been enhanced to change the number of entries and the base
   menu id after it has been constructed.

   5/5/08 VG Changing the design some... adding the ability to insert an 
   object into the recent files list using the syntax objtype:objectname,
   and the reader will be responsible for decoding and vectoring t:n string
   syntax into CreateObject(n,wxDOC_SILENT,t) and CreateDocument ( f, wxDOC_SILENT )
   calls. The file pathnames will now only be shown in the status bar, and only the 
   filename part will show up in the file menu. All other actions will use the full
   pathname (or type:name for objects), so in that respect, that part of the API
   is not be changing.
*/
class WXDLLEXPORT ewDocHistory : public wxObject
{
  DECLARE_DYNAMIC_CLASS(ewDocHistory)
  DECLARE_NO_COPY_CLASS(ewDocHistory)

private:
  wxWindowID m_idBase;   ///< The ID of the first history menu item (Doesn't have to be wxID_FILE1) 
 
protected:
  wxChar** m_fileHistory;  ///< Last n files
  size_t m_fileHistoryN;   ///< Number of files saved
  wxList m_fileMenus;      ///< Menus to maintain (may need several for an MDI app)
  size_t m_fileMaxFiles;   ///< Max files to maintain
  ewFilenameViewType m_viewmode; ///< how filenames are displayed in the menu
  wxString m_configString;  ///< config file load/save uses this string

public:
  ewDocHistory(size_t maxFiles = 9, wxWindowID idBase = wxID_FILE1);
  virtual ~ewDocHistory();
  
  // Operations
  virtual void SetIdBase ( wxWindowID idBase = wxID_FILE1 ) { m_idBase = idBase; } // VG
  virtual wxWindowID GetIdBase() const { return m_idBase; }  // VG
  virtual void SetConfigString(const wxString& configString); // MEM
  virtual void AddFileToHistory(const wxString& file);
  virtual void AddObjectToHistory(const wxString& name, ewObjectServiceType objtype=ewOS_UNKNOWN );
  virtual void RemoveFileFromHistory(size_t i);
  virtual void SetMaxFiles( size_t nn ); // VG 
  virtual int GetMaxFiles() const { return (int)m_fileMaxFiles; }
  virtual void UseMenu(wxMenu *menu);
  
  // Remove menu from the list (MDI child may be closing)
  virtual void RemoveMenu(wxMenu *menu);
  
#if wxUSE_CONFIG
  virtual void Load(wxConfigBase& config);
  virtual void Save(wxConfigBase& config);
#endif // wxUSE_CONFIG
  
  virtual void AddFilesToMenu();
  virtual void AddFilesToMenu(wxMenu* menu); ///< Single menu
  
    /// Accessors
  virtual wxString GetHistoryFile(size_t ii) const;
  virtual wxString GetHistoryFileById( wxWindowID ii) const; //VG
  virtual size_t GetCount() const { return m_fileHistoryN; }
  
  const wxList& GetMenus() const { return m_fileMenus; }
  
  virtual ewFilenameViewType GetViewMode();  // filename view mode
  virtual void SetViewMode( ewFilenameViewType );
  wxString MakeMenuName ( const wxString & ); 

  /// deprecated, use GetCount() instead
  wxDEPRECATED( size_t GetNoHistoryFiles() const );
};

/// returns the number of history items currently used
inline size_t ewDocHistory::GetNoHistoryFiles() const
{
  return m_fileHistoryN;
}
WX_DECLARE_OBJARRAY( ewDocHistory*, ArrayOfDocHistory );

/**
 * @class ewContext
 * 
 * the ewContext class is a small container class that holds
 * contextual information pertinent to the document. For
 * example, a Test object document might have a flow node
 * context or a source document might have an application
 * library object context
 * 
 * the main use is for envision object context, but I've
 * tried to right it general enough in case there is some
 * other use, like for passing the name of the function
 * you want to scroll to in the editor...
 * 
 * currently, there is no provision for the instance to own
 * the data, perhaps derived classes may find that useful
 */
class ewContext
{
public:
  enum EW_CONTEXT_TYPE {
    EW_CONTEXT_TYPE_NONE,   ///< there is no context type
    EW_EVOBJECT_CONTEXT_TYPE,  ///< the void ptr resolves to a base symbol
    EW_STRING_CONTEXT_TYPE     ///< the void ptr resolves to a std::string
  };

protected:
  void *_context_data; // pointer to the data
  EW_CONTEXT_TYPE m_context_type;  // why type of context

  ev_type m_bs_type; // if context is base symbol, then store the ev type (so we can do stuff w/o semaphore)
  bool m_owner;  // does the instance own the data pointed to by the context data?
  std::string m_string; // if context is a string we can pass this around 125883

public:

  ewContext(void * context_data = NULL, EW_CONTEXT_TYPE context_type = EW_CONTEXT_TYPE_NONE)
    : _context_data(context_data), m_context_type(context_type), m_owner(false), m_bs_type(EV_NOTHING),m_string() {}

  ewContext(BaseSymbol* bs, ev_type bs_type) 
    : _context_data(bs), m_context_type(EW_EVOBJECT_CONTEXT_TYPE), m_owner(false), m_bs_type(bs_type), m_string() {}

    ewContext( const std::string &str )
    : _context_data(NULL), m_context_type(EW_STRING_CONTEXT_TYPE), m_owner(true), m_bs_type(EV_NOTHING),m_string(str) {}
  
  virtual ~ewContext(){}

  void * GetContextData() const {return _context_data;}
  EW_CONTEXT_TYPE GetContextType() const {return m_context_type;}

  /// does the instance own the data pointed to by the context data?
  bool OwnsData() const {return m_owner;}

  /// change the internal data pointer and the type
    virtual void SetContext(void * context_data, EW_CONTEXT_TYPE context_type, ev_type bs_type = EV_NOTHING, const char *str = NULL ) 
    { _context_data = context_data; m_context_type = context_type; m_bs_type = bs_type; if (str) m_string = str;  }

  virtual bool SameAs(const ewContext &) const;
  virtual bool IsTrivial() const ;

  /// converts the data pointer to a BaseSymbol if type is EW_EVOBJECT_CONTEXT_TYPE else returns NULL
  virtual BaseSymbol * GetBaseSymbol();
  virtual ev_type GetBaseSymbolType() const {return m_bs_type;}
  
  virtual const char* GetString() const;

};
/**
   @class ewDocument 

   the ewDocument class is similiar to the wxDocument class, except it
   is not file based. For GDT usage, it instead is a model of an instrument
   that resides in the tester. Some file based methods may no longer apply.
   It is part of the document/view framework supported by wxWidgets, and
   cooperates with the ewView, ewDocTemplate and ewDocManager classes.
*/
class WXDLLEXPORT ewDocument : public wxEvtHandler
{
private:
  DECLARE_ABSTRACT_CLASS(ewDocument)
  DECLARE_NO_COPY_CLASS(ewDocument)
  
protected:
  wxList m_documentViews;  ///< List of ewView instances associated with this document.
  wxString m_documentFile; ///< Filename associated with this document ("" if none).
  wxString m_documentTitle; ///< Document title. The document title is used for an associated frame (if any), and is usually constructed by the framework from the filename.
  wxString m_documentTypeName; /**< The document type name given to the wxDocTemplate
    constructor, copied to this variable when the document is created. If several
    document templates are created that use the same document type, this variable
    is used in wxDocManager::CreateView to collate a list of alternative view types
    that can be used on this kind of document. Do not change the value of this variable. */
  ewDocTemplate* m_documentTemplate; ///< A pointer to the template from which this document was created.
  bool m_documentModified;   ///< true if the document has been modified, false otherwise.
  ewDocument* m_documentParent;  ///< passed into ctor, not used in the class. hmmm.
  ewCommandProcessor* m_commandProcessor; ///< A pointer to the command processor associated with this docum 
  bool m_savedYet; ///< has a save of document data occured
  wxDateTime load_timeval;  ///< when the document was loaded   
  wxDateTime lastsave_timeval; ///< when the document was last saved  
  wxDateTime lastwrite_timeval; ///< when the document was last written to 
    /** Called by OnSaveDocument and OnOpenDocument to implement standard
	Save/Load behavior. Re-implement in derived class for custom behavior. */
  virtual bool DoSaveDocument(const wxString& file);
  virtual bool DoOpenDocument(const wxString& file);
  virtual bool DoExportDocument(const wxString& file);


  bool m_needs_service;// this would be equivalent to m_documentModified, but pertains to things not necessarily
					   // meant to be saved.

  ewContext _context; ///< defines how this document should be interpreted 

public:
  ewDocument(ewDocument *parent = (ewDocument *) NULL);
  ~ewDocument();
  
  // accessors
  void SetFilename(const wxString& filename, bool notifyViews = false);
  wxString GetFilename() const { return m_documentFile; }
  
  void SetTitle(const wxString& title) { m_documentTitle = title; };
  wxString GetTitle() const { return m_documentTitle; }
  
  void SetDocumentName(const wxString& name) { m_documentTypeName = name; };
  wxString GetDocumentName() const { return m_documentTypeName; }
  
  bool GetDocumentSaved() const { return m_savedYet; }
  void SetDocumentSaved(bool saved = true) { m_savedYet = saved; }

  // SPR 142131 2012-04-23 MEM Added this function uses a pointer 
  // compare as we need a way to see if an open document is
  // supportting an object that is bad/deleted so we can close it
  virtual bool SupportsBaseSymbol(BaseSymbol * bs) { return false;}

  virtual void QuitObject() {};  // 146032 MEM  DON'T delete, DON'T unregister. our pointer is dead!
  virtual bool ValidBaseSymbol(bool checkEmpty = false) {return true;};  // 146032 MEM returns true if its an object document whose 
                                                  // base symbol is vaild. Non object documents use this default
                                                  // and therefore return true

  virtual bool ShouldIBeOpen() {return true;}; // Similar to ValidBaseSymbol above, but for FILE types to check Privacy
  
  virtual void SetMenuStrings() {} // sets the undo/redo menu strings. default does nothing.

  ewContext* GetContext() { return &_context;}
  virtual void SetContext(const ewContext& context);
  virtual void SetContext(const ewContext* context);
          
  virtual bool Close();
  virtual bool Save();
  virtual bool SaveAs();
  virtual bool Export();  

  // Detect external modifications
  // 2012-04-18 MEM 142201 Added the detectedExternalMod so that this function can let the callers
  // know that a window has been open. Added the allowRefresh so that the callers can tell this
  // function whether functions that it calls can touch shared memory.
  virtual bool DetectExternalModification(bool& detectedExternalMod, bool allowRefresh = true) { return false; }; // 2012-04-17 MEM 142201
  virtual bool Revert();
  
#if wxUSE_STD_IOSTREAM
  virtual wxSTD ostream& SaveObject(wxSTD ostream& stream);
  virtual wxSTD istream& LoadObject(wxSTD istream& stream);
#else
  virtual wxOutputStream& SaveObject(wxOutputStream& stream);
  virtual wxInputStream& LoadObject(wxInputStream& stream);
#endif

  ewTemplateType GettemplateType() const;


  // Called by wxWidgets
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnExportDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool OnNewDocument();
  virtual bool OnCloseDocument();
  
  /** Prompts for saving if about to close a modified document. Returns true
  if ok to close the document (may have saved in the meantime, or set
  modified to false) */
  virtual bool OnSaveModified();
  
  /** Called by framework if created automatically by the default document
      manager: gives document a chance to initialise and (usually) create a view */
  virtual bool OnCreate(const wxString& path, signed int userflags);
	/** this method will resend the user flags into the document when the 
	document already exists and it is being re-used */
  virtual bool OnUserFlags( signed int WXUNUSED(userflags) ) { return 0; }
  
  /// 119334 LTXIde global undo and redo lists has 1 wxCommandProcessor in ewDocManager
  virtual ewCommandProcessor *OnCreateCommandProcessor();
  virtual ewCommandProcessor *GetCommandProcessor() const;  
  virtual void SetCommandProcessor(ewCommandProcessor *proc);

  /** Called after a view is added or removed. The default implementation
      deletes the document if this is there are no more views. */
  virtual void OnChangedViewList();
  
  virtual bool DeleteContents();
  
  virtual bool Draw(wxDC&);
  virtual bool IsModified() const { return m_documentModified; }
  virtual void Modify(bool mod) { m_documentModified = mod; }
  virtual bool IsSavedYet() const { return m_savedYet; } // expose this since derived classes
  virtual void SavedYet(bool sy) { m_savedYet = sy; }    // must use it
  
  virtual bool AddView(ewView *view);
  virtual bool RemoveView(ewView *view);
  wxList& GetViews() const { return (wxList&) m_documentViews; }
  ewView *GetFirstView() const;
  ewView *GetViewByWindow( wxWindow *win ); // VG
  
  virtual void UpdateAllViews(ewView *sender = (ewView *) NULL, wxObject *hint = (wxObject *) NULL);
  virtual void NotifyClosing();
  
  /// Remove all views (because we're closing the document)
  virtual bool DeleteAllViews();
  
  /// Other stuff
  virtual ewDocManager *GetDocumentManager() const;
  virtual ewDocTemplate *GetDocumentTemplate() const { return m_documentTemplate; }
  virtual void SetDocumentTemplate(ewDocTemplate *temp) { m_documentTemplate = temp; }
  
  /// Get title, or filename if no title, else [unnamed]
  virtual bool GetPrintableName(wxString& buf) const;
  
  /// Returns a window that can be used as a parent for document-related dialogs. Override if necessary.
  virtual wxWindow *GetDocumentWindow() const;

  virtual void RegisterObjects( ){} /// tells all views to register their objects
  virtual void UnregisterObjects(){} /// tells all views to unregister their objects

  virtual bool  OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2,
							   int16 message3, int16 message4, int16 message5);

  virtual void AppendText(const wxString& ){}// default does nothing

  /// returns the needs service state - TBD better as the services become available
  virtual bool NeedsService() { return m_needs_service;}
  /// set the needs service state - TBD better as the services become available
  virtual void SetNeedsService(bool needs) {m_needs_service = needs;}

};


// message hint to pass thru ewDocument::UpdateAllViews() to
// the ewView::OnUpdate() as the hint arg. the view can decide
// how to handle the hint message.
enum exVIEW_REASON
{
  exVIEW_REASON_NO = 0,    // we have no idea why the programmer sent this...
  exACTIVE_PANE_CHANGED,   // MEM 2009-03-17 the user selected a different pane, update menus & toolbar availablity
  exVIEW_REASON_GLOBAL_REFRESH,   // MEM 2009-09-10 Big hammer. EVERYTHING should be redrawn
  ewVIEW_REASON_END_OF_TEST,  // end of test message was received
  ewVIEW_REASON_SHOW_STATE, // recieved a show state client message
  ewVIEW_REASON_OBJ_STRUCT,  // new object, deleted object
  ewVIEW_REASON_OBJ_CHILD,  // children data changed (added/deleted/renamed)
  exVIEW_REASON_BRK_ANY,   // something in the session breakpoint database changed
  exVIEW_REASON_BRK_ADD,   // a breakpoint was added
  exVIEW_REASON_BRK_DEL,   // a breakpoint was deleted
  exVIEW_REASON_BRK_STATE, // a breakpoint state was changed
  exVIEW_REASON_TEST_NEW,     // New test is being viewed
  exVIEW_REASON_TEST_ANY,     // something in a test object changed
  exVIEW_REASON_TEST_STRUCT,  // structural change in a test object changed
  exVIEW_REASON_TEST_DATA,    // data value change in a test object changed
  exVIEW_REASON_PORT_DATA,  // data value in a test object ports changed
  exVIEW_REASON_PORT_ANY,  // something in a test object ports changed
  exVIEW_REASON_SETUP_NEEDS_REFRESH, // something happened that the setup objects need to be reread and redrawn
  exVIEW_REASON_INHERIT_STARTED, // test has been inherited
  exVIEW_REASON_INHERIT_COMPLETED, // test has been inherited
  exVIEW_REASON_BLOCK_MADE_LOCAL, // the blocks have been made local
  exVIEW_REASON_PORTDEF_MADE_LOCAL, // the port definitions have been made local
  exVIEW_REASON_TEST_MADE_LOCAL, // the whole test has been made local

  exVIEW_REASON_FUNC_CALL_STRUCT,  // structural change in a function call object changed
  exVIEW_REASON_FUNC_CALL_DATA,    // data value change in a function call object changed					       
  exVIEW_REASON_WAFER_DESCRIPTOR_STRUCT,  // structural change in a wafer descriptor object changed
  exVIEW_REASON_WAFER_DESCRIPTOR_DATA,    // data value change in a wafer descriptor object changed    	
  exVIEW_REASON_BIN_STRUCT,  // structural change in a wafer descriptor object changed
  exVIEW_REASON_BIN_DATA,    // data value change in a wafer descriptor object changed
  exVIEW_REASON_GDT_ANY,   // something in a gdt object changed
  exVIEW_REASON_TEXT_ANY,  // something in a text editor changed
  exVIEW_REASON_DEBUGGER_ANY, // something in the debugger changed
  exVIEW_REASON_BROWSER_ANY,  // something in the browser changed
  exVIEW_REASON_CONFIG_ANY,  // something in the configuration changed
  exVIEW_REASON_DISPLAY_MODE, // the display mode changed
  exVIEW_REASON_COMPILE_STATUS, // a compilation operation completed update what you need to for this.
  exVIEW_REASON_APPLIB_ANY, // a way to kick the application library
  exVIEW_REASON_RESET_START, // 128222 add reset messages for views
  exVIEW_REASON_RESET_END, // 128222 add reset messages for views
  exVIEW_REASON_LAST       // EOM.
};

/** @class ewView

 The ewView class can be used to model the viewing and editing components of
 an application's data. It is part of the document/view framework 
 supported by EW, wxWidgets, and cooperates with the ewDocument, ewDocTemplate 
 and ewDocManager classes. */
class WXDLLEXPORT ewView: public wxEvtHandler
{
private:
  DECLARE_ABSTRACT_CLASS(ewView)
  DECLARE_NO_COPY_CLASS(ewView)

protected:
  ewDocument* m_viewDocument; /**< The document associated with this view. 
   There may be more than one view per document, but there can never be 
   more than one document for one view. */
  wxWindow* m_viewWindow; ///< Frame associated with the view, if any.
  wxString m_viewTypeName; /**< The view type name given to the wxDocTemplate 
   constructor, copied to this variable when the view is created. Not 
   currently used by the framework. */

  virtual void ChangeAuiTitle( const wxString & ) { ; } ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ) { ; } ///< for aui gui changes

public:
  ewView();
  ~ewView();
  
  ewDocument *GetDocument() const { return m_viewDocument; }
  virtual void SetDocument(ewDocument *doc);
  
  wxString GetViewName() const { return m_viewTypeName; }
  void SetViewName(const wxString& name) { m_viewTypeName = name; };
  
  wxWindow *GetWindow() const { return m_viewWindow; }
  void SetWindow(wxWindow *window) { m_viewWindow = window; }

  // get the view's set of menu handles that it can support at the moment
  virtual exIdHandles GetMenuHandles();

   // get the view's set of toolbar handles that it can support at the moment
  virtual exIdHandles GetToolbarHandles();

  /// for views that are responsible for managing base symbols, It should return
  /// its managed object here
  virtual BaseSymbol * GetBaseSymbol() { return NULL;}

 // ask the view if it can handle this menu id. Returns false if
  // unable to handle it, returns true if the view can handle it.
  // derived classes should look at the id and the state of their data
  // to make this determination
  virtual bool CanHandleMenu(int id) {return false;}

  virtual void OnActivateView(bool activate, ewView *activeView, ewView *deactiveView);
  virtual void OnDraw(wxDC *dc) = 0;
  virtual void OnPrint(wxDC *dc, wxObject *info);
  virtual void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  virtual void OnClosingDocument() {}
  virtual void OnChangeFilename();
   
  /// Called by framework if created automatically by the default document
  /// manager class: gives view a chance to initialise
  virtual bool OnCreate(ewDocument *WXUNUSED(doc),signed int WXUNUSED(userflags));
	/** this method will resend the user flags into the document when the 
	document already exists and it is being re-used */
  virtual bool OnUserFlags( signed int WXUNUSED(userflags) ) { return 0; }
  
  /// Checks if the view is the last one for the document; if so, asks user
  /// to confirm save data (if modified). If ok, deletes itself and returns true.
  virtual bool Close(bool deleteWindow = true);
  
  /// Override to do cleanup/veto close
  virtual bool OnClose(bool deleteWindow);
  
  /// Extend event processing to search the document's event table
  virtual bool ProcessEvent(wxEvent& event);
  
  /// A view's window can call this to notify the view it is (in)active.
  /// The function then notifies the document manager.
  virtual void Activate(bool activate);
  
  ewDocManager *GetDocumentManager() const
    { return m_viewDocument->GetDocumentManager(); }
  
   virtual wxPrintout *OnCreatePrintout();

  // virtual void GotoLine(int ) { ; } ///< API to goto a line number in an editor

   // event handlers should not be virtual. Julian said so.
   void OnFind(wxFindDialogEvent & ); // find event handlers 3-15-07 VG
   void OnCommand(wxCommandEvent & ); // other event handler for view specific actions 3/16/07 VG
};



/** @class ewDocTemplate

 The ewDocTemplate class is used to model the relationship between a
 document class and a view class. It represents user interface (and other)
 properties of documents and views.  

 It handle files and unison/enVision objects, and services
 
*/
class WXDLLEXPORT ewDocTemplate: public wxObject
{
  friend class WXDLLEXPORT ewDocManager;

private:
  DECLARE_CLASS(ewDocTemplate)
  DECLARE_NO_COPY_CLASS(ewDocTemplate)  

protected:
  signed int m_flags;            ///< The flags passed to the constructor.
  ewTemplateType m_type;   ///< type of template ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
  wxString m_description;  ///< A short description of this template.
  wxString m_defaultExt;   ///< The default extension for files of this type. for objects, it is the ev_type name, for
                           ///< services, it is the name of the service
  wxString m_fileFilter;   ///< The file filter (such as *.txt) to be used in file selector dialogs. Unused for obj,services. 
  wxString m_directory;    ///< The default directory for files of this type. Unused for obj,services.
  wxString m_docTypeName;  ///< The named type of the document associated with this template. For objects it is the
                           ///< ev_type name, services, the name of the service
  wxString m_viewTypeName; ///< The named type of the (first) view associated with this template.
  ewDocManager* m_documentManager; ///< A pointer to the document manager for which this template was created.  
  wxClassInfo* m_docClassInfo; ///< Run-time class information that allows document instances to be constructed dynamically.
  wxClassInfo* m_viewClassInfo; ///< Run-time class information that allows view instances to be constructed dynamically.
  int m_ExtNumber; ///< objects, services can encode the Extension name into a number for internal use 
  int *m_menuEnables;  ///< declared menu items needed for this type
  int m_document_history; ///< which document history should this item be logged

  bool m_canReOpen; ///< flag that is checked for closing in the middle of a session

  /// Called by CreateDocument and CreateView to create the actual document/view object.
  /// By default uses the ClassInfo provided to the constructor. Override these functions
  /// to provide a different method of creation.
  virtual ewDocument *DoCreateDocument();
  virtual ewView *DoCreateView();
  
public:
  /// Associate document and view types. They're for identifying what view is
  /// associated with what template/document type
  ewDocTemplate(ewDocManager *manager,
                const ewTemplateType type, ///< ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
		const wxString& descr,     ///< A short description of template
		const wxString& filter,    ///< The file filter (such as *.txt), unsed for obj & servs
		const wxString& dir,       ///< The default directory for files , unused for obj,servs.
		const wxString& ext,       ///< The default extension for files of this type ( .cpp ) 
		                           ///<   for objects, it is the ev_type name
                                           ///<   for services, it is the name of the service
		const wxString& docTypeName, 
		const wxString& viewTypeName,
		wxClassInfo *docClassInfo = (wxClassInfo *) NULL,
		wxClassInfo *viewClassInfo = (wxClassInfo *)NULL,
    bool canRepen = true,
		signed int flags = ewTEMPLATE_VISIBLE,
    int docHistoryId = wxNOT_FOUND, ///< do not log this by default
		int *menuEnables = NULL );  ///< template creation flags
  
  ~ewDocTemplate();

  int GetHistoryId() {return m_document_history;}
  /// By default, these two member functions dynamically creates document and
  /// view using dynamic instance construction. Override these if you need a
  /// different method of construction.
  virtual ewDocument *CreateDocument(const wxString& path, const ewContext *context,  const signed int userflags = 0);
  virtual ewView *CreateView(ewDocument *doc, signed int userflags = 0);
  virtual bool CanReOpen() {return m_canReOpen;} ///< can this document open/close/open etc through out a session?
  
  /// Helper method for CreateDocument; also allows you to do your own document creation
  virtual bool InitDocument(ewDocument* doc, const ewContext* context, const wxString& path, signed int userflags = 0);
  
  ewTemplateType GettemplateType() const { return m_type; }
  wxString GetDefaultExtension() const { return m_defaultExt; }
  wxString GetDescription() const { return m_description; }
  wxString GetDirectory() const { return m_directory; };
  ewDocManager *GetDocumentManager() const { return m_documentManager; }
  void SetDocumentManager(ewDocManager *manager) { m_documentManager = manager; }
  wxString GetFileFilter() const { return m_fileFilter; };
  signed int GetFlags() const { return m_flags; };
  virtual wxString GetViewName() const { return m_viewTypeName; }
  virtual wxString GetDocumentName() const { return m_docTypeName; }
  virtual int GetExtensionNumber() const { return m_ExtNumber; };
  
  void SetFileFilter(const wxString& filter) { m_fileFilter = filter; };
  void SetDirectory(const wxString& dir) { m_directory = dir; };
  void SetDescription(const wxString& descr) { m_description = descr; };
  void SetDefaultExtension(const wxString& ext) { m_defaultExt = ext; };
  void SetFlags(signed int flags) { m_flags = flags; };
  void SetExtensionNumber( int extnum ) { m_ExtNumber = extnum; };
  
  bool IsVisible() const; ///< can appear in file, object browsers
#ifdef UNUSED_IDE_LIB_CODE
  bool IsSave() const; ///< has the ability to save contents
#endif // UNUSED_IDE_LIB_CODE
  bool IsNew() const;  ///< this type can be created
  bool IsWritable() const; //< this type is not readonly
 
  wxClassInfo* GetDocClassInfo() const { return m_docClassInfo; }
  wxClassInfo* GetViewClassInfo() const { return m_viewClassInfo; }
  
  virtual bool FileMatchesTemplate(const wxString& path);  
  virtual bool ExtMatchesTemplate(const wxString& extn );  

#ifdef UNUSED_IDE_LIB_CODE
  int *GetMenuEnables();
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void SetMenuEnables( int *);
#endif // UNUSED_IDE_LIB_CODE
};



/** @class ewDocManager

 The ewDocManager class is part of the document/view framework supported by 
 wxWidgets, and cooperates with the ewView, ewDocument and ewDocTemplate classes.
 One object of this class may be created in an application, to manage all
 the templates and documents. */
class WXDLLEXPORT ewDocManager: public wxEvtHandler
{
protected:
  signed int m_flags; ///< Stores the flags passed to the constructor.
  int m_defaultDocumentNameCounter; ///< Stores the integer to be used for the next default document name.
  int m_maxDocsOpen; ///< Stores the maximum number of documents that can be opened before existing documents are closed. By default, this is 10,000.
  wxList m_docs; ///< A list of all documents.
  wxList m_templates; ///< A list of all document templates.
  ewView* m_currentView; ///< The currently active view.
  ArrayOfDocHistory m_open_doc_histories; ///< array of ewDocHistory*. One for each Panel menu we handle
 // ewDocHistory* m_fileHistory; ///< A pointer to an instance of ewDocHistory, which manages the history of recently-visited files on the File menu.
 
  wxString m_lastDirectory; ///< The directory last selected by the user when opening a file.
  static ewDocManager* sm_docManager;  ///< doc manager singleton
  bool m_backupfiles; ///< create backup file when (writable) doc is loaded
  ex_menubar_manager *m_menumgr; ///< pointer to the menubar manager
  ex_toolbar_manager *m_tbmgr; ///< pointer to the toolbar manager
#ifdef UNUSED_IDE_LIB_CODE
  ex_contextmenu_manager *m_contextmgr; ///< pointer to context menu manager 
#endif // UNUSED_IDE_LIB_CODE
  unsigned char m_ewdvdebug; ///< ewDocView debug bits

  ewCommandProcessor* m_commandProcessor; ///< 119334 LTXIde global undo and redo lists 
  wxPageSetupDialogData* m_pageSetupDialogData; ///< User preferences for printing
  wxPrintData* m_printData; ///< User preferences for printing

  DECLARE_EVENT_TABLE()
  DECLARE_DYNAMIC_CLASS(ewDocManager)
  DECLARE_NO_COPY_CLASS(ewDocManager)

  exIdHandles  getActiveTBMenuHandles(); ///< hack to get the menu ids for the currently visible toolbars
  exIdHandles getViewMenuHandles(); ///< query all view as to what menu ids to set
  exIdHandles getViewToolbarHandles(); ///< query all view as to what toolbar ids to set

  /// assumes that the document is already open. 
  void activateDocument(ewDocument * the_document);
  bool namesMatch(const wxString& f1, const wxString& f2);

public:
  ewDocManager(signed int flags = wxDEFAULT_DOCMAN_FLAGS, 
	       bool initialize = true, 
	       unsigned int wid = 0 );
  ~ewDocManager();
  
  virtual bool Initialize();
  virtual void UpdateMenu(); ///< query menu manager, all views for the set of menus
  virtual void UpdateToolbars(); ///< query toolbar manager, all views for the set of toolbar buttons

  /// Handlers for common user commands
  void OnFileClose(wxCommandEvent& event);
  void OnFileCloseAll(wxCommandEvent& event);
  void OnFileNew(wxCommandEvent& event);
  void OnFileOpen(wxCommandEvent& event);
  void OnObjectNew(wxCommandEvent& event); // 116488 UTL_UTest work
  void OnObjectOpen(wxCommandEvent& event);
  void OnFileRevert(wxCommandEvent& event);
  void OnFileSave(wxCommandEvent& event);
  void OnFileSaveAs(wxCommandEvent& event);
  void OnFileExport(wxCommandEvent& event);
  void OnPrint(wxCommandEvent& event);
  void OnPreview(wxCommandEvent& event);
  void OnPageSetup(wxCommandEvent& event);
  void OnUndo(wxCommandEvent& event);
  void OnRedo(wxCommandEvent& event);
  
  void OnFind(wxFindDialogEvent& event);      // find event handlers 3-15-07 VG
  
  /// Handlers for UI update commands
  void OnUpdateFileOpen(wxUpdateUIEvent& event);
  void OnUpdateFileClose(wxUpdateUIEvent& event);
  void OnUpdateFileRevert(wxUpdateUIEvent& event);
  void OnUpdateFileNew(wxUpdateUIEvent& event);
  void OnUpdateFileSave(wxUpdateUIEvent& event);
  void OnUpdateFileSaveAs(wxUpdateUIEvent& event);
  void OnUpdateFind(wxUpdateUIEvent& event);
  void OnUpdateUndo(wxUpdateUIEvent& event);
  void OnUpdateRedo(wxUpdateUIEvent& event);
  
  void OnUpdatePrint(wxUpdateUIEvent& event);
  void OnUpdatePreview(wxUpdateUIEvent& event);
  void OnUpdatePrintSetup(wxUpdateUIEvent& event);

  /// Limit Table related methods

#ifdef UNUSED_IDE_LIB_CODE
  void OnLimitTableNew (wxCommandEvent& event);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void OnLimitTableOpen(wxCommandEvent& event);
#endif // UNUSED_IDE_LIB_CODE

  /// Extend event processing to search the view's event table
  virtual bool ProcessEvent(wxEvent& event);
  
  /// called when file format detection didn't work, can be overridden to do something in this case
  virtual void OnOpenFileFailure() { }
  
  virtual bool CreateDocument(const wxString& path, const ewContext *context = NULL, signed int flags = 0, signed int userflags = 0); ///< file based document
  virtual ewDocument *CreateService(const wxString& servicename, signed int flags = 0, signed int userflags = 0); ///<service based document
  virtual bool CreateObject(const wxString& objectname, const ewContext *context = NULL, signed int flags = 0, signed int userflags = 0);  ///< object based document
  virtual bool IsOpen(const wxString& name, const ewContext * context, bool activateIfFound, int& where);

  virtual ewView *CreateView(ewDocument *doc, signed int flags = 0);
  virtual void DeleteTemplate(ewDocTemplate *temp, signed int flags = 0);
  virtual bool FlushDoc(ewDocument *doc);
  virtual ewDocTemplate *MatchTemplate(const wxString& path);
  virtual wxArrayInt SelectDocumentPath(ewDocTemplate **templates,
          int noTemplates, wxArrayString& path, signed int flags, bool save = false);

  virtual int SelectObject(wxArrayString& path, bool acceptsMulitple);
  virtual ewDocTemplate *SelectObjectType(ewDocTemplate **templates,
					  int noTemplates, bool sort = false); // 116488 
  virtual ewDocTemplate *SelectDocumentType(ewDocTemplate **templates,
					    int noTemplates, bool sort = false);
  virtual ewDocTemplate *SelectViewType(ewDocTemplate **templates,
					int noTemplates, bool sort = false);
  virtual int FindTemplateForName(const wxString& path);
  virtual ewDocTemplate *FindTemplateForExt(const wxString& path);
  virtual int FindTemplateForObject(const wxString& path); // 116488
  
  void AssociateTemplate(ewDocTemplate *temp);
  void DisassociateTemplate(ewDocTemplate *temp);
  
  ewDocument *GetCurrentDocument() const;

  int GetCount() {return m_docs.GetCount();}
  wxList::compatibility_iterator GetDocumentNode(int item) {return m_docs.Item(item);}

  void SetMaxDocsOpen(int n) { m_maxDocsOpen = n; }
  int GetMaxDocsOpen() const { return m_maxDocsOpen; }

  /// get a list of the open file documents
  void GetOpenServiceDocuments(wxList& docList);
  void GetOpenFileDocuments(wxList& docList);
  void GetOpenObjectDocuments(wxList& docList);


  /// Add and remove a document from the manager's list
  void AddDocument(ewDocument *doc);
  void RemoveDocument(ewDocument *doc);
  
  /// closes all currently open documents
  bool CloseDocuments(bool force = true);
  
  /// closes the specified document
  bool CloseDocument(ewDocument* doc, bool force = false);
  
  // SPR 142131 2012-04-23 MEM Added so that we can close a document if
  // it matches the BaseSymbol. This is needed for when we get a delete
  // of an object that we are showing in the editor. Mainly, this happens
  // when you delete items in the FlowTool.
  // bool CloseDocument(BaseSymbol* bs); is now QuitDocument
  bool QuitDocument(BaseSymbol* bs); // 146032 MEM 01-22-2013 renamed because I want it CLEAR that the bs is dead. Don't talk to it!
  bool QuitDocuments(); // cycles through the open object documents and closes any that say their basesymbols aren't valid.

  /// Clear remaining documents and templates
  bool Clear(bool force = true);
  
  /// Views or windows should inform the document manager when a
  /// view is going in or out of focus
  virtual void ActivateView(ewView *view, bool activate = true);
  virtual ewView *WindowToView(wxWindow *window ); // lut utility VG
  virtual ewView *GetCurrentView() const;
  
  wxList& GetDocuments() { return m_docs; }
  wxList& GetTemplates() { return m_templates; }
  
  /// Make a default document name
  virtual bool MakeDefaultName(wxString& buf);
  
  /// Make a frame title (override this to do something different)
  virtual wxString MakeFrameTitle(ewDocument* doc);
  
  virtual ewDocHistory *OnCreateFileHistory(const wxString& configString);
  virtual ewDocHistory *GetFileHistory(int which) const { return m_open_doc_histories.GetCount() > which ? m_open_doc_histories[which] : NULL; }
   
  /// File history management
  virtual void AddFileToHistory(int which, const wxString& file);
  virtual void AddObjectToHistory(int which, const wxString& name, ewObjectServiceType objtype=ewOS_UNKNOWN );
  virtual void RemoveFileFromHistory(int which, size_t i);
  virtual size_t GetHistoryFilesCount(int which) const;
  virtual wxString GetHistoryFile( int which, size_t i) const;
  virtual wxString GetHistoryFileById( int which, wxWindowID ) const; // VG
  virtual ewDocHistory* GetHistory(int which) const;
  virtual void FileHistoryUseMenu( int which, wxMenu *menu, size_t num = 9, wxWindowID idbase = wxID_FILE1 );
  virtual void FileHistoryRemoveMenu( int which, wxMenu *menu);
  virtual void FileHistoryLoad( int which, wxConfigBase& config);
  virtual void FileHistorySave( int which, wxConfigBase& config);
  virtual void FileHistorySaveAll ( wxConfigBase& config );
  
  virtual void FileHistoryAddFilesToMenu(int which);
  virtual void FileHistoryAddFilesToMenu(int which, wxMenu* menu);
  virtual const wxPageSetupDialogData *GetPageSetupData() { return m_pageSetupDialogData;};
  virtual const wxPrintData *GetPrintData() { return m_printData;};
  
  
  /// Get the current document manager
  static ewDocManager* GetDocumentManager() { return sm_docManager; }
  
  virtual void CreateBackupFiles ( bool value ) { m_backupfiles = value; }
  void DoBackupFile ( const wxString& file, const wxString& ext = ".bak" );
  virtual bool GetBackupFiles (); // 125418 do save backup integration

  /// menubar and toolbar managers
  void SetMenuManagers ( ex_menubar_manager *,
			 ex_toolbar_manager *,
			 ex_contextmenu_manager * ); 
  
  ex_menubar_manager *GetMenuManager() { return m_menumgr; }
  ex_toolbar_manager *GetToolbarManager() { return m_tbmgr; }
#ifdef UNUSED_IDE_LIB_CODE
  ex_contextmenu_manager *GetContextMenuManager() { return m_contextmgr; }
#endif // UNUSED_IDE_LIB_CODE

  void RegisterObjects();  /// tells all documents to register their objects
  void UnregisterObjects(); /// tells all documents to unregister their objects

  unsigned char GetEwdvDebug() const; ///< returns internal debugging value
  void SetEwdvDebug(unsigned char); ///< sets the internal debugging value

  virtual ewDocument *FindDocument( const wxString& name, ewTemplateType optionaltype = ewDOCVIEW_ANY );

  // 119334 LTXIde global undo and redo lists
  virtual ewCommandProcessor *OnCreateCommandProcessor();
  virtual ewCommandProcessor *GetCommandProcessor() { return m_commandProcessor; }
  virtual int ConfigureCommandProcessor( wxMenu* menu, int undo_id = wxID_UNDO, int redo_id = wxID_REDO );
  virtual bool OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2,
							   int16 message3, int16 message4, int16 message5);

  virtual void UpdateAllViews( wxObject *hint = (wxObject *) NULL); // hints are really exVIEW_REASONs
  virtual void SetFileHistoryViewMode( ewFilenameViewType ); // file view in history (file menu)

  // Detect externaly modified documents
  virtual bool DetectExternalyModifiedDocs(bool& detectedExternalMod, bool allowRefresh = true); // 2012-04-17 MEM 142201
};


/** @class ewDocPrintout

 This class encapsulates the functionality of printing out an application 
 document. A new class must be derived and members overridden to respond to calls
 such as OnPrintPage and HasPage. Instances of this class are passed to 
 wxPrinter::Print or a wxPrintPreview object to initiate printing or previewing.
 Provides simple default printing facilities */
class WXDLLEXPORT ewDocPrintout : public wxPrintout
{
private:
  DECLARE_DYNAMIC_CLASS(ewDocPrintout)
  DECLARE_NO_COPY_CLASS(ewDocPrintout)

protected:
  ewView* m_printoutView;
  
public:
  ewDocPrintout(ewView *view = (ewView *) NULL, const wxString& title = wxT("Printout"));
  bool OnPrintPage(int page);
  bool HasPage(int page);
  bool OnBeginDocument(int startPage, int endPage);
  void GetPageInfo(int *minPage, int *maxPage, int *selPageFrom, int *selPageTo);
  virtual ewView *GetView() { return m_printoutView; }  
};


 
// ----------------------------------------------------------------------------
// ewCommand: a single command capable of performing itself
// ----------------------------------------------------------------------------

class WXDLLEXPORT ewCommand : public wxObject
{
private:
    DECLARE_CLASS(ewCommand)

protected:
    bool     m_canUndo;
    wxString m_commandName;
public:
    ewCommand(bool canUndoIt = false, const wxString& name = wxEmptyString);
    virtual ~ewCommand(){}

    // Override this to perform a command
    virtual bool Do() = 0;

    // Override this to undo a command
    virtual bool Undo() = 0;

    virtual bool CanUndo() const { return m_canUndo; }
    virtual wxString GetName() const { return m_commandName; }
};

// ----------------------------------------------------------------------------
// ewCommandProcessor: ewCommand manager
// ----------------------------------------------------------------------------

class WXDLLEXPORT ewCommandProcessor : public wxObject
{
private:
    DECLARE_DYNAMIC_CLASS(ewCommandProcessor)
    DECLARE_NO_COPY_CLASS(ewCommandProcessor)

protected:
 
    int           m_maxNoCommands;
    wxList        m_commands;
    wxList::compatibility_iterator m_currentCommand, m_lastSavedCommand;
    wxMenu*       m_commandEditMenu;
 
    wxString      m_undoAccelerator;
    wxString      m_redoAccelerator;

    int m_undo_menu_id; // 119334 allow for using custom menu ids
    int m_redo_menu_id; // 119334

    // for further flexibility, command processor doesn't call ewCommand::Do()
    // and Undo() directly but uses these functions which can be overridden in
    // the derived class
    virtual bool DoCommand(ewCommand& cmd);
    virtual bool UndoCommand(ewCommand& cmd);

public:
    // if max number of commands is -1, it is unlimited
    ewCommandProcessor(int maxCommands = -1);
    virtual ~ewCommandProcessor();

    // Pass a command to the processor. The processor calls Do(); if
    // successful, is appended to the command history unless storeIt is false.
    virtual bool Submit(ewCommand *command, bool storeIt = true);

    // just store the command without executing it
    virtual void Store(ewCommand *command);

    virtual bool Undo();
    virtual bool Redo();
    virtual bool CanUndo() const;
    virtual bool CanRedo() const;

    // Initialises the current command and menu strings.
    virtual void Initialize();

    // Sets the Undo/Redo menu strings for the current menu.
    virtual void SetMenuStrings();

    // Gets the current Undo menu label.
    wxString GetUndoMenuLabel() const;

    // Gets the current Undo menu label.
    wxString GetRedoMenuLabel() const;

     // Call this to manage an edit menu.
    void SetEditMenu(wxMenu *menu) { m_commandEditMenu = menu; }
    wxMenu *GetEditMenu() const { return m_commandEditMenu; }
 
    // command list access
    wxList& GetCommands() { return m_commands; }
    const wxList& GetCommands() const { return m_commands; }
    ewCommand *GetCurrentCommand() const
    {
        return (ewCommand *)(m_currentCommand ? m_currentCommand->GetData() : NULL);
    }
    int GetMaxCommands() const { return m_maxNoCommands; }
    virtual void ClearCommands();

    // Has the current project been changed?
    virtual bool IsDirty() const
    {
        return m_currentCommand && (m_lastSavedCommand != m_currentCommand);
    }

    // Mark the current command as the one where the last save took place
    void MarkAsSaved()
    {
        m_lastSavedCommand = m_currentCommand;
    }


    // By default, the accelerators are "\tCtrl+Z" and "\tCtrl+Y"
    const wxString& GetUndoAccelerator() const { return m_undoAccelerator; }
    const wxString& GetRedoAccelerator() const { return m_redoAccelerator; }

    void SetUndoAccelerator(const wxString& accel) { m_undoAccelerator = accel; }
    void SetRedoAccelerator(const wxString& accel) { m_redoAccelerator = accel; }

    virtual void SetCustomMenuIds ( int undo_id = wxID_UNDO, int redo_id = wxID_REDO );
    virtual int GetUndoMenuId() { return m_undo_menu_id; }
    virtual int GetRedoMenuId() { return m_redo_menu_id; }


};

// #######
// #        #####      #     #####   ####   #####   #    #   ####   #####   #    #  ####
// #        #    #     #       #    #    #  #    #  #    #  #    #  #    #  #   #  #
// #####    #    #     #       #    #    #  #    #  #    #  #    #  #    #  ####    ####
// #        #    #     #       #    #    #  #####   # ## #  #    #  #####   #  #        # 
// #        #    #     #       #    #    #  #   #   ##  ##  #    #  #   #   #   #  #    #
// #######  #####      #       #     ####   #    #  #    #   ####   #    #  #    #  ####
//
// #          #     #####  ######
// #          #       #    #
// #          #       #    #####
// #          #       #    #
// #          #       #    #
// ######     #       #    ###### (r)


class ex_base_menu_manager;
class ex_base_menu;
class ex_base_entry;
 
#define EX_PATTR_DIRTY 0x01    ///< the entry/menu has unprocessed changes
#define EX_PATTR_LOCK  0x02    ///< the entry/menu is not 
#define EX_PATTR_ROLBL 0x04    ///< can not edit the label/mnemonic (or acc) 
#define EX_PATTR_SPARE1 0x08   ///< uncommitted
#define EX_PATTR_TBTEXTU 0x10  ///< toolbar shows text under icon
#define EX_PATTR_TBTEXTR 0x20  ///< toolbar shows text to right of icon
#define EX_PATTR_TBICON  0x40  ///< toolbar shows bitmap
#define EX_PATTR_SPARE2 0x80   ///< uncommitted

 
enum ewEntryType ///< type of entry in menu,toolbars
{
  eweSEPARATOR,  ///< separator 
  eweBUTTON,     ///< button
  eweTOGGLE,     ///< toggle (check button)
  eweRADIO,      ///< radio button
  eweCASCADE,    ///< cascade menu (menus only)
  eweCHOICE,     ///< choice (tb only)
  eweLABEL,      ///< label (tb only)
  eweTEXT,       ///< text (tb only)
  ewCUSTOM       ///< some custom control (unimplemented)
};


extern const char * ex_entry_typenames[];
extern const ewEntryType eweGetType ( const wxString & );

enum ewMenuType ///< types of containers  
{
  ewmPULLMENU,      ///< pulldown menu in menubar
  ewmTEARMENU,      ///< tearoff menu
  ewmSUBMENU,       ///< submenu from PULL,TEAR,CONTEXT menus
  ewmCONTEXTMENU,   ///< general control context menu
  ewmTOOLBAR,       ///< toolbar
  ewmMENU_MGR,      ///< menubar wrapper
  ewmTOOLBAR_MGR,   ///< toolbar container
  ewCONTEXTMENU_MGR ///< context menu container
};

extern const char *ex_menu_typenames[];
#ifdef UNUSED_IDE_LIB_CODE
extern const ewMenuType ewmGetType ( const wxString &  );
#endif // UNUSED_IDE_LIB_CODE
 
// this class will work for the menu entry and toolbar 
// entry, only because it is only used for entry
// construction, and then as a data repository
class ex_base_entry       // data used in the menus, toolbars 
{
 protected :
  ex_base_menu *m_parent; ///< internal - where it lives
  void *m_clientdata;     ///< client data
  int m_id;               ///< internal - ID in wxWidgets
  int m_submenuid;        ///< ID of the submenu, if used
  ewEntryType m_entrytype; ///< type of entry
  wxString m_label;       ///< menu label (not used in toolbar)
  wxString m_accelerator; ///< menu accelerator
  wxString m_bitmap;      ///< name of the bitmap or art provider name
  wxString m_help;        ///< help string
  char m_mnemonic;        ///< menu mnemonic 
  char m_enable;          ///< cached enable state 0=disable, 1=enable
  char m_checked;         ///< cached checked state 0=0ff, 1=set
  char m_shown;           ///< is entry shown in a menu  0=no, 1=yes
  char m_public_attr;     ///< user accessable attributes
  char m_private_attr;    ///< internal attrs
 public:
  ex_base_entry();
  virtual ~ex_base_entry();
  ex_base_entry ( const ex_base_entry &other );
  ex_base_entry& operator=(const ex_base_entry &other);
  // setters
  virtual void set_parent (ex_base_menu *paren) { m_parent = paren; }
  virtual void set_clientdata ( void* id ) { m_clientdata = id; }
  virtual void set_id ( int id ) { m_id = id; }
  virtual void set_submenuid ( int id ) { m_submenuid = id; }
  virtual void set_entrytype ( ewEntryType id ) { m_entrytype = id; }
  virtual void set_label (const wxString &str ) { m_label = str; }
  virtual void set_mnemonic ( char mn ) { m_mnemonic = mn; }
  virtual void set_accelerator (const wxString &str ) { m_accelerator = str; }
  virtual void set_bitmap (const wxString &str ) { m_bitmap = str; }
  virtual void set_shown ( int id) { m_shown = (char)id; }
  virtual void set_enable ( int id ) { m_enable = (char)id; }
  virtual void set_checked ( int id ) { m_checked = (char)id; }
  virtual void set_help (const wxString &str ) { m_help = str; }
  virtual void set_attributes ( char id ) { m_public_attr = id; }
  virtual void set_private_attr ( char id ) { m_private_attr = id; }
  virtual void set_dirty() { m_private_attr |= EX_PATTR_DIRTY; }
  virtual void reset_dirty() { m_private_attr = m_private_attr & ~EX_PATTR_DIRTY; }

  //getters
  virtual ex_base_menu *get_parent() const { return m_parent; }
  virtual void* get_clientdata() { return m_clientdata; }
  virtual int get_id() const { return m_id; }
  virtual int get_submenuid() const { return m_submenuid; }
  virtual ewEntryType get_entrytype() { return m_entrytype; }
  virtual wxString get_entrytype_name() { return ex_entry_typenames[(int)m_entrytype]; }
  virtual wxString get_label() { return m_label; }
  virtual wxString get_accelerator() { return m_accelerator; }
  virtual wxString get_bitmap() { return m_bitmap; }
  virtual char get_mnemonic () const {return  m_mnemonic; }
  virtual char get_attributes() const { return m_public_attr; }
  virtual char get_private_attr() const { return m_private_attr; }
  virtual int get_shown()  const{ return (int)m_shown; }
  virtual int get_enable() const { return (int)m_enable; }
  virtual int get_checked() const { return (int)m_checked; }
  virtual wxString get_help() { return m_help; }
  virtual int get_dirty() { return (m_private_attr & EX_PATTR_DIRTY); }
  virtual void edit_keys ( const wxString &label, char mn, const wxString &acc )
  {
    m_label = label; m_mnemonic = mn; m_accelerator = acc; set_dirty();
  }
  
  //serialize
  virtual void save_xml ( FILE * );
};

class ex_base_menu
{
 protected :
  ex_base_menu_manager *m_parent; ///< parent it lives in
  int m_id;             ///< ID in wxWidgets
  ewMenuType m_entrytype; ///< type of entry (menu,toolbar)
  wxString m_label;     ///< menubar label 
  char m_mnemonic;      ///< menubar mnemonic mnemonic
  char m_enable;        ///< cached enable state
  char m_shown;         ///< is toolbar shown
  char m_public_attr;   ///< user feature flags
  char m_private_attr;  ///< programmer feature flags
  wxWindow *m_wwid;     ///< wxwindows window id
  PointerKeeper <ex_base_entry> m_entries; 

 public :
#ifdef UNUSED_IDE_LIB_CODE
  ex_base_menu();
#endif // UNUSED_IDE_LIB_CODE
  ex_base_menu( const wxString &menulabel,
		int id = wxID_ANY,
		char mnemonic = '\0',
		ewMenuType menutype = ewmPULLMENU,
		ex_base_menu_manager *parent = NULL,
		int flags = 0 );
  virtual ~ex_base_menu();
  virtual int num() const;

  //setters
  virtual void set_parent ( ex_base_menu_manager *paren) { m_parent = paren; }
  virtual void set_id ( int id ) { m_id = id; }
  virtual void set_entrytype (ewMenuType id ) { m_entrytype = id; }
  virtual void set_label (const wxString &str ) { m_label = str; }
  virtual void set_mnemonic ( char mn ) { m_mnemonic = mn; }
  virtual void set_enable ( int id ) { m_enable = (char)id; }
  virtual void set_shown (int id) { m_shown = (char)id; }
  virtual void set_attributes ( char id ) { m_public_attr = id; }
  virtual void set_private_attr ( char id ) { m_private_attr = id; }
  virtual void set_wwid ( wxWindow *id ) { m_wwid = id; }
  virtual void set_dirty() { m_private_attr |= EX_PATTR_DIRTY; }
  virtual void reset_dirty() { m_private_attr = m_private_attr & ~EX_PATTR_DIRTY; }

  //getters
  virtual ex_base_menu_manager *get_parent() { return m_parent; }
  virtual int get_id() const { return m_id; }
  virtual ewMenuType get_entrytype() { return m_entrytype; }
  virtual wxString get_entrytype_name() { return ex_menu_typenames[(int)m_entrytype]; }
  virtual wxString get_label() { return m_label; }
  virtual char get_mnemonic() const {return m_mnemonic; }
  virtual int get_enable() const { return (int)m_enable; }
  virtual int get_shown()  const{ return (int)m_shown; }
  virtual char get_attributes() const { return m_public_attr; }
  virtual char get_private_attr() const { return m_private_attr; }
  virtual wxWindow *get_wwid() { return m_wwid; }
  virtual int get_dirty() { return (m_private_attr & EX_PATTR_DIRTY); }

  //entry ops
  virtual ex_base_entry *get_entry( int );
  virtual ex_base_entry *clone_entry(int);
  virtual void delete_entry( int );
  virtual void insert_entry ( int, ex_base_entry * );
  virtual void add_entry ( int, ex_base_entry * );
  virtual void append_entry ( ex_base_entry * );
  virtual int move_entry ( int from, int to );
  virtual ex_base_entry *find_entry( const wxString & );

  // editor access 
  virtual wxString get_entry_label( int );
  virtual wxString get_entry_accelerator( int );
  virtual wxString get_entry_help( int );
  virtual wxString get_entry_bitmap( int );
  virtual char get_entry_mnemonic ( int );
  virtual int get_entry_shown( int );
  virtual char get_entry_pubattr( int );
  virtual char get_entry_privattr( int );

  virtual wxWindow *get_manager();
  virtual wxWindow *get_self();
  virtual wxWindow *get_control( int );
 
  virtual void build_wx() = 0; // implement in derived class
  virtual void update_wx ( int forceall=false);   // update after edits
  
  virtual void get_handles( exIdHandles &handles, const wxString &wanted ); // get array of handles in this menu.
  
  virtual void enable_only ( exIdHandles handles ); // enable only these handles, disable otherwise
  virtual void enable_on ( exIdHandles handles ); // enable these handles present  
  virtual void enable_off ( exIdHandles handles ); // disable these handles if present
  virtual void enable_all ( int state ); // set the whole menu to one state

  //serialize
  virtual void save_xml ( FILE * );
};

class ex_menu : public ex_base_menu
{
 public :
#ifdef UNUSED_IDE_LIB_CODE
  ex_menu();
#endif // UNUSED_IDE_LIB_CODE
  ex_menu( const wxString &menulabel, int id = wxID_ANY, char mnemonic = '\0',
	   ex_base_menu_manager *parent=NULL, int flags=0 );
  virtual ~ex_menu();
  virtual void build_wx(); 
  virtual void update_wx ( int forceall=false); // update after edits, hookup submenus

  virtual ex_base_entry *create_button ( const wxString &label, 
				 int id, 
				 char mneu, 
				 const wxString &acc, 
				 const wxString &bitmap,
				 const wxString &help,
				 int flags=0 );
  virtual ex_base_entry *create_check ( const wxString &label, 
				int id, 
				char mneu, 
				const wxString &help,
				int set,
				int flags=0 );
  virtual ex_base_entry *create_radio ( const wxString &label, 
				int id, 
				char mneu, 
				const wxString &help,
				int set,
				int flags=0 );
  virtual ex_base_entry *create_cascade ( const wxString &label, 
				  int id, 
				  char mneu, 
				  const wxString &help,
				  int subid,
				  int flags=0 );
  virtual ex_base_entry *create_separator ();

  virtual void enable_only ( exIdHandles handles ); // enable only these handles, disable otherwise
  virtual void enable_on ( exIdHandles handles ); // enable these handles present  
  virtual void enable_off ( exIdHandles handles ); // disable these handles if present
  virtual void enable_all ( int state ); // set the whole menu to one state
};

class ex_toolbar : public ex_base_menu
{
 private:
  int m_view; // 0=icon, 1=icon+text, 2=icon+htext, >2=text
 public:
#ifdef UNUSED_IDE_LIB_CODE
  ex_toolbar();
#endif // UNUSED_IDE_LIB_CODE
  ex_toolbar( const wxString &menulabel, int id = wxID_ANY, 
	      ex_base_menu_manager *parent = NULL, int flags=0 ); 
  virtual ~ex_toolbar();    
  virtual void build_wx();
  virtual void update_wx ( int forceall=false);   // update after edits

  ex_base_entry *create_button ( const wxString &label, 
				 int id, 
				 const wxString &bitmap,
				 const wxString &help,
				 int flags=0 );

#ifdef UNUSED_IDE_LIB_CODE
  ex_base_entry *create_check ( const wxString &label, 
				int id, 
				const wxString &bitmap,
				const wxString &help,
				int set,
				int flags=0 );
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  ex_base_entry *create_radio ( const wxString &label, 
				int id, 
				const wxString &bitmap,
				const wxString &help,
				int set,
				int flags=0 );
#endif // UNUSED_IDE_LIB_CODE
  
  ex_base_entry *create_choice ( const wxString &label, 
				 int id, 
				 const wxString &bitmap,
				 const wxString &help,
				 int flags=0 );
  
  ex_base_entry *create_label ( const wxString &label, 
				int id, 
				const wxString &bitmap,
				const wxString &help,
				int flags=0 );
  
#ifdef UNUSED_IDE_LIB_CODE
  ex_base_entry *create_text ( const wxString &label, 
			       int id, 
			       const wxString &help,
			       int flags=0 );
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
  ex_base_entry *create_separator ();
#endif // UNUSED_IDE_LIB_CODE

  virtual wxWindow *get_toolbar();

  virtual void enable_only ( exIdHandles handles ); // enable only these handles, disable otherwise
  virtual void enable_on ( exIdHandles handles ); // enable these handles present  
  virtual void enable_off ( exIdHandles handles ); // disable these handles if present
  virtual void enable_all ( int state ); // set the whole tb to one state
  virtual void change_view ( int view, int update );  // 0=icon, 1=icon+text, 2=icon+htext, >2=text
};


class ex_base_menu_manager 
{
 protected:
  int m_id;                ///< ID in wxWidgets  
  ewMenuType  m_entrytype; ///< name of the type of entry (menubar,toolbar,popup)
  wxWindow *m_manager;     ///< actual pointer to manger wxWindow
  PointerKeeper <ex_base_menu> m_menus; ///< collection of menus

  //setters
  virtual void set_id ( int id ) { m_id = id; }
  virtual void set_entrytype (ewMenuType id ) { m_entrytype = id; }

  virtual void delete_base_menu(int);
  virtual void insert_base_menu (int, ex_base_menu* );
  virtual void add_base_menu (int, ex_base_menu* );
  virtual void append_base_menu ( ex_base_menu* );
  virtual int move_base_menu (int fromindex, int toindex );

 public:
  ex_base_menu_manager( int id = wxID_ANY, ewMenuType etype = ewmPULLMENU );
  virtual ~ex_base_menu_manager();
  virtual int num() const;
 
  //getters
  virtual int get_id() const { return m_id; }
  virtual ewMenuType get_entrytype() { return m_entrytype; }
  virtual wxString get_entrytype_typename() { return ex_menu_typenames[(int)m_entrytype]; }

  // menu ops
  virtual ex_base_menu *get_base_menu(int);
  virtual ex_base_menu *find_base_menu( const wxString & );
  virtual ex_base_menu *find_base_menu_id( int );
  virtual ex_base_entry *find_base_entry( const wxString & );
  virtual wxString get_menu_label(int);
  virtual wxWindow *get_manager();
  virtual void set_manager(wxWindow *);
  
  virtual void build_manager(); 
  virtual void update_manager( int forceall=false );

  // serialize 
  virtual void save_xml ( FILE * );

  virtual int change_id_label ( int id, const wxString &newvalue );
  virtual int change_id_mnemonic  ( int id, const char newvalue );
  virtual int change_id_accelerator ( int id, const wxString &newvalue );
  virtual int change_id_help ( int id, const wxString &newvalue );
  virtual int find_id ( int menu_id, const wxString &entryname );
  virtual int find_accelerator ( const wxString &currentvalue );
};

// for the menubar, with persistant pulldown menus, submenus
// note: for the submenus ( display mode, toolbars ) they are
// stored in this manager 

class ex_menubar_manager : public ex_base_menu_manager 
{

 public :
  ex_menubar_manager( int id = wxID_ANY ); // ctor, pass in the menubar's ID
  virtual ~ex_menubar_manager();  // dtor

  virtual exIdHandles GetApplicationMenuIds() = 0; ///< reaches into the acutal application to get the always on menus

  virtual void build_manager(); // builds the wx menus and controls
  virtual void update_manager( int forceall=false ); // incremental maintence
  virtual wxMenu *find_menu_by_name ( const wxString &name ); // get wxMenu pointer by name
  virtual ex_menu *get_menu ( const wxString &name ); // get the recipe for the menu by name
  virtual void get_control_handles ( exIdHandles &handles ); // returns the handles for buttons,checks,radios

  // creation interface
  virtual ex_menu* create_pulldown ( const wxString &name, char mnemonic, int id, int flags=0 );
  virtual ex_menu* create_submenu ( const wxString &name, int id, char mnemonic = '\0',int flags=0 );

  // edit interface
  virtual ex_menu *insert_pulldown ( int position, const wxString &name, char mnemonic, int id, int flags=0 );

  // mass enable across all menus
  virtual void enable_only ( exIdHandles handles ); // enable only these handles, disable otherwise
  virtual void enable_on ( exIdHandles handles ); // enable these handles present  
  virtual void enable_off ( exIdHandles handles ); // disable these handles if present
  virtual void enable_all ( int state ); // set the whole menu to one state
};

#ifdef UNUSED_IDE_LIB_CODE
// context menus are always built on demand and have 
// more dynamic composition needs.
class ex_contextmenu_manager : public ex_menubar_manager 
{
  exIdHandles m_applicationMenuIds;

public :
  ex_contextmenu_manager();
  virtual ~ex_contextmenu_manager();
  virtual void build_manager();
  virtual ex_menu* create_contextmenu ( wxWindow *parent, const wxString &name, int id, int flags=0 );
  virtual exIdHandles GetApplicationMenuIds() { return m_applicationMenuIds;} ///< reaches into the acutal application to get the always on menus
};
#endif // UNUSED_IDE_LIB_CODE

// for toolbars, which can have variant composition,
// and can be closed and reopened ( we will save the
// state and composition data ). It also has no
// direct wxWidgets manifestation, its bundled into 
// the AUI framework.
class ex_toolbar_manager : public ex_base_menu_manager 
{
  exIdHandles m_applicationToolbarIds;

 public :
  ex_toolbar_manager( int ); 
  virtual ~ex_toolbar_manager();

  void InitApplicationToolbarIds(exIdHandles& toolbarIds); // helper function to set the always on toolbar ids
  virtual exIdHandles GetApplicationToolbarIds(){ return m_applicationToolbarIds;}

  virtual void build_manager();  // builds toolbars from recipes  
  virtual void update_manager( int forceall=false ); // incremental maintence
  virtual wxAuiToolBar *find_toolbar_by_name ( const wxString &name ); // // MEM 2009-03-17 converted to get the wxAuiToolBar pointer by name
  virtual wxAuiToolBar *find_toolbar_by_id ( int ); //MEM 2009-03-17 converted to get the wxAuiToolBar pointer by id
  virtual ex_toolbar *get_toolbar ( const wxString & );  //get the toolbar recipe by name
  virtual int is_toolbar_shown ( const wxString & ); // is the toolbar created and shown
  virtual void get_control_handles ( exIdHandles &handles ); // returns the handles for buttons,checks,radios
  virtual ex_toolbar *create_toolbar ( const wxString &name, int id, int flags=0 ); // create toolbar recipes
  virtual void change_toolbar_view ( int id, int view ); // 0=icon, 1=icon+text, 2=icon+htext, >2=text
  //edit services 
  virtual int change_id_label ( int id, const wxString &newvalue );
  virtual int change_id_bitmap ( int id, const wxString &newvalue );
  virtual int change_id_help ( int id, const wxString &newvalue );

  // mass enable across all toolbars
  virtual void enable_only ( exIdHandles handles ); // enable only these handles, disable otherwise
  virtual void enable_on ( exIdHandles handles ); // enable these handles present  
  virtual void enable_off ( exIdHandles handles ); // disable these handles if present
  virtual void enable_all ( int state ); // set the whole menu to one state

};


/**  WXStrDup aka SHStrDup helper function */
char *WXStrDup(const char *string);



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

