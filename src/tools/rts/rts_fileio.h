/////////////////////////////////////////////////////////////////////////////
// Name:        rts_fileio.h
// Purpose:     Class to save/load files
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_FILEIO_H
#define RTS_FILEIO_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#include "hpdf.h"

// Forward declarations
class MainFrame;
class xTestProgram;
class RTSPlot;
class RTSPrefs;
class xSite;
class xTest;
class RTSCorrelateDlog;

#define SUMMARY_SIZE		32

enum FILE_TYPE {FILE_PDF = 0, FILE_CSV, FILE_STDF, FILE_ALL, FILE_NONE, FILE_CSV_CPK_LIMITS};
void pdfErrorHandler  (HPDF_STATUS error_no, HPDF_STATUS detail_no, void *user_data);

typedef struct _SortedStats SortedStats;
struct _SortedStats{
	HPDF_Page 	   *page;			// Pointer to page (for hyperlink)
	xTest		   *test_ptr;
	int				site;			// Site number
	int				fails;			// Gotten from the "all sites" data
	float			value;			// Temp storage
};


/**
   rts_fileio
   @brief Class to read/write saved data
*/
class RTSFile
{
 private :
	MainFrame		   *m_frame;
	xTestProgram       *m_test_program;
	RTSPlot			   *m_plotter;
	RTSPrefs		   *m_prefs;
	wxEvtHandler	   *m_owner;
	bool				m_short_test_name;

	void sortTestsByValue (int statType, int size, SortedStats *stats);
	wxString wxFindFile ( wxString path,  wxString sub_dir, wxString filename );

 public:
	RTSFile (MainFrame *frame, xTestProgram *program, RTSPlot *plotter, RTSPrefs *prefs);
	RTSFile (MainFrame *frame, RTSCorrelateDlog *correlate);
	RTSFile (xTestProgram *program, RTSPrefs *prefs=nullptr);
    virtual ~RTSFile ();

	bool WriteStatsCSV (const std::string &filename, bool cpkToLimits = false, double targetCpk = 2.0);  // Include sw/hw bins, device id, wafer locations
	bool WriteStatsPDF (const wxString &filename);
};


#endif
