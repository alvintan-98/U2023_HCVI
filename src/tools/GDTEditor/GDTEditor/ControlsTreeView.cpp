#include "ControlsTreeView.h"
#include "WorkingAreaWindow.h"

#define TREE_VIEW_ID		1000

#define ROOT_NAME					_("Elements")
#define CONTROLS_ROOT_NAME			_("Controls")
#define CUSTOM_CONTROLS_ROOT_NAME	_("Custom")
#define GRAPHICS_ROOT_NAME			_("Graphics")
#define COMPONENTS_ROOT_NAME		_("Components")
#define LOCAL_ROOT_NAME				_("Local")

BEGIN_EVENT_TABLE( ControlsTreeView, wxTreeCtrl )
	EVT_TREE_SEL_CHANGED( TREE_VIEW_ID, ControlsTreeView::OnSelChanged )
	EVT_TREE_KEY_DOWN( TREE_VIEW_ID, ControlsTreeView::OnTreeKeyDown )
END_EVENT_TABLE()

// Constructor.
ControlsTreeView::ControlsTreeView( wxWindow *a_pParent, wxWindowID a_ID,
								    const wxPoint &a_Pos, const wxSize &a_Size,
									signed int a_Style, const wxValidator &a_Validator,
									const wxString &a_strName )
	: wxTreeCtrl( a_pParent, TREE_VIEW_ID, a_Pos, a_Size, a_Style, a_Validator, a_strName )
	, m_pCurCntrlRep( GDT_NULL )
	, m_pControlRepresentationManager( GDT_NULL )
	, m_pWorkingArea( GDT_NULL )
	, m_bCreateCustomMode( false )
	, m_RootControls( GDT_NULL )
	, m_RootCustomControls( GDT_NULL )
	, m_RootLocalCustomControls( GDT_NULL )
	, m_RootGraphicsComponents( GDT_NULL )
	, m_RootLocalGraphicsComponents( GDT_NULL )
	, m_pCustomControlsItemData( GDT_NULL )
	, m_pLocalCustomControlsItemData( GDT_NULL )
	, m_pComponentsItemData( GDT_NULL )
	, m_pLocalComponentsItemData( GDT_NULL )
{
}

// Destructor.
ControlsTreeView::~ControlsTreeView()
{
	m_TreeItemDataCont.clear();
	m_ControlsIDsCont.clear();
}

// Function to create tree view items based on editable controls representation.
void
ControlsTreeView::CreateTreeViewItems()
{
	if( !m_pControlRepresentationManager )
		return;

	// Create image list.
	wxImageList *pImgList = new wxImageList( 16, 16, true, 2 );
	pImgList->Add( wxArtProvider::GetBitmap( wxART_FOLDER, wxART_OTHER, wxSize( 16, 16 ) ) );
	pImgList->Add( wxArtProvider::GetBitmap( wxART_FILE_OPEN, wxART_OTHER, wxSize( 16, 16 ) ) );
	pImgList->Add( wxArtProvider::GetBitmap( wxART_NORMAL_FILE, wxART_OTHER, wxSize( 16, 16 ) ) );
	AssignImageList( pImgList );

	GDTEditor::GDTEditableControlRepresentation *pDataRep = GDT_NULL;

	// Create tree view root node.
	wxTreeItemId root = AddRoot( ROOT_NAME, 0 );
	SetItemImage( root, 0, wxTreeItemIcon_Normal );
	SetItemImage( root, 1, wxTreeItemIcon_Expanded );

	// Create controls root item.
	m_RootControls = AppendItem( root, CONTROLS_ROOT_NAME, 0 );
	SetItemImage( m_RootControls, 0, wxTreeItemIcon_Normal );
	SetItemImage( m_RootControls, 1, wxTreeItemIcon_Expanded );

	// Add controls representation data to tree view.
	m_ControlsIDsCont.clear();
	CreateItemsForElements( m_pControlRepresentationManager->getControlsRepDataCont(), m_RootControls );

	// Create custom controls folder.
	m_RootCustomControls = AppendItem( m_RootControls, CUSTOM_CONTROLS_ROOT_NAME, 0 );
	m_pCustomControlsItemData = m_RootCustomControls.m_pItem;
	SetItemImage( m_RootCustomControls, 0, wxTreeItemIcon_Normal );
	SetItemImage( m_RootCustomControls, 1, wxTreeItemIcon_Expanded );

	// Add custom controls representation data to tree view.
	CreateItemsForElements( m_pControlRepresentationManager->getCustControlsRepDataCont(), m_RootCustomControls );

	// Create graphics root item.
	wxTreeItemId rootGraphics = AppendItem( root, GRAPHICS_ROOT_NAME, 0 );
	SetItemImage( rootGraphics, 0, wxTreeItemIcon_Normal );
	SetItemImage( rootGraphics, 1, wxTreeItemIcon_Expanded );

	// Add DC elements representation data to tree view.
	CreateItemsForElements( m_pControlRepresentationManager->getDCElemsRepDataCont(), rootGraphics );

	// Create graphics components folder.
	m_RootGraphicsComponents = AppendItem( rootGraphics, COMPONENTS_ROOT_NAME, 0 );
	m_pComponentsItemData = m_RootGraphicsComponents.m_pItem;
	SetItemImage( m_RootGraphicsComponents, 0, wxTreeItemIcon_Normal );
	SetItemImage( m_RootGraphicsComponents, 1, wxTreeItemIcon_Expanded );

	// Add DC pictures representation data to tree view.
	CreateItemsForElements( m_pControlRepresentationManager->getDCPicturesRepDataCont(), m_RootGraphicsComponents );

	Expand( root );
	Expand( m_RootControls );
	Expand( m_RootCustomControls );
	Expand( rootGraphics );
	Expand( m_RootGraphicsComponents );

	if( m_RootLocalCustomControls.IsOk() )
		Expand( m_RootLocalCustomControls );

	if( m_RootLocalGraphicsComponents.IsOk() )
		Expand( m_RootLocalGraphicsComponents );
}

// Returns current editable control representation data.
GDTEditor::GDTEditableControlRepresentation*
ControlsTreeView::GetCurrentRepresentationData() const
{
	return m_pCurCntrlRep;
}

// Set control representation manager.
void
ControlsTreeView::SetControlRepresentationManager( GDTEditor::GDTControlRepresentationManager *a_pControlRepresentationManager )
{
	m_pControlRepresentationManager = a_pControlRepresentationManager;
}

// Reset control representation manager.
void
ControlsTreeView::ResetControlRepresentationManager()
{
	if( !m_pControlRepresentationManager )
		return;

	// Delete custom controls.
	DeleteChildItems( m_RootCustomControls );

	// Recreate custom controls.
	CreateItemsForElements( m_pControlRepresentationManager->getCustControlsRepDataCont(), m_RootCustomControls );

	// Delete DC pictures.
	DeleteChildItems( m_RootGraphicsComponents );

	// Recreate DC pictures.
	CreateItemsForElements( m_pControlRepresentationManager->getDCPicturesRepDataCont(), m_RootGraphicsComponents );

	if( m_RootLocalCustomControls.IsOk() )
		Expand( m_RootLocalCustomControls );

	if( m_RootLocalGraphicsComponents.IsOk() )
		Expand( m_RootLocalGraphicsComponents );
}

// Set working area.
void
ControlsTreeView::SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;
}

// Set in or out create custom controls or components mode.
void
ControlsTreeView::SetInCreateCustomMode( bool a_bCreateCustomMode )
{
	m_bCreateCustomMode = a_bCreateCustomMode;

	if( m_bCreateCustomMode )
	{
		if( GetChildrenCount( m_RootControls, false ) > 1 )
		{
			// Remove controls from tree view.
			ControlsIDsContIter_t it = m_ControlsIDsCont.begin();
			ControlsIDsContIter_t endIt = m_ControlsIDsCont.end();
			for( ; it != endIt; ++it )
			{
				// Remove representation data.
				RemoveRepresentationData( (*it).m_pItem );

				// Delete tree view item.
				Delete( *it );
			}
		}
	}
	else
	{
		if( GetChildrenCount( m_RootControls, false ) == 1 )
		{
			// Add controls representation data to tree view.
			m_ControlsIDsCont.clear();
			CreateItemsForElements( m_pControlRepresentationManager->getControlsRepDataCont(), m_RootControls, true );
		}
	}
}

// Set controls representation data for tree item.
void
ControlsTreeView::SetRepresentationData( void *a_pItemID,
										 GDTEditor::GDTEditableControlRepresentation *a_pCntrlRep )
{
	if( !a_pCntrlRep )
		return;

	// Refer editable control representation data to the tree item.
	m_TreeItemDataCont.insert( std::make_pair( a_pItemID, a_pCntrlRep ) );
}

// Remove controls representation data.
void
ControlsTreeView::RemoveRepresentationData( void *a_pItemID )
{
	m_TreeItemDataCont.erase( a_pItemID );
}

// This function called when selection of item is changed.
void
ControlsTreeView::OnSelChanged( wxTreeEvent &a_Event )
{
	// Get selected item id.
	wxTreeItemId currentItemID = a_Event.GetItem();

	// Set current representation data.
	m_pCurCntrlRep = GetRepresentationData( currentItemID.m_pItem );

	if( m_pWorkingArea )
	{
		// Deselect all editable objects.
		m_pWorkingArea->ClearSelection();

		// Unset control editing.
		m_pWorkingArea->UnsetEditModeFromControl();
	}
}

// Function to process key down event.
void
ControlsTreeView::OnTreeKeyDown( wxTreeEvent &a_Event )
{
	if( !m_pWorkingArea )
		return;

	// Check key code.
	if( m_pWorkingArea->GetInCreateCustomMode() &&
		(a_Event.GetKeyCode() == WXK_DELETE) )
	{
		wxTreeItemId itemID = GetSelection();

		// Item should be from custom controls or from components.
		GDTEditor::Control_Family_Type familyType = GDTEditor::no_fam_type;
		wxTreeItemId parentItemID = GetItemParent( itemID );
		if( (parentItemID.m_pItem == m_pCustomControlsItemData) ||
			(parentItemID.m_pItem == m_pLocalCustomControlsItemData) )
		{
			familyType = GDTEditor::cust_control_fam_type;
		}
		else if( (parentItemID.m_pItem == m_pComponentsItemData) ||
				 (parentItemID.m_pItem == m_pLocalComponentsItemData) )
		{
			familyType = GDTEditor::dc_picture_fam_type;
		}

		if( familyType == GDTEditor::no_fam_type )
			return;

		// Get representation data.
		GDTEditor::GDTEditableControlRepresentation *pRepData = GetRepresentationData( itemID.m_pItem );
		if( !pRepData )
			return;

		std::string strItemName = pRepData->getName();

		// Remove library location from item name.
		GDTEditor::Library_Location_Checker locationChecker;
		GDTEditor::g_removePrefixFromString( strItemName, locationChecker );

		// Show message dialog to ask about deleting.
		std::string strMessage = "Are you sure you want to delete ";
		strMessage += strItemName;
		if( familyType == GDTEditor::cust_control_fam_type )
			strMessage += " custom control?";
		else if( familyType == GDTEditor::dc_picture_fam_type )
			strMessage += " component?";
		else
			strMessage += "?";
		wxMessageDialog msgDialog( GDT_NULL, GDTEditor::g_stdStr2wxStr( strMessage ),
								   _("Delete custom object representation"), wxYES_NO );
		if( msgDialog.ShowModal() != wxID_YES )
			return;

		// Catch exception if application has no permission to change global library.
		try
		{
			// Pass name to working are to remove representation data from library file.
			bool bGlobalRestored = false;
			m_pWorkingArea->RemoveDataFromCustomControlsLibrary( strItemName, familyType, locationChecker, bGlobalRestored );

			if( bGlobalRestored )
			{
				std::string strMessage;
				if( familyType == GDTEditor::cust_control_fam_type )
					strMessage = "The custom control ";
				else if( familyType == GDTEditor::dc_picture_fam_type )
					strMessage = "The component ";
				else
					return;
				strMessage += strItemName;
				strMessage += " removed from local library\nand data restored from global.";
				wxMessageBox( GDTEditor::g_stdStr2wxStr( strMessage ) );
				return;
			}
		}
		catch( GDTEditor::ErrorProcessor er )
		{
			wxMessageBox( GDTEditor::g_stdStr2wxStr( er.getErrorCode() ) );
			return;
		}

		// Remove item from container.
		RemoveRepresentationData( itemID.m_pItem );

		// Remove item.
		Delete( itemID );

		// Remove local folders if there have no any child.
		if( m_RootLocalCustomControls.IsOk() &&
			!ItemHasChildren( m_RootLocalCustomControls ) )
		{
			Delete( m_RootLocalCustomControls );
			m_RootLocalCustomControls = wxTreeItemId( GDT_NULL );
			m_pLocalCustomControlsItemData = GDT_NULL;
		}
		if( m_RootLocalGraphicsComponents.IsOk() &&
			!ItemHasChildren( m_RootLocalGraphicsComponents ) )
		{
			Delete( m_RootLocalGraphicsComponents );
			m_RootLocalGraphicsComponents = wxTreeItemId( GDT_NULL );
			m_pLocalComponentsItemData = GDT_NULL;
		}
	}
}

// Create tree view items for elements.
void
ControlsTreeView::CreateItemsForElements( const RepDataCont_t &a_RepDataCont, const wxTreeItemId &a_ParentItemID, bool a_bInsert )
{
	RepDataContConstIter_t it = a_RepDataCont.begin();
	RepDataContConstIter_t endIt = a_RepDataCont.end();
	size_t insertIndex = 0;
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		wxTreeItemId parentItemID = a_ParentItemID;

		// Get name remove location and check library.
		std::string strName = (*it)->getName();
		GDTEditor::Library_Location_Checker itemLibraryLocation;
		GDTEditor::g_removePrefixFromString( strName, itemLibraryLocation );
		if( itemLibraryLocation == GDTEditor::local_library )
		{
			GDTEditor::Control_Family_Type familyType = GDTEditor::no_fam_type;

			wxTreeItemId processedRootItem( GDT_NULL );

			// Check current parent item name.
			wxString strParentItemText = GetItemText( parentItemID );
			if( strParentItemText == CUSTOM_CONTROLS_ROOT_NAME )
			{
				familyType = GDTEditor::cust_control_fam_type;
				processedRootItem = m_RootLocalCustomControls;
			}
			else if( strParentItemText == COMPONENTS_ROOT_NAME )
			{
				familyType = GDTEditor::dc_picture_fam_type;
				processedRootItem = m_RootLocalGraphicsComponents;
			}

			if( familyType != GDTEditor::no_fam_type )
			{
				// Check if local folder already created.
				if( processedRootItem.IsOk() )
				{
					// Just set local folder as parent item ID.
					parentItemID = processedRootItem;
				}
				else
				{
					// In other case create local folder and add new item in it.
					processedRootItem = InsertItem( parentItemID, 0, LOCAL_ROOT_NAME, 0 );
					SetItemImage( processedRootItem, 0, wxTreeItemIcon_Normal );
					SetItemImage( processedRootItem, 1, wxTreeItemIcon_Expanded );

					parentItemID = processedRootItem;

					// Set custom controls local or graphics components local root item.
					if( familyType == GDTEditor::cust_control_fam_type )
					{
						m_RootLocalCustomControls = processedRootItem;
						m_pLocalCustomControlsItemData = m_RootLocalCustomControls.m_pItem;
					}
					else if( familyType == GDTEditor::dc_picture_fam_type )
					{
						m_RootLocalGraphicsComponents = processedRootItem;
						m_pLocalComponentsItemData = m_RootLocalGraphicsComponents.m_pItem;
					}
				}
			}
		}

		// Add tree view item for element.
		wxTreeItemId curItem = GDT_NULL;
		if( a_bInsert )
			curItem = InsertItem( parentItemID, insertIndex, GDTEditor::g_stdStr2wxStr( strName ), 2 );
		else
			curItem = AppendItem( parentItemID, GDTEditor::g_stdStr2wxStr( strName ), 2 );
		++insertIndex;
		// Set data in tree item.
		SetRepresentationData( curItem.m_pItem, *it );

		// Add item in controls IDs container if current item is control.
		if( (*it)->getFamilyType() == GDTEditor::control_fam_type )
			m_ControlsIDsCont.push_back( curItem );
	}
}

// Delete child items of given tree item.
void
ControlsTreeView::DeleteChildItems( const wxTreeItemId &a_ParentItemID )
{
	if( !ItemHasChildren( a_ParentItemID ) )
		return;

	wxString strParentItemText = GetItemText( a_ParentItemID );

	ControlsIDsCont_t itemsIDsCont;

	// Get first child item check it and continue.
	wxTreeItemIdValue cookie;
	wxTreeItemId childItem = GetFirstChild( a_ParentItemID, cookie );
	while( childItem.IsOk() )
	{
		// Remove connection between tree view item and representation data.
		RemoveRepresentationData( childItem.m_pItem );

		// Add item ID to removed items IDs container.
		itemsIDsCont.push_back( childItem );

		childItem = GetNextSibling( childItem );
	}

	// Remove items from tree view.
	ControlsIDsContIter_t it = itemsIDsCont.begin();
	ControlsIDsContIter_t endIt = itemsIDsCont.end();
	for( ; it != endIt; ++it )
		Delete( *it );
	itemsIDsCont.clear();

	if( strParentItemText == CUSTOM_CONTROLS_ROOT_NAME )
	{
		m_RootLocalCustomControls = wxTreeItemId( GDT_NULL );
		m_pLocalCustomControlsItemData = GDT_NULL;
	}
	else if( strParentItemText == COMPONENTS_ROOT_NAME )
	{
		m_RootLocalGraphicsComponents = wxTreeItemId( GDT_NULL );
		m_pLocalComponentsItemData = GDT_NULL;
	}
}

// Get control representation data based on tree item.
GDTEditor::GDTEditableControlRepresentation*
ControlsTreeView::GetRepresentationData( void *a_pItemID )
{
	// Try to get editable control representation data.
	TreeItemDataContIter_t it = m_TreeItemDataCont.find( a_pItemID );
	if( it != m_TreeItemDataCont.end() )
		return it->second;

	return GDT_NULL;
}
