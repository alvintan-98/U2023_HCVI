#ifndef __HEADER_FILES__
#define __HEADER_FILES__


#include "CscDmd.h"
#include "CSCDirect.h"

extern CSCDirect* cscDirect;

#define TRUE	1
#define FALSE	0

#define uMS *1000	// when used in usleep (1usec resolution)
#define MS *1.0e-3
#define US *1.0e-6
#define NS *1.0e-9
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
#define CMD_LINE_PROMPT		"SystemTest>"
#define SYSTEM_TEST_PROMPT  "SystemTest>"

#define DPS16_4     4
#define DPIN96_0    0
#define DPIN96_1    1
#define DPIN96_2    2

const unsigned long LOAD_3_OHM      = 0x2100;                               
const unsigned long LOAD_30_OHM     = 0x2200;
const unsigned long LOAD_3K_OHM     = 0x2480;
const unsigned long LOAD_30K_OHM    = 0x2880;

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

static double MeterWait = 9.0e-3;
static double VernRes = 19.53125e-12;
static double AccalTdr = 1654e-12;

const double Cmp_val[6] = {
34.00,
34.35,
33.92,
33.80,
34.19,
34.23
};

const double Drv_val[12] = {
26.08,
26.38,
27.82,
27.98,
26.65,
27.56,
27.66,
27.59,
28.32,
28.49,
27.90,
27.94
};



/* offsets in PS *
const double Scope_jack_delay[96] = {
682, 632, 632, 612, 602, 682,
542, 482, 572, 542, 422, 532,
462, 412, 422, 442, 402, 462,
372, 322, 332, 302, 312, 362,
342, 342, 242, 182, 332, 272,
232, 202, 242, 152, 162, 252,
242, 232, 192, 242, 292, 272,
352, 312, 282, 292, 322, 372,

432, 382, 352, 362, 383, 432,
352, 302, 272, 272, 312, 362,
292, 222, 222, 282, 312, 232,
272, 302, 182, 282, 292, 232,
352, 302, 282, 312, 312, 352,
452, 392, 422, 412, 402, 453,
532, 402, 552, 582, 482, 552,
692, 622, 622, 652, 622, 712
};

 offsets in PS 
const double Channel_delay[96] = {
3410, 3310, 3710, 3750, 4070, 3910,
4390, 4210, 3130, 3190, 3630, 3410,
3850, 3650, 4130, 3990, 2970, 2950,
3330, 3230, 3610, 3470, 3950, 3850,
2490, 2490, 3190, 3210, 3310, 3530,
3810, 3570, 2890, 3170, 3150, 3270,
3490, 3510, 3790, 3802, 2890, 3130,
3370, 3450, 3610, 3690, 3930, 4130,

3110, 3010, 3470, 3350, 3808, 3610,
4070, 3970, 2930, 2830, 3250, 3050,
3590, 3430, 4030, 3710, 2550, 2710,
3130, 2770, 3510, 3310, 3490, 3610,
2770, 2870, 3010, 3150, 3350, 3570,
3670, 3790, 3030, 3050, 3270, 3468,
3610, 3870, 3870, 4010, 3210, 3270,
3490, 3630, 3830, 3970, 4130, 4050
}; */


/* offsets in PS */
/*
const double Scope_jack_delay[96] = {
1364, 1204, 1284, 1304, 1224, 1367,
1104,  984, 1104, 1104, 1004, 1104,
 904,  824,  844,  844,  814,  914,
 744,  624,  584,  584,  624,  724,
 414,  304,  584,  474,  604,  594,
 414,  264,  384,  504,  264,  404,
 504,  384,  314,  314,  414,  494,
 644,  544,  494,  494,  544,  644,
 764,  644,  604,  604,  644,  764,
 604,  484,  424,  414,  484,  604,
 434,  314,  484,  314,  304,  424,
 454,  334,  394,  524,  224,  434,
 624,  524,  474,  544,  524,  624,
 804,  704,  764,  724,  704,  804,
 984,  864,  994,  1054, 864,  984,
1284, 1134, 1144, 1214, 1144, 1284,
}; 

const double Channel_delay[96] = {
1729, 1656, 2034, 1906, 2369, 2218, 
2706, 2559, 1506, 1381, 1856, 1706, 
2181, 1986, 2449, 2308, 1296, 1196, 
1624, 1494, 1934, 1776, 2268, 2136, 
1063, 1081, 1359, 1394, 1706, 1741, 
2021, 2004, 1284, 1306, 1496, 1656, 
1781, 1918, 2104, 2246, 1446, 1499, 
1716, 1783, 1974, 2108, 2274, 2516, 
1563, 1466, 1873, 1731, 2233, 2046, 
2514, 2351, 1386, 1313, 1643, 1506, 
1993, 1871, 2301, 2154, 1148, 1103, 
1448, 1393, 1816, 1644, 2119, 2009, 
1186, 1219, 1478, 1558, 1728, 1886, 
2048, 2148, 1354, 1469, 1698, 1806, 
1951, 2071, 2249, 2406, 1621, 1726, 
1868, 1993, 2191, 2354, 2499, 2626 
}; 
*/

/* offsets in PS */
const double Scope_jack_delay[96] = {
660, 590, 630, 640, 600, 670,
540, 490, 550, 550, 490, 530,
440, 400, 420, 420, 380, 440,
350, 300, 290, 290, 300, 350,
210, 170, 300, 240, 290, 280,
200, 120, 180, 250, 120, 180,
230, 170, 170, 170, 180, 230,
320, 280, 250, 250, 270, 330,
370, 310, 300, 300, 310, 370,
280, 220, 200, 210, 230, 280,
210, 170, 240, 160, 160, 220,
230, 170, 200, 260, 120, 210,
300, 250, 240, 270, 250, 300,
390, 340, 380, 350, 340, 400,
480, 430, 490, 530, 430, 480,
630, 550, 560, 600, 560, 630
}; 

const double Channel_delay[96] = {
1530, 1420, 1840, 1720, 2150, 2010,
2470, 2320, 1275, 1200, 1620, 1515,
1970, 1800, 2210, 2060, 1090, 1070,
1500, 1350, 1770, 1620, 2100, 2000,
 880,  910, 1200, 1220, 1520, 1590,
1850, 1860, 1090, 1150, 1360, 1490,
1690, 1760, 1910, 2010, 1290, 1390,
1560, 1640, 1800, 1950, 2110, 2290,
1410, 1330, 1700, 1600, 2080, 1910,
2390, 2260, 1200, 1030, 1490, 1390,
1830, 1660, 2170, 1930,  980,  860,
1340, 1210, 1650, 1480, 1960, 1830,
1050, 1100, 1270, 1410, 1600, 1750,
1920, 2020, 1190, 1300, 1520, 1650,
1790, 1940, 2120, 2190, 1440, 1590,
1740, 1850, 2030, 2100, 2330, 2440
}; 

enum TG_Num{
   TG1 = 0,
   TG2,
   TG3,
   TG4,
   Num_TGS
};
enum CalType{
   CAL_DH = 0,
   CAL_DL,
   CAL_CH,
   CAL_CL,
   CAL_Z,
   Num_CalType
};

const std::string CalName[Num_CalType] = { 
   "CAL DH", "CAL DL", "CAL CH", "CAL CL", "CAL Z"};


enum {
	NOP = -1,
	RUN = 0,
	QUIT				 
};

enum searchResult {
   NO_EDGE_FOUND = 0,
   EDGE_FOUND
};

typedef struct
{
    std::vector<double> data;
    ostringstream failMsg;  // used to store fail log to cout as a fail summary
} SlewResults, *pSlewResults;

typedef struct
{
    std::vector<double> data;
    ostringstream failMsg;  // used to store fail log to cout as a fail summary
} Results, *pResults;

typedef struct
{
	double min;
	double max;
    ostringstream failMsg;  // used to store fail log to cout as a fail summary
} RTDresults, *pRTDresults;

typedef struct
{
   double measValue[96];
   double offset[96];
   int fastestPin;
   int slowestPin;
} Calmeas, *pCalmeas;

class TestData {
private:
public:
    ostringstream msg;  // used to store fail log to cout as a fail summary
    int failFlag;
	double min;
    ostringstream minMsg;  // used to store fail log to cout as a fail summary
	double max;
    ostringstream maxMsg;  // used to store fail log to cout as a fail summary
    TestData::TestData();
    TestData::~TestData();
};

TestData::TestData() { failFlag = PASS; }
TestData::~TestData() { }


// CAL OFFSETS
class CalData {
private:
public:
   int pin;
   double DH;
   double DL;
   double CH;
   double CL;
   double DH_meas; // raw meas. data
   double DL_meas; // raw meas. data
   double CH_meas; // raw meas. data
   double CL_meas; // raw meas. data
   double DH_comp; // composite edge data
   double DL_comp; // composite edge data
   double DHL_pulse; // raw dvm meas data
   CalData::CalData(){};
   CalData::~CalData(){};
};

// CAL 
class Calibrate {
private:
public:
   std::vector <CalData> data[Num_TGS];
   // I have to do something here to make this work with diferent
   // configurations
   double pw_voltage[3];      // want to use a vector here 
   double brd2brd_voltage[2]; // want to use a vector here brd2brd 
   double pw_offset[3];
   double brd2brd_offset[2];  // offset between brd 1&2, 1&3
   double pw_ps_per_mv[3];
   double brd2brd_ps_per_mv[2][2];  // both sides of ph. det. per brd
   double fastest_DH[Num_TGS];  // 
   double slowest_DH[Num_TGS];  // 
   double fastest_DL[Num_TGS];
   double slowest_DL[Num_TGS];
   double fastest_CH[Num_TGS]; // earliest but largest meas value
   double slowest_CH[Num_TGS]; // ref - latest but smallest meas value
   double fastest_CL[Num_TGS];
   double slowest_CL[Num_TGS];
   CalData* pCalData;
   Calibrate::Calibrate();
   Calibrate::~Calibrate();
   CalData* getCalData()  {return pCalData;}
   void data_init(const std::string&);
   void create_caldata();
};

Calibrate::Calibrate() { }
Calibrate::~Calibrate() { }

/*
// searchTime
class SearchTime {
private:
   static 
public:
   static 
*/


// function prototypes

int user_main(void);
void initialize();
void CreateDcLevels(const std::string& Level);  // OBSOLETE <<<<<<<<<<<
void apiBenchmarkTest();
void dcLevelsTest(const std::string& Level, const std::string& SigGroup);
void vihVilLevelTest(const std::string& Level, std::vector<string> &sigNames, int vihVilTest);
void ppmuTest(const std::string& Level, const std::string& sigGroup, const std::string& sigGroup, const enum CSCForceMode ppmuMode);
void cmrrChar(const std::string& Level, const std::string& sigGroup, const std::string& sigGroup, const enum CSCForceMode ppmuMode);
void ppmuChar(const std::string& Level, const std::string& sigGroup);
void dpsTest();
void funcTest();
// void searchEdge();

void getTemp(const std::string& sigGroup, double &measValue);

void rtdTest();
void calTest(const std::string& sigGroup);
void slewRateTest();
void searchPeriod();
void setTiming();
void setDcLevels(const std::string& Level, const std::string& SigGroup);
void setDpinLevels(
    const std::string& Level, 
    const std::string& SigGroup,
    double VIH, double VIL,
    double VOH, double VOL);
void RunPattern(const std::string& patName, const std::string& SigGroup);

void roundTrip( const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, const double stbTime, 
      CSCSearchMethod searchMethod, TestData &_TestData);

void drvSlewRate( const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, const double stbTime, 
      CSCSearchMethod searchMethod, pSlewResults slewData);

void drv_cal(TG_Num tg, CalType cal_type, 
      const string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroup, const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

void cmp_cal(TG_Num tg, CalType cal_type, 
      const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroup, const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

void pulse_cal(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);
void vernier_cal(TG_Num tg, CalType cal_type, 
      const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, 
      const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

void drv_cal_chk(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

searchResult searchTime( CSCWaveformTableInterface* _Wft, CSCWaveformCharacterInterface* _Wfc,
    const std::string& patName, const int eventNum, const double* start, double* end, double stepSize,
    CSCControlFlags* pStatus, CSCSearchMethod searchMethod);

void setCompTiming( const std::string& timName, const std::string& wftName, const std::string& sigGroup,
    const char& timeChar, double event0Time, double event1Time);

void PeriodSearch(const std::string& patName, const std::string& SigGroup);
void GetCmd();
void setTestPoint();
void sweepPeriod();
void patData();
void setDpsLoad();
int system_test();
void sysChkMain();
void write_cal_file( const std::string& sigGroup, Calibrate &Cal);
void testMeter();




#endif
