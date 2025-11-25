#pragma once

#include "PropertiesGlobal.h"

#include "wx/aui/auibook.h"

namespace GDTEditor
{
	class WorkingAreaWindow;
	class CommandEngine;
}

class ControlsGlobalProperties : public wxAuiNotebook
{
public:
	// Constructor.
	ControlsGlobalProperties( wxWindow *a_pParent, wxWindowID a_ID,
							  const wxPoint &a_Pos = wxDefaultPosition,
							  const wxSize &a_Size = wxDefaultSize,
							  signed int a_Style = 0 );

	// Destructor.
	~ControlsGlobalProperties();

	// Create notebook and set size.
	void Initialize();

	// Set working area.
	void SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea );

	// Set editable controls from received container.
	void SetEditableControls( const GDTEditor::GDTEditableControlsCont_t &a_ObjectsCont );

	// Set editable custom controls from received container.
	void SetEditableCustomControls( const GDTEditor::GDTEditableCustControlsCont_t &a_ObjectsCont );

	// Set editable DC elements from received container.
	void SetEditableDCElems( const GDTEditor::GDTEditableDCElemsCont_t &a_ObjectsCont );

	// Set editable DC pictures from received container.
	void SetEditableDCPictures( const GDTEditor::GDTEditableDCPicturesCont_t &a_ObjectsCont );

	// Set editable objects from received container.
	void SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont );

	// Set editable object.
	void SetEditableObject( GDTEditor::GDTEditableObject *a_pObject,
							GDTEditor::Editable_Property a_PropType = GDTEditor::no_prop );

	// Delete all data.
	void DeleteAllData();

	// Delete data of received object.
	void DeleteDataOfObject( GDTEditor::GDTEditableObject *a_pObject );

	// Select rows of corresponding objects.
	void SelectRowsOfObgects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
							  bool a_bSelect = true );

	// Clear selection from all properties.
	void ClearSelectionFromAllProperties();

	// Set in or out create custom controls or components mode.
	void SetInCreateCustomMode( bool a_bCreateCustomMode );
private:
	// Check if some of controls is null.
	bool IsPropertiesExist();

/*
	// Move event handler.
	void OnMove( wxMoveEvent &a_Event );
*/

private:
	// Working area.
	GDTEditor::WorkingAreaWindow *m_pWorkingArea;

	// Editable elements properties controls.
	PropertiesGlobal *m_pControlsProperties;
	PropertiesGlobal *m_pGraphicsProperties;
	PropertiesGlobal *m_pComponentsProperties;

	// Checker of custom creation mode.
	bool m_bCreateCustomMode;
};
