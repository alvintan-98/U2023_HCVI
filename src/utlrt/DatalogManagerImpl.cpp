
#include "DatalogManagerImpl.h"
#include "enVaccessLib.hxx"
#include "rtm.hxx"
#include "mtplib/enVaccessLib_Client.hxx"

using namespace std;
using namespace LTXC;

#define DEFAULT_EXPR_STRING "(Default)"

#define DL_EXPRESSION_COL 0
#define DL_IMMEDIATE_COL 1
#define DL_BUFFERED_COL 2

#define ProductionType "Production"
#define InlineQAType "Inline QA"

namespace {
    const int ExpressionColumn = 0;
    const int ImmediateColumn  = 1;
    const int BufferedColumn   = 2;

    int UxiDisplayModeEvxa(LTXC::Uxi::DatalogDisplayMode DisplayMode)
    {
        int val = 0;
        switch (DisplayMode)
        {
        case LTXC::Uxi::DatalogDisplayMode::Expression:
            val = 0;
            break;
        case LTXC::Uxi::DatalogDisplayMode::Value:
            val = 1;
            break;
        }
        return val;
    }
}

vector<string> DatalogManagerImpl::GetDatalogMethods()
{
    vector<string> methods;

    STS sts;
    int numDatalogFormats = EAL_get_num_dlog_format(sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    for (int i = 0; i < numDatalogFormats; ++i)
    {
        string method = EAL_get_dlog_format(i, sts);
        
        if (!sts.ok())
            throw runtime_error(string(sts.msg()));

        methods.push_back(method);
    }

    return methods;
}


void DatalogManagerImpl::SetDatalogFilter(LTXC::Uxi::DatalogFilter filter)
{
    EAL_set_datalog(EVX_Filter(filter));
}


LTXC::Uxi::DatalogFilter DatalogManagerImpl::GetDatalogFilter()
{
    return static_cast<LTXC::Uxi::DatalogFilter>(EAL_get_datalog());
}

void DatalogManagerImpl::SetScanFailcount(int32_t Failcount)
{
    stringstream str;
    str << Failcount;

    STS sts;
    EAL_set_scan_failcount (str.str().c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

int32_t DatalogManagerImpl::GetScanFailcount()
{
    STS sts;
    const char *rval = 0;
    rval = EAL_get_scan_failcount(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return atoi(rval);
}

void DatalogManagerImpl::SetAfterFailcount(int32_t Failcount)
{
    stringstream str;
    str << Failcount;

    STS sts;
    EAL_set_after_failcount(str.str().c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void DatalogManagerImpl::SetFunctionFailcount(int32_t Failcount)
{
    stringstream str;
    str << Failcount;

    STS sts;
    EAL_set_function_failcount(str.str().c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

int32_t DatalogManagerImpl::GetFunctionFailcount()
{
    STS sts;
    const char *rval = 0;
    rval = EAL_get_function_failcount(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return atoi(rval);
}

bool DatalogManagerImpl::GetCollectTestSummaryInfo()
{
    STS sts;

    const char *expr_value;
    EAL_get_expression( "TestProgData.CollectTestSummaryInfo", ev_ShowValue, expr_value, sts );

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    if (expr_value && strcmp(expr_value, "TRUE") == 0)
        return true;

    return false;
}

void DatalogManagerImpl::SetCollectTestSummaryInfo(bool CollectSummaryInfo)
{
    STS sts;

    if (CollectSummaryInfo)
        EAL_set_expression( "TestProgData.CollectTestSummaryInfo", "TRUE", sts );
    else
        EAL_set_expression( "TestProgData.CollectTestSummaryInfo", "FALSE", sts );

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

LTXC::Uxi::DatalogSetup DatalogManagerImpl::GetSetup(int32_t index)
{
    LTXC::Uxi::DatalogSetup datalogSetup;

    // Method and Mode
    STS    sts;
    string expr  = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
    string value = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Value), sts);
    if (!expr.empty())
    {
        datalogSetup.method = {true, value, expr, "", value};
        datalogSetup.mode   = Uxi::DatalogMode::Immediate;
    }
    else
    {
        expr                = EAL_get_datalog_string(index, BufferedColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
        value               = EAL_get_datalog_string(index, BufferedColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Value), sts);
        datalogSetup.method = {true, value, expr, "", value};
        datalogSetup.mode   = Uxi::DatalogMode::Buffered;
    }

    // Enable expression (Dlog filter)
    expr  = EAL_get_datalog_string(index, ExpressionColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
    value = EAL_get_datalog_string(index, ExpressionColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Value), sts);
    if (expr.empty())
        expr = DEFAULT_EXPR_STRING;
    if (value.empty())
        value = DEFAULT_EXPR_STRING;
    datalogSetup.enableExpression = {true, value, expr, "", value};

    // Type and SampleFrequency
    datalogSetup.type            = GetType(index);
    datalogSetup.sampleFrequency = stoi(GetSampleFrequency(index));

    // Test ID Filter
    expr                      = GetTestIdFilter(index, LTXC::Uxi::DatalogDisplayMode::Expression);
    value                     = GetTestIdFilter(index, LTXC::Uxi::DatalogDisplayMode::Value);
    datalogSetup.testIdFilter = {true, value, expr, "", value};

    // File Frequency
    expr                       = GetFileFrequency(index, LTXC::Uxi::DatalogDisplayMode::Expression);
    value                      = GetFileFrequency(index, LTXC::Uxi::DatalogDisplayMode::Value);
    datalogSetup.fileFrequency = {true, value, expr, "", value};

    // File Destination
    expr                         = GetFileDestination(index, LTXC::Uxi::DatalogDisplayMode::Expression);
    value                        = GetFileDestination(index, LTXC::Uxi::DatalogDisplayMode::Value);
    datalogSetup.fileDestination = {true, value, expr, "", value};

    // Attributes
    datalogSetup.attributes = GetAttributes(index);

    return datalogSetup;
}

void DatalogManagerImpl::SetTestIdFilter(int32_t index, string&& Expression)
{
    STS sts;

    EAL_set_testid_filter(index, Expression.c_str(), sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}


string DatalogManagerImpl::GetTestIdFilter(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    STS sts;

    string retVal = EAL_get_testid_filter(index, UxiDisplayModeEvxa(DisplayMode), sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return retVal;
}


void DatalogManagerImpl::SetFileDestination(int32_t index, string&& Expression)
{
    STS sts;
    EAL_set_dlg_file_destination(index, Expression.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    // update datalog connections
    EAL_set_datalog_string ( -1, EVX_UpdateOutput, nullptr, sts); // EV_Command(EXEC_DLMID_CHANGE ) / EV_Command(EXEC_OUTPUT_CHANGE)
}

string DatalogManagerImpl::GetFileDestination(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    STS    sts;
    string retVal = EAL_get_dlg_file_destination(index, UxiDisplayModeEvxa(DisplayMode), sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return retVal;
}

void DatalogManagerImpl::SetFileFrequency(int32_t index, string&& Expression)
{
    STS sts;
    EAL_set_dlg_file_frequency(index, Expression.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

string DatalogManagerImpl::GetFileFrequency(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    STS    sts;
    string strFileFreq(EAL_get_dlg_file_frequency(index, UxiDisplayModeEvxa(DisplayMode), sts));
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return strFileFreq;
}

void DatalogManagerImpl::SetMethod(int32_t index, string&& Expression)
{
    STS    sts;
    string immediate = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
    if (!immediate.empty())
        EAL_set_datalog_string(index, ImmediateColumn, Expression.c_str(), sts);
    else
        EAL_set_datalog_string(index, BufferedColumn, Expression.c_str(), sts);

    // update datalog connections
    EAL_set_datalog_string ( -1, EVX_UpdateOutput, nullptr, sts); // EV_Command(EXEC_DLMID_CHANGE ) / EV_Command(EXEC_OUTPUT_CHANGE)
}

string DatalogManagerImpl::GetMethod(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    STS    sts;
    string retVal = EAL_get_datalog_string(index, BufferedColumn, UxiDisplayModeEvxa(DisplayMode), sts);
    if (retVal.empty())
        retVal = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(DisplayMode), sts);
    return retVal;
}


void DatalogManagerImpl::SetSampleFrequency(int32_t index, string&& Frequency)
{
    STS sts;
    EAL_set_sample_freq_for_dlog(index, Frequency.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

string DatalogManagerImpl::GetSampleFrequency(int32_t index)
{
    STS    sts;
    string retVal = EAL_get_sample_freq_for_dlog(index, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return retVal;
}

void DatalogManagerImpl::SetType(int32_t index, LTXC::Uxi::DatalogType Type)
{
    string strType;
    switch (Type)
    {
    case LTXC::Uxi::DatalogType::InlineQA:
        strType.assign(InlineQAType);
        break;
    case LTXC::Uxi::DatalogType::Production:
        strType.assign(ProductionType);
        break;
    }
    STS sts;
    EAL_set_dlg_type(index, strType.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

LTXC::Uxi::DatalogType DatalogManagerImpl::GetType(int32_t index)
{
    // Following the old EAL logic.  If the string is null or empty, default to Production
    LTXC::Uxi::DatalogType Type = LTXC::Uxi::DatalogType::Production;
    STS                    sts;
    const char*            strType = EAL_get_dlg_type(index, sts);
    // cout << "GetType" << strType << endl;
    if (strType && strType[0] != '\0')
    {
        if (strcmp(strType, InlineQAType) == 0)
        {
            Type = LTXC::Uxi::DatalogType::InlineQA;
        }
        else if (strcmp(strType, ProductionType) == 0)
        {
            Type = LTXC::Uxi::DatalogType::Production;
        }
    }

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return Type;
}

void DatalogManagerImpl::SetAttribute(int32_t index, std::string&& Name, bool Value)
{
    STS sts;
    int numAttr = EAL_get_num_dlog_attributes(index, sts);
    for (int idx = 0; idx < numAttr; ++idx)
    {
        const char* pValue = EAL_get_dlog_attribute_string(index, idx, sts);
        if ((Name.compare(0, Name.length(), pValue, Name.length()) == 0) && (pValue[Name.length()] == ':'))
        {
            EAL_set_dlog_attribute(index, idx, Value, sts);
            return;
        }
    }

    throw runtime_error("Error: DatalogManagerImpl::SetAttribute - no attribute found with the name: " + Name);
}

vector<LTXC::Uxi::NamedBool> DatalogManagerImpl::GetAttributes(int32_t index)
{
    STS sts;
    int numAttr = EAL_get_num_dlog_attributes(index, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    vector<LTXC::Uxi::NamedBool> attributes(numAttr);
    for (int i = 0; i < numAttr; ++i)
    {
        const char* pValue = EAL_get_dlog_attribute_string(index, i, sts);
        if (!sts.ok())
            throw runtime_error(string(sts.msg()));

        const char* pChar = strchr(pValue, ':');
        if (pChar != NULL)
        {
            attributes[i].name.assign(pValue, pChar - pValue);
            if (strcmp(pChar + 1, "Enabled") == 0)
                attributes[i].value = true;
            else if (strcmp(pChar + 1, "Disabled") == 0)
                attributes[i].value = false;
            else
                throw runtime_error("Error: DatalogManagerImpl::GetAttributes() - Unknown boolean value");
        }
        else
            throw runtime_error("Error: DatalogManagerImpl::GetAttributes() - Delimiter ':' is absent");
    }
    return attributes;
}

void DatalogManagerImpl::SetMode(int32_t index, LTXC::Uxi::DatalogMode Mode)
{
    // get the current settings in the buffered/immediate columns
    STS    sts;
    string buffered  = EAL_get_datalog_string(index, BufferedColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
    string immediate = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);

    // If we have a value in immediate and we are changing modes to buffered, set the method into the buffered
    // column and clear the immediate column
    if (Mode == Uxi::DatalogMode::Buffered && !immediate.empty())
    {
        EAL_set_datalog_string(index, BufferedColumn, immediate.c_str(), sts);
        EAL_set_datalog_string(index, ImmediateColumn, "", sts);
    }
    // If we have a value in buffered and we are changing modes to immediate, set the method into the immediate
    // column and clear the buffered column
    else if (Mode == Uxi::DatalogMode::Immediate && !buffered.empty())
    {
        EAL_set_datalog_string(index, BufferedColumn, "", sts);
        EAL_set_datalog_string(index, ImmediateColumn, buffered.c_str(), sts);
    }
    // update datalog connections
    EAL_set_datalog_string ( -1, EVX_UpdateOutput, nullptr, sts); // EV_Command(EXEC_DLMID_CHANGE ) / EV_Command(EXEC_OUTPUT_CHANGE)
}

LTXC::Uxi::DatalogMode DatalogManagerImpl::GetMode(int32_t index)
{
    // if there is a method in the immediate column, return immediate
    STS    sts;
    string expr = EAL_get_datalog_string(index, ImmediateColumn, UxiDisplayModeEvxa(Uxi::DatalogDisplayMode::Expression), sts);
    return (!expr.empty() ? Uxi::DatalogMode::Immediate : Uxi::DatalogMode::Buffered);
}

void DatalogManagerImpl::SetEnable(int32_t index, std::string&& Expression)
{
    STS sts;
    EAL_set_datalog_string(index, ExpressionColumn, (Expression == DEFAULT_EXPR_STRING ? 0 : Expression.c_str()), sts);
}

string DatalogManagerImpl::GetEnable(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    STS    sts;
    string rval = EAL_get_datalog_string(index, ExpressionColumn, UxiDisplayModeEvxa(DisplayMode), sts);
    return (rval.empty() ? DEFAULT_EXPR_STRING : rval);
}
