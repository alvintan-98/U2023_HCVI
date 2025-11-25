////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <tool_globals.hxx>
#include "include/evm_noname.hxx"
#include <tool_frames.hxx>
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "include/Axis.hxx"
#include "PrivacyEnum.h"

extern Gcm *gcm;
extern evm_noname_privacy *axis_holder; 
extern EV_Comm *parent_comm;
extern ev_ExprDisplayMode ExprMode; 
extern ev_SiteNumber siteNumber;
extern axis_frame *axis_matrix;

void set_watch_cursor();
void reset_tool_cursor();
void update_steps(); //in enVisionInit.cxx, 10-24-95 VG


void autogen_axis() // when you dont have one and you need one... 5-25-95 VG
{
    TR_DEBUG0 ( AXIS_TOOL, BIT_9, 0, "autogen_axis" );
    SharedMemory::lock shmLock;
    if ( axis_holder->get_object() == NULL )
    {
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
        XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly
        
        EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis();
        
        EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
        XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

        axis_holder->object_change_tool_own ( (BaseSymbol *)axis );
    }
}

void establish_axis_context ( const char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( AXIS_TOOL, BIT_9, 0, "establish_axis_context(%s)", new_name );
    EVO_Axis *axis = NULL;

    if ( axis = (EVO_Axis*) TR_FindSymbol ( new_name, EV_AXIS ) )
        axis_holder->object_change_tool_own ( (BaseSymbol *)axis );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
      XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

      axis = new(BASE_SHMINFO)  EVO_Axis ( new_name );

      EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
      XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

        axis_holder->object_change_tool_own ( (BaseSymbol *)axis );
    }
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_axis_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char buffer[1024];
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   set_watch_cursor();
   establish_axis_context ( string );

    if (axis_holder->is_object_accessible())
    {
        sprintf ( buffer, "Loaded EVO_Axis object %s", EV_NS(string) );
    }
    else
    {
        set_motif_text ( axisText, NULL );
        sprintf ( buffer, "Object is set to private and is not viewable: %s", EV_NS(string) );
    }

   XtFree ( string );
   set_message_text ( buffer );  // 8-4-93 VG
   reset_tool_cursor ();
}

void setup_axis_tool(EVO_Axis* basesymbol_ptr)
{
    EVO_Axis *axis = (axis_holder->is_object_accessible() ? basesymbol_ptr : nullptr);

    // Even if we set margin to nullptr, we still want to display the Base Symbol name while not displaying the data
    std::string marginName = (basesymbol_ptr != NULL && basesymbol_ptr->GetName() != NULL ? basesymbol_ptr->GetName() : "");
    if ( axis == nullptr )
    {
        set_motif_text ( axisText, marginName.c_str() ); 
        set_motif_text ( titleText, NULL );
        set_motif_text ( stepsText, NULL ); 
        set_motif_text ( stepsValueText, NULL ); 
        set_motif_text( commandText, NULL );
        axis_matrix->setScrollRow(0);
        axis_matrix->setScrollCol(0);
        EVM_position_scrollbar ( axis_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( axis_matrix->getHsb(), 0, False );
        axis_matrix->set_axis_ptr( NULL );
        axis_matrix->update();
        XFlush( gcm->get_display() );
        axis_matrix->draw_list();
        if (basesymbol_ptr)
        {
            auto privacy = basesymbol_ptr->GetDerivedPrivacy();
            std::string status = "";
            if (privacy == stgcore::Privacy::Private)
                status = "Object is set to Private and is not viewable";
            set_message_text (status.c_str());
            MotifCommon::SetPrivacyLabel(privacyLabel, privacy == stgcore::Privacy::Private);
            set_message_text (status.c_str());  // 8-4-93 VG
        }
        else
        {
            MotifCommon::SetPrivacyLabel(privacyLabel, false);
            set_message_text ( "Cleared axis object" );  // 8-4-93 VG
        }
    }
    else
    {
        SharedMemory::lock shmLock;

        set_motif_text ( axisText, marginName.c_str() ); 
        set_motif_text ( titleText, axis->GetTitle() );
        set_motif_text ( stepsValueText, axis->GetNumberOfSteps(ev_ShowValue) );
        set_motif_text ( stepsText, axis->GetNumberOfSteps(ev_ShowExpr) );
        axis_matrix->setScrollRow(0);
        axis_matrix->setScrollCol(0);
        EVM_position_scrollbar ( axis_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( axis_matrix->getHsb(), 0, False );
        axis_matrix->set_axis_ptr( axis );
        axis_matrix->configure_object_matrix();
        axis_matrix->update();
        XFlush( gcm->get_display() );
        axis_matrix->draw_list();
        MotifCommon::SetPrivacyLabel(privacyLabel, axis->GetDerivedPrivacy() == stgcore::Privacy::Private);
        set_message_text ("");
    }
}

void holder_loads_axis ( BaseSymbol *basesymbol_ptr )  // in axis_support.cxx,  5-9-95 VG
{
    EVO_Axis *axis = NULL;
    BaseSymbol *current_obj = axis_holder->force_get_old_object();
    TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_axis ( 0x%X ) oldie = 0x%X", basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        SharedMemory::lock shmLock;
        // depending on the current objects privacy setting, send object or nullptr for update
        // sending nullptr sets all fields to blank defaults
        axis = (axis_holder->is_object_accessible() ? ( EVO_Axis* )basesymbol_ptr : nullptr);
        setup_axis_tool(( EVO_Axis* )basesymbol_ptr);
        return;
    }
    if ( current_obj )
    {
        SharedMemory::lock shmLock;
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_axis ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }
    axis_matrix->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx
    set_motif_text( commandText, NULL );

    // if baseysumbol is NULL, we know we want to clear everything
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_axis  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        setup_axis_tool(nullptr);
    }
    else // new context
    {
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, 
                    "holder_loads_axis  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, axis );
        axis = ( EVO_Axis* )basesymbol_ptr;

        // we want to register object in case that the privacy is set to Private
        axis->Register();  // register object

        // depending on the current objects privacy setting, send object or nullptr for update
        // sending nullptr sets all fields to blank defaults
        // axis = (axis_holder->is_object_accessible() ? ( EVO_Axis* )basesymbol_ptr : nullptr);
        setup_axis_tool(axis);
  }
  TR_DEBUG0 ( AXIS_TOOL, BIT_9, 0, "exit holder_loads_axis ()" );
}
