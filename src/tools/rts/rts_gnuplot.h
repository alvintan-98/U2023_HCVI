/////////////////////////////////////////////////////////////////////////////
// Name:        rts_RTSGnuplot.h
// Purpose:     thread to read stdf files
// Author:      
// Copyright:   (c) LTXC 2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_GNUPLOT_H
#define RTS_GNUPLOT_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef RTS_PLOT_H
#include <rts_plot.h>
#endif

#define PLOT_DEBUG			if (false)

// Forward declarations
class RTSPlot;
class MainFrame;
class xTestProgram;
class RTSPrefs;
class RTSSiteDataSource;

/**
   rts_gnuplot
   @brief Create plots with gnuplot
*/
class RTSGnuplot: public RTSPlot
{
 private :
	MainFrame	   	   &m_frame;				///< Reference to MainFrame class (for sending back events)
	xTestProgram 	   &m_test_program;			///< Reference to xTestProgram class (for run data)
	RTSPrefs		   &m_prefs;				///< Reference to RTSPrefs class (for plotting preferences)
//	RTSSiteDataSource  &m_siteDataSource;		///< Reference to RTSSiteDataSource class (for plottingsite control)
	wxString			m_plot_dir;				///< /tmp/rts_<username>-<pid>
	wxString			m_trend_plot_path;		///< /tmp/rts_<username>-<pid>/trend.png
	wxString			m_hist_plot_path;		///< /tmp/rts_<username>-<pid>/hist.png
	wxString			m_gnuplot_path;			///< Path to gnuplot binary
	wxString			m_gnuplot_font;			///< Font used in RTS display
	wxString			m_gnuplot_save_font;	///< Font used when saving plots
	bool				m_gnuplot_ok;			///< Was the binary found?

	// Gnuplot preferences
	bool				m_save_plot;			///< Save the plot?
	bool				m_plot_white_bgnd;		///< Plot with a white background?
	bool				m_plot_show_grid;		///< Plot with a grid?
	bool				m_trend_show_mean;		///< Plot with a line for the trend mean?
	bool				m_trend_zoom;			///< Zoom the trend plot to only the data?
	bool				m_hist_zoom;			///< Zoom the histogram plot to only the data?
	int					m_plot_display_type;	///< Display plot as one of the plot type enums
//	int					m_plot_save_type;		///< Save plot as one of the plot type enums

	// Internal functions used to generate gnuplot plots
	bool gnuplotTrendBackend		(signed int row_id, const wxString &file_dest, FILE *gnuplotter, bool save_plot);
	bool gnuplotHistogramToLimits	(signed int row_id);
	bool gnuplotHistogramToData		(signed int row_id);
	int  signOf 					(float num) const {return (num > 0.0) ? 1 : 0;};	// Return 0: if a negative number, 1: if positive

 public:
	RTSGnuplot 						(MainFrame &frame, xTestProgram &test_program, RTSPrefs &prefs); //, RTSSiteDataSource &siteDataSource);
	virtual ~RTSGnuplot ();
	virtual void CreateHistogramData(signed int row_id);
//	virtual bool CreateHistogramPNG	(long row_id);
	virtual bool CreateHistogramPict(signed int row_id, wxString file, int plot_type, bool hist_zoom,
										bool show_grid, bool show_mean, bool white_bgnd, bool save_plot);
	virtual void CreateTrendData	(signed int row_id);
	virtual bool CreateTrendPict 	(signed int row_id, wxString file, int plot_type, bool trend_zoom,
										bool show_grid, bool show_mean, bool white_bgnd, bool save_plot);
	virtual void DisplayHistogram	(signed int row_id);
	virtual void DisplayTrend		(signed int row_id);
	virtual void DeleteFiles		(){};
	virtual void DisplayTrendExt	(int plot_type){};
	virtual void WriteDataFiles	(){};

	virtual wxString GetTrendPlot 	  () const {return m_trend_plot_path;};
	virtual wxString GetHistogramPlot () const {return m_hist_plot_path;};
};

#endif
