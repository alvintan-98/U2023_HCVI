////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  TestProgram.cpp
// Created: Friday January 25, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/25       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>
#include <PatternLV.hxx>
#include "EVO_ExtIntf.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <UTLErrorHandler.hxx>
#include <BaseObjSupport.h>
#include <UtlDatalogMethod.h>
#include <UTL_ProgramConfigFlag.h>
#include <UTL_ModelInterface.h>
#include <BasicVarInterface.h>

using namespace std;

namespace {
    // use char [] instead of string for performance
    struct configVarKey {
        configVarKey(const char *sec, const char *var) {
            *section  = 0; strncat(section, sec, 256);
            *variable = 0; strncat(variable, var, 512);
        }

        char section[257];
        char variable[513];
    };

    struct cfgcomp {

        bool operator() (const configVarKey& lhs, const configVarKey& rhs) const {
            int val = strncmp(lhs.section, rhs.section, 256);
            if (val < 0 ) return true;
            if (val > 0 ) return false;
            return strncmp(lhs.variable, rhs.variable, 512) < 0;
        }
    };

    bool                                         configVarDone = false;
    std::map<configVarKey, bool,        cfgcomp> configVarBoolMap;
    std::map<configVarKey, int,         cfgcomp> configVarIntMap;
    std::map<configVarKey, std::string, cfgcomp> configVarStrMap;
    
    void buildConfigVarMap()
    {
        if (configVarDone)
            return;

        configVarDone = true;
        int numSections = EV_CURTP->GetNumberOfConfigSections();
        for (int idx = 0; idx < numSections; ++idx) {
            const char *section = EV_CURTP->GetConfigSectionName(idx);
            int         numVars = EV_CURTP->GetNumberOfConfigVariables(section);
            for (int vidx = 0; vidx < numVars; ++vidx) {
                const char *var = EV_CURTP->GetConfigVariableName(section, vidx);

                char val[1024];
                int  type;
                if (!EV_CURTP->GetConfigVariableValue(section, var, val, type))
                    continue;

                configVarKey key(section, var);
                switch (type) {
                    case 1: // CONFIG_VARIABLE_TYPE_STRING
                        configVarStrMap[key] = val;
                        break;

                    case 2: // CONFIG_VARIABLE_TYPE_INT
                        configVarIntMap[key] = atoi(val);
                        break;

                    case 3: // CONFIG_VARIABLE_TYPE_BOOL
                    case 4: // CONFIG_VARIABLE_TYPE_BOOL_FORCE
                        configVarBoolMap[key] = (strcmp(val, "false") != 0);
                        break;

                    default:
                        break;
                }
            }
        }
    }
}

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ********************************************************
    
   TestProgram       TestProg = UTL_VOID;

   // GLOBAL VARIABLE DECLARATION *************************************************
    
   // CLASS IMPLEMENTATION ********************************************************

   //--------------------------------------------------------------------------
   TestProgram::TestProgram(const MagicVar & ot)
       : Object(OBJ_TESTPROG,0)
   { UTL_TRACE_OBJECTS_NONCONST();
       HD = utl_ObjHdr::DerivedGetEO( OBJ_TESTPROG );

       utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const TestProgram *)&ot) -> HD);
       HD = utl_ObjHdr::DerivedGetEO( OBJ_TESTPROG );
       hd.EO.MType  = ohd.EO.MType;
       hd.EO.TypeUL = false;
   }
    
   //------------------------------------------------------------------------------
   TestProgram::~TestProgram()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //------------------------------------------------------------------------------
   Adapterboard TestProgram::GetActiveAdapterboard( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP -> GetActiveLoadboard();
      if ( ptr != NULL ) 
      {
         const char* name = ptr -> GetFullName();
         return Adapterboard(name);
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveAdapterboard( const Adapterboard& the_board )
   { UTL_TRACE_OBJECTS_NONCONST();
      DisableProgramConfig dpc; // allow this function to access pinml functions within ProgramConfig
      UTL_ErrorTrace trace( "TestProgram::SetActiveAdapterboard( const Adapterboard& )" );
      if (!EVO_Flow::IsDoingOnLoadFlow() && !EVO_Flow::IsDoingOnBeginLot()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad and OnBeginLot Flows", NULL, __FILE__, __LINE__);
         return;
      }
      PatternSetup setup(RunTime.GetActivePatternSetup());
      if (setup.Valid() && setup.GetName().Length() > 0) {
         BaseSymbol *current_adapt = EV_CURTP -> GetActiveLoadboard();
         bool same_adapt = (current_adapt != NULL) ? the_board.GetName() == current_adapt -> GetName() : false;
         if (same_adapt == false) {
            char buff[1024];
            sprintf(buff, "SetActiveAdapterboard called in a FlowNode with PatternSetup %s defined which is not allowed.", (const char *)setup.GetName());
            UTL_ReportCriticalError(buff);
            return;
         }
      }
      if (the_board.Valid()) {
         utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( ((TestProgram &)the_board).HD);
         BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
         if (ptr != NULL) {
            EV_CURTP -> SetActiveLoadboard( ptr );
            return;
         }
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Adapterboard Parameter", NULL, __FILE__, __LINE__);
   }

   //------------------------------------------------------------------------------
   BinMap TestProgram::GetActiveBinMap( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP -> GetActiveBinMap();
      if ( ptr != NULL ) 
      {
         const char* name = ptr -> GetFullName();
         return BinMap(name);
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveBinMap( const BinMap& the_map )
   { UTL_TRACE_OBJECTS_NONCONST();
      DisableProgramConfig dpc; // allow this function to access pinml functions within ProgramConfig
      UTL_ErrorTrace trace( "TestProgram::SetActiveBinMap( const BinMap& )" );
      if (!EVO_Flow::IsDoingOnLoadFlow() &&
          !EVO_Flow::IsDoingOnBeginLot() && !EVO_Flow::IsDoingOnBinOverflow()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad, OnBeginLot, and OnBinOverflow Flows", NULL, __FILE__, __LINE__);
         return;
      }
      if (the_map.Valid()) {
         utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( ((TestProgram &)the_map).HD );
         BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
         if (ptr != NULL) {
            EV_CURTP -> SetActiveBinMap(ptr);
            return;
         }
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin Map Parameter", NULL, __FILE__, __LINE__ );
   }

   //------------------------------------------------------------------------------
   Flow TestProgram::GetActiveFlow( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP -> GetActiveNewFlow();
      if ( ptr != NULL ) 
      {
         const char* name = ptr -> GetFullName();
         return Flow(name);
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveFlow( const Flow& the_flow )
   { UTL_TRACE_OBJECTS_NONCONST();
      DisableProgramConfig dpc; // allow this function to access pinml functions within ProgramConfig
      UTL_ErrorTrace trace( "TestProgram::SetActiveFlow( const Flow& )" );
      if (!EVO_Flow::IsDoingOnLoadFlow() && !EVO_Flow::IsDoingOnBeginLot()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad and OnBeginLot Flow", NULL, __FILE__, __LINE__);
         return;
      }
      if (the_flow.Valid()) {
         utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( ((TestProgram &)the_flow).HD );
         BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
         if (ptr != NULL) {
            EV_CURTP -> SetActiveNewFlow( ptr );
            EV_CURTP -> SetChangeFlags(EVG_PWT_CHANGE); // flag PWT system dirty
            return;
         }
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Flow Parameter", NULL, __FILE__, __LINE__ );
   }

   //------------------------------------------------------------------------------
   WaferMap TestProgram::GetActiveWaferMap( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP -> GetActiveWaferMap();
      if ( ptr != NULL ) 
      {
         const char* name = ptr -> GetFullName();
         return WaferMap(name);
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveWaferMap( const WaferMap& the_map )
   { UTL_TRACE_OBJECTS_NONCONST();
      DisableProgramConfig dpc; // allow this function to access pinml functions within ProgramConfig
      UTL_ErrorTrace trace( "TestProgram::SetActiveWaferMap( const WaferMap& )" );
      if (!EVO_Flow::IsDoingOnLoadFlow() &&
          !EVO_Flow::IsDoingOnBeginLot() && !EVO_Flow::IsDoingOnWaferStart()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad, OnBeginLot, and OnWaferStart Flows", NULL, __FILE__, __LINE__);
         return;
      }
      if (the_map.Valid()) {
         utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( ((TestProgram &)the_map).HD );
         BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
         if (ptr != NULL) {
            EV_CURTP -> SetActiveWaferMap( ptr );
            return;
	 }
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid WaferMap Parameter", NULL, __FILE__, __LINE__ );
   }

   //------------------------------------------------------------------------------
   LimitTable TestProgram::GetActiveLimitTable()
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP->GetActiveLimitTable();
      return (ptr ? LimitTable(ptr->GetFullName()) : UTL_VOID);
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveLimitTable(const LimitTable& limitTable)
   { UTL_TRACE_OBJECTS_NONCONST();
      DisableProgramConfig dpc; // allow this function to access pinml functions within ProgramConfig
      UTL_ErrorTrace trace("TestProgram::SetActiveLimitTable( const LimitTable& )");
      if (!EVO_Flow::IsDoingOnLoadFlow() &&
          !EVO_Flow::IsDoingOnBeginLot() && !EVO_Flow::IsDoingOnWaferStart()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad, OnBeginLot, and OnWaferStart Flows", NULL, __FILE__, __LINE__);
         return;
      }
      if (limitTable.Valid()) {
         utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(((TestProgram &)limitTable).HD);
         BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
         if (ptr) {
            EV_CURTP->SetActiveLimitTable(ptr);
            return;
         }
      }
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid LimitTable Parameter", NULL, __FILE__, __LINE__);
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetActiveExternalInterface()
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *ptr = EV_CURTP -> GetActiveExtIntf();
      if ( ptr != NULL)
      {
         const char* name = ptr -> GetFullName();
         return StringS(name);
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetActiveExternalInterface( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::SetActiveExternalInterface( const StringS )" );
      if (!EVO_Flow::IsDoingOnLoadFlow()) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad Flow", NULL, __FILE__, __LINE__);
         return;
      }
      if( Name.Valid() )
      {
          BaseSymbol* ptr = (BaseSymbol*)TR_FindSymbol((const char *)Name);
          if (ptr != NULL && ptr->GetType() == EV_EXTINTF)
          {
             EV_CURTP -> SetActiveExtIntf( ptr );
             return;
          }
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid External Interface Parameter",
                       NULL, __FILE__, __LINE__ );
   }

   //------------------------------------------------------------------------------
   bool TestProgram::ExternalInterfaceValid(const StringS &Name)
   { UTL_TRACE_OBJECTS_NONCONST();
      if( Name.Valid() )
      {
          BaseSymbol* ptr = (BaseSymbol*)TR_FindSymbol((const char *)Name);
          if (ptr != NULL && ptr->GetType() == EV_EXTINTF)
             return true;
      }
      return false;
   }


   //------------------------------------------------------------------------------
   StringS TestProgram::GetActiveEquipmentName()
   {
      EVO_ExtIntf* activeInterface = (EVO_ExtIntf*)(EV_CURTP -> GetActiveExtIntf());
      
      if (activeInterface != NULL)
	return activeInterface -> GetRobot();
      return ""; 
   }

   //------------------------------------------------------------------------------
   int TestProgram::GetNumberOfLoadedPatterns( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      int numPat = EV_CURTP -> NumPatternPid();
      if (numPat > 0)
        return numPat - 1;
      else
        return 0;
   }

   //------------------------------------------------------------------------------
   Pattern TestProgram::GetLoadedPattern( int the_index ) 
   { UTL_TRACE_OBJECTS_NONCONST();
      int numPat = GetNumberOfLoadedPatterns();
      if( the_index < 1 || the_index >  numPat)
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter in GetLoadedPattern(): index, %d isn't between 1 and %d", the_index, numPat );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );

         return UTL_VOID;
      }

      BaseStatusObj *obj = EV_CURTP -> GetPatternPid (the_index);
      if (obj != NULL) 
      {
	     ev_type etype = obj -> GetType ();
	     if (etype == EV_PATTERN_LV)
         {
            const char* name = ((PatternLV *)obj) -> GetName ();
            return Pattern(name);
         }
      }

      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   int TestProgram::GetNumberOfSpecs( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      int numSpec = EV_CURTP -> GetNumSpecs();
      if (numSpec > 0)
        return numSpec - 1;
      else
        return 0;
   }

   //------------------------------------------------------------------------------
   Spec TestProgram::GetSpec( int the_index )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::GetSpec( int )" );

      int num_spec = GetNumberOfSpecs();
      if(( the_index < 1 ) || ( the_index > num_spec ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter in GetSpec(): index, %d, isn't" 
                  "between 1 and %d", the_index, num_spec );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Spec* spec_ptr = EV_CURTP -> GetSpec (the_index);
      if( spec_ptr )
      {
         const char* spec_name = spec_ptr->GetFullName();
         return Spec( spec_name );
      }
      return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetCurrentSerial()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetCurSerial(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetFirstSerial()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetFirstSerial(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetFabIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS fabId = EV_CURTP -> GetFabId();
      return fabId;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetNextFabIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS nextFabId = EV_CURTP -> GetNextFabId();
      return nextFabId;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetDirectory()
   { UTL_TRACE_OBJECTS_NONCONST();
       StringS retVal(UTL_VOID);
       std::string str = EV_CURTP -> GetDir();
       size_t loc = str.find_last_of("/");
       if (loc == std::string::npos)
           retVal = str.c_str();
       else
           retVal = str.substr(0,loc+1).c_str();

       return retVal;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetDevice()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS device = EV_CURTP -> GetDevice();
      return device;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetDevice( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      if ( Name.Valid() )
         EV_CURTP -> SetDevice( Name );
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetOperator()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetOperator();
      return temp;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetOperator( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      if ( Name.Valid() )
         EV_CURTP -> SetOperator( Name );
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetProgramLoadTime()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetOpTime();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetUser()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetUser();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetTestProgHeader()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetTPHeader();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetTestProgComment()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetTPComment();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetLotDescription()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetLotDesc();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetLotIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetLotId();
      return temp;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetLotIdentifier( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      if ( Name.Valid() )
         EV_CURTP -> SetLotId( Name );
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetNextLotIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetNextLotId();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetSublotIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetSublotId();
      return temp;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetSublotIdentifier( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      if ( Name.Valid() )
         EV_CURTP -> SetSublotId( Name );
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetNextSublotIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetNextSublotId();
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetTotalFailCounts()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetTotalFail(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetTotalPassCounts()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetTotalPass(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetWaferIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetWaferId();
      return temp;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetNextWaferIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetNextWaferId();
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetWaferXCoord()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetWaferXCoord(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntM TestProgram::GetWaferYCoord()
   { UTL_TRACE_OBJECTS_NONCONST();
      int nsites(0);
      IntM temp(-1);
      const SITE *sites = utl_Sites::GetActiveSites(nsites);
      for (int sn = 0; sn < nsites; sn++)
         temp[sites[sn]] = EV_CURTP -> GetWaferYCoord(sites[sn]); 
      return temp;
   }

   //------------------------------------------------------------------------------
   ProgramControl *TestProgram::GetProgramControl()
   { UTL_TRACE_OBJECTS_NONCONST();
      return EV_CURTP -> GetProgramControlPtr();
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetPHIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetPHId();
      return temp;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetPHIdentifier( const StringS &Name )
   { UTL_TRACE_OBJECTS_NONCONST();
      if ( Name.Valid() )
         EV_CURTP -> SetPHId( Name );
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetNextPHIdentifier()
   { UTL_TRACE_OBJECTS_NONCONST();
      StringS temp = EV_CURTP -> GetNextPHId();
      return temp;
   }

   //------------------------------------------------------------------------------
   const IntS TestProgram::GetNumberOfDatalog()
   { UTL_TRACE_OBJECTS_NONCONST();
      return EV_MAX_DLOG_FUNC; // TODO to return correct number
   }

   //------------------------------------------------------------------------------
   const DatalogFilterS TestProgram::GetDatalogFilter()
   { UTL_TRACE_OBJECTS_NONCONST();
       switch( EV_CURTP -> GetDlogFilter())
       {
          case EV_FILTER_ON: 		return DATALOG_FILTER_ON;
          case EV_FILTER_FAIL_ONLY:	return DATALOG_FILTER_FAIL;
          default:
             break;
       }
       return DATALOG_FILTER_OFF;
   }

   //------------------------------------------------------------------------------
   const DatalogFilterS TestProgram::GetDatalogFilter( const IntS &Index )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::GetDatalogFilter( const IntS )" );
      if ((Index < 0) || (Index >= EV_MAX_DLOG_FUNC))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Datalog Index Number",
                          NULL, __FILE__, __LINE__ );
         return DATALOG_FILTER_OFF;
      }

      switch( EV_CURTP -> GetDLogFilterValue( Index ))
      {
         case EV_FILTER_ON: 		return DATALOG_FILTER_ON;
         case EV_FILTER_FAIL_ONLY:	return DATALOG_FILTER_FAIL;
         default:
            break;
      }
      return DATALOG_FILTER_OFF;
   }

   //------------------------------------------------------------------------------
   const DatalogFilterS TestProgram::GetDatalogEnable()
   { UTL_TRACE_OBJECTS_NONCONST();
       bool is_dlog_on = false, is_fail_only = false;
       UTLDatalogMethod::GetDatalogEnable(is_dlog_on, is_fail_only);
       if (is_dlog_on)
          return (is_fail_only) ? DATALOG_FILTER_ON_AND_FAIL : DATALOG_FILTER_ON;
       return (is_fail_only) ? DATALOG_FILTER_FAIL : DATALOG_FILTER_OFF;
   }

   //------------------------------------------------------------------------------
   const DatalogFilterS TestProgram::GetDatalogEnable( const IntS &Index )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::GetDatalogSetup( const IntS )" );
      if ((Index < 0) || (Index >= EV_MAX_DLOG_FUNC))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Datalog Index Number",
                          NULL, __FILE__, __LINE__ );
         return DATALOG_FILTER_OFF;
      }

      bool is_dlog_on = false, is_fail_only = false;
      UTLDatalogMethod::GetDatalogEnable(is_dlog_on, is_fail_only);
      return (is_dlog_on) ? DATALOG_FILTER_ON : (is_fail_only) ? DATALOG_FILTER_FAIL : DATALOG_FILTER_OFF;
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetDatalogFilter( const DatalogFilterS &Filter )
   { UTL_TRACE_OBJECTS_NONCONST();
      if (Filter.Valid())
      {
          switch(Filter)
          {
             case DATALOG_FILTER_OFF:
                EV_CURTP -> SetDlogFilter( EV_FILTER_OFF );
                break;
             case DATALOG_FILTER_ON:
                EV_CURTP -> SetDlogFilter( EV_FILTER_ON );
                break;
             case DATALOG_FILTER_FAIL:
                EV_CURTP -> SetDlogFilter( EV_FILTER_FAIL_ONLY );
                break;
             default:
                break;
         }
         UTLDatalogMethod::SetupDatalogEnables();
      }
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetDatalogFilter( const IntS &Index, const DatalogFilterS &Filter )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::SetDatalogFilter( const IntS, const DatalogFilterS )" );
      if ((Index < 0) || (Index >= EV_MAX_DLOG_FUNC))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Filter Number",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      if (Filter.Valid())
      {
         switch(Filter)
         {
            case DATALOG_FILTER_OFF:
               EV_CURTP -> SetDLogFilterExpr( Index, "Dlog:FilterOff" );
               break;
            case DATALOG_FILTER_ON:
               EV_CURTP -> SetDLogFilterExpr( Index, "Dlog:FilterOn" );
               break;
            case DATALOG_FILTER_FAIL:
               EV_CURTP -> SetDLogFilterExpr( Index, "Dlog:FailOnly" );
               break;
            default:
               break;
         }
         UTLDatalogMethod::SetupDatalogEnables();
      }
   }

   //------------------------------------------------------------------------------
   const IntS TestProgram::GetNumberOfFunctionalFails()
   { UTL_TRACE_OBJECTS_NONCONST();
      return EV_CURTP -> GetDlgFuncFails();
   }

   //------------------------------------------------------------------------------
   const IntS TestProgram::GetNumberOfScanFails()
   { UTL_TRACE_OBJECTS_NONCONST();
      return EV_CURTP -> GetDlgScanFails();
   }

   //------------------------------------------------------------------------------
   const Sites TestProgram::GetViewableSites()
   { UTL_TRACE_OBJECTS_NONCONST();
      Sites ret;
      ev_SiteIterator Iter(EV_CURTP -> GetViewableSites());
      for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next())
         ret += SITE(site);
      return ret;
   }
   //------------------------------------------------------------------------------

   static struct {
      const char *User;
      const char *Internal;
   } LotInfoTrans[] = {
      { "ProgramName",		"ObjName" },
      { "UserName",		"User" },
      { "TestProgFileName",	"FileName" },
      { "DeviceName",		"Device" },
      { "LotID",		"LotId" },
      { "SubLotID",		"SublotId" },
      { "LotStatus",		"LotStatusTest" },
      { "LotType",		"LotStatusBurn" },
      { "LotDescription",	"LotDesc" },
      { "ProductID",		"ProdId" },
      { "FabID",		"FabId" },
      { "WaferID",		"WaferId" },
      { "StartTime",		"LoadTime" },
      { "LotStartTime", "LotStartTime" },
      { "Shift",		"Shift" },
      { "OperatorID",		"Operator" },
      { "TestHead",		"Head" },
      { "CustomerHeader",	"DlgHeader" },
      { "ActiveFlow",		"ActiveFlowName" },
      { "ActiveLoadBoard",	"ActiveLoadBrdName" },
      { "ProberHander",		"PHID" },
      { "DlgComment",		"DlgComment" },
      { "SummaryHeader",	"SumHeader" },
      { "SummaryComment",	"SumComment" },
      { "TesterName",		"TsName" },
      { "AuxDataFile",		"AuxDataFile" },
      { "CardID",		"CardId" },
      { "CardType",		"CardType" },
      { "CommandMode",		"CommandMode" },
      { "ContactorID",		"ContactorId" },
      { "ContactorType",	"ContactorType" },
      { "DIBType",		"DIBType" },
      { "DateCode",		"DateCode" },
      { "DesignRevision",	"DesignRev" },
      { "DispCode",		"DispCode" },
      { "EngineeringLotID",	"EngrLotId" },
      { "ExecDescription",	"ExecDesc" },
      { "ExtEquipmentID",	"ExtEquipId" },
      { "ExtEquipmentType",	"ExtEquipType" },
      { "FabWaferFrame",	"FabWaferFrame" },
      { "FabWaferID",		"FabWaferId" },
      { "HandlerType",		"HandlerType" },
      { "IFCableID",		"IfCableId" },
      { "IFCableType",		"IfCableType" },
      { "LaserID",		"LaserId" },
      { "LaserType",		"LaserType" },
      { "LoadBoardID",		"LoadBrdId" },
      { "LoadBoardType",	"LoadBrdType" },
      { "OperFreq",		"OperFreq" },
      { "Package",		"Package" },
      { "ProtectionCode",	"ProtectionCode" },
      { "ROMCode",		"RomCode" },
      { "Supervisor",		"Supervisor" },
      { "SystemName",		"SystemName" },
      { "TargetName",		"TargetName" },
      { "TestFacility",		"TestFacility" },
      { "TestFloor",		"TestFloor" },
      { "TestMode",		"TestMode" },
      { "TestPhase",		"TestPhase" },
      { "TestSetup",		"TestSetup" },
      { "TestSpecRev",		"TestSpecRev" },
      { "TestTemp",		"TestTemp" },
      { "UserText",		"UserText" },
      { "WaferMask",		"WaferMask" },
      { "WaferUserDesc",	"WaferUserDesc" },
      { "ActiveWaferMapName",	"ActiveWaferMapName" },
      { "BurnInTime",		"LotBurnInTime" },
      { "TesterType",		"TesterType" },
   };

   static bool GetIntValue(Expr *ee, char * buff, int bsize)
   {
      if ((ee != NULL) && (buff != NULL)) {
         int val = ee -> GetIntValue();
         if (val != TR_NO_INT) {
	    sprintf(buff, "%d", val);
            return true;
         }
      }
      return false;
   }

   static void SetIntValue(Expr *ee, const char *str)
   {
      if ((ee != NULL) && (str != NULL)) {
         int val = atoi(str);
         ee -> Jam(val);
      }
   }

   static struct {
      const char *User;
      const char *Keyword;
   } LotStatusTrans[] = {
       { "New Test", "NewTest" },
       { "Retest", "ReTest" },
       { "Unknown", "UnKnownTest" }
   };

   static bool GetLotStatus(Expr *ee, char * buff, int bsize)
   {
      if ((ee != NULL) && (buff != NULL)) {
         const char *instr = ee -> GetValue(NATURAL_FORMAT);
         if ((instr != NULL) && (*instr != '\0')) {
            for (int ii = 0; ii < sizeof(LotStatusTrans)/sizeof(LotStatusTrans[0]); ii++) {
               if (strcmp(instr, LotStatusTrans[ii].Keyword) == 0) {
                  strcpy(buff, LotStatusTrans[ii].User);
                  return true;
               }
            }
         }
      }
      return false;
   }

   static void SetLotStatus(Expr *ee, const char *str)
   {
      if ((ee != NULL) && (str != NULL)) {
         for (int ii = 0; ii < sizeof(LotStatusTrans)/sizeof(LotStatusTrans[0]); ii++) {
            if (strcmp(str, LotStatusTrans[ii].User) == 0) {
               ee -> JamString(LotStatusTrans[ii].Keyword);
               return;
            }
         }
      }
      ee -> JamString(str);
   }

   static bool GetLotType(Expr *ee, char * buff, int bsize)
   {
      if ((ee != NULL) && (buff != NULL)) {
         int val = ee -> GetIntValue();
         if (val != TR_NO_INT) {
            const char *name = EV_Name_Lot_Burn((EV_LOT_BURN)val);
            if ((name != NULL) && strlen(name)) {
               strcpy(buff, name);
               return true;
            }
         }
      }
      return false;
   }

   static void SetLotType(Expr *ee, const char *str)
   {
      if ((ee != NULL) && (str != NULL)) {
         for (int ii = 0; ii < EV_UNKNOWN_BURN; ii++) {
	     if (strcmp(str, EV_Name_Lot_Burn((EV_LOT_BURN)ii)) == 0) {
                ee -> Jam(ii);
                return;
             }
         }
         ee -> Jam(EV_UNKNOWN_BURN);
      }
   }

   static struct {
      const char *Name;
      bool (*Get)(Expr *, char *, int);
      void (*Set)(Expr *, const char *);
   } LotInfoExceptions[] = {
      { "LotStatus",	GetLotStatus, SetLotStatus },
      { "LotType",	GetLotType, SetLotType },
      { "BurnInTime",	GetIntValue, SetIntValue },
      { "TestHead",	GetIntValue, SetIntValue }
   };

   static map<std::string, std::string> LotFieldLookup;
   static bool LotFieldLookupDone = false;
   static map<std::string, Expr *> LotInfoLookup;
   static map<std::string, int> LotExceptLookup;

   int utl_GetNumLotInfoTrans()
   {
      return sizeof(LotInfoTrans)/sizeof(LotInfoTrans[0]);
   }

   const char *utl_GetLotInfoTrans(int which, bool get_internal)
   {
      if ((which >= 0) && (which < (sizeof(LotInfoTrans)/sizeof(LotInfoTrans[0]))))
         return get_internal? LotInfoTrans[which].Internal : LotInfoTrans[which].User;
      return NULL;
   }

   static void UpdateLotFieldLookup()
   {
      int ii;
      for (ii = 0; ii < (sizeof(LotInfoTrans)/sizeof(LotInfoTrans[0])); ii++)
         LotFieldLookup[LotInfoTrans[ii].User] = LotInfoTrans[ii].Internal;
      for (ii = 0; ii < (sizeof(LotInfoExceptions)/sizeof(LotInfoExceptions[0])); ii++)
         LotExceptLookup[LotInfoExceptions[ii].Name] = ii;
      LotFieldLookupDone = true;
   }

   static const StringS GetRealLotInfo(const char *field, Expr *ee)
   {
      if ((field != NULL) && (ee != NULL)) {
         map<std::string, int>::iterator it1 = LotExceptLookup.find(field);
         if (it1 != LotExceptLookup.end()) {
	    char buff[8192];
            if (LotInfoExceptions[it1 -> second].Get(ee, buff, 8192))
		return buff;
         }
         return ee -> GetValue(NATURAL_FORMAT);
      }
      return "";
   }

   const StringS TestProgram::GetLotInfo( const StringS &Field )
   { UTL_TRACE_OBJECTS_NONCONST();
	if (Field.Valid() && (Field.Length() > 0)) {
	    map<std::string, Expr *>::iterator it1 = LotInfoLookup.find((const char *)Field);
	    if (it1 != LotInfoLookup.end()) {
		Expr *ee = it1 -> second;
		if (ee != NULL)
		    return GetRealLotInfo((const char *)Field, ee);
                return "";
	    }
	    if (LotFieldLookupDone == false)
               UpdateLotFieldLookup();
	    map<std::string, std::string>::iterator it2 = LotFieldLookup.find((const char *)Field);
	    const char *rfield = (it2 != LotFieldLookup.end()) ? it2 -> second.c_str() : (const char *)Field;
	    char buff[8192];
            const char *TPN = EVO_TestProgData::TestProgDataName;
            if ((TPN != NULL) && (rfield != NULL)) {
	       sprintf(buff, "%s.%s", TPN, rfield);
               Expr *ee = BaseSymbol::ExprLookup(buff);
               if (ee != NULL) {
                  LotInfoLookup[(const char *)Field] = ee;
		  return GetRealLotInfo((const char *)Field, ee);
               }
            }
	}
	return "";
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetLotInfo( const StringS &Field, const StringS &Value)
   { UTL_TRACE_OBJECTS_NONCONST();
	if (Field.Valid() && (Field.Length() > 0)) {
	    map<std::string, Expr *>::iterator it1 = LotInfoLookup.find((const char *)Field);
	    if (it1 == LotInfoLookup.end()) {
	       if (LotFieldLookupDone == false)
                  UpdateLotFieldLookup();
               map<std::string, std::string>::iterator it2 = LotFieldLookup.find((const char *)Field);
               const char *rfield = (it2 != LotFieldLookup.end()) ? it2 -> second.c_str() : (const char *)Field;
	       EVO_TestProgData *l_testProgData = (EVO_TestProgData *)EVO_TestProgData::GetTestProgData();
	       Expr *ee = (l_testProgData != NULL) ? l_testProgData -> AddLotExpression(rfield) : NULL;
	       if (ee != NULL) {
		   LotInfoLookup[(const char *)Field] = ee;
                   map<std::string, int>::iterator it3 = LotExceptLookup.find((const char *)Field);
                   if (it3 != LotExceptLookup.end())
                      LotInfoExceptions[it3 -> second].Set(ee, (const char *)Value);
                   else
		      ee -> JamString((const char *)Value);
	       }
	       return;
	    }
	    Expr *ee = it1 -> second;
            if (ee != NULL) {
               map<std::string, int>::iterator it3 = LotExceptLookup.find((const char *)Field);
               if (it3 != LotExceptLookup.end())
                  LotInfoExceptions[it3 -> second].Set(ee, (const char *)Value);
               else
        	  ee -> JamString((const char *)Value);
            }
	}
   }

   //------------------------------------------------------------------------------
   void TestProgram::SetWaferId(const StringS &WaferId)
   { UTL_TRACE_OBJECTS_NONCONST();
       EV_CURTP->SetWaferId((const char *)WaferId);
       EV_CURTP->SetNextWaferId((const char *)WaferId);
   }

   const StringM TestProgram::GetPartText()
   {
      Expr const & expr = EV_CURTP->GetPartTextExpr();
      StringM ret;

      if (!ExprToBasicVar(expr, ret))
         ret = UTL_VOID;

      return ret;
   }

   bool TestProgram::SetPartText(const StringM & PartText)
   {
      Expr & expr = EV_CURTP->GetPartTextExpr();
      return BasicVarToOutputExpr(PartText, expr);
   }

   bool TestProgram::IsLotRetest()
   {
       return EV_CURTP -> GetLotRetest();
   }

   const IntS1D TestProgram::GetRetestBinNumbers()
   {
       const IntArray &hw_bins = EV_CURTP -> GetLotRetestBinNumbers();
       int num_bins = hw_bins.GetSize();
       if (num_bins > 0) {
           IntS1D ret(num_bins);
           for (int ii = 0; ii < num_bins; ii++)
               ret[ii] = hw_bins[ii];
           return ret;
       }
       const Chrptr1dArray &binnames = EV_CURTP -> GetLotRetestBinNames();
       num_bins = binnames.GetSize();
       if (num_bins > 0) {
           std::set<int> hwbin_set;
           for (int ii = 0; ii < num_bins; ii++) {
               const char *binname = binnames[ii].dref();
               if ((binname != NULL) && (*binname != '\0')) {
                   EVO_Bin *bin_obj = (EVO_Bin *)TR_FindSymbol(binname, EV_BIN);
                   if (bin_obj != NULL) {
                       int hwbin = bin_obj -> GetHWBin();
                       if (hwbin >= 0)
                           hwbin_set.insert(hwbin);
                   }
               }
           }
           num_bins = hwbin_set.size();
           if (num_bins > 0) {
               IntS1D ret(num_bins);
               int offs = 0;
               for (auto it1 = hwbin_set.begin(); it1 != hwbin_set.end(); ++it1)
                   ret[offs++] = *it1;
               return ret;
           }
       }
       return UTL_VOID;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetCurrentLocalTime()
   { UTL_TRACE_OBJECTS_NONCONST();
      char buff[8192];
      buff[0] = '\0';
      struct tm res;
      time_t trec = time(NULL);
      (void) asctime_r(localtime_r(&trec, &res), buff);
      buff[strlen(buff) - 1] = '\0';		// there will be <CR> at the end
      return buff;
   }

   //------------------------------------------------------------------------------
   const StringS TestProgram::GetCurrentGMTime()
   { UTL_TRACE_OBJECTS_NONCONST();
      char buff[8192];
      buff[0] = '\0';
      struct tm res;
      time_t trec = time(NULL);
      (void) asctime_r(gmtime_r(&trec, &res), buff);
      buff[strlen(buff) - 1] = '\0';		// there will be <CR> at the end
      return buff;
   }

   //------------------------------------------------------------------------------
   void TestProgram::DefineUnitString(const StringS &str)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace("TestProgram::DefineUnitString(const StringS &)");
      if (!str.Valid())
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Unit String Parameter",
                         NULL, __FILE__, __LINE__);
      else {
         const char *errMsg = EV_CURTP->AddUserDefinedUnit(str);
         if (errMsg) {
            char buf[512];
            sprintf(buf, "Invalid Unit String Parameter: %s", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
         }
      }
   }

   //------------------------------------------------------------------------------
   void TestProgram::DefineUnitString(const StringS &str, const FloatS &scale)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace("TestProgram::DefineUnitString(const StringS &, const FloatS &)");
      if (!scale.Valid() || scale == 0.0)
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Scale Parameter",
                         NULL, __FILE__, __LINE__);
      else if (!str.Valid())
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Unit String Parameter",
                         NULL, __FILE__, __LINE__);
      else {
         const char *errMsg = EV_CURTP->AddUserDefinedUnit(str, scale);
         if (errMsg) {
            char buf[512];
            sprintf(buf, "Invalid Unit String Parameter: %s", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
         }
      }
   }

   //------------------------------------------------------------------------------
   void TestProgram::DefineBaseUnitString(const StringS &str)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace("TestProgram::DefineBaseUnitString(const StringS &)");
      if (!str.Valid())
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Unit String Parameter",
                         NULL, __FILE__, __LINE__);
      else {
         const char *errMsg = EV_CURTP->AddBaseDefinedUnit(str);
         if (errMsg) {
            char buf[512];
            sprintf(buf, "Invalid Unit String Parameter: %s", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
         }
      }
   }

   //------------------------------------------------------------------------------
   void TestProgram::DefineBaseUnitString(const StringS &str, const FloatS &scale)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace("TestProgram::DefineBaseUnitString(const StringS &, const FloatS &)");
      if (!scale.Valid() || scale == 0.0)
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Scale Parameter",
                         NULL, __FILE__, __LINE__);
      else if (!str.Valid())
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Unit String Parameter",
                         NULL, __FILE__, __LINE__);
      else {
         const char *errMsg = EV_CURTP->AddBaseDefinedUnit(str, scale);
         if (errMsg) {
            char buf[512];
            sprintf(buf, "Invalid Unit String Parameter: %s", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
         }
      }
   }

   //------------------------------------------------------------------------------
   const ExecutionModeS TestProgram::GetProgramExecutionMode()
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::GetProgramExecutionMode()" );
      switch (EV_CURTP->GetQAMode()) {
         case EVX_QA_OFF:    return NORMAL_EXECUTION;
         case EVX_QA_INLINE: return ILQA_EXECUTION;
         case EVX_QA_100PCT: return QA_EXECUTION;
      }
      return NORMAL_EXECUTION;
   }

   //------------------------------------------------------------------------------
   bool TestProgram::IsUnitStringDefined(const StringS &str)
   { UTL_TRACE_OBJECTS_NONCONST();
       return EV_CURTP->IsUserDefinedUnit(str);
   }

    IntS TestProgram::GetNumberOfConfigSections()
    { UTL_TRACE_OBJECTS_NONCONST();
        return IntS(EV_CURTP->GetNumberOfConfigSections());
    }

    const StringS TestProgram::GetConfigSectionName(IntS iNdx)
    { UTL_TRACE_OBJECTS_NONCONST();
        return StringS(EV_CURTP->GetConfigSectionName(iNdx.GetScalarValue()));
    }

    const StringS TestProgram::GetSectionHeader(IntS iNdx)
    { UTL_TRACE_OBJECTS_NONCONST();
        return StringS(EV_CURTP->GetSectionHeader(iNdx.GetScalarValue()));
    }

    IntS TestProgram::GetNumberOfConfigVariables(const StringS SectionName)
    { UTL_TRACE_OBJECTS_NONCONST();
        return IntS(EV_CURTP->GetNumberOfConfigVariables(SectionName));
    }

    const StringS TestProgram::GetConfigVariableName(const StringS SectionName, IntS iNdx)
    { UTL_TRACE_OBJECTS_NONCONST();
        return StringS(EV_CURTP->GetConfigVariableName(SectionName, iNdx.GetScalarValue()));
    }

    const StringS TestProgram::GetConfigVariableHeader(const StringS SectionName, const StringS ConfigVar)
    { UTL_TRACE_OBJECTS_NONCONST();
        return StringS(EV_CURTP->GetConfigVariableHeader(SectionName, ConfigVar));
    }

    StringS TestProgram::GetConfigVariableType(const StringS SectionName, const StringS ConfigVar)
    { UTL_TRACE_OBJECTS_NONCONST();
        int iType = EV_CURTP->GetConfigVariableType(SectionName, ConfigVar);
        StringS strType;
        if (iType == 1) //string
        {
            strType = "string";
        }
        else if (iType == 2) //int
        {
            strType = "int";
        }
        else if (iType == 3 || iType == 4) //bool
        {
            strType = "bool";
        }
        return strType;
    }

    bool TestProgram::GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, StringS& StringValue)
    { UTL_TRACE_OBJECTS_NONCONST();
        buildConfigVarMap();
        auto itr = configVarStrMap.find(configVarKey(SectionName, ConfigVar));
        if (itr != configVarStrMap.end()) {
            StringValue = itr->second.c_str();
            return true;
        }
        return false;
    }

    bool TestProgram::GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, IntS& intValue)
    { UTL_TRACE_OBJECTS_NONCONST();
        buildConfigVarMap();
        auto itr = configVarIntMap.find(configVarKey(SectionName, ConfigVar));
        if (itr != configVarIntMap.end()) {
            intValue = itr->second;
            return true;
        }
        return false;
    }

    bool TestProgram::GetConfigVariableValue(const StringS SectionName, const StringS ConfigVar, bool& bValue)
    { UTL_TRACE_OBJECTS_NONCONST();
        buildConfigVarMap();
        auto itr = configVarBoolMap.find(configVarKey(SectionName, ConfigVar));
        if (itr != configVarBoolMap.end()) {
            bValue = itr->second;
            return true;
        }
        return false;
    }

    bool TestProgram::GetVoltageTransientDetectEnable()
    { UTL_TRACE_OBJECTS_NONCONST();
        return EV_CURTP -> GetTransientDetect("VoltageEnable");
    }

    bool TestProgram::GetCurrentTransientDetectEnable()
    { UTL_TRACE_OBJECTS_NONCONST();
        return EV_CURTP -> GetTransientDetect("CurrentEnable");
    }

   //------------------------------------------------------------------------------
   void TestProgram::SetOnEndSiteMode(const OnEndSiteModeS &Mode)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestProgram::SetOnEndSiteMode(const OnEndSiteModeS &)" );
      if (!EVO_Flow::IsDoingOnLoadFlow() && !EVO_Flow::IsDoingOnBeginLot()) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad and OnBeginLot Flow", NULL, __FILE__, __LINE__);
         return;
      }

      if (!Mode.Valid())
          return;

      switch (Mode) {
          case IGNORE_CONTINUE_ON_FAIL:
              EV_CURTP->SetBypassOnEndSite(false);
              break;
          case BYPASS_IF_CONTINUE_ON_FAIL:
              EV_CURTP->SetBypassOnEndSite(true);
              break;
      }
   }

    void TestProgram::SuspendVirtualTest()
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ProcessEvent(UTL_SUSPEND_VIRTUAL_TEST);
    }

    void TestProgram::ResumeVirtualTest()
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ProcessEvent(UTL_RESUME_VIRTUAL_TEST);
    }

    bool TestProgram::IsVirtualTestActive()
    { UTL_TRACE_OBJECTS_NONCONST();
        return UTL_IsVirtualTestActive();
    }

   StringS1D TestProgram::GetReleasePackages()
   { UTL_TRACE_OBJECTS_NONCONST();
      std::vector<std::string> packages = EV_CURTP->GetReleasePackages();
      if (packages.empty())
         return UTL_VOID;

      StringS1D array(packages.size(), "");
      int idx = 0;
      for (auto itr = packages.begin(); itr != packages.end(); ++itr, ++idx)
         array[idx] = itr->c_str();

      return array;
   }
} // namespace UTL

int utl_unit_test_stuff_all_lot_fields(std::map<std::string, std::string> &info)
{
   info.clear();
   int num_lot_info = sizeof(LotInfoTrans)/sizeof(LotInfoTrans[0]);
   for (int ii = 0; ii < num_lot_info; ii++) {
       std::string name = LotInfoTrans[ii].User;
       const StringS val = UTL::TestProgram::GetLotInfo(StringS(name.c_str()));
       info[name] = (const char *)val;
   } 
   return info.size();
}

//==============================================================================
