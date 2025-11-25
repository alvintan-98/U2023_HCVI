// FormatLogicRamView.h: interface for the CSCFormatLogicRamView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FormatLogicRamVIEW_H__9E16E73A_BD6B_48B7_B10F_8398B981BBE9__INCLUDED_)
#define AFX_FormatLogicRamVIEW_H__9E16E73A_BD6B_48B7_B10F_8398B981BBE9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractView.h"

class CSCFormatLogicRamView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCFormatLogicRamView)

  public:
    CSCFormatLogicRamView();
    virtual ~ CSCFormatLogicRamView();

    void OnCellValueChanged(ngrid::wxGridEvent & event);

  private:
      virtual void CreateView();

      DECLARE_EVENT_TABLE()
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCFormatLogicRamGrid
//////////////////////////////////////////////////////////////////////////////////////


class WXDLLEXPORT CSCFormatLogicRamGrid:public CSCComboGrid
{
  public:

    CSCFormatLogicRamGrid(wxWindow * parent,
                          wxWindowID id,
                          const wxPoint & pos = wxDefaultPosition,
                          const wxSize & size = wxDefaultSize,
                          long style = wxWANTS_CHARS,
                          const wxString & name = wxPanelNameStr);

    virtual void OnTgChannelChange(wxCommandEvent & event);
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCFormatLogicRamGridTable
//////////////////////////////////////////////////////////////////////////////////////
class CSCFormatLogicRamGridTable:public CSCRBitGridTable
{
  public:
    CSCFormatLogicRamGridTable(CSCFormatLogicRamGrid * pGrid);
    virtual ~ CSCFormatLogicRamGridTable();
    virtual wxString GetTypeName(int row, int col)
    {
        return wxGRID_VALUE_CHOICE;
    };

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value);

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

    unsigned int GetDataIndex(const wxString & value, int col);

  protected:
    static wxString m_colLabel[];
    static wxString m_rowLabel[];
    static unsigned int gridColWidths[];

  private:
    CSCFormatLogicRamGrid * m_pGrid;

  public:
    static wxString m_sMnemAll[];
    static wxString m_sMnemLast[];
};

//-------------------------------------------------------------------------------
//              CSCFormatLogicRamGridSetEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCFormatLogicRamGridSetEditor:public
    ngrid::wxGridCellChoiceEditor
{

  public:
    CSCFormatLogicRamGridSetEditor(CSCFormatLogicRamGridTable * pGridTable);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);
    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    CSCFormatLogicRamGridTable *
        m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCFormatLogicRamGridSetRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCFormatLogicRamGridSetRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCFormatLogicRamGridSetRenderer(CSCFormatLogicRamGridTable * pGridTable):
    wxGridCellNumberRenderer(),
    m_pGridTable(pGridTable)
    {
    };

  protected:
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif

  protected:
    CSCFormatLogicRamGridTable * m_pGridTable;
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCFormatLogicRam
//////////////////////////////////////////////////////////////////////////////////////

#include "Memory.h"

class
    CSCFormatLogicRam:
    public
    CSCMemory
{

  public:
    CSCFormatLogicRam(CSCInstDpin96 * pInstDpin96, int iSectInd);
    virtual ~
    CSCFormatLogicRam();

    void
    InitMemGrid(wxGrid * pMemGrid);

    unsigned int
    GetRegValue(int iRegInd, unsigned int uiOffset =
                0U, unsigned char ucVpin = 0);
    void
    SetRegValue(unsigned int uiWrData, int iRegInd, unsigned int uiOffset =
                0U, unsigned char ucVpin = 0);

    void
    WriteData(int iRow, int iCol, wxString strData);

    void
    HwToTable();
    void
    TableToHw();

  protected:
    unsigned int
    GetDataIndex(const wxString & value, int col);
    wxString
    GetDataString(unsigned int uiData, int col);

  private:
    static unsigned int
        m_uiOffsets[][2];
    CSCFormatLogicRamGridTable *
        m_pGridTable;

    unsigned int
        m_uiChnl;
};

#endif // !defined(AFX_FormatLogicRamVIEW_H__9E16E73A_BD6B_48B7_B10F_8398B981BBE9__INCLUDED_)
