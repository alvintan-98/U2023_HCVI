#include "DatalogManagerImpl.h"
#include "ProgramSessionImpl.h"
#include "evxa/MutexSupport.hxx"
#include "common.h"
#include <sstream>
#include <cstring>

using namespace std;
using namespace LTXC;


extern ProgramControl* programControl;
extern int32_t         dtalogIndex;

namespace {
    const int DisplayExpression = 0;
    const int DisplayValue      = 1;

    const int ExpressionColumn = 0;
    const int ImmediateColumn  = 1;
    const int BufferedColumn   = 2;

    void validateIndex(int32_t index)
    {
        if (index < 0 || index >= MAX_DATALOG_NUMBER)
            throw runtime_error("Invalid Index parameter");
    }
}

DatalogManagerImpl::DatalogManagerImpl()
{
}

DatalogManagerImpl::~DatalogManagerImpl()
{
    // There is no need to delete the impls pointers. They are owned by the
    // server and will get deleted when the server goes away.
}


vector<string> DatalogManagerImpl::GetDatalogMethods()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int count = programControl->getNumDatalogFormats();
    throwIfStatusNotOk(programControl);

    vector<string> dlogFormats;

    for (int i = 0; i < count; ++i)
    {
        string format = programControl->getDatalogFormat(i);
        throwIfStatusNotOk(programControl);

        dlogFormats.push_back(format);
    }
    return dlogFormats;
}


void DatalogManagerImpl::SetDatalogFilter(LTXC::Uxi::DatalogFilter Filter)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setDatalog(convertUxiToEvxa(Filter));
    throwIfStatusNotOk(programControl);
}

LTXC::Uxi::DatalogFilter DatalogManagerImpl::GetDatalogFilter()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    LTXC::Uxi::DatalogFilter flt = convertEvxaToUxi(programControl->getDatalog());

    throwIfStatusNotOk(programControl);
    return flt;
}

void DatalogManagerImpl::SetScanFailcount(int32_t Failcount)
{
#if UNISON_RELEASE >= 520
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stringstream str;
    str << Failcount;

    programControl->setScanFailcount(str.str().c_str());
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


int32_t DatalogManagerImpl::GetScanFailcount()
{
#if UNISON_RELEASE >= 520
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    const char* failCount = programControl->getScanFailcount();

    throwIfStatusNotOk(programControl);
    return atoi(failCount);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void DatalogManagerImpl::SetAfterFailcount(int32_t Failcount)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stringstream str;
    str << Failcount;

    programControl->setAfterFailcount(str.str().c_str());
    throwIfStatusNotOk(programControl);
}


void DatalogManagerImpl::SetFunctionFailcount(int32_t Failcount)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stringstream str;
    str << Failcount;

    programControl->setFunctionFailcount(str.str().c_str());
    throwIfStatusNotOk(programControl);
}


int32_t DatalogManagerImpl::GetFunctionFailcount()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    const char* failCount = programControl->getFunctionFailcount();

    throwIfStatusNotOk(programControl);
    return atoi(failCount);
}

bool DatalogManagerImpl::GetCollectTestSummaryInfo()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    const char* expr_value = programControl->getExpression("TestProgData.CollectTestSummaryInfo", EVX_SHOW_VALUE);

    throwIfStatusNotOk(programControl);

    if (expr_value && strcmp(expr_value, "TRUE") == 0)
        return true;

    return false;
}

void DatalogManagerImpl::SetCollectTestSummaryInfo(bool CollectSummaryInfo)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setExpression("TestProgData.CollectTestSummaryInfo",
                                  CollectSummaryInfo ? "TRUE" : "FALSE");

    throwIfStatusNotOk(programControl);
}

LTXC::Uxi::DatalogSetup DatalogManagerImpl::GetSetup(int32_t index)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    LTXC::Uxi::DatalogSetup setup;

    // Method and Mode

    string expr  = safeString(programControl->getDatalogString(index, ImmediateColumn, DisplayExpression));
    string value = safeString(programControl->getDatalogString(index, ImmediateColumn, DisplayValue));

    if (!expr.empty())
    {
        setup.method = {true, value, expr, "", value};
        setup.mode   = Uxi::DatalogMode::Immediate;
    }
    else
    {
        expr  = programControl->getDatalogString(index, BufferedColumn, DisplayExpression);
        value = programControl->getDatalogString(index, BufferedColumn, DisplayValue);

        setup.method = {true, value, expr, "", value};
        setup.mode   = Uxi::DatalogMode::Buffered;
    }

    // EnableExpression

    expr = programControl->getDatalogString(index, ExpressionColumn, DisplayExpression);
    if (expr.empty())
        expr = "(Default)";

    value = programControl->getDatalogString(index, ExpressionColumn, DisplayValue);
    if (value.empty())
        value = "(Default)";

    setup.enableExpression = {true, value, expr, "", value};

    // Type and SampleFrequency

    setup.type            = GetType(index);
    setup.sampleFrequency = stoi(GetSampleFrequency(index));

    // TestId

    expr               = programControl->getTestIdForStream(index, DisplayExpression);
    value              = programControl->getTestIdForStream(index, DisplayValue);
    setup.testIdFilter = {true, value, expr, "", value};

    // FileFrequency

    expr                = programControl->getDatalogFileFreq(index, DisplayExpression);
    value               = programControl->getDatalogFileFreq(index, DisplayValue);
    setup.fileFrequency = {true, value, expr, "", value};

    // FileDestination

    expr                  = programControl->getDatalogFileDestination(index, DisplayExpression);
    value                 = programControl->getDatalogFileDestination(index, DisplayValue);
    setup.fileDestination = {true, value, expr, "", value};

    setup.attributes = GetAttributes(index);

    throwIfStatusNotOk(programControl);
    return setup;
}


void DatalogManagerImpl::SetTestIdFilter(int32_t index, string&& Expression)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    programControl->setTestIdForStream(index, Expression.c_str());
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetTestIdFilter(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string expr = programControl->getTestIdForStream(index, static_cast<int>(DisplayMode));
    throwIfStatusNotOk(programControl);
    return expr;
}

void DatalogManagerImpl::SetFileDestination(int32_t index, string&& Expression)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    programControl->setDatalogFileDestination(index, Expression.c_str());
    programControl->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE"); // Flag Ghost to update destination
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetFileDestination(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string fDest = programControl->getDatalogFileDestination(index, static_cast<int>(DisplayMode));

    throwIfStatusNotOk(programControl);
    return fDest;
}

void DatalogManagerImpl::SetFileFrequency(int32_t index, string&& Expression)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    programControl->setDatalogFileFreq(index, Expression.c_str());
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetFileFrequency(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string fFreq = programControl->getDatalogFileFreq(index, static_cast<int>(DisplayMode));

    throwIfStatusNotOk(programControl);
    return fFreq;
}


void DatalogManagerImpl::SetMethod(int32_t index, string&& MethodName)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string immediate = safeString(programControl->getDatalogString(index, ImmediateColumn, DisplayExpression));
    // if there was already a method in the immediate column overwrite it with the new value
    if (!immediate.empty())
        programControl->setDatalogString(index, ImmediateColumn, MethodName.c_str());
    // otherwise write the value into the buffered column, either it's a newly set column or we are overriting a buffered column
    else
        programControl->setDatalogString(index, BufferedColumn, MethodName.c_str());

    programControl->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE"); // Flag Ghost to update destination
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetMethod(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    // Check both columns for a value
    string rval = safeString(programControl->getDatalogString(index, BufferedColumn, static_cast<int>(DisplayMode)));
    if (rval.empty())
        rval = programControl->getDatalogString(index, ImmediateColumn, static_cast<int>(DisplayMode));
    throwIfStatusNotOk(programControl);

    return rval;
}

void DatalogManagerImpl::SetMode(int32_t index, LTXC::Uxi::DatalogMode Mode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    // get the current settings in the buffered/immediate columns
    string buffered  = safeString(programControl->getDatalogString(index, BufferedColumn, DisplayExpression));
    string immediate = safeString(programControl->getDatalogString(index, ImmediateColumn, DisplayExpression));
    // If we have a value in immediate and we are changing modes to buffered, set the method into the buffered
    // column and clear the immediate column
    if (Mode == Uxi::DatalogMode::Buffered && !immediate.empty())
    {
        programControl->setDatalogString(index, BufferedColumn, immediate.c_str());
        programControl->setDatalogString(index, ImmediateColumn, "");
    }
    // If we have a value in buffered and we are changing modes to immediate, set the method into the immediate
    // column and clear the buffered column
    else if (Mode == Uxi::DatalogMode::Immediate && !buffered.empty())
    {
        programControl->setDatalogString(index, BufferedColumn, "");
        programControl->setDatalogString(index, ImmediateColumn, buffered.c_str());
    }

    programControl->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE"); // Flag Ghost to update destination
    throwIfStatusNotOk(programControl);
}

LTXC::Uxi::DatalogMode DatalogManagerImpl::GetMode(int32_t index)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    // default to buffered
    LTXC::Uxi::DatalogMode rval = Uxi::DatalogMode::Buffered;

    // if there is a method in the immediate column, return immediate
    string expr = safeString(programControl->getDatalogString(index, ImmediateColumn, DisplayExpression));
    if (!expr.empty())
        rval = Uxi::DatalogMode::Immediate;
    throwIfStatusNotOk(programControl);
    return rval;
}

void DatalogManagerImpl::SetEnable(int32_t index, string&& Expression)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    programControl->setDatalogString(index, ExpressionColumn,
                                     (Expression == "(Default)" ? 0 : Expression.c_str()));
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetEnable(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string rval = programControl->getDatalogString(index, ExpressionColumn, static_cast<int>(DisplayMode));
    if (rval.empty())
        rval = "(Default)";
    throwIfStatusNotOk(programControl);
    return rval;
}

void DatalogManagerImpl::SetSampleFrequency(int32_t index, string&& Frequency)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    programControl->setSampleFreqForStream(index, Frequency.c_str());
    throwIfStatusNotOk(programControl);
}

string DatalogManagerImpl::GetSampleFrequency(int32_t index)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string freq = programControl->getSampleFreqForStream(index);

    throwIfStatusNotOk(programControl);
    return freq;
}

void DatalogManagerImpl::SetType(int32_t index, LTXC::Uxi::DatalogType Type)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string strType("ILQA");
    switch (Type)
    {
    case LTXC::Uxi::DatalogType::InlineQA:
        strType.assign("ILQA");
        break;
    case LTXC::Uxi::DatalogType::Production:
        strType.assign("Production");
        break;
    }

    programControl->setDatalogType(index, strType.c_str());
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

LTXC::Uxi::DatalogType DatalogManagerImpl::GetType(int32_t index)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    string strType = programControl->getDatalogType(index);
    throwIfStatusNotOk(programControl);

    // Following the old EAL logic.  If the string is null or empty, default to Production
    LTXC::Uxi::DatalogType type = LTXC::Uxi::DatalogType::Production;
    if (strType.compare("Production") == 0)
    {
        type = LTXC::Uxi::DatalogType::Production;
    }
    else if (strType.compare("ILQA") == 0 || strType.compare("Inline QA") == 0) // "Inline QA", for cex - "ILQA"
    {
        type = LTXC::Uxi::DatalogType::InlineQA;
    }
    return type;

#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void DatalogManagerImpl::SetAttribute(int32_t index, string&& Name, bool Value)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    int numAttr = programControl->getNumDatalogAttributes(index);
    throwIfStatusNotOk(programControl);

    for (int i = 0; i < numAttr; ++i)
    {
        const char* pValue = programControl->getDlogAttributeString(index, i);
        if ((Name.compare(0, Name.length(), pValue, Name.length()) == 0)
            && (pValue[Name.length()] == ':'))
        {
            programControl->setDlogAttribute(index, i, Value);
            throwIfStatusNotOk(programControl);
            return;
        }
    }

    throw runtime_error("Error: DatalogSession::SetAttribute - no attribute found with the name: " + Name);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

vector<LTXC::Uxi::NamedBool> DatalogManagerImpl::GetAttributes(int32_t index)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // throw runtime_error if index out of bounds
    validateIndex(index);

    int numAttr = programControl->getNumDatalogAttributes(index);
    throwIfStatusNotOk(programControl);

    vector<LTXC::Uxi::NamedBool> attributes(numAttr);
    for (int i = 0; i < numAttr; ++i)
    {
        const char* pValue = programControl->getDlogAttributeString(index, i);
        throwIfStatusNotOk(programControl);

        const char* pChar = strchr(pValue, ':');
        if (pChar != NULL)
        {
            attributes[i].name.assign(pValue, pChar - pValue);
            if (strcmp(pChar + 1, "Enabled") == 0)
                attributes[i].value = true;
            else if (strcmp(pChar + 1, "Disabled") == 0)
                attributes[i].value = false;
            else
                throw runtime_error("Error: DatalogManagerImpl::GetAttributes- Unknown boolean value");
        }
        else
            throw runtime_error("Error: DatalogManagerImpl::GetAttributes- Delimiter ':' is absent");
    }

    return attributes;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}
