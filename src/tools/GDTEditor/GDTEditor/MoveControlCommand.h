#pragma once

#include "Command.h"

namespace GDTEditor
{

class MoveControlCommand;

class MoveCommandUndoable : public Undoable
{
public:
	// Constructor.
	MoveCommandUndoable( MoveControlCommand *a_pCommand );

	// Destructor.
	~MoveCommandUndoable();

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

class MoveControlCommand : public Command
{
public:
	// Default constructor.
	MoveControlCommand();

	// Destructor.
	~MoveControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
