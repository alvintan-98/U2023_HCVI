#include "SaveControlCommand.h"

#include <fstream>
#include <sstream>

namespace GDTEditor
{

// Default constructor.
SaveControlCommand::SaveControlCommand()
: Command( Save_Control_Command )
, DataFileManager()
{
}

// Destructor.
SaveControlCommand::~SaveControlCommand()
{
}

// Command working.
void
SaveControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataLoadSave *pActionData = static_cast<ActionDataLoadSave*>( a_pActionData );
	if( !pActionData || !m_pDataStructure )
		return;

	// Load from file.
	std::string strData;
	save( m_pDataStructure, strData );

	// Create saving file.
	std::ofstream fileData( pActionData->getFilePath().c_str() );
	if( !fileData.is_open() )
	{
		std::string strErrorString = Err_File_Doesnt_Open_For_Write;
		std::string::size_type iIndex = strErrorString.find( "%s" );
		if( iIndex != std::string::npos )
			strErrorString.replace( iIndex, 2, pActionData->getFilePath() );
		throw ErrorProcessor( strErrorString );
	}
	fileData << strData;
	fileData.close();
}

} // namespace GDTEditor
