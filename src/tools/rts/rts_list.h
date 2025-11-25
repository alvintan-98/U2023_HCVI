/////////////////////////////////////////////////////////////////////////////
// Name:        rts_list.h 
// Purpose:     wx version of real time stats
// Author:      
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_LIST_H  
#define RTS_LIST_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#include <wx/listctrl.h>

// Forward declarations
class MainFrame;
class xTestProgram;
class RTSPrefs;
class xSite;

/**
   StatisticsListCtrl
   @brief The list to display the collected information
 */
class StatisticsListCtrl : public wxListView //Ctrl
{
  DECLARE_CLASS(StatisticsListCtrl)
  DECLARE_EVENT_TABLE()

 private:
  wxArrayInt 			_column_widths;
  MainFrame  	   	   &m_frame;
  xTestProgram   	   *m_test_program;
  RTSPrefs			   *m_prefs;
  wxMutex			   *m_mutex;

 protected:
  /** Context menu support. The derived class 
      must provide this functionality */  
  virtual void showContextMenu(const wxPoint& pos);

 public:
  StatisticsListCtrl(MainFrame &frame, xTestProgram *program, RTSPrefs *prefs, wxMutex *mutex,
					 wxWindow * parent, const wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style);
  virtual ~StatisticsListCtrl();

  void ShowColumn(int col, bool showit); ///< if showit is true, then reset the column width, else set it to 0
  void PrefsChanged(); ///< preferences changed update the list

  // Setters and Getters

  void OnLaunchGnuplot(wxCommandEvent &event);
  void OnContextMenu(wxContextMenuEvent& event);


  // Virtualization functions -- this is where the data gets pulled from OUR model into the list display
  virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

  virtual wxListItemAttr *OnGetItemAttr(long item) const; ///< VIRTUAL list required
//  virtual int OnGetItemImage(long item) const; ///< VIRTUAL list required, returns icon index
//  virtual int OnGetItemColumnImage(long item, long column) const; ///< VIRTUAL list required, returns icon index

};

#endif
