#include "CommandEngine.h"

#include <algorithm>

namespace GDTEditor
{

// Default constructor.
CommandEngine::CommandEngine()
: m_pUndoRedoEngine( GDT_NULL )
{
}

// Destructor.
CommandEngine::~CommandEngine()
{
	// Destroy registered commands and clear container.
	std::for_each( m_RegisteredCommands.begin(),
				   m_RegisteredCommands.end(),
				   destroyRegisteredCommands );
	m_RegisteredCommands.clear();
}

// Set undo redo engine.
void
CommandEngine::setUndoRedoEngine( UndoRedoEngine *a_pUndoRedoEngine )
{
	m_pUndoRedoEngine = a_pUndoRedoEngine;
}

// Functions to register and unregister commands.
void
CommandEngine::registerCommand( const std::string &a_strCommandName, Command *a_pCommand )
{
	// Add new command to the registered commands container.
	if( !(a_strCommandName.empty()) )
		m_RegisteredCommands.insert( std::make_pair( a_strCommandName, a_pCommand ) );
}

// Function to run command.
/*
	runCommand should register command in undo redo engine.
	Before work call function should calls saveData with before mode
	and after work command call saveData with after modifier.
*/
void
CommandEngine::runCommand( const std::string &a_strCommandName,
						   ActionData *a_pActionData )
{
	// Get command.
	CommandCommandsContIter_t it = m_RegisteredCommands.find( a_strCommandName );
	if( it == m_RegisteredCommands.end() )
	{
		throw ErrorProcessor( Err_Incorrect_Command_Name );
		return;
	}
	Command *pCmd = it->second;
	if( !pCmd )
	{
		throw ErrorProcessor( Err_Incorrect_Command );
		return;
	}

	try
	{
		Undoable *pUnd = pCmd->getUndoable();
		if( pUnd )
		{
			// Check if command is undoable register it into undo redo engine.
			if( m_pUndoRedoEngine )
			{
				m_pUndoRedoEngine->setInUndoRedoStack( pUnd );
			}

			// Save data in command before command call.
			pUnd->saveData( Undoable::before_work, a_pActionData );
		}

		// Call command.
		pCmd->work( a_pActionData );

		if( pUnd )
		{
			// Save data in command after command call.
			pUnd->saveData( Undoable::after_work, a_pActionData );
		}
	}
	catch( ErrorProcessor er )
	{
	}
}

// Function to run command for custom states.
/*
	runCommandForState should register command in undo redo container
	of received representation object.
	Before work call function should calls saveData with before mode
	and after work command call saveData with after modifier.
*/
void
CommandEngine::runCommandForState( const std::string &a_strCommandName,
								   ActionData *a_pActionData,
								   GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep )
{
	if( !a_pCustomDataRep )
		return;

	// Get command.
	CommandCommandsContIter_t it = m_RegisteredCommands.find( a_strCommandName );
	if( it == m_RegisteredCommands.end() )
	{
		throw ErrorProcessor( Err_Incorrect_Command_Name );
		return;
	}
	Command *pCmd = it->second;
	if( !pCmd )
	{
		throw ErrorProcessor( Err_Incorrect_Command );
		return;
	}

	try
	{
		Undoable *pUnd = pCmd->getUndoable();
		if( pUnd )
		{
			// Check if command is undoable add it into undo redo container.
			setUndoRedoDataInCustomDataRep( a_pCustomDataRep, pUnd );

			// Save data in command before command call.
			pUnd->saveData( Undoable::before_work, a_pActionData );
		}

		// Call command.
		pCmd->work( a_pActionData );

		if( pUnd )
		{
			// Save data in command after command call.
			pUnd->saveData( Undoable::after_work, a_pActionData );
		}
	}
	catch( ErrorProcessor er )
	{
	}
}

// Set undo redo data in custom data representation.
void
CommandEngine::setUndoRedoDataInCustomDataRep( GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep, Undoable *a_pUndoable )
{
	if( !a_pCustomDataRep || !a_pUndoable )
		return;

	// This means the undo redo container should be initialized by first parameter or all undoes were called.
	if( !(a_pCustomDataRep->m_SavedUndoableCommandsCont.empty()) &&
		(a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex == -1) )
	{
		a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex = 0;
	}

	int iCheckIndex = a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex;
	if( (iCheckIndex != -1) && (iCheckIndex < (int)(a_pCustomDataRep->m_SavedUndoableCommandsCont.size())) )
		++iCheckIndex;

	if( (iCheckIndex == -1) || (iCheckIndex >= (int)(a_pCustomDataRep->m_SavedUndoableCommandsCont.size())) )
	{
		a_pCustomDataRep->m_SavedUndoableCommandsCont.insert( a_pCustomDataRep->m_SavedUndoableCommandsCont.end(), a_pUndoable );
		a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex = (int)(a_pCustomDataRep->m_SavedUndoableCommandsCont.size()) - 1;

		a_pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::all_redoes_called;
	}
	else
	{
		// Insert element after current index and set new current index.
		if( (a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex != 0) ||
			(a_pCustomDataRep->m_SavedUndoRedoStackState != UndoRedoEngine::all_undoes_called) )
		{
			++a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex;
		}

		UndoRedoEngine::UndoableCommandsContIter_t it = a_pCustomDataRep->m_SavedUndoableCommandsCont.begin();
		std::advance( it, a_pCustomDataRep->m_iSavedUndoRedoCurrentIndex );
		a_pCustomDataRep->m_SavedUndoableCommandsCont.insert( it, a_pUndoable );

		a_pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::in_the_middle_of_stack;
	}
}

} // namespace GDTEditor
