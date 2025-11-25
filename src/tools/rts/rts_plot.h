/////////////////////////////////////////////////////////////////////////////
// Name:        rts_plot.h
// Purpose:     Class to create a plotting object
// Author:      Rick Mancuso
// Copyright:   (c) LTXC 2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_PLOT_H
#define RTS_PLOT_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

/// application control ids
enum
{
	/* Plot types */
    RTS_PLOT_JPG = wxID_HIGHEST + 6,
    RTS_PLOT_PNG,
    RTS_PLOT_X11,
    RTS_PLOT_WXT,
    RTS_PLOT_PDF,

    /* */
    RTS_PLOT_TREND,
    RTS_PLOT_HIST,
    RTS_PLOT_ALL
};

/**
   rts_plot
   @brief Top-level plotting class
*/
class RTSPlot
{
 private :
	wxSize	trend_sz;		///< Size of trend plot area
	wxSize	hist_sz;		///< Size of hist  plot area
 public:
	RTSPlot();
	virtual ~RTSPlot ();
	virtual void CreateHistogramData(signed int row_id){};
	virtual bool CreateHistogramPict(signed int row_id, wxString file, int plot_type, bool zoom,
										bool show_grid, bool show_mean, bool white_bgnd, bool save_plot) = 0;
//	virtual bool CreateHistogramPNG	(long row_id){};
	virtual void CreateTrendData	(signed int row_id){};
	virtual bool CreateTrendPict 	(signed int row_id, wxString file, int plot_type, bool zoom,
										bool show_grid, bool show_mean, bool white_bgnd, bool save_plot) = 0;
	virtual void DeleteFiles		(){};
	virtual void DisplayHistogram	(signed int row_id) = 0;
	virtual void DisplayTrend		(signed int row_id) = 0;
	virtual void DisplayTrendExt	(int plot_type){};
	virtual void WriteDataFiles	(){};		// May not need

	void SetTrendPlotSize (wxSize size_in) {trend_sz = size_in;};
	wxSize GetTrendPlotSize () const {return trend_sz;};

	void SetHistPlotSize (wxSize size_in) {hist_sz = size_in;};
	wxSize GetHistPlotSize () const {return hist_sz;};

	virtual wxString GetTrendPlot () const = 0;
	virtual wxString GetHistogramPlot () const = 0;

	// Algorithm to compute the distribution of histogram bins
	bool CalculateHistogram (int nbins, float min, float max, float *v1, int i1, float *v2, int nel);
};


#endif
