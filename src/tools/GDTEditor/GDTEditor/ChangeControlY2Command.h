#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlY2Command;

class ChangeY2CommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeY2CommandUndoable( ChangeControlY2Command *a_pCommand );

	// Destructor.
	~ChangeY2CommandUndoable();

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

class ChangeControlY2Command : public Command
{
public:
	// Default constructor.
	ChangeControlY2Command();

	// Destructor.
	~ChangeControlY2Command();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
