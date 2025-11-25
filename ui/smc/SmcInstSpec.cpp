//
// - SmcInstSpec.cpp
// 
// 
//#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
//#pragma implementation ""
//#endif


// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include <wx/xml/xml.h>
#include "SmcInstSpec.h"
#include "SmcInstSpecClient.h"

using namespace LTXC;
using namespace Cosmos;

//////////////////////////////////////////////////////////////////////////
//   InstSpecGrid class implementation
//////////////////////////////////////////////////////////////////////////
IMPLEMENT_CLASS( InstSpecGrid, wxGrid )
BEGIN_EVENT_TABLE( InstSpecGrid, wxGrid )
    EVT_GRID_CELL_CHANGE( InstSpecGrid::OnGridCellChange )
    EVT_GRID_CELL_LEFT_CLICK(InstSpecGrid::OnGridCellLeftClick)
END_EVENT_TABLE()

InstSpecGrid::InstSpecGrid(wxWindow* parent) :
    wxGrid(parent, wxID_ANY, wxPoint(0, 0), wxSize(510, 250))
{
    SetDefaultRowSize(25);
    SetColLabelSize(25);
    SetRowLabelSize(250);
    SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
    CreateGrid(0, 1, wxGrid::wxGridSelectCells);
    SetColSize(0, 100);
    SetColLabelValue(0, "Value");
    DisableDragRowSize();
    EnableDragColSize();
    SetDefaultCellAlignment(wxALIGN_CENTER, wxALIGN_CENTER);
}

InstSpecGrid::~InstSpecGrid()
{
    ClearInstSpecGrid();
}

void InstSpecGrid::ClearInstSpecGrid()
{
    for (int i = 0; i < m_InstrSpecParamProp.GetCount(); ++i)
    {
        delete m_InstrSpecParamProp.Item(i);
    }
    m_InstrSpecParamProp.Clear();
}

bool InstSpecGrid::LoadInstrSpecOption(wxString strInstrName)
{
    try {
        m_InsName = strInstrName;
        bool bResult = false;
        wxArrayString arrParameters;
        bResult = SmcInstrSpecClient::getInstance().GetParameters(m_InsName.c_str(), arrParameters);
        if (!bResult)
            return bResult;
        for (int i = 0; i < arrParameters.GetCount(); ++i)
        {
            wxString strControlType;
            bResult = SmcInstrSpecClient::getInstance().GetParameterControType(m_InsName.c_str(), arrParameters.Item(i).c_str(), strControlType);
            if (!bResult)
                break;
    
            if (strControlType.Cmp("Checkbox") == 0)
            {
                bResult = LoadCheckbox(arrParameters.Item(i));
            }
            else if (strControlType.Cmp("Choicebox") == 0)
            {
                bResult = LoadChoicebox(arrParameters.Item(i));
            }
            else if (strControlType.Cmp("Text") == 0)
            {
                bResult = LoadText(arrParameters.Item(i));
            }
            else if (strControlType.Cmp("Spinbox") == 0)
            {
                bResult = LoadSpinbox(arrParameters.Item(i));
            }
            else if (strControlType.Cmp("Integer") == 0)
            {
                bResult = LoadInteger(arrParameters.Item(i));
            }
            else if (strControlType.Cmp("Float") == 0)
            {
                bResult = LoadFloat(arrParameters.Item(i));
            }
            else
                bResult = false;
            if (!bResult)
                break;
        }
        return bResult;
    } catch (Cosmos::RuntimeError& err) {
        wxMessageBox(err.getErrorData().getDetail().c_str(),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR,this);
        //std::cout << "pdbClient Error:" << err.getErrorData().getDetail().c_str() << std::endl;

        ClearInstSpecGrid();
        return false;
    }
    return true;
}

bool InstSpecGrid::LoadCheckbox(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    SetCellRenderer(GetNumberRows()-1, 0, new wxGridCellBoolRenderer);
    SetCellEditor  (GetNumberRows()-1, 0, new wxGridCellBoolEditor);
    SetReadOnly    (GetNumberRows()-1, 0, true);  // Don't go into Edit mode for a checkbox
    SetControlType(eCheckbox);

    if (!SetParamName(arrParameters))
        return false;

    bool bValue;
    if (!SmcInstrSpecClient::getInstance().GetBoolValue(m_InsName.c_str(), arrParameters.c_str(), bValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, bValue == false ? "0" : "1");
    SetRowLabelSize(wxGRID_AUTOSIZE);
    
    return true;
}

bool InstSpecGrid::LoadChoicebox(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    wxArrayString arrChoices;
    if (!SmcInstrSpecClient::getInstance().GetChoices(m_InsName.c_str(), arrParameters.c_str(), arrChoices))
        return false;

    SetControlType(eChoicebox);
    if (!SetParamName(arrParameters))
        return false;

    wxString strChoices;
    for (int i = 0; i < arrChoices.GetCount(); ++i)
    {
        if (!strChoices.IsEmpty())
            strChoices += ",";
        strChoices += arrChoices.Item(i);
    }
    wxGridCellChoiceEditor* pEditor = new wxGridCellChoiceEditor;
    SetCellEditor(GetNumberRows()-1, 0, pEditor);
    pEditor->SetParameters(strChoices);

    string sValue;
    if (!SmcInstrSpecClient::getInstance().GetCharValue(m_InsName.c_str(), arrParameters.c_str(), sValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, sValue);
    return true;
}

bool InstSpecGrid::LoadText(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    SetControlType(eText);
    if (!SetParamName(arrParameters))
        return false;

    string sValue;
    if (!SmcInstrSpecClient::getInstance().GetCharValue(m_InsName.c_str(), arrParameters.c_str(), sValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, sValue);
    return true;
}

bool InstSpecGrid::LoadSpinbox(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    wxGridCellNumberEditor* pEditor = new wxGridCellNumberEditor();
    SetCellEditor(GetNumberRows()-1, 0, pEditor);
    SetControlType(eSpinbox);
    bool bMin, bMax;
    if (SmcInstrSpecClient::getInstance().GetIsMinValueSet(m_InsName.c_str(), arrParameters.c_str(), bMin) &&
        SmcInstrSpecClient::getInstance().GetIsMaxValueSet(m_InsName.c_str(), arrParameters.c_str(), bMax))
    {
        int iMin, iMax;
        SmcInstrSpecClient::getInstance().GetMinIntValue(m_InsName.c_str(), arrParameters.c_str(), iMin);
        SmcInstrSpecClient::getInstance().GetMaxIntValue(m_InsName.c_str(), arrParameters.c_str(), iMax);
        pEditor->SetParameters(wxString::Format("%d,%d", iMin, iMax));
    }
    if (!SetParamName(arrParameters))
        return false;

    int iValue;
    if (!SmcInstrSpecClient::getInstance().GetIntValue(m_InsName.c_str(), arrParameters.c_str(), iValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, wxString::Format("%d", iValue));
    return true;
}

bool InstSpecGrid::LoadInteger(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    SmcCellNumberEditor* pNumEditor = new SmcCellNumberEditor;
    SetCellEditor(GetNumberRows()-1, 0, pNumEditor);
    bool bMin, bMax;
    if (SmcInstrSpecClient::getInstance().GetIsMinValueSet(m_InsName.c_str(), arrParameters.c_str(), bMin) &&
        SmcInstrSpecClient::getInstance().GetIsMaxValueSet(m_InsName.c_str(), arrParameters.c_str(), bMax))
    {
        int iMin, iMax;
        SmcInstrSpecClient::getInstance().GetMinIntValue(m_InsName.c_str(), arrParameters.c_str(), iMin);
        SmcInstrSpecClient::getInstance().GetMaxIntValue(m_InsName.c_str(), arrParameters.c_str(), iMax);
        pNumEditor->SetMin(iMin);
        pNumEditor->SetMax(iMax);
    }
    SetControlType(eInteger);
    if (!SetParamName(arrParameters))
        return false;

    int iValue;
    if (!SmcInstrSpecClient::getInstance().GetIntValue(m_InsName.c_str(), arrParameters.c_str(), iValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, wxString::Format("%d", iValue));
    return true;
}

bool InstSpecGrid::LoadFloat(wxString arrParameters)
{
    if (!AddNewRow(arrParameters))
        return false;

    SmcCellFloatEditor* pFloatEditor = new SmcCellFloatEditor;
    SetCellEditor(GetNumberRows()-1, 0, pFloatEditor);
    bool bMin, bMax;
    if (SmcInstrSpecClient::getInstance().GetIsMinValueSet(m_InsName.c_str(), arrParameters.c_str(), bMin) &&
        SmcInstrSpecClient::getInstance().GetIsMaxValueSet(m_InsName.c_str(), arrParameters.c_str(), bMax))
    {
        double dMin, dMax;
        SmcInstrSpecClient::getInstance().GetMinDoubleValue(m_InsName.c_str(), arrParameters.c_str(), dMin);
        SmcInstrSpecClient::getInstance().GetMaxDoubleValue(m_InsName.c_str(), arrParameters.c_str(), dMax);
        pFloatEditor->SetMin(dMin);
        pFloatEditor->SetMax(dMax);
    }
    SetControlType(eFloat);
    if (!SetParamName(arrParameters))
        return false;

    double dValue;
    if (!SmcInstrSpecClient::getInstance().GetDoubleValue(m_InsName.c_str(), arrParameters.c_str(), dValue))
        return false;
    SetCellValue(GetNumberRows()-1, 0, wxString::Format("%f", dValue));
    return true;
}

bool InstSpecGrid::AddNewRow(wxString arrParameters)
{
    if (GetNumberRows() > 0 && 
        GetCellValue(GetNumberRows()-1, 0).IsEmpty() && GetRowLabelValue(GetNumberRows()-1).IsEmpty())
        return false;

    AppendRows();

    m_pParamProperties = new ParamProperties;
    m_InstrSpecParamProp.Add(m_pParamProperties);

    wxString strLabel;
    if (!SmcInstrSpecClient::getInstance().GetParameterLabel(m_InsName.c_str(), arrParameters.c_str(), strLabel))
        return false;

    SetRowLabelValue(GetNumberRows()-1, strLabel);
    return true;
}

bool InstSpecGrid::ValidateParamName(wxString strParName)
{
    for (int i = 0; i < m_InstrSpecParamProp.GetCount(); ++i)
    {
        if (strParName.Cmp(m_InstrSpecParamProp.Item(i)->strParamName) == 0)
            return false;
    }
    return true;
}

bool InstSpecGrid::SetParamName(wxString strParName)
{
    if (!ValidateParamName(strParName))
    {
        wxString strError = wxString::Format("Parameter name %s already exists.", strParName.c_str());
        ::wxMessageBox(strError, "Error", wxICON_ERROR | wxOK);
        return false;
    }
    m_InstrSpecParamProp[m_InstrSpecParamProp.GetCount()-1]->strParamName = strParName;
    return true;
}

void InstSpecGrid::SetControlType(ControlTypes type)
{
    m_InstrSpecParamProp[m_InstrSpecParamProp.GetCount()-1]->eParamType = type;
}

void InstSpecGrid::OnGridCellChange(wxGridEvent& event)
{
    try {
        SaveRowValue(event.GetRow());
    } catch (Cosmos::RuntimeError& err) {
        wxMessageBox(err.getErrorData().getDetail().c_str(),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR,this);
        //std::cout << "pdbClient Error:" << err.getErrorData().getDetail().c_str() << std::endl;

        ClearInstSpecGrid();
    }
}

void InstSpecGrid::OnGridCellLeftClick(wxGridEvent& event)
{
    int row = event.GetRow();
    int col = event.GetCol();
    
    ValueType type = GetValueTypeFromControlType(m_InstrSpecParamProp.Item(row)->eParamType);

    if (type == eTpBool)
    {
        ClearSelection();

        wxString strVal = GetCellValue(row, col);

        // Toggle the checkbox value
        if (strVal.Cmp("0") == 0 || strVal.IsEmpty())
            strVal = "1";
        else
            strVal = "0";
            
        SetCellValue(row, col, strVal);
        
        SaveRowValue(row);
    }
}

void InstSpecGrid::SaveRowValue(int iRow)
{
    ValueType type = GetValueTypeFromControlType(m_InstrSpecParamProp.Item(iRow)->eParamType);
    switch (type)
    {
    case eTpBool:
        {
            wxString strVal = GetCellValue(iRow, 0);
            bool bVal;
            if (strVal.Cmp("0") == 0 || strVal.IsEmpty())
                bVal = false;
            else
                bVal = true;

            SmcInstrSpecClient::getInstance().SetValue(m_InsName.c_str(), 
                                                       m_InstrSpecParamProp.Item(iRow)->strParamName.c_str(), 
                                                       bVal);
            break;
        }
    case eTpInt:
        {
            long iVal;
            GetCellValue(iRow, 0).ToLong(&iVal);
            SmcInstrSpecClient::getInstance().SetValue(m_InsName.c_str(), 
                                                       m_InstrSpecParamProp.Item(iRow)->strParamName.c_str(), 
                                                       (int)iVal);
            break;
        }
    case eTpFloat:
        {
            double dVal;
            GetCellValue(iRow, 0).ToDouble(&dVal);
            SmcInstrSpecClient::getInstance().SetValue(m_InsName.c_str(), 
                                                       m_InstrSpecParamProp.Item(iRow)->strParamName.c_str(), 
                                                       dVal);
            break;
        }
    case eTpChar:
        {
            wxString strVal = GetCellValue(iRow, 0).c_str();
            SmcInstrSpecClient::getInstance().SetValue(m_InsName.c_str(), 
                                                       m_InstrSpecParamProp.Item(iRow)->strParamName.c_str(), 
                                                       std::string(strVal.c_str()));
            break;
        }
    }
}

InstSpecGrid::ValueType InstSpecGrid::GetValueTypeFromControlType(const ControlTypes type) const
{
    ValueType vType;
    switch(type)
    {
    case eInteger:
    case eSpinbox:
        {
            vType = eTpInt;
            break;
        }
    case eFloat:
        {
            vType = eTpFloat;
            break;
        }
    case eCheckbox:
        {
            vType = eTpBool;
            break;
        }
    case eChoicebox:
    case eText:
        {
            vType = eTpChar;
            break;
        }
    default:
        break;
    }
    return vType;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcCellFloatEditor implementation
////////////////////////////////////////////////////////////////////////////////////////

SmcCellFloatEditor::SmcCellFloatEditor() :
    wxGridCellFloatEditor()
{
    m_dMin = 0;
    m_dMax = 0;

    m_bMinEnable = false;
    m_bMaxEnable = false;
}

bool SmcCellFloatEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!wxGridCellFloatEditor::EndEdit(row, col, grid))
        return false;

    if (!m_bMinEnable && !m_bMaxEnable)
        return true;

    double dValue;
    grid->GetCellValue(row, col).ToDouble(&dValue);
    if (m_bMinEnable && dValue < m_dMin)
        grid->SetCellValue(row, col, wxString::Format("%f", m_dMin));
    if (m_bMaxEnable && dValue > m_dMax)
        grid->SetCellValue(row, col, wxString::Format("%f", m_dMax));

    return true;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcCellNumberEditor implementation
////////////////////////////////////////////////////////////////////////////////////////

SmcCellNumberEditor::SmcCellNumberEditor() :
    wxGridCellNumberEditor()
{
    m_lMin = 0;
    m_lMax = 0;

    m_bMinEnable = false;
    m_bMaxEnable = false;
}

bool SmcCellNumberEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!wxGridCellNumberEditor::EndEdit(row, col, grid))
        return false;

    if (!m_bMinEnable && !m_bMaxEnable)
        return true;

    long lValue;
    grid->GetCellValue(row, col).ToLong(&lValue);
    if (m_bMinEnable && lValue < m_lMin)
        grid->SetCellValue(row, col, wxString::Format("%d", m_lMin));//32_to_64 porting
    if (m_bMaxEnable && lValue > m_lMax)
        grid->SetCellValue(row, col, wxString::Format("%d", m_lMax));//32_to_64 porting

    return true;
}

