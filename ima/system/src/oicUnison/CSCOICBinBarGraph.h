#ifndef _CSC_OIC_BIN_BAR_GRAPH_H_

#include <map>
#include <vector>
#include <wx/wx.h>
#include "Sort.h"
#include "evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>

struct ProgramControlBinInfoStruct;

namespace CSC {
namespace OIC {

class BinBarGraph : public  wxScrolledWindow, public CSort
{
public:

	typedef enum {
		HardBins,
		SoftBins,
	} Type;

	struct RowInfo {
		int binNumber;
		int binIndex;
	};

public:
	BinBarGraph(wxWindow *parent, wxWindowID id,
	  Type type,
	  const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,
	  signed int style = wxVSCROLL, const wxString& name = "OICBinBarGraph");
	virtual ~BinBarGraph() {}

	void showSite(unsigned int siteNumber);
	void update();

	EVXAStatus GetStatus(){return m_status;}

private:
	BinBarGraph(const BinBarGraph& source);
	BinBarGraph& operator=(BinBarGraph& source);

	void updateBin(const RowInfo &rowInfo, int binRow);
	wxWindowID getBaseId(unsigned int binNumber) const;

	int MenuColToTableCol(int iCol);
	void CreateControls(ProgramControlBinInfoStruct *binPtr);

    void UpdateFlexGrid();
	int GetTextWidth(wxString value);
	void ChangeColWidth(int col, int width);

	void onButtonClick(wxCommandEvent& event);

	unsigned int m_siteNumber;
	std::vector<RowInfo> m_rowInfo;

	std::vector<wxButton*> m_vpBtn;
	std::vector< std::vector<wxWindow*> > m_Controls;
	std::vector< std::vector<wxWindow*> > m_brackets;
	wxBoxSizer *m_HeaderSizer;
	int m_wNotChng;
	int m_wColon;
	Type m_type;
	EVXAStatus m_status;

	ProgramControlBinInfoStruct *m_binDmdHwPtr;
	ProgramControlBinInfoStruct *m_binDmdSwPtr;

	enum {
		IdBarGraph = wxID_HIGHEST + 9000,
	};

	enum{
		BUTT_COUNT = 4,
		ID_NUMBER_BUTTON = wxID_HIGHEST + 2000,
		ID_NAME_BUTTON,
		ID_YIELD_BUTTON,
		ID_COUNT_BUTTON
	};

	enum {
		IdBar = 0,
		IdCount,
		IdPercent,
		IdLast
	};

	typedef enum{
		col_first,
		col_number = col_first,
		col_name,
		col_percent1,
		col_count,
		col_countPerc,
		cols_count
	} Columns;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_BIN_BAR_GRAPH_H_
#endif //_CSC_OIC_BIN_BAR_GRAPH_H_
