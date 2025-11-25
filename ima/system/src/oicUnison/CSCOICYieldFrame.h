#ifndef _CSC_OIC_YIELD_FRAME_H_

#include <map>
#include <wx/wx.h>
#include "CSCOICHelper.h"
#include "Sort.h"
#include <wx/notebook.h>

namespace CSC {
namespace OIC {

class Control;
class YieldFrame : public wxFrame, CSort
{
	enum{
		siteLabel,
		percentBar,
		passCount,
		passPerc,
		failCount,
		failPerc,
		totalCount,
		COUNT
	};
	typedef std::vector< std::vector<wxWindow*> >  TabControls;
	std::vector<TabControls> m_tabsControls;
	std::vector<TabControls> m_brackets;

public:
	YieldFrame(wxWindow *parent, wxWindowID id, const wxPoint& pos =
	  wxDefaultPosition, const wxSize& size = wxDefaultSize,
	  signed int style = wxDEFAULT_FRAME_STYLE, const wxString& name =
	  "OICYieldFrame");
	virtual ~YieldFrame() { ClearOldData();}

	void initialize(const std::vector< std::map<unsigned int,Helper::SiteState> >& thSiteStatus);//const std::map<unsigned int,bool>& siteStatus);
	void update();


	void updateOne();
	void updateNotebookPage_(int selPage);
	void setEnabled(const std::vector<unsigned int>& siteNumbers, Helper::SiteState state);

private:
	YieldFrame(const YieldFrame& source);
	YieldFrame& operator=(YieldFrame& source);

	void enableSite(unsigned int siteNumber, bool enable);
	void updateSite(int iTab, unsigned int siteNumber, bool bEnable);
	void updateSite_One(int row, unsigned int siteNumber, bool bEnable);

	void enableSite(int iTab, unsigned int row, bool enable);
	void enableRow(unsigned int uiTab, int row, bool enable);
	void onClose(wxCloseEvent& event);
	void onButtonClick(wxCommandEvent& event);
	void onPageChanged(wxNotebookEvent& event);


//uiTab - number of tab(panel) in the notebook
	unsigned int GetSiteThd( unsigned int siteNumber )
	{
		int tb_count = m_thSiteStatus.size();
		for(int i = 0; i< tb_count; ++i) {
			if( m_thSiteStatus[i].find(siteNumber) != m_thSiteStatus[i].end())
				return i;
		}
		return tb_count+1;//??
	}

	//wxWindowID getBaseId(unsigned int uiTab, unsigned int siteNumber) const;
	wxWindowID setBaseId(unsigned int uiTab, unsigned int siteNumber) const;
    

	unsigned int GetRowOfSite(unsigned int uiTab, unsigned int siteNumber) const;

//uiTh - number of testhead, form 0 to ...
	//wxWindowID getTabBaseId(unsigned int uiTh, unsigned int siteNumber) const ;
	wxWindowID setTabBaseId(unsigned int uiTh, unsigned int siteNumber) const ;

	int GetTestheadCount() const
	{
		return m_thSiteStatus.size();
	}

	int GetSiteCountInTesthead(unsigned int uiTh) const
	{
		return m_thSiteStatus[uiTh].size();
	}

	int GetAllSiteCount() const;


	void initializeOne();
	void addAllTabControls(wxWindow *page );
	void AddControls(wxScrolledWindow *scrollWin, wxFlexGridSizer *gridSizer,wxString siteLabel, wxWindowID baseId, bool bCalcWidth,
					  unsigned int &stWidth, unsigned int &pfWidth, unsigned int& totalWidth, TabControls* tabControls, TabControls* brakets);


	int MenuColToTableCol(int iCol);
	void UpdateFlexGrid();
	void UpdateFlexGrid_NB_Page(int iTabNum);
	void ChangeColWidth(int iTabNum,int col, int width);
	void ClearOldData();
	void InitSort();

	std::vector< std::map<unsigned int,Helper::SiteState> >m_thSiteStatus;

	std::vector<wxPanel*> m_vTabPage;
	wxScrolledWindow *m_scrollWinAll;
	wxNotebook *m_notebook;
	bool* m_pbPageUpdated;

	std::vector<wxButton*> m_vpYieldBtn;
	std::vector<wxButton*> m_vpPassBtn;
	std::vector<wxButton*> m_vpFailBtn;
	std::vector<wxButton*> m_vpTotalBtn;
	int m_wNotChng;
	std::vector<wxBoxSizer*> m_vHeaderSizer;

	enum {
		IdYield = wxID_HIGHEST + 1000,
		IdYieldNotebook,
		IdYieldAll,
		IdYieldTh,
		IdYieldThLast = IdYieldTh+2,
	};

	enum {
		IdFirst = 0,
		IdNumber = IdFirst,
		IdColon,
		IdBar,
		IdPassCount,
		IdPassLeft,
		IdPassPercent,
		IdPassRight,
		IdFailLeft,
		IdFailCount,
		IdFailPercent,
		IdFailRight,
		IdTotalCount,
		IdLast
	};

	enum{
		BUTT_COUNT = 5,
		TAB_COUNT = 4,
		ID_SITE_BUTTON = wxID_HIGHEST + 2000,
		ID_YIELD_BUTTON = ID_SITE_BUTTON +TAB_COUNT,
		ID_PASS_BUTTON = ID_YIELD_BUTTON +TAB_COUNT ,
		ID_FAIL_BUTTON = ID_PASS_BUTTON +TAB_COUNT,
		ID_TOTAL_BUTTON = ID_FAIL_BUTTON +TAB_COUNT,
		ID_TOTAL_BUTTON4 = ID_TOTAL_BUTTON+TAB_COUNT-1,
		};
		enum{
			col_first,
			col_site = col_first,
			col_percent1,
			col_passCount,
			col_passPerc,
			col_failCount,
			col_failPerc,
			col_totalCount,
			cols_count
		} Columns;


	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_YIELD_FRAME_H_
#endif //_CSC_OIC_YIELD_FRAME_H_
