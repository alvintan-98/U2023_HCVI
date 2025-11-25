#include "EncryptionLogging.h"
#include "encryption/EncryptionInterface.h"
#include <unistd.h>
#include <pwd.h>
#include <boost/filesystem.hpp>
#include <sstream>
#include <TestProg.hxx>

namespace
{
    std::string getTime()
    {
        time_t now = time(NULL);
        char buffer[256];
        strftime(buffer, 100, "%a %b %d %H:%M:%S %Y", localtime(&now));
        return std::string(buffer);
    }

    std::string getUserName()
    {
        uid_t uid = geteuid ();
        struct passwd *pw = getpwuid (uid);
        if (pw)
            return std::string(pw->pw_name);
        return {};
    }
    std::string logPath;
    std::string unaPath;
}

namespace stgcore { namespace Encryption {

    void log(std::string const& message, bool addUnaPath)
    {
        
        if (logPath.empty())
        {
            if (boost::filesystem::exists("/opt/ltx/sys/node_data/ltx")) // on tester
                logPath = "/opt/ltx/sys/node_data/ltx/log/";
            else // in simulation
            {
                const std::string tester = getenv("LTX_TESTER")?:"";
                if (!tester.empty() && boost::filesystem::exists(boost::filesystem::path("/opt/ltx/testers") / tester))
                    logPath = "/opt/ltx/testers/" + tester + "/log/";
                else
                    logPath = "/tmp/";
            }
        }
        if (unaPath.empty())
            unaPath = std::string(EV_CURTP->GetAioDefaultFullFilename()?:"");
        std::stringstream content;
        if (boost::filesystem::exists(logPath + "encryption.log"))
        {
            std::unique_ptr<std::istream> fileIn;
            fileIn = stgcore::Encryption::CreateIStream(logPath + "encryption.log", stgcore::Encryption::StreamKey::Global);
            content << fileIn->rdbuf();
        }
        std::unique_ptr<std::ostream> fileOut = stgcore::Encryption::CreateOStream(logPath + "encryption.log", stgcore::Encryption::StreamKey::Global);
        *fileOut << content.str() <<  "["  << getTime() << "] " << getUserName() << " " << message << std::string(addUnaPath?unaPath:"") << "\n";
    }
}}

