#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlWidthCommand;

class ChangeWidthCommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeWidthCommandUndoable( ChangeControlWidthCommand *a_pCommand );

	// Destructor.
	~ChangeWidthCommandUndoable();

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

class ChangeControlWidthCommand : public Command
{
public:
	// Default constructor.
	ChangeControlWidthCommand();

	// Destructor.
	~ChangeControlWidthCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
