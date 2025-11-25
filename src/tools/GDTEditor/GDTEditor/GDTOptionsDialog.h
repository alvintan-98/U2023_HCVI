#pragma once

#include "GDTEditorDefinitions.h"

#include "wx/dialog.h"

class wxGrid;
class wxButton;

class GDTOptionsDialog : public wxDialog
{
enum Events_IDs
{
	ID_SET_DEFAULT = wxID_HIGHEST + 100
};

enum Options_Indexes{ option_grid_size, option_snap_to_grid, option_show_grid,
					  option_including_selection, option_color, option_line_style,
					  option_line_width, option_fill, option_text_font,
					  option_text_points, options_show_states_choosing_control };

public:
	// Constructor.
	GDTOptionsDialog( wxWindow *a_pParent, wxWindowID a_ID,
					  const wxString &a_strTitle,
					  const wxPoint &a_Pos = wxDefaultPosition,
					  const wxSize &a_Size = wxDefaultSize,
					  signed int a_lStyle = wxDEFAULT_DIALOG_STYLE/* | wxRESIZE_BORDER*/,
					  const wxString &a_strName = _("dialogBox") );

	// Destructor.
	~GDTOptionsDialog();

	// Set and get gird size.
	void SetGridSize( unsigned int a_uiGridSize );
	unsigned int GetGridSize();

	// Set and get snap to grid checker.
	void SetSnapToGridChecker( bool a_bSnapToGridChecker );
	bool GetSnapToGridChecker();

	// Set and get show grid checker.
	void SetShowGridChecker( bool a_bShowGridChecker );
	bool GetShowGridChecker();

	// Set and get including selection checker.
	void SetIncludingSelection( bool a_bIncludingSelectionChecker );
	bool GetIncludingSelection();

	// Set and get color.
	void SetColor( GDTEditor::Color_Index a_Color );
	GDTEditor::Color_Index GetColor();

	// Set and get line style.
	void SetLineStyle( GDTEditor::Line_Style a_LineStyle );
	GDTEditor::Line_Style GetLineStyle();

	// Set and get line width.
	void SetLineWidth( unsigned int a_uiLineWidth );
	unsigned int GetLineWidth();

	// Set and get filling checker.
	void SetFillingChecker( bool a_bFillingChecker );
	bool GetFillingChecker();

	// Set and get text font.
	void SetTextFont( GDTEditor::Font_Family a_TextFont );
	GDTEditor::Font_Family GetTextFont();

	// Set and get text points.
	void SetTextPoints( unsigned int a_uiTextPoints );
	unsigned int GetTextPoints();

	// Set and get show states choosing control checker.
	void SetShowStatesChoosingControl( bool a_bShowStatesChoosingControl );
	bool GetShowStatesChoosingControl();

private:
	// Function to initialize options grid size and items.
	void InitializeOptionsGrid();

	// Convert to unsigned integer.
	unsigned int ConvertToUI( Options_Indexes a_Index, unsigned int a_uiOldValue );

	// Convert to boolean.
	bool ConvertToBool( Options_Indexes a_Index, bool a_bOldValue );

	// Function to process set default button event.
	void OnButtonClicked( wxCommandEvent &a_Event );

	// Function to control set default.
	void SetDefault();

private:
	// Main controls, buttons and sizers.
	wxGrid *m_pOptionsGrid;
	wxButton *m_pOkButton;
	wxButton *m_pCancelButton;
	wxButton *m_pSetDefaultButton;

	// Options values.
	unsigned int m_uiGridSize;
	bool m_bSnapToGridChecker;
	bool m_bShowGridChecker;
	bool m_bIncludingSelectionChecker;
	GDTEditor::Color_Index m_Color;
	GDTEditor::Line_Style m_LineStyle;
	unsigned int m_uiLineWidth;
	bool m_bFillingChecker;
	GDTEditor::Font_Family m_TextFont;
	unsigned int m_uiTextPoints;
	bool m_bShowStatesChoosingControl;
};
