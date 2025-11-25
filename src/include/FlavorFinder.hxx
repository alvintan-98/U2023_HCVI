////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      FlavorFinder.hxx
// Created:     Jan 28, 2002
//
// Description: Class for method Flavor Finder dialog.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/28/03       Initial implementation by jhj
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/primitives/FlavorFinder.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(FLAVOR_FINDER_HXX)
#define FLAVOR_FINDER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <Xm/Xm.h>
#include <Xm/List.h>

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************

class char_list_xt;

#include "mtplib/ev_type.h"

// CONSTANT DECLARATION ********************************************************

#define FF_DIR_DEFAULT ltx_transform_path("/ltx/cadence_methods")
#define FF_DIR_LOADED "ALREADY-LOADED"
#define FF_MODULE_DEFAULT ""
#define FF_FLAVOR_DEFAULT "Device"
#define FF_FLAVOR_UP ".."
#define FF_MIN_FLAVOR_WIDTH 100
#define FF_METHOD_EXT ".tmod"

// CLASS DECLARATION ***********************************************************

class FlavorFinder
{
  public:

    typedef enum { FIRST_TYPE=0, BUILT_IN=0
        , CXX_METHOD
        , OBJECTS, LAST_TYPE } MethodType;
    typedef void (*UpdateProc)(FlavorFinder*, char_list_xt *items);

    FlavorFinder (ev_type parent_obj, Widget parent, XtCallbackProc found_cb);
    FlavorFinder (Widget parent_form, UpdateProc itemsProc); // for icon palette
    ~FlavorFinder();

    void Manage (MethodType mt = LAST_TYPE, Boolean exclusive = False);
    void Update();
    MethodType GetType() const;
    const char *GetSelection (const char *text = NULL) const;

     // encapsulate application data 95700 5-07-2005 MEM
    void SetAppData(void * data) {appData = data;}
    void * GetAppData() {return appData;}

  private:

    static void UpdateCallback (Widget, FlavorFinder*, XmAnyCallbackStruct*);
    static void SelectCallback (Widget, FlavorFinder*, XmListCallbackStruct*);
    static void UpdateItems (FlavorFinder*, char_list_xt *items);

    void Init (Widget flavorForm);
    void UpdateFilter (const char *filter_text, const char *drop_down_filters = NULL);

    Widget flavorDialog;
    Widget flavorRadio;
    Widget filter;
    Widget flavorList;
    Widget itemList;
    Widget itemText;

    ev_type parentType;
    ev_type midType;

/*
    char lastDir[PATH_MAX];
    char lastDirDef[PATH_MAX];
    char lastModule[PATH_MAX];
    char lastFlavor[PATH_MAX];
    char lastObject[OBJECT_NAME_LENGTH];
      char lastBuiltIn[OBJECT_NAME_LENGTH];
*/

    EV_String lastDir;
    EV_String lastDirDef;
    EV_String lastModule;
    EV_String lastFlavor;
    EV_String lastObject;
    EV_String lastBuiltIn;

    UpdateProc updateProc;

     // encapsulate application data 95700 5-07-2005 MEM
    void * appData; // pointer for application specifi data.  memory not owned 
                    // by flavor finder so app is responsible for destruction
};

// FUNCTION & PROCEDURE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // FLAVOR_FINDER_HXX
