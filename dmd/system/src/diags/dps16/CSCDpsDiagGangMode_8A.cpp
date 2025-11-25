#include "CSCDpsDiagGangMode_8A.h"
#include <vector>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


//##ModelId=404908CB00D8
CSCDpsDiagGangMode_8A::CSCDpsDiagGangMode_8A( const string &configuration,
					      int           slot,
					      CTaskBase    *dcInterface )
    : CSCDpsDiagGangMode(configuration, slot, CSC::Diag::Dps16::EightAmpMode, dcInterface)
{
    setGangModeVars ( );
}


//##ModelId=404908CB00F7
CSCDpsDiagGangMode_8A::~CSCDpsDiagGangMode_8A()
{


}

void CSCDpsDiagGangMode_8A::setGangModeVars ( )
{
    std::string      strGangMode           = "8A";
    unsigned int     dpsImeasureFlag       = 0xF; // need to measure two dps at a time a bit for each dps
    unsigned int     dpsVmeasureFlag       = 0x1; // when measuring voltage we measure onw dps at a time
    unsigned int     calBusCtrl            = 0xF; 
    int              startingChannelNumber = 24;  // 4 amp ganged mode starts at channel 16
    int              numOfGangedDps        = 4;   // there are 4, 8 amp ganged dps
    int              numOfDpsPerGangedDps  = dps16::numPhysicalDPS / numOfGangedDps;
    double           iclamp                = 8;
    DpsGangMode      gangMode              = CSC::Diag::Dps16::EightAmpMode;
    SignalChannelIDs gangedAllChannels     = CSC::Diag::SigAll8Amp;

    CSCDpsDiagGangMode::setGangModeVars ( strGangMode, dpsImeasureFlag,
					  dpsVmeasureFlag, calBusCtrl,
					  startingChannelNumber, numOfGangedDps,
					  numOfDpsPerGangedDps, iclamp,
					  gangMode, gangedAllChannels );
}


