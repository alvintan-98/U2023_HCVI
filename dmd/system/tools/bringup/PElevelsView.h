// PElevelsView.h: interface for the CSCPElevelsView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PELEVELSVIEW_H__EB592C65_30F0_4B61_A84B_422C3BE8851E__INCLUDED_)
#define AFX_PELEVELSVIEW_H__EB592C65_30F0_4B61_A84B_422C3BE8851E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

class CSCPElevelsDoc;


class CSCPElevelsView : public CSCInteractView  
{
	DECLARE_DYNAMIC_CLASS(CSCPElevelsView)
	DECLARE_EVENT_TABLE()

public:
	CSCPElevelsView();
	virtual ~CSCPElevelsView();

    enum EDataState
    {
        DATA_INIT,
        DATA_CHANGED,
        DATA_DIFFER,
        DATA_DISABLED
    };
	
	void CreateView();
	
	//event handlers
	void OnCellValueChanged(ngrid::wxGridEvent & event);

	void WriteChnlsGrp(unsigned int uiChnlGrp, unsigned int uiCol);

	void SetCellData(unsigned int uiRow, unsigned int uiCol, unsigned int uiData, EDataState eDataState);

	virtual void DoOnActivate();

    virtual void OnDeactiveView(wxView * activeView);
};


//////////////////////////////////////////////////////////////////////////////////////
//             CSCPElevelsGridTable
//////////////////////////////////////////////////////////////////////////////////////
class CSCPElevelsGridTable : public CSCUintGridTable
{
public:
	CSCPElevelsGridTable(CSCPElevelsDoc *pDoc, const ChanRangeList * pChanRangeList);
	virtual ~ CSCPElevelsGridTable();
	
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

	unsigned int VRangeCol(int iDacCol);

	CSCPElevelsDoc *GetDoc(){return m_pDoc;};

#ifdef __WXMSW__
	void SetDoc(CSCPElevelsDoc *pDoc){m_pDoc = pDoc;};
#endif


	unsigned int RowChnl(int iRow) { return m_arrChnlGrps[iRow][0];};
	

public:
	enum EGridColLabels
	{
		COL_VR_DRIVE, 
		COL_DVH,
		COL_DVL, 
		COL_VTT,

		COL_VR_COMP, 
		COL_CVA, 
		COL_CVB,

		COL_VR_PPMU, 
		COL_CVA_PPMU, 
		COL_CVB_PPMU,

		COL_VR_FV, 
		COL_V_Cl_Hi, 
		COL_V_Cl_Lo, 
		COL_V_FV,

		COL_VR_FI, 
		COL_V_FI,

		COLS
	};

	static wxString gridColLabel[];

	static wxString sm_strVoltageRange[];

private:
	unsigned int (*m_arrChnlGrps)[2];
	unsigned int m_uiCellMaxValue;
	CSCPElevelsDoc *m_pDoc;
};

//-------------------------------------------------------------------------------
//              CSCPeLevelsGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCPeLevelsGridCellRenderer: public ngrid::wxGridCellNumberRenderer
{
  public:
    CSCPeLevelsGridCellRenderer()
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
//              CSCPeLevelsGridCellChoiceEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCPeLevelsGridCellChoiceEditor:public
    ngrid::wxGridCellChoiceEditor
{

  public:
    CSCPeLevelsGridCellChoiceEditor(CSCPElevelsGridTable* pGridTable);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    CSCPElevelsGridTable* m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCPeLevelsGridCellLvlEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCPeLevelsGridCellLvlEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    CSCPeLevelsGridCellLvlEditor(CSCPElevelsGridTable * pGridTable):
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
    CSCPElevelsGridTable * m_pGridTable;

    wxString m_strOldValue;
    unsigned int m_lValueOld;
};



#endif // !defined(AFX_PELEVELSVIEW_H__EB592C65_30F0_4B61_A84B_422C3BE8851E__INCLUDED_)
