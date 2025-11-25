#pragma once

#include "Command.h"

namespace GDTEditor
{

class AddControlCommand;

class AddCommandUndoable : public Undoable
{
public:
	// Constructor.
	AddCommandUndoable( AddControlCommand *a_pCommand );

	// Destructor.
	~AddCommandUndoable();

	// Save data before and after command work.
	virtual void saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

protected:
	// Undoable object.
	GDTEditableObjectsCont_t m_UndoableObjectsCont;
	// Data structure.
	DataStructure *m_pDataStructure;
	// Working area.
	WorkingAreaWindow *m_pWorkingArea;
};

class AddControlCommand : public Command
{
public:
	// Default constructor.
	AddControlCommand();

	// Destructor.
	~AddControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
