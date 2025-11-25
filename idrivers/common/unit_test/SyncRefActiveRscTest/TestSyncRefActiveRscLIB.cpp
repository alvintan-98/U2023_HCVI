#include <RunTimeData.hxx>
#include <Pgid.hxx>
#include <shmem_struct.h>
#include <evc_Pgid.hxx>
#include <rtts_stubs.h>
#include <TIPattern.hxx>

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxUtso.h>
#include <UTLSyncReference.h>

TEST(TestSyncResolve)
{
    extern bool LtxUnitTestProgram;                     \
    void doExecuteProgramLoad(); // in Ghost.cxx

    EVO_Flow *startFlow = dynamic_cast<EVO_Flow*>(TR_FindSymbol("Template_Flow", EV_NEW_FLOW));
    CHECK(startFlow != NULL);

    {
        
        // disable site 2, this causes only Site1 to to be the ony site for the HSI1X in slot 9
        // because the sites are split by the first test, the first execution of the SerDesTest with execute with site3 and site4
        // and the second execution of the SerDesTest with execute with site1. In the past the second execution
        // did not cause the resolve to occur again, and the syncRefs would not be resolved for the board in slot 9.
        ev_SiteInfo &enabled_sites = EV_CURTP->GetEnabledSites();
        ev_PackedSiteInfo siteToRemove;
        siteToRemove.AddSite(SITE_2);
        enabled_sites.RemoveSite(siteToRemove);

        // Execute the flow
        startFlow->Execute();

        
        enabled_sites.AddSite(siteToRemove);

    }

    {
        // make the on load flow execute again
        EV_CURTP->ResetChangeFlags(EVG_ONLOAD_FLOW_DONE);

        SysSyncReferenceMgr* syncMgr = SysSyncReferenceMgr::Instance();
        CHECK(syncMgr != NULL);
        
        // clear all syncref resolves, this is the first time to resolve for this flow.
        syncMgr->clearAllSyncRefBySectionNum();

        startFlow->Execute();

        // execute the start flow. This will do a syncRef resolve for SITE1 rscs
        // followed by a syncRef resolve for SITE2, SITE3, and SITE4 resources
        // This will pass with no errors.
        //        doExecuteProgramLoad(); 
    }

}

