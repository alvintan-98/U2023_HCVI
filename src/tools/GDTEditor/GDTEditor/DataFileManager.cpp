#include "GDTEditingEngine.h"
#include "GDTEditableCustomControl.h"
#include "GDTEditableDCPicture.h"
#include "GDTEditableDCElem.h"
#include "GDTControlRepresentationManager.h"

#include <sstream>

namespace GDTEditor
{

// Default constructor.
DataFileManager::DataFileManager()
: m_LoadingShiftPoint( 0.0, 0.0 )
{
}

// Destructor.
DataFileManager::~DataFileManager()
{
}

// Load.
void
DataFileManager::load( WorkingAreaWindow *a_pWorkingArea,
					   GDTEditingEngine *a_pEditingEngine,
					   DataStructure *a_pDataStructure,
					   const std::string &a_strDataString,
					   const GDT_Edit_Point &a_ShiftPoint,
					   bool a_bIncrementID )
{
	if( !a_pWorkingArea/* || !a_pDataStructure*/ )
		return;

	// Set loading shift point and checker.
	if( a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 ) )
		m_LoadingShiftPoint = a_ShiftPoint;

	m_CreatedObjectsCont.clear();

	// Get controls and pictures.
	std::string strControlsData;
	std::string strPicturesData;
	separateToControlsAndPicturesData( a_strDataString, strControlsData, strPicturesData );

	// Combine controls and custom controls and return corresponding containers.
	DataOfEditableObjects_t controlsCont;
	DataOfEditableObjects_t customControlsCont;
	combineControlsAndCustomControls( strControlsData, controlsCont, customControlsCont );

	// Combine data of pictures and elements.
	DataOfEditableObjects_t picturesCont;
	DataOfEditableObjects_t elemsCont;
	combinePicturesAndElements( strPicturesData, picturesCont, elemsCont );

	// Create controls.
	createControls( controlsCont, a_pWorkingArea, a_pEditingEngine, a_pDataStructure, a_bIncrementID );

	// Create custom controls.
	createCustomControls( customControlsCont, a_pWorkingArea, a_pEditingEngine, a_pDataStructure, a_bIncrementID );

	// Create pictures.
	createPictures( picturesCont, a_pWorkingArea, a_pEditingEngine, a_pDataStructure, a_bIncrementID );

	// Function to create elements.
	createElems( elemsCont, a_pWorkingArea, a_pEditingEngine, a_pDataStructure, a_bIncrementID );
}

// Save.
void
DataFileManager::save( DataStructure *a_pDataStructure,
					   std::string &a_strDataString,
					   bool a_bSelected,
					   bool a_bFromCopyCut )
{
	std::stringstream sstrFileData;
	std::string strCurSpacing = Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Draw all controls.
	if( a_pDataStructure )
	{
		// Open header in data file.
		sstrFileData << Open_Data_File_Header << std::endl;

		// Open controls group in data file.
		sstrFileData << strCurSpacing << Open_Controls_Group << std::endl;

		// Get editable controls container.
		GDTEditableControlsCont_t editableControlsCont = a_pDataStructure->getEditableControlsStructure();

		// Save controls.
		GDTEditableControlsContConstIter_t itControls = editableControlsCont.begin();
		GDTEditableControlsContConstIter_t endItControls = editableControlsCont.end();
		for( ; itControls != endItControls; ++itControls )
		{
			if( a_bSelected )
			{
				if( (*itControls)->isSelected() )
					sstrFileData << (*itControls)->setDataInString( strCurSpacing );
			}
			else
			{
				sstrFileData << (*itControls)->setDataInString( strCurSpacing );
			}
		}

		// Get editable custom controls container.
		GDTEditableCustControlsCont_t editableCustControlsCont = a_pDataStructure->getEditableCustControlsStructure();

		// Save custom controls.
		GDTEditableCustControlsContConstIter_t itCustControls = editableCustControlsCont.begin();
		GDTEditableCustControlsContConstIter_t endItCustControls = editableCustControlsCont.end();
		for( ; itCustControls != endItCustControls; ++itCustControls )
		{
			if( a_bSelected )
			{
				if( (*itCustControls)->isSelected() )
					sstrFileData << (*itCustControls)->setDataInString( strCurSpacing, a_bFromCopyCut );
			}
			else
			{
				sstrFileData << (*itCustControls)->setDataInString( strCurSpacing, a_bFromCopyCut );
			}
		}

		// Close controls group in data file.
		sstrFileData << strCurSpacing << Close_Controls_Group << std::endl;

		// Open pictures group in data file.
		sstrFileData << strCurSpacing << Open_Pictures_Group << std::endl;

		// Open diagram picture in data file.
		strCurSpacing += Spacing_In_Data_File;
		sstrFileData << strCurSpacing << Open_Picture_Group << std::endl;

		// Set diagram in data file.
		strCurSpacing += Spacing_In_Data_File;
		sstrFileData << strCurSpacing << Open_Pic_Name << Pic_Name_Diagram << Close_Pic_Name << std::endl;

		// Open elements in data file.
		sstrFileData << strCurSpacing << Open_Elements_Group << std::endl;

		// Get editable DC elems container.
		GDTEditableDCElemsCont_t editableDCElemsCont = a_pDataStructure->getEditableDCElemsStructure();

		// Save elements.
		GDTEditableDCElemsContConstIter_t itDCElems = editableDCElemsCont.begin();
		GDTEditableDCElemsContConstIter_t endItDCElems = editableDCElemsCont.end();
		for( ; itDCElems != endItDCElems; ++itDCElems )
		{
			if( a_bSelected )
			{
				if( (*itDCElems)->isSelected() )
					sstrFileData << (*itDCElems)->setDataInString( strCurSpacing );
			}
			else
			{
				sstrFileData << (*itDCElems)->setDataInString( strCurSpacing );
			}
		}

		// Close elements in data file.
		sstrFileData << strCurSpacing << Close_Elements_Group << std::endl;

		// Close diagram picture in data file.
		strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
		sstrFileData << strCurSpacing << Close_Picture_Group << std::endl;

		// Get editable DC pictures container.
		GDTEditableDCPicturesCont_t editableDCPicturesCont = a_pDataStructure->getEditableDCPicturesStructure();

		// Save pictures.
		GDTEditableDCPicturesContConstIter_t itDCPicturtes = editableDCPicturesCont.begin();
		GDTEditableDCPicturesContConstIter_t endItDCPicturtes = editableDCPicturesCont.end();
		for( ; itDCPicturtes != endItDCPicturtes; ++itDCPicturtes )
		{
			if( a_bSelected )
			{
				if( (*itDCPicturtes)->isSelected() )
					sstrFileData << (*itDCPicturtes)->setDataInString( strCurSpacing );
			}
			else
			{
				sstrFileData << (*itDCPicturtes)->setDataInString( strCurSpacing );
			}
		}

		// Close pictures group in data file.
		strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
		sstrFileData << strCurSpacing << Close_Pictures_Group << std::endl;

		// Close header in data file.
		sstrFileData << Close_Data_File_Header << std::endl;

		a_strDataString = sstrFileData.str();
	}
}

// Loading.

// Separate the base data string to controls and pictures sub strings.
void
DataFileManager::separateToControlsAndPicturesData( const std::string &a_strDataString,
												    std::string &a_strControlsData,
												    std::string &a_strPicturesData )
{
	a_strControlsData.clear();
	a_strPicturesData.clear();

	std::string::size_type curPos;

	// Get controls data from main file.
	curPos = g_getSubString( a_strDataString, Open_Controls_Group, Close_Controls_Group, 0, a_strControlsData );

	// Get pictures data from main file.
	g_getSubString( a_strDataString, Open_Pictures_Group, Close_Pictures_Group, curPos, a_strPicturesData );
	// If something changed in data file and pictures becomes first this part of code should be worked.
	if( a_strPicturesData.empty() )
		g_getSubString( a_strDataString, Open_Pictures_Group, Close_Pictures_Group, 0, a_strPicturesData );
}

// Function to combine controls and custom controls and return corresponding containers.
void
DataFileManager::combineControlsAndCustomControls( const std::string &a_strControlsData,
												   DataOfEditableObjects_t &a_ControlsCont,
												   DataOfEditableObjects_t &a_CustomControlsCont )
{
	a_ControlsCont.clear();
	a_CustomControlsCont.clear();

	if( a_strControlsData.empty() )
		return;

	// Look through controls data and separate controls and custom controls.
	std::string::size_type curPos = 0;
	while( curPos != std::string::npos )
	{
		// Get current control data.
		std::string strCurControlData;
		curPos = g_getSubString( a_strControlsData, Open_Control_Group, Close_Control_Group, curPos, strCurControlData );
		if( strCurControlData.empty() )
			break;

		// Check if control is custom or not and combine it in corresponding container.
		std::string strCustom;
		g_getSubString( strCurControlData, Open_Cntrl_Type, Close_Cntrl_Type, 0, strCustom );
		// Make case sensitive.
		g_makeStringCaseSensitive( strCustom, strCustom );
		if( strCustom == Cntrl_Type_Custom )
			a_CustomControlsCont.push_back( strCurControlData );
		else
			a_ControlsCont.push_back( strCurControlData );
	}
}

// Function to combine data of pictures and elements.
void
DataFileManager::combinePicturesAndElements( const std::string &a_strPicturesData,
											 DataOfEditableObjects_t &a_PicturesCont,
											 DataOfEditableObjects_t &a_ElemsCont )
{
	a_PicturesCont.clear();
	a_ElemsCont.clear();

	if( a_strPicturesData.empty() )
		return;

	// Look through pictures data and separate pictures and elements.
	std::string::size_type curPos = 0;
	while( curPos != std::string::npos )
	{
		// Get current picture data.
		std::string strCurPictureData;
		curPos = g_getSubString( a_strPicturesData, Open_Picture_Group, Close_Picture_Group, curPos, strCurPictureData );
		if( strCurPictureData.empty() )
			break;

		// Check if picture is diagram or not and combine pictures or elements in corresponding containers.
		std::string strDiagram;
		g_getSubString( strCurPictureData, Open_Pic_Name, Close_Pic_Name, 0, strDiagram );
		if( strDiagram == Pic_Name_Diagram )
		{
			// Get elements data.
			std::string strElemsData;
			g_getSubString( strCurPictureData, Open_Elements_Group, Close_Elements_Group, 0, strElemsData );

			// Combine elements in container.
			combineElements( strElemsData, a_ElemsCont );
		}
		else
			a_PicturesCont.push_back( strCurPictureData );
	}
}

// Function to combine elements.
void
DataFileManager::combineElements( const std::string &a_strElemsData,
								  DataOfEditableObjects_t &a_ElemsCont )
{
	a_ElemsCont.clear();

	if( a_strElemsData.empty() )
		return;

	// Look through elements data and separate them.
	std::string::size_type curPos = 0;
	while( curPos != std::string::npos )
	{
		// Get current element data.
		std::string strCurElemData;
		curPos = g_getSubString( a_strElemsData, Open_Element_Group, Close_Element_Group, curPos, strCurElemData );
		if( strCurElemData.empty() )
			break;
		a_ElemsCont.push_back( strCurElemData );
	}
}

// Function to create controls.
void
DataFileManager::createControls( DataOfEditableObjects_t &a_ControlsCont,
								 WorkingAreaWindow *a_pWorkingArea,
								 GDTEditingEngine *a_pEditingEngine,
								 DataStructure *a_pDataStructure,
								 bool a_bIncrementID )
{
	if( !a_pEditingEngine )
		return;

	// Check if application in create custom objects mode return from this function.
	if( a_pEditingEngine->getInCreateCustomMode() )
		return;

	createObjects( a_ControlsCont, a_pWorkingArea, a_pEditingEngine,
				   a_pDataStructure, control_fam_type, true, a_bIncrementID );
}

// Function to create custom controls.
void
DataFileManager::createCustomControls( DataOfEditableObjects_t &a_CustomControlsCont,
									   WorkingAreaWindow *a_pWorkingArea,
									   GDTEditingEngine *a_pEditingEngine,
									   DataStructure *a_pDataStructure,
									   bool a_bIncrementID )
{
	if( !a_pEditingEngine )
		return;

	if( a_pEditingEngine->getInCreateCustomMode() )
	{
		DataOfEditableObjects_t elemsCont;
		separateCustomObjectToElements( a_CustomControlsCont, elemsCont, cust_control_fam_type );
		createObjects( elemsCont, a_pWorkingArea, a_pEditingEngine,
					   a_pDataStructure, dc_elem_fam_type, true, a_bIncrementID );
		elemsCont.clear();
	}
	else
	{
		createObjects( a_CustomControlsCont, a_pWorkingArea, a_pEditingEngine,
					   a_pDataStructure, cust_control_fam_type, true, a_bIncrementID );
	}
}

// Function to create pictures.
void
DataFileManager::createPictures( DataOfEditableObjects_t &a_PicturesCont,
								 WorkingAreaWindow *a_pWorkingArea,
								 GDTEditingEngine *a_pEditingEngine,
								 DataStructure *a_pDataStructure,
								 bool a_bIncrementID )
{
	if( !a_pEditingEngine )
		return;

	if( a_pEditingEngine->getInCreateCustomMode() )
	{
		DataOfEditableObjects_t elemsCont;
		separateCustomObjectToElements( a_PicturesCont, elemsCont, dc_picture_fam_type );
		createObjects( elemsCont, a_pWorkingArea, a_pEditingEngine,
					   a_pDataStructure, dc_elem_fam_type, true, a_bIncrementID );
		elemsCont.clear();
	}
	else
	{
		createObjects( a_PicturesCont, a_pWorkingArea, a_pEditingEngine,
					   a_pDataStructure, dc_picture_fam_type, true, a_bIncrementID );
	}
}

// Function to create elements.
void
DataFileManager::createElems( DataOfEditableObjects_t &a_ElemsCont,
							  WorkingAreaWindow *a_pWorkingArea,
							  GDTEditingEngine *a_pEditingEngine,
							  DataStructure *a_pDataStructure,
							  bool a_bIncrementID )
{
	createObjects( a_ElemsCont, a_pWorkingArea, a_pEditingEngine,
				   a_pDataStructure, dc_elem_fam_type, true, a_bIncrementID );
}

// Function to create objects.
void
DataFileManager::createObjects( DataOfEditableObjects_t &a_ObjectsCont,
								WorkingAreaWindow *a_pWorkingArea,
								GDTEditingEngine *a_pEditingEngine,
								DataStructure *a_pDataStructure,
								Control_Family_Type a_FamilyType,
								bool a_bAddToStructure,
								bool a_bIncrementID )
{
	if( !a_pWorkingArea || !a_pEditingEngine || a_ObjectsCont.empty() )
		return;

	// Get control representation data manager view.
	GDTControlRepresentationManager *pControlRepresentationManager = a_pEditingEngine->getControlRepresentationManager();
	if( !pControlRepresentationManager )
		return;

	// Set open and close tags.
	std::string strOpenTag;
	std::string strCloseTag;
	switch( a_FamilyType )
	{
	case control_fam_type:
	case cust_control_fam_type:
		strOpenTag = Open_Cntrl_Type;
		strCloseTag = Close_Cntrl_Type;
		break;

	case dc_picture_fam_type:
		strOpenTag = Open_Pic_Name;
		strCloseTag = Close_Pic_Name;
		break;

	case dc_elem_fam_type:
		strOpenTag = Open_Elem_Type;
		strCloseTag = Close_Elem_Type;
		break;

	default:
		return;
	}

	// Look through objects data container and create objects.
	DataOfEditableObjectsConstIter_t it = a_ObjectsCont.begin();
	DataOfEditableObjectsConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		// Get control type.
		std::string strType;
		g_getSubString( *it, strOpenTag, strCloseTag, 0, strType );
		// Make type case sensitive.
		g_makeStringCaseSensitive( strType, strType );

		// Get representation data.
		if( (a_FamilyType == control_fam_type) &&
			(strType == Cntrl_Type_Text_From_File_Data) )
		{
			strType = Cntrl_Type_Text;
		}
		else if( (a_FamilyType == dc_elem_fam_type) &&
				 (strType == Elem_Type_Text_From_File_Data) )
		{
			strType = Elem_Type_Text;
		}
		else if( a_FamilyType == cust_control_fam_type )
		{
			strType = Cntrl_Type_Custom;
		}
		else if( a_FamilyType == dc_picture_fam_type )
		{
			strType = Pic_Name_As_Type;
		}

		const GDTEditableControlRepresentation *pRepData = pControlRepresentationManager->getRepresentationData( strType );
		if( !pRepData )
			continue;

		// Create object based on representation data.
		GDTEditableObject *pObject = GDTEditingEngine::createEditableObject( a_pEditingEngine, pRepData,
																			 a_pWorkingArea, a_bIncrementID );
		if( !pObject )
			continue;

		try
		{
			// Create object.
 			if( pObject->getObjectChecker() )
			{
				pObject->createObject();
				pObject->prepareObject();
			}

			// Read from file
			pObject->setDataFromString( *it, m_LoadingShiftPoint );
		}
		catch( ErrorProcessor er )
		{
			// If something is incorrect remove object.
			delete pObject;
			pObject = GDT_NULL;
		}

		try
		{
			// Add object in data structure.
			if( a_bAddToStructure && a_pDataStructure )
				a_pDataStructure->addToStructure( pObject );
		}
		catch( ErrorProcessor er )
		{
		}

		// Add to created objects container.
		m_CreatedObjectsCont.push_back( pObject );
	}
}

// Separate custom objects to simple elements.
void
DataFileManager::separateCustomObjectToElements( const DataOfEditableObjects_t &a_CustomObjectsCont,
												 DataOfEditableObjects_t &a_CustomElementsCont,
												 Control_Family_Type a_FamType )
{
	a_CustomElementsCont.clear();

	if( (a_FamType != cust_control_fam_type) && (a_FamType != dc_picture_fam_type) )
		return;

	// Look through container of controls data and separate elements in it.
	DataOfEditableObjectsConstIter_t it = a_CustomObjectsCont.begin();
	DataOfEditableObjectsConstIter_t endIt = a_CustomObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( (*it).empty() )
			continue;

		// Get shift point from current data string.
		GDT_Edit_Point shiftPoint = getShiftPointFromDataString( *it, a_FamType );
		if( (shiftPoint.x() == INCORRECT_POINT_COORD) ||
			(shiftPoint.y() == INCORRECT_POINT_COORD) )
		{
			continue;
		}

		std::string strElemsData = "";

		// Check if family type is custom control get corresponding elements data based on current state.
		if( a_FamType == cust_control_fam_type )
		{
			// Get current state for custom control and get elements string data.
			int iCurState = getCurrentStateFromDataString( *it );
			if( iCurState < 0 )
				continue;

			strElemsData = getCurrentStateElements( *it, iCurState );
		}
		else
		{
			// Get elements from data string.
			g_getSubString( *it, Open_Elements_Group, Close_Elements_Group, 0, strElemsData );
		}

		// Separate elements data string to elements.
		if( strElemsData.empty() )
			continue;

		std::string::size_type curPos = 0;
		while( curPos != std::string::npos )
		{
			std::string strElemData = "";
			curPos = g_getSubString( strElemsData, Open_Element_Group, Close_Element_Group, curPos, strElemData );
			if( !(strElemData.empty()) )
			{
				changeCoordsByShiftPoint( strElemData, shiftPoint );
				a_CustomElementsCont.push_back( strElemData );
			}
		}
	}
}

// Get current state from data string.
int
DataFileManager::getCurrentStateFromDataString( const std::string &a_strDataString )
{
	int iCurState = -1;
	std::string strCurState;
	std::string::size_type foundPos = g_getSubString( a_strDataString, Open_Cntrl_State, Close_Cntrl_State, 0, strCurState );
	if( !(strCurState.empty()) )
	{
		std::istringstream inpStream( strCurState );
		if( inpStream >> iCurState )
			return iCurState;
	}

	return iCurState;
}

// Get current state elements from custom control data string.
std::string
DataFileManager::getCurrentStateElements( const std::string &a_strDataString, int a_iCurState )
{
	std::string strElementsData = "";

	std::string::size_type curPos = 0;
	int iIndex = 0;
	while( iIndex <= a_iCurState )
	{
		std::string strPicturesData = "";
		curPos = g_getSubString( a_strDataString, Open_Picture_Group, Close_Picture_Group, curPos, strPicturesData );
		if( curPos == std::string::npos )
			return strElementsData;

		// Set elements of current index.
		if( iIndex == a_iCurState )
		{
			g_getSubString( strPicturesData, Open_Elements_Group, Close_Elements_Group, 0, strElementsData );
		}

		++iIndex;
	}

	return strElementsData;
}

// Get shift point from data string.
GDT_Edit_Point
DataFileManager::getShiftPointFromDataString( const std::string a_strDataString, Control_Family_Type a_FamType )
{
	GDT_Edit_Point retPoint( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD );

	// Set appropriate open and close tags for shift point.
	std::string strOpenXTag = "";
	std::string strCloseXTag = "";
	std::string strOpenYTag = "";
	std::string strCloseYTag = "";

	switch( a_FamType )
	{
	case cust_control_fam_type:
		strOpenXTag = Open_Cntrl_X1;
		strCloseXTag = Close_Cntrl_X1;
		strOpenYTag = Open_Cntrl_Y1;
		strCloseYTag = Close_Cntrl_X1;
		break;

	case dc_picture_fam_type:
		strOpenXTag = Open_Pic_OffX;
		strCloseXTag = Close_Pic_OffX;
		strOpenYTag = Open_Pic_OffY;
		strCloseYTag = Close_Pic_OffY;
		break;

	default:
		return retPoint;
	}

	std::string strCoord = "";
	GDT_EDIT_INT iCoord = (GDT_EDIT_INT)INCORRECT_POINT_COORD;

	// Get X coordinate of shift point.
	g_getSubString( a_strDataString, strOpenXTag, strCloseXTag, 0, strCoord );
	if( !(strCoord.empty()) )
	{
		std::istringstream inpStream( strCoord );
		if( inpStream >> iCoord )
			retPoint.x() = iCoord;
	}

	// Get Y coordinate of shift point.
	g_getSubString( a_strDataString, strOpenYTag, strCloseYTag, 0, strCoord );
	if( !(strCoord.empty()) )
	{
		std::istringstream inpStream( strCoord );
		if( inpStream >> iCoord )
			retPoint.y() = iCoord;
	}

	return retPoint;
}

// Change single coordinate.
void
DataFileManager::changeSigleCoordinate( std::string &a_strDataString, GDT_EDIT_DOUBLE a_Shift,
									    const std::string &a_strOpenTag, const std::string &a_strCloseTag )
{
	std::string strCoord = "";
	int iCoord = 0;

	std::string::size_type startPos = 0;

	// Get coordinates string.
	g_getSubString( a_strDataString, a_strOpenTag, a_strCloseTag, 0, strCoord );

	// Get start and end positions of current coordinates.
	startPos = a_strDataString.find( a_strOpenTag );
	if( startPos == std::string::npos )
		return;
	startPos += a_strOpenTag.size();

	// Change coordinate.
	std::istringstream inpStream( strCoord );
	if( inpStream >> iCoord )
	{
		iCoord += (GDT_EDIT_INT)a_Shift;

		// Remove old coordinate from data string.
		a_strDataString.erase( startPos, strCoord.size() );

		// Set new coordinate in string.
		std::ostringstream outputStream;
		outputStream << iCoord;
		a_strDataString.insert( startPos, outputStream.str() );
	}
}

// Change coordinates by shift point in data string.
void
DataFileManager::changeCoordsByShiftPoint( std::string &a_strDataString, const GDT_Edit_Point &a_ShiftPoint )
{
	// Get type.
	std::string strType;
	g_getSubString( a_strDataString, Open_Elem_Type, Close_Elem_Type, 0, strType );
	if( strType.empty() )
		return;

	// Change x1 coordinate.
	changeSigleCoordinate( a_strDataString, a_ShiftPoint.x(), Open_Elem_X1, Close_Elem_X1 );
	// Change y1 coordinate.
	changeSigleCoordinate( a_strDataString, a_ShiftPoint.y(), Open_Elem_Y1, Close_Elem_Y1 );

	if( strType == Elem_Type_Line )
	{
		// Change x2 coordinate.
		changeSigleCoordinate( a_strDataString, a_ShiftPoint.x(), Open_Elem_X2, Close_Elem_X2 );
		// Change y2 coordinate.
		changeSigleCoordinate( a_strDataString, a_ShiftPoint.y(), Open_Elem_Y2, Close_Elem_Y2 );
	}
}

// Saving.

} // namespace GDTEditor
