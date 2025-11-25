#ifndef __SYSCAL_H__
#define __SYSCAL_H__


#include "CscDmd.h"
#include "CSCDirect.h"
#include "LoadBoardAccalEeprom.h"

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
#define NUM_OF_CHANS 96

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

// accal variables
static double MeterWait = 9.0e-3;
static double VernRes = 19.53125e-12;
// accal roundtrip to shorted node
static double AccalTdr = 1654e-12;
static double AccalFTtdr = 2540e-12;
static double AccalPtdr = 1654e-12; //<< same as Native
static double AccalD40tdr = 1654e-12; //<< same as Native
static double AccalDash20Tdr = 3000e-12;
// interface roundTrip
static double FT_Tdr = 1925e-12;
static double P_Tdr = 760e-12;
static double D40_Tdr = 1800e-12; //transition board

const long int CalRam = 0xC01800;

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
/*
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
*/
// newer new dpin channel lengths
const double Channel_delay_32M[96] = {
0986.2, 760.8,1149.5, 965.8,1361.7,1159.6,
1771.1,1547.9, 785.2, 545.9, 891.6, 692.8,
1266.1,1116.1,1452.9,1266.8, 499.0, 306.6,
0844.7, 760.9,1032.9, 892.9,1182.6,1062.7,
0436.0, 474.5, 609.6, 656.9, 797.1, 812.9,
1199.1,1215.8, 450.0, 610.3, 626.1, 746.0,
1114.5,1066.8,1165.6,1385.8, 576.6, 760.8,
 972.5,1017.0,1100.9,1232.1,1261.2,1414.9,
 792.2, 640.5, 977.9, 840.1,1192.2,1007.7,
1563.9,1463.5, 604.4, 437.7, 746.1, 589.7,
1108.8, 973.1,1329.1,1141.8, 386.1, 319.5,
 731.7, 667.4, 963.3, 837.3,1133.7,1055.6,
 485.0, 573.5, 774.4, 815.7, 852.5, 965.2,
1210.4,1335.9, 577.6, 775.3, 849.2, 920.9,
1116.8,1317.3,1274.2,1482.0, 868.6, 925.9,
1139.9,1218.9,1247.8,1463.2,1416.7,1682.6,
};

// older new dpin channel lengths
const double Channel_delay[96] = {
1839, 1758, 2080, 2080, 2698, 2322,
2913, 2832, 1543, 1355, 1919, 1839,
2456, 2268, 2752, 2644, 1275, 1087,
1758, 1570, 2188, 1973, 2483, 2376,
1087, 1114, 1382, 1543, 1731, 1946,
2215, 2268, 1302, 1275, 1597, 1704,
1946, 2134, 2483, 2403, 1409, 1651,
1785, 1865, 2188, 2429, 2591, 2859,
1409, 1382, 1865, 1704, 2295, 2188,
2779, 2403, 1275, 1060, 1704, 1463,
2134, 1946, 2591, 2403, 979, 898,
1490, 1302, 1892, 1758, 2349, 2053,
1275, 1275, 1597, 1785, 2000, 2161,
2403, 2591, 1302, 1355, 1678, 1785,
1919, 2268, 2429, 2537, 1624, 1651,
1973, 2027, 2215, 2376, 2617, 2644 
};


// Cbits for ACCAL2LDBD
const std::string CbitSigSlot[10] = {"CBit_00","CBit_01","CBit_02","CBit_03","CBit_04",
                                "CBit_05","CBit_06","CBit_07","CBit_08","CBit_09"};

// Cbits for ACCAL3LDBD
const std::string Cbit[64] = {"CBit_00","CBit_01","CBit_02","CBit_03",
                             "CBit_04","CBit_05","CBit_06","CBit_07",
                             "CBit_08","CBit_09","CBit_10","CBit_11",
                             "CBit_12","CBit_13","CBit_14","CBit_15",
                             "CBit_16","CBit_17","CBit_18","CBit_19",
                             "CBit_20","CBit_21","CBit_22","CBit_23",
                             "CBit_24","CBit_25","CBit_26","CBit_27",
                             "CBit_28","CBit_29","CBit_30","CBit_31",
                             "CBit_32","CBit_33","CBit_34","CBit_35",
                             "CBit_36","CBit_37","CBit_38","CBit_39",
                             "CBit_40","CBit_41","CBit_42","CBit_43",
                             "CBit_44","CBit_45","CBit_46","CBit_47",
                             "CBit_48","CBit_49","CBit_50","CBit_51",
                             "CBit_52","CBit_53","CBit_54","CBit_55",
                             "CBit_56","CBit_57","CBit_58","CBit_59",
                             "CBit_60","CBit_61","CBit_62","CBit_63"};


const std::string AccalTypeName[5] = {"Native","FT","Probe","D40", "Dash20"};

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

const unsigned long NumPicoBits = 5;
const unsigned long NumPicoCodes = 6;
const unsigned long NumNanoBits = 5;
const unsigned long NumNanoCodes = 26;
const unsigned long NumVernCalTaps = 128;

enum {
	NOP = -1,
	RUN = 0,
	QUIT				 
};

enum searchResult {
   NO_EDGE_FOUND = 0,
   EDGE_FOUND
};

enum OMNI_Num{
   OMNI0 = 0,
   OMNI1,
   Num_OMNIs
};

typedef struct
{
   std::vector<double> data;
   std::ostringstream failMsg;  // used to store fail log to cout as a fail summary
} SlewResults, *pSlewResults;

typedef struct
{
   std::vector<double> data;
   std::ostringstream failMsg;  // used to store fail log to cout as a fail summary
} Results, *pResults;

typedef struct
{
	double min;
	double max;
        std::ostringstream failMsg;  // used to store fail log to cout as a fail summary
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
   std::ostringstream msg;  // used to store fail log to cout as a fail summary
    int failFlag;
	double min;
        std::ostringstream minMsg;  // used to store fail log to cout as a fail summary
	double max;
        std::ostringstream maxMsg;  // used to store fail log to cout as a fail summary
    TestData::TestData();
    TestData::~TestData();
};

TestData::TestData() { failFlag = CSC::DMD::PASS; }
TestData::~TestData() { }

/*
class CalRam {
    public:
    std::vector <CalRamItem> cram_addr(128);
    enum CalOffsetType {DHIZ,DH,DL,CH,CL};

    class CalRamItem {
       CalOffsetType type;
       unsigned long value;
   };
   void data_init();
};
*/

class AccalLDBD {
private:
public:
    enum Accal3Type{Native,FT,Probe,D40,Dash20};
    enum AccalFunc{EdgeCal,PulseCal,SlotCal};
    enum AccalConx{PWR,S_NODE,REFCLK,CALBUS,MUX};
    enum AccalSw{SW_OFF,SW_ON, RLY_LDBD_ON, RLY_LDBD_OFF};

    bool isAccal3Ldbd();

    Accal3Type whatAccal3Ldbd();
   
    void dibu(AccalConx, AccalSw);   // CalRelay, ref clk, etc
    void dibu(AccalFunc); // cal functions

    void ldbdPwr(AccalSw);  //P5V and R5V
    void ldbdS_Node(AccalSw); // knows slot by res
    void ldbdRefClk(AccalSw); 
    void ldbdCalBus(AccalSw); 
    void ldbdMux(AccalSw); 
    void refClkSync(AccalSw);
};


const int max_dBuf_size = 16;

unsigned long dBuf[max_dBuf_size];
unsigned long start_addr;

// CAL OFFSETS
class CalData {
private:
public:
   int pin;
   double DHIZ;

   double DH;
   double DL;
   double DHL;      // NEW  FORMAT

   double CH;
   double CL;

   double StrbZ;      // NEW FORMAT
   double StrbHZ;     // NEW FORMAT
   double StrbLZ;     // NEW FORMAT

   double StrbV;      // NEW FORMAT
   double StrbHV;     // NEW FORMAT
   double StrbLV;     // NEW FORMAT

   double OPENW;      // NEW FORMAT

   double DH_meas; // raw meas. data
   double DL_meas; // raw meas. data
   double CH_meas; // raw meas. data
   double CL_meas; // raw meas. data
   double DH_comp; // composite edge data
   double DL_comp; // composite edge data
   CalData::CalData(){};
   CalData::~CalData(){};
};

// CAL 
class Calibrate {
private:
public:
   std::string patName;
   std::string timName;
   std::string wftName;
   std::string sigGroup;
   bool isAccal2;
   char edgeChar;
   double srchTime;
   CSCSearchMethod srchMethod;
   AccalLDBD ldbd;
   LdbdEeprom eepromData;
   AccalLDBD::Accal3Type accal3Type;

   std::vector <CalData> data[Num_TGS];
   // I have to do something here to make this work with diferent
   // configurations
   std::vector <double> pw_voltage;      
   std::vector <double> brd2brd_voltage; 
   std::vector <double> DHLpulse_offset;
   std::vector <double> brd2brd_offset;  // offset between brd 1&2, 1&3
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
   unsigned long accal3;
   CalData* pCalData;
   Calibrate::Calibrate();
   Calibrate::~Calibrate();
   CalData* getCalData()  {return pCalData;}
//     <<<<< ---- maybe something new
//     void (???)
   void data_init(const std::string&);
//   void caldata_load(const string& sigGroup);
   void create_caldata();
   void pulseCal();
   void slotCal();
   void runPatt(const std::string&);
   void wrAccalType(AccalLDBD::Accal3Type);
   void rdAccalType(std::string&);
};

Calibrate::Calibrate() { }
Calibrate::~Calibrate() { }

class NanoData {
private:
public:
    unsigned long int vernier_code; // pico = 0
    double vernier_meas;
    double vernier_value; // nominal value
}; 
class PicoData {
private:
public:
    unsigned long int vernier_code;  // nano = 0
    double vernier_meas;
    double vernier_value; // nominal value
}; 

class VernierData {
private:
public:
    double zero_value;      // meas zero vernier ref
    std::vector <PicoData> pdata;
    std::vector <NanoData> ndata;
}; 


class VernierCalRamData {
private:
public:
    unsigned long vCalRam;
    double target;
}; 

class CalVernier {
private:
public:
   std::vector <VernierData> data;
   //    VernierCalRamData vdata[Num_OMNIs][NumVernCalTaps];
    VernierCalRamData vdata[NUM_OF_CHANS][NumVernCalTaps];
    void data_init(const std::string&);
    AccalLDBD ldbd;
    CalVernier::CalVernier();
    CalVernier::~CalVernier();
};

CalVernier::CalVernier() { }
CalVernier::~CalVernier() { }
// function prototypes
int user_main(void);
void initialize();
void CreateDcLevels(const std::string& Level);  // OBSOLETE <<<<<<<<<<<
void apiBenchmarkTest();
void dcLevelsTest(const std::string& Level, const std::string& SigGroup);
void vihVilLevelTest(const std::string& Level, std::vector<std::string> &sigNames, int vihVilTest);
void ppmuTest(const std::string& Level, const std::string& sigGroup, const std::string& sigGroup, const enum CSC::DMD::CSCForceMode ppmuMode);
void cmrrChar(const std::string& Level, const std::string& sigGroup, const std::string& sigGroup, const enum CSC::DMD::CSCForceMode ppmuMode);
void ppmuChar(const std::string& Level, const std::string& sigGroup);
void dpsTest();
void funcTest();
// void searchEdge();

void getTemp(const std::string& sigGroup, double &measValue);

void rtdTest(const std::string& sigGroup);
void calTest(const std::string& sigGroup);
void accal(const std::string& sigGroup);
void init_eeprom();
void calFileTest(const std::string& sigGroup);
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
		CSC::DMD::CSCSearchMethod searchMethod, TestData &_TestData, double hiLimit );

void drvSlewRate( const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, const double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, pSlewResults slewData);

void drv_cal(TG_Num tg, CalType cal_type, 
      const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroup, const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);

void cmp_cal(TG_Num tg, CalType cal_type, 
      const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroup, const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);

void pulse_cal(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, 
      const std::string& wftName, const std::string& sigGroupA, const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

void brd2brd_cal(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, 
      const std::string& wftName, const std::string& sigGroupA, const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);
void ldbd_brd2brd_cal(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, 
      const std::string& wftName, const std::string& sigGroupA, const char& stbChar, double stbTime, 
      CSCSearchMethod searchMethod, Calibrate &Cal);

void ldbd_pulse_cal(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, 
      const std::string& wftName, const std::string& sigGroupA, const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);
void vernier_cal(TG_Num tg, CalType cal_type, 
      const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, 
      const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);

void drv_cal_chk(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& sigGroupB, 
      const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);

void pulse_cal_chk(TG_Num tg, CalType cal_type, const std::string& patName, const std::string& timName, const std::string& wftName,
      const std::string& sigGroupA, const std::string& cbitGroup, 
      const char& stbChar, double stbTime, 
      CSC::DMD::CSCSearchMethod searchMethod, Calibrate &Cal);

searchResult searchTime( CSCWaveformTableInterface* _Wft, CSCWaveformCharacterInterface* _Wfc,
    const std::string& patName, const int eventNum, const double* start, double* end, double stepSize,
    CSC::DMD::CSCControlFlags* pStatus, CSC::DMD::CSCSearchMethod searchMethod);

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
void write_cal_file( const std::string& sigGroup, Calibrate &Cal, const std::string& calDate);
void write_cal_to_eeprom ( const std::string& sigGroup, Calibrate& Cal, time_t calDate);
void saveAcCalData (const std::string& sigGroup, Calibrate& Cal);
void pulseAlign( const std::string& sigGroup, Calibrate &Cal);
void boardAlign( const std::string& sigGroup, Calibrate &Cal);
void testMeter();
void read_pe_id( const std::string& signalName, unsigned long& value);
void read_pe_id(const std::string resName, unsigned long channel,unsigned long &value);
void write_vernier (const std::string& sigGroup, unsigned long channel,unsigned long value);
void vern_meas( TG_Num tg, const std::string& timName, const std::string& wftName, 
		const std::string& patName, const std::string& sigGroup, const char& stilChar, CalVernier &Vcal );
void isWaveThere();
void vern_calc(CalVernier &Vcal);
void vern_get_chnls( std::string chnlList );
void vern_write_cbits( unsigned int chnl );
bool valid_vcal_data( CalVernier &Vcal );
CSCControlFlags contTest(const std::string& sigGroupA, const std::string& sigGroupB);
void write_ver_file(const std::string& sigGroup,CalVernier &Vcal);
void initCalRam (const std::string& sigGroup);
void vern_cal();
int load_data(unsigned long data, unsigned long cmd);
void read_ldbd_id();
void write_ldbd_id();
void read_DIBU(unsigned long address, unsigned long &data);
void write_DIBU(unsigned long address, unsigned long data);
void getBrdNum(unsigned long module, unsigned long slot, unsigned long &board);
void calc_caldata(const std::string& sigGroup, Calibrate &Cal);
void initCalRam (const std::string& sigGroup);
void getCalDir(std::string &dir_str);
void getCalDate(long int date, std::string &date_str);

#endif
