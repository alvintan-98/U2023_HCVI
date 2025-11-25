#pragma once

#include "Command.h"

namespace GDTEditor
{

class ChangeControlCoordsCommand;

class ChangeCoordsCommandUndoable : public Undoable
{
public:
	// Constructor.
	ChangeCoordsCommandUndoable( ChangeControlCoordsCommand *a_pCommand );

	// Destructor.
	~ChangeCoordsCommandUndoable();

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

class ChangeControlCoordsCommand : public Command
{
public:
	// Default constructor.
	ChangeControlCoordsCommand();

	// Destructor.
	~ChangeControlCoordsCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
