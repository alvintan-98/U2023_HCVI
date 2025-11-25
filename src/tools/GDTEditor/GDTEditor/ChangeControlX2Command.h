#pragma once
#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlX2Command;

class ChangeX2CommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeX2CommandUndoable( ChangeControlX2Command *a_pCommand );

	// Destructor.
	~ChangeX2CommandUndoable();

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

class ChangeControlX2Command : public Command
{
public:
	// Default constructor.
	ChangeControlX2Command();

	// Destructor.
	~ChangeControlX2Command();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
