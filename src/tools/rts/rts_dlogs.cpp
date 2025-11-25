/////////////////////////////////////////////////////////////////////////////
// Name:        rts_dlogs.cpp 
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_MAIN_H  
#include <rts_main.h>
#endif
#ifndef RTS_DLOGS_H  
#include <rts_dlogs.h>
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef RTS_LIST_H
#include <rts_list.h>
#endif
#ifndef TEST_PROGRAM_H_
#endif
#ifndef RTS_THREAD_H
#include <rts_thread.h>
#endif
#ifndef STDF_FILE_H_
#include "rts_stdf_file.h"
#endif
#ifndef RTS_CORRELATE_H
#include <rts_correlate.h>
#endif
#ifndef SITE_H_
#endif

#include <sstream>
#include <iomanip>
#include <guibuilder.h>

#include <Xm/Xm.h>
#include <wx/grid.h>

#include "stgcore_browser_support/browser_support.h"

IMPLEMENT_CLASS ( RTSPrefDlog, wxDialog )
  
BEGIN_EVENT_TABLE(RTSPrefDlog, wxDialog )
END_EVENT_TABLE()

double strict_str2double(char* str)
{
    char* endptr;
    double value = strtod(str, &endptr);
    if (*endptr) return 0;
    return value;
}

RTSPrefDlog::RTSPrefDlog(RTSPrefs *prefs, wxWindow *parent)
 : wxDialog(parent, wxID_ANY, wxT("Preferences"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE),
   m_prefs(prefs)
{
	m_spin = new wxSpinCtrl(this, RTS_ID_DELAY, wxEmptyString,wxDefaultPosition,wxDefaultSize,
                                   wxSP_ARROW_KEYS | wxTE_PROCESS_ENTER,
                                   0,     //this is the minimum number
                                   30000, //this is the maximum number (30 seconds)
                                   0,     //this is the initial value shown
                                   wxT("DelaySpin"));

    m_precisionSpin = new wxSpinCtrl(this, RTS_ID_PRECISION, wxEmptyString,wxDefaultPosition,wxDefaultSize,
                                   wxSP_ARROW_KEYS | wxTE_PROCESS_ENTER,
                                   1,     //this is the minimum number
                                   10,    //this is the maximum number
                                   3,     //this is the initial value shown
                                   wxT("PrecisionSpin"));

    m_choices = new wxChoice(this, wxID_ANY);
	m_choices->Append("Mean");
	m_choices->Append("Std. Dev");
	m_choices->Append("Cp");
	m_choices->Append("Cpk");
	m_choices->Append("Fails");

	m_lowerFlag = new wxTextCtrl (this, wxID_ANY, wxEmptyString, wxDefaultPosition,
									wxSize(70,25), wxTE_PROCESS_ENTER | wxTE_RIGHT);
	m_upperFlag = new wxTextCtrl (this, wxID_ANY, wxEmptyString, wxDefaultPosition,
									wxSize(70,25), wxTE_PROCESS_ENTER);

	wxString tool_rev(wxString::Format("v%.2f", RTS_REV));
	m_toolRev 	= new wxStaticText(this, wxID_ANY, tool_rev, wxDefaultPosition,
									wxDefaultSize, wxALIGN_LEFT);

  wxGuiBuilder gbf(
	"V{                                                                     "
	"	V'General'{                                                         "
	"		H{'Delay between runs (ms)' $1}.b+                              "
	"		H{'Precision of statistics      ' $6}.b+                           "
	"		H{[ ]'Flag statistics based on:':condCheck}.0a+                 "
	"		H{$3 '<' $2 '<' $4}.0a+											"
	"	}+                                                                 	"
	"	V'File Options'{                                                   	"
	"		G(2,1){															"
	"			[ ] 'Merge duplicate test numbers'.2t:mergeDupCheck			"
	"			[ ] 'Linearize dB calculations'.2t:linearizeCalcCheck		"
	"		}+																"
	"       'MPR Pin Name Settings'<+										"
	"		(*) 'Use physical (Unison/enVision)'.bl+:physRadio              "
	"		( ) 'Use logical (Diamond ITE)'.bl+:logicRadio                  "
	"		( ) 'Use channel'.bl+:chanRadio                                 "
	"	}+                                                                 	"
	"      G(1,3){ $5.10t+    <spc> [_OK_:'Done']>:pfDoneButton  }+,1       "
	"}                                                                      "
	);

	m_mergeDupCheck		= NULL;
	m_mprPhysical 		= NULL;
	m_mprLogical  		= NULL;
	m_mprChannel  		= NULL;
	m_indexCheck 		= NULL;
	m_testNumberCheck 	= NULL;
	m_lowerLimitCheck 	= NULL;
	m_upperLimitCheck 	= NULL;
	m_minCheck 			= NULL;
	m_maxCheck 			= NULL;
	m_meanCheck 		= NULL;
	m_rangeCheck  		= NULL;
	m_stdDevCheck  		= NULL;
	m_failsCheck 		= NULL;
	m_cpCheck 			= NULL;
	m_cpkCheck 			= NULL;
	m_unitsCheck 		= NULL;
	m_testNameCheck  	= NULL;
    m_linearizeCalcCheck = NULL;

	gbf << wxGbWindowStub(1, m_spin );
	gbf << wxGbWindowStub(2, m_choices);
	gbf << wxGbWindowStub(3, m_lowerFlag);
	gbf << wxGbWindowStub(4, m_upperFlag);
	gbf << wxGbWindowStub(5, m_toolRev);
	gbf << wxGbWindowStub(6, m_precisionSpin);

	gbf << wxGbCheckBox(wxT("mergeDupCheck"), &m_mergeDupCheck);
	gbf << wxGbCheckBox(wxT("linearizeCalcCheck"), &m_linearizeCalcCheck);
	gbf << wxGbCheckBox(wxT("condCheck"), 	&m_condCheck);

	gbf << wxGbRadioButton(wxT("physRadio"),  &m_mprPhysical); //, ID_OPTION1);
	gbf << wxGbRadioButton(wxT("logicRadio"), &m_mprLogical); //,  ID_OPTION2);
	gbf << wxGbRadioButton(wxT("chanRadio"),  &m_mprChannel); //,  ID_OPTION3);

	if( gbf.Build(this, wxID_ANY))
	{
	    SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
	    Centre();
	}
	
	// Tooltips
	m_mergeDupCheck->SetToolTip(wxT("Merge will take effect on next run or file load"));
	m_linearizeCalcCheck->SetToolTip(wxT("Reload file or re-run to linearize dB calculations"));
	
	// Delay between runs spinner
	m_spin->SetValue(m_prefs->GetDelay());
	m_spin->Connect(m_spin->GetId(), wxEVT_COMMAND_SPINCTRL_UPDATED, wxSpinEventHandler(RTSPrefDlog::OnSpin),(wxObject*) NULL,this);
	m_spin->Connect(m_spin->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler (RTSPrefDlog::OnSpinText), NULL, this );
	m_spin->SetToolTip(wxT("Wait time after each run"));

    // Precision spinner
    m_precisionSpin->SetValue(m_prefs->GetPrecision());
    m_precisionSpin->Connect(m_precisionSpin->GetId(), wxEVT_COMMAND_SPINCTRL_UPDATED, wxSpinEventHandler(RTSPrefDlog::OnPrecisionSpin),(wxObject*) NULL,this);
    m_precisionSpin->Connect(m_precisionSpin->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler (RTSPrefDlog::OnPrecisionSpinText), NULL, this );
    m_precisionSpin->SetToolTip(wxT("Number of digits after the decimal point"));

	// DONE button
	wxButton *ok_btn = (wxButton *) this->FindWindowById(wxID_OK);
	ok_btn->Connect(ok_btn->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSPrefDlog::OnDone), NULL, this);
	ok_btn->SetToolTip(wxT("Save settings and exit"));

	initCheckBox(m_mergeDupCheck, m_prefs->GetMergeDuplicates());
	initCheckBox(m_linearizeCalcCheck, m_prefs->GetLinearizeDb());
	initCheckBox(m_condCheck,     m_prefs->GetFlagStats());

	// MPR Pin name option radio buttons
	initRadioButton(m_mprPhysical, m_prefs->GetMprPhysical());
	initRadioButton(m_mprLogical,  m_prefs->GetMprLogical());
	initRadioButton(m_mprChannel,  m_prefs->GetMprChannel());

	// Statistics red flag elements
	std::ostringstream low_str, upp_str;
	low_str << m_prefs->GetLowerFlagVal();
	upp_str << m_prefs->GetUpperFlagVal();
	m_lowerFlag->SetValue(low_str.str());
	m_upperFlag->SetValue(upp_str.str());
	m_lowerFlag->Connect(m_lowerFlag->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler (RTSPrefDlog::OnStatsFlagEnter), NULL, this );
	m_upperFlag->Connect(m_upperFlag->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler (RTSPrefDlog::OnStatsFlagEnter), NULL, this );
	initChoice(m_choices, m_prefs->GetFlagCondition());		// Cpk is the default
	m_condCheck->SetToolTip(wxT("Turn statistics RED for certain criteria"));

	if (!m_prefs->GetFlagStats()){
		m_choices->Disable();
		m_lowerFlag->Disable();
		m_upperFlag->Disable();
	}
}

RTSPrefDlog::~RTSPrefDlog()
{
}

/**
 * initCheckBox - helper function to set the checkbox and add
 * the clicked handler.
 * @param checkbox - which widget to set
 * @param setit - true check it, otherwise don't
 */
void RTSPrefDlog::initCheckBox(wxCheckBox* checkbox, bool setit)
{
	if(checkbox){
		checkbox->SetValue(setit);
		checkbox->Connect(checkbox->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(RTSPrefDlog::OnPrefClicked), NULL, this);
	}
}


/**
 * initRadioButton - helper function to set the radio button and add
 * the clicked handler.
 * @param checkbox - which widget to set
 * @param setit - true check it, otherwise don't
 */
void RTSPrefDlog::initRadioButton(wxRadioButton* button, bool setit)
{
	if(button){
		button->SetValue(setit);
		button->Connect(button->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED, wxCommandEventHandler(RTSPrefDlog::OnPrefClicked), NULL, this);
	}
}


/**
 * initChoice - helper function to set the wxChoice menu and add
 * the clicked handler.
 * @param choice - which widget to set
 * @param setit  - true check it, otherwise don't
 */
void RTSPrefDlog::initChoice(wxChoice* choice, int setit)
{
	if(choice){
		choice->Select(setit);
		choice->Connect(choice->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(RTSPrefDlog::OnChoice), NULL, this);
	}
}


/**
 * updatePreferences - helper function to update the saved settings on dialog exit
 */
void RTSPrefDlog::updatePreferences()
{
	// Read values from statistics flag range
	m_prefs->SetLowerFlagVal(strict_str2double((char*)m_lowerFlag->GetValue().c_str()));
	m_prefs->SetUpperFlagVal(strict_str2double((char*)m_upperFlag->GetValue().c_str()));
	m_prefs->SetFlagCondition(m_choices->GetSelection());

	// Save radio button settings
	m_prefs->SetMprPhysical(m_mprPhysical->GetValue());
	m_prefs->SetMprLogical (m_mprLogical->GetValue());
	m_prefs->SetMprChannel (m_mprChannel->GetValue());

	// now tell the list control to refresh
	StatisticsListCtrl *listCtrl = (StatisticsListCtrl*)GetParent()->wxWindow::FindWindowById(RTS_ID_STATS_LIST);
	if(listCtrl)
		listCtrl->Refresh();
}


/**
 * OnChoice - wxChoice control event handler places the value into the
 * preferences
 * @param event
 */
void RTSPrefDlog::OnChoice(wxCommandEvent& event)
{
	wxObject * eventObj = event.GetEventObject();
	if(eventObj->IsKindOf(CLASSINFO(wxChoice)) && eventObj == m_choices){
		m_prefs->SetFlagCondition(m_choices->GetSelection());
	}
}


/**
 * OnStatsFlagEnter - event handler when the user presses <ENTER>
 * in either of the stats flag fields
 * @param event
 */
void RTSPrefDlog::OnStatsFlagEnter(wxCommandEvent &event)
{
	// Save all the dialog settings
	updatePreferences();

	// Close the dialog as if user had pressed "Done"
	wxDialog::EndModal(wxID_OK);
}


/**
 * OnSpin - spin control event handler places the value into the
 * preferences
 * @param event
 */
void RTSPrefDlog::OnSpin(wxSpinEvent &event)
{
	wxObject * eventObj = event.GetEventObject();
	if(eventObj->IsKindOf(CLASSINFO(wxSpinCtrl)) && eventObj == m_spin)
	{
		m_prefs->SetDelay(m_spin->GetValue());
	}
}


/**
 * OnSpinText - spin control event handler places the value into
 * the preferences
 * @param event
 */
void RTSPrefDlog::OnSpinText(wxCommandEvent &event)
{ 
	wxObject * eventObj = event.GetEventObject();
	if(eventObj->IsKindOf(CLASSINFO(wxSpinCtrl)) && eventObj == m_spin){
		m_prefs->SetDelay(m_spin->GetValue());
	}

	// Save all the dialog settings
	updatePreferences();

	// Close the dialog as if user had pressed "Done"
	wxDialog::EndModal(wxID_OK);
}


/**
 * OnSpin - spin control event handler places the value into the
 * preferences
 * @param event
 */
void RTSPrefDlog::OnPrecisionSpin(wxSpinEvent &event)
{
    wxObject * eventObj = event.GetEventObject();
    if(eventObj->IsKindOf(CLASSINFO(wxSpinCtrl)) && eventObj == m_precisionSpin)
    {
        m_prefs->SetPrecision(m_precisionSpin->GetValue());
    }
}


/**
 * OnSpinText - spin control event handler places the value into
 * the preferences
 * @param event
 */
void RTSPrefDlog::OnPrecisionSpinText(wxCommandEvent &event)
{
    wxObject * eventObj = event.GetEventObject();
    if(eventObj->IsKindOf(CLASSINFO(wxSpinCtrl)) && eventObj == m_precisionSpin){
        m_prefs->SetPrecision(m_precisionSpin->GetValue());
    }

    // Save all the dialog settings
    updatePreferences();

    // Close the dialog as if user had pressed "Done"
    wxDialog::EndModal(wxID_OK);
}


/**
 * OnPrefClicked - preference check box clicked event handler
 * places the value into the preferences
 * @param event
 */
void RTSPrefDlog::OnPrefClicked(wxCommandEvent& event)
{
	wxObject * eventObj = event.GetEventObject();

	// Radio button events
//	if(eventObj->IsKindOf(CLASSINFO(wxRadioButton))){
//		wxRadioButton* button =  (wxRadioButton*)eventObj;
//		if(button == m_mpr_physical)
//			m_prefs->SetMprPhysical(button->GetValue());
//		if(button == m_mpr_logical)
//			m_prefs->SetMprLogical (button->GetValue());
//		if(button == m_mpr_channel)
//			m_prefs->SetMprChannel (button->GetValue());
//	}

	// Check box events
	if(eventObj->IsKindOf(CLASSINFO(wxCheckBox))){
		wxCheckBox* checkbox =  (wxCheckBox*)eventObj;
		if(checkbox == m_mergeDupCheck){
			m_prefs->SetMergeDuplicates(checkbox->IsChecked());
		}
		else if(checkbox == m_linearizeCalcCheck){
			m_prefs->SetLinearizeDb(checkbox->IsChecked());
		}
		else if(checkbox == m_condCheck){
			if (m_condCheck->IsChecked()){
				m_prefs->SetFlagStats(true);
				m_choices->Enable();
				m_lowerFlag->Enable();
				m_upperFlag->Enable();
			}
			else{
				m_prefs->SetFlagStats(false);
				m_choices->Disable();
				m_lowerFlag->Disable();
				m_upperFlag->Disable();
			}
		}
	}

	// now tell the list control to synchronize to the new value of the preferences
//	StatisticsListCtrl *listCtrl = (StatisticsListCtrl*)GetParent()->wxWindow::FindWindowById(RTS_ID_STATS_LIST);
//	if(listCtrl)
//		listCtrl->PrefsChanged();
}


/**
 * OnDone - Done button clicked.
 * Event handler stores latest values;
 * @param event
 */
void RTSPrefDlog::OnDone(wxCommandEvent& event)
{
	updatePreferences();
    m_prefs->SaveAppPreferences();  // Write to app-defaults file
	event.Skip();
}

// -------------------------------------------------------------------------------------------------------



/* --------------------------------------
 * PDF DIALOG
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RTSPdfDlog, wxDialog )

BEGIN_EVENT_TABLE(RTSPdfDlog, wxDialog )
// Timer for test range parsing
EVT_TIMER				(wxID_ANY, RTSPdfDlog::OnFilterTimer)
END_EVENT_TABLE()

RTSPdfDlog::RTSPdfDlog(wxWindow *parent, RTSPrefs *prefs, xTestProgram *program)
: wxDialog(parent, wxID_ANY, wxT("PDF Report Settings"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE),
  m_prefs(prefs), m_filterTimer(this, wxID_ANY), m_test_program(program), m_frame((MainFrame*)parent)
{
	wxString path;
	m_light_green = wxColour("#B0FF9A");

	// Load Acrobat image
	wxImage image;
	//~ path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "pdf_icon.png" );
	//~ image.LoadFile(path, wxBITMAP_TYPE_PNG);
	//~ m_pdfIconBitmap = new wxStaticBitmap(this, wxID_ANY, image);

	// Load top sample pdf image
	if (m_prefs->GetPdfAppendPinCB()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "pdf_pin.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
	}
	else{
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "pdf_nopin.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
	}
	m_pdfSampleTopBitmap = new wxStaticBitmap(this, wxID_ANY, image);

	// Load top sample pdf image
	path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "trend_hist.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_pdfSampleBottomBitmap = new wxStaticBitmap(this, wxID_ANY, image);

	m_rangeText = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize,
									wxTE_PROCESS_ENTER);
	wxGuiBuilder gbf(
	"H{                                                                             	"
	"	V{                                                                          	"
	"		V'Tests to include'{                                                   		"
	"			(*) 'All'+<:allRadio                 									"
	"			H{	( ) 'Range ':rangeRadio $3,1 }.0t+                					"
	"       	%w.5lb																	"
	"  			'Enter test numbers and/or test name substrings (in quotes)'<+				"
	"  			'separated by commas.   Ex:  1000, 1200-1500, \"leakage\"'+				"
	"			}.10tb+<                                                                	"
	"			V'Plot settings'{                                                     	"
	"				G(3,2){																"
	"					'Trend'.2b					'Histogram'.2b							"
	"     				[ ] 'Zoom'.2t:trendZoom  	[ ] 'Zoom'.2t:histZoom					"
	"					[ ] 'Show Mean'.2t:trendMean  										"
	"				}+																	"
	"			}.2b+																	"
	"			H{[ ] 'Add pin to test name':appendPin}.8tb+          				"
	"			<hdiv>.7tb+																"
	"   		H{'Pages in report:'.2l '':pageCount [_OK_].50l:pdfOkButton [_CANCEL_].10l:pdfCancelButton }+    "
	"		}+                                                                         		"
	"	V{																				"
	" 		$1.2tr+																"
	" 		$2.2br+																"
	"	}+                                                                         		"
	"}+                                                                         		"
	 );

	m_allTestsRadio			= NULL;
	m_rangeTestsRadio 		= NULL;
	m_pageCountText			= NULL;
	m_appendPinCheck		= NULL;

//	gbf << wxGbWindowStub(1, m_pdfIconBitmap );
	gbf << wxGbWindowStub(1, m_pdfSampleTopBitmap );
	gbf << wxGbWindowStub(2, m_pdfSampleBottomBitmap );
	gbf << wxGbWindowStub(3, m_rangeText );

	gbf << wxGbRadioButton(wxT("allRadio"),   &m_allTestsRadio);
	gbf << wxGbRadioButton(wxT("rangeRadio"), &m_rangeTestsRadio);

//	gbf << wxGbTextCtrl(wxT("pageCount"), &m_pageCountText, wxID_ANY, wxSize(50,-1), wxNO_BORDER);
	gbf << wxGbStaticText(wxT("pageCount"), &m_pageCountText); //, wxID_ANY, wxSize(50,-1), wxNO_BORDER);

	gbf << wxGbCheckBox(wxT("appendPin"), &m_appendPinCheck);
	gbf << wxGbCheckBox(wxT("trendZoom"), &m_trendZoomCheck);
	gbf << wxGbCheckBox(wxT("trendMean"), &m_trendMeanCheck);
	gbf << wxGbCheckBox(wxT("histZoom") , &m_histZoomCheck);

	gbf << wxGbButton(wxT("pdfOkButton"), &m_okButton);

	if( gbf.Build(this, wxID_ANY ))
	{
//		SetMinSize( wxSize(875, 350) );
//		SetMaxSize( wxSize(875, 350) );
		SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
		Centre();
	}

	// Set up range text box
	m_rangeText->SetBackgroundColour(wxT("Light Gray"));
	m_rangeText->SetValue(m_prefs->GetPdfTestRange());
	m_rangeText->Connect(m_rangeText->GetId(), wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler (RTSPdfDlog::OnTestRangeTextAdded), NULL, this );
	m_rangeText->Connect(m_rangeText->GetId(), wxEVT_SET_FOCUS,            wxCommandEventHandler (RTSPdfDlog::OnTestRangeClicked),   NULL, this );
	m_rangeText->Connect(m_rangeText->GetId(), wxEVT_COMMAND_TEXT_ENTER,   wxCommandEventHandler (RTSPdfDlog::OnTestRangeEnter),     NULL, this );

	// Set up radio buttons
	initRadioButton(m_allTestsRadio,  !m_prefs->GetPdfTestRangeRB());
	initRadioButton(m_rangeTestsRadio, m_prefs->GetPdfTestRangeRB());

	// Set up check boxes
	initCheckBox(m_appendPinCheck, m_prefs->GetPdfAppendPinCB());
	initCheckBox(m_trendZoomCheck, m_prefs->GetPdfTrendZoomCB());
	initCheckBox(m_trendMeanCheck, m_prefs->GetPdfTrendMeanCB());
	initCheckBox(m_histZoomCheck,  m_prefs->GetPdfHistZoomCB());
	m_appendPinCheck->SetToolTip(wxT("Include the pin name (if present) at the top of each page"));
	m_trendZoomCheck->SetToolTip(wxT("Zoom the trend to the data"));
	m_histZoomCheck->SetToolTip(wxT("Zoom the histogram to the data"));
	m_trendMeanCheck->SetToolTip(wxT("Show the mean on top of the trend plot"));

	// Page count
	setPageCountText(m_test_program->GetNumTests());
	m_pageCountText->SetHelpText(wxT("Total pages in PDF report\n(2500 max)"));	// Doesn't work!

	// OK button
	m_okButton->SetFocus();
	m_okButton->Connect(m_okButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSPdfDlog::OnDone), NULL, this);

	// Call the checkbox event to populate the correct images based on
	// the stored checkbox settings
	wxCommandEvent event;
	OnCheckboxClicked(event);
}


RTSPdfDlog::~RTSPdfDlog()
{
}


/**
 * initRadioButton - helper function to set the radio button and add
 * the clicked handler.
 * @param checkbox - which widget to set
 * @param setit - true check it, otherwise don't
 */
void RTSPdfDlog::initRadioButton(wxRadioButton* button, bool setit)
{
	if(button){
		button->SetValue(setit);
		button->Connect(button->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED, wxCommandEventHandler(RTSPdfDlog::OnRadioClicked), NULL, this);
	}
}


/**
 * initCheckBox - helper function to set the checkbox and add
 * the clicked handler.
 * @param checkbox - which widget to set
 * @param setit - true check it, otherwise don't
 */
void RTSPdfDlog::initCheckBox(wxCheckBox* checkbox, bool setit)
{
	if(checkbox){
		checkbox->SetValue(setit);
		checkbox->Connect(checkbox->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(RTSPdfDlog::OnCheckboxClicked), NULL, this);
	}
}


/**
 * updatePreferences - helper function to save the dialog setting exit
 */
void RTSPdfDlog::updatePreferences()
{
	// Save test range string
	m_prefs->SetPdfTestRange(m_rangeText->GetValue());
	m_prefs->SetPdfTestRangeRB(m_rangeTestsRadio->GetValue());

	// Save page settings
	m_prefs->SetPdfAppendPinCB(m_appendPinCheck->IsChecked());
	m_prefs->SetPdfTrendMeanCB(m_trendMeanCheck->IsChecked());
	m_prefs->SetPdfTrendZoomCB(m_trendZoomCheck->IsChecked());
	m_prefs->SetPdfHistZoomCB (m_histZoomCheck->IsChecked());
}


/**
 * filterHandler - helper function to update parse the Test Range
 * text box and calculate the number of pages
 */
void RTSPdfDlog::filterHandler()
{
	//bool					good_parse=false;
	vector <FilterPair> 	tnum_pairs;
	vector <string> 		tnames;
	signed int					num_tests = 0;

	// Build the filter from the text input
	/*good_parse =*/ m_frame->ParseTextRange(m_rangeText->GetValue(), tnum_pairs, tnames);

	// Perform the actual filter
	num_tests = m_test_program->SetTestFilter(tnum_pairs, tnames);

	// Store the number of tests to print in the prefs class
	m_prefs->SetPdfNumTests(num_tests);

	// Update page count
	setPageCountText(num_tests);
}


/**
 * setPageCountColor - helper function to change the text color based
 * on the number of pages to print (because the PDF could take 20+ min
 * to generate and use all available memory.
 * Green = no problem.  Red = too many pages.
 */
void RTSPdfDlog::setPageCountText(signed int num_tests)
{
	wxFont font;

	// Haru PDF is limited to 8191 pages (we add 2 later)
	if (num_tests > 8189)
		num_tests = 8189;

	// Set page count box color
	if (num_tests <= 2500)
		m_pageCountText->SetForegroundColour(wxT("Dark Green"));
	else
		m_pageCountText->SetForegroundColour(wxT("Red"));

	font = GetFont(); 			// Get default font
	font.SetWeight( wxBOLD );	// Make it bold
	m_pageCountText->SetFont(font);
	m_pageCountText->SetLabel(wxString::Format("%d", num_tests+2));	// Add 2 for cover and Cpk summary
}


/**
 * OnCheckboxClicked - event handler to catch a mouse-click
 * on the check box buttons
 * @param event
 */
void RTSPdfDlog::OnCheckboxClicked(wxCommandEvent& event)
{
	wxImage image;
	wxString path;

	// Load top sample pdf image
	if (m_appendPinCheck->IsChecked()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "pdf_pin.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleTopBitmap->SetBitmap(image);
	}
	else{
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "pdf_nopin.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleTopBitmap->SetBitmap(image);
	}
	// Load bottom sample pdf image
	if (m_trendZoomCheck->IsChecked() && m_histZoomCheck->IsChecked()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "trend_zoom_hist_zoom.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleBottomBitmap->SetBitmap(image);
	}
	else if(m_trendZoomCheck->IsChecked() && !m_histZoomCheck->IsChecked()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "trend_zoom_hist.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleBottomBitmap->SetBitmap(image);
	}
	else if(!m_trendZoomCheck->IsChecked() && m_histZoomCheck->IsChecked()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "trend_hist_zoom.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleBottomBitmap->SetBitmap(image);
	}
	else if(!m_trendZoomCheck->IsChecked() && !m_histZoomCheck->IsChecked()){
		path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "trend_hist.png" );
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
		m_pdfSampleBottomBitmap->SetBitmap(image);
	}
}


/**
 * OnRadioClicked - event handler to catch a mouse-click
 * on the radio buttons
 * @param event
 */
void RTSPdfDlog::OnRadioClicked(wxCommandEvent& event)
{
	bool					good_parse=false;
	vector <FilterPair> 	tnum_pairs;
	vector <string> 		tnames;
	signed int					num_tests = 0;
	wxColour 				light_orange("#FFF0DD");

	// If "All" tests radio, set the text box color to gray and display max # tests
	if (m_allTestsRadio->GetValue()){
		m_prefs->SetPdfTestRangeRB(false);
		m_rangeText->SetBackgroundColour(wxT("Light Gray"));
		num_tests = m_test_program->GetNumTests();
        // TODO:  Will need to fix the page count to account for splitting of pages when exceeding 16 sites
		setPageCountText(num_tests);
		m_prefs->SetPdfNumTests(num_tests);
		m_test_program->UnsetTestFilter();
	}
	else{
		m_prefs->SetPdfTestRangeRB(true);
		m_rangeText->SetBackgroundColour(light_orange);

		filterHandler();
	}
}


/**
 * OnTestRangeClicked - event handler to catch a mouse-click
 * in the text field
 * @param event
 */
void RTSPdfDlog::OnTestRangeClicked(wxCommandEvent& event)
{
	wxColour light_orange("#FFF0DD");

	m_rangeTestsRadio->SetValue(true);					// Set the radio button
	m_rangeText->SetBackgroundColour(light_orange);		// Change the text box color
	m_prefs->SetPdfTestRangeRB(true);					// Store it in the preferences class

	filterHandler();
}


/*
 * Event triggered when user types something in the Test Range text box
 */
void RTSPdfDlog::OnTestRangeTextAdded(wxCommandEvent& event)
{
	m_filterTimer.Start(350, true);
}


/**
 * OnTestRangeEnter - event handler to catch an [ENTER]
 * in the text field
 * @param event
 */
void RTSPdfDlog::OnTestRangeEnter(wxCommandEvent& event)
{
	// Make sure the data is filtered (don't just rely on the timer)
	filterHandler();

	// Close the dialog as if user had pressed "OK"
	wxDialog::EndModal(wxID_OK);
}


/*
 * Event triggered from the Test Range text box timer
 */
void RTSPdfDlog::OnFilterTimer( wxTimerEvent& event )
{
	filterHandler();
}


/**
 * OnDone - Done button clicked.
 * Event handler stores latest values;
 * @param event
 */
void RTSPdfDlog::OnDone(wxCommandEvent& event)
{
	updatePreferences();
	event.Skip();
}



// -------------------------------------------------------------------------------------------------------



/* --------------------------------------
 * CPK DIALOG FOR LIMITS CALCULATION
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RTSCpkDlog, wxDialog )

BEGIN_EVENT_TABLE(RTSCpkDlog, wxDialog )
END_EVENT_TABLE()

RTSCpkDlog::RTSCpkDlog(wxWindow *parent, RTSPrefs *prefs)
    : wxDialog(parent, wxID_ANY, wxT("Choose Cpk for limits calculation"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
    , m_prefs(prefs)
{
	m_cpkText = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);

	wxGuiBuilder gbf(
	"		V{                                                   		"
	"  			'Enter target Cpk to recalculate limits'<+				"
	"			H{	'Target Cpk: ' $1,1 }.0t+                					"
	"       	%w.5lb																	"
	"   		H{[_OK_].100l:okButton [_CANCEL_].10l:cancelButton }+    "
	"		}.10tb+<                                                                	"
	 );

	gbf << wxGbWindowStub(1, m_cpkText );

	gbf << wxGbButton(wxT("okButton"), &m_okButton);

	if( gbf.Build(this, wxID_ANY ))
	{
		SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
		Centre();
	}

	// Set up range text box
	m_cpkText->SetValue(wxString("2.0"));
	m_cpkText->SetFocus();
	m_cpkText->SetSelection(-1, -1);
	m_cpkText->Connect(m_cpkText->GetId(), wxEVT_COMMAND_TEXT_ENTER,   wxCommandEventHandler (RTSCpkDlog::OnCpkEnter),     NULL, this );

	// OK button
	m_okButton->SetFocus();
    m_okButton->Connect(m_okButton->GetId(), 
                        wxEVT_COMMAND_BUTTON_CLICKED,
                        wxCommandEventHandler(RTSCpkDlog::OnDone), 
                        NULL, 
                        this);
}


RTSCpkDlog::~RTSCpkDlog()
{
}

/**
 * OnTestRangeEnter - event handler to catch an [ENTER]
 * in the text field
 * @param event
 */
void RTSCpkDlog::OnCpkEnter(wxCommandEvent& event)
{
	// Make sure the data is filtered (don't just rely on the timer)
	// filterHandler();

	double cpk=0;
	bool success = m_cpkText->GetValue().ToDouble(&cpk);

	if (success)
	{
		m_prefs->SetTargetCpk(cpk);

		// Close the dialog as if user had pressed "OK"
		wxDialog::EndModal(wxID_OK);
	}
	else
		m_cpkText->SetBackgroundColour(wxT("LightRed"));

	// OnDone(event);
}

/**
 * OnDone - Done button clicked.
 * Event handler stores latest values;
 * @param event
 */
void RTSCpkDlog::OnDone(wxCommandEvent& event)
{
	double cpk=0;

	bool success = m_cpkText->GetValue().ToDouble(&cpk);

	if (success)
	{
		m_prefs->SetTargetCpk(cpk);
		event.Skip();
	}
	else
		m_cpkText->SetBackgroundColour(wxT("LightRed"));
}

// -------------------------------------------------------------------------------------------------------



/* --------------------------------------
 * CORRELATION DIALOG
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RTSCorrelateDlog, wxDialog )

BEGIN_EVENT_TABLE(RTSCorrelateDlog, wxDialog )

// Timer for test range parsing
EVT_KEY_DOWN(RTSCorrelateDlog::OnKeyDown)
END_EVENT_TABLE()

RTSCorrelateDlog::RTSCorrelateDlog(wxWindow *parent, RTSPrefs *prefs, xTestProgram *program)
: wxDialog(parent, wxID_ANY, wxT("Correlate Multiple Datasets (Beta!!)"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
  m_prefs(prefs), m_test_program(program), m_frame((MainFrame*)parent)
{
	m_light_green = wxColour("#B0FF9A");

	wxGuiBuilder gbf(
	"V{                                                                             				"
	"	H{                                                   										"
	"		H{[_ADD_:'Add Files...']:addFiles ['Add current stats']:addStats}.0a>+ H{[_REMOVE_:]:removeData}.0a>	"
	"	}.0a+																						"
	"	H{ $1,1 }.0t+							                									"
	"   H{['Generate Report...']:reportButton [_CANCEL_].10lr:cancelButton }.0a>    					"
	"}                                                                         						"
	 );

	m_correlationGrid = new wxGrid (this, wxID_ANY, wxDefaultPosition, wxSize(500,250));

	gbf << wxGbWindowStub(1, m_correlationGrid );

	gbf << wxGbButton(wxT("reportButton"), 	&m_reportButton);
	gbf << wxGbButton(wxT("addFiles"), 		&m_addFilesButton);
	gbf << wxGbButton(wxT("addStats"), 		&m_addStatsButton);
	gbf << wxGbButton(wxT("removeData"), 	&m_removeDataButton);

	if( gbf.Build(this, wxID_ANY ))
	{
		SetMinSize( wxSize(875, 350) );
		SetMaxSize( wxSize(875, 350) );
		SetSizer(gbf.GetSizer());
		Centre();
	}

//	signed int idx = m_correlationList->InsertItem(m_correlationList->GetItemCount(), wxT("row 1"));
//	m_correlationList->SetItem(idx, 1, wxT("col 2"));
//	m_correlationList->SetItem(idx, 2, wxT("col 3"));
	m_correlationGrid->CreateGrid( 0, CORR_TOTAL_COLS, wxGrid::wxGridSelectRows );
	m_correlationGrid->SetRowLabelSize(0);			// Hide row labels
	m_correlationGrid->EnableGridLines(false);		// Turn off grid

	// Turn off editing for certain columns
	for (int i=0; i < CORR_TOTAL_COLS; i++){
		m_correlationGrid->SetReadOnly(i, 2, true);
		m_correlationGrid->SetReadOnly(i, 4, true);
	}
	m_correlationGrid->SetColLabelValue(CORR_DATASET_COL, wxT("Dataset"));
	m_correlationGrid->SetColLabelValue(CORR_SITES_COL, wxT("Site(s)\nto compare"));
	m_correlationGrid->SetColLabelValue(CORR_AVAIL_SITES_COL, wxT("Available Sites"));
//	m_correlationGrid->SetColLabelValue(3, wxT("Reference"));
	m_correlationGrid->SetColLabelValue(CORR_FILE_COL, wxT("File"));
	m_correlationGrid->SetColLabelSize(45);		// Tall enough for two rows of text

	m_correlationGrid->SetColSize(CORR_DATASET_COL, 175);
	m_correlationGrid->SetColSize(CORR_SITES_COL, 100);
	m_correlationGrid->SetColSize(CORR_AVAIL_SITES_COL, 125);
//	m_correlationGrid->SetColSize(3, 75);
	m_correlationGrid->SetColSize(CORR_FILE_COL, 475);

	// Add Files button
	m_addFilesButton->Connect(m_addFilesButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSCorrelateDlog::OnLoadFiles), NULL, this);

	// Add Current Stats button
	m_addStatsButton->Connect(m_addStatsButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSCorrelateDlog::OnAddStats), NULL, this);

	// Remove Data button
	m_removeDataButton->Connect(m_removeDataButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSCorrelateDlog::OnRemoveData), NULL, this);

	// Generate Report button
	m_reportButton->Connect(m_reportButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSCorrelateDlog::OnGenerateReport), NULL, this);

	// Catch key presses inside listctrl
//	m_correlationGrid->Connect(m_correlationGrid->GetId(), wxEVT_NULL,
//				wxKeyEventHandler(RTSCorrelateDlog::OnKeyDown), NULL, this);

	// Catch key presses inside listctrl
//	m_correlationList->Connect(m_correlationList->GetId(), wxEVT_COMMAND_LIST_KEY_DOWN,
//				wxListEventHandler(RTSCorrelateDlog::OnKeyDown), NULL, this);
	//TODO:  multiples selection, vector not being cleared
}


RTSCorrelateDlog::~RTSCorrelateDlog()
{
}


void RTSCorrelateDlog::addRow(row_struct &row_data)
{
	wxString data_set;
	wxString avail_sites;

	m_correlationGrid->AppendRows(1);
    int last_row = m_correlationGrid->GetNumberRows() - 1;
	if (last_row == 0){
		wxGridCellAttr *attr;
		attr = new wxGridCellAttr;
		attr->SetBackgroundColour(wxString("#fdf7d8"));	// light yellow
		m_correlationGrid->SetRowAttr(0, attr);
		data_set = wxString::Format("%s_ref", row_data.m_correlation_data->prog_name.c_str());
	}
	else
		data_set = wxString::Format("%s_%d", row_data.m_correlation_data->prog_name.c_str(), last_row); // 32_to_64_porting
	avail_sites = m_frame->ParseSiteList(row_data.m_correlation_data);

	m_correlationGrid->SetReadOnly (last_row, CORR_AVAIL_SITES_COL, true);
	m_correlationGrid->SetReadOnly (last_row, CORR_FILE_COL, true);
	m_correlationGrid->SetCellValue(last_row, CORR_DATASET_COL, data_set);
	m_correlationGrid->SetCellValue(last_row, CORR_FILE_COL, row_data.file_name);
	m_correlationGrid->SetCellValue(last_row, CORR_AVAIL_SITES_COL, avail_sites);
	m_correlationGrid->SetCellAlignment(last_row, CORR_SITES_COL,       wxALIGN_CENTRE, wxALIGN_CENTRE);
	m_correlationGrid->SetCellAlignment(last_row, CORR_AVAIL_SITES_COL, wxALIGN_CENTRE, wxALIGN_CENTRE);
//	m_correlationGrid->SetCellBackgroundColour(last_row, CORR_AVAIL_SITES_COL, wxString("#e9e9e9"));  // light gray
}


void RTSCorrelateDlog::deleteSelectedRows()
{
    if ( m_correlationGrid->IsSelection() )
    {
        m_correlationGrid->BeginBatch();
        for (int n=0; n < m_correlationGrid->GetNumberRows(); )
        {
            if (m_correlationGrid->IsInSelection( n , 0 ))
            	m_correlationGrid->DeleteRows( n, 1 );
            else
                n++;
        }
        m_correlationGrid->EndBatch();
    }
}


/**
 * OnLoadFiles - "Load Files..." button clicked.
 * Event handler launches a file browser
 * @param event
 */
void RTSCorrelateDlog::OnLoadFiles(wxCommandEvent& event)
{
	struct row_struct temp_row;
	int		 filter_choice;
	wxString descrBuf = wxT("*.std;*.stdf");
	wxString descrBuf2 = wxT("*.*");
	wxString filter = wxT("STDF (") + descrBuf + wxT(")|") + descrBuf +
					  wxT("|ALL|") + descrBuf2;

	wxGenericFileDialog dfile(
					this,
					wxT("Load File(s) -- [CTRL/SHIFT click to merge multiple files]"),
					m_frame->GetLastLoadDir(), wxEmptyString, filter, wxFD_OPEN
					| wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE , wxDefaultPosition);

	// Use previously saved file filter
	dfile.SetFilterIndex(m_frame->GetLastLoadFilter());

	// Force the dialog to use the report view
	wxCommandEvent _event;
	dfile.OnReport(_event);

	// User pressed OK
	if (dfile.ShowModal() == wxID_OK) {
		wxArrayString paths, filenames;

		// Clear previous TestProgram data
//		m_test_program->Cleanup();

		// Limit status bar max progress to 100%
		// Clear any previous progress values
//		m_status_bar->SetProgressRange(100);
//		m_status_bar->SetProgressValue(0);
//		m_status_bar->SetProgressText(wxT(""));

		dfile.GetPaths(paths);
		dfile.GetFilenames(filenames);
		size_t count = paths.GetCount();


		m_rowInfo.push_back(temp_row);
//		m_correlation_data.push_back(new xStdfFile(*m_frame));
		m_rowInfo.back().m_correlation_data = new xStdfFile(*m_frame, m_prefs);

		// Launch thread to load files
		wxCriticalSection m_critical;
		m_critical.Enter();
		LoadFileThread *mythread = new LoadFileThread(m_frame, m_rowInfo.back().m_correlation_data, m_prefs, paths);
		if (mythread) { // it was created successfully.
			mythread->Run(); // this thread will self destruct at the end of its task
		}
		m_critical.Leave();

		// Save current directory for next time
		m_frame->SetLastLoadDir(dfile.GetDirectory());

		wxMilliSleep(1000);

		// Add data to wxGrid
		m_rowInfo.back().vector_idx = m_rowInfo.size();
		m_rowInfo.back().file_name = filenames[0];
		addRow(m_rowInfo.back());

		// Add data entry to listctrl
//		signed int idx = m_correlationList->InsertItem(m_correlationList->GetItemCount(), m_correlation_data->prog_name+wxT("_1"));
//		m_correlationList->SetItem(idx, 1, wxT("col 2"));
//		m_correlationList->SetItem(idx, 2, wxT("col 3"));
//		m_correlationList->SetItem(idx, 4, filenames[0]);
	}
}


/**
 * OnAddStats - "Add Current Stats" button clicked.
 * Event handler adds entry for current statistics into list
 * @param event
 */
void RTSCorrelateDlog::OnAddStats(wxCommandEvent& event)
{
	if (m_test_program == NULL)
		return;

	struct row_struct temp_row;

	m_rowInfo.push_back(temp_row);
	m_rowInfo.back().m_correlation_data = m_test_program;

	// Add data to wxGrid
	m_rowInfo.back().vector_idx = m_rowInfo.size();
	m_rowInfo.back().file_name = wxT("<current real-time stats>");
	addRow(m_rowInfo.back());
}


/**
 * OnRemoveData - "Remove Data" button clicked.
 * Event handler deletes selected row
 * @param event
 */
void RTSCorrelateDlog::OnRemoveData(wxCommandEvent& event)
{
	deleteSelectedRows();
}


/**
 * OnGenerateReport - "Generate Report" button clicked.
 * Event handler launches correlation function
 * @param event
 */
void RTSCorrelateDlog::OnGenerateReport(wxCommandEvent& event)
{
    int 		last_row;
    wxString 	site_text, data_name, data_file;
    vector <string> empty;
    unsigned int _start, _stop, data_id;
    xSite	   *site_ptr;

    data_id  = 0;		// Unique ID for each correlation dataset
    last_row = m_correlationGrid->GetNumberRows();

	xCorrelate correlate;

	// Parse the reference site text, store it in row_info struct
	site_text = m_correlationGrid->GetCellValue(0, CORR_SITES_COL);
	m_frame->ParseTextRange(site_text, m_rowInfo[0].corr_sites, empty);

	// Set the reference site to the data in the first row [use the first site in the list if there are multiple]
	correlate.SetReferenceSite(m_rowInfo[0].m_correlation_data->GetSiteRefBySiteNumber(m_rowInfo[0].corr_sites[0].start));

    // Parse each row for correlation sites
	for (int row_idx=1; row_idx < last_row; row_idx++){
		data_name = m_correlationGrid->GetCellValue(row_idx, CORR_DATASET_COL);
		data_file = m_correlationGrid->GetCellValue(row_idx, CORR_FILE_COL);
	    site_text = m_correlationGrid->GetCellValue(row_idx, CORR_SITES_COL);

	    // Parse the site text, store it in row_info struct
	    m_frame->ParseTextRange(site_text, m_rowInfo[row_idx].corr_sites, empty);

	    // Loop through all the site pairs
	    for (int pair_num=0; pair_num < m_rowInfo[row_idx].corr_sites.size(); pair_num++){
	    	_start = m_rowInfo[row_idx].corr_sites[pair_num].start;
	    	_stop  = m_rowInfo[row_idx].corr_sites[pair_num].stop;
	    	// If pair start==stop, then it's just a single site not a range
	    	if (_start == _stop){
	    		site_ptr = m_rowInfo[row_idx].m_correlation_data->GetSiteRefBySiteNumber(_start);
	    		if (site_ptr != NULL){
	    			correlate.AddSite(site_ptr, data_id, (string)data_name, "", (string)data_file);
//	    			row_info[row_idx].dataset_ids.push_back(data_id);	// Add this data ID to the struct
	    			data_id++;
	    		}
	    	}
    		else{
    	    	// The site text is a range, loop through
				for (int site_idx=_start; site_idx <= _stop; site_idx++){
		    		site_ptr = m_rowInfo[row_idx].m_correlation_data->GetSiteRefBySiteNumber(site_idx);
		    		if (site_ptr != NULL){
		    			correlate.AddSite(site_ptr, data_id, (string)data_name, "", (string)data_file);
//		    			row_info[row_idx].dataset_ids.push_back(data_id);	// Add this data ID to the struct
		    			data_id++;
		    		}
				}
    		}
//	    	_correlate.AddSite(m_test_program1.GetSiteRefByNumericOrder(1), 1);
//			cout << row_info[i].file_name << " " << site_text << " " << row_info[i].corr_sites[j].start
//				 << " " << row_info[i].corr_sites[j].stop << endl;;
	    }
	}
	correlate.ComputeDeltas();

//	RTSFile _correlate(m_frame, this);
std::cout << "data id: " << data_id << std::endl;

	//	xCorrelate m_correlation;
	//	m_correlation.SetReferenceSite(m_test_program1.GetSiteRefByNumericOrder(0));
	//	m_correlation.AddSite(m_test_program1.GetSiteRefByNumericOrder(1), 1);
	//	m_correlation.AddSite(m_test_program2.GetSiteRefByNumericOrder(0), 2);
	//	m_correlation.ComputeDeltas();

	string tname;
	unsigned int tnum;
	std::vector<xTestDeltas> the_deltas(data_id);
	int		dataset;

	std::stringstream ss;
    std::string statsHeader = "   INDEX,    TNUM,          MEAN,           STD,           CP,            CPK,      TNAME";

//cout << _correlate.GetDataName(0) << "  " << _correlate.GetDataDescr(0) << "  " << _correlate.GetDataFilename(0) << endl;
    ss << statsHeader << "\n";

	for(int test=0; test < correlate.GetNumCorrelatedTests(); test++)
	{
		correlate.GetRefTname(test, tname);
		correlate.GetRefTnum (test, tnum);

        ss << std::setw(7)  << test+1         << ",";
        ss << std::setw(10) << tnum           << ",";
        ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;

		for (dataset=0; dataset < data_id; ++dataset)
		{
			correlate.GetTestDeltas(dataset, test, the_deltas[dataset]);
//			printf("%14.3f ", the_deltas[dataset].delta_mean);
            ss << std::setw(14) << the_deltas[dataset].delta_mean           << ",";
            ss << std::setw(14) << the_deltas[dataset].delta_std            << ",";
            ss << std::setw(14) << the_deltas[dataset].delta_cp             << ",";
            ss << std::setw(14) << the_deltas[dataset].delta_cpk            << ",";
		}
        ss << std::setw(14) << std::left << tname << "\n";
        ss << std::right;
//		printf("     %s\n", tname.c_str());
	}
	std::cout << ss.str() << std::endl;

	// Clear data
	for (size_t i=0; i<m_rowInfo.size(); ++i)
	    m_rowInfo[i].corr_sites.clear();
}


/**
 * OnKeyDown - User pressed a key inside the listctrl.
 * If the user pressed [DELETE], the remove the row.
 * @param event
 */
void RTSCorrelateDlog::OnKeyDown(wxKeyEvent& event)
{
	if (event.GetKeyCode() == WXK_DELETE){
		deleteSelectedRows();
	}
	else
		event.Skip();
}



// -------------------------------------------------------------------------------------------------------



/* --------------------------------------
 * HELP/ABOUT DIALOG
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RTSHelpDlog, wxDialog )

BEGIN_EVENT_TABLE(RTSHelpDlog, wxDialog )

END_EVENT_TABLE()

RTSHelpDlog::RTSHelpDlog(wxWindow *parent)
: wxDialog(parent, wxID_ANY, wxT("Help/About"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE),
  m_frame((MainFrame*)parent)
{
	wxString path;

	// Load Help image
	wxImage image;
	path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "help.png" );
	if (path != wxEmptyString){
		image.LoadFile(path, wxBITMAP_TYPE_PNG);
	}
	m_helpBitmap = new wxStaticBitmap(this, wxID_ANY, image);

	// Get tool revision
	wxString tool_rev(wxString::Format("Real Time Statistics v%.2f", RTS_REV));
	m_toolRev 	= new wxStaticText(this, wxID_ANY, tool_rev, wxDefaultPosition,
									wxDefaultSize, wxALIGN_LEFT);

    wxGuiBuilder gbf(wxT(
    		"  H{                                                                        	"
            "     V{ $1                                                                    	"
            "        %w.r<                                                               	"
            "        $2<+-                                    			"
			"        '(c) 2011 LTX-Credence Corporation.  All rights reserved. '<+									"
//            "        <hdiv>.5tb+                                                         	"
			"        ''                                                                  "
            "        'Gnuplot -- Copyright 1986 - 1993, 1998, 2004 Thomas Williams, Colin Kelley '<+    "
            "        'Icons   -- VisualPharm http://www.visualpharm.com '<+   "
            "        ''                                                                  "
            "        <hdiv>.5tb+                                                         "
//    		"        [_OK_]|:okButton										             "
			"		H{['Open help document'].50lr|:helpButton ''>+ [_OK_:'Done'].40l>+:okButton}|,1						"
            "      }                                                                     "
            "   }                                                                        "));

	gbf << wxGbWindowStub(1, m_helpBitmap);
	gbf << wxGbWindowStub(2, m_toolRev);

	gbf << wxGbButton(wxT("helpButton"), &m_helpButton);
	gbf << wxGbButton(wxT("okButton"), &m_doneButton);

	if( gbf.Build(this, wxID_ANY ))
	{
		SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
        Centre();
	}

	// Help button
//	m_helpButton->SetFocus();
	m_helpButton->Connect(m_helpButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSHelpDlog::OnHelp), NULL, this);

	// OK button
	m_doneButton->SetFocus();
}


RTSHelpDlog::~RTSHelpDlog()
{
}


/**
* OnHelp - Help button clicked.  Launch manual.
* Event handler stores latest values;
* @param event
*/
void RTSHelpDlog::OnHelp(wxCommandEvent& event)
{
  Display *DisplayP = XOpenDisplay("");
  if ( DisplayP )
      stgcore::Browser::OpenHelp ( "Characterization", "section_RealTimeStats");
}
  

/*
 *  --------------------------------------
 * DEBUG SETTINGS DIALOG (internal use)
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RTSDebugDlog, wxDialog )

BEGIN_EVENT_TABLE(RTSDebugDlog, wxDialog )

END_EVENT_TABLE()

RTSDebugDlog::RTSDebugDlog(wxWindow *parent, xTestProgram *program)
 : wxDialog(parent, wxID_ANY, wxT("Debug switches"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE),
 m_frame((MainFrame*)parent), m_test_program(program)
{

  wxGuiBuilder gbf(
	"H{												"
	"	V{                                          "
	"	H{[ ]'STDF (Master)           ':stdfCheck}.0a+        "
	"	H{[ ]' MPR':mprCheck}.0a+                 "
	"	H{[ ]' MIR':mirCheck}.0a+                 "
	"	H{[ ]' PMR':pmrCheck}.0a+                 "
	"	H{[ ]' WCR/WRR':waferCheck}.0a+                 "
	"	H{[ ]'Tester loop run':testerLoopCheck}.0a+           "
	"	H{[ ]'PDF creation':pdfCheck}.0a+           "
	"	H{[ ]'Plot timer':plotTimingCheck}.0a+           "
	"	H{[ ]'Speed tests':speedTestsCheck}.0a+           "
	"   H{[_OK_:'Done']>:doneButton }.0a|    	  "
	"   }											"
	"}                                            "
	);

	m_stdfCheck 		= NULL;
	m_mprCheck			= NULL;
	m_mirCheck			= NULL;
	m_pmrCheck			= NULL;
	m_plotTimingCheck   = NULL;
	m_pdfCheck   		= NULL;
	m_testerLoopCheck	= NULL;
	m_speedTestsCheck	= NULL;
	m_waferCheck	    = NULL;

	gbf << wxGbCheckBox(wxT("stdfCheck"), &m_stdfCheck);
	gbf << wxGbCheckBox(wxT("mprCheck"),  &m_mprCheck);
	gbf << wxGbCheckBox(wxT("mirCheck"),  &m_mirCheck);
	gbf << wxGbCheckBox(wxT("pmrCheck"),  &m_pmrCheck);
	gbf << wxGbCheckBox(wxT("testerLoopCheck"),  &m_testerLoopCheck);
	gbf << wxGbCheckBox(wxT("pdfCheck"),  &m_pdfCheck);
	gbf << wxGbCheckBox(wxT("plotTimingCheck"),  &m_plotTimingCheck);
	gbf << wxGbCheckBox(wxT("speedTestsCheck"),  &m_speedTestsCheck);
	gbf << wxGbCheckBox(wxT("waferCheck"),  &m_waferCheck);

	gbf << wxGbButton(wxT("doneButton"), &m_doneButton );

	if( gbf.Build(this, wxID_ANY))
	{
	    SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
	    Centre();
	}

	// OK button
	wxButton *ok_btn = (wxButton *) this->FindWindowById(wxID_OK);
	ok_btn->Connect(ok_btn->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				wxCommandEventHandler(RTSDebugDlog::OnDone), NULL, this);

	initCheckBox(m_stdfCheck, m_test_program->GetStdfDebug());
	initCheckBox(m_mprCheck,  m_test_program->GetMprDebug());
	initCheckBox(m_mirCheck,  m_test_program->GetMirDebug());
	initCheckBox(m_pmrCheck,  m_test_program->GetPmrDebug());
	initCheckBox(m_testerLoopCheck, m_frame->GetTesterDebug());
	initCheckBox(m_pdfCheck, m_frame->GetPdfDebug());
	initCheckBox(m_plotTimingCheck,  m_frame->GetPlotDebug());
	initCheckBox(m_speedTestsCheck,  m_test_program->GetSpeedTestDebug());
	initCheckBox(m_waferCheck,  m_test_program->GetWaferDebug());
}

RTSDebugDlog::~RTSDebugDlog()
{
}

/**
 * initCheckBox - helper function to set the checkbox and add
 * the clicked handler.
 * @param checkbox - which widget to set
 * @param setit - true check it, otherwise don't
 */
void RTSDebugDlog::initCheckBox(wxCheckBox* checkbox, bool setit)
{
	if(checkbox){
		checkbox->SetValue(setit);
//		checkbox->Connect(checkbox->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(RTSDebugDlog::OnCheckboxClicked), NULL, this);
	}
}

/**
 * OnDone - Done button clicked.
 * Event handler stores latest values;
 * @param event
 */
void RTSDebugDlog::OnDone(wxCommandEvent& event)
{
	if (m_stdfCheck)
		m_test_program->SetStdfDebug(m_stdfCheck->GetValue());
	if (m_mprCheck)
		m_test_program->SetMprDebug(m_mprCheck->GetValue());
	if (m_mirCheck)
		m_test_program->SetMirDebug(m_mirCheck->GetValue());
	if (m_pmrCheck)
		m_test_program->SetPmrDebug(m_pmrCheck->GetValue());
	if (m_waferCheck)
		m_test_program->SetWaferDebug(m_waferCheck->GetValue());
	if (m_testerLoopCheck)
		m_frame->SetTesterDebug(m_testerLoopCheck->GetValue());
	if (m_pdfCheck)
		m_frame->SetPdfDebug(m_pdfCheck->GetValue());
	if (m_plotTimingCheck)
		m_frame->SetPlotDebug(m_plotTimingCheck->GetValue());
	if (m_speedTestsCheck)
		m_test_program->SetSpeedTestDebug(m_speedTestsCheck->GetValue());
	event.Skip();
}
