#include "LoadControlCommand.h"
#include "WorkingAreaWindow.h"

#include <fstream>
#include <sstream>

namespace GDTEditor
{

// Default constructor.
LoadControlCommand::LoadControlCommand()
: Command( Load_Control_Command )
, DataFileManager()
{
}

// Destructor.
LoadControlCommand::~LoadControlCommand()
{
}

// Command working.
void
LoadControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataLoadSave *pActionData = static_cast<ActionDataLoadSave*>( a_pActionData );
	if( !pActionData || !m_pDataStructure )
		return;

	// Get working area.
	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	// Get editing engine.
	GDTEditingEngine *pEditingEngine = pActionData->getEditingEngine();
	if( !pEditingEngine )
		return;

	// Read data from file.
	std::string strFileData;
	std::ifstream fileData( pActionData->getFilePath().c_str() );
	if( !fileData.is_open() )
	{
		std::string strErrorString = Err_File_Doesnt_Open_For_Read;
		std::string::size_type iIndex = strErrorString.find( "%s" );
		if( iIndex != std::string::npos )
			strErrorString.replace( iIndex, 2, pActionData->getFilePath() );
		throw ErrorProcessor( strErrorString );
		return;
	}
	std::stringstream sstrFileBuff;
	sstrFileBuff << fileData.rdbuf();
	strFileData = sstrFileBuff.str();
	fileData.close();

	// Load from file.
	load( pWorkingArea, pEditingEngine, m_pDataStructure, strFileData );

	// Update view.
	pWorkingArea->Refresh();

	// Set scrolling area.
	pWorkingArea->SetScrollingArea();

	// Update created custom control if application in corresponding mode.
	if( pWorkingArea->GetInCreateCustomMode() )
		pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

	// Update properties.
	pWorkingArea->SetEditableObjectProp();

	// Update global properties.
	pWorkingArea->DeleteAllDataFromGlobalProp();
	pWorkingArea->SetEditableControlsGlobalProp( m_pDataStructure->getEditableControlsStructure() );
	pWorkingArea->SetEditableCustomControlsGlobalProp( m_pDataStructure->getEditableCustControlsStructure() );
	pWorkingArea->SetEditableDCElemsGlobalProp( m_pDataStructure->getEditableDCElemsStructure() );
	pWorkingArea->SetEditableDCPicturesGlobalProp( m_pDataStructure->getEditableDCPicturesStructure() );
}

} // namespace GDTEditor
