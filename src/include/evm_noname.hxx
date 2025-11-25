////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990-2003 by LTX            //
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
//  Module:   evm_noname.hxx -  the noname object handler for enVision tools.     //
//                                                                                //
//  Created:  Bala Kulasekaran    Feb 11, 1993                                    //
//                                                                                //
//  Purpose:  Contains class definition for the evm_noname object                 //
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
#define  _evm_noname_hxx_


#include  <stdio.h>

#ifndef  __stdlib_h
#include  <stdlib.h>
#endif

#ifndef _strings_h
#include  <string.h>
#endif

#include  <Xm/Xm.h>

#include  <Xm/Text.h>
#include  <Xm/SelectioB.h>

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#define   EVM_NONAME_NO_OWN               0
#define   EVM_NONAME_TOOL_OWN             1
#define   EVM_NONAME_PRG_OWN              2

class evm_noname
{
   protected :

      BaseSymbol  *object_ptr;              // object ptr
      BaseSymbol  *new_object_ptr;          // the newly created obj ptr
      BaseSymbol  *old_object_ptr;          // old obj ptr for use in process_object_change 2-19-95 VG
      int         object_owner;             // owner of the object
      int         new_object_owner;         // new owner of object
      int         tool_exit_confirm;        // tool exit confirm flag
      Widget      noname_dialog;            // the noname dialog widget
      Widget      tool_toplevel_widget;     // the invoking tool top level widget

      void (*evm_noname_tool_exit_function)();    
       // function pointer for tool exit

      void (*evm_noname_tool_delo_function)();    
       // function pointer to delete the anonymous object 11/14/03 VG

      void (*evm_noname_tool_load_function)(BaseSymbol *basesymbol_ptr ); 
        // function pointer for tool object load

      static void name_noname_cb ( Widget widget, XtPointer client_data,
           XmAnyCallbackStruct *call_data );
         // callback for name processing from the noname dialog

      virtual void create_noname_dialog (Widget parent);
         // create the noname dialog - no map

      virtual void  name_unnamed_object (char *object_name);
         // name checking for the name from the noname dialog
     
      virtual int alert_noname ();
         // alert the user for noname when the appropriate conditions occur

      virtual void process_object_change (BaseSymbol *basesymbol_ptr, int owner );
         // process object  b_ptr change with ownership of own 

   public :

      evm_noname (Widget toplevel_widget );
         // constructor with top level widget initialize

      virtual ~evm_noname ();
         // destructor

      virtual void set_tool_exit_function ( void (*tool_function)() );
         // set the tool exit function pointer

      virtual void set_tool_delo_function ( void (*tool_function)() );
         // set the tool delete ao function pointer

      virtual void set_tool_load_function (
           void (*tool_function)(BaseSymbol *basesymbol_ptr) );
         // set the tool load function pointer

      virtual void process_exit ();
         // process exit upon checking for noname 

      virtual void object_change_tool_own (BaseSymbol *basesymbol_ptr);
         //  object  b_ptr change with tool ownership

      virtual void object_change_comm_own (BaseSymbol *basesymbol_ptr);
         //  object  b_ptr change with comm ownership

      virtual Widget get_noname_dialog ();
         // returns prompt dialog widget

      virtual BaseSymbol *get_object();
         // returns contained object pointer 8-6-93 VG

      virtual void clear_object_reference();  // 4-17-94 VG

      virtual BaseSymbol *get_old_object(); // 2-19-95 VG

      virtual int nonaming (); // 11-14-03 VG, are we in the naming process?

      virtual void fast_exit( int delete_anon_obj = 0 ); // 11-14-03 VG, go to exit immediately

      virtual void close_tool_request(); // 11-17-03 VG contains the tell me twice
                                         // and exit sequencing that process_exit doesnt.

};

class evm_noname_privacy : public evm_noname {
public:
    evm_noname_privacy (Widget toplevel_widget ) : evm_noname(toplevel_widget) {}

      bool is_object_accessible(); // returns true or false if object is either non accessible or is set to privacy
      // bool is_object_accessible(BaseSymbol * obj_ptr); // returns true or false if object is either non accessible or is set to privacy
      bool is_old_object_accessible(); // returns true or false if object is either non accessible or is set to privacy
      BaseSymbol *get_old_object(); // return contained object or NULL if object is private and not remote debug mode

      // There are instances in the code where we need to forcefully get the object regardless of privacy setting
      BaseSymbol *force_get_object();
      BaseSymbol *force_get_old_object();

            // constructor with top level widget initialize
      virtual BaseSymbol *get_object(); // return contained object or NULL if object is private and not remote debug mode

      virtual void process_object_change (BaseSymbol *basesymbol_ptr, int owner ); // process object  b_ptr change with ownership of own 
};


#endif

