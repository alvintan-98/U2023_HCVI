#include    "NhSource.h"

StringS     awg_comment         = "NightHawk_SourceAwg";
StringS     src_bb_waveform     = "NightHawk_BB_Modulation_Source";

NhBbAwg NHBBAWG;

NhBbAwg::NhBbAwg()
{
}

NhBbAwg::~NhBbAwg()
{
}

void NhBbAwg::NhBbAwgSrcDC  ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSource_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;

    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    printf("DSPAWG.Power :    %f\n", double(AwgDbm50));
    FloatS          AwgVrms;
    FloatS          AwgRange;
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;
    printf("DSPAWG.Voltage :  %f\n", double(AwgVrms));

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }
    printf("DSPAWG.Range :    %f\n", double(AwgRange));

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
 // DSP.Initialize( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
    
 // NhBbAwgCreateBBIQ         ( nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
    printf("DSPAWG.FS :    %f\n", double(nh_sample_rate));
        IntS        number_samples = nh_bbi_waveform.GetSize();
    printf("DSPAWG.N :      %f\n", double(number_samples));

    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port, AWG_Z0 );

    if (AwgRange<AWG_Min_Voltage)
    {
        DSP.SetGain             ( nh_port, 1.0              , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        FloatS  AwgRangeDigital;
        AwgRangeDigital = AwgRange/AWG_Min_Voltage;
        DSP.SetGain             ( nh_port, AwgRangeDigital  , DSP_DIGITAL_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");


    }
    else
    {
        DSP.SetGain             ( nh_port, 1.0 , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
        DSP.SetRange            ( src_bb_waveform , AwgRange );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }

 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_INTERNAL );
    DSP.SetCommonModeOffset ( nh_port, nh_dc_offset );

    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");
    DSP.Select              ( src_bb_waveform , nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");

    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
TIME.Wait               (10ms);                
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout          ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    TIME.Wait               ( nh_wait_time);                
    DSP.Start               ( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               ( nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
     // printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgSrcCW  ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSource_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;
    
    FloatS          awg_fres        = 0.0;
    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    FloatS          AwgVrms;
    FloatS          AwgRange;
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
    DSP.Initialize( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
    
    NhBbAwgCreateBBI               ( nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
        IntS        number_samples = nh_bbi_waveform.GetSize();
    awg_fres = nh_sample_rate/double(number_samples);

    if (false)
    {
        printf("DSPAWG.Power :   %f\n", double(AwgDbm50));
        printf("DSPAWG.Voltage : %f\n", double(AwgVrms));
        printf("DSPAWG.Range :   %f\n", double(AwgRange));
        printf("DSPAWG.N :       %f\n", double(number_samples));
        printf("DSPAWG.FS :    %f\n", double(nh_sample_rate));
        printf("DSPAWG.FRES :    %f\n", double(awg_fres));
    }
    
    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port, AWG_Z0 );

    if (true)
    {
        if (AwgRange<AWG_Min_Voltage)
        {
            DSP.SetGain             ( nh_port, 1.0              , DSP_ANALOG_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
            FloatS  AwgRangeDigital;
            AwgRangeDigital = AwgRange/AWG_Min_Voltage;
            DSP.SetGain             ( nh_port, AwgRangeDigital  , DSP_DIGITAL_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
            DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
        }
        else
        {
            DSP.SetGain             ( nh_port, 1.0 , DSP_DIGITAL_GAIN );
            DSP.SetGain             ( nh_port, 1.0 , DSP_ANALOG_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
            DSP.SetRange            ( src_bb_waveform , AwgRange );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
        }
    }
    else
    {
            DSP.SetGain             ( nh_port, nh_amplitude , DSP_AUTO_GAIN );
            DSP.SetRange            ( src_bb_waveform , 1.0 );   
    }

 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_INTERNAL );
    DSP.SetCommonModeOffset ( nh_port, nh_dc_offset );

    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");
    DSP.Select              ( src_bb_waveform , nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");


    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
    TIME.Wait               (10ms);                
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout          ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    TIME.Wait               ( nh_wait_time);                
    DSP.Start               ( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               ( nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
        printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgSrcCW_Pulse  ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSource_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;
    
    FloatS          awg_fres        = 0.0;
    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    FloatS          AwgVrms;
    FloatS          AwgRange;
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
    DSP.Initialize( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
    
    NhBbAwgCreateBBI_Pulse         ( nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
        IntS        number_samples = nh_bbi_waveform.GetSize();
    awg_fres = nh_sample_rate/double(number_samples);

    if (false)
    {
        printf("DSPAWG.Power :   %f\n", double(AwgDbm50));
        printf("DSPAWG.Voltage : %f\n", double(AwgVrms));
        printf("DSPAWG.Range :   %f\n", double(AwgRange));
        printf("DSPAWG.N :       %f\n", double(number_samples));
        printf("DSPAWG.FS :    %f\n",   double(nh_sample_rate));
        printf("DSPAWG.FRES :    %f\n", double(awg_fres));
    }
    
    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port, AWG_Z0 );

    if (true)
    {
        if (AwgRange<AWG_Min_Voltage)
        {
            DSP.SetGain             ( nh_port, 1.0              , DSP_ANALOG_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
            FloatS  AwgRangeDigital;
            AwgRangeDigital = AwgRange/AWG_Min_Voltage;
            DSP.SetGain             ( nh_port, AwgRangeDigital  , DSP_DIGITAL_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
            DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
        }
        else
        {
            DSP.SetGain             ( nh_port, 1.0 , DSP_DIGITAL_GAIN );
            DSP.SetGain             ( nh_port, 1.0 , DSP_ANALOG_GAIN );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
            DSP.SetRange            ( src_bb_waveform , AwgRange );
            ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
        }
    }
    else
    {
            DSP.SetGain             ( nh_port, nh_amplitude , DSP_AUTO_GAIN );
            DSP.SetRange            ( src_bb_waveform , 1.0 );   
    }

 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_INTERNAL );
    DSP.SetCommonModeOffset ( nh_port, nh_dc_offset );

    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");
    DSP.Select              ( src_bb_waveform , nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");


    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
    TIME.Wait               (10ms);                
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout          ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    TIME.Wait               ( nh_wait_time);                
    DSP.Start               ( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               ( nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
        printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgSrcCW_Marker ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, NhAwgMarkerType_ext nh_marker_type, UnsignedM2D marker1, UnsignedM2D marker2,  FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSource_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;
    
    FloatS          awg_fres        = 0.0;
    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    printf("DSPAWG.Power :    %f\n", double(AwgDbm50));
    FloatS          AwgVrms;
    FloatS          AwgRange;
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;
    printf("DSPAWG.Voltage :  %f\n", double(AwgVrms));

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }
    printf("DSPAWG.Range :    %f\n", double(AwgRange));

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
    DSP.Initialize( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
  printf("MARKER.CHECK :1 \n");
  
    NhBbAwgCreateBBI               ( nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);

    switch (nh_marker_type)
    {
        case MARKER_1:
            DSP.EnableMarker        (nh_port, DSP_MARKER_1);
            DSP.ClearMarker         (src_bb_waveform, nh_port);
            DSP.LoadMarkers         (src_bb_waveform, nh_port, DSP_MARKER_1, marker1);
            break;
        case MARKER_2:
            DSP.EnableMarker        (nh_port, DSP_MARKER_2);
            DSP.ClearMarker         (src_bb_waveform, nh_port);
            DSP.LoadMarkers         (src_bb_waveform, nh_port, DSP_MARKER_2, marker2);
            break;
        case BOTH_MARKERS:
printf("MARKER.CHECK :1 \n");
            DSP.EnableMarker        (nh_port, DSP_MARKER_1);
            DSP.EnableMarker        (nh_port, DSP_MARKER_2);
            DSP.ClearMarker         (src_bb_waveform, nh_port);
            DSP.LoadMarkers         (src_bb_waveform, nh_port, DSP_MARKER_1, marker1);
            DSP.LoadMarkers         (src_bb_waveform, nh_port, DSP_MARKER_2, marker2);
            break;
        case NONE:
            DSP.EnableMarker        (nh_port, DSP_MARKER_1);
            DSP.EnableMarker        (nh_port, DSP_MARKER_2);
            break;
        default:
            DSP.DisableMarker       (nh_port, DSP_MARKER_1);
            DSP.EnableMarker        (nh_port, DSP_MARKER_2);
            break;
    }





    printf("DSPAWG.FS :    %f\n", double(nh_sample_rate));
        IntS        number_samples = nh_bbi_waveform.GetSize();
    printf("DSPAWG.N :      %f\n", double(number_samples));
    awg_fres = nh_sample_rate/double(number_samples);
    printf("DSPAWG.FRES :   %f\n", double(awg_fres));

    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port, AWG_Z0 );

    if (AwgRange<AWG_Min_Voltage)
    {
        DSP.SetGain             ( nh_port, 1.0              , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        FloatS  AwgRangeDigital;
        AwgRangeDigital = AwgRange/AWG_Min_Voltage;
        DSP.SetGain             ( nh_port, AwgRangeDigital  , DSP_DIGITAL_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }
    else
    {
        DSP.SetGain             ( nh_port, 1.0 , DSP_DIGITAL_GAIN );
        DSP.SetGain             ( nh_port, 1.0 , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
        DSP.SetRange            ( src_bb_waveform , AwgRange );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }

 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_INTERNAL );
    DSP.SetCommonModeOffset ( nh_port, nh_dc_offset );

    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");
    DSP.Select              ( src_bb_waveform , nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");


    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
TIME.Wait               (10ms);                
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout          ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    TIME.Wait               ( nh_wait_time);                
    DSP.Start               ( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               ( nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
        printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgSrcCW_MarkerM ( PinM nh_port1, PinM nh_port2, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, NhAwgMarkerType_ext nh_marker_type, UnsignedM2D marker1, UnsignedM2D marker2,  FloatS1D &nh_bbi_waveform ,  FloatS1D &nh_bbq_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSource_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;
    
    FloatS          awg_fres        = 0.0;
    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    printf("DSPAWG.Power :    %f\n", double(AwgDbm50));
    FloatS          AwgVrms;
    FloatS          AwgRange;
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;
    printf("DSPAWG.Voltage :  %f\n", double(AwgVrms));

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }
    printf("DSPAWG.Range :    %f\n", double(AwgRange));

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
    DSP.Initialize                  ( nh_port1 );
    DSP.Initialize                  ( nh_port2 );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
  printf("MARKER.CHECK :1 \n");
  
 // NhBbAwgCreateBBI               ( nh_port1,           nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, 0.0,              src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
 // NhBbAwgCreateBBI               ( nh_port2,           nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, 0.0+tone_phase,   src_bb_waveform, nh_bbq_waveform, load_waveform, scale_waveform, source_dc, loop_count);
    NhBbAwgCreateBBIQ              ( nh_port1, nh_port2, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase,       src_bb_waveform, nh_bbq_waveform, load_waveform, scale_waveform, source_dc, loop_count);

    switch (nh_marker_type)
    {
        case MARKER_1:
            DSP.EnableMarker        (nh_port1, DSP_MARKER_1);
            DSP.ClearMarker         (src_bb_waveform, nh_port1);
            DSP.LoadMarkers         (src_bb_waveform, nh_port1, DSP_MARKER_1, marker1);
            break;
        case MARKER_2:
            DSP.EnableMarker        (nh_port2, DSP_MARKER_2);
            DSP.ClearMarker         (src_bb_waveform, nh_port2);
            DSP.LoadMarkers         (src_bb_waveform, nh_port2, DSP_MARKER_2, marker2);
            break;
        case BOTH_MARKERS:
            DSP.EnableMarker        (nh_port1, DSP_MARKER_1);
            DSP.EnableMarker        (nh_port2, DSP_MARKER_2);
            DSP.ClearMarker         (src_bb_waveform, nh_port1);
            DSP.ClearMarker         (src_bb_waveform, nh_port2);
            DSP.LoadMarkers         (src_bb_waveform, nh_port1, DSP_MARKER_1, marker1);
            DSP.LoadMarkers         (src_bb_waveform, nh_port2, DSP_MARKER_2, marker2);
            break;
        case NONE:
            DSP.DisableMarker       (nh_port1, DSP_MARKER_1);
            DSP.DisableMarker       (nh_port2, DSP_MARKER_2);
            break;
        default:
            DSP.DisableMarker       (nh_port1, DSP_MARKER_1);
            DSP.DisableMarker       (nh_port2, DSP_MARKER_2);
            break;
    }

    printf("DSPAWG.FS :    %f\n", double(nh_sample_rate));
        IntS        number_samples = nh_bbi_waveform.GetSize();
    printf("DSPAWG.N :      %f\n", double(number_samples));
    awg_fres = nh_sample_rate/double(number_samples);
    printf("DSPAWG.FRES :   %f\n", double(awg_fres));

    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port1, AWG_Z0 );
    DSP.SetDUTImpedance     ( nh_port2, AWG_Z0 );

    if (AwgRange<AWG_Min_Voltage)
    {
        DSP.SetGain             ( nh_port1, 1.0              , DSP_ANALOG_GAIN );
        DSP.SetGain             ( nh_port2, 1.0              , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        FloatS  AwgRangeDigital;
        AwgRangeDigital = AwgRange/AWG_Min_Voltage;
        DSP.SetGain             ( nh_port1, AwgRangeDigital  , DSP_DIGITAL_GAIN );
        DSP.SetGain             ( nh_port2, AwgRangeDigital  , DSP_DIGITAL_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }
    else
    {
        DSP.SetGain             ( nh_port1, 1.0 , DSP_DIGITAL_GAIN );
        DSP.SetGain             ( nh_port2, 1.0 , DSP_DIGITAL_GAIN );
        DSP.SetGain             ( nh_port1, 1.0 , DSP_ANALOG_GAIN );
        DSP.SetGain             ( nh_port2, 1.0 , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
        DSP.SetRange            ( src_bb_waveform , AwgRange );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }

 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_INTERNAL );
    DSP.SetCommonModeOffset ( nh_port1, nh_dc_offset );
    DSP.SetCommonModeOffset ( nh_port2, nh_dc_offset );

    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port1, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    DSP.Connect             ( nh_port2, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");
    DSP.Select              ( src_bb_waveform , nh_port1 );
    DSP.Select              ( src_bb_waveform , nh_port2 );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");


    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
TIME.Wait               (10ms);                
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout          ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    TIME.Wait               ( nh_wait_time);                
    DSP.Start               ( nh_port1+nh_port2 );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               ( nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
        printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgSrcCWTrig  ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("AwgSourceTrig_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;

//    FloatS          AwgOffset       = 0.0V ;
    FloatS          tone_amp        = nh_amplitude;
    FloatS          tone_phase      = 0.0;

    FloatS          AWG_Z0          = 50.0 ;  //Awg Impedance
    FloatS          AwgDbm50        = -6.0dBm;
    printf("DSPAWG.Power :    %f\n", double(AwgDbm50));
    FloatS          AwgVrms;
    FloatS          AwgRange;
    if (false)
    {
                    AwgVrms         = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0); //Vrms wrt 50Ohms
                    AwgRange        = AwgVrms* MATH.Sqrt(2.0) ;                                     //dBm in Volts Peak
    }
    else
    {
                    AwgVrms         = nh_amplitude;
                    AwgRange        = nh_amplitude;
    }
    printf("DSPAWG.Voltage :  %f\n", double(AwgVrms));

    if (nh_awg_50ohm)
    {
        AwgRange    = 1.0 * AwgRange;  
        AWG_Z0      = 50.0 ;
    }
    printf("DSPAWG.Range :    %f\n", double(AwgRange));

    if (ShowDetails_Awg)
    {
        printf("AWG Unison\n");
    }
    DSP.Initialize( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_DspInitialize");
    
    NhBbAwgCreateBBI         ( nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, src_bb_waveform, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
    printf("DSPAWG.FS :    %f\n", double(nh_sample_rate));
        IntS        number_samples = nh_bbi_waveform.GetSize();
    printf("DSPAWG.N :      %f\n", double(number_samples));

    ProfileTT::SnapProfileTTimeDetail("Awg_DefineWaveform");

    DSP.SetDUTImpedance     ( nh_port, AWG_Z0 );
    
    if (AwgRange<AWG_Min_Voltage)
    {
        DSP.SetGain             ( nh_port, 1.0              , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        FloatS  AwgRangeDigital;
        AwgRangeDigital = AwgRange/AWG_Min_Voltage;
        DSP.SetGain             ( nh_port, AwgRangeDigital  , DSP_DIGITAL_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetDigitalGain");    
        DSP.SetRange            ( src_bb_waveform , AWG_Min_Voltage  );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }
    else
    {
        DSP.SetGain             ( nh_port, 1.0 , DSP_DIGITAL_GAIN );
        DSP.SetGain             ( nh_port, 1.0 , DSP_ANALOG_GAIN );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetAnalogGain");
        DSP.SetRange            ( src_bb_waveform , AwgRange );
        ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
    }

    ProfileTT::SnapProfileTTimeDetail("Awg_SetRange");
 // DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_GROUND );
    DSP.SetCommonModeOffset ( nh_port, nh_dc_offset );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetOffset");
    DSP.Connect             ( nh_port, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    ProfileTT::SnapProfileTTimeDetail("Awg_Connect");

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
     // DSP.ConnectTrigger          ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING );
     // DSP.SetEnvelopeTriggerLevel ( nh_port, trigger_level, 1);      // ( nh_port, 0.001, 1);
    }
    else if (trigger_option == 2)
    {
        DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING );
     // DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_LOW );
    }
    else if (trigger_option == 3)
    {
        DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START         , DSP_TRIGGER_RISING );
     // DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START         , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 4)
    {
        DSP.ConnectTrigger          ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 5)
    {
        DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }

    DSP.Select              ( src_bb_waveform , nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");
    
    DSP.SetSampleRate       ( src_bb_waveform , nh_sample_rate );
    ProfileTT::SnapProfileTTimeDetail("Awg_Selectwaveform");

    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {

    }

    DSP.Prepare             ();
    ProfileTT::SnapProfileTTimeDetail("Awg_Prepare");    
    DSP.SetTimeout           ( DSP_TimeOut );
    ProfileTT::SnapProfileTTimeDetail("Awg_SetTimeOut");    
    DSP.Start               ( nh_port );
    ProfileTT::SnapProfileTTimeDetail("Awg_Start");
    TIME.Wait               (nh_wait_time);                
    ProfileTT::SnapProfileTTimeDetail("Awg_RfWait");

    if (ShowDetails_Awg)
    {
        source_awg_setup.Print();
        printf("NhAwgPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Awg)
    {
    }

ProfileTT::SnapProfileTTime("Awg_Nighthawk_Syntax");

}

void NhBbAwg::NhBbAwgCreateBBI ( PinM nh_port, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS tone_amp, FloatS tone_phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count)
{   //  Create and load Baseband Waveform 
    FloatS1D  tone_array_i  (Samples);
    FloatS1D  tone_array_q  (Samples);
    FloatS1D  tone_array_i_new ;
    FloatS1D  tone_array_q_new ;
    FloatS    Sample_Rate_New;
    IntS   swg_tone_bin     = RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples); 
    tone_amp                = 1.0;
 // tone_phase              = 0.0;

    if (load_wave)
    {
		   tone_array_i[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i                     = MATH.InverseFFT (tone_array_i ); 
		   tone_array_q                     = tone_array_i; 

        FloatS n_interp;
        NHMISCRF.CheckWaveform      (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New , n_interp);
        IntS         number_samples = tone_array_i_new.GetSize();
        Sample_Rate                 = Sample_Rate_New;
 
        if (source_dc)
        {
    		     tone_array_i_new           = 1.0; 
        }

        DSP.DisableInterpolationMode    ( nh_port );
        DSP.EnableInterpolationMode     ( nh_port );

        DSP.DefineWaveform   	        ( my_bb_waves,  nh_port );
        if (scale_waveform)
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new,   true);
         // DSP.LoadWaveform  (my_bb_waves,  tone_array_i_new,   true);
        }     
        else
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new        );
         // DSP.LoadWaveform  (my_bb_waves,  tone_array_i_new        );
        }
        DSP.SetLoopCount                ( my_bb_waves,  loop_count);
        DSP.SetInterpolationRatio       ( my_bb_waves,  1 );
        DSP.SetStaticDCOutputOnStop     ( nh_port,      0.0);

        my_bbi_waveform.Resize          (number_samples);
        my_bbi_waveform                 = tone_array_i_new;
        
    }
 } 
 
void NhBbAwg::NhBbAwgCreateBBI_Pulse ( PinM nh_port, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS tone_amp, FloatS tone_phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count)
{   //  Create and load Baseband Waveform 
    FloatS1D  tone_array_i  (Samples);
    FloatS1D  tone_array_q  (Samples);
    FloatS1D  tone_array_i_new ;
    FloatS1D  tone_array_q_new ;
    FloatS    Sample_Rate_New;
    IntS   swg_tone_bin     = RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples); 
    
    tone_amp                = 1.0;
    tone_amp                = 0.999;
 // tone_phase              = 0.0;

    if (load_wave)
    {
		   tone_array_i[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i                     = MATH.InverseFFT (tone_array_i ); 
		   tone_array_q                     = tone_array_i; 

        FloatS n_interp;
        NHMISCRF.CheckWaveform      (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New , n_interp);
        IntS         number_samples = tone_array_i_new.GetSize();
        Sample_Rate                 = Sample_Rate_New;
 
        if (source_dc)
        {
    		     tone_array_i_new = 1.0; 
        }
        else
        {
         // tone_array_i_new               = 0.0; 
            for ( int index_num = 0 ; index_num < ( 0 + (number_samples/8) ) ; index_num++)
         // for ( int index_num = 0 ; index_num < ( number_samples - (number_samples/128) ) ; index_num++)
            {        
        	    tone_array_i_new[index_num] = 0.0; 
            }
        }

        DSP.DisableInterpolationMode    ( nh_port );
        DSP.EnableInterpolationMode     ( nh_port );

        DSP.DefineWaveform   	        ( my_bb_waves,  nh_port );
        if (scale_waveform)
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new,   true);
         // DSP.LoadWaveform  (my_bb_waves,  tone_array_i_new,   true);
        }     
        else
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new        );
         // DSP.LoadWaveform            ( my_bb_waves,  tone_array_i_new        );
        }
        DSP.SetLoopCount                ( my_bb_waves,  loop_count);
        DSP.SetInterpolationRatio       ( my_bb_waves,  1 );
        DSP.SetStaticDCOutputOnStop     ( nh_port,      0.0);

        my_bbi_waveform.Resize          (number_samples);
        my_bbi_waveform                 = tone_array_i_new;
        
    }
 } 

void NhBbAwg::NhBbAwgCreateBBIQ ( PinM nh_port1 , PinM nh_port2 , FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS tone_amp, FloatS tone_phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count)
{   //  Create and load Baseband Waveform 
    FloatS1D  tone_array_i  (Samples);
    FloatS1D  tone_array_q  (Samples);
    FloatS1D  tone_array_i_new ;
    FloatS1D  tone_array_q_new ;
    FloatS    Sample_Rate_New;
    IntS   swg_tone_bin     = RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples); 
    tone_amp                = 1.0;
 // tone_phase              = 0.0;

    if (load_wave)
    {
		   tone_array_i[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_i                     = MATH.InverseFFT (tone_array_i ); 

        tone_phase  = tone_phase; //
        tone_array_q[swg_tone_bin*2]     = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
		   tone_array_q[swg_tone_bin*2+1]   = MATH.Sin(MATH.Rad  (tone_phase )) * (tone_amp);
		   tone_array_q                     = MATH.InverseFFT (tone_array_q);

        FloatS n_interp;
        NHMISCRF.CheckWaveform      (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New , n_interp);
        IntS         number_samples = tone_array_i_new.GetSize();
        Sample_Rate                 = Sample_Rate_New;
  
        if (source_dc)
        {
    		     tone_array_i_new           = 1.0; 
        }

        DSP.DisableInterpolationMode    ( nh_port1 );
        DSP.DisableInterpolationMode    ( nh_port2 );
        DSP.EnableInterpolationMode     ( nh_port1 );
        DSP.EnableInterpolationMode     ( nh_port2 );

        DSP.DefineWaveform   	        ( my_bb_waves,  nh_port1+nh_port2 );
        if (scale_waveform)
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new,   true);
         // DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new,   tone_array_q__new,       RF_TONE_1);
         // DSP.LoadWaveform  (my_bb_waves,  tone_array_i_new,   true);
        }     
        else
        {
            DSP.LoadNormalizedWaveform  ( my_bb_waves,  tone_array_i_new        );
         // DSP.LoadWaveform  (my_bb_waves,  tone_array_i_new        );
        }
        DSP.SetLoopCount                ( my_bb_waves,  loop_count);
        DSP.SetInterpolationRatio       ( my_bb_waves,  1 );
        DSP.SetStaticDCOutputOnStop     ( nh_port1,     0.0);
        DSP.SetStaticDCOutputOnStop     ( nh_port2,     0.0);

        my_bbi_waveform.Resize          (number_samples);
        my_bbi_waveform                 = tone_array_i_new;
        
    }
 } 
