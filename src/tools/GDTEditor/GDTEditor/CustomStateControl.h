#pragma once


#include "wx/control.h"
#include "wx/bmpbuttn.h"
#include "wx/combobox.h"

namespace GDTEditor
{
	class WorkingAreaWindow;
}

class CustomStateControl : public wxControl
{
	enum Sub_Controls_IDs
	{
		ID_DECREMENT_CUSTOM_STATE,
		ID_STATES_AREA,
		ID_INCREMENT_CUSTOM_STATE
	};

public:
	// Constructor.
	CustomStateControl( wxWindow *a_pParent, wxWindowID a_ID );

	// Destructor.
	~CustomStateControl();

	// Set working area.
	void SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea );

	// Set custom states count.
	void SetCustomStatesCount( int a_iCustomStatesCount );

	// Set current custom state.
	void SetCurrentCustomState( int a_iCurrCustomState );

private:
	// Initialize control size and sub controls.
	void InitControl();

	// Functions to process events from sub controls.
	void OnStateDecremented( wxCommandEvent &a_Event );
	void OnStateChanged( wxCommandEvent &a_Event );
	void OnStateIncremented( wxCommandEvent &a_Event );

private:
	// Working area.
	GDTEditor::WorkingAreaWindow *m_pWorkingArea;

	// Custom states count.
	int m_iCustomStatesCount;

	// Current custom state.
	int m_iCurrCustomState;

	// Decrement and increment custom state buttons.
	wxBitmapButton *m_pDecrCustomStateButton;
	wxBitmapButton *m_pIncrCustomStateButton;

	// Custom states combo box.
	wxComboBox *m_pCustomStatesComboBox;
};
