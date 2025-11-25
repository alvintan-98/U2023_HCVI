////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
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

#include <LTXSheetTestObject.hxx>


GART_ERR_CODE LTXSheetTestObject::getEntryCell( TestData *, char ** value )
{
    char buf[128];
    GART_ERR_CODE err = GERR_EMPTY;
    if ( m_sheet )
    {
        int row = 0, col =0;
        if ( m_sheet->EntryCell(row, col) )
        {
            sprintf(buf, "<item>%d</item><item>%d</item>", row, col);
            *value = SwTestObject::MakeSuccessString(  buf  );
            err =   GERR_NO_ERROR;
        }
    }
    return (err);
}

GART_ERR_CODE LTXSheetTestObject::getCellCoords( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int row = -1, col =-1;
    const char *irow = td->GetArg(0);
    const char *icol = td->GetArg(1);

    // the spreadsheet in question is not managed, some operations will fail
    if ( m_sheet && !XtIsManaged (m_sheet->GetWidget()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( m_sheet && irow && icol )
    {
        sscanf(irow, "%d", &row);
        sscanf(icol, "%d", &col);

        // headings will be -1
        if ( row >= -1 && col >=-1 && row < m_sheet->NRows()
             && col < m_sheet->NCols() )
        {
            int left = 0, top =0, right =0, bottom = 0;
            if ( m_sheet->GetCellLocation(row, col, left,  top, right, bottom) )
            {
                char buf[128];
                sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                         left, top, right, bottom );
                *value = SwTestObject::MakeSuccessString(  buf  );
                err =   GERR_NO_ERROR;
            }
            else
            {
                err = GERR_NOT_VISIBLE;
            }
        }
    }
    return (err);
}

GART_ERR_CODE LTXSheetTestObject::getCellText( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int row = -1, col =-1;
    const char *irow = td->GetArg(0);
    const char *icol = td->GetArg(1);
    if ( m_sheet && irow && icol )
    {
        sscanf(irow, "%d", &row);
        sscanf(icol, "%d", &col);

        if ( row >= 0 && col >=0
             && row < m_sheet->NRows() && col < m_sheet->NCols() )
        {
            char * text = m_sheet->FetchCellText(row, col,False, False);
            if ( text )
            {
                int text_len = strlen(text);
                int buf_len = text_len * LARGEST_REPLACE;
                char * buf = new char[buf_len+ 50];
                memset(buf, 0, buf_len + 50);
                char * escaped_text = XMLEscape(text);
                if (escaped_text)
                {
                    sprintf(buf, "<item>%s</item>",  escaped_text);
                    delete [] escaped_text;
                }
                delete [] text;
                *value = SwTestObject::MakeSuccessString( buf);
                delete [] buf;
                err =   GERR_NO_ERROR;
            }
        }
    }
    return (err);
}

// retrieves LTX spreadsheet cell information
// request CellBackground  returns color string
// request CellForeground  returns color string
// request CellActivate    returns the location activate region (browser,combo,spin, etc)
// request CellType        returns TEXT,GRAPHICS,MIXED,TOGGLE_BUTTON,COMBO_BOX,SPIN_BOX
// request CellSensitive   return True,False

GART_ERR_CODE LTXSheetTestObject::getCellInfo( TestData *td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int row = -1, col =-1;
    const char *irow = td->GetArg(0);
    const char *icol = td->GetArg(1);
    const char *reqv = td->GetArg(2);

    // the spreadsheet in question is not managed, some operations will fail
    if ( m_sheet && !XtIsManaged (m_sheet->GetWidget()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( m_sheet && irow && icol && reqv )
    {
        SHStyleData cellstyle;
        char *buf = NULL;

        sscanf(irow, "%d", &row);
        sscanf(icol, "%d", &col);

        if ( row >= 0 && col >=0 && row < m_sheet->NRows() && col < m_sheet->NCols() )
        {
            m_sheet->GetCellStyleData(row, col, &cellstyle); // get the cell stuff

            if ( strcmp("CellBackground", reqv ) == 0 ) // request CellBackgroundColor
            {
                buf = new char[88];
                Display *dpy = XtDisplay ( m_sheet->GetWidget() );
                if ( dpy )
                {
                    XColor color = { 0, 0, 0, 0, '\0', '\0'};  
                    Colormap cmap = DefaultColormap(dpy, DefaultScreen(dpy));
                    color.pixel = cellstyle.background;  // the color index we need
                    color.flags = DoRed|DoGreen|DoBlue;
                    XQueryColor ( dpy, cmap, &color );
                    sprintf(buf, "<item>#%02X%02X%02X</item>",
                            color.red >> 8, color.green >> 8, color.blue >> 8 );
                }
                else strcpy ( buf, "<item>Default</item>" ); // 

                *value = SwTestObject::MakeSuccessString( buf );
                delete [] buf;
                err = GERR_NO_ERROR;
            }
            else if ( strcmp("CellForeground", reqv ) == 0 ) // request CellForegroundColor
            {
                buf = new char[88];
                Display *dpy = XtDisplay ( m_sheet->GetWidget() );
                if ( dpy )
                {
                    XColor color = { 0, 0, 0, 0, '\0', '\0'};  
                    Colormap cmap = DefaultColormap(dpy, DefaultScreen(dpy));
                    color.pixel = cellstyle.foreground;  // the color index we need
                    color.flags = DoRed|DoGreen|DoBlue;
                    XQueryColor ( dpy, cmap, &color );
                    sprintf(buf, "<item>#%02X%02X%02X</item>",
                            color.red >> 8, color.green >> 8, color.blue >> 8 );
                }
                else strcpy ( buf, "<item>Default</item>" ); // 

                *value = SwTestObject::MakeSuccessString( buf );
                delete [] buf;
                err = GERR_NO_ERROR;
            }
            else if ( strcmp("CellActivate", reqv ) == 0 )  // returns the location to click
            {
                int left = 0, top =0, right =0, bottom = 0;
                if ( m_sheet->GetCellLocation(row, col, left, top, right, bottom) )
                {
                    if ( cellstyle.displayMode == SH_COMBO_BOX_MODE  
                         || cellstyle.displayMode == SH_SPIN_BOX_MODE ) // combo box arrow button
                    {
                        buf = new char[128];
                        sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                                 right-16, top, right, bottom );
                        *value = SwTestObject::MakeSuccessString( buf );
                        delete [] buf;
                        err = GERR_NO_ERROR;
                    }
                    else if ( cellstyle.displayMode == SH_MIXED_MODE ) // mixed, for browsers, obj cells
                    {
                        // the mixed mode says where the text area is..
                        // int textLeft, textTop, textRight, textBottom;
                        // in an enVision browser, it looks at textRight-15 to textRight for the active area
                        buf = new char[128];

                        // MEM 04-04-2005 this wasn't working quite right between icons and tree
                        // folders so I hacked it a little. 
                        // where the graphic is drawn in the cell differs on what the graphic is used
                        // for. 
                        if (cellstyle.textLeft == 25)
                        {
                            // Simple icons tend to be drawn at cellstyle.textLeft == 25 and be left
                            // justified.
                            sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                                     left+2,
                                     top,
                                     cellstyle.textLeft,
                                     bottom );
                        }
                        else
                        {
                            // whereas the folder box will be right justified
                            sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                                 cellstyle.textLeft-12 > 0 ? cellstyle.textLeft-12 : 1, 
                                 top,
                                 cellstyle.textLeft,
                                 bottom );
                        }
                        *value = SwTestObject::MakeSuccessString( buf );
                        delete [] buf;
                        err = GERR_NO_ERROR;
                    }
                    else // other type cells, the whole area is activatable?
                    {
                        buf = new char[128];
                        sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                                 left, top, right, bottom );
                        *value = SwTestObject::MakeSuccessString( buf );
                        delete [] buf;
                        err = GERR_NO_ERROR;
                    }
                }
                else
                {
                    err = GERR_NOT_VISIBLE;
                }
            }
            else if ( strcmp("CellType", reqv ) == 0 )  ////// get the cells spreadsheet style
            {
                buf = new char[strlen("TOGGLE_BUTTON") + 50];

                if ( cellstyle.displayMode == SH_TEXT_MODE )
                    strcpy(buf, "<item>TEXT</item>" );
                else if ( cellstyle.displayMode == SH_GRAPHICS_MODE )
                    strcpy(buf, "<item>GRAPHICS</item>");
                else if ( cellstyle.displayMode == SH_MIXED_MODE )
                    strcpy(buf, "<item>MIXED</item>");
                else if ( cellstyle.displayMode == SH_TOGGLE_BUTTON_MODE )
                    strcpy(buf, "<item>TOGGLE_BUTTON</item>");
                else if ( cellstyle.displayMode == SH_COMBO_BOX_MODE )
                    strcpy(buf, "<item>COMBO_BOX</item>");
                else if ( cellstyle.displayMode == SH_SPIN_BOX_MODE )
                    strcpy(buf, "<item>SPIN_BOX</item>");
                else
                    strcpy(buf, "<item>UNKNOWN</item>" );
                *value = SwTestObject::MakeSuccessString( buf );
                delete [] buf;
                err = GERR_NO_ERROR;
            }
            else if ( strcmp("CellSensitive", reqv ) == 0 )
            {
                buf = new char[66];
                sprintf(buf, "<item>%s</item>", 
                        cellstyle.baseStyle == SH_STY_READ_ONLY ? "False" : "True" );
                *value = SwTestObject::MakeSuccessString( buf );
                delete [] buf;
                err = GERR_NO_ERROR;
            }
            else if (strcmp("CellFlags", reqv) == 0 )
            {
                buf = new char[66];
                sprintf(buf, "<item>%04X</item>", cellstyle.flags );
                *value = SwTestObject::MakeSuccessString( buf );
                delete [] buf;
                err = GERR_NO_ERROR;
            }
            else err = GERR_SYN_INV_ARG;
        }
    }
    return (err);
}

GART_ERR_CODE LTXSheetTestObject::DoSheet( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;
    if ( td )
    {
        err = GERR_SYN_MINOR;
        const char * minor = td->GetMinorCommand();
        if ( minor )
        {
            if ( strcmp("EntryCell", minor) == 0 )
            {
                err = getEntryCell( td, value );
            }
            else if ( strcmp("CellCoords", minor) == 0 )
            {
                err = getCellCoords( td, value );
            }
            else if ( strcmp("CellText", minor) == 0 )
            {
                err = getCellText( td, value );
            }
            else if ( strcmp("CellInfo", minor) == 0 )
            {
                err = getCellInfo( td, value );
            }
            else
            {
                err = GERR_NOT_SUPPORTED;
            }
        }
    }
    return (err);
}

LTXSheetTestObject::LTXSheetTestObject( SwTestObject *swTest, Widget sheetWidget,
                                        SpreadsheetInterface* sheet )
: SheetTestObject( swTest,  sheetWidget) 
{
    m_sheet = sheet;
}

