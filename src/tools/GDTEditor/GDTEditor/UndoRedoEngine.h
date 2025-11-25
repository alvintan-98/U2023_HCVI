#pragma once

#include "Undoable.h"

#include <list>

namespace GDTEditor
{

class WorkingAreaWindow;

class UndoRedoEngine
{
public:
	enum Undo_Redo_Stack_State{ empty_undo_redo_stack, all_undoes_called, all_redoes_called, in_the_middle_of_stack };

	typedef std::list<Undoable*> UndoableCommandsCont_t;
	typedef UndoableCommandsCont_t::iterator UndoableCommandsContIter_t;
	typedef UndoableCommandsCont_t::const_iterator UndoableCommandsContConstIter_t;

	// Static member function to destroy undoable objects of containers.
	static void destroyUndoable( Undoable *a_pObject )
	{
		delete a_pObject;
		a_pObject = GDT_NULL;
	}

public:
	// Default constructor.
	UndoRedoEngine();

	// Destructor.
	~UndoRedoEngine();

	// Set working area.
	void setWorkingArea( WorkingAreaWindow *a_pWorkingArea );

	// Function to reset undo redo engine.
	void reset( bool a_bDestroy = true );

	// Sets undoable command in undo redo stack.
	void setInUndoRedoStack( Undoable *a_pUndoable );

	// Does undo.
	void undo();

	// Does redo.
	void redo();

	// Functions to manipulate with undo redo actions.
	void setUndoRedoActions( UndoableCommandsCont_t &a_UndoableCommandsCont );
	UndoableCommandsCont_t& getUndoRedoActions();

	// Functions to manipulate with current index.
	void setCurrentIndex( int a_iCurrentIndex );
	int getCurrentIndex();

	// Functions to manipulate with stack state.
	void setStackState( Undo_Redo_Stack_State a_StackState );
	Undo_Redo_Stack_State getStackState() const;

	// Destroy all undoable objects.
	void destroyUndoableObjects( bool a_bDestroy = true );

	// Update GUI.
	void updateGUI();

private:
	// Copy constructor.
	UndoRedoEngine( const UndoRedoEngine &/*a_Obj*/ )
	{
	}

	// Assignment operator.
	UndoRedoEngine& operator=( const UndoRedoEngine &/*a_Obj*/ )
	{
		return *this;
	}

private:
	// Working area.
	WorkingAreaWindow *m_pWorkingArea;

	// Container of undo redo actions.
	UndoableCommandsCont_t m_UndoableCommandsCont;

	// Current index.
	UndoableCommandsContIter_t m_CurrentIndex;

	// Undo redo stack state.
	Undo_Redo_Stack_State m_StackState;
};

} // namespace GDTEditor
