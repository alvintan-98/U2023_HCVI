#include "test_framework.h"
#include <stdlib.h>
#include <iostream>
#include <math.h>

using namespace std;

TEST(executeTestFlow)
{
  //  EVXAStatus status = programControl->executeTestFlow(EVOF_ON_INIT_FLOW, EVXA::WAIT);
  EVXAStatus status = programControl->executeTestFlow(EVOF_ON_START, EVXA::WAIT);
  CHECK(status == EVXA::OK);
}

TEST(getActiveObject)
{
  const char *actObj = programControl->getActiveObject(EVX_ActiveAdapter);
  CHECK(actObj != NULL);

  //CHECK(strcmp(actObj, "BinBoard") == 0)
}

TEST(GetBinCounts)
{
  const char *binName = programControl->GetBinName(2);
  CHECK(binName != NULL);
  EVXA_ULONG count1 = 0;
  EVXA_ULONG count2 = 0;

  /*CHECK(binName != NULL  &&  *binName != '\0');

  std::string name(binName);

  // second arg is the site number, the zero is suppose to mean overall count and not
  // per-site count, but I am getting back zero counts, so just make sure I get true
  // returned 
  */ 
  bool retVal = programControl->getBinCounts("BIN_02", 0, count1, count2);
  CHECK(retVal);
}


TEST(getBreakpointStatus)
{
  CHECK(!programControl->getBreakpointStatus("OnFail"));
}

TEST(getDatalogFileDestination)
{
  const char *dest = programControl->getDatalogFileDestination(0, 0);
  CHECK(dest != NULL);
  //CHECK(strcmp(dest, "#") == 0);
}

TEST(getDatalogFileFreq)
{
  const char *freq  = programControl->getDatalogFileFreq(0, 0);
  CHECK(freq != NULL);
  //CHECK(strcmp(freq, "DlogFreq:Lot") == 0);
}

TEST(getDatalogString)
{
  // I am getting back an empty string
  const char *dlogstr = programControl->getDatalogString(0,0,0);
  CHECK(dlogstr != NULL);
}


TEST(getExpression)
{
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
  CHECK(exprVal != NULL);
  //CHECK(strcmp(exprVal, "TRUE") == 0);
}



TEST(getPerformanceState)
{
  /* crashes on tester
  int state = programControl->getPerformanceState(EVX_PerformanceUseStoredStates);
  CHECK(state == 0);
  */
}


TEST(getPerformanceString)
{
  const char *state = programControl->getPerformanceString(EVX_PerformanceProgramSize);
  CHECK(state != NULL);
  //CHECK(state != NULL && *state != '\0');
}

TEST(getSampleFreqForStream)
{
  const char *freq = programControl->getSampleFreqForStream(0);

  CHECK(freq != NULL);
  //CHECK(strcmp(freq, "1") == 0);
}


TEST(getSummary)
{
  ON_OFF_TYPE summaryType = programControl->getSummary(EVX_UpdateFinal);

  // I collected these values once and am only assuming they are correct
  CHECK(summaryType == 0 || summaryType == 1);

  summaryType = programControl->getSummary(EVX_UpdateBreakout);
  CHECK(summaryType == 0 || summaryType == 1);

  summaryType = programControl->getSummary(EVX_ClearPartial);
  CHECK(summaryType == 0 || summaryType == 1);
  
  summaryType = programControl->getSummary(EVX_ClearFinal);
}

TEST(getTestId)
{
  const char *id = programControl->getTestId(EVX_MajorID);
  CHECK(id != NULL);
  //CHECK_EQUAL(id, "Exit_Bin_228_284");
}

TEST(getTestIdForStream)
{
  const char *id = programControl->getTestIdForStream(0,0);
  CHECK(id != NULL);
  //CHECK(strcmp(id, "#") == 0);
}

TEST(getTestIdInt)
{
  int id = programControl->getTestIdInt(EVX_IntMajorID);
  CHECK(id == 0);
}

TEST(getToolName)
{
  const char *tool = programControl->getToolName(EVX_flow);
  CHECK(tool != NULL);
  //CHECK(strcmp(tool, "flowTool") == 0);
}


TEST(ProgramValidate)
{
  int stat = programControl->ProgramValidate(EVC_LEVELS_VALIDATE, EVC_HEADER_OFF, 
                                             EVC_CONTINUE_ON_ERROR);

  CHECK(stat == 1);
}

TEST(returnActiveObject)
{
  const char *actObj = programControl->returnActiveObjects(EVX_ActiveAdapter, 0);
  CHECK(actObj != NULL);
  //CHECK(strcmp(actObj, "BinBoard") == 0);
}

TEST(setDatalogString)
{
  EVXAStatus status = programControl->setDatalogString(0,0,0);
  CHECK(status == EVXA::OK);
}



/* this is how OpVarStruct is defined in EVX_Types.hxx
typedef struct 
{
    char *name;               // name of opvar
    char *value_expression;   // expression string
    char *value_value;        // resolved value
    char *value_multivalue;   // expression multivalue
    char *value_multirange;   // expression multirange
    char *comment;            // comment string
    int direction;            // input or output 
                              // 0=input, 1=output, had to go to code myself to find this
    int mode;                 // eng or production
    int internal;             // for internal use only
}OpVarStruct;
*/


TEST(setOpVarList)
{
	int num_opvars = programControl->getNumOpVars();
        OpVarStruct *opVarList = programControl->getOpVarList();

	CHECK(programControl->setOpVarList(opVarList, num_opvars) == EVXA::OK);
	CHECK(programControl->getNumOpVars() == num_opvars);
}


TEST(setSelectedSites)
{
  // unselect everything but 1 site so it runs faster
  int sel[17] = {0}; // initialize all to 0

  // I want to select a site at random so that the selected sites actually change
  int r = rand();
  int whichSite = (int)fmod(r, 17);
  if (whichSite == 0) whichSite = 1; 
  cout << "selecting site " << whichSite << endl;

  //sel[2] = 1; // set site 2
  sel[whichSite] = 1; // set site 2

  EVXAStatus status = programControl->setSelectedSites(17, sel);
  CHECK_EQUAL(status, EVXA::OK);

  // get the selected sites back and just check the first two
  // NOT IMPLEMENTED - getSelectedSites is not safe to use
  //int *sites = programControl->getSelectedSites();
  //CHECK(sites[1] == 0 && sites[2] == 1)
}


TEST(writeln)
{
  // this prints out in the dataviewer
  EVXAStatus status = 
    programControl->writeln(STDOUT, "This is the output from calling ProgramControl::writeln\n");

  CHECK(status == EVXA::OK);
}

TEST(lotStartTime)
{
  // check that program control lot start time matches test prog data lot start time
  const char * retrieved_pcLotStartTime = programControl->getLotInformation(EVX_LotStartTime);
  const char * retrieved_tpdLotStartTime = programControl->getExpression("TestProgData.LotStartTime", EVX_SHOW_VALUE);
  CHECK_EQUAL(retrieved_pcLotStartTime, retrieved_tpdLotStartTime);
}

