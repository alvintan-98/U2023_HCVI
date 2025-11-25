#include "DataStructure.h"
#include "GDTEditableCustomControl.h"
#include "GDTEditableDCPicture.h"
#include "GDTEditableDCElem.h"

#include <algorithm>
#include <functional>

namespace GDTEditor
{

// Default constructor.
DataStructure::DataStructure()
{
}

// Destructor.
DataStructure::~DataStructure()
{
	reset();
}

// Functions to manipulate with editable objects.
void
DataStructure::addToStructure( GDTEditableObject *&a_pObject )
{
	if( !a_pObject )
	{
		throw ErrorProcessor( Err_Incorrect_Editable_Object );
		return;
	}

	// Check if current object is not exists in container add it.
	switch( a_pObject->getFamilyType() )
	{
	case control_fam_type:
		if( std::find( m_EditableControlsCont.begin(),
					   m_EditableControlsCont.end(),
					   a_pObject ) == m_EditableControlsCont.end() )
		{
			m_EditableControlsCont.push_back( dynamic_cast<GDTEditableControl*>( a_pObject ) );
		}
		break;

	case cust_control_fam_type:
		if( std::find( m_EditableCustControlsCont.begin(),
					   m_EditableCustControlsCont.end(),
					   a_pObject ) == m_EditableCustControlsCont.end() )
		{
			m_EditableCustControlsCont.push_back( dynamic_cast<GDTEditableCustomControl*>( a_pObject ) );
		}
		break;

	case dc_picture_fam_type:
		if( std::find( m_EditableDCPicturesCont.begin(),
					   m_EditableDCPicturesCont.end(),
					   a_pObject ) == m_EditableDCPicturesCont.end() )
		{
			m_EditableDCPicturesCont.push_back( dynamic_cast<GDTEditableDCPicture*>( a_pObject ) );
		}
		break;

	case dc_elem_fam_type:
		if( std::find( m_EditableDCElemsCont.begin(),
					   m_EditableDCElemsCont.end(),
					   a_pObject ) == m_EditableDCElemsCont.end() )
		{
			m_EditableDCElemsCont.push_back( dynamic_cast<GDTEditableDCElem*>( a_pObject ) );
		}
		break;

	default:
		throw ErrorProcessor( Err_Incorrect_Editable_Obejct_Family_Type );
		return;
	}

	// Remove object from removed editable objects container.
	removeFromRemoved( a_pObject );
	a_pObject->createEditingObject();
}

void
DataStructure::addToStructure( GDTEditableObjectsCont_t &a_ObjectsCont )
{
	GDTEditableObjectsContIter_t it = a_ObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
		addToStructure( *it );
}

void
DataStructure::removeFromStructure( GDTEditableObject *&a_pObject )
{
#if 1
	if( !a_pObject )
		return;

	bool bRemoved = false;

	// Remove object from selected objects container.
	removeFromSelected( a_pObject );

	// Remove object from container.
	if( std::find( m_EditableControlsCont.begin(),
				   m_EditableControlsCont.end(),
				   a_pObject ) != m_EditableControlsCont.end() )
	{
		bRemoved = true;
		m_EditableControlsCont.erase( std::remove( m_EditableControlsCont.begin(),
												   m_EditableControlsCont.end(),
												   a_pObject ),
									  m_EditableControlsCont.end() );
	}
	else if( std::find( m_EditableCustControlsCont.begin(),
						m_EditableCustControlsCont.end(),
						a_pObject ) != m_EditableCustControlsCont.end() )
	{
		bRemoved = true;
		m_EditableCustControlsCont.erase( std::remove( m_EditableCustControlsCont.begin(),
													   m_EditableCustControlsCont.end(),
													   a_pObject ),
										  m_EditableCustControlsCont.end() );
	}
	else if( std::find( m_EditableDCPicturesCont.begin(),
						m_EditableDCPicturesCont.end(),
						a_pObject ) != m_EditableDCPicturesCont.end() )
	{
		bRemoved = true;
		m_EditableDCPicturesCont.erase( std::remove( m_EditableDCPicturesCont.begin(),
													 m_EditableDCPicturesCont.end(),
													 a_pObject ),
										m_EditableDCPicturesCont.end() );
	}
	else if( std::find( m_EditableDCElemsCont.begin(),
						m_EditableDCElemsCont.end(),
						a_pObject ) != m_EditableDCElemsCont.end() )
	{
		bRemoved = true;
		m_EditableDCElemsCont.erase( std::remove( m_EditableDCElemsCont.begin(),
												  m_EditableDCElemsCont.end(),
												  a_pObject ),
									 m_EditableDCElemsCont.end() );
	}

	if( bRemoved )
	{
		// Moved to removed editable objects container which should be destroyed in destructor.
		addToRemoved( a_pObject );
		a_pObject->destroyEditingObject();
/*
		delete a_pObject;
		a_pObject = NULL;
*/
	}
#else
	if( !a_pObject )
		return;

	// Remove object from selected objects container.
	removeFromSelected( a_pObject );

	// Remove object from container.
	switch( a_pObject->getFamilyType() )
	{
	case control_fam_type:
		m_EditableControlsCont.erase( std::remove_if( m_EditableControlsCont.begin(),
													  m_EditableControlsCont.end(),
													  bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
									  m_EditableControlsCont.end() );
		break;

	case cust_control_fam_type:
		m_EditableCustControlsCont.erase( std::remove_if( m_EditableCustControlsCont.begin(),
														  m_EditableCustControlsCont.end(),
														  bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
										  m_EditableCustControlsCont.end() );
		break;

	case dc_picture_fam_type:
		m_EditableDCPicturesCont.erase( std::remove_if( m_EditableDCPicturesCont.begin(),
														m_EditableDCPicturesCont.end(),
														bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
										m_EditableDCPicturesCont.end() );
		break;

	case dc_elem_fam_type:
		m_EditableDCElemsCont.erase( std::remove_if( m_EditableDCElemsCont.begin(),
													 m_EditableDCElemsCont.end(),
													 bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
									 m_EditableDCElemsCont.end() );
		break;

	default:
		return;
	}

	// TODO: a_pObject Should be deleted and in this case undo and redo should create new objects in each time.
	// Or can be moved to another container which should be destroyed in destructor.
#endif
}

GDTEditableControlsCont_t&
DataStructure::getEditableControlsStructure()
{
	return m_EditableControlsCont;
}

GDTEditableCustControlsCont_t&
DataStructure::getEditableCustControlsStructure()
{
	return m_EditableCustControlsCont;
}

GDTEditableDCPicturesCont_t&
DataStructure::getEditableDCPicturesStructure()
{
	return m_EditableDCPicturesCont;
}

GDTEditableDCElemsCont_t&
DataStructure::getEditableDCElemsStructure()
{
	return m_EditableDCElemsCont;
}

GDTEditableObjectsCont_t
DataStructure::getAllObjects()
{
	GDTEditableObjectsCont_t retCont;

	// Combine objects container.
	std::copy( m_EditableControlsCont.begin(),
			   m_EditableControlsCont.end(),
			   std::back_inserter( retCont ) );
	std::copy( m_EditableCustControlsCont.begin(),
			   m_EditableCustControlsCont.end(),
			   std::back_inserter( retCont ) );
	std::copy( m_EditableDCPicturesCont.begin(),
			   m_EditableDCPicturesCont.end(),
			   std::back_inserter( retCont ) );
	std::copy( m_EditableDCElemsCont.begin(),
			   m_EditableDCElemsCont.end(),
			   std::back_inserter( retCont ) );

	return retCont;
}

void
DataStructure::clearStructures( bool a_bDestroy )
{
	// Delete and clear objects container.
	if( a_bDestroy )
	{
		std::for_each( m_EditableControlsCont.begin(),
					   m_EditableControlsCont.end(),
					   destroyContMember );
		std::for_each( m_EditableCustControlsCont.begin(),
					   m_EditableCustControlsCont.end(),
					   destroyContMember );
		std::for_each( m_EditableDCPicturesCont.begin(),
					   m_EditableDCPicturesCont.end(),
					   destroyContMember );
		std::for_each( m_EditableDCElemsCont.begin(),
					   m_EditableDCElemsCont.end(),
					   destroyContMember );
		std::for_each( m_RemovedObjectsCont.begin(),
					   m_RemovedObjectsCont.end(),
					   destroyContMember );
	}
	else
	{
		std::for_each( m_EditableControlsCont.begin(),
					   m_EditableControlsCont.end(),
					   destroyControls );
	}

	m_EditableControlsCont.clear();
	m_EditableCustControlsCont.clear();
	m_EditableDCPicturesCont.clear();
	m_EditableDCElemsCont.clear();
	m_RemovedObjectsCont.clear();
}

// Functions to manipulate with removed objects.
void
DataStructure::setRemovedObjects( GDTEditableObjectsCont_t &a_RemovedObjectsCont )
{
	m_RemovedObjectsCont = a_RemovedObjectsCont;
}

GDTEditableObjectsCont_t&
DataStructure::getRemovedObjects()
{
	return m_RemovedObjectsCont;
}

// Functions to combine objects based on there position and size.
bool
DataStructure::getEditableObjectsByCoords( GDTEditableObjectsCont_t &a_FoundObjectsCont,
										   const GDT_Edit_Point &a_Point,
										   bool a_bForSelection ) const
{
	a_FoundObjectsCont.clear();

	// Check controls to add to returned container.
	combineObjectsBasedOnPoint( m_EditableControlsCont.begin(),
								m_EditableControlsCont.end(),
								a_FoundObjectsCont,
								a_Point );

	// Check custom controls to add to returned container.
	combineObjectsBasedOnPoint( m_EditableCustControlsCont.begin(),
								m_EditableCustControlsCont.end(),
								a_FoundObjectsCont,
								a_Point );

	// Check DC pictures to add to returned container.
	combineObjectsBasedOnPoint( m_EditableDCPicturesCont.begin(),
								m_EditableDCPicturesCont.end(),
								a_FoundObjectsCont,
								a_Point );

	// Check DC pictures to add to returned container.
	combineObjectsBasedOnPoint( m_EditableDCElemsCont.begin(),
								m_EditableDCElemsCont.end(),
								a_FoundObjectsCont,
								a_Point, a_bForSelection );

	return !(a_FoundObjectsCont.empty());
}

bool
DataStructure::getEditableObjectsByCoords( GDTEditableObjectsCont_t &a_FoundObjectsCont,
										   const GDT_Edit_Point &a_StartPoint,
										   const GDT_Edit_Point &a_EndPoint,
										   bool a_bGetIntersected ) const
{
	a_FoundObjectsCont.clear();

	// Check controls to add to returned container.
	combineObjectsBasedOnRectangle( m_EditableControlsCont.begin(),
									m_EditableControlsCont.end(),
									a_FoundObjectsCont,
									a_StartPoint, a_EndPoint,
									a_bGetIntersected );

	// Check custom controls to add to returned container.
	combineObjectsBasedOnRectangle( m_EditableCustControlsCont.begin(),
									m_EditableCustControlsCont.end(),
									a_FoundObjectsCont,
									a_StartPoint, a_EndPoint,
									a_bGetIntersected );

	// Check DC pictures to add to returned container.
	combineObjectsBasedOnRectangle( m_EditableDCPicturesCont.begin(),
									m_EditableDCPicturesCont.end(),
									a_FoundObjectsCont,
									a_StartPoint, a_EndPoint,
									a_bGetIntersected );

	// Check DC pictures to add to returned container.
	combineObjectsBasedOnRectangle( m_EditableDCElemsCont.begin(),
									m_EditableDCElemsCont.end(),
									a_FoundObjectsCont,
									a_StartPoint, a_EndPoint,
									a_bGetIntersected );

	return !(a_FoundObjectsCont.empty());
}

// Functions to check how controls can be edited.
// Used for moving.
bool
DataStructure::getObjectByCoords( const GDT_Edit_Point &a_Point ) const
{
	// Check if no selected object return false from function.
	// This function should check only selected objects.
	if( m_SelectedObjectsCont.empty() )
		return false;

	GDTEditableObjectsContConstIter_t it = m_SelectedObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_SelectedObjectsCont.end();
	for( ; it != endIt; ++it )
		if( (*it)->isPointOnObject( a_Point ) )
			return true;

	return false;
}

// Functions to manipulate with selected objects.
void
DataStructure::addToSelected( GDTEditableObject *a_pObject )
{
	// Check if current objects is not exists in container add it.
	if( a_pObject )
		a_pObject->select( true );

	if( std::find( m_SelectedObjectsCont.begin(),
				   m_SelectedObjectsCont.end(),
				   a_pObject ) == m_SelectedObjectsCont.end() )
	{
		m_SelectedObjectsCont.push_back( a_pObject );
	}
}

void
DataStructure::removeFromSelected( GDTEditableObject *a_pObject )
{
	// Remove object from container.
	if( a_pObject )
		a_pObject->select( false );

	m_SelectedObjectsCont.erase( std::remove_if( m_SelectedObjectsCont.begin(),
												 m_SelectedObjectsCont.end(),
												 bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
								 m_SelectedObjectsCont.end() );
}

GDTEditableObjectsCont_t&
DataStructure::getSelected()
{
	return m_SelectedObjectsCont;
}

void
DataStructure::clearSelected()
{
	// Clear selected objects container.
	std::for_each( m_SelectedObjectsCont.begin(),
				   m_SelectedObjectsCont.end(),
				   deselectContMember );
	m_SelectedObjectsCont.clear();
}

// Clear all data.
void
DataStructure::reset()
{
	clearSelected();
	clearStructures();
}

// Functions to manipulate with removed objects.
void
DataStructure::addToRemoved( GDTEditableObject *a_pObject )
{
	// Check if current objects is not exists in container add it.
	if( !isRemoved( a_pObject ) )
	{
		m_RemovedObjectsCont.push_back( a_pObject );
	}
}

void
DataStructure::removeFromRemoved( GDTEditableObject *a_pObject )
{
	// Remove object from container.
	m_RemovedObjectsCont.erase( std::remove_if( m_RemovedObjectsCont.begin(),
												m_RemovedObjectsCont.end(),
												bind2nd( std::equal_to<GDTEditableObject*>(), a_pObject ) ),
								m_RemovedObjectsCont.end() );
}

bool
DataStructure::isRemoved( GDTEditableObject *a_pObject )
{
	return (std::find( m_RemovedObjectsCont.begin(),
			m_RemovedObjectsCont.end(),
			a_pObject ) != m_RemovedObjectsCont.end());
}

// Combine editing objects based on search point.
template <class IterType>
bool
DataStructure::combineObjectsBasedOnPoint( IterType a_current, IterType a_end,
										   GDTEditableObjectsCont_t &a_FoundObjectsCont,
										   const GDT_Edit_Point &a_Point,
										   bool a_bForSelection ) const
{
	for( ; a_current != a_end; ++a_current )
		if( (*a_current)->isPointOnObject( a_Point, false, a_bForSelection ) )
			a_FoundObjectsCont.push_back( *a_current );

	return !(a_FoundObjectsCont.empty());
}

// Combine editing objects based on search rectangle.
template <class IterType>
bool
DataStructure::combineObjectsBasedOnRectangle( IterType a_current, IterType a_end,
											   GDTEditableObjectsCont_t &a_FoundObjectsCont,
											   const GDT_Edit_Point &a_StartPoint,
											   const GDT_Edit_Point &a_EndPoint,
											   bool a_bGetIntersected ) const
{
	for( ; a_current != a_end; ++a_current )
	{
		if(a_bGetIntersected )
		{
			if( (*a_current)->isObjectIntersectedWithRect( a_StartPoint, a_EndPoint ) )
				a_FoundObjectsCont.push_back( *a_current );
		}
		else
		{
			if( (*a_current)->isObjectInRect( a_StartPoint, a_EndPoint ) )
				a_FoundObjectsCont.push_back( *a_current );
		}
	}

	return !(a_FoundObjectsCont.empty());
}

} // namespace GDTEditor
