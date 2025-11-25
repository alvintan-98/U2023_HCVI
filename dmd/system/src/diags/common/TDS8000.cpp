//=============================================================================
//
// Classes
//	TDS8000
//
// Description
//	This class is to provide APIs to control Tek TDS800 series scopes
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu May 2008
//=============================================================================

//=============================== Include files===============================
#include <iostream>
#include <sstream>

#include "Scope.h"
#include "TDS8000.h"
#include "CErrorException.h"

using namespace CSC::Diag::TDS8000;
using namespace CSC::Diag::Scope;

//
// TDS8000 - constructor
//
TDS8000::TDS8000():
    Scope(),
    scopeId("Scope"),
    scopeAddress(10)
{
    // Initialize the scope
    initScope();

    // reset the scope to its factory default settings
    reset();
}

//
// TDS8000 - virtual destructor
//

TDS8000::~TDS8000(){}


void TDS8000::readMeInfo()
{
    std::cout << "Credence DMD driver for TDS8200, TDS8000, CSA8000," << std::endl
              << " CSA8200, and DSA8200 Tektronix scopes." << std::endl;
}

//
// reset - reset the scope to its factory default settings
//
void TDS8000::reset()
{
    gpibWrite("FACT"); // Recall factory setup
    waitTimeout (3.00);

    // Turn off HEADER so that the queries only return the values
    gpibWrite("HEADER OFF");

    // Use Ascii format for waveform data
    gpibWrite("DATA:ENCDG ASCII");
}


void TDS8000::id(std::string &id)
{
    id = scopeId;
}

//
// setExternalAttenuation - set the external attenuation of the specified
//                          channel to the specified value.
void TDS8000::setExternalAttenuation(int chan, double attenuation)
{
    std::ostringstream msg;
    msg << "CH" << chan << ":EXTATTEN:MODE LINEAR";
    writeScope(msg.str());

    msg.str("");
    msg << "CH" << chan << ":EXTATTEN:VALUE " << attenuation;
    writeScope(msg.str());
}

//
// setExternalAttenuation - set the vertical position of the specified
//                          channel to the specified value.
void TDS8000::setVerticalPosition(int chan, double position)
{
    std::ostringstream msg;
    msg << "CH" << chan << ":POSITION " << position;
    writeScope(msg.str());
}

//
// setVerticalOffset - set the vertical offset of the specified channel
//                     to the specified offset.
void TDS8000::setVerticalOffset(int chan, double offset)
{
    std::ostringstream msg;
    msg << "SELECT:CH" << chan << " ON";
    writeScope(msg.str());

    msg.str("");
    msg << "CH" << chan << ":OFFSET " << offset;
    writeScope(msg.str());
}

//
// setVerticalScale - set the vertical  of the specified channel
//
void TDS8000::setVerticalScale(int chan, double scale)
{
    std::ostringstream msg;
    msg << "SELECT:CH" << chan << " ON";
    writeScope(msg.str());

    msg.str("");
    msg << "CH" << chan << ":SCALE " << scale;
    writeScope(msg.str());
}

//
// setHorizontalScale - set the horizontal scale to the specified value
//
void TDS8000::setHorizontalScale(double scale)
{
    std::ostringstream msg;
    msg << "HORIZONTAL:MAIN:SCALE " << scale;
    writeScope(msg.str());
}

//
// setHorizontalPosition - set the horizontal position to the specified value
//
void TDS8000::setHorizontalPosition(double position)
{
    std::ostringstream msg;
    msg << "HORIZONTAL:MAIN:POSITION " << position;
    writeScope(msg.str());
}

//
// setHorizontalReferncePosition - set the horizontal reference position to
//                                 the specified value
//
void TDS8000::setHorizontalReferencePosition(double refPosition)
{
    std::ostringstream msg;
    msg << "HORIZONTAL:MAIN:REFPOINT " << refPosition;
    writeScope(msg.str());
}

//
// setHorizontalRecordLength - set the record length to the specified value
//
void TDS8000::setHorizontalRecordLength(int recordLength)
{
    std::stringstream msg;
    msg << "HORIZONTAL:MAIN:RECORDLENGTH " << recordLength;
    writeScope(msg.str());
}

//
// setAcquireMode - set the acquire mode to the specified mode
//
void TDS8000::setAcquireMode(std::string mode)
{
    std::stringstream msg;
    msg << "ACQUIRE:MODE " << mode;
    writeScope(msg.str());
}

//
// setNumAverage - set the number of avg to the specified value
//
void TDS8000::setNumAverages(int avgs)
{
    std::ostringstream msg;
    msg << "ACQUIRE:NUMAVG " << avgs;
    writeScope(msg.str());
}

//
// setTriggerSlope - set the trigger slope to the specified slop
//
void TDS8000::setTriggerSlope(std::string trgSlope)
{
    std::stringstream msg;
    msg << "TRIGGER:SLOPE " << trgSlope;
    writeScope(msg.str());
}

//
// setTriggerSource - set the trigger source to the specified source
//
void TDS8000::setTriggerSource(std::string trgSource)
{
    std::stringstream msg;
    msg << "TRIGGER:SOURCE " << trgSource;
    writeScope(msg.str());
}

//
// setTriggerMode - set the trigger mode to the specified mode
//
void TDS8000::setTriggerMode(std::string trgMode)
{
    std::ostringstream msg;
    msg << "TRIGGER:MODE " << trgMode;
    writeScope(msg.str());
}

//
// setTriggerLevel - set the trigger level to the specified level
//
void TDS8000::setTriggerLevel(double trgLevel)
{
    std::ostringstream msg;
    msg << "TRIGGER:LEVEL " << trgLevel;
    writeScope(msg.str());
}

//
// getTriggerLevel - return the current tigger level
//
double TDS8000::getTriggerLevel()
{
    gpibWrite("TRIG:LEV?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double trgLevel = 0;
    buf >> trgLevel;

    return trgLevel;

// ****** Temporarily use getTekScopeRespone instead of readAndConfirm ******

//     String result = readAndConfirm("TRIG:LEV?",40);
//     return(Double.parseDouble(result));
}

//
// setTriggerHoldoff - set the trigger hold off to the specified value
//
void TDS8000::setTriggerHoldoff(double trgHoldoff)
{
    std::ostringstream msg;
    msg << "TRIGGER:HOLDOFF " << trgHoldoff;
    writeScope(msg.str());
}

//
// setupMeasurement - set up the measurement with the specified index, type,
//                    and channel using mid ref relative mode.
void TDS8000::setupMeasurement(int index, std::string type, int channel)
{
    std::ostringstream measStream;
    measStream << "MEASUREMENT:MEAS" << index;
    std::string srcStr = ":SOURCE1";

    std::ostringstream msg;
    msg << measStream.str() << ":TYPE " << type;
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << srcStr << ":WFM CH" << channel;
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << srcStr << ":EDGE:DIRECTION FORWARD";
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << srcStr << ":EDGE:SLOPE RISE";
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << ":GATING:STATE OFF";
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << srcStr << ":HILOW:METHOD AUTO";
    gpibWrite(msg.str());

    msg.str("");
    msg << measStream.str() << ":REFLEVEL1:METHOD RELATIVE";
    gpibWrite(msg.str());

    msg.str("");
//     gpibWrite(measStr.toString() + ":REFLEVEL1:METHOD ABSOLUTE");
    msg << measStream.str() << ":REFLEVEL1:RELATIVE:MID 50";
    gpibWrite(msg.str());

    msg.str("");
//     gpibWrite(measStr.toString() + ":REFLEVEL1:ABSOLUTE:MID 250.0e-3");
    msg << measStream.str() << ":STATE ON";
    gpibWrite(msg.str());

    gpibWrite("MEASUREMENT:ANNOTATIONS:STATE ON");
}

//
// getMeasuremen - return the measurement value at the queried index
//
double TDS8000::getMeasurement(int index)
{
    std::ostringstream msg;
    msg << "MEASUREMENT:MEAS" <<index << ":VALue?";


    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double value = 0;
    buf >> value;

    return value;

    // ****** usegetTekScopeResponse instead of readAndConfirm ******
//     String result = readAndConfirm(measStr.toString(),40);
}

//
// getExternalAttenuation - return the external attenuation value of
//                          the queried channel.
double TDS8000::getExternalAttenuation(int chan)
{
    std::ostringstream msg;
    msg << "CH" << chan << ":EXTATTEN:VALUE?";
    gpibWrite(msg.str());

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double attenuation = 0;
    buf >> attenuation;

    return attenuation;
}

//
// getVerticalPosition - return the vertical position value of
//                          the queried channel.
double TDS8000::getVerticalPosition(int chan)
{
    std::stringstream msg;
    msg << "CH" << chan << ":POSITION?";
    gpibWrite(msg.str());

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double position = 0;
    buf >> position;

    return position;
}

//
// getVerticalOffset - return the vertical offset of the queired channel.
//
double TDS8000::getVerticalOffset(int chan)
{
    std::stringstream msg;
    msg << "CH" << chan << ":OFFSET?";
    gpibWrite(msg.str());

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double offset = 0;
    buf >> offset;

    return offset;
}

//
// getVerticalScale - return the vertical scale of the queired channel.
//
double TDS8000::getVerticalScale(int chan)
{
    std::stringstream msg;
    msg <<"CH" << chan << ":SCALE?";
    gpibWrite(msg.str());

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double scale = 0;
    buf >> scale;

    return scale;
}

//
// getHorizontalScale - return the horizontal scale of the main.
//
double TDS8000::getHorizontalScale()
{
    gpibWrite("HORIZONTAL:MAIN:SCALE?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double scale = 0;
    buf >> scale;

    return scale;
}

//
// getHorizontalPosition - return the horizontal position of the main.
//
double TDS8000::getHorizontalPosition()
{
    gpibWrite("HORIZONTAL:MAIN:POSITION?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double position = 0;
    buf >> position;

    return position;
}

//
// getHorizontalReferencePosition - return the horizontal ref position of the main.
//
double TDS8000::getHorizontalReferencePosition()
{
    gpibWrite("HORIZONTAL:MAIN:REFPOINT?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double refPosition = 0;
    buf >> refPosition;

    return refPosition;
}

//
// getHorizontalRecordLength - return the current record length
//
int TDS8000::getHorizontalRecordLength()
{
    gpibWrite("HORIZONTAL:MAIN:RECORDLENGTH?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    int length = 0;
    buf >> length;

    return length;
}

//
// getNumAverages - return the the current averge number
//
int TDS8000::getNumAverages()
{
    gpibWrite("ACQUIRE:NUMAVG?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    int avg = 0;
    buf >> avg;

    return avg;
}

//
// getCrossing - return the positive cross position of the queired channel
//               searching in the specified direction.
//
double TDS8000::getPosCrossing(int chan, std::string dir)
{
    return (getCrossing(chan, "PCROSS", dir));
}

//
// getCrossing - return the negative cross position of the queired channel
//               searching in the specified direction.
//
double TDS8000::getNegCrossing(int chan, std::string dir)
{
    return (getCrossing(chan, "NCROSS", dir));
}

//
// getCrossing - return the pos/neg cross position of the queired channel
//               searching in the specified direction.
//
double TDS8000::getCrossing(int chan, std::string cross, std::string dir)
{
    if ((dir == "FORWARD") || (dir == "BACKWARD")){
        writeScope("MEASUREMENT:MEAS1:SETDEFAULT");
        writeScope("MEASUREMENT:MEAS1:STATE ON");

        std::ostringstream msg;
        msg << "MEASUREMENT:MEAS1:SOURCE1:WFM CH" << chan << ", MAIN";
        writeScope(msg.str());

        msg.str("");
        msg << "MEASUREMENT:MEAS1:SOURCE1:EDGE:DIR " << dir;
        writeScope(msg.str());

        writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:METHOD AUTO");
        writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:HIGH:ENABLE ON");
        writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:LOW:ENABLE ON");

        msg.str("");
        msg << "MEASUREMENT:MEAS1:TYPE " << cross;
        writeScope(msg.str());

        gpibWrite("MEASUREMENT:MEAS1:VALUE?");

        std::string response;
        gpibRead(response, STRING_LEN);
        std::istringstream buf(response);
        double cross = 0;
        buf >> cross;
        return cross;
    } else{
        std::cout << "Invalid argument passed to 'getPosCrossing'" << std::endl;
        return 0.0;
    }
}

//
// getHighLevel - return the high level of the queried channel
//
double TDS8000::getHighLevel(int chan)
{
    return (getLevel(chan, "HIGH"));
}

//
// getLowLevel - return the low level of the queried channel
//
double TDS8000::getLowLevel(int chan)
{
    return (getLevel(chan, "LOW"));
}

//
// getMaxLevel - return the max level of the queried channel
//
double TDS8000::getMaxLevel(int chan)
{
    return (getLevel(chan, "MAX"));
}

//
// getMinLevel - return the min level of the queried channel
//
double TDS8000::getMinLevel(int chan)
{
    return (getLevel(chan, "MIN"));
}

//
// getLevel - return the high, low, max, or min of the qeried channel
//
double TDS8000::getLevel(int chan, std::string levelType)
{
    writeScope("MEASUREMENT:MEAS1:SETDEFAULT");
    writeScope("MEASUREMENT:MEAS1:STATE ON");

    std::ostringstream msg;
    msg << "MEASUREMENT:MEAS1:SOURCE1:WFM CH" << chan << ",MAIN";
    writeScope(msg.str());

    msg.str("");
    msg << "MEASUREMENT:MEAS1:TYPE " << levelType;
    writeScope(msg.str());
    gpibWrite("MEASUREMENT:MEAS1:VALUE?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double level = 0;
    buf >> level;
    return level;
}

//
// getRiseTime - return the rise time of the queried
//                   channel at the specified references.
//
double TDS8000::getRiseTime(int chan, double hiRef, double loRef)
{
    return (getRiseFallTime(chan, hiRef, loRef, "RISE"));
}

//
// getFallTime - return the fall time of the queried
//                   channel at the specified references.
//
double TDS8000::getFallTime(int chan, double hiRef, double loRef)
{
    return (getRiseFallTime(chan, hiRef, loRef, "FALL"));
}

//
// getRiseFallTime - return the requested rise or fall time of the queried
//                   channel at the specified references.
//
double TDS8000::getRiseFallTime(int chan, double hiRef,
                                double loRef, std::string riseFall)
{
    writeScope("MEASUREMENT:MEAS1:SETDEFAULT");
    writeScope("MEASUREMENT:MEAS1:STATE ON");

    std::ostringstream msg;
    msg << "MEASUREMENT:MEAS1:SOURCE1:WFM CH" << chan << ",MAIN";
    writeScope(msg.str());

    writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:HIGH:ENABLE OFF");
    writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:LOW:ENABLE OFF");

    msg.str("");
    msg << "MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:HIGH:VAL " << hiRef;
    writeScope(msg.str());

    msg.str("");
    msg << "MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:LOW:VAL " << loRef;
    writeScope(msg.str());

    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:HIGH 80");
    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:MID 50");
    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:LOW 20");

    msg.str("");
    msg << "MEASUREMENT:MEAS1:TYPE " << riseFall;
    writeScope(msg.str());

    gpibWrite("MEASUREMENT:MEAS1:VALUE?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double riseFallTime = 0;
    buf >> riseFallTime;
    return riseFallTime;
}

//
// getPositivePulseWidth - return the negative pulse width of the
//                         queried channel at the specified references
//
double TDS8000::getPositivePulseWidth(int chan, double hiRef, double loRef)
{
    return (getPulseWidth(chan, hiRef, loRef, true));
}

//
// getNegativePulseWidth - return the negative pulse width of the
//                         queried channel at the specified references
//
double TDS8000::getNegativePulseWidth(int chan, double hiRef, double loRef)
{
    return (getPulseWidth(chan, hiRef, loRef, false));
}


//
// getPulseWidth - return the requested pulse width of the queried channel
//                 at the specified references
//
double TDS8000::getPulseWidth(int chan, double hiRef,
                              double loRef, bool positive)
{
    writeScope("MEASUREMENT:MEAS1:SETDEFAULT");
    writeScope("MEASUREMENT:MEAS1:STATE ON");

    std::ostringstream msg;
    msg << "MEASUREMENT:MEAS1:SOURCE1:WFM CH" << chan << ",MAIN";
    writeScope(msg.str());

    writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:HIGH:ENABLE OFF");
    writeScope("MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:LOW:ENABLE OFF");

    msg.str("");
    msg << "MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:HIGH:VAL " << hiRef;
    writeScope(msg.str());

    msg.str("");
    msg << "MEASUREMENT:MEAS1:SOURCE1:HILOW:TRACK:LOW:VAL " << loRef;
    writeScope(msg.str());

    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:HIGH 80");
    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:MID 50");
    writeScope("MEASUREMENT:MEAS1:REFLEV1:REL:LOW 20");
    if (positive)
        writeScope("MEASUREMENT:MEAS1:TYPE PWIDTH");
    else
        writeScope("MEASUREMENT:MEAS1:TYPE NWIDTH");

    gpibWrite("MEASUREMENT:MEAS1:VALUE?");

    std::string response;
    gpibRead(response, STRING_LEN);
    std::istringstream buf(response);
    double pulseWidth = 0;
    buf >> pulseWidth;
    return pulseWidth;
}

//
// getWaveform - return the waveform data of the queried channel
//
void TDS8000::getWaveform (int chan, std::vector<double> &data, int length)
{
    // Get the raw data
    std::string asciiData;
    getRawData(chan, asciiData, length);

    // Decode the data into the usefull unit
    decodeWaveform(asciiData, data, length);
}

//
// getRawData - return the digitized waveform raw data as the result of
//            CURVE? on the specified channel.
void TDS8000::getRawData(int chan, std::string &asciiData, int length)
{
    std::ostringstream msg;
    msg << "DATA:SOURCE CH" << chan;
    writeScope(msg.str());

    // Waveform transfer starts at data point 1 and stop at
    // recordLength
    writeScope("DATA:START 1");
    msg.str("");
    msg << "DATA:STOP " << length;
    writeScope(msg.str());

    // Wait until the acquisition is complete before querying the curve data
    gpibWrite("*WAI");
    gpibWrite("CURVE?");

    gpibRead(asciiData, MAX_WFM_CURVE);

    // The data format
    // :CURVE -567891234,432156789....
}

//
// decodeWaveform - convert the raw data to the real data (V, etc.)
//
void TDS8000::decodeWaveform(std::string asciiData,
                             std::vector<double> &data, int length)
{
    // Get the current offset voltage
    gpibWrite("WFMOUTPRE:YZERO?");
    std::string response;
    gpibRead(response, MAX_VALUE_LEN);
    std::istringstream buf(response);
    double yZero = 0;
    buf >> yZero;

    // Get the current vertical scale
    gpibWrite("WFMOUTPRE:YSCALE?");
    gpibRead(response, MAX_VALUE_LEN);
    buf.str(response);
    double yScale = 0;
    buf >> yScale;

    // Get the current vertical offset
    gpibWrite("WFMOUTPRE:YOFF?");
    gpibRead(response, MAX_VALUE_LEN);
    buf.str(response);
    double yOffset = 0;
    buf >> yOffset;

//     std::cout << "yZero = " << yZero
//               << " yOffset = " << yOffset
//               << " yScale = " << yScale << std::endl;

    char comma;
    double yValue;
    std::istringstream stream(asciiData);
    for (int i=0; i<length; i++){
        stream >> yValue >> comma;
        data[i] = yScale * (yValue - yOffset) + yZero;
    }
}

//
// waitNotBusy - wait until the scope is out of busy state or reaches
//               the timeout limit of 5.0 seconds.

//
void TDS8000::waitNotBusy()
{
    gpibWrite("BUSY?");

    // Scope will return 0/1 for busy/not busy status.
    int status = 1;
    int count = 0;
    char buff[10];
    do{
//         std::string inBuf;
//         gpibRead(inBuf, 8);
        Receive(0, scopeAddress, buff, 8, STOPend);
//         std::cout << "waitNotBusy(): buff = " << buff << std::endl;
        std::string inBuf(buff);
        if (!inBuf.empty()){
            std::istringstream stream(inBuf);
            stream >> status;
        }
        if (status != 0){
            waitTimeout (50.0e-3);
        }
    } while (status == 1 && (count++ < 100));

    if (status == 1){
        throw CSCErrorException(
            "waitNotBusy() Error: Failed to wait for ready status!");
    }
}

//
// clearData - clear the data stored in scope and displayed on screen
//
void TDS8000::clearData()
{
    writeScope("ACQUIRE:DATA:CLEAR");
}

//
// stop - go to stop mode
//
void TDS8000::stop()
{
    writeScope("ACQUIRE:STATE STOP");
}

//
// run - go to run mode
//
void TDS8000::run()
{
    writeScope("ACQUIRE:STATE RUN");
}

//
// TDRpreset - Setup for a TDR measurement on the specified channel
//             using predefined TDR settings
//
void TDS8000::TDRpreset(int chan)
{
    std::ostringstream msg;
    msg << "TDR:CH" << chan << ":PRESET";
    writeScope(msg.str());
}

//
// TDRstate - Enable/Disable the TDR generator on the specified channel
//
void TDS8000::TDRstate(int chan, bool enable)
{
    std::ostringstream msg;
    msg << "TDR:CH" << chan << ":STEP:STATE "
        << (enable? "ON":"OFF");
    writeScope(msg.str());
}

//
// setTDRUnit - set TDR units (Volt,Rho,Ohm - default is Rho for the
//              preset) for the specified channel
void TDS8000::TDRunits(int chan, std::string units)
{
    if (units == "Volt" || units == "Rho" || units == "Ohm"){
        std::ostringstream msg;
        msg << "TDR:CH" << chan << "UNITS" << units;
        writeScope(msg.str());
    } else{
        std::cerr << "TDRunits: bad argument " << units
                  << " is not supported." << std::endl;
    }
}

//
// findListeners - find the supported scope by checking all
//                 the devices on the gpib bus
//
void TDS8000::findScope()
{
    // Make the gpib board be the controller-in-charge of the bus.
    SendIFC(0);
    if (ibsta & ERR){
        throw CSCErrorException("findListeners() Error: SendIFC() failed!");
    }

    // Create an array containing all valid GPIB primary addresses.
    // Your GPIB interface board is at address 0 by default.  This
    // array (Instruments) will be given to the function FindLstn
    // to find all instruments.  The constant NOADDR, defined in
    // NI488.H, signifies the end of the array.
    Addr4882_t devAddress[32];
    Addr4882_t result[32];
    for (int loop = 0; loop < 31; loop++) {
        devAddress[loop] = (Addr4882_t)(loop);
    }
    devAddress[31] = NOADDR;

    // Find all of the instruments on the gpib bus.  Store
    // the instrument addresses in the array result. Note, the
    // instruments must be powered on and connected with a GPIB cable in
    // order for FindLstn to detect them.
    FindLstn(0, devAddress, result, 31);
    if (ibsta & ERR){
        throw CSCErrorException("findListeners() Error: FindLstn() failed!");
    }

    // ibcntl contains the actual number of addresses stored in the
    // result array. Check the ID of all the instruments for the
    // supported scope (Tek 8000 series).
    char buffer[80];
    char cmd[] = "*IDN?";
    bool found = false;
    for (int i=1; i<ibcntl; i++){
        Send(0, result[i], cmd, 5L, NLend);
        if (ibsta & ERR){
            throw CSCErrorException("findListeners() Error: Send() failed!");
        }

        Receive(0, result[i], buffer, 80L, STOPend);
        if (ibsta & ERR){
            throw CSCErrorException("findListeners() Error: Receive() failed!");
        }

        scopeId = std::string(buffer);
        if ((scopeId.find("TDS8200") != std::string::npos)
            || (scopeId.find("TDS8000") != std::string::npos)
            || (scopeId.find("CSA8000") != std::string::npos)
            || (scopeId.find("CSA8200") != std::string::npos)
            || (scopeId.find("DSA8200") != std::string::npos)){
//             std::cout << "scopeId = " << scopeId << std::endl;
            scopeAddress = result[i];
            found = true;
            break;
        }
    }

    if (!found){
        throw CSCErrorException(
            "findListeners() Error: Failed to find the supported scope!");
    }
}

//
// initGpib - initialize GPIB board
//
void TDS8000::initScope()
{
    // Find the support scope from all gpib devices
    findScope();

    // Do a clear device on the scope
    DevClear (0, scopeAddress);

    // Enable remote GPIB programming of the scope
    Addr4882_t addressList[2] = {scopeAddress, NOADDR};
    EnableRemote (0, addressList);
}

//
// writeScope - write to the specified command to the scope. Check
//              command status for any command error
//
void TDS8000::writeScope(const std::string &cmd)
{
    gpibWrite(cmd);
    gpibWrite("EVENT?");

    // Check for header command error
    std::string inBuf;
    gpibRead(inBuf, STRING_LEN);

    int status = -1;
    if (!inBuf.empty()){
        std::istringstream stream(inBuf);
        stream >> status;
    }
    if (status == 110 || status == -1){
        std::cout << "writeScope() error: Command = " << cmd
                  << " status = " << status << std::endl;
    }
}

//
// readScope - return the scope response which could be the queried
//             data or status. This is the wrap-around of gpibRead
//             for now. It could be modified when needed in the future
//
void TDS8000::readScope (std::string &data, int bytes)
{
    gpibRead(data, bytes);
}

//
// gpibRead - return the scope response which could be the queried
//             data or status
//
void TDS8000::gpibRead (std::string &data, int bytes)
{
    char *buff = new char[bytes + 1];
    Receive(0, scopeAddress, buff, bytes, STOPend);
    if (ibsta & ERR){
        throw CSCErrorException("gpibRead() Error.");
    }

    data.assign(buff);

    delete buff;
}

//
// gpibWrite - direct write to the scope with the specified command.
//
void TDS8000::gpibWrite (const std::string &command)
{
    Send(0, scopeAddress, const_cast<char *>(command.c_str()),
         command.size(), NLend);
    if (ibsta & ERR){
        throw CSCErrorException("gpibWrite() Error: Write command = "
                                + command + ".");
    }
}
