#pragma once

#include "Command.h"

#include <map>

namespace GDTEditor
{

class CommandEngine
{
	typedef std::map<std::string, Command*> CommandCommandsCont_t;
	typedef CommandCommandsCont_t::iterator CommandCommandsContIter_t;
	typedef CommandCommandsCont_t::const_iterator CommandCommandsContConstIter_t;

	// Static function to destroy registered commands.
	static void destroyRegisteredCommands( std::pair<std::string, Command*> a_Data )
	{
		delete a_Data.second;
		a_Data.second = GDT_NULL;
	}

public:
	// Default constructor.
	CommandEngine();

	// Destructor.
	~CommandEngine();

	// Set undo redo engine.
	void setUndoRedoEngine( UndoRedoEngine *a_pUndoRedoEngine );

	// Functions to register and unregister commands.
	void registerCommand( const std::string &a_strCommandName, Command *a_pCommand );
	// Function to run command.
	/*
		runCommand should register command in undo redo engine.
		Before work call function should calls saveData with before mode
		and after work command call saveData with after modifier.
	*/
	void runCommand( const std::string &a_strCommandName,
					 ActionData *a_pActionData );

	// Function to run command for custom states.
	/*
		runCommandForState should register command in undo redo container
		of received representation object.
		Before work call function should calls saveData with before mode
		and after work command call saveData with after modifier.
	*/
	void runCommandForState( const std::string &a_strCommandName,
							 ActionData *a_pActionData,
							 GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep );

private:
	// Set undo redo data in custom data representation.
	void setUndoRedoDataInCustomDataRep( GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep, Undoable *a_pUndoable );

private:
	// Copy constructor.
	CommandEngine( const CommandEngine &/*a_Obj*/ )
	{
	}

	// Assignment operator.
	CommandEngine& operator=( const CommandEngine &/*a_Obj*/ )
	{
		return *this;
	}

private:
	// Registered commands container.
	CommandCommandsCont_t m_RegisteredCommands;

	// Undo redo engine.
	UndoRedoEngine *m_pUndoRedoEngine;
};

} // namespace GDTEditor
