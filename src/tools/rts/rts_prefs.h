/////////////////////////////////////////////////////////////////////////////
// Name:        rts_prefs.h
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_PREFS_H
#define RTS_PREFS_H

#ifndef RTS_GLOBALS_H
#include <rts_globals.h>
#endif

#include <wx/wx.h>

// Forward declarations

class RTSPrefs
{
public:
	RTSPrefs(const wxString &pathToPrefFile);
    virtual ~RTSPrefs();

	bool MakeAppsDir();
	bool LoadAppPreferences(bool load_only_columns=false);
	bool SaveAppPreferences();
	void DetermineCurrentWindowSize ();		// Read window size & location from GUI

	// Setters and Getters

	bool GetMergeDuplicates() const {return m_merge_duplicates; }
	void SetMergeDuplicates(bool setit) {m_merge_duplicates = setit;}

    bool    GetHasPreferences() const {return m_hasPreferences;}
	int  	GetDelay()    		const {return m_delay;};
	int  	GetPrecision() 		const {return m_precision;};
	int		GetFlagCondition()	const {return m_flag_type;};
	bool 	GetFlagStats()		const {return m_flag_stats;};
	bool	GetHistCDF()		const {return m_hist_cdf;};
	bool	GetHistCurveFit()	const {return m_hist_curve_fit;};
	bool	GetHistShowMean()	const {return m_hist_show_mean;};
	bool 	GetHistZoom() 		const {return m_hist_zoom;};
	int	 	GetHorizontalSash()	const {return m_horiz_sash;};
	int  	GetLoopRuns() 		const {return m_loop_runs >= 0 ? m_loop_runs : 1;};
	double 	GetLowerFlagVal()	const {return m_lower_flag_val;};
	bool 	GetMprPhysical()	const {return m_mpr_physical;};
	bool 	GetMprLogical()		const {return m_mpr_logical;};
	bool 	GetMprChannel()		const {return m_mpr_channel;};
	bool	GetPdfAppendPinCB()	const {return m_pdf_append_pin_cb;};	///< PDF checkbox setting
	signed int	GetPdfNumTests()	const {return m_pdf_num_tests;};		///< PDF num tests to print
	bool	GetPdfTrendMeanCB() const {return m_pdf_trend_mean_cb;};	///< PDF checkbox setting
	bool	GetPdfTrendZoomCB()	const {return m_pdf_trend_zoom_cb;};	///< PDF checkbox setting
	bool	GetPdfHistZoomCB()	const {return m_pdf_hist_zoom_cb;};		///< PDF checkbox setting
	wxString GetPdfTestRange()	const {return m_pdf_test_range_text;};
	bool	GetPdfTestRangeRB()	const {return m_pdf_test_range_rb;};	///< PDF radio button setting
	bool 	GetShowGrid() 		const {return m_show_grid;};
	bool 	GetShowAllSites()	const {return m_show_all_sites;};
	bool 	GetTrendShowMean()	const {return m_trend_show_mean;};
	bool 	GetTrendZoom()		const {return m_trend_zoom;};
	double	GetUpperFlagVal()	const {return m_upper_flag_val;};
	int	 	GetVerticalSash()	const {return m_vert_sash;};
	bool 	GetWhiteBg()  		const {return m_white_bg;};
	wxPoint GetWindowPos()		const {return m_win_pos;};
	wxSize 	GetWindowSize()		const {return m_win_size;};
	double 	GetTargetCpk()		const {return m_cpk_target;};
	bool 	GetLinearizeDb()	const {return m_linearize_db;};

    void    SetHasPreferences   (bool setit) {m_hasPreferences = setit;}
	void 	SetDelay   			(int delay)  {m_delay = delay;};
	void 	SetPrecision		(int setit)  {m_precision = setit;};
	void	SetFlagCondition	(int setit)  {m_flag_type = setit;};
	void 	SetFlagStats		(bool setit) {m_flag_stats = setit;};
	void	SetHistCDF			(bool setit) {m_hist_cdf = setit;};
	void	SetHistCurveFit		(bool setit) {m_hist_curve_fit = setit;};
	void 	SetHistZoom			(bool setit) {m_hist_zoom = setit;};
	void 	SetHorizontalSash	(int setit)	 {m_horiz_sash = setit;};
	void 	SetLoopRuns			(int setit)  {m_loop_runs = setit;};
	void	SetLowerFlagVal		(double val) {m_lower_flag_val = val;};
	void 	SetMprPhysical		(bool setit) {m_mpr_physical = setit;};
	void 	SetMprLogical		(bool setit) {m_mpr_logical = setit;};
	void 	SetMprChannel		(bool setit) {m_mpr_channel = setit;};
	void	SetPdfAppendPinCB	(bool setit) {m_pdf_append_pin_cb = setit;};
	void	SetPdfTrendMeanCB	(bool setit) {m_pdf_trend_mean_cb = setit;};
	void	SetPdfTrendZoomCB	(bool setit) {m_pdf_trend_zoom_cb = setit;};
	void	SetPdfHistZoomCB	(bool setit) {m_pdf_hist_zoom_cb = setit;};
	void	SetPdfNumTests		(signed int setit) {m_pdf_num_tests = setit;};
	void	SetPdfTestRange		(const wxString &setit) {m_pdf_test_range_text = setit;};
	void	SetPdfTestRangeRB	(bool setit) {m_pdf_test_range_rb = setit;};
	void 	SetShowGrid			(bool setit) {m_show_grid = setit;};
	void 	SetShowAllSites		(bool setit) {m_show_all_sites = setit;};
	void 	SetTrendShowMean	(bool setit) {m_trend_show_mean = setit;};
	void 	SetTrendZoom		(bool setit) {m_trend_zoom = setit;};
	void 	SetVerticalSash		(int setit)  {m_vert_sash = setit;};
	void	SetUpperFlagVal		(double val) {m_upper_flag_val = val;};
	void 	SetWindowPos		(wxPoint pt) {m_win_pos = pt;};
	void 	SetWindowSize		(wxSize sz)  {m_win_size = sz;};
	void 	SetWhiteBg 			(bool setit) {m_white_bg = setit;};
	void 	SetTargetCpk		(double val) {m_cpk_target = val;};
	void 	SetLinearizeDb 		(bool setit) {m_linearize_db = setit;};

	// Statistics Columns
	struct col_info{
		bool 	visible [NUM_COLS];
		int		width   [NUM_COLS];
		int		location[NUM_COLS];
	};

	struct col_info rts_cols;


private:
	// General
    bool m_hasPreferences;      ///< Were the user's preferences loaded successfully?
	unsigned int m_loop_runs;	///< Number of loops to collect statistics
	int  m_delay; 				///< delay between loop runs (ms)
	int  m_precision;           ///< precision of statistical display
	bool m_flag_stats;			///< Flag a certain row of statistics with the color red
	int  m_flag_type;			///< Flag based on which statistic?
	double m_lower_flag_val;	///< Lower value to compare against when turning stats red
	double m_upper_flag_val;	///< Upper value to compare against when turning stats red
    double m_cpk_target;		///< Target Cpk used to recalculate limits
	bool m_linearize_db;		///< Convert dB values to linear for calculations

	// STDF File Settings
	bool m_merge_duplicates;	///< Merge duplicate test numbers
	bool m_mpr_physical;		///< Use physical resource as MPR pin name
	bool m_mpr_logical;			///< Use logical  resource as MPR pin name
	bool m_mpr_channel;			///< Use channel  resource as MPR pin name

	// Plot Settings
	bool m_white_bg;			///< White background for plots (false = transparent)
	bool m_show_all_sites;		///< Show all sites in the plot
	bool m_show_grid;			///< Show grid for plots
	bool m_trend_show_mean;		///< Show the mean for each trend graph
	bool m_hist_show_mean;		///< Show the histogram mean (not used)
	bool m_trend_zoom;			///< Zoom the trend plot to the data values
	bool m_hist_zoom;			///< Zoom the hist  plot to the data values
	bool m_hist_curve_fit;		///< Curve fit the histogram (false = show bins)
	bool m_hist_cdf;			///< Show the histogram as a CDF plot

	// Columns to display
	unsigned int m_columns;

	// Window size and location
	wxPoint m_win_pos;
	wxSize  m_win_size;

	// Window sashes
	int m_horiz_sash, m_vert_sash;

	// Locations of app-defaults directory and program name
	wxString m_user_app_defaults_file;
//	wxString m_program_name;

	// PDF options (remember the user's settings)
	wxString m_pdf_test_range_text;		///< String containing the requested test range
	bool 	 m_pdf_test_range_rb;		///< Radio button to choose a range of tests to print
	bool	 m_pdf_append_pin_cb;		///< Checkbox to append the pin to the test name
	bool	 m_pdf_trend_zoom_cb;		///< Checkbox to set the trend zoom
	bool	 m_pdf_hist_zoom_cb;		///< Checkbox to set the histogram zoom
	bool	 m_pdf_trend_mean_cb;		///< Checkbox to show the trend mean
	signed int	 m_pdf_num_tests;			///< Number of pdf tests to print
};

#endif
