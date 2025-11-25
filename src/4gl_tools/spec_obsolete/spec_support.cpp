////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <tool_globals.hxx>
#include "include/motif_common.hxx"
#include "include/evm_noname.hxx"
#include "PrivacyEnum.h"

extern evm_noname_privacy *mask_holder; // defined in enVisionInit.cxx
extern evm_noname_privacy *spec_holder; // defined in enVisionInit.cxx
extern spec_frame *spec_obj;  // defined in bgo.cxx
extern Gcm *gcm;

void set_watch_cursor();
void reset_tool_cursor();
void set_message_text ( const char* string ); 

void autogen_spec() // when you dont have one and you need one... 5-25-95 VG
{
    TR_DEBUG0 ( SPEC_TOOL, BIT_9, 0, "autogen_spec" );
    SharedMemory::lock shmLock;
    if ( spec_holder->get_object() == NULL )
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      
      EVO_Spec *spec = new(BASE_SHMINFO) EVO_Spec();
      spec_holder->object_change_tool_own ( (BaseSymbol *)spec );
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                // Note that we're sort of hacking this but, we want the flow tool
                                                // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

    }
}

void establish_spec_context ( char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( SPEC_TOOL, BIT_9, 0, "establish_spec_context(%s)", new_name );
    EVO_Spec *spec = NULL;

    if ( spec = (EVO_Spec*) TR_FindSymbol ( new_name, EV_SPEC ) )
        spec_holder->object_change_tool_own ( (BaseSymbol *)spec );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      
      spec = new(BASE_SHMINFO)  EVO_Spec ( new_name );
      spec_holder->object_change_tool_own ( (BaseSymbol *)spec );
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                  // Note that we're sort of hacking this but, we want the flow tool
                                                  // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
    }
}


void holder_loads_spec ( BaseSymbol *basesymbol_ptr )  // in spec_support.cxx,  5-9-95 VG
{
    SharedMemory::lock shmLock;
    int go_row = -1, go_col = -1;
    BaseSymbol *current_obj = spec_holder->force_get_old_object();
    TR_DEBUG2 ( SPEC_TOOL, BIT_9, 0, "holder_loads_spec ( 0x%X ) oldie = 0x%X", basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        EVO_Spec *spec = ( EVO_Spec* )basesymbol_ptr;
        auto object_ptr = (spec_holder->get_object() != nullptr ? (EVO_Spec *)basesymbol_ptr : nullptr);
        if ( object_ptr && parent_comm ) // scroll to wanted parameter, or not... 9-1-95 VG
        {
            go_row = parent_comm->get_uif1();
            if ( go_row >= 0 )
            {
                if ( spec_obj->getScrollRow() != go_row ) // do it if we need to
                {
                    spec_obj->setScrollRow ( go_row );
                    EVM_position_scrollbar ( verticalScrollBar, go_row, False );
                }
                parent_comm->set_uif1 ( -1 ); // turn it off
            }
            go_col = parent_comm->get_uif2(); // LTXtr05696 SpecTool(mask object) should show selected catagory 
            if ( go_col >= 0 )
            {
                if ( spec_obj->getScrollCol() != go_col ) // do it if we need to
                {
                    spec_obj->setScrollCol ( go_col );
                    EVM_position_scrollbar ( horizontalScrollBar, go_col, False );
                }
                parent_comm->set_uif2 ( -1 ); // turn it off
            }
        }
        set_motif_text( commandText, NULL );
        spec_obj->set_spec_ptr( object_ptr );
        spec_obj->update();
        spec_obj->draw_list();
        set_motif_text ( specText, spec->GetName()); // 10-26-95 VG
        if (spec)
            MotifCommon::SetPrivacyLabel(specPrivacyLabel, spec->GetDerivedPrivacy() == stgcore::Privacy::Private);
        else
            MotifCommon::SetPrivacyLabel(specPrivacyLabel, false);
        return;
    }
    if ( current_obj )
    {
        TR_DEBUG2 ( SPEC_TOOL, BIT_9, 0, "holder_loads_spec ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }
    spec_obj->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx
    set_motif_text( commandText, NULL );
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( SPEC_TOOL, BIT_9, 0, "holder_loads_spec  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        current_obj = NULL;
        set_motif_text ( specText, NULL ); 
        spec_obj->set_spec_ptr( NULL );
        spec_obj->update();
        XFlush( gcm->get_display() );
        spec_obj->draw_list();
        set_message_text ( "holder_loads_spec Cleared object" );  // 8-4-93 VG
    }
    else // new context
    {
        EVO_Spec *spec = ( EVO_Spec* )basesymbol_ptr;
        TR_DEBUG2 ( SPEC_TOOL, BIT_9, 0, 
                    "holder_loads_spec  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, spec );
        spec->Register();  // register object
        spec->GetExpr ( EVO_Spec::MODE )->Jam ( EVO_Spec::NORMAL );

        auto object_ptr = (spec_holder->get_object() != nullptr ? spec : nullptr);

        set_motif_text ( specText, spec->GetName()); 
        set_motif_text( commandText, NULL );
        spec_obj->set_spec_ptr( object_ptr );
        if ( object_ptr && parent_comm ) // scroll to wanted parameter, or not... 9-1-95 VG
        {
            go_row = parent_comm->get_uif1();
            go_col = parent_comm->get_uif2(); // LTXtr05696 SpecTool(mask object) should show selected catagory 
            TR_DEBUG2 ( SPEC_TOOL, BIT_9, 0, 
                    "holder_loads_spec() uif1 = %d, uif2 = %d", go_row, go_col );
            if ( go_row >= 0 )
            {
                if ( spec_obj->getScrollRow() != go_row ) // do it if we need to
                {
                    spec_obj->setScrollRow ( go_row  );
                    EVM_position_scrollbar ( verticalScrollBar, go_row, False );
                }
                parent_comm->set_uif1 ( -1 ); // turn it off
            }
            if ( go_col >= 0 )
            {
                if ( spec_obj->getScrollCol() != go_col ) // do it if we need to
                {
                    spec_obj->setScrollCol ( go_col );
                    EVM_position_scrollbar ( horizontalScrollBar, go_col, False );
                }
                parent_comm->set_uif2 ( -1 ); // turn it off
            }
        }
        spec_obj->update();
        spec_obj->configure_object_matrix();
        XFlush( gcm->get_display() );
        spec_obj->draw_list();
        if (spec)
            MotifCommon::SetPrivacyLabel(specPrivacyLabel, spec->GetDerivedPrivacy() == stgcore::Privacy::Private);
        else
            MotifCommon::SetPrivacyLabel(specPrivacyLabel, false);
  }
  TR_DEBUG0 ( SPEC_TOOL, BIT_9, 0, "exit holder_loads_spec ()" );
}
