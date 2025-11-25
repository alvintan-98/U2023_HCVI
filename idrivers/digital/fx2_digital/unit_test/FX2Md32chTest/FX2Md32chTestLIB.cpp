////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Vinh Doan
// Module:      FX1TestLib.cpp
// Created:     Jan 29, 2008
//
// Description:
//
// note: TPA is defined in the Makefile.eut.mk
#include <tester_config.h>
#undef TPA

#include <RunTimeData.hxx>

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

// ***************************************************************************** 
namespace {

	bool isVerbose = false; // for debug verbose mode
	std::string const DRIVERS[] = {"x_system", "awgmw", ""};
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}
// ******************************************************************************************************
TEST(FX2PinAttributes)
{
    cout << "Running FX2 Pin Attribute Test " << endl;

    UnitTestSetupObjects setupObjects("MPSA");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

	PinML AD_bus = "AD_bus";
	PinML AD0 = "AD0";

	CHECK(AD_bus.Valid());

        int num_loaded_sites = 0;
        const UTL::SITE *loaded_sites;
        loaded_sites = UTL_SiteInfo::GetLoadedSites (num_loaded_sites);
        const utl_IPinML ipins = UTL_GetInternalPinML(AD_bus);
   
        for (int jj = 0; jj < num_loaded_sites; jj++) {
            for (utl_IPinMLIter ii = ipins.Begin(loaded_sites[jj]); !ii.End(); ii++) {
                 int pin_pgid = (*ii).GetPgid();
                 utl_PinSRec rec = ipins.GetFilteredPinRec(loaded_sites[jj], (*ii).GetPinIndex());
                 evTestChAttr *ch_attrs = ev_conf.GetTesterChannelAttr(rec.GetInstance ());
                 evTestChAttr pin_attrs= ev_conf.GetPinAttr(pin_pgid, loaded_sites[jj]);
                 
		 if ( !loaded_sites[jj]  ) {
		     continue;
		 }		 // we now have the pin attr and the tester channel attr, are they correct?
		 if ( ch_attrs && (ch_attrs->IsAttrFlagSet(evAttr_PECHD)) ) {
		    // we have an FX2 channel does the pin agree?
		    CHECK( pin_attrs.IsAttrFlagSet( evAttr_PECHD ) );
		    if ( rec.GetInstance() > 511 ) {
		        // both attrs should have MD32CH set
			CHECK( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) );
			if ( !pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
			CHECK( ch_attrs->IsAttrFlagSet( evAttr_MD32CH ) );
			if (!ch_attrs->IsAttrFlagSet( evAttr_MD32CH )  ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
		    }
		    else if( ch_attrs->IsAttrFlagSet( evAttr_MD32CH ) ){
			CHECK( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) );
			if ( !pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
		    }
		    else {
			CHECK( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) == false );
			if ( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
		    }
                 }
		 else {
		     // cannot have MD32CH flag set, not an FX2
			CHECK( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) == false );
			if ( pin_attrs.IsAttrFlagSet( evAttr_MD32CH ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
			CHECK( ch_attrs->IsAttrFlagSet( evAttr_MD32CH ) == false );
			if ( ch_attrs->IsAttrFlagSet( evAttr_MD32CH ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
		        CHECK( pin_attrs.IsAttrFlagSet( evAttr_PECHD ) == false );
			if ( pin_attrs.IsAttrFlagSet( evAttr_PECHD ) ) {
			    cout << "pin Pgid " << pin_pgid << ", test ch " << rec.GetInstance() << endl;
			}
		 }
            }
        }
    }
}

