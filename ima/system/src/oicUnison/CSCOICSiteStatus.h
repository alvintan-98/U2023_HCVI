#ifndef _CSC_OIC_SITE_STATUS_H_

#include <map>
#include <string>
#include <vector>
#include <wx/wx.h>
#include "CSCDatalog.h"
#include "CSCOICHelper.h"
#include <sys/types.h>
#include <stdlib.h>

// IDs for timers
enum
{
	UPDATE_SITES_TIMER    = 500
};

BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(EVT_STARTTIMER, 10)
END_DECLARE_EVENT_TYPES();

namespace CSC {
namespace OIC {

class SiteStatus : public  wxScrolledWindow
{
public:
	typedef enum {
		StatusOnly,
		Yields,
		Binning,
		Pass_Fail,
		HardBinNumbers,
		SoftBinNumbers,
	} View;

	typedef enum {
		Ready,
		NotReady,
		Testing,
		Unknown,
		Pass,
		Fail,
		Off,
		Unloaded
	} BitmapStatus;


	SiteStatus(wxWindow *parent, wxWindowID id, const wxPoint& pos =
	  wxDefaultPosition, const wxSize& size = wxDefaultSize,
	  signed int style = wxHSCROLL | wxVSCROLL, const wxString& name = "OICSiteStatus");
	virtual ~SiteStatus();

	static SiteStatus *getInstance() { return m_instance; }

	void initialize(const std::map<unsigned int,Helper::SiteState>& siteStatus);
	void setView(View view);
	View getView() const { return m_view; }
	void setEnabled(const std::vector<unsigned int>& siteNumbers, Helper::SiteState state);
	bool isEnabled(unsigned int siteNumber) const;
	void setReady();
	void setReady(unsigned int numberOfSites, unsigned int* sites_array);
	void setTesting(unsigned int siteNumber);
	void setStatus(unsigned int siteNumber, Datalog::TestStatus status);
	int getStaticBitmapSize() { return m_staticBitmaps.size(); }

	wxString GetViewName(){return m_strView;}

	void StartTimer();
	void StopTimer();

	void Clean();
private:
	SiteStatus(const SiteStatus& source);
	SiteStatus& operator=(SiteStatus& source);

	wxBoxSizer *createSite(unsigned int siteNumber);
	wxBitmap *createBitmap(const std::string& label, const wxColor& color,
	  int width, int height);
	wxWindowID getBaseId(unsigned int siteNumber) const {
		return static_cast<wxWindowID>(IdSite + (siteNumber * IdLast));
	}

	void reset();
	void onSize(wxSizeEvent& event);
	void onSize_PassFail(wxSizeEvent& event);
	void OnScroll(wxScrollWinEvent& event);

	void set_StatusOnly_View();
	void set_Binning_View();
	void set_Yield_View();
	void set_PassFail_View();
	void set_SoftBinNumbers_View();
	void set_HardBinNumbers_View();

	void hideAllControls();

	void setBinNumbersStatusBitmap(bool bHard, unsigned int siteNumber);
	void setPassFailStatusBitmap( unsigned int siteNumber);
	void setYieldStatus(unsigned int siteNumber);
	void setBinningStatus(unsigned int siteNumber);
	void DeleteBinBitmaps();
	void setStatusBitmap(unsigned int siteNumber, Datalog::TestStatus status);

	void setStatusBitmap_1(unsigned int siteNumber);
	void changeTestingSites(unsigned int siteNumber, Datalog::TestStatus status);

	void recover_after_PassFail_View();
	SiteStatus::BitmapStatus convertStatus(Datalog::TestStatus status);
	wxColor GetBackColor(BitmapStatus status);
	wxBitmap* GetStatusBitmap(BitmapStatus status);
	void SetBitmap(unsigned int siteNumber, BitmapStatus status);
	std::string StatusToText(BitmapStatus status);

	void onUpdateSites(wxTimerEvent& event);
	void onStartTimer(wxCommandEvent& event);

	void relayout();
	EVXAStatus CalcBinSize();
	EVXAStatus CalcBinSize_1();

	void setReady_Diamond(unsigned int numberOfSites, unsigned int* sites_array);
	void setReady_Unison(unsigned int numberOfSites, unsigned int* sites_array);

	static SiteStatus *m_instance;
	View m_view;
	View m_prevView;
	wxString m_strView;

	std::map<unsigned int,Helper::SiteState>m_siteStatus;
	wxSize m_siteSize;
	wxSize m_colonSize;
	wxSize m_countSize;
	wxSize m_binSize;
	wxSize m_leftParenSize;
	wxSize m_percentSize;
	wxSize m_rightParenSize;
	std::map<unsigned int,wxSizer*>m_siteSizers;
	std::map<unsigned int,wxSizer*>m_line1Sizers;
	std::map<unsigned int,wxSizer*>m_line2Sizers;
	wxBitmap *m_readyBitmap;
	wxBitmap *m_notReadyBitmap;
	wxBitmap *m_testingBitmap;
	wxBitmap *m_unknownBitmap;
	wxBitmap *m_passBitmap;
	wxBitmap *m_failBitmap;
	wxBitmap *m_offBitmap;
	wxBitmap *m_unloadBitmap;
	std::map<unsigned int, wxBitmap*> m_pSiteBinBitmaps;
	std::map<unsigned int, BitmapStatus> m_status;

	std::map<unsigned int, wxStaticBitmap*> m_staticBitmaps;

	std::map<unsigned int, std::vector<wxWindow*> > m_siteTOwidgets;
	bool m_bEOT;

	wxTimer* m_updateSitesTimer;
	bool m_bCleaned;

	enum {
		IdSite = wxID_HIGHEST + 3000,
	};

	typedef enum {
		IdBitmap = 0,
		IdLabel1,
		IdColon1,
		IdCount1,
		IdBin1,
		IdLeftParen1,
		IdPercent1,
		IdRightParen1,
		IdLabel2,
		IdColon2,
		IdCount2,
		IdBin2,
		IdLeftParen2,
		IdPercent2,
		IdRightParen2,
		IdLast
	} SubId;

	typedef enum {
		wLabel1 = 0,
		wColon1,
		wCount1,
		wBin1,
		wLeftParen1,
		wPercent1,
		wRightParen1,
		wLabel2,
		wColon2,
		wCount2,
		wBin2,
		wLeftParen2,
		wPercent2,
		wRightParen2,
		wCount
	} SubWin;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SITE_STATUS_H_
#endif //_CSC_OIC_SITE_STATUS_H_
