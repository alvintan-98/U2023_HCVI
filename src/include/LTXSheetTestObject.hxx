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
 

#ifndef LTX_SS_TEST_OBJ_HXX
#define LTX_SS_TEST_OBJ_HXX

#include <stdio.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>

#include <Xm/Xm.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include "expat.h"
  
//#include <SaUi_Containers.hxx>
#include <spreadsheet.hxx>
#include <SwTestObject.hxx>

class LTXSheetTestObject :  public SheetTestObject
{
private:
    SpreadsheetInterface * m_sheet;
protected:
    virtual GART_ERR_CODE getEntryCell( TestData * , char ** );
    virtual GART_ERR_CODE getCellCoords( TestData * , char ** );
    virtual GART_ERR_CODE getCellText( TestData * , char ** );
    virtual GART_ERR_CODE getCellInfo( TestData * , char ** );

public:
    LTXSheetTestObject( SwTestObject * swTest, Widget sheetWidget, SpreadsheetInterface * sheet );
    virtual ~LTXSheetTestObject(){};
    virtual GART_ERR_CODE DoSheet( TestData *, char ** );
};


#endif
