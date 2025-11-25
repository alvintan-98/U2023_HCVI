/////////////////////////////////////////////////////////////////////////////
// Name:        rts_status.h 
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_STATUS_H  
#define RTS_STATUS_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#include <wx/statusbr.h>
#include <wx/statbmp.h>

// Forward declarations
class MainFrame;


// We need two status bars, to hide/show
enum STATUS_BAR_TYPE
{
	STAT_BAR_DEFAULT,
	STAT_BAR_PROGRESS
};


/**
   RtsStatusBar
   @brief custom application status bar
 */
class RtsStatusBar : public wxStatusBar
{
  DECLARE_CLASS(StatisticsListCtrl)
  DECLARE_EVENT_TABLE()

 private:
  MainFrame		 *m_frame;			// MainFrame class
  wxStaticBitmap *m_status_icon; 	// tester status icons
  wxStaticBitmap *m_envision_icon; 	// envision icon
  wxStaticText   *m_status_text; 	// tester status text
  wxStaticText   *m_progress_text; 	// progress text (time remaining)
  wxStaticText   *m_text; 			// static text
  wxGauge		 *m_gauge; 			// progress bar

 public:
  RtsStatusBar(wxWindow *parent, const wxWindowID id); ///< RtsStatusBar constructor
  virtual ~RtsStatusBar(); ///< RtsStatusBar destructor

  void HideProgressBar();
  void ShowProgressBar();

  void SetStatusLight(wxBitmap& bitmap);///< set the bitmap for status
  void SetLogo(wxBitmap& bitmap); ///< set the bitmap for the logo

  void SetText(const wxString&);///< set the status bar text
  void SetText(const wxString& msg,const wxColour& color); ///< set the bar text and color

  void SetTextColor(const wxColour&);///< set the status bar text color

  // Tester status
  void SetStatusText(const wxString &msg) {m_status_text->SetLabel(msg);};

  // Progress text (time remaining)
  void SetProgressText(const wxString &msg) {m_progress_text->SetLabel(msg);};
  void ShowProgressText(bool setit) {setit ? m_progress_text->Show() : m_progress_text->Hide();};

  // Progress bar
  void SetProgressRange(int range) {m_gauge->SetRange(range);};  ///< Set max value for progress bar
  int  GetProgressRange() const {return m_gauge->GetRange();};   ///< Get max value for progress bar
  void SetProgressValue(int value) {m_gauge->SetValue(value);};  ///< Current value for progress bar
  void SetProgressPulse() const {m_gauge->Pulse();};

////  void ShowProgressBar(bool setit) {setit ? m_gauge->Show() : m_gauge->Hide();};

  void OnLogoMouseEnter(wxMouseEvent& event);
  void OnLogoMouseLeave(wxMouseEvent& event);
  void OnSize(wxSizeEvent& event); ///< on size event handler

};


#endif
