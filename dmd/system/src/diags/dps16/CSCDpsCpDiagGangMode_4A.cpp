#include "CSCDpsCpDiagGangMode_4A.h"
#include <vector>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

//##ModelId=404908CB007B
CSCDpsCpDiagGangMode_4A::CSCDpsCpDiagGangMode_4A(  const std::string &configuration,
					       int           slot,
					       CTaskBase    *dcInterface )
    : CSCDpsCpDiagGangMode(configuration, slot, CSC::Diag::Dps16::FourAmpMode, dcInterface)
{
    setGangModeVars ( );
}

//##ModelId=404908CB008C
CSCDpsCpDiagGangMode_4A::~CSCDpsCpDiagGangMode_4A()
{


}


void CSCDpsCpDiagGangMode_4A::setGangModeVars ( )
{
    std::string      strGangMode           = "4A";
    unsigned int     dpsImeasureFlag       = 0x3; // need to measure two dps at a time a bit for each dps
    unsigned int     dpsVmeasureFlag       = 0x1; // when measuring voltage we measure onw dps at a time
    unsigned int     calBusCtrl            = 0x3; 
    int              startingChannelNumber = 16;  // 4 amp ganged mode starts at channel 16
    int              numOfGangedDps        = 8;   // there are 8, 4 amp ganged dps
    int              numOfDpsPerGangedDps  = dps16::numPhysicalDPS / numOfGangedDps;
    double           iclamp                = 4;
    DpsGangMode      gangMode              = CSC::Diag::Dps16::FourAmpMode;
    SignalChannelIDs gangedAllChannels     = CSC::Diag::SigAll4Amp;

    CSCDpsCpDiagGangMode::setGangModeVars ( strGangMode, dpsImeasureFlag,
					  dpsVmeasureFlag, calBusCtrl,
					  startingChannelNumber, numOfGangedDps,
					  numOfDpsPerGangedDps, iclamp,
					  gangMode, gangedAllChannels );
}
