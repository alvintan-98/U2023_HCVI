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


/*
 * Motif required Headers
 */
#include <X11/StringDefs.h>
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

extern Widget graphicsArea; // hack for 88916
extern GraphicsPage *GraphicsFrame;


SwPackageObject::SwPackageObject(XtAppContext app, const char * name, Widget top_widget )
: SwTestObject(app, name, top_widget)
{
  if (sheet_base == NULL)
    {
      sheet_base = new SheetBase();
    }

  pakGFXTO* pak1 = new pakGFXTO (this, graphicsArea, GraphicsFrame->get_head() ); // hand feed 
  sheet_base->Insert(pak1);                                  // the graphics handler. 88916
}

SwPackageObject::~SwPackageObject()
{
  if (sheet_base)
  {
    delete sheet_base;
    sheet_base = NULL;
  }
}
void SwPackageObject::InsertSheet(Widget sheetWidget, SpreadsheetInterface * sheetInterface)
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

GART_ERR_CODE SwPackageObject::DoSheet ( TestData *td, char **   value)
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
 





/// packageTool graphics handling 88916 7-27=05 VG


pakGFXTO::pakGFXTO(SwTestObject *swTest, Widget widget, node_list *xlist ) 
: SheetTestObject(swTest,widget), nodelist ( xlist )
{
}

GART_ERR_CODE pakGFXTO::DoSheet( TestData * td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_REQUEST;
  if (td)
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

GART_ERR_CODE pakGFXTO::getCellCoords( TestData * td,  char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    char buf[128];
    Bgo_sm *xbgo = NULL;
    node_list *target = NULL;
    int index_num = 0;
    const char *in0 = td->GetArg(0); // <PIN|GFX>
    const char *in1 = td->GetArg(1); // <item number>

    if (in1) 
    {
      sscanf(in1, "%d", &index_num );
    }
    
    target = GetContainer();
    if ( target == NULL )  // no context 
      {
	err = GERR_SYN_INV_ARG;
	return err;
      }

    if ( strcmp ( in0, PIN_STR) == 0 ) // look for a pin graphic
      {
	if ( index_num >= 0 && index_num < target->element_count() )
	  {
	    xbgo = (Bgo_sm*)target->get_element( index_num ); 
	  }
      }
    else if (strcmp ( in0, GFX_STR) == 0 )// look for a graphic
      {
	if ( index_num >= 0 && index_num < target->p0_num_bgos() )
	  {
	    xbgo = target->p0_get ( index_num ); 
	  }
      }
    
    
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


// GetGFXOData ( <subject>,<DATA|NUM>,  <PIN|GFX>, <item number>, <DATAELEMENT> )

GART_ERR_CODE pakGFXTO::getCellText( TestData * td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  const char *in0 = td->GetArg(0); // <DATA|NUM>
  const char *in1 = td->GetArg(1); // <PIN|GFX>
  const char *in2 = td->GetArg(2); // <item number>
  const char *in3 = td->GetArg(3); // <DATAELEMENT>
  Bgo_sm *xbgo = NULL;
  node_list *target = NULL;
  int index_num = 0;
  char results[128];
  char *buf = NULL;
  
  if (in2) 
    {
      sscanf(in2, "%d", &index_num );
    }
  
  target = GetContainer();
  if ( target == NULL )  // no context, bail
    {
      err = GERR_SYN_INV_ARG;
      return err;
    }
  
  // if in0 is NUM
  if ( strcmp ( in0, NUMBER_STR) == 0 ) // look for a pin graphic
    {
      if ( strcmp (in1,PIN_STR ) == 0 ) // want num of pins  
	{
	  sprintf ( results, "<item>%d</item>", target->element_count() );
 	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp (in1, GFX_STR ) == 0 ) // want num of gfx  
	{
	  sprintf ( results, "<item>%d</item>", target->p0_num_bgos() );
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else // error out
	{
	  err = GERR_SYN_INV_ARG;
	  return err;
	}
    }
  // else in0 is DATA
  else if ( strcmp ( in1, PIN_STR) == 0 ) // look for a pin graphic bgo
    {
      if ( index_num >= 0 && index_num < target->element_count() )
	{
	  xbgo = (Bgo_sm*)target->get_element( index_num ); 
	}
    }
  else if (strcmp ( in1, GFX_STR) == 0 )// look for a graphic bgo
    {
      if ( index_num >= 0 && index_num < target->p0_num_bgos() )
	{
	  xbgo = target->p0_get ( index_num ); 
	}
    }
  
  if ( xbgo ) 
    {
      if ( strcmp ( in3, TYPE_STR ) == 0 ) // what kind of thing is it?
	{ // ROUND, VROUND, SQUARE, VSQUARE, RECT, FRECT, CIRCLE, FCIRCLE, TEXT, STEXT 
	  switch ( xbgo->setType(BGO_QUERY) )
	    {
	    case BGO_DT_ROUND : sprintf ( results, "<item>ROUND</item>" ); break;  // check verttext?
	    case BGO_DT_SQUARE : sprintf ( results, "<item>SQUARE</item>" ); break;  // check verttext?
	    case BGO_generic_fcircle : sprintf ( results, "<item>FCIRCLE</item>" );  break;
	    case BGO_generic_circle : sprintf ( results, "<item>CIRCLE</item>" );  break;
	    case BGO_WRITE : sprintf ( results, "<item>TEXT</item>" );  break;// check stext?
	    case BGO_generic_rect : sprintf ( results, "<item>RECT</item>" );  break;
	    case BGO_generic_frect : sprintf ( results, "<item>FRECT</item>" );  break;
	    default : sprintf ( results, "<item>UNKNOWN</item>" ); break;
	    }
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp ( in3, COLORNUMBER_STR ) == 0 ) // color index
	{
	  sprintf ( results, "<item>%d</item>", xbgo->getIdentity(BGO_FG));
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp ( in3, UPPERTEXT_STR ) == 0 ) // upper text in pin
	{
	  dt_pin *xpin = (dt_pin *)xbgo;
	  int which = xpin->get_dtop();
	  char *text = xpin->pin_text( which );
	  if (text)
	    sprintf ( results, "<item>%s</item>", text );
	  else 
	    sprintf ( results, "<item>None</item>" );
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp ( in3, LOWERTEXT_STR ) == 0 ) // lower text in pin
	{
	  dt_pin *xpin = (dt_pin *)xbgo;
	  int which = xpin->get_dbot();
	  char *text = xpin->pin_text( which );
	  if (text)
	    sprintf ( results, "<item>%s</item>", text );
	  else 
	    sprintf ( results, "<item>None</item>" );
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp ( in3, PINNAME_STR ) == 0 ) // get known pinname for pin
	{
	  dt_pin *xpin = (dt_pin *)xbgo;
	  char *text = xpin->pin_text( 1 );
	  if (text)
	    sprintf ( results, "<item>%s</item>", text );
	  else 
	    sprintf ( results, "<item>None</item>" );
	  *value = SwTestObject::MakeSuccessString( results ); 
	  err = GERR_NO_ERROR;
	  return err;
	}
      else if ( strcmp ( in3, TEXT_STR ) == 0 ) // get text out of a BGO_WRITE
	{
	  if ( xbgo->setType(BGO_QUERY) == BGO_WRITE )
	    {
	      evui_write *bgo_write = ( evui_write *)xbgo;
	      char *text = bgo_write->getName(); 
	      if (text)
		sprintf ( results, "<item>%s</item>", text );
	      else 
		sprintf ( results, "<item>None</item>" );
	      *value = SwTestObject::MakeSuccessString( results ); 
	      err = GERR_NO_ERROR;
	      return err;
	    }
	}
      else err = GERR_SYN_INV_ARG;
    }
  else err = GERR_NOT_VISIBLE; 
  
  return err;
}



GART_ERR_CODE pakGFXTO::getEntryCell( TestData *, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  Bgo_sm *xbgo = NULL;
  char buf[1024];
  node_list *target = NULL;
  int nn = 0;
   
  target = GetContainer();
  if ( target == NULL )  // no context, bail
    {
      err = GERR_SYN_INV_ARG;
      return err;
    }
  
  xbgo = (Bgo_sm *)target->get_selected_object(); // gets first selected object in either list

  if ( xbgo ) // doh cant tell which list it cam from, search them.
    {  
       for ( nn=0; nn<target->element_count(); nn++ )
	{
	  if ( xbgo == (Bgo_sm*)target->get_element(nn) ) 
	    {
	      
	      sprintf(buf, "<item>PIN</item><item>%d</item>", nn );
	      *value = SwTestObject::MakeSuccessString( buf );
	      return GERR_NO_ERROR;
	    }
	}
       for ( nn=0; nn<target->p0_num_bgos(); nn++ )
	{
	  if ( xbgo == (Bgo_sm*)target->p0_get(nn) ) 
	    {
	      sprintf(buf, "<item>GFX</item><item>%d</item>", nn );
	      *value = SwTestObject::MakeSuccessString( buf );
	      return GERR_NO_ERROR;
	    }
	}
    }
  return GERR_NOT_FOUND; // failed
}


