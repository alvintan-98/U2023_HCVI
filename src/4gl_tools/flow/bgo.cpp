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
// This file initializes enVision specific UI objects after BX gets done.

#include <tool_frames.hxx>

spec_frame *spec_obj = NULL;
evm_multimenu *menu_control_port;

extern EV_Comm *parent_comm;
extern evm_noname *object_holder;
extern void list_parser_callback(Widget, XtPointer, XtPointer);
extern Gcm *gcm;
iCOORD *upperCoord = NULL;

void AlertStatus ( char* string ); //86643 5/12/2004 VG

