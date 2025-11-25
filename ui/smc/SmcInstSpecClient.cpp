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

#include "SmcMainFrame.h"
#include "SmcInstSpecClient.h"

using namespace LTXC;
using namespace Cosmos;


// Constructor implementation
SmcInstrSpecClient::SmcInstrSpecClient() : 
capGuiOptionsArea(Cosmos::CapArea::rootArea("utlrt.DCV.GUIOPTIONS.INSTSPEC"/*, "localhost#6622"*/))
{
//    std::cerr<<" Cap created: area = "<< capGuiOptionsArea->getAreaName().c_str()<<std::endl;
//    std::cerr<<" Help out:"<< capGuiOptionsArea->help("*")<<std::endl;
}

// Destructor implementation
SmcInstrSpecClient::~SmcInstrSpecClient()
{
}

SmcInstrSpecClient& SmcInstrSpecClient::getInstance()
{
    static SmcInstrSpecClient pInstance;
    return pInstance;
}

bool SmcInstrSpecClient::SetValue(string instrName, string ParName, int iValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->setI("IntVal", iValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::SetValue(string instrName, string ParName, double dValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->setD("DoubleVal", dValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::SetValue(string instrName, string ParName, bool bValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->setB("BoolVal", bValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::SetValue(string instrName, string ParName, string strValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->setS("StringVal", strValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetIntValue(string instrName, string ParName, int& iValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getI("IntVal", iValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetDoubleValue(string instrName, string ParName, double& dValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getD("DoubleVal", dValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetBoolValue(string instrName, string ParName, bool& bValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getB("BoolVal", bValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetCharValue(string instrName, string ParName, string& strValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getS("StringVal", strValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetInstruments(wxArrayString& arrInstruments)
{
    try
    {
        int iNumInstr;
        capGuiOptionsArea->getI("InstrNum", iNumInstr);
        for (int i = 0; i < iNumInstr; ++i)
        {
            string strInstrName;
            capGuiOptionsArea->setI("Ndx", i);
            capGuiOptionsArea->getS("InstrNdxName", strInstrName);
            arrInstruments.Add(strInstrName);
        }
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetParameters(string instrName, wxArrayString& arrParameters)
{
    try
    {
        int iNumParameters;
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->getI("ParamNum", iNumParameters);
        for (int i = 0; i < iNumParameters; ++i)
        {
            string strParameterName;
            capGuiOptionsArea->setS("InstName", instrName);
            capGuiOptionsArea->setI("Ndx", i);
            capGuiOptionsArea->getS("ParamNdxName", strParameterName);
            arrParameters.Add(strParameterName);
        }
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetParameterLabel(string instrName, string paramName, wxString& strLabel)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", paramName);
        string sVal;
        capGuiOptionsArea->getS("ParamLbl", sVal);
        strLabel = sVal;
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetParameterControType(string instrName, string paramName, wxString& strControlType)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", paramName);
        string sVal;
        capGuiOptionsArea->getS("ParamCtrlTp", sVal);
        strControlType = sVal;
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetIsMinValueSet(string instrName, string ParName, bool& bValue)
{
    bValue = false;
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getB("MinValSet", bValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}


bool SmcInstrSpecClient::GetIsMaxValueSet(string instrName, string ParName, bool& bValue)
{
    bValue = false;
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getB("MaxValSet", bValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetMinIntValue(string instrName, string ParName, int& iValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getI("MinIntVal", iValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetMinDoubleValue(string instrName, string ParName, double& dValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getD("MinDblVal", dValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetMaxIntValue(string instrName, string ParName, int& iValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getI("MaxIntVal", iValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetMaxDoubleValue(string instrName, string ParName, double& dValue)
{
    try
    {
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getD("MaxDblVal", dValue);
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

bool SmcInstrSpecClient::GetChoices(string instrName, string ParName, wxArrayString& arrChoices)
{
    try
    {
        int iNumChoices;
        capGuiOptionsArea->setS("InstName", instrName);
        capGuiOptionsArea->setS("ParamName", ParName);
        capGuiOptionsArea->getI("ChoiceNum", iNumChoices);
        for (int i = 0; i < iNumChoices; ++i)
        {
            string strChoice;
            capGuiOptionsArea->setS("InstName", instrName);
            capGuiOptionsArea->setS("ParamName", ParName);
            capGuiOptionsArea->setI("Ndx", i);
            capGuiOptionsArea->getS("ChoiceNdxName", strChoice);
            arrChoices.Add(strChoice);
        }
    }
    catch (Cosmos::RuntimeError &err)
    {
//        cout << "Set/Get: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
//        cout << "Set/Get: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Instrument Specific CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

