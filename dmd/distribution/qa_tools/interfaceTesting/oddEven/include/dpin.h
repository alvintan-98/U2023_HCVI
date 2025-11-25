#ifndef __HEADER_FILES__
#define __HEADER_FILES__

using namespace std;

#include "CscDmd.h"
#include "CSCDirect.h"

extern CSCDirect* cscDirect;

#define TRUE	1
#define FALSE	0

#define uMS *1000	// when used in usleep (1usec resolution)
#define MS *1.0e-3
#define US *1.0e-6
#define A 
#define V 
#define MA *1.0e-3
#define UA *1.0e-6
#define NA *1.0e-9
#define MV *1.0e-3
#define SITE0 0

#define VIH_TEST	1
#define VIL_TEST	0

#define BUFSIZE			100
#define CMD_LINE_PROMPT		"dmd_SystemTest>"

const int OPENS = 0;
const int SHORTS = 1;

const int MIN = 0;
const int MAX = 1;

// voltage ranges

const double VR_4 	= 4.0;
const double VR_6 	= 6.0;
const double VR_8 	= 8.0;
const double VR_16 	= 16.0;

// current ranges

const double IR_2UA 	= 2.0e-6;
const double IR_8UA 	= 8.0e-6;
const double IR_32UA 	= 32.0e-6;
const double IR_128UA 	= 128.0e-6;
const double IR_200UA	= 200.0e-6;
const double IR_512UA 	= 512.0e-6;
const double IR_2MA 	= 2.0e-3; 
const double IR_8MA 	= 8.0e-3;
const double IR_32MA 	= 32.0e-3;
const double IR_200MA	= 200.0e-3;
const double IR_2A		= 2.0;

const double MinPulseWidth = 5.0e-9;

enum {
	NOP = -1,
	RUN = 0,
	QUIT				 
};

// function prototypes

int user_main(void);
void initialize();
void CreateDcLevels(const string& Level);
void apiBenchmarkTest();
void dcLevelsTest(const string& Level, const string& SigGroup);
void vihVilLevelTest(const string& Level, vector<string> &sigNames, int vihVilTest);
void ppmuTest(const string& Level, const string& SigGroup);
void funcTest();
void searchEdge();
void searchPeriod();
void setTiming();
void setDcLevels(const string& Level, const string& SigGroup);
void RunPattern(const string& patName, const string& SigGroup);
void PeriodSearch(const string& patName, const string& SigGroup);
void GetCmd();
void setTestPoint();
void sweepPeriod();


#endif
