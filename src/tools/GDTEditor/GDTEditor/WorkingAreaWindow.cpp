#include "GDTEditor.h"
#include "GDTEditableControl.h"
#include "GDTOptionsDialog.h"
#include "CustomStateControl.h"
#include "CustomObjectSaveDialog.h"

#include "wx/filedlg.h"
#include "wx/msgdlg.h"

#include <sstream>

// TODO: Remove this window specific code.
// #include <Windows.h>

namespace GDTEditor
{

#define GRID_HIGHLIGHTING_STEP		5
#define GRID_UNVISIBLE_SIZE			10

#define VERTICAL_BUFFER_SIZE		100
#define HORIZONTAL_BUFFER_SIZE		100

BEGIN_EVENT_TABLE( WorkingAreaWindow, wxScrolledWindow )
	EVT_LEFT_DOWN( WorkingAreaWindow::OnMouseLeftButtonDown )
	EVT_RIGHT_DOWN( WorkingAreaWindow::OnMouseRightButtonDown )
	EVT_LEFT_UP( WorkingAreaWindow::OnMouseLeftButtonUp )
	EVT_MOTION( WorkingAreaWindow::OnMouseMotion )
	EVT_MOUSE_CAPTURE_LOST( WorkingAreaWindow::OnMouseCaptureLost )
	EVT_KEY_DOWN( WorkingAreaWindow::OnKeyDown )
	EVT_KEY_UP( WorkingAreaWindow::OnKeyUp )
	EVT_SIZE( WorkingAreaWindow::OnSize )
END_EVENT_TABLE()

WorkingAreaWindow::WorkingAreaWindow( wxWindow *a_pParent, wxWindowID a_ID,
									  const wxPoint &a_Pos, const wxSize &a_Size,
									  signed int a_Style, const wxString &a_strName )
	: wxScrolledWindow( a_pParent, a_ID,a_Pos, a_Size, a_Style, a_strName )
	, m_pEditingEngine( GDT_NULL )
	, m_pTreeView( GDT_NULL )
	, m_pProperties( GDT_NULL )
	, m_pGlobalProperties( GDT_NULL )
	, m_strDialogCurDir( GDT_EMPTY_WX_STRING )
	, m_GridDrawingMode( dot_grid_mode )
	, m_bNew( true )
	, m_bIsSaved( false )
	, m_bIsSaveSucceeded( true )
	, m_strOpenedFilePath( GDT_EMPTY_WX_STRING )
	, m_strOpenedFileName( GDT_EMPTY_WX_STRING )
	, m_bShowGrid( true )
	, m_bCreateCustomMode( false )
	, m_pCustomStateControl( GDT_NULL )
	, m_bSavedNew( true )
	, m_bSavedIsSaved( false )
	, m_strSavedOpenedFilePath( GDT_EMPTY_WX_STRING )
	, m_strSavedOpenedFileName( GDT_EMPTY_WX_STRING )
	, m_iSavedControlsCurrID( 0 )
	, m_iSavedElementsCurrID( 0 )
	, m_iSavedPicturesCurrID( 0 )
	, m_bLockEvents( true )
	, m_bNewCustomControl( true )
	, m_bIsCustomControlSaved( false )
	, m_strSavedCustomControlName( "" )
	, m_bCustomControlSavingLocation( false )
{
	m_strDialogCurDir = wxEmptyString; // wxGetHomeDir();

	Connect( wxEVT_UNSET_CONTROL_EDIT, wxCommandEventHandler( WorkingAreaWindow::OnUnsetControlEdit ) );
}

WorkingAreaWindow::~WorkingAreaWindow()
{
	delete m_pEditingEngine;

	Disconnect( wxEVT_UNSET_CONTROL_EDIT, wxCommandEventHandler( WorkingAreaWindow::OnUnsetControlEdit ) );
}

GDT_EDIT_DOUBLE
WorkingAreaWindow::GetGridSize() const
{
	if( m_pEditingEngine )
		return m_pEditingEngine->getGridSize();

	return 0.0;
}

// Set editable controls tree view object.
void
WorkingAreaWindow::SetTreeView( ControlsTreeView *a_pTreeView )
{
	m_pTreeView = a_pTreeView;
}

// Set editable controls properties object.
void
WorkingAreaWindow::SetProperties( ControlsProperties *a_pProperties )
{
	m_pProperties = a_pProperties;
}

// Set editable object properties.
void
WorkingAreaWindow::SetEditableObjectProp( GDTEditableObject *a_pObject, Editable_Property a_PropType )
{
	if( m_pProperties )
		m_pProperties->SetEditableObject( a_pObject, a_PropType );
}

// Set editable objects properties.
void
WorkingAreaWindow::SetEditableObjectsProp( const GDTEditableObjectsCont_t &a_ObjectsCont, Editable_Property a_PropType )
{
	if( m_pProperties )
		m_pProperties->SetEditableObjects( a_ObjectsCont, a_PropType );
}

// Set editable controls global properties object.
void
WorkingAreaWindow::SetGlobalProperties( ControlsGlobalProperties *a_pGlobalProperties )
{
	m_pGlobalProperties = a_pGlobalProperties;
}

// Set editable controls global properties.
void
WorkingAreaWindow::SetEditableControlsGlobalProp( const GDTEditableControlsCont_t &a_ObjectsCont )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableControls( a_ObjectsCont );
}

// Set editable custom controls global properties.
void
WorkingAreaWindow::SetEditableCustomControlsGlobalProp( const GDTEditableCustControlsCont_t &a_ObjectsCont )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableCustomControls( a_ObjectsCont );
}

// Set editable DC elements global properties.
void
WorkingAreaWindow::SetEditableDCElemsGlobalProp( const GDTEditableDCElemsCont_t &a_ObjectsCont )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableDCElems( a_ObjectsCont );
}

// Set editable DC pictures global properties.
void
WorkingAreaWindow::SetEditableDCPicturesGlobalProp( const GDTEditableDCPicturesCont_t &a_ObjectsCont )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableDCPictures( a_ObjectsCont );
}

// Set editable objects global properties.
void
WorkingAreaWindow::SetEditableObjectsGlobalProp( const GDTEditableObjectsCont_t &a_ObjectsCont )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableObjects( a_ObjectsCont );
}

// Set editable object global properties.
void
WorkingAreaWindow::SetEditableObjectGlobalProp( GDTEditableObject *a_pObject, Editable_Property a_PropType )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetEditableObject( a_pObject, a_PropType );
}

// Delete object data from global properties.
void
WorkingAreaWindow::DeleteDataFromGlobalProp( GDTEditableObject *a_pObject )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->DeleteDataOfObject( a_pObject );
}

// Delete all objects data from global properties.
void
WorkingAreaWindow::DeleteAllDataFromGlobalProp()
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->DeleteAllData();
}

// Select rows of corresponding objects.
void
WorkingAreaWindow::SelectRowsOfObgectsOfGlobalProp( const GDTEditableObjectsCont_t &a_ObjectsCont,
												    bool a_bSelect )
{
	if( m_pGlobalProperties )
		m_pGlobalProperties->SelectRowsOfObgects( a_ObjectsCont, a_bSelect );
}

// Set control representation manager.
void
WorkingAreaWindow::SetControlRepresentationManager( GDTControlRepresentationManager *a_pControlRepresentationManager )
{
	if( m_pEditingEngine )
		m_pEditingEngine->setControlRepresentationManager( a_pControlRepresentationManager );
}

// Get command engine.
CommandEngine*
WorkingAreaWindow::GetCommandEngine()
{
	if( m_pEditingEngine )
		return m_pEditingEngine->getCommandEngine();
	return GDT_NULL;
}

// Get selected objects count.
int
WorkingAreaWindow::getSelectedCount()
{
	if( m_pEditingEngine )
		return m_pEditingEngine->getSelectedCount();

	return 0;
}

// Virtual drawing function.
void
WorkingAreaWindow::OnDraw( wxDC &a_DrawingDC )
{
	wxScrolledWindow::OnDraw( a_DrawingDC );

	if( m_pEditingEngine )
	{
		// Grid drawing.
		if( m_bShowGrid )
		{
			int iGridSize = g_roundToInt( m_pEditingEngine->getGridSize() );
			if( (iGridSize > 0) && m_GridDrawingMode != no_grid_mode )
			{
				// Get size of working area.
				wxSize clientSize = GetVirtualSize();

				wxPen oldPen = a_DrawingDC.GetPen();
				wxBrush oldBrush = a_DrawingDC.GetBrush();

				// Draw grid.
				int iClientWidth = clientSize.GetWidth() + HORIZONTAL_BUFFER_SIZE;
				int iClientHeight = clientSize.GetHeight() + VERTICAL_BUFFER_SIZE;
				int iHorSteps = iClientWidth / iGridSize;
				int iVerSteps = iClientHeight / iGridSize;

				// Set highlighted brush.
				a_DrawingDC.SetBrush( wxBrush( wxColor( 190, 190, 190 ) ) );

				// Highlighted pen.
				wxPen highlightPen = wxPen( wxColor( 190, 190, 190 ) );

				// Simple pen.
				wxPen simplePen = wxPen( wxColor( 0, 0, 0 ) );

				if( m_GridDrawingMode == dot_grid_mode )
				{
					for( int iHor = 0; iHor <= iHorSteps; ++iHor )
						for( int iVer = 0; iVer <= iVerSteps; ++iVer )
						{
							wxPoint gridCoord( iHor * iGridSize, iVer * iGridSize );

							if( ((iHor % GRID_HIGHLIGHTING_STEP) == 0) &&
								((iVer % GRID_HIGHLIGHTING_STEP) == 0) )
							{
								// Set gray pen.
								a_DrawingDC.SetPen( highlightPen );
								// a_DrawingDC.DrawCircle( gridCoord, 1 );
								a_DrawingDC.DrawRectangle( gridCoord.x - 1, gridCoord.y - 1, 3, 3 );
								// Set black pen.
								a_DrawingDC.SetPen( simplePen );
							}
							else if( iGridSize >= GRID_UNVISIBLE_SIZE )
							{
								a_DrawingDC.DrawPoint( gridCoord );
							}
						}
				}
				else if( m_GridDrawingMode == line_grid_mode )
				{
					// Highlight pen.
					wxPen highlightPen = wxPen( wxColor( 0, 0, 0 ), 1, wxSOLID );

					// Simple pen.
					wxPen simplePen = wxPen( wxColor( 0, 0, 0 ), 1, wxDOT );

					for( int iVer = 0; iVer <= iVerSteps; ++iVer )
					{
						if( (iVer % GRID_HIGHLIGHTING_STEP) == 0 )
						{
							a_DrawingDC.SetPen( highlightPen );
							a_DrawingDC.DrawLine( 0, iVer * iGridSize, iClientWidth, iVer * iGridSize );
							a_DrawingDC.SetPen( simplePen );
						}
						else if( iGridSize >= GRID_UNVISIBLE_SIZE )
						{
							a_DrawingDC.DrawLine( 0, iVer * iGridSize, iClientWidth, iVer * iGridSize );
						}
					}

					for( int iHor = 0; iHor <= iHorSteps; ++iHor )
					{
						if( (iHor % GRID_HIGHLIGHTING_STEP) == 0 )
						{
							a_DrawingDC.SetPen( highlightPen );
							a_DrawingDC.DrawLine( iHor * iGridSize, 0, iHor * iGridSize, iClientHeight );
							a_DrawingDC.SetPen( simplePen );
						}
						else if( iGridSize >= GRID_UNVISIBLE_SIZE )
						{
							a_DrawingDC.DrawLine( iHor * iGridSize, 0, iHor * iGridSize, iClientHeight );
						}
					}
				}

				a_DrawingDC.SetPen( oldPen );
				a_DrawingDC.SetBrush( oldBrush );
			}
		}
		// End grid drawing.

		// Editable controls drawing.
		m_pEditingEngine->draw( a_DrawingDC );
		// End editable controls drawing.
	}
}

// Prepare working area to work.
void
WorkingAreaWindow::PreapereToWork()
{
	try
	{
		m_pEditingEngine = new GDTEditingEngine();
		m_pEditingEngine->setWorkingArea( this );
		m_pEditingEngine->newArea();
	}
	catch( std::bad_alloc const& )
	{
	}
}

// For current directory.
void
WorkingAreaWindow::SaveCurrentDirectory( std::string &a_strSaveData )
{
	a_strSaveData.clear();

	std::stringstream ssData;

	// Save current directory.
	ssData << open_current_directory
		   << g_wxStr2stdStr( m_strDialogCurDir )
		   << close_current_directory
		   << std::endl;

	a_strSaveData = ssData.str();
}

void
WorkingAreaWindow::RestoreCurrentDirectory( const std::string &a_strRestoreData )
{
	std::string strData;
	g_getSubString( a_strRestoreData, open_current_directory,
					close_current_directory, 0, strData );

	m_strDialogCurDir = g_stdStr2wxStr( strData );
}

void
WorkingAreaWindow::OnNew( wxCommandEvent &a_Event )
{
	if( !m_pEditingEngine )
		return;

	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	if( m_bCreateCustomMode )
	{
		// Ask about saving if object is changed.
		if( GetSavingCheckerOfCustomControl() )
		{
			switch( OpenSaveQuestionDialog() )
			{
			case wxID_YES:
				OnSave( a_Event );
				break;

			case wxID_NO:
				break;

			case wxID_CANCEL:
				return;

			default:
				break;
			}
		}

		// Uncheck created custom object snap point tools.
		GDTEditFrame *pFrame = static_cast<GDTEditFrame*>( this->GetParent() );
		if( pFrame )
			pFrame->UnsetSnapPoint();

		// Set new area for custom object creation.
		m_pEditingEngine->newAreaForCreateCustomMode();

		// Set scrolling area.
		SetScrollingArea();

		m_bNewCustomControl = true;
		m_bIsCustomControlSaved = false;
		m_strSavedCustomControlName = "";

		// Set title.
		wxString strTitle = Application_Default_Title;
		strTitle += Application_Title_Separator;
		strTitle += Application_Create_Custom_Controls_And_Components_Mode_Title;
		strTitle += _(" New");
		SetApplicationTitle( strTitle );
	}
	else
	{
		if( GetSavingChecker() )
		{
			switch( OpenSaveQuestionDialog() )
			{
			case wxID_YES:
				OnSave( a_Event );
				if( !IsSaveSucceeded() )
					return;
				break;

			case wxID_NO:
				break;

			case wxID_CANCEL:
				return;

			default:
				break;
			}
		}

		m_pEditingEngine->newArea();

		m_bNew = true;
		m_bIsSaved = false;
		m_strOpenedFilePath = GDT_EMPTY_WX_STRING;
		m_strOpenedFileName = GDT_EMPTY_WX_STRING;
		wxString strTitle = Application_Default_Title;
		strTitle += Application_Title_Separator;
		strTitle += Application_New_Title;
		SetApplicationTitle( strTitle );

		// Set scrolling area.
		SetScrollingArea();

		// Update properties.
		SetEditableObjectProp();

		// Disable reload.
		EnableReloadTool( false );

		// Delete all data from global property.
		DeleteAllDataFromGlobalProp();

		// Reset global IDs.
		g_iControlsCurrID = 0;
		g_iElementsCurrID = 0;
		g_iPicturesCurrID = 0;

		// Disable edit menu and tool bars items.
		EnableCopyCut( false );
		// EnablePaste( false );
		EnableDelete( false );
	}
}

void
WorkingAreaWindow::OnOpen( wxCommandEvent &a_Event )
{
	if( m_bCreateCustomMode )
		return;

	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	if( GetSavingChecker() )
	{
		switch( OpenSaveQuestionDialog() )
		{
		case wxID_YES:
			OnSave( a_Event );
			if( !IsSaveSucceeded() )
				return;
			break;

		case wxID_NO:
			break;

		case wxID_CANCEL:
			return;

		default:
			break;
		}
	}

	if( m_pEditingEngine )
	{
		wxFileDialog openDialog( this, _T("Open File"), m_strDialogCurDir, GDT_EMPTY_WX_STRING, _T("XML Files (*.xml)|*.xml"), wxFD_OPEN );

		openDialog.CentreOnParent();
		openDialog.SetDirectory( m_strDialogCurDir );

		if( openDialog.ShowModal() == wxID_OK )
		{
			// Reset global IDs.
			g_iControlsCurrID = 0;
			g_iElementsCurrID = 0;
			g_iPicturesCurrID = 0;

			m_strDialogCurDir = openDialog.GetDirectory();
			m_strOpenedFilePath = openDialog.GetPath();
			m_strOpenedFileName = openDialog.GetFilename();
			std::string strFilePath = g_wxStr2stdStr( m_strOpenedFilePath );
			m_pEditingEngine->load( strFilePath );

			m_bNew = false;
			m_bIsSaved = false;
			wxString strTitle = Application_Default_Title;
			strTitle += Application_Title_Separator;
			strTitle += m_strOpenedFilePath;
			SetApplicationTitle( strTitle );

			// Enable reload.
			EnableReloadTool( true );

			// Clear selection from all objects.
			m_pEditingEngine->clearSelection();

			// Disable edit menu and tool bars items.
			EnableCopyCut( false );
			// EnablePaste( false );
			EnableDelete( false );
		}
	}

	SetFocusIgnoringChildren();
}

void
WorkingAreaWindow::OnSave( wxCommandEvent &a_Event )
{
	if( !m_pEditingEngine )
		return;

	m_bIsSaveSucceeded = true;

	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	// Check create custom mode and call appropriate function for save.
	if( m_bCreateCustomMode )
	{
		if( GetSavingCheckerOfCustomControl() )
		{
			if( m_bNewCustomControl )
			{
				OnSaveAs( a_Event );
			}
			else
			{
				// Catch exception if application has no permission to change global library.
				try
				{
					m_pEditingEngine->saveForCreateCustomMode( m_strSavedCustomControlName, m_bCustomControlSavingLocation );
					m_bIsCustomControlSaved = true;
				}
				catch( ErrorProcessor er )
				{
					wxMessageBox( g_stdStr2wxStr( er.getErrorCode() ) );

					SetFocusIgnoringChildren();

					return;
				}

#ifdef RELOAD_CUSTOMS_TOOL
				// Enable reload customs menu item and tool bar tool.
				EnableReloadCustoms( true );
#else
				ReloadCustomObjectsRepresentations();
#endif
			}
		}
	}
	else
	{
		if( m_bNew )
		{
			OnSaveAs( a_Event );
		}
		else
		{
			if( !GDTEditor::g_isFileWritable( g_wxStr2stdStr( m_strOpenedFilePath ) ) )
			{
				wxMessageBox( _(Err_Permission_For_Save_File) );
				m_bIsSaveSucceeded = false;
				return;
			}
			m_pEditingEngine->save( g_wxStr2stdStr( m_strOpenedFilePath ) );
			m_bIsSaved = true;

			// Enable reload.
			EnableReloadTool( true );
		}
	}

	SetFocusIgnoringChildren();
}

void
WorkingAreaWindow::OnSaveAs( wxCommandEvent &WXUNUSED( a_Event ) )
{
	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	if( m_pEditingEngine )
	{
		// Check create custom mode and call appropriate function for save.
		if( m_bCreateCustomMode )
		{
			std::string strCustObjName = "";
			bool bLocation = false;

			// Open save custom object dialog.
			CustomObjectSaveDialog custObjSaveDlg( this, wxID_ANY, _("Save custom object"), m_pEditingEngine );

			// Set custom object name and save location.
			strCustObjName = m_strSavedCustomControlName;
			custObjSaveDlg.SetCustomObjectName( strCustObjName );
			custObjSaveDlg.SetCustomObjectSaveLocation( bLocation );
			custObjSaveDlg.SetGlobalLibraryFilePath( m_pEditingEngine->getGlobalLibraryFilePath() );

			// Get custom object saving location and name.
			if( custObjSaveDlg.ShowModal() == wxID_OK )
			{
				// Get custom object name and save location.
				strCustObjName = custObjSaveDlg.GetCustomObjectName();
				bLocation = custObjSaveDlg.GetCustomObjectSaveLocation();

				// Catch exception if application has no permission to change global library.
				try
				{
					m_pEditingEngine->saveForCreateCustomMode( strCustObjName, bLocation );

					m_bNewCustomControl = false;
					m_bIsCustomControlSaved = true;
					m_strSavedCustomControlName = strCustObjName;
					m_bCustomControlSavingLocation = bLocation;
				}
				catch( ErrorProcessor er )
				{
					wxMessageBox( g_stdStr2wxStr( er.getErrorCode() ) );

					SetFocusIgnoringChildren();

					return;
				}

#ifdef RELOAD_CUSTOMS_TOOL
				// Enable reload customs menu item and tool bar tool.
				EnableReloadCustoms( true );
#else
				ReloadCustomObjectsRepresentations();
#endif

				// Set title.
				wxString strTitle = Application_Default_Title;
				strTitle += Application_Title_Separator;
				strTitle += Application_Create_Custom_Controls_And_Components_Mode_Title;
				strTitle += g_stdStr2wxStr( " " + m_strSavedCustomControlName );
				SetApplicationTitle( strTitle );
			}
		}
		else
		{
			wxString strFileName = m_strOpenedFileName;
			if( strFileName.IsEmpty() )
				strFileName = _("Untitled.xml");

			wxFileDialog saveDialog( this, _T("Save File"), m_strDialogCurDir, strFileName, _T("XML Files (*.xml)|*.xml"), wxFD_SAVE );

			saveDialog.CentreOnParent();
			saveDialog.SetDirectory( m_strDialogCurDir );

			if( saveDialog.ShowModal() == wxID_OK )
			{
				m_strDialogCurDir = saveDialog.GetDirectory();
				m_strOpenedFilePath = saveDialog.GetPath();
				m_strOpenedFileName = saveDialog.GetFilename();
				std::string strFilePath = g_wxStr2stdStr( m_strOpenedFilePath );
				m_pEditingEngine->save( strFilePath );

				m_bNew = false;
				m_bIsSaved = true;
				wxString strTitle = Application_Default_Title;
				strTitle += Application_Title_Separator;
				strTitle += m_strOpenedFilePath;
				SetApplicationTitle( strTitle );

				// Enable reload.
				EnableReloadTool( true );
			}
		}
	}
}

void
WorkingAreaWindow::OnReload( wxCommandEvent &a_Event )
{
	if( !m_pEditingEngine )
		return;

	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	if( m_bCreateCustomMode )
		return;

	if( m_bNew )
		return;

	if( GetSavingChecker() )
	{
		switch( OpenSaveQuestionDialog() )
		{
		case wxID_YES:
			OnSaveAs( a_Event );
			break;

		case wxID_NO:
			break;

		case wxID_CANCEL:
			return;

		default:
			break;
		}
	}

	if( m_pEditingEngine )
	{
		std::string strFilePath = g_wxStr2stdStr( m_strOpenedFilePath );
		m_pEditingEngine->load( strFilePath );

		m_bNew = false;
		m_bIsSaved = false;
		wxString strTitle = Application_Default_Title;
		strTitle += Application_Title_Separator;
		strTitle += m_strOpenedFilePath;
		SetApplicationTitle( strTitle );

		// Clear selection from all objects.
		m_pEditingEngine->clearSelection();

		// Enable reload.
		EnableReloadTool( true );
	}
}

void
WorkingAreaWindow::OnUndo( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pEditingEngine )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		m_pEditingEngine->undo();
	}
}

void
WorkingAreaWindow::OnRedo( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pEditingEngine )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		m_pEditingEngine->redo();
	}
}

void
WorkingAreaWindow::OnCopy( wxCommandEvent &a_Event )
{
	if( m_pEditingEngine/* && (FindFocus() == this)*/ )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		m_pEditingEngine->copy();
	}

	a_Event.Skip();
}

void
WorkingAreaWindow::OnCut( wxCommandEvent &a_Event )
{
	if( m_pEditingEngine/* && (FindFocus() == this)*/ )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		m_pEditingEngine->cut();
	}

	a_Event.Skip();
}

void
WorkingAreaWindow::OnPaste( wxCommandEvent &a_Event )
{
	if( m_pEditingEngine/* && (FindFocus() == this)*/ )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		m_pEditingEngine->paste();
	}

	a_Event.Skip();
}

void
WorkingAreaWindow::OnDelete( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pEditingEngine )
	{
		// Unset control editing.
		m_pEditingEngine->unsetEditModeFromControl();

		if( !m_pEditingEngine->checkControlsActivity( FindFocus() ) )
			m_pEditingEngine->remove();
	}
}

void
WorkingAreaWindow::OnOpenOptions( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( !m_pEditingEngine )
		return;

	// Unset control editing.
	m_pEditingEngine->unsetEditModeFromControl();

	GDTEditFrame *pFrame = static_cast<GDTEditFrame*>( this->GetParent() );
	if( !pFrame )
		return;

	// OPen options dialog.
	GDTOptionsDialog optionsDlg( this, wxID_ANY, _("Options") );

	// Save old grid size and show grid checker.
	unsigned int uiOldGridSize = (unsigned int)g_roundToInt( m_pEditingEngine->getGridSize() );
	bool bOldShowGrid = m_bShowGrid;

	// Set old current options in dialog.
	optionsDlg.SetGridSize( uiOldGridSize );
	optionsDlg.SetSnapToGridChecker( m_pEditingEngine->getSnapToGridChecker() );
	optionsDlg.SetShowGridChecker( m_bShowGrid );
	optionsDlg.SetIncludingSelection( !(m_pEditingEngine->getSelectIntersectedChecker()) );
	optionsDlg.SetColor( m_pEditingEngine->getColorIndex() );
	Line_Style lineStyle = m_pEditingEngine->getLineStyle();
	if( lineStyle == no_style )
		lineStyle = solid_style;
	optionsDlg.SetLineStyle( lineStyle );
	optionsDlg.SetLineWidth( m_pEditingEngine->getLineWidth() );
	optionsDlg.SetFillingChecker( m_pEditingEngine->getFillingChecker() );
	optionsDlg.SetTextFont( m_pEditingEngine->getTextFontFamily() );
	optionsDlg.SetTextPoints( m_pEditingEngine->getTextFontPoints() );
	optionsDlg.SetShowStatesChoosingControl( pFrame->GetShowStatesChoosingControlChicker() );

	if( optionsDlg.ShowModal() == wxID_OK )
	{
		// Get new options from dialog and set them in editing engine.
		m_pEditingEngine->setGridSize( (GDT_EDIT_DOUBLE)(optionsDlg.GetGridSize()) );
		m_pEditingEngine->setSnapToGridChecker( optionsDlg.GetSnapToGridChecker() );
		m_bShowGrid = optionsDlg.GetShowGridChecker();
		m_pEditingEngine->setSelectIntersectedChecker( !(optionsDlg.GetIncludingSelection()) );
		m_pEditingEngine->setColorIndex( optionsDlg.GetColor() );
		m_pEditingEngine->setLineStyle( optionsDlg.GetLineStyle() );
		m_pEditingEngine->setLineWidth( optionsDlg.GetLineWidth() );
		m_pEditingEngine->setFillingChecker( optionsDlg.GetFillingChecker() );
		m_pEditingEngine->setTextFontFamily( optionsDlg.GetTextFont() );
		m_pEditingEngine->setTextFontPoints( optionsDlg.GetTextPoints() );
		pFrame->ShowStatesChoosingControl( optionsDlg.GetShowStatesChoosingControl() );
	}

	// Update view.
	if( uiOldGridSize != (unsigned int)g_roundToInt( m_pEditingEngine->getGridSize() ) ||
		bOldShowGrid != m_bShowGrid )
	{
		Refresh();
	}
}

// void
// WorkingAreaWindow::OnZoomToFit( wxCommandEvent &WXUNUSED( a_Event ) )
// {
// }
// 
// void
// WorkingAreaWindow::OnZoomIn( wxCommandEvent &WXUNUSED( a_Event ) )
// {
// }
// 
// void
// WorkingAreaWindow::OnZoomOut( wxCommandEvent &WXUNUSED( a_Event ) )
// {
// }

// Deselect all selected editable objects.
void
WorkingAreaWindow::ClearSelection()
{
	if( m_pEditingEngine )
		m_pEditingEngine->clearSelection();
}

// Function to process mouse left button down events.
void
WorkingAreaWindow::OnMouseLeftButtonDown( wxMouseEvent &a_Event )
{
	// Convert to logical coordinates.
	CalcUnscrolledPosition( a_Event.m_x, a_Event.m_y, &a_Event.m_x, &a_Event.m_y );

	MouseLeftButtonDownEventFunctionality( a_Event );
}

// Function to process mouse left button up events.
void
WorkingAreaWindow::OnMouseLeftButtonUp( wxMouseEvent &a_Event )
{
	// Convert to logical coordinates.
	CalcUnscrolledPosition( a_Event.m_x, a_Event.m_y, &a_Event.m_x, &a_Event.m_y );

	MouseLeftButtonUpEventFunctionality( a_Event );
}

// Function to process mouse right button down events.
void
WorkingAreaWindow::OnMouseRightButtonDown( wxMouseEvent &a_Event )
{
	// Convert to logical coordinates.
	CalcUnscrolledPosition( a_Event.m_x, a_Event.m_y, &a_Event.m_x, &a_Event.m_y );

	MouseRightButtonDownEventFunctionality( a_Event );
}

// Function to process mouse motion events.
void
WorkingAreaWindow::OnMouseMotion( wxMouseEvent &a_Event )
{
	// Convert to logical coordinates.
	CalcUnscrolledPosition( a_Event.m_x, a_Event.m_y, &a_Event.m_x, &a_Event.m_y );

	MouseMotionEventFunctionality( a_Event );
}

// Function to process mouse capture lost event.
void
WorkingAreaWindow::OnMouseCaptureLost( wxMouseCaptureLostEvent &a_Event )
{
	if( m_pEditingEngine )
		m_pEditingEngine->OnMouseCaptureLost( a_Event );
}

void
WorkingAreaWindow::OnUnsetControlEdit( wxCommandEvent &a_Event )
{
	WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( a_Event.GetEventObject() );
	if( pWorkingArea )
	{
		int iKeyCode = a_Event.GetInt();
		bool bSendMessage = false;
		wxMouseEvent evtMouse( wxEVT_LEFT_DOWN );
		wxKeyEvent evtKey( wxEVT_KEY_DOWN );
		if( (iKeyCode == UNSET_CONTROL_EDITING_FROM_MOUSE) && (pWorkingArea->m_pEditingEngine) )
		{
			GDTEditableControl *pEditingControl = pWorkingArea->m_pEditingEngine->getCurrentEditableControl();
			if( pEditingControl )
			{
				wxString strCoords = a_Event.GetString();
				int iIndex = strCoords.Find( ',' );
				wxString strX = strCoords.SubString( 0, iIndex - 1 );
				wxString strY = strCoords.SubString( iIndex + 1, strCoords.Len() - iIndex + 1 );
				long lX;
				long lY;
				if( strX.ToLong( &lX ) && strY.ToLong( &lY ) )
				{
					evtMouse.m_x = g_roundToInt( pEditingControl->getStartCoords().x() + lX );
					evtMouse.m_y = g_roundToInt( pEditingControl->getStartCoords().y() + lY );

					bSendMessage = true;
				}
			}
		}
		else if( iKeyCode == UNSET_CONTROL_EDITING_FROM_KEYBOARD )
		{
			evtKey.m_keyCode = WXK_ESCAPE;
			bSendMessage = true;
		}

		pWorkingArea->UnsetEditModeFromControl();

		// Send mouse event message if unset message comes from mouse event.
		if( bSendMessage )
		{
			if( iKeyCode == 0 )
				pWorkingArea->MouseLeftButtonDownEventFunctionality( evtMouse );
			else if( iKeyCode == 1 )
				pWorkingArea->KeyDownEventFunctionality( evtKey );
		}
	}
}

// Calculates and sets scrolling steps based on scrolling size.
void
WorkingAreaWindow::CalculateAndSetScrollingSteps()
{
	int iVerticalRate = 0;
	int iHorizontalRate = 0;

	int iVirtualWidth = GetVirtualSize().GetWidth();
	int iVirtualHeight = GetVirtualSize().GetHeight();

	int iClientWidth = GetClientSize().GetWidth();
	int iClientHeight = GetClientSize().GetHeight();

	// Calculate scroll rates based on virtual and client sizes.
	if( iVirtualWidth > iClientWidth )
	{
		iHorizontalRate = iClientWidth;

		// Set scroll page size.
		SetScrollPageSize( wxHORIZONTAL, iClientWidth );
	}

	if( iVirtualHeight > iClientHeight )
	{
		iVerticalRate = iClientHeight;

		// Set scroll page size.
		SetScrollPageSize( wxVERTICAL, iClientHeight );
	}

	// Set scroll rates.
	SetScrollRate( iHorizontalRate / 10, iVerticalRate / 10 );

#ifdef __WINDOWS__
	if( (iVerticalRate == 0) && (iHorizontalRate == 0) )
		Refresh();
#endif
}

// Save data of working area.
void
WorkingAreaWindow::SaveDataOfWorkingArea()
{
	// Save data.
	m_bSavedNew = m_bNew;
	m_bSavedIsSaved = m_bIsSaved;
	m_strSavedOpenedFilePath = m_strOpenedFilePath;
	m_strSavedOpenedFileName = m_strOpenedFileName;
	m_iSavedControlsCurrID = g_iControlsCurrID;
	m_iSavedElementsCurrID = g_iElementsCurrID;
	m_iSavedPicturesCurrID = g_iPicturesCurrID;
}

// Restore data of working area.
void
WorkingAreaWindow::RestoreDataOfWorkingArea()
{
	// Restore data.
	m_bNew = m_bSavedNew;
	m_bIsSaved = m_bSavedIsSaved;
	m_strOpenedFilePath = m_strSavedOpenedFilePath;
	m_strOpenedFileName = m_strSavedOpenedFileName;
	g_iControlsCurrID = m_iSavedControlsCurrID;
	g_iElementsCurrID = m_iSavedElementsCurrID;
	g_iPicturesCurrID = m_iSavedPicturesCurrID;
}

/*
// Function to process char hook event.
void
WorkingAreaWindow::OnCharHook( wxKeyEvent &a_Event )
{
	if( m_pEditingEngine )
		m_pEditingEngine->keyPress( a_Event );

	// On escape set focus on current window.
	if( a_Event.GetKeyCode() == WXK_ESCAPE )
		SetFocusIgnoringChildren();

	// Delete has problems with controls and this is the reason of such kind of checking.
	if( a_Event.GetKeyCode() == WXK_DELETE )
	{
		wxCommandEvent commandEvent;
		OnDelete( commandEvent );
	}
}
*/

// Function to process key down event.
void
WorkingAreaWindow::OnKeyDown( wxKeyEvent &a_Event )
{
	KeyDownEventFunctionality( a_Event );
}

// Function to process key up event.
void
WorkingAreaWindow::OnKeyUp( wxKeyEvent &a_Event )
{
	KeyUpEventFunctionality( a_Event );
}

// Function to process size events.
void
WorkingAreaWindow::OnSize( wxSizeEvent &a_Event )
{
	a_Event.Skip();

	SetScrollingArea();
}

// Functionality of mouse left button down event.
void
WorkingAreaWindow::MouseLeftButtonDownEventFunctionality( wxMouseEvent &a_Event )
{
	// Set focus.
	SetFocusIgnoringChildren();

	// Check if current mode is editing mode
	//and if editable control representation data is exists,
	//call editing engine mouse action.
	if( m_pEditingEngine )
	{
		if( m_pTreeView )
			m_pEditingEngine->setRepresentationData( m_pTreeView->GetCurrentRepresentationData() );

		m_pEditingEngine->mouseLeftButtonPress( a_Event );
	}

	// TODO: Remove this window specific code.
	// OutputDebugStringA( "Hello\n" );
}

// Functionality of mouse left button up event.
void
WorkingAreaWindow::MouseLeftButtonUpEventFunctionality( wxMouseEvent &a_Event )
{
	if( m_pEditingEngine )
		m_pEditingEngine->mouseLeftButtonRelease( a_Event );
}

// Functionality of mouse right button down event.
void
WorkingAreaWindow::MouseRightButtonDownEventFunctionality( wxMouseEvent &a_Event )
{
	if( m_pEditingEngine )
		m_pEditingEngine->mouseRightButtonPress( a_Event );
}

// Functionality of mouse move event.
void
WorkingAreaWindow::MouseMotionEventFunctionality( wxMouseEvent &a_Event )
{
	wxFrame *pFrame = static_cast<wxFrame*>( GetParent() );
	if( pFrame )
	{
		wxString strStatusText;
		strStatusText = strStatusText.Format( _("x = %d, y = %d"), a_Event.GetPosition().x, a_Event.GetPosition().y );
		pFrame->SetStatusText( strStatusText );
	}

	if( m_pEditingEngine )
		m_pEditingEngine->mouseMove( a_Event );
}

// Functionality of key down event.
void
WorkingAreaWindow::KeyDownEventFunctionality( wxKeyEvent &a_Event )
{
	// Continue char events processing.
	// a_Event.Skip( true );

	if( m_pEditingEngine )
		m_pEditingEngine->keyPress( a_Event );

	switch( a_Event.GetKeyCode() )
	{
		// On escape set focus on current window.
	case WXK_ESCAPE:
		SetFocusIgnoringChildren();
		break;

		// Delete has problems with controls and this is the reason of such kind of checking.
	case WXK_DELETE:
		{
			wxCommandEvent commandEvent;
			OnDelete( commandEvent );
		}
		break;

	case 90:
		if( a_Event.ControlDown() )
		{
			wxCommandEvent commandEvent;
			OnUndo( commandEvent );
		}
		break;

	case 89:
		if( a_Event.ControlDown() )
		{
			wxCommandEvent commandEvent;
			OnRedo( commandEvent );
		}
		break;

	case 67:
		if( a_Event.ControlDown() )
		{
			wxCommandEvent commandEvent;
			OnCopy( commandEvent );
		}
		break;

	case 88:
		if( a_Event.ControlDown() )
		{
			wxCommandEvent commandEvent;
			OnCut( commandEvent );
		}
		break;

	case 86:
		if( a_Event.ControlDown() )
		{
			wxCommandEvent commandEvent;
			OnPaste( commandEvent );
		}
		break;

	default:
		break;
	}
}

// Functionality of key up event.
void
WorkingAreaWindow::KeyUpEventFunctionality( wxKeyEvent &a_Event )
{
	// Continue char events processing.
	// a_Event.Skip( true );

	if( m_pEditingEngine )
		m_pEditingEngine->keyRelease( a_Event );
}

// For saving checker.
void
WorkingAreaWindow::SetSavingChecker( bool a_bIsSaved )
{
	m_bIsSaved = a_bIsSaved;
}

bool
WorkingAreaWindow::GetSavingChecker() const
{
	// return m_bIsSaved;
	if( m_pEditingEngine )
		return !m_bIsSaved && (m_pEditingEngine->getUndoRedoStackState() != UndoRedoEngine::empty_undo_redo_stack);
	return false;
}

// For application title.
void
WorkingAreaWindow::SetApplicationTitle( const wxString &a_strTitle )
{
	// Get application frame.
	GDTEditFrame *pFrame = static_cast<GDTEditFrame*>( this->GetParent() );
	if( !pFrame )
		return;

	if( a_strTitle.IsEmpty() )
		pFrame->SetTitle( Application_Default_Title );
	else
		pFrame->SetTitle( a_strTitle );
}

// Enable or disable reload tool bar tool.
void
WorkingAreaWindow::EnableReloadTool( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableReloadTool( a_bEnable );
}

// Enable or disable undo tool bar tool.
void
WorkingAreaWindow::EnableUndoTool( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableUndoTool( a_bEnable );
}

// Enable or disable redo tool bar tool.
void
WorkingAreaWindow::EnableRedoTool( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableRedoTool( a_bEnable );
}

// Enable or disable copy and cut tool bar tools.
void
WorkingAreaWindow::EnableCopyCut( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableCopyCut( a_bEnable );
}

// Enable or disable paste tool bar tool.
void
WorkingAreaWindow::EnablePaste( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnablePaste( a_bEnable );
}

// Enable or disable delete tool bar tool.
void
WorkingAreaWindow::EnableDelete( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableDelete( a_bEnable );
}

// Enable or disable delete and set custom state tool bar tools.
void
WorkingAreaWindow::EnableDeleteAndSetCustomStateTools( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableDeleteAndSetCustomStateTools( a_bEnable );
}

#ifdef RELOAD_CUSTOMS_TOOL
// Enable or disable reload customs menu item and tool bar tool.
void
WorkingAreaWindow::EnableReloadCustoms( bool a_bEnable )
{
	GDTEditFrame *pEditFrame = static_cast<GDTEditFrame*>( GetParent() );
	if( !pEditFrame )
		return;

	pEditFrame->EnableReloadCustoms( a_bEnable );
}
#endif

// Check if received object is child for current class or not,
bool
WorkingAreaWindow::IsChildObject( wxControl *a_pObject )
{
	if( !m_pEditingEngine )
		return false;

	// Get editable controls.
	GDTEditableControlsCont_t editableControls;
	m_pEditingEngine->getEditableControls( editableControls );
	if( editableControls.empty() )
		return false;

	// Check if received object belongs to editable controls.
	GDTEditableControlsContIter_t it = editableControls.begin();
	GDTEditableControlsContIter_t endIt = editableControls.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Get editable object.
		const wxControl *pObject = ( (*it)->getObject() );
		if( !pObject )
			continue;

		// Check objects.
		if( pObject == a_pObject )
			return true;

		wxWindowList childrenList = pObject->GetChildren();
		wxWindowList::iterator childIt = childrenList.begin();
		wxWindowList::iterator endChildIt = childrenList.end();
		for( ; childIt != endChildIt; ++childIt )
		{
			if( (*childIt) == a_pObject )
				return true;
		}
	}

	return false;
}

// Open save question dialog.
int
WorkingAreaWindow::OpenSaveQuestionDialog()
{
	wxMessageDialog msgDialog( this,
							   _("Do you want to save your changes before closing?"),
							   Application_Default_Title,
							   wxYES_NO | wxYES_DEFAULT | wxCANCEL | wxICON_QUESTION );

	return msgDialog.ShowModal();
}

// Refresh rectangle.
void
WorkingAreaWindow::RefreshRect( const wxRect &a_Rect, bool a_bEraseBackground )
{
	wxRect updateRect;

	// Convert to client coordinates.
	CalcScrolledPosition( a_Rect.x, a_Rect.y, &updateRect.x, &updateRect.y );

	// Set update rectangle size.
	updateRect.SetWidth( a_Rect.GetWidth() );
	updateRect.SetHeight( a_Rect.GetHeight() );

	wxScrolledWindow::RefreshRect( updateRect, a_bEraseBackground );
}

// Warp pointer.
void
WorkingAreaWindow::WarpPointer( int a_iX, int a_iY )
{
	int iX, iY;
	// Convert to client coordinates.
	CalcScrolledPosition( a_iX, a_iY, &iX, &iY );

	wxScrolledWindow::WarpPointer( iX, iY );
}

// Set scrolling area size.
void
WorkingAreaWindow::SetScrollingArea()
{
	// Scroll area.
	wxRect scrollArea( 0, 0, 0, 0 );

	if( m_pEditingEngine )
	{
		//wxSize virtRect = GetVirtualSize();
		//wxSize clRect = GetClientSize();
		// Calculate clipping rectangle of objects.
		scrollArea = m_pEditingEngine->getAllObjectsClippingRect();
		if( scrollArea.x < 0 )
			scrollArea.x = 0;
		if(	scrollArea.y < 0 )
			scrollArea.y = 0;
		scrollArea.SetRight( scrollArea.GetRight() + VERTICAL_BUFFER_SIZE );
		scrollArea.SetBottom( scrollArea.GetBottom() + HORIZONTAL_BUFFER_SIZE );
		scrollArea.Union( GetClientRect() );

		// Check clipping and client rectangles sizes and set scrolling area.
		SetVirtualSize( gdt_edit_max( scrollArea.GetWidth(), GetClientSize().GetWidth() ),
						gdt_edit_max( scrollArea.GetHeight(), GetClientSize().GetHeight() ) );

		// Update objects for current scroll state.
		m_pEditingEngine->updateAllControlObjects();
	}

	CalculateAndSetScrollingSteps();
}

// Functions to save and restore options data.
void
WorkingAreaWindow::SaveOptionsData( std::string &a_strSaveData )
{
	if( !m_pEditingEngine )
		return;

	a_strSaveData.clear();

	std::stringstream ssData;

	// Save grid size.
	ssData << open_grid_size
		   << (GDT_EDIT_INT)(m_pEditingEngine->getGridSize())
		   << close_grid_size
		   << std::endl;

	// Save snap to grid checker.
	ssData << open_snap_to_grid
		   << (m_pEditingEngine->getSnapToGridChecker() ? "true" : "false")
		   << close_snap_to_grid
		   << std::endl;

	// Save show grid checker.
	ssData << open_show_grid
		   << (m_bShowGrid ? "true" : "false")
		   << close_show_grid
		   << std::endl;

	// Save including selection checker.
	ssData << open_including_selection
		   << (m_pEditingEngine->getSelectIntersectedChecker() ? "false" : "true")
		   << close_including_selection
		   << std::endl;

	// Save graphics color.
	ssData << open_graphics_color
		   << m_pEditingEngine->getColorIndex()
		   << close_graphics_color
		   << std::endl;

	// Save graphics line style.
	ssData << open_graphics_line_style
		   << m_pEditingEngine->getLineStyle()
		   << close_graphics_line_style
		   << std::endl;

	// Save graphics line width.
	ssData << open_graphics_line_width
		   << m_pEditingEngine->getLineWidth()
		   << close_graphics_line_width
		   << std::endl;

	// Save graphics filling checker.
	ssData << open_graphics_filling_checker
		<< (m_pEditingEngine->getFillingChecker() ? "true" : "false")
		   << close_graphics_filling_checker
		   << std::endl;

	// Save text font family.
	ssData << open_text_font_family
		   << m_pEditingEngine->getTextFontFamily()
		   << close_text_font_family
		   << std::endl;

	// Save text font points.
	ssData << open_text_font_points
		   << m_pEditingEngine->getTextFontPoints()
		   << close_text_font_points
		   << std::endl;

	a_strSaveData = ssData.str();
}

void
WorkingAreaWindow::RestoreOptionsData( const std::string &a_strRestoreData )
{
	if( !m_pEditingEngine )
		return;

	std::string strData;
	int iNumeric;

	// Get grid size.
	g_getSubString( a_strRestoreData, open_grid_size,
					close_grid_size, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
		m_pEditingEngine->setGridSize( iNumeric );

	// Get snap to grid checker.
	g_getSubString( a_strRestoreData, open_snap_to_grid,
					close_snap_to_grid, 0, strData );
	if( strData == "true" )
		m_pEditingEngine->setSnapToGridChecker( true );
	else if( strData == "false" )
		m_pEditingEngine->setSnapToGridChecker( false );

	// Get show grid checker.
	g_getSubString( a_strRestoreData, open_show_grid,
					close_show_grid, 0, strData );
	if( strData == "true" )
		m_bShowGrid = true;
	else if( strData == "false" )
		m_bShowGrid = false;

	// Get including selection checker.
	g_getSubString( a_strRestoreData, open_including_selection,
					close_including_selection, 0, strData );
	if( strData == "true" )
		m_pEditingEngine->setSelectIntersectedChecker( false );
	else if( strData == "false" )
		m_pEditingEngine->setSelectIntersectedChecker( true );

	// Get graphics color.
	g_getSubString( a_strRestoreData, open_graphics_color,
					close_graphics_color, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
	{
		if( (iNumeric >= 0) && (iNumeric < GDTEditor::colors_count) )
			m_pEditingEngine->setColorIndex( (GDTEditor::Color_Index)iNumeric );
	}

	// Get graphics line style.
	g_getSubString( a_strRestoreData, open_graphics_line_style,
					close_graphics_line_style, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
	{
		if( (iNumeric == solid_style) ||
			(iNumeric == dotted_style) ||
			(iNumeric == transparent_style) )
		{
			m_pEditingEngine->setLineStyle( (GDTEditor::Line_Style)iNumeric );
		}
	}

	// Get graphics line width.
	g_getSubString( a_strRestoreData, open_graphics_line_width,
					close_graphics_line_width, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
		m_pEditingEngine->setLineWidth( (unsigned int)iNumeric );

	// Get graphics filling checker.
	g_getSubString( a_strRestoreData, open_graphics_filling_checker,
					close_graphics_filling_checker, 0, strData );
	if( strData == "true" )
		m_pEditingEngine->setFillingChecker( true );
	else if( strData == "false" )
		m_pEditingEngine->setFillingChecker( false );

	// Get text font family.
	g_getSubString( a_strRestoreData, open_text_font_family,
					close_text_font_family, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
	{
		if( (iNumeric >= 0) && (iNumeric < GDTEditor::fonts_count) )
			m_pEditingEngine->setTextFontFamily( (GDTEditor::Font_Family)iNumeric );
	}

	// Get text font points.
	g_getSubString( a_strRestoreData, open_text_font_points,
					close_text_font_points, 0, strData );
	if( ConvertStringToInteger( strData, iNumeric ) )
		m_pEditingEngine->setTextFontPoints( (unsigned int)iNumeric );
}

// Open file based on command line data.
void
WorkingAreaWindow::OpenFileFromCommandLine( const wxString &a_strFile )
{
	if( !m_pEditingEngine )
		return;

	// Reset global IDs.
	g_iControlsCurrID = 0;
	g_iElementsCurrID = 0;
	g_iPicturesCurrID = 0;

	int iIndex = a_strFile.Find( FILE_PATH_SEPARATOR, true );
	if( iIndex == wxNOT_FOUND )
		return;
	m_strDialogCurDir = a_strFile.Left( iIndex );
	m_strOpenedFilePath = a_strFile;
	m_strOpenedFileName = a_strFile.Right( a_strFile.Len() - iIndex );
	std::string strFilePath = g_wxStr2stdStr( m_strOpenedFilePath );
	m_pEditingEngine->load( strFilePath );

	m_bNew = false;
	m_bIsSaved = false;
	wxString strTitle = Application_Default_Title;
	strTitle += Application_Title_Separator;
	strTitle += m_strOpenedFilePath;
	SetApplicationTitle( strTitle );

	// Enable reload.
	EnableReloadTool( true );

	// Clear selection from all objects.
	m_pEditingEngine->clearSelection();

	// Disable edit menu and tool bars items.
	EnableCopyCut( false );
	// EnablePaste( false );
	EnableDelete( false );
}

// Set in or out create custom controls or components mode.
void
WorkingAreaWindow::SetInCreateCustomMode( bool a_bCreateCustomMode )
{
	m_bCreateCustomMode = a_bCreateCustomMode;

	// Change mode for controls tree view.
	if( m_pTreeView )
		m_pTreeView->SetInCreateCustomMode( m_bCreateCustomMode );

	// Change mode for editing engine.
	if( m_pEditingEngine )
		m_pEditingEngine->setInCreateCustomMode( m_bCreateCustomMode );

	// Change mode for global properties.
	if( m_pGlobalProperties )
		m_pGlobalProperties->SetInCreateCustomMode( m_bCreateCustomMode );

	if( m_bCreateCustomMode )
	{
		SaveDataOfWorkingArea();

		// Set title.
		wxString strTitle = Application_Default_Title;
		strTitle += Application_Title_Separator;
		strTitle += Application_Create_Custom_Controls_And_Components_Mode_Title;
		if( m_bNewCustomControl )
			strTitle += _(" New");
		else
			strTitle += g_stdStr2wxStr( " " + m_strSavedCustomControlName );
		SetApplicationTitle( strTitle );
	}
	else
	{
		RestoreDataOfWorkingArea();

		// Disable reload.
		EnableReloadTool( false );

		wxString strTitle = Application_Default_Title;
		strTitle += Application_Title_Separator;

		if( !m_bNew && !(m_strOpenedFilePath.IsEmpty()) )
		{
			// Set application title.
			strTitle += m_strOpenedFilePath;

			// Enable reload.
			EnableReloadTool( true );
		}
		else
		{
			// Set empty title.
			strTitle += Application_New_Title;
		}

		SetApplicationTitle( strTitle );
	}

	// Set scrolling area.
	SetScrollingArea();

	// Refresh working area.
	Refresh();
}

// Get create custom controls or components mode state.
bool
WorkingAreaWindow::GetInCreateCustomMode()
{
	return m_bCreateCustomMode;
}

// Functions to manipulate with custom state control.
void
WorkingAreaWindow::SetCustomStateControl( CustomStateControl *a_pCustomStateControl )
{
	m_pCustomStateControl = a_pCustomStateControl;
}

void
WorkingAreaWindow::SetCustomStatesCount( int a_iCustomStatesCount )
{
	// Get application frame.
	GDTEditFrame *pFrame = static_cast<GDTEditFrame*>( this->GetParent() );
	if( !pFrame )
		return;

	if( pFrame->GetShowStatesChoosingControlChicker() )
	{
		if( m_pCustomStateControl )
			m_pCustomStateControl->SetCustomStatesCount( a_iCustomStatesCount );
	}
	else
	{
		pFrame->SetCustomStateToolBarButtonsCount( a_iCustomStatesCount );
	}

	EnableDeleteAndSetCustomStateTools( a_iCustomStatesCount > 1 );
}

void
WorkingAreaWindow::SetCurrentCustomState( int a_iCurrCustomState )
{
	// Get application frame.
	GDTEditFrame *pFrame = static_cast<GDTEditFrame*>( this->GetParent() );
	if( !pFrame )
		return;

	if( pFrame->GetShowStatesChoosingControlChicker() )
	{
		if( m_pCustomStateControl )
			m_pCustomStateControl->SetCurrentCustomState( a_iCurrCustomState );
	}
	else
	{
		pFrame->SetCustomStateToolBarButton();
	}
}

void
WorkingAreaWindow::CustomStateInserted()
{
	if( m_pEditingEngine )
	{
		m_pEditingEngine->customStateInserted();
		EnableDeleteAndSetCustomStateTools( m_pEditingEngine->getCustomStatesCount() > 1 );
	}
}

void
WorkingAreaWindow::CustomStateAdded()
{
	if( m_pEditingEngine )
	{
		m_pEditingEngine->customStateAdded();
		EnableDeleteAndSetCustomStateTools( m_pEditingEngine->getCustomStatesCount() > 1 );
	}
}

void
WorkingAreaWindow::CustomStateDeleted()
{
	if( m_pEditingEngine )
	{
		m_pEditingEngine->customStateDeleted();
		EnableDeleteAndSetCustomStateTools( m_pEditingEngine->getCustomStatesCount() > 1 );
	}
}

void
WorkingAreaWindow::SetSnapPoint( bool a_bSetSnapPoint )
{
	if( m_pEditingEngine )
		m_pEditingEngine->setSnapPoint( a_bSetSnapPoint );
}

void
WorkingAreaWindow::ReloadCustomObjectsRepresentations()
{
	if( m_pEditingEngine && m_pTreeView )
	{
		m_pEditingEngine->reloadCustomObjectsRepresentations();

		m_pTreeView->ResetControlRepresentationManager();

#ifdef RELOAD_CUSTOMS_TOOL
		// Disable  reload customs menu item and tool bar tool.
		EnableReloadCustoms( false );
#endif
	}
}

void
WorkingAreaWindow::ShowBoundaryBoxCustomState( bool a_bShow )
{
	if( m_pEditingEngine )
		m_pEditingEngine->showBoundaryBoxCustomState( a_bShow );
}

// Process custom state changing in create custom controls and components mode.
void
WorkingAreaWindow::CustomStateChanged( int a_iCurrCustomState, bool a_bFromControl )
{
	if( !m_pEditingEngine )
		return;

	m_pEditingEngine->setCurrentCustomState( a_iCurrCustomState );

	// Update custom state control.
	if( !a_bFromControl )
	{
		SetCurrentCustomState( a_iCurrCustomState );
	}
}

// Returns current custom state of created object.
int
WorkingAreaWindow::GetCurrentCustomState() const
{
	if( m_pEditingEngine )
		return m_pEditingEngine->getCurrentCustomState();

	return -1;
}

// Returns count of custom states of created object.
int
WorkingAreaWindow::GetCustomStatesCount() const
{
	if( m_pEditingEngine )
		return m_pEditingEngine->getCustomStatesCount();

	return 0;
}

// Returns true if custom object is ready to save.
bool
WorkingAreaWindow::IsCustomObjectReadyToSave()
{
	if( m_pEditingEngine )
		return m_pEditingEngine->isCustomObjectReadyToSave();

	return false;
}

// Remove data from custom controls library.
void
WorkingAreaWindow::RemoveDataFromCustomControlsLibrary( const std::string &a_strName,
													    Control_Family_Type a_FamType,
														Library_Location_Checker a_LibraryLocation,
														bool &a_bGlobalRestored )
{
	if( m_pEditingEngine )
		m_pEditingEngine->removeDataFromCustomControlsLibrary( a_strName, a_FamType, a_LibraryLocation, a_bGlobalRestored );
}

// Reset and redraw boundary box for created custom object.
void
WorkingAreaWindow::ResetBoundaryBoxForCreatedCustomObject()
{
	if( m_pEditingEngine )
		m_pEditingEngine->resetBoundaryBoxForCreatedCustomObject();
}

// Convert string to integer.
bool
WorkingAreaWindow::ConvertStringToInteger( const std::string &a_strData, int &a_iNum )
{
	std::istringstream inpStream( a_strData );
	if( inpStream >> a_iNum )
		return true;
	return false;
}

// Function to lock or unlock events.
void
WorkingAreaWindow::LockEvents( bool a_bLockEvents )
{
	m_bLockEvents = a_bLockEvents;
}

// Function returns the state of events locking checker.
bool
WorkingAreaWindow::IsEventsLocked() const
{
	return m_bLockEvents;
}

// Unset edit mode from control.
void
WorkingAreaWindow::UnsetEditModeFromControl()
{
	if( m_pEditingEngine )
		m_pEditingEngine->unsetEditModeFromControl();
}

// Returns GDT editing engine.
const GDTEditingEngine*
WorkingAreaWindow::GetGDTEditingEngine() const
{
	return m_pEditingEngine;
}

// Function to send message to unset control editing.
void
WorkingAreaWindow::UnsetControlEditing( int a_iCode, const wxString &a_strData )
{
	wxCommandEvent evt( wxEVT_UNSET_CONTROL_EDIT );
	evt.SetInt( a_iCode );
	evt.SetString( a_strData );
	evt.SetEventObject( this );
	AddPendingEvent( evt );
}

// Returns save succeed checker.
bool
WorkingAreaWindow::IsSaveSucceeded() const
{
	return m_bIsSaveSucceeded;
}

// For saving checker of custom control.
void
WorkingAreaWindow::SetSavingCheckerOfCustomControl( bool a_bIsSaved )
{
	m_bIsCustomControlSaved = a_bIsSaved;
}

bool
WorkingAreaWindow::GetSavingCheckerOfCustomControl() const
{
	// return m_bIsSaved;
	if( m_pEditingEngine )
		return (!m_bIsCustomControlSaved && m_pEditingEngine->isCustomObjectReadyToSave());
	return false;
}

} // namespace GDTEditor
