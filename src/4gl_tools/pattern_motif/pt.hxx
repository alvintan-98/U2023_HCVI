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
// Common include file for all patternTool modules
//
#ifndef _pt_hxx_
#define _pt_hxx_

#include <X11/Intrinsic.h>
#include <EV_Attr.hxx>
#include <gcm_enh.hxx>

#define APP_NAME "patternTool"	// application name for loading resources
#define APP_CLASS "PatternTool"	// application class for loading resources

#define MAX_PANES 6 	    	// Maximum number of window panes

extern const  char *PatTypeNames[UTL_END_PATTERN_CONTENT_TYPES];
extern int patternGroupChange;
extern Gcm * gcm;
extern Pixmap pin_groups_pix;

#define HEADING_COLUMN_COLOR GCM_CELL_HEADER

enum PT_PATTERN_COMPILE_MODE {
    PT_PATTERN_COMPILE_MODE_UDIG, // 143380 add single pattern editor (again)
    PT_PATTERN_COMPILE_MODE_UNDEF
};

enum PT_PATTERN_TYPE {
    PT_PATTERN_TYPE_UDIG, // 143380 add single pattern editor (again)
    PT_PATTERN_TYPE_UNDEF
}; 


class PatToolApp;

// Option data which was set via X application resources
typedef struct {
    XFontStruct *headerFont, *headerTitleFont;
    Pixel headerFG, headerBG, headerTitleBG, headerSelectBG, readOnlyBG;
    int headerMarginWidth;
    int headerMarginHeight;
} AppResourceData;

// EnVision Xdefaults dialog
class XDefaultsDialog {
    Widget m_dialog;
public:
    XDefaultsDialog() {m_dialog = NULL;}
    void Show();
};

// Pattern tool global data
extern Display *TheDisplay;
extern PatToolApp * ThePatApp;
extern AppResourceData AppResources;
extern XDefaultsDialog XDefDialog;
extern int IgnoreNotify;

#endif
