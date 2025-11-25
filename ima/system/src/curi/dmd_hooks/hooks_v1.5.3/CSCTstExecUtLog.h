#ifndef CSCTstExecUtLog_h_included
#define CSCTstExecUtLog_h_included

#include <fcntl.h>
#include <vector>
#include <string>

#include "TstExecCmd.h"

class CSCTstExecUtLog : public CSCTstExecCmd
{
public:
    CSCTstExecUtLog();
    virtual ~CSCTstExecUtLog();

    CSC::DMD::CSCCommandStatus execute(std::vector <std::string> &argv, void *result);

    void checkValid(std::vector <std::string> &argv);

    std::string const &getKeyword() const;

    CSC::DMD::CSCHelp_type getHelpType() const;
    std::string const &getHelpMsg() const;
    std::string const &getUsage() const;

private:
    static std::string const m_keyword;
    static std::string const m_helpMsg;
    static std::string const m_usage;
	FILE* m_file;
	std::string m_strJobDirectory;
};

#endif //#ifndef CSCTstExecUtLog_h_included
