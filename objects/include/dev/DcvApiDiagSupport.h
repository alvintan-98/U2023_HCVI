/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


/////////////////////////////////////////////////////////////////////////////////////
/// \file     DcvApiDiagSupport.h
/// \brief    DiagSupportLib - library to support porting legacy diags into the unison diag environment
/// 
/// This APIs give diagnostics access to the diag  task list in shared memory.
/////////////////////////////////////////////////////////////////////////////////////
/// @defgroup DcvApiDiagSupport Diagnostics API Support
/// @{
/// @ingroup Diags

#include <vector>
#include <string>

/// \cond DoNotProcess

namespace UTL {
  class PinML;  // forward
}

class utl_HWAttr;
class utl_IPinML;

/// \brief General namespace for LTXC API's and related objects
namespace LTXC
{

namespace Core {
  class Instrument;  // forward
}

/// \brief Top-level namespace for all API's related to diagnostics, calibration, and verify (DCV)
namespace DCVAPI
{

/// \endcond

/// \brief A class that provides diagnostics access to the diag  task list in shared memory.
///
/// This class with static members provides diagnostics access to the diag  task list in shared memory.
class DiagSupportAPI
{
public:

    /// \name General API
    /// @{

    /// \brief Return true if it's a diagnostic (UDS) test program,
    /// as opposed to a customer device program.
    static bool IsUDSProgram();


    /// \brief Return target slots set for diagnostics
    ///
    /// Return slots requested to run the task on 
    /// in \a iSlot vectors
    /// \return \a true if success
    static bool GetTargetLocation(std::vector<int> &iSlot);

    /// \brief Return the target \a PinML
    /// pin list for the current diagnostic task
    static UTL::PinML const & GetPinML();

    /// \brief Return the hardware attribute mask for the current task
    /// (as specified / by &lt;AssociatedHwType&gt; ) in the XML
    /// task description.
    static const utl_HWAttr GetTaskAssociatedHWAttr();

    /// \brief Return a Pgid (pin list handle) that belongs to the associated
    /// hardware type (as specified / by &lt;AssociatedHwType&gt; ) in the XML
    /// task description.
    static const int GetAssociatedPgid();

    /// \brief Return slot numbers for first pin in the current pinlist
    static std::vector<int> GetSlotVector();


    /// \brief Return current slot iteration
    static int GetSlotNumber();


    /// \brief Set current slot iteration
    static void SetSlotNumber( int slot );


    /// \brief Check for the \a reset state request by the User
    ///
    /// \return \a true if user has requested the test program to reset
    static bool DiagUserReset();


    /// \brief Get external name from the task
    ///
    /// \return external name set for the task in task description XML file
    static const char* GetExternalName();

    /// \brief Get internal (unique) name from the task
    ///
    /// \return internal task name from task description XML file
    static const char* GetInternalName();

    /// \brief Get description from task
    ///
    /// \return description for the task given in task description XML file
    static const char* GetDescription();


    /// \brief Get task attributes
    ///
    /// \return attributes' string defined in task description XML file
    static const char* GetAttributes();


    /// \brief Get factory mode flag
    ///
    /// \return \a true if factory mode is currently enabled
    static bool GetFactoryMode();


    /// \name Get task parameter
    /// The following functions return task parameters defined in task description XML file
    /// For the const char * overload, the returned value strings is a
    /// const char *, so the caller must copy the value to a local buffer after
    /// calling GetCharParameter.
    /// \param Name      - parameter name
    /// \param Value     - upon return is set to a parameter value
    /// \param Default   - the value which is going to be set to \b Value if no record found for \a Name
    /// \return          - \a true if sussess.
    /// @{
    static bool GetTaskParameter( const char* Name,  int& Value,  int Default );

    static bool GetTaskParameter( const char* Name,  unsigned int& Value,  unsigned int Default );

    static bool GetTaskParameter( const char* Name,  double& Value,  double Default );

    static bool GetTaskParameter( const char* Name,  const char*& Value,  const char* Default );

    static bool GetTaskParameter( const char* Name,  bool& Value,  bool Default );
    /// @}


    /// \name Add characterization parameter
    /// The following functions define characterization parameters for the task 
    /// \param Name         - parameter name
    /// \param Description  - description of characterization parameter
    /// \param Default      - the value this parameter is to be created (can be modified by the User afterwards)
    /// \return             - \a true if success
    /// @{
    static bool AddCharParameter( const char* Name,  const char* Desc,  int Default );

    static bool AddCharParameter( const char* Name,  const char* Desc,  unsigned int Default );

    static bool AddCharParameter( const char* Name,  const char* Desc,  double Default );

    static bool AddCharParameter( const char* Name,  const char* Desc,  const char* Default );

    static bool AddCharParameter( const char* Name,  const char* Desc,  bool Default );
    /// @}

    /// \name Get characterization parameters
    /// The following functions return values for characterization parameters for the curent Task
    /// For the const char * overload, the returned value string is a
    /// const char *, so the caller must copy the value to a local buffer after
    /// calling GetCharParameter.
    /// \param Name         - parameter name
    /// \param Value        - upon return is set to current value
    /// \return             - \a true if success
    /// @{
    static bool GetCharParameter( const char* Name,  int& Value );

    static bool GetCharParameter( const char* Name,  unsigned int& Value );

    static bool GetCharParameter( const char* Name,  double& Value );

    static bool GetCharParameter( const char* Name,  bool& Value );

    static bool GetCharParameter( const char* Name,  const char*& Value );
    /// @}

    /// \brief Get parameter type
    ///
    /// Upon return \a type contains parameter type (of type UTL::SV_TYPE) for parameter defined by \a Name.
    static bool GetCharParamType( const char* Name,  int& type );

    /// \name Get Task (Test) Limits
    /// The following functions return test limits for use when datalogging;
    /// that is, for making the pass/fail decision.
    /// \param Name         - limit name (not displayed by the datalogger)
    /// \param Expected     - Expected or target measurement value
    /// \param LoLimit      - Lowest passing value
    /// \param HiLimit      - Highest passing value
    /// \param ExDef        - default expected value (if no value found in XML)
    /// \param LoDef        - default low value (if no value found in XML)
    /// \param HiDef        - default high value (if no value found in XML)
    /// \return             - \a true if success
    /// @{
    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           int &Expected,              // Expected value
           int &LoLimit,               // Low limit value
           int &HiLimit,               // High limit value
           const int &ExDef,           // Expect default value
           const int &LoDef,           // Low default value
           const int &HiDef);          // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           unsigned &Expected,         // Expected value
           unsigned &LoLimit,          // Low limit value
           unsigned &HiLimit,          // High limit value
           const unsigned &ExDef,      // Expect default value
           const unsigned &LoDef,      // Low default value
           const unsigned &HiDef);     // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           double &Expected,           // Expected value
           double &LoLimit,            // Low limit value
           double &HiLimit,            // High limit value
           const double &ExDef,        // Expect default value
           const double &LoDef,        // Low default value
           const double &HiDef);       // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           std::string &Expected,      // Expected value
           std::string &LoLimit,       // Low limit value
           std::string &HiLimit,       // High limit value
           const std::string &ExDef,   // Expect default value
           const std::string &LoDef,   // Low default value
           const std::string &HiDef);  // High default value


    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           int &Condition,             // Condition value
           int &Expected,              // Expected value
           int &LoLimit,               // Low limit value
           int &HiLimit,               // High limit value
           const int &CondDef,         // Condition Default value
           const int &ExDef,           // Expect default value
           const int &LoDef,           // Low default value
           const int &HiDef);          // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           unsigned &Condition,        // Condition value
           unsigned &Expected,         // Expected value
           unsigned &LoLimit,          // Low limit value
           unsigned &HiLimit,          // High limit value
           const unsigned &CondDef,    // Condition Default value
           const unsigned &ExDef,      // Expect default value
           const unsigned &LoDef,      // Low default value
           const unsigned &HiDef);     // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           double &Condition,          // condition value
           double &Expected,           // Expected value
           double &LoLimit,            // Low limit value
           double &HiLimit,            // High limit value
           const double &CondDef,      // condition default value
           const double &ExDef,        // Expect default value
           const double &LoDef,        // Low default value
           const double &HiDef);       // High default value

    static bool GetTaskLimits(          // will return true if found
           const char *Name,           // Limit Name
           std::string &Condition,     // condition value
           std::string &Expected,      // Expected value
           std::string &LoLimit,       // Low limit value
           std::string &HiLimit,       // High limit value
           const std::string &CondDef, // condition default value
           const std::string &ExDef,   // Expect default value
           const std::string &LoDef,   // Low default value
           const std::string &HiDef);  // High default value
    /// @}


    /// \name GetPWLTaskLimits Get Task (Test) Limits with piece-wise linear interpolation.
    /// The following Limits methods calculate the Expected, LoLimit and HiLimit based on an XVal, based on the XML Limits and Parameters.
    /// See Example code in below.
    /// The following functions return test limits for use when datalogging;
    /// that is, for making the pass/fail decision.
    /// \param Name         - // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
    /// \param XVal         - // Get Limit at XVal 
    /// \param Expected     - expected or target measurement value
    /// \param LoLimit      - low limit returned value
    /// \param HiLimit      - high limit returned value
    /// \param ExDef        - default expected value (if no value found in XML)
    /// \param LoDef        - default low value (if no value found in XML)
    /// \param HiDef        - default high value (if no value found in XML)
    /// \return             - \a true if success
    /// @{
    static bool GetPWLTaskLimits(     // will return true if found.  Uses Limits WITH Conditions.
                            const std::string &BaseLimitName,  // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
                            const double XVal,             // Get Limit at XVal 
                            double &Expected,               // Expected value
                            double &LoLimit,                // Low limit returned value
                            double &HiLimit,                // High limit returned value
                            const double ExDef,            // Expect default value
                            const double LoDef,            // Low default value
                            const double HiDef) ;     // High default value 
    /// @}

    // Example code for GetPWLTaskLimits()


    /*
    // EX:1 - GetPWLTaskLimits example.  Uses Limits WITH Conditions.
       <Limits Name="GainPoints_LIM1">
            <Type>Float</Type>
            <Condition>+10.0</Condition>
            <Expect>+0.0</Expect           <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-25.0</LowLimit>
            <HighLimit>+25.0</HighLimit>
        </Limits>
        <Limits Name="GainPoints_LIM2">
            <Type>Float</Type>
            <Condition>+100.0</Condition>
            <Expect>-10.0</Expect>         <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-60.0</LowLimit>
            <HighLimit>+40.0</HighLimit>
        </Limits>
        <Limits Name="GainPoints_LIM3">
            <Type>Float</Type>
            <Condition>+1000.0</Condition>
            <Expect>-50.0</Expect>         <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-150.0</LowLimit>
            <HighLimit>+50.0</HighLimit>
        </Limits>
        <Parameter Name="GainPoints_N">
            <Type>Int</Type>
            <Value>3</Value>               <<-----note: N value is the number of Limits
        </Parameter>

    FloatS MyXVal = 5.0;
    bool foundLimit = false;
    StringS baseLimitName = "GainPoints";
    foundLimit = GetPWLTaskLimits( baseLimitName, MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
    if( foundLimit==true)
        cout << "MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
    else
        cout << "Limit not Found: BaseName = " << baseLimitName << endl;
    */


    /// \name Get Task Limit Type
    /// Returns the data type for the named limit set.
    /// \param Name         - limit name (not displayed by the datalogger)
    /// \param type         - returns an integer corresponding to the values of UTL::SV_TYPE 
    /// \return             - \a true if success
    static bool GetTaskLimitType (const char *Name, int &type);

    /// \brief Get the Mainstreet loadboard instrument object for the specified \a module
    /// \param module  - IMA module id (0 to 2)
    /// \return        - pointer to the Mainstreet loadboard instrument object (returns null pointer if Mainstreet is not found)
    static LTXC::Core::Instrument *getMainStreet(int module);

    /// \brief Check if the \a fbName fingerboard (identified by name) is installed at the \a slot location on \a mainStreet Mainstreet loadboard
    /// \param mainStreet  - Mainstreet loadboard instrument object
    /// \param slot        - slot location on the Mainstreet loadboard
    /// \param fbName      - fingerboard name
    /// \return            - \a true if the \a fbName fingerboard is detected in the specified \a slot
    static bool rightFingerBoard(LTXC::Core::Instrument *mainStreet, int slot, std::string const &fbName);

    /// \brief Check if any of the fingerboards named in the list are installed at the \a slot location on \a mainStreet Mainstreet loadboard
    /// \param mainStreet  - Mainstreet loadboard instrument object
    /// \param slot        - slot location on the Mainstreet loadboard
    /// \param fbNameList  - list of fingerboard names
    /// \return            - \a true if a matching fingerboard is detected in the specified \a slot
    static bool rightFingerBoard(LTXC::Core::Instrument *mainStreet,
        int slot, std::vector<std::string> const &fbNameList);

    /// \brief hardware-synchronized delay for specified number of microseconds
    /// \param slotNum       - slot location in the tester
    /// \param waitMicroSec  - number of microseconds to wait
    static void microSecDly(int slotNum, int waitMicroSec);
    /// \brief hardware-synchronized delay for specified number of microseconds
    /// \param iPins         - The selected pins in the tester
    /// \param waitMicroSec  - number of microseconds to wait
    static void microSecDly(const utl_IPinML &iPins, int waitMicroSec);

    /// \brief hardware-synchronized delay for specified number of milliseconds
    /// \param slotNum       - slot location in the tester
    /// \param waitMilliSec  - number of milliseconds to wait
    static void milliSecDly(int slotNum, double waitMilliSec);
    /// \brief hardware-synchronized delay for specified number of milliseconds
    /// \param iPins         - The selected pins in the tester
    /// \param waitMilliSec  - number of milliseconds to wait
    static void milliSecDly(const utl_IPinML &iPins, double waitMilliSec);

    /// \brief hardware-synchronized delay for specified number of seconds
    /// \param slotNum       - slot location in the tester
    /// \param waitSec  - number of seconds to wait
    static void secDly(int slotNum, double waitSec);
    /// \brief hardware-synchronized delay for specified number of seconds
    /// \param iPins         - The selected pins in the tester
    /// \param waitSec  - number of seconds to wait
    static void secDly(const utl_IPinML &iPins, double waitSec);

    /// @}
    protected:
    /// @cond DoNotProcess
    static int fingerDashNum;
    /// @endcond DoNotProcess
	
private:
    static void microSecDly(int slotNum, double waitMicroSec){
		// This is used to prevent caller passes in the floating point delay time.
	}
    static void microSecDly(const utl_IPinML &iPins, double waitMicroSec) {
		// This is used to prevent caller passes in the floating point delay time.
	}

};

/// \cond DoNotProcess

} // end of namespace DCVAPI

} // end of namespace LTXC

/// \endcond

/// @}
