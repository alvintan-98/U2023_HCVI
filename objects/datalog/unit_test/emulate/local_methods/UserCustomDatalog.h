#pragma once

#include <UnisonDatalog.h>

namespace User_Datalog {
    class UserCustomDatalog : public UTL_Datalog::UnisonDatalog {
    public:
        UserCustomDatalog();
        virtual ~UserCustomDatalog();
    };

    class SummaryData: public UTL_Datalog::SummaryData {
    public:
        SummaryData(UTL_Datalog::UnisonDatalog&, const DatalogSummaryInfo*);
        virtual ~SummaryData();

        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
    };
};
