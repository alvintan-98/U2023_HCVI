// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperUDSDiagSupportBase.h
// Description: ViperUDSDiagSupportBase DCV source file
//

#pragma once

#include "dev/DcvTaskBase.h"
//#include "UnisonDlog.h"

#include "Unison.h"
#include "dev/PinSupport.h"


// Declaration
class ViperUDSDiagSupportBase : public LTXC::DCVAPI::DcvTaskBase
{
public:

    //----------------------------------------------------------------------------
    // Properties
    //----------------------------------------------------------------------------
    bool TaskPassed;               // Intended to be used by Tasks to keep track if the task has passed all datalogging.
    static bool SetupTaskPassed;   // Intended for the Setup task to set and for subsequent tasks in a group to check. defaults to true.
    static bool CalPassed;         // Set to false by any failing Cal task.  Use by Cleanup task to decide to save calfile or not.  defaults to true.
    static bool DCVTrace;          // Intended to be used by Tasks to provide Debug Trace information.


    //----------------------------------------------------------------------------
    // Constructor and Destructor
    //----------------------------------------------------------------------------
    ViperUDSDiagSupportBase();
    ~ViperUDSDiagSupportBase();


    //----------------------------------------------------------------------------
    // SMC+ interface APIs   C Args
    //----------------------------------------------------------------------------

    bool IsUDSProgram();

    bool GetTargetLocation(std::vector<int>& iSlot);

    std::vector<int> GetSlotVector();

    int GetSlotNumber();

    void SetSlotNumber(int slot);

    bool DiagUserReset();

    const char* GetExternalName();

    const char* GetDescription();

    const char* GetAttributes();

    bool   GetFactoryMode();


    //----------------------------------------------------------------------------
    // Task Parameter APIs      C Args
    //----------------------------------------------------------------------------
    bool GetTaskParameter(const char *Name,  int& Value,  int Default);

    bool GetTaskParameter(const char *Name,  unsigned int& Value,  unsigned int Default);

    bool GetTaskParameter(const char *Name,  double& Value,  double Default);

    bool GetTaskParameter(const char *Name,  const char *& Value,  const char *Default);

    bool GetTaskParameter(const char *Name,  bool& Value,  bool Default);

    bool GetTaskParameterArrayValueByIndex( const char *ArrayBaseName, int Index, double& Value,  double Default);

    /*
    Examples of using GetTaskParameterArrayValueByIndex() method:

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        EX: - GetTaskParameterArrayValueByIndex example in xml file
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
         <!-- ##### Access from Base Class using GetViperFreqArray ########-->
        <Parameter Name="Freq_1">  <Type>Float</Type> <Value>57000000000</Value> </Parameter>
        <Parameter Name="Freq_2">  <Type>Float</Type> <Value>57240000000</Value> </Parameter>
        <Parameter Name="Freq_3">  <Type>Float</Type> <Value>57500000000</Value> </Parameter>
        <Parameter Name="Freq_4">  <Type>Float</Type> <Value>57780000000</Value> </Parameter>
        <Parameter Name="Freq_5">  <Type>Float</Type> <Value>58000000000</Value> </Parameter>
        <Parameter Name="Freq_6">  <Type>Float</Type> <Value>58320000000</Value> </Parameter>
        <Parameter Name="Freq_7">  <Type>Float</Type> <Value>58500000000</Value> </Parameter>
        <Parameter Name="Freq_8">  <Type>Float</Type> <Value>58860000000</Value> </Parameter>
        <Parameter Name="Freq_9">  <Type>Float</Type> <Value>59000000000</Value> </Parameter>
        <Parameter Name="Freq_10"> <Type>Float</Type> <Value>59400000000</Value> </Parameter>

        <Parameter Name="Freq_N"> <Type>Int</Type> <Value>10</Value> </Parameter>

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        EX: - GetTaskParameterArrayValueByIndex example in task file
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        double FreqVal[1000];
        int    Freq_N;
        rtnStatus &= getStatus = GetTaskParameter( "Freq_N", Freq_N, 0);
        if( getStatus==false ) cout << "Internal Error:  Parameter: Freq_N not in Global Task List." << endl;
        for( int n = 1; n < Freq_N; n++ )
        {
            rtnStatus &= getStatus = GetTaskParameterArrayValueByIndex( "Freq", n, FreqVal[n], 0.0 );
            if( getStatus==false ) cout << "Internal Error:  Parameter: Freq_" << n << " not in Global Task List." << endl;
        }
    */

    //----------------------------------------------------------------------------
    // Char Parameter APIs      C Args
    //----------------------------------------------------------------------------
    bool GetCharParameter(const char *Name,  int& Value);

    bool GetCharParameter(const char *Name,  unsigned int& Value);

    bool GetCharParameter(const char *Name,  double& Value);

    bool GetCharParameter(const char *Name,  bool& Value);

    bool GetCharParameter(const char *Name,  const char *& Value);

    bool GetCharParamType(const char *Name,  int& type);



    //----------------------------------------------------------------------------
    // Limit APIs C Args
    //----------------------------------------------------------------------------

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       int& Expected,              // Expected value
       int& LoLimit,               // Low limit value
       int& HiLimit,               // High limit value
       const int& ExDef,           // Expect default value
       const int& LoDef,           // Low default value
       const int& HiDef);          // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       unsigned& Expected,         // Expected value
       unsigned& LoLimit,          // Low limit value
       unsigned& HiLimit,          // High limit value
       const unsigned& ExDef,      // Expect default value
       const unsigned& LoDef,      // Low default value
       const unsigned& HiDef);     // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       double& Expected,           // Expected value
       double& LoLimit,            // Low limit value
       double& HiLimit,            // High limit value
       const double& ExDef,        // Expect default value
       const double& LoDef,        // Low default value
       const double& HiDef);       // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       std::string& Expected,      // Expected value
       std::string& LoLimit,       // Low limit value
       std::string& HiLimit,       // High limit value
       const std::string& ExDef,   // Expect default value
       const std::string& LoDef,   // Low default value
       const std::string& HiDef);  // High default value


    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       int& Condition,             // Condition value
       int& Expected,              // Expected value
       int& LoLimit,               // Low limit value
       int& HiLimit,               // High limit value
       const int& CondDef,         // Condition Default value
       const int& ExDef,           // Expect default value
       const int& LoDef,           // Low default value
       const int& HiDef);          // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       unsigned& Condition,        // Condition value
       unsigned& Expected,         // Expected value
       unsigned& LoLimit,          // Low limit value
       unsigned& HiLimit,          // High limit value
       const unsigned& CondDef,    // Condition Default value
       const unsigned& ExDef,      // Expect default value
       const unsigned& LoDef,      // Low default value
       const unsigned& HiDef);     // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       double& Condition,          // condition value
       double& Expected,           // Expected value
       double& LoLimit,            // Low limit value
       double& HiLimit,            // High limit value
       const double& CondDef,      // condition default value
       const double& ExDef,        // Expect default value
       const double& LoDef,        // Low default value
       const double& HiDef);       // High default value

    bool GetTaskLimits(          // will return true if found
       const char *Name,           // Limit Name
       std::string& Condition,     // condition value
       std::string& Expected,      // Expected value
       std::string& LoLimit,       // Low limit value
       std::string& HiLimit,       // High limit value
       const std::string& CondDef, // condition default value
       const std::string& ExDef,   // Expect default value
       const std::string& LoDef,   // Low default value
       const std::string& HiDef);  // High default value

    bool GetPWLTaskLimits(  // will return true if found.  Uses Limits WITH Conditions.
       const char *BaseLimitName,  // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
       double& XVal,                // Get Limit at XVal
       double& Expected,           // Expected value
       double& LoLimit,            // Low limit returned value
       double& HiLimit,            // High limit returned value
       const double& ExDef,        // Expect default value
       const double& LoDef,        // Low default value
       const double& HiDef);       // High default value

    /*
    Examples of using GetPWLTaskLimits() methods:

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        EX: - GetPWLTaskLimits example.  Uses Limits WITH Conditions in xml file.
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
           <Limits Name="GainPoints_LIM1"> <Type>Float</Type> <Condition>+10.0</Condition>   <Expect>+0.0</Expect>  <LowLimit>-25.0</LowLimit>  <HighLimit>+25.0</HighLimit> </Limits>
           <Limits Name="GainPoints_LIM2"> <Type>Float</Type> <Condition>+100.0</Condition>  <Expect>-10.0</Expect> <LowLimit>-60.0</LowLimit>  <HighLimit>+40.0</HighLimit> </Limits>
           <Limits Name="GainPoints_LIM3"> <Type>Float</Type> <Condition>+1000.0</Condition> <Expect>-50.0</Expect> <LowLimit>-150.0</LowLimit> <HighLimit>+50.0</HighLimit> </Limits>
           <Parameter Name="GainPoints_N"> <Type>Int</Type> <Value>3</Value> </Parameter>

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        EX: - GetPWLTaskLimits example.  in task file.
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        double MyXVal = 50.0;  // Condition is between 10 and 100.
        double MyExp, MyLoLim, MyHiLim;
        char baseLimitName[100] = "GainPoints";
        bool foundLimit = GetPWLTaskLimits( baseLimitName, MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
        if( foundLimit==true)
            cout << "MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
        else
            cout << "Limit not Found: BaseName = " << baseLimitName << endl;
    */


    //----------------------------------------------------------------------------
    // Pin APIs
    //----------------------------------------------------------------------------
//    const utl_IPinML GetTaskFilteredPins();              // Return a pre-filtered group of pins

//    void GetPinMFromIPinMLIter( utl_IPinMLIter& iter, UTL::PinM& pinm );

    int GetChanFromPinM(const UTL::PinM& pinm); // Returns the channel number for pinm passed in

//    void GetPinMLFromIPinML(const utl_IPinML& ipinml, UTL::PinML& pinml); // Returns pinml that corresponds to ipinml passed in


    //----------------------------------------------------------------------------
    // Task APIs
    //----------------------------------------------------------------------------                                                     //
//    const UTL::StringS &GetInternalName();               // Gets Task InternalName


    //----------------------------------------------------------------------------
    // Utility APIs
    //----------------------------------------------------------------------------                                                     //

    // Calculated and returns a TestID which is the result of multiplying all of the arguments by the indicated power of 10.
    unsigned int GetDlogTestID(
       unsigned int multiplyby100M,
       unsigned int multiplyby10M,
       unsigned int multiplyby1M,
       unsigned int multiplyby100K,
       unsigned int multiplyby10K,
       unsigned int multiplyby1K,
       unsigned int multiplyby100,
       unsigned int multiplyby10,
       unsigned int multiplyby1
       );


}; // class DcvTaskUDSSupportBase


