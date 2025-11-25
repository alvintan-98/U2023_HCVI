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

#include <UnisonInclude.h>		// Driver developers get all applications capabilities as well
#include <string>
#include <set>
#include <vector>
#include "dev/UTL_BaseWrapper.h"
#include "dev/UTLCommonDigitalSupport.h"


/// @file
/// @brief Defines Various Model Support services
/// @defgroup ModelSupportClasses Various Model Support services
/// @ingroup ModelSupport
/// @par Description
/// The Model Support API is provided to provide the driver developer with ability to integrate with the
/// Unison user model objects. The feature is provided as events that are sent to the physical drivers and
/// a set of APIs for the driver to use to interface with the use model objects. The events are implemented
/// as a set of physical driver properties that are called by the use model objects to do tasks such as 
/// allocate, resolve, load, and execute. Each use model object is supplied as an addition API beyond the
/// user level syntax called object access. The user level syntax is provided in the Unison release and is
/// used by the application users. The Model Support layer is provided in the 3rd party interface.
/// @{

/// @par
/// The UTL_GetInfrastructureID function will allocate a dirty bit for each PinGroup. This step is needed so
/// instruments with different hardware legacy can co-exist in the same tester. Each instrument usage that
/// loads PinGroups into the hardware in a unique way will need to allocate it's own Infrastructure ID.
/// See the @ref ms500 overview for an example.
unsigned int UTL_GetInfrastructureID(const std::string &systemName);

/// @par
/// The UTL_ModelPinGroupDirty function will check the PinGroup associated with the specified PinGroup Identfier
/// to see if the dirty bit at the specified Infrastructure ID location is set. If so, that dirty bit will be
/// reset and the function will return true. If the PinGroup has not changed since the last time called the
/// function will return false.  See the @ref ms500 overview for an example.
bool UTL_ModelPinGroupDirty(int Pgid, int IFID);

        // get the generic driver name given the physical hardware type
        // which selects which instance to match (there can be more than one)
        // returns true if found
/// @par
/// The UTL_GetGenericDriverName function will return the name of the Generic driver that the specified hardware
/// type supports. It is possible for a single hardware type to support multiple Generic drivers so the function
/// allows the user to increment the which parameter and iterate until the function returns false.
bool UTL_GetGenericDriverName (int hwtype_id, std::string &generic_name, int which = 0);

/// @cond DoNotProcess
// Convert BIST controller data into Bit Map information.
void UTL_ProcessMemoryBISTData(const UTL::DigitalBISTDataStruct& Data, 
			  UTL::BitMap& Map, 
			  const UTL::CollectModeS& CollectMode, 
			  const UTL::StringS& FrameDescriptor, 
			  const UTL::UnsignedS& MemoryNumber,
			  UTL::DigitalMemoryResultM& Result);
/// @endcond

// ***************************************************************************** 

#if !defined(STAND_ALONE)
#include "dev/UTLWaveformSupport.h"
#include "dev/UTLPatternSupport.h"
#include "dev/UTL_BaseWrapper.h"
#include "dev/UTLPatSetupSupport.h"
#include "dev/UTLBurstSupport.h"
#include "UnisonObjects.h"
#include "UnisonVars.h"
#include "dev/PinSupport.h"
#include "dev/UTL_LevelsSupport.h"
#include "dev/UTLSyncReferenceSupport.h"
#else
#include "dev/UTLPatternSupport.h"
#endif

// ***************************************************************************** 

enum UTL_MasterClockUsage {
    UTL_MC_T0Used = 0x1,
    UTL_MC_Cx_SyncUsed = 0x2,
    UTL_MC_Cx_ASyncUsed = 0x4,
    UTL_MC_AllUsage = (UTL_MC_T0Used | UTL_MC_Cx_SyncUsed | UTL_MC_Cx_ASyncUsed)
};

enum UTL_PatternGeneratorLoopCounterStyle
{
    UTL_PatternGeneratorLoopCounterStyle_A, // CounterIDs ignored, counter stack (DMDx)
    UTL_PatternGeneratorLoopCounterStyle_B  // CounterIDs used, subroutine stack on counter 1 (XS)
};
// ***************************************************************************** 

/// @cond DoNotProcess
class UTLCalibration : public UTLBaseWrapper {
     public:
         UTLCalibration();
         UTLCalibration(unsigned int id);
         UTLCalibration(const UTLCalibration &);
         ~UTLCalibration();
         UTLCalibration &operator = (const UTLCalibration &);

					// get the name of the calibration object
	const UTL::StringS GetObjectName() const;
					// set Calibration object to use Focused Cal - will transfer Reserved to Local ID
	int SetToFocusCal();
					// set Calibration object to standard cal - will transfer Standard  to Local ID
	void SetToStandardCal();
					// return true if Calibration object is assigned to standard cal either by object or by global flag
	bool IsStandardCal() const;
					// Get calibration id reserved for this object (will only be standard ID on the Standard object)
	unsigned int GetReservedCalID() const;
					// Get calibration id presently assigned to object (can be assigned to standard ID)
	unsigned int GetLocalCalID() const;
					// Get user defined file name
	UTL::StringS GetFileName() const;
					// Get calibration transition levels, will return -100.0 if not defined for resource
  	double GetVref2Vih(int resource) const;
  	double GetVref2Vil(int resource) const;
  	double GetVih2Vref(int resource) const;
  	double GetVil2Vref(int resource) const;
  	double GetVih2Vil(int resource) const;
  	double GetVil2Vih(int resource) const;
					// Get path to local calibration files
	static UTL::StringS GetCalFilePath();
					// lookup calibration object base off name	
	static UTLCalibration GetCalibration(const UTL::StringS &CalObjName);
                                        // prompt user to remove the DUT from the socket for calibration
        static bool NotifyToRemoveDUT();
    private:
};
/// @endcond

// ***************************************************************************** 

/// @brief Model Support extension of the FlowNode object.
/// @par
/// The UTLFlowNode object extends the API of the Unison FlowNode object.
class UTLFlowNode : public UTLBaseWrapper {
     public:
         UTLFlowNode();
         UTLFlowNode(unsigned int id);
         UTLFlowNode(const UTLFlowNode &);
         ~UTLFlowNode();
         UTLFlowNode &operator = (const UTLFlowNode &);

/// @cond DoNotProcess
					// get the calibration object assigned to FlowNode
	UTLCalibration GetCalibrationObject() const;
/// @endcond
					// get unique Category/Mask/Calibration ID for FlowNode
/// @par
/// The GetValueContext method will return a unique number representing the combination
/// of the Category and Mask assignment of the FlowNode. This number is provided for index
/// lookup of the context of the FlowNode.
	int GetValueContext() const;
					// returns the Active FlowNode's ID
/// @par
/// The GetActiveFlowNodeID static method returns the unsigned int UTLFlowNode identifier for
/// the currently active FlowNode. This value changes dynamically during Flow execution.
	static unsigned int GetActiveFlowNodeID();

/// @cond DoNotProcess
					// returns the Active FlowNode's Calibration ID
	static unsigned int GetActiveCalibrationID();
/// @endcond
    private:
};

// ***************************************************************************** 
// Driver specific expression support

/// @brief Model Support extension of the Expression object.
/// @par
/// The UTLExpressionSupport object extends the API of the Unison FlowNode object. It is possible
/// that a driver will need to create intermediate Expressions based off user Expressions. These
/// services give the driver developer that capability.
class UTLExpressionSupport {
    public:
				// allocate an expression and return a handle to it
/// @par
/// The AllocateExpression method will allocate an Expression object and return an identifier that
/// is basically a handle to that Expression. This is used as a safe way to cache Expression objects
/// that are associated with the system software libraries. 
	static int AllocateExpression();
				// delete an expression by its allocation handle
/// @par
/// The DeleteExpression method deletes an expression that was allocated by the AllocateExpression
/// method based on the specified handle.
	static bool DeleteExpression(int  expr_handle);
				// change an expression by its allocation handle
/// @par
/// The ChangeExpression method will change the expression specified by the handle. The string is
/// expected to be valid Expression syntax. The method will return false if any errors are encountered
/// when parsing and resolving the string.
	static bool ChangeExpression(int expr_handle, const char *str);
				// get an expression by its allocation handle
/// @par
/// The GetExpression method returns an Expression object based on the specified handle.
	static const UTL::Expression GetExpression(int expr_handle);
				// get an expression name - used for formatting expressions
/// @par
/// The GetExpressionName method returns the name of the specified expression. It is possible
/// that this method will return NULL if the specified expression is anonymous. If valid the returned
/// name can be used to reference this Expression in creating a string for another Expression.
	static const char *GetExpressionName(const UTL::Expression &expression);
	
/// @par
/// The following set of methods are used to create a custom expression function for use in
/// the Hardware Cell List features of the Levels, PinType, and PatternSetup (WFCompiler)
/// Support objects. This is not valid for general expression functions because it is not
/// supported in the GUI tools.
/// The caller reports a callback function using the AllocateCallbackFunction method below. The
/// function must be of type driver_expr_func_type. The AllocateCallbackFunction method will return
/// an integer handle to be used for changing an expression input string to call back
/// the allocated function.
/// The callback function is fed an array of parameters which all resolve to floating point values.
/// It is possible to pass 32 bit integers through the floating point values. The site number will
/// either be NO_SITES (if all parameters are single site) or it will be a valid site number (if
/// any of the parameters are multisite) to which the function will be called for each Active site.
/// The Expression interface expects the Expression type to be the same for each of the parameters
/// and will make the return type the same as the parameters. You can mitigate this my multiplying
/// or dividing by the type. For example, to change a user Expression from seconds to scalar you
/// would divide the name of the user Expression (as returned from GetExpressionName above) by
/// 1s (one second) which will make the input to your Expression function be scalar. You could
/// change a scalar user expression into seconds by multiplying by 1s. The reason that the return
/// value takes on the type of the parameters is to allow you to control what the return type is
/// so this Expression could be fed into another Expression (call GetExpressionName on this
/// Expression).
/// This functionality is very powerful but it is not trivial. If you do not understand how
/// Expressions work it is recommended that you consult with one of the technologists.
	typedef double (*driver_expr_func_ptr)(UTL::SITE site, const std::vector<double> &values);

/// @par
/// Allocate an Expression callback function and return a handle to the function. If any error
/// occurs the returned handle will be negative.	
	static int AllocateCallbackFunction(int hardware_type, driver_expr_func_ptr func_ptr);

/// @par
/// The ChangeExpression method will change the expression specified by the expression handle and
/// the callback function handle. The string is expected to be valid Expression syntax. The method 
/// will return false if any errors are encountered when parsing and resolving the string. The
/// string should be a list of parameters that are delimited by commas. This method will fill
/// in the rest of the structure of the string.
	static bool ChangeExpression(int expr_handle, int function_handle, const char *str);
    private:
};

// ***************************************************************************** 
// Driver specific TestProg support

/// @brief Model Support extension of the TestProgram object.
/// @par
/// The UTLTestProgSupport is an extension of the TestProgram object which is a global object with
/// a single instance. This object does not have instances and all of it's methods are defined as
/// static methods.
class UTLTestProgSupport {
public:
				// teach the system about a variable master clock solution in the infrastructure
/// @par
/// The SetMasterClock method is provided so the infrastructure can teach the master clock resolver the capabilities
/// of the master clock. This call is typcally made by the Phisical SYSTEM driver. The Diamondx and X-Series infrastructures
/// support variable master clock but the Diamond infrastructure does not. 
    static void SetMasterClock(long double max_frequency, long double min_frequency, long double resolution);
				// teach the system about a digital instruments use of the variable master clock
/// @par
/// The SetPeriodResolution method is provided so the instruments that connected to the variable master clock can
/// specify their resolution. The information is specified as dividers on the master clock period. The span_ticks
/// parameter specifies the number of vernier steps within a single master clock period. The real_ticks parameter
/// specifies the effective resolution of the instrument. The fastest_period_ticks parameter specifies the minimum
/// number of span_ticks that the instrument can support. The error parameter tells the resolver how much error is
/// acceptable to accumulate over a 24 hour period.
/// If your Digital Type has more than a single hardware type that it supports, add the additional hardware types
/// in the hwtype2 - hwtype4 fields. This is needed because the PatternSetup will report its pins which will then
/// be used to filter which Digital Types are used for the Master Clock computation.
    static void SetPeriodResolution(int hwtype, unsigned int span_ticks, unsigned int real_ticks, unsigned int fastest_period_ticks, long double error, int hwtype2 = -1, int hwtype3 = -1, int hwtype4 = -1);
/// The SetPeriodUsage method is provided so the effect of the MasterClock on the various period sources can be
/// defined for each driver. By default only the T0 period will be enabled. If the instrument has an alternative
/// clock period generator it needs to add those flags to this call. If any driver used on a PatternSetup requires
/// the alternative clock to be slaved to the MasterClock, that behavior will be setup by the system. Otherwise
/// exactly what is programmed will be passed onto the driver and it will be responsible for setting resolution
/// and checking range.
    static void SetPeriodUsage(int hwtype, UTL_MasterClockUsage usage);
				// will return true if infrastructure supports variable master clock
/// @par
/// The IsVariableMasterClockUsed method returns true if the infrastructure supports the variable master clock feature.
    static bool IsVariableMasterClockUsed();
				// return currently active master clock value in Hz
/// @par
/// The system software tracks the master clock setting and provides it upon request via the GetActiveMasterClock method.
    static long double GetActiveMasterClock();
				// return currently active master clock period ratio for scaling markers and period
/// @par
/// The GetActivePeriodRatio returns a number that represents the ratio between the default master clock period and the
/// present master clock period. This value will will be a number equal to or greater than one.
    static long double GetActivePeriodRatio();
				// return currently active master clock frequency ratio for scaling
/// @par
/// The GetActiveFrequencyRatio returns a number that represents the ratio between the default master clock frequency and the
/// present master clock frequency. This value will will be a number equal to or less than one.
    static long double GetActiveFrequencyRatio();

/// @cond DoNotProcess
    static int GetFLMYResource ();
    static void UpdateSystemSupportsConcurrentExec (bool flag);

// support for datalogging of pattern load
    static int GetPatternsLoaded( void );
    static int GetTotalPatterns( void );
    static int GetTotalPatternSize( void );
    static void IncrPatternsLoaded( void );
    static void IncrPatternLoadedSize( int amtLoaded );
    static double GetPatternsPercentLoaded( void );
    static bool isFirstExec();
    static bool hasUserControlEnabled( const std::string &user_control );
/// @par
/// datalogging will log per-pin information if set
    static bool GetFuncDlogPinsEnable();
/// datalogging will log Scan test information if set
    static bool GetScanDlogEnable();
/// datalogging will log extended functional characters if set
    static bool GetEnhancedCharEnable();
/// @endcond

/// @par
/// The GetProgramContext method will return a list of objects that represent the current context of the
/// runtime execution. The list of objects will contain at least Flow, SubFlow, and FlowNode objects.
    static UTL::ObjectSL GetProgramContext();
				// return ID for Active Digital (PatternSetup)
/// @par
/// The GetActiveDigitalID method will return the identfier for the currently active PatternSetup object.
    static unsigned int GetActiveDigitalID();

/// @par
/// The GetActiveNamespaceID method will return the identfier for the currently active NamespaceId.
    static unsigned int GetActiveNamespaceID();
/// @par
/// The SetLoopCounterStyle method will teach the pattern simulator what kind of loop counters to use
    static void SetLoopCounterStyle (UTL_PatternGeneratorLoopCounterStyle loopCounterStyle);
/// @par
/// The GetDisableAllCompression method will return true if the customer has chosen to disable all
/// compression for the session so they can characterize all timing.
    static bool GetDisableAllCompression();
}; // class UTLTestProgSupport

// ***************************************************************************** 
// Driver specific Runtime support

class UTLRuntimeSupport {
public:
    static void EnableMeasureWaitTime(bool);
    static bool IsMeasureWaitTimeEnabled();
    static void AddWaitTime(double time);
    // GetWaitTime() returns accumulated "Wait Time" when "Measure Wait Time" is enabled; It returns 0 otherwise
    static double GetWaitTime();
    static void ResetWaitTime(); // reset "Wait Time" to 0
    static void SetConnectedSyncRefLoaderId(int);
    static int GetConnectedSyncRefLoaderId();
    static int GetCompatibilityLevel();

    static int GetActiveSection();

/// @par
/// The TestAndCheckoutLicense method will test if the feature and amount are checked out and if not will
/// checkout up to NumLicense of the feature. Returns true if NumLicense count of feature is successfully checked out.
    static bool TestAndCheckoutLicense(const std::string & feature, uint32_t NumLicense = 1);

}; // class UTLRuntimeSupport

// ***************************************************************************** 
// Instrument specific mode support
class UTLInstrumentModes
{
public:
    static void AddInstrumentMode(
            const std::string              &instrumentName, // instrument abbr. name
            const std::set<int>            &hwTypes,        // instrument hardware types
            const std::string              &fieldName,      // field name
            int                             fieldId,        // number to identify field
            const std::string              &fieldTooltip,   // field tooltip
            const std::string              &defaultValue,   // default value
            const std::vector<std::string> &values,         // list of selections
            const std::vector<std::string> &valueTooltips); // selection tooltips

    static bool ParseString(
            const UTL::StringS &str,     // string to parse <instrument>:<field>:<value>
            std::set<int>      &hwTypes, // hardware types or empty if invalid
            int                &field,   // field id or -1 if invalid
            int                &value);  // value index or -1 if invalid

    // returns <instrument>:<field>:<value>
    static UTL::StringS BuildString(
            int hwType, // hardware type
            int field,  // field id
            int value); // value index
};

/// @}
