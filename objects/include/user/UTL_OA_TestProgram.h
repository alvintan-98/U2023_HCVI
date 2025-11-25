////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  TestProgram.h
// Created: Friday January 25, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/25       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include "UnisonVars.h"

class ProgramControl;		// forward reference needed for GetProgramControl method

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ********************************************************
    /** @file
    @brief Defines @ref TestProgramAPIs "TestProgram" object APIs */
	/**
    @defgroup TestProgramAPIs TestProgram
    @{
    @ingroup  ObjectAccess

    The TestProg object is a global object of type TestProgram,
    instantiated by the system software. TestProg contains information
    about the environment and settings under which the program has been
    loaded and run. Many of the settings here can also be set using the
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_OperatorTool">Operator Tool</a>.

    More information on the settings can be found in the help on
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Objects_and_Expressions&topic=section_TestProgDataExpressions">TestProgData Expressions</a>.

	*/
    /** @} */
    /** @defgroup ActiveObjectAPI Active Object APIs
        @ingroup TestProgramAPIs */
    /** @defgroup DatalogSettingAPI Datalog and Summary Settings Access APIs
        @{ 
        @ingroup TestProgramAPIs
	*/
    /// Datalog filter and enable settings
    enum DATALOG_FILTER
    {
       DATALOG_FILTER_OFF = 0x0,          ///< Datalog disabled
       DATALOG_FILTER_ON = 0x1,           ///< Datalog enabled for all events
       DATALOG_FILTER_FAIL = 0x2,         ///< Datalog enabled for failing events
       DATALOG_FILTER_ON_AND_FAIL = 0x3   ///< Datalog enabled for all and failing events (OR of multiple columns)
    };

    typedef EnumS<DATALOG_FILTER> DatalogFilterS ;
    typedef EnumM<DATALOG_FILTER> DatalogFilterM ;

    enum PROGRAM_EXECUTION_MODE {
        NORMAL_EXECUTION,        ///< no inline QA
        ILQA_EXECUTION,          ///< inline QA
        QA_EXECUTION             ///< 100% QA
    }; 
    typedef EnumS<PROGRAM_EXECUTION_MODE> ExecutionModeS;

    enum ON_END_SITE_MODE
    {
	/// The OnEndSite subflow will be executed for the failing sites after the test block regardless of the ContinueOnFail flag for the block.
	/// This is the default behavior.
	IGNORE_CONTINUE_ON_FAIL,

	/// The OnEndSite subflow will not be executed for the failing sites after the test block if the ContinueOnFail flag for the block is TRUE.
	BYPASS_IF_CONTINUE_ON_FAIL
    };
    typedef EnumS<ON_END_SITE_MODE> OnEndSiteModeS;
    /** @} */

    
    // CLASS DECLARATION ***********************************************************

    /** @brief %Object used for global object selection in the user program */
    class TestProgram : public Object
    {
        public:
            explicit TestProgram( const MagicVar & );
            ~TestProgram();

	        /**
            @addtogroup TestProgramAPIs TestProgram
            @{
            @ingroup  ObjectAccess
	        */
            /** @addtogroup ActiveObjectAPI 
                @{ 

                These APIs allow set or get of test program active objects.
                @note For some objects, the active object must be set before
                test program OnLoad execution, to allow pins and patterns
                to resolve correctly. These objects can be set using a Program
                Configuration FunctionCall.
                */
            /**
            @par Synopsis
            
            - Adapterboard myAdapterboard = TestProg.GetActiveAdapterboard ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Object reference to the active Adapterboard. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveAdapterboard method is used to query the active Adapterboard
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
Adapterboard map1 = TestProg.GetActiveAdapterboard ();
            @endcode
            
            @par See Also
            
            -  Adapterboard - various services.
            -  SetActiveAdapterboard() - set the active Adapterboard.
            */
            static Adapterboard GetActiveAdapterboard();
            /**
            @par Synopsis
            
            - TestProg.SetActiveAdapterboard (Adapterboard);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Adapterboard Adapterboard }
                 @cell{ I }
                 @cell{ Valid Adapterboard object reference. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveAdapterboard method is used to assign the active Adapterboard
            for the program. The method can only be called from
            the OnLoad and OnBeginLot Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Adapterboard }
                 @cell{ Adapterboard object reference to set as the active Adapterboard.
                        If this object is already set as the active Adapterboard\,
                        the call will be ignored. If the parameter is not
                        a valid Adapterboard the method will fault. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveAdapterboard (map1);
            @endcode
            
            @par See Also
            
            -  Adapterboard - various services.
            -  GetActiveAdapterboard() - read the active Adapterboard.
            */
            static void         SetActiveAdapterboard( const Adapterboard& );

            /**
            @par Synopsis
            
            - BinMap myBinMap = TestProg.GetActiveBinMap ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Object reference to the active BinMap. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveBinMap method is used to query the active BinMap
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
BinMap map1 = TestProg.GetActiveBinMap ();
            @endcode
            
            @par See Also
            
            -  BinMap - various services.
            -  SetActiveBinMap() - set the active BinMap.
            */
            static BinMap GetActiveBinMap();
            /**
            @par Synopsis
            
            - TestProg.SetActiveBinMap (BinMap);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ BinMap BinMap }
                 @cell{ I }
                 @cell{ Valid BinMap object reference. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveBinMap method is used to assign the active BinMap
            for the program. The method can only be called from
            the OnLoad, OnBeginLot and OnBinOverflow Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ BinMap }
                 @cell{ BinMap object reference to set as the active BinMap.
                        If this object is already set as the active BinMap\,
                        the call will be ignored. If the parameter is not
                        a valid BinMap the method will fault. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveBinMap (map1);
            @endcode
            
            @par See Also
            
            -  BinMap - various services.
            -  GetActiveBinMap() - read the active BinMap.
            */
            static void   SetActiveBinMap( const BinMap& );

            /**
            @par Synopsis
            
            - Flow myFlow = TestProg.GetActiveFlow ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Object reference to the active Flow. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveFlow method is used to query the active Flow
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
Flow map1 = TestProg.GetActiveFlow ();
            @endcode
            
            @par See Also
            
            -  Flow - various services.
            -  SetActiveFlow() - set the active Flow.
            */
            static Flow GetActiveFlow();
            /**
            @par Synopsis
            
            - TestProg.SetActiveFlow (Flow);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Flow Flow }
                 @cell{ I }
                 @cell{ Valid Flow object reference. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveFlow method is used to assign the active Flow
            for the program. The method can only be called from
            the OnLoad and OnBeginLot Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Flow }
                 @cell{ Flow object reference to set as the active Flow.
                        If this object is already set as the active Flow\,
                        the call will be ignored. If the parameter is not
                        a valid Flow the method will fault. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveFlow (map1);
            @endcode
            
            @par See Also
            
            -  Flow - various services.
            -  GetActiveFlow() - read the active Flow.
            */
            static void SetActiveFlow( const Flow& );

            /**
            @par Synopsis
            
            - WaferMap myWaferMap = TestProg.GetActiveWaferMap ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Object reference to the active WaferMap. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveWaferMap method is used to query the active WaferMap
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
WaferMap map1 = TestProg.GetActiveWaferMap ();
            @endcode
            
            @par See Also
            
            -  WaferMap - various services.
            -  SetActiveWaferMap() - set the active WaferMap.
            */
            static WaferMap GetActiveWaferMap();
            /**
            @par Synopsis
            
            - TestProg.SetActiveWaferMap (Wafer);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ WaferMap Wafer }
                 @cell{ I }
                 @cell{ Valid WaferMap object reference. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveWaferMap method is used to assign the active WaferMap
            for the program. The method can only be called from
            the OnLoad, OnBeginLot and OnWaferStart Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Wafer }
                 @cell{ WaferMap object reference to set as the active WaferMap.
                        If this object is already set as the active WaferMap\,
                        the call will be ignored. If the parameter is not
                        a valid WaferMap the method will fault. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveWaferMap (map1);
            @endcode
            
            @par See Also
            
            -  WaferMap - various services.
            -  GetActiveWaferMap() - read the active WaferMap.
            */
            static void     SetActiveWaferMap( const WaferMap& );

            /**
            @par Synopsis
            
            - LimitTable myLimits = TestProg.GetActiveLimitTable ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ LimitTable object reference or an invalid object if an active LimitTable has not been set yet. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveLimitTable method is used to query the active LimitTable
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
LimitTable limits1 = TestProg.GetActiveLimitTable ();
            @endcode
            
            @par See Also
            
            -  LimitTable - various services.
            -  SetActiveLimitTable() - set the active LimitTable.
            */
            static LimitTable GetActiveLimitTable();
            /**
            @par Synopsis
            
            - TestProg.SetActiveLimitTable (Table);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ LimitTable Table }
                 @cell{ I }
                 @cell{ Valid LimitTable object reference. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveLimitTable method is used to assign the active LimitTable
            for the program. The method can only be called from
            the OnLoad, OnBeginLot and OnWaferStart Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Table }
                 @cell{ LimitTable object reference to set as the active LimitTable.
                        If this object is already set as the active LimitTable\,
                        the call will be ignored. If the parameter is not
                        a valid LimitTable the method will fault. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveLimitTable (QA_limits);
            @endcode
            
            @par See Also
            
            -  LimitTable - various services.
            -  GetActiveLimitTable() - read the active LimitTable.
            */
            static void SetActiveLimitTable( const LimitTable& );

            /**
            @par Synopsis
            
            - StringS myProber = TestProg.GetActiveExternalInterface ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ String name of the active ExternalInterface. }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveExternalInterface method is used to query the active ExternalInterface
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
StringS XIf1 = TestProg.GetActiveExternalInterface ();
            @endcode
            
            @par See Also
            
            -  SetActiveExternalInterface() - set the active ExternalInterface.
            */
            static const StringS GetActiveExternalInterface();
            /**
            @par Synopsis
            
            - TestProg.SetActiveExternalInterface (&Name);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ Valid ExternalInterface name. }
              @endrow
            @endtable
            
            @par Description
            
            The SetActiveExternalInterface method is used to assign the active ExternalInterface
            for the program. This method can only be called during a stage
            called program configuration which is within the body of the OnLoad Flow.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ ExternalInterface name to set as the active ExternalInterface.
                        If this object is already set as the active ExternalInterface\,
                        the call will be ignored. If the parameter is not
                        a valid ExternalInterface name the active ExternalInterface will be reset. }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the active object out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetActiveExternalInterface (map1);
            @endcode
            
            @par See Also
            
            -  GetActiveExternalInterface() - read the active ExternalInterface.
            */
            static void          SetActiveExternalInterface( const StringS &Name );

            /**
            @par Synopsis
            
            - bool myProberValid = TestProg.ExternalInterfaceValid (Name);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ Valid ExternalInterface name. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ true or false. }
              @endrow
            @endtable
            
            @par Description
            
            The ExternalInterfaceValid method will return true if the specified Name
            parameter is the name of a valid External Interface object in the test
            program. This is provided so a name can be verified before calling
            SetActiveExternalInterface.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
if (TestProg.ExternalInterfaceValid (name))
	TestProg.SetActiveExternalInterface(name);
            @endcode
            
            @par See Also
            
            -  SetActiveExternalInterface() - set the active ExternalInterface.
            */
            static bool ExternalInterfaceValid(const StringS &Name);

            
            /**
            @par Synopsis
            
            - StringS TestProg.GetActiveEquipmentName ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ The name of the active equipment or an
                      empty string if there is none }
              @endrow
            @endtable
            
            @par Description
            
            The GetActiveEquipmentName method will return the
            name of the currently active equipment (robot) or an
            empty string if there is no active equipment.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
            StringS activeEquipName =
            TestProg.GetActiveEquipmentName();
            
            @par See Also
            -  GetActiveExternalInterface() - read the active
               ExternalInterface.

            */
            static StringS GetActiveEquipmentName();

	    /**
            @par Synopsis
            
            - int myPatternCount = TestProg.GetNumberOfLoadedPatterns();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ int containing the number of loaded patterns. }
              @endrow
            @endtable
            
            @par Description
            
            GetNumberOfLoadedPatterns is used to query the number of loaded digital patterns
            for the program.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
int pat_count = TestProg.GetNumberOfLoadedPatterns();
            @endcode
            
            @par See Also
            
            -  GetLoadedPattern() - get a reference to a specific pattern
            */
            static int     GetNumberOfLoadedPatterns();
            /**
            @par Synopsis
            
            - Pattern myPattern = TestProg.GetLoadedPattern( int Identifier );
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int Identifier }
                 @cell{ I }
                 @cell{ Number of a specific loaded pattern. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ Object reference to the specific loaded pattern. }
              @endrow
            @endtable
            
            @par Description
            
            Returns an object reference to the specific loaded pattern identified
            by the number.

            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
Pattern my_pat = TestProg.GetLoadedPattern(1);
            @endcode
            
            @par See Also
            
            -  GetNumberOfLoadedPatterns() - get a count of the loaded patterns
            */
            static Pattern GetLoadedPattern( int Identifier );

            /**
            @par Synopsis
            
            - int mySpecCount = TestProg.GetNumberOfSpecs ();
            
            @par Description
            
            The GetNumberOfSpecs method will return the number of Spec objects
            that the Mask overlays upon. If the Mask object overlays upon
            any of the Parameter objects within the Spec object that Spec
            object will be included in this list.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Positive integer or zero representing the number of Spec objects that are affected by this Mask object. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object
            
            @par Example
            
            @code
int num_specs = mask1.GetNumberOfSpecs();
            @endcode
            
            @par See Also
            
            -  GetSpec() - read Spec object referenced by Mask.
            -  Spec - various services.
            */
            static int  GetNumberOfSpecs();
            /**
            @par Synopsis
            
            - Spec mySpec = TestProg.GetSpec (Index);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less
                        than the value returned from the GetNumberOfSpecs method. }
              @endrow
            @endtable
            
            @par Description
            
            The GetSpec method returns a Spec object referenced by the Mask
            object at a specified index. If the Mask object overlays upon
            any of the Parameter objects within the Spec object that Spec
            object will be included in this list.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Spec objects referenced by this Mask object. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Spec object reference or UTL_VOID. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object
            
            - ERR0002 - Invalid parameter
            
            @par Example
            
            @code
int num_specs = mask1.GetNumberOfSpecs();
for (int ii = 0; ii < num_specs; ii++) {
 const Spec spec1 = mask1.GetSpec(ii);
}
            @endcode
            
            @par See Also
            
            -  GetNumberOfSpecs() - return number of Specs referenced by Mask.
            -  Spec - various services.
            */
            static Spec GetSpec( int Index );

            /**
            @par Synopsis
            
            - StringS1D TestProg.GetReleasePackages ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ Names of release packages. }
              @endrow
            @endtable
            
            @par Description
            
            The GetReleasePackages method will return all package names of the active OS. 
            If in the TPRA mode, it will return the names of all component packages of
            the active OS and plugin packages used in the TPRA mode.
                        
            @par Context
            
            No restrictions.
            
            @par Errors
            
            None.
            
            @par Example
            
            @code
StringS1D packages = TestProg.GetReleasePackages();
            @endcode
            @par See Also

            */
            static StringS1D GetReleasePackages();
            /** @} */
            
            /** @addtogroup DatalogSettingAPI
                @{ 
                @ingroup TestProgramAPIs
                        
                These APIs allow access to many of the values which may appear in 
                datalog or summary outputs.
            */
            /**
            @par Synopsis
            
            - IntM myDNum = TestProg.GetCurrentSerial();
            
            @par Description
            
            Returns the device numbers for all sites.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Multisite device numbers }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM dnum = TestProg.GetCurrentSerial();            
            @endcode
            @par See Also
            
            - GetFirstSerial() - get the initial device numbers
            */
            static const IntM GetCurrentSerial();
            /**
            @par Synopsis
            
            - IntM my1stDNum = TestProg.GetFirstSerial();
            
            @par Description
            
            Returns the initial device numbers for all sites.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Multisite starting device numbers }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM dnum = TestProg.GetFirstSerial();            
            @endcode
            @par See Also
            
            -  GetCurrentSerial() - get the current device numbers
            */
            static const IntM GetFirstSerial();

            /**
            @par Synopsis
            
            - StringS myFabID = TestProg.GetFabIdentifier();
            
            @par Description
            
            Returns the Fabrication identifier as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS FabID }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_fabID = TestProg.GetFabIdentifier();
            @endcode
            
            @par See Also
            
            - GetNextFabIdentifier() - next fabrication identifier 
            */
            static const StringS GetFabIdentifier();
            /**
            @par Synopsis
            
            - StringS myNextFabID = TestProg.GetNextFabIdentifier()
            
            @par Description
            
            Returns the next fabrication identifier, as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS next fabrication identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_fabID = TestProg.GetNextFabIdentifier();
            @endcode
            
            @par See Also
            
            -  GetFabIdentifier() - get the current FabID.
            */
            static const StringS GetNextFabIdentifier();
            /**
            @par Synopsis
            
            - StringS myPath = TestProg.GetDirectory();
            
            @par Description
            
            TestProg.GetDirectory returns the directory of the current loaded program.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS containing the path to the currently loaded program }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_path = TestProg.GetDirectory();
            @endcode
            
            */
            static const StringS GetDirectory();

            /**
            @par Synopsis
            
            - StringS myDevice = TestProg.GetDevice();
            
            @par Description
            
            TestProg.GetDevice returns the name of the device under test.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS Device name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS DUT_name = TestProg.GetDevice();
            @endcode
            
            @par See Also
            
            -  SetDevice() - sets the DUT name
            */
            static const StringS GetDevice();
            /**
            @par Synopsis
            
            - TestProg.SetDevice(Name);
            
            @par Description
            
            TestProg.SetDevice sets the name of the device under test.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ StringS Device name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetDevice("NexGenMagic");
            @endcode
            
            @par See Also
            
            -  GetDevice() - gets the DUT name
            */
            static void          SetDevice( const StringS &Name );

            /**
            @par Synopsis
            
            - StringS myOperator = TestProg.GetOperator();
            
            @par Description
            
            GetOperator() returns the StringS operator name.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS operator name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS operator_name = TestProg.GetOperator();
            @endcode
            
            @par See Also
            
            -  SetOperator() - sets the operator name
            */
            static const StringS GetOperator();
            /**
            @par Synopsis
            
            - TestProg.SetOperator(Name );
            
            @par Description
            
            SetOperator() sets the StringS operator name.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ operator name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetOperator("Betty Wont");
            @endcode
            
            @par See Also
            
            -  GetOperator() - gets the operator name
            */
            static void          SetOperator( const StringS &Name );

            /**
            @par Synopsis
            
            - StringS myLoadTime = TestProg.GetProgramLoadTime();
            
            @par Description
            
            Returns a StringS set to the time the program finished loading, for 
            example, "Fri Jul  9 14:15:54 2010".
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS time program was loaded }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS load_time = TestProg.GetProgramLoadTime();
            @endcode
            
            @par See Also
            
            -  GetCurrentLocalTime() - get the time now
            -  GetCurrentGMTime() - get the time now, Greenwich Meridian
            */
            static const StringS GetProgramLoadTime();
            /**
            @par Synopsis
            
            - StringS myUser = TestProg.GetUser();
            
            @par Description
            
            Returns the UNIX login name of the test session owner.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS UNIX login name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS whoami = TestProg.GetUser();
            @endcode
            
            */
            static const StringS GetUser();
            /**
            @par Synopsis
            
            - StringS myHeader = TestProg.GetTestProgHeader();
            
            @par Description
            
            TestProg.GetTestProgHeader returns the test program Comment Header string.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS test program Comment Header }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS prog_comment_hdr = TestProg.GetTestProgHeader();
            @endcode
            
            @par See Also
            
            -  GetTestProgComment() - returns the comment text
            */
            static const StringS GetTestProgHeader();
            /**
            @par Synopsis
            
            - StringS myComment = TestProg.GetTestProgComment();
            
            @par Description
            
            TestProg.GetTestProgComment returns the test program Comment string.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS test program Comment }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS prog_comment = TestProg.GetTestProgComment();
            @endcode
            
            @par See Also
            
            - GetTestProgHeader() - returns the comment header text 
            */
            static const StringS GetTestProgComment();

            /**
            @par Synopsis
            
            - StringS myLot = TestProg.GetLotDescription();
            
            @par Description
            
            Returns the Lot Description string
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS lot description }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_lot_name = TestProg.GetLotDescription();
            @endcode
            
            @par See Also
            
            - GetLotIdentifier() - gets the lot ID
            - SetLotIdentifier() - sets the lot ID
            */
            static const StringS GetLotDescription();
            /**
            @par Synopsis
            
            - StringS myLotID = TestProg.GetLotIdentifier();
            
            @par Description
            
            Returns the lot identifier as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS lot identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_lotid = TestProg.GetLotIdentifier();
            @endcode
            
            @par See Also
            
            -  SetLotIdentifier() - sets the lot ID
            -  GetNextLotIdentifier() - gets the next lot ID
            -  GetLotDescription() - gets the lot description
            */
            static const StringS GetLotIdentifier();
            /**
            @par Synopsis
            
            - TestProg.SetLotIdentifier(Name);
            
            @par Description
            
            Sets the lot identifier name.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ lot identifier name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetLotIdentifier("QA_test_lot");
            @endcode
            
            @par See Also
            
            -  GetLotIdentifier() - gets the lot identifier name
            */
            static void          SetLotIdentifier( const StringS &Name );
            /**
            @par Synopsis
            
            - StringS myNextLotID = TestProg.GetNextLotIdentifier();
            
            @par Description
            
            Returns the next lot identifier, as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS next lot identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_lotid = TestProg.GetNextLotIdentifier();
            @endcode
            
            @par See Also
            
            -  SetLotIdentifier() - sets the lot ID
            -  GetLotIdentifier() - gets the current lot ID
            -  GetLotDescription() - gets the lot description
            */
            static const StringS GetNextLotIdentifier();
            /**
            @par Synopsis
            
            - StringS mySublotID = TestProg.GetSublotIdentifier();
            
            @par Description
            
            Returns the Sublot identifier as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS Sublot identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_sublotid = TestProg.GetSublotIdentifier();
            @endcode
            
            @par See Also
            
            -  SetSublotIdentifier() - sets the sublot ID
            -  GetNextSublotIdentifier() - gets the next sublot ID
            */
            static const StringS GetSublotIdentifier();
            /**
            @par Synopsis
            
            - TestProg.SetSublotIdentifier( Name );
            
            @par Description
            
            Sets the Sublot identifier name.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ Sublot identifier name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetSublotIdentifier("my_sublot_id");
            @endcode
            
            @par See Also
            
            -  GetSublotIdentifier() - gets the Sublot identifier name
            */
            static void          SetSublotIdentifier( const StringS &Name );
            /**
            @par Synopsis
            
            - StringS myNextSublotID = TestProg.GetNextSublotIdentifier();
            
            @par Description
            
            Returns the next Sublot identifier, as a StringS.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS next Sublot identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_sublotid = TestProg.GetNextSublotIdentifier();
            @endcode
            
            @par See Also
            
            -  SetSublotIdentifier() - sets the sublot ID
            -  GetSublotIdentifier() - gets the sublot description
            */
            static const StringS GetNextSublotIdentifier();

            /**
            @par Synopsis
            
            - IntM myFailCount = TestProg.GetTotalFailCounts();
            
            @par Description
            
            GetTotalFailCounts returns the number of failed devices, per site.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntM failed devices\, per site }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM fail_counts = TestProg.GetTotalFailCounts();
            @endcode
            
            @par See Also
            
            - GetTotalPassCounts() - returns the pass count per site 
            */
            static const IntM GetTotalFailCounts();
            /**
            @par Synopsis
            
            - IntM myPassCount = TestProg.GetTotalPassCounts();
            
            @par Description
            
            GetTotalPassCounts returns the number of passed devices, per site.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntM passed devices\, per site }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM pass_counts = TestProg.GetTotalPassCounts();
            @endcode
            
            @par See Also
            
            - GetTotalFailCounts() - returns the fail count per site
            */
            static const IntM GetTotalPassCounts();

            /**
            @par Synopsis
            
            - StringS myWaferID = TestProg.GetWaferIdentifier();
            
            @par Description
            
            Returns the wafer identifier string.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS wafer identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_wafer_name = TestProg.GetWaferIdentifier();
            @endcode
            
            @par See Also
            
            - GetNextWaferIdentifier() - get the name of the next wafer
            */
            static const StringS GetWaferIdentifier();
            /**
            @par Synopsis
            
            - StringS myNextWaferID = TestProg.GetNextWaferIdentifier();
            
            @par Description
            
            Returns the wafer identifier string for the next wafer.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS wafer identifier }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS my_wafer_name = TestProg.GetNextWaferIdentifier();
            @endcode
            
            @par See Also
            
            -  GetWaferIdentifier() - get the name of the current wafer
            */
            static const StringS GetNextWaferIdentifier();
            /**
            @par Synopsis
            
            - IntM myWaferX = TestProg.GetWaferXCoord();
            
            @par Description
            
            GetWaferXCoord returns the die site X-coordinates for the selected sites.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntM die site X-coordinates }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM die_sites_X = TestProg.GetWaferXCoord();
            @endcode
            
            @par See Also
            
            -  GetWaferYCoord() - get the die site Y-coordinates
            */
            static const IntM    GetWaferXCoord();
            /**
            @par Synopsis
            
            - IntM myWaferY = TestProg.GetWaferYCoord();
            
            @par Description
            
            GetWaferYCoord returns the die site Y-coordinates for the selected sites.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntM die site Y-coordinates }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntM die_sites_Y = TestProg.GetWaferYCoord();
            @endcode
            
            @par See Also
            
            -  GetWaferXCoord() - get the die site X-coordinates  
            */
            static const IntM    GetWaferYCoord();

            /**
            @par Synopsis
            
            - ProgramControl *program_pointer = TestProg.GetProgramControl();
            
            @par Description
            
            Returns the session ProgramControl pointer which gives the run-time process
            access to the EVXA features. This method will not include the include files
            needed to use the pointer. In order to use the ProgramControl pointer or
            its associated classes you will have to include the ProgramControl header file:

            @code
            #include <evxa/ProgramControl.hxx>
            @endcode
            
            To get this include rule to compile it is also needed to add the following path 
            to the IncludeFile rule of your ApplicationLibrary for the module:

	    $CUSTOMER_DIR/include

            The ASCII syntax for this operation is:

            __IncludePath = "$CUSTOMER_DIR/include";
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Pointer to session ProgramControl pointer }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
ProgramControl *program_pointer = TestProg.GetProgramControl();
            @endcode
            
            @par See Also
            
            */
	    ProgramControl *GetProgramControl();

            /**
            @par Synopsis
            
            - StringS myPHID = TestProg.GetPHIdentifier();
            
            @par Description
            
            Returns the name of the prober/handler equipment.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS prober/handler name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS phid = TestProg.GetPHIdentifier();
            @endcode
            
            @par See Also
            
            -  SetPHIdentifier() - set the prober/handler name
            -  GetNextPHIdentifier() - get the next prober/handler name
            */
            static const StringS GetPHIdentifier();
            /**
            @par Synopsis
            
            - TestProg.SetPHIdentifier( Name );
            
            @par Description
            
            Sets the name of the prober/handler equipment.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Name }
                 @cell{ I }
                 @cell{ prober/handler name  }
              @endrow
            @endtable
            This sets the TestProgData.PHID expression.<br>
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetPHIdentifier(phid);
            @endcode
            
            @par See Also
            
            -  GetPHIdentifier() - gets the prober/handler name
            */
            static void          SetPHIdentifier( const StringS &Name );
            /**
            @par Synopsis
            
            - StringS myNextPHID = TestProg.GetNextPHIdentifier();
            
            @par Description
            
            Returns the name of the next prober/handler equipment.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS prober/handler name }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS phid = TestProg.GetNextPHIdentifier();
            @endcode
            
            @par See Also
            
            - GetPHIdentifier() - get the current prober/handler name
            - SetPHIdentifier() - set the prober/handler name 
            */
            static const StringS GetNextPHIdentifier();

            /**
            @par Synopsis
            
            - IntS myDlogCount = TestProg.GetNumberOfDatalog();
            
            @par Description
            
            GetNumberOfDatalog returns the number of datalog setups supported,
            currently 10 columns.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntS number of datalog setups }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntS num_dlog_cols = TestProg.GetNumberOfDatalog();
            @endcode
            
            */
            static const IntS           GetNumberOfDatalog();
            /**
            @par Synopsis
            
            - DatalogFilterS myDlogFilter = TestProg.GetDatalogFilter();
            
            @par Description
            
            GetDatalogFilter returns the default datalog filter setting, 
            of type #DATALOG_FILTER.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ DatalogFilterS default datalog filter }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
DatalogFilterS default_dlog_filter = TestProg.GetDatalogFilter();
            @endcode
            
            @par See Also
            
            - GetDatalogFilter( const IntS &Index ) - get the datalog filter 
                    setting by column of datalog setup
            - SetDatalogFilter() - set the default datalog filter 
            - SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter ) - set the datalog filter 
                    by column of datalog setup
            */
            static const DatalogFilterS GetDatalogFilter();
            /**
            @par Synopsis
            
            - DatalogFilterS myDlogFilter = TestProg.GetDatalogFilter( Index );
            
            @par Description
            
            Get the datalog filter setting by column of datalog setup.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS &Index }
                 @cell{ I }
                 @cell{ Index to denote which column of datalog setup }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ DatalogFilterS datalog filter setting }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
DatalogFilterS my_dlog_filter = TestProg.GetDatalogFilter(1);
            @endcode
            
            @par See Also
            
            - GetDatalogFilter() - get the default datalog filter 
            - SetDatalogFilter() - set the default datalog filter 
            - SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter ) - set the datalog filter 
                    by column of datalog setup
            */
            static const DatalogFilterS GetDatalogFilter( const IntS &Index );
            /**
            @par Synopsis
            
            - TestProg.SetDatalogFilter( Filter );
            
            @par Description
            
            Set the default datalog filter, to one of #DATALOG_FILTER.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DatalogFilterS &Filter }
                 @cell{ I }
                 @cell{ default datalog filter setting }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetDatalogFilter(#DATALOG_FILTER_OFF);
            @endcode
            
            @par See Also
            
            - GetDatalogFilter() - get the default datalog filter 
            - GetDatalogFilter( const IntS &Index ) - get the datalog filter 
                    setting by column of datalog setup
            - SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter ) - set the datalog filter 
                    by column of datalog setup
            */
            static void                 SetDatalogFilter( const DatalogFilterS &Filter );
            /**
            @par Synopsis
            
            - TestProg.SetDatalogFilter( Index, Filter );
            
            @par Description
            
            Set the datalog filter for a particular datalog setup column, to one of #DATALOG_FILTER.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS &Index }
                 @cell{ I }
                 @cell{ chooses which column of datalog setup to change }
              @endrow
              @startrow
                 @cell{ DatalogFilterS &Filter }
                 @cell{ I }
                 @cell{ datalog filter setting }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetDatalogFilter(1, #DATALOG_FILTER_OFF);
            @endcode
            
            @par See Also
            
            - GetDatalogFilter - get the default datalog filter 
            - GetDatalogFilter( const IntS &Index ) - get the datalog filter 
                    setting by column of datalog setup
            - SetDatalogFilter - set the default datalog filter 
            */
            static void                 SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter );
            /**
            @par Synopsis
            
            - DatalogFilterS myDlogEnable = TestProg.GetDatalogEnable();
            
            @par Description
            
            GetDatalogEnable returns the default datalog Enable setting, 
            of type #DATALOG_FILTER.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ DatalogFilterS default datalog Enable }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
DatalogFilterS default_dlog_enable = TestProg.GetDatalogEnable();
            @endcode
            
            @par See Also
            
            - GetDatalogEnable( const IntS &Index ) - get the datalog enable
                    setting by column of datalog setup
            */
            static const DatalogFilterS GetDatalogEnable();
            /**
            @par Synopsis
            
            - DatalogFilterS myDlogEnable = TestProg.GetDatalogEnable( Index );
            
            @par Description
            
            Returns whether the datalog is on for the selected datalog column.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS &Index }
                 @cell{ I }
                 @cell{ chooses the datalog setup column }
              @endrow
               @startrow
                 @cell{ Return DatalogFilterS }
                 @cell{ O }
                 @cell{ datalog enable setting }
              @endrow
           @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
DatalogFilterS dlog_setting = TestProg.GetDatalogEnable(1);
            @endcode
            
            @par See Also
            
            -  GetDatalogEnable() - gets the default enable setting
            */
            static const DatalogFilterS GetDatalogEnable( const IntS &Index );
            /**
            @par Synopsis
            
            - IntS myFailCount = TestProg.GetNumberOfFunctionalFails();
            
            @par Description
            
            The datalog can be set up to limit the number of functional fails
            that are recorded in a functional test record. GetNumberOfFunctionalFails
            returns this fail limit.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntS datalog functional fails limit }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntS max_fails = TestProg.GetNumberOfFunctionalFails();
            @endcode
            
            */
	    static const IntS		GetNumberOfFunctionalFails();

            /**
            @par Synopsis
            
            - IntS TestProg.GetNumberOfScanFails();
            
            @par Description
            
            The datalog can be set up to limit the number of scan fails
            that are recorded in a scan test record. GetNumberOfScanFails
            returns this fail limit.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntS datalog scan fails limit }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntS max_scan_fails = TestProg.GetNumberOfScanFails();
            @endcode
            
            */
	    static const IntS		GetNumberOfScanFails();

            /**
            @par Synopsis
            
            - Sites mySites = TestProg.GetViewableSites();
            
            @par Description
            
            The GetViewableSites method returns an instance of a Sites class indicating
            the present state of the global Viewable Sites setting, as set in the BinTool. The viewable sites
            are a software construct that is used to tell the debug tools and other
            feedback displays the sites of interest at that point. The end user can
            modify the viewable sites with the various debug tools. The viewable
            sites can only ever be a subset or equal to the present Active sites.
            This method is provided so syntax based debug code can choose to use the 
            viewable sites as an alternative to the active sites.
            
            If the user hasn't changed the Displayable Site, the system
            will return a list of all active sites. If the user chooses
            a different site, then the API returns only that site. To
            use this in a program, always refer to the first site
            returned.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Sites object }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
            SITE displayedSite = *TestProg.GetViewableSites().Begin();

            // or,
            Sites viewable = TestProgram.GetViewableSites();
            for (SiteIter s1 = viewable.Begin(); !s1.End(); ++s1) {
            }
            @endcode
            
            */
	    static const Sites		GetViewableSites();

            /**
            @par Synopsis
            
            - StringS myLotAttr = TestProg.GetLotInfo( Field );
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Field }
                 @cell{ I }
                 @cell{ Field identifier }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Field information }
              @endrow
            @endtable
                      
            - TestProg.SetLotInfo( Field, Value);
              
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Field }
                 @cell{ I }
                 @cell{ Field identifier }
              @endrow
              @startrow
                 @cell{ StringS &Value }
                 @cell{ I }
                 @cell{ Field information }
              @endrow
            @endtable
            
            @par Description
                    
            These routines set and get the lot information StringS for
            the given field of information. 

            There is a set of supported fields defined and in some
            cases initialized by the system. These fields appear in the
            user tools and in the STDF datalog records. These fields
            are also accessible using EVXA access routines.

            Users can also use any arbitrary identifier name as a Field
            name and store a StringS in that field. User-defined fields
            can only be set or retrieved using SetLotInfo and GetLotInfo.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &Field }
                 @cell{ I }
                 @cell{ Field identifier }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Field information }
              @endrow
            @endtable
                      
            The supported Field identifiers are:
                      
            @starttable
              @startrow
                    @cell{ ActiveFlow *}
                    @cell{ ActiveLoadBoard * }
                    @cell{ ActiveWaferMapName * }
                    @cell{ AuxDataFile }
                    @cell{ BurnInTime }
                @endrow
                @startrow
                    @cell{ CardID }
                    @cell{ CardType }
                    @cell{ CommandMode }
                    @cell{ ContactorID }
                    @cell{ ContactorType }
                @endrow
                @startrow
                    @cell{ CustomerHeader }
                    @cell{ DateCode }
                    @cell{ DesignRevision }
                    @cell{ DeviceName }
                    @cell{ DIBType }
                @endrow
                @startrow
                    @cell{ DispCode }
                    @cell{ DlgComment }
                    @cell{ EngineeringLotID }
                    @cell{ ExecDescription }
                    @cell{ ExtEquipmentID }
                @endrow
                @startrow
                    @cell{ ExtEquipmentType }
                    @cell{ FabID }
                    @cell{ FabWaferFrame }
                    @cell{ FabWaferID }
                    @cell{ FileNameRev }
                @endrow
                @startrow
                    @cell{ HandlerType }
                    @cell{ IFCableID }
                    @cell{ IFCableType }
                    @cell{ LaserID }
                    @cell{ LaserType }
                @endrow
                @startrow
                    @cell{ LoadBoardID }
                    @cell{ LoadBoardType }
                    @cell{ LotDescription }
                    @cell{ LotID }
                    @cell{ LotStatus * }
                @endrow
                @startrow
                    @cell{ LotType * }
                    @cell{ OperatorID }
                    @cell{ OperFreq }
                    @cell{ Package }
                    @cell{ PHID }
                @endrow
                @startrow
                    @cell{ ProberHander }
                    @cell{ ProductID }
                    @cell{ ProgramName * }
                    @cell{ ProtectionCode }
                    @cell{ ROMCode }
                @endrow
                @startrow
                    @cell{ Shift }
                    @cell{ StartTime * }
                    @cell{ SubLotID }
                    @cell{ SummaryComment }
                    @cell{ SummaryHeader }
                @endrow
                @startrow
                    @cell{ Supervisor }
                    @cell{ SystemName * }
                    @cell{ TargetName * }
                    @cell{ TesterName }
                    @cell{ TesterSerNum }
                @endrow
                @startrow
                    @cell{ TesterType * }
                    @cell{ TestFacility }
                    @cell{ TestFloor }
                    @cell{ TestHead * }
                    @cell{ TestMode }
                @endrow
                @startrow
                    @cell{ TestPhase }
                    @cell{ TestProgFileName * }
                    @cell{ TestSetup }
                    @cell{ TestSpecName }
                    @cell{ TestSpecRev }
                @endrow
                @startrow
                    @cell{ TestTemp }
                    @cell{ UserName * }
                    @cell{ UserText }
                    @cell{ WaferID }
                    @cell{ WaferMask }
                @endrow
                @startrow
                    @cell{ WaferUserDesc }
                    @cell{  }
                    @cell{  }
                    @cell{  }
                    @cell{  }
                @endrow
            @endtable * indicates Fields which are initialized by the system.
            
	    ExecDescription gets the TestProgData.ExecDesc expression.<br>
	    ExtEquipmentID gets the TestProgData.ExtEquipId expression.<br>
	    ExtEquipmentType gets the TestProgData.ExtEquipType expression.<br>
	    HandlerType gets the TestProgData.HandlerType expression.<br>
	    LotDescription gets the TestProgData.LotDesc expression.<br>
            PHID and ProberHandler get the TestProgData.PHID expression.<br>
	    
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetLotInfo("my data", "123abc"); // user field "my data"
cout << "Active Flow is " << TestProg.GetLotInfo("ActiveFlow") << "\n";
cout << "my data is " << TestProg.GetLotInfo("my data") << "\n";
            @endcode
            
            */
	    static const StringS  GetLotInfo( const StringS &Field );
            /** See @ref GetLotInfo() */
	    static void           SetLotInfo( const StringS &Field, const StringS &Value);


            /**
            @par Synopsis
            
            - TestProg.SetWaferId( WaferId );
            
            @par Description
            
            Set the Wafer ID string.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS &WaferId }
                 @cell{ I }
                 @cell{ wafer Id string }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
TestProg.SetWaferId("W12345");
            @endcode
            */
            static void SetWaferId(const StringS &WaferId);


            /**
            @par Synopsis
            
            - bool retest = TestProg.IsLotRetest();
            
            @par Description
            
            Returns true if the user is retesting the current lot and false if this is
            the original test of the lot. 
            It is common that a lot is retested due to process or questionable results. 
            Sometimes the retest is immediately after the lot is tested or sometimes the
            lot is tested later with another touch down to the DUTs. In either case the 
            LotID becomes redundant in the stream of binary datalog information. In STDFv4 
            the expected behavior is to identify a retested lot with an RDR record that 
            contains a set of hardware bins that were retested. Additional information about
            the retest is stored in the LotStatus field of the LotInformation.
            The lot retest flag is set as part of the external setup using EVXA. This flag 
            is automatically reset at the end of the EndOfLot event after the final summary 
            is completed.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ If Lot is being retested, true. Otherwise false. }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
if (TestProg.IsLotRetest()) {
}
            @endcode
            
            @par See Also
            - GetLotInfo - get lot information
            - GetRetestBinNumbers - get HW bin numbers retested
            
            */
            static bool IsLotRetest( );

            /**
            @par Synopsis
            
            - Bins = TestProg.GetRetestBinNumbers();
            
            @par Description
            
            Returns an array of HW bin numbers that are being retested by the current lot.
            It is common that a lot is retested due to process or questionable results. 
            Sometimes the retest is immediately after the lot is tested or sometimes the
            lot is tested later with another touch down to the DUTs. In either case the 
            LotID becomes redundant in the stream of binary datalog information. In STDFv4 
            the expected behavior is to identify a retested lot with an RDR record that 
            contains a set of hardware bins that were retested. Additional information about
            the retest is stored in the LotStatus field of the LotInformation.
            The lot retest bin array is set externally using EVXA. The bins can be defined
            as integer bin numbers or as Bin names. This interface will resolve the Bin names
            to integer HW bin numbers upon the call.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntS1D variable containing HW bin numbers }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
IntS1D hw_bin_numbers = TestProg.GetRetestBinNumbers();
            @endcode
            
            @par See Also
            - GetLotInfo - get lot information
            - IsLotRetest - is the current lot being retested
            
            */
            static const IntS1D GetRetestBinNumbers( );

            /**
            @par Synopsis
            
            - StringM partText = TestProg.GetPartText();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return StringM }
                 @cell{ O }
                 @cell{ Per site part text }
              @endrow
            @endtable
                      
            - TestProg.SetLotInfo(Text);
              
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringM Text }
                 @cell{ I }
                 @cell{ Per site part text }
              @endrow
            @endtable
            
            @par Description

            These routines set and get the part text lot information using
            StringM to allow multi-site PartText values.
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringM val;
val[SITE_1] = "123abc";
val[SITE_2] = "456def";
TestProg.SetPartText(val);
StringM partText = TestProg.GetPartText();
cout << "Site 1 part text: " << partText[SITE_1] << "\n";
            @endcode

            */
      static const StringM  GetPartText();
            /** See @ref GetPartText() */
      static bool           SetPartText( const StringM & PartText );

            /**
            @par Synopsis
            
            - StringS myTime = TestProg.GetCurrentLocalTime();
            
            @par Description
            
            Returns the current local date and time as a StringS, for example, 
            "Fri Jul  9 17:11:40 2010".

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS local date and time }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS  time_now = TestProg.GetCurrentLocalTime();
            @endcode
            
            @par See Also
            
            - GetCurrentGMTime() - get the Greenwich Meridian time
            */
            static const StringS  GetCurrentLocalTime();
            /**
            @par Synopsis
            
            - StringS myGMT = TestProg.GetCurrentGMTime();
            
            @par Description
            
            Returns the current Greenwich Meridian date and time as a StringS,
            for example,  "Fri Jul  9 17:11:40 2010".

            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS Greenwich Meridian date and time }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
StringS  gm_time_now = TestProg.GetCurrentGMTime();
            @endcode
            
            @par See Also
            
            - GetCurrentLocalTime() - get the time in the local time zone
            */
            static const StringS  GetCurrentGMTime();

            /**
            @par Synopsis

            - TestProg.DefineUnitString (UnitName);
            - TestProg.DefineUnitString (UnitName, Scale);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS UnitName }
                 @cell{ I }
                 @cell{ Valid string composed of 'a'-'z'\,'A'-'Z'\,'0'-'9'\,'/'\,'_' }
              @endrow
              @startrow
                 @cell{ FloatS Scale }
                 @cell{ I }
                 @cell{ Any number except zero. }
              @endrow
            @endtable

            @par Description

            The DefineUnitString method is used to define a user specific
            unit string to the system software to be used for parsing user
            string values for the Float variables, datalog, and the expression processor.

            The DefineUnitString method is used to individually define units and any scaling
            variations of the unit. For example if a unit called gram is introduced, usage of
            ugram (micro gram) will not automatically be understood. See the DefineBaseUnitString
            method to define all the scaling unit variations automatically.

            The Scale parameter should represent the scaled value. For example, if the scale for
            gram is 1.0 the scale for ugram should be 1.0e-6 and the scale for kgram should be
            set as 1.0e3. This example scale ratio is not required, just supplied as a typical
            example. The user limits are flexible enough to define alternative scaling characters.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ UnitName }
                 @cell{ User defined unit string. Must start and finish with an alpha character. }
              @endrow
              @startrow
                 @cell{ Scale }
                 @cell{ Value to be multiplied with parsed value for storage into the variable. }
              @endrow
            @endtable

            @par Restrictions
                      
            An error is popped if the same unit string is defined more than once with different
            scaled values. This configuration is best used in the OnLoad flow.
                      
            @par Errors

            - ERR0002 Invalid parameter.

            @par Example
            
			Suppose we are making a risetime measurement which we want
            to datalog as a slew rate in V/us. We define the unit string as:
            @code
			TestProg.DefineUnitString( "V/us", 1000000);
            @endcode
            Our measurement is <br>
            (V<sub>TMU_CMPH</sub> - V<sub>TMU_CMPL</sub>) / T<sub>TMU_MEAS</sub> <br>
            If our comparators are 2.8V apart and we measure a risetime of
            1.4us, the slew rate is <br>
            2.8V/1.4us = 2000000V/s = 2V/us <br>
            With our unit string defined we can datalog this directly:
            @code
            Slew = 2.8V / TimeMeas;
            DLOG.Value(MyPin, Slew, LowLim, HighLim, "V/us", "slew rate test");
            @endcode
            The values in the datalog are correctly divided by 1000000 and
            have the units "V/us" applied.
                    
           
            */
            static void DefineUnitString(const StringS &UnitName);
            /** See @ref DefineUnitString() */
            static void DefineUnitString(const StringS &UnitName, const FloatS &Scale);

            /**
            @par Synopsis

            - TestProg.DefineBaseUnitString (UnitName);
            - TestProg.DefineBaseUnitString (UnitName, Scale);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS UnitName }
                 @cell{ I }
                 @cell{ Valid string composed of 'a'-'z'\,'A'-'Z'\,'0'-'9'\,'/'\,'_' }
              @endrow
              @startrow
                 @cell{ FloatS Scale }
                 @cell{ I }
                 @cell{ Any number except zero. }
              @endrow
            @endtable

            @par Description

            The DefineBaseUnitString method is used to define a user specific
            unit string and all its unit scaling variations to the system software to be 
            used for parsing user string values for the Float variables, datalog, and the 
            expression processor.

            The DefineBaseUnitString method will create the specified base unit and the
            following unit scaling variations. If a specified scale is supplied, the scaling
            variations will be multiplied by the specified scale of the base unit.

            @starttable 
              @startrow
                 @header{ Scale Character }
                 @header{ Multiplier }
                 @header{ Comment }
              @endrow
              @startrow
                 @cell{ a }
                 @cell{ 1e-18 }
              @endrow
              @startrow
                 @cell{ f }
                 @cell{ 1e-15 }
              @endrow
              @startrow
                 @cell{ p }
                 @cell{ 1e-12 }
              @endrow
              @startrow
                 @cell{ n }
                 @cell{ 1e-9 }
              @endrow
              @startrow
                 @cell{ u }
                 @cell{ 1e-6 }
              @endrow
              @startrow
                 @cell{ m }
                 @cell{ 1e-3 }
              @endrow
              @startrow
                 @cell{ k }
                 @cell{ 1e3 }
              @endrow
              @startrow
                 @cell{ K }
                 @cell{ 1e3 }
                 @cell{ Legacy version of k }
              @endrow
              @startrow
                 @cell{ M }
                 @cell{ 1e6 }
              @endrow
              @startrow
                 @cell{ G }
                 @cell{ 1e9 }
              @endrow
              @startrow
                 @cell{ T }
                 @cell{ 1e12 }
              @endrow
              @startrow
                 @cell{ P }
                 @cell{ 1e15 }
              @endrow
              @startrow
                 @cell{ E }
                 @cell{ 1e18 }
              @endrow
            @endtable

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ UnitName }
                 @cell{ User defined unit string. Must start and finish with an alpha character. }
              @endrow
              @startrow
                 @cell{ Scale }
                 @cell{ Value to be multiplied with parsed value for storage into the variable. }
              @endrow
            @endtable

            @par Restrictions
                      
            An error is popped if the same unit string is defined more than once.
            For that reason this API is best used in the OnLoad flow.
                      
            @par Errors

            - ERR0002 Invalid parameter.

            @par Example
            It should be noted that the automatic scaling variations will only be applied
            to the numerator when using the slash character. If scaling characters on the
            denominator is required, use the DefineUnitString method and put in each variation
            directly.
            @code
			TestProg.DefineBaseUnitString( "gram" );
            @endcode
            
            */
            static void DefineBaseUnitString(const StringS &UnitName);
            /** See @ref DefineBaseUnitString() */
            static void DefineBaseUnitString(const StringS &UnitName, const FloatS &Scale);

            /**
            @par Synopsis
            
            - ExecutionModeS TestProg.GetProgramExecutionMode();
            
            @par Description
            
            GetProgramExecutionMode returns the program execution mode
            setting, of type #PROGRAM_EXECUTION_MODE. The selection for
            normal, Inline QA, or 100% QA execution is typically set in
            the Operator Tool.

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ ExecutionModeS execution mode }
              @endrow
            @endtable
            
            @par Errors
            
            None
            
            @par Example
            
            @code
ExecutionModeS executionMode = TestProg.GetProgramExecutionMode();
            @endcode
                    
            @sa
            - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">Test Tool section on Inline QA</a>.
            - @ref RunTimeCache::GetCurrentExecutionMode() "RunTime.GetCurrentExecutionMode()" - detect the mode a test is currently running in.

            */
            static const ExecutionModeS GetProgramExecutionMode();

            /**
            @par Synopsis

            - TestProg.IsUnitStringDefined (UnitName);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS UnitName }
                 @cell{ Valid string composed of 'a'-'z'\,'A'-'Z'\,'0'-'9'\,'/'\,'_' }
              @endrow
            @endtable

            @par Description

            The IsUnitStringDefined method is used to determine if a 
            UnitName has already been defined. 

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ UnitName }
                 @cell{ User defined unit string. Must start and finish with an alpha character. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ True or false. }
              @endrow
            @endtable
                      
            @par Errors

            - ERR0002 Invalid parameter.

            @par Example
            
            @code
            TestProg.DefineUnitString("bit"); 
            if (!TestProg.IsUnitStringDefined("bit")) 
                TestProg.DefineUnitString("bit"); 
            @endcode
            */
            static bool IsUnitStringDefined(const StringS &UnitName);

            /**
            @par Synopsis
            
            - TestProg.SetOnEndSiteMode( Mode );
            
            @par Description
            
            The SetOnEndSiteMode method is used to change the default mode of execution
            for the OnEndSite subflow. The method can only be called from
            the OnLoad and OnBeginLot flows.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ OnEndSiteModeS &Mode }
                 @cell{ I }
                 @cell{ OnEndSite mode of execution setting }
              @endrow
            @endtable
            
            @par Context
            
            This method can only be called during program configuration.
            Any attempt to update the mode out of this context will be considered a fault.
            
            @par Errors
            
            - ERR0011 - Called out of context.
            
            @par Example
            
            @code
TestProg.SetOnEndSiteMode(BYPASS_IF_CONTINUE_ON_FAIL);
            @endcode
            
            */
            static void SetOnEndSiteMode(const OnEndSiteModeS &Mode);
            /** @} */
            
            /** @addtogroup OptionsAPI Option File Access APIs
                @{ 
                @ingroup TestProgramAPIs
                
                These APIs allow read and write acces to the fields in the 
                options.cfg and local.cfg options files. These files control
                site-wide access to controls used within Unison, or user
                controls can be added. 
                        
                Options files consist of named sections defined within
                brackets, for example [production_controls].
                Following the section header, settings are defined as
                @code variable = value @endcode
                for example,
                @code
                [production_controls]
                enable_cal_expired_check = false
                @endcode
                        */
            /**
            @par Synopsis
            
            - static IntS numberSections = TestProg.GetNumberOfConfigSections();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return IntS }
                 @cell{ O }
                 @cell{ Number of section }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the number of sections both in the /opt/ltx/site/options.cfg and local_options.cfg.
            
            @par Errors
            
            None
            
            @par Example
            
            @code

            IntS secNumber = TestProg.GetNumberOfConfigSections();
            @endcode
            
            @par See Also
            
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static IntS GetNumberOfConfigSections();



            /**
            @par Synopsis
            
            - static const StringS sectionName = TestProg.GetConfigSectionName(Index);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS Index }
                 @cell{ I }
                 @cell{ Section index }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Section name }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the section name by the given index. The sections are stored in the /opt/ltx/site/options.cfg and local_options.cfg. The Index is valid within 0 and (GetNumberOfConfigSections() - 1) range.

            The section has the following format:

            [datalog]  

            or

            [datalog] "Datalog settings"

            [datalog] is section name

            "Datalog settings" is section header.

            If the section header is omitted in the configuration file, the section name is used as a section header.
            
            @par Errors
            
            None
            
            @par Example
            
            @code

            StringS sectionName = TestProg.GetConfigSectionName(i);
            cout << "Section name is " << sectionName << endl;
            // case [datalog]
            datalog

            // case [datalog] "Datalog settings"
            datalog
            
            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */

            static const StringS GetConfigSectionName(IntS iNdx);


            /**
            @par Synopsis
            
            - static const StringS sectionHeader = TestProg.GetSectionHeader(Index);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS Index }
                 @cell{ I }
                 @cell{ Section index }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Section header }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the section header by the given index. 

            The sections are stored in the /opt/ltx/site/options.cfg and local_options.cfg. The Index is valid within 0 and (GetNumberOfConfigSections() - 1) range.

            The section has one of the following formats (example):

                [datalog]  

            or

                [datalog] "Datalog settings".

            [datalog] is section name

            "Datalog settings" is section header.

       	    If the section header is omitted in the configuration file, the section name is used as a section header.
            
            @par Errors
            
            None
            
            @par Example
            
            @code

            StringS sectionHeader = TestProg.GetSectionHeader(i);
            cout << "Section header is " << sectionHeader << endl;
            // case [datalog]
            datalog

            // case [datalog] "Datalog settings"
            "Datalog settings"

            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static const StringS GetSectionHeader(IntS iNdx);


            /**
            @par Synopsis
            
            - static IntS numberConfVars = TestProg.GetNumberOfConfigVariables(SectionName);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS SectionName }
                 @cell{ O }
                 @cell{ Section name }
              @endrow
               @startrow
                 @cell{ Return IntS }
                 @cell{ O }
                 @cell{ Number of configuration variables }
              @endrow
           @endtable
                      
            @par Description
                    
            This routine gets the number of configuration variables int the given section.
            
            @par Errors
            
            None
            
            @par Example
            
            @code

            IntS ConfVarNm = TestProg.GetNumberOfConfigVariables(sectionName);
            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static IntS GetNumberOfConfigVariables(const StringS SectionName);



            /**
            @par Synopsis
            
            - static const StringS confVarName = TestProg.GetConfigVariableName(SectionName, Index);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ IntS Index }
                 @cell{ I }
                 @cell{ Configuration variable index }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Configuration variable name }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the configuration variable name by the given section name and index of the configuration variable in the given section. 

            The Index is valid within 0 and (GetNumberOfConfigVariables(SectionName) - 1) range.

            The configuration variable has one of the following formats (example):

                 verify_bin = false  

            or

                 "Verify Bin" verify_bin = false

            'verify_bin' is configuration variable name

            "Datalog settings" is configuration variable header.

            If the configuration variable header is omitted in the configuration file, the configuration variable name is used as a configuration variable header.
	    
            @par Errors
            
            None
            
            @par Example
            
            @code

            StringS configVarName = TestProg.GetConfigVariableName(sectionName, i);
            cout << "Configuration variable name is " << configVarName << endl;
            // case 'verify_bin'
            verify_bin

            // case '"Verify Bin" verify_bin'
            verify_bin
            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            
            */
            static const StringS GetConfigVariableName(const StringS SectionName, IntS iNdx);



            /**
            @par Synopsis
            
            - static const StringS confVarHeader = TestProg.GetConfigVariableHeader(SectionName, ConfigVar);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ const StringS ConfigVar }
                 @cell{ I }
                 @cell{ Configuration variable name }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ O }
                 @cell{ Configuration variable header }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the configuration variable header by the given section name and the configuration variable name in the given section. 

            The configuration variable has one of the following formats (example):

                 verify_bin = false  

            or

                 "Verify Bin" verify_bin = false

            'verify_bin' is configuration variable name

            "Datalog settings" is configuration variable header.

	    If the configuration variable header is omitted in the configuration file, the configuration variable name is used as a configuration variable header.
            
            @par Errors
            
            None
            
            @par Example
            
            @code

            StringS configVarHeader = TestProg.GetConfigVariableHeader(sectionName, configVarName);

            cout << "Configuration variable header is " << configVarHeader << endl;

            // case 'verify_bin'

            verify_bin

            // case '"Verify Bin" verify_bin'

            "Verify Bin"
            
            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);

            /**
            @par Synopsis
            
            - static StringS confVarType = TestProg.GetConfigVariableType(SectionName, ConfigVar);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ const StringS ConfigVar }
                 @cell{ I }
                 @cell{ Configuration variable name }
              @endrow
              @startrow
                 @cell{ const StringS }
                 @cell{ I }
                 @cell{ Configuration variable type }
              @endrow
            @endtable
                      
            @par Description
                    
            This routine gets the configuration variable type for the given configuration variable ConfigVar of the section SectionName. 

            Configuration variable type can be one of the following strings:

               - "string"

               - "int"

               - "bool"

            @par Errors
            
            None
            
            @par Example
            
            @code

            if (TestProg.GetConfigVariableType(SectionName, ConfigVar) == "string")
            {
                cout << ConfigVariable is a string" << endl;
            }

            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);


            /**
            @par Synopsis
            
            - static bool status = TestProg.GetConfigVariableValue(SectionName, ConfigVar, StringValue);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ const StringS ConfigVar }
                 @cell{ I }
                 @cell{ Configuration variable name }
              @endrow
              @startrow
                 @cell{ StringS& StringValue }
                 @cell{ O }
                 @cell{ Configuration variable value }
              @endrow
              @startrow
                 @cell{ Return bool }
                 @cell{ O }
                 @cell{ Execution status }
              @endrow
            @endtable
                      
            @par Description
            
            This routine gets the configuration variable value of type StringS for the given configuration variable ConfigVar of the section SectionName and on success true is returned.         

            @par Errors
            
            None
            
            @par Example
            
            @code

            StringS StringValue;
            if (TestProg.GetConfigVariableValue(SectionName, ConfigVar, StringValue))
            {
                cout << "GetConfigVariableValue() executed successfully and returned the value " << StringValue << endl;
            }

            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);


            /**
            @par Synopsis
            
            - static bool status = TestProg.GetConfigVariableValue(SectionName, ConfigVar, intValue);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ const StringS ConfigVar }
                 @cell{ I }
                 @cell{ Configuration variable name }
              @endrow
              @startrow
                 @cell{ IntS& intValue }
                 @cell{ O }
                 @cell{ Configuration variable value }
              @endrow
              @startrow
                 @cell{ Return bool }
                 @cell{ O }
                 @cell{ Execution status }
              @endrow
            @endtable
                      
            @par Description
            
            This routine gets the configuration variable value of type IntS for the given configuration variable ConfigVar of the section SectionName and on success true is returned.         

            @par Errors
            
            None
            
            @par Example
            
            @code

            IntS intValue;
            if (TestProg.GetConfigVariableValue(SectionName, ConfigVar, intValue))
            {
                cout << "GetConfigVariableValue() executed successfully and returned the value " << intValue << endl;
            }

            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);
            */
            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);


            /**
            @par Synopsis

            - static bool isVoltageTD = TestProg.GetVoltageTransientDetectEnable();

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return bool }
                 @cell{ O }
                 @cell{ true or false. }
              @endrow
            @endtable

            @par Description

            This routine returns true if voltage transient detect is enabled from the Optool Performance Panel or from the EVXA program control interface.

            @par Errors

            None

            @par Example

            @code

            bool boolValue = TestProg.GetVoltageTransientDetectEnable();
            cout << "GetVoltageTransientDetectEnable() returned the value " << boolValue << endl;

            @endcode

            @par See Also

            - static bool GetCurrentTransientDetectEnable();
            */
            static bool GetVoltageTransientDetectEnable();


            /**
            @par Synopsis

            - static bool isVoltageTD = TestProg.GetCurrentTransientDetectEnable();

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return bool }
                 @cell{ O }
                 @cell{ true or false. }
              @endrow
            @endtable

            @par Description

            This routine returns true if current transient detect is enabled from the Optool Performance Panel or from the EVXA program control interface.

            @par Errors

            None

            @par Example

            @code

            bool boolValue = TestProg.GetCurrentTransientDetectEnable();
            cout << "GetCurrentTransientDetectEnable() returned the value " << boolValue << endl;

            @endcode

            @par See Also

            - static bool GetVoltageTransientDetectEnable();
            */
            static bool GetCurrentTransientDetectEnable();
            /**
            @par Synopsis
            
            - static bool status = TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ I/O }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const StringS SectionName }
                 @cell{ I }
                 @cell{ Section name }
              @endrow
              @startrow
                 @cell{ const StringS ConfigVar }
                 @cell{ I }
                 @cell{ Configuration variable name }
              @endrow
              @startrow
                 @cell{ bool& bValue }
                 @cell{ O }
                 @cell{ Configuration variable value }
              @endrow
              @startrow
                 @cell{ Return bool }
                 @cell{ O }
                 @cell{ Execution status }
              @endrow
            @endtable
                      
            @par Description
            
            This routine gets the configuration variable value of type bool for the given configuration variable ConfigVar of the section SectionName and on success true is returned.         

            @par Errors
            
            None
            
            @par Example
            
            @code

            bool bValue;
            if (TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue))
            {
                cout << "GetConfigVariableValue() executed successfully and returned the value " << bValue << endl;
            }

            @endcode
            
            @par See Also
            
            - static IntS GetNumberOfConfigSections();
            - static const StringS GetConfigSectionName(IntS Index);
            - static const StringS GetSectionHeader(IntS Index);
            - static IntS GetNumberOfConfigVariables(const StringS SectionName);
            - static const StringS GetConfigVariableName(const StringS SectionName, IntS Index);
            - static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);
            - static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);
            - static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);
            */
            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);

            /**
            @par Synopsis
            
            - TestProg.SuspendVirtualTest();
            
            @par Description
            
            The SuspendVirtualTest method instructs the virtual test drivers to
            temporarily suspend the virtual test simulation. This allows the user
            to selective simulate portions of the program.
            The method has no effect if virtual test has not been enabled from Launcher.
            
            @par Example
            
            @code
            TestProg.SuspendVirtualTest();
            @endcode
            
            @par See Also
            
            -  ResumeVirtualTest() - resume Virtual Test execution
            -  IsVirtualTestActive() - indicates if Virtual Test is enabled and active
            */
            static void SuspendVirtualTest();

            /**
            @par Synopsis
            
            - TestProg.ResumeVirtualTest();
            
            @par Description
            
            The ResumeVirtualTest method instructs the virtual test drivers to
            resume the virtual test simulation after a suspension with the 
            SuspendVirtualtest method. This allows the user to selective simulate 
            portions of the program.
            The method has no effect if virtual test has not been enabled from Launcher.
            
            @par Example
            
            @code
            TestProg.SuspendVirtualTest();
            @endcode
            
            @par See Also
            
            -  SuspendVirtualTest() - suspend Virtual Test execution
            -  IsVirtualTestActive() - indicates if Virtual Test is enabled and active
            */
            static void ResumeVirtualTest();
            /**
            @par Synopsis
            
            - TestProg.IsVirtualTestActive();
            
            @par Description
            
            The IsVirtualTestActive method returns a value indicative of whether Virtual Test
            is enabled and active or not. It returns false if this functionality has not been enabled 
            in Launcher. The return value also depends on the state of the Virtual Test
            engine controlled by the SuspendVirtualtest and ResumeVirtualtest APIs.
            
            @par Example
            
            @code
            bool vt_enable = TestProg.IsVirtualTestActive();
            @endcode
            
            @par See Also
            
            -  SuspendVirtualTest() - suspend Virtual Test execution
            -  ResumeVirtualTest() - resume Virtual Test execution
            */
            static bool IsVirtualTestActive();

            /** @} */
        /** @} */
    };

    /// Global TestProgram object, allows user access to TestProgram data without having to declare the object.
    extern TestProgram TestProg;   // Global variable representing runtime

} // namespace UTL

//------------------------------------------------------------------------------

