#include "CSCDpsDiagGangMode_16A.h"
#include <vector>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

//##ModelId=404908CB001D
CSCDpsDiagGangMode_16A::CSCDpsDiagGangMode_16A(  const string &configuration,
						 int           slot,
						 CTaskBase    *dcInterface )
  : CSCDpsDiagGangMode(configuration, slot, CSC::Diag::Dps16::FourAmpMode, dcInterface)
{
    setGangModeVars ( );
}


//##ModelId=404908CB002E
CSCDpsDiagGangMode_16A::~CSCDpsDiagGangMode_16A()
{


}

void CSCDpsDiagGangMode_16A::setGangModeVars ( )
{
    std::string      strGangMode           = "16A";
    unsigned int     dpsImeasureFlag       = 0xFF; // need to measure two dps at a time a bit for each dps
    unsigned int     dpsVmeasureFlag       = 0x1; // when measuring voltage we measure onw dps at a time
    unsigned int     calBusCtrl            = 0xFF; 
    int              startingChannelNumber = 28;  // 4 amp ganged mode starts at channel 16
    int              numOfGangedDps        = 2;   // there are 2, 16 amp ganged dps
    int              numOfDpsPerGangedDps  = dps16::numPhysicalDPS / numOfGangedDps;
    double           iclamp                = 16;
    DpsGangMode      gangMode              = CSC::Diag::Dps16::SixteenAmpMode;
    SignalChannelIDs gangedAllChannels     = CSC::Diag::SigAll16Amp;

    CSCDpsDiagGangMode::setGangModeVars ( strGangMode, dpsImeasureFlag,
					  dpsVmeasureFlag, calBusCtrl,
					  startingChannelNumber, numOfGangedDps,
					  numOfDpsPerGangedDps, iclamp,
					  gangMode, gangedAllChannels );
}
