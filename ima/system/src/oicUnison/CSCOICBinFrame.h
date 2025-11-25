#ifndef _CSC_OIC_BIN_FRAME_H_

#include <map>
#include <wx/wx.h>
#include "CSCOICBinBarGraph.h"
#include "CSCOICHelper.h"

namespace CSC {
namespace OIC {

class Control;

class BinFrame : public wxFrame
{
public:
	typedef enum {
		HardBins,
		SoftBins,
	} Type;

	BinFrame(wxWindow *parent, wxWindowID id, Type type,
	  const wxPoint& pos = wxDefaultPosition, const wxSize& size =
	  wxDefaultSize, signed int style = wxDEFAULT_FRAME_STYLE,
	  const wxString& name = "OICBinFrame");
	virtual ~BinFrame() {}

	Type getType() const { return m_type; }

	void initialize(const std::vector< std::map<unsigned int,Helper::SiteState> >& thSiteStatus);

	void update();
	void setEnabled(const std::vector<unsigned int>& siteNumbers, Helper::SiteState enable);

private:
	BinFrame(const BinFrame& source);
	BinFrame& operator=(BinFrame& source);

	void onClose(wxCloseEvent& event);
	void onSize(wxSizeEvent& event);
	void onSites(wxCommandEvent& event);

	void SetSite(unsigned int siteNumber);
	void EnableSite(unsigned int siteNumber);
	Helper::SiteState GetSiteState(unsigned int siteNumber);
	int GetTextWidth(wxString value);

	Type m_type;
	BinBarGraph *m_barGraph;
	unsigned int m_currentSiteNumber;
	std::vector< std::map<unsigned int,Helper::SiteState> > m_thSiteStatus;

	enum {
		IdBinFrame = wxID_HIGHEST + 8000,
		IdBinFrameAllSites,
		IdBinFrameAllTesthead_0,
		IdBinFrameAllTesthead_Last = IdBinFrameAllTesthead_0 + 2,
		ID_SITE_TOOLBAR,
		ID_SITES
	};

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_BIN_FRAME_H_
#endif //_CSC_OIC_BIN_FRAME_H_
