#pragma once

#include "wx/treectrl.h"
#include "wx/imaglist.h"
#include "wx/artprov.h"

#include "GDTControlRepresentationManager.h"

#include <map>

namespace GDTEditor
{
class WorkingAreaWindow;
}

typedef GDTEditor::GDTControlRepresentationManager::RepresentationsCont_t RepDataCont_t;
typedef RepDataCont_t::iterator RepDataContIter_t;
typedef RepDataCont_t::const_iterator RepDataContConstIter_t;

class ControlsTreeView : public wxTreeCtrl
{
	typedef std::map<void*, GDTEditor::GDTEditableControlRepresentation*> TreeItemDataCont_t;
	typedef TreeItemDataCont_t::iterator TreeItemDataContIter_t;
	typedef TreeItemDataCont_t::const_iterator TreeItemDataContConstIter_t;

	typedef std::vector<wxTreeItemId> ControlsIDsCont_t;
	typedef ControlsIDsCont_t::iterator ControlsIDsContIter_t;
	typedef ControlsIDsCont_t::const_iterator ControlsIDsContConstIter_t;

public:
	// Constructor.
	ControlsTreeView( wxWindow *a_pParent, wxWindowID a_ID,
					  const wxPoint &a_Pos = wxDefaultPosition,
					  const wxSize &a_Size = wxDefaultSize,
					  signed int a_Style = wxTR_HAS_BUTTONS,
					  const wxValidator &a_Validator = wxDefaultValidator,
					  const wxString &a_strName = _("treeCtrl") );

	// Destructor.
	~ControlsTreeView();

	DECLARE_EVENT_TABLE()

public:
	// Function to create tree view items based on editable controls representation.
	void CreateTreeViewItems();

	// Returns current editable control representation data.
	GDTEditor::GDTEditableControlRepresentation* GetCurrentRepresentationData() const;

	// Set control representation manager.
	void SetControlRepresentationManager( GDTEditor::GDTControlRepresentationManager *a_pControlRepresentationManager );

	// Reset control representation manager.
	void ResetControlRepresentationManager();

	// Set working area.
	void SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea );

	// Set in or out create custom controls or components mode.
	void SetInCreateCustomMode( bool a_bCreateCustomMode );
private:
	// Set controls representation data for tree item.
	void SetRepresentationData( void *a_pItemID,
								GDTEditor::GDTEditableControlRepresentation *a_pCntrlRep );

	// Remove controls representation data.
	void RemoveRepresentationData( void *a_pItemID );

	// Get control representation data based on tree item.
	GDTEditor::GDTEditableControlRepresentation* GetRepresentationData( void *a_pItemID );

	// This function called when selection of item is changed.
	void OnSelChanged( wxTreeEvent &a_Event );

	// Function to process key down event.
	void OnTreeKeyDown( wxTreeEvent &a_Event );

	// Create tree view items for elements.
	void CreateItemsForElements( const RepDataCont_t &a_RepDataCont, const wxTreeItemId &a_ParentItemID, bool a_bInsert = false );

	// Delete child items of given tree item.
	void DeleteChildItems( const wxTreeItemId &a_ParentItemID );

private:
	// Container from tree items to editable controls representation data.
	TreeItemDataCont_t m_TreeItemDataCont;

	// Current control representation data.
	GDTEditor::GDTEditableControlRepresentation *m_pCurCntrlRep;

	// Class to manipulate with controls representation.
	GDTEditor::GDTControlRepresentationManager *m_pControlRepresentationManager;

	// Working area.
	GDTEditor::WorkingAreaWindow *m_pWorkingArea;

	// Checker of custom creation mode.
	bool m_bCreateCustomMode;

	// Root item for controls.
	wxTreeItemId m_RootControls;

	// Root item for custom controls.
	wxTreeItemId m_RootCustomControls;

	// Root item for custom controls from local library.
	wxTreeItemId m_RootLocalCustomControls;

	// Root item for graphic components.
	wxTreeItemId m_RootGraphicsComponents;

	// Root item for graphic components from local library.
	wxTreeItemId m_RootLocalGraphicsComponents;

	// The container of controls IDs in tree view which should be removed
	//in create custom controls and components mode.
	ControlsIDsCont_t m_ControlsIDsCont;

	// Custom controls and components items parent items data.
	void *m_pCustomControlsItemData;
	void *m_pLocalCustomControlsItemData;
	void *m_pComponentsItemData;
	void *m_pLocalComponentsItemData;
};
