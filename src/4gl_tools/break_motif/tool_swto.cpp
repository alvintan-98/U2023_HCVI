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

/*
 * Motif required Headers
 */
#include <X11/StringDefs.h>
#include <Xm/Xm.h>
#include <Xm/DialogS.h>
#ifndef _XmMessageBox_h
#include <Xm/MessageB.h>
#endif
#if (XmVersion >= 1002)
#include <Xm/RepType.h>
#endif
#include <Xm/MwmUtil.h>

#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>

#ifndef SWTO_HXX
#include <tool_swto.hxx>
#endif


SwBreakObject::SwBreakObject(XtAppContext app, const char * name, Widget top_widget )
: SwTestObject(app, name, top_widget)
{
 
}
SwBreakObject::~SwBreakObject()
{
  if (sheet_base)
  {
    delete sheet_base;
    sheet_base = NULL;
  }
}


void SwBreakObject::InsertSheet(Widget sheetWidget, SpreadsheetInterface * sheetInterface)
{
// now add the sheet interface to the swto base
      if (sheet_base == NULL)
      {
          sheet_base = new SheetBase();
      }
      // create a sheet test object
      LTXSheetTestObject * lto = new LTXSheetTestObject( this,  sheetWidget, sheetInterface);
      sheet_base->Insert(lto);
}

GART_ERR_CODE SwBreakObject::DoSheet ( TestData *td, char **   value)
 {
     GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
     if (sheet_base && td == NULL)
     {
         return err;
     }
     const char * minor = td->GetMinorCommand();
     if (minor == NULL)
     {
         return GERR_SYN_MINOR;
     }
     err = GERR_SYN_UNNAMED_WIDGET; // widget missing?.

     // fish out the widget
     Widget wid = td->FindWidget( parent);

     if (wid)
     {
         err = GERR_SYN_INV_TYPE; // ok, might be wrong type of widget
         // locate the sheet in the base
         SheetTestObject * sto = sheet_base->GetSto(wid);
         // pass the command on to the sheet test object
         if (sto)
         {
             err = sto->DoSheet(td, value);
         }
     }
     return err;
 }
 


