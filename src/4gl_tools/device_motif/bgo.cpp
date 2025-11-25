////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                     I                                           //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val Greene (VG)
// Module:      MSDSupport.cxx
// Created:     5 10, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as Mylene maintains it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// Purpose:     This file contains the support for the MSD object.
//
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes
// C Includes
// Envision Includes

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#include "tool_globals.hxx"
#include "tool_frames.hxx"

using namespace std;

// CONSTANT DECLARATION *******************************************************
// MODULE DATA STRUCTURES DECLARATIONS ****************************************
// GLOBAL DECLARATIONS ********************************************************
extern evm_noname *ab_holder;

// MODULE DECLARATIONS ********************************************************
// PROTOTYPES *****************************************************************
extern void reset_tool_cursor( Window window_id, const char * str );
extern void UnregisterAll( Boolean bAll );
extern void DoubleClickExplorer( graybox *selected, graybox *sparen, bool examineObject );
extern void SwapEditor( spawn_context *data_capsule, bool examineObject );
extern void set_the_active_object( graybox_type gb_objtype, void *obj_pointer,
								   const char *obj_name );

///////////////////////////////////////////////////////////////////////////////

/*
 * FUNCTION:    LoadMSD
 * PURPOSE:     Loads the object into the tool. It is unknown what kind of
 *              object we are being asked to load. We need to interegate it.
 */
void LoadAB( BaseSymbol *basesymbol_ptr )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1( DEVICE_TOOL,BIT_2,0,"LoadAB (0x%X)", basesymbol_ptr );

    // make sure that we unregister from any old object with which we are
    // registered
    UnregisterAll(FALSE);

    // We may purposefully send a NULL to clean things out.
    if( basesymbol_ptr == NULL )
      { // no context, clear everything
        Explorer->ResyncObject();
        if( CurrentEd ) {
            CurrentEd->SetViewable ( False ); // wack old editor
            CurrentEd = (SheetEditor *)TocFrame; // lock
            LastSheet = NULL; // can't go back

            CurrentEd->SetViewable ( True );    // and load
		}
        set_the_active_object ( gbt_none, NULL, NULL );
      }
    else
      {
        // new context

	/// EVO_MSD *msd = (EVO_MSD *)basesymbol_ptr;
	/// current_obj = msd;
	/// msd->Register();  // register object

        // to allow us to know what object are what regardless as to whether
        // they are envision top level objects are some anonymous low level
        // object, we wrap them in the graybox
         datablob *parent_db = new datablob( basesymbol_ptr->GetName(), basesymbol_ptr->GetType(), basesymbol_ptr );
        graybox *wrapper = new graybox( gbt_adapter, parent_db );

        // give the explorer the wrapped object
        Explorer->ResyncObject( basesymbol_ptr->GetName() );
		LastSheet = NULL; // can't go back

        // wrap up the parent and the object into a context
        spawn_context *incoming = new spawn_context; // figure out what to do

        incoming->set_parensymbol ( NULL );
        incoming->set_basesymbol( wrapper );

        SwapEditor ( incoming, true );

        // update the status section
        const char *adornment = "\" has been loaded. ";

        // give a little extra for the uncounted chars
        char *message = new char[strlen( basesymbol_ptr->GetName())
				+ strlen(adornment)
				+ 20];
        if(message) {
	  sprintf(message,"\"%s%s", basesymbol_ptr->GetName(), adornment);
	  UpdateStatus ( message );
	  delete [] message;
        }
		set_the_active_object ( gbt_adapter, basesymbol_ptr, basesymbol_ptr->GetName() );
      }
}

/*
 * FUNCTION:    CreateAB
 * PURPOSE:     Creates a new object of the given name if one does not exist
 *              If one exists, then nothing occurs but
 *              returns FALSE
 */
Boolean CreateAB ( const char *new_name )
{
    Boolean created = FALSE;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "CreateAB(%s)", EV_NS(new_name) );

    SharedMemory::lock shmLock;

    if ( new_name == NULL || *new_name == '\0' ) {
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "Loadboards must be named.", NULL, NULL );
    }
    else if ( TR_SymbolExists(new_name) ) {
        char * message = new char[strlen(new_name) + 128];
        sprintf( message, "\"%s\" already exists.", new_name );
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       message, NULL, NULL );
        delete [] message;
    }
    else if ( !EV_CheckNameSyntax(new_name) ) {
        // no need to present a message EV_CheckNameSyntaz will present
        // Mr. Error tool for us.
        UpdateStatus("Invalid enVision Object name syntax.");
    }
    else {
        Loadboard *new_ab = NULL;

        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

        new_ab = new(BASE_SHMINFO) Loadboard( new_name );

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        if ( new_ab != NULL ) {
            Explorer->ResyncObject( new_name );
           // ab_holder->object_change_tool_own( (BaseSymbol *)new_ab );
            created = TRUE;
        }
    }
    return created;
}

/*
 * FUNCTION:    CreatePT
 * PURPOSE:     Creates a new object of the given name if one does not exist
 *              If one exists, then nothing occurs but
 *              returns FALSE
 */
Boolean CreatePT ( const char *new_name )
{
    Boolean created = FALSE;
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "CreatePT(%s)", new_name );

    if ( !TR_FindSymbol ( new_name, EV_PIN_TYPE ) ) {

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      EVO_PinType *pt = new(BASE_SHMINFO) EVO_PinType ( new_name );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

        if ( pt ) {
        }
        datablob *internal_data = new datablob ( "Pin Types", EV_NOTHING, NULL );
        graybox  *self = new graybox( gbt_pintype, internal_data);
        DoubleClickExplorer ( self, NULL, true ); // attempt to find editor for this item
        // make tool context // ab_holder->object_change_tool_own ( (BaseSymbol *)new_ab );
        created = TRUE;
      }
    return created;
}

/*
 * FUNCTION:    CreatePG
 * PURPOSE:     Creates a new object of the given name if one does not exist
 *              If one exists, then nothing occurs but
 *              returns FALSE
 */
Boolean CreatePG ( const char *new_name )
{
    Boolean created = FALSE;
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "CreatePG(%s)", new_name );

    if ( !TR_FindSymbol ( new_name, EV_PIN_GROUP ) ) {

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      EVO_PinGroup *pinhead = new(BASE_SHMINFO) EVO_PinGroup ( new_name );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

        if ( pinhead ) {
        }

        // make tool context //ab_holder->object_change_tool_own ( (BaseSymbol *)new_ab );
	datablob *internal_data = new datablob ( "Pin Groups", EV_NOTHING, NULL );
	graybox  *self = new graybox( gbt_pingroup, internal_data);
	DoubleClickExplorer ( self, NULL, true ); // attempt to find editor for this item
        created = TRUE;
    }
    return created;
}

/*
 * FUNCTION:    CreateSerMap
 * PURPOSE:     Creates a new object of the given name if one does not exist
 *              If one exists, then nothing occurs but
 *              returns FALSE
 */
extern int CreateSerMapType;
extern void RefreshTool();
Boolean CreateSerMap ( const char *new_name, Loadboard *lb, EV_String &newName )
{
    Boolean created = FALSE;
    SharedMemory::lock shmLock;

    int type = CreateSerMapType;
    if ( lb && new_name && *new_name)
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

        UTL_SerMap *sermap = new(BASE_SHMINFO) UTL_SerMap ( *lb );
        if (sermap)
        {
            newName = sermap->CreateUniqueName("SerializationMap", new_name, false);
            sermap->SetName(newName.getString());
            sermap->SetType((UTL_SerMap::SerMapType)type);
            lb->AppendSerMap(sermap);
            datablob *parent_data = new datablob (lb->GetName(), EV_LOADBOARD, (void *)lb);
            datablob *internal_data = new datablob ( sermap->GetName(), (int) EV_SERMAP, (void*)sermap );
            graybox_type gb_type;
            if (type == 0) gb_type = gbt_site_sermap;
            else if (type == 1) gb_type = gbt_pin_sermap;
            else gb_type = gbt_sermap;
            graybox *self = new graybox( gbt_adapter, parent_data, gb_type, internal_data);
            graybox *parent = new graybox( gbt_adapter, parent_data);
            if (gb_type == gbt_pin_sermap) {
                DoubleClickExplorer ( self, parent, true ); // attempt to find editor for this item
                //Explorer->ResyncObject(sermap->GetName());
                RefreshTool();
                Explorer->SetBrowserToChild(sermap->GetName(), lb->GetName());
            } else
                DoubleClickExplorer ( self, parent, false );

            created = TRUE;
        }

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

    }
    return created;
}



/*
 * FUNCTION:    SetMSDContext
 * PURPOSE:     locates the specified object and sets that as the current
 *              context.
 *              If it doesn't exist, then it doesn't change anything but
 *              returns FALSE
 */
Boolean SetABContext ( char *name )
{
    Boolean exists = FALSE;
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "SetABContext(%s)", name );
    Loadboard *ab = NULL;

    if(  ab = ( Loadboard *) TR_FindSymbol ( name, EV_LOADBOARD ) ) {
        ab_holder->object_change_tool_own ( (BaseSymbol *)ab );
        exists = TRUE;
    }
    return exists;
}



int *ConvertStringToIntArray(const char *text, int &size)
{
    int *retValue = NULL;
    size = 0;
    if (text && text[0] != '\0')
    {
        string strValue = text;
        int startpos=0;
        int endpos=0;

        retValue = (int *)malloc(sizeof(int) * 20);
        endpos = strValue.find_first_of(", ", startpos);
        if (endpos == -1) // just single item
            retValue[size++] = atoi(text);
        else {  // list of integer
            while (endpos != -1)
            {
                if (endpos > startpos)
                    retValue[size++] = atoi((strValue.substr(startpos, endpos-startpos)).c_str()); // add to vector
                startpos = endpos+1; //jump past sep
                endpos = strValue.find_first_of(", ", startpos); // find next

                if(endpos==-1)// last one
                    retValue[size++] = atoi((strValue.substr(startpos)).c_str());
            }
        }
    }

    return retValue;
}



std::string ConvertIntArrayToString(IntArray *val)
{
    std::string retStr;
    if (val) {
        int myval = (*val)[0];
        retStr = to_string(myval);
        for (int i = 1; i < val->GetSize(); i++) {
            myval = (*val)[i];
            retStr += ", " + to_string(myval);
        }
    }
    return retStr;
}

