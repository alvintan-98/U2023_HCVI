#include    "NhSource.h"

StringS     src_cw_comment         = "NightHawk_Simple_Source";

NhSrcCW NHSRCCW;

NhSrcCW::NhSrcCW()
{
}

NhSrcCW::~NhSrcCW()
{
}

void NhSrcCW::NhRfSrcCW  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl , RFPerformanceS nh_src_mode , FloatS nh_wait_time , StringS source_cw_setup)
{
ProfileTT::SnapProfileTTimeDetail("SourceCw_StartSyntax");
    static BoolS first_run = true;
    if (ShowDetails_Source)
    {
        printf("Src Unison\n");
    }

      // unsigned long regit_value = readRegValue(0x508);
      // printf("RF.Register Setting Value:   %d\n", (regit_value));
           
    RF.DefineSetup          ( source_cw_setup, nh_port, RF_SOURCE_CW);
    ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup         ( source_cw_setup );
    ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SelectSetup          ( source_cw_setup);
    ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

    RF.SetTimeout           (1);
    ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
    
                        
    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_SRC     (nh_port, nh_frequency, nh_power_lvl_offset);           
    ProfileTT::SnapProfileTTimeDetail("Source_GetCalfactor");

    FloatM  nh_power_level          = nh_power_lvl;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
    }

    RF.SetSource            (nh_port, nh_power_level, nh_frequency, nh_src_mode );
    ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
    
    RF.SetSourceLevelOffset (nh_port, nh_power_lvl_offset);
    ProfileTT::SnapProfileTTimeDetail("Source_SetLevelOffset");

    RF.Prepare              ();
    ProfileTT::SnapProfileTTimeDetail("Source_Prepare");

    RF.SetTimeout           ( 1000ms );
    ProfileTT::SnapProfileTTimeDetail("Source_SetTimeOut");
    
    TIME.Wait               (nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Source_RfWait");

    if (ShowDetails_Source)
    {
        source_cw_setup.Print();
        printf("NhSrcPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_frequency/1.0MHz), double(nh_power_lvl));
    }

    if  (ShowDetails_Source)
    {
        RFSetupModeS RfSetupMode        = RF.GetSetupMode               (nh_port);
        StringS   RfCurrentSetup        = RF.GetCurrentSetup            (RF_SETUP_SRC);
        StringS1D RfSetups              = RF.GetSetups                  ();
    
        FloatM RfSourceFrequency        = RF.GetSourceFrequency         (nh_port);
        FloatM RfSourceLevel            = RF.GetSourceLevel             (nh_port);
        FloatM RfSourceLevelOffset      = RF.GetSourceLevelOffset       (nh_port);
        ConnectStateM RfSourceConnectState = RF.GetSourceConnectState   (nh_port);
        BoolM    RfModulationState      = RF.GetModulationState         (nh_port);

        StringS1D RfWaveforms           = RF.GetWaveforms               (nh_port);
        IntS number_waveforms           = RfWaveforms.GetSize();

        FloatM      RfWaveformFreq;
        FloatM      RfWaveformFilter;
        UnsignedM   RfWaveformLoop;
        FloatM      RfWavefromMaxV;
        RFModulationModeM RfWaveformModMode;
        FloatM      RfWaveformPhase;
        FloatM      RfWaveformSampleRate;

        for ( int waveform_num = 0 ; waveform_num <  number_waveforms; waveform_num++)
        {
            RfWaveformFreq          = RF.GetWaveformFrequency       (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformFilter        = RF.GetWaveformFilterFrequency (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformLoop          = RF.GetWaveformLoopCount       (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWavefromMaxV          = RF.GetWaveformMaxVoltage      (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformModMode       = RF.GetWaveformModulationMode  (RfWaveforms[waveform_num], RF_TONE_1);
            RfWaveformPhase         = RF.GetWaveformPhase           (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformSampleRate    = RF.GetWaveformSampleRate      (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);  
        }

        FloatM    RfAwgCarrier          = RF.GetAWGCarrier              (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        FloatM    RfAwgComModeOffset    = RF.GetAWGCommonModeOffset     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        ConnectStateM RfAwgConnectState = RF.GetAWGConnectState         (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        FloatM    RfAwgAnalogGain       = RF.GetAWGGain                 (nh_port, DSP_ANALOG_GAIN,  RF_MODULATION_I_Q, RF_TONE_1);
        FloatM    RfAwgDigitalGain      = RF.GetAWGGain                 (nh_port, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q, RF_TONE_1);
        UnsignedM RfAwgInterRatio       = RF.GetAWGInterpolationRatio   (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        RFSamplingModeM RfAwgSampMode   = RF.GetAWGSamplingMode         (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        BoolM     RfAwgUpConverMode     = RF.GetAWGUpconversionMode     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);

     // printf("RF.Setup       Mode:           %f\n", RfSetupMode);
        printf("RF.Setup       CurrentSetup:   %f\n", double(RfCurrentSetup[SITE_1]));
     // printf("RF.Setup       Setups:         %s\n", RfSetups[SITE_1]);

        printf("RF.Source      Freq:           %f\n", double(RfSourceFrequency[SITE_1]));
        printf("RF.Source      Level:          %f\n", double(RfSourceLevel[SITE_1]));
        printf("RF.Source      LevelOffset:    %f\n", double(RfSourceLevelOffset[SITE_1]));
        printf("RF.Source      Freq:           %f\n", double(RfSourceConnectState[SITE_1]));
     // printf("RF.Source      ModulationState:%f\n", RfModulationState);

     // printf("RF.Source      Waveforms:      %f\n", RfWaveforms);
        printf("RF.Source      NumOfWaveforms: %f\n", double(number_waveforms));

        for ( int waveform_num = 0 ; waveform_num <  number_waveforms; waveform_num++)
        {
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformFreq[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformFilter[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformLoop[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWavefromMaxV[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformModMode[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformPhase[SITE_1]));
            printf("RF.Waveform CurrentSetup:      %f\n", double(RfWaveformSampleRate[SITE_1]));
        }
    }

ProfileTT::SnapProfileTTime("Source_Nighthawk_Syntax");

}

void NhSrcCW::NhRfSrcModeCW  ( PinM nh_port, FloatS nh_frequency , NhSetupType nh_source_mode ,  FloatS DSA_VAL1, FloatS DSA_VAL2, FloatS DSA_VAL3 , FloatS nh_wait_time , StringS source_cw_setup)
{
ProfileTT::SnapProfileTTimeDetail("SourceCw_StartSyntax");
    static BoolS first_run = true;
    if (ShowDetails_Source)
    {
        printf("Src Unison\n");
    }

    RF.DefineSetup          ( source_cw_setup, nh_port, RF_SOURCE_CW);
    ProfileTT::SnapProfileTTimeDetail("Source_DefineSetup");
    RF.ResolveSetup         ( source_cw_setup );
    ProfileTT::SnapProfileTTimeDetail("Source_ResolveSetup");
    RF.SelectSetup          ( source_cw_setup);
    ProfileTT::SnapProfileTTimeDetail("Source_SelectSetup");

    RF.SetTimeout           (1);
    ProfileTT::SnapProfileTTimeDetail("Source_SetTimeout");
                        
    switch (nh_source_mode)
    {
        case NH_SOURCE_GG:
            RF.SetSource    (nh_port, nh_frequency, RF_GAIN_GAIN, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
            break;
        case NH_SOURCE_TG:                    
            RF.SetSource    (nh_port, nh_frequency, RF_THRU_GAIN, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
            break;
        case NH_SOURCE_TT:                    
            RF.SetSource    (nh_port, nh_frequency, RF_THRU_THRU, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
            break;
        default:
            break;
    }          
   
    ProfileTT::SnapProfileTTimeDetail("Source_SetSource");
    
    RF.SetSourceLevelOffset (nh_port, 0.0);
    ProfileTT::SnapProfileTTimeDetail("Source_SetLevelOffset");

    RF.Prepare              ();
    ProfileTT::SnapProfileTTimeDetail("Source_Prepare");

    RF.SetTimeout           ( 1000ms );
    ProfileTT::SnapProfileTTimeDetail("Source_SetTimeOut");
    
    TIME.Wait               (nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Source_RfWait");


ProfileTT::SnapProfileTTime("Source_Nighthawk_Syntax");

}


void NhSrcCW::NhRFSrcCW_2Tone  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl , FloatS nh_wait_time )
{
    static BoolS first_run = true;

    if (ShowDetails_Source)
    {
        printf("Src Unison\n");
    }
    static StringS  source_cw_setup =src_cw_comment; 

    RF.DefineSetup  ( source_cw_setup, nh_port, RF_SOURCE_2TONE);
    RF.ResolveSetup ( source_cw_setup );
    RF.SetTimeout   (1);
    RF.SelectSetup  (source_cw_setup);
    if (ShowDetails_Source)
    {
        source_cw_setup.Print();
    }
                        
    RF.SetSource    (nh_port, nh_power_lvl, nh_frequency, RF_PERFORMANCE_HIGH_LINEARITY );
    RF.Prepare      ();
    TIME.Wait       (nh_wait_time);                
}
