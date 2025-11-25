//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeFrameMenus.cpp
// Created: Mar 2, 2007
// Description:
// menubar initialization for the ide  
 
#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#ifndef __stc_h__
#include <wx/stc/stc.h>
#endif

#ifndef _MP_MATHPLOT_H_
#include "mathplot.h"
#endif

#ifndef IDEHTMLEDITOR_H
#include "IdeHtmlEditor.h"
#endif

#ifndef IDESTCEDITOR_H
#include "IdeStcEditor.h"
#endif


void IdeFrame::OnContextMenu(wxContextMenuEvent &event )
{
//  wxLogMessage( wxT("IdeFrame::OnContextMenu() from %s (%s) "),
//		((wxWindow*)event.GetEventObject())->GetName().c_str(),
//    		((wxWindow*)event.GetEventObject())->GetClassInfo()->GetClassName() );

  wxPoint point, inpoint = event.GetPosition();
  if (inpoint.x == -1 && inpoint.y == -1)  // If from keyboard
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    } 
  else 
    {
       point = ScreenToClient(inpoint);
    }

  wxMenu menu;
  
  if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxStyledTextCtrl )))
    {
#ifdef MOVED_TO_STC_CONTROL
      StcWindow *mystc = (StcWindow*)((wxWindow*)event.GetEventObject());
      int marge = mystc->GetMarginWidth(0) + mystc->GetMarginWidth(1); 

      fprintf ( stderr, "IdeFrame::OnContextMenu(STC) inpt=%d,%d, pt=%d,%d, marginleft=%d, marge=%d\n",
		inpoint.x, inpoint.y, point.x, point.y, mystc->GetMarginLeft(), marge );	

      // FYI GetMarginLeft() == 1, whats up with that?
       if ( point.x <  marge ) // its the margin ...
	{
	  menu.Append( IDE_POPUP_STC_MARGIN1, _T( "New Breakpoint" ) );
	  menu.Append(IDE_POPUP_STC_MARGIN2, _T( "Delete Breakpoint" ) );
      menu.Append(IDE_POPUP_STC_MARGIN7, _T( "Delete All" ) );
	  menu.Append(IDE_POPUP_STC_MARGIN3, _T( "Enable" ) );
	  menu.Append(IDE_POPUP_STC_MARGIN4, _T( "Enable All" ) );
	  menu.Append(IDE_POPUP_STC_MARGIN5,_T( "Disable" ) );
	  menu.Append(IDE_POPUP_STC_MARGIN6,_T( "Disable All" ) );
	  
	  int isdebug = true; //mystc->isDebugging();
	  menu.Enable(IDE_POPUP_STC_MARGIN1, isdebug );
	  menu.Enable(IDE_POPUP_STC_MARGIN2, isdebug );
      menu.Enable(IDE_POPUP_STC_MARGIN7, isdebug );
	  menu.Enable(IDE_POPUP_STC_MARGIN3, isdebug );
	  menu.Enable(IDE_POPUP_STC_MARGIN4, isdebug );
	  menu.Enable(IDE_POPUP_STC_MARGIN5, isdebug );
	  menu.Enable(IDE_POPUP_STC_MARGIN6, isdebug );
	}
      else // main editor menu
	{
	  menu.Append(IDE_POPUP_STC_1, _T( "Comment out selection C Style" ) );
	  menu.Append(IDE_POPUP_STC_2, _T( "Comment out selection C++ Style" ) );
	  menu.Append(IDE_POPUP_STC_3, _T( "#ifdef 0 out selection" ) );
	  menu.Append(IDE_POPUP_STC_4, _T( "Indent more\tCtrl+>" ) );
	  menu.Append(IDE_POPUP_STC_5, _T( "Indent less\tCtrl+<" ) );
	  menu.Append(FUNC_BEGIN_MENU_ID, _T( "Beginning of Routine\tCtrl+T" ) );
	  menu.Append(FUNC_END_MENU_ID, _T( "End of Routine\tCtrl+B" ) );
	  //      menu.Append(IDE_POPUP_STC_6, _T( "STC 6" ) );
	  //      menu.Append(IDE_POPUP_STC_7, _T( "STC 7" ) );
	  //      menu.Append(IDE_POPUP_STC_8, _T( "STC 8" ) );
	  //      menu.Append(IDE_POPUP_STC_9, _T( "STC 9" ) );
	  //      menu.Append(IDE_POPUP_STC_10,_T( "STC 10" ) );
	  //      menu.Append(IDE_POPUP_STC_11,_T( "STC 11" ) );
	  menu.Append( UNDO_MENU_ID, _T( "Undo\tCtrl+Z\tundo action" ) );
	  menu.Append( REDO_MENU_ID, _T( "Redo\tCtrl+Y\tRedo action" ) );
	  menu.Append( CUT_MENU_ID, _T( "Cut\tCtrl+X" ) );
	  menu.Append( CUT_LINE_MENU_ID, _T( "Delete line\tCtrl+K" ) );
	  menu.Append( COPY_PRIMARY_MENU_ID, _T( "Copy\tCtrl+C" ) );
	  menu.Append( COPY_MENU_ID, _T( "Copy line\tCtrl+F1" ) );
	  menu.Append( PASTE_MENU_ID, _T( "Paste\tCtrl+V" ) );
	  menu.Append( GOTO_MENU_ID, _T( "Goto line...\tCtrl+L" ) );
	  menu.Append( ZOOMIN_ID, _T( "Zoom In\tCtrl+=" ) );
	  menu.Append( ZOOMOUT_ID, _T( "Zoom Out\tCtrl+-" ) );
	  menu.Append( SELECTALL_MENU_ID, _T( "Select All\tCtrl+A" ) );
	  //menu.Append( COMMENTS_MENU_ID, _T ( "Intellisense Demo" ));
	}
#endif
    }
  else if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxAuiNotebook)) )
    {
      menu.Append( NEW_FILE_MENU_ID, _T( "New File...\tCtrl+N" ) );
      menu.Append( OPEN_FILE_MENU_ID, _T( "Open File ...\tCtrl+O" ) );
//      menu.Append(IDE_POPUP_AUINB_3, _T( "AUINB 3" ) );
//      menu.Append(IDE_POPUP_AUINB_4, _T( "AUINB 4" ) );
//      menu.Append(IDE_POPUP_AUINB_5, _T( "AUINB 5" ) );
    }
  else if (((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxAuiTabCtrl)) )
    {
      menu.Append(IDE_POPUP_AUITC_1, _T( "AUITC 1" ) ); 
      menu.Append(IDE_POPUP_AUITC_2, _T( "AUITC 2" ) ); 
      menu.Append(IDE_POPUP_AUITC_3, _T( "AUITC 3" ) ); 
      menu.Append(IDE_POPUP_AUITC_4, _T( "AUITC 4" ) ); 
      menu.Append(IDE_POPUP_AUITC_5, _T( "AUITC 5" ) ); 
    }
  else if (((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxTextCtrl)))
    {
      menu.SetClientData ( (void*)event.GetEventObject() );  // pass the calling object downstream
      menu.Append(IDE_POPUP_TEXT_1, _T( "Copy" ) ); 
      menu.Append(IDE_POPUP_TEXT_2, _T( "Cut" ) ); 
      menu.Append(IDE_POPUP_TEXT_3, _T( "Clear" ) ); 
      menu.Append(IDE_POPUP_TEXT_4, _T( "Save text..." ) ); 
    //  menu.Append(IDE_POPUP_TEXT_5, _T( "TEXT 5" ) ); 
    }
  else if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxTreeCtrl)))
    {
      menu.Append(IDE_POPUP_TREE_1, _T( "TREE 1" ) ); 
      menu.Append(IDE_POPUP_TREE_2, _T( "TREE 2" ) ); 
      menu.Append(IDE_POPUP_TREE_3, _T( "TREE 3" ) ); 
      menu.Append(IDE_POPUP_TREE_4, _T( "TREE 4" ) ); 
      menu.Append(IDE_POPUP_TREE_5, _T( "TREE 5" ) ); 
    }
  else if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxFrame)))
    {
      menu.Append(IDE_POPUP_FRAME_1, _T( "FRAME 1" ) ); 
      menu.Append(IDE_POPUP_FRAME_2, _T( "FRAME 2" ) ); 
      menu.Append(IDE_POPUP_FRAME_3, _T( "FRAME 3" ) ); 
      menu.Append(IDE_POPUP_FRAME_4, _T( "FRAME 4" ) ); 
      menu.Append(IDE_POPUP_FRAME_5, _T( "FRAME 5" ) ); 
      menu.Append(IDE_POPUP_FRAME_6, _T( "FRAME 6" ) ); 
      menu.Append(IDE_POPUP_FRAME_7, _T( "FRAME 7" ) ); 
    }
  else if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxHtmlWindow)))
    {
      menu.Append( FORWARD_MENU_ID,   "Forward" ); 
      menu.Append( BACK_MENU_ID,      "Back" ); 
      menu.Append( COPY_PRIMARY_MENU_ID,      "Copy\tCtrl+C" ); 
      menu.Append( SELECTALL_MENU_ID, "Select All\tCtrl+A" ); 
    }
  else if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(mpWindow)))
    {
       /// @warn the click location is gonna be off because the dc has 0,0 set to
      /// the middle of the mpWindow!
      ((mpWindow*)(event.GetEventObject()))->SetClickLocation ( point.x, point.y );
      menu.Append( IDE_POPUP_MATHPLOT_1,     _("Center"),      _("Center plot view to this position"));
      menu.Append( IDE_POPUP_MATHPLOT_2,     _("Fit"),         _("Set plot view to show all items"));
      menu.Append( IDE_POPUP_MATHPLOT_3,     _("Zoom in"),     _("Zoom in plot view."));
      menu.Append( IDE_POPUP_MATHPLOT_4,     _("Zoom out"),    _("Zoom out plot view."));
      menu.AppendCheckItem( IDE_POPUP_MATHPLOT_5, _("Lock aspect"), _("Lock horizontal and vertical zoom aspect."));
      
      menu.Check ( IDE_POPUP_MATHPLOT_5, ((mpWindow*)(event.GetEventObject()))->IsAspectLocked() );
     }
    else 
    {
      menu.Append( wxID_ANY, _T( ((wxWindow*)event.GetEventObject())->GetName().c_str() ) ); 
      menu.Append( wxID_ANY, _T( ((wxWindow*)event.GetEventObject())->GetClassInfo()->GetClassName() ) ); 
      menu.Append( wxID_ANY, _T( "UNHANDLED" ) ); 
    }
  
  PopupMenu(&menu, point.x, point.y);
}

