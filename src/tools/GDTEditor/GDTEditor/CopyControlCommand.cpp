#include "CopyControlCommand.h"

#include "wx/dataobj.h"

namespace GDTEditor
{

// Default constructor.
CopyControlCommand::CopyControlCommand()
: Command( Copy_Control_Command )
, DataFileManager()
{
	m_bIsUndoable = true;
}

// Destructor.
CopyControlCommand::~CopyControlCommand()
{
}

// Command working.
void
CopyControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataCopyCutPaste *pActionData = static_cast<ActionDataCopyCutPaste*>( a_pActionData );
	if( !pActionData )
		return;

	// Check selected editable objects.
	if( m_pDataStructure->getSelected().empty() )
		return;

	// Save selected objects in clipboard.
	std::string strData;
	save( m_pDataStructure, strData, true, true );

	// Fill clipboard data.
	pActionData->setClipboard( strData );
}

} // namespace GDTEditor
