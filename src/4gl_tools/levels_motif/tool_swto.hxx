////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2004
 

#ifndef SW_LEVELS_OBJ_HXX
#define SW_LEVELS_OBJ_HXX

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <time.h> 
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include <Xm/Xm.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <X11/Intrinsic.h>

#ifndef SW_TEST_OBJ_HXX
#include <SwTestObject.hxx>
#endif

#ifndef _levels_frame_hxx_
#include <levels_frame.hxx>
#endif

// This code must be compiled in the levels_motif directory
extern levels_frame *levels_obj;
extern enum ev_ExprDisplayMode ExprMode; // set by callback.cxx

class LevelsMFTO : public SheetTestObject {
private:
    matrix_frame * mframe;
protected:
    GART_ERR_CODE getEntryCell( TestData * td, char ** value );
    GART_ERR_CODE getCellCoords( TestData * td, char ** value );
    GART_ERR_CODE getCellText( TestData * td, char ** value );

public:
    LevelsMFTO(SwTestObject * swTest, Widget widget, matrix_frame* mf );
    ~LevelsMFTO(){};

    GART_ERR_CODE DoSheet( TestData * td, char ** value ); 
    matrix_frame* GetMatrixFrame() {return mframe;}
};


class SwLevelsObject : public SwTestObject
{

protected:

  
public:
  // initializes our test object. top_widget is considered the
  // parent for any internal calls that require a parent.
  SwLevelsObject(XtAppContext app, const char * name, Widget top_widget = NULL);
  
  // close down all channels and clean up
  ~SwLevelsObject();
  
  GART_ERR_CODE DoSheet( TestData * td, char ** value );

  
}; 

#endif
