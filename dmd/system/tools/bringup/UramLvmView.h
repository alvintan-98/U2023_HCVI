// UramLvmView.h: interface for the CSCUramLvmView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_URAMLVMVIEW_H__9508A825_A501_4CFC_8454_E00AFDE26936__INCLUDED_)
#define AFX_URAMLVMVIEW_H__9508A825_A501_4CFC_8454_E00AFDE26936__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractView.h"

#define GRID_COLUMNS 40

class CSCUramLvmView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCUramLvmView)

  public:
    CSCUramLvmView();
    virtual ~ CSCUramLvmView();
    void CreateView();
    void AddrRadixChange(wxString strAddrRadix);

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);
    static wxColour m_BackClr;
    static wxColour m_DisBackClr;
    static wxColour m_clrDisable;

  private:
      DECLARE_EVENT_TABLE()

};

////////////////////////////////////////////////////////////////////////////////////////////
//          CSCUramLvmGrid
////////////////////////////////////////////////////////////////////////////////////////////

class WXDLLEXPORT CSCUramLvmGrid:public CSCGrid
{

  public:

    CSCUramLvmGrid(wxWindow * parent,
                   wxWindowID id,
                   const wxPoint & pos = wxDefaultPosition,
                   const wxSize & size = wxDefaultSize,
                   long style = wxWANTS_CHARS,
                   const wxString & name = wxPanelNameStr);


    virtual int  GetColLabelTextOrientation(int col = -1);

  private:


	int GetStartColumn(int dragRowOrCol);
};


////////////////////////////////////////////////////////////////////////////////
//      CSCUramLvmGridTable
//

class CSCUramLvmGridTable:public CSCRBitLLGridTable
{
  public:
    enum Columns
    {
        OPC,                    //PG_URAM0
        TS, FS, SS, RPT, LD_DAT, STOP,  //PG_URAM6 , PG_URAM7
        STOP_FAIL, STOP_MAT, PF_EN, BRA_NO_PF, BRA_PF, SCOP, STV, IGNF, LVM_EN, FC_A_EN, FC_A_RST, FC_B_EN, FC_B_RST,   //PG_URAM8
        PG_URAM9,               //PG_URAM9
        PG_URAM10,              //PG_URAM10
        LVM_CNTR_EN, DBM_EN, ECR_EN,    //PG_URAM11
        MAT, LD_OPC, EM_CFG_SEL, REF_LD_EN, REF_CNT_EN, //PG_URAM12
        RST_LC0, RST_LC1, RST_LC2, RST_LC3, RST_MAT, EMU_MEM_SEL, MD_MDF_SEL, MD_SET_EN, MD_SET_SEL, CYC_CNT_EN, //PG_URAM13
		PER_PIN_FAIL_CNT = FC_A_EN,
		REPEAT_LOOP_CNT = RST_LC0 - 3
    };

    enum EditType
    {
        combo, hex, dec, check, ll_hex
    };

  public:
      CSCUramLvmGridTable(CSCUramLvmGrid * pGrid, int iFrom, int iTo,
                          CSCBuCommon::EDataRadix eAddrRadix,
                          unsigned int *pColWidths);

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value);

    virtual wxString GetTypeName(int row, int col);
    virtual bool CanGetValueAs(int row, int col, const wxString & typeName);
    virtual bool CanSetValueAs(int row, int col, const wxString & typeName);

    virtual bool GetValueAsBool(int row, int col);
    virtual void SetValueAsBool(int row, int col, bool value);

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

    EditType GetType(Columns col, wxString * &pChoices);

//  void ReleaseM();

  public:
    static wxString m_sOPCs[];
    static wxString m_sLD_OPCs[];
    static wxString m_sEMU_MEM_SELs[];
    static wxString m_sMD_MDF_SELs[];

  private:
      wxString GetChoiceString(int iValue, const wxString & choices);
    unsigned int GetChoiceUint(const wxString & value,
                               const wxString & choices);

  public:
    static wxString gridColLabel[];
    static wxString gridColTopLabel[];


  private:
    int m_iFrom;
    int m_iTo;

    CSCUramLvmGrid *m_pGrid;

    wxString m_sOPC_Choices;
    wxString m_sLD_OPC_Choices;
    wxString m_sEMU_MEM_SEL_Choices;
    wxString m_sMD_MDF_SEL_Choices;
};

//-------------------------------------------------------------------------------
//              CSCUramLvmGridCellEditor
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCUramLvmGridCellEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCUramLvmGridCellEditor(CSCBitGridTable * pGridTable, int min = -1, int max = -1):
    ngrid::wxGridCellNumberEditor(min, max), m_pGridTable(pGridTable) {
    };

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
    CSCBitGridTable * m_pGridTable;
    wxString
        m_strOldValue;
    ULLONG
        m_ullValueOld;
    unsigned int
        m_lValueOld;
};

#endif // !defined(AFX_URAMLVMVIEW_H__9508A825_A501_4CFC_8454_E00AFDE26936__INCLUDED_)
