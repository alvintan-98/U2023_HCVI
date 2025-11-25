#pragma once

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */

#include <wx/string.h>
#include <wx/dynarray.h>
#include <wx/hashmap.h>
#include <wx/arrstr.h>
#include <wx/timer.h>
#include <wx/dialog.h>

#include "SmcTesterConfig.h"
#include "cosmlib/xml/XmlParser.h"

class wxButton;
class wxStaticText;

//---------------------------------------------------------------------------------
//		SmcLoadboard
//---------------------------------------------------------------------------------
using namespace LTXC;
using namespace Cosmos;

//class LTXC::Cosmos::XmlParser::TagSection;

class SmcLoadboard
{
	friend class SmcLoadBoardsConfig;

public:

	enum ESmcLdType
	{
		SMC_LB_OPTIONAL,
		SMC_LB_REMOVED,
		SMC_LB_REQUIRED
	};

	SmcLoadboard(const char* name);

    ~SmcLoadboard();

	ESmcLdType smcLdType(){return m_eSmcLdType;};

	void resetBucketTasks();

	void createCageGropus(int iSmltLb);

	static const char* m_szLbOptional;

	static const char* m_szLbRemoved;

private:
	wxString m_Name;
	wxString m_PartNo;
	wxString m_SerialNo;
    wxString m_TesterType;
    int m_iDisplayOrder;
    int m_iExecSeq;
    wxString m_Description;

	bool m_bSelected;

	ESmcLdType m_eSmcLdType;

	wxArrayInt m_arrCages;
	ArraySelectedBucketTasks m_arrSelectedBucketTasks;


private:
	SmcLoadboard(const SmcLoadboard& src);
	SmcLoadboard& operator=(const SmcLoadboard& src);
};



// key is Loadbord name, value is pointer to SmcLoadboard 
WX_DECLARE_STRING_HASH_MAP( SmcLoadboard*, SmcMapLoadBoard);

//---------------------------------------------------------------------------------
//		SmcLoadboardsConfig
//---------------------------------------------------------------------------------

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */
class SmcLoadBoardsConfig 
{
public:
	static SmcLoadBoardsConfig& getInstance();

	bool testerLoadboards();

	void loadboardsDispLst(wxArrayString& arrLoadboards);

	void loadboardSelect(const wxString& name, bool bSelect);

	bool isLoadboardSelected(const wxString& name);

#ifdef UNUSED_SMC_CODE
	void getSelectedLoadboards(wxArrayString& arrLoadboards);
#endif // UNUSED_SMC_CODE

    bool isLoadboardExist(const wxString& name);

#ifdef UNUSED_SMC_CODE
    void dumpLoadboards();
#endif // UNUSED_SMC_CODE

	const char* taskLoadboards(int iTaskInd);

	const char* taskPrefLoadboard(int iTaskInd);

	void resetLoadboardTasks();

	void loadboardCages(int iTaskInd, const char* pchHwType);

	void createLbCageGropus(int iSmltLb);

	void addLoadboardTask(int iTaskInd, const char* pchHwType);

#ifdef UNUSED_SMC_CODE
	void dumpTasks();
#endif // UNUSED_SMC_CODE

	int getExecLoadboards(wxArrayInt& arrLoadboardInds);

	const char* loadboardName(int iLb){return m_arrLoadboards[iLb];};

	SmcLoadboard::ESmcLdType smcLoadboardType(int iLb){return m_mapLoadboard[m_arrLoadboards[iLb]]->smcLdType();};

	const ArraySelectedBucketTasks& selectedBucketTasks(int iLb) {return m_mapLoadboard[m_arrLoadboards[iLb]]->m_arrSelectedBucketTasks;};

	void rmSelectedBucketTasks(int iLb, int iStartingAt);

	wxArrayInt* lbOptTasks();

	void lbOptMandTaskCages(int iTaskInd, const char* pchHwType);

	void sortLbOptCages();

	void addLbOptMandTask(int iTaskInd, const char* pchHwType);

	int checkLbHandler(wxArrayInt& arrMissCages);

	bool IsTesterCompatible(const char* strTesterTypes);

private:
	SmcMapLoadBoard m_mapLoadboard;

	wxArrayString m_arrLoadboards;
	wxArrayString m_arrLbAlphabetSorted;

	int m_currLoadboard;

    std::vector<SmcLoadboard*> m_ExecSeqArr;
    std::vector<SmcLoadboard*> m_DispOrderArr;
    std::vector<SmcLoadboard*> m_OtherLbs;

    void SortOrderArr(int iField, wxArrayString& arrLbs);
    bool m_bNextLoadboard;

private:
	// Constructor
	SmcLoadBoardsConfig();

	// Destructor
	~SmcLoadBoardsConfig();

	SmcLoadBoardsConfig(const SmcLoadBoardsConfig& src);
	SmcLoadBoardsConfig& operator=(const SmcLoadBoardsConfig& src);

    // 0 - Loadboard Name
    // 1 - Description
    // 2 - Part Number
    // 3 - Tester Type
    // 4 - Display Order  (int)
    // 5 - Execution Sequence  (int)
    int m_arrColOrder[6];

    bool LoadLoadboardDatabaseXml();
    XmlParser::TagSection* findSection(XmlParser::TagSection *secTag, const char* secName);
    bool GetRows(XmlParser::TagSection *secTag);
    bool parseRow(XmlParser::TagSection *secTag, bool bDefineColOrder);
    bool defineColOrder(XmlParser::TagSection *secTag, int iOrder);
    bool processCellData(XmlParser::TagSection *secTag, SmcLoadboard* pLoadboard, int iOrder, wxString& strLbName);
#ifdef UNUSED_SMC_CODE
    void DumpLoadboardsFromXML() const;
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void dumpLoadbordsStringArray(wxArrayString& arrLoadboards, const char* pHeader) const;
#endif // UNUSED_SMC_CODE

    enum SmcEnLbProp
    {
        SMC_LB_PART_NM,
        SMC_LB_DISP_ORDER,
        SMC_LB_EXEC_SEQ,
    };
    bool CheckExists(wxString strLbName, wxString strProperty, int iOrder, SmcEnLbProp col);
};

//---------------------------------------------------------------
//       SmcChkLbTimer
//---------------------------------------------------------------

class SmcLoadboardChangeDlg;

class SmcChkLbTimer : public wxTimer
{
  public:
	  SmcChkLbTimer (SmcLoadboardChangeDlg* pdlg) : m_pLoadboardChangeDlg(pdlg){};

	  void Notify();

private:
	SmcLoadboardChangeDlg* m_pLoadboardChangeDlg;

};


//---------------------------------------------------------------
//       SmcLoadboardChangeDlg
//---------------------------------------------------------------

class SmcLoadboardChangeDlg:public wxDialog {
public:
	SmcLoadboardChangeDlg(wxWindow * pParent, int iLbInd, const char* szLoadboard, int iCageGrp, const wxArrayInt& arrCages, const std::vector<BucketLoadboard> &arrBucketLoadboard);

	virtual ~ SmcLoadboardChangeDlg();

	bool getLbChangedStatus(){return m_bChanged;};

//event handlers
	void OnLbChangeDone(wxCommandEvent & event);
	void OnLbChangeCancel(wxCommandEvent & event);

private:
	void makeTexts(const wxArrayInt& arrCages, const std::vector<BucketLoadboard> &arrBucketLoadboard);
	void createDlg();

private:
	wxString m_strLoadboard;

	bool m_bRemoved;

	int m_iLbInd;
	int m_iCageGrp;

	wxButton *m_btnDone; 

	wxStaticText *m_stWrongTesthead;
	wxStaticText *m_stWrongLoadboard;
	wxStaticText *m_stCages;

	wxString m_strWrongTesthead;
	wxString m_strWrongLoadboard;
	wxString m_strCages;

	bool m_bChanged;

	SmcChkLbTimer m_chkLbTimer;

	DECLARE_EVENT_TABLE()
};

