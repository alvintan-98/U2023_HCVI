#include "GDTControlRepresentationManager.h"

#include "wx/stdpaths.h"

#include <fstream>
#include <sstream>
#include <stdio.h>

namespace GDTEditor
{

// Default constructor.
GDTControlRepresentationManager::GDTControlRepresentationManager()
{
	createRepresentationData();
}

// Destructor.
GDTControlRepresentationManager::~GDTControlRepresentationManager()
{
	// Destroy and clear representation data.
	std::for_each( m_TypeToRepDataCont.begin(),
				   m_TypeToRepDataCont.end(),
				   destroyRepresentationsData );
	m_TypeToRepDataCont.clear();
	m_ControlsRepDataCont.clear();
	m_CustControlsRepDataCont.clear();
	m_DCElemsRepDataCont.clear();
	m_DCPicturesRepDataCont.clear();
	std::for_each( m_RemovableRepDataCont.begin(),
				   m_RemovableRepDataCont.end(),
				   destroyRemovableReprData );
	m_RemovableRepDataCont.clear();
}

// Get representation data by received type.
const GDTEditableControlRepresentation*
GDTControlRepresentationManager::getRepresentationData( const std::string &a_strType ) const
{
	// Try to get editable control representation data.
	TypeToRepresentationConstIter_t it = m_TypeToRepDataCont.find( a_strType );
	if( it != m_TypeToRepDataCont.end() )
		return it->second;

	return GDT_NULL;
}

// Functions to return containers of representations data.
const GDTControlRepresentationManager::RepresentationsCont_t&
GDTControlRepresentationManager::getControlsRepDataCont() const
{
	return m_ControlsRepDataCont;
}

const GDTControlRepresentationManager::RepresentationsCont_t&
GDTControlRepresentationManager::getCustControlsRepDataCont() const
{
	return m_CustControlsRepDataCont;
}

const GDTControlRepresentationManager::RepresentationsCont_t&
GDTControlRepresentationManager::getDCElemsRepDataCont() const
{
	return m_DCElemsRepDataCont;
}

const GDTControlRepresentationManager::RepresentationsCont_t&
GDTControlRepresentationManager::getDCPicturesRepDataCont() const
{
	return m_DCPicturesRepDataCont;
}

// Save data in custom controls library.
void
GDTControlRepresentationManager::saveDataInCustomControlsLibrary( const std::string &a_strData,
																  const std::string &a_strName,
																  bool a_bLocation,
																  Control_Family_Type a_FamType )
{
	std::string::size_type startPos;
	std::string::size_type endPos;

	std::string strFileData = getFileData( a_bLocation );

	if( a_bLocation && strFileData.empty() )
		return;

	// Get position of object name in a file, if it is exists replace this control representation with new one.
	if( getBoundaryPositionsOfString( startPos, endPos, a_strName, strFileData, a_FamType ) )
	{
		// Remove old data from file.
		strFileData.erase( startPos, endPos - startPos );

		// Add new data in file.
		strFileData.insert( startPos, a_strData );
	}
	// In other case get position in file where this control can be set.
	else
	{
		if( strFileData.empty() )
		{
			strFileData = "<blockdiagram>\n";
			strFileData += "\t<instrument>Library</instrument>\n";
			strFileData += "\t<controls>\n\t</controls>\n";
			strFileData += "\t<pictures>\n\t</pictures>\n";
			strFileData += "</blockdiagram>";
		}

		startPos = calculatePositionForNewData( strFileData, a_FamType );

		// Add new data in file.
		if( startPos != std::string::npos )
			strFileData.insert( startPos, a_strData );
	}

	// Set new data in file.
	setFileData( strFileData, a_bLocation );
}

// Remove data from custom controls library.
void
GDTControlRepresentationManager::removeDataFromCustomControlsLibrary( const std::string &a_strName,
																	  Control_Family_Type a_FamType,
																	  Library_Location_Checker a_LibraryLocation,
																	  bool &a_bGlobalRestored )
{
	a_bGlobalRestored = false;

	// Load global and local libraries.
	std::string strGlobalLibData = getFileData( true );
	std::string strLocalLibData = getFileData( false );
// 	strGlobalLibData = getSubStringForFamilyType( strGlobalLibData, a_FamType );
// 	strLocalLibData = getSubStringForFamilyType( strLocalLibData, a_FamType );

	bool bFoundInGlobal = false;
	bool bFoundInLocal = false;

	std::string::size_type startPosInGlobal = 0;
	std::string::size_type endPosInGlobal = 0;
	std::string::size_type startPosInLocal = 0;
	std::string::size_type endPosInLocal = 0;
	if( a_LibraryLocation == global_library )
	{
		// Search corresponding name in global library.
		// If name is found check positions from where data should be removed.
		bFoundInGlobal = getBoundaryPositionsOfString( startPosInGlobal, endPosInGlobal,
													   a_strName, strGlobalLibData, a_FamType );
	}
	else if( a_LibraryLocation == local_library )
	{
		// Search in local library.
		bFoundInLocal = getBoundaryPositionsOfString( startPosInLocal, endPosInLocal,
													  a_strName, strLocalLibData, a_FamType );
	}

	// If name is found remove corresponding data.
	if( bFoundInLocal )
	{
		strLocalLibData.erase( startPosInLocal, endPosInLocal - startPosInLocal );
		setFileData( strLocalLibData, false );

		// If name was found in global library reload libraries.
		if( bFoundInGlobal )
		{
			a_bGlobalRestored = true;
			reloadDataFromLibraryFile();
		}

		return;
	}

	// If name was found only in global library, check permissions to remove data or to throw error message.
	if( bFoundInGlobal )
	{
		// Check permission and throw error message if application hasn't ability to change global library.
		if( !g_isFileWritable( g_wxStr2stdStr( getLibraryPath( true ) ) ) )
			throw ErrorProcessor( Err_Permission_For_Global_Library );

		strGlobalLibData.erase( startPosInGlobal, endPosInGlobal - startPosInGlobal );
		setFileData( strGlobalLibData, true );

		return;
	}
}

// Reload data from library file.
void
GDTControlRepresentationManager::reloadDataFromLibraryFile()
{
	m_CustomControlsNamesCont.clear();
	m_DCPicturesNamesCont.clear();

	// Load custom controls and DC pictures from file.
	wxString filePath = getLibraryPath();
	loadDataFromLibraryFile( filePath );
	filePath = getLibraryPath( false );
	loadDataFromLibraryFile( filePath, false );

	// Remove absent custom controls.
	m_CustControlsRepDataCont.erase( std::remove_if( m_CustControlsRepDataCont.begin(),
													 m_CustControlsRepDataCont.end(),
													 RemoveDataFromCont( m_CustomControlsNamesCont ) ),
									 m_CustControlsRepDataCont.end() );

	// Remove absent DC pictures.
	m_DCPicturesRepDataCont.erase( std::remove_if( m_DCPicturesRepDataCont.begin(),
												   m_DCPicturesRepDataCont.end(),
												   RemoveDataFromCont( m_DCPicturesNamesCont ) ),
								   m_DCPicturesRepDataCont.end() );

	m_CustomControlsNamesCont.clear();
	m_DCPicturesNamesCont.clear();
}

// Return library path based on received variable: for true global path, for false local.
wxString
GDTControlRepresentationManager::getLibraryPath( bool a_bLocation ) const
{
	wxStandardPaths standartPaths;

	if( a_bLocation )
	{
		// Open global library file.
		wxString strExecutableFileDir = standartPaths.GetExecutablePath();

		// Remove name of executable file.
		int iIndex = strExecutableFileDir.Find( FILE_PATH_SEPARATOR, true );
		if( iIndex == wxNOT_FOUND )
		{
			strExecutableFileDir = GDT_EMPTY_WX_STRING;
		}
		else
		{
			strExecutableFileDir = strExecutableFileDir.Left( iIndex );

			// Out from bin directory.
			iIndex = strExecutableFileDir.Find( FILE_PATH_SEPARATOR, true );
			if( iIndex == wxNOT_FOUND )
			{
				strExecutableFileDir = GDT_EMPTY_WX_STRING;
			}
			else
			{
				strExecutableFileDir = strExecutableFileDir.Left( iIndex );
				strExecutableFileDir += FILE_PATH_SEPARATOR;
			}
		}

		strExecutableFileDir += _("data");
		strExecutableFileDir += FILE_PATH_SEPARATOR;
		strExecutableFileDir += _("GdtLibrary.xml");

		return strExecutableFileDir;
	}
	else
	{
		// Open library file.
		wxString strHomeDir = standartPaths.GetUserConfigDir();

/*
		strHomeDir += FILE_PATH_SEPARATOR;
		strHomeDir += _("data");
*/
		strHomeDir += FILE_PATH_SEPARATOR;
		strHomeDir += _("GdtLocalLibrary.xml");

		return strHomeDir;
	}

	return GDT_EMPTY_WX_STRING;
}

// Creates representation data.
void
GDTControlRepresentationManager::createRepresentationData()
{
	try
	{
		m_ControlsRepDataCont.clear();
		m_CustControlsRepDataCont.clear();
		m_DCElemsRepDataCont.clear();
		m_DCPicturesRepDataCont.clear();

		GDTEditableControlRepresentation *pDataRep = GDT_NULL;

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_CheckButton );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords_start );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size_width );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Check button" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Choice );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_chars );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_strings );
		// Set name.
		pDataRep->setName( "Choice" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_ComboBox );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_chars );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_strings );
		// Set name.
		pDataRep->setName( "Combo box" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Label );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Label" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Led );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_custom_state );
		// Set name.
		pDataRep->setName( "Led" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_List );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_strings );
		// Set name.
		pDataRep->setName( "List" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Plot );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_strings );
		// Set name.
		pDataRep->setName( "Plot" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_PushButton );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Push button" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_SpinText );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords_start );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_strings );
		// Set name.
		pDataRep->setName( "Spin text" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Table );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Table" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::control_fam_type );
		pDataRep->setType( Cntrl_Type_Text );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Text" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_ControlsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::cust_control_fam_type );
		pDataRep->setType( Cntrl_Type_Custom );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
#ifdef ALLOW_TO_RESIZE_CUSTOM_CONTROLS
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size_width );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size_height );
#endif
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords_start );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_custom_state );
		pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );
		// Set name.
		pDataRep->setName( "Custom" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Don't add empty representation to container.

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_elem_fam_type );
		pDataRep->setType( Elem_Type_Box );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::elem_edit_visible );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_color );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_fill );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_style );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_width );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_tag );
		// Set name.
		pDataRep->setName( "Box" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_DCElemsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_elem_fam_type );
		pDataRep->setType( Elem_Type_Circle );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::elem_edit_visible );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_color );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_fill );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_coords );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_style );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_width );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_tag );
		// Set name.
		pDataRep->setName( "Circle" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_DCElemsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_elem_fam_type );
		pDataRep->setType( Elem_Type_Dot );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::elem_edit_visible );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_color );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_coords_start );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_tag );
		// Set name.
		pDataRep->setName( "Dot" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_DCElemsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_elem_fam_type );
		pDataRep->setType( Elem_Type_Line );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::elem_edit_visible );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_color );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_coords_no_size );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_style );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_width );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_tag );
		// Set name.
		pDataRep->setName( "Line" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_DCElemsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_elem_fam_type );
		pDataRep->setType( Elem_Type_Text );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::elem_edit_visible );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_color );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_family );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_points );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_string );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_coords_start );
		pDataRep->setEditableDataType( GDTEditor::elem_edit_tag );
		// Set name.
		pDataRep->setName( "Text" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Add object to corresponding container.
		m_DCElemsRepDataCont.push_back( pDataRep );

		// Create new representation object.
		pDataRep = new GDTEditor::GDTEditableControlRepresentation();
		pDataRep->setFamilyType( GDTEditor::dc_picture_fam_type );
		pDataRep->setType( Pic_Name_As_Type );
		// Add supported editable actions.
		pDataRep->setEditableDataType( GDTEditor::pic_edit_offx );
		pDataRep->setEditableDataType( GDTEditor::pic_edit_offy );
		// Set name.
		pDataRep->setName( "DC picture" );
		// Set representation data in type to representation data container.
		m_TypeToRepDataCont.insert( std::make_pair( pDataRep->getType(), pDataRep ) );
		// Don't add empty representation to container.

		// Load custom controls and DC pictures from file.
		wxString filePath = getLibraryPath();
		loadDataFromLibraryFile( filePath );
#ifdef SET_EDIT_MODE
		filePath = getLibraryPath( false );
		loadDataFromLibraryFile( filePath, false );
#endif
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Load data from library file.
void
GDTControlRepresentationManager::loadDataFromLibraryFile( const wxString a_strFilePath, bool a_bLocation )
{
	std::ifstream fileIn( g_wxStr2stdStr( a_strFilePath ).c_str() );
	if( !fileIn.is_open() )
		return;

	// Get data string from library file to load custom controls and DC pictures.
	std::string strObjectsData;
	std::stringstream strFileBuff;
	strFileBuff << fileIn.rdbuf();
	fileIn.close();
	strObjectsData = strFileBuff.str();

	// Separate data from file to custom controls and DC pictures data and create them.
	std::string strCustControlsData;
	std::string strDCPicturesData;

	// Get custom controls data from main file.
	std::string::size_type curPos = g_getSubString( strObjectsData, Open_Controls_Group, Close_Controls_Group, 0, strCustControlsData );

	// Get DC pictures data from main file.
	g_getSubString( strObjectsData, Open_Pictures_Group, Close_Pictures_Group, curPos, strDCPicturesData );
	// If something changed in data file and DC pictures becomes first this part of code should be worked.
	if( strDCPicturesData.empty() )
		g_getSubString( strObjectsData, Open_Pictures_Group, Close_Pictures_Group, 0, strDCPicturesData );

	// Create custom controls.
	createCustomControls( strCustControlsData, a_bLocation );

	// Create DC pictures.
	createDCPictures( strDCPicturesData, a_bLocation );
}

// Create custom controls.
void
GDTControlRepresentationManager::createCustomControls( const std::string &a_strCustControlsData, bool a_bLocation )
{
	try
	{
		std::string::size_type curPos = 0;

		while( curPos != std::string::npos )
		{
			// Get current control data from received data.
			std::string strCustControlData;
			curPos = g_getSubString( a_strCustControlsData, Open_Control_Group,
									 Close_Control_Group, curPos, strCustControlData );
			if( strCustControlData.empty() )
				continue;

			std::string strName;
			g_getSubString( strCustControlData, Open_Cntrl_Name, Close_Cntrl_Name, 0, strName );

			// Add prefixes to the custom control name.
			std::string strPrefix = a_bLocation ? GLOBAL_LIB_PREFIX : LOCAL_LIB_PREFIX;
			strName = strPrefix + strName;

			// Check name if representation data with given name is already exists
			//get this representation data instead creating.
			GDTEditableControlRepresentation *pDataRep = getRepresentationDataByName( m_CustControlsRepDataCont, strName );
			// Create custom control representation data.
			if( !pDataRep )
				pDataRep = new GDTEditor::GDTEditableControlRepresentation();

			pDataRep->setFamilyType( GDTEditor::cust_control_fam_type );
			pDataRep->setType( Cntrl_Type_Custom );
			// Add supported editable actions.
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_name );
#ifdef ALLOW_TO_RESIZE_CUSTOM_CONTROLS
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size_width );
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_size_height );
#endif
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_coords_start );
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_custom_state );
			pDataRep->setEditableDataType( GDTEditor::cntrl_edit_tooltip );

			// Set name
			if( !(strName.empty()) )
			{
				pDataRep->setName( strName );
				m_CustomControlsNamesCont.push_back( strName );
			}

			// Set additional data checker.
			pDataRep->setAdditionalDataChecker( true );

			// Set additional data.
			pDataRep->setAdditionalData( strCustControlData );

			// Don't add this representation to type to data container.
			// Instead add it to removable representation data container.
			if ( ( std::find( m_RemovableRepDataCont.begin(), m_RemovableRepDataCont.end(), pDataRep ) == m_RemovableRepDataCont.end() ) || 
			     ( std::find( m_CustControlsRepDataCont.begin(), m_CustControlsRepDataCont.end(), pDataRep ) == m_CustControlsRepDataCont.end() ) )
			{
			if( std::find( m_RemovableRepDataCont.begin(),
						   m_RemovableRepDataCont.end(),
						   pDataRep ) ==
				m_RemovableRepDataCont.end() )
			{
				m_RemovableRepDataCont.push_back( pDataRep );
			}

			// Add representation data to corresponding container.
			if( std::find( m_CustControlsRepDataCont.begin(),
						   m_CustControlsRepDataCont.end(),
						   pDataRep ) ==
				m_CustControlsRepDataCont.end() )
			{
				m_CustControlsRepDataCont.push_back( pDataRep );
			}
			}
			else delete pDataRep;
		}
	}
	catch( std::bad_alloc const&)
	{
	}
}

// Create DC pictures.
void
GDTControlRepresentationManager::createDCPictures( const std::string &a_strDCPicturesData, bool a_bLocation )
{
	try
	{
		std::string::size_type curPos = 0;

		while( curPos != std::string::npos )
		{
			// Get DC picture data from received data.
			std::string strDCPictureData;
			curPos = g_getSubString( a_strDCPicturesData, Open_Picture_Group,
									 Close_Picture_Group, curPos, strDCPictureData );
			if( strDCPictureData.empty() )
				continue;

			std::string strName;
			g_getSubString( strDCPictureData, Open_Pic_Name, Close_Pic_Name, 0, strName );

			// Add prefixes to the DC picture name.
			std::string strPrefix = a_bLocation ? GLOBAL_LIB_PREFIX : LOCAL_LIB_PREFIX;
			strName = strPrefix + strName;

			// Check name if representation data with given name is already exists
			//get this representation data instead creating.
			GDTEditableControlRepresentation *pDataRep = getRepresentationDataByName( m_DCPicturesRepDataCont, strName );
			// Create DC picture representation data.
			if( !pDataRep )
				pDataRep = new GDTEditor::GDTEditableControlRepresentation();

			pDataRep->setFamilyType( GDTEditor::dc_picture_fam_type );
			pDataRep->setType( Pic_Name_As_Type );
			// Add supported editable actions.
			pDataRep->setEditableDataType( GDTEditor::pic_edit_offx );
			pDataRep->setEditableDataType( GDTEditor::pic_edit_offy );

			// Set name.
			if( !(strName.empty()) )
			{
				pDataRep->setName( strName );
				m_DCPicturesNamesCont.push_back( strName );
			}

			// Set additional data checker.
			pDataRep->setAdditionalDataChecker( true );

			// Set additional data.
			pDataRep->setAdditionalData( strDCPictureData );

			// Don't add this representation to type to data container.
			// Instead add it to removable representation data container.
			if( ( std::find( m_RemovableRepDataCont.begin(), m_RemovableRepDataCont.end(), pDataRep ) == m_RemovableRepDataCont.end() ) || 
			    ( std::find( m_DCPicturesRepDataCont.begin(),m_DCPicturesRepDataCont.end(),pDataRep ) == m_DCPicturesRepDataCont.end() ) )
			{
			if( std::find( m_RemovableRepDataCont.begin(),
						   m_RemovableRepDataCont.end(),
						   pDataRep ) ==
				m_RemovableRepDataCont.end() )
			{
				m_RemovableRepDataCont.push_back( pDataRep );
			}

			// Add representation data to corresponding container.
			if( std::find( m_DCPicturesRepDataCont.begin(),
						   m_DCPicturesRepDataCont.end(),
						   pDataRep ) ==
				m_DCPicturesRepDataCont.end() )
			{
				m_DCPicturesRepDataCont.push_back( pDataRep );
			}
			}
			else delete pDataRep;
		}
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Returns representation data by object name.
GDTEditableControlRepresentation*
GDTControlRepresentationManager::getRepresentationDataByName( const RepresentationsCont_t &a_RepDatCont,
															  const std::string &a_strObjName ) const
{
	RepresentationsContConstIter_t it = std::find_if( a_RepDatCont.begin(),
													  a_RepDatCont.end(),
													  FindRepByObjName( a_strObjName ) );
	if( it != a_RepDatCont.end() )
		return (*it);

	return GDT_NULL;
}

// Get file data.
std::string
GDTControlRepresentationManager::getFileData( bool a_bLocation ) const
{
	std::string strFilePath = g_wxStr2stdStr( getLibraryPath( a_bLocation ) );

	std::ifstream fileIn( strFilePath.c_str() );
	if( !fileIn.is_open() )
		return "";

	// Get data string from library file to load custom controls and DC pictures.
	std::string strObjectsData;
	std::stringstream strFileBuff;
	strFileBuff << fileIn.rdbuf();
	fileIn.close();
	strObjectsData = strFileBuff.str();

	return strObjectsData;
}

// Set file data.
void
GDTControlRepresentationManager::setFileData( const std::string &a_strData, bool a_bLocation ) const
{
	std::string strFilePath = g_wxStr2stdStr( getLibraryPath( a_bLocation ) );

	std::ofstream fileOut( strFilePath.c_str() );
	if( !fileOut.is_open() )
		return;

	// Save data in file;
	fileOut << a_strData;
	fileOut.close();
}

// Get boundary positions of searched string.
// Return true if string is found.
bool
GDTControlRepresentationManager::getBoundaryPositionsOfString( std::string::size_type &a_StartPos,
															   std::string::size_type &a_EndPos,
															   const std::string &a_strSearchedString,
															   const std::string &a_strDataString,
															   Control_Family_Type a_FamType ) const
{
	if( a_strDataString.empty() )
		return false;

	std::string openTag;
	std::string closeTag;

	std::string::size_type startPos = 0;
	std::string::size_type endPos = std::string::npos;

	std::string::size_type startPosForCustCntrl = 0;
	std::string::size_type endPosForCustCntrl = std::string::npos;

	std::string::size_type startPosForDCPic = 0;
	std::string::size_type endPosForDCPic = std::string::npos;

	// Calculate start and end positions based on object family type.
	startPosForCustCntrl = a_strDataString.find( Open_Controls_Group );
	endPosForCustCntrl = a_strDataString.find( Close_Controls_Group );
	startPosForDCPic = a_strDataString.find( Open_Pictures_Group, endPosForCustCntrl );
	if( startPosForDCPic == std::string::npos )
		startPosForDCPic = a_strDataString.find( Open_Pictures_Group );
	endPosForDCPic = a_strDataString.find( Close_Pictures_Group, startPosForDCPic );

	// Set open and close tags.
	switch( a_FamType )
	{
	case cust_control_fam_type:
		openTag = Open_Control_Group;
		closeTag = Close_Control_Group;
		startPos = startPosForCustCntrl;
		endPos = endPosForCustCntrl;
		break;

	case dc_picture_fam_type:
		openTag = Open_Picture_Group;
		closeTag = Close_Picture_Group;
		startPos = startPosForDCPic;
		endPos = endPosForDCPic;
		break;

	default:
		return false;
	}

	if( (startPos == std::string::npos) ||
		(endPos == std::string::npos) )
	{
		return false;
	}

	// Calculate start and end positions in the data string.
	std::string::size_type foundPos = a_strDataString.find( a_strSearchedString, startPos );
	while( foundPos <= endPos )
	{
		a_StartPos = a_strDataString.rfind( openTag, foundPos );
		a_EndPos = a_strDataString.find( closeTag, foundPos );
		a_EndPos += closeTag.size();

		// Get name of current control.
		std::string strName;
		if( a_StartPos != std::string::npos )
		{
			g_getSubString( a_strDataString, "<name>", "</name>", a_StartPos, strName );
		}

		// Remove all separators from name.
		strName.erase( std::remove_if( strName.begin(), strName.end(), RemoveSeparatorsFromString() ), strName.end() );

		// Check names if there are difference skip this step.
		if( a_strSearchedString != strName )
		{
			foundPos = a_strDataString.find( a_strSearchedString, a_EndPos );
			continue;
		}

		if( (a_StartPos != std::string::npos) &&
			(a_EndPos != std::string::npos) &&
			(a_StartPos < a_EndPos) )
		{
			return true;
		}
	}

	return false;
}

// Calculate position where new data can be added.
std::string::size_type
GDTControlRepresentationManager::calculatePositionForNewData( const std::string &a_strDataString,
															  Control_Family_Type a_FamType ) const
{
	std::string::size_type retPos = std::string::npos;

	switch( a_FamType )
	{
	case cust_control_fam_type:
		retPos = a_strDataString.find( Close_Controls_Group );
		break;

	case dc_picture_fam_type:
		retPos = a_strDataString.find( Close_Controls_Group );
		retPos = a_strDataString.find( Close_Pictures_Group, retPos );
		if( retPos == std::string::npos )
			retPos = a_strDataString.find( Close_Pictures_Group );
		break;

	default:
		break;
	}

	return retPos;
}


} // namespace GDTEditor
