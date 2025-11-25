#pragma once

#include "Command.h"

#include <map>

namespace GDTEditor
{

class GDTEditableControl;
class ChangeControlCustomStateCommand;

class ChangeCustomStateCommandUndoable : public Undoable
{
	typedef std::map<GDTEditableObject*, int> ObjectToDataCont_t;
	typedef ObjectToDataCont_t::iterator ObjectToDataContIter_t;
	typedef ObjectToDataCont_t::const_iterator ObjectToDataContConstIter_t;

public:
	// Constructor.
	ChangeCustomStateCommandUndoable( ChangeControlCustomStateCommand *a_pCommand );

	// Destructor.
	~ChangeCustomStateCommandUndoable();

	// Save data before and after command work.
	virtual void saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

private:
	// Set undoable value of control.
	void setValue( ObjectToDataCont_t &a_ValCont );

private:
	GDTEditableObjectsCont_t m_ObjectsCont;

	ObjectToDataCont_t m_OldDataCont;
	ObjectToDataCont_t m_NewDataCont;

	WorkingAreaWindow *m_pWorkingArea;
};

class ChangeControlCustomStateCommand : public Command
{
public:
	// Default constructor.
	ChangeControlCustomStateCommand();

	// Destructor.
	~ChangeControlCustomStateCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
