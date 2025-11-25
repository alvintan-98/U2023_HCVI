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

#ifndef SWTO_HXX
#include <tool_swto.hxx>
#endif


GART_ERR_CODE HWMFTO::getEntryCell( TestData *, char ** value )
{
    char buf[128];

    bgo_frame *sbgo = mframe->getSelectedBgo(); 
    if (sbgo) 
    { // just ask the bgo
        sprintf(buf, "<item>%d</item><item>%d</item>",
                sbgo->getAppRow(), sbgo->getAppCol());
    }
    else 
    {
        // get it from the sheet itself
        sprintf( buf, "<item>%d</item><item>%d</item>",
                 mframe->getSelectRow(), mframe->getSelectCol() );
    }
    *value = SwTestObject::MakeSuccessString( buf );
    return GERR_NO_ERROR;
}

GART_ERR_CODE HWMFTO::getCellCoords( TestData * td,  char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    char buf[128];

    int row = 0;
    int col = 0;
    const char *in0 = td->GetArg(0);
    const char *in1 = td->GetArg(1);

    if (in0 && in1) 
    {
      sscanf(in0, "%d", &row);
      sscanf(in1, "%d", &col);
    }
    if (row >= -1 && col >= -1 ) 
    {
        // look thru cache to see if cell is on screen ...
        bgo_frame* cbgo = NULL, *xbgo = NULL;
        int arow = -1 , acol = 0, count = 0;
        for ( count=0; count<mframe->numCacheBgos(); count++ )
        {
            cbgo = mframe->getCacheBgo(count);
            if (cbgo)
            {
                if ( cbgo->getAppRow() == row 
                     && cbgo->getAppCol() == col
                     && cbgo->getSafe() == True )
                {
                    xbgo = cbgo;
                }
            }
        }

        // convert the arguments to row & col
        int left = 0, top = 0, right = 0,bottom = 0;
        if (xbgo)
        {
            left = xbgo->xPos();
            top = xbgo->yPos();
            right = xbgo->xPos() + xbgo->xExt();
            bottom = xbgo->yPos() + xbgo->yExt();  // get bgo global coordinates
    
            sprintf( buf, 
                     "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>", 
                     left, top, right, bottom );
            *value = SwTestObject::MakeSuccessString( buf );
            err = GERR_NO_ERROR;
        }
        else 
        {
            err = GERR_NOT_VISIBLE;
        }
    }
    return err;
}

GART_ERR_CODE HWMFTO::getCellText( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int row = -1;
    int col = -1;
    const char *in0 = td->GetArg(0);
    const char *in1 = td->GetArg(1);
    const char *in2 = td->GetArg(2);

    hwt2_frame *frame1 = ( hwt2_frame*)mframe;

    enum ev_ExprDisplayMode view = ev_ShowExpr;
    if ( frame1 )
	view = (ev_ExprDisplayMode)frame1->getExprDisplay();

    if (in0 && in1) {
      sscanf(in0, "%d", &row);
      sscanf(in1, "%d", &col);
      err = GERR_NO_ERROR;
    } else err = GERR_SYN_INV_ARG; 

    if (in2 && *in2) {
        if (strcmp(in2, "value") == 0){
            view = ev_ShowValue;
        }
        else if (strcmp(in2, "expression") == 0) {
            view = ev_ShowExpr;
        }
       else if(strcmp(in2, "multivalue") == 0) {
            view = ev_ShowMultiValue;
        } 
       else if(strcmp(in2, "multivrange") == 0) {
            view = ev_ShowMultiRange;
        } 
       else {
           err = GERR_SYN_INV_ARG;
       }
    }
    if ( err != GERR_SYN_INV_ARG
         && row >= -1
         && col >= -1 
         && row < mframe->getAppRows() 
         && col < mframe->getAppCols() ) 
    {
        
        err = GERR_SYN_INV_ARG;
        // note, will have to cast to native matrix_frame type to get to string methods
        if ( frame1 )
        {
	    char * buf = NULL;
            const char * text = frame1->get_text ( row, col, view, frame1->get_site_number() ); // eeek 
            buf = new char[strlen(EV_NS(text)) + 50];
            sprintf( buf, "<item>%s</item>", text ? text : "" );
            *value = SwTestObject::MakeSuccessString( buf ); 
            delete [] buf;
            err = GERR_NO_ERROR;
        }
    } 
    else err = GERR_SYN_INV_ARG;
    return err;
}


GART_ERR_CODE HWMFTO::DoSheet( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;
    if (td && mframe)
    {
        err = GERR_SYN_MINOR;
        const char * minor = td->GetMinorCommand();
        if (minor)
        {
            if( strcmp("EntryCell", minor) == 0)
            {
                err = getEntryCell( td, value );
            }
            else if (strcmp("CellCoords", minor) == 0) 
            {
                err = getCellCoords( td, value );
            }
            else if (strcmp("CellText", minor) == 0) 
            {
                err = getCellText( td, value );
            }
            else 
            {
                err = GERR_NOT_SUPPORTED;
            }
        }
    }
    return err;
}


HWMFTO::HWMFTO( SwTestObject * swTest, Widget widget, matrix_frame* mf )
: SheetTestObject(swTest,widget) 
{ 
    mframe = mf;
}

SwHWObject::SwHWObject(XtAppContext app, const char * name, Widget top_widget)
  : SwTestObject (app, name, top_widget) 
{
    if (sheet_base == NULL) 
    {
        sheet_base = new SheetBase();
    }
    // add each mf widget into the sheet base
    // along with the drawing area it lives in.
    // *please note that mf is short for matrix_frame.
    HWMFTO * mfto = new HWMFTO(this, displayArea, hw_matrix  );
    sheet_base->Insert(mfto);
}

SwHWObject::~SwHWObject()
{
    if (sheet_base)
    {
        delete sheet_base;
        sheet_base = NULL;
    }
}

// this function is called with major "sheet"
GART_ERR_CODE SwHWObject::DoSheet( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;

    if (sheet_base && td)
    {
        Widget wid = td->FindWidget( parent );
        HWMFTO* mfSto = NULL;
        err = GERR_SYN_UNNAMED_WIDGET;
        if (wid)
        {
            mfSto = (HWMFTO*)sheet_base->GetSto(wid);
            err = GERR_SYN_INV_TYPE;
        }

        if (mfSto)
        {
            err = mfSto->DoSheet( td, value );
        }
    }
    return err;
}



