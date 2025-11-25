//
// Copyright (C) LTXC 2007,2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugSVEditor.cpp
// Created: May 20, 2009
// Description:
//  debugger structured variable editor

// #define DEBUG_LEVEL1 1 
// #define DEBUG_ECHO_CMDS 1
// #define DEBUG_CLOSE 1

// #define SVDEBUG  1
 

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#include <wx/clipbrd.h>

#include <FindHelper.h>//AA.

IMPLEMENT_DYNAMIC_CLASS(SVView, ewView)

 
// ==========================================================================
//
// SVView the debug sv editor constructor
//
// ==========================================================================

/** debug sv editor constructor */
SVView::SVView()
  : ewView(),
    m_parent(NULL),
    m_svt(NULL),
    m_panel(NULL),
    m_grid(NULL),
    m_uniBarMan(NULL),
    m_soloid(-1),
    m_svtable(NULL)  
{
#ifdef SVDEBUG
  wxLogMessage( wxT("SVView ctor") ); 
#endif
  
  int nn=0;
  for ( nn=0; nn<MAX_SUPPORTED_SITES; nn++ )
    m_viewids[nn] = -1; // array of (local) site controls
  SetViewName("SVView");
  m_svtable = new SVTable(this); // for SV viewer

  // read in config color values for sites 125804
  
  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( SVView::OnFind));//AA.
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( SVView::OnFind));//AA.
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( SVView::OnFind));//AA.

}

/** debug stack editor destructor */
SVView::~SVView() 
{
  int nn=0;
  for ( nn=0; nn<MAX_SUPPORTED_SITES; nn++ )
    m_viewids[nn] = -1; // array of (local) site controls
  m_parent=NULL;
  m_panel=NULL;
  m_grid=NULL;
  m_uniBarMan =NULL;
  m_svtable=NULL;
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view. It also 
    biuld the controls for the view and sets it into the 
    AUI framework as a tab + editor.
    @param doc pointer to the associated document type
    @return returns true if successful, false on failure.
*/
bool SVView::OnCreate( ewDocument *doc, signed int ) 
{
  SetDocument(doc); // this call add the view to the doc 
  wxAuiNotebook *consolefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM );
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); // 134144 03-15-2011 MEM moved out of if
  if ( consolefarm && doc )
    {
      // hmmm this has little error handling... 125804
      wxArrayString colorStrs;
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site1Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site2Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site3Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site4Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site5Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site6Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site7Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site8Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site9Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site10Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site11Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site12Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site13Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site14Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site15Color[COLOR]"));
      colorStrs.Add( frame->GetSettings()->GetColorString("/SVEditor/SiteColors/Site16Color[COLOR]"));
 
      svTransport *svt = GetData(); 

      // 134144 03-15-2011 MEM 
      if(frame){frame->MakeConsoleVisible();}

      // make main panel
      m_panel = new UnisonPanel ( this, consolefarm, wxID_ANY, wxDefaultPosition, wxDefaultSize );
      wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL); 
      
      // make a bartender
      m_uniBarMan = new UnisonBarTender(m_panel);
      m_uniBarMan->SetDoubleClick(500);
      mainSizer->Add(m_uniBarMan, 1, wxEXPAND | wxFIXED_MINSIZE); //wxFIXED_MINSIZE = magic to make it size better
      
      // make the site controls
      UnisonBarPanel *setupBar = m_uniBarMan->AddUnisonBarPanel(wxT("Sites"), 0.0, true );
      setupBar->SetToolTip(wxT("This area controls the sites to view and edit.\nFor multisite data, use M1 to toggle sites,\nand Shift+M1 to temporarily view a single site."));   // try this ... 3-26-09 VG
      wxPanel *setupPanel = new wxPanel(setupBar);
      wxBoxSizer *setupsizer = new wxBoxSizer(wxHORIZONTAL); 
      
      int nn = 0;
      wxString ctrl_name;
      funSite *sit = NULL;
      for ( nn=0; nn<32; nn++ )  // make ALL the site viewer controls. 64
	{
	  ctrl_name = wxString::Format ( "%d", nn+1 );
	  sit = new funSite ( setupPanel, -1, ctrl_name, wxDefaultPosition, wxDefaultSize);
	  if ( sit ) // let the control get an (NEGATIVE) autogened ID
	    {
	      SetSiteControlId ( nn+1, sit->GetId() ); // this array is site number relative 
 	      sit->Connect( sit->GetId(),
			    wxEVT_COMMAND_SITE_TOGGLED,
			    wxEventHandler(SVView::OnSiteToggle),
			    (wxObject*) NULL,
			    this);
	      sit->SetContext(this); // register view in this control.
 	      wxString foo = wxString::Format( "Site %d\n%s", nn,
					       sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
	      sit->SetToolTip ( foo );
	      sit->SetSelectColor ( colorStrs[nn%16] ); // re-colorized
	      setupsizer->Add( sit, 0, wxLEFT|wxTOP|wxBOTTOM, 1);
	    } 
	}
      
      setupPanel->SetSizer( setupsizer ); // put this level of size in the panel
      setupBar->SetBarContents(setupPanel); // put our contents into the bar as its contents
      
      //make spreadsheet
      UnisonBarPanel *bottomBar = m_uniBarMan->AddUnisonBarPanel(wxT("Data"), 0.11, true );
      bottomBar->SetToolTip(wxT("This shows the Unison Variable spreadsheet.")); 
      wxBoxSizer *bottomsizer = new wxBoxSizer( wxVERTICAL );
      wxPanel *bottomPane = new wxPanel(bottomBar);
      
      //   FormulaBar *fb = new FormulaBar( bottomPane, wxID_ANY);
      //   fb->Show();
      //   wxBoxSizer *formulaSizer = new wxBoxSizer( wxHORIZONTAL );
      //   formulaSizer->Add( fb, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() ); 
      //   bottomsizer ->Add(formulaSizer, 0, wxEXPAND );
      
      m_grid = new SVSheet( bottomPane, wxID_ANY, wxDefaultPosition, wxDefaultSize);
      
      if (doc)
	    m_grid->SetTable( GetSVTable(), TRUE); 
      
      m_grid->SetDefaultRowHeight ( 20 );
      m_grid->DisableDragRowSize();   	
      m_grid->DisableDragGridSize();
      // connect popupmenu, menu commands 127121
      m_grid->Connect( m_grid->GetId(), wxEVT_SHEET_CELL_RIGHT_DOWN, wxSheetEventHandler(SVSheet::OnCellRightDown), NULL, this );
      m_grid->Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(SVSheet::MenuCommand)  );
      //m_grid->Connect( DEBUG_START_ID, DEBUG_TOOL_GDT, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(SVSheet::MenuCommand) );

      
      m_grid->Connect(m_grid->GetId(), wxEVT_SET_FOCUS, wxFocusEventHandler(SVSheet::OnFocusWindow), NULL, m_grid);//AA.      
      //m_grid->Connect(m_grid->GetId(), wxEVT_SET_FOCUS, wxFocusEventHandler(SVView::OnFocusWindow), NULL,this);//AA.      

      m_grid->SetFocus();//AA.
       
      bottomsizer->Add(m_grid, 1, wxEXPAND | wxFIXED_MINSIZE );   
      bottomPane->SetSizerAndFit(bottomsizer);
      bottomBar->SetBarContents(bottomPane);     

      //int nsites = MAX_SUPPORTED_SITES;
      if (svt)
	{
	  //int max_site = 1;
	  for ( nn=1; nn<MAX_SUPPORTED_SITES; nn++) // figure out how many sites have data
	    if ( svt->isSiteOk((SITE)nn) )
	      {
		//max_site = nn;
		svt->setSiteViewable ((SITE)nn,true);
	      }
	  //nsites = max_site+1;
	}

      for ( nn = 1; nn<= MAX_SUPPORTED_SITES; nn++)
	{
	  funSite *sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn) );
	  if ( sit )
	    {
	      if ( svt )
		{ // set signal 1st, because the selection looks for a valid one if you want to set it.
		  sit->SetSignal ( svt->isSiteOk( (SITE)nn ) ? EW_SIGNAL_DATA : EW_SIGNAL_EMPTY ); 
		  sit->SetValue ( svt->getSiteViewable((SITE)nn) );  
 		}
 	      wxString foo = wxString::Format( "Site %d\n%s", nn,
					       sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
	      sit->SetToolTip ( foo );
	    }
	} 

      m_panel->SetSizerAndFit(mainSizer);   
      
      wxString title = "Unison Variable";
      // doc->GetPrintableName(title);
      consolefarm->AddPage( m_panel, title ); 
      SetWindow( m_panel );
      ChangeAuiBitmap( EwIconRegular );


      return true; // success
     }
  return false; // didnt work  
}

 



/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void SVView::OnUpdate(ewView *, wxObject *hint ) 
{
#ifdef SVDEBUG
  wxLogMessage( wxT("SVView::OnUpdate(hint=%X)"), (int)hint ); 
#endif
 
  if ( GetSVTable() ) 
    {
      // LTXSheetCacheTable *cacheTable = GetSVTable(); //clear out the cache, 
      // if (cacheTable) cacheTable->Zap(); // because we have new info in the stack database
      
      GetSVTable()->RefreshTable();
    }
}

/** exDocView OnClose method, takes into account being
    embedded into a AUI tab and being part of a multiview
    document. Be warned that this view will be deleted by 
    the exDocView system by the end of this method.
    @param deleteWindow f deleteWindow is true, delete the 
    frame associated with the view
    @return always returns true.
*/
bool SVView::OnClose(bool deleteWindow ) 
{
//   if (!GetDocument()->Close())  /// @warn -- this may not work for a multiview document
//     return false;
  
  Activate(false);
 
  if (deleteWindow && GetEditor())
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
      if (ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex(GetEditor() );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
	      return true;
	    }
	}
      // delete m_parent;
      // return true;
    }
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
  return true;  
}

void SVView::LoadSV ( svTransport *svt )
{ 
  m_svt = svt; // make the assignment ( might be NULL )

  if (m_svt)
    {
      // change tab title
      wxString namex; 
      namex.Append (m_svt->getSVName());
      ChangeAuiTitle (namex);

      wxString datatitle; 
      switch ( m_svt->getType() )
	{
 	case SV_INT: datatitle = "Integer "; break; // Int variations
	case SV_UINT: datatitle = "Unsigned "; break; // Unsigned variations
	case SV_FLOAT: datatitle = "Float "; break; // Float variations
	case SV_BOOL: datatitle = "Bool "; break; // Bool variations
	case SV_STRING: datatitle = "String "; break; // String variations
	case SV_PIN: datatitle = "Pin "; break; // Pin variations
	case SV_OBJECT:	 datatitle = "Object "; break; // Object variations
	case SV_ENUM: datatitle = "Enum "; break; // Enum variations
	case SV_ARRAY_OF: datatitle = "ArrayOf "; break; // ArrayOf structured variables
	case SV_MAX_TYPE: 
	case SV_TYPE_NONE : 	 // uninitialized type
	default:
	  datatitle = "";
	  break;
	}

      switch ( m_svt->getConfig() )
	{
 	case SV_SCALAR_S: datatitle.Append("Data"); break; // scalar value, single site
	case SV_SCALAR_M: datatitle.Append("Multisite Data"); break; // scalar value, multisite capable
	case SV_ARRAY_S1D: datatitle.Append("Array 1D Data"); break; // oneD array, single site
	case SV_ARRAY_M1D: datatitle.Append("Array 1D Multisite Data"); break; // oneD array, multisite capable
	case SV_ARRAY_S2D: datatitle.Append("Array 2D Data"); break; // twoD array, single site
	case SV_ARRAY_M2D: datatitle.Append("Array 2D Multisite Data"); break; // twoD array, multisite capable
	case SV_ARRAY_S3D: datatitle.Append("Array 3D Data"); break; // threeD array, single site
	case SV_ARRAY_M3D: datatitle.Append("Array 3D Multisite Data"); break; // threeD array, multisite capable
	case SV_LIST_S: datatitle.Append("List Data"); break; // oneD list, single site
	case SV_LIST_M: datatitle.Append("List Multisite Data"); break; // oneD list, multisite capable
	case SV_CONFIG_NONE:
	default :
	  datatitle = "";  break; // uninitialized config
	}
      if (m_uniBarMan)
      	m_uniBarMan->SetPanelName (1, datatitle );
    }
  else
    {
      ChangeAuiTitle ("Unison Variables"); // def tab title
      if (m_uniBarMan)
	m_uniBarMan->SetPanelName (1, "Data" );
      
    }
 
  IdeDebugDocument *ddoc = (IdeDebugDocument *)GetDocument(); 
  if (  ddoc )
    {
      int nn = 0;
      funSite *sit = NULL;
      
      ClearSolo(); 
      
      for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // do a general site update
	{
	  sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn) );
	  if ( sit )
	    {
 	      if ( m_svt )
		{ // set signal 1st, because the selection looks for a valid one if you want to set it.
		  sit->SetSignal ( m_svt->isSiteOk( (SITE)nn ) ? EW_SIGNAL_DATA : EW_SIGNAL_EMPTY ); 
		  
		  sit->SetValue ( m_svt->getSiteViewable((SITE)nn) );  
		  // and fiX0r the display
		  wxString sitename = wxString::Format("SITE_%d", nn ); 
 		}

 	      wxString foo = wxString::Format( "Site %d\n%s", nn,
					       sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
	      sit->SetToolTip ( foo );
	    }
	}
    }
  
   // tell the m_svtable to update
  if (GetSVTable())
      GetSVTable()->Rebuild ();

}

void SVView::SetSiteControlId ( int site, int id ) 
{
  if( site > 0 && site < MAX_SUPPORTED_SITES )
    m_viewids[site] = id; // array of (local) site controls
}

int SVView::GetSiteControlId ( int site ) 
{
  if( site > 0 && site < MAX_SUPPORTED_SITES )
    return m_viewids[site]; // array of (local) site controls
  return -1;
}

int SVView::GetSiteForId ( int id ) // what site is this id at
{
  int nn = 0;
  for ( nn=1; nn <MAX_SUPPORTED_SITES; nn++)
    if ( m_viewids[nn] == id ) return nn; // found it.
  return -1; // not in the set.
}

void SVView::SetSoloId( int id )
{
#ifdef SVDEBUG
  wxLogMessage( wxT("IdeSVView::SetSoloId(%d)"), id );
#endif

  // walk down the m_viewids[] array and fix, redisplay the other controls
  m_soloid = id;
  funSite *sit = NULL;
  int nn = 0, workid = 0;
  for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // fix the other sites
    {
      workid = GetSiteControlId(nn);
      sit = ( funSite *)wxWindow::FindWindowById( workid );
      if ( sit )
	{
	  if ( workid != m_soloid ) sit->SetSolo( EW_NOTSOLO );
	  sit->Refresh(); 
	}
    }

  if (m_soloid > -1 )
    {       
      // tell the m_svtable to update
      if (GetSVTable())
	GetSVTable()->RefreshTable();
    }
}
  
int SVView::GetSoloId() // solo state control id
{
  return m_soloid;
}

void SVView::ClearSolo()
{
  // restore the settings in the  m_viewids[] array and redisplay
#ifdef SVDEBUG 
    wxLogMessage( wxT("IdeSVView::ClearSolo() solo = %d"), m_soloid );
#endif

  m_soloid = 0;
  funSite *sit = NULL;
  int nn = 0, workid = 0;
  for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // fix the other sites
    {
      workid = GetSiteControlId(nn);
      sit = ( funSite *)wxWindow::FindWindowById( workid );
      if ( sit )
	{
	  sit->SetSolo( EW_SOLO_OFF );
	  sit->Refresh(); 
	}
    }
}

//125418 for site popup support 4-24-09
void SVView::SetMenuSolo()
{
    funSite *sit = NULL;
    int nn = 0;
    int instigator = 0;
    int instigator_site = 0;

#ifdef SVDEBUG 
    wxLogMessage( wxT("IdeSVView::SetMenuSolo()") );
#endif
    m_soloid = -1; // turn off solo, if not already off

    for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // collect instagator, since its
    {                                         // not passed thru the menu command.
        sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn) );
        if ( sit )
        {
	  if ( sit->GetFlag() != 0 )
	    {
	      instigator = sit->GetFlag();
	      instigator_site = nn;
	    }
	  sit->ClearFlag();
	  sit->SetSolo( EW_SOLO_OFF ); // clear solo reguardless if its on... its not now.
	  sit->Refresh();
        }
    }

    // set the solo enum to make the button look right 125804
    sit = ( funSite *)wxWindow::FindWindowById( instigator );
    if ( sit )
      {
	sit->SetSolo( EW_SOLO ); 
	sit->Refresh();
      }
#ifdef SVDEBUG 
    wxLogMessage( wxT("IdeSVView::SetMenuSolo() instigator id = %d, instigator_site = %d "), 
		  instigator, instigator_site );
#endif

    SetSoloId(instigator);

    IdeDebugDocument *ddoc = ( IdeDebugDocument*)GetDocument(); // get doc for ewView
    svTransport *svtx = GetData(); // the structured variable transport object
    if ( ddoc && svtx )  // do a general site update 125804
      {
	for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) 
	  {
	    sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn) );
	    if ( sit )
	      {
		wxString foo = wxString::Format( "Site %d\n%s", nn,
						 sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
		sit->SetToolTip ( foo );
		
		if (svtx) // generate the plots layer name
		  { 
		    wxString sitename = wxString::Format("SITE_%d", nn ); 
		    if ( GetSoloId() != 0 )
		      {
			svtx->setSiteViewable((SITE)nn, (instigator_site == nn) ); 
		      }
		    else // just use the info from the svt 
		      {
			svtx->setSiteViewable((SITE)nn, sit->GetValue() ); 
		      }
		  }
		sit->Refresh();
	      } 
	  }
	ddoc->UpdateAllViews(); // 125804
      }
}

//125418 for site popup support 4-24-09
void SVView::SetMenuAllSites ( int state, int exception )
{
    IdeDebugDocument *ddoc = ( IdeDebugDocument*)GetDocument(); // get doc for ewView
 #ifdef SVDEBUG 
    wxLogMessage( wxT("IdeSVView::SetAllSites(%d,%d) %X"), state, exception, (int)ddoc );
#endif
    if ( ddoc )
    {
        svTransport *svtx = GetData(); // the structured variable transport object
        funSite *sit = NULL;
        int nn = 0;

        m_soloid = -1; // turn off solo, if not already off

        int instigator = 0;
        for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // collect instagator, since its
        {                                         // not passed thru the menu command.
            sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn)  );
            if ( sit )
            {
                if ( sit->GetFlag() != 0 ) instigator = sit->GetFlag();
                sit->ClearFlag();
                sit->SetSolo( EW_SOLO_OFF ); // clear solo reguardless if its on... its not now.
            }
        }
        // wxLogMessage( wxT("IdeSVView::SetAllSites() instigator=%X"), (int)instigator);

        for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // walk'm and set'm
        {
            sit = ( funSite *)wxWindow::FindWindowById( GetSiteControlId(nn));
            // wxLogMessage( wxT("IdeSVView::SetAllSites()site[%d]%X = %X"), nn, GetSiteControlId(nn),(int)sit );
            if ( sit )
            {
                wxString foo = wxString::Format( "Site %d\n%s", nn,
                                                 sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
                sit->SetToolTip ( foo );
                if (svtx) // generate the plots layer name
                {
                    wxString sitename = wxString::Format("SITE_%d", nn );
                    if (exception == true ) // close all except instigator
                    {
                        svtx->setSiteViewable((SITE)nn,(instigator == GetSiteControlId(nn))?true:false );
                    }
                    else // set all sites to on or off
                    {
                        svtx->setSiteViewable( (SITE)nn, state );  // tell the svt
                    }
                    sit->SetValue ( svtx->getSiteViewable((SITE)nn) );  // and update the control
                }
                sit->Refresh();  // and draw it up.
            }
        }
        ddoc->UpdateAllViews(); // update after all these changes
    }
}

// remember that this event handler services ALL docs/views
// and note, autogened control ids are negative numbers!
void SVView::OnSiteToggle( wxEvent &event )
{
  funSite *eventobject = (funSite*)wxWindow::FindWindowById( event.GetId() ); 
 
#ifdef SVDEBUG 
  wxLogMessage( wxT("IdeSVView::OnSiteToggle (%d) id = %d eo=%X %s paren %s paren"),
		(int)event.GetEventType(), event.GetId(), (int)eventobject,
		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None",
		eventobject->GetParent() 
		? eventobject->GetParent()->GetClassInfo()->GetClassName(): "None" );
#endif
  
  if (eventobject)
    {
      //did we get the right doc context ?
      SVView *vview = (SVView *)eventobject->GetContext(); // get the right view
      if (vview)
	{
	  IdeDebugDocument *ddoc = (IdeDebugDocument *)vview->GetDocument(); // get doc for ewView
	  if ( ddoc)
	    {
	      svTransport *svtx = GetData(); // the structured variable transport object
	      funSite *sit = NULL;
	      int nn = 0;

	      // lookup target id, ensure it is in our doc/view/set.
	      int mysite = vview->GetSiteForId ( event.GetId() );

	      if ( mysite != -1 ) // its valid for this situation
		{  
		  // check the solo state.
		  if (vview->GetSoloId() != 0 ) 
		    vview->ClearSolo(); 
		  else if ( eventobject->GetSolo() == EW_SOLO )
		    vview->SetSoloId ( event.GetId() );
		}
	      
	      for ( nn=1; nn<= MAX_SUPPORTED_SITES; nn++) // do a general site update
		{
		  sit = ( funSite *)wxWindow::FindWindowById( vview->GetSiteControlId(nn) );
		  if ( sit )
		    {
		      wxString foo = wxString::Format( "Site %d\n%s", nn,
				         sit->GetSignal() == EW_SIGNAL_DATA ?"Active":"Inactive" );
		      sit->SetToolTip ( foo );

		      if (svtx)
			{ // generate the plots layer name
			  wxString sitename = wxString::Format("SITE_%d", nn ); 

			  if ( vview->GetSoloId() != 0 )
			    {
			      svtx->setSiteViewable((SITE)nn, (mysite == nn) ); 
			    }
			  else // just use the info from the svt 
			    {
			      svtx->setSiteViewable((SITE)nn, sit->GetValue() ); 
			    }
			}
		    } 
		}
	      ddoc->UpdateAllViews(); // update after all these changes
	    }
	}
    }
  //event.Skip();
}


/** OnFind event handler
    a standard service for the exView, when the view is the 
    focused view, it may use this event handler to do view
    specific searching
 */
void SVView::OnFind(wxFindDialogEvent& event) 
{
  event.Skip();
  SVSheet *pSheet = GetGrid();
  
  if(pSheet == NULL)
  {
    return;
  }

  pSheet->OnFind(event);

}



/** Changes the string in an AUI tab
    @param str string to display in tab
 */
void SVView::ChangeAuiTitle( const wxString &str ) ///< for aui gui changes
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(GetEditor());
      if ( page >= 0 )
	{	
	  ctrl->SetPageText ( page, str );
	}
    }
}

/** Changes the bitmap in an AUI tab
    @param whichicon  icon index to display in tab
 */
void SVView::ChangeAuiBitmap( ewViewIcons whichicon )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex( GetEditor() );
      if ( page >= 0 )
	{
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch ( whichicon )
	    {
	    case EwIconRegular : m_bitmap = wxBitmap( eye_xpm); break; // sv_cell ); break;
	    default : break;
	    }
	  if ( !m_bitmap.IsOk() ) 
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  ctrl->SetPageBitmap ( page, m_bitmap );
	}
    }
}

 
//   ####    #####    ##     ####   #    #    #       ##    #####   #       ######
//  #          #     #  #   #    #  #   #     #      #  #   #    #  #       #
//   ####      #    #    #  #       ####      #     #    #  #####   #       #####
//       #     #    ######  #       #  #      #     ######  #    #  #       #
//  #    #     #    #    #  #    #  #   #     #     #    #  #    #  #       #
//   ####      #    #    #   ####   #    #    #     #    #  #####   ######  ######


int SVAdapter::SSRowToCache(int ss_row)
{
  return ss_row; //+1;
}
int SVAdapter::SSColToCache(int ss_col)
{
  return ss_col;
}
int SVAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return cache_row; //-1;
}
int SVAdapter::CacheColToObj(int cache_col)
{
  return cache_col;
}


/** SVTable is the data interface for SV editor */

SVTable::SVTable( SVView *view ) 
  : LTXSheetCacheTable(), 
    m_view(view),
    m_site (NO_SITES)                // site to view  
{
  CacheTableWx *cacheTable = new CacheTableWx();
  SetCacheTablePtr(cacheTable);

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    SetConfigAccess(frame->GetConfigAccess());
  }

  LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
  myattrp->SetGridTablePtr(this);
  SetAttrProvider( myattrp, true );

  SVAdapter *adapter = new SVAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);

  int nn = 0;
  SetUserColumnWidth( 1, 200 ); // make col 0 wider 125451
  for ( nn=1; nn<1000; nn++)
    SetUserColumnWidth( nn, 150 );
 
}

/** SVTable destructor */
SVTable::~SVTable() 
{
    m_view = nullptr;

    auto cacheTable = GetCacheTablePtr();
    if (cacheTable != nullptr)
    {
        delete cacheTable;
        cacheTable = nullptr;
    }

  SVAdapter *adapter = GetAdapter();
  if (adapter != nullptr)
  {
      delete adapter;
      adapter = nullptr;
  }
}
   

void SVTable::ApplyColumnWidths()
{
  wxArrayInt userColWidths = GetUserColumnWidths();
  int last_recorded_col = userColWidths.GetCount();
  UnisonSheet * sheet = (UnisonSheet*)GetView(); 
  if(sheet == NULL){return;}

  sheet->BeginBatch();
  int num_cols = GetNumberCols();
  int col = 0;
  
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols && col < last_recorded_col; col++)
    {
      if(userColWidths[col] > -1)
	{
	  sheet->SetColWidth(col, userColWidths[col]);
	}
      else
	{
	  // this call can take a REALLY long time 
          // when the number of rows goes really big, then really small.

	  // sheet->AutoSizeCol(col, false);
	}
    }
  
  // auto size what's left
  for( ; col < num_cols; col++)
    {
      sheet->AutoSizeCol(col, false);
    }
  
  sheet->EndBatch();
}

 
void SVTable::Rebuild(bool redrawTable)
{    
   ApplyColumnWidths(); 
   FlushCache();
   UpdateSheetRowsCols(wxSHEET_UpdateAll);		  
  
  // keep this upt to date with any possible configuration changes
  //   freeDefaultCell(0);
  //   freeDefaultCell(1);
  //   m_default_cell = makeDefaultCell(0);
  //   m_insensitive_default_cell = makeDefaultCell(1);
  
  if(redrawTable)
    {
      UnisonSheet *sheet = (UnisonSheet*)GetView();
      sheet->Refresh();
    }
}

void SVTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
    {
      cacheTable->Zap();
    }
}

/** GetNumberRows 
    @bug this does not appear to be called after it is
    connected up to a sheet!!!! 
    @return should return number of rows if there is a valid stack, or
    100 if ther is not.
*/

int SVTable::GetNumberRows() 
{
  if (m_view)
    {
      svTransport *svt = m_view->GetData();
      if (svt)
	{
	  if ( svt->maxDimension1() == 0 ) // num of sv dims == 1, then make the rows be in the indexes
	    {
	      return ( svt->maxDimension0() == 0) ? 1 : svt->maxDimension0();  
	    }
	  else // rotate axes
	    {
	      return ( svt->maxDimension1() == 0) ? 1 : svt->maxDimension1();  
	    }
 	}
    }
  return 10;
}

int SVTable::GetNumberCols() 
{
  if (m_view)
    {
      svTransport *svt = m_view->GetData();
      if (svt)
	{
	  if ( svt->maxDimension1() == 0 ) // num of sv dims == 1, then make the rows be in the indexes
	    {
	      return ( svt->maxDimension1() == 0) ? 1 : svt->maxDimension1();  
	    }
	  else  
	    {
	      return ( svt->maxDimension0() == 0) ? 1 : svt->maxDimension0();  
	    }
	}
    }
  return 10;
}

void SVTable::RefreshTable() 
{  
  GetView()->Refresh(); // force redraw on grid???
}

void SVTable::SetValue( const wxSheetCoords& coords, const wxString &str ) 
{
  //  wxLogMessage(wxT("SVTable::SetValue(row%d, col%d,`%s`) "), coords.GetRow(), coords.GetCol(), str.c_str() );
   if ( coords.GetRow() > -1 && coords.GetCol() > -1 && m_view )
    {
      int cc = coords.GetCol();
      int rr = coords.GetRow();
 
      svTransport *svt = m_view->GetData(); // get transport object
      if(svt)
	{
	  if ( svt->maxDimension1() == 0 ) // num of sv dims == 1, then make the rows be in the indexes
	    {
	      rr = coords.GetCol();
	      cc = coords.GetRow();
	    }
	  SV_TYPE st = svt->getType(); // what to convert the string to 
	  SITE site = ACTIVE_SITES; // i.e. do all visible sites
	  switch ( st )
	    {
	    case SV_ENUM :
	    case SV_INT :
 	    case SV_PIN : // may have to convert pinname to pgid, but how would we know.
	      {
		long tint = 0;
		if ( str.ToLong(&tint) )
		  svt->setInt ( site, rr, cc, tint );
	      }
	      break; // int conversion
	    case SV_BOOL :
	      {
		bool tint = false;
		if ( str.CmpNoCase("True") == 0 ) tint = true;
		if ( str.CmpNoCase("T") == 0 ) tint = true;
		if ( str.CmpNoCase("1") == 0 ) tint = true;
		svt->setBool ( site, rr, cc, tint );
	      }
	      break; // int conversion
	    case SV_UINT :
	      {
		unsigned long tu = 0;
		if ( str.ToULong(&tu) )
		  svt->setUnsigned ( site, rr, cc, tu );
	      }
	      break; // uint conversion
	    case SV_FLOAT:
	      {
		double tf = 0.0;
		if ( str.ToDouble(&tf) )
		  svt->setFloat ( site, rr, cc, tf );
	      }
	      break; // double conversion
	    case SV_STRING:   
	    case SV_OBJECT:
	      svt->setString ( site, rr, cc, str.c_str() );
	      break; // no conversion
	    }
	  
#if 0 
	  // wanna see the contents of the transport ???
	  if (svt)
	    {
	      char fbuff[66666];
	      memset ( fbuff, 0, sizeof (fbuff));
	      svt->DebugDump(fbuff);
	      wxLogMessage(wxT("changed data = %s"), fbuff ); 
	    }
#endif

	  SVView *vview = GetSVView(); // and prep to write it back
	  if ( vview ) // need the view to get the doc
	    {
	      IdeDebugDocument *ddoc = (IdeDebugDocument*) vview->GetDocument();
	      if (ddoc)  // need the doc to get the proci
		{
		  if ( ddoc->GetCDSerial() == svt->getSerialNumber() )  // DO NOT WRITE BACK old data!
		    {
		      debuggerProcessInterface *proci = ddoc->GetProcI();
		      if (proci) // need the proci to set ptr to writ back
			{
			  // wxLogMessage(wxT("SVTable::SetValue() svt=0x%X "), (int)svt );  
			  proci->setWriteSV ( svt );
			}
		    }
		  else wxLogMessage(wxT("Warning : Can not write Unison Variable data from a previous context.")  ); 
		}
	    }

	  // tell the m_svtable to update
	  Rebuild ();
	}
    }
}

wxString SVTable::GetValue( const wxSheetCoords& coords ) 
{
  wxString mee;
  
  if ( coords.GetRow() == -1 ) // do header row
    {
      if (coords.GetCol() < 0 )
	mee = " ";
      else 
	mee = wxString::Format ("%d", coords.GetCol() ); 
      return mee;
    }
  if ( coords.GetCol() == -1 )
    {
      mee = wxString::Format ("%d", coords.GetRow() ); 
      return mee;
    }
  if (m_view)
    {
      svTransport *svt = m_view->GetData();
      if(svt)
	{
	  static char buffer[1024];
	  buffer[0] = '\0';
 	  // determine site(s)
	  
	  if ( svt->maxDimension1() == 0 ) // 127230 fix SV2D display and retain 1D bad habits
	    svt->getAnyString ( buffer, ACTIVE_SITES, coords.GetCol(), coords.GetRow());
	  else 
	    svt->getAnyString ( buffer, ACTIVE_SITES, coords.GetRow(), coords.GetCol());
	  mee = wxString::Format ("%s", buffer );
	  //  fprintf ( stderr, "svtTable::GetValue(%d,%d) `%s` returns %d\n",
	  //    coords.GetRow(), coords.GetCol(), mee.c_str(), got  );    
//    wxLogMessage(wxT("SVTable::GetValue(%d,%d) md1=%d as `%s`) "),
// 		coords.GetRow(), coords.GetCol(), svt->maxDimension1(),  mee.c_str() );
	  return mee;
	}
      else mee = "";
    }
  else mee = "";
  
  return(mee); 
}

wxSheetCellAttr SVTable::GetAttr( const wxSheetCoords &coords, wxSheetAttr_Type kind) 
{
  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      SVView *vview = GetSVView(); // and prep to write it back
      if ( vview &&m_view ) // need the view to get the doc
	{
	  svTransport *svt = m_view->GetData(); // get transport object
	  IdeDebugDocument *ddoc = (IdeDebugDocument*) vview->GetDocument();
	  if (ddoc && svt) // need the doc to get the proci
	    {
	    }
	}
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

void SVTable::makeCell( int grid_row, int grid_col )  
{
  wxSheetCellBuilder builder(GetConfigAccess());
  CacheCellWx *cell = NULL;
  SVAdapter *adapter = GetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  SVView *vview = NULL; // collect some pointers 
  IdeDebugDocument *ddoc = NULL;
  svTransport *svt = NULL;
   
  if ( cacheTable == NULL || adapter == NULL ) return;

  if ( m_view ) svt = m_view->GetData(); // get transport object
  vview = GetSVView(); 
  if ( vview) ddoc = (IdeDebugDocument*) vview->GetDocument();
 
  int cache_row = adapter->SSRowToCache(grid_row);
  int cache_col = adapter->SSColToCache(grid_col);
  int obj_row = adapter->CacheRowToObj(cache_row);

  if( grid_col < 0 || grid_row < 0 ) return; // not in the sheet
  // if( cache_col < 0 || cache_row < 0 ) return; // not in the sheet
  
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  

  {
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup( "??" ) ));
    
    // 126393 clue them that this feature is not available
    // this will have to be removed once the string write 
    // service has been completed.
    if (svt && svt->getType() == SV_STRING ) 
      {
	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
	builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
      }
    
    // data that is no longer in context is not editable.
    if ( ddoc && svt && ddoc->GetCDSerial() != svt->getSerialNumber() )
      {
	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
	builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
      }
  }
  
  cell = builder.MakeCacheCell();
  if (cell) // was THIS what was causing the random crashes ????
    cacheTable->SetCell(cell, cache_row, cache_col);
}

 


// =============================================================================
// funSite - a functional site control, with added popup menu support 4-24-09
// =============================================================================
IMPLEMENT_DYNAMIC_CLASS ( funSite, svSite )

BEGIN_EVENT_TABLE( funSite, svSite )
    EVT_CONTEXT_MENU ( funSite::OnContext )
    EVT_MENU         ( IDE_POPUP_SITE_ALL, funSite:: OnCommand )
    EVT_MENU         ( IDE_POPUP_SITE_THIS, funSite:: OnCommand )
    EVT_MENU         ( IDE_POPUP_SITE_SOLO, funSite:: OnCommand )
    EVT_MENU         ( IDE_POPUP_SITE_CLEAR, funSite:: OnCommand )
END_EVENT_TABLE()

// Default constructor.
funSite::funSite() : svSite(), m_cflag (0)
{
}

funSite::funSite( wxWindow* parent, // Constructor, creating and showing a toggle.
                  wxWindowID id,
                  const wxString& label,
                  const wxPoint& pos,
                  const wxSize& size,
                  signed int style,
                  const wxValidator& val )
  : svSite ( parent, id, label, pos, size, style, val ), m_cflag (0)
{
}

funSite::~funSite()  //Destructor, destroying the toggle.
{
  // were good.
}

void funSite::SetFlag(signed int value)
{
  m_cflag = value;
}
signed int funSite::GetFlag()
{
  return m_cflag;
}

void funSite::ClearFlag()
{
  m_cflag = 0;
}

void funSite::OnContext( wxContextMenuEvent &event )
{
  // tag instigator site, since this information is not
  // transmitted thru the command event.
  SetFlag ( event.GetId() );
  
  wxPoint point = event.GetPosition();
  if (point.x == -1 && point.y == -1)  // If from keyboard
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else
    {
      point = ScreenToClient(point);
    }
  
  wxMenu* popupMenu = new wxMenu;
  if (popupMenu)
    {
      popupMenu->Append( IDE_POPUP_SITE_ALL,   "Select All Sites" );
      popupMenu->Append( IDE_POPUP_SITE_THIS,  "Select Only This Site" );
      popupMenu->Append( IDE_POPUP_SITE_SOLO,  "Solo This Site" );
      popupMenu->Append( IDE_POPUP_SITE_CLEAR, "Clear All Sites" );
      PopupMenu( popupMenu, point );
    }
}

void funSite::OnCommand( wxCommandEvent &event)
{
  SVView *viewx = (SVView*)GetContext();
  
#ifdef SVDEBUG 
   wxLogMessage(wxT("funSite::OnCommand(%d) v=0x%X"), (int)event.GetId(), (int)viewx );
#endif

  switch (event.GetId())
    {
    case IDE_POPUP_SITE_ALL:
      if (viewx) viewx->SetMenuAllSites (true); // for site popup support 4-24-09
      break;
    case IDE_POPUP_SITE_THIS:
      if (viewx) viewx->SetMenuAllSites (true, true ); // for site popup support 4-24-09
      break;
    case IDE_POPUP_SITE_SOLO:
      if (viewx) viewx->SetMenuSolo(); // for site popup support 4-24-09
      break;
    case IDE_POPUP_SITE_CLEAR :
      if (viewx) viewx->SetMenuAllSites (false); // for site popup support 4-24-09
      break;
    default :
      break;
    }
  event.Skip();
}


//class SVSheet:: public UnisonSheet 127121 popup menu actions

SVSheet::SVSheet(wxWindow *parent, 
		 wxWindowID id,
		 const wxPoint& pos,
		 const wxSize& size,
		 signed int style,
		 const wxString& name) 
  : UnisonSheet (parent,id,pos,size,style,name)
{
  Connect(wxID_ANY, wxEVT_SET_FOCUS, wxFocusEventHandler(SVSheet::OnFocusWindow), NULL,this);//AA.      
}

SVSheet::~SVSheet()
{
}

void SVSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  if( eventWindow == NULL ) return; 
  
  wxMenu menu (_T("Operations"));
  menu.Append( IDE_POPUP_SV_CLEAR, _T("Clear"));
  menu.Append( IDE_POPUP_SV_COPY, _T("Copy"));
  eventWindow->PopupMenu(&menu, pos.x, pos.y);
}

void SVSheet::OnCellRightDown( wxSheetEvent& ev ) // popup
{
  // wxLogMessage( wxT("SVSheet::OnCellRightDown") ); 
  wxWindow *ewin = ev.GetEventWindow();
  //wxPoint point = ev.GetPosition();
  wxPoint spoint = ev.GetScrolledPosition();
  wxSheetCoords coords = ev.GetCoords();

  // hmmm. using ShowContextMenu unqualified makes the tool core... why?
  SVSheet::ShowContextMenu(ewin, spoint, coords);
}

void SVSheet::MenuCommand (wxCommandEvent &event ) // commands
{
  // printf (" SVSheet::MenuCommand(%d)\n", event.GetId() );  
  IdeBreakpointDocument *docx = NULL; // get doc for ewView  
  switch ( event.GetId() )
    {
    case IDE_POPUP_SV_CLEAR :
      {
	if ( HasSelection() ) // is something selected? clear that!
	  {
	    wxSheetSelection *dis = GetSelection(); // get the selection from the wxSheet
	    if (dis)  // watchout that the area doesnt include the labels as coordinates, see below...
	      {
 		// note wxSheetSelection::GetNumberRows() returns the rows in the sheet
		// note wxSheetSelection::GetNumberCols() returns the rows in the sheet
		//   this (i believe) is so all selection areas can be interrogated.
		// note wxSheetSelection::GetCount() is for the number of selection blocks  
		//  in the selection, an enterprising engineer could iterate thru them... 
		// we will only support  1 (rectangular) block in Unison 1.0

		const wxSheetBlock block = dis->GetBoundingBlock();
		// wxLogMessage( wxT("SVSheet::MenuCommand() copy selection is %d,%d to %d,%d"),
		//    block.GetTop(), block.GetLeft(), block.GetBottom(), block.GetRight() ); 
 
		// note : if the row or column heading is used to select rows ( or columns)
		// the bounding box has 1 added to the max value for that dimension
		// this ruins some otherwise perfect calculations :(

		SVTable *table = (SVTable*)GetTable();
		if (table)
		  {
		    int rr= 0, row=0, cc=0, col = 0; // rows and cols...
		    rr = block.GetBottom() - block.GetTop()+1;
		    cc = block.GetRight() - block.GetLeft()+1;
 
		    // cap for selecting by row/col headers debacle
		    if ( rr > dis->GetNumberRows() ) rr = dis->GetNumberRows();
		    if ( cc > dis->GetNumberCols() ) cc = dis->GetNumberCols();
 		    for ( row=0; row<rr; row++)
		      {
			for ( col=0; col<cc; col++)
			  {
			    wxSheetCoords foo( row + block.GetTop(), col + block.GetLeft() );
			    table->SetValue(foo, "0");
			  }
		      }
		    ClearSelection(); // and clear 
		  }
	      }
	  }
	else // see if a cell is there
	  {
	    const wxSheetCoords cursorCell = GetGridCursorCell();
	    // wxLogMessage( wxT("SVSheet::MenuCommand() cell is %d,%d"), cursorCell.m_row, cursorCell.m_col  ); 
	    SVTable *tablec = (SVTable*)GetTable();
	    if (tablec)
	      tablec->SetValue( cursorCell, "0");
	  }
      }
      break;
    case IDE_POPUP_SV_COPY :
      {
	wxString mycontents;
	if ( HasSelection() ) // is something selected? clear that!
	  {
	    wxSheetSelection *dis = GetSelection(); // get the selection from the wxSheet
	    if (dis)  // watchout that the area doesnt include the labels as coordinates....
	      {
		const wxSheetBlock block = dis->GetBoundingBlock();
		SVTable *table = (SVTable*)GetTable();
		if (table)
		  {
		    int rr= 0, row=0, cc=0, col = 0; // rows and cols...
		    rr = block.GetBottom() - block.GetTop()+1;
		    cc = block.GetRight() - block.GetLeft()+1;
		    if ( rr > dis->GetNumberRows() ) rr = dis->GetNumberRows();
		    if ( cc > dis->GetNumberCols() ) cc = dis->GetNumberCols();
 		    
		    for ( row=0; row<rr; row++)
		      {
			for ( col=0; col<cc; col++)
			  {
			    wxSheetCoords foo( row + block.GetTop(), col + block.GetLeft() );
			    mycontents.Append ( table->GetValue(foo) );
			    mycontents.Append ( "\t" ); // tabs separate cols
			  }
			mycontents.Append ( "\n" ); // newlines separate rows
		      }
		  }
	      }
	  }
	else // go after the unselected cell
	  {
	    const wxSheetCoords cursorCell = GetGridCursorCell();
	    // wxLogMessage( wxT("SVSheet::MenuCommand() copy cell is %d,%d"), cursorCell.m_row, cursorCell.m_col );
 	    SVTable *tablec = (SVTable*)GetTable();
	    if (tablec)
	      {
		SelectCell( cursorCell, false, true );
		mycontents.Append ( tablec->GetValue(cursorCell) );
	      }
	  }
	
	// now stuff this into the paste buffer
	if(wxTheClipboard->Open())
	  { 
	    // This data objects are held by the clipboard,  
	    // so do not delete them in the app. 
	    wxTheClipboard->SetData( new wxTextDataObject( mycontents ) ); 
	    wxTheClipboard->Close(); 
	  }
      }
      break;
    default :
      event.Skip();
      break;
    } 
  event.Skip();
}

void SVSheet::OnFocusWindow( wxFocusEvent &  ) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  frame->SetStatusText("SVSheet::OnFocusWindow");

  SVTable* pTable = (SVTable*)GetTable();
  ewView *viewx = pTable->GetSVView();
  if ( viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	{
	  edm->ActivateView( viewx, true ); 
	}
    }
}

void SVSheet::OnFind(wxFindDialogEvent& event) // find event handlers
{
  event.Skip();

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog(); 

  wxString strInfo = "";
  bool bFind = FindHelper::OnFindInSheet(event, this, strInfo );
  if( frame )
    frame->UnisonStatusText(strInfo);

  if(!bFind)
  {
    dlg->SetInfoString(strInfo);
  }
}
      

