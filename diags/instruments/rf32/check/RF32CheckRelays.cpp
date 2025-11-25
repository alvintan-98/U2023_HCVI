// Copyright (C) COHU 2025
// All Rights Reserved


#include "RF32CheckRelays.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

void RF32CheckRelays::InitParams() // Used to initialize Task data
{
    soakTime = 0.05;
    numLoops = 1;
    AddCharParameter("SoakTime", "How long to keep a relay active before the next test", soakTime);
    AddCharParameter("NumLoops", "Number of Loops", numLoops);
}

void RF32CheckRelays::TaskSetup() // Hardware setup
{
}


void RF32CheckRelays::DCVTaskExecute() // Used to execute a Task
{
    StringS rfTitle = "RF32CheckRelays";
    pDatalogger->DLogTestTitle("RF32CheckRelays");
    pDatalogger->useRegistry(localRegistry);

    IntS stepSize = 2;
    IntS maxPorts = 8;
    if (RFDIAG.GetNumBricks() == 2)
        stepSize = 1;

    for (int loopIndex = 0; loopIndex < numLoops; ++loopIndex)
    {
        if (numLoops > 1)
            std::cout << "LoopNumber: " << loopIndex  << std::endl;

        for (IntS portNum = 1; portNum <= 8; portNum += stepSize)
        {
            PinM testPin = GetGabPin(portNum);
            PinML srcPins(testPin);
            PinML msrPins(testPin);

            if (IsDIGHB)
                CheckDigHBRelays(srcPins, msrPins, soakTime);

            CheckMSBRelays(srcPins, msrPins, soakTime);
        }
    }
}

void RF32CheckRelays::UpdateCharParams()
{
    if (!GetCharParameter("SoakTime", soakTime))
        std::cout << "Error. Cannot read SoakTime Char Parameter" << std::endl;
    else
        if (soakTime < 0)
            std::cout << "Error. Invalid Soak Time Char Parameter. Minimum  = 0.0" << std::endl;

    if (!GetCharParameter("NumLoops", numLoops))
        std::cout << "Error. Cannot read number of loops Char Parameter" << std::endl;
    else
        if (numLoops < 1)
            std::cout << "Error. Invalid NumberLoops Char Parameter. Minimum  = 1" << std::endl;
}


void RF32CheckRelays::TaskCleanup(bool /*is_reset*/)
{
}


void RF32CheckRelays::CheckDigHBRelays(PinML srcPins, PinML msrPins, FloatS soakTime)
{
    FloatM1D msrPower(4, 0.0);
    FloatS  msrLevel(0.0);

    for (int pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex)
    {
        RF.Initialize();
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RF.DefineSetup("RelaySetup", srcPins[pinIndex], RF_SOURCE_CW);
        RF.DefineSetup("RelaySetup", msrPins, RF_MEASURE);
        RF.ResolveSetup("RelaySetup");
        RF.SelectSetup("RelaySetup");

        for (int pathIndex = 0; pathIndex <   4; ++pathIndex)
        {
            RF.SetSource(srcPins[pinIndex], paths[pathIndex].levelS, paths[pathIndex].freqS);
            RF.SetMeasureUser(msrPins, RF_INCIDENT, msrLevel, paths[pathIndex].freqS, paths[pathIndex].loOffset, paths[pathIndex].filterType, paths[pathIndex].diplexerFreq, paths[pathIndex].ifFilterFreq);
            RF.SetDigitizer(msrPins, paths[pathIndex].sampleRate, UTL_VOID, paths[pathIndex].samples, paths[pathIndex].dspFilter, paths[pathIndex].digFilterFreq, RF_HIGH_PRECISION, paths[pathIndex].avgs, RF_AVERAGE_UTP, 1, false, false, false);
            RF.Prepare();
            TIME.Wait(soakTime);
            RF.StartMeasure(msrPins);
            RF.Wait(msrPins);
            CheckOverRange(msrPins);
            RF.ReadPower(msrPins, msrPower, msrPower);
            FloatM refVal = msrPower[pinIndex];
            StringS dLogComment = "DigHB Relay Isolation Check Reference. Path " + pathNames[pathIndex] + ".";
            IntS dlogTestID = 10 * pathIndex;
            pDatalogger->DLog(dlogTestID, srcPins[pinIndex], refVal[SITE_1], 5, 0, 10, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3, STDF_RATIO_LINEAR);

            for (int swIndex = 0; swIndex < 5; ++swIndex)
            {
                if (OpenPaths[pathIndex][swIndex] == 0)
                    continue;
                RF.SetSource(srcPins[pinIndex], -100, paths[pathIndex].freqS);  //no Hot Switching the relays
                FlipSwitch(msrPins, OpenPaths[pathIndex][swIndex], OpenWrEnables[pathIndex][swIndex], true, pinIndex);
                RF.SetSource(srcPins[pinIndex], paths[pathIndex].levelS, paths[pathIndex].freqS);
                RF.StartMeasure(msrPins);
                RF.Wait(msrPins);
                CheckOverRange(msrPins);
                RF.ReadPower(msrPins, msrPower, msrPower);
                FloatM isolationVal = msrPower[pinIndex];
                RF.SetSource(srcPins[pinIndex], -100, paths[pathIndex].freqS);  //no Hot Switching the relays
                FlipSwitch(msrPins, OpenPaths[pathIndex][swIndex], OpenWrEnables[pathIndex][swIndex], false, pinIndex);    //Put them back

                StringS dLogComment = "DigHB Relay Isolation Check. Path: " + pathNames[pathIndex] + ". Relay: " + OpenNames[pathIndex][swIndex] + ". Ref Des: " + refDes[pinIndex][pathIndex][swIndex];
                dlogTestID =  1000 * swIndex + 10 * pathIndex;
                pDatalogger->DLog(dlogTestID, srcPins[pinIndex], msrPower[SITE_1][pinIndex] - refVal[SITE_1], -40, -100,  -20, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3, STDF_RATIO_LINEAR);

            } //for sw
            pDatalogger->DLogTestMessage(1, "");
        } //for DigHB path
    } //for pin
} //void CheckRelays(PinML srcPins, PinML msrPins)


void RF32CheckRelays::CheckMSBRelays(PinML srcPins, PinML msrPins, FloatS soakTime)
{
    FloatM1D msrPower(4, 0.0);
    FloatS  msrLevel(0.0);
    FloatM  refVal(0.0);
    unsigned int sw0Reg = 0x030;
    unsigned int sw4Reg = 0x034;
    unsigned int brickNum = 1;

    for (int pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex)
    {
        RF.Initialize();
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RF.DefineSetup("RelaySetup", srcPins[pinIndex], RF_SOURCE_CW);
        RF.DefineSetup("RelaySetup", msrPins, RF_MEASURE);
        RF.ResolveSetup("RelaySetup");
        RF.SelectSetup("RelaySetup");

        utl_IPinML i_pin =UTL_GetInternalPinML( srcPins );
        RF_PORT portInst = (RF_PORT)((*i_pin.Begin()).GetBoardChannel());
        RF_BRICK brickNum = (UTL::RF_BRICK)(((portInst - UTL::RF_PORT_1) % 2) + UTL::RF_BRICK_1);

        int refPathIndex = 1;   //Lock the RF and Dig paths. 150MHz BP filter
        for (int pathIndex = 0; pathIndex < 2; ++pathIndex)
        {
            RF.SetSource(srcPins[pinIndex], paths[refPathIndex].levelS, paths[refPathIndex].freqS);
            RF.SetMeasureUser(msrPins, RF_INCIDENT, msrLevel, paths[refPathIndex].freqS, paths[refPathIndex].loOffset, paths[refPathIndex].filterType, paths[refPathIndex].diplexerFreq, paths[refPathIndex].ifFilterFreq);
            RF.SetDigitizer(msrPins, paths[refPathIndex].sampleRate, UTL_VOID, paths[refPathIndex].samples, paths[refPathIndex].dspFilter, paths[refPathIndex].digFilterFreq, RF_HIGH_PRECISION, paths[refPathIndex].avgs, RF_AVERAGE_UTP, 1, false, false, false);
            RF.Prepare();
            UnsignedS swReg0Default = RFDIAG.ReadRegister(brickNum, sw0Reg);
            UnsignedS swReg4Default = RFDIAG.ReadRegister(brickNum, sw4Reg);
            TIME.Wait(soakTime);
            RF.StartMeasure(msrPins);
            RF.Wait(msrPins);
            CheckOverRange(msrPins);
            RF.ReadPower(msrPins, msrPower, msrPower);
            FloatM refVal = msrPower[pinIndex];
            StringS dLogComment = "MSB Relay Isolation Check. Reference Path " + pathNames[pathIndex] + ".";
            IntS dlogTestID =  11 * pathIndex;
            pDatalogger->DLog(dlogTestID, srcPins[pinIndex], refVal[SITE_1], 5, 0, 11, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3, STDF_RATIO_LINEAR);
            for (int swIndex = 1; swIndex < 4; ++swIndex)  //swIndex 0 is ref path. Skip it
            {
                RF.SetSource(srcPins[pinIndex], -100, paths[refPathIndex].freqS);  //no Hot Switching the relays
                SetMSBSwitchRegs(brickNum, swMSBReg0[pinIndex][pathIndex][swIndex], swMSBReg4[pinIndex][pathIndex][swIndex]);
                RF.SetSource(srcPins[pinIndex], paths[refPathIndex].levelS, paths[refPathIndex].freqS);
                RF.StartMeasure(srcPins);
                RF.Wait(srcPins);
                CheckOverRange(srcPins);
                RF.ReadPower(srcPins, msrPower, msrPower);
                RF.SetSource(srcPins[pinIndex], -100, paths[refPathIndex].freqS);  //No Hot Switching the relays
                SetMSBSwitchRegs(brickNum, swReg0Default + swReg0Wes, swReg4Default + swReg4Wes);  //Put them path back
                StringS dLogComment = "MSB Relay Isolation Check. Switch: " + swNamesMSB[pathIndex][swIndex] +  ". Ref Des: " + swRefDesMSB[pinIndex][pathIndex][swIndex];
                dlogTestID = 1100 * swIndex + 11 * pathIndex;
                pDatalogger->DLog(dlogTestID, srcPins[pinIndex], msrPower[SITE_1][pinIndex] - refVal[SITE_1], -40, -100,  -20, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dLogComment, 3, STDF_RATIO_LINEAR);
            } //for swIndex

            pDatalogger->DLogTestMessage(1, "");
        } //for MSB path
    } //for pin
} //void CheckMSBRelays(PinML srcPins, PinML msrPins


void RF32CheckRelays::FlipSwitch(PinML msrPin, unsigned int switches, unsigned int wes, bool open, int index)
{
    unsigned short regAddress = 0x0304;
    unsigned int regReadVal = 0;
    bool dumpReg = false;
    PinML digPins = RFDIAG.GetDIGPins(msrPin);

    regReadVal = DSPDIAG.Read(digPins[index], regAddress);
    if (dumpReg)
        std::cout << "Dig SW Reg Before: " << ToBinary(regReadVal) << std::endl;
    if (open)
        switches = regReadVal - switches +  wes;
    else
        switches = regReadVal + switches +  wes;

    DSPDIAG.Write(digPins[index], regAddress, switches);

    if (dumpReg)
        std::cout << "Dig SW Reg After: " << ToBinary(DSPDIAG.Read(digPins[index], regAddress)) << std::endl;

}


void RF32CheckRelays::CheckOverRange(PinML msrPorts)
{
    BoolM1D overrangeM1D;
    RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
    if (overrangeM1D.AnyEqual(true))
    {
        for (int i = 0; i < overrangeM1D.GetSize(); ++i)
        {
            if (overrangeM1D[i] == true)
                std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, Pin : " << msrPorts[i] << std::endl;
        }
    } //if OverRange
}


void RF32CheckRelays::DumpMSBSWRegs()
{
    //MSB FPGA
    int BrickNum = 1;
    UnsignedS regVal;
    regVal = RFDIAG.ReadRegister(BrickNum, 0x030);
    std::cout << "Reg30: " << ToBinary(regVal) << std::endl;
    regVal = RFDIAG.ReadRegister(BrickNum, 0x031);
    std::cout << "Reg31: " << ToBinary(regVal) << std::endl;
    regVal = RFDIAG.ReadRegister(BrickNum, 0x032);
    std::cout << "Reg32: " << ToBinary(regVal) << std::endl;
    regVal = RFDIAG.ReadRegister(BrickNum, 0x033);
    std::cout << "Reg33: " << ToBinary(regVal) << std::endl;
    regVal = RFDIAG.ReadRegister(BrickNum, 0x034);
    std::cout << "Reg33: " << ToBinary(regVal) << std::endl;
}

void RF32CheckRelays::SetMSBSwitchRegs(int brickNum, UnsignedS swReg1, UnsignedS swReg4)
{ 
    bool debug = false;
    int BrickNum = 1;
    UnsignedS regVal;

    if (debug)
        std::cout << "Writing Reg30: " << ToBinary(swReg1) << std::endl;
    regVal = RFDIAG.ReadRegister(brickNum, 0x030);
    if (debug)
        std::cout << "Before Reg30: " << ToBinary(regVal) << std::endl;
    RFDIAG.WriteRegister(brickNum, 0x030, swReg1);
    regVal = RFDIAG.ReadRegister(brickNum, 0x030);
    if (debug)
        std::cout << "After Reg30: " << ToBinary(regVal) << std::endl;

    if (debug)
        std::cout << "Writing Reg34: " << ToBinary(swReg4) << std::endl;

    regVal = RFDIAG.ReadRegister(brickNum, 0x034);
    if (debug)
        std::cout << "Before Reg34: " << ToBinary(regVal) << std::endl;
    RFDIAG.WriteRegister(brickNum, 0x034, swReg4);
    regVal = RFDIAG.ReadRegister(brickNum, 0x034);
    if (debug)
        std::cout << "After Reg34: " << ToBinary(regVal) << std::endl;

}


std::string RF32CheckRelays::ToBinary(unsigned int regVal)
{
    std::string binary;
    while (regVal != 0)
    {
        binary = (regVal % 2 == 0 ? "0" : "1") + binary;
        regVal /= 2;
    }
    return (binary);
}


UDSTASK_CLASS(RF32CheckRelays)
