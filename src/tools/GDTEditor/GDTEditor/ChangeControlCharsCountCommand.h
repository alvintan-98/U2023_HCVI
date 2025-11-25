#pragma once

#include "Command.h"

#include <map>

namespace GDTEditor
{

class GDTEditableControl;
class ChangeControlCharsCountCommand;

class ChangeCharsCountCommandUndoable : public Undoable
{
	typedef std::map< GDTEditableObject*, std::pair<GDT_EDIT_INT, GDT_EDIT_DOUBLE> > ObjectToDataCont_t;
	typedef ObjectToDataCont_t::iterator ObjectToDataContIter_t;
	typedef ObjectToDataCont_t::const_iterator ObjectToDataContConstIter_t;

public:
	// Constructor.
	ChangeCharsCountCommandUndoable( ChangeControlCharsCountCommand *a_pCommand );

	// Destructor.
	~ChangeCharsCountCommandUndoable();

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

class ChangeControlCharsCountCommand : public Command
{
public:
	// Default constructor.
	ChangeControlCharsCountCommand();

	// Destructor.
	~ChangeControlCharsCountCommand();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();
};

} // namespace GDTEditor
