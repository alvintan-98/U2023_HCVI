////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   evm_noname.cxx -  evm_noname class object methods file.             //
//                                                                                //
//  Created:  Bala Kulasekaran    Feb 11, 1993                                    //
//                                                                                //
//  Purpose:  Contains evm_noname methods for tool User Interface interactions    //
//                                                                                //
//  History:  Rev   Date      Intls  Comments                                     //
//            ---   ------    -----  -------------------------------------------  //
//            1.0   02/11/93  BK    Initial Implementation                        //
//            2.0   04/05/93  VG    Cleanup and testing                           //
//            3.0   08/19/93  VG    Base classed and sadded                       //
//            3.1   02/19/95  VG    fixed "old" object cleanup bug                //
//            3.2   11/14/03  VG    upgrade to add aoh object delete function     //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef  _evm_noname_hxx_
#include  <evm_noname.hxx>
#endif
#include "encryption/EncryptionInterface.h"
#include "PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

/* ******************************************************************** */
/*                          evm_noname                                  */
/*  Purpose: constructor                                                */
/* ******************************************************************** */
evm_noname::evm_noname ( Widget toplevel_widget )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::evm_noname() ");
   noname_dialog           = NULL;  // 8-6-93 VG
   object_ptr              = NULL;
   object_owner            = EVM_NONAME_NO_OWN;
   new_object_ptr          = NULL;
   new_object_owner        = EVM_NONAME_NO_OWN;
   tool_exit_confirm       = False;
   tool_toplevel_widget    = toplevel_widget;
   old_object_ptr          = NULL;  // 2-19-95 VG
   create_noname_dialog ( tool_toplevel_widget );
}

/* ******************************************************************** */
/*                          ~evm_noname                                 */
/*  Purpose: destructor                                                 */
/* ******************************************************************** */
evm_noname::~evm_noname ()
{
   // this crashes the tool on exit if X is already gone. 79759, 11-13-03 VG
   //if ( noname_dialog )
   //   XtUnrealizeWidget (noname_dialog);
   object_ptr = NULL;
   new_object_ptr = NULL;
   old_object_ptr = NULL;  // 2-19-95 VG
}

/* ******************************************************************** */
/*                              alert_noname                            */
/*  Purpose: if object obj_ptr has noname return True (1)               */
/*           else return False (0)                                      */
/* ******************************************************************** */
int evm_noname::alert_noname ()
{
   int rval = False;
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::alert_noname()  ENTER ");
   SharedMemory::lock shmLock;
   if ( object_ptr != NULL )
     if ( object_ptr->GetName() == NULL )
       if ( ( object_owner == EVM_NONAME_NO_OWN ) || ( object_owner == EVM_NONAME_TOOL_OWN ) )
          rval = True;
   TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, "evm_noname::alert_noname(), rval = %d  EXIT ", rval );
   return ( rval );
}

/* ******************************************************************** */
/*                          process_object_change                       */
/*  Purpose: process object b_ptr change with ownership own             */
/* ******************************************************************** */
void evm_noname::process_object_change ( BaseSymbol *basesymbol_ptr, int owner )
{
   TR_DEBUG4 ( UI_SUPPORT, BIT_4, 0, "evm_noname::process_object_change( 0x%X, %d ) ENTER,  current_object = 0x%X, owner = %d", 
      basesymbol_ptr, owner, object_ptr, object_owner );

   if ( basesymbol_ptr != NULL )
   {
      if ( ( object_ptr != basesymbol_ptr ) && alert_noname() ) // object requires naming
      {
         new_object_owner = owner;
         new_object_ptr = basesymbol_ptr;
         TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, 
            "evm_noname::process_object_change(), object requires naming, call %s",
             XtName(noname_dialog) );
         XtManageChild ( noname_dialog );  // popup the noname dialog box
      }
      else
      {
         object_owner = owner;
         old_object_ptr = object_ptr;  // cache this pointer for cleanup in the evm_noname_tool_load_function 2-19-95 VG
         object_ptr = basesymbol_ptr;
         if ( evm_noname_tool_load_function )
            (*evm_noname_tool_load_function) ( object_ptr );
         old_object_ptr = NULL;  // clear pointer.
      }
   }
   else  // add this case, specifically to handle deletes, 8-26-93 VG
   {
      object_owner = owner;
      object_ptr = basesymbol_ptr;
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::process_object_change() EXIT");
}

/* ******************************************************************** */
/*                          object_change_tool_own                      */
/*  Purpose: process object b_ptr change with tool ownership            */
/* ******************************************************************** */
void evm_noname::object_change_tool_own ( BaseSymbol *basesymbol_ptr )
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, 
     "evm_noname::object_change_tool_own( 0x%X )  ENTER", basesymbol_ptr );
   process_object_change ( basesymbol_ptr, EVM_NONAME_TOOL_OWN );
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::object_change_tool_own (): EXIT");
}

/* ******************************************************************** */
/*                          object_change_comm_own                      */
/*  Purpose: process object b_ptr change with comm ownership            */
/* ******************************************************************** */
void evm_noname::object_change_comm_own ( BaseSymbol *basesymbol_ptr)
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, 
      "evm_noname::object_change_comm_own (0x%X):  ENTER ",basesymbol_ptr );
   process_object_change ( basesymbol_ptr, EVM_NONAME_PRG_OWN );
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::object_change_comm_own (): EXIT");
}

/* ******************************************************************** */
/*                              name_unnamed_object                     */
/*  Purpose: name from the noname dialog box                            */
/* ******************************************************************** */
void  evm_noname::name_unnamed_object (char * object_name)
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_5, 0, "evm_noname::name_unnamed_object (%s): ENTER", object_name );
   SharedMemory::lock shmLock;
   if ( ( object_name != NULL ) && ( strlen (object_name) > 0 ) ) // user typed a string
   {
      TR_DEBUG1 ( UI_SUPPORT, BIT_5, 0, 
        "evm_noname::name_unnamed_object ()Unnamed Obj name = %s", object_name);
      if (object_ptr) // get the unnamed object in question 
	object_ptr->Rename (object_name); // and blindly rename it
      if ( object_ptr->GetName () != NULL ) // check that the rename worked (somewhat)
	{
	  if ( tool_exit_confirm == True )  // if the rename rule was in effect
	    {
	      if ( evm_noname_tool_exit_function )  // now that the object has a name,
		(*evm_noname_tool_exit_function)();   // we can let the app exit gracefully
	    }
	  else // a new object pending to replace the old anonymous object
	    {
	      // update the owner with new owner
	      object_owner = new_object_owner;
	      old_object_ptr = object_ptr;  // cache this pointer for cleanup in the evm_noname_tool_load_function 2-19-95 VG
	      object_ptr   = new_object_ptr;
	      if ( evm_noname_tool_load_function )
		(*evm_noname_tool_load_function) ( object_ptr );
	      old_object_ptr = NULL;  // 2-19-95 VG
	    }
	}
      else  // rename failure: cause possible name clash
	{
	  TR_DEBUG0 ( UI_SUPPORT, BIT_5, 0, "evm_noname::name_unnamed_object () rename failed !!");
	  //should we bring the name dialog back up?
	  // can we from inside it's ok callback?
	  // isnt that a time loop?
	}
   }
   else // nothing was entered, just exit, and remove the unnamed object
   {
      TR_DEBUG0 ( UI_SUPPORT, BIT_5, 0, 
          "evm_noname::name_unnamed_object () No name entered for Unnamed Obj");
      if ( tool_exit_confirm == True ) // rename object rule in effect
      {
	if ( evm_noname_tool_delo_function ) // remove unnamed object 11/14/03 VG
            (*evm_noname_tool_delo_function)();
	if ( evm_noname_tool_exit_function ) // and call tool exit function
            (*evm_noname_tool_exit_function)();
      }
      else // let the pending new object come in, the anon old object will just sit in the symtable.
      {
         // update the owner with new owner
         object_owner = new_object_owner;
         old_object_ptr = object_ptr;  // cache this pointer for cleanup in the evm_noname_tool_load_function 2-19-95 VG
         object_ptr = new_object_ptr;
         if ( evm_noname_tool_load_function )
            (*evm_noname_tool_load_function) ( object_ptr );
         old_object_ptr = NULL;  // 2-19-95 VG
      }
   }
   TR_DEBUG0 ( UI_SUPPORT, BIT_5, 0, "evm_noname::name_unnamed_object(): EXIT");
}

/* ******************************************************************** */
/*                             process_exit                             */
/*  Purpose: process exit                                               */
/* ******************************************************************** */
void evm_noname::process_exit ()
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::process_exit() ");
   // quit here
   if ( alert_noname() == False ) // immediate quit, object is named (or gone)
   {
     if ( evm_noname_tool_exit_function )  // call app tool exit function
         (*evm_noname_tool_exit_function )();
   }
   else // allow for user to name object before quitting
   {
      tool_exit_confirm = True; // we have a situation...
      XtManageChild ( noname_dialog );  // popup the noname dialog box
   }
}

/* ******************************************************************** */
/*                           set_tool_exit_func                         */
/*  Purpose: set the tool exit function pointer                         */
/* ******************************************************************** */
void evm_noname::set_tool_delo_function ( void (*tool_function)() )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::set_tool_delo_function ()");
   evm_noname_tool_delo_function = tool_function;
}

/* ******************************************************************** */
/*                           set_tool_exit_func                         */
/*  Purpose: set the tool exit function pointer                         */
/* ******************************************************************** */
void evm_noname::set_tool_exit_function ( void (*tool_function)() )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::set_tool_exit_function () ");
   evm_noname_tool_exit_function = tool_function;
}

/* ******************************************************************** */
/*                           set_tool_load_func                         */
/*  Purpose: set the tool load function pointer                         */
/* ******************************************************************** */
void evm_noname::set_tool_load_function ( void (*tool_function)(BaseSymbol *b_ptr) )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::set_tool_load_function() ");
   evm_noname_tool_load_function = tool_function;
}

/* ******************************************************************** */
/*                             get_noname_dialog                        */
/*  Purpose:  returns prompt dialog widget                              */
/* ******************************************************************** */
Widget evm_noname::get_noname_dialog()
{
   return (  noname_dialog );
}

/* ******************************************************************** */
/*                             name_noname_cb                           */
/*  Purpose: callback processing for the name from the noname dialog    */
/* ******************************************************************** */
void evm_noname::name_noname_cb ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
   evm_noname *local_this_pointer = (evm_noname *)client_data;
   Widget child = XmSelectionBoxGetChild ( local_this_pointer->get_noname_dialog(), XmDIALOG_TEXT);
   TR_DEBUG2 ( UI_SUPPORT, BIT_5, 0, "evm_noname::name_noname_cb() Name = %s, this = 0x%X",
       XmTextGetString (child), local_this_pointer );
   char* str = XmTextGetString( child );
   if( str )
   {
      local_this_pointer->name_unnamed_object ( str );
      XtFree( str );
   }
}

/* ******************************************************************** */
/*                           create_noname_dialog                       */
/*  Purpose: create the noname dialog                                   */
/* ******************************************************************** */
void evm_noname::create_noname_dialog (Widget parent)
{
   Widget child = NULL;
   TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, "evm_noname::create_noname_dialog( parent = %s )", XtName(parent) );
   if ( noname_dialog == NULL )
   {
      noname_dialog = XmCreatePromptDialog ( parent, (String)"anonymousDialog", NULL, 0 );
      child = XmSelectionBoxGetChild (noname_dialog, XmDIALOG_HELP_BUTTON);
      XtUnmanageChild (child);
      child = XmSelectionBoxGetChild (noname_dialog, XmDIALOG_APPLY_BUTTON);
      XtUnmanageChild (child);
      child = XmSelectionBoxGetChild (noname_dialog, XmDIALOG_CANCEL_BUTTON);
      XtUnmanageChild (child);
      XtAddCallback ( noname_dialog, XmNokCallback, (XtCallbackProc)evm_noname::name_noname_cb, (XtPointer)this );
      TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, "evm_noname::create_noname_dialog() created %s", XtName(noname_dialog) );
   }
} 

/* ******************************************************************** */
/*                        get_object()                                  */
/*  Purpose: returns contained object pointer 8-6-93 VG                 */
/* ******************************************************************** */
BaseSymbol *evm_noname::get_object()
{
    return object_ptr;
}

void evm_noname::clear_object_reference()  // 4-17-94 VG
{
   object_ptr = NULL;                  // mainly to cleanup this object when 
   new_object_ptr = NULL;              // the current_object is deleted.
   object_owner = EVM_NONAME_NO_OWN;
   new_object_owner = EVM_NONAME_NO_OWN;
   tool_exit_confirm = False;
   old_object_ptr = NULL; // 2-19-95 VG
}

/// this is to get access to the REAL object that is getting replaced, during
/// the context of the tool load function. This bug has been lying around for
/// years, creating SPRs that are very sequence dependent. Fixing this will
/// probably break all the other tools that use this... 2-19-95  

BaseSymbol *evm_noname::get_old_object()  // 2-19-95 VG
{
    return old_object_ptr;
}

int evm_noname::nonaming ()  // 11-14-03 VG
{
  return alert_noname ();
}

void evm_noname::fast_exit(int delete_anon_obj ) // 11-14-03 VG
{
  if ( delete_anon_obj != 0 )
    if ( evm_noname_tool_delo_function ) // remove unnamed object 11/14/03 VG
      (*evm_noname_tool_delo_function)();
  clear_object_reference();
  if ( evm_noname_tool_exit_function )
    (*evm_noname_tool_exit_function )();
}


void evm_noname::close_tool_request() // 11-17-03 VG contains the tell me twice
{                                // and exit sequencing that process_exit doesnt.
  TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::close_tool_request() ");
  // quit here
  if ( alert_noname() == False ) // immediate quit, object is named (or gone)
    {
      if ( evm_noname_tool_exit_function )  // call app tool exit function
	(*evm_noname_tool_exit_function )();
    }
  else // allow for user to name object before quitting
    {
      if ( XtIsRealized ( noname_dialog ) // the box is already realized
	   && XtIsManaged ( noname_dialog ) )  // and showing, then
	{  // we get the hell out of the tool, since we were told
	  fast_exit ( 1 ); // twice, theyre not going to name the anon obj.
	}
     else // this is the 1st time weve been asked, and there is an anon obj
       {
	 tool_exit_confirm = True; // we have a situation...
	 XtManageChild ( noname_dialog );  // popup the noname dialog box
       }
    }
}

BaseSymbol* evm_noname_privacy::get_object() {
   SharedMemory::lock shmLock;
   if (object_ptr && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(object_ptr))
        return object_ptr;
    return nullptr;
}

BaseSymbol* evm_noname_privacy::force_get_object() {
   return object_ptr;
}

bool evm_noname_privacy::is_object_accessible() {
   return (get_object() != nullptr ? true : false);
}

BaseSymbol* evm_noname_privacy::get_old_object() {
   SharedMemory::lock shmLock;
   if (old_object_ptr && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(old_object_ptr))
        return old_object_ptr;
    return nullptr;
}

BaseSymbol* evm_noname_privacy::force_get_old_object() {
   return old_object_ptr;
}

bool evm_noname_privacy::is_old_object_accessible() {
   return (get_old_object() != nullptr ? true :false);
}

void evm_noname_privacy::process_object_change ( BaseSymbol *basesymbol_ptr, int owner )
{
   TR_DEBUG4 ( UI_SUPPORT, BIT_4, 0, "evm_noname::process_object_change( 0x%X, %d ) ENTER,  current_object = 0x%X, owner = %d", 
      basesymbol_ptr, owner, object_ptr, object_owner );

   if ( basesymbol_ptr != NULL )
   {
      if ( ( object_ptr != basesymbol_ptr ) && alert_noname() ) // object requires naming
      {
         new_object_owner = owner;
         new_object_ptr = basesymbol_ptr;
         TR_DEBUG1 ( UI_SUPPORT, BIT_4, 0, 
            "evm_noname::process_object_change(), object requires naming, call %s",
             XtName(noname_dialog) );
         XtManageChild ( noname_dialog );  // popup the noname dialog box
      }
      else
      {
         object_owner = owner;
         old_object_ptr = object_ptr;  // cache this pointer for cleanup in the evm_noname_tool_load_function 2-19-95 VG
         object_ptr = basesymbol_ptr;
         if ( evm_noname_tool_load_function )
            (*evm_noname_tool_load_function) ( object_ptr );
         old_object_ptr = NULL;  // clear pointer.
      }
   }
   else  // add this case, specifically to handle deletes, 8-26-93 VG
   {
      object_owner = owner;
      object_ptr = basesymbol_ptr;
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_4, 0, "evm_noname::process_object_change() EXIT");
}