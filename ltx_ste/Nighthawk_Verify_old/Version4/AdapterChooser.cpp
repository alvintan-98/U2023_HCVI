#include <Unison.h>

void AdapterChooser(Adapterboard DMDx_Adapterboard, Adapterboard DMD_Adapterboard, Adapterboard XSeries_Adapterboard, Adapterboard NighHawk_Cal ) {

StringS HeadType = SYS.GetTestHeadType();

std::cout << "Choosing adapterboard for test head type " << HeadType << std::endl;

if ( HeadType == "DMDx" ) {

    TestProg.SetActiveAdapterboard(DMDx_Adapterboard);}

else if ( HeadType == "DMD" ) {

    TestProg.SetActiveAdapterboard(DMD_Adapterboard);}

else if ( HeadType == "MX" ) {

    TestProg.SetActiveAdapterboard(XSeries_Adapterboard);}

else if ( HeadType == "EX" ) {

    TestProg.SetActiveAdapterboard(XSeries_Adapterboard);}

else {

    TestProg.SetActiveAdapterboard( NighHawk_Cal );}

}
