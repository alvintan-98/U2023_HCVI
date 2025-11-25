/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx> //for EV_CURTP
#endif

#include "UnisonDriver.h"
#include "include/Psm.h"
#include "unit_test/LtxUtso.h"

using namespace LTXC;

namespace {

    static Core::Resource attnRsrc("PSM_Attenuate");

    void setExpectValue(const PinML &pins, int mode, PSM_ConnectModeM1D &val) {
        if (mode == PSM_DirectConnect)
            val = PSM_ConnectModeM1D(pins.GetNumPins(), PSM_DirectConnect);
        else if (mode == PSM_Attenuate)
            val = PSM_ConnectModeM1D(pins.GetNumPins(), PSM_Attenuate);
        else {
            utl_IPinML ipins(UTL_GetInternalPinML(pins));
            utl_IPinMLIter piter(ipins.Begin());
            utl_IRWEnumM1DIter miter(val, piter);
            for( ; !piter.End(); ++piter)
                *miter = (attnRsrc.contains(piter->GetTesterBusResourceItem()) 
                          ? PSM_Attenuate : PSM_Disconnected);
        }
    };
    bool allowAttenDiffs(const PinML &pins, const PSM_ConnectModeM1D &rval, const int expVal) {
        bool ok = true;
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        utl_IPinMLIter piter(ipins.Begin());
        utl_IREnumM1DIter miter(rval, piter);
        for( ; !piter.End(); ++piter) 
            if ((*miter != expVal) && (*miter != PSM_Attenuate)) {
                ok = false;
                const Core::ResourceItem &rItem(piter->GetTesterBusResourceItem());
                std::cout<<"  Diff: "<<*miter<<" != "<<expVal<<"  Slot"<<rItem.getSlotId()<<".DP_"<<rItem.getInstrRelativeId()<<" Pin: "<<rItem<<std::endl;
            }

        return ok;
    };
}

TEST(InitializeAdapterBoard)
{
  bool DBDone = false;
  StringS DB = "full_lb_PSM8";
  LTXC::Core::Resource psm8Rsrc("PSM8");

  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true); 
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<std::endl;

  PinML ps0("DPGs0_1");
  CHECK(ps0.Valid());
  std::cout<<" P000: "<<ps0<<" == "<<UTL_GetInternalPinML(ps0).GetFilteredTesterBusResource()<<std::endl;

  PinML gxPins("GxPins");
  CHECK(gxPins.Valid());
  std::cout<<" GxPins: "<<gxPins<<" == "<<UTL_GetInternalPinML(gxPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxAttnPins("GxAttnPins");
  CHECK(gxAttnPins.Valid());
  std::cout<<" GxAttnPins: "<<gxAttnPins<<" == "<<UTL_GetInternalPinML(gxAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxNoAttnPins("GxNoAttnPins");
  CHECK(gxNoAttnPins.Valid());
  std::cout<<" GxNoAttnPins: "<<gxNoAttnPins<<" == "<<UTL_GetInternalPinML(gxNoAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML pv13("P101+P103");
  CHECK(pv13.Valid());
  std::cout<<" P101+P103: "<<pv13<<" == "<<UTL_GetInternalPinML(pv13).GetFilteredTesterBusResource()<<std::endl;

  PinML viPins("ViPins");
  CHECK(viPins.Valid());
  std::cout<<" ViPins: "<<viPins<<" == "<<UTL_GetInternalPinML(viPins).GetFilteredTesterBusResource()<<std::endl;

  PinML allPins("AllPins");
  CHECK(allPins.Valid());
  std::cout<<" AllPins: "<<allPins<<" == "<<UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()<<std::endl;

  PinML noDPs0("AllPins-DPGs0_1");
  CHECK(noDPs0.Valid());
  std::cout<<" noDPs0: "<<noDPs0<<" == "<<UTL_GetInternalPinML(noDPs0).GetFilteredTesterBusResource()<<std::endl;

  PSM.Connect(viPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(viPins), PSM_ConnectModeM1D(viPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(gxNoAttnPins,PSM_Disconnected);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxNoAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(gxAttnPins);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxAttnPins,PSM_Attenuate);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Attenuate));

  PSM.Connect(gxAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(ps0);

  PSM_ConnectModeM1D expVal(ps0.GetNumPins(), PSM_Disconnected);
  setExpectValue(ps0, PSM_Disconnected, expVal);
  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(pv13);
  PSM_ConnectModeM1D expVal2(pv13.GetNumPins(), PSM_Disconnected);
  setExpectValue(pv13, PSM_Disconnected, expVal2);
  CHECK_EQUAL(PSM.GetConnectMode(pv13), expVal2);
  PinML noPv13(allPins - pv13);
  PSM.Connect(pv13);
  PSM.Connect(gxAttnPins, PSM_DirectConnect);
  CHECK(allowAttenDiffs(noPv13, PSM.GetConnectMode(noPv13), PSM_DirectConnect));

  PSM.Connect(allPins, PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
  PSM.Disconnect(ps0);

  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
}

TEST(SiteControl)
{
  Sites startSites(ActiveSites);
  Sites loadedSites(LoadedSites);

  if(LoadedSites.IsSiteEnabled(SITE_12)) {
      RunTime.SetActiveSites(SITE_1+SITE_3+SITE_5+SITE_8);
  }
  else
      RunTime.SetActiveSites(SITE_2);

  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<"  Startup=" <<startSites<<std::endl;


  PinML ps0("DPGs0_1");
  CHECK(ps0.Valid());
  std::cout<<" P000: "<<ps0<<" == "<<UTL_GetInternalPinML(ps0).GetFilteredTesterBusResource()<<std::endl;

  PinML gxPins("GxPins");
  CHECK(gxPins.Valid());
  std::cout<<" GxPins: "<<gxPins<<" == "<<UTL_GetInternalPinML(gxPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxAttnPins("GxAttnPins");
  CHECK(gxAttnPins.Valid());
  std::cout<<" GxAttnPins: "<<gxAttnPins<<" == "<<UTL_GetInternalPinML(gxAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxNoAttnPins("GxNoAttnPins");
  CHECK(gxNoAttnPins.Valid());
  std::cout<<" GxNoAttnPins: "<<gxNoAttnPins<<" == "<<UTL_GetInternalPinML(gxNoAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML pv13("P101+P103");
  CHECK(pv13.Valid());
  std::cout<<" P101+P103: "<<pv13<<" == "<<UTL_GetInternalPinML(pv13).GetFilteredTesterBusResource()<<std::endl;

  PinML viPins("ViPins");
  CHECK(viPins.Valid());
  std::cout<<" ViPins: "<<viPins<<" == "<<UTL_GetInternalPinML(viPins).GetFilteredTesterBusResource()<<std::endl;

  PinML allPins("AllPins");
  CHECK(allPins.Valid());
  std::cout<<" AllPins: "<<allPins<<" == "<<UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()<<std::endl;

  PinML noDPs0("AllPins-DPGs0_1");
  CHECK(noDPs0.Valid());
  std::cout<<" noDPs0: "<<noDPs0<<" == "<<UTL_GetInternalPinML(noDPs0).GetFilteredTesterBusResource()<<std::endl;

  PSM.Connect(viPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(viPins), PSM_ConnectModeM1D(viPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(gxNoAttnPins,PSM_Disconnected);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxNoAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(gxAttnPins);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxAttnPins,PSM_Attenuate);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Attenuate));

  PSM.Connect(gxAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(ps0);

  PSM_ConnectModeM1D expVal(ps0.GetNumPins(), PSM_Disconnected);
  setExpectValue(ps0, PSM_Disconnected, expVal);
  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(pv13);
  PSM_ConnectModeM1D expVal2(pv13.GetNumPins(), PSM_Disconnected);
  setExpectValue(pv13, PSM_Disconnected, expVal2);
  CHECK_EQUAL(PSM.GetConnectMode(pv13), expVal2);
  PinML noPv13(allPins - pv13);
  PSM.Connect(pv13);
  PSM.Connect(gxAttnPins, PSM_DirectConnect);
  CHECK(allowAttenDiffs(noPv13, PSM.GetConnectMode(noPv13), PSM_DirectConnect));

  PSM.Connect(allPins, PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
  PSM.Disconnect(ps0);

  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));

  RunTime.SetActiveSites(startSites);
}

TEST(SiteControl2)
{
  Sites startSites(ActiveSites);
  Sites loadedSites(LoadedSites);

  SitesContext ldCxt(LOADED_SITES_TYPE);

  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<"  Startup=" <<startSites<<std::endl;

  PinML ps0("DPGs0_1");
  CHECK(ps0.Valid());
  std::cout<<" P000: "<<ps0<<" == "<<UTL_GetInternalPinML(ps0).GetFilteredTesterBusResource()<<std::endl;

  PinML gxPins("GxPins");
  CHECK(gxPins.Valid());
  std::cout<<" GxPins: "<<gxPins<<" == "<<UTL_GetInternalPinML(gxPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxAttnPins("GxAttnPins");
  CHECK(gxAttnPins.Valid());
  std::cout<<" GxAttnPins: "<<gxAttnPins<<" == "<<UTL_GetInternalPinML(gxAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxNoAttnPins("GxNoAttnPins");
  CHECK(gxNoAttnPins.Valid());
  std::cout<<" GxNoAttnPins: "<<gxNoAttnPins<<" == "<<UTL_GetInternalPinML(gxNoAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML pv13("P101+P103");
  CHECK(pv13.Valid());
  std::cout<<" P101+P103: "<<pv13<<" == "<<UTL_GetInternalPinML(pv13).GetFilteredTesterBusResource()<<std::endl;

  PinML viPins("ViPins");
  CHECK(viPins.Valid());
  std::cout<<" ViPins: "<<viPins<<" == "<<UTL_GetInternalPinML(viPins).GetFilteredTesterBusResource()<<std::endl;

  PinML allPins("AllPins");
  CHECK(allPins.Valid());
  std::cout<<" AllPins: "<<allPins<<" == "<<UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()<<std::endl;

  PinML noDPs0("AllPins-DPGs0_1");
  CHECK(noDPs0.Valid());
  std::cout<<" noDPs0: "<<noDPs0<<" == "<<UTL_GetInternalPinML(noDPs0).GetFilteredTesterBusResource()<<std::endl;

  PSM.Connect(viPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(viPins), PSM_ConnectModeM1D(viPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(gxNoAttnPins,PSM_Disconnected);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxNoAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(gxAttnPins);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxAttnPins,PSM_Attenuate);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Attenuate));

  PSM.Connect(gxAttnPins,PSM_Disconnected);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(ps0);

  PSM_ConnectModeM1D expVal(ps0.GetNumPins(), PSM_Disconnected);
  setExpectValue(ps0, PSM_Disconnected, expVal);
  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));

  PSM.Disconnect(pv13);
  PSM_ConnectModeM1D expVal2(pv13.GetNumPins(), PSM_Disconnected);
  setExpectValue(pv13, PSM_Disconnected, expVal2);
  CHECK_EQUAL(PSM.GetConnectMode(pv13), expVal2);
  PinML noPv13(allPins - pv13);
  PSM.Connect(pv13);
  PSM.Connect(gxAttnPins, PSM_DirectConnect);
  CHECK(allowAttenDiffs(noPv13, PSM.GetConnectMode(noPv13), PSM_DirectConnect));

  PSM.Connect(allPins, PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
  PSM.Disconnect(ps0);

  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
}

TEST(NegativeTests)
{
  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<std::endl;

  PinML ps0("DPGs0_1");
  CHECK(ps0.Valid());
  std::cout<<" P000: "<<ps0<<" == "<<UTL_GetInternalPinML(ps0).GetFilteredTesterBusResource()<<std::endl;

  PinML gxPins("GxPins");
  CHECK(gxPins.Valid());
  std::cout<<" GxPins: "<<gxPins<<" == "<<UTL_GetInternalPinML(gxPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxAttnPins("GxAttnPins");
  CHECK(gxAttnPins.Valid());
  std::cout<<" GxAttnPins: "<<gxAttnPins<<" == "<<UTL_GetInternalPinML(gxAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML gxNoAttnPins("GxNoAttnPins");
  CHECK(gxNoAttnPins.Valid());
  std::cout<<" GxNoAttnPins: "<<gxNoAttnPins<<" == "<<UTL_GetInternalPinML(gxNoAttnPins).GetFilteredTesterBusResource()<<std::endl;

  PinML pv13("P101+P103");
  CHECK(pv13.Valid());
  std::cout<<" P101+P103: "<<pv13<<" == "<<UTL_GetInternalPinML(pv13).GetFilteredTesterBusResource()<<std::endl;

  PinML viPins("ViPins");
  CHECK(viPins.Valid());
  std::cout<<" ViPins: "<<viPins<<" == "<<UTL_GetInternalPinML(viPins).GetFilteredTesterBusResource()<<std::endl;

  PinML allPins("AllPins");
  CHECK(allPins.Valid());
  std::cout<<" AllPins: "<<allPins<<" == "<<UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()<<std::endl;

  PinML noDPs0("AllPins-DPGs0_1");
  CHECK(noDPs0.Valid());
  std::cout<<" noDPs0: "<<noDPs0<<" == "<<UTL_GetInternalPinML(noDPs0).GetFilteredTesterBusResource()<<std::endl;

  PSM.Connect(viPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(viPins), PSM_ConnectModeM1D(viPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(viPins,PSM_Attenuate); // error

  PSM.Connect(gxNoAttnPins,PSM_Disconnected);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxNoAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxNoAttnPins), PSM_ConnectModeM1D(gxNoAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(gxNoAttnPins,PSM_Attenuate); // error

  PSM.Disconnect(gxAttnPins);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Disconnected));

  PSM.Connect(gxAttnPins,PSM_Attenuate);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_Attenuate));

  PSM.Connect(gxAttnPins,PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(gxAttnPins), PSM_ConnectModeM1D(gxAttnPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(ps0,PSM_Attenuate); // error
  PSM.Disconnect(ps0);

  PSM_ConnectModeM1D expVal(ps0.GetNumPins(), PSM_Disconnected);
  setExpectValue(ps0, PSM_Disconnected, expVal);
  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));

  PSM.Connect(pv13,PSM_Attenuate); // error
  PSM.Disconnect(pv13);
  PSM_ConnectModeM1D expVal2(pv13.GetNumPins(), PSM_Disconnected);
  setExpectValue(pv13, PSM_Disconnected, expVal2);
  CHECK_EQUAL(PSM.GetConnectMode(pv13), expVal2);
  PinML noPv13(allPins - pv13);
  PSM.Connect(pv13);
  PSM.Connect(gxAttnPins, PSM_DirectConnect);
  CHECK(allowAttenDiffs(noPv13, PSM.GetConnectMode(noPv13), PSM_DirectConnect));

  PSM.Connect(allPins, PSM_DirectConnect);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
  PSM.Disconnect(ps0);

  CHECK_EQUAL(PSM.GetConnectMode(ps0),  expVal);
  CHECK(allowAttenDiffs(noDPs0, PSM.GetConnectMode(noDPs0), PSM_DirectConnect));

  PSM.Connect(ps0);
  CHECK_EQUAL(PSM.GetConnectMode(allPins), PSM_ConnectModeM1D(allPins.GetNumPins(), PSM_DirectConnect));
}

