//
//////////////////////////////////////////////////////////////////////////////////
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
// Copyright (C) LTX 2005
 

#ifndef SWTO_HXX
#define SWTO_HXX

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

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "4gl_tools/margin_motif/globalWid.hxx"
#endif

extern margin_frame *margin_matrix;

class marginMFTO : public SheetTestObject {
private:
    matrix_frame * mframe;
protected:
    GART_ERR_CODE getEntryCell( TestData * td, char ** value );
    GART_ERR_CODE getCellCoords( TestData * td, char ** value );
    GART_ERR_CODE getCellText( TestData * td, char ** value );

public:
    marginMFTO(SwTestObject * swTest, Widget widget, matrix_frame* mf );
    ~marginMFTO(){};
    GART_ERR_CODE DoSheet( TestData * td, char ** value ); 
    matrix_frame* GetMatrixFrame() {return mframe;}
};


class SwMarginObject : public SwTestObject
{

protected:

  
public:
  // initializes our test object. top_widget is considered the
  // parent for any internal calls that require a parent.
  SwMarginObject(XtAppContext app, const char * name, Widget top_widget = NULL);
  
  // close down all channels and clean up
  ~SwMarginObject();
  
  GART_ERR_CODE DoSheet( TestData * td, char ** value );

  
}; 

#endif


