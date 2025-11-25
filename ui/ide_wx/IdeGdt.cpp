/////////////////////////////////////////////////////////////////////////////
// Name:        IdeGdt.cpp
// Purpose:     GDT diagram and sheet panels
// Author:      Val Greene
// Licence:	wxWindows Licence
// Date:        Apr 6, 2007
/////////////////////////////////////////////////////////////////////////////
#define GDTBUFSIZ 1024*8

#ifndef IDEGDT_H
#include "IdeGdt.h"
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#include <wx/numdlg.h>
#include <wx/tokenzr.h>
#include <wx/clipbrd.h>       // wxClipboard


// these classes are in GdeGdtGraphics.cpp
class expat_gdt_parser;
class dc_elem;
class elem_list;
class dc_picture;
class picture_list;
class control;
class control_list;


/** class GdtDataSource is an interface to the 
    shared memory property data
*/  
GdtDataSource::GdtDataSource() 
  : wxGridTableBase()
{
  int nn=0, ii=0;
  for ( ii=0; ii<SC_ROWS; ii++)
    for ( nn=0; nn<SC_COLS; nn++)
      m_stupidCache[ii][nn] = NULL;
}

GdtDataSource::~GdtDataSource()
{
  int nn=0, ii=0;
  for ( ii=0; ii<SC_ROWS; ii++)
    for ( nn=0; nn<SC_COLS; nn++)
      if ( m_stupidCache[ii][nn] != NULL )
	{
	  delete m_stupidCache[ii][nn];
	  m_stupidCache[ii][nn] = NULL;
	}
}

int GdtDataSource::GetNumberRows() { return SC_ROWS; }
int GdtDataSource::GetNumberCols() {  return SC_COLS; }

bool GdtDataSource::IsEmptyCell(int row, int col) 
{ 
  if (row >= 0 && row < SC_ROWS && col >= 0 && col < SC_COLS )
    if( m_stupidCache[row][col] != NULL )
      return FALSE;
  return TRUE; 
}

wxString GdtDataSource::GetValue(int row, int col) 
{
  if (row >= 0 && row < SC_ROWS && col >= 0 && col < SC_COLS )
    if( m_stupidCache[row][col] != NULL )
      return ( wxString( m_stupidCache[row][col] ) );
  
  return wxEmptyString;
}

void GdtDataSource::SetValue(int row, int col, const wxString& value) 
{
  if (row >= 0 && row < SC_ROWS && col >= 0 && col < SC_COLS )
    {
      if ( m_stupidCache[row][col] != NULL ) // clear it 
	{
	  delete m_stupidCache[row][col];
	  m_stupidCache[row][col] = NULL;
	}    
      if (!value.IsNull())
	{
	  m_stupidCache[row][col] = new char[ value.Length()+1];
	  strcpy ( m_stupidCache[row][col], value.ToAscii() );               
	}
    }
}

wxString GdtDataSource::GetTypeName(int , int ) 
{
  return "wxString";
}





BEGIN_EVENT_TABLE( GdtDiagram, wxScrolledWindow)
  EVT_MOUSE_EVENTS( GdtDiagram::OnMouseEvent)
  EVT_SET_FOCUS( GdtDiagram::OnFocusWindow)  // who has the focus?
END_EVENT_TABLE()


/** class GdtDiagram is a gdt block diagram implementation    
*/
 
GdtDiagram::GdtDiagram(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style) 
  : wxScrolledWindow( parentw, wxID_ANY, pos, size, style), 
    m_view (vv),
    m_controls(NULL),
    m_pictures(NULL),
    m_instrument(),
    m_pmap(),
    m_history(),
    m_revision(),
    m_scale(1.0)
{
  m_controls = new control_list;
  m_pictures = new picture_list;
  //nope, this didnt do it... SetVirtualSize ( wxSize(900,800) );
}

GdtDiagram::~GdtDiagram()
{
  delete m_controls;
  m_controls = NULL;
  delete m_pictures;
  m_pictures = NULL;
}

void GdtDiagram::OnFocusWindow( wxFocusEvent &event  )  // focus 
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  ewView *viewx = GetView();
  if ( viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	{
	  edm->ActivateView( viewx, true ); 
 	  wxLogMessage( wxT("GdtDiagram::OnFocusWindow(%s) %s (%s), Activated view. "),
 			(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
 			eventobject ? (eventobject->GetName().IsEmpty() ?
 				       "None" : eventobject->GetName().c_str()) : "nix",
 			eventobject ? eventobject->GetClassInfo()->GetClassName(): "None"
 			);
	}
	else wxLogMessage( wxT("GdtDiagram::OnFocusWindow() ewDocManager is NULL ") );
    }
	else wxLogMessage( wxT("GdtDiagram::OnFocusWindow() ewView is NULL ") );
}

void GdtDiagram::OnDraw(wxDC &dc) 
{
  int nn = 0;	
  if (m_pictures) 
  { 
    dc.SetUserScale ( m_scale, m_scale );
    for (nn = 0; nn < m_pictures->get_num(); nn++)
      {
		if ( m_pictures->get_picture(nn))	
		{
			m_pictures->get_picture(nn)->render(&dc);	
	      //  wxLogMessage( wxT("GdtDiagram::OnDraw() render pic[%d] %d elems"), nn,  m_pictures->get_picture(nn)->get_num() );
		}	
      }
  }
}


bool GdtDiagram::LoadDiagram (const wxString &filename )  ///< load the diagram definition xml file 
{ 
  if (filename.IsEmpty()  ) 
  {	
	wxLogMessage( wxT("Error can not load gdt file, input conditions are insufficent") );
	return false;
  }

  expat_gdt_parser *gHandler = new expat_gdt_parser (this);

  // Arbitrary-sized buffer for holding a block of the file while we're parsing.
  char buf[GDTBUFSIZ];
  
  // Create and initialise an instance of the parser.
  XMLParser parser(gHandler);
  parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
  parser.EnableElementHandler();
  parser.EnableCharacterDataHandler();
  
  // Load the gdt XML file.
  FILE* fh = fopen(filename.c_str(), "r");
  if ( fh )
  {
	bool atEnd = false;
	size_t nRead = 0;
	while (!atEnd)
	{
		// Read a block from the XML file and pass it to the parser.
		nRead = fread(buf, 1, GDTBUFSIZ, fh);
		atEnd = feof(fh);
		parser.Parse(buf, nRead, atEnd);
	}
	fclose(fh);
   }
   else 
	wxLogMessage( wxT("Error can not open gdt file `%s` for reading."), filename.c_str()  );	
      
  delete gHandler;

  return true; // false;
}

void GdtDiagram::OnMouseEvent(wxMouseEvent&  ) { }

void GdtDiagram::set_data ( wxstring_list *info )
{
	if (info) 
	{
	if (info->get_len(DIA_INSTRUMENT) > 0 ) 
		m_instrument =  info->get_str(DIA_INSTRUMENT);
	if (info->get_len(DIA_PINMAP) > 0 ) 
		m_pmap =  info->get_str(DIA_PINMAP);
	if (info->get_len(DIA_HISTORY) > 0 ) 
		m_history =  info->get_str(DIA_HISTORY);
	if (info->get_len(DIA_REVISION) > 0 ) 
		m_revision =  info->get_str(DIA_REVISION);
	}
}

void GdtDiagram::manifest_controls()
{
  int nn = 0, maxc = 0;
  control_list *cxl = get_controls();
  control* cx = NULL;

  if ( cxl )
    {
      maxc = cxl->get_last() + 1;
      for ( nn=0; nn<maxc; nn++)
	{
	 cx = cxl->get_control(nn);
	 if (cx) 
	   {
	     cx->manifest_control ( this, NULL, NULL );
	   }
	}
    }
 // refresh_controls();
}



BEGIN_EVENT_TABLE( GdtSheet, wxGrid)
  EVT_MOUSE_EVENTS( GdtSheet::OnMouseEvent)
  EVT_SET_FOCUS(  GdtSheet::OnFocusWindow)  // who has the focus?
END_EVENT_TABLE()


/** class GdtSheet is the spreadsheet view of a 
    GDTs properties */
GdtSheet::GdtSheet(ewView *vv, wxWindow *frame, const wxPoint& pos, const wxSize& size, signed int style)
  : wxGrid(frame, wxID_ANY, pos, size, style),
    m_view (vv)
{
}

void GdtSheet::OnDraw(wxDC& dc) 
{
  if (m_view)
    m_view->OnDraw(& dc);
}

void GdtSheet::OnMouseEvent(wxMouseEvent& ) 
{
  if (!m_view)
    return;
}

void GdtSheet::OnFocusWindow( wxFocusEvent &  ) 
{
  ewView *viewx = GetView();
  if ( viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	{
	  edm->ActivateView( viewx, true ); 
	}
    }
}
   


/** class GdtView is specialized, in that it contains 2 viewing 
    containers that can be swapped(split?) (diagram and spreadsheet)
*/
// class GdtView:: public ewView
//   DECLARE_DYNAMIC_CLASS(GdtView)
//   wxWindow  *m_frame; ///< pointer to the parent wxWindow object
//   GdtDiagram *m_diagram;   ///< pointer to the diagram window
//   GdtSheet *m_sheet;   ///< pointer to the sheet window
//   ewViewIcons m_current_icon; ///< current icon being used
//   int m_primary_view; ///< which view, diagram or sheet is being viewed.
//  public:  

IMPLEMENT_DYNAMIC_CLASS( GdtView, ewView)

  GdtView:: GdtView() 
    : ewView(), 
      m_frame(NULL), 
      m_diagram(NULL), 
      m_sheet(NULL), 
      m_current_icon(EwIconBlack),
      m_primary_view(0)
{
}

GdtView::~GdtView() 
{
  SetWindow(NULL); 
  m_frame = NULL;
  m_diagram = NULL;
  m_sheet = NULL;
}

bool GdtView::OnCreate(ewDocument *doc, signed int  ) 
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

  wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if (farm && doc)
    {
      m_frame = farm;
      // Q: if we stuff two things into a view, will we need a sizer or
      // some other containment vessel for them ??
#if 0
     m_sheet = new GdtSheet( this, farm, wxDefaultPosition, wxDefaultSize, 0 );
      if (m_sheet)
	{
	  m_sheet->Hide(); // shhh its hiding...
	}
#endif

      m_diagram = new GdtDiagram( this, farm, wxDefaultPosition, wxDefaultSize, 0 ); 
      if (m_diagram)
	{
	  m_primary_view = 0; 
	  SetWindow(m_diagram); 
	  wxString title;
	  doc->GetPrintableName(title);
	  farm->AddPage( m_diagram, title, addpageselect ); 

	  // get doc stats... and pick the right icon, fake it for now...
	  ChangeAuiBitmap( EwIconRegular ); 

	  return true; // success
	}
    }
   return false; // didnt work
}


wxWindow *GdtView::GetEditor()
{
  if (m_primary_view > 0 ) return m_sheet;
  else return m_diagram;
}

void GdtView::OnDraw(wxDC * ) 
{
//  if (m_primary_view == 0 )
//    m_diagram->OnDraw(dc); 
}

void GdtView::OnUpdate(ewView * , wxObject * ) 
{
}

bool GdtView::OnClose(bool deleteWindow ) 
{
  if (!GetDocument()->Close())
    return false;

  Activate(false);
 
  if (deleteWindow)
  { 
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
    //  fprintf ( stderr, "Gdtiew::OnClose(%d) ctrl  = %X\n", (int)deleteWindow, ctrl );
    if ( ctrl && GetWindow() != NULL )
      {
	int page = ctrl->GetPageIndex( GetEditor() );
	//fprintf ( stderr, "GdtView::OnClose(%d) page = %d\n", (int)deleteWindow, page );
	if ( page >= 0 )
	  {
	    ctrl->DeletePage(page);
	    SetWindow(NULL);
	    return true;
	  }
	// delete m_frame;
	// m_frame = NULL;
      }
  }
  return true;
}


void GdtView::ChangeAuiTitle( const wxString &str ) ///< for aui gui changes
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

void GdtView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
  if ( m_current_icon == whichicon ) return;  // only call on changes
  
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(GetEditor());
      if ( page >= 0 )
	{
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch ( whichicon )
	    {
	    case EwIconRegular: m_bitmap = wxBitmap(tab_regular_xpm); break;
	    case EwIconModified : m_bitmap = wxBitmap(tab_modified_xpm ); break;
	    case EwIconReadOnly : m_bitmap = wxBitmap(tab_readonly_xpm ); break;
	    case EwIconCaution : m_bitmap = wxBitmap(tab_caution_xpm ); break;
	    case EwIconBlack : m_bitmap = wxBitmap(tab_black_xpm ); break;
	    case EwIconGreen : m_bitmap = wxBitmap(tab_green_xpm ); break;
	    case EwIconBlue : m_bitmap = wxBitmap(tab_blue_xpm ); break;
	    case EwIconMagenta : m_bitmap = wxBitmap(tab_magenta_xpm ); break;
	    default : break;
	    }
	  if ( !m_bitmap.IsOk() ) 
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  
	  m_current_icon = whichicon;  
	  ctrl->SetPageBitmap ( page, m_bitmap );
	}
    }
}

void GdtView::OnChangeFilename()
{
  if (GetWindow() && GetDocument())
    {
      wxString title;
      GetDocument()->GetPrintableName(title);
      GetWindow()->SetName(title);
      ChangeAuiTitle( title );
    }
}


IMPLEMENT_DYNAMIC_CLASS( GdtDocument, ewDocument)

/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.
    The GdtDocument will talk to the shared memory GDT class to get data for
    the displayed properties.
 */
GdtDocument::GdtDocument() 
  : ewDocument(),
    m_gdtdata(NULL)
{
   m_gdtdata = new GdtDataSource;
}

GdtDocument::~GdtDocument() 
{
  delete m_gdtdata;
  m_gdtdata = NULL;
}

wxInputStream& GdtDocument::LoadObject(wxInputStream& stream)
{
  // clear undo list, if existing object
  ewDocument::LoadObject(stream);
  
  // for now, route this stream into the view - diagram ???
  
  return stream;
}

extern const char * tr_find_file  ( const char *search_paths, const char *filename);

bool GdtDocument::OnOpenDocument(const wxString& objectname)
{
  GdtView *view = (GdtView *)GetFirstView();
 
  // now that its an object, it will pass in an object name
  // which will have to be converted to a file name to 
  // get to the diagram definition files

  wxString filename = objectname;    /// @bug we'll hack the object name into the path...
  filename = filename.Append( ".xml" );
 
//   wxLogMessage( wxT("GdtDocument::OnOpenDocument(%s) full filename %s"),
//   		objectname.c_str(), filename.c_str() );
  
  const char* path_env = getenv( "GDT_PATH" );
  
//   wxLogMessage( wxT("GdtDocument::OnOpenDocument(%s) GDT_PATH = %s"),
//  		objectname.c_str(), path_env?path_env:"NULL" );
  
  const char* file_path = tr_find_file( path_env, filename.c_str() );
  
//   wxLogMessage( wxT("GdtDocument::OnOpenDocument(%s) tr_find_file = %s"),
//   		objectname.c_str(), file_path ? file_path:"NULL" );
  
  if (file_path)
    filename = file_path; 

  if (!view->GetDiagram()->LoadDiagram(filename))  
    return false;
   
  SetFilename(filename, true);
  Modify(false);
  /// SavedYet(true); //we dont save these
  UpdateAllViews();
  return true;
}

bool GdtDocument::IsModified(void) const 
{
  return ewDocument::IsModified();
}

void GdtDocument::Modify(bool modi ) 
{
  ewDocument::Modify(modi);
}
 
