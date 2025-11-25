#pragma once

#include "Command.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class CutControlCommand;

class CutCommandUndoable : public Undoable
{
public:
	// Constructor.
	CutCommandUndoable( CutControlCommand *a_pCommand );

	// Destructor.
	~CutCommandUndoable();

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

class CutControlCommand : public Command, public DataFileManager
{
public:
	// Default constructor.
	CutControlCommand();

	// Destructor.
	~CutControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
