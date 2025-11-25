#pragma once

#include <wx/arrstr.h>
#include "cap/area/CapArea.h"
#include <string>

using namespace std;

class SmcInstrSpecClient
{
public:
	// Constructor
	SmcInstrSpecClient();

	// Destructor
	virtual ~SmcInstrSpecClient();

	static SmcInstrSpecClient& getInstance();

    // These function can are to get instrument specific option's value
    bool GetIntValue(string instrName, string ParName, int& iValue);
    bool GetDoubleValue(string instrName, string ParName, double& dValue);
    bool GetBoolValue(string instrName, string ParName, bool& bValue);
    bool GetCharValue(string instrName, string ParName, string& strValue);

    // These function are used to set instrument specific option's value
    bool SetValue(string instrName, string ParName, int iValue);
    bool SetValue(string instrName, string ParName, double dValue);
    bool SetValue(string instrName, string ParName, bool bValue);
    bool SetValue(string instrName, string ParName, string strValue);

    // These functions are used to create instrument specific options GUI
    bool GetInstruments(wxArrayString& arrInstruments);
    bool GetParameters(string instrName, wxArrayString& arrParameters);
    bool GetParameterLabel(string instrName, string paramName, wxString& strLabel);
    bool GetParameterControType(string instrName, string paramName, wxString& strControlType);
    bool GetIsMinValueSet(string instrName, string ParName, bool& bValue);
    bool GetIsMaxValueSet(string instrName, string ParName, bool& bValue);
    bool GetMinIntValue(string instrName, string ParName, int& iValue);
    bool GetMinDoubleValue(string instrName, string ParName, double& dValue);
    bool GetMaxIntValue(string instrName, string ParName, int& iValue);
    bool GetMaxDoubleValue(string instrName, string ParName, double& dValue);
    bool GetChoices(string instrName, string ParName, wxArrayString& arrChoices);

private:
    LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea;

	SmcInstrSpecClient(const SmcInstrSpecClient& src);
	SmcInstrSpecClient& operator=(const SmcInstrSpecClient& src);
};


