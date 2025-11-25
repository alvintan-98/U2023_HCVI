#include    "NhSource.h"

StringS     ljc_comment         = "NightHawk_LowJitterClock_Ljc";

NhLjc NHLJC;

NhLjc::NhLjc()
{
}

NhLjc::~NhLjc()
{
}

void NhLjc::NhRfSrcLjc  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_ljc_setup)
{
ProfileTT::SnapProfileTTimeDetail("LjcCw_StartSyntax");
    static BoolS first_run = true;
    if (ShowDetails_Ljc)
    {
        printf("LJC Unison\n");
    }

    RF.DefineSetup          ( source_ljc_setup, nh_port, RF_SOURCE_CW);
    ProfileTT::SnapProfileTTimeDetail("Ljc_DefineSetup");

    RF.ResolveSetup         ( source_ljc_setup );
    ProfileTT::SnapProfileTTimeDetail("Ljc_ResolveSetup");
    
    RF.SetTimeout           (1);
    ProfileTT::SnapProfileTTimeDetail("Ljc_SetTimeout");
    
    RF.SelectSetup          ( source_ljc_setup);
    ProfileTT::SnapProfileTTimeDetail("Ljc_SelectSetup");
                        
    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_LJC     (nh_port, nh_frequency, nh_power_lvl_offset);           
    ProfileTT::SnapProfileTTimeDetail("Ljc_GetCalfactor");

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    RF.ConnectDutClk        (nh_port);
    ProfileTT::SnapProfileTTimeDetail("Ljc_SetLjc");

    RF.SetSourceDutClk      (nh_port, nh_power_level, nh_frequency);
    ProfileTT::SnapProfileTTimeDetail("Ljc_SetLjc");
    
    RF.Prepare              ();
    ProfileTT::SnapProfileTTimeDetail("Ljc_Prepare");
    
    RF.SetTimeout           ( 1000ms );
    ProfileTT::SnapProfileTTimeDetail("Ljc_SetTimeOut");
    
    TIME.Wait               (nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Ljc_RfWait");
    printf("RF.LjcCheck:           \n");

    if (ShowDetails_Ljc)
    {
        source_ljc_setup.Print();
        printf("NhLjcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    if  (ShowDetails_Ljc)
    {
    }

ProfileTT::SnapProfileTTime("Ljc_Nighthawk_Syntax");

}
