#include "CSCTstExecUtLog.h"
#include "CscDmd.h"
#include "CSCTstExecException.h"
#include "OutputImpl.h"
#include <unistd.h>
#include <errno.h>

using namespace CSC::DMD;
using namespace std;

CSCTstExecUtLog::CSCTstExecUtLog() :
m_file(NULL)
{
}

CSCTstExecUtLog::~CSCTstExecUtLog()
{
	if(m_file)
		fclose(m_file);
}

CSCCommandStatus CSCTstExecUtLog::execute(vector <string> &argv, void *result)
{
	string currJobDir = cscExec->Job()->getJobDirectory();

	if(argv[1]=="CTRL" && argv[2]=="LOADJOB" && m_strJobDirectory != currJobDir)
	{
		if(m_file)
			fclose(m_file);

		m_strJobDirectory = currJobDir;

		char fileName[1024];
		char strDateTime[17];
		time_t ltime;
		struct tm* stime;
	
		time(&ltime);
                tm t;
		stime = localtime_r(&ltime, &t);
		strftime(strDateTime, 16, "%Y%m%d_%H%M%S", stime);
	
		sprintf(fileName, "%s/curiutlog/%s_%s", m_strJobDirectory.c_str(), getenv("HOST"), strDateTime);
	
		m_file = fopen(fileName, "w+");

		if(!m_file)
			return EVENT_FAIL;

		fprintf(m_file, "IMA_NUMHEADS %s\n", getenv("IMA_NUMHEADS"));
		fprintf(m_file, "IMA_TESTHEAD %s\n", getenv("IMA_TESTHEAD"));
	}

	if(!m_file)
		return EVENT_FAIL;

	//cout << "\nUT_log::execute()\n" << endl;
	if(argv[1]=="PROG") 
	{
		stringstream cmdTesthead;
		unsigned long serialNumber= cscExec->Datalog()->getSerialNumber();
		vector<unsigned long> siteList;
		cscExec->Sites()->getActive(siteList);
		serialNumber -= siteList.size();
		cmdTesthead << "PROG run";

		for(unsigned int i=0; i < siteList.size(); i++) 
			cmdTesthead <<  " " << serialNumber++;

		cmdTesthead << endl;
		fprintf(m_file, cmdTesthead.str().c_str());
		CSCOutputImpl::getInstance()->output(csc::Warning_T, cmdTesthead.str().c_str());
	}
	else if ( argv[1]=="CTRL" ) 
	{
		if ( argv[2]=="LOADJOB" )
		{
			fprintf(m_file, "CTRL LOADJOB %s\n", currJobDir.c_str());
			CSCOutputImpl::getInstance()->output(csc::Warning_T, "CTRL LOADJOB %s\n", currJobDir.c_str());

			vector<unsigned long> siteList;
			cscExec->Sites()->getActive(siteList);
			fprintf(m_file, "SITES %d\n", siteList.size());
			CSCOutputImpl::getInstance()->output(csc::Warning_T, "SITES %d\n", siteList.size());
		}
		else
		{
			for(unsigned int i=1; i < argv.size(); i ++)
			{
				const char *space = i == 1 ? "" : " ";
				fprintf(m_file, "%s%s", space, argv[i].c_str());
				CSCOutputImpl::getInstance()->output(csc::Warning_T, "%s%s", space, argv[i].c_str());
			}
			fprintf(m_file, "\n");
			CSCOutputImpl::getInstance()->output(csc::Warning_T, "\n");

			if ( (argv[2]=="CONT_STOP" || argv[2]=="STOP") && fflush(m_file))
			{
				char szError[1024];
				CSCOutputImpl::getInstance()->output(csc::Warning_T, "Error: fflush() is failed: %s\n", strerror_r(errno, szError, 1024));
			}
		}
	}
    return EVENT_OK;

}

void CSCTstExecUtLog::checkValid(vector <string> &argv)
{
}

std::string const &CSCTstExecUtLog::getKeyword() const
{
    return m_keyword;
}

CSCHelp_type CSCTstExecUtLog::getHelpType() const
{
    return GENERAL;
}

std::string const &CSCTstExecUtLog::getHelpMsg() const
{
    return m_helpMsg;
}

std::string  const &CSCTstExecUtLog::getUsage() const
{
    return m_usage;
}


string const CSCTstExecUtLog::m_keyword = "UtLog";
string const CSCTstExecUtLog::m_helpMsg = "run UtLog";
string const CSCTstExecUtLog::m_usage = "Usage: UtLog <log_string>";

