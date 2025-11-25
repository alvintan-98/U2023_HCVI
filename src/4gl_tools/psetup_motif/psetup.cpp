////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by TSETX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  TSETX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <X11/Xresource.h>

// sbadalya 151082 12-11-2013
#include <evm_fast_help.hxx>

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif


/********************************************************************************
*
*             PSetupToolApp Application
*
*
*
********************************************************************************/
/* XPM */
const char *browser_icon[]={
"16 16 4 1",
". c #808080",
"# c #c0ffff",
"b c #dcdcdc",
"a c #ffffc0",
"................",
".##############.",
".##############.",
"................",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
".aaa.bbbbbbbbbb.",
"................"};
const int WAVEFORM_SET_ICON = 0;
const int TRUE_FALSE_ICON = WAVEFORM_SET_ICON+1;
const int PSETUP_PATTERN_PIXMAP = TRUE_FALSE_ICON+1;
const int FORMAT_SET_ICON = PSETUP_PATTERN_PIXMAP+1;
const int ALIAS_MAP_ICON = FORMAT_SET_ICON+1;
const int PAT_BURST_ICON = ALIAS_MAP_ICON+1;
const int INSTR_PMODES_ICON = PAT_BURST_ICON+1; // sbadalya 152478 04-03-2014

#define cellpat_width 16
#define cellpat_height 16
static unsigned char cellpat_bits[] = {
   0xff, 0xff, 0x7b, 0xfe, 0xb9, 0xfd, 0xbb, 0xfd, 0xbb, 0xfd, 0xbb, 0xfd,
   0x7b, 0xfe, 0xff, 0xff, 0xad, 0xff, 0xad, 0xff, 0xa1, 0xff, 0xad, 0xff,
   0x2d, 0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

const char *WAVEFORM_SET_XPM[]={
"16 16 4 1",
"b c #00c000",
". c #00ff00",
"# c #000000",
"a c #ffff00",
"################",
".#.#####.......#",
"###.###.########",
"####.#.##aaaaa##",
"#####.#####a####",
"#####.#####a####",
"#####.#####a####",
"#####.#####a####",
"####.#.##aaaaa##",
"###.###.########",
".#.#####.......#",
"################",
"#######.########",
"#######..#b##b##",
"#######.##b#bb##",
"################"};


const char * boolean_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
    "16 16 5 1 0 0",
/* colors */
    " 	s iconColor2	m black	c #2a2a2a2a2a2a",
    ".	s iconGray1	m white	c #eeeeeeeeeeee",
    "X	s iconColor1	m black	c black",
    "o	s iconGray1	m white	c white",
    "O	s none	m none	c none",
/* pixels */
    "                ",
    " ..............X",
    " .XXXXX........X",
    " ...X.....oX...X",
    " ...X....oX....X",
    " ...X...oX.....X",
    " ...X..oX......X",
    " .....oX..XXX..X",
    " ....oX...X....X",
    " ...oX....XXX..X",
    " ..oX.....X....X",
    " ..X......X....X",
    " .........X....X",
    " ..............X",
    "XXXXXXXXXXXXXXXX",
    "OOOOOOOOOOOOOOOO"};

const char *FORMAT_SET_XPM[]={
"16 16 4 1",
". c #000000",
"# c #808000",
"b c #c0c000",
"a c #ffff00",
"................",
".....#aaaaaaa#..",
".....a.......a..",
"....#aaaaaaaaa..",
"....ab.......ba.",
"...#a.........b#",
"aaaa....a.a....a",
".........a......",
".........a......",
".........a......",
"aa.aa.aa.a.aa.aa",
".........a......",
".........a......",
".........a......",
"........a.a.....",
"................"};

const char *ALIAS_MAP_XPM[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #585858",
"................",
"....##...aaaa...",
"...#..#..a..a...",
"...####..a..a...",
"...#..#.aa..aa..",
"................",
"....##..a.......",
"...#..#.a.......",
"...#..#..a......",
"....##...aaaaa..",
"................",
"....#....aaaaa..",
"....#....a......",
"....#...a.......",
"....#...a.......",
"................"};

const char *PAT_BURST_XPM[]={
"16 16 2 1",
". c #00aa00",
"# c #000000",
"################",
"#####.......####",
"#####.......####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"##########..####",
"#####.......####",
"#####.......####",
"################"};

// sbadalya 152478 04-03-2014
const char *INSTR_PMODES_XPM[]={
/* width height ncolors cpp [x_hot y_hot] */
    "16 16 4 1 0 0",
/* colors */
    "       s iconColor1    m black c black",
    ".      s iconColor7    m white c #0000FFFFFFFF",
    "X      s iconColor2    m white c white",
    "O	s none	m none	c none",
/* pixels */
    "                ",
    " .............. ",
    "                ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX        XXXX ",
    "                ",
    "OOOOOOOOOOOOOOOO"};

/// PSetupToolApp's menu bar definition
EW_EntryConfig menuBarConfig[] =
{
    {EW_MENU_BAR, EW_FILE_BAR,BAR_ENTRY_CASCADE,'F', "fileMenuButton", "File",  NULL, NULL, NULL},
    {EW_MENU_BAR, EW_EDIT_BAR,BAR_ENTRY_CASCADE,'E',"editMenuButton",  "Edit",  NULL, NULL, NULL},
    {EW_MENU_BAR, EW_VIEW_BAR,BAR_ENTRY_CASCADE,'V',"viewMenuButton",  "View",  NULL, NULL, NULL},
    {EW_MENU_BAR, EW_SETUP_BAR,BAR_ENTRY_CASCADE,'S',"setupMenuButton",  "Setup",  NULL, NULL, NULL},
    {EW_MENU_BAR, (EW_ENTRY_ID)EW_PATTERN_BAR,BAR_ENTRY_CASCADE,'P',"patternMenuButton",  "Pattern",  NULL, NULL, NULL},
    {EW_MENU_BAR, EW_OPTIONS_BAR,BAR_ENTRY_CASCADE,'O',"optionsMenuButton",  "Options",  NULL, NULL, NULL},
    {EW_MENU_BAR, EW_HELP_BAR,BAR_ENTRY_CASCADE,'H',"helpMenuButton",  "Help",  NULL, NULL, NULL}
};

/// PSetupToolApp is being asked to define its menu bars
void PSetupToolApp::getMenubarConfig(EW_EntryConfig ** config, int * num_config)
{
    *config = menuBarConfig;
    *num_config = sizeof(menuBarConfig)/sizeof(EW_EntryConfig);
}

/// PSetupToolApp's tool bar definition
EW_EntryConfig toolBarConfig[] =
{
    {EW_TOOL_BAR,EW_STANDARD_BAR,BAR_ENTRY_CASCADE,0, "standardToolbar", "StandardToolbar",  NULL, NULL, NULL},
    {EW_TOOL_BAR,EW_OBJECT_BAR,BAR_ENTRY_CASCADE,0, "objectToolbar", "ObjectToolbar",  NULL, NULL, NULL}
};

/// PSetupToolApp is being asked to define its menu bars
void PSetupToolApp::getToolbarConfig(EW_EntryConfig ** config, int * num_config)
{
    *config = toolBarConfig;
    *num_config = sizeof(toolBarConfig)/sizeof(EW_EntryConfig);
}


EW_EntryConfig standardConfig[] =
{
    {EW_STANDARD_BAR,NEW_MENU_ID,BAR_ENTRY_BUTTON,0, "newIconButton", "New",  NULL, NULL, blankdoc_xpm},
    {EW_STANDARD_BAR,OPEN_MENU_ID,BAR_ENTRY_BUTTON,0, "openIconButton", "Open", NULL, NULL, open_xpm},
    {EW_STANDARD_BAR,PRINT_MENU_ID,BAR_ENTRY_BUTTON,0, "printIconButton", "Print", NULL, NULL, printer_xpm},

	{EW_STANDARD_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "standardSeparator1", "Separator1", NULL, NULL, NULL},


    {EW_STANDARD_BAR,CUT_MENU_ID,BAR_ENTRY_BUTTON,0, "cutIconButton", "Cut",  NULL, NULL, cut_xpm},
    {EW_STANDARD_BAR,COPY_MENU_ID,BAR_ENTRY_BUTTON,0, "copyIconButton", "Copy", NULL, NULL, copy_xpm},
    {EW_STANDARD_BAR,PASTE_MENU_ID,BAR_ENTRY_BUTTON,0, "pasteIconButton", "Paste", NULL, NULL, paste_xpm},

	{EW_STANDARD_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "standardSeparator2", "Separator2", NULL, NULL, NULL},


	{EW_STANDARD_BAR,UNDO_MENU_ID,BAR_ENTRY_BUTTON,0, "undoIconButton","Undo", NULL, NULL, undo_xpm},
	{EW_STANDARD_BAR,REDO_MENU_ID,BAR_ENTRY_BUTTON,0, "redoIconButton","Redo", NULL, NULL, redo_xpm},

	{EW_STANDARD_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "standardSeparator3","Separator3", NULL, NULL, NULL},

	{EW_STANDARD_BAR,FIND_MENU_ID,BAR_ENTRY_BUTTON,0, "findIconButton", "Find",  NULL, NULL, find_xpm},
	{EW_STANDARD_BAR,COMMENTS_MENU_ID,BAR_ENTRY_BUTTON,0, "commentsIconButton", "Comments", NULL, NULL, comment_xpm},
	{EW_STANDARD_BAR,SAVE_GEO_MENU_ID,BAR_ENTRY_BUTTON,0, "saveGeoIconButton", "Save Geometry", NULL, NULL, ev_savegeo_xpm},

	{EW_STANDARD_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0,"standardSeparator4", "Separator4", NULL, NULL, NULL},

	{EW_STANDARD_BAR,ZOOMOUT_ID,BAR_ENTRY_BUTTON,0, "zoomOutIconButton", "Zoom Out", NULL, NULL, zoomout_xpm},
	{EW_STANDARD_BAR,ZOOMIN_ID,BAR_ENTRY_BUTTON,0, "zoomInIconButton", "Zoom In", NULL, NULL, zoomin_xpm}

};

EW_EntryConfig objectConfig[] =
{
    {EW_OBJECT_BAR,OBJECT_BUTTON_ID,BAR_ENTRY_BUTTON,0, "editIconButton","Edit Object:",  NULL, NULL, NULL},
    {EW_OBJECT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0,"objectSeparator1", "Separator1", NULL, NULL, NULL},
    {EW_OBJECT_BAR,OBJECT_PRIVACY_ID,BAR_ENTRY_LABEL,0, "privacyLabel", "Privacy",  NULL, NULL, NULL},
    {EW_OBJECT_BAR,OBJECT_TEXT_ID,BAR_ENTRY_TEXT,0, "objectTextIconButton","Object Text", NULL, NULL, NULL},
    {EW_OBJECT_BAR,DISPLAY_MENU_ID,BAR_ENTRY_CASCADE,'D', "displayOMB","Display",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,VALUE_MENU_ID,BAR_ENTRY_BUTTON,'V',"valueButton", "Value",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,EXPR_MENU_ID,BAR_ENTRY_BUTTON,'E', "expressionButton","Expression",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,MVALUE_MENU_ID,BAR_ENTRY_BUTTON,'M',"mvalueButton", "MultiValue",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,MRANGE_MENU_ID,BAR_ENTRY_BUTTON,'R',"mrangeButton", "MultiRange",  NULL, NULL, NULL},
    {EW_OBJECT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0,"objectSeparator2", "Separator2", NULL, NULL, NULL},
    {EW_OBJECT_BAR,(EW_ENTRY_ID)BROWSER_BAR_ID,BAR_ENTRY_BUTTON,0, "browserEnableButton", "Browser", NULL, NULL, browser_icon}
};

/// PSetupToolApp is being asked to provide the contents of a menu
void PSetupToolApp::getToolbarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries)
{
	if(bar_id == EW_STANDARD_BAR)
	{
		*entryArray = standardConfig;
		*num_entries = sizeof(standardConfig)/sizeof(EW_EntryConfig);
	}
	else
	{
		*entryArray = objectConfig;
		*num_entries = sizeof(objectConfig)/sizeof(EW_EntryConfig);
	}
}

/// PSetupToolApp's full compliment of File menu items
EW_EntryConfig fileBarConfig[] =
{
    {EW_FILE_BAR,NEW_MENU_ID,BAR_ENTRY_CASCADE,'N', "fileNewButton", "New",  NULL, NULL, NULL},
    {NEW_MENU_ID,(EW_ENTRY_ID)NEW_PSET_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuNewPSet", "Pattern Setup...", NULL, NULL, NULL},
    {NEW_MENU_ID,(EW_ENTRY_ID)NEW_WFT_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuNewWFT", "WaveformTable...",  NULL, NULL, NULL},
    {NEW_MENU_ID,(EW_ENTRY_ID)NEW_SREF_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuNewSRef", "SyncTable...",  NULL, NULL, NULL},
    {NEW_MENU_ID,(EW_ENTRY_ID)NEW_AMAP_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuNewAMap", "AliasMap...",  NULL, NULL, NULL},
    {NEW_MENU_ID,(EW_ENTRY_ID)NEW_FSET_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuNewFSet", "FormatSet...",  NULL, NULL, NULL},
    {EW_FILE_BAR,OPEN_MENU_ID,BAR_ENTRY_CASCADE,0, "fileOpenButton", "Open",  NULL, NULL, NULL},
    {OPEN_MENU_ID,(EW_ENTRY_ID)OPEN_PSET_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuOpenPSet", "Pattern Setup...", NULL, NULL, NULL},
    {OPEN_MENU_ID,(EW_ENTRY_ID)OPEN_WFT_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuOpenWFT","WaveformTable...",  NULL, NULL, NULL},
    {OPEN_MENU_ID,(EW_ENTRY_ID)OPEN_SREF_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuOpenSRef","SyncTable...",  NULL, NULL, NULL},
    {OPEN_MENU_ID,(EW_ENTRY_ID)OPEN_AMAP_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuOpenAMap","AliasMap...",  NULL, NULL, NULL},
    {OPEN_MENU_ID,(EW_ENTRY_ID)OPEN_FSET_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuOpenFSet","FormatSet...",  NULL, NULL, NULL},
    {EW_FILE_BAR,CLOSE_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuClose", "Close", "Ctrl<Key>W", "Ctrl+W", NULL},
    {EW_FILE_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "fileSeparator1","fileSeparator1", NULL, NULL, NULL},
    {EW_FILE_BAR,RENAME_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuRename", "Rename...",  NULL, NULL, NULL},
    {EW_FILE_BAR,CLONE_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuClone", "Clone...",  NULL, NULL, NULL},
    {EW_FILE_BAR,DELETE_MENU_ID,BAR_ENTRY_BUTTON,0,"fileMenuDelete", "Delete...",  NULL, NULL, NULL},
    {EW_FILE_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "fileSeparator2","fileSeparator2", NULL, NULL, NULL},
    {EW_FILE_BAR,PRINT_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuPrint","Print...",  NULL, NULL, NULL},
    {EW_FILE_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "fileSeparator5","fileSeparator5", NULL, NULL, NULL},
    {EW_FILE_BAR,EXIT_MENU_ID,BAR_ENTRY_BUTTON,0, "fileMenuExit","Exit", NULL, NULL, NULL}
};

/// PSetupToolApp's full compliment of Edit menu items
EW_EntryConfig editBarConfig[] =
{
    {EW_EDIT_BAR,UNDO_MENU_ID,BAR_ENTRY_BUTTON,'U', "editUndoButton","Undo",  "Ctrl<Key>z", "Ctrl+Z", NULL},
    {EW_EDIT_BAR,REDO_MENU_ID,BAR_ENTRY_BUTTON,'R',"editRedoButton", "Redo",  "Ctrl<Key>y", "Ctrl+Y", NULL},
    {EW_EDIT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "editSeparator1","editSeparator1", NULL, NULL, NULL},
    {EW_EDIT_BAR,CUT_MENU_ID,BAR_ENTRY_BUTTON,'t', "editCutButton","Cut",  "Ctrl<Key>x", "Ctrl+X", NULL},
    {EW_EDIT_BAR,COPY_MENU_ID,BAR_ENTRY_BUTTON,'C', "editCopyButton","Copy",  "Ctrl<Key>c", "Ctrl+C", NULL},
    {EW_EDIT_BAR,PASTE_MENU_ID,BAR_ENTRY_BUTTON,'P',"editPasteButton", "Paste",  "Ctrl<Key>v", "Ctrl+V", NULL},
    {EW_EDIT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "editSeparator2","editSeparator2", NULL, NULL, NULL},
    {EW_EDIT_BAR,(EW_ENTRY_ID)OUTLINE_CUT_MENU_ID,BAR_ENTRY_BUTTON,'O', "editOutlineCutButton","Outline Cut",  "Shift Ctrl<Key>x", "Shift+Ctrl+X", NULL},
    {EW_EDIT_BAR,(EW_ENTRY_ID)OUTLINE_COPY_MENU_ID,BAR_ENTRY_BUTTON,'l', "editOutlineCopyButton","Outline Copy",  "Shift Ctrl<Key>c", "Shift+Ctrl+C", NULL},
    {EW_EDIT_BAR,(EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID,BAR_ENTRY_BUTTON,'i',"editOutlinePasteButton", "Outline Paste",  "Shift Ctrl<Key>v", "Shift+Ctrl+V", NULL},
    {EW_EDIT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "editSeparator3","editSeparator3", NULL, NULL, NULL},
    {EW_EDIT_BAR,FIND_MENU_ID,BAR_ENTRY_BUTTON,0,"editFindButton", "Find...",  NULL, NULL, NULL},
    {EW_EDIT_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0,"editSeparator4" "editSeparator4", NULL, NULL, NULL},
    {EW_EDIT_BAR,COMMENTS_MENU_ID,BAR_ENTRY_BUTTON,0,"editMenuComments", "Comments...",  NULL, NULL, NULL}
};



/// PSetupToolApp's full compliment of Setup menu items
EW_EntryConfig setupBarConfig[] =
{
    {EW_SETUP_BAR,(EW_ENTRY_ID)TESTER_REPORT_MENU_ID,BAR_ENTRY_BUTTON,'T', "testerReportButton","Tester Resource Report...",  NULL, NULL, NULL},
    {EW_SETUP_BAR,(EW_ENTRY_ID)VALIDATE_MENU_ID,BAR_ENTRY_BUTTON,'V',"setupValidateButton", "Validate",  NULL, NULL, NULL}
    };

/// PSetupToolApp's full compliment of Pattern menu items
EW_EntryConfig patternBarConfig[] =
{
    {(EW_ENTRY_ID)EW_PATTERN_BAR,(EW_ENTRY_ID)RECOMPPAT_MENU_ID,BAR_ENTRY_BUTTON,
        'R', "recompPatButton", "Recompile Patterns ...",  NULL, NULL, NULL},
    {(EW_ENTRY_ID)EW_PATTERN_BAR,(EW_ENTRY_ID)RESYNCPAT_MENU_ID,BAR_ENTRY_BUTTON,
    // GEO
    //    'M', "resyncPatButton", "Mark Patterns For Reload ...",  NULL, NULL, NULL}
    'M', "resyncPatButton", "Revert Patterns ...",  NULL, NULL, NULL}
};

/// PSetupToolApp's full compliment of View menu items
EW_EntryConfig viewBarConfig[] =
{
    {EW_VIEW_BAR,DISPLAY_MENU_ID,BAR_ENTRY_CASCADE,'D', "viewDisplayButton","Display",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,VALUE_MENU_ID,BAR_ENTRY_TOGGLE,'V',"viewValueButton", "Value",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,EXPR_MENU_ID,BAR_ENTRY_TOGGLE,'E', "viewExpressionButton","Expression",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,MVALUE_MENU_ID,BAR_ENTRY_TOGGLE,'M',"viewMValueButton", "MultiValue",  NULL, NULL, NULL},
    {DISPLAY_MENU_ID,MRANGE_MENU_ID,BAR_ENTRY_TOGGLE,'R',"viewMRangeButton", "MultiRange",  NULL, NULL, NULL},
    {EW_VIEW_BAR,TOOLBAR_MENU_ID,BAR_ENTRY_CASCADE,'T',"viewToolbarsButton", "Tool Bars",  NULL, NULL, NULL},
    {TOOLBAR_MENU_ID,STANDARD_MENU_ID,BAR_ENTRY_TOGGLE,'S',"viewMenuStandard", "Standard",  NULL, NULL, NULL},
    {TOOLBAR_MENU_ID,OBJECT_MENU_ID,BAR_ENTRY_TOGGLE,'O', "viewMenuObject","Object",  NULL, NULL, NULL},
    {EW_VIEW_BAR,FORMULA_MENU_ID,BAR_ENTRY_TOGGLE,0, "viewMenuFormula","Formula Bar",  NULL, NULL, NULL},
    {EW_VIEW_BAR,STATUS_MENU_ID,BAR_ENTRY_TOGGLE,0, "viewMenuStatus","Status Bar",  NULL, NULL, NULL},
    {EW_VIEW_BAR,ENABLE_TIPS_MENU_ID,BAR_ENTRY_TOGGLE,'n', "viewMenuEnableToolTips","Enable Tool Tips",  NULL, NULL, NULL},
    {EW_VIEW_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "viewSeparator1","viewSeparator1", NULL, NULL, NULL},
    {EW_VIEW_BAR,(EW_ENTRY_ID)BROWSER_MENU_ID, BAR_ENTRY_TOGGLE,'B', "viewMenuEnableBrowser","Enable Browser View",  NULL, NULL, NULL},
    {EW_VIEW_BAR,UNHIDE_MENU_ID,BAR_ENTRY_BUTTON,'h',"viewUnhideButton", "Unhide",  NULL, NULL, NULL},
    {EW_VIEW_BAR,EXPAND_ALL_MENU_ID,BAR_ENTRY_BUTTON,'E',"viewExapandButton", "Expand All",  NULL, NULL, NULL},
    {EW_VIEW_BAR,COLLAPSE_ALL_MENU_ID,BAR_ENTRY_BUTTON,'C',"viewCollapseButton", "Collapse All",  NULL, NULL, NULL},
    {EW_VIEW_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "viewSeparator2","viewSeparator2", NULL, NULL, NULL},

    {EW_VIEW_BAR,SITES_MENU_ID,BAR_ENTRY_BUTTON,0, "viewMenuSites","Select Sites...",  NULL, NULL, NULL},
    {EW_VIEW_BAR,(EW_ENTRY_ID)EXTENDED_PERIODS_MENU_ID,BAR_ENTRY_BUTTON,0, "viewMenuExtendedPeriods","Extended Cycles...",  NULL, NULL, NULL},

    {EW_VIEW_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "viewSeparator3","viewSeparator3", NULL, NULL, NULL},
    {EW_VIEW_BAR,(EW_ENTRY_ID)OUTPUT_DISPLAY_MENU_ID, BAR_ENTRY_TOGGLE,'O', "viewMenuEnableOutputDisplay","Enable Output ...",  NULL, NULL, NULL}

};

EW_EntryConfig optionsBarConfig[] =
{
    {EW_OPTIONS_BAR,XDEFAULTS_MENU_ID,BAR_ENTRY_BUTTON,'X', "optionsDefaultsButton","Xdefaults...",  NULL, NULL, NULL},
    {EW_OPTIONS_BAR,SAVE_GEO_MENU_ID,BAR_ENTRY_BUTTON,'t', "optionsSaveGeoButton","Save Geometry",  NULL, NULL, NULL}
};


EW_EntryConfig helpBarConfig[] =
{
    {EW_HELP_BAR,ON_TOOL_MENU_ID,BAR_ENTRY_BUTTON,0, "ontoolButton","On PatternSetupTool...",  NULL, NULL, NULL},
    {EW_HELP_BAR,ON_ENVISION_MENU_ID,BAR_ENTRY_BUTTON,0, "indexButton","Index...",  NULL, NULL, NULL},
    {EW_HELP_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "helpSeparator1","helpSeparator1", NULL, NULL, NULL},
    {EW_HELP_BAR,WHATS_THIS_MENU_ID,BAR_ENTRY_BUTTON,'T', "helpWhatsThisButton","What's This?",  NULL, "SHIFT+F1", NULL},
    {EW_HELP_BAR,SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,0, "helpSeparator2","helpSeparator2", NULL, NULL, NULL},
    {EW_HELP_BAR,VERSION_MENU_ID,BAR_ENTRY_BUTTON,0,"versionButton", "About PatternSetupTool...",  NULL, NULL, NULL}
};


/// PSetupToolApp is being asked to provide the contents of a menu
void PSetupToolApp::getMenubarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries)
{
    switch(bar_id)
    {
        case EW_FILE_BAR:
            *entryArray = fileBarConfig;
            *num_entries = sizeof(fileBarConfig)/sizeof(EW_EntryConfig);
            break;
        case EW_EDIT_BAR:
            *entryArray = editBarConfig;
            *num_entries = sizeof(editBarConfig)/sizeof(EW_EntryConfig);
            break;
        case EW_VIEW_BAR:
            *entryArray = viewBarConfig;
             *num_entries = sizeof(viewBarConfig)/sizeof(EW_EntryConfig);
             break;
        case EW_SETUP_BAR:
            *entryArray = setupBarConfig;
            *num_entries = sizeof(setupBarConfig)/sizeof(EW_EntryConfig);
            break;
        case EW_PATTERN_BAR:
            *entryArray = patternBarConfig;
            *num_entries = sizeof(patternBarConfig)/sizeof(EW_EntryConfig);
            break;
        case EW_OPTIONS_BAR:
             *entryArray = optionsBarConfig;
             *num_entries = sizeof(optionsBarConfig)/sizeof(EW_EntryConfig);
             break;
        case EW_HELP_BAR:
             *entryArray = helpBarConfig;
             *num_entries = sizeof(helpBarConfig)/sizeof(EW_EntryConfig);
             break;
    }
}

// no editor and no object
EW_EntryValue noEditors[] =
{
    {NEW_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_PSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_WFT_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_SREF_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_AMAP_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_FSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {OPEN_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_PSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_WFT_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_SREF_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_AMAP_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_FSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {CLOSE_MENU_ID,BAR_ENTRY_BUTTON,False,False},
    {SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,True,False},
    {RENAME_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {CLONE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {DELETE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {PRINT_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {EXIT_MENU_ID,BAR_ENTRY_BUTTON,True,False},

 //   {UNDO_MENU_ID,BAR_ENTRY_BUTTON,False, False},
 //   {REDO_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {CUT_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {COPY_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {PASTE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {FIND_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {COMMENTS_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {DISPLAY_MENU_ID,BAR_ENTRY_CASCADE,True, False},
    {VALUE_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {EXPR_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {MVALUE_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {MRANGE_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {TOOLBAR_MENU_ID,BAR_ENTRY_CASCADE,True, False},
    {STANDARD_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {OBJECT_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {FORMULA_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {STATUS_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {ENABLE_TIPS_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {(EW_ENTRY_ID)BROWSER_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {(EW_ENTRY_ID)OUTLINE_CUT_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)OUTLINE_COPY_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)VALIDATE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)TESTER_REPORT_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {(EW_ENTRY_ID)RECOMPPAT_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)RESYNCPAT_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {UNHIDE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {EXPAND_ALL_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {COLLAPSE_ALL_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {SITES_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)EXTENDED_PERIODS_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {XDEFAULTS_MENU_ID,BAR_ENTRY_BUTTON, True, False},
    {SAVE_GEO_MENU_ID,BAR_ENTRY_BUTTON, True, False},

    {ON_TOOL_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {ON_ENVISION_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {WHATS_THIS_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {VERSION_MENU_ID,BAR_ENTRY_BUTTON,True, False}
};

// if we have an editor then we have an object
// if we have an object, then we have an editor (do not consider the browser in this)
EW_EntryValue someEditors[] =
{
    {NEW_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_PSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_WFT_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_SREF_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_AMAP_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)NEW_FSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {OPEN_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_PSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_WFT_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_SREF_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_AMAP_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {(EW_ENTRY_ID)OPEN_FSET_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {CLOSE_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {SEPARATOR_MENU_ID,BAR_ENTRY_SEPARATOR,True,False},
    {EXIT_MENU_ID,BAR_ENTRY_BUTTON,True,False},
    {RENAME_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {CLONE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {DELETE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {PRINT_MENU_ID,BAR_ENTRY_BUTTON,True, False},

 //   {UNDO_MENU_ID,BAR_ENTRY_BUTTON,True, False},
 //   {REDO_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {CUT_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {COPY_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {PASTE_MENU_ID,BAR_ENTRY_BUTTON,True, False},

    {(EW_ENTRY_ID)OUTLINE_CUT_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)OUTLINE_COPY_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {FIND_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {COMMENTS_MENU_ID,BAR_ENTRY_BUTTON,True, False},

    {DISPLAY_MENU_ID,BAR_ENTRY_CASCADE,True, False},
    {VALUE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {EXPR_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {MVALUE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {MRANGE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {TOOLBAR_MENU_ID,BAR_ENTRY_CASCADE,True, False},
    {STANDARD_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {OBJECT_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {FORMULA_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {STATUS_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {ENABLE_TIPS_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {(EW_ENTRY_ID)BROWSER_MENU_ID,BAR_ENTRY_TOGGLE,True, False},
    {(EW_ENTRY_ID)VALIDATE_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)TESTER_REPORT_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {(EW_ENTRY_ID)RECOMPPAT_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {(EW_ENTRY_ID)RESYNCPAT_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {UNHIDE_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {EXPAND_ALL_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {COLLAPSE_ALL_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {SITES_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {(EW_ENTRY_ID)EXTENDED_PERIODS_MENU_ID,BAR_ENTRY_BUTTON,False, False},

    {XDEFAULTS_MENU_ID,BAR_ENTRY_BUTTON, True, False},
    {SAVE_GEO_MENU_ID,BAR_ENTRY_BUTTON, True, False},

    {ON_TOOL_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {ON_ENVISION_MENU_ID,BAR_ENTRY_BUTTON,True, False},
    {WHATS_THIS_MENU_ID,BAR_ENTRY_BUTTON,False, False},
    {VERSION_MENU_ID,BAR_ENTRY_BUTTON,True, False}
};


void updateMenuButtonSize(Widget button)
{
    if(button)
    {
        XmString currentStr = NULL;
        XmFontList fontlist = NULL;/* do not free */
        Dimension oldWidth = 175;

        Dimension MIN_MENU_WIDTH = 175;
        Dimension MAX_MENU_WIDTH = 320;
        Dimension FUDGE = 100;

        XtVaGetValues ( button, XmNlabelString, &currentStr, XmNfontList, &fontlist, XmNwidth, &oldWidth, NULL );
        if (currentStr && !XmStringEmpty(currentStr) && fontlist)
        {
            Dimension width = XmStringWidth(fontlist, currentStr) + FUDGE;
            width = width < MIN_MENU_WIDTH ? MIN_MENU_WIDTH : width;
            width = width > MAX_MENU_WIDTH ? MAX_MENU_WIDTH : width;

            XtVaSetValues(button, XmNwidth, width, NULL);
        }
        if (currentStr) XmStringFree(currentStr);
    }
}
void PSetupToolApp::setAppMenus(EW_EntryValue * appEntries, int num_entries, EW_EntryValue * value)
{
    if(value && appEntries)
    {
        // the undo and redo get their sensitivity values from the undo list
        if(value->_entry_id == UNDO_MENU_ID)
        {
            value->_sensistive = m_SharedUndoList?m_SharedUndoList->UndoDataAvailable(): False;
            EW_MotifMenubarManager * menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();
            if(menubarManager)
            {
                Widget editMenuUndo = menubarManager->GetEntryWidget(EW_EDIT_BAR, UNDO_MENU_ID);
                updateMenuButtonSize(editMenuUndo);
            }
        }
        else if(value->_entry_id == REDO_MENU_ID)
        {
            value->_sensistive = m_SharedUndoList?m_SharedUndoList->RedoDataAvailable(): False;
            EW_MotifMenubarManager * menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();
             if(menubarManager)
             {
                 Widget editMenuRedo = menubarManager->GetEntryWidget(EW_EDIT_BAR, REDO_MENU_ID);
                 updateMenuButtonSize(editMenuRedo);
             }
        }
        else
        {
            for(int ii = 0; ii < num_entries; ii++)
            {
                if(value->_entry_id == appEntries[ii]._entry_id)
                {
                    value->_sensistive = appEntries[ii]._sensistive;
                    break;
                }
            }
        }
    }
}


// there are four cases:
// we do NOT have an object:
// case 1: We have a browser and we don't have an object
// case 2: We don't have a browser and we don't have an object
// or we have an object:
// case 3: We have a browser and an object [may be an editor also]
// case 4: We don't have a browser, but we have an object [may be an editor also]

void PSetupToolApp::UpdateValues(EW_EntryValue * values, int num_values)
{
    if(values && num_values > 0)
    {
        EW_Editor * editor = GetActiveEditor();
        Browser *   browser = GetBrowser();

        // now do the applicaiton
        for(int ii = 0; ii < num_values; ii++)
        {
            // start out by turning everything off
            values[ii]._sensistive = False;

            if(editor == NULL)
            {
                int num_entries = sizeof(noEditors)/sizeof(EW_EntryValue);
                setAppMenus(noEditors, num_entries, &values[ii]);
            }
            else
            {
                int num_entries = sizeof(someEditors)/sizeof(EW_EntryValue);
                setAppMenus(someEditors, num_entries, &values[ii]);

                // the undo and redo get their sensitivity values from the undo list
                if(values[ii]._entry_id != UNDO_MENU_ID && values[ii]._entry_id != REDO_MENU_ID)
                {
                    editor->SetEditorMenus(&values[ii]);
                }

            }

            // the undo and redo get their sensitivity values from the undo list
            if(browser && values[ii]._entry_id != UNDO_MENU_ID && values[ii]._entry_id != REDO_MENU_ID)
            {
                browser->SetEditorMenus(&values[ii]);
            }
        }
    }
}

EW_EditorFactory * PSetupToolApp::createEditorFactory()
{
    EDITOR_BUILDER_FUNC builderArray[13];
    int index = 0;
    builderArray[index] = browserBuilder;index++;
    builderArray[index] = waveformTableBuilder;index++;
    builderArray[index] = pinModesBuilder;index++;
    builderArray[index] = clockBuilder;index++;
    builderArray[index] = patListBuilder;index++;
    builderArray[index] = syncRefBuilder;index++;
    builderArray[index] = aliasMapBuilder;index++;
    builderArray[index] = formatSetBuilder;index++;
    //builderArray[index] = formatSetListBuilder;index++;
    builderArray[index] = patBurstListBuilder;index++;
    builderArray[index] = burstBuilder;index++;
    builderArray[index] = waveformFormatSetBuilder;index++;
    builderArray[index] = waveformAliasMapBuilder;index++;

    return new EW_EditorFactory(sizeof(builderArray)/sizeof(EDITOR_BUILDER_FUNC), builderArray);
}

/// onStandardToolbarSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onStandardToolbarSelect(EW_ENTRY_ID entry_id , EW_Element *)
{
    switch(entry_id)
    {
        case OPEN_MENU_ID:
                file_open_cb( entry_id ) ;
            break;
        case NEW_MENU_ID:
                file_new_cb( entry_id ) ;
            break;

        case PRINT_MENU_ID:
            file_print_cb();
            break;

        case CUT_MENU_ID:
            edit_cut_cb(NULL, NULL, NULL);
            break;
        case COPY_MENU_ID:
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case PASTE_MENU_ID:
            edit_paste_cb(NULL, NULL, NULL);
            break;
        case UNDO_MENU_ID:
        break;
        case REDO_MENU_ID:
        break;
        case FIND_MENU_ID:
            edit_find_cb();
        break;

        case COMMENTS_MENU_ID:
             edit_comments_cb( );
        break;
        case SAVE_GEO_MENU_ID:
            options_save_geo_cb();
        break;
        case ZOOMOUT_ID:
        case ZOOMIN_ID:
            toolbar_zoom_cb(entry_id == ZOOMIN_ID);
        break;
    }
}

void PSetupToolApp::onObjectToolbarSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
{
    switch(entry_id)
    {
        case VALUE_MENU_ID:
        case EXPR_MENU_ID:
        case MVALUE_MENU_ID:
        case MRANGE_MENU_ID:
            display_mode_cb( entry_id, from_element);
            break;
        case OBJECT_BUTTON_ID:
            file_open_cb( entry_id) ;
            break;
        case OBJECT_TEXT_ID:
            text_open_cb(entry_id, from_element);
            break;
        case BROWSER_BAR_ID:
            // show browser
            browser_button_cb(entry_id, from_element);
            break;
    }
}

/// this dumps the caching of the data model, it does nothing to the spreadsheet structure or cache
void PSetupToolApp::ClearViews()
{
    /// \todo FIXME ClearViews should send a message to the editors saying we've cleared there views.

    if (m_SharedPatListView) m_SharedPatListView->ClearView();
    if (m_SharedPinModesView) m_SharedPinModesView->ClearView();
    if (m_SharedClockView) m_SharedClockView->ClearView();
    if (m_SharedWFTViewData)
    {
        int max_views = m_SharedWFTViewData->GetNumViewData();
        for(int index = 0; index < max_views; index++)
        {
            // we only squish on the last one
            WaveformTableInternalViewData * viewData = m_SharedWFTViewData->ClearInternalView(index, index == max_views-1);
            if(viewData){delete viewData; viewData = NULL;}
        }
    }
    if (m_SharedAliasView) m_SharedAliasView->ClearView();
    if (m_SharedFormatView) m_SharedFormatView->ClearView();
    if (m_SharedPatBurstListView) m_SharedPatBurstListView->ClearView();
    if (m_SharedBurstView) m_SharedBurstView->ClearView();
    if (m_SharedWFSView) m_SharedWFSView->ClearView();
    if (m_SharedWAMView) m_SharedWAMView->ClearView();
}

PSetupEditor * PSetupToolApp::GetCachedEditor(int editor_type)
{
    PSetupLayout * polo = (PSetupLayout*)GetLayoutManager();
    if(polo == NULL){return NULL;}
    return polo->GetCachedEditor(editor_type);
}

/// for each cached editor we find, zap it's caches
void PSetupToolApp::ZapAllCaches()
{
    PSetupEditor * ped = GetCachedEditor(EW_PIN_MODES_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_PATTERN_LIST_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_CLOCK_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_ALIAS_MAP_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_FORMAT_SET_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_PBURST_LIST_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_PATTERN_BURST_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_WAVEFORM_FORMAT_SET_EDITOR);
    if(ped){ped->FlushContents();}
    ped = GetCachedEditor(EW_WAVEFORM_ALIAS_MAP_EDITOR);
    if(ped){ped->FlushContents();}
}

/// onFileMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onFileMenuSelect(EW_ENTRY_ID entry_id , EW_Element * )
{
    switch(entry_id)
    {
        case OPEN_PSET_MENU_ID:
        case OPEN_WFT_MENU_ID:
        case OPEN_SREF_MENU_ID:
        case OPEN_AMAP_MENU_ID:
        case OPEN_FSET_MENU_ID:
                file_open_cb( entry_id);
            break;
        case NEW_PSET_MENU_ID:
        case NEW_WFT_MENU_ID:
        case NEW_SREF_MENU_ID:
        case NEW_AMAP_MENU_ID:
        case NEW_FSET_MENU_ID:
                file_new_cb( entry_id ) ;
            break;
        case CLOSE_MENU_ID:
            CloseObject();
            break;
        case RENAME_MENU_ID:
            file_rename_cb();
        break;
        case CLONE_MENU_ID:
            file_clone_cb();
        break;
        case DELETE_MENU_ID:
             file_delete_cb();
        break;
        case PRINT_MENU_ID:
            file_print_cb();
        break;
        case EXIT_MENU_ID:
            file_exit_cb( );
            break;
    }
}

/// onEditMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onEditMenuSelect(EW_ENTRY_ID entry_id , EW_Element * )
{
    switch(entry_id)
    {
        case UNDO_MENU_ID:
        case REDO_MENU_ID:
            break;
        case CUT_MENU_ID:
            edit_cut_cb(NULL, NULL, NULL);
            break;
        case COPY_MENU_ID:
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case PASTE_MENU_ID:
            edit_paste_cb(NULL, NULL, NULL);
            break;
        case OUTLINE_CUT_MENU_ID:
            edit_outline_cut_cb(NULL, NULL, NULL);
            break;
        case OUTLINE_COPY_MENU_ID:
             edit_outline_copy_cb(NULL, NULL, NULL);
             break;
        case OUTLINE_PASTE_MENU_ID:
             edit_outline_paste_cb(NULL, NULL, NULL);
             break;
        case FIND_MENU_ID:
            edit_find_cb();
            break;
        case COMMENTS_MENU_ID:
             edit_comments_cb( );
            break;
    }
}


/// onEditMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onSetupMenuSelect(EW_ENTRY_ID entry_id , EW_Element * )
{
    switch(entry_id)
    {
        case TESTER_REPORT_MENU_ID:
            invokeTesterReport();
            break;
        case VALIDATE_MENU_ID:
            validateObject();
            break;
    }
}

void PSetupToolApp::onPatternMenuSelect(EW_ENTRY_ID entry_id , EW_Element * )
{
    PatListEditor * editor = (PatListEditor*)GetActiveEditor();
    if(editor == NULL || editor->GetEditorType() != EW_PATTERN_LIST_EDITOR) { return; }

    switch(entry_id)
    {
        case RECOMPPAT_MENU_ID:
            editor->invokeRecompileDlg();
            break;
        case RESYNCPAT_MENU_ID:
            editor->invokeMarkForReloadDlg();
            break;
    }
}

void PSetupToolApp::onViewMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
{
    switch(entry_id)
    {
        // requires application and editor handling.
        case VALUE_MENU_ID:
        case EXPR_MENU_ID:
        case MVALUE_MENU_ID:
        case MRANGE_MENU_ID:
            display_mode_cb( entry_id, from_element);
            break;
        // requires editor only handling
        case UNHIDE_MENU_ID:
            unhide_cb();
            break;
        case EXPAND_ALL_MENU_ID:
            Expand_cb(True);
            break;
        case COLLAPSE_ALL_MENU_ID:
            Expand_cb(False);
             break;

        // requires application only handling
        case BROWSER_MENU_ID:
        case STANDARD_MENU_ID:
        case OBJECT_MENU_ID:
        case FORMULA_MENU_ID:
        case STATUS_MENU_ID:
            view_toolbar_toggle_cb(entry_id, from_element);
            break;

        case ENABLE_TIPS_MENU_ID:
            // sbadalya 151082 12-11-2013
            ToggleToolTip();
            break;

        case SITES_MENU_ID:
            view_site_cb();
            break;
        case EXTENDED_PERIODS_MENU_ID:
            // canvas size determines the width of the graphics drawing column.
            // #cycles * sheet widget width

            break;

        case OUTPUT_DISPLAY_MENU_ID:
            view_output_display();
            break;
    }
}

void PSetupToolApp::Expand_cb(Boolean expand, Boolean addUndo)
{
    PSetupEditor * ed = (PSetupEditor*)GetActiveEditor();
    if(ed)
    {
        ed->ExpandAll(expand);
        if(addUndo)
        {
           m_SharedUndoList->AddOp(new editorCommandOp( expand?ED_OP_EXPAND:ED_OP_COLLAPSE, ed->GetSheet(), NULL, 0,
                                                        expand?"Expand All":"Collapse All"),  False);
        }
    }

}

///onOptionsMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onOptionsMenuSelect(EW_ENTRY_ID entry_id , EW_Element *)
{
    switch(entry_id)
    {
        case XDEFAULTS_MENU_ID:
            options_xdefaults_cb();
            break;
        case SAVE_GEO_MENU_ID:
            options_save_geo_cb();
            break;
    }
}
/// onHelpMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element)
void PSetupToolApp::onHelpMenuSelect(EW_ENTRY_ID entry_id , EW_Element *)
{
    switch(entry_id)
    {
        // send all of these to the help callback. It will deal w/ what to do
        case ON_TOOL_MENU_ID:
        case ON_ENVISION_MENU_ID:
        case VERSION_MENU_ID:
            help_cb(entry_id);
            break;
    }
}

void PSetupToolApp::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1( PSET_TOOL, BIT_10, 0, "PSetupToolApp::onMenuSelect got event %d", entry_id);
            //fprintf(stderr, "PSetupToolApp::onMenuSelect got event %d\n", entry_id);

            if( entry_id < EW_EDIT_BAR)
            {
                onFileMenuSelect(entry_id, from_element);
            }
            else if(entry_id < EW_VIEW_BAR)
            {
                onEditMenuSelect(entry_id, from_element);
            }
            else if(entry_id < EW_SETUP_BAR)
            {
                onViewMenuSelect(entry_id, from_element);
            }
            else if(entry_id < (EW_ENTRY_ID)EW_PATTERN_BAR)
            {
                onSetupMenuSelect(entry_id, from_element);
            }
            else if(entry_id < EW_OPTIONS_BAR)
            {
                onPatternMenuSelect(entry_id, from_element);
            }
            else if(entry_id < EW_HELP_BAR)
            {
                onOptionsMenuSelect(entry_id, from_element);
            }
            else
            {
                onHelpMenuSelect(entry_id, from_element);
            }
        }
    }
}

void PSetupToolApp::onToolbarSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();

        TR_DEBUG1( PSET_TOOL, BIT_10, 0, "PSetupToolApp::onToolbarSelect got event %d\n",
                barEntry?barEntry->GetEntryId():-1);
       // fprintf(stderr, "PSetupToolApp::onToolbarSelect got event %d\n",
       //         barEntry?barEntry->GetEntryId():-1);

        // the toolbar composites don't support selected
        if(barEntry && !barEntry->IsComposite())
        {
            EW_MotifToolbarLeaf * leaf = (EW_MotifToolbarLeaf*)barEntry;

            // the toolbar entries are not as nicely organized as the menu bar's
            // so, we have to ask what bar this belongs to...
            EW_MotifToolbarComposite * holder = leaf->GetMotifHolder();
            if(holder)
            {
                EW_ENTRY_ID bar_id = holder->GetEntryId();
                switch(bar_id)
                {
                    case EW_STANDARD_BAR:
                        onStandardToolbarSelect(leaf->GetEntryId(), from_element);
                        break;
                    case EW_OBJECT_BAR:
                    case DISPLAY_MENU_ID:
                        onObjectToolbarSelect(leaf->GetEntryId(), from_element);
                        break;
                }
            }
        }
    }
}

void PSetupToolApp::CloseEditor(EW_Editor * ed)
{
    Browser * browser  = GetBrowser();
    EW_Editor * activeEd  = GetActiveEditor();
    if(ed && ed == browser)
    {
        CloseBrowser(True);
    }
    else if(ed && ed == activeEd)
    {
        CloseActiveEditor();
    }
}


void PSetupToolApp::DoBrowserToggle(Boolean addUndo)
{
    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();
    if(menubarManager== NULL)  {return;}

    Boolean is_set = False;
    Boolean is_sensitive = True;

    // ToggleBrowser is based off of the setting of the menu... so toggle that and then call
    // ToggleBrowser
    menubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, True, !!GetBrowser());
    menubarManager->GetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, &is_sensitive, &is_set);
    menubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, True, !is_set);

    toggleBrowser();

    if(addUndo)
    {
       m_SharedUndoList->AddOp(new editorCommandOp( ED_OP_TOGGLE_BROWSER, NULL, NULL, 0, "Toggle Browser"),  False);
    }
}

void PSetupToolApp::toggleBrowser()
{
    Boolean is_set = False;
    Boolean is_sensitive = True;
    EW_MotifMenubarManager* menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();
    if(menubarManager)
    {
        menubarManager->GetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, &is_sensitive, &is_set);

        if (is_set && GetBrowser()==NULL)
        {
            // we have to create a display the browser w/ the application's browser view
            BrowserViewData * browserView = GetBrowserView();
            LoadBrowser(browserView);
            menubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, True, True);
        }
        else if(!is_set && GetBrowser()!=NULL)
        {
            // close the browser
            CloseBrowser(False);
            menubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, True, False);
        }
    }
}

void PSetupToolApp::CloseBrowser(Boolean addUndo)
{
    PSetupLayout * molo = (PSetupLayout*)GetLayoutManager();
    BrowserViewData * browserView = GetBrowserView();
    Browser * browser  = GetBrowser();
    if(molo && browser && browserView)
    {
        browserView->StoreView(browser);
        molo->DeleteEditor(EW_WEST, 0,0 );
        molo->CheckConstraints();

        EW_MotifMenubarManager* menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();
        if(menubarManager)
        {
            // since we're closing the browser, update the view menu
            menubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, True, False);
        }

        if(addUndo)
        {
           m_SharedUndoList->AddOp(new editorCommandOp( ED_OP_TOGGLE_BROWSER, NULL, NULL, 0, "Toggle Browser"),  False);
        }

    }
}


void PSetupToolApp::CloseObject()
{
    // close any active editor
    CloseActiveEditor();

    // clear the browser
    EW_Context * objContext = new EW_Context("", EV_NOTHING, EW_BROWSER_EDITOR);
    UpdateBrowserView(objContext);
    delete objContext;
    objContext = NULL;

    // clear the views
    ClearViews();

    // now rebuild the structures of all of the created Editors,
    ResetInternals();

    // close all dialogs

    AbortDialogs();
}

void PSetupToolApp::AbortDialogs()
{
    if(_pinFinderDlog)
    {
        XtUnmanageChild(_pinFinderDlog);
    }
    if(findStringBox)
    {
        XtUnmanageChild(findStringBox);
    }
    if(openFinder)
    {
        openFinder->Hide();
    }
    if(comment_dlog)
    {
        XtUnmanageChild(comment_dlog);
    }
    if(siteDlogWidget)
    {
        XtUnmanageChild(siteDlogWidget);
    }
    if(m_searchPinsBox)
    {
        XtUnmanageChild(m_searchPinsBox);
    }
    if(pWFRInheritanceDlg)
    {
        pWFRInheritanceDlg->Hide();
    }
    PSetupLayout * polo = (PSetupLayout*)GetLayoutManager();
    if(polo == NULL){return;}

    // for each of our editor's we have to call them to close their private dialogs.
    // not using a for loop b/c these are defines and not guaranteed to be contiguous

    // EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR+1)
    PSetupEditor * ped = polo->GetCachedEditor(EW_PIN_MODES_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_PATTERN_LIST_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_CLOCK_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_SYNC_REF_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_ALIAS_MAP_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_FORMAT_SET_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_PBURST_LIST_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_PATTERN_BURST_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_FORMAT_SET_EDITOR);
    if(ped){ped->AbortDialogs();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_ALIAS_MAP_EDITOR);
    if(ped){ped->AbortDialogs();}
}

/**
 * for each cached editor that we find, call it's resetInternals not suppressing the
 * redraw all.
 */
void PSetupToolApp::ResetInternals()
{
    PSetupLayout * polo = (PSetupLayout*)GetLayoutManager();
    if(polo == NULL){return;}

    // for each of our editor's we have to call them to reset their internals.
    // not using a for loop b/c these are defines and not guaranteed to be contiguous

    // EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR+1)
    PSetupEditor * ped = polo->GetCachedEditor(EW_PIN_MODES_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_PATTERN_LIST_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_CLOCK_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_SYNC_REF_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_ALIAS_MAP_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_FORMAT_SET_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_PBURST_LIST_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_PATTERN_BURST_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_FORMAT_SET_EDITOR);
    if(ped){ped->ResetInternals();}
    ped = polo->GetCachedEditor(EW_WAVEFORM_ALIAS_MAP_EDITOR);
    if(ped){ped->ResetInternals();}
}


/**
 * Eventually calls the editor's ResetInternals
 */
void PSetupToolApp::CloseActiveEditor()
{
    EW_MotifLayout * molo = (EW_MotifLayout*)GetLayoutManager();
    PSetupEditor * ed  = (PSetupEditor*)GetActiveEditor();
    if(molo && ed)
    {
        EW_Context * cxt = ed->GetContext();
        EditorViewData * viewData = NULL;
        if (cxt) {
            viewData = GetViewData(cxt->m_editor_type, cxt->m_name);
            if(viewData)
            {
                viewData->StoreView(ed);
            }
        }
        ed->PrepareUnmanage();
        molo->DeleteEditor(EW_CENTER, 0,0 );
    }
}



/// returns the previously created views except for the time_set_editor which will
/// return the view with the key matching the context name. If one doesn't exist, then
/// one will be created.returns NULL on error
EditorViewData * PSetupToolApp::GetViewData(EW_TYPE context_type, const char * context_name)
{
    if(context_type == EW_BROWSER_EDITOR){return m_SharedBrowserView;}
    else if(context_type == EW_PATTERN_LIST_EDITOR){return m_SharedPatListView;}
    else if(context_type == EW_PIN_MODES_EDITOR){return m_SharedPinModesView;}
    else if(context_type == EW_CLOCK_EDITOR){return m_SharedClockView;}
    else if(context_type == EW_SYNC_REF_EDITOR){return m_SharedSyncView;}
    else if(context_type == EW_ALIAS_MAP_EDITOR){return m_SharedAliasView;}
    else if(context_type == EW_FORMAT_SET_EDITOR){return m_SharedFormatView;}
    else if(context_type == EW_WAVEFORM_TABLE_EDITOR)
    {
        if(m_SharedWFTViewData)
        {
            EditorViewData * view_data = m_SharedWFTViewData->GetInternalViewData(context_name);
            if(view_data == NULL)
            {
                WaveformTableInternalViewData * wftview = new WaveformTableInternalViewData(this);
                if ( m_SharedWFTViewData->SetInternalViewData(context_name, wftview) < 0 )
                {
                    delete wftview;
                }
    
                view_data = m_SharedWFTViewData->GetInternalViewData(context_name);
            }
            return view_data;
        }
    }
    else if(context_type == EW_PBURST_LIST_EDITOR){return m_SharedPatBurstListView;}
    else if(context_type == EW_PATTERN_BURST_EDITOR){return m_SharedBurstView;}
    else if(context_type == EW_WAVEFORM_FORMAT_SET_EDITOR){return m_SharedWFSView;}
    else if(context_type == EW_WAVEFORM_ALIAS_MAP_EDITOR){return m_SharedWAMView;}
    return NULL;
}

void PSetupToolApp::MakeIcons(Gcm * g_gcm)
{
   int planes = XDisplayPlanes ( g_gcm->get_display(), DefaultScreen( g_gcm->get_display()) );

   Pixel bg = g_gcm->get_color(GCM_WHITE);
   Pixel fg = g_gcm->get_color(GCM_BLACK);
   m_cellpatt = XCreatePixmapFromBitmapData (g_gcm->get_display(), WindowID,
                    (char*) cellpat_bits, cellpat_width, cellpat_height, fg, bg, planes );

   m_icons = new pm_cache(GetParentWid());
   m_icons->load_xpm_data ((char**) WAVEFORM_SET_XPM, WAVEFORM_SET_ICON);
   m_icons->load_xpm_data((char**)boolean_xpm, TRUE_FALSE_ICON);
   m_icons->load_xpm_data ((char**) FORMAT_SET_XPM, FORMAT_SET_ICON);
   m_icons->load_xpm_data ((char**) ALIAS_MAP_XPM, ALIAS_MAP_ICON);
   m_icons->load_xpm_data ((char**) PAT_BURST_XPM, PAT_BURST_ICON);
   m_icons->load_xpm_data ((char**) INSTR_PMODES_XPM, INSTR_PMODES_ICON); // sbadalya 152478 04-03-2014
}

/// \todo FIXME this should be fixed. Make up your mind where and how to store icons/pixmaps
Pixmap PSetupToolApp::GetPixmap( int which )
{
    switch(which)
    {
        case WAVEFORM_SET_ICON:
        case TRUE_FALSE_ICON:
        case FORMAT_SET_ICON:
        case ALIAS_MAP_ICON:
        case PAT_BURST_ICON:
        case INSTR_PMODES_ICON: // sbadalya 152478 04-03-2014
        {
            if(m_icons)
            {
                return m_icons->get_pm_at(which);
            }
        }
        break;
        case PSETUP_PATTERN_PIXMAP:
            return m_cellpatt;
    }
    return None;
}

// sbadalya 151082 12-11-2013
void PSetupToolApp::ToggleToolTip()
{
    if (fastHelp)
    {
        Boolean setToggle = False;
        EW_MenubarManager* menubarManager = GetMenubarManager();
        if (menubarManager)
        {
            Boolean setSensitive = True;
            menubarManager->GetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)ENABLE_TIPS_MENU_ID, &setSensitive, &setToggle);
        }

        fastHelp->set_enabled(setToggle);
    }
}

// sbadalya 151082 12-11-2013
void PSetupToolApp::AddToolTip(Widget widget, const char* tip)
{
    if(fastHelp)
    {
        fastHelp->add_help(widget, tip, FH_POPUP | FH_STATUS);
    }
}

/// make the browser select the row with this name on it
void PSetupToolApp::BrowseToEditor(const char * name, int editor_type, const char * parent_name)
{
    Browser * browser = GetBrowser();
    if (browser == NULL)
    {
        AlertStatus("Browsing is not allowed while the Broswer is disabled.");
        return;
    }
    browser->BrowseToEditor(name, editor_type, parent_name);
}

void PSetupToolApp::BrowseToEditor(int editor_type)
{
    Browser * browser = GetBrowser();
    if (browser == NULL)
    {
        AlertStatus("Browsing is not allowed while the Broswer is disabled.");
        return;
    }
    browser->BrowseToEditor(editor_type);
}


/// this is where the tool does everything it needs to do in the event that the
/// editor has changed... like dialog management... it would be nice to know who was the previous editor
void PSetupToolApp::updateEditorHooks(EW_Editor * ed)
{
    if(_pinFinderDlog && XtIsManaged(_pinFinderDlog))
    {
        // if ed is not NULL, then get the current entry cell and seed the finder if possible:
        char * seed = NULL;
        if(ed && ed->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR)
        {
            WaveformTableEditor * wed = (WaveformTableEditor *)ed;
            seed = wed->GetActivePinString();
        }
        else if(ed && ed->GetEditorType() == EW_PIN_MODES_EDITOR)
        {
            PinModesEditor * ped = (PinModesEditor *)ed;
            seed = ped->GetActivePinString();
        }
        ShowPinFinder(ed, seed?seed:"");
        if(seed)
        {
            delete [] seed;
            seed = NULL;
        }
    }

    if(pWFRInheritanceDlg && pWFRInheritanceDlg->IsManaged())
    {
        pWFRInheritanceDlg->Disable(ed && ed->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR);
    }

    if(findStringBox && XtIsManaged(findStringBox))
    {
        edit_find_cb();
    }

    PSetupLayout * polo = (PSetupLayout*)GetLayoutManager();
    if(polo == NULL){return;}

    // for each of our editor's we have to call them to close their private dialogs.
    // not using a for loop b/c these are defines and not guaranteed to be contiguous

    // EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR+1)
    PSetupEditor * ped = polo->GetCachedEditor(EW_PIN_MODES_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_WAVEFORM_TABLE_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_PATTERN_LIST_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_CLOCK_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_SYNC_REF_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_ALIAS_MAP_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_FORMAT_SET_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_PBURST_LIST_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_PATTERN_BURST_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_WAVEFORM_FORMAT_SET_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
    ped = polo->GetCachedEditor(EW_WAVEFORM_ALIAS_MAP_EDITOR);
    if(ped){ped->DisableDialogs(ed == ped);}
}

/// returns True if the old editor and the new context are not the
/// same. returns True on error. This takes care of all but the timesets
Boolean PSetupToolApp::editorChanged(const EW_Context *cxt)
{
    EW_Editor * ed  = GetActiveEditor();
    if(cxt && ed)
    {
        return (ed->GetEditorType() != cxt->m_editor_type);
    }
    return True;
}

void PSetupToolApp::ReloadObject()
{
    // close any of the open editor dialogs.
    AbortDialogs();

    Browser * browserEd = GetBrowser();
    if(browserEd)
    {
        browserEd->RebuildBrowser();
    }

    if (m_SharedPatListView) m_SharedPatListView->ReLoadViewData();
    if (m_SharedPinModesView) m_SharedPinModesView->ReLoadViewData();

    //if (m_SharedClockView) m_SharedClockView->ReLoadViewData();
    //if (m_SharedSyncView) m_SharedSyncView->ReLoadViewData();
    if (m_SharedWFTViewData) m_SharedWFTViewData->ReLoadViewData();
    //if (m_SharedAliasView) m_SharedAliasView->ReLoadViewData();
    //if (m_SharedFormatView) m_SharedFormatView->ReLoadViewData();
    //if (m_SharedPatBurstListView) m_SharedPatBurstListView->ReLoadViewData();
    //if (m_SharedBurstView) m_SharedBurstView->ReLoadViewData();
    //if (m_SharedWFSView) m_SharedWFSView->ReLoadViewData();
    //if (m_SharedWAMView) m_SharedWAMView->ReLoadViewData();
}

/// main function that orchestrates the loading of view data into
/// an editor given the context
void PSetupToolApp::UpdateEditorView(const EW_Context * cxt)
{
    if(cxt == NULL){return;}

    PSetupLayout * molo = (PSetupLayout*)GetLayoutManager();
    if(molo == NULL){return;}

    // get the view data which is dependent on the passed in context
    EditorViewData * viewData = GetViewData(cxt->m_editor_type, cxt->m_name);
    if(viewData)
    {
        // 10-13-2013 SPR 149549 BSB
        // Always store view data before applying
        EW_Editor * ed = molo->GetActiveEditor();
        if(ed)
        {
            viewData->StoreView(ed);
        }

        // I need a way to determine if we are reloading or are we
        // showing a new object in the same editor. Just looking to
        // see if the editor changed will help with all but the timeset editor
        /// \todo FIXME  PSetupToolApp::UpdateEditorView  I need a way to determine if we are reloading or are we
        if(editorChanged(cxt))
        {
            UpdateStatus("");

            updateEditorHooks();
            CloseActiveEditor();
        }

        // update the editor's view data
        viewData->ContextChanged(cxt);

        // create a context which will be given to the layout manager to
        // create an editor
        EW_Context * view_context = viewData->MakeEditorContext();

        molo->InsertContext(EW_CENTER, 0, 0, view_context);

        ed = molo->GetActiveEditor();
        if(ed)
        {
            viewData->ApplyView(ed);
            updateEditorHooks(ed);
        }

        molo->CheckConstraints();
    }
}



// this app defines the active editor as the front most editor
EW_Editor * PSetupToolApp::GetActiveEditor()
{
    EW_MotifLayout * molo = (EW_MotifLayout*)GetLayoutManager();
    if(molo == NULL){return NULL;}


    TR_DEBUG0( PSET_TOOL, BIT_9, 0, "PSetupToolApp::GetActiveEditor");
    //fprintf(stderr, "PSetupToolApp::GetActiveEditor \n");
    return molo->GetZoneEditor(EW_CENTER, 0,0);
}

// load the browser w/ this context
void PSetupToolApp::LoadBrowser(BrowserViewData * browserView)
{
    EW_MotifLayout * molo = (EW_MotifLayout*)GetLayoutManager();
    if(molo == NULL){return;}

    if(browserView)
    {
        // now create a context for the browser
        EW_Context * browserCxt = browserView->MakeEditorContext();
        molo->InsertContext(EW_WEST, 0, 0, browserCxt);

        Browser * browserEd = GetBrowser();
        if(browserEd)
        {
            browserView->ApplyView(browserEd);
        }
        // editor builder is responsible for hooking up the listeners
    }
}

Boolean PSetupToolApp::BrowserEnabled()
{
	Boolean is_set = True;
    Boolean is_sensitive = True;
    EW_MenubarManager * menubarManager = GetMenubarManager();

    // if the view browser is set, then load the browser editor
     if (menubarManager) menubarManager->GetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)BROWSER_MENU_ID, &is_sensitive, &is_set);
     return is_set;
}

// load the browser view w/ this context
/// returns True if the browser was loaded
Boolean PSetupToolApp::UpdateBrowserView(const EW_Context* context)
{
	Boolean is_loaded = False;
    BrowserViewData * browserView = GetBrowserView();

    if(browserView)
    {
        ClearViews();
        // now rebuild the structures of all of the created Editors
        ResetInternals();

        // update the browser's view data
        browserView->ContextChanged(context);

        // if the view browser is set, then load the browser editor
        if (BrowserEnabled())
	    {
			LoadBrowser(browserView);
			is_loaded = True;
		}
    }
	return is_loaded;
}

Browser * PSetupToolApp::GetBrowser()
{
    PSetupLayout * molo = (PSetupLayout*)GetLayoutManager();
    if(molo == NULL){return NULL;}

    return (Browser*)molo->GetActiveBrowser();
}

void PSetupToolApp::HandleEvent(EW_Event::EW_EVENT_ID eventId, EW_Element * from_element)
{
    if(eventId == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
}

// when we get an event that we registered for, we go and do it
void PSetupToolApp::HandleEvent(EW_Event * event, EW_Element * from_element )
{
    if(event && event->GetEventId() == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
    if(event && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        TR_DEBUG1( PSET_TOOL, BIT_10, 0, "PSetupToolApp::HandleEvent %d\n", event->GetEventId());
        //fprintf(stderr, "PSetupToolApp::HandleEvent %d\n", event->GetEventId());

        switch(event->GetEventId())
        {
            case EW_Event::EW_MENU_SELECT_ID:
                onMenuSelect(event, from_element);
                break;

            case EW_Event::EW_TOOLBAR_SELECT_ID:
                 onToolbarSelect(event, from_element);
                 break;
       }
    }
}

// add the defaults for the toolbars
void  PSetupToolApp::config_toolbar(Display *dpy, const char *toolName, const char *barName,
                                  EW_ENTRY_ID barId, EW_TOOLBAR_VISIBILITY default_toolbar)
{
    EW_MotifToolbarManager * toolbarManager = (EW_MotifToolbarManager*)GetToolbarManager();
    if(toolbarManager == NULL){return;}

    char *option = NULL; // the strings returned belong to xlib
                         // and should NOT be modified or freed
    if ( option = XGetDefault( dpy, toolName, barName ) )
    {
        if ( option[0] == '1' // opened
             || option[0] == 'o' || option[0] == 'O' )  //Opened
        {
            toolbarManager->SetToolbar(barId, EW_TOOLBAR_MAX);
            return;
        }
        else if ( option[0] == '0'    // close
                  || option[0] == 'c' || option[0] == 'C' )   //closed
        {
            toolbarManager->SetToolbar(barId, EW_TOOLBAR_MIN);
            return;
        }
    }

    toolbarManager->SetToolbar(barId, default_toolbar);
}

void PSetupToolApp::SetDisplayMode(EW_ENTRY_ID entry_id)
{
    switch(entry_id)
    {
        case VALUE_MENU_ID:
            m_display_mode = ev_ShowValue;
            break;
        case EXPR_MENU_ID:
           m_display_mode = ev_ShowExpr;
            break;
        case MVALUE_MENU_ID:
            m_display_mode = ev_ShowMultiValue;
            break;
        case MRANGE_MENU_ID:
            m_display_mode = ev_ShowMultiRange;
            break;
    }

}

/*
 *  SetNonToolBar(ww, set);
 *  Set the status or formula bar helper function
*/
void PSetupToolApp::SetNonToolBar(EW_ENTRY_ID entry_id, Boolean set)
{
    if (entry_id == FORMULA_MENU_ID)
    {
        EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)GetFormulabarManager();
        Widget formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;

        if ( set )
        {
            XtVaSetValues(workAreaForm, XmNtopOffset, 32, NULL);
            if (formulaWidget) { XtManageChild(formulaWidget);}
        }
        else
        {
            XtVaSetValues(workAreaForm, XmNtopOffset, 4, NULL);
            if (formulaWidget) { XtUnmanageChild(formulaWidget);}
        }
    }
    else if ( entry_id == STATUS_MENU_ID)
    {
        EW_StatusbarManager * statusbarManager = GetStatusbarManager();
        if(statusbarManager == NULL){return;}

        statusbarManager->ShowStatus(set);
    }
}

PSetupToolApp::~PSetupToolApp()
{
    if (m_SharedUndoList)
    {
        m_SharedUndoList->UnRegisterAll();
        delete m_SharedUndoList;
        m_SharedUndoList = NULL;
    }
    if(m_SharedBrowserView)
    {
        delete m_SharedBrowserView;
        m_SharedBrowserView = NULL;
    }

    if (m_SharedPatListView)
    {
        delete m_SharedPatListView;
         m_SharedPatListView = NULL;
    }
    if (m_SharedPinModesView)
    {
        delete m_SharedPinModesView;
         m_SharedPinModesView = NULL;
    }
    if (m_SharedClockView)
    {
        delete m_SharedClockView;
         m_SharedClockView = NULL;
    }
    if(m_SharedWFTViewData)
    {
        delete m_SharedWFTViewData;
        m_SharedWFTViewData = NULL;
    }
    if(m_SharedAliasView)
    {
        delete m_SharedAliasView;
        m_SharedAliasView = NULL;
    }
    if(m_SharedFormatView)
    {
        delete m_SharedFormatView;
        m_SharedFormatView = NULL;
    }
    if(m_SharedPatBurstListView)
    {
        delete m_SharedPatBurstListView;
        m_SharedPatBurstListView = NULL;
    }
    if(m_SharedBurstView)
    {
        delete m_SharedBurstView;
        m_SharedBurstView = NULL;
    }
    if(m_SharedWFSView)
    {
        delete m_SharedWFSView;
        m_SharedWFSView = NULL;
    }
    if(m_SharedWAMView)
    {
        delete m_SharedWAMView;
        m_SharedWAMView = NULL;
    }
    if(m_icons)
    {
        delete m_icons;
        m_icons = NULL;
    }
    // sbadalya 151082 12-11-2013
    if(fastHelp)
    {
        delete fastHelp;
        fastHelp = NULL;
    }
}

void PSetupToolApp::pinFinderDlogCB(Widget w, XtPointer, XtPointer call)
{
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if(w == NULL || scb == NULL){return;}

    if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
        int ss_row = 0, ss_col=0;
        EW_Editor * editor = NULL;
        XtVaGetValues(w, XmNuserData, &editor, NULL);
        if (editor == NULL){return;}

        Widget text = XmSelectionBoxGetChild(w, XmDIALOG_TEXT);
        if (text == NULL){return;}

        char * string = XmTextGetString(text);
        if(string == NULL || *string == '\0'){return;}

        if(editor->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR)
        {
            WaveformTableEditor * wftEd = (WaveformTableEditor*)editor;
            WaveformTableSheet * sheet = (WaveformTableSheet*)wftEd->GetSheet();
            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);

                if(scb->reason == XmCR_APPLY)
                {
                    XmTextSetString(text, (char*)"");
                    //sheet->ChangeEntryCell(ss_row+1, ss_col);
                    sheet->MoveCursorDown(false);
                }
            }
        }
        else if(editor->GetEditorType() == EW_PIN_MODES_EDITOR)
        {
            PinModesEditor * pmEd = (PinModesEditor*)editor;
            PinModesSheet * sheet = (PinModesSheet*)pmEd->GetSheet();
            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);

                if(scb->reason == XmCR_APPLY)
                {
                    XmTextSetString(text, (char*)"");
                    sheet->ChangeEntryCell(ss_row+1, ss_col);
                }
            }
        }
        else if(editor->GetEditorType() == EW_SYNC_REF_EDITOR)
        {
            SyncRefEditor * syncEd = (SyncRefEditor*)editor;
            SyncRefSheet * sheet = (SyncRefSheet*)syncEd->GetSheet();
            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);
                sheet->SetObject();
                sheet->FlushContents();

                if(scb->reason == XmCR_APPLY)
                {
                    XmTextSetString(text, (char*)"");
                    sheet->ChangeEntryCell(ss_row+1, ss_col);
                }
            }
        }
        else if(editor->GetEditorType() == EW_CLOCK_EDITOR)
        {
            ClockEditor* clockEd = (ClockEditor*)editor;
            InstrumentSheet* sheet = clockEd->GetInstrumentSheet();

            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);
                sheet->SetObject();
                sheet->FlushContents();

                if(scb->reason == XmCR_APPLY)
                {
                    XmTextSetString(text, (char*)"");
                    sheet->ChangeEntryCell(ss_row+1, ss_col);
                }
            }
        }
        else if(editor->GetEditorType() == EW_ALIAS_MAP_EDITOR)
        {
        }
        else if(editor->GetEditorType() == EW_FORMAT_SET_EDITOR)
        {
        }
        else if(editor->GetEditorType() == EW_PBURST_LIST_EDITOR)
        {
        }
        else if(editor->GetEditorType() == EW_PATTERN_BURST_EDITOR)
        {
        }
        else if(editor->GetEditorType() == EW_WAVEFORM_FORMAT_SET_EDITOR)
        {
            WaveformFormatSetEditor * wfsEd = (WaveformFormatSetEditor*)editor;
            WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)wfsEd->GetSheet();
            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);
                sheet->SetObject();
                sheet->FlushContents();
            }

            if(scb->reason == XmCR_APPLY)
            {
                XmTextSetString(text, (char*)"");
                sheet->ChangeEntryCell(ss_row+1, ss_col);
            }
        }
        else if(editor->GetEditorType() == EW_WAVEFORM_ALIAS_MAP_EDITOR)
        {
            WaveformAliasMapEditor * wamEd = (WaveformAliasMapEditor*)editor;
            WaveformAliasMapSheet * sheet = (WaveformAliasMapSheet*)wamEd->GetSheet();
            if(sheet && sheet->EntryCell(ss_row, ss_col))
            {
                sheet->SetCellText(ss_row, ss_col, string);
                sheet->SetObject();
                sheet->FlushContents();
            }

            if(scb->reason == XmCR_APPLY)
            {
                XmTextSetString(text, (char*)"");
                sheet->ChangeEntryCell(ss_row+1, ss_col);
            }
        }
        XtFree(string);

        //clear pin selection
        if(scb->reason == XmCR_APPLY)
        {
            PSetupToolApp *pApp = (PSetupToolApp*) editor->GetApplication();
            if(pApp)
            {
                pApp->ShowPinFinder(editor, "");
            }
        }
    }
}

/// Callback for Pins: button in new msdi pattern creation dialog
void PSetupToolApp::ShowPinFinder(EW_Editor * editor, const char * seed)
{
    SharedMemory::lock shmLock;

    if (  _pinFinderExpr == NULL ) {
        _pinFinderExpr = new(BASE_SHMINFO) Expr();
    }

    _pinFinderExpr->Change ( seed?seed:"" );
    _pinFinderDlog = enVision_pin_finder( GetMainWindowWidget(), _pinFinderDlog, _pinFinderExpr,
                                           (XtCallbackProc) PSetupToolApp::pinFinderDlogCB );

    Boolean sensitize = editor ? (editor->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR
                                  || editor->GetEditorType() == EW_PIN_MODES_EDITOR
                                  || editor->GetEditorType() == EW_CLOCK_EDITOR
                                  || editor->GetEditorType() == EW_SYNC_REF_EDITOR
                                  || editor->GetEditorType() == EW_WAVEFORM_FORMAT_SET_EDITOR
                                  || editor->GetEditorType() == EW_WAVEFORM_ALIAS_MAP_EDITOR)
    : False;

    XtSetSensitive(XmSelectionBoxGetChild(_pinFinderDlog, XmDIALOG_OK_BUTTON), sensitize);
    XtSetSensitive(XmSelectionBoxGetChild(_pinFinderDlog, XmDIALOG_APPLY_BUTTON), sensitize);

    XtVaSetValues(_pinFinderDlog, XmNuserData, editor, NULL);
}

Boolean PSetupToolApp::IsPinFinderEnabled()
{
    return _pinFinderDlog && XtIsManaged(_pinFinderDlog);
}

EW_LayoutManager * PSetupToolApp::createLayoutManager()
{
    return(new PSetupLayout(this, GetParentWid() ));
}


PSetupToolApp::PSetupToolApp(Widget mainForm, Widget editorForm, Widget mainWindow)
: EW_MotifApplication(mainForm, editorForm, mainWindow ), m_display_mode(ev_ShowValue),
m_SharedPatListView(NULL), m_SharedPinModesView(NULL), m_SharedClockView(NULL), _pinFinderExpr(NULL),
m_SharedUndoList(NULL), m_SharedWFTViewData(NULL), m_cellpatt(None), m_icons(NULL), _pinFinderDlog(NULL),
m_compileReportBox(NULL), m_reportPinsText(NULL), _reportPinFinder(NULL), m_searchPinsBox(NULL),
 m_searchPinsText(NULL), m_allRowsButton(NULL), m_goToFirstButton(NULL), m_wrapSearchButton(NULL),
 m_searchPinsframe(NULL), m_searchPinsFramelabel(NULL), SearchPinSubFinder(NULL), _SearchPinFinderExpr(NULL),
 m_SharedSyncView(NULL),
 m_SharedAliasView(NULL),
 m_SharedFormatView(NULL),
 m_SharedPatBurstListView(NULL),
 m_SharedBurstView(NULL),
 m_SharedWFSView(NULL),
 m_SharedWAMView(NULL),
 fastHelp(NULL) // sbadalya 151082 12-11-2013
{
    m_SharedBrowserView = new BrowserViewData(this);
    m_SharedPatListView = new PatListViewData(this);
    m_SharedPinModesView = new PinModesViewData(this);
    m_SharedClockView = new ClockViewData(this);
    m_SharedWFTViewData = new WaveformTableViewData(this);
    m_SharedSyncView = new SyncRefViewData(this);
    m_SharedAliasView = new AliasMapViewData(this);
    m_SharedFormatView = new FormatSetViewData(this);
    m_SharedPatBurstListView = new PatBurstListViewData(this);
    m_SharedBurstView = new BurstViewData(this);
    m_SharedWFSView = new WaveformFormatSetViewData(this);
    m_SharedWAMView = new WaveformAliasMapViewData(this);

    SetWatermarkFile(EV_CURTP->GetWatermarkFile());
    finalize();
    SetEditorFactory(createEditorFactory());

    m_SharedUndoList = new UndoList();

    EW_MotifToolbarManager * toolbarManager = (EW_MotifToolbarManager*)GetToolbarManager();
    EW_MotifMenubarManager * menubarManager = (EW_MotifMenubarManager*)GetMenubarManager();

    EW_LayoutManager * molo = GetLayoutManager();
    if (molo)
    {
        molo->addListener( new EW_Observer(EW_Event::EW_TAB_SELECT_ID, (EW_Element*)this));
    }

    EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)GetFormulabarManager();
    Widget formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;

	if(toolbarManager)
	{
		Widget toolbar_widget = toolbarManager->GetToolBarWidget();
		if(toolbar_widget)
		{
			XtVaSetValues( editorForm, XmNtopOffset, 32,
                           XmNtopAttachment, XmATTACH_WIDGET,
                           XmNtopWidget, toolbar_widget, NULL);
			if (formulaWidget)
            {
                XtVaSetValues( formulaWidget, XmNtopAttachment, XmATTACH_WIDGET,
                               XmNtopOffset, 0,
                               XmNtopWidget, toolbar_widget, NULL );
            }
		}
		toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)this));

        Widget editIconUndo = toolbarManager->GetEntryWidget(EW_STANDARD_BAR, UNDO_MENU_ID);
        if (editIconUndo) m_SharedUndoList->RegisterUndoButton(editIconUndo);
        Widget editIconRedo = toolbarManager->GetEntryWidget(EW_STANDARD_BAR, REDO_MENU_ID);
        if (editIconRedo)m_SharedUndoList->RegisterRedoButton(editIconRedo);
	}
    if(menubarManager)
    {
        menubarManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)this));
        Widget editMenuUndo = menubarManager->GetEntryWidget(EW_EDIT_BAR, UNDO_MENU_ID);
        if (editMenuUndo) {m_SharedUndoList->RegisterUndoMenuItem(editMenuUndo);}
        Widget editMenuRedo = menubarManager->GetEntryWidget(EW_EDIT_BAR, REDO_MENU_ID);
        if (editMenuRedo){m_SharedUndoList->RegisterRedoMenuItem(editMenuRedo);}
    }

    // query the app-defaults for user settings. Otherwise, user the program defaults
    config_toolbar(XtDisplay(mainWindow), program_name, "Toolbar1", EW_STANDARD_BAR, EW_TOOLBAR_MIN);
    config_toolbar(XtDisplay(mainWindow), program_name, "Toolbar2", EW_OBJECT_BAR, EW_TOOLBAR_MAX);

    // now that the toolbars are configured, we need to see if they are visible
    Boolean set = True;
    Boolean sensitive = True;
    if(menubarManager){ menubarManager->GetEntry(EW_VIEW_BAR, STANDARD_MENU_ID, &sensitive, &set);}
    if(toolbarManager && !set)
    {
        toolbarManager->SetToolbar(EW_STANDARD_BAR, EW_TOOLBAR_HIDDEN);
    }

    set = True;
    sensitive = True;
    if(menubarManager){ menubarManager->GetEntry(EW_VIEW_BAR, OBJECT_MENU_ID, &sensitive, &set);}
    if(toolbarManager && !set)
    {
        toolbarManager->SetToolbar(EW_OBJECT_BAR, EW_TOOLBAR_HIDDEN);
    }

    set = True;
    sensitive = True;
    if(menubarManager){ menubarManager->GetEntry(EW_VIEW_BAR, FORMULA_MENU_ID, &sensitive, &set);}
    SetNonToolBar(FORMULA_MENU_ID, set);

    set = True;
    sensitive = True;
    if(menubarManager){ menubarManager->GetEntry(EW_VIEW_BAR, STATUS_MENU_ID, &sensitive, &set);}
    SetNonToolBar(STATUS_MENU_ID, set);

    if(menubarManager) {menubarManager->SetEntry(EW_VIEW_BAR, VALUE_MENU_ID, True, True);}

    // sbadalya 151082 12-11-2013
    // create fastHelp
    fastHelp = new fast_help(mainWindow);
    fastHelp->set_output_callback(fast_help_cb);
    // fill ToolTips
    AddToolTip(formulaWidget, "Formula Bar");
    EW_MotifStatusbarManager * statusbarManager = (EW_MotifStatusbarManager *) GetStatusbarManager();
    if(statusbarManager)
    {
        evm_dashboard * idashboard = statusbarManager->GetDashboard();
        if (idashboard)
        {
            AddToolTip(idashboard->GetWidget(EMV_D_CONTAINER), "Status Bar");
            UpdatePrivacyLabel(toolbarManager);
        }
    }
    if (toolbarManager)
    {
        EW_EntryConfig *entryArray = NULL;
        int numEntries = 0;

        evm_toolbar *tb = toolbarManager->GetToolbar();
        if (tb)
        {
            evm_shadow_bar *sb = NULL;

            AddToolTip(tb->get_toolbar_proxy(0), "Standard Toolbar");
            sb = tb->get_toolbar(0);
            if (sb)
            {
                AddToolTip(sb->get_undocker(), "Standard Toolbar");
            }

            AddToolTip(tb->get_toolbar_proxy(1), "Object Toolbar");
            sb = tb->get_toolbar(1);
            if (sb)
            {
                AddToolTip(sb->get_undocker(), "Object Toolbar");

                // fill ToolTips for Object toolbar
                getToolbarEntryConfig(EW_OBJECT_BAR, &entryArray, &numEntries);
                if (entryArray)
                {
                    for (int index = 0; index < numEntries; ++index)
                    {
                        switch (entryArray[index]._entry_id)
                        {
                            case OBJECT_BUTTON_ID:
                                AddToolTip(sb->get_widget(index), "Object Finder");
                                break;
                            case OBJECT_TEXT_ID:
                                AddToolTip(sb->get_widget(index), "Object Name");
                                break;
                            case DISPLAY_MENU_ID:
                                AddToolTip(sb->get_widget(index), "Display Mode");
                                break;
                            case ((EW_ENTRY_ID)BROWSER_BAR_ID):
                                AddToolTip(toolbarManager->GetEntryWidget(EW_OBJECT_BAR,
                                                                          (EW_ENTRY_ID)BROWSER_BAR_ID),
                                           "Show/Hide Browser");
                                break;
                            default:
                                break;
                        } // switch
                    } // for
                } // if
            }
        }

        // fill ToolTips for Standart toolbar
        getToolbarEntryConfig(EW_STANDARD_BAR, &entryArray, &numEntries);
        if (entryArray)
        {
            for (int index = 0; index < numEntries; ++index)
            {
                if (entryArray[index]._entry_type == BAR_ENTRY_BUTTON && entryArray[index]._display_string)
                {
                    Widget widget = toolbarManager->GetEntryWidget(EW_STANDARD_BAR, entryArray[index]._entry_id);
                    AddToolTip(widget, entryArray[index]._display_string);
                }
            }
        }
    }
}



PSetupLayout::PSetupLayout(EW_Element *parent, Widget Pwidget)
: EW_MotifLayout(parent, Pwidget), _browser(NULL), _wftEditor(NULL),
    _pListEditor(NULL), _pinModesEditor(NULL), _clockEditor(NULL),
    _activeEditor(NULL), _activeBrowser(NULL), _syncRefEditor(NULL),
    _aliasMapEditor(NULL), _formatSetEditor(NULL),
    _patBurstListEditor(NULL), _burstEditor(NULL), _waveformFormatSetEditor(NULL),
    _waveformAliasMapEditor(NULL)
{
}

PSetupLayout::~PSetupLayout()
{

}

/// find the desired editor, if found, returns True.
Boolean PSetupLayout::hasCachedEditor(EW_Context * view_context)
{
    if(view_context == NULL){return False;}
    PSetupEditor * ed = getCachedEditor(view_context);

    return ed != NULL;
}

/// if the editor doesn't already exist, then create it using the editor factory
/// we cache it in the layout manager
PSetupEditor * PSetupLayout::makeCachedEditor(EW_Context * view_context)
{
    EW_EditorFactory *edfactory = ((EW_Application*)GetParent(EW_APPLICATION_FTYPE))->GetEditorFactory();
    if( !hasCachedEditor(view_context) && view_context && edfactory) // just do it, the LM is the parent
    {
        if (view_context->m_editor_type ==  EW_BROWSER_EDITOR)
        {
            _browser = (Browser*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the clock editor b/c that editor can add/delete/modify timesets which
            // will cause the browser to redraw it's tree
            if(_clockEditor && _browser) {_clockEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                  (EW_Element*)_browser));}
            // broswer needs to listen to the pattern list editor b/c that editor can add/delete/modify patterns which
            // will cause the browser to redraw it's tree
            if(_pListEditor && _browser) {_pListEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                   (EW_Element*)_browser));}
            // broswer needs to listen to the pattern burst list editor b/c that editor can add/delete/modify pattern bursts which
            // will cause the browser to redraw it's tree
            if(_patBurstListEditor && _browser) {_patBurstListEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                                  (EW_Element*)_browser));}

            // broswer needs to listen to the Burst editor b/c that editor can add/delete/modify Patterns which
            // will cause the browser to redraw it's tree
            if(_burstEditor && _browser) {_burstEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                    (EW_Element*)_browser));}

            // broswer needs to listen to the waveform format set editor b/c that editor can add/delete/modify format sets which
            // will cause the browser to redraw it's tree
            if(_waveformFormatSetEditor && _browser) {_waveformFormatSetEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                                            (EW_Element*)_browser));}

            // broswer needs to listen to the waveform alias map editor b/c that editor can add/delete/modify alias maps which
            // will cause the browser to redraw it's tree
            if(_waveformAliasMapEditor && _browser) {_waveformAliasMapEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                                          (EW_Element*)_browser));}

            return _browser;
        }
        else if (view_context->m_editor_type == EW_WAVEFORM_TABLE_EDITOR)
        {
            _wftEditor = (WaveformTableEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);
            return _wftEditor;
        }
        else if (view_context->m_editor_type == EW_PATTERN_LIST_EDITOR)
        {
            _pListEditor = (PatListEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the pattern list editor b/c that editor can add/delete/modify patterns which
            // will cause the browser to redraw it's tree
            if(_pListEditor && _browser) {_pListEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                   (EW_Element*)_browser));}
            return _pListEditor;
        }
        else if (view_context->m_editor_type == EW_PIN_MODES_EDITOR)
        {
            _pinModesEditor = (PinModesEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);
            return _pinModesEditor;
        }
        else if (view_context->m_editor_type == EW_CLOCK_EDITOR)
        {
            _clockEditor = (ClockEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the clock editor b/c that editor can add/delete/modify timesets which
             // will cause the browser to redraw it's tree
            if(_clockEditor && _browser) {_clockEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                      (EW_Element*)_browser));}
            return _clockEditor;
        }
        else if (view_context->m_editor_type == EW_SYNC_REF_EDITOR)
        {
             _syncRefEditor = (SyncRefEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

             return _syncRefEditor;
        }
        else if (view_context->m_editor_type == EW_ALIAS_MAP_EDITOR)
        {
             _aliasMapEditor = (AliasMapEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

             return _aliasMapEditor;
        }
        else if (view_context->m_editor_type == EW_FORMAT_SET_EDITOR)
        {
             _formatSetEditor = (FormatSetEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

             return _formatSetEditor;
        }
        else if (view_context->m_editor_type == EW_PBURST_LIST_EDITOR)
        {
            _patBurstListEditor = (PatBurstListEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the PatternBurst List editor b/c that editor can add/delete/modify PatternBursts which
            // will cause the browser to redraw it's tree
            if(_patBurstListEditor && _browser) {_patBurstListEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                      (EW_Element*)_browser));}
            return _patBurstListEditor;
        }
        else if (view_context->m_editor_type == EW_PATTERN_BURST_EDITOR)
        {
            _burstEditor = (BurstEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the Burst editor b/c that editor can add/delete/modify Patterns which
            // will cause the browser to redraw it's tree
            if(_burstEditor && _browser) {_burstEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                    (EW_Element*)_browser));}
            return _burstEditor;
        }
        else if (view_context->m_editor_type == EW_WAVEFORM_FORMAT_SET_EDITOR)
        {
            _waveformFormatSetEditor = (WaveformFormatSetEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the Waveform FormatSet editor b/c that editor can add/delete/modify formatsets which
            // will cause the browser to redraw it's tree
            if(_waveformFormatSetEditor && _browser) {_waveformFormatSetEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                                            (EW_Element*)_browser));}
            return _waveformFormatSetEditor;
        }
        else if (view_context->m_editor_type == EW_WAVEFORM_ALIAS_MAP_EDITOR)
        {
            _waveformAliasMapEditor = (WaveformAliasMapEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), view_context);

            // broswer needs to listen to the Waveform AliasMap editor b/c that editor can add/delete/modify aliassmaps which
            // will cause the browser to redraw it's tree
            if(_waveformAliasMapEditor && _browser) {_waveformAliasMapEditor->addListener(new EW_Observer(EW_Event::EW_REFRESH_NEEDED,
                                                                                                          (EW_Element*)_browser));}
            return _waveformAliasMapEditor;
        }
    }
    return NULL;
}

PSetupEditor * PSetupLayout::getCachedEditor(EW_Context * view_context)
{
    if(view_context == NULL) {return NULL;}
    return GetCachedEditor(view_context->m_editor_type);
}

PSetupEditor * PSetupLayout::GetCachedEditor(int editor_type)
{
    if (editor_type == EW_BROWSER_EDITOR)
    {
        return _browser;
    }
    if (editor_type == EW_WAVEFORM_TABLE_EDITOR)
    {
        return _wftEditor;
    }
    if (editor_type == EW_PATTERN_LIST_EDITOR)
    {
        return _pListEditor;
    }
    if (editor_type == EW_PIN_MODES_EDITOR)
    {
        return _pinModesEditor;
    }
    if (editor_type == EW_CLOCK_EDITOR)
    {
        return  _clockEditor;
    }
    if (editor_type == EW_SYNC_REF_EDITOR)
    {
        return  _syncRefEditor;
    }
    if (editor_type == EW_ALIAS_MAP_EDITOR)
    {
        return  _aliasMapEditor;
    }
    if (editor_type == EW_FORMAT_SET_EDITOR)
    {
        return  _formatSetEditor;
    }
    if (editor_type == EW_PBURST_LIST_EDITOR)
    {
        return  _patBurstListEditor;
    }
    if (editor_type == EW_PATTERN_BURST_EDITOR)
    {
        return  _burstEditor;
    }
    if (editor_type == EW_WAVEFORM_FORMAT_SET_EDITOR)
    {
        return  _waveformFormatSetEditor;
    }
    if (editor_type == EW_WAVEFORM_ALIAS_MAP_EDITOR)
    {
        return  _waveformAliasMapEditor;
    }

    return NULL;
}


void PSetupLayout::DeleteEditor ( EW_AXIS axis, int tznum, int tnum )
{
    if(GetNum() == 0) return;

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
        {   EW_Tile * tile = zone->GetTile(tnum);
            if(tile)
            {
                PSetupEditor* ed = (PSetupEditor*) tile->GetEditor();
                if(ed && ed == _browser)
                {
                    XtUnmanageChild(ed->GetWidget());
                    tile->UnEditor();
                    _activeBrowser = NULL;
                    // to hide separator. Temp solution
                    XtUnmanageChild(workAreaForm);
                    XtManageChild(workAreaForm);
                }
                else
                {
                    if (ed)
                    {
                        // before unmanageing, zap the cache and reset the dimensions to factory
                        ed->ResetInternals(True);
                        XtUnmanageChild(ed->GetWidget());
                    }
                    tile->UnEditor();
                    _activeEditor = NULL;
                }
            }
            zone->DeleteTile(tnum);
        }
    }

    num = GetNumZoneTiles(axis,tznum);
    if( num==0) // unless its reserved, dump it
        DeleteZone(axis,tznum);// fix remaining zone numbering too.
    else
        CheckConstraints();
}

int PSetupLayout::InsertContext ( EW_AXIS axis, int tznum, int tnum, EW_Context *context )
{
    PSetupToolApp * app = (PSetupToolApp *)GetParent(EW_APPLICATION_FTYPE);
    // if this is the browser, but we're not enabled, then for gosh sakes, don't show it!
    if(context && context->m_editor_type == EW_BROWSER_EDITOR && !app->BrowserEnabled())
    {
        return false; // get outa here
    }

    // otherwise go find out what's up
    EW_EditorFactory *edfactory = app->GetEditorFactory();
    if(context && edfactory) // just do it, the LM is the parent
    {
        TR_DEBUG4(SPEC_TOOL,BIT_15 ,0,  "InsertContext ( %s, %d, %d, 0x%X )\n", EwAxisChar(axis), tznum, tnum, context );
        //fprintf ( stderr, "InsertContext ( %s, %d, %d, 0x%X )\n", EwAxisChar(axis), tznum, tnum, context );

        if(GetNum() == 0) // were REAL empty...
            /// \todo the first this is the layout manager, the second this is for EW_Element which is to go
            InsertZone ( axis, tznum, new EW_TileZone( this, this, axis) );

        if( GetZone ( axis, tznum ) == NULL ) // doesnt exist, make a zone
            /// \todo the first this is the layout manager, the second this is for EW_Element which is to go
            InsertZone ( axis, tznum, new EW_TileZone( this, this, axis) );

        int nn = 0;
        int num = GetNum();
        for(nn=0; nn< num; nn++)
        {
            EW_TileZone * zone = GetZone(axis, nn);
            if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
            {
                EW_MotifEditor * ed = getCachedEditor(context);

                // if we already made the editor, then make it visible
                if(ed )
                {
                    ed->SetContext(context);
                    XtManageChild(ed->GetWidget());
                }
                else // if you don't have one then make it
                {
                    ed = makeCachedEditor(context);
                }


                if(ed && context->m_editor_type != EW_BROWSER_EDITOR )
                {
                    // browser's are not real editors
                    SetActiveEditor(ed);
                }
                else if(ed && context->m_editor_type == EW_BROWSER_EDITOR)
                {
                    Browser * browzer = (Browser*)ed;
                    browzer->SetContext(context);
                    SetActiveBrowser(ed);
                }
                if (zone->GetEditor(tnum) == NULL)
                {
                    zone->InsertEditor(tnum, ed );
                }


                if(zone->GetEditor(tnum) == NULL)
                {
                    // factory failed to make the editor
                    /// \todo this failed, so how do we back this out?
                    return false;
                }
                else
                {
                    CheckConstraints();

                    PSetupEditor* psetEd = (PSetupEditor*) zone->GetEditor(tnum);
                    if(psetEd){psetEd->ResetInternals();} // does the redraw.
                }
            }
        }
    }
    return true;
}

void PSetupToolApp::validateObject()
{
    TR_DEBUG0 ( PSET_TOOL, BIT_3, 0, "validateObject()" );
    BrowserViewData * browserView = GetBrowserView();
    if(browserView)
    {
        const EW_Context * context = browserView->GetRootContext();
        if(context == NULL) {return;}

        EVO_PatSetup * pset = GetPSetupObject(context);
        pset->TimingValidate();
    }
}
void PSetupToolApp::invokeTesterReport()
{
    EVO_PatSetup * pset = NULL;
    BrowserViewData * browserView = GetBrowserView();
    const EW_Context * context = browserView ? browserView->GetRootContext() : NULL;
    if(context)
    {
        pset = GetPSetupObject(context);
    }
    if (pset)
    {
        Widget report_dlog = finish_tester_report_dlog();
        XtManageChild(report_dlog);
    }
    else
    {
        EVO_SyncReference *sref = GetSyncRefObject(context);
        if (sref)
        {
            UpdateStatus ( "Generating Tester Resource report..." );
            sref->GetCompileInfo(true); // argument is ignored in PHASE_EV_LIB
            EV_String message;
            message.sprintf("Completed Tester Resource report for SyncRef `%s`", EV_NS(sref->GetName()));
            UpdateStatus ( message.getSafeString() );
        }
    }
    
}

Widget PSetupToolApp::finish_tester_report_dlog()
{
    if(m_compileReportBox != NULL)
    {
        return m_compileReportBox;
    }

    Cardinal ac = 0;
    Arg      args[256];
    Boolean  argok = False;

    ac = 0;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNwidth, 414); ac++;
    XtSetArg(args[ac], XmNheight, 176); ac++;
    Widget compileReportShell = XtCreatePopupShell("compileReportShell",xmDialogShellWidgetClass,
                                                   GetMainWindowWidget(),args, ac);

    ac = 0;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNwidth, 414); ac++;
    m_compileReportBox = XmCreateSelectionBox(compileReportShell,(String)"compileReportBox",args, ac);
    XtAddCallback(m_compileReportBox, XmNokCallback, ok_compile_reportCB, (XtPointer)this);

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 12); ac++;
    XtSetArg(args[ac], XmNwidth, 392); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    Widget form1 = XmCreateForm(m_compileReportBox,(String)"form1",args, ac);
    XtManageChild(form1);

    ac = 0;
    XtSetArg(args[ac], XmNx, 118); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 274); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    m_reportPinsText = XmCreateText(form1,(String)"reportPinsText",args, ac);
    XtManageChild(m_reportPinsText);

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 118); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    Widget reportPinsButton = XmCreatePushButton(form1,(String)"reportPinsButton",args, ac);
    XtManageChild(reportPinsButton);
    XtAddCallback(reportPinsButton, XmNactivateCallback, compile_report_pgfinderCB, (XtPointer)this);
    dump_selection_box_items( m_compileReportBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 ); // 8-25-94 VG

    return m_compileReportBox;
}

void PSetupToolApp::compile_report_pgfinderCB( Widget, XtPointer client_data, XtPointer  )
{
    PSetupToolApp * app = (PSetupToolApp*) client_data;
    if(app){app->invoke_compile_report_pgfinder();}
}

void PSetupToolApp::invoke_compile_report_pgfinder( )
{
  TR_DEBUG0 ( PSET_TOOL, BIT_3, 0, "invoke_compile_report_pgfinder()" );
  SharedMemory::lock shmLock;
  char *text = XmTextGetString ( m_reportPinsText );

  static Expr * _compilepins = NULL;
  if(_compilepins == NULL)
  {
      _compilepins = new(BASE_SHMINFO) Expr;
  }
  _compilepins->Change( text );

  if ( _reportPinFinder ) XtUnmanageChild (_reportPinFinder);
  _reportPinFinder = enVision_pin_finder( GetMainWindowWidget(), _reportPinFinder, _compilepins,
                                          (XtCallbackProc)ok_pgfinderCB );
  if (text) {
      XtFree(text);
  }
}

void PSetupToolApp::ok_pgfinderCB( Widget w, XtPointer, XtPointer call)
{
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if(w == NULL || scb == NULL){return;}

    if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
        Widget text = XmSelectionBoxGetChild(w, XmDIALOG_TEXT);
        if (text == NULL){return;}

        char * string = XmTextGetString(text);
        if(string == NULL || *string == '\0'){return;}

        psetToolApp->ok_pgfinder(string);
        XtFree(string);
    }
}

void PSetupToolApp::ok_pgfinder(const char * str)
{
  if (str == NULL)  XmTextSetString(m_reportPinsText, (char*)"");
  else XmTextSetString(m_reportPinsText, (char*)str );
}
void PSetupToolApp::ok_compile_reportCB( Widget, XtPointer client_data, XtPointer  )
{
    PSetupToolApp * app = (PSetupToolApp*) client_data;
    if(app){app->compile_report();}
}

void PSetupToolApp::compile_report( )
{
  TR_DEBUG0 ( PSET_TOOL, BIT_3, 0, "compile_report()" );

  BrowserViewData * browserView = GetBrowserView();
  if(browserView)
  {
      const EW_Context * context = browserView->GetRootContext();
      if(context == NULL) {return;}

      EVO_PatSetup * pset = GetPSetupObject(context);
      if(pset == NULL) {return;}
      SharedMemory::lock shmLock;

      char *text = XmTextGetString ( m_reportPinsText );
      static Expr *_compilepins = NULL;
      if (_compilepins == NULL)
      {
          _compilepins = new(BASE_SHMINFO) Expr;
      }
      _compilepins->Change( text );

      UpdateStatus ( "Generating Tester Resource report..." );
      pset->GetCompileInfo ( _compilepins->GetPgid() );

      EV_String message;

      message.sprintf("Completed Tester Resource report for pins `%s`", EV_NS(text));

      UpdateStatus ( message.getSafeString() ); // 8-22-94 VG
      if ( text ) XtFree ( (char*)text );
    }
}



/**
 * Return the text contained in the searchpins text field. Caller must call XtFree
 * on the returned memory.
 *
 * @return m_searchPinsText char* string
 */
char * PSetupToolApp::getSearchPinsText()
{
   return XmTextGetString( m_searchPinsText );
}
Widget PSetupToolApp::GetPinSearchDlog(const char * seed)
{
    if(m_searchPinsBox == NULL)
    {
        Cardinal ac = 0;
        Arg      args[256];
        Boolean  argok = False;

        ac = 0;
        XtSetArg(args[ac], XmNwinGravity, EastGravity); ac++;
        XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
        Widget searchPinsShell = XtCreatePopupShell("searchPinsShell",  xmDialogShellWidgetClass,
                                                    GetMainWindowWidget(),args, ac);

        ac = 0;
        XmString  tmp0 = XmStringCreateSimple((char *)"");
        XtSetArg(args[ac], XmNselectionLabelString, tmp0); ac++;
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNdefaultPosition, False); ac++;
        XtSetArg(args[ac], XmNautoUnmanage, False); ac++;
        XtSetArg(args[ac], XmNchildPlacement, XmPLACE_TOP); ac++;
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNheight, 265); ac++;
        m_searchPinsBox = XmCreateSelectionBox(searchPinsShell,(String)"searchPinsBox",args, ac);

        XmStringFree((XmString)tmp0);

        XtAddCallback(m_searchPinsBox, XmNokCallback, search_pins, (XtPointer)this);
        XtAddCallback(m_searchPinsBox, XmNcancelCallback, search_pins, (XtPointer)this);

        ac = 0;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
        XtSetArg(args[ac], XmNy, 11); ac++;
        XtSetArg(args[ac], XmNwidth, 363); ac++;
        XtSetArg(args[ac], XmNheight, 136); ac++;
        Widget searchPinsForm = XmCreateForm(m_searchPinsBox,(String)"searchPinsForm",args, ac);
        XtManageChild(searchPinsForm);

        ac = 0;
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 30); ac++;
        XtSetArg(args[ac], XmNwidth, 317); ac++;
        XtSetArg(args[ac], XmNheight, 32); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftOffset, 0); ac++;
        XtSetArg(args[ac], XmNrightOffset, 46); ac++;
        XtSetArg(args[ac], XmNtopOffset, 30); ac++;
        m_searchPinsText = XmCreateText(searchPinsForm,(String)"searchPinsText",args, ac);
        XtManageChild(m_searchPinsText);

        ac = 0;
        tmp0 =  XmStringCreateSimple((char*)"Go to first instance");
        XtSetArg(args[ac], XmNlabelString, tmp0); ac++;
        XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
        XtSetArg(args[ac], XmNmnemonic, 'G'); ac++;
        XtSetArg(args[ac], XmNset, True); ac++;
        XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
        XtSetArg(args[ac], XmNx, 2); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 153); ac++;
        XtSetArg(args[ac], XmNheight, 30); ac++;

        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNtopOffset, 15); ac++;
        XtSetArg(args[ac], XmNtopWidget, m_searchPinsText); ac++;

        m_goToFirstButton = XmCreateToggleButton(searchPinsForm,(String)"goToFirstButton",args, ac);
        XtManageChild(m_goToFirstButton);
        XmStringFree((XmString)tmp0);

        XtAddCallback(m_goToFirstButton, XmNdisarmCallback, set_search_dir, (XtPointer)this);

        ac = 0;
        XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
        XtSetArg(args[ac], XmNsensitive, False); ac++;
        XtSetArg(args[ac], XmNset, False); ac++;
        XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
        XtSetArg(args[ac], XmNx, 2); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 151); ac++;
        XtSetArg(args[ac], XmNheight, 27); ac++;

        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNtopOffset, 2); ac++;
        XtSetArg(args[ac], XmNtopWidget, m_goToFirstButton); ac++;

        m_wrapSearchButton = XmCreateToggleButton(searchPinsForm, (String)"wrapSearchButton",args, ac);
        XtManageChild(m_wrapSearchButton);

        ac = 0;
        XtSetArg(args[ac], XmNx, 324); ac++;
        XtSetArg(args[ac], XmNy, 30); ac++;
        XtSetArg(args[ac], XmNwidth, 29); ac++;
        XtSetArg(args[ac], XmNheight, 32); ac++;
        Widget pinListButton = XmCreatePushButton(searchPinsForm,(String)"pinListButton",args, ac);
        XtManageChild(pinListButton);
        XtAddCallback(pinListButton, XmNactivateCallback, GetPinFromFinder, (XtPointer)this);

        ac = 0;
        XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 333); ac++;
        XtSetArg(args[ac], XmNheight, 24); ac++;
        Widget searchPinsLabel = XmCreateLabel(searchPinsForm, (String)"searchPinsLabel",args, ac);
        XtManageChild(searchPinsLabel);

        ac = 0;
        XtSetArg(args[ac], XmNsensitive, False); ac++;
        XtSetArg(args[ac], XmNshadowType, XmSHADOW_ETCHED_IN); ac++;
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 205); ac++;
        XtSetArg(args[ac], XmNheight, 64); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftOffset, 4); ac++;
        XtSetArg(args[ac], XmNrightOffset, -1); ac++;
        XtSetArg(args[ac], XmNtopOffset, 9); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_goToFirstButton); ac++;
        XtSetArg(args[ac], XmNtopWidget, m_searchPinsText); ac++;
        m_searchPinsframe = XmCreateFrame(searchPinsForm,(String)"searchPinsframe",args, ac);
        XtManageChild(m_searchPinsframe);

        ac = 0;
        XtSetArg(args[ac], XmNsensitive, True); ac++;
        XtSetArg(args[ac], XmNchildType, XmFRAME_TITLE_CHILD); ac++;
        XtSetArg(args[ac], XmNx, 12); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 72); ac++;
        XtSetArg(args[ac], XmNheight, 19); ac++;
        m_searchPinsFramelabel = XmCreateLabel(m_searchPinsframe,(String)"searchPinsFramelabel",args, ac);
        XtManageChild(m_searchPinsFramelabel);

        ac = 0;
        XtSetArg(args[ac], XmNentryAlignment, XmALIGNMENT_BEGINNING); ac++;
        XtSetArg(args[ac], XmNpacking, XmPACK_COLUMN); ac++;
        XtSetArg(args[ac], XmNpopupEnabled, True); ac++;
        XtSetArg(args[ac], XmNresizeHeight, True); ac++;
        XtSetArg(args[ac], XmNisAligned, True); ac++;
        XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
        XtSetArg(args[ac], XmNx, 2); ac++;
        XtSetArg(args[ac], XmNy, 19); ac++;
        XtSetArg(args[ac], XmNisHomogeneous, False); ac++;
        Widget searchPinRadioBox = XmCreateRadioBox(m_searchPinsframe,(String)"searchPinRadioBox",args, ac);
        XtManageChild(searchPinRadioBox);

        ac = 0;
        XtSetArg(args[ac], XmNmnemonic, 'U'); ac++;
        XtSetArg(args[ac], XmNset, True); ac++;
        XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
        XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
        m_allRowsButton = XmCreateToggleButton(searchPinRadioBox,   (String)"allRowsButton",args, ac);
        XtManageChild(m_allRowsButton);

        ac = 0;
        XtSetArg(args[ac], XmNmnemonic, 'D'); ac++;
        XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
        XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
        XtSetArg(args[ac], XmNwidth, 90); ac++;
        XtSetArg(args[ac], XmNheight, 37); ac++;
        Widget currentRowsButton = XmCreateToggleButton(searchPinRadioBox,(String)"currentRowsButton",args, ac);
        XtManageChild(currentRowsButton);

        XtUnmanageChild(XmSelectionBoxGetChild(m_searchPinsBox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmSelectionBoxGetChild(m_searchPinsBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(m_searchPinsBox, XmDIALOG_TEXT));
    }


    XtVaSetValues(m_searchPinsText, XmNvalue, seed?seed:"", NULL );
    XmTextSetSelection(m_searchPinsText, 0, XmTextGetLastPosition(m_searchPinsText), CurrentTime);

    return m_searchPinsBox;
}


/**
 *  This is the heart of the Pin Search Dlog. It is the
 *  interface between what the user has specified for their
 *  search and the pin modes or timeset sub object.
 *
 * @param client_data - should be PSetupToolApp
 * @param call_data - Xm callback structure containing the reason this was called (ok or cancel)
 */
void PSetupToolApp::search_pins( Widget, XtPointer client_data, XtPointer call_data)
{
    PSetupToolApp * app = (PSetupToolApp*)client_data;
    XmSelectionBoxCallbackStruct * sbc = (XmSelectionBoxCallbackStruct*)call_data;
    if( sbc == NULL || app == NULL ){return;}

    if (sbc->reason == XmCR_OK)
    {
        app->SearchPins();
    }
    else { // close it and bye bye!
        app->hidePinSearch();
    }
}

void PSetupToolApp::hidePinSearch()
{
    XtUnmanageChild( m_searchPinsBox );
}

void PSetupToolApp::SearchPins()
{
    PSetupEditor * editor = (PSetupEditor*)GetActiveEditor();
    if(editor == NULL ||
       (editor->GetEditorType() != EW_PIN_MODES_EDITOR && editor->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR))
    {
        EV_MessageBox( GetMainWindowWidget(), EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                        "A PatternSetup or WaveformTable object must be loaded to perform pin searches.",
                        NULL, NULL);
    }
    // collect thy parameters
    boolean bGoToFirst = GetToggle( m_goToFirstButton );
    boolean bWrapOk = GetToggle( m_wrapSearchButton );
    char * value = XmTextGetString( m_searchPinsText );
    boolean bGoDown = (!GetToggle( m_allRowsButton )) ? TRUE : FALSE;

    SharedMemory::lock shmLock;

    // do any necessary conversions
    Expr tmpPinExpr(value);
    EV_Pgid pgid = tmpPinExpr.GetPgid();

    // clean up our string
    if (value) {
        XtFree(value);
        value = NULL;
    }
    // check our stuff first. This allows us to provide a modicum of
    // contextual error message.
    if (!pgid.Valid()) {
        AlertStatus("Invalid pin group selected for search criteria.");
        return;
    }

    if(editor->GetEditorType() == EW_PIN_MODES_EDITOR)
    {
        PinModesSheet * pmodeSheet = (PinModesSheet*)editor->GetSheet();
        if(pmodeSheet)
        {
            pmodeSheet->SearchPins(bGoToFirst, bWrapOk, bGoDown, pgid);
        }
    }
    else if(editor->GetEditorType() == EW_WAVEFORM_TABLE_EDITOR)
    {
        WaveformTableSheet * wftSheet = (WaveformTableSheet*)editor->GetSheet();
        if(wftSheet)
        {
            wftSheet->SearchPins(bGoToFirst, bWrapOk, bGoDown, pgid);
        }
    }

}


/*
 * FUNCTION:    set_search_dir
 * PURPOSE:     Handles the availability of the direction and wrap
 *              controls of the Pin Search Dlog
 */
void PSetupToolApp::set_search_dir( Widget , XtPointer client, XtPointer)
{
    PSetupToolApp * app = (PSetupToolApp*)client;
    if(app)
    {
        app->SetSearchPinsDirections();
    }
}

/// if m_goToFirstButton is set, then others are unavailable.
void PSetupToolApp::SetSearchPinsDirections()
{
    boolean bGoToFirst = GetToggle( m_goToFirstButton );
    // disable the direction
    XtSetSensitive( m_searchPinsframe, !bGoToFirst);
    XtSetSensitive( m_searchPinsFramelabel, !bGoToFirst);
    // disable the wrap
    XtSetSensitive(m_wrapSearchButton, !bGoToFirst);
}

/**
 * callback for the SearchPin sub Pin Finder dialog box defined in
 * ev_motif_common.hxx. It specifically deals with setting the Pin/Pingroup
 * search string to the selected value. When using this, it must be derived
 * from the spreadsheet WIDGET used for the PinsModeSheet. So,
 * the parent of w is the shell, the parent of the shell is the
 * spreadsheet widget.
 *
 * @param w
 * @param cb_data
 */
void PSetupToolApp::UpdatePinSearch_cb ( Widget , XtPointer, XtPointer cb_data )
{
    char *string = NULL;

    XmSelectionBoxCallbackStruct * sbc = (XmSelectionBoxCallbackStruct*)cb_data;
    if(sbc == NULL){return;}

    PSetupEditor * editor = (PSetupEditor*)psetToolApp->GetActiveEditor();
    if(editor == NULL ||
       (editor->GetEditorType() != EW_PIN_MODES_EDITOR && editor->GetEditorType() != EW_WAVEFORM_TABLE_EDITOR))
    {
        return;
    }

    TR_DEBUG0 ( PSEQ_TOOL, BIT_10, 0, "UpdatePinSearch_cb () " );
    Widget text = psetToolApp->GetSearchPinsTextWidget();
    switch ( sbc->reason ) {
        case XmCR_OK:
        case XmCR_APPLY:
            if(text != NULL && XmStringGetLtoR(sbc->value, XmSTRING_DEFAULT_CHARSET, &string))
            {
                if (( string ) && (string[0] != '\0')) {

                    XtVaSetValues(text, XmNvalue, string, NULL );
                    XmTextSetSelection(text, 0, XmTextGetLastPosition(text), CurrentTime);
                }
                if (string) {
                    XtFree ( string );
                }
            }
            break;
        case XmCR_CANCEL:
        default:
            break;
    }

    if (sbc->reason != XmCR_APPLY) {
        psetToolApp->SetWatchCursor(False);
    }
}


void PSetupToolApp::SetWatchCursor(Boolean setIt)
{
    if(setIt)
    {
        if( gcm != NULL ) gcm->change_window_cursor( XtWindow(GetMainWindowWidget()),
                                                     GCM_CURSOR_0 );
    }
    else
    {
        XUndefineCursor( XtDisplay(GetMainWindowWidget()), XtWindow(GetMainWindowWidget()) );
    }

    PSetupEditor * ed = (PSetupEditor*)GetActiveEditor();
    if(ed)
    {
        ed->SetWatchCursor(setIt);
    }
    if(BrowserEnabled())
    {
        Browser * browser = GetBrowser();
        if(browser)
        {
            browser->SetWatchCursor(setIt);
        }
    }

    XFlush( DisplayP );
}
/**
 * GetPinFromFinder
 * Handles display of the pin finder for the the Pin Search Dlog
 *
 * @param client
 */
void PSetupToolApp::GetPinFromFinder( Widget , XtPointer client, XtPointer )
{
    PSetupToolApp * app = (PSetupToolApp*)client;
    if(app){app->invokeSearchPinFinder();}
}
/**
 * invokeSearchPinFinder
 * Setup the pin finder dialog for the psetup pinmodes page
 */
void PSetupToolApp::invokeSearchPinFinder()
{
    SharedMemory::lock shmLock;
    char *seed = getSearchPinsText();

    if (SearchPinSubFinder) {
        XtDestroyWidget(SearchPinSubFinder);
        SearchPinSubFinder = NULL;
    }

    if (  _SearchPinFinderExpr == NULL ) {
        _SearchPinFinderExpr = new(BASE_SHMINFO) Expr();
    }
    // LTXun26320 04-28-03 MEM seed the pin finder with whatever we've passed in
    _SearchPinFinderExpr->Change ( seed );
    SearchPinSubFinder = enVision_pin_finder( GetMainWindowWidget(), SearchPinSubFinder, _SearchPinFinderExpr,
                                     (XtCallbackProc) UpdatePinSearch_cb );
    if (seed) {
       XtFree(seed);
       seed = NULL;
    }
}


//******************************************************************************
//
//        E D I T O R    C O M M A N D   U N D O   O P E R A T I O N
//
//******************************************************************************
/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
editorCommandOp::editorCommandOp( int command, void * arg1, void * arg2, int group, const char * label )
: UndoOperation(sizeof(UndoOperation), group, label ),
m_view_command(command), // what command should be run
_arg1(arg1), // 1st command argument
_arg2(arg2) // 2nd command argument
{
}


undoApplyResult editorCommandOp::Apply(UndoList* uox)
{
    int counter_command = -1;

    // calls the sheet's custom pre apply
    // we return -1 if there is a problem
    if ( CustomPreApply() < 0 )
    {
        return UNDO_ABORT;
    }

    // issue command and then put the opposite on the stack
    if ( uox )
    {
        // perform operation
        if ( m_view_command == ED_OP_TOGGLE_BROWSER ) // this is an undo of the toggle browser
        {
            counter_command = m_view_command; //

            psetToolApp->DoBrowserToggle(False);
        }
        else if (m_view_command == ED_OP_EXPAND || m_view_command == ED_OP_COLLAPSE) // 1 == expand
        {
            counter_command = m_view_command == ED_OP_EXPAND ? ED_OP_COLLAPSE : ED_OP_EXPAND;

            if(_arg1)
            {
                // make sure we're looking at our editor
                EditorSheet * sheet = (EditorSheet*)_arg1;
                if(!sheet || sheet->CustomUndoPreApply(this) < 0)
                {
                    return UNDO_ABORT;
                }
            }
            psetToolApp->Expand_cb(counter_command == ED_OP_EXPAND, False);
        }
        else if(m_view_command == ED_OP_OPEN_FOLDER || m_view_command == ED_OP_CLOSE_FOLDER) // toggled folder
        {
            // in this case, context 1 holds the row that toggled
            counter_command = m_view_command == ED_OP_OPEN_FOLDER ? ED_OP_CLOSE_FOLDER : ED_OP_OPEN_FOLDER;
            if(_arg1)
            {
                 // make sure we're looking at our editor
                 EditorSheet * sheet = (EditorSheet*)_arg1;
                 if (!sheet || sheet->CustomUndoPreApply(this) < 0
                     || !sheet->UndoFolderState(counter_command == ED_OP_OPEN_FOLDER, GetContextInfo1()))
                 {
                     return UNDO_ABORT;
                 }
            }
        }
        if(counter_command > -1)
        {
            // set up the opposite function and do NOT switch the arguments
            editorCommandOp * op = new editorCommandOp( counter_command, _arg1, _arg2, GetGroupID(), GetLabel());
            op->SetContextInfo1(GetContextInfo1());
            op->SetContextInfo2(GetContextInfo2());

            uox->AddOp(op,  False);

            return(UNDO_SUCCESS);
        }
        // undo wasn't successful
    }
    return(UNDO_ABORT);
}

//******************************************************************************
//
//        D E E P  C O M M A N D   U N D O   O P E R A T I O N
//
//******************************************************************************
//
//
/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
deepCommandOp::deepCommandOp(int command, EditorSheet * sheet, int main_row, int sub_row,
                             EV_String* undoData, int groupId, const char * undoLabel )
: UndoOperation(sizeof(UndoOperation), groupId, undoLabel),
m_view_command(command), // what command should be run
_sheet(sheet),
m_main_row(main_row), // 1st command argument
m_sub_row(sub_row),
m_undoData(undoData)
{
}

deepCommandOp::~deepCommandOp()
{
    if(m_undoData)
    {
        delete m_undoData;
        m_undoData = NULL;
    }
}
undoApplyResult deepCommandOp::Apply(UndoList* uox)
{
    // calls the sheet's custom pre apply
    // we return -1 if there is a problem
    if ( CustomPreApply() < 0 )
    {
        return UNDO_ABORT;
    }

    // issue command and then put the opposite on the stack
    if ( uox && _sheet)
    {
        // perform operation
        if( m_view_command == DEEP_PASTE_COMMAND )
        {
             if (_sheet->CustomUndoPreApply(this) < 0)
             {
                return UNDO_ABORT;
             }
             _sheet->DeepClear(m_main_row, GetGroupID(), GetLabel());
             psetToolApp->SetWatchCursor(False);
             _sheet->Unselect();
        }
        else if( m_view_command == DEEP_CLEAR_COMMAND )
        {
             if (_sheet->CustomUndoPreApply(this) < 0)
             {
                return UNDO_ABORT;
             }
             PSetXMLEvtHandler * handler = _sheet->GetXMLEvtHandler();
             if(handler && m_undoData)
             {
                 // causes the window notify to send the clear command to the EditTimeYesToAll cache.
                 // however, then the Continue All, Yes To All, and No To All buttons will work.
                 WNQueue noq;
                 handler->SetLabel(GetLabel());
                 handler->SetGroupId(GetGroupID());// overrides' the sheet's undo id

                _sheet->InsertMainRow(m_main_row);
                _sheet->InsertSubRow(m_main_row, m_sub_row); // BSB

                // Stuff it into the spreadsheet
                XMLParser parser(handler);
                parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
                parser.EnableElementHandler();
                parser.EnableCharacterDataHandler();

                // internally, the parser will call the spreadsheet's SetCellText on the pin col of
                // the main row. This will intern, add a deep replace undo op
                parser.Parse(m_undoData->getSafeString(), m_undoData->length(), True);

                _sheet->FlushContents();
                _sheet->Unselect();

                psetToolApp->SetWatchCursor(False);
            }
            if (handler)
            {
                 delete handler;
                 handler = NULL;
            }
        }
        else if( m_view_command == DEEP_REPLACE_COMMAND )
         {
              if (_sheet->CustomUndoPreApply(this) < 0)
              {
                 return UNDO_ABORT;
              }
              PSetXMLEvtHandler * handler = _sheet->GetXMLEvtHandler();
              if(handler && m_undoData)
              {
                  // causes the window notify to send the clear command to the EditTimeYesToAll cache.
                  // however, then the Continue All, Yes To All, and No To All buttons will work.
                  WNQueue noq;

                  handler->SetLabel(GetLabel());
                  handler->SetGroupId(GetGroupID());// overrides' the sheet's undo id

                  // Stuff it into the spreadsheet
                  XMLParser parser(handler);
                  parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
                  parser.EnableElementHandler();
                  parser.EnableCharacterDataHandler();

                  // internally, the parser will call the spreadsheet's SetCellText on the pin col of
                  // the main row. This will intern, add a deep replace undo op
                  parser.Parse(m_undoData->getSafeString(), m_undoData->length(), True);

                  _sheet->FlushContents();
                  _sheet->Unselect();

                  psetToolApp->SetWatchCursor(False);
              }
              if (handler)
              {
                   delete handler;
                   handler = NULL;
              }
         }

        return(UNDO_SUCCESS);
    }
    return(UNDO_ABORT);
}


//******************************************************************************
//
//        S H E E T   U N D O   O P E R A T I O N
//
//******************************************************************************
sheetUndoOp::sheetUndoOp(EditorSheet * sheet, int ss_row, int ss_col, const char * newText,
                         const char *oldText, int undoGroupID, const char *undoLabel)
{
    SetTypeTag(UNDO_TAG_ENTER);
    SetSize(sizeof(sheetUndoOp) + (oldText == NULL ? 0 : strlen(oldText)) + 1);
    SetGroupID(undoGroupID);
    if (undoLabel == LABEL_WITH_CONTENT) {
    	if (newText == NULL || newText[0] == '\0')
    	    SetLabel("Clear");
    	else {
    	    char *lbl = new char [strlen(newText) + 10];
    	    sprintf(lbl, "\"%s\"", newText);
    	    if (strlen(newText) > MAX_UNDO_LABEL_LEN + 4)
    		strcpy(&lbl[MAX_UNDO_LABEL_LEN], "...\"");
    	    SetLabel(lbl);
    	    delete [] lbl;
    	}
    }
    else
	{
        SetLabel(undoLabel);
    }
    _sheet = sheet;
    row =  ss_row;
    col = ss_col;
    deletedText = SHStrDup(oldText);
    CustomCtor();
}

sheetUndoOp::~sheetUndoOp()
{
    if(deletedText)
    {
        delete [] deletedText;
        deletedText = NULL;
    }
}

undoApplyResult sheetUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 || _sheet == NULL) // custom undo, app support 8-18-04 VG
      return UNDO_ABORT;

    // Apply the operation by setting the cell text
    _sheet->SetCellText(row, col, deletedText, SH_UNDO, GetLabel());

    // If this is an individual operation or the first of a group, put the
    // entry cell here (and autoscroll to the position) to emphasize change.
    static int lastGroupID = 0;
    if (GetGroupID() == 0 || GetGroupID() != lastGroupID)
        _sheet->ChangeEntryCell(row, col);
    lastGroupID = GetGroupID();

    XmProcessTraversal((Widget)_sheet->GetWidget(), XmTRAVERSE_CURRENT);
    CustomPostApply (); // 8-19-04 VG
    return UNDO_SUCCESS;
}

