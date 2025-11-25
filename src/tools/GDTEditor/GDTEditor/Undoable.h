#pragma once

#include "GDTEditableObject.h"

#include <vector>

namespace GDTEditor
{

class ActionData;
class DataStructure;
class WorkingAreaWindow;
class Command;

class Undoable
{
protected:
	typedef struct CoordinatesToObject_c
	{
		GDT_Edit_Point m_StartCoord;
		GDT_Edit_Point m_EndCoord;
		GDTEditableObject *m_pObject;
	} CoordinatesToObject_t;

	typedef std::vector<CoordinatesToObject_t> CoordsToObjectCont_t;
	typedef CoordsToObjectCont_t::iterator CoordsToObjectContIter_t;
	typedef CoordsToObjectCont_t::const_iterator CoordsToObjectContConstIter_t;

public:
	enum SaveUndoableDataMode {before_work, after_work};

	// Default constructor.
	Undoable( Command *a_pCommand );

	// Destructor.
	virtual ~Undoable();

	// Save data before and after command work.
	virtual void saveData( SaveUndoableDataMode a_Mode, ActionData *a_pActionData );

	// Undo action.
	virtual void undo();

	// Redo action.
	virtual void redo();

protected:
	// Save data for changeable coordinates.
	void saveDataForObjectCoordinates( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData,
									   WorkingAreaWindow *& a_pWorkingArea, bool &a_bFromProperties,
									   CoordsToObjectCont_t &a_OldUndoableObjectCont,
									   CoordsToObjectCont_t &a_NewUndoableObjectCont );

	// Function to change coordinates of objects.
	void changeObjectsCoordinates( CoordsToObjectCont_t &a_CoordsToObjectsCont,
								   WorkingAreaWindow *a_pWorkingArea );

	// Add objects to data structure.
	void addObjects( GDTEditableObjectsCont_t &a_AddingObjectsCont,
					 DataStructure *a_pDataStructure,
					 WorkingAreaWindow *a_pWorkingArea );

	// Remove objects from data structure.
	void removeObjects( GDTEditableObjectsCont_t &a_RemovingObjectsCont,
						DataStructure *a_pDataStructure,
						WorkingAreaWindow *a_pWorkingArea );

	// Clear selection from all objects.
	void clearSelectionFromAllObjects( WorkingAreaWindow *a_pWorkingArea );

protected:
	Command *m_pCommand;

private:
	// Copy constructor.
	Undoable( const Undoable &/*a_Obj*/ )
	{
	}

	// Assignment operator.
	Undoable& operator=( const Undoable &/*a_Obj*/ )
	{
		return *this;
	}
};

} // namespace GDTEditor
