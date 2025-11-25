////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank Nguyen
// Module:      WFCompilerSupportLib.cpp
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <time.h>
#include <BaseObjSupport.h>
#include "UTLPatSetupSupport.h"
#include "DMD_WaveShapes.h"
#include "DMD_WFCSupport.h"
#include "DMD_TimingStoredState.h"
#include "vector"
#include "CSCBasicTypes.h"
#include "CSCWaveScheme.h"
#include "set"
#include "UTLDMDHelpers.h"

#include <unit_test/LtxUtso.h>

using namespace std;

// *****************************************************************************

static StringS ActiveBurst;

static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

// *****************************************************************************
void CallBreakpoint (const StringS BreakName, const StringS Message, TMResultM Results)
{
    if (RunTime.BreakpointActive (BreakName)) {
        StringS BreakString = BreakName;
        BreakString += ", ";
        BreakString += Message;
        BreakString += ", Results: \n";
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff2[8192];
            sprintf (buff2, "Site[%d]: = %s\n", *s1, (Results[*s1] == TM_PASS) ? "TM_PASS" : (Results[*s1] == TM_FAIL) ? "TM_FAIL" : "Unknown ??");
            BreakString += buff2;
        }
        RunTime.Breakpoint (BreakName, BreakString);
    }
}

bool printDebug() {
    return false;
}

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }


  // <add local helpers here>
  // *****************************************************************************

  // *****************************************************************************
  TMResultM FindEdge (const PinML             test_pins,               // pins to be searched
                      const StringS           burst_name,              // name of the pattern burst, used during the search
                      DigitalSearchStatusM    expected_search_status,  // expected status of the search
                      const Parameter         search_param,            // the param to be searched
                      const Parameter         target_param,            // the target search value
                      const Expression        searchWindow,            // size of the search window
                      const Expression        guardBand,               // guardband of the search
                      DigitalSearchAlgorithmS search_algorith)         // the search algorith

  {
     IntS MinorId (100);
     TMResultM test_result = TM_PASS;
     TMResultM search_result = TM_PASS;
     StringS ActiveBurst = burst_name;
     Axis axis_obj = CreateAxis ("search_pat_search_obj");
     if (axis_obj.Valid()) {
         axis_obj.SetNumberOfSteps (50);
         axis_obj.SetParameter (search_param);
         Expression target_expr = target_param.GetExpression (PARAM_SELECTED);
         FloatM start = (target_expr.GetFloatValue ()) - (searchWindow.GetFloatValue ());
         FloatM stop  = (target_expr.GetFloatValue ()) + (searchWindow.GetFloatValue ());
         axis_obj.SetStartValue (start);
         axis_obj.SetStopValue (stop);

         DigitalSearchStatusM search_status = DIGITAL.ExecuteSearch (test_pins, axis_obj, burst_name, search_algorith);
         search_result = DLOG.Value (search_status, expected_search_status, expected_search_status, UTL_VOID, "FindEdge - Expected Search Status");
         test_result = DLOG.AccumulateResults(test_result, search_result);

         FloatM1D search_result_value (test_pins.GetNumPins(), UTL_VOID);
         FloatM1D search_sim_value (test_pins.GetNumPins(), target_expr.GetFloatValue ());
         DIGITAL.ReadSearchResult (search_result_value, search_sim_value);
         FloatM1D min_limit (test_pins.GetNumPins(), (target_expr.GetFloatValue ()) - (guardBand.GetFloatValue ()));
         FloatM1D max_limit (test_pins.GetNumPins(), (target_expr.GetFloatValue ()) + (guardBand.GetFloatValue ()));

         search_result = DLOG.Value (test_pins, search_result_value, min_limit, max_limit, "ns", "FindEdge", UTL_VOID, UTL_VOID, MinorId);
         test_result = DLOG.AccumulateResults(test_result, search_result);

         CallBreakpoint("AfterSearch", burst_name, test_result);
     }
     else {
         test_result = TM_FAIL;
     }

     return test_result;
         
  }


  TMResultM ValidateData (const PinML             test_pins,               // pins to be searched
                          const StringS           burst_name,              // name of the pattern burst, used during the search
                          DigitalSearchStatusM    expected_search_status,  // expected status of the search
                          const Parameter         search_param,            // the param to be searched
                          const Parameter         firstEdgeParm,           // the first edge
                          const Parameter         secondEdgeParm,          // the second edge
                          const Expression        guardBand,               // guardband of the search
                          DigitalSearchAlgorithmS search_algorith)         // the search algorith

  {
     IntS MinorId (200);
     TMResultM test_result = TM_PASS;
     TMResultM search_result = TM_PASS;
     DigitalSearchStatusM search_status = DIGITAL_SEARCH_SUCCESSFUL;
     StringS ActiveBurst = burst_name;
     Axis axis_obj = CreateAxis ("search_pat_search_obj");
     if (axis_obj.Valid()) {

         axis_obj.SetNumberOfSteps (50);
         axis_obj.SetParameter (search_param);

         // Figure the search window.  Use guardBand to stay away from the transitions that we are not interested in.
         Expression firstEdgeExpr  = firstEdgeParm.GetExpression (PARAM_SELECTED);
         Expression secondEdgeExpr = secondEdgeParm.GetExpression (PARAM_SELECTED);
         FloatM start = (firstEdgeExpr.GetFloatValue ()) + (guardBand.GetFloatValue ());
         FloatM stop  = (secondEdgeExpr.GetFloatValue ()) - (guardBand.GetFloatValue ());
         axis_obj.SetStartValue (start);
         axis_obj.SetStopValue (stop);

         search_status = DIGITAL.ExecuteSearch (test_pins, axis_obj, burst_name, search_algorith);
         if (isSim())
             search_status = expected_search_status;

         search_result = DLOG.Value (search_status, expected_search_status, expected_search_status, UTL_VOID, "ValidateData - Expected Search Status");
         test_result = DLOG.AccumulateResults(test_result, search_result);

         if (expected_search_status == DIGITAL_SEARCH_SUCCESSFUL) {
             FloatM1D search_result_value (test_pins.GetNumPins(), UTL_VOID);
             FloatM1D search_sim_value (test_pins.GetNumPins(), firstEdgeExpr.GetFloatValue ());
             DIGITAL.ReadSearchResult (search_result_value, search_sim_value);
             FloatM1D min_limit (test_pins.GetNumPins(), start);
             FloatM1D max_limit (test_pins.GetNumPins(), stop);
             search_result = DLOG.Value (test_pins, search_result_value, min_limit, max_limit, "ns", "ValidateData", UTL_VOID, UTL_VOID, MinorId);
             test_result = DLOG.AccumulateResults(test_result, search_result);
         }

         CallBreakpoint("AfterSearch", burst_name, test_result);
     }
     else {
         test_result = TM_FAIL;
     }

     return test_result;
  }


  TMResultM ValidateNrzWf (const PinML     Pins,          // pins to be searched
                           const StringS   PatternName,   // name of the pattern burst, used during the search
                           const StringS   SearchParam,   // the param to be searched
                           int             numEdges,      // the total number of edges
                           const StringS   edge1,         // the param of Edge 1
                           const StringS   edge2,         // the param of Edge 2
                           const StringS   edge3)         // the param of Edge 3
  {
     TMResultM test_result = TM_PASS;

     Parameter searchParam(SearchParam);
     Expression searchEdgeWindow("5ns");
     Expression edgeGuardBand("5ns");
     Parameter dataEdge1(edge1);
     Parameter dataEdge2(edge2);
     Parameter dataEdge3(edge3);
     Parameter endOfCycle("std_per");

     // Find the drive data edge first.
     if (printDebug())
         cout << "  Find the data edge" << endl;

     TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                              dataEdge1, searchEdgeWindow, edgeGuardBand,
                                              DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
     if (EdgeSearchResultsM != TM_PASS)
        return TM_FAIL;

     if (numEdges == 1) {

         if (printDebug())
             cout << "  Verify the data 'window'" << endl;

         // Look for transition (there shouldn't be any);
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, endOfCycle, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;
     }
     else if ( numEdges == 2 ) {
         // Look for the next edge
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the second data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge2, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;
     }
     else if ( numEdges == 3 ) {
         // Look for the next edge
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the drive data edge first.
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
            return TM_FAIL;

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the second data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         // Look for no transition in the third data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge3, endOfCycle, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     return test_result;
  }

  TMResultM ValidateRxWf (const PinML     Pins,          // pins to be searched
                          const StringS   PatternName,   // name of the pattern burst, used during the search
                          const StringS   SearchParam,   // the param to be searched
                          int             numEdges,      // the total number of edges
                          const StringS   edge1,         // the param of Edge 1
                          const StringS   edge2,         // the param of Edge 2
                          const StringS   edge3,         // the param of Edge 3
                          const StringS   edge4)         // the param of Edge 4
  {

     TMResultM test_result = TM_PASS;
     Parameter searchParam(SearchParam);
     Parameter dataEdge1(edge1);
     Parameter dataEdge2(edge2);
     Parameter dataEdge3(edge3);
     Parameter dataEdge4(edge4);
     Parameter endOfCycle("std_per");
     Expression searchEdgeWindow("5ns");
     Expression edgeGuardBand("5ns");

     // Start by finding each of the drive 'windows' edges
     if (printDebug())
         cout << "  Find the first data edge" << endl;

     TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                             dataEdge1, searchEdgeWindow, edgeGuardBand,
                                             DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

     if (EdgeSearchResultsM != TM_PASS)
         return TM_FAIL;

     if ( numEdges == 1 ) {
         if (printDebug())
             cout << "  Verify the data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, endOfCycle, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 2 ) {

         // Look for the second edge and verify the data windows
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the drive data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge2, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 3 ) {

         // Look for the second edge
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for the third edge
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the drive data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge3, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 4 ) {

         // Look for the second edge
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for the third edge
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for the fourth edge
         if (printDebug())
             cout << "  Find the fourth data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge4, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the drive data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge3, dataEdge4, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the fourth data 'window'" << endl;

         // Look for no transition in the drive return data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge4, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;
     }

     return test_result;
  }

  TMResultM ValidatePbxWf (const PinML     Pins,           // pins to be searched
                           const StringS   PatternName,    // name of the pattern burst, used during the search
                           const StringS   SearchParam,    // the param to be searched
                           int             numEdges,      // the total number of edges
                           const StringS   edge1,         // the param of Edge 1
                           const StringS   edge2,         // the param of Edge 2
                           const StringS   edge3,         // the param of Edge 3
                           const StringS   edge4)         // the param of Edge 4
  {
     TMResultM test_result = TM_PASS;

     Parameter searchParam(SearchParam);
     Parameter dataEdge1(edge1);
     Parameter dataEdge2(edge2);
     Parameter dataEdge3(edge3);
     Parameter dataEdge4(edge4);
     Parameter endOfCycle("std_per");
     Expression searchEdgeWindow("5ns");
     Expression edgeGuardBand("5ns");

     if ( numEdges == 1 ) {
         // Start by finding the drive 'windows' edges
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                 dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                 DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, endOfCycle, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 2 ) {

         // Start by finding the drive 'windows' edges
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                 dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                 DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the second data edge.
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the first data window;
         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the second data window;
         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge2, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 3 ) {

         // Start by finding the drive 'windows' edges
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                 dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                 DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the second data edge.
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the third data edge.
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the first data window;
         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                                   dataEdge1, dataEdge2, edgeGuardBand,
                                                   DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the second data window;
         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the third data window;
         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge3, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     else if ( numEdges == 4 ) {

         // Start by finding the drive 'windows' edges
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                 dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                 DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the second data edge.
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the third data edge.
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the fourth data edge.
         if (printDebug())
             cout << "  Find the fourth data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge4, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the first data window;
         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                                   dataEdge1, dataEdge2, edgeGuardBand,
                                                   DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the second data window;
         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the third data window;
         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge3, dataEdge4, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         // Look for no transition in the fourth data window;
         if (printDebug())
             cout << "  Verify the fourth data 'window'" << endl;

         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge4, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

     }
     return test_result;
  }

  TMResultM ValidateSbxWf (const PinML     Pins,           // pins to be searched
                           const StringS   PatternName,    // name of the pattern burst, used during the search
                           const StringS   SearchParam,    // the param to be searched
                           int             numEdges,      // the total number of edges
                           const StringS   edge1,         // the param of Edge 1
                           const StringS   edge2,         // the param of Edge 2
                           const StringS   edge3)         // the param of Edge 3
  {
     TMResultM test_result = TM_PASS;

     Parameter searchParam(SearchParam);
     Parameter dataEdge1(edge1);
     Parameter dataEdge2(edge2);
     Parameter dataEdge3(edge3);
     Parameter endOfCycle("std_per");
     Expression searchEdgeWindow("5ns");
     Expression edgeGuardBand("5ns");


     //========================================================
     // Start by finding each of the drive 'windows' edges
     //========================================================

     if ( numEdges == 1 ) {

         // There is only one edge...the beginning of the surround data.
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                  dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                                  dataEdge1, endOfCycle, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;
     }
     else {
         // There will be three edges to look for.
         // Find the first data edge.
         if (printDebug())
             cout << "  Find the first data edge" << endl;

         TMResultM EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                                  dataEdge1, searchEdgeWindow, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the second data edge.
         if (printDebug())
             cout << "  Find the second data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge2, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         // Find the return data edge.
         if (printDebug())
             cout << "  Find the third data edge" << endl;

         EdgeSearchResultsM = FindEdge (Pins, PatternName, DIGITAL_SEARCH_SUCCESSFUL, searchParam,
                                        dataEdge3, searchEdgeWindow, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (EdgeSearchResultsM != TM_PASS)
             return TM_FAIL;

         //========================================================
         // Now look for transitions in each of the drive 'windows'
         //========================================================

         if (printDebug())
             cout << "  Verify the first data 'window'" << endl;

         // Look for no transition in the first data window;
         TMResultM SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                                  dataEdge1, dataEdge2, edgeGuardBand,
                                                  DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the second data 'window'" << endl;

         // Look for no transition in the second data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL, searchParam,
                                        dataEdge2, dataEdge3, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;

         if (printDebug())
             cout << "  Verify the third data 'window'" << endl;

         // Look for no transition in the second data window;
         SearchResultsM = ValidateData (Pins, PatternName, DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, searchParam,
                                        dataEdge3, endOfCycle, edgeGuardBand,
                                        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);

         if (SearchResultsM != TM_PASS)
             return TM_FAIL;
     }
     return test_result;
  }

} // namespace

// *****************************************************************************

TEST(WFCompilerFunctionalTest)
{

    cout << endl << "------------------------------------------------" << endl;
    cout         << " Start of WFCompilerFunctionalTest              " << endl;  
    cout         << "------------------------------------------------" << endl;
#if 1
        UnitTestSetupObjects setupObjects("Test2__0", "Mask1", "pwt_levels", "UdigVLSI2");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
                PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
                setup1.SetActivePins("AllCaredPins");

        PinML out_pins("ChanA");
        PinML in_pins("ChanB");
        PinML bid_pins("ChanC+ChanD");
        PinML data_pins("DataPins");

        // Connect pins
        DIGITAL.Connect(data_pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(data_pins, DIGITAL_DCL_TO_DUT));

        // Execute the pattern
        StringS pat_name("VPat3");
        TMResultM ResultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), ResultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
        CallBreakpoint("AfterVLSI2", "WFCompilerFunctionalTest-UdigVLSI2", ResultsM);

        CHECK (ResultsM == TM_PASS);

        if (ResultsM == TM_PASS) {
            TMResultM ValidateWfResultsM;
#if 1
            cout << "Validate the NRZ Data = 0, NRZC Data = 1 and LOW waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrzl_t30", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ Data = 1, NRZC Data = 0 and HIGH waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrzh_t30", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfClk";
            cout << "Validate the CLK waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "clkh_t20", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the CLKC waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "clkl_t20", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfRz";
            cout << "Validate the RZ Data = 0 and RZC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rzl_t30", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RZ Data = 1 and RZC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rzh_t30", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfRo";
            cout << "Validate the RO Data = 0 and ROC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rol_t30", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RO Data = 1 and ROC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "roh_t30", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            cout << "Validate the RC Data = 0 and RCC Data = 1 waveshape ..." << endl;
            pat_name = "ThValidateWfRc";
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rcl_t30", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like RO (L)
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RC Data = 1 and RCC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rch_t30", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like RZ (1)
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfPbz";
            cout << "Validate the PBZ Data = 0 and PBZC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbzl_t70", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the PBZ Data = 1 and PBZC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbzh_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfPbo";
            cout << "Validate the PBO Data = 0 and PBOC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbol_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the PBO Data = 1 and PBOC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pboh_t70", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            cout << "Validate the PBC Data = 0 and PBCC Data = 1 waveshape ..." << endl;
            pat_name = "ThValidateWfPbc";
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbcl_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like PBO (0)
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the PBC Data = 1 and PBCC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbch_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like PBZ (H)
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            cout << "Validate the MAN Data = 0 and MANC Data = 1 waveshape ..." << endl;
            pat_name = "ThValidateWfMan";
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "manl_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like PBO (0)
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the MAN Data = 1 and MANC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "manh_t70", 2, "std_t10", "std_t50", UTL_VOID, UTL_VOID); // Looks like PBZ (H)
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfSbz";
            cout << "Validate the SBZ Data = 0 and SBZC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sbzl_t40", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the SBZ Data = 1 and SBZC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sbzh_t40", 3, "std_t10", "std_t30", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfSbo";
            cout << "Validate the SBO Data = 0 and SBOC Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sbol_t40", 3, "std_t10", "std_t30", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the SBO Data = 1 and SBOC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sboh_t40", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            cout << "Validate the SBC Data = 0 and SBCC Data = 1 waveshape ..." << endl;
            pat_name = "ThValidateWfSbc";
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sbcl_t40", 3, "std_t10", "std_t30", "std_t70"); // Looks like SBO (L)
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the SBC Data = 1 and SBCC Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateSbxWf (out_pins, pat_name, "sbch_t40", 3, "std_t10", "std_t30", "std_t70"); // Looks like SBZ (H)
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfNrz2";
            cout << "Validate the NRZ2 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz2l_t30", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ2 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz2h_t30", 2, "std_t10", "std_t50", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfNrz2p";
            cout << "Validate the NRZ2 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz2l_t30", 2, "std_t10", "std_t50", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ2 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz2h_t30", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfClk2";
            cout << "Validate the CLK2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "clkh_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the CLK2C waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "clkl_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfRz2";
            cout << "Validate the RZ2 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rz2l_t20", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RZ2 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rz2h_t20", 2, "std_t10", "std_t30", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfRz2p";
            cout << "Validate the RZ2 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rz2l_t20", 3, "std_t10", "std_t50", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RZ2 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rz2h_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfRo2";
            cout << "Validate the RO2 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "ro2l_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RO2 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "ro2h_t20", 3, "std_t10", "std_t50", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfRo2p";
            cout << "Validate the RO2 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "ro2l_t20", 2, "std_t10", "std_t30", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RO2 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "ro2h_t20", 1, "std_t10", UTL_VOID, UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfRc2";
            cout << "Validate the RC2 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rc2l_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RC2 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rc2h_t20", 3, "std_t10", "std_t30", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfRc2p";
            cout << "Validate the RC2 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rc2l_t20", 3, "std_t10", "std_t30", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the RC2 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidateRxWf (out_pins, pat_name, "rc2h_t20", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfPbc2";
            cout << "Validate the PBC2 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbc2l_t40", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the PBC2 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbc2h_t40", 3, "std_t10", "std_t30", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfPbc2p";
            cout << "Validate the PBC2 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbc2l_t40", 3, "std_t10", "std_t30", "std_t70", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the PBC2 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidatePbxWf (out_pins, pat_name, "pbc2h_t40", 4, "std_t10", "std_t30", "std_t50", "std_t70");
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
#if 1
            pat_name = "ThValidateWfNrz3";
            cout << "Validate the NRZ3 Data = 0 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3l_t20", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ3 Data = 1 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3h_t20", 2, "std_t10", "std_t30", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfNrz3a";
            cout << "Validate the NRZ3 Data = 2 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3l_t20", 3, "std_t10", "std_t30", "std_t50");
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ3 Data = 3 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3h_t20", 2, "std_t10", "std_t50", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfNrz3b";
            cout << "Validate the NRZ3 Data = 4 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3l_t20", 2, "std_t10", "std_t50", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ3 Data = 5 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3h_t20", 3, "std_t10", "std_t30", "std_t50");
            CHECK (ValidateWfResultsM == TM_PASS);

            pat_name = "ThValidateWfNrz3c";
            cout << "Validate the NRZ3 Data = 6 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3l_t20", 2, "std_t10", "std_t30", UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);

            cout << "Validate the NRZ3 Data = 7 waveshape ..." << endl;
            ValidateWfResultsM = ValidateNrzWf (out_pins, pat_name, "nrz3h_t20", 1, "std_t10", UTL_VOID, UTL_VOID);
            CHECK (ValidateWfResultsM == TM_PASS);
#endif
        }

        cout << endl << "------------------------------------------------" << endl;
        cout         << " Check pinmode settings                         " << endl;
        cout         << "------------------------------------------------" << endl;
        // Drive Normal, Compare Off, Load Off for input pins
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(in_pins));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(in_pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(in_pins));
        // Drive Off, and Compare Nornal, Load Off for output pins
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(out_pins));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(out_pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(out_pins));
        // Drive Normal, Compare Normal, Load Off for bidirect pins
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(bid_pins));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(bid_pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(bid_pins));

        // disconnect pins at end of test
        DIGITAL.Disconnect(data_pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(data_pins, DIGITAL_DCL_TO_DUT));

    }
#endif
}

// *****************************************************************************

TEST (CheckIOData) {

    cout << endl << "------------------------------------------------" << endl;
    cout         << " CheckIOData                                    " << endl;
    cout         << "------------------------------------------------" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Test2__0", "Mask1", "pwt_levels", "PSetupIOData");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BurstIOData";

    TMResultM ResultsM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), ResultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
    CHECK(ResultsM == TM_PASS);

    CallBreakpoint("CheckIOData", "CheckIOData", ResultsM);
}

// *****************************************************************************

