#include "DeselectControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Default constructor.
DeselectControlCommand::DeselectControlCommand()
: Command( Deselect_Control_Command )
{
}

// Destructor.
DeselectControlCommand::~DeselectControlCommand()
{
}

// Command working.
void
DeselectControlCommand::work( ActionData *a_pActionData )
{
	if( !a_pActionData || !m_pDataStructure )
		return;

	if( m_pDataStructure->getSelected().empty() )
		return;

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = a_pActionData->getEditableObjectsContainer();
	// Deselect all if container in action data is empty.
	if( editableObjectsCont.empty() )
		editableObjectsCont = m_pDataStructure->getSelected();

	if( editableObjectsCont.empty() )
		return;

	// Clear selection.
	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		// Check key accelerator for simple or invert selection.
		if( (*it)->isSelected() )
			m_pDataStructure->removeFromSelected( *it );
	}

	// Get new update rect.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Get selected objects rectangle.
	updateRect.Union( EditingEngine::getClippingRect( m_pDataStructure->getSelected() ) );

	WorkingAreaWindow *pWorkingArea = a_pActionData->getWorkingArea();
	if( pWorkingArea )
	{
		// Update view.
		pWorkingArea->RefreshRect( updateRect );

		// Update properties.
		pWorkingArea->SetEditableObjectsProp( m_pDataStructure->getSelected() );

		// Update global properties.
		if( !(a_pActionData->getFromGlobalPropCallChecker()) )
		{
			pWorkingArea->SelectRowsOfObgectsOfGlobalProp( m_pDataStructure->getSelected(), true );
		}

		// If some selected object is exists enable edit menu and tool bar items.
		// In other case disable them.
		bool bEnable = !(m_pDataStructure->getSelected().empty());
		pWorkingArea->EnableCopyCut( bEnable );
		pWorkingArea->EnableDelete( bEnable );
	}
}

} // namespace GDTEditor
