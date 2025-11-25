#pragma once

#include "Command.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class LoadControlCommand : public Command, public DataFileManager
{
public:
	// Default constructor.
	LoadControlCommand();

	// Destructor.
	~LoadControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );
};

} // namespace GDTEditor
