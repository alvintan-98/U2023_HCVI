#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlHeightCommand;

class ChangeHeightCommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeHeightCommandUndoable( ChangeControlHeightCommand *a_pCommand );

	// Destructor.
	~ChangeHeightCommandUndoable();

	// Save data before and after command work.
	virtual void saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

private:
	CoordsToObjectCont_t m_OldUndoableObjectCont;
	CoordsToObjectCont_t m_NewUndoableObjectCont;

	WorkingAreaWindow *m_pWorkingArea;
};

class ChangeControlHeightCommand : public Command
{
public:
	// Default constructor.
	ChangeControlHeightCommand();

	// Destructor.
	~ChangeControlHeightCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
