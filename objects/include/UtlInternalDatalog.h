#pragma once

namespace UTL { class DatalogBaseUserData; }
namespace LTXC
{
    namespace Datalog
    {
        struct InternalHandler
        {
            virtual ~InternalHandler() {}

            // start of test
            virtual void startOfTest() {}
            // end of test
            virtual void endOfTest() {}
            // summary
            virtual void summary() {}
            // everything else
            virtual void doAction(const char *, UTL::DatalogBaseUserData const *, bool) {}
        };

        void InstallInternalHandler(InternalHandler * ptr);
        void UninstallInternalHandler(InternalHandler * ptr);
    }
}