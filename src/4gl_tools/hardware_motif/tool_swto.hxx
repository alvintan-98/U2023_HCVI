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
// Copyright (C) LTX 2005
 

#ifndef SWTO_HXX
#define SWTO_HXX

#include <Xm/Xm.h>

#ifndef SW_TEST_OBJ_HXX
#include <SwTestObject.hxx>
#endif

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif

extern hwt2_frame *hw_matrix;

class HWMFTO : public SheetTestObject {
private:
    matrix_frame * mframe;
protected:
    GART_ERR_CODE getEntryCell( TestData * td, char ** value );
    GART_ERR_CODE getCellCoords( TestData * td, char ** value );
    GART_ERR_CODE getCellText( TestData * td, char ** value );

public:
    HWMFTO(SwTestObject * swTest, Widget widget, matrix_frame* mf );
    ~HWMFTO(){};
    GART_ERR_CODE DoSheet( TestData * td, char ** value ); 
    matrix_frame* GetMatrixFrame() {return mframe;}
};


class SwHWObject : public SwTestObject
{

protected:

  
public:
  // initializes our test object. top_widget is considered the
  // parent for any internal calls that require a parent.
  SwHWObject(XtAppContext app, const char * name, Widget top_widget = NULL);
  
  // close down all channels and clean up
  ~SwHWObject();
  
  GART_ERR_CODE DoSheet( TestData * td, char ** value );

  
}; 

#endif



