////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains code for main-window menu-bar and pop-up menus and
// menu actions.
//
#include <stdio.h>
#include <stdlib.h>
#include <X11/X.h>
#include <Xm/Xm.h>
#include <Xm/ToggleB.h>
#include <Xm/RowColumn.h>
#include <Xm/MenuShell.h>
#include <ev_motif_common.hxx>
#include <common_code.hxx>
#include <fm_tool_help.h>
#include "window.hxx"
#include "menu.hxx"
#include <xclasslib/x_geometry.hxx>
#include "crash_handler/CrashHandler.h"
#include "pt.hxx"

#include "stgcore_browser_support/browser_support.h"

#ifdef PURIFY_PURECOV
    #include "purecov.h"
#endif /* PURIFY_PURECOV */

// This appears to be missing from header files
const char* ev_GetLibraryRevision();
void do_decoupled_validate();  // 152249 in window.cpp
void do_decoupled_updateworkspace();  // 152249 in window.cpp
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG

// Markers attached to menu items, indicating whether they should be dimmed,
// when the menu is posted, based on whether there's a header loaded, or
// whether there's a selection made
enum menuPrerequisites {
    REQ_NONE=1, // there are no prereq.
    REQ_LOADED, // there must be a pattern loaded, either VLSI or MSDI will do.
    REQ_GENERIC, // there must be a pattern load and it must be generic
    //UDIG    REQ_MSDI, // there must be a pattern loaded and it MUST be a MSDI.
    //UDIG    REQ_VLSI, // there must be a pattern loaded and it MUST be a VLSI or Generic VLSI
    //UDIG    REQ_VLSI_ONLY, // there must be a pattern loaded and it MUST be a VLSI (not generic)
    REQ_SCAN,    // a scan pattern
    REQ_USEQ,    //SPR160444 a useq pattern
    REQ_DOMAIN,  // a multiple time domain pattern
    REQ_TEXT_SELECTED,
    REQ_VECTOR_SELECTED,
    REQ_HEADER_SELECTED,
    REQ_UNDO,
    REQ_REDO,
    REQ_DISABLED,
    REQ_SUBSET_USEQ    //SPR160444 Set "Change Subset Pins" or "Change USeq Pins" menu label
#ifdef REMOVE_FAILLOG
,
    REQ_FAIL_LOG
#endif
    //UDIG    REQ_CPM_LOADED
};

static void headerBGPopupCB(const Widget w, XtPointer clientData,
                            XtPointer callData);
static void updateCB(const Widget w, XtPointer clientData,
                     XtPointer callData);
static void openCB(const Widget w, XtPointer clientData, XtPointer callData);
//static void newVLSICB(const Widget w, XtPointer clientData,XtPointer callData);
//static void newMSDICB(const Widget w, XtPointer clientData,XtPointer callData);
static void clonePatCB(const Widget w, XtPointer clientData,
                       XtPointer callData);
static void detachPatCB(const Widget w, XtPointer clientData,
                        XtPointer callData);
static void revertPatCB(const Widget , XtPointer, XtPointer ); //v2.8
//static void addBinPatCB(const Widget w, XtPointer clientData,XtPointer callData);
static void printCB(const Widget w, XtPointer clientData, XtPointer callData);
static void closeCB(const Widget w, XtPointer clientData, XtPointer callData);
static void exitCB(const Widget w, XtPointer clientData, XtPointer callData);
static void commentCB(const Widget w, XtPointer clientData,
                      XtPointer callData);
static void undoCB(const Widget w, XtPointer clientData, XtPointer callData);
static void redoCB(const Widget w, XtPointer clientData, XtPointer callData);
static void cutCB(const Widget w, XtPointer clientData, XtPointer callData);
static void copyCB(const Widget w, XtPointer clientData, XtPointer callData);
static void pasteCB(const Widget w, XtPointer clientData, XtPointer callData);
static void deleteCB(const Widget w, XtPointer clientData, XtPointer callData);
static void selectAllCB(const Widget w, XtPointer clientData,
                        XtPointer callData);
static void gotoCB(const Widget w, XtPointer clientData, XtPointer callData);
static void insVecCB(const Widget w, XtPointer clientData, XtPointer callData);
static void insVecBeforeCB(const Widget w, XtPointer clientData,
                           XtPointer callData);
static void insCommentCB(const Widget w, XtPointer clientData,
                         XtPointer callData);
static void insCommentBeforeCB(const Widget w, XtPointer clientData,
                               XtPointer callData);
static void findCB(const Widget w, XtPointer clientData, XtPointer callData);
static void replaceCB(const Widget w, XtPointer clientData, XtPointer callData);
static void nextErrCB(const Widget w, XtPointer clientData, XtPointer callData);
static void prevErrCB(const Widget w, XtPointer clientData, XtPointer callData);
static void hideCB(const Widget w, XtPointer clientData, XtPointer callData);
static void showCB(const Widget w, XtPointer clientData, XtPointer callData);
static void overstrikeCB(const Widget w, XtPointer clientData, XtPointer callData);
static void vecOverstrikeCB(const Widget w, XtPointer clientData, XtPointer callData);
static void constrainCB(const Widget w, XtPointer clientData, XtPointer callData);
static void inlineHdrCB(const Widget w, XtPointer clientData, XtPointer callData);
static void verticalCB(const Widget w, XtPointer clientData, XtPointer callData);
static void splitCB(const Widget w, XtPointer clientData, XtPointer callData);
static void closePaneCB(const Widget w, XtPointer clientData, XtPointer callData);

static void xdefaultsCB(const Widget w, XtPointer clientData, XtPointer callData);
static void savegeoCB(const Widget w, XtPointer clientData, XtPointer callData);
static void helpIndexCB(const Widget w, XtPointer clientData, XtPointer callData);
static void helpVersionCB(const Widget w, XtPointer clientData, XtPointer callData);
static void helpToolCB(const Widget w, XtPointer clientData, XtPointer callData);
static void bgShowAllCB(const Widget w, XtPointer clientData, XtPointer callData);
static void bgInsVecCB(const Widget w, XtPointer clientData, XtPointer callData);
static void bgInsVecBeforeCB(const Widget w, XtPointer clientData, XtPointer callData);
static void bgInsCommentCB(const Widget w, XtPointer clientData, XtPointer callData);
static void bgInsCommentBeforeCB(const Widget w, XtPointer clientData, XtPointer callData);
#ifdef PT_R6
static void frameMakerHelp(PatternEditor * editor, const char *helpFileName);
#else
#endif
static void bgChangeHeaderCB(const Widget w, XtPointer clientData,XtPointer callData);
static void bgChangeWFRefCB(const Widget w, XtPointer clientData,XtPointer callData);
static void changeHeader(PatternEditor * editor, int useMenuContext);
static void changeWFRef(PatternEditor * editor, int useMenuContext);
static void showStatusCB(const Widget w, XtPointer clientData, XtPointer callData);

// new generation dialogs
static void show__aliaseCB(const Widget, XtPointer, XtPointer);
static void show__pinlisteCB(const Widget, XtPointer, XtPointer);
static void show__dspeCB(const Widget, XtPointer, XtPointer);
static void show__synceCB(const Widget, XtPointer, XtPointer);
static void show__defeCB(const Widget, XtPointer, XtPointer);
static void show__scaneCB(const Widget, XtPointer, XtPointer);
static void show__mtdCB(const Widget, XtPointer, XtPointer); // 152038



TopMenus::TopMenus() : // 86643  - hey! heres an idea... a constructor and destructor. VG
m_overstrikeItem ((Widget)NULL),
m_vecOverstrikeItem((Widget)NULL),
m_constrainItem((Widget)NULL),
m_inlineHdrItem((Widget)NULL),
m_moveVertItem((Widget)NULL)
{
}

PatternEditor * TopMenus::GetPatternEditor()
{
    return ThePatApp->GetPatternEditor();
}

TopMenus::~TopMenus()
{
}
//
// Check dimming of menu items for change in load status, selection, undo,
// etc..  Note that this does not set sensitivity for background menus, just
// menu-bar menus.
//
void TopMenus::CheckMenuDimming()
{
    dimMenuItems(m_fileMenuPane);
    dimMenuItems(m_editMenuPane);
    dimMenuItems(m_searchMenuPane);
    dimMenuItems(m_setupMenuPane);
    dimMenuItems(m_optionsMenuPane);
}

//
// Create the menu bar
//
void TopMenus::CreateMenuBarMenus(const Widget menuBar)
{
    //
    // "File" pull down menu.
    //
    Widget menuPane = CreateMenu(menuBar, "fileMenu", "File", 0);
    m_fileMenuPane = menuPane;

    // Widget newPane = CreateMenu(menuPane, "newMenu", "New", 0);
    // CreateMenuItem(newPane, "newMSDI", "MSDI...",'D', newMSDICB, ThePatApp, REQ_NONE);
    // CreateMenuItem(newPane, "newVLSI", "VLSI...",'V', newVLSICB, ThePatApp, REQ_NONE);

    CreateMenuItem(menuPane, "open", "Open...",'O', openCB, ThePatApp, REQ_NONE);
    CreateMenuItem(menuPane, "clone", "Clone...",'l', clonePatCB, ThePatApp,  REQ_LOADED); // sbadalya 151312 03-20-2015
    // CreateMenuItem(menuPane, "addBinary", "Add Pattern Files...",'A', addBinPatCB, ThePatApp, REQ_NONE);

    CreateMenuItem(menuPane, "revert", "Revert...",'R', revertPatCB, ThePatApp, REQ_LOADED); // sbadalya 151322 03-20-2015
    CreateMenuItem(menuPane, "detach", "Delete...",'D', detachPatCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "updateWorkspace", "Update Workspace",'U', updateCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "close", "Close",'C', closeCB, ThePatApp, REQ_LOADED);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "print", "Print...",'P', printCB, ThePatApp, REQ_LOADED);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "exit", "Exit", 'x', exitCB, ThePatApp, REQ_NONE);

    //
    // "Edit" pull down menu.
    //
    menuPane = CreateMenu(menuBar, "editMenu", "Edit", 0);
    m_editMenuPane = menuPane;
    CreateMenuItem(menuPane, "undo", "Undo",'U', undoCB, ThePatApp, REQ_UNDO);
    CreateMenuItem(menuPane, "redo", "Redo",'R', redoCB, ThePatApp, REQ_REDO);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "cut", "Cut",'t', cutCB, ThePatApp, REQ_TEXT_SELECTED);
    CreateMenuItem(menuPane, "copy", "Copy",'C', copyCB, ThePatApp, REQ_TEXT_SELECTED);
    CreateMenuItem(menuPane, "paste", "Paste",'P', pasteCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "delete", "Delete",'D', deleteCB, ThePatApp, REQ_TEXT_SELECTED);
    CreateMenuItem(menuPane, "selectAll", "Select All",'A', selectAllCB, ThePatApp, REQ_LOADED);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "insertVectorBefore", "Insert Vector Before",'V', insVecBeforeCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "insertVector", "Insert Vector After",'I', insVecCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "insertCommentBefore", "Insert Comment Before",'B', insCommentBeforeCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "insertComment", "Insert Comment After",'n', insCommentCB, ThePatApp, REQ_LOADED);

    // CreateMenuItem(menuPane, "editPatternMap", "Pattern Map...",'e', patMapCB, ThePatApp, REQ_NONE); // moved 113660 05/16/2007 MEM

    // CreateMenuSeparator(menuPane, "sep");
    //  CreateMenuLabel(menuPane, "editVLSILabel", "VLSI", REQ_VLSI);
    //  CreateMenuSeparator(menuPane, "sep");

    /// \todo FIXME The Edit Signal Header/Trigger Ref needs to be resolved w/ the Apply Signal Header
    /// bettern names???
      // CreateMenuItem(menuPane, "editSignalHeader", "Signal Header...",'H', headerCB, ThePatApp, REQ_VLSI); // moved 113660 05/16/2007 MEM
      // CreateMenuItem(menuPane, "editTriggerRef","Trigger Ref...",'g', headerCB, ThePatApp, REQ_VLSI_ONLY);
      //  CreateMenuItem(menuPane, "changeHeader","Apply Signal Header...",'H', changeHdrCB, ThePatApp, REQ_VLSI);
      // CreateMenuItem(menuPane, "changeWaveformRef","Apply Waveform Ref...",'W', changeWFRefCB, ThePatApp, REQ_VLSI);

      // CreateMenuSeparator(menuPane, "sep");
      // CreateMenuLabel(menuPane, "editMSDILabel", "MSDI", REQ_MSDI);
      // CreateMenuSeparator(menuPane, "sep");

      //  CreateMenuItem(menuPane, "editPinList", "Pin List...",'L', showPinListCB, ThePatApp, REQ_MSDI); // moved 113660 05/16/2007 MEM
      // CreateMenuItem(menuPane, "editAliasMap","Alias Map...",'M', showAliasMapCB, ThePatApp, REQ_MSDI);
      // CreateMenuItem(menuPane, "editTimeSet","Apply TimeSet...",'S', changeTimeSetCB, ThePatApp, REQ_MSDI);

      // CreateMenuSeparator(menuPane, "sep");
      // CreateMenuLabel(menuPane, "editGenericLabel", "Generic", REQ_GENERIC);
      //  CreateMenuSeparator(menuPane, "sep");
      //  CreateMenuItem(menuPane, "editDSPControl","DSP References...",'f', showDSPRefsCB, ThePatApp, REQ_GENERIC);
      //  CreateMenuItem(menuPane, "editSyncRef","Sync Ref ...",'y', showSyncRefCB, ThePatApp, REQ_MSDI /*REQ_GENERIC*/);

         CreateMenuSeparator(menuPane, "sep");

    CreateMenuItem(menuPane, "comment", "Object Comments...",'j', commentCB, ThePatApp, REQ_LOADED);

    //
    // "Search" pull down menu.
    //
    menuPane = CreateMenu(menuBar, "searchMenu", "Search", 0);
    m_searchMenuPane = menuPane;
    CreateMenuItem(menuPane, "find", "Find...",'F', findCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "replace", "Replace...",'R', replaceCB, ThePatApp, REQ_LOADED);
    //    CreateMenuItem(menuPane, "findHeaderPin", "Find Pin...",'H', findHeaderPinCB, ThePatApp, REQ_LOADED);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "nextError", "Next Error",'N', nextErrCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "previousError", "Previous Error",'P', prevErrCB, ThePatApp, REQ_LOADED);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "goToVector", "Go To Vector...",'G', gotoCB, ThePatApp, REQ_LOADED);

    //
    // "Pattern" pull down menu.
    //
    menuPane = CreateMenu(menuBar, "patternMenu", "Setup", 0);
    m_setupMenuPane = menuPane;

    CreateMenuItem(menuPane, "showAliasMap","Alias Map...",'A', show__aliaseCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "showPinList", "Pin Attributes...",'P', show__pinlisteCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "showPINRef","Pin References...",'D', show__dspeCB, ThePatApp, REQ_LOADED);  // 155684 DSP -> PIN
    CreateMenuItem(menuPane, "shoeSyncRef","Sync References...",'S', show__synceCB, ThePatApp, REQ_USEQ); // SPR160444 disabled for USeq pattern
    CreateMenuItem(menuPane, "showDefaults", "Defaults...", 'e', show__defeCB, ThePatApp, REQ_LOADED);
    CreateMenuItem(menuPane, "showScan", "Scan Setup...", 'c', show__scaneCB, ThePatApp, REQ_SCAN ); //  REQ_LOADED );
    CreateMenuItem(menuPane, "showMtd", "Multitime Domain Setup...", 'M', show__mtdCB, ThePatApp, REQ_DOMAIN ); // 152653,  REQ_LOADED );  // 152038



    /*  if (!PMPatternMapsDisabled(TRUE)) no longer required 5/2/03 VG */
    // CreateMenuSeparator(menuPane, "sep");
    //   CreateMenuLabel(menuPane, "setupVLSILabel", "VLSI");
    //   CreateMenuSeparator(menuPane, "sep");

    //   CreateMenuItem(menuPane, "setDefaultHeader", "Set Default Header...",'D', defHeaderCB, ThePatApp, REQ_VLSI);
    //  CreateMenuItem(menuPane, "setDefaultVector", "Set Default Vector...",'V', defVectorCB, ThePatApp, REQ_VLSI);
    //  CreateMenuItem(menuPane, "setDefaultWaveformRef","Set Default Waveform Ref...",
    //                 't', defWFRefCB, ThePatApp, REQ_VLSI);
 //    CreateMenuItem(menuPane, "setDefaultBackground", "Set Background Vector...",
//                    'B', defBackgroundCB, ThePatApp, REQ_VLSI);
//     CreateMenuItem(menuPane, "defaultWaveformTable","Default Waveform Table...",
//                    'W', defWaveTableCB, ThePatApp, REQ_VLSI);
//     CreateMenuItem(menuPane, "memoryDescriptor", "Memory Descriptor...",
//                    'M', memoryDescripCB, ThePatApp, REQ_CPM_LOADED);

 //    CreateMenuSeparator(menuPane, "sep");
//     CreateMenuLabel(menuPane, "setupMSDILabel", "MSDI");
//     CreateMenuSeparator(menuPane, "sep");

//     CreateMenuItem(menuPane, "setupAliasMap","Alias Map...",'M', changeDefAliasMapCB, ThePatApp, REQ_MSDI);
//     CreateMenuItem(menuPane, "setupTimeSet","Default TimeSet...",'S', changeDefTimeSetCB, ThePatApp, REQ_MSDI);

//     CreateMenuSeparator(menuPane, "sep");

//     CreateMenuItem(menuPane, "hideSignals", "Hide Signals",'H', hideCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "showSignals", "Show Signals",'S', showCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "showAllSignals", "Show All Signals",'A', showAllCB, ThePatApp, REQ_LOADED);
     Widget cascadeBtn = NULL;
//     Widget subPane = CreateMenu(menuPane, "busRadix", "Bus Radix", 0,&cascadeBtn);
//     XtVaSetValues(cascadeBtn, XmNuserData, REQ_HEADER_SELECTED, 0);
//     CreateMenuItem(subPane, "hex", "Hex", 'H', hexCB, ThePatApp);
//     CreateMenuItem(subPane, "octal", "Octal", 'O', octalCB, ThePatApp);
//     CreateMenuItem(subPane, "binary", "Binary", 'B', binaryCB, ThePatApp);
//     CreateMenuItem(subPane, "alias", "Alias", 'A', asNameCB, ThePatApp);

    //
    // "Options" pull down menu.
    //
    menuPane = CreateMenu(menuBar, "optionsMenu", "Options", 0);
    m_optionsMenuPane = menuPane;
    m_overstrikeItem = CreateMenuToggle(menuPane, "overstrikeGeneral","Overstrike General", 'O', overstrikeCB, ThePatApp, False, REQ_NONE);
    m_vecOverstrikeItem = CreateMenuToggle(menuPane, "overstrikeVector","Overstrike Vector", 'V', vecOverstrikeCB, ThePatApp, True, REQ_NONE);
    m_constrainItem = CreateMenuToggle(menuPane, "constrainToHeader","Constrain to Header", 'C', constrainCB, ThePatApp, True, REQ_GENERIC);
    m_inlineHdrItem = CreateMenuToggle(menuPane, "inlineHeaders","In-line Headers", 'I', inlineHdrCB, ThePatApp, True, REQ_GENERIC);
    m_moveVertItem = CreateMenuToggle(menuPane, "verticalCursorMotion",
                                      "Vertical Cursor Motion", 'V', verticalCB, ThePatApp, False, REQ_NONE);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "splitWindow", "Split Window", 'S', splitCB,ThePatApp, REQ_NONE);
    CreateMenuItem(menuPane, "closePane", "Close Pane", 'P', closePaneCB,ThePatApp, REQ_NONE);
    CreateMenuSeparator(menuPane, "sep");

    m_showStatusItem = CreateMenuToggle(menuPane, "showStatusBar","Status Bar", 'w', showStatusCB, ThePatApp, True, REQ_NONE);

    CreateMenuItem(menuPane, "xdefaults", "Xdefaults...", 'X', xdefaultsCB,ThePatApp, REQ_NONE);
    CreateMenuItem(menuPane, "saveGeometryButton", "Save Geometry", 'G', savegeoCB,ThePatApp, REQ_NONE);

    //
    // "Help" pull down menu.
    //
    menuPane = CreateMenu(menuBar, "helpMenu", "Help", 0, &cascadeBtn);
    XtVaSetValues(menuBar, XmNmenuHelpWidget, cascadeBtn, NULL);	// 32_to_64_porting
    CreateMenuItem(menuPane, "onPatternTool", "On PatternTool...", 'P',helpToolCB, ThePatApp, REQ_NONE);
    CreateMenuItem(menuPane, "index", "Index...", 'I',helpIndexCB, ThePatApp, REQ_NONE);
    CreateMenuSeparator(menuPane, "sep");
    CreateMenuItem(menuPane, "version", "Version...", 'V',helpVersionCB, ThePatApp, REQ_NONE);

     // Set sensitivity of individual items
    CheckMenuDimming();
}



BGMenus::BGMenus ( PatternEditor *patternEditor)
{
    _patternEditor = patternEditor;
    m_maintainAsciiItem = NULL;
}


/// Create right-button (background) popup menus
Widget BGMenus::CreateHeaderBGMenu(Widget parent)
{
  Widget menuPane = XmCreatePopupMenu(parent, (String)"headerBGMenu", NULL, 0);

    XtAddCallback(menuPane, XmNmapCallback, headerBGPopupCB, this);
    //    CreateMenuItem(menuPane, "editHeader", "Edit Header...", 'E',bgEditHeaderCB, ThePatApp, REQ_VLSI);
    CreateMenuItem(menuPane, "hide", "Hide", 'H',hideCB, ThePatApp, REQ_HEADER_SELECTED);
    CreateMenuItem(menuPane, "show", "Show", 'S',showCB, ThePatApp, REQ_HEADER_SELECTED);
    CreateMenuItem(menuPane, "showAll", "ShowAll", 'A',bgShowAllCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "findPin", "Find Pin...", 'F',bgFindHeaderPinCB, ThePatApp, REQ_LOADED);
//     CreateMenuSeparator(menuPane, "sep");
//     CreateMenuItem(menuPane, "hex", "Hex", 'x',hexCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "octal", "Octal", 'O',octalCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "binary", "Binary", 'B',binaryCB, ThePatApp, REQ_HEADER_SELECTED);
//     CreateMenuItem(menuPane, "asName", "As Name", 'N',asNameCB, ThePatApp, REQ_HEADER_SELECTED);
    return(menuPane);
}


Widget BGMenus::CreateMSDIVectorBGMenu(Widget parent)
{
    Widget menuPane = XmCreatePopupMenu(parent, (String)"vectorBGMenu", NULL, 0);
    XtAddCallback(menuPane, XmNmapCallback, headerBGPopupCB, this);
    CreateMenuItem(menuPane, "insertVector", "Insert Vector", 'I',bgInsVecCB, ThePatApp);
    CreateMenuItem(menuPane, "insertVectorBefore", "Insert Vector Before", 'V',bgInsVecBeforeCB, ThePatApp);
    CreateMenuItem(menuPane, "insertComment", "Insert Comment", 'n',bgInsCommentCB, ThePatApp);
    CreateMenuItem(menuPane, "insertCommentBefore", "Insert Comment Before",'s', bgInsCommentBeforeCB, ThePatApp);
    CreateMenuItem(menuPane, "changeHeader", "Change Subset Pins...", 'C', bgChangeHeaderCB, ThePatApp, REQ_SUBSET_USEQ ); //, REQ_VLSI  //SPR160444
    CreateMenuItem(menuPane, "changeWaveformRef", "Change Waveform Ref...", 'W',bgChangeWFRefCB, ThePatApp ); //, REQ_VLSI
    return(menuPane);
}
//
// Dim/undim menu items according to XmNuserData field in menu item
// The userData field contains a value indicating the prerequisites that
// the item's function needs to operate.  If the prerequisites are met,
// that item is set sensitive (undimmed).
//
void PTMenus::dimMenuItems(Widget menuPane)
{
  TR_DEBUG1( LWF_TOOL, BIT_8, 0, " dimMenuItems ( %s )", EV_NS (XtName(menuPane)) );
    WidgetList items = NULL;
    int nItems = 0;
    XtVaGetValues(menuPane, XmNchildren, &items, XmNnumChildren, &nItems, NULL);	// 32_to_64_porting

    Boolean hasTextSelection = False;
    selectionTypes selType = NO_SELECTION;
    //int numFails = 0;
    UTLPatternContent patContentType = UTL_END_PATTERN_CONTENT_TYPES;
    Boolean canUndo = False;
    Boolean canRedo = False;
    Boolean isScan = False;
    Boolean isUSeq = False;    //SPR160444

    // go out and get our values if we've got them
    PatternEditor * patternEditor = GetPatternEditor();

    // 119636 04-07-2008 AE begin
    if (!patternEditor) {
       if (ThePatApp->GetPatternControl()) {
          const char *patName = ThePatApp->GetPatName();
          if (patName && *patName) {
             patternEditor = ThePatApp->GetPatternEditor();
          }
        }
    }
    // 119636 04-07-2008 AE end

    if(patternEditor != NULL)
    {
        PatternData *patData = patternEditor->GetData();
        Selection *sel = (patData && patData->PatternLoaded()) ? patData->GetSelection() : NULL;

        hasTextSelection = patData->HasTextSelection();
        selType = (sel == NULL)? selType : (selectionTypes)sel->Type();
        //numFails = 0;
        canUndo = patternEditor->CanUndo();
        canRedo = patternEditor->CanRedo();
	edded *ed0 = patternEditor->GetDataPort(0); // 152653 is it a scan pattern
      	if ( ed0) isScan = ed0->isScan();
        if ( ed0 && ed0->getPatTypeName().compare("USeq") == 0) isUSeq = True;   //SPR160444
    }

    for(int n=0; n<nItems; n++) {
        XtArgVal userData = 0;
        XtVaGetValues(items[n], XmNuserData, &userData, NULL);		// 32_to_64_porting
        if(userData == REQ_LOADED)
	  {
	    if ( patternEditor == NULL )
	      XtSetSensitive(items[n], false );
	    else
	      {
		PatternData *patData = patternEditor->GetData();
		if (patData)
		  {
		    XtSetSensitive(items[n], patData && patData->PatternLoaded());
		  }
	      }
	  }
	else if( userData == REQ_DOMAIN )  // 152653 graying for ONLY domained patterns
	   {
             XtSetSensitive(items[n], ThePatApp->isMTDMode() );
	   }
	else if( userData == REQ_SCAN )  // 152653 graying for ONLY scan patterns
	   {
             XtSetSensitive(items[n], isScan );
	   }
        else if(userData == REQ_TEXT_SELECTED)
            XtSetSensitive(items[n], hasTextSelection);
        else if(userData == REQ_HEADER_SELECTED)
            XtSetSensitive(items[n], selType == HEADER_SELECTION);
        else if(userData == REQ_VECTOR_SELECTED)
            XtSetSensitive(items[n], selType == VECTOR_SELECTION);
        else if(userData == REQ_UNDO)
            XtSetSensitive(items[n], canUndo);
        else if(userData == REQ_REDO)
            XtSetSensitive(items[n], canRedo);
        else if(userData == REQ_DISABLED)
            XtSetSensitive(items[n], false);
        //SPR160444 "Sync References" menu item should be desabled either when pattern type is USeq or when pattern is not loaded
        else if (userData == REQ_USEQ)
        {
            XtSetSensitive(items[n], isUSeq ?
                           False :
                           ( patternEditor && patternEditor->GetData() && patternEditor->GetData()->PatternLoaded()) );
        }
        //SPR160444 Set apropriate menu label
        else if (userData == REQ_SUBSET_USEQ) {
            XmString mystr = XmStringCreateSimple((char *) (isUSeq ? "Change USeq Pins..." : "Change Subset Pins..."));
            XtVaSetValues( items[n], XmNlabelString, mystr, NULL); // change label
            XmStringFree(mystr);
        }
        else
            XtSetSensitive(items[n], TRUE);
    }
}

//
// Turn off constrain-to-header mode and change the menu toggle button to
// show that it is indeed off.
//
void TopMenus::ClearConstrainToHeader()
{
    XmToggleButtonSetState(m_constrainItem, False, True);
}

//
// Externally set Vertical Cursor Motion toggle button
//
void TopMenus::SetVerticalMotionToggle(int state)
{
    XmToggleButtonSetState(m_moveVertItem, state, False);
}

//
// Called when the header background menu is about to pop-up to do dimming
// of items for whom the prerequisite is not yet available
//
static void headerBGPopupCB(const Widget w, XtPointer clientData, XtPointer)
{
    ((BGMenus *)clientData)->dimMenuItems(w);
}

//
// File menu callbacks
//
static void updateCB(const Widget, XtPointer clientData, XtPointer)
{
  TR_DEBUG2( LWF_TOOL, BIT_8, 0, "updateCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );

  if (ThePatApp && ThePatApp->GetPatternControl())
    {
      TR_DEBUG3( LWF_TOOL, BIT_8, 0, "updateCB (%X) SEM[%d]  mod = %d",
		 clientData, SharedMemory::Locked(), ThePatApp->GetPatternControl()->GetModifiedIndicator() );

      stgcore::CommUtils::CrashHandler::getInstance()->addAction("Update workspace");

      if ( ThePatApp->GetPatternControl()->GetModifiedIndicator() )
	{
	  do_decoupled_validate();  // 152249 in window.cpp
	  do_decoupled_updateworkspace();  // 152249 in window.cpp
	}
      else // no edits, dont call it just for the heck of it.
	{
	  TR_DEBUG2( LWF_TOOL, BIT_8, 0, "updateCB (%X ) Not dirty, ignoring call to update. SEM[%d]",
		     clientData, SharedMemory::Locked() );
	  UpdateStatus( "" );  // clear any messages
	}
    }
}

static void openCB(const Widget, XtPointer, XtPointer)
{
  TR_DEBUG0( LWF_TOOL, BIT_8, 0, "openCB()" );
    ThePatApp->FindPattern();
}

// sbadalya 151312 03-20-2015
static void clonePatCB(const Widget w, XtPointer clientData, XtPointer)
{
    TR_DEBUG3( LWF_TOOL, BIT_8, 0, "clonePatCB (%X, %X) SEM[%d]",
               w, clientData, SharedMemory::Locked() );

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Clone menu");

    PatToolApp *patApp = (PatToolApp *) clientData;
    if(patApp == NULL)
    {
      return;  //no app, bad, bail
    }

    PatternEditor *patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL)
    {
        return;
    }

    PatternData *patData = patternEditor->GetData();
    if(!patData->PatternLoaded())
    {
        XBell(XtDisplay(w), 0);
        return;
    }

    const char *patName = patApp->GetPatName();
    if(patName == NULL || patName[0] == '\0')
    {
        patName = "the loaded pattern";
    }

    DialogContext *dc = patApp->GetDialog();
    if(patData->IsModified() && dc->WarningDialog("Discard changes to %s?", 2,
                                                  "Discard", "Cancel", patName) != 0)
    {
      return; // cancel was chosen, do not honor the clone request.
    }

    char cloneName[DIALOG_MAX_PROMPT_LENGTH];
    cloneName[0] = '\0';
    while(cloneName[0] == '\0')
    {
        if(dc->PromptDialog("Enter clone name of pattern %s", cloneName, 2,
                            "Clone", "Cancel", patName) != 0)
        {
            return;
        }

        if(cloneName[0] != '\0')
        {
            SharedMemory::lock shmLock;
            if(TR_FindSymbol(cloneName) != NULL)
            {
                if(dc->WarningDialog("An object with name %s already exists",
                                     2, "Reenter", "Cancel", cloneName) != 0)
                    return;
                cloneName[0] = '\0';
            }
        }
    }

    if (!patApp->CapClonePattern(cloneName))
    {
        patApp->CapOpenPattern(cloneName, DEFAULT_DOMAIN, true);
    }
}


// sbadalya 151322 03-20-2015
static void revertPatCB(const Widget w, XtPointer clientData, XtPointer)
{
  TR_DEBUG3( LWF_TOOL, BIT_8, 0, "revertPatCB(%X,%X) SEM[%d]",
             w, clientData, SharedMemory::Locked() );

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Revert menu");

  PatToolApp *patApp = (PatToolApp *) clientData;
  if(patApp == NULL)
  {
      return;  //no app, bad, bail
  }

  PatternEditor *patternEditor = patApp->GetPatternEditor();
  if(patternEditor == NULL)
  {
      return;
  }

  PatternData *patData = patternEditor->GetData();
  if(!patData->PatternLoaded())
  {
      XBell(XtDisplay(w), 0);
      return;
  }

  const char *patName = patApp->GetPatName();
  if(patName == NULL || patName[0] == '\0')
  {
      patName = "the loaded pattern";
  }

  DialogContext *dc = patApp->GetDialog();
  if(patData->IsModified() && dc->WarningDialog("Discard changes to %s?", 2,
                                                "Discard", "Cancel", patName) != 0)
  {
      return; // cancel was chosen, do not honor the clone request.
  }

  patApp->CapRevertPattern();
  patApp->ReloadPattern(true);
}



static void detachPatCB(const Widget w, XtPointer clientData, XtPointer)
{
  TR_DEBUG3( LWF_TOOL, BIT_8, 0, "detachPatCB(%X,%X) SEM[%d]",
	     w, clientData, SharedMemory::Locked() );

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Delete menu");

  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){
    return;
  }

   PatternEditor * patternEditor = patApp->GetPatternEditor();
#if 0
  if(patternEditor == NULL){
    return;
  }
#endif

  PatternData *patData = patternEditor->GetData();
#if 0
  if(!patData->PatternLoaded()) {
    XBell(XtDisplay(w), 0);
    return;
  }
#endif


  // Ask the user first
  if(ThePatApp->GetDialog()->QuestionDialog(
					    "Remove pattern %s?  (pattern source\n"
					    "and cache files will be preserved)", 2, "Proceed", "Cancel",
					    patApp->GetPatName()?patApp->GetPatName():"" ) != 0)
    return;



  ThePatApp->CapDeletePattern();

  /// @todo  and refesh the tool, genius
}

static void printCB(const Widget, XtPointer clientData, XtPointer)
{
  TR_DEBUG2( LWF_TOOL, BIT_8, 0, "printCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    patApp->PrintWindow();
}

static void closeCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "closeCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Close menu");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}
    patApp->CapUnloadPattern(); // udig
}

static void exitCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "exitCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Exit menu");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}
    patApp->Exit();
}

//
// Edit Menu Callbacks
//
static void undoCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "undoCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->SwitchToUndoDomain(true); //GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->Undo();
}

static void redoCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "redoCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->SwitchToUndoDomain(false); //GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->Redo();
}

static void cutCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "cutCB (%X) SEM[%d] will call PatDispCutClipboard()",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
      if(XtClass(focusWidget) == patDispWidgetClass)
	{
	  PatDispCutClipboard(focusWidget);
	}

}

static void copyCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "copyCB (%X) SEM[%d] will call PatDispCopyClipboard()",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
      if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispCopyClipboard(focusWidget);
    }

}

static void pasteCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "pasteCB (%X) SEM[%d] will call PatDispPasteClipboard()",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispPasteClipboard(focusWidget);
    }

}

static void deleteCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "deleteCB (%X) SEM[%d]  will call PatDispDeleteSelected() ",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispDeleteSelected(focusWidget);
    }

}

static void selectAllCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "selectAllCB (%X) SEM[%d]",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}
    PatternData *data = patternEditor->GetData();
    data->VectorSelect(0, data->NVectors());
}

static void insVecCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "insVecCB (%X) SEM[%d]  will call PatDispInsertVector() ",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispInsertVector(focusWidget, False);
    }
 }

static void insVecBeforeCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "insVecBeforeCB (%X) SEM[%d]  will call PatDispInsertVector() ",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispInsertVector(focusWidget, True);
    }

}

static void insCommentCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "insCommentCB (%X) SEM[%d]  will call PatDispInsertComment() ",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
       PatDispInsertComment(focusWidget, False);
    }
 }

static void insCommentBeforeCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "insCommentBeforeCB (%X) SEM[%d]  will call PatDispInsertComment() ",
	     clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
     {
        PatDispInsertComment(focusWidget, True);
     }
 }

static void commentCB(const Widget w, XtPointer clientData, XtPointer)
{
 TR_DEBUG3( LWF_TOOL, BIT_8, 0, "selectAllCB (%X, %X) SEM[%d] will call cap_comment_dialog()",
	     w, clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}
    if(!patternEditor->GetData()->PatternLoaded()) {
        XBell(XtDisplay(w), 0);
        return;
    }

    patApp->cap_comment_dialog(patApp->GetShell() ); // 151325
}

//
// Search Menu Callbacks
//

static void findCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "findCB (%X) SEM[%d]",
	      clientData, SharedMemory::Locked() );
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Find menu");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}
    patternEditor->ShowFindDialog(FALSE);
}

static void replaceCB(const Widget, XtPointer clientData, XtPointer)
{
 TR_DEBUG2( LWF_TOOL, BIT_8, 0, "replaceCB (%X) SEM[%d]",
	      clientData, SharedMemory::Locked() );
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Replace menu");
     PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}
    patternEditor->ShowFindDialog(TRUE);
}

/// \todo FIXME this is vlsi centric. I think we need one for MSDI
static void nextErrCB(const Widget, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Next error menu");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    if (ThePatApp->GetPatternControl())
      ThePatApp->GetPatternControl()->SeekNextError() ;  // way to seek next error without arguments

}

static void prevErrCB(const Widget, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Previous error menu");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    if (ThePatApp->GetPatternControl())
      ThePatApp->GetPatternControl()->SeekPrevError() ;  // way to seek next error without arguments
}

static void gotoCB(const Widget w, XtPointer clientData, XtPointer)
{
 TR_DEBUG3( LWF_TOOL, BIT_8, 0, "gotoCB (%X,%X) SEM[%d] will call VectorSelect(), PatternSetCursorPos()",
	    w, clientData, SharedMemory::Locked() );
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    char indexText[DIALOG_MAX_PROMPT_LENGTH];
    if(ThePatApp->GetDialog()->PromptDialog("Enter index/address to jump to:",
                                         indexText, 2, "Go", "Cancel") != 0)
        return;

    stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string("Go to vector: ") + indexText);

    int index = 0;
    int nRead = sscanf(indexText, "%d", &index);
    if(nRead != 1 || index < 0 || index >= patternEditor->GetData()->NVectors()) {
        XBell(XtDisplay(w), 0);
        return;
    }
    patternEditor->GetData()->VectorSelect(index, index+1);

    Widget focusWidget = patternEditor->GetLastFocus();
    patternEditor->PatternSetCursorPos(focusWidget, index, patternEditor->GetVectorId(), 0);
}


/// hide signals
static void hideCB(const Widget w, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Selection *sel = patternEditor->GetData()->GetSelection();
    if(sel->Type() != HEADER_SELECTION) {
        XBell(XtDisplay(w), 0);
        return;
    }
    patternEditor->GetData()->HideSignalRange(sel->HeaderID(), sel->StartPos(),sel->EndPos());
}

/// show signals
#if 1
static void showCB(const Widget w, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Selection *sel = patternEditor->GetData()->GetSelection();
    if(sel->Type() != HEADER_SELECTION) {
        XBell(XtDisplay(w), 0);
        return;
    }
    patternEditor->GetData()->ShowSignalRange(sel->HeaderID(), sel->StartPos(), sel->EndPos());
}
#endif


#if 0
static void showAllCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    PatternData *patData = patternEditor ->GetData();
    Selection *sel = patData->GetSelection();
    if(sel->Type() == HEADER_SELECTION)
        patData->ShowAllSignals(sel->HeaderID());
    else {
        int vector = 0, field = 0, pos = 0;
        Widget focusWidget = patternEditor->GetLastFocus();
        patternEditor->PatternGetCursorPos(focusWidget, &vector, &field, &pos);
        patData->ShowAllSignals(patData->GetSignalHeaderID(vector));
    }
}
#endif


static void show__aliaseCB(const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup AliasMap");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  AliasmapEditor *ae = patApp->GetAliasmapEditor ();
  if (ae) ae->Show();
}

static void show__pinlisteCB(const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Pin Attributes");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  PinsEditor *pe =  patApp->GetPinsEditor ();
  if (pe) pe->Show();
}

static void show__dspeCB(const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Pin References");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  DspEditor *de = patApp->GetDspEditor ();
  if (de) de->Show();
}

static void show__synceCB(const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Sync References");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  SyncEditor *se = patApp->GetSyncEditor ();
  if (se) se->Show();
}

static void show__defeCB(const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Defaults");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  DefaultsEditor *fe = patApp->GetDefaultsEditor();
  if (fe) fe->Show();
}

static void show__scaneCB( const Widget, XtPointer clientData, XtPointer)
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Scan");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  ScanEditor *ce = patApp->GetScanEditor();
  if (ce) ce->Show();
}

static void show__mtdCB( const Widget, XtPointer clientData, XtPointer) // 152038
{
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Setup Multitime Domain");
  PatToolApp * patApp = (PatToolApp *)clientData;
  if(patApp == NULL){return;}
  MtdEditor *me = patApp->GetMtdEditor();
  if (me) me->Show();
}


//
// Options Menu Callbacks
//
static void overstrikeCB(const Widget w, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Overstrike General");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}
    patternEditor->SetOverstrike(XmToggleButtonGetState(w));
}

static void vecOverstrikeCB(const Widget w, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Overstrike Vector");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->SetVectorOverstrike(XmToggleButtonGetState(w));
}

static void constrainCB(const Widget w, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Constrain to Header");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->SetConstrainToHeader(XmToggleButtonGetState(w));
}

static void splitCB(const Widget, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Split Window");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->Split();
}

static void closePaneCB(const Widget, XtPointer clientData, XtPointer)
{
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Close Pane");
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->ClosePane();
}

/// \todo FIXME shouldn't this be req_header??? and therefore a VLSI editor?
static void inlineHdrCB(const Widget w, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->SetInlineHeaders(XmToggleButtonGetState(w));
}

static void verticalCB(const Widget w, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    patternEditor->SetTabDir(XmToggleButtonGetState(w));
}


static void xdefaultsCB(const Widget, XtPointer, XtPointer)
{
    XDefDialog.Show();
}

static void savegeoCB(const Widget w, XtPointer, XtPointer)
{
    printf( "%s\n", save_position(w).c_str() );
}

static void showStatusCB(const Widget widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    patApp->ShowStatusBar( XmToggleButtonGetState(widget) ); // 86643
}

static void helpIndexCB(const Widget widget, XtPointer clientData, XtPointer)
{
    stgcore::Browser::OpenHelp();
}


static void helpVersionCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;

    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

#ifdef PURIFY_PURECOV
    if( purecov_is_running() ) {
        purecov_save_data();
        char buf[1024];
        sprintf(buf, "%s/pure/purecov/pcv/%%v.%%p.%%n.pcv", getenv("dt"));
        purecov_set_filename( buf );
    }
#endif /* PURIFY_PURECOV */


    char* szAboutText = GetVersionString("PatternTool");

    if(szAboutText)
    {
        ThePatApp->GetDialog()->MessageDialog(szAboutText, 1, "Dismiss");
        delete[] szAboutText;
    }
}


static void helpToolCB(const Widget widget, XtPointer clientData, XtPointer)
{
    stgcore::Browser::OpenHelp("Digital_Tools", "section_PatternTool");
}


static void bgShowAllCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    int vector = 0;

    Widget focusWidget = patternEditor->GetLastFocus();
    {
        vector = PatDispLastMenuPostVector(focusWidget);
    }
     int header = patternEditor->GetData()->GetSignalHeaderID(vector);
    patternEditor->GetData()->ShowAllSignals(header);
}


//
// Context-sensitive vector menu
//
static void bgInsVecCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
        PatDispInsertVector(focusWidget, False,
                            PatDispLastMenuPostVector(focusWidget));
    }
 }
static void bgInsVecBeforeCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
        PatDispInsertVector(focusWidget, True,
                        PatDispLastMenuPostVector(focusWidget));
    }

}
static void bgInsCommentCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
        PatDispInsertComment(focusWidget, False,
                         PatDispLastMenuPostVector(focusWidget));
    }
}
static void bgInsCommentBeforeCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    Widget focusWidget = patternEditor->GetLastFocus();
    if(XtClass(focusWidget) == patDispWidgetClass)
    {
        PatDispInsertComment(focusWidget, True,
                             PatDispLastMenuPostVector(focusWidget));
    }
}

static void bgChangeHeaderCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Change subset pins");
    changeHeader(patternEditor, False);
}
static void bgChangeWFRefCB(const Widget, XtPointer clientData, XtPointer)
{
    PatToolApp * patApp = (PatToolApp *)clientData;
    if(patApp == NULL){return;}

    PatternEditor * patternEditor = patApp->GetPatternEditor();
    if(patternEditor == NULL){return;}

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Change waveform ref");
    changeWFRef(patternEditor, False);
}

#ifdef PT_R6
//
// Launch the FrameMaker viewer application to display help file "helpFileName",
// or present an error dialog explaining why it couldn't be done.
//
static void frameMakerHelp(PTWindow *window, const char *helpFileName)
{
    DialogContext *dc = window->GetDialog();
    char *helpFile = tr_find_file(getenv("HELPDOC_PATH"), helpFileName);
    if(helpFile == NULL) {
        dc->WarningDialog("Can't find help file: %s", 1,"Dismiss",helpFileName);
        return;
    }
//    check_frameViewer(EV_FM_TOOL_RPC_PT);
    int frameHandle = openDoc(helpFile);
    if(frameHandle <= 0)
        dc->WarningDialog("FrameMaker license server not running.\n"
                          "Can't open enVision Help file %s", 1, "Dismiss", helpFileName);
}
#else

#endif

//
// Give the user a dialog for choosing a new signal header for a vector
// or selected vectors, validate the new header for the pattern and make
// the change.  If useMenuContext is true, use the click location to find
// the vector if there's no selection, otherwise, use the cursor position
//
static void changeHeader(PatternEditor * editor, int useMenuContext)
{
  //int myshid = -1;

  HeaderDataArray *hdrs = ThePatApp->GetHeaderDataArray( ThePatApp->GetTargetDomain() ); // this value should be retireved from the active editor...
  if (hdrs)
    {
      char_list *sp_names = new char_list( hdrs->NumHeaders() + 1, 80 );
      int nn = 0;
      for ( nn=0; nn<hdrs->NumHeaders(); nn++)
	{
	  HeaderData *hdr = hdrs->GetHeaderByIndex(nn);  //retrieve by index
	  if (hdr)
	    {
	      // get the name
	      // strip off the "__sh" part, or replace it with ""
	      sp_names->set_entry ( nn, hdr->GetName()?hdr->GetName():"NULL" );
	    }
	}

      bool isUSeq = false; //SPR160444 Is Useq Pattern type
      if (editor && editor->GetDataPort(0))
      {
          isUSeq = editor->GetDataPort(0)->getPatTypeName().compare("USeq") == 0;
      }
      int myhdr = ThePatApp->GetDialog()->SubsetDialog ( sp_names, isUSeq, 0 ) ;  //SPR160444 Passing isUSeq parameter
      if (sp_names)
	{
	  delete sp_names;
	  sp_names = NULL;
	}

      if ( myhdr >= 0 )
	{
	  HeaderData *hdr = hdrs->GetHeaderByIndex(myhdr);  //retrieve by index
	  if (hdr)
	    {
	      //myshid = hdr->GetID();
	    }

 	}
      else return;
    }
}

//
// Give the user a dialog for entering a new waveform reference
//
static void changeWFRef(PatternEditor *editor, int useMenuContext)
{
     // Figure out the range of vectors to be modified
    PatternData *patData = editor->GetData();
    Selection *sel = patData->GetSelection();
    int fromVector = 0, toVector = 0;
    if(sel->Type()==VECTOR_SELECTION || sel->Type()==RECTANGULAR_SELECTION) {
        fromVector = sel->StartVector();
        toVector = sel->EndVector();
    }
    else if(useMenuContext) {
        fromVector = PatDispLastMenuPostVector(editor->GetLastFocus());
        toVector = fromVector+1;
    }
    else {
        int vector = 0, field =0, pos = 0;
        editor->PatternGetCursorPos(editor->GetLastFocus(), &vector, &field, &pos);
        fromVector = vector;
        toVector = vector+1;
    }

     char wfRef[DIALOG_MAX_PROMPT_LENGTH+1];
    if(ThePatApp->GetDialog()->PromptDialog(
                                        "Set waveform reference for\nvectors %d thru %d to:",
                                        wfRef, 2, "OK", "Cancel", fromVector, toVector-1) != 0)
        return;
    if(wfRef[0] == '\0') {
        XBell(XtDisplay(editor->GetLastFocus()), 0);
        return;
    }
    if(strchr(wfRef, ' ') != NULL) {
        ThePatApp->GetDialog()->WarningDialog(
                                          "Waveform references may not contain spaces", 1, "Dismiss");
        return;
    }

    // Make the change
    patData->ChangeTimeSets (wfRef, fromVector, toVector); // ChangeWFRefs

}

#if 0

//
// Set the radix of the selected signals, in whatever header owns the
// selection, to "radix"
//
static void changeRadix(PatternEditor *editor, int radix)
{
    PatternData *patData = editor->GetData();
    Selection *sel = patData->GetSelection();
    if(sel->Type() != HEADER_SELECTION) {
        XBell(XtDisplay(editor->GetLastFocus()), 0);
        return;
    }
    EV_HeaderId headerID = sel->HeaderID();
    HeaderData *hdr = patData->GetHeaderData(headerID);
    int scanFailed = False;
    int s = 0;
    for(s=sel->StartPos(); s<sel->EndPos(); s++)
        if(hdr->SignalIsBus(s) && hdr->SignalRadix(s) != radix)
            if(!patData->CanChangeRadix(headerID, s, radix))
                scanFailed = True;

            // If the scan failed, warn the user
    if(scanFailed) {
        ThePatApp->GetDialog()->WarningDialog(
                                          "Can't change radix: some modified data\n"
                                          "can't be read in the current radix.\n"
                                          "Review errors with Next/Prev Error.", 1, "Dismiss");
        return;
    }

    // Do the radix changes
    for(s=sel->StartPos(); s<sel->EndPos(); s++)
        if(hdr->SignalIsBus(s) && hdr->SignalRadix(s) != radix)
            patData->SetSignalRadix(headerID, s, radix);
}


#endif
