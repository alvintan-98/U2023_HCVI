#pragma once

#include "Command.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class PasteControlCommand;

class PasteCommandUndoable : public Undoable
{
public:
	// Constructor.
	PasteCommandUndoable( PasteControlCommand *a_pCommand );

	// Destructor.
	~PasteCommandUndoable();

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

class PasteControlCommand : public Command, public DataFileManager
{
public:
	// Default constructor.
	PasteControlCommand();

	// Destructor.
	~PasteControlCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
