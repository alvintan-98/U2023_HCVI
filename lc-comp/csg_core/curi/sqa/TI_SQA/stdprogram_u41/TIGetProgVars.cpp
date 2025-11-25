/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetProgVars.cpp                 ***/
/***                    Description: TIGetProgVars source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

enum Prog_Var { ActivePatseq = 0,
		ActiveThread = 1,
		ActiveTest = 2,
		ActiveBlockName = 3,
		ActiveIndex = 4,
		ActiveFunctionCall = 5,
		ActiveThreadIndex = 6
}; // enum Prog_Var

StringS TIGetProgVars(EnumS<Prog_Var> Program_Var)
{
  StringS VarName = "";
  PatternSetup setup;
  PatternBurst burst;
  Test test;
  FunctionCall fcall;
  StringS block_name = "";
  char VarStr[256] = "";

  switch(Program_Var){
  
  case 0:
	setup = RunTime.GetActivePatternSetup();
	if(setup.Valid())
	   VarName = setup.GetName();
	break;
  case 1:
	setup = RunTime.GetActivePatternSetup();
	if(setup.Valid()){
	   burst = setup.GetActivePatternBurst();
	   if(burst.Valid())
	      VarName = burst.GetName();
	}
	break;
  case 2:
	test = RunTime.GetActiveTest();
	if(test.Valid())
	   VarName = test.GetName();
        break;		   
  case 3:
	block_name = RunTime.GetActiveTestBlockName();
	if(block_name.Length() > 0)
	   VarName = block_name;
	break;
  case 4:
  	sprintf(VarStr,"%d",(int)(RunTime.GetActiveTestBlockIndex()));
	VarName = VarStr;
        break;
  
  case 5:
	fcall = RunTime.GetActiveFunctionCall();
	if(fcall.Valid())
	   VarName = fcall.GetName();
	break;
  case 6:
	setup = RunTime.GetActivePatternSetup();
	if(setup.Valid()){
	   sprintf(VarStr,"%d",setup.GetActivePatternBurstIndex());
	   VarName = VarStr;
	}		 
	break;
  }		 

  return(VarName);
  
}  
  
