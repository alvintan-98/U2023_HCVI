#pragma once

#include "Command.h"

namespace GDTEditor
{

class DeleteControlCommand;

class DeleteCommandUndoable : public Undoable
{
public:
	// Constructor.
	DeleteCommandUndoable( DeleteControlCommand *a_pCommand );

	// Destructor.
	~DeleteCommandUndoable();

	// Save data before and after command work.
	virtual void saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

private:
	GDTEditableObjectsCont_t m_UndoableObjectsCont;
	DataStructure *m_pDataStructure;
	WorkingAreaWindow *m_pWorkingArea;
};

class DeleteControlCommand : public Command
{
public:
	// Default constructor.
	DeleteControlCommand();

	// Destructor.
	~DeleteControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
