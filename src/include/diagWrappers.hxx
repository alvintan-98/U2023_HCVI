////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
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
// Author: Peter Reiter
// Module: diagWrappers.hxx
// Created: October 3, 2005
// Description:
//          APIs for diagnostics wrappers of Testscape function calls
// History:
//           100305  -par- Created
//
////////////////////////////////////////////////////////////////////////////////////


#ifndef DIAGWRAPPERS_HXX
#define DIAGWRAPPERS_HXX

void EVc_WriteDutBusRegister (unsigned int offset, unsigned int data);
void EVc_InitDutSite (void);
#endif

