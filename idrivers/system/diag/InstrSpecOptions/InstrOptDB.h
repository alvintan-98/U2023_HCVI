//
// - InstrOptDB.h
//

#ifndef INSTROPTDB_H
#define INSTROPTDB_H

#include <map>
#include <string>
#include <memory>
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/xml/XmlParser.h"

using namespace std;
using namespace LTXC;
using namespace Cosmos;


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

enum ParamType
{
    ePT_int,
    ePT_bool,
    ePT_double,
    ePT_charptr
};
class InstrSpecOptionsDB;
class InstrOptions
{
    friend class InstrSpecOptionsDB;
public:
    InstrOptions(const char* szParName);
    ~InstrOptions();

protected:
    void SetIntValue(int iVal);
    void SetDoubleValue(double dVal);
    void SetBoolValue(bool bVal);
    void SetStringValue(string szVal);

    int GetIntValue();
    double GetDoubleValue();
    bool GetBoolValue();
    string GetCharValue();

    ParamType GetParamType(){ return m_ParamType; }

    void SetControlType(ControlTypes type){ m_iControlType = type;}
    ControlTypes getControlType(){ return m_iControlType; }

    void SetLabel(string strLabel){ m_strLabel = strLabel; }
    string GetLabel(){ return m_strLabel; }

    void SetMinIntValue(int iVal);
    void SetMinDoubleValue(double dVal);
    void SetMaxIntValue(int iVal);
    void SetMaxDoubleValue(double dVal);
    int GetMinIntValue();
    double GetMinDoubleValue();
    int GetMaxIntValue();
    double GetMaxDoubleValue();

    bool IsMinValueSet(){ return m_bMinSet; }
    bool IsMaxValueSet(){ return m_bMaxSet; }

    void SetChoices(vector<string> choices){ m_Choices = choices; }
    vector<string> GetChoices(){ return m_Choices; }

    char* m_ParamName;
    ParamType m_ParamType;
    union ParamValue
    {
        int iValue;
        double dValue;
        bool bValue;
        char* szValue;
    }m_ParamValue;
    ControlTypes m_iControlType;
    string m_strLabel;

    bool m_bMinSet;
    bool m_bMaxSet;
    union MinParamValue
    {
        int iMinValue;
        double dMinValue;
    }m_MinParamValue;
    union MaxParamValue
    {
        int iMaxValue;
        double dMaxValue;
    }m_MaxParamValue;
    vector<string> m_Choices;
};

typedef map<string, std::shared_ptr<InstrOptions> > TStrInstrOpt;
class InstrSpecOptions;
class InstrSpecOptionsDB
{
    friend class InstrSpecOptions;
protected:
    void SetIntValue(string ParName, int iValue);
    void SetDoubleValue(string ParName, double dValue);
    void SetBoolValue(string ParName, bool bValue);
    void SetStringValue(string ParName, string szValue);

    bool GetIntValue(string ParName, int& iValue);
    bool GetDoubleValue(string ParName, double& dValue);
    bool GetBoolValue(string ParName, bool& bValue);
    bool GetCharValue(string ParName, string& szValue);

    void CreateParameter(string strParameter);

    vector<string> GetParameters();
    string GetParameterLabel(string strParameter);
    ControlTypes GetParameterControlType(string strParameter);

    void SetParameterLabel(string strParameter, string strLabel);
    void SetParameterControlType(string strParameter, ControlTypes type);

    void SetMinIntValue(string strParameter, int iVal);
    void SetMinDoubleValue(string strParameter, double dVal);
    void SetMaxIntValue(string strParameter, int iVal);
    void SetMaxDoubleValue(string strParameter, double dVal);
    int GetMinIntValue(string strParameter);
    double GetMinDoubleValue(string strParameter);
    int GetMaxIntValue(string strParameter);
    double GetMaxDoubleValue(string strParameter);

    bool IsMinValueSet(string strParameter);
    bool IsMaxValueSet(string strParameter);

    void SetChoices(string strParameter, vector<string> choices);
    vector<string> GetChoices(string strParameter);

private:
    TStrInstrOpt m_mapInstrOptions;
};

typedef map<string, InstrSpecOptionsDB*> TStrInstrSpecOptDB;

class InstrSpecOptions
{
public:
    ~InstrSpecOptions();

    void SetIntValue(string instrName, string ParName, int iValue);
    void SetDoubleValue(string instrName, string ParName, double dValue);
    void SetBoolValue(string instrName, string ParName, bool bValue);
    void SetStringValue(string instrName, string ParName, string strValue);

    bool GetIntValue(string instrName, string ParName, int& iValue);
    bool GetDoubleValue(string instrName, string ParName, double& dValue);
    bool GetBoolValue(string instrName, string ParName, bool& bValue);
    bool GetCharValue(string instrName, string ParName, string& strValue);

    vector<string> GetInstruments();

    vector<string> GetParameters(string strInstrName);
    string GetParameterLabel(string strInstrName, string strParameter);
    ControlTypes GetParameterControlType(string strInstrName, string strParameter);

    int GetMinIntValue(string strInstrName, string strParameter);
    double GetMinDoubleValue(string strInstrName, string strParameter);
    int GetMaxIntValue(string strInstrName, string strParameter);
    double GetMaxDoubleValue(string strInstrName, string strParameter);

    bool IsMinValueSet(string strInstrName, string strParameter);
    bool IsMaxValueSet(string strInstrName, string strParameter);

    vector<string> GetChoices(string strInstrName, string strParameter);

    void ReadInstrSpecOptions();
protected:
    void SetParameter(string instrName, string ParName);

    void SetParameterLabel(string strInstrName, string strParameter, string strLabel);
    void SetParameterControlType(string strInstrName, string strParameter, ControlTypes type);

    void SetMinIntValue(string strInstrName, string strParameter, int iVal);
    void SetMinDoubleValue(string strInstrName, string strParameter, double dVal);
    void SetMaxIntValue(string strInstrName, string strParameter, int iVal);
    void SetMaxDoubleValue(string strInstrName, string strParameter, double dVal);
    void SetChoices(string strInstrName, string strParameter, vector<string> choices);

    void Init();
    int LoadInstrSpecXmlFile(const char* fileName);
    void processChildNode(const XmlParser::TagList &tagList, const char* strNodeName); 
    XmlParser::TagSection* findSection(XmlParser::TagSection *secTag, const char* secName);
    void GetRows(XmlParser::TagSection *secTag);
    void parseRow(XmlParser::TagSection *secTag);
    void processRowData(XmlParser::TagSection *secTag);
private:
    TStrInstrSpecOptDB m_TStrInstrSpecOptDB;
    Cosmos::Mutex m_cs;
    string m_strNextCellValue;
    ControlTypes m_CurrRowCtrlType;
    string m_sInstrName;
    string m_sParName;
    vector<string> m_Choices;
    bool m_bWriteChoices;
};

#endif //INSTROPTDB_H
