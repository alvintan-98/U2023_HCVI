// Copyright (C) LTX-Credence Corporation 2014
//               All Rights Reserved
// Author: Dennis Lia
// Date: Feb 17, 2016
// File: Padps1Base.h
// Description: Padps1 DCV source file
//


#pragma once

#include "typeinfo"
#include "dev/DcvTaskBase.h"           // for 3pdi interface
#include "UnisonDlog.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;

#if 1
extern int gDCVTraceIndent; // gets incremented by the DCV_TRACE_BEGIN macro and gets deincremented by DCV_TRACE_END macro

enum PADPS1_DIAG_TYPE
{
    PADPS1_DIAG_TYPE_CAL,
    PADPS1_DIAG_TYPE_CHECK,
    PADPS1_DIAG_TYPE_VERIFY,
    PADPS1_DIAG_TYPE_NUM
};

enum PADPS1_CALFILE_STATUS
{
	PADPS1_CALFILE_OK,
	PADPS1_CALFILE_EXPIRED,
	PADPS1_CALFILE_NOT_CALIBRATED
};

typedef EnumS<PADPS1_CALFILE_STATUS>  Padps1CalFileStatusS;

#endif

using namespace UTL;

class Padps1Base : public DcvTaskBase 
{
public:
    Padps1Base();
    ~Padps1Base();

protected:
    bool isSim;

    static BoolS TaskPassed;                     
    static BoolS TaskSetupPass;                     // assigned by Padps1SetupTask TRUE by default - TRUE = Task Setup passed.


    DCV::UnisonDlog* pDatalogger;                   // Generic datalogger: new'd in the constructor and deleted in the destructor
    StringS Padps1DiagName;                            // assigned in the constructor and used by all tasks to inform the datalogger of the DiagName.

    static BoolS DoGroupSerialMeasure;              // assigned in the RF32SetupTask to it's DoGroupSerialMeasure characterization parameter and used by each task to override it's own DoSerialMeasure characterization parameter

    StringS OpVarName;                              // used multiple times when getting OpVar values

    static BoolS UseOpToolOpVars;                   // assigned by Padps1SetupTask - when set to true in the Optool, DCV programs will use Optool OpVars in place of Characterization Parameter variables with the same name.                                                    // Note that in the SMC+, when the Optool is not present or UseOpToolOpVars is set to false, Characterization Parameter variables will be used
    static BoolS ContinueOnSetupFail;               // assigned by Padps1SetupTask - TRUE = Continue Checker Tests on Padps1CheckSetup fail.
    static BoolS FactoryMode;                       // assigned in GetGlobalOptions() 
    static BoolS ExpandedDatalog;                   // assigned in GetGlobalOptions() 
    static BoolS DoSerialMeasure;                   // assigned in the <Diag>SetupTask by DoSerialMeasure Characterization Parameter
    static BoolS AlwaysSaveCalFile;                 // assigned in the CalSetupTask by AlwaysSaveCalFile Characterization Parameter                                    
    static BoolS PADPS1Trace;                       // assigned in the SetupTask by PADPS1Trace Characterization Parameter                                    

    static StringS TesterNameStr;       // assigned in the <Diag>SetupTask and available to all diags - example "rxrack3".
    static StringS SysIdStr;            // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SysIdStr_NS;          // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".
    static StringS StartTimeStr;        // assigned in the <Diag>SetupTask and available to all diags - Current Date & Time as string using the format YYYYMMDD_HPadps1  using 24-hour clock.
    static StringS SysIdStr_StartTimeStr;     // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SysIdStr_StartTimeStr_NS;  // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".
    BoolS SWGsAreCalibrated;

    // Delay variables
    static FloatS InitializeDelay;
    static FloatS LBConnectDelay;
    static FloatS AdjPortDelay;
    static FloatS SourceDelay;
    static FloatS ReflectDelay;
    static FloatS DigitizerDelay;
    static FloatS FilterDelay;
    static FloatS NoiseDelay;
    static FloatS DetectorDelay;
    static FloatS FrequencyDelay;
    static FloatS DSADelay;
    static FloatS DigiPotDelay;
    static FloatS ExtSourceDelay;
    static FloatS ExtFrequencyDelay;
    static FloatS ExtMeterDelay;
    static FloatS AwgDelay;
    // Check the distribution module monitors and datalog. Used in Setup task of Cal and Verify
    void CheckTempMonitors();       
    //This method plots a time domain and frequency domain plot for each port in the port list, for debug purposes.
    //This method is intended to be called on a very limited basis.
    //"enable" should be for a single level and frequency, otherwise you will be overwhelmed with plots
    void ReadTimeAndFreqDomainAndPlot( bool enable, const PinML& msrPorts, StringS& conditionsString );
    static BoolS EnableWritePlotFiles;

    BoolS CalFileExists(const std::string &fileName, struct stat &sb);

	Padps1CalFileStatusS GetRFCalFileStatus(StringS &msgString);  

	static bool  DCVTrace;	// Intended to be used by Tasks to provide Debug Trace information.

#define DCV_TRACE_BEGIN(taskMethodNameString) if(DCVTrace){ gDCVTraceIndent++; cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "GetInternalName()" << " " << taskMethodNameString << " <Begin>" << gDCVTraceIndent << endl; }
// usage in task:  DCV_TRACE_BEGIN("TaskMethodName") note: indent level increases by 1.

#define DCV_TRACE_END(taskMethodNameString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "GetInternalName()" << " " << taskMethodNameString << " <End  >" << gDCVTraceIndent << endl; gDCVTraceIndent--;}
// usage in task: DCV_TRACE_END("TaskMethodName")  note: indent level decreases by 1.

#define DCV_TRACE_VAR(varName, varVal) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << varName << "=" << varVal << endl; }
// usage in task: DCVTRACE_VAR(VariableName) note: indent level does not change.

#define DCV_TRACE_STR(strString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << strString << endl; }
// usage in task: DCV_TRACE_STR("Milestone Marker String") note: indent level does not change.

#define DCV_TRACE_BEGIN_STATIC(staticMethodNameString) if(DCVTrace){ gDCVTraceIndent++; cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";}cout << staticMethodNameString << " static <Begin>" << gDCVTraceIndent << endl; }
// usage in static method:  DCV_TRACE_BEGIN_STATIC("staticMethodName") note: no indent.

#define DCV_TRACE_END_STATIC(staticMethodNameString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << staticMethodNameString << " static <End  >" << gDCVTraceIndent << endl; gDCVTraceIndent--; }
// usage in static method:  DCV_TRACE_END_STATIC("staticMethodName") note: indent level decreases by 1.

#define DCV_TRACE_VAR_STATIC(varName, varVal) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << varName << "=" << varVal << endl; }
// usage in static method: DCVTRACE_VAR_STATIC(VariableName) note: indent level does not change.

#define DCV_TRACE_STR_STATIC(strString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << strString << endl; }
// usage in static method: DCV_TRACE_STR_STATIC("Milestone Marker String") note: indent level does not change.


}; // end class Padps1Base
