////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//    Confidential and Proprietary.  Copyright (C) 1999 by LTX Corporation    //
//                                                                            //
//         Unpublished -- All Rights Reserved Under Copyright Laws            //
//                        Of The United States.                               //
//                                                                            //
//                            All Rights Reserved.                            //
//                                                                            //
// LTX reserves all rights, title and interest with respect to copying,       //
// modification or the distribution of such software programs and associated  //
// documentation.                                                             //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
//
// icon_finder.cxx
//
// Routines for displaying all icons (ph files) found in the directories
// specified in BITMAP_PATH.  The icons are displayed in a modal selection box,
// which has an OK and a Cancel button, both of which remove the popup when
// pressed.  If the OK button is pressed, the ok callback specified by the
// caller is invoked.
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-08-05  JHJ       LTXun04604: Created.
//

//
// include files
//
#include <stdlib.h>
#include <dirent.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/List.h>
#include <Xm/SelectioB.h>
#include <Xm/DialogS.h>
#include "ev_motif_common.hxx"
#include "errno.h"

//
// constants
//
#define PATH_SEP     ":"


