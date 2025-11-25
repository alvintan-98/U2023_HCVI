/*****************************************************************
**                                                              **
**    LTX-Credence 2016                                         **
**    HUT AppLib for the HVVI driver                            **
**    It used for detecting the tester type (PHX or Xseries)    **
**                                                              **
*****************************************************************/

#include <Unison.h> 
#include <iostream>
#include <cstring>

using namespace std;

void SelectActiveAdapterBoard() {

  StringS HeadType = SYS.GetTestHeadType();

  std::cout << "Choosing adapterboard for test head type: " << HeadType << std::endl;

  if ( HeadType == "DMDx" ) {
    TestProg.SetActiveAdapterboard("my_lb_phx");
  } else if ( HeadType == "DMD" ) {
    std::cout << "Unsupported test head type: " << HeadType << std::endl;
  } else { // Xseries
    TestProg.SetActiveAdapterboard("my_lb_xs");
  }

}

