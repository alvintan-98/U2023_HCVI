/*
 *  hourglass_cursor.hxx
 *
 * Header file for hourglass_curosr.cxx file, which provides
 * the ability to change the cursor type to hourglass type in X
 * applications.
 */

/* Revision History
 *
 *  95-11-02    jfs     Removed includes per Keith for SPR 7726.
 *  02-07-95    shm     created
 */



#ifndef _HOURGLASS_CURSOR_HXX_
#define _HOURGLASS_CURSOR_HXX_

#include "X11/Intrinsic.h"

  void  put_hourglass(Widget widget);
  void  take_hourglass(Widget widget);



#endif   //_HOURGLASS_CURSOR_HXX_  
