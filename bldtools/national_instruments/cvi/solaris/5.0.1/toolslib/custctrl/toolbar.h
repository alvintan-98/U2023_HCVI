/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       toolbar.h                                                     */
/* Purpose:     implements toolbar controls                                   */
/*                                                                            */
/*============================================================================*/

#ifndef TOOLBARTYPEHEADER
#define TOOLBARTYPEHEADER

#include <cvidef.h>
#include "toolbox.h"

#ifdef __cplusplus
    extern "C" {
#endif

/********************/
/*      Defines     */
/********************/
/* Attributes */
#define TOOLBAR_ATTR_STYLE                    1
#define TOOLBAR_ATTR_WIDTH                    2
#define TOOLBAR_ATTR_AUTO_SCALING             3     
#define TOOLBAR_ATTR_SCALING_FACTOR           5 
#define TOOLBAR_ATTR_LOCK_TOP_WHEN_SCALING    6     /* default 1 */
#define TOOLBAR_ATTR_LOCK_LEFT_WHEN_SCALING   7     /* default 1 */
#define TOOLBAR_ATTR_MIN_HEIGHT               8 
#define TOOLBAR_ATTR_MAX_HEIGHT               9   

/* Values */
/* TOOLBAR_ATTR_STYLE */
#define TOOLBAR_VAL_RAISED      1
#define TOOLBAR_VAL_FLAT        2
/* TOOLBAR_ATTR_AUTO_SCALING  */
#define TOOLBAR_VAL_NO_SCALING            0
#define TOOLBAR_VAL_WHEN_PANEL_RESCALES   1 /* Default */
#define TOOLBAR_VAL_WHEN_PANEL_RESIZES    2 

/********************/
/*      Types       */
/********************/

typedef enum {
    kSeparator,
    kCommandButton,
    kToggleButton,
    kExclusiveToggleButton,
    kRing,
    kString,
    kNumToolbarItemTypes
} ToolbarItemTypesEnum;

typedef enum {
    kControlCallback,
    kMenuCallback,
    kNoCallback,
    kNumToolbarItemCallbackTypes
} ToolbarItemCallbackTypesEnum;

typedef struct ToolbarStruct *ToolbarType;


                    /********************************/
                    /*      Function prototypes     */
                    /********************************/

/*********************/
/* Toolbar functions */
/*********************/

int CVIFUNC Toolbar_New (int parentPanel, int menuBar, char *title,
                 int top, int left, int conformBitmapColors,
                 int conformToSystem, ToolbarType *toolbar);
int CVIFUNC Toolbar_Discard (ToolbarType toolbar);
int CVIFUNC Toolbar_Duplicate (int destPanel, ToolbarType sourceToolbar, char *title,
                       int top, int left, ToolbarType *destToolbar);

int CVIFUNC Toolbar_Display (ToolbarType toolbar);
int CVIFUNC Toolbar_Hide (ToolbarType toolbar);

/**************************/
/* Toolbar item functions */
/**************************/

int CVIFUNC Toolbar_InsertItem (ToolbarType toolbar, int position, int type, 
                                int active, char *description, 
                                int callbackType, int menuItem,
                                CtrlCallbackPtr callbackFunc, 
                                void *callbackData,
                                char *imageFile);
int CVIFUNC Toolbar_RemoveItem (ToolbarType toolbar, int position);
int CVIFUNC_C Toolbar_SetItemVal (ToolbarType toolbar, int position, ...);
int CVIFUNC Toolbar_DimItem (ToolbarType toolbar, int position, int dimmed);
int CVIFUNC Toolbar_ActivateItem (ToolbarType toolbar, int position, 
                                  int active, int refresh);
int CVIFUNC Toolbar_GetNumItems (ToolbarType toolbar, int *count);
int CVIFUNC Toolbar_GetIndexFromDescription (ToolbarType toolbar, char *label,
                                             int *index);
int CVIFUNC Toolbar_GetIndexFromMenu (ToolbarType toolbar, int menuItem,
                                      int *index);

int Toolbar_GetCtrlFromDescription( ToolbarType toolbar, char label[], int *panel, int *control);

int CVIFUNC_C Toolbar_SetAttribute (ToolbarType toolbar, int attribute, ...);
int CVIFUNC Toolbar_GetAttribute (ToolbarType toolbar, int attribute, void *ptr);

int CVIFUNC_C Toolbar_SetItemAttribute (ToolbarType toolbar, int index, int attribute, ...);
int CVIFUNC Toolbar_GetItemAttribute (ToolbarType toolbar, int index, int attribute, void *ptr);

#ifdef __cplusplus
    }
#endif

#endif   /* ndef TOOLBARTYPEHEADER */
