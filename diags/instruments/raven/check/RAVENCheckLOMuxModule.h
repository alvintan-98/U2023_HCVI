// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCheckLOMuxModule.h
// Description: RAVEN DCV source file
// 


#pragma once

#include "RAVENBase.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf diag mux switches
enum RFD_MUX_SW
{
    RFD_MUX_SW_U11,
    RFD_MUX_SW_U12,
    RFD_MUX_SW_U15,
    RFD_MUX_SW_U16,
    RFD_MUX_SW_U25,
    RFD_MUX_SW_U26,
    RFD_MUX_SW_U28,
    RFD_MUX_SW_U29,
    RFD_MUX_SW_U30,
    RFD_MUX_SW_U31,
    RFD_MUX_SW_U33,
    RFD_MUX_SW_U34,
    RFD_MUX_SW_U35,
    RFD_MUX_SW_U36,
    RFD_MUX_SW_U38,
    RFD_MUX_SW_U39,
    RFD_MUX_SW_U40,
    RFD_MUX_SW_U41,
    RFD_MUX_SW_U43,
    RFD_MUX_SW_U44,
    RFD_MUX_SW_NUM,
    RFD_MUX_SW_NONE
};

// rf diag mux to port module path
enum RFD_MUX_PORT_PATH
{
    RFD_MUX_PORT_PATH_J51G,
    RFD_MUX_PORT_PATH_J51B,
    RFD_MUX_PORT_PATH_J52G,
    RFD_MUX_PORT_PATH_J52B,
    RFD_MUX_PORT_PATH_J53G,
    RFD_MUX_PORT_PATH_J53B,
    RFD_MUX_PORT_PATH_J54G,
    RFD_MUX_PORT_PATH_J54B,
    RFD_MUX_PORT_PATH_J81G,
    RFD_MUX_PORT_PATH_J82G,
    RFD_MUX_PORT_PATH_J83G,
    RFD_MUX_PORT_PATH_J84G,
    RFD_MUX_PORT_PATH_NUM
};

// rf resolution bandwidth
enum RFD_RESBW
{
    RFD_RESBW_100,
    RFD_RESBW_300,
    RFD_RESBW_1K,
    RFD_RESBW_3K,
    RFD_RESBW_10K,
    RFD_RESBW_30k,
    RFD_RESBW_100K,
    RFD_RESBW_300K,
    RFD_RESBW_NUM
};

// rf diag mux to port module path
enum RFD_MUX_PATH
{
    RFD_MUX_PATH_J5DET,
    RFD_MUX_PATH_J56,
    RFD_MUX_PATH_J57,
    RFD_MUX_PATH_J58,
    RFD_MUX_PATH_J8DET,
    RFD_MUX_PATH_NUM
};

// rf diag mux module path test
enum RFD_MUX_PATH_TEST_J51
{
    RFD_MUX_PATH_TEST_J51_U11_RF1,
    RFD_MUX_PATH_TEST_J51_INPUT_DET,
    RFD_MUX_PATH_TEST_J51_DSA5,
    RFD_MUX_PATH_TEST_J51_DSA1,
    RFD_MUX_PATH_TEST_J51_INPUT_GB_SW,
    RFD_MUX_PATH_TEST_J51_INPUT_AMP_SW,
    RFD_MUX_PATH_TEST_J51_OUTPUT_GB_SW,
    RFD_MUX_PATH_TEST_J51_OUTPUT_TERM,
    RFD_MUX_PATH_TEST_J51_NUM
};

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCREMENT OPERATORS for ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf diag mux
inline RFD_MUX_PORT_PATH         &operator++(RFD_MUX_PORT_PATH& c)   { return c = RFD_MUX_PORT_PATH(c + 1);    }
inline RFD_MUX_PATH              &operator++(RFD_MUX_PATH& c)        { return c = RFD_MUX_PATH(c + 1);         }


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RAVENCheckLOMuxModule
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RAVENCheckLOMuxModule: public RAVENBase
{
    void InitParams();                  // Used to initialize Task data

    void TaskSetup();                   // Hardware setup

    void DCVTaskExecute();              // Used to execute a Task

    void TaskCleanup(bool is_reset);    // Cleanup hardware setup

    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task


    // Mux module tests
    void CheckCPLD();               // Check CPLD Test register

    void CheckPowerMonitors();      // Check the distribution module monitors

    void CheckTempMonitors();       // Check the distribution module monitors
#if 1 //def UNUSED_CODE
    void CheckMuxToPortPaths();     // Check the distribution module paths

    void CheckMuxToMuxPaths();      // Check the distribution module paths
#endif //UNUSED_CODE

    // Support methods
#if 1 //def UNUSED_CODE    
    bool    HasUserRequestedReset();
 
    bool    CalibratePortPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector, FloatS level1, FloatS level2, FloatS frequency);

    double  ReadPortPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PORT_PATH pathIndex, RFPortMonitorS detector);

    bool    CalibrateAndCheckRangeMuxPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PATH pathIndex, FloatS level1, FloatS level2, FloatS frequency);

    double  ReadMuxPowerDetector(int ravenBrick, int moduleNum, RFD_MUX_PATH pathIndex);

    void ResetGeneratorsAndModules();
#endif //UNUSED_CODE
    // mux to port path info                                                                                 
    StringS         GetMuxPortPathLabel(RFD_MUX_PORT_PATH path)                     { return GetMuxPortPath(path).label;}
    StringS         GetMuxPortPathInputDSALabel(RFD_MUX_PORT_PATH path)             { return GetMuxPortPath(path).inputDSALabel;}
    StringS         GetMuxPortPathOutputDSALabel(RFD_MUX_PORT_PATH path)            { return GetMuxPortPath(path).outputDSALabel;}
    RFMuxModeS      GetMuxPortPathMode(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).mode;}
    double          GetMuxPortPathLoss(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).loss;}
    unsigned int    GetMuxPortPathPort(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).port;}
    unsigned int    GetMuxPortForPath(RFD_MUX_PORT_PATH path, int ravenBrick )      { return GetMuxPortPath(path).portForPath[ravenBrick-1];}
    bool            GetMuxPortPathGain(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).gain;}
    RFD_MUX_SW      GetMuxPortPathOutputSwitch(RFD_MUX_PORT_PATH path, int sw )     { return GetMuxPortPath(path).outSw[sw];}
    unsigned int    GetMuxPortPathOutputSwitchPos(RFD_MUX_PORT_PATH path, int sw )  { return GetMuxPortPath(path).swPos[sw];}

    // mux to mux path info                                                                                
    StringS         GetMuxPathLabel(RFD_MUX_PATH path)                          { return GetMuxPath(path).label;}
    RFMuxModeS      GetMuxPathInput(RFD_MUX_PATH path)                          { return GetMuxPath(path).input;}
    RFMuxModeS      GetMuxPathMode(RFD_MUX_PATH path)                           { return GetMuxPath(path).mode;}
    double          GetMuxPathLoss(RFD_MUX_PATH path)                           { return GetMuxPath(path).loss;}
    RFD_MUX_SW      GetMuxPathInputSwitch(RFD_MUX_PATH path, int sw )           { return GetMuxPath(path).inSw[sw];}
    unsigned int    GetMuxPathInputSwitchPos(RFD_MUX_PATH path, int sw )        { return GetMuxPath(path).swPos[sw];}

    // mux switch info                                                                              
    StringS         GetMuxSwitchLabel(RFD_MUX_SW swEnum, int pos )              { return GetMuxSW(swEnum).label[(pos-1)%2];}
    RF_MUX_SWITCH   GetMuxSwitch(RFD_MUX_SW swEnum)                             { return GetMuxSW(swEnum).sw;}

    // resolution bandwidth info
    double          GetResBwSampleRate(RFD_RESBW resbw)                         { return GetResBW(resbw).rate;}
    unsigned long   GetResBwSamples(RFD_RESBW resbw)                            { return GetResBW(resbw).samples;}
    unsigned long   GetResBwBin(RFD_RESBW resbw)                                { return GetResBW(resbw).bin;}
    double          GetResBwOffset(RFD_RESBW resbw)                             { return GetResBW(resbw).offset;}

private:
//    int         BrickNum;
//    int         ModuleNum;
    FloatM1D    TimeDataM1D;
    FloatM1D    FreqDataM1D;
    double      SampleRate;
    BoolS       DlogBool;
    double      PortDetectorSlope;      // V/dBm
    double      PortDetectorIntercept;  // dBm
    double      MuxDetectorSlope;       // V/dBm
    double      MuxDetectorIntercept;   // dBm
    BoolS       EnableCheckPowerMonitors;  // Characterization Parameter
    BoolS       EnableCheckTempMonitors;   // Characterization Parameter
    BoolS       EnableCheckMuxToPortPaths; // Characterization Parameter
    FloatS      SelectedLOFrequency;       // Characterization Parameter
    BoolS       EnableCheckPathsIsolation; // Characterization Parameter
    BoolS       EnableCheckInputDSA;       // Characterization Parameter
    BoolS       EnableCheckOutputDSAs;     // Characterization Parameter
    BoolS       EnableAllDSACodes;         // Characterization Parameter
    BoolS       EnableDSAPlot;             // Characterization Parameter
    BoolS       EnableDSAPlotSave;         // Characterization Parameter
    
    IntS        SelectedModule;            // Characterization Parameter
    BoolS       IsDigitizerSettled;
    StringS     DigInfoString;
                                       
    // mux label info                                                                              
    StringS GetMuxLabel(int muxNum )
    { 
        StringS     MuxLabelArray[3] = { "Mux A", "Mux B", "LO Mux" };
        return MuxLabelArray[(muxNum-1)%3];
    };

    

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Mux to Port Path Info
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct RFD_MUX_PORT_PATH_INFO
    {
        StringS         label;          // name
        StringS         inputDSALabel;  // name
        StringS         outputDSALabel; // name
        RFMuxModeS      mode;           // mux mode 
        double          loss;           // path loss up to input port detector
        unsigned int    port;           // port # (1-4)
        unsigned int    portForPath[2]; // port for path - brick # (1 or 2) (odd/even)
        bool            gain;           // output gain (true or false)
        RFD_MUX_SW      outSw[4];       // output switches: gain/bypass input, amplifier, gain/bypass output, & termination
        unsigned int    swPos[4];       // switch continuity position for path used for index into table 
    };                            

    RFD_MUX_PORT_PATH_INFO GetMuxPortPath(RFD_MUX_PORT_PATH path)
    {
        // 
        RFD_MUX_PORT_PATH_INFO info[RFD_MUX_PORT_PATH_NUM] =
        {
            // label,       inputDSA,   outputDSA,  mode                Loss        Port,    portOdd, portEven,    Gain,   gain/bypass input,  amplifier,          gain/bypass output, termination,       swPos           
            { "J5_to_J1",   "DSA 5",    "DSA 1",    RF_MUX_INPUT_A,      5.1 ,       1,      { 1,      2 },        true,   { RFD_MUX_SW_U25,   RFD_MUX_SW_U26,     RFD_MUX_SW_U28,     RFD_MUX_SW_U29 },  {1,1,2,2} },
            { "J5_to_J1",   "DSA 5",    "DSA 1",    RF_MUX_INPUT_A,      21.3,       1,      { 1,      2 },        false,  { RFD_MUX_SW_U25,   RFD_MUX_SW_NONE,    RFD_MUX_SW_U28,     RFD_MUX_SW_U29 },  {2,2,1,1} },
            { "J5_to_J2",   "DSA 5",    "DSA 2",    RF_MUX_INPUT_A,      5.1 ,       2,      { 3,      4 },        true,   { RFD_MUX_SW_U30,   RFD_MUX_SW_U31,     RFD_MUX_SW_U33,     RFD_MUX_SW_U34 },  {1,1,2,2} },
            { "J5_to_J2",   "DSA 5",    "DSA 2",    RF_MUX_INPUT_A,      21.3,       2,      { 3,      4 },        false,  { RFD_MUX_SW_U30,   RFD_MUX_SW_NONE,    RFD_MUX_SW_U33,     RFD_MUX_SW_U34 },  {2,2,1,1} },
            { "J5_to_J3",   "DSA 5",    "DSA 3",    RF_MUX_INPUT_A,      5.1 ,       3,      { 5,      6 },        true,   { RFD_MUX_SW_U35,   RFD_MUX_SW_U36,     RFD_MUX_SW_U38,     RFD_MUX_SW_U39 },  {1,1,2,2} },
            { "J5_to_J3",   "DSA 5",    "DSA 3",    RF_MUX_INPUT_A,      21.3,       3,      { 5,      6 },        false,  { RFD_MUX_SW_U35,   RFD_MUX_SW_NONE,    RFD_MUX_SW_U38,     RFD_MUX_SW_U39 },  {2,2,1,1} },
            { "J5_to_J4",   "DSA 5",    "DSA 4",    RF_MUX_INPUT_A,      5.1 ,       4,      { 7,      8 },        true,   { RFD_MUX_SW_U40,   RFD_MUX_SW_U41,     RFD_MUX_SW_U43,     RFD_MUX_SW_U44 },  {1,1,2,2} },
            { "J5_to_J4",   "DSA 5",    "DSA 4",    RF_MUX_INPUT_A,      21.3,       4,      { 7,      8 },        false,  { RFD_MUX_SW_U40,   RFD_MUX_SW_NONE,    RFD_MUX_SW_U43,     RFD_MUX_SW_U44 },  {2,2,1,1} },
            { "J8_to_J1",   "DSA 6",    "DSA 1",    RF_MUX_INPUT_B,      5.1 ,       1,      { 1,      2 },        true,   { RFD_MUX_SW_U25,   RFD_MUX_SW_U26,     RFD_MUX_SW_U28,     RFD_MUX_SW_U29 },  {1,1,2,2} },
            { "J8_to_J2",   "DSA 6",    "DSA 2",    RF_MUX_INPUT_B,      5.1 ,       2,      { 3,      4 },        true,   { RFD_MUX_SW_U30,   RFD_MUX_SW_U31,     RFD_MUX_SW_U33,     RFD_MUX_SW_U34 },  {1,1,2,2} },
            { "J8_to_J3",   "DSA 6",    "DSA 3",    RF_MUX_INPUT_B,      5.1 ,       3,      { 5,      6 },        true,   { RFD_MUX_SW_U35,   RFD_MUX_SW_U36,     RFD_MUX_SW_U38,     RFD_MUX_SW_U39 },  {1,1,2,2} },
            { "J8_to_J4",   "DSA 6",    "DSA 4",    RF_MUX_INPUT_B,      5.1 ,       4,      { 7,      8 },        true,   { RFD_MUX_SW_U40,   RFD_MUX_SW_U41,     RFD_MUX_SW_U43,     RFD_MUX_SW_U44 },  {1,1,2,2} },
        };

        return info[path];
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Mux to Mux Path Info
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct RFD_MUX_PATH_INFO
    {
        StringS         label;      // name
        RFMuxModeS      input;      // mux input A/B
        RFMuxModeS      mode;       // mux mode 
        double          loss;       // path loss up to input mux detector
        RFD_MUX_SW      inSw[4];    // input switches: U11, U12, U15, & U16
        unsigned int    swPos[4];   // switch continuity position for path used for index into table 
    };                            

    RFD_MUX_PATH_INFO GetMuxPath(RFD_MUX_PATH path)
    {
        // 
        RFD_MUX_PATH_INFO info[RFD_MUX_PATH_NUM] =
        {
            // label,           input,              mode                    Loss,       u11Sw,              u12Sw,              u15Sw,              u16Sw           
            { "J5 to DET1",     RF_MUX_INPUT_A,     RF_MUX_INPUT_A,         1.2,        { RFD_MUX_SW_U11,   RFD_MUX_SW_NONE,    RFD_MUX_SW_NONE,    RFD_MUX_SW_NONE },  {1,1,1,1} },
            { "J5 to J6",       RF_MUX_INPUT_A,     RF_MUX_OTHER_BRICK,     5.6,        { RFD_MUX_SW_U11,   RFD_MUX_SW_U12,     RFD_MUX_SW_NONE,    RFD_MUX_SW_NONE },  {2,2,1,1} },
            { "J5 to J7",       RF_MUX_INPUT_A,     RF_MUX_LO_MUX,          6.8,        { RFD_MUX_SW_U11,   RFD_MUX_SW_U12,     RFD_MUX_SW_U15,     RFD_MUX_SW_NONE },  {2,1,2,1} },
            { "J5 to J8",       RF_MUX_INPUT_A,     RF_MUX_OTHER_MUX,       8.0,        { RFD_MUX_SW_U11,   RFD_MUX_SW_U12,     RFD_MUX_SW_U15,     RFD_MUX_SW_U16  },  {2,1,1,1} },
            { "J8 to DET2",     RF_MUX_INPUT_B,     RF_MUX_INPUT_B,         1.2,        { RFD_MUX_SW_NONE,  RFD_MUX_SW_NONE,    RFD_MUX_SW_NONE,    RFD_MUX_SW_U16  },  {1,1,1,2} },
        };

        return info[path];
    }
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Mux Switch Info
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct RFD_MUX_SWITCH_INFO
    {
        StringS             label[2];       // name
        RF_MUX_SWITCH       sw;             // switch
    };                            

    RFD_MUX_SWITCH_INFO GetMuxSW(RFD_MUX_SW swEnum)
    {
        // 
        RFD_MUX_SWITCH_INFO info[RFD_MUX_SW_NUM] =
        {
           // label,                        switch,           
           { { "U11-RF1",   "U11-RF2" },    RF_MUX_U11 },
           { { "U12-RF1",   "U12-RF2" },    RF_MUX_U12 },
           { { "U15-RF1",   "U15-RF2" },    RF_MUX_U15 },
           { { "U16-RF1",   "U16-RF2" },    RF_MUX_U16 },
           { { "U25-RF1",   "U25-RF2" },    RF_MUX_U25 },
           { { "U26-RF1",   "U26-RF2" },    RF_MUX_U26 },
           { { "U28-RF1",   "U28-RF2" },    RF_MUX_U28 },
           { { "U29-RF1",   "U29-RF2" },    RF_MUX_U29 },
           { { "U30-RF1",   "U30-RF2" },    RF_MUX_U30 },
           { { "U31-RF1",   "U31-RF2" },    RF_MUX_U31 },
           { { "U33-RF1",   "U33-RF2" },    RF_MUX_U33 },
           { { "U34-RF1",   "U34-RF2" },    RF_MUX_U34 },
           { { "U35-RF1",   "U35-RF2" },    RF_MUX_U35 },
           { { "U36-RF1",   "U36-RF2" },    RF_MUX_U36 },
           { { "U38-RF1",   "U38-RF2" },    RF_MUX_U38 },
           { { "U39-RF1",   "U39-RF2" },    RF_MUX_U39 },
           { { "U41-RF1",   "U41-RF2" },    RF_MUX_U40 },
           { { "U42-RF1",   "U42-RF2" },    RF_MUX_U41 },
           { { "U43-RF1",   "U43-RF2" },    RF_MUX_U43 },
           { { "U44-RF1",   "U44-RF2" },    RF_MUX_U44 },
        };

        return info[swEnum];
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Mux Resolution Bandwidth Info
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    struct RFD_RESBW_INFO
    {
        double          rate;
        unsigned long   samples;
        unsigned short  bin;
        double          offset;
    };

    RFD_RESBW_INFO GetResBW(RFD_RESBW resbw)
    {
        RFD_RESBW_INFO info[RFD_RESBW_NUM] = 
        {
            // rate     samples bin     offset
            { 3.2768e6, 32768,  11011,  1.1011e6 },  
            { 2.4576e6, 8192,   3671,   1.1013e6 },
            { 4.096e6,  4096,   1101,   1.101e6  },
            { 3.072e6,  1024,   367,    1.101e6  },
            { 2.56e6,   256,    111,    1.11e6   },
            { 3.84e6,   128,    37,     1.11e6   },
            { 3.2e6,    32,     11,     1.1e6    },
            { 2.4e6,    8,      3,      0.9e6    }
        };

        return info[resbw];
    }


};


