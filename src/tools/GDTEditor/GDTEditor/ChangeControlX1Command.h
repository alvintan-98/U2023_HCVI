#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlX1Command;

class ChangeX1CommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeX1CommandUndoable( ChangeControlX1Command *a_pCommand );

	// Destructor.
	~ChangeX1CommandUndoable();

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

class ChangeControlX1Command : public Command
{
public:
	// Default constructor.
	ChangeControlX1Command();

	// Destructor.
	~ChangeControlX1Command();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
