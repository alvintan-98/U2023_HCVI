#include <Unison.h>
#include <UnisonRITdb.h>
#include <RITdbWriters.h>

namespace User_RITdb {
    class UserCustomRITdb : public UTL_RITdb::UnisonRITdb {
    public:
        UserCustomRITdb();
        virtual ~UserCustomRITdb();
    };

    class SummaryRITdbData: public UTL_RITdb::SummaryRITdbData {
    public:
        SummaryRITdbData(UTL_RITdb::UnisonRITdb&, const DatalogSummaryInfo*);
        virtual ~SummaryRITdbData();

        virtual void Format (const char *format, bool fail_only_mode, std::ostream &output);
        void FormatCustom(UTL::RITWriterBase &writer);
    };
};

using namespace User_RITdb;

DATALOG_METHOD_CLASS(UserCustomRITdb);

UserCustomRITdb::
UserCustomRITdb() : UTL_RITdb::UnisonRITdb()
{
    RegisterEvent<UserCustomRITdb, SummaryRITdbData, DatalogSummaryInfo>(UTL_RITdb::SummaryRITdbData::GetEventName(), false);
}

UserCustomRITdb::
~UserCustomRITdb()
{
}

SummaryRITdbData::
SummaryRITdbData(UTL_RITdb::UnisonRITdb &parent, const DatalogSummaryInfo* sdata): UTL_RITdb::SummaryRITdbData(parent, sdata)
{
}

SummaryRITdbData::
~SummaryRITdbData()
{
}

void SummaryRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (FileClosingAfterSummary) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        FormatCustom(writer);
        UTL_RITdb::SummaryRITdbData::Format(format, fail_only_mode, output);
    }
}

void SummaryRITdbData::
FormatCustom(UTL::RITWriterBase &writer)
{
    int64_t run_info_eid = writer.GetEntityID("RUN_INFO");
    writer.Write(run_info_eid, 0, "UNIT_TEST_CUSTOM1", 23);
    writer.Write(run_info_eid, 0, "UNIT_TEST_CUSTOM2", "MyWhatever");
}

