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

#include <LTXTabTestObject.hxx>


// get selected tab number
GART_ERR_CODE LTXTabTestObject::getSelectedTab(TestData * , char ** value)
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby )
    {
        int num = _tabby->selected_tab();
        char buf[128];
        sprintf( buf, "<item>%d</item>",num );
        *value = SwTestObject::MakeSuccessString(  buf  );
        err =   GERR_NO_ERROR;
    }
    return (err);
}

// get the number of tabs
GART_ERR_CODE LTXTabTestObject::numTabs(TestData * , char ** value)
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby )
    {
        int num = _tabby->num_tabs();
        char buf[128];
        sprintf( buf, "<item>%d</item>",num );
        *value = SwTestObject::MakeSuccessString(  buf  );
        err =   GERR_NO_ERROR;
    }
    return (err);
}

// given tab number, get tab string
GART_ERR_CODE LTXTabTestObject::getTabText( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int tab = -1;
    const char *itab = td->GetArg(0);

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby && itab )
    {
        sscanf(itab, "%d", &tab);

        if ( tab >= 0 && tab < _tabby->num_tabs())
        {
            const char * raw = _tabby->get_tab_name(tab);

            // new's a char[]
            char * escaped = XMLEscape(raw);

            // create the return string buffer
            int length = ((strlen(ITEM_TAG) + 3) * 2) + (escaped?strlen(escaped)+2:2); 
            char * buffer = new char[length];
            sprintf(buffer, "<%s>%s</%s>", ITEM_TAG, escaped?escaped:"", ITEM_TAG);
            if (escaped)
            {
                delete [] escaped;
                escaped = NULL;
            }

            *value = SwTestObject::MakeSuccessString( buffer );
            delete [] buffer;
            buffer = NULL;
            err = GERR_NO_ERROR;
        }
    }
    return (err);
}

// given tab number, get tab location
GART_ERR_CODE LTXTabTestObject::getTabCoords( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int tab = -1;
    const char *itab = td->GetArg(0);

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby && itab )
    {
        sscanf(itab, "%d", &tab);

        if ( tab >= 0 && tab < _tabby->num_tabs())
        {
            int left = 0, top =0, right =0, bottom = 0;
            if ( _tabby->get_tab_coords(tab, left,  top, right, bottom) )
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

// given tab string, get tab number
GART_ERR_CODE LTXTabTestObject::getTabNumber( TestData * td, char ** value)
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int tab = -1;
    const char *tabString = td->GetArg(0);

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby && tabString )
    {
        err = GERR_NOT_FOUND; // if we don't find the string, then it ain't found

        int num = _tabby->num_tabs();
        for(int ii = 0; ii < num; ii++)
        {
            const char * tstr = _tabby->get_tab_name(ii);
            if(tstr)
            {
                if(strcmp(tstr, tabString) == 0)
                {
                    char buf[128];
                    sprintf( buf, "<item>%d</item>",ii );
                    *value = SwTestObject::MakeSuccessString(  buf  );
                    err =   GERR_NO_ERROR;
                    break;
                }
            }
        }
    }
    return (err);
}

// get location of close box
GART_ERR_CODE LTXTabTestObject::getCloseCoords(TestData * , char ** value)
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) && _tabby->get_close_service() )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby &&  _tabby->get_tabs())
    {
        int left = 0, top =0, right =0, bottom = 0;
        Dimension width = 0, height = 0;
        Widget tabArea = _tabby->get_tabs();
        XtVaGetValues(tabArea, XmNwidth, &width, XmNheight, &height, XmNx, &left, XmNy, &top, NULL );

        left += (int)width - 18;
        right = (int)width;
        bottom = top + (int)height;
        char buf[128];
        sprintf( buf, "<item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                 left, top, right, bottom );
        *value = SwTestObject::MakeSuccessString(  buf  );
        err =   GERR_NO_ERROR;
    }
    return (err);
}

// given tab number, is tab sensitive
GART_ERR_CODE LTXTabTestObject::isSensitive( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    int tab = -1;
    const char *itab = td->GetArg(0);

    // the spreadsheet in question is not managed, some operations will fail
    if ( _tabby && !XtIsManaged (_tabby->get_manager()) )
    {
        err = GERR_NOT_VISIBLE;
    }
    else if ( _tabby && itab )
    {
        sscanf(itab, "%d", &tab);
        err =   GERR_NOT_FOUND;

        if ( tab >= 0 && tab < _tabby->num_tabs())
        {
            char buf[128];
            sprintf( buf, "<item>%d</item>",_tabby->get_sensitive(tab) );
            *value = SwTestObject::MakeSuccessString(  buf  );
            err =   GERR_NO_ERROR;
        }
    }
    return (err);
}

GART_ERR_CODE LTXTabTestObject::DoTab( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;
    if ( td )
    {
        err = GERR_SYN_MINOR;
        const char * minor = td->GetMinorCommand();
        if ( minor )
        {
            if ( strcmp("SelectedTab", minor) == 0 )
            {
                 err = getSelectedTab( td, value );
            }
            else if ( strcmp("NumTabs", minor) == 0 )
            {
                  err = numTabs( td, value );
            }
            else if ( strcmp("TabText", minor) == 0 )
             {
                 err = getTabText( td, value );
             }
            else if ( strcmp("TabCoords", minor) == 0 )
            {
                err = getTabCoords( td, value );
            }
            // get location of close box
            else if ( strcmp("CloseCoords", minor) == 0 )
            {
                err = getCloseCoords( td, value );
            }
            // given tab string, get tab number
            else if ( strcmp("TabNumber", minor) == 0 )
            {
                 err = getTabNumber( td, value );
            }
            // given tab number, is tab sensitive
            else if ( strcmp("TabSensitive", minor) == 0 )
            {
                  err = isSensitive( td, value );
            }
            else
            {
                err = GERR_NOT_SUPPORTED;
            }
        }
    }
    return (err);
}


LTXTabTestObject::LTXTabTestObject( SwTestObject *swTest, evm_tab_manager * tabby )
: TabTestObject( swTest), _tabby(tabby) 
{
}

