/**



**/


#ifdef __cplusplus
extern "C" {    
    #include "rssgs.h"    
}
#endif

#include <iostream>
#include <vector>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <map>
#include <sstream>
#include <fstream>

#include <Unison.h>
#include "VI100_SCPIEnums.h"

using namespace std;

class SCPI {

public:
    //SCPI reader constructor
    SCPI(const char *instrAddr, bool enableTrace);

    //SCPI destructor
    ~SCPI();

    //gets Default Resource Manager Session, handles opening and closing of instrument resources
    const ViSession getDefaultRMSession();

    //gets Instrument session, handles writing functions to instrument
    const ViSession getInstrSession();

    //handles *IDN? queries.
    int identifyObject();

    //handles queries for the data encoding type
    DataEncoding queryDataEncodingType();
    int setDataEncodingType(DataEncoding enc);

    ChannelSource queryChannelSource();
    int setChannelSource(ChannelSource src);

    DataWidth queryDataWidth();
    int setDataWidth(DataWidth width);

    float queryYMult();
    float queryYZero();
    float queryYOff();
    float queryXIncr();

    FloatS queryChannelScale(ChannelSource ch);
    int setChannelScale(ChannelSource ch, FloatS val);
    
    FloatS queryChannelTermination(ChannelSource ch);
    int setChannelTermination(ChannelSource ch, Termination mode);

    FloatS queryChannelPosition(ChannelSource ch);
    int setChannelPosition(ChannelSource ch, FloatS val);
    
    // This command specifies the vertical offset for channel <x>
    // ex: CH3:OFFSet 2.0E-3 sets the offset for channel 3 to 2 mV
    int setChannelOffset(ChannelSource ch, FloatS val);

    ChannelSource queryControlledChannel();
    int setControlledChannel(ChannelSource ch);
    int disableControlledChannel(ChannelSource ch);

    // This command specifies the input attenuator coupling setting for channel <x>
    int setChannelCouplingMode(ChannelSource ch, ChannelCouplingMode mode);

    // This command specifies the selectable low-pass bandwidth limit filter for channel <x>
    int setChannelBandwidth(ChannelSource ch, FloatS val);

    FloatS queryHorizontalScale();
    int setHorizontalScale(FloatS val);

    TriggerMode queryTriggerMode();
    int setTriggerMode(TriggerMode mode);

    TriggerType queryTriggerType();
    int setTriggerType(TriggerType type);

    TriggerEdgeSlope queryTriggerEdgeSlope();
    int setTriggerEdgeSlope(TriggerEdgeSlope slope);

    ChannelSource queryTriggerEdgeSource();
    int setTriggerEdgeSource(ChannelSource src);

    // This command specifies the type of coupling for the A edge trigger.
    int setTriggerEdgeCouplingMode(TriggerEdgeCouplingMode mode);

    FloatS queryTriggerLevel();
    int setTriggerLevel(FloatS level);

    // Specifies the acquisition mode of the oscilloscope for all analog channel waveforms.
    int setAcquireMode();

    // This command specifies the horizontal position, in percent, that is used when delay if off.
    FloatS queryHorizontalPosition();
    int setHorizontalPosition(FloatS val=40);

    // This command specifies the gain factor for the probe attached to the channel.
    FloatS queryProbeGain(ChannelSource ch);
    int setProbeGain(ChannelSource ch, FloatS val);

    FloatS queryRecordLength();
    int setRecordLength(FloatS length);


    double* getWaveformCurveData(ChannelSource ch, float &channelScale, int &length);
    FloatS1D readOscilloscopeData(ChannelSource ch, float &channelScale);

    // MEASUrement:IMMed:TYPe 
    // This command specifies the immediate measurement type.
    string queryImmedMeasType();
    int setImmedMeasType(ImmediateMeasurementType type);
    // Returns the value of the measurement specified by the MEASUrement:IMMed:TYPe command.
    FloatS queryImmedMeasValue();

    // FILESystem?   Returns the directory listing of the CWD 
    // and the number of bytes of free space available
    string queryFileSystem();

    // SAVe:IMAGe    Save a capture of the screen image to the specified file
    // FilePath. Default CWD is "E:\"
    int saveImage(string filePath);

    // CLEAR: This command clears acquisitions, measurements, and waveforms.
    int Clear();

    // Sets the vertical, horizontal, and trigger controls of the oscilloscope to
    // automatically acquire and display the selected waveform.
    int autoSet();

    AfgArbitraryEmemGenerate queryAfgArbitraryEmemGenerate();
    int setAfgArbitraryEmemGenerate(AfgArbitraryEmemGenerate waveform);

    AfgOutputLoadImpedance queryAfgOutputLoadImpedance();
    int setAfgOutputLoadImpedance(AfgOutputLoadImpedance mode);

    string queryAfgArbitraryArbLabel(ChannelIndex ch);
    int setAfgArbitraryArbLabel(ChannelIndex ch, string label);

    FloatS queryAfgAmplitude();
    int setAfgAmplitude(FloatS val);

    FloatS queryAfgOffset();
    int setAfgOffset(FloatS val);

    FloatS queryAfgPeriod();
    int setAfgPeriod(FloatS val);
    
    AfgArbitraryEmemGenerate queryAfgFunction();
    int setAfgFunction(AfgArbitraryEmemGenerate waveform);
    
    AfgOutputState queryAfgOutputState();
    int setAfgOutputState(AfgOutputState state);
    
    FloatS queryAfgRampSymmetry();
    int setAfgRampSymmetry(FloatS val);
    
    int setScopeCommand(string command);
    FloatS queryScopeCommand(string command);

private:

    ViSession defaultRM;
    ViSession instr;
    ViStatus status;

    float yMult;
    float yZero;
    float yOff;

    float xIncr;
    bool showLog; // Constructor initialization

    void* returnBuff;
    uint32_t returnSz;

    char stringInput[512];
    unsigned char returnString[100];

    int handleFailures(std::string errorMessage);
    int writeString(const char* strInput);

    std::string queryString(const char* strInput, uint32_t &retCount);
    float strToFloat(std::string query);
    double strToDouble(std::string query);


    int readString(uint32_t &retCount);
    void cleanup();


    void setupDataTransferLengths();

    bool iequals(const std::string &a, const std::string &b)
    {
        //lambda function to iterate across string A and B, applying the binary predicate toupper() on the implict objects c_a and c_b
        return (
            (a.size() == b.size()) &&
            (std::equal(
                a.begin(),
                a.end(),
                b.begin(),
                [](const char &c_a, const char &c_b) { return (std::toupper(c_a) == std::toupper(c_b)); }
            ))
        );
    }

    std::string getQueryVal(std::string queryReturn)
    {

        std::string queryVal = queryReturn.substr(queryReturn.find(' ') + 1);
        queryVal.erase(std::remove(queryVal.begin(), queryVal.end(), '\n'), queryVal.end());
        return queryVal;
    }

};


