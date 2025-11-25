/////////////////////////////////////////////////////////////////////////////
// Name:        rts_dlogs.h 
// Purpose:     RTS dialog boxes
// Author:      Rick Mancuso
// Copyright:   (c) LTXC 2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_DLOGS_H  
#define RTS_DLOGS_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#include <vector>

class RTSPrefs;
class xTestProgram;
class CorrelationListCtrl;
class wxGrid;
class FilterPair;
class wxSpinCtrl;
class wxSpinEvent;
class MainFrame;

enum{
	CORR_DATASET_COL = 0,
	CORR_SITES_COL,
	CORR_AVAIL_SITES_COL,
	CORR_FILE_COL,
	CORR_TOTAL_COLS
};

/**
* Everything needed for the preferences dialog
*/
class RTSPrefDlog : public wxDialog
{
  DECLARE_CLASS(RTSPrefDlog)
  DECLARE_EVENT_TABLE()

  RTSPrefs      * m_prefs;
//  wxButton   	* m_saveDefaultsButton;
  wxSpinCtrl 	* m_spin;
  wxSpinCtrl 	* m_precisionSpin;
  wxChoice 		* m_choices;
  wxCheckBox 	* m_mergeDupCheck;
  wxCheckBox 	* m_linearizeCalcCheck;
  wxCheckBox	* m_condCheck;
  wxTextCtrl	* m_lowerFlag;
  wxTextCtrl	* m_upperFlag;
  wxRadioButton * m_mprPhysical;
  wxRadioButton * m_mprLogical;
  wxRadioButton * m_mprChannel;
  wxStaticText  * m_toolRev;

  wxCheckBox * m_indexCheck;
  wxCheckBox * m_testNumberCheck;
  wxCheckBox * m_lowerLimitCheck;
  wxCheckBox * m_upperLimitCheck;
  wxCheckBox * m_minCheck;
  wxCheckBox * m_maxCheck;
  wxCheckBox * m_meanCheck;
  wxCheckBox * m_rangeCheck ;
  wxCheckBox * m_stdDevCheck ;
  wxCheckBox * m_failsCheck;
  wxCheckBox * m_cpCheck;
  wxCheckBox * m_cpkCheck;
  wxCheckBox * m_unitsCheck;
  wxCheckBox * m_testNameCheck;

  void initCheckBox(wxCheckBox* ctrl, bool setit);
  void initRadioButton(wxRadioButton* button, bool setit);
  void initChoice(wxChoice* choice, int setit);
  void updatePreferences();

public:
  RTSPrefDlog(RTSPrefs *prefs, wxWindow * parent); ///< Constructor for the preference dialog
 ~RTSPrefDlog();

  // Event handlers
  void OnPrefClicked(wxCommandEvent& event);	///< a preference checkbox was clicked
  void OnChoice(wxCommandEvent& event);			///< the flag condition type was changed
  void OnSpin(wxSpinEvent &event);  			///< spinner event handler
  void OnSpinText(wxCommandEvent &event); 		///< text event handler
  void OnPrecisionSpin(wxSpinEvent &event);              ///< spinner event handler
  void OnPrecisionSpinText(wxCommandEvent &event);       ///< text event handler
  void OnStatsFlagEnter(wxCommandEvent &event); ///< user pressed enter in one of the text fields
  void OnDone(wxCommandEvent& event);			///< done button pressed
};


/**
* Everything needed for the PDF dialog
*/
class RTSPdfDlog : public wxDialog
{
	DECLARE_CLASS(RTSPdfDlog)
	DECLARE_EVENT_TABLE()

	MainFrame		   *m_frame;
	RTSPrefs           *m_prefs;
	xTestProgram	   *m_test_program;
	wxButton		   *m_okButton;
	wxCheckBox 	       *m_appendPinCheck;
	wxCheckBox 	       *m_trendZoomCheck;
	wxCheckBox 	       *m_trendMeanCheck;
	wxCheckBox 	       *m_histZoomCheck;
	wxTextCtrl	       *m_rangeText;
	wxStaticText       *m_pageCountText;
//	wxTextCtrl	       *m_pageCountText;
	wxRadioButton      *m_allTestsRadio;
	wxRadioButton 	   *m_rangeTestsRadio;
	wxRadioButton	   *m_trendLimitsRadio;
	wxRadioButton	   *m_trendDataRadio;
	wxRadioButton	   *m_histLimitsRadio;
	wxRadioButton	   *m_histDataRadio;
	wxStaticBitmap     *m_pdfIconBitmap;
	wxStaticBitmap     *m_pdfSampleTopBitmap;
	wxStaticBitmap     *m_pdfSampleBottomBitmap;
	wxTimer      		m_filterTimer;		///< Timer to track character entry in the filter text box
	wxColour			m_light_green;

	void initCheckBox(wxCheckBox* checkbox, bool setit);
	void initRadioButton(wxRadioButton* button, bool setit);
	void updatePreferences();
	void filterHandler();
	void setPageCountText(signed int num_tests);

public:
    RTSPdfDlog(wxWindow *parent, RTSPrefs *prefs, xTestProgram *program); ///< Constructor for the PDF dialog
   ~RTSPdfDlog();

    void OnRadioClicked			(wxCommandEvent& event);
    void OnCheckboxClicked		(wxCommandEvent& event);
    void OnTestRangeClicked		(wxCommandEvent& event);
    void OnTestRangeTextAdded	(wxCommandEvent& event);
    void OnTestRangeEnter		(wxCommandEvent& event);
    void OnFilterTimer			(wxTimerEvent& event );
    void OnDone					(wxCommandEvent& event);
};



/**
* Everything needed for the Correlation dialog
*/
class RTSCorrelateDlog : public wxDialog
{
	DECLARE_CLASS(RTSCorrelateDlog)
	DECLARE_EVENT_TABLE()

	MainFrame		   	   *m_frame;
	RTSPrefs           	   *m_prefs;
	xTestProgram	   	   *m_test_program;
	wxGrid				   *m_correlationGrid;
	wxButton		   	   *m_reportButton;
	wxButton		   	   *m_addFilesButton;
	wxButton		   	   *m_addStatsButton;
	wxButton		   	   *m_removeDataButton;
	wxColour				m_light_green;

	struct row_struct{
		xTestProgram		   *m_correlation_data;
		std::vector <FilterPair>		corr_sites;
		wxString				avail_sites;
		wxString				file_name;
		signed int					vector_idx;
//		vector <int>			dataset_ids;			///< List of correlation data id(s) associated with this file
	};
	std::vector <struct row_struct> m_rowInfo;

	void addRow				(row_struct &row_data);
	void deleteSelectedRows	();

public:
	RTSCorrelateDlog(wxWindow *parent, RTSPrefs *prefs, xTestProgram *program); ///< Constructor for the Correlation dialog
   ~RTSCorrelateDlog();

    void OnRadioClicked			(wxCommandEvent& event);
    void OnCheckboxClicked		(wxCommandEvent& event);
    void OnTestRangeClicked		(wxCommandEvent& event);
    void OnTestRangeTextAdded	(wxCommandEvent& event);
    void OnTestRangeEnter		(wxCommandEvent& event);
    void OnFilterTimer			(wxTimerEvent& event );
    void OnLoadFiles			(wxCommandEvent& event);
    void OnAddStats				(wxCommandEvent& event);
    void OnRemoveData			(wxCommandEvent& event);
    void OnGenerateReport		(wxCommandEvent& event);
    void OnKeyDown				(wxKeyEvent& event);
};


/*
 * Help/About Dialog
 */
class RTSHelpDlog : public wxDialog
{
	DECLARE_CLASS(RTSHelpDlog)
	DECLARE_EVENT_TABLE()

	MainFrame		   *m_frame;
	wxButton		   *m_helpButton;
	wxButton		   *m_doneButton;
	wxStaticBitmap     *m_helpBitmap;
	wxStaticText  	   *m_toolRev;

	void initCheckBox(wxCheckBox* checkbox, bool setit);
	void initRadioButton(wxRadioButton* button, bool setit);
public:
	RTSHelpDlog(wxWindow *parent); ///< Constructor for the PDF dialog
   ~RTSHelpDlog();

    void OnHelp					(wxCommandEvent& event);
};


/*
 * Dialog to set debug switches (hidden)
 */
class RTSDebugDlog : public wxDialog
{
	DECLARE_CLASS(RTSDebugDlog)
	DECLARE_EVENT_TABLE()
	
	MainFrame		   *m_frame;
	xTestProgram 	   *m_test_program;
	wxCheckBox 	       *m_stdfCheck;
	wxCheckBox 	       *m_mprCheck;
	wxCheckBox 	       *m_mirCheck;
	wxCheckBox 	       *m_pmrCheck;
	wxCheckBox 	       *m_sortCheck;
	wxCheckBox		   *m_plotTimingCheck;
	wxCheckBox		   *m_testerLoopCheck;
	wxCheckBox		   *m_pdfCheck;
	wxCheckBox		   *m_speedTestsCheck;
    wxCheckBox         *m_waferCheck;
	wxButton		   *m_doneButton;

public:
	RTSDebugDlog(wxWindow *parent, xTestProgram *program);
   ~RTSDebugDlog();
   
    void OnDone				(wxCommandEvent& event);
	void initCheckBox		(wxCheckBox* checkbox, bool setit);
};
 
/**
* Dialog to set Cpk for "what-if" limits calculation
*/
class RTSCpkDlog : public wxDialog
{
	DECLARE_CLASS(RTSCpkDlog)
	DECLARE_EVENT_TABLE()

public:
    RTSCpkDlog(wxWindow *parent, RTSPrefs *prefs);
    virtual ~RTSCpkDlog();

    void OnCpkEnter(wxCommandEvent& event);
    void OnDone    (wxCommandEvent& event);

private:
    RTSPrefs           *m_prefs;
    wxTextCtrl         *m_cpkText;
    wxButton           *m_okButton;
};

#endif // RTS_DLOGS_H
