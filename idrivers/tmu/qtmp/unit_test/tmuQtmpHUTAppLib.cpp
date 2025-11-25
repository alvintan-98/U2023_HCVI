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

using namespace std;

void SelectActiveAdapterBoard() {

  StringS HeadType = SYS.GetTestHeadType();

  std::cout << "Choosing adapterboard for test head type: " << HeadType << std::endl;

  std::cout << "ModuleIMAMode = "  << SYS.ModuleIMAMode() << std::endl;
  std::cout << "GetIMAModuleNumber = "  << SYS.GetIMAModuleNumber() << std::endl;
  std::cout << "IMAHost = "  << SYS.IMAHost() << std::endl;
  std::cout << "ModuleIMAMode = "  << SYS.ModuleIMAMode() << std::endl;
 
  
  if ( HeadType == "DMDx" ) {
    if (SYS.GetNumberOfIMAModules() > 1)
      TestProg.SetActiveAdapterboard("my_lb_phx_Mima");
    else
      TestProg.SetActiveAdapterboard("my_lb_phx");
  } else if ( HeadType == "DMD" ) {
  } else { // Xseries
    TestProg.SetActiveAdapterboard("my_lb_xs");
  }

}

