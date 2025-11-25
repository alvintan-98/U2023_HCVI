/*****************************************************************
**                                                              **
**    LTX-Credence 2016                                         **
**    HUT AppLib for the QTMP driver                            **
**    It used for detecting the tester type (PHX or Xseries)    **
**                                                              **
*****************************************************************/

#include <Unison.h> 
#include <iostream>
#include <cstring>
//#include "testerbus/manager/TesterBusIf.h"

using namespace std;

void SelectActiveAdapterBoard() {

  StringS HeadType = SYS.GetTestHeadType();
  std::cout << "Choosing adapterboard for test head type: " << HeadType << std::endl;

  if ( HeadType == "DMDx" ) {
    TestProg.SetActiveAdapterboard("my_lb_vtap");
  } else if ( HeadType == "DMD" ) {
  } else { // Xseries
    TestProg.SetActiveAdapterboard("my_lb_xs");
  }

}

