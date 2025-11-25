#pragma once

#include "GDTEditableObject.h"

#include <list>

namespace GDTEditor
{

class GDTEditableControl;
class GDTEditableCustomControl;
class GDTEditableDCPicture;
class GDTEditableDCElem;

typedef std::list<GDTEditableControl*> GDTEditableControlsCont_t;
typedef GDTEditableControlsCont_t::iterator GDTEditableControlsContIter_t;
typedef GDTEditableControlsCont_t::const_iterator GDTEditableControlsContConstIter_t;

typedef std::list<GDTEditableCustomControl*> GDTEditableCustControlsCont_t;
typedef GDTEditableCustControlsCont_t::iterator GDTEditableCustControlsContIter_t;
typedef GDTEditableCustControlsCont_t::const_iterator GDTEditableCustControlsContConstIter_t;

typedef std::list<GDTEditableDCPicture*> GDTEditableDCPicturesCont_t;
typedef GDTEditableDCPicturesCont_t::iterator GDTEditableDCPicturesContIter_t;
typedef GDTEditableDCPicturesCont_t::const_iterator GDTEditableDCPicturesContConstIter_t;

typedef std::list<GDTEditableDCElem*> GDTEditableDCElemsCont_t;
typedef GDTEditableDCElemsCont_t::iterator GDTEditableDCElemsContIter_t;
typedef GDTEditableDCElemsCont_t::const_iterator GDTEditableDCElemsContConstIter_t;

class DataStructure
{
	// Static member function to deselect objects before container clearing.
	static void deselectContMember( GDTEditableObject *a_pObject )
	{
		if( a_pObject )
			a_pObject->select( false );
	}

	// Static member function to destroy controls.
	static void destroyControls( GDTEditableObject *a_pObject )
	{
		if( a_pObject )
			a_pObject->destroyEditingObject();
	}

public:
	// Static member function to destroy members of containers.
	static void destroyContMember( GDTEditableObject *a_pObject )
	{
		delete a_pObject;
		a_pObject = GDT_NULL;
	}

public:
	// Default constructor.
	DataStructure();

	// Destructor.
	~DataStructure();

	// Functions to manipulate with editable objects.
	void addToStructure( GDTEditableObject *&a_pObject );
	void addToStructure( GDTEditableObjectsCont_t &a_ObjectsCont );
	void removeFromStructure( GDTEditableObject *&a_pObject );
	GDTEditableControlsCont_t& getEditableControlsStructure();
	GDTEditableCustControlsCont_t& getEditableCustControlsStructure();
	GDTEditableDCPicturesCont_t& getEditableDCPicturesStructure();
	GDTEditableDCElemsCont_t& getEditableDCElemsStructure();
	GDTEditableObjectsCont_t getAllObjects();
	void clearStructures( bool a_bDestroy = true );

	// Functions to manipulate with removed objects.
	void setRemovedObjects( GDTEditableObjectsCont_t &a_RemovedObjectsCont );
	GDTEditableObjectsCont_t& getRemovedObjects();

	// Functions to combine objects based on there position and size.
	bool getEditableObjectsByCoords( GDTEditableObjectsCont_t &a_FoundObjectsCont,
									 const GDT_Edit_Point &a_Point,
									 bool a_bForSelection = false ) const;
	bool getEditableObjectsByCoords( GDTEditableObjectsCont_t &a_FoundObjectsCont,
									 const GDT_Edit_Point &a_StartPoint,
									 const GDT_Edit_Point &a_EndPoint,
									 bool a_bGetIntersected = false ) const;

	// Functions to check how controls can be edited.
	// Used for moving.
	bool getObjectByCoords( const GDT_Edit_Point &a_Poin ) const;
	// Functions to manipulate with selected objects.
	void addToSelected( GDTEditableObject *a_pObject );
	void removeFromSelected( GDTEditableObject *a_pObject );
	GDTEditableObjectsCont_t& getSelected();
	void clearSelected();

	// Clear all data.
	void reset();

private:
	// Functions to manipulate with removed objects.
	void addToRemoved( GDTEditableObject *a_pObject );
	void removeFromRemoved( GDTEditableObject *a_pObject );
	bool isRemoved( GDTEditableObject *a_pObject );

	// Combine editing objects based on search point.
	template <class IterType>
	bool combineObjectsBasedOnPoint( IterType a_current, IterType a_end,
									 GDTEditableObjectsCont_t &a_FoundObjectsCont,
									 const GDT_Edit_Point &a_Point,
									 bool a_bForSelection = false ) const;

	// Combine editing objects based on search rectangle.
	template <class IterType>
	bool combineObjectsBasedOnRectangle( IterType a_current, IterType a_end,
										 GDTEditableObjectsCont_t &a_FoundObjectsCont,
										 const GDT_Edit_Point &a_StartPoint,
										 const GDT_Edit_Point &a_EndPoint,
										 bool a_bGetIntersected ) const;

private:
	GDTEditableControlsCont_t m_EditableControlsCont;
	GDTEditableCustControlsCont_t m_EditableCustControlsCont;
	GDTEditableDCPicturesCont_t m_EditableDCPicturesCont;
	GDTEditableDCElemsCont_t m_EditableDCElemsCont;
	GDTEditableObjectsCont_t m_SelectedObjectsCont;

	// This container will help on undo/redo process to make it more easier.
	GDTEditableObjectsCont_t m_RemovedObjectsCont;
};

} // namespace GDTEditor
