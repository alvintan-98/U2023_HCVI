// InteractView.cpp: implementation of the CSCInteractView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/spinctrl.h"
#include "wx/textctrl.h"
#include "wx/valtext.h"
#include <wx/combobox.h>


#include "GridTables.h"


using namespace std;
using namespace ngrid;

#ifdef __WXDEBUG__
#include <fstream>
#include <iostream>
using
    std::ofstream;
using
    std::cout;

//ofstream debug("view.txt");
#include <wx/log.h>
#endif

#include <wx/msgdlg.h>          //wxMessageBox

int
GridMessageBox(wxGrid * pGrid, const wxString & message,
               const wxString & caption, int style, wxWindow * parent, int x,
               int y)
{
    wxWindow *pGridWin = pGrid->GetGridWindow();

    if (pGrid->GetCapture() == pGridWin) {
        pGridWin->ReleaseMouse();
    }
    return::wxMessageBox(message, caption, style,
                         (wxWindow *)/* wxGetApp().GetFrame()*/pGridWin);
}

//===============================================================================
//      CSCBitGridTableBase          
//===============================================================================

#ifdef UNUSED_WX_CODE
CSCBitGridTableBase::CSCBitGridTableBase(unsigned int uiRows, unsigned int uiCols,
                                 unsigned int *pColWidths):
m_uiRows(uiRows),
m_uiCols(uiCols)                //, m_puiColWidths(pColWidths)
{
    m_puiColWidths = new unsigned int[uiCols];
    m_puiBefColBits = new unsigned int[uiCols];

    unsigned int uiRowBitWidth = 0;
    unsigned int uiColWidth;
    unsigned int uiPrevSum = 0;

    for (unsigned int i = 0; i < uiCols; ++i) {
        uiColWidth = pColWidths[i];
        m_puiColWidths[i] = uiColWidth;
        uiRowBitWidth += uiColWidth;

        m_puiBefColBits[i] = uiPrevSum;
        uiPrevSum = uiRowBitWidth;
    }
    m_uiRowBitWidth = uiRowBitWidth;

    /*
     * unsigned int uiRowIntWidth = uiRowBitWidth / 32 + !!(uiRowBitWidth % 32);    
     * m_grdata = new unsigned int [m_uiRows * uiRowIntWidth];
     */
    unsigned int uiGridBits = uiRowBitWidth * m_uiRows;
    unsigned int uiGridInt = uiGridBits / 32 + !!(uiGridBits % 32);
    m_grdata = new unsigned int[uiGridInt];

    InitAttrSett();
}
#endif // UNUSED_WX_CODE

CSCBitGridTableBase::~CSCBitGridTableBase()
{
    delete[]m_puiColWidths;
    delete[]m_puiBefColBits;
    delete[]m_grdata;

    delete[]m_puiColIndices;
}

int
CSCBitGridTableBase::GetNumberRows()
{
    return m_uiRows;
}

int
CSCBitGridTableBase::GetNumberCols()
{
    return m_uiCols;
}

bool
CSCBitGridTableBase::IsEmptyCell(int row, int col)
{
    wxASSERT_MSG((row < GetNumberRows()) && (col < GetNumberCols()),
                 _T("invalid row or column index in CSCGridStringTable"));

    return false;
}


wxString
CSCBitGridTableBase::GetValue(int row, int col)
{
    wxASSERT_MSG((row < GetNumberRows()) && (col < GetNumberCols()),
                 _T("invalid row or column index in CSCGridStringTable"));

    return "";                  //CSCBuCommon::Uint2Str(*(m_grdata + row * m_uiCols + col), m_eDataRadix);
}

void
CSCBitGridTableBase::SetValue(int row, int col, const wxString & value)
{
// CSCBuCommon::Str2Uint((unsigned int &)(*(m_grdata + row * m_uiCols + col)), value.c_str());
    assert(false);
}

wxString
CSCBitGridTableBase::GetTypeName(int WXUNUSED(row), int WXUNUSED(col))
{
    return wxGRID_VALUE_LONG;
}

bool
CSCBitGridTableBase::CanGetValueAs(int WXUNUSED(row), int WXUNUSED(col),
                               const wxString & typeName)
{
    return typeName == wxGRID_VALUE_LONG;
}

bool
CSCBitGridTableBase::CanSetValueAs(int row, int col, const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}

signed int
CSCBitGridTableBase::GetValueAsLong(int row, int col)
{
    unsigned int uiBefColBits = m_puiBefColBits[col];

    unsigned int uiBits = row * m_uiRowBitWidth + uiBefColBits;
    unsigned int iInts = uiBits / 32;

    unsigned int iIntOffset = uiBits % 32;

    unsigned int *pAddrData = m_grdata + iInts;

    unsigned int uiColWidth = m_puiColWidths[col];

    unsigned int i;

    if (iIntOffset + uiColWidth <= 32) {
        unsigned int uiOne = 0x80000000;
        unsigned int num = uiOne;

        for (i = 0; i < uiColWidth - 1; ++i) {
            uiOne >>= 1;
            num |= uiOne;
        }

        num = num >> iIntOffset;

        return (*pAddrData & num) >> (32 - iIntOffset - uiColWidth);
    } else {
        unsigned int uiFirstP = 32 - iIntOffset;
        unsigned int uiSecP = uiColWidth - uiFirstP;
        unsigned int uiValue = 0;

        unsigned int uiOne = 0x80000000;
        unsigned int num = uiOne;

        for (i = 0; i < uiSecP - 1; ++i) {
            uiOne >>= 1;
            num |= uiOne;
        }

        uiValue = (*(pAddrData + 1) & num);
        uiValue = uiValue >> (32 - uiSecP);

        num = 0x1;
        for (i = 0; i < uiFirstP - 1; ++i)
            num |= num << 1;

        uiValue |= (*pAddrData & num) << uiSecP;
        return uiValue;
    }

}

void
CSCBitGridTableBase::SetValueAsLong(int row, int col, signed int value1)
{
    unsigned int uiBefColBits = m_puiBefColBits[col];

    unsigned int uiBits = row * m_uiRowBitWidth + uiBefColBits;
    unsigned int iInts = uiBits / 32;

    unsigned int iIntOffset = uiBits % 32;

    unsigned int *pAddrData = m_grdata + iInts;

    unsigned int uiColWidth = m_puiColWidths[col];
    unsigned int value = value1;

    unsigned int i;

    if (iIntOffset + uiColWidth <= 32) {
        unsigned int uiOne = 0x80000000;
        unsigned int num = uiOne;

        for (i = 0; i < uiColWidth - 1; ++i) {
            uiOne >>= 1;
            num |= uiOne;
        }

        num = num >> iIntOffset;
        num = ~num;

        *pAddrData =
            *pAddrData & num | value << (32 - iIntOffset - uiColWidth);

    } else {
        unsigned int uiFirstP = 32 - iIntOffset;
        unsigned int uiSecP = uiColWidth - uiFirstP;

        unsigned int uiOne = 0x80000000;
        unsigned int num = uiOne;

        for (i = 0; i < uiSecP - 1; ++i) {
            uiOne >>= 1;
            num |= uiOne;
        }

        num = ~num;
        *(pAddrData + 1) = (*(pAddrData + 1) & num) | value << (32 - uiSecP);

        num = 0x1;
        for (i = 0; i < uiFirstP - 1; ++i)
            num |= num << 1;

        num = ~num;

        *pAddrData = (*pAddrData & num) | value >> uiSecP;

    }
}

bool
CSCBitGridTableBase::CanHaveAttributes()
{
    if (!GetAttrProvider()) {
        if (m_puiColIndices == 0)
            SetAttrProvider(new wxGridCellAttrProvider());
        else if (m_bBitTable)
            SetAttrProvider(new CSCGridCellAttrProviderT(this));
        else
            SetAttrProvider(new CSCGridCellAttrProvider(this));
    }

    return TRUE;
}

void
CSCBitGridTableBase::SetAttrCols(unsigned int *pColIndices, int size,
                             bool bBitTable)
{
    //assert(pColIndices !=0 );
     /**/ wxGrid * pGrid = GetView();
    assert(pGrid != 0);

    if (bBitTable)
        ((CSCGrid *) pGrid)->SetBitTable(bBitTable);
    /**/ m_bBitTable = bBitTable;
    m_iCols = size;
    m_puiColIndices = new unsigned int[m_iCols];
    memcpy(m_puiColIndices, pColIndices, m_iCols * sizeof(unsigned int));
}




//////////////////////////////////////////////////////////////////////////////////////
