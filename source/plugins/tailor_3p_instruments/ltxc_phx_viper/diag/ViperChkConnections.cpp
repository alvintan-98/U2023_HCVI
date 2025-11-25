// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkConnections.cpp
// Description: ViperChkConnections DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "UnisonIncludeDiag.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"

#include "ViperChkConnections.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"
#include <stdio.h>
//#include "gpib_N1914.h" // for power sensor


using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;
/*
namespace ViperDCV
{
    enum
    {
        cFI, // Current I Fundamental
        cFQ, // Current Q Fundamental
        cPS, // Current Power Sensor
        rFI, // Refrence I fundumental
        rFQ, // Refrence Q fundumental
        rPS, // Referenc Power Sensor
        dFI, // Delta from Last I Fundamental
        dFQ, // Delta from Last Q Fundamental
        dPS, // Delta from Last Power Sensor
        drFI,// Delta from Reference I Fundamental
        drFQ,// Delta from Reference Q Fundamental
        drPS,// Delta from Reference Power Sensor
        lDC, // Last DC
        lH2, // Last Harmonic 2
        lH3, // Last Harmonic 2
        lNF, // Last Noise Floor
        Invalid
    };
    const char* testModeStrings[17] = { "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid" };
}
*/
const char* testModeStrings[17] = { "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid" };


using namespace ViperDCV;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkConnections::InitParams(const utl_IPinML& ipins)
{
    VIPER_TRACE("InitParams", "Begin");

    VIPER_TRACE("InitParams", "End");
}


//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkConnections::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    // Char Params
    if(!GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout << "Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    CP_EnableTimeDomainPlots = false;
    if(!GetCharParameter("CP_EnableTimeDomainPlots", CP_EnableTimeDomainPlots)) cout << "Internal Error: Characaterization Parameter CP_EnableTimeDomainPlots not found, defaulting to " << CP_EnableTimeDomainPlots << endl;
    VIPER_TRACE("CP_EnableTimeDomainPlots", CP_EnableTimeDomainPlots);

    CP_EnableFreqDomainPlots = false;
    if(!GetCharParameter("CP_EnableFreqDomainPlots", CP_EnableFreqDomainPlots)) cout << "Internal Error: Characaterization Parameter CP_EnableFreqDomainPlots not found, defaulting to " << CP_EnableFreqDomainPlots << endl;
    VIPER_TRACE("CP_EnableFreqDomainPlots", CP_EnableFreqDomainPlots);

    CP_DevelopUsingInternalTable = false;
    if(!GetCharParameter("CP_DevelopUsingInternalTable", CP_DevelopUsingInternalTable)) cout << "Internal Error: Characaterization Parameter CP_DevelopUsingInternalTable not found, defaulting to " << CP_DevelopUsingInternalTable << endl;
    VIPER_TRACE("CP_DevelopUsingInternalTable", CP_DevelopUsingInternalTable);

    CP_SpecIndexFrom = 0;
    if(!GetCharParameter("CP_SpecIndexFrom", CP_SpecIndexFrom)) cout << "Internal Error: Characaterization Parameter CP_SpecIndexFrom not found, defaulting to " << CP_SpecIndexFrom << endl;
    VIPER_TRACE("CP_SpecIndexFrom", CP_SpecIndexFrom);

    CP_SpecIndexTo = 0;
    if(!GetCharParameter("CP_SpecIndexTo", CP_SpecIndexTo)) cout << "Internal Error: Characaterization Parameter CP_SpecIndexTo not found, defaulting to " << CP_SpecIndexTo << endl;
    VIPER_TRACE("CP_SpecIndexTo", CP_SpecIndexTo);

    CP_PowerSensorTests_Only = false;
    if(!GetCharParameter("CP_PowerSensorTests_Only", CP_PowerSensorTests_Only)) cout << "Internal Error: Characaterization Parameter CP_PowerSensorTests_Only not found, defaulting to " << CP_PowerSensorTests_Only << endl;
    VIPER_TRACE("CP_PowerSensorTests_Only", CP_PowerSensorTests_Only);


    //                                       txInVp; txCarHz;      txIGn;txQGn;txIfAIdx;txIfQIdx;txSIdx;rxCarHz;      rxIfAIdx;rxIfQIdx;rxBbHIdx;rxBbLIdx;rxBbShort;rxCsAIdx;rxFnAIdx;rxSIdx;rxWaitSec;testMode;rxOutVp;rxExpVal;rxExpLo;rxExpHi;txRxIDTitle
    // TX: IF Attenuation using RX to measure
    CheckArgsArrayInternal[0] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    cFI,     0.4,    -10.0,    -20.0,   -0.0,   "TxFund......." };
    CheckArgsArrayInternal[1] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  1,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -0.20,    -5.0,   -0.05,   "dTxIfA(1-0).." };
    CheckArgsArrayInternal[2] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  2,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(2-1).." };
    CheckArgsArrayInternal[3] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  3,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(3-2).." };
    CheckArgsArrayInternal[4] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  4,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(4-3).." };
    CheckArgsArrayInternal[5] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  5,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(5-4).." };
    CheckArgsArrayInternal[6] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  6,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(6-5).." };
    CheckArgsArrayInternal[7] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  7,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(7-6).." };
    CheckArgsArrayInternal[8] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  8,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(8-7).." };
    CheckArgsArrayInternal[9] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  9,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(9-8).." };
    CheckArgsArrayInternal[10] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 10,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(10-9)." };
    CheckArgsArrayInternal[11] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 11,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(11-10)" };
    CheckArgsArrayInternal[12] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 12,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(12-11)" };
    CheckArgsArrayInternal[13] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 13,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    -1.25,    -5.0,   -0.25,   "dTxIfA(13-12)" };
    CheckArgsArrayInternal[14] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 14,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    +5.00,   -20.0,   +20.0,   "dTxIfA(14-13)" };
    CheckArgsArrayInternal[15] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0, 15,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,     0.4,    +5.00,   -20.0,   +20.0,   "dTxIfA(15-14)" };
    // RX: Fundamental and harmonics
    CheckArgsArrayInternal[16] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    cFI,     0.4,    -10.0,    -20.0,   -0.0,   "FundRxIfA{0)." };
    CheckArgsArrayInternal[17] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    lDC,     0.4,    -40.0,   -999.0,  -30.0,   "DC..........." };
    CheckArgsArrayInternal[18] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    lH2,     0.4,    -50.0,   -999.0,  -30.0,   "Harm2........" };
    CheckArgsArrayInternal[19] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    lH3,     0.4,    -70.0,   -999.0,  -50.0,   "Harm3........" };
    CheckArgsArrayInternal[20] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    lNF,     0.4,    -70.0,   -999.0,  -50.0,   "NoiseFloor..." };
    // RX: IF Attenuation
    CheckArgsArrayInternal[21] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     1,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.05,   "dRxIfA(1-0).." };
    CheckArgsArrayInternal[22] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     2,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(2-1).." };
    CheckArgsArrayInternal[23] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     3,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(3-2).." };
    CheckArgsArrayInternal[24] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     4,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(4-3).." };
    CheckArgsArrayInternal[25] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     5,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(5-4).." };
    CheckArgsArrayInternal[26] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     6,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(6-5).." };
    CheckArgsArrayInternal[27] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     7,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(7-6).." };
    CheckArgsArrayInternal[28] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     8,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(8-7).." };
    CheckArgsArrayInternal[29] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     9,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.25,  -1.75,   -0.25,   "dRxIfA(9-8).." };
    CheckArgsArrayInternal[30] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    10,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.40,  -2.00,   -0.25,   "dRxIfA(10-9)." };
    CheckArgsArrayInternal[31] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    11,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -1.70,  -2.40,   -0.25,   "dRxIfA(11-10)" };
    CheckArgsArrayInternal[32] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    12,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -2.40,  -3.20,   -0.25,   "dRxIfA(12-11)" };
    CheckArgsArrayInternal[33] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    13,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -3.20,  -4.70,   -0.25,   "dRxIfA(13-12)" };
    CheckArgsArrayInternal[34] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    14,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -4.70,  -6.30,   -0.25,   "dRxIfA(14-13)" };
    CheckArgsArrayInternal[35] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    15,      7,       0,       0,       0,        2,       0,       0,     0.010,    dFI,      0.4,    -6.30,  -9.50,   -0.25,   "dRxIfA(15-14)" };
    //RX: BaseBand Fine Attenuation
    CheckArgsArrayInternal[36] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       0,       0,     0.010,    cFI,      0.4,    -10.0,    -20.0,   -0.0,  "RFundRxFnA{0)" };
    CheckArgsArrayInternal[37] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       1,       0,     0.010,    dFI,      0.4,     -1.0,    -1.5,    -0.5,  "dRxFnA(1-0).." };
    CheckArgsArrayInternal[38] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       2,       0,     0.010,    dFI,      0.4,     -1.0,    -1.5,    -0.5,  "dRxFnA(2-1).." };
    CheckArgsArrayInternal[39] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       3,       0,     0.010,    dFI,      0.4,     -1.0,    -1.5,    -0.5,  "dRxFnA(3-2).." };
    CheckArgsArrayInternal[40] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       4,       0,     0.010,    dFI,      0.4,     -1.0,    -1.5,    -0.5,  "dRxFnA(4-3).." };
    CheckArgsArrayInternal[41] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,       7,       0,       0,       0,       2,       5,       0,     0.010,    dFI,      0.4,     -1.0,    -1.5,    -0.5,  "dRxFnA(5-4).." };
    //RX: BaseBand Coarse Attenuation
    CheckArgsArrayInternal[42] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       0,       0,       0,     0.010,    cFI,      0.4,    +2.0,    -8.0,    +12.0,  "FundRxCnA(0)." };
    CheckArgsArrayInternal[43] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       1,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(1-0).." };
    CheckArgsArrayInternal[44] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       2,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(2-1).." };
    CheckArgsArrayInternal[45] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       3,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(3-2).." };
    CheckArgsArrayInternal[46] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       0,       0,       0,     0.010,    cFI,      0.4,    +2.0,    -8.0,    +12.0,  "FundRxCnA(0)." };
    CheckArgsArrayInternal[47] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       4,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(4-0).." };
    CheckArgsArrayInternal[48] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,       8,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(8-4).." };
    CheckArgsArrayInternal[49] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,      12,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(12-8)." };
    CheckArgsArrayInternal[50] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,      13,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(13-12)" };
    CheckArgsArrayInternal[51] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,      14,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(14-13)" };
    CheckArgsArrayInternal[52] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,    0,       7,       0,       0,       0,      15,       0,       0,     0.010,    dFI,      0.4,     -6.0,   -8.0,     -4.0,  "dRxCnA(15-14)" };
    //TX: Frequencys 500MHz PS
    CheckArgsArrayInternal[53] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,    -10.0,    -20.0,   -0.0,   "TxRef57......" };
    CheckArgsArrayInternal[54] = (CheckArgs){ 0.002,   58.000e9,     1.0,  1.0,  0,      7,       0,     58.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef58....." };
    CheckArgsArrayInternal[55] = (CheckArgs){ 0.002,   59.000e9,     1.0,  1.0,  0,      7,       0,     59.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef59....." };
    CheckArgsArrayInternal[56] = (CheckArgs){ 0.002,   60.000e9,     1.0,  1.0,  0,      7,       0,     60.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef60....." };
    CheckArgsArrayInternal[57] = (CheckArgs){ 0.002,   61.000e9,     1.0,  1.0,  0,      7,       0,     61.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef61....." };
    CheckArgsArrayInternal[58] = (CheckArgs){ 0.002,   62.000e9,     1.0,  1.0,  0,      7,       0,     62.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef62....." };
    CheckArgsArrayInternal[59] = (CheckArgs){ 0.002,   63.000e9,     1.0,  1.0,  0,      7,       0,     63.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef63....." };
    CheckArgsArrayInternal[60] = (CheckArgs){ 0.002,   64.000e9,     1.0,  1.0,  0,      7,       0,     64.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    +0.00,   -15.0,   +15.0,   "dTxRef64....." };
    //TX: Frequencys 540MHz PS
    CheckArgsArrayInternal[61] = (CheckArgs){ 0.002,   57.240e9,     1.0,  1.0,  0,      7,       0,     57.240e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*rFI*/,      0.4,    -10.0,    -20.0,   -0.0,   "TxRef57.24..." };
    CheckArgsArrayInternal[62] = (CheckArgs){ 0.002,   58.320e9,     1.0,  1.0,  0,      7,       0,     58.320e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef58.32.." };
    CheckArgsArrayInternal[63] = (CheckArgs){ 0.002,   59.400e9,     1.0,  1.0,  0,      7,       0,     59.400e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef59.40.." };
    CheckArgsArrayInternal[64] = (CheckArgs){ 0.002,   60.480e9,     1.0,  1.0,  0,      7,       0,     60.480e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef60.48.." };
    CheckArgsArrayInternal[65] = (CheckArgs){ 0.002,   61.560e9,     1.0,  1.0,  0,      7,       0,     61.560e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef61.56.." };
    CheckArgsArrayInternal[66] = (CheckArgs){ 0.002,   62.640e9,     1.0,  1.0,  0,      7,       0,     62.640e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef62.64.." };
    CheckArgsArrayInternal[67] = (CheckArgs){ 0.002,   63.720e9,     1.0,  1.0,  0,      7,       0,     63.720e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef63.72.." };
    CheckArgsArrayInternal[68] = (CheckArgs){ 0.002,   64.800e9,     1.0,  1.0,  0,      7,       0,     64.800e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFI*/,     0.4,    -0.00,    -15.0,   +15.0,   "dTxRef64.80.." };
    //RX: Frequencys 500MHz Q
    CheckArgsArrayInternal[69] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFQ,      0.4,    -10.0,    -20.0,   -0.0,   "RxRef57.I...." };
    CheckArgsArrayInternal[70] = (CheckArgs){ 0.002,   58.000e9,     1.0,  1.0,  0,      7,       0,     58.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef58.I..." };
    CheckArgsArrayInternal[71] = (CheckArgs){ 0.002,   59.000e9,     1.0,  1.0,  0,      7,       0,     59.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef59.I..." };
    CheckArgsArrayInternal[72] = (CheckArgs){ 0.002,   60.000e9,     1.0,  1.0,  0,      7,       0,     60.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef60.I..." };
    CheckArgsArrayInternal[73] = (CheckArgs){ 0.002,   61.000e9,     1.0,  1.0,  0,      7,       0,     61.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef61.I..." };
    CheckArgsArrayInternal[74] = (CheckArgs){ 0.002,   62.000e9,     1.0,  1.0,  0,      7,       0,     62.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef62.I..." };
    CheckArgsArrayInternal[75] = (CheckArgs){ 0.002,   63.000e9,     1.0,  1.0,  0,      7,       0,     63.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef63.I..." };
    CheckArgsArrayInternal[76] = (CheckArgs){ 0.002,   64.000e9,     1.0,  1.0,  0,      7,       0,     64.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -0.00,   -15.0,   +15.0,   "dRxRef64.I..." };
    //RX: Frequencys 540MHz I
    CheckArgsArrayInternal[77] = (CheckArgs){ 0.002,   57.240e9,     1.0,  1.0,  0,      7,       0,     57.240e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*rFQ*/,      0.4,    -10.0,    -20.0,   -0.0,   "RxRef57.24.Q." };
    CheckArgsArrayInternal[78] = (CheckArgs){ 0.002,   58.320e9,     1.0,  1.0,  0,      7,       0,     58.320e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef58.32.Q" };
    CheckArgsArrayInternal[79] = (CheckArgs){ 0.002,   59.400e9,     1.0,  1.0,  0,      7,       0,     59.400e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef59.40.Q" };
    CheckArgsArrayInternal[80] = (CheckArgs){ 0.002,   60.480e9,     1.0,  1.0,  0,      7,       0,     60.480e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef60.48.Q" };
    CheckArgsArrayInternal[81] = (CheckArgs){ 0.002,   61.560e9,     1.0,  1.0,  0,      7,       0,     61.560e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef61.56.Q" };
    CheckArgsArrayInternal[82] = (CheckArgs){ 0.002,   62.640e9,     1.0,  1.0,  0,      7,       0,     62.640e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef62.64.Q" };
    CheckArgsArrayInternal[83] = (CheckArgs){ 0.002,   63.720e9,     1.0,  1.0,  0,      7,       0,     63.720e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef63.72.Q" };
    CheckArgsArrayInternal[84] = (CheckArgs){ 0.002,   64.800e9,     1.0,  1.0,  0,      7,       0,     64.800e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    Invalid/*drFQ*/,     0.4,    -0.00,    -15.0,   +15.0,   "dRxRef64.80.Q" };
    // TX: Connections
    CheckArgsArrayInternal[85] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  0,      7,      0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,     0.4,    -10.0,    -20.0,    -0.0,  "ConnAwgTx...." };
    CheckArgsArrayInternal[86] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  0,      7,      1,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,    0.4,    -55.0,   -999.0,   -40.0,  "ConnAwgDut..." };
    CheckArgsArrayInternal[87] = (CheckArgs){ 0.002,    57.000e9,     1.0,  1.0,  0,      7,      2,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,    0.4,    -55.0,   -999.0,   -40.0,  "ConnExtTx...." };
    // RX: Connections I
    CheckArgsArrayInternal[88] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,     0.4,    -10.0,    -20.0,   -0.0,   "ConnRxDig.I.." };
    CheckArgsArrayInternal[89] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       1,     0.010,    drFI,    0.4,   -55.00,   -999.0,  -40.0,   "ConnDutDig.I." };
    CheckArgsArrayInternal[90] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       2,     0.010,    drFI,    0.4,   -55.00,   -999.0,  -40.0,   "ConnExtDig.I." };
    // RX: Connections Q
    CheckArgsArrayInternal[91] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFQ,     0.4,    -10.0,    -20.0,   -0.0,   "ConnRxDig.Q.." };
    CheckArgsArrayInternal[92] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       1,     0.010,    drFQ,    0.4,   -55.00,   -999.0,  -40.0,   "ConnDutDig.Q." };
    CheckArgsArrayInternal[93] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       2,     0.010,    drFQ,    0.4,   -55.00,   -999.0,  -40.0,   "ConnExtDig.Q." };
    // TX: IF Filter
    CheckArgsArrayInternal[94] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,    -10.0,    -20.0,   -0.0,   "TxIfQ.1.2G..." };
    CheckArgsArrayInternal[95] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      5,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "TxIfQ.1.1G..." };
    CheckArgsArrayInternal[96] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      4,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "TxIfQ.1.0G..." };
    CheckArgsArrayInternal[97] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      1,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "TxIfQ.0.9G..." };
    CheckArgsArrayInternal[98] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      0,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "TxIfQ.0.8G..." };
    // RX: IF Filter
    CheckArgsArrayInternal[99]  = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,    -10.0,    -20.0,   -0.0,   "RxIfQ.1.2G..." };
    CheckArgsArrayInternal[100] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      5,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxIfQ.1.1G..." };
    CheckArgsArrayInternal[101] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      4,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxIfQ.1.0G..." };
    CheckArgsArrayInternal[102] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      1,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxIfQ.0.9G..." };
    CheckArgsArrayInternal[103] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      0,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxIfQ.0.8G..." };
    // RX: BB High Pass Filter
    CheckArgsArrayInternal[104] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,   -10.0,    -20.0,   -0.0,   "RxBbH.30K...." };
    CheckArgsArrayInternal[105] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       1,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxBbH.300K..." };
    CheckArgsArrayInternal[106] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       2,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,     0.00,    -15.0,   +5.0,   "RxBbH.1.5M..." };
   // RX: BB High Low Filter
    CheckArgsArrayInternal[107] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,  -10.0,    -20.0,   -0.0,   "RxIfQ.1.4G..." };
    CheckArgsArrayInternal[108] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       1,       0,        2,       0,       0,     0.010,    drFI,     0.4,    -5.00,    -15.0,   +5.0,   "RxIfQ.500M..." };
    CheckArgsArrayInternal[109] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       2,       0,        2,       0,       0,     0.010,    drFI,     0.4,    -5.00,    -15.0,   +5.0,   "RxIfQ.300M..." };
    CheckArgsArrayInternal[110] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       3,       0,        2,       0,       0,     0.010,    drFI,     0.4,    -5.00,    -15.0,   +5.0,   "RxIfQ.100M..." };
   // RX: BB Short
    CheckArgsArrayInternal[111] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,   -10.0,    -20.0,   -0.0,   "RxIfQ.Open..." };
    CheckArgsArrayInternal[112] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       1,        2,       0,       0,     0.010,    drFI,     0.4,   -70.00,   -999.0,  -50.0,   "RxIfQ.Short.." };
   // TX: SwgGain I
    CheckArgsArrayInternal[113] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFI,      0.4,   -10.0,    -20.0,   -0.0,   "SwgGnI.0......" };
    CheckArgsArrayInternal[114] = (CheckArgs){ 0.002,   57.000e9,     0.5,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    -6.00,     -7.0,   +5.0,   "SwgGnI.-6....." };
    CheckArgsArrayInternal[115] = (CheckArgs){ 0.002,   57.000e9,     0.5,  0.5,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFI,     0.4,    -6.00,     -7.0,   -5.0,   "SwgGnI.-6....." };
   // TX: SwgGain Q
    CheckArgsArrayInternal[116] = (CheckArgs){ 0.002,   57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    rFQ,      0.4,   -10.0,    -20.0,   -0.0,   "SwgGnQ.0......" };
    CheckArgsArrayInternal[117] = (CheckArgs){ 0.002,   57.000e9,     1.0,  0.5,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -6.00,     -7.0,   +5.0,   "SwgGnQ.-6....." };
    CheckArgsArrayInternal[118] = (CheckArgs){ 0.002,   57.000e9,     0.5,  0.5,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    drFQ,     0.4,    -6.00,     -7.0,   -5.0,   "SwgGnQ.-6....." };
    // TX: IF Attenuation using Power Sensor
    CheckArgsArrayInternal[119] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  0,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    cPS,     0.4,    -10.0,    -20.0,   -0.0,   "TxFund......." };
    CheckArgsArrayInternal[120] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  1,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -0.20,   -1.75,   -0.05,   "dTxIfA(1-0).." };
    CheckArgsArrayInternal[121] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  2,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(2-1).." };
    CheckArgsArrayInternal[122] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  3,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(3-2).." };
    CheckArgsArrayInternal[123] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  4,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(4-3).." };
    CheckArgsArrayInternal[124] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  5,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(5-4).." };
    CheckArgsArrayInternal[125] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  6,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(6-5).." };
    CheckArgsArrayInternal[126] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  7,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(7-6).." };
    CheckArgsArrayInternal[127] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  8,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(8-7).." };
    CheckArgsArrayInternal[128] = (CheckArgs){ 0.005,    57.000e9,     1.0,  1.0,  9,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(9-8).." };
    CheckArgsArrayInternal[129] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 10,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(10-9)." };
    CheckArgsArrayInternal[130] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 11,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(11-10)" };
    CheckArgsArrayInternal[131] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 12,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(12-11)" };
    CheckArgsArrayInternal[132] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 13,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    -1.25,   -1.75,   -0.25,   "dTxIfA(13-12)" };
    CheckArgsArrayInternal[133] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 14,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    +5.00,   -20.0,   +20.0,   "dTxIfA(14-13)" };
    CheckArgsArrayInternal[134] = (CheckArgs){ 0.005,   57.000e9,     1.0,  1.0, 15,      7,       0,     57.000e9,     0,      7,       0,       0,       0,        2,       0,       0,     0.010,    dPS,     0.4,    +5.00,   -20.0,   +20.0,   "dTxIfA(15-14)" };

/*
           double txInVp;      // Vpeak
           double txCarHz;     // Hz 
           double txIGn;       // 0 to 1.0
           double txQGn;       // 0 to 1.0
           int txIfAIdx;       // 0 to 16 (1.25 dB steps)
           int txIfQIdx;       // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
           int txSIdx;         // 0 to 3 (switches controlled by binary bits)
           double rxCarHz;     // Hz
           int rxIfAIdx;       // 0 to 16 (1.25 dB steps) 
           int rxIfQIdx;       // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
           int rxBbHIdx;       // 0 to 3 (200, 300,500,1400 MHz)
           int rxBbLIdx;       // 0 to 2 (30, 300, 1500 KHz)
           int rxBbShort;      // 0= open, 1=grounded
           int rxCsAIdx;        // 0 to 3 ( 12 dB per step )
           int rxFnAIdx;        // 0 to 5 ( 1 dB per step ) 
           int rxSIdx;         // 0 to 3 (switches controlled by binary bits)
           double rxWaitSec;   // seconds
           int testMode;       //  "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid"
           double rxOutVp;
           double rxExpVal;
           double rxExpLo;
           double rxExpHi;
           char[100] txRxIDTitle;
*/

    // Trace Internal Spec
    for( int index = 0; index < VIPER_CONNECT_NUM_TESTS; index++ )
    {
        VIPER_TRACE("index", index);
        VIPER_TRACE("Internal txInVp", CheckArgsArrayInternal[index].txInVp);
        VIPER_TRACE("Internal txCarHz", CheckArgsArrayInternal[index].txCarHz);
        VIPER_TRACE("Internal txIGn", CheckArgsArrayInternal[index].txIGn);
        VIPER_TRACE("Internal txQGn", CheckArgsArrayInternal[index].txQGn);
        VIPER_TRACE("Internal txIfAIdx", CheckArgsArrayInternal[index].txIfAIdx);
        VIPER_TRACE("Internal txIfQIdx", CheckArgsArrayInternal[index].txIfQIdx);
        VIPER_TRACE("Internal txSIdx", CheckArgsArrayInternal[index].txSIdx);
        VIPER_TRACE("Internal rxCarHz", CheckArgsArrayInternal[index].rxCarHz);
        VIPER_TRACE("Internal rxIfAIdx", CheckArgsArrayInternal[index].rxIfAIdx);
        VIPER_TRACE("Internal rxIfQIdx", CheckArgsArrayInternal[index].rxIfQIdx);
        VIPER_TRACE("Internal rxBbHIdx", CheckArgsArrayInternal[index].rxBbHIdx);
        VIPER_TRACE("Internal rxBbLIdx", CheckArgsArrayInternal[index].rxBbLIdx);
        VIPER_TRACE("Internal rxBbShort", CheckArgsArrayInternal[index].rxBbShort);
        VIPER_TRACE("Internal rxCsAIdx", CheckArgsArrayInternal[index].rxCsAIdx);
        VIPER_TRACE("Internal rxFnAIdx", CheckArgsArrayInternal[index].rxFnAIdx);
        VIPER_TRACE("Internal rxSIdx", CheckArgsArrayInternal[index].rxSIdx);
        VIPER_TRACE("Internal rxWaitSec", CheckArgsArrayInternal[index].rxWaitSec);
        VIPER_TRACE("Internal testMode", CheckArgsArrayInternal[index].testMode);
        VIPER_TRACE("Internal rxOutVp", CheckArgsArrayInternal[index].rxOutVp);
        VIPER_TRACE("Internal rxExpVal", CheckArgsArrayInternal[index].rxExpVal);
        VIPER_TRACE("Internal rxExpLo", CheckArgsArrayInternal[index].rxExpLo);
        VIPER_TRACE("Internal rxExpHi", CheckArgsArrayInternal[index].rxExpHi);
        VIPER_TRACE("Internal txRxIDTitle", CheckArgsArrayInternal[index].txRxIDTitle);
    }

    // Output to xml file format
    FILE* fp = fopen( "/tmp/viper_connect.xml","w+");
    if(fp!=NULL)
    {
        fprintf( fp, "<!-- Internal Development Viper Connect Table ( Intended to be copied into Task ViperChkConnections in viper_ck.xml file) -->\n\n");
        fprintf( fp, "<!-- ######################################                    txInVp;       txCarHz;         txIGn;       txQGn;    txIfAIdx; txIfQIdx; txSIdx;  rxCarHz; rxIfAIdx; rxIfQIdx; rxBbHIdx; rxBbLIdx; rxBbShort; rxCsAIdx; rxFnAIdx; rxSIdx; rxSec; testMode;      rxOutVp;      rxExpVal;      rxExpLo;      rxExpHi; txRxIDTitle ## -->\n");

        for( int index = 0; index < VIPER_CONNECT_NUM_TESTS; index++ )
        {
            fprintf( fp, "         <Parameter Name=\"Spec_%d\"> <Type>String</Type> <Value> %+5.3e,    %+5.3e,     %+5.3e,  %+5.3e,  %d,      %d,          %d,   %+5.3e,     %d,      %d,       %d,       %d,       %d,        %d,       %d,       %d,     %+5.3e,    %s,     %+5.3e,   %+5.3e,    %+5.3e,       %+5.3e,  %s.  ,</Value> </Parameter>\n",
                     index+1, 
                     CheckArgsArrayInternal[index].txInVp, 
                     CheckArgsArrayInternal[index].txCarHz, 
                     CheckArgsArrayInternal[index].txIGn, 
                     CheckArgsArrayInternal[index].txQGn,
                      
                     CheckArgsArrayInternal[index].txIfAIdx, 
                     CheckArgsArrayInternal[index].txIfQIdx, 
                     CheckArgsArrayInternal[index].txSIdx, 

                     CheckArgsArrayInternal[index].rxCarHz, 
                     CheckArgsArrayInternal[index].rxIfAIdx, 
                     CheckArgsArrayInternal[index].rxIfQIdx, 
                     CheckArgsArrayInternal[index].rxBbHIdx, 
                     CheckArgsArrayInternal[index].rxBbLIdx, 
                     CheckArgsArrayInternal[index].rxBbShort, 
                     CheckArgsArrayInternal[index].rxCsAIdx, 
                     CheckArgsArrayInternal[index].rxFnAIdx, 
                     CheckArgsArrayInternal[index].rxSIdx, 

                     CheckArgsArrayInternal[index].rxWaitSec, 
                     testModeStrings[ CheckArgsArrayInternal[index].testMode], 
                     CheckArgsArrayInternal[index].rxOutVp, 
                     CheckArgsArrayInternal[index].rxExpVal, 
                     CheckArgsArrayInternal[index].rxExpLo, 
                     CheckArgsArrayInternal[index].rxExpHi, 
                     CheckArgsArrayInternal[index].txRxIDTitle  
                     );
        } // for( int index

        fprintf(fp, "         <Parameter Name=\"Spec_N\"> <Type>Int</Type> <Value>%d</Value> </Parameter>", VIPER_CONNECT_NUM_TESTS);
        fclose( fp);
    }

    Spec_N = 0;
    if(!GetTaskParameter("Spec_N", Spec_N, Spec_N)) cout << "Internal Error: Task Parameter Spec_N not found, defaulting to " << Spec_N << endl;
    VIPER_TRACE("Spec_N", Spec_N);

    // Check the number of External specs matches the Internal number of specs
    if( Spec_N != VIPER_CONNECT_NUM_TESTS) cout << "Warning: Number of Internal and External Specs do not match"  << endl;
 
    // Read the Spec in the xml file
    const char* pStrArray[1000];
    char SpecParamName[2048] = "Init Spec String"; 
    for( int sIdx = 0; sIdx< Spec_N; sIdx++)
    {
        VIPER_TRACE("sIdx", sIdx);
        char paramName[100] = "Spec";
        char paramNamePlusIndex[100] = "";
        sprintf( paramNamePlusIndex, "%s_%i", paramName, sIdx+1);
        const char paramDefault[100] = "Default String";
        const char* pSpecParamName = NULL;
        if( !GetTaskParameter( &paramNamePlusIndex[0], pSpecParamName, &paramDefault[0] ) ) cout << "Internal Error: Task Parameter " << paramNamePlusIndex << " not found, defaulting to " << "" << endl;
        pStrArray[sIdx] = pSpecParamName;

        std::string lineString = pStrArray[sIdx];
        VIPER_TRACE( "lineString", lineString )
        std::vector<std::string> lineVector = split_string( lineString );
        int count = lineVector.size();

        // process spec lines
        if(count > 0 && lineVector[0] != "#")
        {
            if( count == 23)
            { // Valid number of spec parameters on line to process

                sscanf(lineVector[0].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].txInVp);
                sscanf(lineVector[1].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].txCarHz);
                sscanf(lineVector[2].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].txIGn);
                sscanf(lineVector[3].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].txQGn);
                sscanf(lineVector[4].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].txIfAIdx);

                sscanf(lineVector[5].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].txIfQIdx);
                sscanf(lineVector[6].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].txSIdx);
                sscanf(lineVector[7].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxCarHz);
                sscanf(lineVector[8].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].rxIfAIdx);
                sscanf(lineVector[9].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].rxIfQIdx);

                sscanf(lineVector[10].c_str(), "%d", &CheckArgsArrayExternal[sIdx].rxBbHIdx);
                sscanf(lineVector[11].c_str(), "%d", &CheckArgsArrayExternal[sIdx].rxBbLIdx);
                sscanf(lineVector[12].c_str(), "%d", &CheckArgsArrayExternal[sIdx].rxBbShort);
                sscanf(lineVector[13].c_str(), "%d", &CheckArgsArrayExternal[sIdx].rxCsAIdx);
                sscanf(lineVector[14].c_str(), "%d", &CheckArgsArrayExternal[sIdx].rxFnAIdx);

                sscanf(lineVector[15].c_str(), "%d",  &CheckArgsArrayExternal[sIdx].rxSIdx);
                sscanf(lineVector[16].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxWaitSec);
                char testModeStr[1000] = "";
                sscanf(lineVector[17].c_str(), "%s",  testModeStr);
                VIPER_TRACE( "testModeStr", testModeStr )

                // { 0"cFI", 1"cFQ", 2"cPS", 3"rFI", 4"rFQ", 5"rPS", 6"dFI", 7"dFQ", 8"dPS", 9"drFI", 10"drFQ", 11"drPS", 12"lDC", 13"lH2", 14"lH3", 15"lNF", "Invalid" };
                if( !strcmp(testModeStr, "cFI") )
                {
                    CheckArgsArrayExternal[sIdx].testMode = 0;
                }
                else if(  !strcmp(testModeStr, "cFQ"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 1;
                }
                else if(  !strcmp(testModeStr, "cPS"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 2;
                }
                else if(  !strcmp(testModeStr, "rFI"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 3;
                }
                else if(  !strcmp(testModeStr, "rFQ"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 4;
                }
                else if(  !strcmp(testModeStr, "rPS"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 5;
                }
                else if( !strcmp(testModeStr, "dFI"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 6;
                }
                else if(  !strcmp(testModeStr, "dFQ"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 7;
                }
                else if(  !strcmp(testModeStr, "dPS"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 8;
                }
                else if(  !strcmp(testModeStr, "drFI"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 9;
                }
                else if(  !strcmp(testModeStr, "drFQ"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 10;
                }
                else if(  !strcmp(testModeStr, "drPS"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 11;
                }
                else if(  !strcmp(testModeStr, "lDC"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 12;
                }
                else if(  !strcmp(testModeStr, "lH2"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 13;
                }
                else if(  !strcmp(testModeStr, "lH3"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 14;
                }
                else if( !strcmp(testModeStr, "lNF"))
                {
                    CheckArgsArrayExternal[sIdx].testMode = 15;
                }
                else
                {
                    CheckArgsArrayExternal[sIdx].testMode = 16;
                }

                sscanf(lineVector[18].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxOutVp);
                sscanf(lineVector[19].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxExpVal);

                sscanf(lineVector[20].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxExpLo);
                sscanf(lineVector[21].c_str(), "%lf", &CheckArgsArrayExternal[sIdx].rxExpHi);
                sscanf(lineVector[22].c_str(), "%s",  CheckArgsArrayExternal[sIdx].txRxIDTitle);

                VIPER_TRACE("testMode", CheckArgsArrayExternal[sIdx].testMode)

                // Check that the External Xml File Spec matches the Internal Struct Spec
                if( CheckArgsArrayExternal[sIdx].txInVp    != CheckArgsArrayInternal[sIdx].txInVp   )  cout << "Warning: txInVp Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txCarHz   != CheckArgsArrayInternal[sIdx].txCarHz  )  cout << "Warning: txCarHz Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txIGn     != CheckArgsArrayInternal[sIdx].txIGn    )  cout << "Warning: txIGn Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txQGn     != CheckArgsArrayInternal[sIdx].txQGn    )  cout << "Warning: txQGn Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txIfAIdx  != CheckArgsArrayInternal[sIdx].txIfAIdx )  cout << "Warning: txIfAIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txIfQIdx  != CheckArgsArrayInternal[sIdx].txIfQIdx )  cout << "Warning: txIfQIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].txSIdx    != CheckArgsArrayInternal[sIdx].txSIdx   )  cout << "Warning: txSIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxCarHz   != CheckArgsArrayInternal[sIdx].rxCarHz  )  cout << "Warning: rxCarHz Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxIfAIdx  != CheckArgsArrayInternal[sIdx].rxIfAIdx )  cout << "Warning: rxIfAIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxIfQIdx  != CheckArgsArrayInternal[sIdx].rxIfQIdx )  cout << "Warning: rxIfQIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxBbHIdx  != CheckArgsArrayInternal[sIdx].rxBbHIdx )  cout << "Warning: rxBbHIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxBbLIdx  != CheckArgsArrayInternal[sIdx].rxBbLIdx )  cout << "Warning: rxBbLIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxBbShort != CheckArgsArrayInternal[sIdx].rxBbShort)  cout << "Warning: rxBbShort Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxCsAIdx  != CheckArgsArrayInternal[sIdx].rxCsAIdx )  cout << "Warning: rxCsAIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxFnAIdx  != CheckArgsArrayInternal[sIdx].rxFnAIdx )  cout << "Warning: rxFnAIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxSIdx    != CheckArgsArrayInternal[sIdx].rxSIdx   )  cout << "Warning: rxSIdx Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxWaitSec != CheckArgsArrayInternal[sIdx].rxWaitSec)  cout << "Warning: rxWaitSec Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].testMode  != CheckArgsArrayInternal[sIdx].testMode )  cout << "Warning: testMode Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxOutVp   != CheckArgsArrayInternal[sIdx].rxOutVp  )  cout << "Warning: rxOutVp Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxExpVal  != CheckArgsArrayInternal[sIdx].rxExpVal )  cout << "Warning: rxExpVal Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxExpLo   != CheckArgsArrayInternal[sIdx].rxExpLo  )  cout << "Warning: rxExpLo Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxExpHi   != CheckArgsArrayInternal[sIdx].rxExpHi  )  cout << "Warning: rxExpHi Internal and External Specs do not match for index " << sIdx+1 << endl;
                if( CheckArgsArrayExternal[sIdx].rxExpVal  != CheckArgsArrayInternal[sIdx].rxExpVal )  cout << "Warning: rxExpVal Internal and External Specs do not match for index " << sIdx+1 << endl;
            }
            else
            { // Incorrect number of spec parameters 
                VIPER_TRACE("sIdx", sIdx)
                VIPER_TRACE("Incorrect number of parameters per spec in xml file ( expecting 23) was", count)
            }
        } // if( count> 

    } // for( sIdx

    // Trace External Spec
    for( int index = 0; index < Spec_N; index++ )
    {
        VIPER_TRACE("index", index);
        VIPER_TRACE("External txInVp",   CheckArgsArrayExternal[index].txInVp);
        VIPER_TRACE("External txCarHz",  CheckArgsArrayExternal[index].txCarHz);
        VIPER_TRACE("External txIGn",    CheckArgsArrayExternal[index].txIGn);
        VIPER_TRACE("External txQGn",    CheckArgsArrayExternal[index].txQGn);
        VIPER_TRACE("External txIfAIdx", CheckArgsArrayExternal[index].txIfAIdx);
        VIPER_TRACE("External txIfQIdx", CheckArgsArrayExternal[index].txIfQIdx);
        VIPER_TRACE("External txSIdx",   CheckArgsArrayExternal[index].txSIdx);
        VIPER_TRACE("External rxCarHz",  CheckArgsArrayExternal[index].rxCarHz);
        VIPER_TRACE("External rxIfAIdx", CheckArgsArrayExternal[index].rxIfAIdx);
        VIPER_TRACE("External rxIfQIdx", CheckArgsArrayExternal[index].rxIfQIdx);
        VIPER_TRACE("External rxBbHIdx", CheckArgsArrayExternal[index].rxBbHIdx);
        VIPER_TRACE("External rxBbLIdx", CheckArgsArrayExternal[index].rxBbLIdx);
        VIPER_TRACE("External rxBbShort",CheckArgsArrayExternal[index].rxBbShort);
        VIPER_TRACE("External rxCsAIdx", CheckArgsArrayExternal[index].rxCsAIdx);
        VIPER_TRACE("External rxFnAIdx", CheckArgsArrayExternal[index].rxFnAIdx);
        VIPER_TRACE("External rxSIdx",   CheckArgsArrayExternal[index].rxSIdx);
        VIPER_TRACE("External rxWaitSec",CheckArgsArrayExternal[index].rxWaitSec);
        VIPER_TRACE("External testMode", CheckArgsArrayExternal[index].testMode);
        VIPER_TRACE("External rxOutVp",  CheckArgsArrayExternal[index].rxOutVp);
        VIPER_TRACE("External rxExpVal", CheckArgsArrayExternal[index].rxExpVal);
        VIPER_TRACE("External rxExpLo",  CheckArgsArrayExternal[index].rxExpLo);
        VIPER_TRACE("External rxExpHi",  CheckArgsArrayExternal[index].rxExpHi);
        VIPER_TRACE("External txRxIDTitle", CheckArgsArrayExternal[index].txRxIDTitle);
    }

    //Initialize the power sensor
    PowerSensorFound = false;
    if( !SYS.TesterSimulated())
    {
        PowerSensorFound = Initalise_N1914();
        if( PowerSensorFound ) 
        {
            CheckStatus_N1914();
            ClearErrors_N1914();
        }
        else
        {
            cout << "Note: Testing without Power Sensor since it was not found." << endl;
        }
    }

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperChkConnections::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");
    if(!GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout << "Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;

    if(SetupTaskPassed == false) return( DIAGSTATUS_FAIL );
    TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

    // test Title
    strcpy(TestTitle, "ChkPaths ");
    DLOG::DLogTestTitle(TestTitle, StartTestID, EndTestID);

    // Warn if using the internal table vs the table in the xml file
    if( CP_DevelopUsingInternalTable )
    {
        DLOG::DLogTestMessage( 0, "Warning: Using Internal Development Connect Table instead of the table in viper_ck.xml." );
    }

    // loop through pins
    int testIDNumber = 0;
    PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid());
    int numPins = Pins.GetNumPins();
    for( utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter )
    {
        StringS pinNameS    = (*ipinIter).GetPinName();
        utl_PinSRec txRxPinSRec = (*ipinIter);
        int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();
        if(ViperTrace) cout << endl << endl;
        VIPER_TRACE("pinNameS", pinNameS);
        VIPER_TRACE("slot", slot);
        VIPER_TRACE("channel", channel);
        //VIPER_TRACE("txRxPinSRec", txRxPinSRec);
        PinM vipPin = PinM(pinNameS);

        // Skip non-selected slots and channels
        if(SelectedSlot != 0 && SelectedSlot != slot)
        {
            cout << "Skipping Non-selected Slot " << slot << endl;
            continue;
        }
        if(SelectedChannel != 0 && SelectedChannel != channel)
        {
            cout << "Skipping Non-selected Channel " << channel << endl;
            continue;
        }

        // Initialize Viper
        PinML swgIPins =  VIPERDIAG.GetSrcDspPinI();
        PinML swgQPins =  VIPERDIAG.GetSrcDspPinQ();
        PinML digIPin = VIPERDIAG.GetMsrDspPinI();
        PinML digQPin = VIPERDIAG.GetMsrDspPinQ();
        VIPER_TRACE("DSP.Initialize( digIPin+digQPin);", digIPin + digQPin);
        DSP.Initialize(digIPin + digQPin);
        VIPER_TRACE("DSP.Initialize( swgIPins+swgQPins);", swgIPins + swgQPins);
        DSP.Initialize(swgIPins + swgQPins);
        VIPER_TRACE("VIPER.Initialize( );", "");
        VIPER.Initialize();

        VIPER_TRACE("Set Source Carrier Freq", 57.0e9);
        VIPERDIAG.SetCarrierFrequency(vipPin, 57.0e9);

        VIPER_TRACE("VIPERDIAG.SetLOFrequency", 57.0e9);
        VIPERDIAG.SetLOFrequency(vipPin, 57.0e9);

        BoolM srcLocked;
        BoolM msrLocked;
        TIME.Wait(0.1);
        srcLocked = VIPERDIAG.IsSourceLocked(vipPin);
        msrLocked = VIPERDIAG.IsMeasureLocked(vipPin);

        if(!SYS.TesterSimulated())
        {
            if(!srcLocked[SITE_1]) cout << "Source PLL not Locked" << endl;
            else if(ViperTrace) cout << "Source PLL  Locked" << endl;
            if(!msrLocked[SITE_1]) cout << "Measure PLL not Locked" << endl;
            else if(ViperTrace) cout << "Measure PLL  Locked" << endl;
        }

        // Checks
        IsLastValid = false;
        for( int index = 0; index < VIPER_CONNECT_NUM_TESTS; index++ )
        {
            // Skip non-selected Spec index
            if(  ( (CP_SpecIndexFrom != 0) && (index+1 <  CP_SpecIndexFrom) ) ||  ( (CP_SpecIndexTo != 0) && (index+1 > CP_SpecIndexTo) )   )
            {
                cout << "Skipping Non-selected Index " << index + 1 << endl;
                continue;
            }

            // Perform the Check for the current spec index
            VIPER_TRACE("index", index);
            Check(index, txRxPinSRec);  // operates on CheckArgs array to perform the connection checks
        }
    }
    // Trace
    VIPER_TRACE("TaskPassed", TaskPassed);
    VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperChkConnections::TaskCleanup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskCleanup", "Begin");

    VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkConnections::UpdateCharParams(const utl_IPinML& ipins)
{
    VIPER_TRACE("UpdateCharParams", "Begin");

    VIPER_TRACE("UpdateCharParams", "End");

}




//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
bool ViperChkConnections::Check(int index, utl_PinSRec& txRxPinSRec)
{
    VIPER_TRACE("Check", "Begin");

    int testIDNumber = 0;
    int slot    = txRxPinSRec.GetBoardSlot();
    int channel = txRxPinSRec.GetBoardChannel();
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_DBM;

    VIPER_TRACE("index", index);
    double txInVp     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txInVp : CheckArgsArrayExternal[index].txInVp;   // Vpeak
    VIPER_TRACE("txInVp", txInVp);
    double txCarHz     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txCarHz : CheckArgsArrayExternal[index].txCarHz;   // Hz
    VIPER_TRACE("txCarHz", txCarHz);
    double txIGn       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txIGn : CheckArgsArrayExternal[index].txIGn;     // 0 to 1.0
    VIPER_TRACE("txIGn", txIGn);
    double txQGn       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txQGn : CheckArgsArrayExternal[index].txQGn;     // 0 to 1.0
    VIPER_TRACE("txQGn", txQGn);
    int txIfAIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txIfAIdx : CheckArgsArrayExternal[index].txIfAIdx;  // 0 to 16 (1.25 dB steps)
    VIPER_TRACE("txIfAIdx", txIfAIdx);
    int txIfQIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txIfQIdx : CheckArgsArrayExternal[index].txIfQIdx;  // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
    VIPER_TRACE("txIfQIdx", txIfQIdx);
    int txSIdx         = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txSIdx : CheckArgsArrayExternal[index].txSIdx;    // 0 to 3 (switches controlled by binary bits)
    VIPER_TRACE("txSIdx", txSIdx);
    double rxCarHz     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxCarHz : CheckArgsArrayExternal[index].rxCarHz;   // Hz
    VIPER_TRACE("rxCarHz", rxCarHz);
    int rxIfAIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxIfAIdx : CheckArgsArrayExternal[index].rxIfAIdx;  // 0 to 16 (1.25 dB steps)
    VIPER_TRACE("rxIfAIdx", rxIfAIdx);
    int rxIfQIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxIfQIdx : CheckArgsArrayExternal[index].rxIfQIdx;  // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
    VIPER_TRACE("rxIfQIdx", rxIfQIdx);
    int rxBbHIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxBbHIdx : CheckArgsArrayExternal[index].rxBbHIdx;  // 0 to 3 (200, 300,500,1400 MHz)
    VIPER_TRACE("rxBbHIdx", rxBbHIdx);
    int rxBbLIdx       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxBbLIdx : CheckArgsArrayExternal[index].rxBbLIdx;  // 0 to 2 (30, 300, 1500 KHz)
    VIPER_TRACE("rxBbLIdx", rxBbLIdx);
    int rxBbShort      = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxBbShort : CheckArgsArrayExternal[index].rxBbShort; // 0= open, 1=grounded
    VIPER_TRACE("rxBbShort", rxBbShort);
    int rxCsAIdx        = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxCsAIdx : CheckArgsArrayExternal[index].rxCsAIdx;   // 0 to 5 ( 1 dB per step )
    VIPER_TRACE("rxCsAIdx", rxCsAIdx);
    int rxFnAIdx        = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxFnAIdx : CheckArgsArrayExternal[index].rxFnAIdx;   // 0 to 5 ( 1 dB per step )
    VIPER_TRACE("rxFnAIdx", rxFnAIdx);
    int rxSIdx         = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxSIdx : CheckArgsArrayExternal[index].rxSIdx;    // 0 to 3 (switches controlled by binary bits)
    VIPER_TRACE("rxSIdx", rxSIdx);
    double rxWaitSec   = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxWaitSec : CheckArgsArrayExternal[index].rxWaitSec; // seconds
    VIPER_TRACE("rxWaitSec", rxWaitSec);
    int testMode       = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].testMode : CheckArgsArrayExternal[index].testMode; // 0=default
    VIPER_TRACE("testMode", testMode);
    double rxOutVp    = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxOutVp : CheckArgsArrayExternal[index].rxOutVp; //
    VIPER_TRACE("rxOutVp", rxOutVp);
    double rxExpVal     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxExpVal : CheckArgsArrayExternal[index].rxExpVal; //
    VIPER_TRACE("rxExpVal", rxExpVal);
    double rxExpLo     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxExpLo : CheckArgsArrayExternal[index].rxExpLo; //
    VIPER_TRACE("rxExpLo", rxExpLo);
    double rxExpHi     = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].rxExpHi : CheckArgsArrayExternal[index].rxExpHi; //
    VIPER_TRACE("rxExpHi", rxExpHi);
    char *txRxIDTitle  = (CP_DevelopUsingInternalTable) ? CheckArgsArrayInternal[index].txRxIDTitle : CheckArgsArrayExternal[index].txRxIDTitle; // string
    VIPER_TRACE("txRxIDTitle", txRxIDTitle);

    double rxVal = 0.0;        // Vpeak return value
    bool rxStatus = false;

    // Setup
    strncpy(TestComment, TestTitle, VIPER_COMMENT_MAX_LENGHT);
    strncpy(TestIDTitle, txRxIDTitle, VIPER_TITLE_MAX_LENGHT);
    strncat(TestComment, txRxIDTitle, VIPER_TITLE_MAX_LENGHT);
    VIPER_TRACE("TestComment", TestComment);

    char TempComment[VIPER_COMMENT_MAX_LENGHT] = "";


    // Skip specs with an invalid testMode
    if( testMode == Invalid)
    {
        VIPER_TRACE("testMode", testModeStrings[testMode]);
        VIPER_TRACE("return", false);
        return( false);
    }

    // Separate sequences of tests in the dataview with a blank line
    if( testMode==cFI || testMode==cFQ || testMode==cPS || testMode==rFI || testMode==rFQ)
    {
        DLOG::DLogTestMessage( 0, "");
    }

    // Skipp Power Sensor test when the powersensor is not found
    if(CP_PowerSensorTests_Only)
    {
        if(testMode==cPS || testMode==dPS || testMode==rPS || testMode==drPS)
        {
            if( !PowerSensorFound )
            {
                if( !SYS.TesterSimulated())
                {
                    cout << "Skipping Power Sensor Test because No Power Sensor was found for Path Test index " << index << endl << endl;
                    return( false);
                }
            }
        }
    }

    switch( testMode )
    {
    case cFI:
    case cFQ:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Fund_dBm;
            VIPER_TRACE("rxVal", rxVal);        
        }
        break;
    case rFI:
    case rFQ:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Fund_dBm;
            Ref_Fund_dBm = Current_Fund_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        break;
    case cPS:
        if( CP_PowerSensorTests_Only)
        {
        rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
        VIPER_TRACE("TestComment", TestComment);
        rxVal = Current_Power_Sensor_dBm;
        VIPER_TRACE("rxVal", rxVal);            
        }
        else
        {
            return( false);
        }
        break;
    case rPS:
        if( CP_PowerSensorTests_Only)
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Power_Sensor_dBm;
            Ref_Power_Sensor_dBm = Current_Power_Sensor_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        else
        {
            return( false);
        }
        break;
    case dFI:
    case dFQ:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Fund_dBm - Last_Fund_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        break;
    case drFI:
    case drFQ:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {        
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Fund_dBm - Ref_Fund_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        break;
    case dPS:
        if( CP_PowerSensorTests_Only)
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Power_Sensor_dBm - Last_Power_Sensor_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        else
        {
            return( false);
        }
        break;
    case drPS:
        if( CP_PowerSensorTests_Only)
        {
            rxStatus = TxRxViper(index, txRxPinSRec, txInVp,  txCarHz,  txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec, rxOutVp, testMode, rxVal, TestComment);
            VIPER_TRACE("TestComment", TestComment);
            rxVal = Current_Power_Sensor_dBm - Ref_Power_Sensor_dBm;
            VIPER_TRACE("rxVal", rxVal);
        }
        else
        {
            return( false);
        }
        break;
    case lDC:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {    
            rxVal = IsLastValid ? Last_DC_dBm : FloatS(999.9);
            sprintf( TempComment, "Idx[%i]  %s  %s TX: above RX: above", index+1, TestComment, testModeStrings[testMode]);
            strncpy( TestComment, TempComment, VIPER_TITLE_MAX_LENGHT);
        }
        break;
    case lH2:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {         
            rxVal = IsLastValid ? Last_Harm2_dBm : FloatS(999.9);
            sprintf( TempComment, "Idx[%i]  %s  %s TX: above RX: above", index+1, TestComment, testModeStrings[testMode]);
            strncpy( TestComment, TempComment, VIPER_TITLE_MAX_LENGHT);
        }
        break;
    case lH3:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {         
            rxVal = IsLastValid ? Last_Harm3_dBm : FloatS(999.9);
            sprintf( TempComment, "Idx[%i]  %s  %s TX: above RX: above", index+1, TestComment, testModeStrings[testMode]);
            strncpy( TestComment, TempComment, VIPER_TITLE_MAX_LENGHT);
       
        }
        break;
    case lNF:
        if( CP_PowerSensorTests_Only)
        {
            return( false);
        }
        else
        {         
            rxVal = IsLastValid ? Last_Floor_dBm : FloatS(999.9);
            sprintf( TempComment, "Idx[%i]  %s  %s TX: above RX: above", index+1, TestComment, testModeStrings[testMode]);
            strncpy( TestComment, TempComment, VIPER_TITLE_MAX_LENGHT);
        }
        break;
    default:
        rxVal = 0.0;
        break;
    }

    if(SYS.TesterSimulated())
    {
        rxVal = rxExpVal;
        VIPER_TRACE("Sim: rxVal", rxExpVal)
    }

    testIDNumber = GetDlogTestID(0, 0, channel, 0, 0, 0, 0, 0, index+1);
    VIPER_TRACE("testIDNumber", testIDNumber);

    TaskPassed &= DLOG::DLog(testIDNumber, slot, channel, rxVal, rxExpVal, rxExpLo, rxExpHi, displayScaling, baseUnit, TestComment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR


    if( ExpandedDatalog)
    {
        if( IsLastValid)
        {
            printf("                                                                                                                      Current(dBm)            Last(dBm)         Delta(dBm)\n" );
            printf("                                                                                                                       PwrSen %7.3f          %7.3f         %7.3f\n", (double)Current_Power_Sensor_dBm,   (double)Last_Power_Sensor_dBm,             (double)Current_Power_Sensor_dBm - (double)Last_Power_Sensor_dBm  );
            printf("                                                                                                                       Fund   %7.3f          %7.3f         %7.3f\n", (double)Current_Fund_dBm,   (double)Last_Fund_dBm,             (double)Current_Fund_dBm - (double)Last_Fund_dBm  );
            printf("                                                                                                                       Harm2  %7.3f          %7.3f         %7.3f\n", (double)Current_Harm2_dBm,  (double)Last_Harm2_dBm,            (double)Current_Harm2_dBm - (double)Last_Harm2_dBm );
            printf("                                                                                                                       Harm3  %7.3f          %7.3f         %7.3f\n", (double)Current_Harm3_dBm,  (double)Last_Harm3_dBm,            (double)Current_Harm3_dBm - (double)Last_Harm3_dBm );
            printf("                                                                                                                       Floor  %7.3f          %7.3f         %7.3f\n", (double)Current_Floor_dBm,  (double)Last_Floor_dBm,            (double)Current_Floor_dBm - (double)Last_Floor_dBm);
            printf("                                                                                                                       DC     %7.3f          %7.3f         %7.3f\n", (double)Current_DC_dBm,     (double)Last_DC_dBm,               (double)Current_DC_dBm - (double)Last_DC_dBm  );
            printf("                                                                                                                       Vpk    %7.3f          %7.3f         %7.3f\n", (double)Current_Peak_V,     (double)Last_Peak_V,               (double)Current_Peak_V - (double)Last_Peak_V  );
        }
        else
        {
            printf("                                                                                                                      Current(dBm)\n" );
            printf("                                                                                                                       PwrSen %7.3f\n", (double)Current_Power_Sensor_dBm );
            printf("                                                                                                                       Fund   %7.3f\n", (double)Current_Fund_dBm );
            printf("                                                                                                                       Harm2  %7.3f\n", (double)Current_Harm2_dBm );
            printf("                                                                                                                       Harm3  %7.3f\n", (double)Current_Harm3_dBm );
            printf("                                                                                                                       Floor  %7.3f\n", (double)Current_Floor_dBm );
            printf("                                                                                                                       DC     %7.3f\n", (double)Current_DC_dBm );
            printf("                                                                                                                       Vpk    %7.3f\n", (double)Current_Peak_V );
        }
    }
    // remember last values
    Last_DC_dBm    = Current_DC_dBm;
    Last_Fund_dBm  = Current_Fund_dBm;
    Last_Harm2_dBm = Current_Harm2_dBm;
    Last_Harm3_dBm = Current_Harm3_dBm;
    Last_Floor_dBm = Current_Floor_dBm;
    Last_Power_Sensor_dBm = Current_Power_Sensor_dBm;
    Last_Peak_V = Current_Peak_V;
    IsLastValid = true;

    VIPER_TRACE("Check", "End");
    return(true);

} // ViperChkConnections::Check
