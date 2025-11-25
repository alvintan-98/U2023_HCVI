#include "CSCTstExecReloadFixtureCal.h"
#include "CscDmd.h"
#include "CSCTstExecException.h"
#include <unistd.h>

using namespace CSC::DMD;
using namespace std;

CSCTstExecReloadFixtureCal::CSCTstExecReloadFixtureCal()
{
}

CSCTstExecReloadFixtureCal::~CSCTstExecReloadFixtureCal()
{
}

CSCCommandStatus CSCTstExecReloadFixtureCal::execute(vector <string> &argv, 
    void *result)
{
    CSCSystemInterface *system = cscTester->System();
    // fixture cal does not run in offline mode
    CSCTesterModes mode = system->getTesterMode();
    if (mode == TESTER_OFFLINE) {
        //simulate fixture cal, temp solution
        sleep(3);
        std::cout << "CSCTstExecReloadFixtureCal() does not run in"
            " TESTER_OFFLINE mode." << std::endl;
        return EVENT_OK;
    }
    
    // for all loaded DPIN signals (all sites), load fixture cal onto HW
    system->loadCal(argv[1]);
    
    return EVENT_OK;
}

void CSCTstExecReloadFixtureCal::checkValid(vector <string> &argv)
{
    if (argv.size() != 2) {
        std::string cmdStr = getKeyword();
        CSCErrorExecInvalidArgsException e(
            "CSCTstExecReloadFixtureCal::checkValid-Invalid args");
        e.setFormattedMessage(e.getFormat(), cmdStr.c_str(), 
            getUsage().c_str());
        THROW_FORMAT(e);
    }
}

std::string const &CSCTstExecReloadFixtureCal::getKeyword() const
{
    return m_keyword;
}

CSCHelp_type CSCTstExecReloadFixtureCal::getHelpType() const
{
    return GENERAL;
}

std::string const &CSCTstExecReloadFixtureCal::getHelpMsg() const
{
    return m_helpMsg;
}

std::string  const &CSCTstExecReloadFixtureCal::getUsage() const
{
    return m_usage;
}

string const CSCTstExecReloadFixtureCal::m_keyword = 
    "ReloadFixtureCal";
string const CSCTstExecReloadFixtureCal::m_helpMsg = 
    "run ReloadFixtureCal";
string const CSCTstExecReloadFixtureCal::m_usage = 
    "Usage: ReloadFixtureCal <fixture_cal_file_name.xml>";
