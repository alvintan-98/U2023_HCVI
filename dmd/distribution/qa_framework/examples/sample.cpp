//********************************************************//
//   prog:	Example test program using qafDmdExeInstr //
//********************************************************//

#include "example.h"
#include "qafDmdExeInstr.h"

//*******************//
//*** user_main() ***//
//*******************//
int user_main(void) {

  /* If creating a .out file to compare with a .golden file, use these statements */
  qafDmdExeInstr::getInstance()->printf("QDATA 3: %d\n", (CaptureData3[i] & 0xf));

  /* OR you can redirect the output of the datalogger to the .out file.
   *    BUT - you cannot use qafDmdExeInstr::getInstance()->printf() if you do this!!!
   */
  cscExec->Datalog()->RealTime()->openFile("RT_QA_193_DCM.out");

  return(0);
}  // end user_main()


//*******************//
//*** user_load() ***//
//*******************//
int user_load() {

  /* Need to initialize the instrumentation by giving it the name of the test
     qafDmdExeInstr::getInstance()->setTestName("RT_QA_193_DCM");
     return(0);
}

//*******************//
//*** user_unload() ***//
//*******************//
int user_unload() {

  /* If the test case uses expect PASS/FAIL, you must save the .sum file */
  qafDmdExeInstr::getInstance()->save_summary();

  /* If the test case used qafDmdExeInstr::getInstance()->printf(), you must close the file */
  qafDmdExeInstr::getInstance()->close();

  /* OR if the testcase redirected the datalog output to a file */
  cscExec->Datalog()->RealTime()->closeFile();

  return(0);
}

