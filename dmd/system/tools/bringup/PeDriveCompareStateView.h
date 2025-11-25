// PeDriveCompareStateView.h: interface for the CSCPeDriveCompareStateView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PEDRIVECOMPARESTATEVIEW_H__15064558_FD7A_4ECD_A0E7_0F40B8F2AE2B__INCLUDED_)
#define AFX_PEDRIVECOMPARESTATEVIEW_H__15064558_FD7A_4ECD_A0E7_0F40B8F2AE2B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

class CSCPeDriveCompareStateDoc;

//////////////////////////////////////////////////////////////////////////////////////
//             CSCPeDriveCompareStateView
//////////////////////////////////////////////////////////////////////////////////////

class CSCPeDriveCompareStateView : public CSCInteractView  
{
	DECLARE_DYNAMIC_CLASS(CSCPeDriveCompareStateView)
	DECLARE_EVENT_TABLE()

public:
	CSCPeDriveCompareStateView();
	virtual ~CSCPeDriveCompareStateView();

    enum EDataState
    {
        DATA_INIT,
        DATA_CHANGED,
        DATA_DIFFER,
        DATA_DISABLED
    };

	void CreateView();

	void OnCellValueChanged(ngrid::wxGridEvent & event);

	void WriteChnlsGrp(unsigned int uiChnlGrp, unsigned int uiCol);

	void SetCellData(unsigned int uiRow, unsigned int uiCol, unsigned int uiData, EDataState eDataState);

	static const int sm_iBuses[];

};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCPeDrvCmpStGridTable
//////////////////////////////////////////////////////////////////////////////////////

class CSCPeDrvCmpStGridTable : public CSCUintGridTable
{
public:
	CSCPeDrvCmpStGridTable(CSCPeDriveCompareStateDoc *pDoc, const ChanRangeList * pChanRangeList);
	virtual ~ CSCPeDrvCmpStGridTable();
	
    virtual wxString
    GetValue(int row, int col);
    
	virtual void
    SetValue(int row, int col, const wxString & value);

    virtual wxString
    GetTypeName(int row, int col);

    virtual bool
    CanGetValueAs(int row, int col, const wxString & typeName);
    

	virtual wxString GetRowLabelValue(int row);
	virtual wxString GetColLabelValue(int col);
	
	unsigned int GetCellMaxValue()
    {
        return m_uiCellMaxValue;
    };
	
    bool CompareCellMax(unsigned int uiUserData)
    {
        return uiUserData <= m_uiCellMaxValue;
    };


	CSCPeDriveCompareStateDoc* GetDoc(){return m_pDoc;};

	unsigned int RowChnl(int iRow) { return m_arrChnlGrps[iRow][0];};
	

public:
	enum EGridColLabels
	{
		COL_DRIVE_STATE, 
		COL_D_FFEA,
		COL_D_CFEA,
		COL_D_FD,
		COL_D_CD,

		COL_HI_Z_STATE, 
		COL_EN_FFEA,
		COL_EN_CFEA,
		COL_EN_FD,
		COL_EN_CD,

		COL_COMP_B_STATE, 
		COL_CB_FFEA,
		COL_CB_CD,
		COL_CB_FD,

		COL_COMP_A_STATE, 
		COL_CA_FFEA,
		COL_CA_CD,
		COL_CA_FD,

		COLS,
		DELAY_COLS = 14
	};

	enum EStates
	{
		STATE_DIRECT,
		STATE_DELAYED,
		STATE_FORCE_1,
		STATE_FORCE_0,
		STATE_UNKNOWN,
		STATES,
	};

	static wxString sm_gridColLabel[];

	static wxString sm_strStates[];

private:
	unsigned int (*m_arrChnlGrps)[2];
	unsigned int m_uiCellMaxValue;
	CSCPeDriveCompareStateDoc *m_pDoc;
};

//-------------------------------------------------------------------------------
//              CSCPeDrvCmpStGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCPeDrvCmpStGridCellRenderer: public ngrid::wxGridCellNumberRenderer
{
  public:
    CSCPeDrvCmpStGridCellRenderer()
    {
    };

  protected:
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif

};

//-------------------------------------------------------------------------------
//              CSCPeDrvCmpStGridCellChoiceEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCPeDrvCmpStGridCellChoiceEditor:public
    ngrid::wxGridCellChoiceEditor
{

  public:
    CSCPeDrvCmpStGridCellChoiceEditor(CSCPeDrvCmpStGridTable* pGridTable);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    CSCPeDrvCmpStGridTable* m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCPeDrvCmpStGridSwitchCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCPeDrvCmpStGridSwitchCellEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    CSCPeDrvCmpStGridSwitchCellEditor(CSCPeDrvCmpStGridTable * pGridTable):
    ngrid::wxGridCellNumberEditor(-1, -1), m_pGridTable(pGridTable) {};

    virtual void
    Create(wxWindow * parent, wxWindowID id, wxEvtHandler * evtHandler);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);

	virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    // string representation of m_valueOld
    virtual wxString GetString()const;

  protected:
    CSCPeDrvCmpStGridTable * m_pGridTable;

    wxString m_strOldValue;
    unsigned int m_lValueOld;
};


#endif // !defined(AFX_PeDrvCmpStVIEW_H__15064558_FD7A_4ECD_A0E7_0F40B8F2AE2B__INCLUDED_)
