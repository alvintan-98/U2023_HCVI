//
// - InstrOptDB.cpp
// 
// 

#include <unistd.h>
#include <errno.h>
#include <iostream>
#include <dirent.h>
#include "cosmlib/time/CpuTickTime.h"
#include "InstrOptDB.h"

#include "instrument_generic/generic/Instrument.h"
#include "UnisonPlugin.h"

using namespace LTXC;
using namespace Cosmos;
using namespace std;

/////////////////////////////////////////////////////////////////////////////
//   InstrOptions  implementation
/////////////////////////////////////////////////////////////////////////////

InstrOptions::InstrOptions(const char* szParName)
{
    m_bMinSet = false;
    m_bMaxSet = false;
    m_iControlType = eUndefined;
    m_ParamName = new char[strlen(szParName)+1];
    strcpy(m_ParamName, szParName);
}

InstrOptions::~InstrOptions()
{
    if (m_ParamType == ePT_charptr)
        delete []m_ParamValue.szValue;
    delete [] m_ParamName;
}

void InstrOptions::SetIntValue(int iVal)
{
    m_ParamType = ePT_int;
    m_ParamValue.iValue = iVal;
}

void InstrOptions::SetDoubleValue(double dVal)
{
    m_ParamType = ePT_double;
    m_ParamValue.dValue = dVal;
}

void InstrOptions::SetMinIntValue(int iVal)
{
    m_MinParamValue.iMinValue = iVal;
    m_bMinSet = true;
}

void InstrOptions::SetMinDoubleValue(double dVal)
{
    m_MinParamValue.dMinValue = dVal;
    m_bMinSet = true;
}

void InstrOptions::SetMaxIntValue(int iVal)
{
    m_MaxParamValue.iMaxValue = iVal;
    m_bMaxSet = true;
}

void InstrOptions::SetMaxDoubleValue(double dVal)
{
    m_MaxParamValue.dMaxValue = dVal;
    m_bMaxSet = true;
}

int InstrOptions::GetMinIntValue()
{
    return m_MinParamValue.iMinValue;
}

double InstrOptions::GetMinDoubleValue()
{
    return m_MinParamValue.dMinValue;
}

int InstrOptions::GetMaxIntValue()
{
    return m_MaxParamValue.iMaxValue;
}

double InstrOptions::GetMaxDoubleValue()
{
    return m_MaxParamValue.dMaxValue;
}

void InstrOptions::SetBoolValue(bool bVal)
{
    m_ParamType = ePT_bool;
    m_ParamValue.bValue = bVal;
}

void InstrOptions::SetStringValue(string szVal)
{
    m_ParamType = ePT_charptr;
    if (szVal == "")
        m_ParamValue.szValue = NULL;
    else
    {
        m_ParamValue.szValue = new char[szVal.size()];
        strcpy(m_ParamValue.szValue, szVal.c_str());
    }
}

int InstrOptions::GetIntValue()
{
    return m_ParamValue.iValue;
}

double InstrOptions::GetDoubleValue()
{
    return m_ParamValue.dValue;
}

bool InstrOptions::GetBoolValue()
{
    return m_ParamValue.bValue;
}

string InstrOptions::GetCharValue()
{
    return string(m_ParamValue.szValue);
}

/////////////////////////////////////////////////////////////////////////////
//   InstrSpecOptionsDB  implementation
/////////////////////////////////////////////////////////////////////////////
void InstrSpecOptionsDB::SetIntValue(string ParName, int iValue)
{
    TStrInstrOpt::iterator iter;
    bool bFound = false;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            (iter->second)->SetIntValue(iValue);
            bFound = true;
            break;
        }
    }
    if (!bFound)
    {
        m_mapInstrOptions[ParName] = std::shared_ptr<InstrOptions>(new InstrOptions(ParName.c_str()));
        m_mapInstrOptions[ParName]->SetIntValue(iValue);
    }
}

void InstrSpecOptionsDB::SetDoubleValue(string ParName, double dValue)
{
    TStrInstrOpt::iterator iter;
    bool bFound = false;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            (iter->second)->SetDoubleValue(dValue);
            bFound = true;
            break;
        }
    }
    if (!bFound)
    {
        m_mapInstrOptions[ParName] = std::shared_ptr<InstrOptions>(new InstrOptions(ParName.c_str()));
        m_mapInstrOptions[ParName]->SetDoubleValue(dValue);
    }
}

void InstrSpecOptionsDB::SetBoolValue(string ParName, bool bValue)
{
    TStrInstrOpt::iterator iter;
    bool bFound = false;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            (iter->second)->SetBoolValue(bValue);
            bFound = true;
            break;
        }
    }
    if (!bFound)
    {
        m_mapInstrOptions[ParName] = std::shared_ptr<InstrOptions>(new InstrOptions(ParName.c_str()));
        m_mapInstrOptions[ParName]->SetBoolValue(bValue);
    }
}

void InstrSpecOptionsDB::SetStringValue(string ParName, string szValue)
{
    TStrInstrOpt::iterator iter;
    bool bFound = false;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            (iter->second)->SetStringValue(szValue);
            bFound = true;
            break;
        }
    }
    if (!bFound)
    {
        m_mapInstrOptions[ParName] = std::shared_ptr<InstrOptions>(new InstrOptions(ParName.c_str()));
        m_mapInstrOptions[ParName]->SetStringValue(szValue);
    }
}

bool InstrSpecOptionsDB::GetIntValue(string ParName, int& iValue)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            if ((iter->second)->GetParamType() == ePT_int)
            {
                iValue = (iter->second)->GetIntValue();
                return true;
            }
#ifdef LOG_OUTPUT
            cout << "Control type does not match value" << endl;
#endif
            COSMOS_USER_THROW(Cosmos::RuntimeError, "GetIntValue:Control type does not match value", "" );
            return false;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetIntValue:Incorrect parameter name", "" );
    return false;
}

bool InstrSpecOptionsDB::GetDoubleValue(string ParName, double& dValue)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            if ((iter->second)->GetParamType() == ePT_double)
            {
                dValue = (iter->second)->GetDoubleValue();
                return true;
            }
#ifdef LOG_OUTPUT
            cout << "Control type does not match value" << endl;
#endif
            COSMOS_USER_THROW(Cosmos::RuntimeError, "GetDoubleValue:Control type does not match value", "" );
            return false;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetDoubleValue:Incorrect parameter name", "" );
    return false;
}

bool InstrSpecOptionsDB::GetBoolValue(string ParName, bool& bValue)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            if ((iter->second)->GetParamType() == ePT_bool)
            {
                bValue = (iter->second)->GetBoolValue();
                return true;
            }
#ifdef LOG_OUTPUT
            cout << "Control type does not match value" << endl;
#endif
            COSMOS_USER_THROW(Cosmos::RuntimeError, "GetBoolValue:Control type does not match value", "" );
            return false;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetBoolValue:Incorrect parameter name", "" );
    return false;
}

bool InstrSpecOptionsDB::GetCharValue(string ParName, string& szValue)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == ParName)
        {
            if ((iter->second)->GetParamType() == ePT_charptr)
            {
                szValue = (iter->second)->GetCharValue();
                return true;
            }
#ifdef LOG_OUTPUT
            cout << "Control type does not match value" << endl;
#endif
            COSMOS_USER_THROW(Cosmos::RuntimeError, "GetCharValue:Control type does not match value", "" );
            return false;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetCharValue:Incorrect parameter name", "" );
    return false;
}

void InstrSpecOptionsDB::CreateParameter(string strParameter)
{
    m_mapInstrOptions[strParameter] = std::shared_ptr<InstrOptions>(new InstrOptions((strParameter.c_str())));
}

vector<string> InstrSpecOptionsDB::GetParameters()
{
    vector<string> ParametersList;
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        ParametersList.push_back(iter->first);
    }
    return ParametersList;
}

string InstrSpecOptionsDB::GetParameterLabel(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetLabel();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetParameterLabel:Parameter label is not set", "" );
    return "";
}

ControlTypes InstrSpecOptionsDB::GetParameterControlType(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->getControlType();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetParameterControlType:Parameter name is incorrect", "" );
    return eUndefined;
}

void InstrSpecOptionsDB::SetParameterLabel(string strParameter, string strLabel)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetLabel(strLabel);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetParameterLabel:Parameter name is incorrect", "" );
}

void InstrSpecOptionsDB::SetParameterControlType(string strParameter, ControlTypes type)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetControlType(type);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetParameterControlType:Parameter name is incorrect", "" );
}

void InstrSpecOptionsDB::SetMinIntValue(string strParameter, int iVal)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetMinIntValue(iVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMinIntValue:Parameter name is incorrect", "" );
}

void InstrSpecOptionsDB::SetMinDoubleValue(string strParameter, double dVal)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetMinDoubleValue(dVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMinDoubleValue:Parameter name is incorrect", "" );
}

void InstrSpecOptionsDB::SetMaxIntValue(string strParameter, int iVal)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetMaxIntValue(iVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMaxIntValue:Parameter name is incorrect", "" );
}

void InstrSpecOptionsDB::SetMaxDoubleValue(string strParameter, double dVal)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetMaxDoubleValue(dVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMaxDoubleValue:Parameter name is incorrect", "" );
}

int InstrSpecOptionsDB::GetMinIntValue(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetMinIntValue();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMinIntValue:Incorrect parameter name", "" );
}

double InstrSpecOptionsDB::GetMinDoubleValue(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetMinDoubleValue();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMinDoubleValue:Incorrect parameter name", "" );
}

int InstrSpecOptionsDB::GetMaxIntValue(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetMaxIntValue();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMaxIntValue:Incorrect parameter name", "" );
}

double InstrSpecOptionsDB::GetMaxDoubleValue(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetMaxDoubleValue();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMaxDoubleValue:Incorrect parameter name", "" );
}

bool InstrSpecOptionsDB::IsMinValueSet(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->IsMinValueSet();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "IsMinValueSet:Incorrect parameter name", "" );
}

bool InstrSpecOptionsDB::IsMaxValueSet(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->IsMaxValueSet();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "IsMaxValueSet:Incorrect parameter name", "" );
}

void InstrSpecOptionsDB::SetChoices(string strParameter, vector<string> choices)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            (iter->second)->SetChoices(choices);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetChoices:Parameter name is incorrect", "" );
}

vector<string> InstrSpecOptionsDB::GetChoices(string strParameter)
{
    TStrInstrOpt::iterator iter;
    for (iter = m_mapInstrOptions.begin(); iter != m_mapInstrOptions.end(); ++iter)
    {
        if (iter->first == strParameter)
        {
            return (iter->second)->GetChoices();
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetChoices:Incorrect parameter name", "" );
}

/////////////////////////////////////////////////////////////////////////////
//   InstrSpecOptions  implementation
/////////////////////////////////////////////////////////////////////////////

InstrSpecOptions::~InstrSpecOptions()
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        delete (iter->second);
    }
    m_TStrInstrSpecOptDB.clear();
}

void InstrSpecOptions::SetIntValue(string instrName, string ParName, int iValue)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            (iter->second)->SetIntValue(ParName, iValue);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetIntValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetDoubleValue(string instrName, string ParName, double dValue)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            (iter->second)->SetDoubleValue(ParName, dValue);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetDoubleValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetBoolValue(string instrName, string ParName, bool bValue)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            (iter->second)->SetBoolValue(ParName, bValue);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetBoolValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetStringValue(string instrName, string ParName, string strValue)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            (iter->second)->SetStringValue(ParName, strValue);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetStringValue:Incorrect instrument name", "" );
}

bool InstrSpecOptions::GetIntValue(string instrName, string ParName, int& iValue)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            bool bResult;
            Cosmos::Mutex::Lock Lock(m_cs);

            bResult = (iter->second)->GetIntValue(ParName,  iValue);

            return bResult;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetIntValue:Incorrect instrument name", "" );
    return false;
}

bool InstrSpecOptions::GetDoubleValue(string instrName, string ParName, double& dValue)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            bool bResult;
            Cosmos::Mutex::Lock Lock(m_cs);

            bResult = (iter->second)->GetDoubleValue(ParName,  dValue);

            return bResult;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetDoubleValue:Incorrect instrument name", "" );
    return false;
}

bool InstrSpecOptions::GetBoolValue(string instrName, string ParName, bool& bValue)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            bool bResult;
            Cosmos::Mutex::Lock Lock(m_cs);

            bResult = (iter->second)->GetBoolValue(ParName,  bValue);

            return bResult;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetBoolValue:Incorrect instrument name", "" );
    return false;
}

bool InstrSpecOptions::GetCharValue(string instrName, string ParName, string& strValue)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            bool bResult;
            Cosmos::Mutex::Lock Lock(m_cs);

            bResult = (iter->second)->GetCharValue(ParName, strValue);

            return bResult;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetCharValue:Incorrect instrument name", "" );
    return false;
}

void InstrSpecOptions::SetParameter(string instrName, string ParName)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    m_sParName = ParName;
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == instrName)
        {
            (iter->second)->CreateParameter(ParName);
            return;
        }
    }
    InstrSpecOptionsDB* pInstrSpecOptionsDB = new InstrSpecOptionsDB;
    m_TStrInstrSpecOptDB[instrName] = pInstrSpecOptionsDB;
    pInstrSpecOptionsDB->CreateParameter(ParName);
}

void InstrSpecOptions::SetMinIntValue(string strInstrName, string strParameter, int iVal)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetMinIntValue(strParameter, iVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMinIntValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetMinDoubleValue(string strInstrName, string strParameter, double dVal)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetMinDoubleValue(strParameter, dVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMinDoubleValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetMaxIntValue(string strInstrName, string strParameter, int iVal)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetMaxIntValue(strParameter, iVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMaxIntValue:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetMaxDoubleValue(string strInstrName, string strParameter, double dVal)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetMaxDoubleValue(strParameter, dVal);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetMaxDoubleValue:Incorrect instrument name", "" );
}

int InstrSpecOptions::GetMinIntValue(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->GetMinIntValue(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMinIntValue:Incorrect instrument name", "" );
}

double InstrSpecOptions::GetMinDoubleValue(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->GetMinDoubleValue(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMinDoubleValue:Incorrect instrument name", "" );
}

int InstrSpecOptions::GetMaxIntValue(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->GetMaxIntValue(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMaxIntValue:Incorrect instrument name", "" );
}

double InstrSpecOptions::GetMaxDoubleValue(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->GetMaxDoubleValue(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetMaxDoubleValue:Incorrect instrument name", "" );
}

bool InstrSpecOptions::IsMinValueSet(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->IsMinValueSet(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "IsMinValueSet:Incorrect instrument name", "" );
}

bool InstrSpecOptions::IsMaxValueSet(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->IsMaxValueSet(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "IsMaxValueSet:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetChoices(string strInstrName, string strParameter, vector<string> choices)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetChoices(strParameter, choices);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetChoices:Incorrect instrument name", "" );
}

vector<string> InstrSpecOptions::GetChoices(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return  (iter->second)->GetChoices(strParameter);
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "GetChoices:Incorrect instrument name", "" );
}

vector<string> InstrSpecOptions::GetInstruments()
{
    vector<string> listInstruments;
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        listInstruments.push_back(iter->first);
    }
    return listInstruments;
}

vector<string> InstrSpecOptions::GetParameters(string strInstrName)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return (iter->second)->GetParameters();
        }
    }
    vector<string> s;
    return s;
}

string InstrSpecOptions::GetParameterLabel(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return (iter->second)->GetParameterLabel(strParameter);
        }
    }
    return "";
}

ControlTypes InstrSpecOptions::GetParameterControlType(string strInstrName, string strParameter)
{
    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            Cosmos::Mutex::Lock Lock(m_cs);

            return (iter->second)->GetParameterControlType(strParameter);
        }
    }
    return eUndefined;
}

void InstrSpecOptions::SetParameterLabel(string strInstrName, string strParameter, string strLabel)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetParameterLabel(strParameter, strLabel);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetParameterLabel:Incorrect instrument name", "" );
}

void InstrSpecOptions::SetParameterControlType(string strInstrName, string strParameter, ControlTypes type)
{
    Cosmos::Mutex::Lock Lock(m_cs);

    TStrInstrSpecOptDB::iterator iter;
    for (iter = m_TStrInstrSpecOptDB.begin(); iter != m_TStrInstrSpecOptDB.end(); ++iter)
    {
        if (iter->first == strInstrName)
        {
            (iter->second)->SetParameterControlType(strParameter, type);
            return;
        }
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, "SetParameterControlType:Incorrect instrument name", "" );
}


/*************************************************************/
//
//    Instrument Specific Options .xml files parser
//
/*************************************************************/

void InstrSpecOptions::Init()
{
    m_strNextCellValue = "";
    m_CurrRowCtrlType = eUndefined;
    m_sInstrName = "";
    m_sParName = "";
    m_Choices.clear();
    m_bWriteChoices = false;
}

void InstrSpecOptions::ReadInstrSpecOptions()
{
    std::vector<std::string> smcpaths = UTL::Plugin::GetDiagnosticSMCPlusPaths();
    DIR           *dirp;
    struct dirent *directory;
    
    for (std::vector<std::string>::const_iterator iter = smcpaths.begin();
         iter != smcpaths.end(); ++iter)
    {
        dirp = opendir((*iter).c_str());
        if (dirp)
        {
            while ((directory = readdir(dirp)) != NULL)
            {
                if(strcmp(directory->d_name, ".") == 0 || strcmp(directory->d_name, "..") == 0) 
                    continue;
                string full_path = (*iter) + "/" + directory->d_name;
                Init();
                LoadInstrSpecXmlFile(full_path.c_str());
            }
            closedir(dirp);
		}
	}
}


int InstrSpecOptions::LoadInstrSpecXmlFile(const char* fileName)
{
	typedef std::vector<std::string> StringList;

	CpuTickTime startTime;
	XmlParser instrSpecParser;
	StringList openErrs;
	StringList emptyFiles;
	typedef std::map<XmlParser::ParseErr::ErrType,StringList> ParseErrMap;
	std::map<XmlParser::ParseErr::ErrType,std::string> parseErrNames;
	ParseErrMap parseErrs;
	int parseErrCount(0);

	XmlParser::FullFileBuffer parseFile(fileName);
	if (!parseFile) {
		openErrs.push_back(fileName);
#ifdef VERBOSE_LOAD
		cerr <<"**** Instrument specific options parser:: Cannot open file: "<< fileName << endl
		<<"                  "<<parseFile.errString()<< endl;

       char szError[1024];
#ifdef _GNU_SOURCE
       cerr << "    errno = "<< errno <<  " strerror = " << strerror_r(errno, szError, 1024) << endl;
#else
       strerror_r(errno, szError, 1024);	
       cerr << "    errno = "<< errno <<  " strerror = " << szError << endl;
#endif
#endif //VERBOSE_LOAD
        return errno;
	}

	Cosmos::CpuTickTime execTime;
	XmlParser::TagSectionPtr treeRoot(instrSpecParser.parseFile(parseFile, false, true));
	Cosmos::CpuTickTime endTime;

	if (!treeRoot.valid()) {
		cerr <<" Warning: " << fileName << endl;
		cerr <<"          Empty file / non-xml file." << endl;

		const XmlParser::ParseErrList &errList(instrSpecParser.getErrors());
		if (!errList.empty()) {
#ifdef LOG_OUTPUT
			std::cout<<"Error:*****************************************"<<std::endl;
#endif

			XmlParser::ParseErr::ErrType maxErrType(XmlParser::ParseErr::Unknown);
			for (unsigned int i = 0; i < errList.size(); ++i) {
#ifdef LOG_OUTPUT
				std::cout<<"  "<<*errList[i]<<std::endl;            
#endif
				XmlParser::ParseErr::ErrType etype(errList[i]->errType());
				parseErrNames[etype] = errList[i]->errTypeName();
				if (etype > maxErrType)	maxErrType = etype;
			}
			parseErrs[maxErrType].push_back(fileName);
			parseErrCount++;
			return -2;
		}
		return -1;
	}

    XmlParser::TagSection* secTagFind = findSection(treeRoot, "Worksheet");
    if (secTagFind != NULL)
    {
        XmlParser::TagSection* secTagFind1 = findSection(secTagFind, "Table");
        if (secTagFind1 != NULL)
            GetRows(secTagFind1);
        else
        {
#ifdef LOG_OUTPUT
            std::cout<<"Error: incorrect instrument specific xml file " << fileName <<std::endl;
#endif
            return -3;
        }
    }
    else
    {
#ifdef LOG_OUTPUT
        std::cout<<"Error: incorrect instrument specific xml file " << fileName <<std::endl;
#endif
        return -3;
    }

//	m_loaded = true;

	return 0;
}

namespace {
	const Cosmos::KeyNameToken &kCell(Cosmos::KeyNameToken::get("Cell", false));
	const Cosmos::KeyNameToken &kRow (Cosmos::KeyNameToken::get("Row",  false));
	const Cosmos::KeyNameToken &kData(Cosmos::KeyNameToken::get("Data", false));
}

XmlParser::TagSection* InstrSpecOptions::findSection(XmlParser::TagSection *secTag, const char* secName)
{
    const XmlParser::TagList &tagList(secTag -> tagList());
	const Cosmos::NameToken secToken(secName);
    for (int k = 0;k < tagList.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagList[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (secToken == secTagK->keyToken())
            {
                return secTagK;
            }
        }
    }
    return NULL;
}

void InstrSpecOptions::GetRows(XmlParser::TagSection *secTag)
{
    const XmlParser::TagList &tagList(secTag -> tagList());
    for (int k = 0;k < tagList.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagList[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (secTagK->keyToken() == kRow) {
                parseRow(secTagK);
            }
        }
    }
}

void InstrSpecOptions::parseRow(XmlParser::TagSection *secTag)
{
    const XmlParser::TagList &tagListK(secTag -> tagList());
    for (int k = 0;k < tagListK.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagListK[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (secTagK->keyToken() == kCell)
            {
                const XmlParser::TagList &tagListL(secTagK -> tagList());
                for (int l = 0; l < tagListL.size(); ++l)
                {
                    Cosmos::XmlParser::TagSection *secTagL = tagListL[l];
                    if (secTagL->keyToken() == kData)
                    {
                        processRowData(secTagL);
                    }
                }
            }
        }
    }
}

void InstrSpecOptions::processRowData(XmlParser::TagSection *secTag)
{
    string cellValue = secTag->contents().c_str();
    if (m_strNextCellValue != "Choice" && m_bWriteChoices)
    {
        if (m_sInstrName == "")
        {
            COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting choices", "" );
            return;
        }
        if (m_sParName == "")
        {
            COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting choices", "" );
            return;
        }
        SetChoices(m_sInstrName, m_sParName, m_Choices);
        m_Choices.clear();
        m_bWriteChoices = false;
    }

    if(cellValue == "Panel Title" || cellValue == "Param Name" || cellValue == "Control Type" || cellValue == "Label" || 
       cellValue == "Default" || cellValue == "Choice" || cellValue == "Min" || cellValue == "Max")
    {
        m_strNextCellValue = cellValue;
    }
    else
    {
        if(m_strNextCellValue == "Panel Title")
        {
            m_sInstrName = cellValue;
            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Param Name")
        {
            m_sParName = cellValue;
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting parameter name", "" );
                return;
            }
            SetParameter(m_sInstrName, m_sParName);

            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Control Type")
        {
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting control type", "" );
                return;
            }
            if (m_sParName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting control type", "" );
                return;
            }
            if (cellValue == "Checkbox")
                m_CurrRowCtrlType = eCheckbox;
            else if (cellValue == "Choicebox")
                m_CurrRowCtrlType = eChoicebox;
            else if (cellValue == "Text")
                m_CurrRowCtrlType = eText;
            else if (cellValue == "Spinbox")
                m_CurrRowCtrlType = eSpinbox;
            else if (cellValue == "Integer")
                m_CurrRowCtrlType = eInteger;
            else if (cellValue == "Float")
                m_CurrRowCtrlType = eFloat;
            else
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Control type is mandatory attribute", "" );
                return;
            }
            SetParameterControlType(m_sInstrName, m_sParName, m_CurrRowCtrlType);
            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Label")
        {
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting label", "" );
                return;
            }
            if (m_sParName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting label", "" );
                return;
            }
            SetParameterLabel(m_sInstrName, m_sParName, cellValue);
            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Default")
        {
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting label", "" );
                return;
            }
            if (m_sParName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting label", "" );
                return;
            }
            if (m_CurrRowCtrlType == eInteger || m_CurrRowCtrlType == eSpinbox)
            {
                int iVal = atoi(cellValue.c_str());
                SetIntValue(m_sInstrName, m_sParName, iVal);
            }
            else if (m_CurrRowCtrlType == eFloat)
            {
                double dVal = atof(cellValue.c_str());
                SetDoubleValue(m_sInstrName, m_sParName, dVal);
            }
            else if (m_CurrRowCtrlType == eText || m_CurrRowCtrlType == eChoicebox)
            {
                SetStringValue(m_sInstrName, m_sParName, cellValue);
            }
            else if (m_CurrRowCtrlType == eCheckbox)
            {
                bool bVal = true;
                if (cellValue == "" || 
                    cellValue == "0" || 
                    cellValue == "false") 
                {
                    bVal = false;
                }
                SetBoolValue(m_sInstrName, m_sParName, bVal);
            }
            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Choice")
        {
            m_Choices.push_back(cellValue);
            m_bWriteChoices = true;
        }
        else if(m_strNextCellValue == "Min")
        {
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting min value", "" );
                return;
            }
            if (m_sParName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting min value", "" );
                return;
            }
            if (m_CurrRowCtrlType == eInteger || m_CurrRowCtrlType == eSpinbox)
            {
                int iVal = atoi(cellValue.c_str());
                SetMinIntValue(m_sInstrName, m_sParName, iVal);
            }
            else if (m_CurrRowCtrlType == eFloat)
            {
                double dVal = atof(cellValue.c_str());
                SetMinDoubleValue(m_sInstrName, m_sParName, dVal);
            }
            else 
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Min value can be set only for numeric parameters", "" );
                return;
            }
            m_strNextCellValue = "";
        }
        else if(m_strNextCellValue == "Max")
        {
            if (m_sInstrName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Instrument name should be defined before setting max value", "" );
                return;
            }
            if (m_sParName == "")
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Parameter name should be defined before setting max value", "" );
                return;
            }
            if (m_CurrRowCtrlType == eInteger || m_CurrRowCtrlType == eSpinbox)
            {
                int iVal = atoi(cellValue.c_str());
                SetMaxIntValue(m_sInstrName, m_sParName, iVal);
            }
            else if (m_CurrRowCtrlType == eFloat)
            {
                double dVal = atof(cellValue.c_str());
                SetMaxDoubleValue(m_sInstrName, m_sParName, dVal);
            }
            else 
            {
                COSMOS_USER_THROW(Cosmos::RuntimeError, "processRowData:Max value can be set only for numeric parameters", "" );
                return;
            }
            m_strNextCellValue = "";
        }
    }
}


