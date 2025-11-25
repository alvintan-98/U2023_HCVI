#pragma once

#include "Command.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class CopyControlCommand : public Command, public DataFileManager
{
public:
	// Default constructor.
	CopyControlCommand();

	// Destructor.
	~CopyControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );
};

} // namespace GDTEditor
