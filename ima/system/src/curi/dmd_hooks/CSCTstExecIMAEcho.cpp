#include "CSCTstExecIMAEcho.h"
#include "CscDmd.h"
#include "CSCTstExecException.h"
#include "OutputImpl.h"
#include <unistd.h>

using namespace CSC::DMD;
using namespace std;

CSCTstExecIMAEcho::CSCTstExecIMAEcho()
{
}

CSCTstExecIMAEcho::~CSCTstExecIMAEcho()
{
}

CSCCommandStatus CSCTstExecIMAEcho::execute(vector <string> &argv,
    void *result)
{
    CSCOutputImpl::getInstance()->output(csc::Warning_T,
        "%s\n", argv[1].c_str());
    return EVENT_OK;
}

void CSCTstExecIMAEcho::checkValid(vector <string> &argv)
{
    if (argv.size() != 2) {
        std::string cmdStr = getKeyword();
        CSCErrorExecInvalidArgsException e(
            "CSCTstExecIMAEcho::checkValid-Invalid args");
        e.setFormattedMessage(e.getFormat(), cmdStr.c_str(),
            getUsage().c_str());
        THROW_FORMAT(e);
    }
}

std::string const &CSCTstExecIMAEcho::getKeyword() const
{
    return m_keyword;
}

CSCHelp_type CSCTstExecIMAEcho::getHelpType() const
{
    return GENERAL;
}

std::string const &CSCTstExecIMAEcho::getHelpMsg() const
{
    return m_helpMsg;
}

std::string  const &CSCTstExecIMAEcho::getUsage() const
{
    return m_usage;
}

string const CSCTstExecIMAEcho::m_keyword =
    "IMAEcho";
string const CSCTstExecIMAEcho::m_helpMsg =
    "run IMAEcho";
string const CSCTstExecIMAEcho::m_usage =
    "Usage: IMAEcho <echo_string>";
