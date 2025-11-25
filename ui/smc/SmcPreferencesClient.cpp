//#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
//#pragma implementation ""
//#endif


// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "SmcMainFrame.h"
#include "SmcPreferencesClient.h"

using namespace LTXC;
using namespace Cosmos;


// Constructor implementation
SmcPreferencesClient::SmcPreferencesClient() : 
CapGuiPreferencesArea(Cosmos::CapArea::rootArea("utlrt.DCV.GUIOPTIONS.PREFERENCES"))
{
    //std::cerr<<" Cap created: area = "<< CapGuiPreferencesArea->getAreaName().c_str()<<std::endl;
    //std::cerr<<" Help out:"<< CapGuiPreferencesArea->help("*")<<std::endl;
}

// Destructor implementation
SmcPreferencesClient::~SmcPreferencesClient()
{
}

SmcPreferencesClient& SmcPreferencesClient::getInstance()
{
    static SmcPreferencesClient pInstance;
    return pInstance;
}


bool SmcPreferencesClient::SetDLogUseTargetInSim( bool bValue)
{
    try
    {
        //cerr << "CapGuiPreferencesArea->setB(\"DLogUseTargetInSim\", " << bValue << ");" << endl;
        CapGuiPreferencesArea->setB("DLogUseTargetInSim", bValue);
        bool capBVal = false;
        CapGuiPreferencesArea->getB("DLogUseTargetInSim", capBVal);
        //cerr << "CapGuiPreferencesArea->getB(\"DLogUseTargetInSim\", " << capBVal << ");" << endl;

    }
    catch (Cosmos::RuntimeError &err)
    {
        //cerr << "Set: Error:" << endl << err.what() << endl;
        wxMessageBox(wxString::Format("Set/Get: Error: %s", err.what()),"Preferences CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    catch (...)
    {
        //cerr << "Set: Error: Unknown error detected" << endl;
        wxMessageBox("Set/Get: Error: Unknown error detected","Preferences CAP Error:",wxOK | wxICON_ERROR, SmcMainFrame::GetInstance());
        return false;
    }
    return true;
}

