/////////////////////////////////////////////////////////////////////////////////////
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
#include "bfWindow.hxx"
#include <LTXSheetTestObject.hxx>
#include "tool_frames.hxx"

extern bfWindow *graphicsObj;
EVO_SubFlow* get_selected_subflow();
extern CalObjectDlog * calSelectionDialog;
extern MajorIdDlog *majorIdDlog;


flow3GFXTO::flow3GFXTO ( SwTestObject *swTest, Widget widget )
: SheetTestObject(swTest,widget)
{
}

bfNode *get_known_flownode (); // caching mechanism 6-9-95 VG


bfNode *lookup_state ( int state )
{
  if ( flow_holder )
    {
      SharedMemory::lock shmLock;     // get semaphore
      EVO_SubFlow *subflow = get_selected_subflow();
      if ( subflow )   // build the "tree" !
	{
	  baseCanvasIterator iter(graphicsObj->canvas().get());
	  iter.setType(baseGraphic::NodeType);

	  bfNode *node = NULL;
	  while( node = (bfNode *)iter())
	    {
	      if ( node->index() == state ) return node;
	    }
	}
    }
  return NULL;
}

bfNode *lookup_testid ( const char *str )
{
  if ( flow_holder )
    {
      SharedMemory::lock shmLock;     // get semaphore
      EVO_SubFlow *subflow = get_selected_subflow();
      if ( subflow )   // build the "tree" !
	{
	  baseCanvasIterator iter(graphicsObj->canvas().get());
	  iter.setType(baseGraphic::NodeType);
	  const Expr *expr = NULL;
	  const char *estr = NULL;
	  bfNode *node = NULL;
	  while( node = (bfNode *)iter())
	    {
	      if ( node->flownode() )
		{
		  expr = node->flownode()->GetTestIDExpr();
		  if ( expr )
		    {
		      estr = expr->GetString();
		      if ( estr && str )
			if ( strcmp (str, estr)==0 ) return node;
		    }
		}
	    }
	}
    }
  return NULL;
}


GART_ERR_CODE flow3GFXTO::getEntryCell( TestData *, char ** value )
{
  char buf[128];

  bfNode *myfn = get_known_flownode();
  if ( myfn )
    { // just ask the bgo
      EVO_FlowNode *fn = NULL;
      fn = myfn->flownode();
      if ( fn )
	{
	  SharedMemory::lock shmLock;
	  int fnstate = fn->GetState();  // returns the state and internal identifing mechanism
	  const char *tidv = NULL;
	  const Expr *expr = fn->GetTestIDExpr(); // returns testid expression string
	  if ( expr )                                     // or NONE
	      tidv = expr->GetString();
	  sprintf(buf, "<item>%d</item><item>%s</item>",
		  fnstate, tidv?tidv: "NONE" );
	  *value = SwTestObject::MakeSuccessString( buf );
	  return GERR_NO_ERROR;
	}
    }
  return GERR_NOT_FOUND; // failed
}

GART_ERR_CODE flow3GFXTO::getCellCoords( TestData * td,  char ** value )
{
    GART_ERR_CODE err = GERR_SYN_INV_ARG;
    char buf[128];

    const char *in0 = td->GetArg(0); // the idenfifier of the flow object
    const char *in1 = td->GetArg(1); // what type of identifier it is ( state,testid )
    int fnstate = -1;
    int is_state = False;
    bfNode *bfnode = NULL;

    if (in0 && in1)
      {
	if ( strcasecmp ( in1, "State" ) == 0 ) is_state = True; // arg1 is a state number
	else if ( strcasecmp ( in1, "TestID" ) == 0 ) is_state = False; // then arg1 is a testid string
	else is_state = False; // unknown, guess that arg1 is a testid string

	if ( is_state ) // convert if state
	  {
	    sscanf(in0, "%d", &fnstate );
	    if ( fnstate >= 0 )
	      bfnode = lookup_state ( fnstate );
	  }
	else
	  {
	    bfnode = lookup_testid ( in0 );
	  }
	err = GERR_NO_ERROR;
      }
    else err = GERR_SYN_INV_ARG;


    //need bfnode to get dimensions
    // bfNode -> baseGraphicBounds &bbox() { return _bbox; }
    // baseGraphicBounds
    // const basePoint& minXY() const { return minXY_; }
    // const basePoint& maxXY() const { return maxXY_; }
    // basePoint
    //  int x() const { return x_; }
    //  int y() const { return y_; }

    if ( bfnode )
      {
	int left = 0, top = 0, right = 0,bottom = 0;
	left = bfnode->bbox().minXY().x();
	top = bfnode->bbox().minXY().y();
	right = bfnode->bbox().maxXY().x();
	bottom = bfnode->bbox().maxXY().y();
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

GART_ERR_CODE flow3GFXTO::getCellText( TestData * td, char ** value )
{
  GART_ERR_CODE err = GERR_SYN_INV_ARG;
  const char *in0 = td->GetArg(0);
  const char *in1 = td->GetArg(1);
  const char *in2 = td->GetArg(2);
  int fnstate = -1;
  int is_state = False;
  bfNode *bfnode = NULL;

  if (in0 && in1)
    {
      if ( strcasecmp ( in1, "State" ) == 0 ) is_state = True; // arg1 is a state number
      else if ( strcasecmp ( in1, "TestID" ) == 0 ) is_state = False; // then arg1 is a testid string
      else is_state = False; // unknown, guess that arg1 is a testid string

      if ( is_state ) // convert if state
	{
	  sscanf(in0, "%d", &fnstate );
	  if ( fnstate >= 0 )
	    bfnode = lookup_state ( fnstate );
	}
      else
	{
	  bfnode = lookup_testid ( in0 );
	}
      err = GERR_NO_ERROR;
    }
  else err = GERR_SYN_INV_ARG;


  if (in2 && *in2)
    {
      char * buf = NULL;
      const char * text = NULL;
      if (strcasecmp(in2, "Default") == 0)
	{
	  if (bfnode && bfnode->flownode())
	    {
              SharedMemory::lock shmLock;
	      text = bfnode->flownode()->GetExecuteObjName();
	      if (text)
		{
		   buf = new char[strlen(EV_NS(text)) + 50];
		   sprintf( buf, "<item>%s</item>", text ? text : "" );
		   *value = SwTestObject::MakeSuccessString( buf );
		   err = GERR_NO_ERROR;
		} else err = GERR_SYN_INV_ARG;
	    } else err = GERR_SYN_INV_ARG;
	}
      else
	{
	  err = GERR_SYN_INV_ARG;
	}
      if (buf) delete [] buf;
    }
  else err = GERR_SYN_INV_ARG;
  return err;
}


GART_ERR_CODE flow3GFXTO::DoSheet( TestData * td, char ** value )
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






SwFlowObject::SwFlowObject(XtAppContext app, const char * name, Widget top_widget)
  : SwTestObject (app, name, top_widget)
{
    if (sheet_base == NULL)
    {
        sheet_base = new SheetBase();
    }
    // add each mf widget into the sheet base
    // along with the drawing area it lives in.
    // *please note that mf is short for matrix_frame.
    /*flow1MFTO * mfto1 = new flow1MFTO(this, sheetDrawingArea, sheet_frame  );
    sheet_base->Insert(mfto1);
    flow2MFTO * mfto2 = new flow2MFTO(this, nodeCatArea, cat_sheet );
    sheet_base->Insert(mfto2);*/

    // this is for the graphics area 3-18-05 VG
    flow3GFXTO * to3 = new flow3GFXTO(this, graphicsDrawingArea );
    sheet_base->Insert(to3);


    // create a sheet test object
    if (calSelectionDialog)
    {
        EditorSheet* selectionSheet = calSelectionDialog->GetSelectionSheet();
        if (selectionSheet)
        {
            LTXSheetTestObject * lto1 = new LTXSheetTestObject( this,  selectionSheet->GetWidget(), selectionSheet);
            sheet_base->Insert(lto1);
        }

    }
}


SwFlowObject::~SwFlowObject()
{
    if (sheet_base)
    {
        delete sheet_base;
        sheet_base = NULL;
    }
}

// this function is called with major "sheet"
GART_ERR_CODE SwFlowObject::DoSheet( TestData * td, char ** value )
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



