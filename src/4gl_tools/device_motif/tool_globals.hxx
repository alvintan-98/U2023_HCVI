////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
   
#ifndef _tool_globals_hxx_
#define _tool_globals_hxx_
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef __signal_h
#include  <signal.h>
#endif


#ifndef _XtAtom_h_
#include <X11/StringDefs.h>
#endif

#ifndef _XmProtocols_h
#include <Xm/Protocols.h>
#endif

#ifndef __stack_
#endif

#ifndef TR_TYPEDEFS
#endif

#ifndef PRIMITIVES_H
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _coord_hxx_
#endif

#ifndef _cosu_hxx_
#endif

#ifndef _common_code_hxx_
#endif

#ifndef FM_TOOL_HELP_H
#include  <fm_tool_help.h>   // Frame Tech. help system
#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif


#ifndef  Spreadsheet_H
#include <spreadsheet.hxx>
#endif

#ifndef _undo_hxx_
#endif


#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <ev_motif_common.hxx>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <evm_toolbar.hxx>
#include <pm_cache.hxx>
#include <FlavorFinder.hxx>

#define   EV_OPT_DIGITAL        "-packahe"
#define   EV_OPT_COMM           "-shmptr"

typedef struct _object_map {
   int      ui_obj_type;
   ev_type  ev_obj_type;
} OBJECT_MAP;


enum OBJECT_TYPE {
    ADAPTER_OBJ_TYPE = 0,
    PINTYPE_OBJ_TYPE, 
    PINGROUP_OBJ_TYPE,
    SERMAP_OBJ_TYPE,
    MAX_OBJ_TYPE
};

// forward references
class graybox;          // defined in tool_frames.hxx
class Browser;          // defined in tool_frames.hxx
class EditorManager;    // defined in tool_frames.hxx
class SheetEditor;      // defined in tool_frames.hxx
class AdaptersPage;            
class PingroupsPage;          
class PintypesPage;    
class CalibrationsPage;
class InstanceMapsPage;
class ConnectionsPage;
class PintypeParameters;
class SerDesParameters;
class GraphicsPage;
class HighPowerPage;
class HighPowerEditorPage;
class TocPage;

extern Display          *DisplayP;
extern Window           WindowID;
extern Time             DClickt;
extern const char             *program_name;
extern graybox          current_obj;
extern Browser          *Explorer;
extern SheetEditor      *CurrentEd;
extern TocPage          *TocFrame;
extern AdaptersPage     *AdaptersFrame;            
extern PingroupsPage    *PingroupsFrame;          
extern PintypesPage     *PintypesFrame;   
extern PintypeParameters *ParameterFrame;
extern CalibrationsPage *CalibrationsFrame;            
extern InstanceMapsPage *InstanceMapsFrame;
extern GraphicsPage     *GraphicsFrame;
extern HighPowerPage    *HighPowerFrame;
extern HighPowerEditorPage *HighPowerEditorFrame;
extern SerDesParameters *SerDesParametersFrame;
extern evm_noname       *msd_holder;
extern evm_noname       *igen_holder;
extern evm_noname       *pseq_holder;
extern evm_noname       *thread_holder;
extern int               validate_interlock;
extern Widget            PinFinder;
extern Expr             *PinFinderExpr;
extern evm_toolbar      *Toolbarx;               // digital tool's toolbar
extern pm_cache         *Tb_icons;               // tool bar icons...
extern Widget           ActiveObject;
extern SpreadsheetInterface *LastSheet;
extern Gcm *gcm;
extern EV_Comm 			*expr_comm;
extern EV_Comm 	 		*method_comm;
extern FlavorFinder 	*flavorFormDialog;
extern pm_cache         *sermap_icons;

// see graphic_objects.hxx for list of colors
#define RO_COLOR           30
#define CELL_BORDER_COLOR  31
#define SELECT_COLOR       32
//#define CELL_TEXT_COLOR    4

#define GCM_FONT_0	0
#define GCM_FONT_1	1


extern void UpdateStatus(const char * msg);
extern void AddToolTip ( Widget widget, const char* tip );
inline bool charStrNotEmpty(const char* str) {return str && *str;};
inline bool charStrEmpty(const char* str) {return !charStrNotEmpty(str);};
#endif
