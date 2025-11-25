#pragma once

#include "Command.h"

namespace GDTEditor
{

class GDTEditableControl;
class RenameControlCommand;

class RenameCommandUndoable : public Undoable
{
public:
	// Constructor.
	RenameCommandUndoable( RenameControlCommand *a_pCommand );

	// Destructor.
	~RenameCommandUndoable();

	// Save data before and after command work.
	virtual void saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

private:
	// Set undoable value of control.
	void setValue( const std::string &a_strValue );

private:
	GDTEditableControl *m_pControl;

	std::string m_strOldName;
	std::string m_strNewName;

	WorkingAreaWindow *m_pWorkingArea;
};

class RenameControlCommand : public Command
{
public:
	// Default constructor.
	RenameControlCommand();

	// Destructor.
	~RenameControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
