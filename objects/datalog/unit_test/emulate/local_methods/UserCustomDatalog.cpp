#include "UserCustomDatalog.h"
#include <Unison.h>

using namespace User_Datalog;

DATALOG_METHOD_CLASS(UserCustomDatalog);

UserCustomDatalog::
UserCustomDatalog() : UTL_Datalog::UnisonDatalog()
{
    RegisterEvent<UserCustomDatalog, SummaryData, DatalogSummaryInfo>(UTL_Datalog::SummaryData::GetEventName(), false);
}

UserCustomDatalog::
~UserCustomDatalog()
{
}

SummaryData::
SummaryData(UTL_Datalog::UnisonDatalog &parent, const DatalogSummaryInfo* sdata): UTL_Datalog::SummaryData(parent, sdata)
{
}

SummaryData::
~SummaryData()
{
}

void SummaryData::
FormatASCII(bool fail_only_mode, std::ostream &output)
{
    FormatASCIIHeader(fail_only_mode, output);
    if (GetASCIIShortSummary() == false) {
        FormatASCIITSR(fail_only_mode, output);
        FormatASCIIBin(fail_only_mode, output);
    }
    FormatASCIIPart(fail_only_mode, output);
}
