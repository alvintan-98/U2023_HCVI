#ifndef CSCTstExecReloadFixtureCal_h_included
#define CSCTstExecReloadFixtureCal_h_included

#include "TstExecCmd.h"

class CSCTstExecReloadFixtureCal : public CSCTstExecCmd
{
public:
    CSCTstExecReloadFixtureCal();
    virtual ~CSCTstExecReloadFixtureCal();

    CSC::DMD::CSCCommandStatus execute(std::vector <std::string> &argv,
        void *result);

    void checkValid(std::vector <std::string> &argv);

    std::string const &getKeyword() const;

    CSC::DMD::CSCHelp_type getHelpType() const;
    std::string const &getHelpMsg() const;
    std::string const &getUsage() const;

private:
    static std::string const m_keyword;
    static std::string const m_helpMsg;
    static std::string const m_usage;
};

#endif //#ifndef CSCTstExecReloadFixtureCal_h_included
