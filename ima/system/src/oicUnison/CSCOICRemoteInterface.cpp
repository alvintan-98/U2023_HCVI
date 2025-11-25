#include <iostream>
#include <wx/wx.h>
#include "CSCOICControl.h"
#include "CSCOICApp.h"
#include "CSCOICFrame.h"
#include "CSCOICIO.h"
#include "CSCOICRemoteInterface.h"
#include "CSCOICSiteInformation.h"
#include "CSCOICSiteStatus.h"
#include "CSCOICUtils.h"
#include "CSCRemoteException.h"


using namespace CSC;
using namespace CSC::OIC;

RemoteInterface *RemoteInterface::m_instance = 0;



void RemoteInterface::FixtureCalCompleted()
{ 	
    lockGui();
    Control::getInstance()->FixtureCalCompleted();
    unlockGui();
}



RemoteInterface::RemoteInterface()
  : m_runStatus(Remote::RunCompleted)
{
}

RemoteInterface::~RemoteInterface()
{
}

