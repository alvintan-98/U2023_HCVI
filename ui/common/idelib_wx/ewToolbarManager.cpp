////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_ARTPROV_H_
#include "wx/artprov.h"
#endif
#ifndef EWTOOLBAR_HXX
#endif
#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif
  


/***********************************************************************************************
 *
 *
 *                                ex_toolbar
 *
 *
 ************************************************************************************************/
#ifdef UNUSED_IDE_LIB_CODE
ex_toolbar::ex_toolbar() 
  : ex_base_menu(),
    m_view(0) // 0=icon, 1=icon+text, 2=icon+htext, >2=text
{
}
#endif // UNUSED_IDE_LIB_CODE

ex_toolbar::ex_toolbar( const wxString &menulabel,
		int id,
		ex_base_menu_manager *parent,
		int flags )
  : ex_base_menu ( menulabel, id, '\0', ewmTOOLBAR, parent, flags ),
    m_view(0) // 0=icoon, 1=icon+text, 2=icon+htext, >2=text
{
}

ex_toolbar::~ex_toolbar() 
{
}  

void ex_toolbar::change_view ( int view, int update )   // 0=icon, 1=icon+text, 2=icon+htext, >2=text
{
  m_view = view;
  if (update)
    update_wx(true);
}

void ex_toolbar::update_wx ( int forceall )   // update after edits, false is def
{
  if(forceall == false)
  {
  }
  else
  { // resync menu entries from recipe
    ewToolBar *toolbar = ( ewToolBar*)get_wwid();
    if(toolbar)
    {

      // MEM 2009-03-17 the aui doesn't honour that much for the toolbars
      int flags = wxAUI_TB_HORZ_LAYOUT | wxAUI_TB_GRIPPER ;

      toolbar->SetWindowStyleFlag (flags); // encode new flags

      int nn = 0, nm = num();
      ex_base_entry *entry = NULL;
      for( nn = 0; nn < nm; nn++)
      {
        entry = get_entry( nn );
        if(entry)
        {
          if( entry->get_id() == toolbar->GetPositionID(nn) ) // our versions of the worlds match
          {
            if( entry->get_dirty() )   // if unclean
            {
              wxString label;
              wxBitmap bitmap = wxNullBitmap;
              if( !entry->get_bitmap().IsEmpty() ) // has a bitmap, (re)create it
              {
                bitmap = wxArtProvider::GetBitmap( entry->get_bitmap() );
                if( !bitmap.IsOk() ) // it didnt load :(  See if it is an XPM,PNG file...
                {
                  if( ::wxFileExists ( entry->get_bitmap()) )
                    bitmap.LoadFile ( entry->get_bitmap(), wxBITMAP_TYPE_ANY );
                  // else no bitmap
                }
              }

              wxAuiToolBarItem *whatluck = toolbar->FindTool( entry->get_id() ); // else a toolbar tool  
              if(whatluck)
              {
                // 151895 07-22-2014 vkurkchi
                // IsButton and IsControl functions are not working
                // you should check entry->get_entrytype() ==  eweBUTTON, eweRADIO, eweSEPERATOR... instead.
                // Complete list of supported entry types can be found in EWDocView.h
                if(entry->get_entrytype() == eweBUTTON) // do button stuff
                {
                  whatluck->SetLabel( entry->get_label() );
                  //whatluck->SetShortHelp( entry->get_help() ); // doesnt change tooltip
                  toolbar->SetToolShortHelp (entry->get_id(), entry->get_help());
                  whatluck->SetLongHelp( entry->get_help() );
                  //whatluck->SetNormalBitmap( bitmap ); // doesnt change bitmap
                  toolbar->SetToolBitmap (entry->get_id(), bitmap );
                }
                else if( toolbar->IsControl(*whatluck) ) // ignore IsSeparator()  
                {
                  wxControl* ctrl = toolbar->GetControl(*whatluck); // toolbar->FindControl( entry->get_id() );
                  if(ctrl) // its a control, deal with each supported type
                  {
                    if( ctrl->IsKindOf(CLASSINFO(wxRadioButton)) )
                    {
                      // Can change text, help in the control 
                      wxRadioButton *rb = (wxRadioButton*)ctrl;
                      rb->SetLabel ( entry->get_label() );
                      rb->SetToolTip( entry->get_help() );       
                    }
                    else if( ctrl->IsKindOf(CLASSINFO(wxCheckBox)) )
                    {
                      // Can change text in the control 
                      wxCheckBox *cb = ( wxCheckBox *)ctrl;
                      cb->SetLabel ( entry->get_label() );
                      cb->SetToolTip( entry->get_help() );       
                    }
                    else if( ctrl->IsKindOf(CLASSINFO(wxChoice)) )
                    {
                      // Can change text in the control 
                      wxChoice *ch = ( wxChoice  *)ctrl;
                      ch->SetLabel ( entry->get_label() );
                      ch->SetToolTip( entry->get_help() );       
                    }
#ifdef AWXBUTTON
                    else if( ctrl->IsKindOf(CLASSINFO(awxButton)) )
                    { // Can change text,icon?,help in the control
                      awxButton *ab = (awxButton*)ctrl;
                      ab->SetText( entry->get_label() );
                      ab->SetToolTip( entry->get_help() );        
                    }
#endif
                    else if( ctrl->IsKindOf(CLASSINFO( wxTextCtrl )) )
                    {
                      // nothing to change
                    }
                    else if( ctrl->IsKindOf(CLASSINFO(wxStaticText)) )
                    {
                      // Can change text in the control 
                      wxStaticText *st = ( wxStaticText *)ctrl;
                      st->SetLabel ( entry->get_label() );
                    }
                    else
                    { // dont know, dont handle 
                    }
                  }
                }
              }
              entry->reset_dirty(); // clear dirty bit
            }
          }
        }
      }
     // toolbar->Realize(); // do we need to do this again? MEM 2009-04-24 No, this causes extra spacing.
      toolbar-> Refresh(false); // to make the window stlyes take effect??
      toolbar->Update();
    }
  }
}

// take the entry data and render it into wxWidgets
void ex_toolbar::build_wx()
{
  if ( get_self() != NULL ) // already created
    {
      update_wx(); // call update instead
      return;
    }

  // MEM 2009-03-17 the aui doesn't honour that much for the toolbars
  int flags = wxAUI_TB_HORZ_LAYOUT | wxAUI_TB_GRIPPER ;

  // get_manager uses the m_manager set in ex_toolbar_manager which is found from the IDE_FRAME_ID window id
  ewToolBar *toolbar = new ewToolBar(  get_manager(), get_id(),  wxDefaultPosition,
                                       wxDefaultSize, flags,  // | wxTB_TEXT | wxTB_NOICONS ); 
                                       get_label() );

  toolbar->SetToolBitmapSize(wxSize(16,16));

  set_wwid ( (wxWindow*)toolbar ); // tell the ghost about the real world

  // create entries
  int nn = 0, nm = num();
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)
  {
    entry = get_entry( nn );
    if(entry)
    {
      wxString label;
      wxBitmap bitmap = wxNullBitmap;
      if( !entry->get_bitmap().IsEmpty() )
      {
        bitmap = wxArtProvider::GetBitmap( entry->get_bitmap() );
        if( !bitmap.IsOk() ) // it didnt load :(  See if it is an XPM,PNG file...
        {
          if( ::wxFileExists ( entry->get_bitmap() ) )
            bitmap.LoadFile ( entry->get_bitmap(), wxBITMAP_TYPE_ANY );
          // else no bitmap
        }
      }

      if( entry->get_entrytype() == eweSEPARATOR ) //EX_SEPARATOR
      {
        toolbar->AddSeparator(); 
      }
      else if( entry->get_entrytype() == eweBUTTON ) //EX_BUTTON
      {
#ifdef AWXBUTTON
        awxButton *button = new awxButton ( toolbar, // wxWindow * parent,
                                            entry->get_id(),  //wxWindowID id,
                                            wxDefaultPosition, //const wxPoint & pos,
                                            wxDefaultSize,     //const wxSize & size,
                                            bitmap, //char **upXPM, 
                                            wxNullBitmap, //char **overXPM, 
                                            wxNullBitmap, //char **downXPM, 
                                            bitmap ); //char **disXPM

        button->SetText( entry->get_label() );
        button->SetToolTip(entry->get_help() );       
        toolbar->AddControl ((wxControl*) button );
#else
        toolbar->AddTool(entry->get_id(),     //int toolId, 
                         entry->get_label(),  //const wxString& label, 
                         bitmap,              //const wxBitmap& bitmap1, 
                         wxNullBitmap,        //wxNullBitmap, const wxBitmap& bitmap2, 
                         wxITEM_NORMAL,       // kind
                         entry->get_help(),   //const wxString& shortHelpString = "", 
                         entry->get_help(),   //const wxString& longHelpString = "", 
                         NULL);
#endif
      }
      else if( entry->get_entrytype() == eweTOGGLE ) //EX_TOGGLE
      {
#ifdef AWXBUTTON 
        // this does NOT work... replace with a real control :(
        wxCheckBox *check_please = new wxCheckBox( toolbar,//wxWindow* parent, 
                                                   entry->get_id(),  //wxWindowID id, 
                                                   entry->get_label(),  //const wxString& label, 
                                                   wxDefaultPosition, 
                                                   wxDefaultSize,
                                                   wxCHK_3STATE, // long style = 0, 
                                                   wxDefaultValidator, //const wxValidator& val, 
                                                   entry->get_label() );
        check_please->SetToolTip(entry->get_help() );       
        toolbar->AddControl ((wxControl*)check_please );
#else
// 	      toolbar->AddCheckTool(entry->get_id(),     //int toolId, 
// 				    entry->get_label(),  //const wxString& label, 
// 				    bitmap,              //const wxBitmap& bitmap1, 
// 				    wxNullBitmap,        //wxNullBitmap, const wxBitmap& bitmap2, 
// 				    entry->get_help(),   //const wxString& shortHelpString = "", 
// 				    entry->get_help(),   //const wxString& longHelpString = "", 
// 				    NULL);

        toolbar->AddTool(entry->get_id(),     //int toolId, 
                         entry->get_label(),  //const wxString& label, 
                         bitmap,              //const wxBitmap& bitmap1, 
                         wxNullBitmap,        //wxNullBitmap, const wxBitmap& bitmap2, 
                         wxITEM_CHECK,       // kind
                         entry->get_help(),   //const wxString& shortHelpString = "", 
                         entry->get_help(),   //const wxString& longHelpString = "", 
                         NULL);
#endif
      }
      else if( entry->get_entrytype() == eweRADIO ) //EX_RADIO
      {
#ifdef AWXBUTTON 
        // this does NOT work... replace with a real control :(
        wxRadioButton *radio = new wxRadioButton( toolbar,//wxWindow* parent, 
                                                  entry->get_id(),  //wxWindowID id, 
                                                  entry->get_label(),  //const wxString& label, 
                                                  wxDefaultPosition, 
                                                  wxDefaultSize, 
                                                  0, //long style = 0, 
                                                  wxDefaultValidator, 
                                                  entry->get_label());
        radio->SetToolTip(entry->get_help() );        
        toolbar->AddControl ((wxControl*)radio );
#else
// 	      toolbar->AddRadioTool(entry->get_id(), //int toolId, 
// 				    entry->get_label(),  //const wxString& label, 
// 				     wxNullBitmap, //bitmap, //const wxBitmap& bitmap1, 
// 				    wxNullBitmap, //wxNullBitmap, //const wxBitmap& bitmap2, 
// 				    entry->get_help(), //const wxString& shortHelpString = "", 
// 				    entry->get_help(), //const wxString& longHelpString = "", 
// 				    NULL);
        toolbar->AddTool(entry->get_id(),     //int toolId, 
                         entry->get_label(),  //const wxString& label, 
                         bitmap,              //const wxBitmap& bitmap1, 
                         wxNullBitmap,        //wxNullBitmap, const wxBitmap& bitmap2, 
                         wxITEM_RADIO,       // kind
                         entry->get_help(),   //const wxString& shortHelpString = "", 
                         entry->get_help(),   //const wxString& longHelpString = "", 
                         NULL);
#endif
      }
      else if( entry->get_entrytype() == eweCASCADE ) //EX_CASCADE
      {
        toolbar->AddSeparator(); // not supported - kind funky
      }
      else if( entry->get_entrytype() == eweCHOICE ) //EX_CHOICE
      {
        wxChoice *choice = new wxChoice ( toolbar,
                                          entry->get_id(), 
                                          wxDefaultPosition,
                                          wxDefaultSize,
                                          0,
                                          NULL,
                                          0, 
                                          wxDefaultValidator,  
                                          entry->get_label() );
        choice->SetWindowVariant( wxWINDOW_VARIANT_SMALL );  // make the thing size better in tbs 
        toolbar->AddControl( choice );       
      }
      else if( entry->get_entrytype() == eweLABEL ) //EX_LABEL 
      {
        // this will be a "custom" statictext
        wxStaticText *labelx = new wxStaticText ( toolbar,
                                                  entry->get_id(), 
                                                  entry->get_label(),
                                                  wxDefaultPosition,
                                                  wxDefaultSize,
                                                  0,
                                                  entry->get_label()  );
        toolbar->AddControl( labelx );
      }
      else if( entry->get_entrytype() == eweTEXT ) //EX_TEXT
      {
        wxTextCtrl *txt = new wxTextCtrl ( toolbar,
                                           entry->get_id(), 
                                           entry->get_label(),
                                           wxDefaultPosition, 
                                           wxDefaultSize, 
                                           wxTE_PROCESS_ENTER, 
                                           wxDefaultValidator,
                                           entry->get_label() ); 
        toolbar->AddControl( txt );  
      }
      else
      { //EX_CUSTOM
        // will need a derived class to add native custom controls...
        // architecturally, this control should be created in the 
        // application, and only assigned here, the only problem is
        // the parent of the control is suppose to be the toolbar :(
        // toolbar->AddControl( ??? );
        // entry->set_wwid ((wxWindow*)???);
      }
    }
  }
  toolbar->Realize();
}
 
ex_base_entry *ex_toolbar::create_button ( const wxString &label, 
					   int id, 
					   const wxString &bitmap,
					   const wxString &help,
					   int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweBUTTON );
      entry->set_label (label);
      entry->set_bitmap ( bitmap );
      entry->set_help (help);
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

#ifdef UNUSED_IDE_LIB_CODE
ex_base_entry *ex_toolbar::create_check ( const wxString &label, 
					  int id, 
					  const wxString &bitmap,
					  const wxString &help,
					  int set,
					  int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags);
      entry->set_shown (true);
      entry->set_entrytype ( eweTOGGLE  );
      entry->set_label (label);
      entry->set_help (help);
      entry->set_checked ( set );
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
ex_base_entry *ex_toolbar::create_radio ( const wxString &label, 
					  int id, 
					  const wxString &bitmap,
					  const wxString &help,
					  int set,
					  int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweRADIO );
      entry->set_label (label);
      entry->set_help (help);
      entry->set_checked ( set );
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}
#endif // UNUSED_IDE_LIB_CODE

ex_base_entry *ex_toolbar::create_choice ( const wxString &label, 
					  int id, 
					  const wxString &bitmap,
					  const wxString &help,
					  int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweCHOICE  );
      entry->set_label (label);
      entry->set_help (help);
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

#ifdef UNUSED_IDE_LIB_CODE
ex_base_entry *ex_toolbar::create_text ( const wxString &label, 
					 int id, 
					 const wxString &help,
					 int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags);
      entry->set_shown (true);
      entry->set_entrytype ( eweTEXT );
      entry->set_label (label);
      entry->set_help (help);
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}
#endif // UNUSED_IDE_LIB_CODE

ex_base_entry *ex_toolbar::create_label ( const wxString &label, 
					  int id, 
					  const wxString &bitmap,
					  const wxString &help,
					  int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweLABEL );
      entry->set_bitmap ( bitmap );
      entry->set_label (label);
      entry->set_help (help);
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

#ifdef UNUSED_IDE_LIB_CODE
ex_base_entry *ex_toolbar::create_separator () 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      
      entry->set_parent ( this );
      entry->set_id (wxID_ANY);
      entry->set_shown (true);
      entry->set_entrytype ( eweSEPARATOR );
      entry->set_private_attr ( EX_PATTR_LOCK ); // not editable in editor
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}
#endif // UNUSED_IDE_LIB_CODE

wxWindow *ex_toolbar::get_toolbar() 
{
  return wxWindow::FindWindowById( get_id() );  
}

void ex_toolbar::enable_only ( exIdHandles handles )  // enable only these handles, disable otherwise
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxAuiToolBar *tbar = (wxAuiToolBar *)get_toolbar();  // tuned for toolbar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
	      if ( handles.Index( entry->get_id() ) == wxNOT_FOUND ) // no find, disable it
		{
		  if (tbar) tbar->EnableTool( entry->get_id(), false);
		  entry->set_enable(false);
		}
	      else // enable it
		{
		  if (tbar) tbar->EnableTool ( entry->get_id(), true);
		  entry->set_enable(true);
		}
	    }
	}
    }
}

void ex_toolbar::enable_on ( exIdHandles handles )  // enable these handles present  
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxAuiToolBar *tbar = (wxAuiToolBar *)get_toolbar();  // tuned for toolbar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
	      if ( handles.Index( entry->get_id() ) != wxNOT_FOUND ) // enable it
		{
		  if (tbar) tbar->EnableTool ( entry->get_id(), true);
		  entry->set_enable(true);
		}
	    }
	}
    }
}

void ex_toolbar::enable_off ( exIdHandles handles )  // disable these handles if present
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxAuiToolBar *tbar = (wxAuiToolBar *)get_toolbar();  // tuned for toolbar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
	      if ( handles.Index( entry->get_id() ) != wxNOT_FOUND ) // found, disable it
		{
		  if (tbar) tbar->EnableTool ( entry->get_id(), false);
		  entry->set_enable(false);
		}
	    }
	}
    }
}  
  
/// set whole toolbar to a state
/// @param state true = enable all tb controls, false = disable all 
void ex_toolbar ::enable_all ( int state )  
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxAuiToolBar *tbar = (wxAuiToolBar *)get_toolbar();  // tuned for toolbar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    if (tbar) tbar->EnableTool ( entry->get_id(), state );// do wx control if alive
	  entry->set_enable(state); // and update the database
	}
    }
}


/***********************************************************************************************
 *
 *
 *                                  ex_toolbar_manager
 *
 *
 ************************************************************************************************/
ex_toolbar_manager::ex_toolbar_manager( int id )
 :
  ex_base_menu_manager(id, ewmTOOLBAR_MGR )  
{
  set_manager ( wxWindow::FindWindowById( get_id() ) ); 
  m_applicationToolbarIds.Empty();

}

ex_toolbar_manager::~ex_toolbar_manager() 
{
}

void ex_toolbar_manager::InitApplicationToolbarIds(exIdHandles& toolbarIds)
{
  m_applicationToolbarIds = toolbarIds;
}

void ex_toolbar_manager::build_manager()
{
  int nn = 0, nm = num();
  ex_toolbar *tbx = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      tbx = ( ex_toolbar *) get_base_menu( nn );
      if (tbx )
	{
	  tbx->build_wx();
	}
    }
}

void ex_toolbar_manager::update_manager( int forceall )
{
  // walk the toolbars and submenus, if any are dirty, render the changes into wx.
  int nn = 0, nm = num();
  ex_toolbar *tbx = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      tbx = ( ex_toolbar *) get_base_menu( nn );
      if (tbx )
	{
	  tbx->update_wx( forceall );
	}
    }
}


ex_toolbar *ex_toolbar_manager::create_toolbar ( const wxString &name, int id, int flags ) 
{
  ex_toolbar *tb = new ex_toolbar( name, id, this, 0 );	
  append_base_menu ( tb );
  return tb;	
}

ex_toolbar *ex_toolbar_manager::get_toolbar ( const wxString &name ) 
{
  return (ex_toolbar *)find_base_menu (name);  
}

wxAuiToolBar *ex_toolbar_manager::find_toolbar_by_name ( const wxString &name )
{
  ex_toolbar *tbx = (ex_toolbar *)find_base_menu (name);
  if (tbx)
    return (wxAuiToolBar *)tbx->get_self();
  return NULL;
}

 // 0=icon, 1=icon+text, 2=icon+htext, >2=text
void ex_toolbar_manager::change_toolbar_view ( int id, int view ) 
{
  int nn = 0, nm = num();
  ex_toolbar *tbx = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      tbx = ( ex_toolbar *) get_base_menu( nn );
      if (tbx )
	{
	  if ( tbx->get_id() == id )
	    {
	      tbx->change_view(view, false );
	      return;
	    }
	}
    } 
}

wxAuiToolBar *ex_toolbar_manager::find_toolbar_by_id ( int id )  // get the wxAuiToolBar pointer by id
{
  int nn = 0, nm = num();
  ex_toolbar *tbx = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      tbx = ( ex_toolbar *) get_base_menu( nn );
      if (tbx )
	{
	  if ( tbx->get_id() == id )
	    return (wxAuiToolBar *)tbx->get_self();
	}
    }
  return NULL;
}

int ex_toolbar_manager::is_toolbar_shown ( const wxString &name ) 
{
  ex_toolbar *tbx = (ex_toolbar *)find_base_menu (name);
  if (tbx && tbx->get_self()) // has wxWidgets manifestation
    return true;
  return false;
}

void ex_toolbar_manager::get_control_handles ( exIdHandles &handles )
{
  int nn = 0, nm = num();
  ex_menu *nmenu = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      nmenu = (ex_menu *) get_base_menu( nn );
      if (nmenu )
	{
  	  exIdHandles ahandles;
  	  nmenu->get_handles ( ahandles, wxEmptyString );
	  WX_APPEND_ARRAY( handles, ahandles );
	}
    }  
}


//edit services 
int ex_toolbar_manager::change_id_label ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) && !(gpa & EX_PATTR_ROLBL ) ) 
			{
			  entry->set_label (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
  
  update_manager(true); // and push out the change 
  
  return 0;
}

int ex_toolbar_manager::change_id_bitmap ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) ) 
			{
			  entry->set_bitmap (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
  
  update_manager(true); // and push out the change 
  
  return 0;
}


void ex_toolbar_manager::enable_only ( exIdHandles handles ) // enable only these handles, disable otherwise
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      wxString label = entry->get_label();
    //  fprintf(stderr, "enable_only[%d] %s\n", nn, label.IsEmpty()? "blank": label.c_str());
      entry->enable_only(handles);
    }
  }
}

void ex_toolbar_manager::enable_on ( exIdHandles handles ) // enable these handles present  
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_on(handles);
    }
  }
}
void ex_toolbar_manager::enable_off ( exIdHandles handles ) // disable these handles if present
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_off(handles);
    }
  }
}
void ex_toolbar_manager::enable_all ( int state ) // set the whole menu to one state
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_all(state);
    }
  }
}

int ex_toolbar_manager::change_id_help ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) ) 
			{
			  entry->set_help (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
  
  update_manager(true); // and push out the change 
  
  return 0;
}

 
