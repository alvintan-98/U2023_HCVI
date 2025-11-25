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

void autogen_mask() // when you dont have one and you need one... 5-25-95 VG
{
    TR_DEBUG0 ( SPEC_TOOL, BIT_8, 0, "autogen_mask" );
    SharedMemory::lock shmLock;
    if ( mask_holder->get_object() == NULL )
      {
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly
        
        EVO_Mask *mask = new(BASE_SHMINFO) EVO_Mask();
        mask_holder->object_change_tool_own ( (BaseSymbol *)mask );
        
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                    // Note that we're sort of hacking this but, we want the flow tool
                                                    // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly
      }
}

void establish_mask_context ( char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( SPEC_TOOL, BIT_8, 0, "establish_mask_context(%s)", new_name );
    EVO_Mask *mask = NULL;

    if ( mask = (EVO_Mask*) TR_FindSymbol ( new_name, EV_MASK ) )
        mask_holder->object_change_tool_own ( (BaseSymbol *)mask );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      
      mask = new(BASE_SHMINFO) EVO_Mask ( new_name );
      mask_holder->object_change_tool_own ( (BaseSymbol *)mask );
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                  // Note that we're sort of hacking this but, we want the flow tool
                                                  // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
    }
}


void holder_loads_mask ( BaseSymbol *basesymbol_ptr )  // in mask_support.cxx,  5-9-95 VG
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( SPEC_TOOL, BIT_8, 0, "holder_loads_mask ( 0x%X )", basesymbol_ptr );
    BaseSymbol *current_obj = mask_holder->force_get_old_object();
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        auto object_ptr = (mask_holder->get_old_object() != nullptr ? ( EVO_Mask* )current_obj : nullptr);
        spec_obj->set_mask_ptr( object_ptr );
        set_motif_text ( maskText, current_obj->GetName() );  // 10-26-95 VG
        set_motif_text( commandText, NULL );
        if (current_obj && current_obj->GetName()) // exclude empty mask
            MotifCommon::SetPrivacyLabel(maskPrivacyLabel, current_obj->GetDerivedPrivacy() == stgcore::Privacy::Private);
        else
            MotifCommon::SetPrivacyLabel(maskPrivacyLabel, false);
        spec_obj->update();
        spec_obj->draw_list();
        return;
    }
    if ( current_obj )
    {
        TR_DEBUG2 ( SPEC_TOOL, BIT_8, 0, "holder_loads_mask ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }
    spec_obj->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx
    set_motif_text( commandText, NULL );
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( SPEC_TOOL, BIT_8, 0, "holder_loads_mask  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        current_obj = NULL;
        set_motif_text ( maskText, NULL ); 
        set_motif_text( commandText, NULL );
        spec_obj->set_mask_ptr( NULL );
        spec_obj->update();
        XFlush( gcm->get_display() );
        spec_obj->draw_list();
        set_message_text ( "Cleared  object" );  // 8-4-93 VG
    }
    else // new context
    {
        EVO_Mask *mask = ( EVO_Mask* )basesymbol_ptr;
        TR_DEBUG2 ( SPEC_TOOL, BIT_8, 0, 
                    "holder_loads_mask  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, mask );
        mask->Register();  // register object
        mask->Setup(spec_obj->get_spec_ptr()); // I did this - Hal 6-8-95 VG
	                                       // D. Snitily, 5/99 added spec pointer
        auto object_ptr = (mask_holder->get_object() != nullptr ? mask : nullptr);
        set_motif_text ( maskText, mask->GetName() ); 
        set_motif_text( commandText, NULL );
        spec_obj->set_mask_ptr( object_ptr );
        spec_obj->configure_object_matrix();
        if (mask && mask->GetName()) // exclude empty mask
            MotifCommon::SetPrivacyLabel(maskPrivacyLabel, mask->GetDerivedPrivacy() == stgcore::Privacy::Private);
        else
            MotifCommon::SetPrivacyLabel(maskPrivacyLabel, false);
        spec_obj->update();
        spec_obj->update();
        XFlush( gcm->get_display() );
        spec_obj->draw_list();
        set_message_text ("");  // 8-4-93 VG
  }
  TR_DEBUG0 ( SPEC_TOOL, BIT_8, 0, "exit holder_loads_mask ()" );
}
