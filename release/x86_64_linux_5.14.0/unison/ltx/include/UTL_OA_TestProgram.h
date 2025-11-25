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




    // Datalog filter and enable settings
    enum DATALOG_FILTER
    {
       DATALOG_FILTER_OFF = 0x0,          // Datalog disabled
       DATALOG_FILTER_ON = 0x1,           // Datalog enabled for all events
       DATALOG_FILTER_FAIL = 0x2,         // Datalog enabled for failing events
       DATALOG_FILTER_ON_AND_FAIL = 0x3   // Datalog enabled for all and failing events (OR of multiple columns)
    };

    typedef EnumS<DATALOG_FILTER> DatalogFilterS ;
    typedef EnumM<DATALOG_FILTER> DatalogFilterM ;

    enum PROGRAM_EXECUTION_MODE {
        NORMAL_EXECUTION,        // no inline QA
        ILQA_EXECUTION,          // inline QA
        QA_EXECUTION             // 100% QA
    }; 
    typedef EnumS<PROGRAM_EXECUTION_MODE> ExecutionModeS;

    enum ON_END_SITE_MODE
    {
	// The OnEndSite subflow will be executed for the failing sites after the test block regardless of the ContinueOnFail flag for the block.
	// This is the default behavior.
	IGNORE_CONTINUE_ON_FAIL,

	// The OnEndSite subflow will not be executed for the failing sites after the test block if the ContinueOnFail flag for the block is TRUE.
	BYPASS_IF_CONTINUE_ON_FAIL
    };
    typedef EnumS<ON_END_SITE_MODE> OnEndSiteModeS;

    
    // CLASS DECLARATION ***********************************************************

    class TestProgram : public Object
    {
        public:
            explicit TestProgram( const MagicVar & );
            ~TestProgram();




            static Adapterboard GetActiveAdapterboard();

            static void         SetActiveAdapterboard( const Adapterboard& );


            static BinMap GetActiveBinMap();

            static void   SetActiveBinMap( const BinMap& );


            static Flow GetActiveFlow();

            static void SetActiveFlow( const Flow& );


            static WaferMap GetActiveWaferMap();

            static void     SetActiveWaferMap( const WaferMap& );


            static LimitTable GetActiveLimitTable();

            static void SetActiveLimitTable( const LimitTable& );


            static const StringS GetActiveExternalInterface();

            static void          SetActiveExternalInterface( const StringS &Name );


            static bool ExternalInterfaceValid(const StringS &Name);

            

            static StringS GetActiveEquipmentName();


            static int     GetNumberOfLoadedPatterns();

            static Pattern GetLoadedPattern( int Identifier );


            static int  GetNumberOfSpecs();

            static Spec GetSpec( int Index );


            static StringS1D GetReleasePackages();
            


            static const IntM GetCurrentSerial();

            static const IntM GetFirstSerial();


            static const StringS GetFabIdentifier();

            static const StringS GetNextFabIdentifier();

            static const StringS GetDirectory();


            static const StringS GetDevice();

            static void          SetDevice( const StringS &Name );


            static const StringS GetOperator();

            static void          SetOperator( const StringS &Name );


            static const StringS GetProgramLoadTime();

            static const StringS GetUser();

            static const StringS GetTestProgHeader();

            static const StringS GetTestProgComment();


            static const StringS GetLotDescription();

            static const StringS GetLotIdentifier();

            static void          SetLotIdentifier( const StringS &Name );

            static const StringS GetNextLotIdentifier();

            static const StringS GetSublotIdentifier();

            static void          SetSublotIdentifier( const StringS &Name );

            static const StringS GetNextSublotIdentifier();


            static const IntM GetTotalFailCounts();

            static const IntM GetTotalPassCounts();


            static const StringS GetWaferIdentifier();

            static const StringS GetNextWaferIdentifier();

            static const IntM    GetWaferXCoord();

            static const IntM    GetWaferYCoord();


	    ProgramControl *GetProgramControl();


            static const StringS GetPHIdentifier();

            static void          SetPHIdentifier( const StringS &Name );

            static const StringS GetNextPHIdentifier();


            static const IntS           GetNumberOfDatalog();

            static const DatalogFilterS GetDatalogFilter();

            static const DatalogFilterS GetDatalogFilter( const IntS &Index );

            static void                 SetDatalogFilter( const DatalogFilterS &Filter );

            static void                 SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter );

            static const DatalogFilterS GetDatalogEnable();

            static const DatalogFilterS GetDatalogEnable( const IntS &Index );

	    static const IntS		GetNumberOfFunctionalFails();


	    static const IntS		GetNumberOfScanFails();


	    static const Sites		GetViewableSites();


	    static const StringS  GetLotInfo( const StringS &Field );
	    static void           SetLotInfo( const StringS &Field, const StringS &Value);



            static void SetWaferId(const StringS &WaferId);



            static bool IsLotRetest( );


            static const IntS1D GetRetestBinNumbers( );


      static const StringM  GetPartText();
      static bool           SetPartText( const StringM & PartText );


            static const StringS  GetCurrentLocalTime();

            static const StringS  GetCurrentGMTime();


            static void DefineUnitString(const StringS &UnitName);
            static void DefineUnitString(const StringS &UnitName, const FloatS &Scale);


            static void DefineBaseUnitString(const StringS &UnitName);
            static void DefineBaseUnitString(const StringS &UnitName, const FloatS &Scale);


            static const ExecutionModeS GetProgramExecutionMode();


            static bool IsUnitStringDefined(const StringS &UnitName);


            static void SetOnEndSiteMode(const OnEndSiteModeS &Mode);
            


            static IntS GetNumberOfConfigSections();





            static const StringS GetConfigSectionName(IntS iNdx);



            static const StringS GetSectionHeader(IntS iNdx);



            static IntS GetNumberOfConfigVariables(const StringS SectionName);




            static const StringS GetConfigVariableName(const StringS SectionName, IntS iNdx);




            static const StringS GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar);


            static StringS GetConfigVariableType(const StringS SectionName, const StringS ConfigVar);



            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue);



            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue);



            static bool GetVoltageTransientDetectEnable();



            static bool GetCurrentTransientDetectEnable();

            static bool GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue);


            static void SuspendVirtualTest();


            static void ResumeVirtualTest();

            static bool IsVirtualTestActive();

    };

    // Global TestProgram object, allows user access to TestProgram data without having to declare the object.
    extern TestProgram TestProg;   // Global variable representing runtime

} // namespace UTL

//------------------------------------------------------------------------------

