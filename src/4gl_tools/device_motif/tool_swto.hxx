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

#include <LTXSheetTestObject.hxx>

#ifndef TOOL_FRAMES_HXX
#include <tool_frames.hxx>
#endif

#ifndef _rect_hxx_
#endif


#define PIN_STR "PIN"
#define GFX_STR "GFX"
#define NUMBER_STR "NUM"
#define TYPE_STR "TYPE" // ROUND, VROUND, SQUARE, VSQUARE, RECT, FRECT, CIRCLE, FCIRCLE, TEXT, STEXT
#define UPPERTEXT_STR "UPPERTEXT"
#define LOWERTEXT_STR "LOWERTEXT" 
#define COLORNUMBER_STR "COLORNUMBER"
#define PINNAME_STR "PINNAME"
#define TEXT_STR "TEXT"


class pakGFXTO : public SheetTestObject 
{
private:
  node_list* nodelist;

protected:
  GART_ERR_CODE getEntryCell( TestData * td, char ** value );
  GART_ERR_CODE getCellCoords( TestData * td, char ** value );
  GART_ERR_CODE getCellText( TestData * td, char ** value );
   
public:
  pakGFXTO(SwTestObject *swTest, Widget widget, node_list* );
  ~pakGFXTO(){ if (nodelist) nodelist = NULL; };
  GART_ERR_CODE DoSheet( TestData * td, char ** value ); 
  void SetContainer ( node_list *nlx ) { nodelist = nlx; }
  node_list* GetContainer() {return nodelist;}
};



class SwPackageObject : public SwTestObject 
{
protected:
  
public:
  // initializes our test object. top_widget is considered the
  // parent for any internal calls that require a parent.
  SwPackageObject (XtAppContext app, const char * name, Widget top_widget = NULL);
  
  // close down all channels and clean up
  ~SwPackageObject ();
  
  // derived classes can support their own minor commands by overriding
  // this funtion. This is called with the "sheet" major command
  virtual GART_ERR_CODE DoSheet ( TestData *, char **);
  virtual void InsertSheet(Widget sheetWidget, SpreadsheetInterface * sheetInterface);
  
};

#endif

