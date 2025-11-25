#pragma once
//
// - SmcInstSpec.h
//

#include <wx/grid.h>
class wxXmlNode;
class InstSpecGrid;

class SmcCellFloatEditor : public wxGridCellFloatEditor
{
public:
    SmcCellFloatEditor();
    virtual bool EndEdit(int row, int col, wxGrid* grid);
    void SetMin(double dMin){ m_bMinEnable = true; m_dMin = dMin; }
    void SetMax(double dMax){ m_bMaxEnable = true; m_dMax = dMax; }
protected:
    double m_dMin;
    double m_dMax;

    bool m_bMinEnable;
    bool m_bMaxEnable;
};

class SmcCellNumberEditor : public wxGridCellNumberEditor
{
public:
    SmcCellNumberEditor();
    virtual bool EndEdit(int row, int col, wxGrid* grid);
    void SetMin(signed int lMin){ m_bMinEnable = true; m_lMin = lMin; }
    void SetMax(signed int lMax){ m_bMaxEnable = true; m_lMax = lMax; }
protected:
    signed int m_lMin;
    signed int m_lMax;

    bool m_bMinEnable;
    bool m_bMaxEnable;
};

// defined in /vobs.idrivers.system/diag/InstrSpecOptions/InstrOptDB.h
enum ControlTypes
{
    eInteger,
    eSpinbox,
    eFloat,
    eText,
    eCheckbox,
    eChoicebox,
    eUndefined
};

class InstSpecGrid : public wxGrid
{
public:
    InstSpecGrid(wxWindow* parent);
    ~InstSpecGrid();

    bool LoadInstrSpecOption(wxString strInstrName);
private:
    enum ValueType
    {
        eTpInt,
        eTpFloat,
        eTpBool,
        eTpChar
    };
    bool AddNewRow(wxString arrParameters);
    bool SetParamName(wxString strParName);
    void SetControlType(ControlTypes type);
    void OnGridCellChange(wxGridEvent& event);
    void OnGridCellLeftClick(wxGridEvent& event);
    bool ValidateParamName(wxString strParName);
    ValueType GetValueTypeFromControlType(const ControlTypes type) const;
    void SaveRowValue(int iRow);
    bool LoadCheckbox(wxString arrParameters);
    bool LoadChoicebox(wxString arrParameters);
    bool LoadText(wxString arrParameters);
    bool LoadSpinbox(wxString arrParameters);
    bool LoadInteger(wxString arrParameters);
    bool LoadFloat(wxString arrParameters);
    void ClearInstSpecGrid();
protected:
    wxString m_InsName;
    struct ParamProperties
    {
        wxString strParamName;
        ControlTypes eParamType; 
    } *m_pParamProperties;
    WX_DEFINE_ARRAY_PTR(ParamProperties*, InstrSpecParamProp);
    InstrSpecParamProp m_InstrSpecParamProp;

    DECLARE_CLASS( InstSpecGrid )
    DECLARE_EVENT_TABLE()
};


