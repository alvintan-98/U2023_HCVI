/////////////////////////////////////////////////////////////////////////////
// Name:        rts_list.cpp 
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_MAIN_H  
#include <rts_main.h>
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef RTS_LIST_H  
#include <rts_list.h>
#endif
#ifndef TEST_PROGRAM_H_
#include "test_program.h"
#endif
#ifndef RTS_TEST_H
#endif
#include <wx/gtk/colour.h>
#include <sstream>

#define 	MAX_SZ		256

char buf[MAX_SZ];


IMPLEMENT_CLASS( StatisticsListCtrl, wxListView )

BEGIN_EVENT_TABLE ( StatisticsListCtrl, wxListView )

EVT_CONTEXT_MENU( StatisticsListCtrl::OnContextMenu)
EVT_MENU		(RTS_ID_LAUNCH_GNUPLOT,  StatisticsListCtrl::OnLaunchGnuplot)

END_EVENT_TABLE ()

StatisticsListCtrl::StatisticsListCtrl( MainFrame &frame, xTestProgram *program, RTSPrefs *prefs, wxMutex *mutex,
										wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style )
: wxListView( parent, id, pos, size, style, wxDefaultValidator ), m_frame(frame), m_test_program(program),
  m_prefs(prefs), m_mutex(mutex)
{
  int ii = 0;
  InsertColumn ( ii++, "Index  ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_INDEX] );
  InsertColumn ( ii++, "Test Num  ",wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_TNUM] );
  InsertColumn ( ii++, "L Lim    ", wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_LLIM] );
  InsertColumn ( ii++, "H Lim    ", wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_HLIM] );
  InsertColumn ( ii++, "Min     ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_MIN] );
  InsertColumn ( ii++, "Mean   ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_MEAN] );
  InsertColumn ( ii++, "Max    ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_MAX] );
  InsertColumn ( ii++, "Range  ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_RANGE] );
  InsertColumn ( ii++, "Std Dev  ",	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_STD] );
  InsertColumn ( ii++, "Cp     ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_CP] );
  InsertColumn ( ii++, "Cpk    ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_CPK] );
  InsertColumn ( ii++, "Runs  ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_RUNS] );
  InsertColumn ( ii++, "Fails  ", 	wxLIST_FORMAT_RIGHT, m_prefs->rts_cols.width[COL_FAILS] );
  InsertColumn ( ii++, "Units", 	wxLIST_FORMAT_CENTER,m_prefs->rts_cols.width[COL_UNITS] );
  InsertColumn ( ii++, " Test Name",wxLIST_FORMAT_LEFT,  m_prefs->rts_cols.width[COL_TNAME] );

  // store the column widths
  for(int col=0; col < GetColumnCount(); col++)
  {
    _column_widths.Add(GetColumnWidth(col));
  }

  // synchronize the preferences with the list
  PrefsChanged();
}


StatisticsListCtrl::~StatisticsListCtrl() 
{
}


/**
 * PrefsChanged - preferences changed so update the display
 */
void StatisticsListCtrl::PrefsChanged()
{
	// Update visible columns
	for (int col=0; col < GetColumnCount(); col++){
		ShowColumn(col, m_prefs->rts_cols.visible[col]);
	}
}


/**
 * ShowColumn - show or hide the column
 * @param col
 * @param showit if true then show the column, otherwise hide it
 */
void StatisticsListCtrl::ShowColumn(int col, bool showit)
{
	if (col < GetColumnCount()){
		if(showit)
			SetColumnWidth(col, m_prefs->rts_cols.width[col]);
		else {
			// only save the column width if it was previously shown.
			if(GetColumnWidth(col)) {
				m_prefs->rts_cols.width[col] = GetColumnWidth(col);
				SetColumnWidth(col, 0);
			}
		}
	}
}


void StatisticsListCtrl::showContextMenu(const wxPoint& pos)
{
  wxMenu menu;
  menu.SetTitle (_T("Example Context Menu"));

  wxMenuItem* absoluteItem = menu.Append( RTS_ID_LAUNCH_GNUPLOT, _T("Launch zoomable plot"));
  PopupMenu(&menu, pos.x, pos.y);
}



//
//**********************              MAIN FRAME EVENT HANDLERS         *********************
//


/*
 * Event for launching a zoomable gnuplot window
 * From a right-click menu popup on an individual row
 */
void StatisticsListCtrl::OnLaunchGnuplot(wxCommandEvent &event)
{
	signed int	row_id;

	row_id = GetFirstSelected();
	if (row_id != -1)
		m_frame.LaunchExternalPlot(row_id);
}


void StatisticsListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

	// If a row is selected, show the context menu
	if (GetFirstSelected() != -1)
		showContextMenu(point);
}


/*
 * Automatic callback to populate the virtual listview
 */
wxString StatisticsListCtrl::OnGetItemText( long item, long col) const 
{
 	xTest *test_ptr=NULL;
 	unsigned int all_sites_idx;

 	// Lock the mutex. If the mutex is still locked, this function will wait.
    wxMutexLocker lock(*m_mutex);

    // Save index to ALL SITES
    all_sites_idx = m_frame.GetAllSiteIndex(); //m_test_program->GetNumSites() - 1;

 	test_ptr = m_test_program->GetTestByRowAndSiteIdx(item, m_frame.GetSiteIndex());

	// If test_ptr == null, then check ALL_SITES for an occurence of the test
	// to populate the entry with an index, test number, and test name
	if (test_ptr == NULL){
//		fprintf(stderr, "rts_list.cpp test_ptr was null\n");
		test_ptr = m_test_program->GetTestByRowAndSiteIdx(item, all_sites_idx);
		if (test_ptr == NULL)
			return wxEmptyString;
		if (col != COL_INDEX && col != COL_TNUM && col != COL_TNAME)
			return wxEmptyString;
	}

	// Set the precision based on user's settings
	std::stringstream ss;
	ss.precision(m_prefs->GetPrecision());

	switch(col){
		case COL_INDEX:
		    ss << test_ptr->index+1;
			break;
		case COL_TNUM:
		    ss << test_ptr->tnum;
			break;
		case COL_LLIM:
		    ss << fixed << test_ptr->llim;
			break;
		case COL_HLIM:
		    ss << fixed << test_ptr->hlim;
			break;
		case COL_MIN:
		    ss << fixed << test_ptr->min;
			break;
		case COL_MEAN:
		    ss << fixed << test_ptr->mean;
			break;
		case COL_MAX:
		    ss << fixed << test_ptr->max;
			break;
		case COL_RANGE:
		    ss << fixed << test_ptr->range;
			break;
		case COL_STD:
		    ss << fixed << test_ptr->std;
			break;
		case COL_CP:
		    ss << fixed << test_ptr->cp;
			break;
		case COL_CPK:
		    ss << fixed << test_ptr->cpk;
			break;
		case COL_RUNS:
		    ss << test_ptr->GetValidRuns();
			break;
		case COL_FAILS:
		    ss << test_ptr->failCount;
			break;
		case COL_UNITS:
		    ss << test_ptr->units;
			break;
		case COL_TNAME:
		    ss << test_ptr->tname;
			break;
		default:
			break;
		}

	return wxT(ss.str());
}


wxListItemAttr *StatisticsListCtrl::OnGetItemAttr(long item) const
{
	wxListItemAttr *attrib = new wxListItemAttr();
 	xTest *test_ptr=NULL;

 	// Set default color
	attrib->SetTextColour(*wxBLACK);

 	// Lock the mutex. If the mutex is still locked, this function will wait.
    wxMutexLocker lock(*m_mutex);

    test_ptr = m_test_program->GetTestByRowAndSiteIdx(item, m_frame.GetSiteIndex());

	// If the user wants to flag a row red, check if the conditions are true
	if (test_ptr != NULL){
		if (m_prefs->GetFlagStats()){
			switch (m_prefs->GetFlagCondition()){
			case FLAG_MEAN:
				if (test_ptr->mean > m_prefs->GetLowerFlagVal() &&
					test_ptr->mean < m_prefs->GetUpperFlagVal())
					attrib->SetTextColour(*wxRED);
				break;
			case FLAG_STD:
				if (test_ptr->std > m_prefs->GetLowerFlagVal() &&
					test_ptr->std < m_prefs->GetUpperFlagVal())
					attrib->SetTextColour(*wxRED);
				break;
			case FLAG_CP:
				if (test_ptr->cp > m_prefs->GetLowerFlagVal() &&
					test_ptr->cp < m_prefs->GetUpperFlagVal())
					attrib->SetTextColour(*wxRED);
				break;
			case FLAG_CPK:
				if (test_ptr->cpk > m_prefs->GetLowerFlagVal() &&
					test_ptr->cpk < m_prefs->GetUpperFlagVal())
					attrib->SetTextColour(*wxRED);
				break;
			case FLAG_FAILS:
				if (test_ptr->failCount > m_prefs->GetLowerFlagVal() &&
					test_ptr->failCount < m_prefs->GetUpperFlagVal())
					attrib->SetTextColour(*wxRED);
				break;
			}
		}
	}

	return attrib;
}


#if 0  ///< we may not need the following, so they are not filled out.
  virtual int OnGetItemImage(long item) const; ///< VIRTUAL list required, returns icon index
  virtual int OnGetItemColumnImage(long item, long column) const; ///< VIRTUAL list required, returns icon index
#endif
