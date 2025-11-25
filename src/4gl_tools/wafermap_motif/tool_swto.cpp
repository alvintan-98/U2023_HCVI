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
#include <tool_swto.hxx>
#include "include/LTXSheetTestObject.hxx"
#endif

//extern waferView *main_list; 


/////  graphics insrumentation
/// Notes :
///    The wafer graphics area is read-only, so trying to access the entry
//          cell will return GERR_NOT_SUPPORTED
//     The die in the wafer are only at certain coordinates. If you pick
//          a coord, and there is no die there it will return 
//          GERR_NOT_VISIBLE, whereas a real die will return the 
//          requested data.
//

waferGFXTO::waferGFXTO(SwTestObject *swTest, Widget widget, waferView *xlist ) 
: SheetTestObject(swTest,widget), waferx ( xlist )
{
}

GART_ERR_CODE waferGFXTO::DoSheet( TestData * td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_REQUEST;
  if (td)
    {
      err = GERR_SYN_MINOR;
      const char * minor = td->GetMinorCommand();
      if (minor)
        {
	  // wafer graphics are read-only
            if ( strcmp("EntryCell", minor) == 0 )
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
  return err;
}

GART_ERR_CODE waferGFXTO::getEntryCell( TestData *, char **  )
{
  GART_ERR_CODE err = GERR_NOT_SUPPORTED;
  return err; 
}

GART_ERR_CODE waferGFXTO::getCellCoords( TestData * td,  char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  char buf[128];
  waferView *target = NULL;
  wafer_bgo* xbgo = NULL;
  int x_coord = 0, y_coord = 0;
  const char *in0 = td->GetArg(0); // wafer die x_coord
  const char *in1 = td->GetArg(1); // wafer dir y_coord
  
  target = GetContainer();
  if ( target == NULL )  // no context 
    {
      err = GERR_SYN_INV_ARG;
      return err;
    }
  if (in0) 
    {
      sscanf(in0, "%d", &x_coord );
    }
  if (in1) 
    {
      sscanf(in1, "%d", &y_coord );
    }

  xbgo = target->get_die( x_coord, y_coord );
  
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
  
  return err;
}

GART_ERR_CODE waferGFXTO::getCellText( TestData * td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  const char *in0 = td->GetArg(0); 
  const char *in1 = td->GetArg(1); 
  char results[128];
  waferView *target = NULL;
  wafer_bgo* xbgo = NULL;
  int x_coord = 0, y_coord = 0;

  target = GetContainer();
  if ( target == NULL )  // no context, bail
    {
      err = GERR_SYN_INV_ARG;
      return err;
    }
  
  if (in0) 
    {
      sscanf(in0, "%d", &x_coord );
    }
  if (in1) 
    {
      sscanf(in1, "%d", &y_coord );
    }
  
  xbgo = target->get_die( x_coord, y_coord );
  
  if ( xbgo ) 
    {
      char *text = xbgo->getName();
      if (text)
	sprintf ( results, "<item>%s</item>", text );
      else 
	sprintf ( results, "<item>None</item>" );
      *value = SwTestObject::MakeSuccessString( results ); 
      err = GERR_NO_ERROR;
      return err;
    }
  else err = GERR_NOT_VISIBLE; 
  
  return err;
}

// retrieves LTX spreadsheet cell information
// request CellBackground  returns color string index
// request CellActivate    returns GERR_NOT_VISIBLE 
// request CellType        returns GRAPHICS 
// request CellSensitive   return True 

GART_ERR_CODE waferGFXTO::getCellInfo( TestData *td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  const char *in0 = td->GetArg(0); 
  const char *in1 = td->GetArg(1); 
  const char *reqv = td->GetArg(2);
  waferView *target = NULL;
  wafer_bgo* xbgo = NULL;
  int x_coord = 0, y_coord = 0;
  char *buf = NULL;
  
  target = GetContainer();
  if ( target == NULL )  // no context, bail
    {
       err = GERR_SYN_INV_ARG;
      return err;
    }
  
  if (in0) 
    {
      sscanf(in0, "%d", &x_coord );
    }
  if (in1) 
    {
      sscanf(in1, "%d", &y_coord );
    }
  
  xbgo = target->get_die( x_coord, y_coord );

  if ( xbgo && reqv ) 
    {
      if ( strcmp("CellBackground", reqv ) == 0 ) // request CellBackgroundColor
	{
	  buf = new char[88];
	  Gcm *local_gcm = xbgo->getGcm();
	  if ( local_gcm )
	    {
	      Display *dpy = local_gcm->get_display();
	      if ( dpy )
		{
		  XColor color = { 0, 0, 0, 0, '\0', '\0'};  
		  Colormap cmap = DefaultColormap(dpy, DefaultScreen(dpy));
		  color.pixel = local_gcm->get_color( xbgo->getIdentity(BGO_FG) ); 
		  color.flags = DoRed|DoGreen|DoBlue;
		  XQueryColor ( dpy, cmap, &color );
		  sprintf(buf, "<item>#%02X%02X%02X</item>",
			  color.red >> 8, color.green >> 8, color.blue >> 8 );
		}
	      else strcpy ( buf, "<item>Default</item>" );  
	    }
	  else strcpy ( buf, "<item>Default</item>" );  
	  *value = SwTestObject::MakeSuccessString( buf );
	  delete [] buf;
	  err = GERR_NO_ERROR;
	}
      else if ( strcmp("CellActivate", reqv ) == 0 )  // returns the location to click
	{
	  err = GERR_NOT_VISIBLE;
	}
      else if ( strcmp("CellType", reqv ) == 0 )  ////// get the cells spreadsheet style
	{
	  buf = new char [50];
	  strcpy(buf, "<item>GRAPHICS</item>");
	  *value = SwTestObject::MakeSuccessString( buf );
	  delete [] buf;
	  err = GERR_NO_ERROR;
	}
      else if ( strcmp("CellSensitive", reqv ) == 0 )
	{
	  buf = new char[66];
	  strcpy(buf, "<item>True</item>");
	  *value = SwTestObject::MakeSuccessString( buf );
	  delete [] buf;
	  err = GERR_NO_ERROR;
	}
      else if (strcmp("CellFlags", reqv) == 0 )
	{
	  err = GERR_NOT_VISIBLE;
	}
      else err = GERR_SYN_INV_ARG;
    }
  else err = GERR_NOT_VISIBLE; 
  
  return err;
}

///// end graphics insrumentation
 
SwWaferObject::SwWaferObject(XtAppContext app, const char * name, Widget top_widget)
  : SwTestObject (app, name, top_widget) 
{
}

void SwWaferObject::InsertSheet(Widget sheetWidget, SpreadsheetInterface *sheetInterface)
{
  // now add the sheet interface to the swto base
  if (sheet_base == NULL)
    {
      sheet_base = new SheetBase();
    }
  // create a sheet test object
  LTXSheetTestObject *lto = new LTXSheetTestObject( this, sheetWidget, sheetInterface );
  sheet_base->Insert(lto);
}

void SwWaferObject::InsertGfxo( Widget widget, waferView *list ) 
{
  if (sheet_base == NULL) 
    {
      sheet_base = new SheetBase();
    }
  waferGFXTO * mfto1 = new waferGFXTO(this, widget, list );
  sheet_base->Insert(mfto1);
}

SwWaferObject::~SwWaferObject()
{
    if (sheet_base)
    {
        delete sheet_base;
        sheet_base = NULL;
    }
}

// this function is called with major "sheet"
GART_ERR_CODE SwWaferObject::DoSheet( TestData * td, char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;

    if (sheet_base && td)
    {
        Widget wid = td->FindWidget( parent );

        SheetTestObject* mfSto = NULL;
        err = GERR_SYN_UNNAMED_WIDGET;
        if (wid)
        {
            mfSto = sheet_base->GetSto(wid);
            err = GERR_SYN_INV_TYPE;
        }

        if (mfSto)
        {
            err = mfSto->DoSheet( td, value );
        }
    }
    return err;
}




