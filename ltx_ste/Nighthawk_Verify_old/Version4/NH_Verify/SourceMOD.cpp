#include    "NhSource.h"

StringS     src_mod_comment         = "NightHawk_Modulation_Source";
StringS     src_bb_mod_waveform     = "NightHawk_BB_Modulation_Source";


NhSrcMod NHSRCMOD;

NhSrcMod::NhSrcMod()
{
}

NhSrcMod::~NhSrcMod()
{
}

void NhSrcMod::SourceWaveformJames( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& FilterFreq, const BoolS& LoadWave)
{
    StringS RfSetup = "MD_LTXC_MOD_SOURCE_USER_IQ" + waveName;
    FloatS toneFreq = 1MHz;        
    FloatS FS       = 200.00MHz;    //  AWG_CW_SAMPLE_RATE

    if(LoadWave)
    {
        UnsignedS N         = 20000;        //  AWG_CW_WAVEFORM_SIZE
        FloatS FF           = FS/N;
        FloatS FilterFreq   = 40MHz;
        UnsignedS M         = UnsignedS((unsigned)(toneFreq/FF));
        FloatS1D iArray     = MATH.SineBin(N, FloatS(1.0), UnsignedS(M), FloatS(0.0));
        FloatS1D qArray     = MATH.SineBin(N, FloatS(1.0), UnsignedS(M), FloatS(MATH.Rad(FloatS(90.0))));
    
  //iArray = 1.0;
  //qArray = 0.0;
  //  iArray+=1mV;
  
        MD_MATH.NormalizeToRss  (iArray, qArray);        
        RF.DefineSetup          (RfSetup, SourcePin, RF_SOURCE_MOD);  //, RF_GEN_PER_PORT);
        RF.ResolveSetup         (RfSetup);  
        RF.SelectSetup          (RfSetup);
        RF.DeleteWaveform       (waveName);
        RF.DefineWaveform       (waveName, SourcePin, FS, FilterFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
        MD_MATH.NormalizeToRss  (iArray, qArray);  
        RF.LoadWaveform         (waveName, iArray, qArray, RF_TONE_1);     
        FloatM par;
        MD_MATH.PeakToAverage(iArray, qArray, par);      
    }
    else
    {
        RF.SelectSetup(RfSetup);
    }

    FloatM par      = 0.0;        
    FloatM level    = SourceLevel+par;

    RF.ConnectAWG           (SourcePin,RF_MODULATION_I_Q,RF_TONE_1);
    RF.SelectWaveform       (waveName, SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.EnableModulation      (SourcePin);
//    RF.SetSource(SourcePin, level,  SourceFrequency - toneFreq);
    RF.SetSource(SourcePin, level,  SourceFrequency);
    RF.Prepare();
    RF.StartAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
}



void NhSrcMod::NhRfSrcModCw  ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM loop_count , RFPerformanceS RF_Performance , FloatS nh_power_lvl , FloatS nh_wait_time, BoolS shiftLo ,  StringS  source_mod_cw_setup )
{

ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("SourceModCw_StartSyntax");
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_cw_setup, nh_port, RF_SOURCE_MOD);
ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup ( source_mod_cw_setup );
ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SetTimeout   (1);
ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
    if (false)
    {
        source_mod_cw_setup.Print();
        printf("NhSrcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    FloatS          Sample_Rate         = AWG_CW_SAMPLE_RATE; // 125.0MHz; //4.096MHz;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Source_GetLBCalfactor");

    UnsignedS       Samples             = AWG_CW_WAVEFORM_SIZE;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = false;

    NHSRCMOD.NhAwgCreateBBIQ        (nh_port, nh_bb_frequency, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform, loop_count);
ProfileTT::SnapProfileTTimeDetail("Source_CreateWaveform");
    RF.SelectSetup  (source_mod_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

//    printf("FrequencyOffsetModulation: %f\n", double(nh_bb_frequency));

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    if ( shiftLo )
    {
     // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_Performance); 
    }
    else
    {   
     // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_Performance); 
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
ProfileTT::SnapProfileTTimeDetail("Source_LevelOffset");
    RF.EnableModulation             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Source_EnableModulation");

    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_ConnectAwg");

	  RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SelectWaveform");
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformSampleRate");

    if ( nh_bb_frequency <= 0.500MHz )
    {
        RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 49.0MHz,  RF_MODULATION_I_Q);
    }
    else
    {
        RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 120.0MHz, RF_MODULATION_I_Q);
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformFilterFrequency");
  
    RF.Prepare();
ProfileTT::SnapProfileTTimeDetail("Source_Prepare");

    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    RF.SetTimeout( 1000ms );
    TIME.Wait       (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("Source_RfWait");

ProfileTT::SnapProfileTTime("SourceMOD_Nighthawk_Syntax");

}

void NhSrcMod::NhRfSrcModCw_Pulse  ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM loop_count , RFPerformanceS RF_Performance , FloatS nh_power_lvl , FloatS nh_wait_time, BoolS shiftLo ,  StringS  source_mod_cw_setup )
{

ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("SourceModCw_StartSyntax");
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_cw_setup, nh_port, RF_SOURCE_MOD);
ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup ( source_mod_cw_setup );
ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SetTimeout   (1);
ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
    if (false)
    {
        source_mod_cw_setup.Print();
        printf("NhSrcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    FloatS          Sample_Rate         = AWG_CW_SAMPLE_RATE; // 125.0MHz; //4.096MHz;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Source_GetLBCalfactor");

    UnsignedS       Samples             = AWG_CW_WAVEFORM_SIZE;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = false;

    NHSRCMOD.NhAwgCreateBBIQ_Pulse        (nh_port, nh_bb_frequency, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform, loop_count);
ProfileTT::SnapProfileTTimeDetail("Source_CreateWaveform");
    RF.SelectSetup  (source_mod_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

//    printf("FrequencyOffsetModulation: %f\n", double(nh_bb_frequency));

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    if ( shiftLo )
    {
     // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_Performance); 
    }
    else
    {   
     // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_Performance); 
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
ProfileTT::SnapProfileTTimeDetail("Source_LevelOffset");
    RF.EnableModulation             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Source_EnableModulation");

    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_ConnectAwg");

	  RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SelectWaveform");
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformSampleRate");

    if ( nh_bb_frequency <= 0.500MHz )
    {
        RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 49.0MHz,  RF_MODULATION_I_Q);
    }
    else
    {
        RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 120.0MHz, RF_MODULATION_I_Q);
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformFilterFrequency");
  
    RF.Prepare();
ProfileTT::SnapProfileTTimeDetail("Source_Prepare");

    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    RF.SetTimeout( 1000ms );
    TIME.Wait       (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("Source_RfWait");

ProfileTT::SnapProfileTTime("SourceMOD_Nighthawk_Syntax");

}

void NhSrcMod::NhRfSrcModCwMarker  ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM2D &my_marker_waveform,  FloatS nh_power_lvl , FloatS nh_wait_time, BoolS shiftLo ,  StringS  source_mod_cw_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("SourceModCw_StartSyntax");
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_cw_setup, nh_port, RF_SOURCE_MOD);
ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup ( source_mod_cw_setup );
ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SetTimeout   (1);
ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
    if (false)
    {
        source_mod_cw_setup.Print();
        printf("NhSrcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    FloatS          Sample_Rate         = AWG_CW_SAMPLE_RATE; // 125.0MHz; //4.096MHz;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Source_GetLBCalfactor");

    UnsignedS       Samples             = AWG_CW_WAVEFORM_SIZE;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = false;

    RF.ClearAWGMarker                   (src_bb_mod_waveform, nh_port, RF_MODULATION_I_Q, RF_TONE_1);
    RF.DisableAWGMarker                 (nh_port, DSP_MARKER_ALL, RF_MODULATION_I_Q, RF_TONE_1 );
    
    NHSRCMOD.NhAwgCreateBBIQ            (nh_port, nh_bb_frequency, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform, 0);
 // RF.EnableAWGMarker                  (nh_port, DSP_MARKER_ALL, RF_MODULATION_I_Q, RF_TONE_1 );
 // RF.EnableAWGMarker                  (nh_port, DSP_MARKER_1,   RF_MODULATION_I_Q, RF_TONE_1 );
 // NHSRCMOD.NhAwgCreateBBIQ_Marker     (src_bb_mod_waveform, nh_port, my_marker_waveform );

    if (false)
    {
    std::vector <unsigned>  markerLocs;
    markerLocs.push_back(4);
//    markerLocs.push_back(4);

printf("Marker Check : \n");
//markerLocs.Print();                        
printf("Marker Check : \n");

        NhSrcMod::SetMarker0( markerLocs, false, true);
        NhSrcMod::SetMarker1( markerLocs, false, true);
    }
      
    RF.SelectSetup  (source_mod_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

//    printf("FrequencyOffsetModulation: %f\n", double(nh_bb_frequency));

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    if ( shiftLo )
    {
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
    }
    else
    {   
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
 // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
ProfileTT::SnapProfileTTimeDetail("Source_LevelOffset");
    RF.EnableModulation             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Source_EnableModulation");
    RF.EnableAWGMarker              (nh_port, DSP_MARKER_ALL, RF_MODULATION_I_Q, RF_TONE_1 );
ProfileTT::SnapProfileTTimeDetail("Source_EnableModulation");

    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_ConnectAwg");

	  RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SelectWaveform");
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformSampleRate");
//	  RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, Sample_Rate/, RF_MODULATION_I_Q);
//	  RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 49.0MHz, RF_MODULATION_I_Q);
	  RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 120.0MHz, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformFilterFrequency");
 
    RF.SetAWGStaticDCOnStop (nh_port,   0.5, RF_MODULATION_I_Q, RF_TONE_1);
     
    RF.Prepare();
ProfileTT::SnapProfileTTimeDetail("Source_Prepare");

//  RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 

    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    RF.SetTimeout( 1000ms );
    TIME.Wait       (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("Source_RfWait");


    BoolM1D awgmarkers_enabled;
    awgmarkers_enabled = RF.GetAWGMarkerState (nh_port, DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1 );
printf("Marker enabled : \n");
awgmarkers_enabled.Print();
printf("Marker enabled : \n");

    if (false)
    {
    std::vector <unsigned>  markerLocs;
    markerLocs.push_back(4);
//    markerLocs.push_back(4);

printf("Marker Check : \n");
//markerLocs.Print();                        
printf("Marker Check : \n");

        NhSrcMod::SetMarker0( markerLocs, true, true);
        NhSrcMod::SetMarker1( markerLocs, true, true);
    }


ProfileTT::SnapProfileTTime("SourceMOD_Nighthawk_Syntax");

}

void NhSrcMod::NhRfSrcModCwTrig  ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, IntS trigger_option, UnsignedM loop_count, FloatS nh_power_lvl , FloatS nh_wait_time, BoolS shiftLo ,  StringS  source_mod_cw_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("SourceModCw_StartSyntax");
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_cw_setup, nh_port, RF_SOURCE_MOD);
ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup ( source_mod_cw_setup );
ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SetTimeout   (RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
    if (false)
    {
        source_mod_cw_setup.Print();
        printf("NhSrcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    FloatS          Sample_Rate         = AWG_CW_SAMPLE_RATE; // 125.0MHz; //4.096MHz;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           

    UnsignedS       Samples             = AWG_CW_WAVEFORM_SIZE;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = false;
    
    NHSRCMOD.NhAwgCreateBBIQ        (nh_port, nh_bb_frequency, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform, loop_count);
    RF.SelectSetup  (source_mod_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

//    printf("FrequencyOffsetModulation: %f\n", double(nh_bb_frequency));

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    if ( shiftLo )
    {
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
    }
    else
    {   
        RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
    }
ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
 // RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency , RF_PERFORMANCE_HIGH_LINEARITY); 
    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
ProfileTT::SnapProfileTTimeDetail("Source_LevelOffset");
    RF.EnableModulation             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Source_EnableModulation");

    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_ConnectAwg");

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
     // RF.ConnectTrigger           ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING );
     // RF.SetEnvelopeTriggerLevel  ( nh_port, trigger_level, 1);      // ( nh_port, 0.001, 1);
    }
    else if (trigger_option == 2)
    {
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING );
     // RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_LOW );
    }
    else if (trigger_option == 3)
    {
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START         , DSP_TRIGGER_RISING );
     // RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START         , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 4)
    {
        RF.ConnectTrigger           ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 5)
    {
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }

ProfileTT::SnapProfileTTimeDetail("Source_SetTrigger");

	 RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SelectWaveform");
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformSampleRate");
//	 RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, Sample_Rate/, RF_MODULATION_I_Q);
	 RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 49.0MHz,  RF_MODULATION_I_Q);
 // RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, 120.0MHz, RF_MODULATION_I_Q);
ProfileTT::SnapProfileTTimeDetail("Source_SetWaveformFilterFrequency");

    RF.Prepare();
ProfileTT::SnapProfileTTimeDetail("Source_Prepare");
        source_mod_cw_setup.Print();

 // RF.SetSource          (nh_port, nh_power_lvl, nh_frequency - nh_bb_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 

    if (true)
    { 
     // RF.ConnectTrigger           (nh_port, DSP_TRIGGER_START, DSP_TRIGGER_RISING );
        RF.StartAWG                 (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    }
    else
    {
        RF.StartAWG                 (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    }

ProfileTT::SnapProfileTTimeDetail("Source_StartAwg");
    RF.SetTimeout( 1000ms );
    TIME.Wait       (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("Source_RfWait");

ProfileTT::SnapProfileTTime("SourceMOD_Nighthawk_Syntax");

}

void NhSrcMod::NhRfSrcModZigbee  ( PinM nh_port, FloatS nh_frequency, FloatS nh_if_frequency, IntS zigbee_waveform, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_mod_setup)
{
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_setup, nh_port, RF_SOURCE_MOD);
    RF.ResolveSetup ( source_mod_setup );
    RF.SetTimeout   (1);
    RF.SelectSetup  (source_mod_setup);
    if (show_test_details)
    {
        source_mod_setup.Print();
    }

    FloatS          Sample_Rate         = 16.0MHz; // 200.0MHz; // 4.096MHz;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           

    UnsignedS       Samples             = 8192;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = true;

    RF.ConnectAWG                       (nh_port, RF_MODULATION_I_Q);
    
    NHSRCMOD.NhAwgCreateZigbee      (nh_port, zigbee_waveform, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform);

	 RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
 // RF.SetWaveformLoopCount         (src_bb_mod_waveform, 10, RF_MODULATION_I_Q, RF_TONE_1);
	 RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, Sample_Rate/2, RF_MODULATION_I_Q);
    RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_if_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
    RF.EnableModulation             (nh_port);

    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
  
//    RF.SetAWGCommonModeOffset       (nh_port, i_offset, RF_MODULATION_I, RF_TONE_1);  // Maybe not needed
//    RF.SetAWGCommonModeOffset       (nh_port, q_offset, RF_MODULATION_Q, RF_TONE_1);  // Maybe not needed
//    RF.SetAWGGain                   (nh_port, 0.707, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1); 
    RF.Prepare();

    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
    TIME.Wait                       (nh_wait_time);                

}

//void NhSrcMod::NhRfSrcModZigbee  ( PinML nh_port, FloatS nh_frequency, FloatS nh_if_frequency, IntS zigbee_waveform, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_mod_setup)
//{
//    static BoolS first_run = true;
//
//    if (show_test_details)
//    {
//        printf("Src Unison\n");
//    }
//
//    RF.DefineSetup  ( source_mod_setup, nh_port, RF_SOURCE_MOD);
//    RF.ResolveSetup ( source_mod_setup );
//    RF.SetTimeout   (1);
//    RF.SelectSetup  (source_mod_setup);
//    if (false)
//    {
//        source_mod_setup.Print();
//    }
//
//    RF.ConnectAWG                       (nh_port, RF_MODULATION_I_Q);
//
//    FloatS          i_offset            = 0.0;
//    FloatS          q_offset            = 0.0;
//    FloatS          i_gain              = 1.0;
//    FloatS          q_gain              = 1.0;
//    FloatS          Sample_Rate         = 16.0MHz; // 200.0MHz; // 4.096MHz;
//    FloatS          nh_power_lvl_offset = 0.0;
//    UnsignedS       Samples             = 8192;
//    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
//    BoolS           load_wave           = true;
//    BoolS           scale_waveform      = true;
//    
////    printf("MeasureNightHawk Test 3:\n ");
//    NHSRCMOD.NhAwgCreateZigbee      (nh_port, zigbee_waveform, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform);
////    printf("MeasureNightHawk Test 4:\n ");
//
//	  RF.SelectWaveform              (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
//    printf("MeasureNightHawk Test 6:\n ");
//    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
//    printf("MeasureNightHawk Test 7:\n ");
////    RF.SetWaveformLoopCount          (src_bb_mod_waveform, 10, RF_MODULATION_I_Q, RF_TONE_1);
//	  RF.SetWaveformFilterFrequency  (src_bb_mod_waveform, Sample_Rate/2, RF_MODULATION_I_Q);
//    printf("MeasureNightHawk Test 8:\n ");
//    RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_if_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
//    RF.EnableModulation             (nh_port);
//
//    printf("MeasureNightHawk Test 9:\n ");
//    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
//    printf("MeasureNightHawk Test 10:\n ");
//    printf("MeasureNightHawk Test 11:\n ");
//    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
//  
//    RF.SetAWGCommonModeOffset       (nh_port, i_offset, RF_MODULATION_I, RF_TONE_1);  // Maybe not needed
//    printf("MeasureNightHawk Test 12:\n ");
//    RF.SetAWGCommonModeOffset       (nh_port, q_offset, RF_MODULATION_Q, RF_TONE_1);  // Maybe not needed
//    printf("MeasureNightHawk Test 13:\n ");
////    RF.SetAWGGain                   (nh_port, i_gain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);     
//    printf("MeasureNightHawk Test 14:\n ");
////    RF.SetAWGGain                   (nh_port, q_gain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1); 
//    printf("MeasureNightHawk Test 15:\n ");
//    RF.SetAWGGain                   (nh_port, 0.707, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1); 
//    printf("MeasureNightHawk Test 15:\n ");
//    RF.Prepare();
//
//    printf("MeasureNightHawk Test 16:\n ");
//    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
//    printf("MeasureNightHawk Test 17:\n ");
//    TIME.Wait       (nh_wait_time);                
//    printf("MeasureNightHawk Test 18:\n ");
//
//}

void NhSrcMod::NhRfSrcModWifi  ( PinM nh_port, FloatS nh_frequency, FloatS nh_if_frequency, IntS wifi_waveform, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_mod_setup)
{
    static BoolS first_run = true;

    if (show_test_details)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup  ( source_mod_setup, nh_port, RF_SOURCE_MOD);
    RF.ResolveSetup ( source_mod_setup );
    RF.SetTimeout   (1);
    RF.SelectSetup  (source_mod_setup);
    if (false)
    {
        source_mod_setup.Print();
    }

    RF.ConnectAWG                       (nh_port, RF_MODULATION_I_Q);

    FloatS          Sample_Rate         = 16.0MHz; // 200.0MHz; // 4.096MHz;
    
    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           

    UnsignedS       Samples             = 8192;
    RFSamplingModeS SamplingMode        = RF_SAMPLING_AUTO;
    BoolS           load_wave           = true;
    BoolS           scale_waveform      = true;
    FloatS          rf_if_frequency;

    NHSRCMOD.NhAwgCreateWiFi        (nh_port, wifi_waveform, rf_if_frequency, Sample_Rate, Samples, SamplingMode, src_bb_mod_waveform, nh_bbi_waveform, nh_bbq_waveform, load_wave, scale_waveform);
    Samples                         = nh_bbi_waveform.GetSize();
    
	 RF.SelectWaveform               (src_bb_mod_waveform, nh_port,       RF_MODULATION_I_Q);
    RF.SetWaveformSampleRate        (src_bb_mod_waveform, Sample_Rate,   RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency   (src_bb_mod_waveform, Sample_Rate/2, RF_MODULATION_I_Q);
    RF.SetSource                    (nh_port, nh_power_lvl, nh_frequency - nh_if_frequency, RF_PERFORMANCE_HIGH_LINEARITY); 
    RF.EnableModulation             (nh_port);

    RF.SetSourceLevelOffset         (nh_port, nh_power_lvl_offset);
    RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
  
    RF.Prepare();

    RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
    TIME.Wait                       (nh_wait_time);                

}


void NhSrcMod::NhAwgCreateBBIQ_Marker ( StringS my_bb_waves, PinM nh_port, UnsignedM2D &my_marker_waveform )
{   //  Create and load Baseband IQ Waveform 

    RF.LoadAWGMarkers               (my_bb_waves, nh_port, DSP_MARKER_1, my_marker_waveform, RF_MODULATION_I_Q, RF_MODULATION_I_Q, RF_TONE_1 );
    
}


void NhSrcMod::NhAwgCreateBBIQ ( PinM nh_port, FloatS nh_bb_frequency, FloatS Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &my_bbi_waveform, FloatS1D &my_bbq_waveform, BoolS load_wave, BoolS scale_waveform, UnsignedM loop_count )
{   //  Create and load Baseband IQ Waveform 
    FloatS1D  tone_array_i  (Samples), tone_array_q (Samples);
    IntS   swg_tone_bin     = RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples); 
    FloatS tone_amp         = 1.0, tone_phase = 0.0;

    PinM            BB_I            = "AWGNH1";
    PinM            BB_Q            = "AWGNH2";

    //SamplingMode   = RF_SAMPLING_AUTO\, #RF_MINIMUM_INTERPOLATION\, #RF_ZERO_ORDER_HOLD
    if (load_wave)
    {
        tone_array_i[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i                     = MATH.InverseFFT (tone_array_i ); 
        tone_phase  = tone_phase - 90.0 ;   
        tone_array_q[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_q[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad  (tone_phase )) * (tone_amp);
		   tone_array_q                     = MATH.InverseFFT (tone_array_q);
        
 		   if ( false )
        {
            tone_array_i                    = 0.6*tone_array_i;
  		       tone_array_q                    = 0.6*tone_array_q;
            MD_MATH.ScaleXSinX              ( tone_array_i, tone_array_q );     
        }
        else
        {
            MD_MATH.NormalizeToRss          ( tone_array_i, tone_array_q);
        }

        if (false)
        {
    		    tone_array_i                     = 0.0; 
 		       tone_array_q                     = 0.0;
        }

        RF.DefineWaveform   	   (my_bb_waves, nh_port ,Sample_Rate, Sample_Rate/2, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1 );

        if (scale_waveform)
        {
          // RF.LoadWaveform    (my_bb_waves,  tone_array_i,   tone_array_q, true, RF_TONE_1);
             RF.LoadWaveform    (my_bb_waves,  tone_array_i,   tone_array_q,       RF_TONE_1);
        }     
        else
        {
            RF.LoadWaveform     (my_bb_waves,  tone_array_i,   tone_array_q,       RF_TONE_1);
        }
        RF.SetWaveformLoopCount (my_bb_waves, loop_count, RF_MODULATION_I_Q, RF_TONE_1);

        //load_wave = false;
        my_bbi_waveform = tone_array_i;
        my_bbq_waveform = tone_array_q;
        
    }
 } 

void NhSrcMod::NhAwgCreateBBIQ_Pulse ( PinM nh_port, FloatS nh_bb_frequency, FloatS Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &my_bbi_waveform, FloatS1D &my_bbq_waveform, BoolS load_wave, BoolS scale_waveform, UnsignedM loop_count )
{   //  Create and load Baseband IQ Waveform 
    FloatS1D  tone_array_i  (Samples), tone_array_q (Samples);
    IntS   swg_tone_bin     = RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples); 
    FloatS tone_amp         = 1.0, tone_phase = 0.0;

    PinM            BB_I            = "AWGNH1";
    PinM            BB_Q            = "AWGNH2";

    //SamplingMode   = RF_SAMPLING_AUTO\, #RF_MINIMUM_INTERPOLATION\, #RF_ZERO_ORDER_HOLD
    if (load_wave)
    {
        tone_array_i[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i                     = MATH.InverseFFT (tone_array_i ); 
        tone_phase  = tone_phase - 90.0 ;   
        tone_array_q[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_q[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad  (tone_phase )) * (tone_amp);
		   tone_array_q                     = MATH.InverseFFT (tone_array_q);
        
 		   if ( false )
        {
            tone_array_i                    = 0.6*tone_array_i;
  		       tone_array_q                    = 0.6*tone_array_q;
            MD_MATH.ScaleXSinX              ( tone_array_i, tone_array_q );     
        }
        else
        {
            MD_MATH.NormalizeToRss          ( tone_array_i, tone_array_q);
        }

        if (false)
        {
    		    tone_array_i                     = 0.0; 
 		       tone_array_q                     = 0.0;
        }

        if (false)
        {

        }
        else
        {
         // tone_array_i_new               = 0.0; 
            for ( int index_num = 0 ; index_num < ( 0 + (Samples/8) ) ; index_num++)
         // for ( int index_num = 0 ; index_num < ( number_samples - (number_samples/128) ) ; index_num++)
            {        
        	    tone_array_i[index_num] = 0.0; 
        	    tone_array_q[index_num] = 0.0; 
            }
        }

        RF.DefineWaveform   	   (my_bb_waves, nh_port ,Sample_Rate, Sample_Rate/2, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1 );

        if (scale_waveform)
        {
          // RF.LoadWaveform    (my_bb_waves,  tone_array_i,   tone_array_q, true, RF_TONE_1);
             RF.LoadWaveform    (my_bb_waves,  tone_array_i,   tone_array_q,       RF_TONE_1);
        }     
        else
        {
            RF.LoadWaveform     (my_bb_waves,  tone_array_i,   tone_array_q,       RF_TONE_1);
        }
        RF.SetWaveformLoopCount (my_bb_waves, loop_count, RF_MODULATION_I_Q, RF_TONE_1);

        //load_wave = false;
        my_bbi_waveform = tone_array_i;
        my_bbq_waveform = tone_array_q;
        
    }
 } 

void NhSrcMod::NhAwgCreateZigbee ( PinM nh_port, IntS zigbee_waveform, FloatS &Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, BoolS load_wave, BoolS scale_waveform )
{   //  Create and load Zigbee IQ Waveform 
 
              Samples           =  8192;
              Sample_Rate       = 16MHz;
    FloatS    FilterFreq        = 50MHz; 
    FloatS    tone_amp          = 1.0, tone_phase = 0.0;
 
    FloatS1D  tone_array_i      (Samples), tone_array_q (Samples);

    FloatS1D  tone_array_i_new  (Samples), tone_array_q_new(Samples);
    FloatS    Sample_Rate_New;
    
    if (load_wave)
    {

        if  ( zigbee_waveform == 1 ) 
        {
            MD_MATH.GetFloatArray (SYS.GetProgramPath()+"WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_q.bin", tone_array_q);
            MD_MATH.GetFloatArray (SYS.GetProgramPath()+"WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_i.bin", tone_array_i);
       }
 
        VSA.Math.QuadraturePhaseCorrection(tone_array_i, tone_array_q, 0.490);   //1.5 degrees according to vsa
        tone_array_q*=MATH.Pow      (FloatS(10.0), FloatS(0.065/20.0));
 
        nh_bbi_waveform = tone_array_i;
        nh_bbq_waveform = tone_array_q;

        FloatS  n_interp;
        NHMISCRF.CheckWaveform    (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New, n_interp );
        Sample_Rate = Sample_Rate_New;
        MD_MATH.NormalizeToRss      (tone_array_i_new, tone_array_q_new);

//    printf("RFAWG.Setup :    %f\n", double(Sample_Rate_New));
//    printf("RFAWG.Setup :    %f\n", double(FilterFreq));

        RF.DefineWaveform   	    (my_bb_waves, nh_port, Sample_Rate_New, FilterFreq,    RF_MODULATION_I_Q, RF_TONE_1 );
        if (scale_waveform)
        {
            RF.LoadWaveform      (my_bb_waves, tone_array_i_new,tone_array_q_new, true,RF_TONE_1);
        }
        else
        {
            RF.LoadWaveform      (my_bb_waves, tone_array_i_new, tone_array_q_new, RF_TONE_1);
        }


    }
}    

void NhSrcMod::NhAwgCreateWiFi ( PinM nh_port, IntS wifi_waveform, FloatS &IF_Frequency, FloatS &Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, BoolS load_wave, BoolS scale_waveform )
{   //  Create and load Zigbee IQ Waveform 
 
              Samples       =  16384;
              Sample_Rate   = 80MHz*2;
              IF_Frequency  = 20MHz;
    FloatS    FilterFreq    = 48MHz; 
    FloatS    PeakToAverage = 0.0; 
    FloatS    tone_amp      = 1.0, tone_phase = 0.0;

    FloatS1D  cplxRef             (Samples);
    FloatS1D  tone_array_i        (Samples), tone_array_q (Samples);
    FloatS1D  tone_array_i_new    (Samples), tone_array_q_new(Samples);
    FloatS    Sample_Rate_New;
    
    if (load_wave)
    {

        if  ( wifi_waveform == 1 ) //  802.11 AC
        {
            printf("***************Waveform WIFI 1  = %f\n");

            Samples                         = 16384;
            Sample_Rate                     = 80MHz*2;
            FilterFreq                      = 48MHz; 
            tone_amp                        = 1.0;
            tone_phase                      = 0.0;
            tone_array_i.Resize(Samples);
            tone_array_q.Resize(Samples);
            
            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_i.bin", tone_array_i);
            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_q.bin", tone_array_q);

            cplxRef.Resize(16032);
            VSA.Math.InterleaveComplex  (tone_array_i.Slice(0, 16031), tone_array_q.Slice(0, 16031), cplxRef);

            VSA.Math.QuadraturePhaseCorrection(tone_array_i, tone_array_q,+1.1);    //2.44GHz    ~1% to VSA
            tone_array_q*= MATH.Pow(FloatS(10.0), FloatS((0.05)/20.0));             //2.44GHz
            VSA.Math.SkewIQ(tone_array_i, tone_array_q, Sample_Rate, +50ps);        //80MHz      

        }
        else if  ( wifi_waveform == 2 ) //  802.11 N
        {
            printf("***************Waveform WIFI 2  = %f\n");

            Samples                         = 11264;
            Sample_Rate                     = 80MHz;
            FilterFreq                      = 48MHz; 
            tone_amp                        = 1.0;
            tone_phase                      = 0.0;
            tone_array_i.Resize(Samples);
            tone_array_q.Resize(Samples);

            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/N/MHZ40/dot11n_ht_mm_mcs7_40MBW_11264_x2_80Mhz_i.bin",          tone_array_i);
            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/N/MHZ40/dot11n_ht_mm_mcs7_40MBW_11264_x2_80Mhz_q.bin",          tone_array_q);

            VSA.Math.QuadraturePhaseCorrection  (tone_array_i, tone_array_q, +1.1);      //2.44GHz    ~0.5% to VSA        
            tone_array_q*= MATH.Pow(FloatS(10.0), FloatS((0.05)/20.0));                  //2.44GHz             
            VSA.Math.SkewIQ(tone_array_i, tone_array_q, Sample_Rate, +50ps);

        }
        else if  ( wifi_waveform == 3 ) //  802.11 A/G
        {
            printf("***************Waveform WIFI 3  = %f\n");

            Samples                         =  8192;
            Sample_Rate                     = 80MHz;
            FilterFreq                      = 48MHz; 
            tone_amp                        = 1.0;
            tone_phase                      = 0.0;
            tone_array_i.Resize(Samples);
            tone_array_q.Resize(Samples);

            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/A_G/bb_i_54Mbps.bin",   tone_array_i);
            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/A_G/bb_q_54Mbps.bin",   tone_array_q);
 
            FloatS1D ideci(Samples/2), qdeci(Samples/2);
            cplxRef.Resize(Samples);
    
            ideci =  MATH.Decimate(tone_array_i, 2);
            qdeci =  MATH.Decimate(tone_array_q, 2);
            VSA.Math.InterleaveComplex(ideci, qdeci, cplxRef);
            FloatM1D cplxRefm = cplxRef.Slice(0, 6751);
     
            VSA.Math.QuadraturePhaseCorrection(tone_array_i, tone_array_q, 0.45-0.1-0.01+0.01+0.004);   //2.45GHz
            tone_array_q*=MATH.Pow(FloatS(10.0), FloatS((0.03+0.01)/20.0));           //2.45GHz
            VSA.Math.SkewIQ(tone_array_i, tone_array_q, Sample_Rate, -146ps);        //for 80MHz

        }
        else if  ( wifi_waveform == 4 ) //  802.11 B
        {
            printf("***************Waveform WIFI 4  = %f\n");

            Samples                         = 43728;        // Scale    = 2;
            Sample_Rate                     = 88MHz;        // AWG_FS   = 88MHz * Scale
            FilterFreq                      = 48MHz;        // AWG_N    = 43728 * Scale       

            tone_amp                        = 1.0;          // File_N   = AWG_N * Scale
            tone_phase                      = 0.0;
            tone_array_i.Resize(Samples);
            tone_array_q.Resize(Samples);

            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11b_2Mbps_per_rc_0p50_43728_x8_i.bin",          tone_array_i);
            MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11b_2Mbps_per_rc_0p50_43728_x8_q.bin",          tone_array_q);

            FloatS1D ideci(Samples/2), qdeci(Samples/2);
            cplxRef.Resize(Samples);
    
            ideci =  MATH.Decimate(tone_array_i, 2);
            qdeci =  MATH.Decimate(tone_array_q, 2);
            VSA.Math.InterleaveComplex(ideci, qdeci, cplxRef);
            FloatM1D cplxRefm = cplxRef.Slice(0, 6751);
     
            VSA.Math.QuadraturePhaseCorrection(tone_array_i, tone_array_q, 1.2);   //2.44GHz    ~1% to VSA
            tone_array_q*=MATH.Pow(FloatS(10.0), FloatS((0.05)/20.0));             //2.44GHz
            VSA.Math.SkewIQ(tone_array_i, tone_array_q, Sample_Rate, -50ps);       //for 30MHz

        }

        FloatS1D envelope(tone_array_i.GetSize());
        VSA.Math.Envelope(tone_array_i, tone_array_q, envelope);
//        printf("***************Max Envelope  = %f\n", MATH.Max(envelope).GetScalarValue());

//        printf("MeasureNightHawk Test 3f:\n ");
 
        FloatS n_interp;
        NHMISCRF.CheckWaveform      (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New , n_interp);
        Sample_Rate                 = Sample_Rate_New;
        MD_MATH.NormalizeToRss      (tone_array_i_new, tone_array_q_new);
        VSA.Math.PeakToAverage      (tone_array_i_new, tone_array_q_new, PeakToAverage);
//        printf("***************Peak to Average  = %f\n", PeakToAverage.GetScalarValue());
       
        nh_bbi_waveform             = tone_array_i_new,
        nh_bbq_waveform             = tone_array_q_new,
       
        RF.DefineWaveform   	    (my_bb_waves, nh_port, Sample_Rate_New, FilterFreq,    RF_MODULATION_I_Q, RF_TONE_1 );
//    printf("MeasureNightHawk Test 3g:\n ");
        if (scale_waveform)
        {
            RF.LoadWaveform      (my_bb_waves, tone_array_i_new,tone_array_q_new, true,RF_TONE_1);
//    printf("MeasureNightHawk Test 3h:\n ");
        }
        else
        {
            RF.LoadWaveform      (my_bb_waves, tone_array_i_new, tone_array_q_new, RF_TONE_1);
//    printf("MeasureNightHawk Test 3i:\n ");
        }
    }


}    


void NhSrcMod::SetMarker0(std::vector<unsigned> markerLocs, bool singleShot, bool enable)
{
	
	unsigned numMarkers = markerLocs.size();
	if(numMarkers > 4)
	{
		fprintf(stderr, "WARNING: More than 4 markers passed to SetMarker\n");
		numMarkers = 4;
	}
		
	unsigned baseReg = 0x63C;
	for(unsigned i = 0;i<4;i++)
	{
		if(i<numMarkers)
		{
			writeReg(baseReg, markerLocs[i]);
            printf("Writing marker location %u to register %x\n", markerLocs[i], baseReg);
			
		}else
		{
			writeReg(baseReg, 0xFFFFFFFF);
			 printf("Writing FFFFFFFF to register %x\n",  baseReg);
			
		}
		
		baseReg+=4;
	}
	
	unsigned value = readRegValue(0x65C);
	value&=0xFFFFFFFA;
	if(enable)
	{
		value|=1;
        printf("Enable Marker\n");
	
	}
	if(!singleShot)
	{
		value|=4;
        printf("Enable Single Shot\n");
	}
    writeReg(0x65C, value);
	
}
void NhSrcMod::SetMarker1(std::vector<unsigned> markerLocs, bool singleShot, bool enable)
{
	
	unsigned numMarkers = markerLocs.size();
	if(numMarkers > 4)
	{
		fprintf(stderr, "WARNING: More than 4 markers passed to SetMarker\n");
		numMarkers = 4;
	}
		
	unsigned baseReg = 0x64C;
	for(unsigned i = 0;i<4;i++)
	{
		if(i<numMarkers)
		{
			writeReg(baseReg, markerLocs[i]);
			
		}else
		{
			writeReg(baseReg, 0xFFFFFFFF);
			
		}
		
		baseReg+=4;
	}
	
	unsigned value = readRegValue(0x65C);
	value&=0xFFFFFFF5;
	if(enable)
	{
		value|=2;
	
	}
	if(!singleShot)
	{
		value|=8;
	}
	
}
