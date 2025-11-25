////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      PostLoading.cxx
// Created:     Jul 12, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/00  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <object_load.hxx>
#include <PatternGroup.hxx>

#include <dll_method.hxx>
#include <UTL_SerMap.h>
#include <UNO_WaveformTable.h>
#include "4gl_tools/ObjectProcessor/ProgramDataObjectFactory.h"

using namespace stgcore::ObjectProcessor;

// CLASS DEFINITION ************************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class UserCalibration
{
   public:
      UserCalibration( EVO_FlowNode* the_node = NULL,
                       EVM_FocusCal  the_type = EVM_STANDARD_CAL,
                       const char*   the_name = NULL )
         : my_node( the_node ),
           my_type( the_type ),
           my_name((( the_name && the_name[0] ) ? strdup( the_name ) : NULL ))
            {};

      ~UserCalibration( void )
            {
               if( my_name ) free( my_name );
               my_node = NULL;
               my_type = EVM_STANDARD_CAL;
               my_name = NULL;
            }

      static void doing_installation( void );

      const char* get_test_name( void ) const
            {
               return(( my_node && EVT_OBJ_IS_TEST(my_node) )
                      ? ( my_node->GetExecuteObj() )->GetFullName()
                      : "" );
            }

      static const char* TM_NAME;
      static const char* FULLNAME;
      static const int   CAL_ARG;
      static const int   ENABLE_ARG;
      static const int   MODE_ARG;

   private:
      BaseSymbol* installation( BaseSymbol* the_mid );

      EVO_FlowNode*    my_node;
      EVM_FocusCal     my_type;
      char*            my_name;

      static PointerKeeper<UserCalibration> cals;
      static int                            my_index;
}; // class UserCalibration */

//------------------------------------------------------------------------------
class WaveformTableInherit
{
public:
   WaveformTableInherit(UNO_WaveformTable *wt, int rowIdx,
                        const char *wName, const char *rName)
      : waveformtable(wt), mainRow(rowIdx), waveformtableName(wName), rowName(rName) {}
   ~WaveformTableInherit() {}

   UNO_WaveformTable *waveformtable;
   int                mainRow;
   const char        *waveformtableName;
   const char        *rowName;
};


// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

PointerKeeper<BaseSymbol>            tables( PointerKeeper<BaseSymbol>::NO_DELETE );

const char* UserCalibration::TM_NAME    = "Tcal";
const char* UserCalibration::FULLNAME   = "TimingCalibration";
const int   UserCalibration::CAL_ARG    = 2;
const int   UserCalibration::ENABLE_ARG = 0;
const int   UserCalibration::MODE_ARG   = 4;
PointerKeeper<UserCalibration> UserCalibration::cals;
int                            UserCalibration::my_index = 0;

typedef std::map<BaseSymbol *, void *> ObjectMap;
static ObjectMap CTestSubFlows, UTestSubFlows, FlowNodes;
static ObjectMap SerMaps;

static PointerKeeper<WaveformTableInherit> WaveformTable;

// CLASS IMPLEMENTATION ********************************************************
//------------------------------------------------------------------------------
void ObjectProcess::add_for_PostLoadProcess(BaseSymbol *obj, void *evaObj)
{
   switch (obj->GetType()) {
      case EV_FLOWNODE:  FlowNodes[obj] = evaObj; break;
      case EV_LOADBOARD: SerMaps[obj]   = evaObj; break;
      default: break;
   }
}

//------------------------------------------------------------------------------
void ObjectProcess::add_for_PostLoadProcess(BaseSymbol *obj, void *evaObj, bool ctest)
{
   if (ctest)
      CTestSubFlows[obj] = evaObj;
   else
      UTestSubFlows[obj] = evaObj;
}

//------------------------------------------------------------------------------
void ObjectProcess::add_for_PostLoadProcess(BaseSymbol *obj, int index,
                                            const char *key, const char *val)
{
   if (obj->GetType() == EV_UWAVEFORM_TABLE)
      WaveformTable.add_pointer_address(
              new WaveformTableInherit((UNO_WaveformTable *)obj, index, key, val));
}

//------------------------------------------------------------------------------
void ObjectProcess::erasePostLoadObjectMap(BaseSymbol *obj)
{
  // erase obj from the object map
  CTestSubFlows.erase(obj);
  UTestSubFlows.erase(obj);
  FlowNodes.erase(obj);
  SerMaps.erase(obj);
}
#if LEGACY_ASCII
//------------------------------------------------------------------------------
static bool postLoadFlows()
{
   bool PostLoadCTestGroup(BaseSymbol *, void *);
   bool PostLoadUTest(BaseSymbol *, void *);
   bool PostLoadTestGroup(void *);

   bool ret = true;

   // load inherited test groups in the subflow
   if (!PostLoadTestGroup(&UTestSubFlows))
      ret = false;
   UTestSubFlows.clear();

   // load ctest groups in the subflow
   for (ObjectMap::iterator itr = CTestSubFlows.begin(); itr != CTestSubFlows.end(); ++itr) {
      BaseSymbol *obj = (*itr).first;
      if (obj && !PostLoadCTestGroup(obj, (*itr).second))
         ret = false;
   }
   CTestSubFlows.clear();

   // post process utest in the flow node
   for (ObjectMap::iterator itr = FlowNodes.begin(); itr != FlowNodes.end(); ++itr) {
      BaseSymbol *obj = (*itr).first;
      if (obj && !PostLoadUTest(obj, (*itr).second))
         ret = false;
   }
   FlowNodes.clear();

   return ret;
}
//------------------------------------------------------------------------------
static bool postLoadSerMaps()
{
   bool PostLoadSerMap(BaseSymbol *, void *);

   // load sermap in the loadboard
   bool ret = true;
   for (ObjectMap::iterator itr = SerMaps.begin(); itr != SerMaps.end(); ++itr)
      if (!PostLoadSerMap((*itr).first, (*itr).second))
         ret = false;
   SerMaps.clear();

   return ret;
}
#endif

//------------------------------------------------------------------------------
static bool postLoadWaveformTable()
{
   bool               ret      = true;
   int                inserted = 0;
   UNO_WaveformTable *table    = 0;
   for (int idx = 0; idx <= WaveformTable.get_last(); ++idx) {
      WaveformTableInherit *inherit = WaveformTable[idx];
      if (!inherit)
         continue;

      if (table != inherit->waveformtable) {
         table    = inherit->waveformtable;
         inserted = 0;
      }

      if (inherit->waveformtable->InsertInherit(inherit->mainRow + inserted,
                                                inherit->waveformtableName,
                                                inherit->rowName))
         ++inserted;
      else
         ret = false;
   }

   WaveformTable.remove_all_pointers();
   return ret;
}


//------------------------------------------------------------------------------
static void doing_table_postsetup( void )
{
   int ii = 0;
   tables.remove_all_pointers();
} // doing_table_postsetup */

//------------------------------------------------------------------------------
BaseSymbol* UserCalibration::installation( BaseSymbol* the_mid )
{
    return 0;
} //  UserCalibration::installation */

//------------------------------------------------------------------------------
void UserCalibration::doing_installation( void )
{
   int converts = 0;
   BaseSymbol* mid  = TR_FindSymbol( TM_NAME, EV_MID_TEST_METHOD );
   BaseSymbol* cal  = NULL;
   BaseSymbol* obj  = NULL;
   const char* name = NULL;
   for( int ii = 0; ii <= cals.get_last(); ii++ )
      if( cals[ii] &&
          (( obj = cals[ii]->installation( mid )) != NULL ))
      {
         converts++;
         cal  = obj;
         name = cals[ii]->get_test_name();
      }

   if( converts > 1 )
      EV_WARNING2( FALSE,
                   "More than one %s test method was found while loading\n"
                   "the program. This has created an ambiguity in\n"
                   "performing the conversion to the new calibration\n"
                   "software. The calibration from the test %s will be\n"
                   "set up as the default calibration for all nodes\n"
                   "in this program", FULLNAME, EV_NS( name ));

   if( cal )
   {
      int num = TR_GetNumOfNames( EV_SHARED_FLOWNODE );
      BaseSymbol** nodes = new BaseSymbol*[num];
      memset( nodes, 0, sizeof( BaseSymbol* ) * num );
      int result = EV_GetObjectPtrList( nodes, num, EV_SHARED_FLOWNODE );
      for( int jj = 0; jj < result; jj++ )
      {
         obj = (( EVO_SharedFlowNode* )nodes[jj] )->GetExecuteObj();
      }
      if( nodes ) delete[] nodes;
   } // if cal

   cals.remove_all_pointers();
} // UserCalibration::doing_installation */


//------------------------------------------------------------------------------
boolean ObjectProcess::IntermediateRetryExpressions( void )
{
	Expr::RetryExprLoad();

	return 1;
}

/**/
#ifndef MAX_EV_OBJECTS
#define MAX_EV_OBJECTS 32000
#endif

void Loadboard::RetryLoadingSerMaps()
{
    int numLBs = 0;
    //// find the adapterboards in the system
    BaseSymbol *obj_list[MAX_EV_OBJECTS];
    for ( int ii = 0; ii < MAX_EV_OBJECTS; ii++ )
        obj_list[ii] = NULL;
    numLBs = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_LOADBOARD, NULL, (boolean)FALSE );
    for ( int ii=0; ii < numLBs; ii++ )
    {
        Loadboard *lb = (Loadboard *)obj_list[ii];
        if ( lb != NULL ) {
            int numSerMaps = lb->NumOfSerMaps();
            for (int jj = 0; jj < numSerMaps; jj++) {
                UTL_SerMap *sm = lb->GetSerMap(jj);
                if (sm != NULL)
                    sm->ReLoadingSerMap();
            }
        }
    }
}

//------------------------------------------------------------------------------
boolean ObjectProcess::PostLoading( void )
{
  boolean success = TRUE;

#if LEGACY_ASCII
   postLoadFlows();
#endif
   ProgramDataObjectFactory::instance().PostLoad(EV_SHARED_SUBFLOW);
   Expr::RetryExprLoad(1);
   UserCalibration::doing_installation();
   Loadboard::RetryLoadingSerMaps();
   return TRUE;

} // ObjectProcess::PostLoading */

//------------------------------------------------------------------------------
boolean ObjectProcess::PostLoadingInitialObj( void )
{
   boolean success = EVP_PatternGroup::WritePatternGroups();
   doing_table_postsetup();
#if LEGACY_ASCII
   success = postLoadSerMaps() && success;
#endif
   success = postLoadWaveformTable() && success;
   ProgramDataObjectFactory::instance().PostLoad(EV_LOADBOARD);
   ProgramDataObjectFactory::instance().PostLoad(EV_UWAVEFORM_TABLE);

   return success;

}//ObjectProcess::PostLoadingInitialObj

//==============================================================================

int installing_expression_enums( void )
{
   SharedMemory::lock shmLock;
   
   // Initialize the expression enumerations. Reading any file in $PATH that is
   // names either ExprEnums or ExprEnums.x where x is a single digit (0-9).
   //
   // diana, 6/2009: Updated for UTL Project
   // Some of the system enums are not relevant in Unison sessions, so rearranged the
   // contents of the files slightly so that ExprEnums and ExprEnums.0 contain the
   // legacy only enums, and everything after that is loaded into both.

   int startVersion = -1;
   if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE)
     startVersion = 1;

   const char* file_name = "ExprEnums";
   if (startVersion == -1) {
     ev_EnumInit( file_name, ( ev_ExprEnumType )SystemDefined );
     startVersion = 0;
   }

   char buffer[30] = "";
   for( int ii = startVersion; ii <= 9; ii++ )
   {
      sprintf( buffer,"%s.%d", EV_NS( file_name ), ii );
      ev_EnumInit( buffer, ( ev_ExprEnumType )SystemDefined );
   }

   return 1;
} // installing_expression_enums */

//------------------------------------------------------------------------------
int install_method_configuration_N_library( boolean the_EIMProc = FALSE )
{
//    // This is for enVision legacy system.  The new system will not be using
//    //   1. ev_SiteConfig file.
//    //   2. no static methods.
//    //   3. no TM_PATH loading.
//    // with exception of EIMProc.
//    if( the_EIMProc || ( EV_CURTP &&
//                         ( EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE )))
//    {
//       // The code is at /vobs/src/4gl/class/dll_method/ev_SiteConfig.cxx
//     int setup_configuration_control( const char* );
//     setup_configuration_control( tr_sp->envif_filename );

//     // Initialize TestMethods and Mids -- static
//     evm_FundementalMid::DoAction( evm_FundementalMid::Mid_CheckBuildInfomation,
//                                   the_EIMProc);
//     if( TR_DEBUG0( GHOST, BIT_8, FALSE, "DebugDump of Mids before installation "
//                    "into shared memory:" ))
//        evm_FundementalMid::DoAction( evm_FundementalMid::Mid_DebugDump,
//                                      the_EIMProc );
//     evm_FundementalMid::DoAction( evm_FundementalMid::Mid_InstallIntoSharedMemory,
//                                   the_EIMProc );
//     evm_FundementalMid::DoAction( evm_FundementalMid::Mid_VerifySharedMemory,
//                                   the_EIMProc );
//     evm_FundementalMid::DoAction( evm_FundementalMid::Mid_ProcessStart,
//                                   the_EIMProc);
//     if( TR_DEBUG0( GHOST, BIT_9, FALSE, "DebugDump of Mids after installation "
//                    "into shared memory and initialization:" ))
//        evm_FundementalMid::DoAction( evm_FundementalMid::Mid_DebugDump,
//                                      the_EIMProc);

//     // The code is at /vobs/src/4gl/class/dll_method/dll_startup.cxx
//     install_from_shmem_mid(( the_EIMProc ? 1 : 0 ), NULL );
//     return 1;
//    }

   return 1;
} // install_method_configuration_N_library */

//------------------------------------------------------------------------------
extern int tr_sw_test_program;
int install_necessary_method_for_loading( void )
{
   const char* TESTER = "TESTER";
   const char* a_tst = getenv( TESTER );

   if( tr_sw_test_program )
   {
      void setup_TMPATH( const char* the_target,
                         const char* the_tester  = NULL,
                         const char* the_home    = NULL,
                         const char* the_ltxhome = NULL );
      setup_TMPATH( getenv( "TARGET_NAME" ), a_tst );
   }
   else
   {
      void evxInitEnvironment( const char*, char* );
      evxInitEnvironment( tr_sp->tester_name, NULL );
   }

   // Checking getenv( TESTER ) again because evxInitEnvironment might putenv
   if(( ObjectProcess::is_stand_alone() || tr_sw_test_program ) &&
      a_tst && a_tst[0] && strcmp( a_tst, EV_NS( getenv( TESTER ))))
   {
      static char buf[100] = "";
      snprintf( buf, 100, "%s=%s", TESTER, a_tst );
      putenv( buf );
   }

   return ( installing_expression_enums() +
            install_method_configuration_N_library() );
} // install_necessary_method_for_loading */

//==============================================================================
