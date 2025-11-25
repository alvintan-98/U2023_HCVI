#pragma once

#include "PropertiesBase.h"

class ControlsProperties : public PropertiesBase
{
public:
	// Constructor.
	ControlsProperties( wxWindow *a_pParent, wxWindowID a_ID,
						PropertiesTypes a_PropType = no_prop,
						const wxPoint &a_Pos = wxDefaultPosition,
						const wxSize &a_Size = wxDefaultSize,
						signed int a_Style = wxWANTS_CHARS,
						const wxString &a_strName = wxPanelNameStr );
	// Destructor.
	~ControlsProperties();

	// Create column and set size.
	virtual void Initialize();

	// Set editable object.
	virtual void SetEditableObject( GDTEditor::GDTEditableObject *a_pObject = GDT_NULL,
									GDTEditor::Editable_Property a_PropType = GDTEditor::no_prop );

	// Set editable objects container.
	virtual void SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t a_ObjectsCont,
									 GDTEditor::Editable_Property a_PropType = GDTEditor::no_prop );

protected:
	// Returns editable property based on received row and column indexes.
	virtual GDTEditor::Editable_Property GetEditableProperty( int a_iRowIndex, int a_iColIndex );

	// Get row and column indexes based on received editable property.
	virtual void GetIndexesOfType( GDTEditor::Editable_Property a_PropType, int &a_iRowIndex, int &a_iColIndex );

	// Create properties data based on current editable object.
	virtual void CreatePropertiesData();

	// Destroy rows and data of them.
	virtual void DestroyAllData();

	// Process resize event.
	void OnSize( wxSizeEvent &a_Event );

	// Process set focus event.
	void OnSetFocus( wxFocusEvent &a_Event );
};
