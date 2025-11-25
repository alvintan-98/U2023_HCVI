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
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? "my_lb_phx_Mima" : "my_lb_phx"); 
    TestProg.SetActiveAdapterboard(adapterName.c_str());
  } else if ( HeadType == "DMD" ) {
  } else { // Xseries
    TestProg.SetActiveAdapterboard("my_lb_xs");
  }

}

