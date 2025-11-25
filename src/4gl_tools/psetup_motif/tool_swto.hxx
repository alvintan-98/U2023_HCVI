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
 

#ifndef SWTO_HXX
#define SWTO_HXX

#include <LTXSheetTestObject.hxx>

class GuiTestObject  : public SwTestObject 
{
    protected:
    
public:
        // initializes our test object. top_widget is considered the
        // parent for any internal calls that require a parent.
        GuiTestObject(XtAppContext app, const char * name, Widget top_widget = NULL);

        // close down all channels and clean up
        ~GuiTestObject();
        
        // derived classes can support their own minor commands by overriding
        // this funtion. This is called with the "sheet" major command
        virtual GART_ERR_CODE DoSheet ( TestData *, char **);
        virtual void InsertSheet(Widget sheetWidget, SpreadsheetInterface * sheetInterface);

}; 

#endif

