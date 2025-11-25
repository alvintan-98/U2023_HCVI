#pragma once

#include "Command.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class SaveControlCommand : public Command, public DataFileManager
{
public:
	// Default constructor.
	SaveControlCommand();

	// Destructor.
	~SaveControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );
};

} // namespace GDTEditor
