#pragma once

#include "Command.h"

namespace GDTEditor
{

class DeselectControlCommand : public Command
{
public:
	// Default constructor.
	DeselectControlCommand();

	// Destructor.
	~DeselectControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );
};

} // namespace GDTEditor
