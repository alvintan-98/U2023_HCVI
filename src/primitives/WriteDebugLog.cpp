#include "WriteDebugLog.h"
#include "exec_io.hxx"
#include "mtplib/evxio_types.h"
#include <TestProg.hxx>

#include <sstream>
#include "boost/algorithm/string.hpp"

namespace {
    #define GET_HW_IO() ( get_execfp(IO_SOURCE::IO_HWT, stdout) )

    std::string GetIndenter(stgcore::DebugLog::IndentionLevel indent)
    {
        return std::string(static_cast<int>(indent) * 4, ' ');
    }

    std::string ParseFinalString(std::string const& message, stgcore::DebugLog::IndentionLevel indent)
    {
        std::stringstream rval;
        std::string indenter = GetIndenter(indent);
        std::vector<std::string> splitStrings {};

        boost::split(splitStrings, message, boost::is_any_of("\n"));
        int cutOff = (splitStrings.size() - 1);
        for (int ii = 0; ii < splitStrings.size(); ++ii)
        {
            std::string splitString = splitStrings[ii];
            if (splitString.empty() && ii != cutOff)
                rval << "\n"; // Just an additional new line
            else if (!splitString.empty())
                rval << indenter << splitString << "\n";
        }

        return rval.str();
    }
}

namespace stgcore { namespace DebugLog {
    bool WriteDebugLog(std::string const& message, IndentionLevel indent)
    {
        // Handle check to see if "Debug" is set up in optool -> I/O Streams
        // Return "true" to signify that call is successful
        if (!EV_CURTP->GetDebugLogEnable())
            return true;

        auto ioStream = GET_HW_IO();
        // If failure occurs, handle the EV_WARNING0 error message from caller function
        if (!ioStream)
            return false;

        std::string finalString = ParseFinalString(message, indent);
        fputs(finalString.c_str(), ioStream);
        return true;
    }
}}
