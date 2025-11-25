#pragma once

#include "Command.h"

namespace GDTEditor
{

class SelectControlCommand : public Command
{
public:
	// Default constructor.
	SelectControlCommand();

	// Destructor.
	~SelectControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

private:
	// Find object with minimal area.
	// Priority line: controls, lines, rest objects.
	void findMinimalShape( GDTEditableObjectsCont_t &a_EditableObjectsCont );
};

} // namespace GDTEditor
