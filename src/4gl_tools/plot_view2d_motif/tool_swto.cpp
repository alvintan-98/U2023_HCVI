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
 * Headers for classes used in this program
 */

#ifndef SWTO_HXX
#endif
#include "plot_frame.hxx"

extern legend_sheet *legend_viewer;
extern sheet_plot *sheet_viewer;

SwPlotvObject::SwPlotvObject(XtAppContext app, const char * name, Widget top_widget)
  : SwTestObject (app, name, top_widget) 
{
    if (sheet_base == NULL) 
    {
        sheet_base = new SheetBase();
    }
    // add each ss widget into the sheet base
    // along with the drawing area it lives in.
    LTXSheetTestObject * sto = new LTXSheetTestObject( this,  spreadSheetArea, sheet_viewer);
    sheet_base->Insert(sto);

    sto = new LTXSheetTestObject( this,  legendArea, legend_viewer);
    sheet_base->Insert(sto);

}

SwPlotvObject::~SwPlotvObject()
{
    if (sheet_base)
    {
        delete sheet_base;
        sheet_base = NULL;
    }
}

// this function is called with major "sheet"
GART_ERR_CODE SwPlotvObject::DoSheet( TestData * td, char ** value )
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
 
