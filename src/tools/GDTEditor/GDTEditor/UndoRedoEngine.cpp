#include "WorkingAreaWindow.h"

#include <algorithm>

namespace GDTEditor
{

/*
	If m_CurrentIndex is end and m_UndoableCommandsCont is empty undo and redo should be disabled.
	If m_CurrentIndex is end and m_UndoableCommandsCont is not empty undo should be disabled and redo enabled.
	If m_CurrentIndex is the las element of the container undo should be enabled and redo disabled.
	In other cases undo and redo should be enabled.
*/

// Default constructor.
UndoRedoEngine::UndoRedoEngine()
: m_pWorkingArea( GDT_NULL )
, m_StackState( empty_undo_redo_stack )
{
	m_CurrentIndex = m_UndoableCommandsCont.end();
}

// Destructor.
UndoRedoEngine::~UndoRedoEngine()
{
	destroyUndoableObjects();
}

// Set working area.
void
UndoRedoEngine::setWorkingArea( WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;
}

// Function to reset undo redo engine.
void
UndoRedoEngine::reset( bool a_bDestroy )
{
	destroyUndoableObjects( a_bDestroy );
	m_CurrentIndex = m_UndoableCommandsCont.end();
	m_StackState = empty_undo_redo_stack;
}

// Sets undoable command in undo redo stack.
void
UndoRedoEngine::setInUndoRedoStack( Undoable *a_pUndoable )
{
#if 0
	UndoableCommandsContIter_t checkIter = m_CurrentIndex;
	// This means the undo redo container should be initialized by first parameter or all undoes were called.
	if( !(m_UndoableCommandsCont.empty()) &&
		(m_StackState == all_undoes_called) )
	{
		m_CurrentIndex = m_UndoableCommandsCont.begin();
	}
	else
	{
		if( checkIter != m_UndoableCommandsCont.end() )
			++checkIter;
	}

	if( checkIter == m_UndoableCommandsCont.end() )
	{
		m_CurrentIndex = m_UndoableCommandsCont.insert( m_UndoableCommandsCont.end(), a_pUndoable );

		m_StackState = all_redoes_called;
	}
	else
	{
		// Insert element after current index and set new current index.
		if( m_CurrentIndex != m_UndoableCommandsCont.begin() )
			++m_CurrentIndex;

		m_CurrentIndex = m_UndoableCommandsCont.insert( m_CurrentIndex, a_pUndoable );

		m_StackState = in_the_middle_of_stack;
	}
#endif
	// This means the undo redo container should be initialized by first parameter or all undoes were called.
	if( !(m_UndoableCommandsCont.empty()) &&
		(m_CurrentIndex == m_UndoableCommandsCont.end()) )
	{
		m_CurrentIndex = m_UndoableCommandsCont.begin();
	}

	UndoableCommandsContIter_t checkIter = m_CurrentIndex;
	if( checkIter != m_UndoableCommandsCont.end() )
		++checkIter;

	if( checkIter == m_UndoableCommandsCont.end() )
	{
		m_CurrentIndex = m_UndoableCommandsCont.insert( m_UndoableCommandsCont.end(), a_pUndoable );

		m_StackState = all_redoes_called;
	}
	else
	{
		// Insert element after current index and set new current index.
		if( (m_CurrentIndex != m_UndoableCommandsCont.begin()) || (m_StackState != all_undoes_called) )
			++m_CurrentIndex;

		m_CurrentIndex = m_UndoableCommandsCont.insert( m_CurrentIndex, a_pUndoable );

		m_StackState = in_the_middle_of_stack;
	}

	// Set saved checker in false.
	if( m_pWorkingArea )
	{
		if( m_pWorkingArea->GetInCreateCustomMode() )
			m_pWorkingArea->SetSavingCheckerOfCustomControl( false );
		else
			m_pWorkingArea->SetSavingChecker( false );
	}

	// Update GUI.
	updateGUI();
}

// Does undo.
void
UndoRedoEngine::undo()
{
	// Check if is possible to call undo.
	if( m_CurrentIndex != m_UndoableCommandsCont.end() )
	{
		try
		{
			// Call undo for current index.
			(*m_CurrentIndex)->undo();
		}
		catch( ErrorProcessor er )
		{
		}

		// Decrement the current index.
		if( m_CurrentIndex == m_UndoableCommandsCont.begin() )
		{
			m_CurrentIndex = m_UndoableCommandsCont.end();
			m_StackState = all_undoes_called;
		}
		else
		{
			--m_CurrentIndex;
			m_StackState = in_the_middle_of_stack;
		}
	}
	else
	{
		m_StackState = (m_UndoableCommandsCont.empty() ? empty_undo_redo_stack : all_undoes_called);
	}

	// Update GUI.
	updateGUI();
}

// Does redo.
void
UndoRedoEngine::redo()
{
	// Check if the current index refers to the last element of container.
	UndoableCommandsContIter_t lastIndex = m_CurrentIndex;
	if( m_CurrentIndex == m_UndoableCommandsCont.end() )
	{
		m_CurrentIndex = m_UndoableCommandsCont.begin();
		lastIndex = m_CurrentIndex;
	}
	else
	{
		++lastIndex;
	}
	if( lastIndex != m_UndoableCommandsCont.end() )
	{
		// Set new current index.
		m_CurrentIndex = lastIndex;

		try
		{
			// Call redo for current index.
			(*m_CurrentIndex)->redo();
		}
		catch( ErrorProcessor er )
		{
		}

		++lastIndex;
		if( lastIndex == m_UndoableCommandsCont.end() )
			m_StackState = all_redoes_called;
		else
			m_StackState = in_the_middle_of_stack;
	}
	else
	{
		m_StackState = (m_UndoableCommandsCont.empty() ? empty_undo_redo_stack : all_redoes_called);
	}

	// Update GUI.
	updateGUI();
}

// Functions to manipulate with undo redo actions.
void
UndoRedoEngine::setUndoRedoActions( UndoableCommandsCont_t &a_UndoableCommandsCont )
{
	m_UndoableCommandsCont = a_UndoableCommandsCont;
}

UndoRedoEngine::UndoableCommandsCont_t&
UndoRedoEngine::getUndoRedoActions()
{
	return m_UndoableCommandsCont;
}

// Functions to manipulate with current index.
void
UndoRedoEngine::setCurrentIndex( int a_iCurrentIndex )
{
	// Check index position and try to set current index.
	if( (a_iCurrentIndex == -1) || m_UndoableCommandsCont.empty() )
	{
		m_CurrentIndex = m_UndoableCommandsCont.end();
		return;
	}

	m_CurrentIndex = m_UndoableCommandsCont.begin();
	while( a_iCurrentIndex > 0 )
	{
		++m_CurrentIndex;
		--a_iCurrentIndex;
	}
}

int
UndoRedoEngine::getCurrentIndex()
{
	// Return -1 if current index is end of container.
	if( m_CurrentIndex == m_UndoableCommandsCont.end() )
		return -1;

	int iCurrentIndex = 0;

	// Find position of current index.
	UndoableCommandsContIter_t it = m_UndoableCommandsCont.begin();
	while( it != m_CurrentIndex )
	{
		++iCurrentIndex;
		++it;
	}

	return iCurrentIndex;
}

// Functions to manipulate with stack state.
void
UndoRedoEngine::setStackState( Undo_Redo_Stack_State a_StackState )
{
	m_StackState = a_StackState;
}

UndoRedoEngine::Undo_Redo_Stack_State
UndoRedoEngine::getStackState() const
{
	return m_StackState;
}

// Destroy all undoable objects.
void
UndoRedoEngine::destroyUndoableObjects( bool a_bDestroy )
{
	if( a_bDestroy )
	{
		std::for_each( m_UndoableCommandsCont.begin(),
					   m_UndoableCommandsCont.end(),
					   destroyUndoable );
	}
	m_UndoableCommandsCont.clear();

	if( m_pWorkingArea )
	{
		m_pWorkingArea->EnableUndoTool( false );
		m_pWorkingArea->EnableRedoTool( false );
	}
}

// Update GUI.
void
UndoRedoEngine::updateGUI()
{
	if( m_pWorkingArea )
	{
		switch( getStackState() )
		{
		case empty_undo_redo_stack:
			m_pWorkingArea->EnableUndoTool( false );
			m_pWorkingArea->EnableRedoTool( false );
			break;

		case all_undoes_called:
			m_pWorkingArea->EnableUndoTool( false );
			m_pWorkingArea->EnableRedoTool( true );
			break;

		case all_redoes_called:
			m_pWorkingArea->EnableUndoTool( true );
			m_pWorkingArea->EnableRedoTool( false );
			break;

		case in_the_middle_of_stack:
			m_pWorkingArea->EnableUndoTool( true );
			m_pWorkingArea->EnableRedoTool( true );
			break;

		default:
			break;
		}
	}
}

} // namespace GDTEditor
