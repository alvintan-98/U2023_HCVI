#ifdef EMULATION_DEBUG_TEST
#include "stdafx.h"


#pragma warning (disable : 4786) // For Map/StdString warnings
#include <StdString.h>
#include <map>
#include <vector>

typedef std::map<CStdString, CStdString>	str2str;
typedef std::vector<CStdString>	strVec;
int vecPos = 0;
CStdString curCmd;



str2str cmdRes;
strVec steps;

void setupEmuTables(void);

bool first = true;


void setupEmuTables(void)
{
	cmdRes[">GetStatus"] = "0: 0 0 1 1";
	cmdRes[">BinMapDie"] = "";

	steps.push_back("0: 8 10 0 0");
	steps.push_back("0: 9 10 0 0");
	steps.push_back("0: 10 10 0 0");
	steps.push_back("703: End of wafer: StepNextDie");

	first = false;
}

int sussEmuWrite(char *cmd)
{
	if (first) setupEmuTables();
	char *p = strchr(cmd, ' ');
	if (p) { *p = '\0'; p++; }
	curCmd = cmd;

	TRACE1("Command: %s\n", curCmd.c_str());

	if (curCmd.CompareNoCase(">BinMapDie") == 0) { // grab the x/y for the response
		int c, r;
		sscanf(p, "%*d %d %d", &c, &r);
		CStdString res;
		res.Format("0: %d %d", c, r);
		cmdRes[">BinMapDie"] = res;
	}
	return curCmd.length();
}

int sussEmuRead(char *buf, int bufLen)
{
	bool getStep = false;
	int retSize = 0;
	if (first) setupEmuTables();

	if (curCmd.CompareNoCase(">StepFirstDie") == 0) {
		vecPos = 0;
		getStep = true;
	}
	else if (curCmd.CompareNoCase(">StepNextDie") == 0) getStep = true;

	if (getStep) {
		strcpy(buf, steps[vecPos].c_str());
		retSize = strlen(buf);
		vecPos++;
	}
	else {
		str2str::iterator iter;
		if ((iter = cmdRes.find(curCmd)) != cmdRes.end()) {
			strcpy(buf, iter->second.c_str());
			retSize = strlen(buf);
		}
	}

	TRACE2("Command: %s (%s)\n", curCmd.c_str(), buf);

	return retSize;
}

#endif