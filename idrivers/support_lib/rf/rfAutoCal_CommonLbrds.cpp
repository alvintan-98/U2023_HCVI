//******************************************************************************
// This provides the common RF32AutoCal loadboard definition / implementation.
// code extracted from  rf_lb_main.cpp
// rf_lb_main.h|cpp  define the RF-AutoCal loadboard as a pure virtual.
//  This allows others types to be created and be owned by the plugin instrument driver package.
//  Such as UDC-mmWave autoCal, HmmAutoCal, ...
//------------------------------------------------------------------------------------
#include "rfAutoCal_CommonLbrds.h" // First include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

//------------------------------------------------------------------------------------
// local private NAMESPACE
namespace {
    //------------------------------------------------------------------------------------------------------------------------
    // Create an explicit RF32 8G AutoCal factory to support simulation default.
    class RF32AutoCal8GFac : public RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd> {
        int priority() { return -1; } //return LTXC::Core::HWContext::isSimMode() ? 0 : -1; } // Subclass to return 0 default system level factory.
    public:
        RF32AutoCal8GFac(const char *lbName, const char *lbPartNum, UTL::RF_AUTOCAL_TYPE lbType):
            RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd>(lbName, lbPartNum, lbType) {}
        ~RF32AutoCal8GFac() {}
    };

    //------------------------------------------------------------------------------------------------------------------------
    // loadboards factories for the various types. 
    // LB_MAIN Open/Probe interface use the Cosmos::Silo mechanism to locate the associated Loadboard based on PartNumber.
    //  Virtual factory object creates (new) loadboard when detect by serialNumber. 
    //  Full 9 bit value is supported, last digit of variation can be X to match any nX variation
    RF32AutoCal8GFac                                fac_8G_X    ("LB_AUTO32_8G_X",      "979-1311-0X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_8G_Lbrd> fac_8G_DMDX ("LB_AUTO32_8G_DMDX",   "979-1365-0X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_15G_Lbrd>fac_15G_X   ("LB_AUTO32_15G_X",     "979-1311-1X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_15G_Lbrd>fac_15G_DMDX("LB_AUTO32_15G_DMDX",  "979-1365-1X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_18G_v21_Lbrd>fac_18G_v21_X   ("LB_AUTO32_18G_v21_X",     "979-1311-21", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_18G_Lbrd>fac_18G_X   ("LB_AUTO32_18G_X",     "979-1311-2X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::RF32AutoCal_18G_Lbrd>fac_18G_DMDX("LB_AUTO32_18G_DMDX",  "979-1365-2X", UTL::RF_AUTOCAL_32);
    RFS::LoadboardFactory<RFS::PORTEXPAutoCal_v21>fac_PORTEXP_X("LB_AUTO32_PORTEXP_X",  "979-2030-21", UTL::RF_AUTOCAL_32);

#ifdef VECTOR2_DEBUG
    RFS::LoadboardFactory<RFS::RF32AutoCal_DEBUG>fac_RD_DEBUG("LB_AUTOCAL_DEBUG", "000-0000-00", UTL::RF_AUTOCAL_32);
#endif

    RFS::LoadboardFactory<RFS::RFCalMeterNoise8_30G>fac_M830G_DMDx ("LB_METER_NOISE_8_30G_DMDX",  "974-1723-0X", UTL::RF_AUTOCAL_OTHER);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManThr1_30G_DMDx ("LB_THRU1_4_30G_DMDX",     "974-1723-1X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManOpn8_30G_DMDx ("LB_OPEN_8_30G_DMDX",      "974-1723-2X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManSht8_30G_DMDx ("LB_SHORT_8_30G_DMDX",     "974-1723-3X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_Man50_8_30G_DMDx ("LB_50OHM_8_30G_DMDX",     "974-1723-4X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_Man75_8_30G_DMDx ("LB_75OHM_8_30G_DMDX",     "974-1723-5X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManT10db_30G_DMDx("LB_THRU1_10DB_4_30G_DMDX","974-1723-6X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManThr2_30G_DMDx ("LB_THRU2_4_30G_DMDX",     "974-1723-7X", UTL::RF_AUTOCAL_MANUAL);
    RFS::LoadboardFactory<RFS::RFCalLbrd_Manual> fac_ManT2_db_30G_DMDx("LB_THRU2_10DB_4_30G_DMDX","974-1723-8X", UTL::RF_AUTOCAL_MANUAL);
    //------------------------------------------------------------------------------------------------------------------------
    // /media path
    const std::string LB_INFO_32_PATH           = "/media/RF32AUTOLB/";
    const std::string LB_INFO_PORTEXP_PATH      = "/media/RF32AUTOLB/";
    const std::string LB_INFO_CD_PATH           = "/media/RFCDAUTOLB/";
    const std::string LB_INFO_DEBUG_PATH        = "/tmp/RF32AUTOLB_DEBUG/";  //DEBUG: stuff *s2p files in here
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_Base::RF32AutoCal_Base()
{
    // read the LB_INFO file
    Info().Open(LB_INFO_32_PATH);

    // init the DIO (should be the 1st one)
    DIO().Open();

    // init the power meter(s)
    Meter().Open(Info().Get("Power_sensor_A1"), Info().Get("Power_sensor_A2"));

    // init the source
    Source().Open();

    // init the switch matrix (requires DIO and LB_INFO objects)
    Switches().Init(DIO(), Info());
    // load the switch counts from the info file
    Switches().LoadContactCounts();
}

RFS::RF32AutoCal_Base::~RF32AutoCal_Base()
{
}

int RFS::RF32AutoCal_Base::MeterID(int port)
{
  // returns index=1 for port=0 and index=1..2 for port=1..32
    static int meter_per_port[] = {1,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2};
    if ((port < 0) || (port >= (sizeof(meter_per_port)/sizeof(int)))) return 1; // Keep from crashing
    return meter_per_port[port];
}

void RFS::RF32AutoCal_Base::_close()
{
    Source().Close();
    Meter().Close();
    DIO().Close();
    Switches().StoreContactCounts();
    Info().Close();
}

//-------------------------------------------------------------------------------------------------------
// -00 version
//-------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_8G_Lbrd::RF32AutoCal_8G_Lbrd()
{
    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR,
                                                        UTL::RF_AUTOCAL_NOISE_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR };

    // list of valid port pairs
    std::vector<std::pair<int, int>> pairs = {{ 1, 2},{ 3, 4},{ 5, 6},{ 7, 8},{ 9,10},{11,12},{13,14},{15,16},{17,18},{19,20},{21,22},{23,24},{25,26},
                                              {27,28},{29,30},{31,32},{ 1,10},{ 3,12},{ 5,14},{ 7,16},{17,26},{19,28},{21,30},{23,32},{ 2, 3},{ 1, 4},
                                              { 6, 7},{ 5, 8},{18,19},{17,20},{22,23},{21,24},{ 1,18},{ 3,20},{ 5,22},{ 7,24},{ 1,26},{ 3,28},{ 5,30},
                                              { 7,32},{ 1, 3},{ 9,11},{17,19},{25,27},{ 5, 7},{13,15},{21,23},{29,31},{ 2, 4},{18,20},{ 6, 8},{22,24}};
    // load calibration factors
    Factors().Init(LB_INFO_32_PATH, modes, pairs, 1, 32);
    Enrs().Load(LB_INFO_32_PATH);
    ENRSParams().Init(LB_INFO_32_PATH);
}

RFS::RF32AutoCal_8G_Lbrd::~RF32AutoCal_8G_Lbrd()
{
}

//-------------------------------------------------------------------------------------------------------
// -10 version
//-------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_15G_Lbrd::RF32AutoCal_15G_Lbrd()
{
    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR,
                                                        UTL::RF_AUTOCAL_NOISE_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR };
    // list of valid port pairs
    std::vector<std::pair<int, int>> pairs = {{ 1, 2},{ 3, 4},{ 5, 6},{ 7, 8},{ 9,10},{11,12},{13,14},{15,16},{17,18},{19,20},{21,22},{23,24},{25,26},
                                              {27,28},{29,30},{31,32},{ 1,10},{ 3,12},{ 5,14},{ 7,16},{17,26},{19,28},{21,30},{23,32},{ 2, 3},{ 1, 4},
                                              { 6, 7},{ 5, 8},{18,19},{17,20},{22,23},{21,24},{ 1,18},{ 3,20},{ 5,22},{ 7,24},{ 1,26},{ 3,28},{ 5,30},
                                              { 7,32},{ 1, 3},{ 9,11},{17,19},{25,27},{ 5, 7},{13,15},{21,23},{29,31},{ 2, 4},{18,20},{ 6, 8},{22,24},
                                              { 2, 8},{ 4, 6}, {10, 12}, {14, 16}};
    // load calibration factors
    Factors().Init(LB_INFO_32_PATH, modes, pairs, 1, 32);
    Enrs().Load(LB_INFO_32_PATH);
    ENRSParams().Init(LB_INFO_32_PATH);
}

RFS::RF32AutoCal_15G_Lbrd::~RF32AutoCal_15G_Lbrd()
{
}

//-------------------------------------------------------------------------------------------------------
// -20 version
//-------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_18G_Lbrd::RF32AutoCal_18G_Lbrd()
{
    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR,
                                                        UTL::RF_AUTOCAL_NOISE_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR };
    // list of valid port pairs
    std::vector<std::pair<int, int>> pairs =  {
        { 1, 3}, { 1,11}, { 1,19}, { 1,27}, { 9,11}, {17,19}, {25,27},
        { 3, 5}, {11,13}, {19,21}, {27,29},
        { 5, 7}, {13,15}, {21,23}, {29,31},
        { 2, 4}, { 2,12}, { 2,20}, { 2,28}, {10,12}, {18,20}, {26,28},
        { 4, 6}, {12,14}, {20,22}, {28,30},
        { 6, 8}, {14,16}, {22,24}, {30,32}, {1, 4}
    };
    std::vector<std::pair<int, int>> pairsEdvt =  {
        { 1, 7}, { 9,15}, {17,23}, {25,31},
        { 2, 8}, {10,16}, {18,24}, {26,32}
    };

    // load calibration factors
    if (AutoCal_Factors::isEdvt(LB_INFO_32_PATH, UTL::RF_AUTOCAL_THRU_10DB, pairsEdvt, 1, 32)) {
        std::vector<std::pair<int, int>> pairsSuper = pairs;
        for (int i=0; i< pairsEdvt.size(); ++i)
            pairsSuper.push_back(pairsEdvt[i]);
        Factors().Init(LB_INFO_32_PATH, modes, pairsSuper, 1, 32);
    }
    else
        Factors().Init(LB_INFO_32_PATH, modes, pairs, 1, 32);

    Enrs().Load(LB_INFO_32_PATH);
    ENRSParams().Init(LB_INFO_32_PATH);
}

RFS::RF32AutoCal_18G_Lbrd::~RF32AutoCal_18G_Lbrd()
{
}

//-------------------------------------------------------------------------------------------------------
// -21 version (-20 + cross brick pairs of -10)
//-------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_18G_v21_Lbrd::RF32AutoCal_18G_v21_Lbrd()
{
    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR,
                                                        UTL::RF_AUTOCAL_NOISE_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR };
    // -20 pairs
    std::vector<std::pair<int, int>> pairs_20 =  {
        { 1, 3}, { 1,11}, { 1,19}, { 1,27}, { 9,11}, {17,19}, {25,27},
        { 3, 5}, {11,13}, {19,21}, {27,29},
        { 5, 7}, {13,15}, {21,23}, {29,31},
        { 2, 4}, { 2,12}, { 2,20}, { 2,28}, {10,12}, {18,20}, {26,28},
        { 4, 6}, {12,14}, {20,22}, {28,30},
        { 6, 8}, {14,16}, {22,24}, {30,32}, {1,4}
    };

    // -10 cross-brick pairs
    std::vector<std::pair<int, int>> pairs_10 =  {
        { 1, 2}, { 3, 4}, { 5, 6}, { 7, 8},
        { 9,10}, {11,12}, {13,14}, {15,16},
        {17,18}, {19,20}, {21,22}, {23,24},
        {25,26}, {27,28}, {29,30}, {31,32}
    };

    //combine all -10 and -20 pairs
    std::vector<std::pair<int, int>> allPairs;
    allPairs.reserve(pairs_20.size() + pairs_10.size());
    allPairs.insert(allPairs.end(), pairs_20.begin(), pairs_20.end());
    allPairs.insert(allPairs.end(), pairs_10.begin(), pairs_10.end());

    // if EDVT, also add edvtPairs
    std::vector<std::pair<int, int>> pairsEdvt_20 =  {
        { 1, 7}, { 9,15}, {17,23}, {25,31},
        { 2, 8}, {10,16}, {18,24}, {26,32}
    };
    if (AutoCal_Factors::isEdvt(LB_INFO_32_PATH, UTL::RF_AUTOCAL_THRU_10DB, pairsEdvt_20, 1, 32)) 
    {
        allPairs.reserve(allPairs.size() + pairsEdvt_20.size());
        allPairs.insert(allPairs.end(), pairsEdvt_20.begin(), pairsEdvt_20.end());
    }    

    Factors().Init(LB_INFO_32_PATH, modes, allPairs, 1, 32);
    Enrs().Load(LB_INFO_32_PATH);
    ENRSParams().Init(LB_INFO_32_PATH);
}

RFS::RF32AutoCal_18G_v21_Lbrd::~RF32AutoCal_18G_v21_Lbrd()
{
}


//-------------------------------------------------------------------------------------------------------
// PORTEXP ALB Base
//-------------------------------------------------------------------------------------------------------
RFS::PORTEXPAutoCal_Base::PORTEXPAutoCal_Base()
{
    // read the LB_INFO file
    Info().Open(LB_INFO_PORTEXP_PATH);

    // init the DIO (should be the 1st one)
    DIO().Open();

    // init the power meter(s)
    Meter().Open(Info().Get("Power_sensor_A1"), Info().Get("Power_sensor_A2"));

    // init the switch matrix (requires DIO and LB_INFO objects)
    Switches().Init(DIO(), Info());
    // load the switch counts from the info file
    Switches().LoadContactCounts();
}

int RFS::PORTEXPAutoCal_Base::MeterID(int port)
{
    // Power Meter Used based on passed in port 33..64
    static int meter_per_port[33] = {1,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2,1,1,2,2};
    if ((port - 32 < 0) || (port - 32 >= (sizeof(meter_per_port)/sizeof(int)))) return 1; // Keep from crashing

    return meter_per_port[port - 32];
}

void RFS::PORTEXPAutoCal_Base::_close()
{
    Meter().Close();
    DIO().Close();
    Switches().StoreContactCounts();
    Info().Close();
}

RFS::PORTEXPAutoCal_Base::~PORTEXPAutoCal_Base()
{
}

//-------------------------------------------------------------------------------------------------------
// PORTEXP ALB -21 version
//-------------------------------------------------------------------------------------------------------
RFS::PORTEXPAutoCal_v21::PORTEXPAutoCal_v21()
{
    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR,
                                                        UTL::RF_AUTOCAL_NOISE_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE,
                                                        UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR };
    
    // PORTEXP ALB offers same pairs as RF32 ALB -21, but with 32 added to each pin

    // original RF32ALB -20 pairs (port+32)
    std::vector<std::pair<int, int>> pairs_20 =  {
        { 33, 35}, { 33,43}, { 33,51}, { 33,59}, { 41,43}, {49,51}, {57,59},
        { 35, 37}, {43,45}, {51,53}, {59,61},
        { 37, 39}, {45,47}, {53,55}, {61,63},
        { 34, 36}, {34,44}, { 34,52}, { 34,60}, {42,44}, {50,52}, {58,60},
        { 36, 38}, {44,46}, {52,54}, {60,62},
        { 38, 40}, {46,48}, {54,56}, {62,64}, {33,36}
    };

    // RF32ALB -10 cross-brick pairs (port+32)
    std::vector<std::pair<int, int>> pairs_10 =  {
        {33,34}, {35,36}, {37,38}, {39,40},
        {41,42}, {43,44}, {45,46}, {47,48},
        {49,50}, {51,52}, {53,54}, {55,56},
        {57,58}, {59,60}, {61,62}, {63,64}
    };

    //combine all -10 and -20 pairs
    std::vector<std::pair<int, int>> allPairs;
    allPairs.reserve(pairs_20.size() + pairs_10.size());
    allPairs.insert(allPairs.end(), pairs_20.begin(), pairs_20.end());
    allPairs.insert(allPairs.end(), pairs_10.begin(), pairs_10.end());

    // if EDVT, also add edvtPairs
    std::vector<std::pair<int, int>> pairsEdvt_20 =  {
        { 33, 39}, {41,47}, {49,55}, {57,63},
        { 34, 40}, {42,48}, {50,56}, {58,64}
    };
    if (AutoCal_Factors::isEdvt(LB_INFO_PORTEXP_PATH, UTL::RF_AUTOCAL_THRU_10DB, pairsEdvt_20, 33, 32)) 
    {
        allPairs.reserve(allPairs.size() + pairsEdvt_20.size());
        allPairs.insert(allPairs.end(), pairsEdvt_20.begin(), pairsEdvt_20.end());
    }    

    Factors().Init(LB_INFO_PORTEXP_PATH, modes, allPairs, 33, 32);
    Enrs().Load(LB_INFO_PORTEXP_PATH);
    ENRSParams().Init(LB_INFO_PORTEXP_PATH);
}


RFS::PORTEXPAutoCal_v21::~PORTEXPAutoCal_v21()
{
}

//-------------------------------------------------------------------------------------------------------
RFS::RF32AutoCal_DEBUG::RF32AutoCal_DEBUG()
{
    // read the LB_INFO file
    Info().Open(LB_INFO_DEBUG_PATH);
    //Info().Open(LB_INFO_32_PATH);

    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB };
    // list of valid port pairs
    std::vector<std::pair<int, int>> pairs = {{ 1, 3},{ 3, 5},{ 5, 7},{ 1, 7}};
    //std::vector<std::pair<int, int>> pairs = {{ 2, 4},{ 4, 6},{ 6, 8},{ 2, 8}};

    // load calibration factors
    Factors().Init(LB_INFO_DEBUG_PATH, modes, pairs, 1, 32);
}

RFS::RF32AutoCal_DEBUG::~RF32AutoCal_DEBUG()
{
}

void RFS::RF32AutoCal_DEBUG::_close()
{
    Info().Close();
}

//-------------------------------------------------------------------------------------------------
RFS::RFCalLbrd_Manual::RFCalLbrd_Manual()
{
    // read the LB_INFO file
    Info().Open(LB_INFO_CD_PATH);

    // list of required modes
    std::vector<UTL::RF_AUTOCAL_CONNECT_MODE> modes = { UTL::RF_AUTOCAL_OPEN,
                                                        UTL::RF_AUTOCAL_SHORT,
                                                        UTL::RF_AUTOCAL_50OHM,
                                                        UTL::RF_AUTOCAL_75OHM,
                                                        UTL::RF_AUTOCAL_THRU,
                                                        UTL::RF_AUTOCAL_THRU_10DB,
                                                        UTL::RF_AUTOCAL_POWER_SENSOR };
    // list of valid port pairs
    std::vector<std::pair<int, int>> pairs = {{1,3},{1,11},{3,9},{5,7},{5,15},{7,13},{9,11},{13,15}};

    // load calibration factors
    Factors().Init(LB_INFO_CD_PATH, modes, pairs, 1, 16);
}

RFS::RFCalLbrd_Manual::~RFCalLbrd_Manual()
{
}

void RFS::RFCalLbrd_Manual::_close()
{
    Info().Close();
}

//-------------------------------------------------------------------------------------------------
RFS::RFCalMeterNoise8_30G::RFCalMeterNoise8_30G()
{
    // init the power meter
    Meter().Open(Info().Get("Power_sensor_A1"));
}

RFS::RFCalMeterNoise8_30G::~RFCalMeterNoise8_30G()
{
}

void RFS::RFCalMeterNoise8_30G::_close()
{
    Info().Close();
    Meter().Close();
}

//-------------------------------------------------------------------------------------------------
