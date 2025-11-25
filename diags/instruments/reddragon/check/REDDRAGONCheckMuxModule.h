// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCheckMuxModule.h
// Description: REDDRAGON DCV source file
// 


#pragma once

#include "REDDRAGONBase.h"

//---------------------------------------------------------------------------
// ENUMS
//---------------------------------------------------------------------------
// rf diag mux switches
enum RFD_MUX_SW
{
    RFD_MUX_SW_NONE,

    RFD_MUX_SW_U11,
    RFD_MUX_SW_U12,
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
};

// rf diag mux to port module path
enum RFD_MUX_PORT_PATH
{
    RFD_MUX_PORT_PATH_J61G,
    RFD_MUX_PORT_PATH_J61B,
    RFD_MUX_PORT_PATH_J62G,
    RFD_MUX_PORT_PATH_J62B,
    RFD_MUX_PORT_PATH_J63G,
    RFD_MUX_PORT_PATH_J63B,
    RFD_MUX_PORT_PATH_J64G,
    RFD_MUX_PORT_PATH_J64B,
    RFD_MUX_PORT_PATH_J81G,
    RFD_MUX_PORT_PATH_J82G,
    RFD_MUX_PORT_PATH_J83G,
    RFD_MUX_PORT_PATH_J84G,
};

// rf diag mux to port module path
enum RFD_MUX_PATH
{
    RFD_MUX_PATH_J6DET,
    RFD_MUX_PATH_J6J7,
    RFD_MUX_PATH_J6J8,
    RFD_MUX_PATH_J8J6,
    RFD_MUX_PATH_J8J7,
    RFD_MUX_PATH_J8DET,
};


//---------------------------------------------------------------------------
// CLASS REDDRAGONCheckMuxModule
//---------------------------------------------------------------------------
class REDDRAGONCheckMuxModule: public REDDRAGONBase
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
    void CheckMuxToPortPaths();     // Check the distribution module paths
    void CheckMuxToMuxPaths();      // Check the distribution module paths

    bool HasUserRequestedReset();
    void CalibratePortPowerDetector(int brickNum, int portModuleNo, RFPortMonitorS detector);
    double ReadPortPowerDetector(int brickNum, int portModuleNo, RFPortMonitorS detector);
    bool CalibrateAndCheckRangeMuxPowerDetector(int msrBrickNum, int msrModuleNum, RFMuxModeS msrMuxMode, RFMuxMonitorS detector,int srcBrickNum, int srcModuleNum, RFMuxModeS srcMuxMode, FloatS level1, FloatS level2, FloatS frequency);
    double ReadMuxPowerDetector(int msrBrickNum, int msrModuleNum, RFMuxMonitorS detector);
    void ResetGeneratorsAndModules();

    // mux to port path info                                                                                 
    StringS         GetMuxPortPathLabel(RFD_MUX_PORT_PATH path)                     { return GetMuxPortPath(path).label;}
    StringS         GetMuxPortPathInputDSALabel(RFD_MUX_PORT_PATH path)             { return GetMuxPortPath(path).inputDSALabel;}
    StringS         GetMuxPortPathOutputDSALabel(RFD_MUX_PORT_PATH path)            { return GetMuxPortPath(path).outputDSALabel;}
    RFMuxModeS      GetMuxPortPathMode(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).mode;}
    double          GetMuxPortPathLoss(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).loss;}
    unsigned int    GetMuxPortPathPort(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).port;}
    unsigned int    GetMuxPortForPath(RFD_MUX_PORT_PATH path, int brickNum )       { return GetMuxPortPath(path).portForPath[brickNum-1];}
    bool            GetMuxPortPathGain(RFD_MUX_PORT_PATH path)                      { return GetMuxPortPath(path).gain;}
    RFD_MUX_SW      GetMuxPortPathOutputSwitch(RFD_MUX_PORT_PATH path, int sw )     { return GetMuxPortPath(path).outSw[sw];}
    unsigned int    GetMuxPortPathOutputSwitchPos(RFD_MUX_PORT_PATH path, int sw )  { return GetMuxPortPath(path).swPos[sw];}


    // mux switch info                                                                              
    StringS         GetMuxSwitchLabel(RFD_MUX_SW swEnum, int pos )              { return GetMuxSW(swEnum).label[(pos-1)%2];}
    RF_MUX_SWITCH   GetMuxSwitch(RFD_MUX_SW swEnum)                             { return GetMuxSW(swEnum).sw;}

private:
    FloatM1D TimeDataM1D;
    FloatM1D FreqDataM1D;
    double SampleRate;
    BoolS DlogBool;
    double PortDetectorSlope;      // V/dBm
    double PortDetectorOffset;  // dBm
    double MuxDetectorSlope;       // V/dBm
    double MuxDetectorIntercept;   // dBm
    BoolS EnableAllDSACodes;       // Characterization Parameter
    BoolS EnablePlot;              // Characterization Parameter
    BoolS EnablePlotSave;          // Characterization Parameter
    IntS SelectedModule;           // Characterization Parameter
    BoolS IsDigitizerSettled;
    StringS DigInfoString;
                                       
    // mux label info                                                                              
    const StringS& GetMuxLabel(int muxNum) const
    {
        static map<int, StringS> MuxLabelArray =
        {
            { 1, "Mux A " },
            { 2, "Mux B " },
            { 3, "LO Mux" }
        };
        return MuxLabelArray[muxNum];
    }

    //---------------------------------------------------------------------------
    // Mux to Port Path Info
    //---------------------------------------------------------------------------
    struct RFD_MUX_PORT_PATH_INFO
    {
        StringS label;             // name
        StringS inputDSALabel;     // name
        StringS outputDSALabel;    // name
        RFMuxModeS mode;           // mux mode
        double loss;               // path loss up to input port detector
        int port;                  // port # (1-4)
        vector<int> portForPath;   // port for path - brick # (1 or 2) (odd/even)
        bool gain;                 // output gain (true or false)
        vector<RFD_MUX_SW> outSw;  // output switches: gain/bypass input, amplifier, gain/bypass output, & termination
        vector<int> swPos;         // switch continuity position for path used for index into table
    };                            

    const RFD_MUX_PORT_PATH_INFO& GetMuxPortPath(RFD_MUX_PORT_PATH path) const
    {
        static map<RFD_MUX_PORT_PATH, RFD_MUX_PORT_PATH_INFO> info=
        {
                                              // label,    inputDSA,   outputDSA,                mode      Loss   Port,  port(odd/even)    Gain,    gain/bypass input,           amplifier, gain/bypass output,       termination,           swPos
             { RFD_MUX_PORT_PATH_J61G, /**/{ "J6_to_J1", /**/"DSA 5", /**/"DSA 1", /**/RF_MUX_INPUT_A, /* */5.1, /**/1, /**/{ 1, 2 }, /* */true, /**/{ RFD_MUX_SW_U25, /**/RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U28, /**/RFD_MUX_SW_U29 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J61B, /**/{ "J6_to_J1", /**/"DSA 5", /**/"DSA 1", /**/RF_MUX_INPUT_A, /**/21.3, /**/1, /**/{ 1, 2 }, /**/false, /**/{ RFD_MUX_SW_U25, /**/RFD_MUX_SW_U26,  /**/RFD_MUX_SW_U28, /**/RFD_MUX_SW_U29 }, { 2, 2, 1, 1 } } },
             { RFD_MUX_PORT_PATH_J62G, /**/{ "J6_to_J2", /**/"DSA 5", /**/"DSA 2", /**/RF_MUX_INPUT_A, /* */5.1, /**/2, /**/{ 3, 4 }, /* */true, /**/{ RFD_MUX_SW_U30, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U33, /**/RFD_MUX_SW_U34 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J62B, /**/{ "J6_to_J2", /**/"DSA 5", /**/"DSA 2", /**/RF_MUX_INPUT_A, /**/21.3, /**/2, /**/{ 3, 4 }, /**/false, /**/{ RFD_MUX_SW_U30, /**/RFD_MUX_SW_U31, /**/RFD_MUX_SW_U33, /**/RFD_MUX_SW_U34 }, { 2, 2, 1, 1 } } },
             { RFD_MUX_PORT_PATH_J63G, /**/{ "J6_to_J3", /**/"DSA 5", /**/"DSA 3", /**/RF_MUX_INPUT_A, /* */5.1, /**/3, /**/{ 5, 6 }, /* */true, /**/{ RFD_MUX_SW_U35, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U38, /**/RFD_MUX_SW_U39 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J63B, /**/{ "J6_to_J3", /**/"DSA 5", /**/"DSA 3", /**/RF_MUX_INPUT_A, /**/21.3, /**/3, /**/{ 5, 6 }, /**/false, /**/{ RFD_MUX_SW_U35, /**/RFD_MUX_SW_U36, /**/RFD_MUX_SW_U38, /**/RFD_MUX_SW_U39 }, { 2, 2, 1, 1 } } },
             { RFD_MUX_PORT_PATH_J64G, /**/{ "J6_to_J4", /**/"DSA 5", /**/"DSA 4", /**/RF_MUX_INPUT_A, /* */5.1, /**/4, /**/{ 7, 8 }, /* */true, /**/{ RFD_MUX_SW_U40, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U43, /**/RFD_MUX_SW_U44 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J64B, /**/{ "J6_to_J4", /**/"DSA 5", /**/"DSA 4", /**/RF_MUX_INPUT_A, /**/21.3, /**/4, /**/{ 7, 8 }, /**/false, /**/{ RFD_MUX_SW_U40, /**/RFD_MUX_SW_U41, /**/RFD_MUX_SW_U43, /**/RFD_MUX_SW_U44 }, { 2, 2, 1, 1 } } },
             { RFD_MUX_PORT_PATH_J81G, /**/{ "J8_to_J1", /**/"DSA 6", /**/"DSA 1", /**/RF_MUX_INPUT_B, /* */5.1, /**/1, /**/{ 1, 2 }, /* */true, /**/{ RFD_MUX_SW_U25, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U28, /**/RFD_MUX_SW_U29 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J82G, /**/{ "J8_to_J2", /**/"DSA 6", /**/"DSA 2", /**/RF_MUX_INPUT_B, /* */5.1, /**/2, /**/{ 3, 4 }, /* */true, /**/{ RFD_MUX_SW_U30, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U33, /**/RFD_MUX_SW_U34 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J83G, /**/{ "J8_to_J3", /**/"DSA 6", /**/"DSA 3", /**/RF_MUX_INPUT_B, /* */5.1, /**/3, /**/{ 5, 6 }, /* */true, /**/{ RFD_MUX_SW_U35, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U38, /**/RFD_MUX_SW_U39 }, { 1, 1, 2, 2 } } },
             { RFD_MUX_PORT_PATH_J84G, /**/{ "J8_to_J4", /**/"DSA 6", /**/"DSA 4", /**/RF_MUX_INPUT_B, /* */5.1, /**/4, /**/{ 7, 8 }, /* */true, /**/{ RFD_MUX_SW_U40, /* */RFD_MUX_SW_NONE, /**/RFD_MUX_SW_U43, /**/RFD_MUX_SW_U44 }, { 1, 1, 2, 2 } } },

        };

        return info[path];
    }

    //---------------------------------------------------------------------------
    // Mux Switch Info
    //---------------------------------------------------------------------------

    struct RFD_MUX_SWITCH_INFO
    {
        vector<StringS> label;  // label
        RF_MUX_SWITCH sw;       // switch
    };  


    RFD_MUX_SWITCH_INFO GetMuxSW(RFD_MUX_SW swEnum)
    {
        static std::map<RFD_MUX_SW, RFD_MUX_SWITCH_INFO> info =
        {
//            RFD_MUX_SW                     label                   RF_MUX_SWITCH
            { RFD_MUX_SW::RFD_MUX_SW_U11, { { "U11-RF1", "U11-RF2" }, RF_MUX_SWITCH::RF_MUX_U11 } },
            { RFD_MUX_SW::RFD_MUX_SW_U12, { { "U12-RF1", "U12-RF2" }, RF_MUX_SWITCH::RF_MUX_U12 } },
//            { RFD_MUX_SW::RFD_MUX_SW_U15, { { "U15-RF1", "U15-RF2" }, RF_MUX_SWITCH::RF_MUX_U15 } },
            { RFD_MUX_SW::RFD_MUX_SW_U16, { { "U16-RF1", "U16-RF2" }, RF_MUX_SWITCH::RF_MUX_U16 } },
            { RFD_MUX_SW::RFD_MUX_SW_U25, { { "U25-RF1", "U25-RF2" }, RF_MUX_SWITCH::RF_MUX_U25 } },
            { RFD_MUX_SW::RFD_MUX_SW_U26, { { "U26-RF1", "U26-RF2" }, RF_MUX_SWITCH::RF_MUX_U26 } },
            { RFD_MUX_SW::RFD_MUX_SW_U28, { { "U28-RF1", "U28-RF2" }, RF_MUX_SWITCH::RF_MUX_U28 } },
            { RFD_MUX_SW::RFD_MUX_SW_U29, { { "U29-RF1", "U29-RF2" }, RF_MUX_SWITCH::RF_MUX_U29 } },
            { RFD_MUX_SW::RFD_MUX_SW_U30, { { "U30-RF1", "U30-RF2" }, RF_MUX_SWITCH::RF_MUX_U30 } },
            { RFD_MUX_SW::RFD_MUX_SW_U31, { { "U31-RF1", "U31-RF2" }, RF_MUX_SWITCH::RF_MUX_U31 } },
            { RFD_MUX_SW::RFD_MUX_SW_U33, { { "U33-RF1", "U33-RF2" }, RF_MUX_SWITCH::RF_MUX_U33 } },
            { RFD_MUX_SW::RFD_MUX_SW_U34, { { "U34-RF1", "U34-RF2" }, RF_MUX_SWITCH::RF_MUX_U34 } },
            { RFD_MUX_SW::RFD_MUX_SW_U35, { { "U35-RF1", "U35-RF2" }, RF_MUX_SWITCH::RF_MUX_U35 } },
            { RFD_MUX_SW::RFD_MUX_SW_U36, { { "U36-RF1", "U36-RF2" }, RF_MUX_SWITCH::RF_MUX_U36 } },
            { RFD_MUX_SW::RFD_MUX_SW_U38, { { "U38-RF1", "U38-RF2" }, RF_MUX_SWITCH::RF_MUX_U38 } },
            { RFD_MUX_SW::RFD_MUX_SW_U39, { { "U39-RF1", "U39-RF2" }, RF_MUX_SWITCH::RF_MUX_U39 } },
            { RFD_MUX_SW::RFD_MUX_SW_U40, { { "U40-RF1", "U40-RF2" }, RF_MUX_SWITCH::RF_MUX_U40 } },
            { RFD_MUX_SW::RFD_MUX_SW_U41, { { "U41-RF1", "U41-RF2" }, RF_MUX_SWITCH::RF_MUX_U41 } },
            { RFD_MUX_SW::RFD_MUX_SW_U43, { { "U43-RF1", "U43-RF2" }, RF_MUX_SWITCH::RF_MUX_U43 } },
            { RFD_MUX_SW::RFD_MUX_SW_U44, { { "U44-RF1", "U44-RF2" }, RF_MUX_SWITCH::RF_MUX_U44 } },
        };

        return info[swEnum];
    }

};


