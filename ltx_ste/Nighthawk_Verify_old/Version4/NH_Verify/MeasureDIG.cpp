#include    "NhSource.h"

StringS     Dig_comment         = "NightHawk_Measuredig";
StringS     msr_bb_waveform     = "NightHawk_BB_Modulation_Measure";
StringS     msr_bb_cpl_waveform = "NightHawk_BB_Modulation_cpl_Measure";

NhBbDig NHBBDIG;

NhBbDig::NhBbDig()
{
}

NhBbDig::~NhBbDig()
{
}

void NhBbDig::NhBbDigMsrCW     ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, FloatS nh_dig_lvl, BoolS source_dc , IntS Num_Avg , RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("DigMeasure_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;

    FloatS          DigOffset       = 0.0V ;
    FloatS          tone_amp        = nh_dig_lvl;
    FloatS          tone_phase      = 0.0;
    IntS            Num_Avg_Power   = 1;
    IntS            Num_Avg_Utp     = 1;
    FloatS          Sample_Rate_Eff = 0;
    FloatS          FF;
    BoolM1D         nh_port_timeout;
    BoolM1D         nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;
    FloatM          MySimMeasData;
    
    FloatS          Dig_Z0          = 50.0 ;  //dig Impedance
    FloatS          DigDbm50        = -6.0dBm;
    FloatS          DigVrms;
    FloatS          DigRange;
    FloatM          CalcMeasPower;
    FloatM          power_accum;
    FloatM          noise_power;
    FloatM          snr;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    IntS            TimeDomainSize;
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {    
        TimeDomainSize  = IntS((int)nh_samples[*site_iter]);
    }
    
    double          deciRatioFrac   = 0;
    double          deciStagesFrac  = 0;
    double          deciStages      = 0;
    double          deciRatio       = 1;
    double          freqRes         = 1;
    UnsignedM       DecimationRatio = 1;// 256;
    
    if(nh_sample_rate   <=DIG_Min_SampleFreq)
    {
        deciRatioFrac   = DIG_Min_SampleFreq/nh_sample_rate;
        deciStagesFrac  = log2(deciRatioFrac);
        deciStages      = ceil(deciStagesFrac);
        deciRatio       = double(pow(2, deciStages));
        Sample_Rate_Eff = nh_sample_rate*deciRatio;
        
        if((Sample_Rate_Eff == DIG_Min_SampleFreq) && deciStages<8)     //Force the 62.5MHz case use 1 stage
        {
            Sample_Rate_Eff *=2.0;
            deciRatio       *=2;
            deciStages++;
        }      
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            freqRes         = Sample_Rate_Eff/deciRatio/double(nh_samples[*site_iter]);
        }
        if (false)
        {
            printf(" Fs Ration = %f\n", double(deciRatioFrac));
            printf(" DeciRatio = %f\n", double(deciRatio));
            printf(" OLD FS    = %f\n", double(nh_sample_rate));
            printf(" NEW FS    = %f\n", double(Sample_Rate_Eff));
            printf(" FREQ RES  = %f\n", double(freqRes));
        } 
    }
    else    //No decimation required
    {
        Sample_Rate_Eff = nh_sample_rate;
        deciStages      = 0;
        deciRatio       = 1;
    }
    nh_sample_rate = Sample_Rate_Eff;

    DecimationRatio     = UnsignedS((unsigned)deciRatio);
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    
    if      ( Average_Mode == RF_AVERAGE_POWER )
    {
        Num_Avg_Power   = Num_Avg;
    }
    else if ( Average_Mode == RF_AVERAGE_UTP )
    {
        Num_Avg_Utp     = Num_Avg;
    }
 
    if (false)
    {
                    DigVrms         = MATH.Sqrt ( MATH.Pow( 10.0, DigDbm50/10.0 ) / 1000.0 * 50.0); //Vrms wrt 50Ohms
                    DigRange        = DigVrms* MATH.Sqrt(2.0) ;                                     //dBm in Volts Peak
    }
    else
    {
                    DigVrms         = nh_dig_lvl;
                    DigRange        = nh_dig_lvl;
    }

    if (nh_Dig_50ohm)
    {
        DigRange    = 2.0 * DigRange;  
        Dig_Z0      = 50.0 ;
    }

    if (ShowDetails_Dig)
    {
        printf("dig Unison\n");
    }
    DSP.Initialize( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspInitialize");
    IntS        number_samples = time_domain.GetSize();

    if (false)
    {
        printf("DSPDIG.Power :    %f\n", double(DigDbm50));
        printf("DSPDIG.Sample_Rate_Eff :  %f\n", double(Sample_Rate_Eff));
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            printf("DSPDIG.DecimationRatio :  %f\n", double(DecimationRatio[*site_iter]));
        }
        printf("DSPDIG.Voltage :          %f\n", double(DigVrms));
        printf("DSPDIG.Range :            %f\n", double(DigRange));
        printf("DSPDIG.FS :               %f\n", double(nh_sample_rate));
        printf("DSPDIG.N :                %f\n", double(number_samples));
    }
    
    DSP.DefineWaveform          ( msr_bb_waveform , nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DefineMeasure");

    DSP.SetSampleRate           ( msr_bb_waveform , nh_sample_rate );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetSampleRate");
    DSP.SetDecimationRatio      ( msr_bb_waveform , DecimationRatio ); //  Needed for now...
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDecimationRatio");
    DSP.SetPoints               ( msr_bb_waveform, nh_samples);
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetPoints");
    DSP.SetUTPAveraging         ( msr_bb_waveform, Num_Avg_Utp );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetAveraging");

    DSP.SetInvalidMeasureValue  ( nh_port, 1.234567 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetInvalidMeasure");
   
    DSP.SetDUTImpedance         ( nh_port, Dig_Z0 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDUTImpedence");

    DSP.SetRange                ( msr_bb_waveform, DigRange );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetRange");
    if ( DigOffset == 0.0 ) 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_GROUND );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetModeOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }
    else 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_DUT );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }

    DSP.Select                  ( msr_bb_waveform, nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspSelect");
//  DSP.SetClockSource          ( MsrPin, DSP_CLOCK_INTERNAL );
    DSP.Connect                 ( nh_port, DSP_TO_DUT , DSP_MODE_SE );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspConnect");

    DSP.Prepare             ();
ProfileTT::SnapProfileTTimeDetail("DigMeasure_Prepare");
TIME.Wait               (10ms);                
    
    DSP.SetTimeout           ( 1000ms );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetTimeout");
    
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero    = 0;

    if (source_dc)
    {
        my_bins         = 0; 
    }
    else
    {
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            my_bins         = RF_MATH.ComputeBinNumber( nh_bb_frequency, nh_sample_rate, (nh_samples[*site_iter]*DecimationRatio[*site_iter]));  
        }
    }

ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");

    time_domain.Resize(TimeDomainSize);
    freq_domain.Resize(TimeDomainSize/2+1);
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    FloatM1D            time_domain_sim(TimeDomainSize);
Num_Avg_Power=1;
    FloatM              temp_array;
    FloatS              dig_capture_time;
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {    
        dig_capture_time = double(Num_Avg_Utp)*(double(nh_samples[*site_iter])/nh_sample_rate); 
    }
    power_accum = 0.0;
    noise_power = 0.0;
    freq_domain = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        DSP.Start           ( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspStart");
     // TIME.Wait           (nh_wait_time);                
        TIME.Wait           (dig_capture_time);                
ProfileTT::SnapProfileTTimeDetail("DigMeasure_TimeWait");
        nh_port_timeout     = DSP.Wait( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DigWait");
        nh_port_timeout.Print();
   
// ** READ/PROCESS ** //
        DSP.ReadDigitizerTriggerSkew    (nh_port, nh_port_skew_data);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigSkew");

        DSP.ReadWaveform( msr_bb_waveform , nh_port, time_domain, time_domain_sim, DSP_DATA_TYPE_ALL );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigData");
 
        nh_port_over_range  = DSP.ReadOverrangeFlag  (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
        freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");

//        DSP.Stop            ( nh_port );
        freq_domain         += MATH.Sqrt((MATH.PowerFFT(time_domain)+1e-18)/2.0);
        power_accum         += freq_domain[(my_bins)];
        noise_power         += (MATH.Sum(freq_domain) - freq_domain[(my_bins)]); 
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Timed Out:\n", int(*site_iter));
                printf("******************************************:\n");
             // time_domain[*site_iter] =0.3V + 0.0000001nV;
            }
            else
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Measured:\n", int(*site_iter));
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][(my_bins)]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
                printf("Digitizer Site %d Peak Time Domain  %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter])));
                printf("Digitizer Site %d Peak to Peak      %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter]))*2);
                printf("Digitizer Site %d RMS               %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter]))*2.0*MATH.Sqrt(2.0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }
    }
    freq_domain         = (freq_domain/double(Num_Avg_Power));    
    MeasVoltageRMS      = freq_domain[(my_bins)] ;
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm ((freq_domain[(my_bins)]), 50.0);
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    temp_array          = (Pout);           // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 
    power_accum         /= double(Num_Avg_Power);
    noise_power         /= double(Num_Avg_Power); 
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        Sample_Rate_Eff = nh_sample_rate/double(DecimationRatio[*site_iter]);
        FF              = Sample_Rate_Eff/double(nh_samples[*site_iter]);
        snr             =  MATH.Log((power_accum/FF)/(noise_power/(FF*nh_samples-1)))*10.0;
        printf("******************************************:\n");
        printf("Digitizer Site %d Voltage:  %f\n", int(*site_iter), double(power_accum[*site_iter]));
        printf("Digitizer Site %d Noise:    %f\n", int(*site_iter), double(noise_power[*site_iter]));
        printf("Digitizer Site %d SNR:      %f\n", int(*site_iter), double(snr[*site_iter]));
        printf("******************************************:\n");
    }
 
    if (ShowDetails_Dig)
    {
        source_dig_setup.Print();
        printf("NhdigPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Dig)
    {
    }

ProfileTT::SnapProfileTTime("Dig_Nighthawk_Syntax");

}
void NhBbDig::NhBbDigMsrCW2     ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, IntS trigger_option, FloatS TriggerLevel, FloatS nh_dig_lvl, BoolS source_dc , IntS Num_Avg , RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("DigMeasure_StartSyntax");
    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;

    FloatS          DigOffset       = 0.0V ;
    FloatS          tone_amp        = nh_dig_lvl;
    FloatS          tone_phase      = 0.0;
    IntS            Num_Avg_Power   = 1;
    IntS            Num_Avg_Utp     = 1;
    FloatS          Sample_Rate_Eff = 0;
    FloatS          FF;
    BoolM1D         nh_port_timeout;
    BoolM1D         nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;
    FloatM          MySimMeasData;
    
    FloatS          Dig_Z0          = 50.0 ;  //dig Impedance
    FloatS          DigDbm50        = -6.0dBm;
    FloatS          DigVrms;
    FloatS          DigRange;
    FloatM          CalcMeasPower;
    FloatM          power_accum;
    FloatM          noise_power;
    FloatM          snr;
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();
    IntS            TimeDomainSize;
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {    
        TimeDomainSize  = IntS((int)nh_samples[*site_iter]);
    }
    
    double          deciRatioFrac   = 0;
    double          deciStagesFrac  = 0;
    double          deciStages      = 0;
    double          deciRatio       = 1;
    double          freqRes         = 1;
    UnsignedM       DecimationRatio = 1;// 256;
    
    if(nh_sample_rate   <=DIG_Min_SampleFreq)
    {
        deciRatioFrac   = DIG_Min_SampleFreq/nh_sample_rate;
        deciStagesFrac  = log2(deciRatioFrac);
        deciStages      = ceil(deciStagesFrac);
        deciRatio       = double(pow(2, deciStages));
        Sample_Rate_Eff = nh_sample_rate*deciRatio;
        
        if((Sample_Rate_Eff == DIG_Min_SampleFreq) && deciStages<8)     //Force the 62.5MHz case use 1 stage
        {
            Sample_Rate_Eff *=2.0;
            deciRatio       *=2;
            deciStages++;
        }      
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            freqRes         = Sample_Rate_Eff/deciRatio/double(nh_samples[*site_iter]);
        }
        if (false)
        {
            printf(" Fs Ration = %f\n", double(deciRatioFrac));
            printf(" DeciRatio = %f\n", double(deciRatio));
            printf(" OLD FS    = %f\n", double(nh_sample_rate));
            printf(" NEW FS    = %f\n", double(Sample_Rate_Eff));
            printf(" FREQ RES  = %f\n", double(freqRes));
        } 
    }
    else    //No decimation required
    {
        Sample_Rate_Eff = nh_sample_rate;
        deciStages      = 0;
        deciRatio       = 1;
    }
    nh_sample_rate = Sample_Rate_Eff;

    DecimationRatio     = UnsignedS((unsigned)deciRatio);
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    
    if      ( Average_Mode == RF_AVERAGE_POWER )
    {
        Num_Avg_Power   = Num_Avg;
    }
    else if ( Average_Mode == RF_AVERAGE_UTP )
    {
        Num_Avg_Utp     = Num_Avg;
    }
 
    if (false)
    {
                    DigVrms         = MATH.Sqrt ( MATH.Pow( 10.0, DigDbm50/10.0 ) / 1000.0 * 50.0); //Vrms wrt 50Ohms
                    DigRange        = DigVrms* MATH.Sqrt(2.0) ;                                     //dBm in Volts Peak
    }
    else
    {
                    DigVrms         = nh_dig_lvl;
                    DigRange        = nh_dig_lvl;
    }

    if (nh_Dig_50ohm)
    {
        DigRange    = 2.0 * DigRange;  
        Dig_Z0      = 50.0 ;
    }

    if (ShowDetails_Dig)
    {
        printf("dig Unison\n");
    }
    DSP.Initialize( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspInitialize");
    IntS        number_samples = time_domain.GetSize();

    if (false)
    {
        printf("DSPDIG.Power :    %f\n", double(DigDbm50));
        printf("DSPDIG.Sample_Rate_Eff :  %f\n", double(Sample_Rate_Eff));
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            printf("DSPDIG.DecimationRatio :  %f\n", double(DecimationRatio[*site_iter]));
        }
        printf("DSPDIG.Voltage :          %f\n", double(DigVrms));
        printf("DSPDIG.Range :            %f\n", double(DigRange));
        printf("DSPDIG.FS :               %f\n", double(nh_sample_rate));
        printf("DSPDIG.N :                %f\n", double(number_samples));
    }
    
    DSP.DefineWaveform          ( msr_bb_waveform , nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DefineMeasure");

    DSP.SetSampleRate           ( msr_bb_waveform , nh_sample_rate );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetSampleRate");
    DSP.SetDecimationRatio      ( msr_bb_waveform , DecimationRatio ); //  Needed for now...
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDecimationRatio");
    DSP.SetPoints               ( msr_bb_waveform, nh_samples);
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetPoints");
    DSP.SetUTPAveraging         ( msr_bb_waveform, Num_Avg_Utp );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetAveraging");

    DSP.SetInvalidMeasureValue  ( nh_port, 1.234567 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetInvalidMeasure");
   
    DSP.SetDUTImpedance         ( nh_port, Dig_Z0 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDUTImpedence");

    DSP.SetRange                ( msr_bb_waveform, DigRange );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetRange");
    if ( DigOffset == 0.0 ) 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_GROUND );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetModeOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }
    else 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_DUT );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }

    DSP.Select                  ( msr_bb_waveform, nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspSelect");
//  DSP.SetClockSource          ( MsrPin, DSP_CLOCK_INTERNAL );
    DSP.Connect                 ( nh_port, DSP_TO_DUT , DSP_MODE_SE );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspConnect");

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
     // DSP.SetEnvelopeTriggerLevel ( nh_port, TriggerLevel, 0.005s,  DSP_TRIGGER_RISING , 0 );
        DSP.SetEnvelopeTriggerLevel ( nh_port, TriggerLevel, 0.001,   DSP_TRIGGER_FALLING , 0 );
        DSP.SetTriggerDelay         ( nh_port, -0.00000242 );
     // DSP.SetTriggerDelay         ( nh_port, -0.0000005 );
     // DSP.SetTriggerDelay         ( nh_port, -0.0000000 );
        DSP.ConnectTrigger          ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_FALLING );
    }
    else if (trigger_option == 2)
    {
        DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING );
     // DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_LOW );
    }
    else if (trigger_option == 3)
    {
    printf("DSPDIG_TRIGGER.Check 1  %\n");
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

    DSP.Prepare             ();
ProfileTT::SnapProfileTTimeDetail("DigMeasure_Prepare");
TIME.Wait               (10ms);                
    
    DSP.SetTimeout           ( 1000ms );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetTimeout");
    
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero    = 0;

    if (source_dc)
    {
        my_bins         = 0; 
    }
    else
    {
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {    
            my_bins         = RF_MATH.ComputeBinNumber( nh_bb_frequency, nh_sample_rate, (nh_samples[*site_iter]*DecimationRatio[*site_iter]));  
        }
    }

ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");

    time_domain.Resize(TimeDomainSize);
    freq_domain.Resize(TimeDomainSize/2+1);
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    FloatM1D            time_domain_sim(TimeDomainSize);
Num_Avg_Power=1;
    FloatM              temp_array;
    FloatS              dig_capture_time;
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {    
        dig_capture_time = double(Num_Avg_Utp)*(double(nh_samples[*site_iter])/nh_sample_rate); 
    }
    power_accum = 0.0;
    noise_power = 0.0;
    freq_domain = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        DSP.Start           ( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspStart");
     // TIME.Wait           (nh_wait_time);                
        TIME.Wait           (dig_capture_time);                
ProfileTT::SnapProfileTTimeDetail("DigMeasure_TimeWait");
        nh_port_timeout     = DSP.Wait( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DigWait");
        nh_port_timeout.Print();
   
// ** READ/PROCESS ** //
        DSP.ReadDigitizerTriggerSkew    (nh_port, nh_port_skew_data);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigSkew");

        DSP.ReadWaveform( msr_bb_waveform , nh_port, time_domain, time_domain_sim, DSP_DATA_TYPE_ALL );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigData");
 
        nh_port_over_range  = DSP.ReadOverrangeFlag  (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
        freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");

//        DSP.Stop            ( nh_port );
        freq_domain         += MATH.Sqrt((MATH.PowerFFT(time_domain)+1e-18)/2.0);
        power_accum         += freq_domain[(my_bins)];
        noise_power         += (MATH.Sum(freq_domain) - freq_domain[(my_bins)]); 
        SavedSites          = ActiveSites;
        site_iter           = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Timed Out:\n", int(*site_iter));
                printf("******************************************:\n");
             // time_domain[*site_iter] =0.3V + 0.0000001nV;
            }
            else
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Measured:\n", int(*site_iter));
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][(my_bins)]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
                printf("Digitizer Site %d Peak Time Domain  %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter])));
                printf("Digitizer Site %d Peak to Peak      %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter]))*2);
                printf("Digitizer Site %d RMS               %f\n", int(*site_iter), double(MATH.Max(time_domain[*site_iter]))*2.0*MATH.Sqrt(2.0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }
    }
    freq_domain         = (freq_domain/double(Num_Avg_Power));    
    MeasVoltageRMS      = freq_domain[(my_bins)] ;
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm ((freq_domain[(my_bins)]), 50.0);
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    temp_array          = (Pout);           // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 
    power_accum         /= double(Num_Avg_Power);
    noise_power         /= double(Num_Avg_Power); 
    SavedSites          = ActiveSites;
    site_iter           = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        Sample_Rate_Eff = nh_sample_rate/double(DecimationRatio[*site_iter]);
        FF              = Sample_Rate_Eff/double(nh_samples[*site_iter]);
        snr             =  MATH.Log((power_accum/FF)/(noise_power/(FF*nh_samples-1)))*10.0;
        printf("******************************************:\n");
        printf("Digitizer Site %d Voltage:  %f\n", int(*site_iter), double(power_accum[*site_iter]));
        printf("Digitizer Site %d Noise:    %f\n", int(*site_iter), double(noise_power[*site_iter]));
        printf("Digitizer Site %d SNR:      %f\n", int(*site_iter), double(snr[*site_iter]));
        printf("******************************************:\n");
    }

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR );
    }
    else if (trigger_option == 2)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER );
    }
    else if (trigger_option == 3)
    {
    printf("DSPDIG_TRIGGER.Check 1  %\n");
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_START );
    }
    else if (trigger_option == 4)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_AWG_START );
    }
    else if (trigger_option == 5)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_AWG_START );
    }

    if (ShowDetails_Dig)
    {
        source_dig_setup.Print();
        printf("NhdigPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency/1.0MHz), double(tone_amp), double(tone_phase));
    }

    if  (ShowDetails_Dig)
    {
    }

ProfileTT::SnapProfileTTime("Dig_Nighthawk_Syntax");

}
void NhBbDig::NhBbDigMsrCWDdc  ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, FloatS nh_dig_lvl , IntS Num_Avg , RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("DigMeasure_StartSyntax");
    static BoolS    first_run               = true;
    static BoolS    scale_waveform          = false;
    static BoolS    load_waveform           = true;

    FloatS          Capture_Time            = 0;
    UnsignedM       Decimation_Ratio        = Cpl_Decimation_Ratio;
    FloatS          Sample_Rate             = Cpl_Sample_Rate; 
    FloatS          Sample_Rate_Eff         = Cpl_Sample_Rate/Cpl_Decimation_Ratio; // AWG_CW_SAMPLE_RATE;
    IntS            Sample_Size             = Cpl_Sample_Size;      // AWG_CW_WAVEFORM_SIZE;
    IntS            Sample_Size_complex     = Sample_Size*2;
    IntS            Num_Avg_Power           = 1;
    IntS            Num_Avg_Utp             = 1;
    FloatS          FF                      = Sample_Rate_Eff/(Sample_Size);
    FloatM1D        time_domain_sim         (Sample_Size_complex);
    FloatM1D        time_domain_complex     (Sample_Size_complex);
    FloatM1D        freq_domain_complex     (Sample_Size);  
    FloatS          DigDdcIf_Freq           = 0.0MHz;

    FloatS          DigOffset               = 0.0V ;
    FloatS          tone_amp                = nh_dig_lvl;
    FloatS          tone_phase              = 0.0;
    BoolM1D         nh_port_timeout;
    BoolM1D         nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;

    FloatS          Dig_Z0                  = 50.0 ;  //dig Impedance
    FloatS          DigDbm50                = -6.0dBm;
    printf("DSPDIG.Power :    %f\n", double(DigDbm50));
    FloatS          DigVrms;
    FloatS          DigRange;
    FloatM          CalcMeasPower;
    Sites           SavedSites              = ActiveSites;
    SiteIter        site_iter               = SavedSites.Begin();
    FloatM          power_accum;
    FloatM          noise_power;
    FloatM          snr;
 
    if      ( Average_Mode == RF_AVERAGE_POWER )
    {
        Num_Avg_Power   = Num_Avg;
    }
    else if ( Average_Mode == RF_AVERAGE_UTP )
    {
        Num_Avg_Utp     = Num_Avg;
    }
 
    if (false)
    {
                    DigVrms         = MATH.Sqrt ( MATH.Pow( 10.0, DigDbm50/10.0 ) / 1000.0 * 50.0); //Vrms wrt 50Ohms
                    DigRange        = DigVrms* MATH.Sqrt(2.0) ;                                     //dBm in Volts Peak
    }
    else
    {
                    DigVrms         = nh_dig_lvl;
                    DigRange        = nh_dig_lvl;
    }
    printf("DSPDIG.Voltage :  %f\n", double(DigVrms));

    if (nh_Dig_50ohm)
    {
        DigRange    = 2.0 * DigRange;  
        Dig_Z0      = 50.0 ;
    }
    printf("DSPDIG.Range :    %f\n", double(DigRange));

    if (ShowDetails_Dig)
    {
        printf("dig Unison\n");
    }
    DSP.Initialize( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspInitialize");
    printf("DSPDIG.FS :    %f\n", double(Sample_Rate));
        IntS        number_samples = time_domain.GetSize();
    printf("DSPDIG.N :      %f\n", double(number_samples));

    DSP.DefineWaveform          ( msr_bb_cpl_waveform , nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DefineMeasure");

    DSP.SetSampleRate           ( msr_bb_cpl_waveform , Sample_Rate );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetSampleRate");

    DSP.SetDecimationRatio      ( msr_bb_cpl_waveform, Decimation_Ratio ); //  Needed for now...
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDecimationRatio");
    DSP.SetPoints               ( msr_bb_cpl_waveform, nh_samples );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetPoints");
    DSP.EnableDownconversionMode( nh_port, nh_bb_frequency, DigDdcIf_Freq);
ProfileTT::SnapProfileTTimeDetail("DigMeasure_EnableDownConversion");
   
    FloatM  nh_port_filter_frq = 1.0MHz;
    DSP.SetFilter               ( msr_bb_cpl_waveform, DSP_FILTER_BANDPASS, nh_port_filter_frq );

 // DSP.SetDigitizer     (nh_port, Sample_Rate, Decimation_Ratio , Sample_Size , Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode , 1 , MATH.Abs(RfIfFreq ) , RF_IF_FREQUENCY , RfDdcIf_Freq);


    DSP.SetDUTImpedance         ( nh_port, Dig_Z0 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDUTImpedence");

    DSP.SetRange                ( msr_bb_cpl_waveform, DigRange );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetRange");
    if ( DigOffset == 0.0 ) 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_GROUND );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetModeOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }
    else 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_DUT );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }

    DSP.Select                  ( msr_bb_cpl_waveform, nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspSelect");
//  DSP.SetClockSource          ( MsrPin, DSP_CLOCK_INTERNAL );
    DSP.Connect                 ( nh_port, DSP_TO_DUT , DSP_MODE_SE );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspConnect");

    DSP.Prepare             ();
ProfileTT::SnapProfileTTimeDetail("DigMeasure_Prepare");
    
    DSP.SetTimeout           ( 1000ms );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetTimeout");
    
    FloatM              MySimMeasData;
    power_accum = 0.0;
    noise_power = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        DSP.Start               ( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspStart");
        TIME.Wait               (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("DigMeasure_TimeWait");
        nh_port_timeout = DSP.Wait( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DigWait");
        nh_port_timeout.Print();
   
// ** READ/PROCESS ** //
        DSP.ReadWaveform( msr_bb_cpl_waveform , nh_port, time_domain_complex, time_domain_sim, DSP_DATA_TYPE_ALL );
        time_domain_complex *= 1.0;
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigData");

        nh_port_over_range = DSP.ReadOverrangeFlag  (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
     // DSP.ReadTriggerSkew     (nh_port, nh_port_skew_data );
//ProfileTT::SnapProfileTTimeDetail("Measure_ReadDiSkew");

        freq_domain_complex = MATH.ComplexPowerFFT(time_domain_complex)  + 1e-18;
ProfileTT::SnapProfileTTimeDetail("Measure_ComplexCalculation");

        SavedSites              = ActiveSites;
        site_iter               = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Timed Out:\n", int(*site_iter));
                printf("******************************************:\n");
             // time_domain[*site_iter] =0.3V + 0.0000001nV;
            }
            else
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Measured:\n", int(*site_iter));
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain_complex[*site_iter][0]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }

        power_accum += freq_domain_complex[0];
        noise_power += (MATH.Sum(freq_domain_complex) - freq_domain_complex[0]); 

        //Debug
     // freq_domain_complex = MATH.Log(time_domain_complex)*10;
    }
    
    power_accum /= double(Num_Avg_Power);
    noise_power /= double(Num_Avg_Power); 
    snr         =  MATH.Log((power_accum/FF)/(noise_power/(FF*Sample_Size-1)))*10.0;

    SavedSites              = ActiveSites;
    site_iter               = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        printf("******************************************:\n");
        printf("Digitizer Power:  %f\n", double(power_accum[*site_iter]));
        printf("Digitizer Noise:  %f\n", double(noise_power[*site_iter]));
        printf("Digitizer SNR:    %f\n", double(snr[*site_iter]));
        printf("******************************************:\n");
    }
    
    CalcMeasPower       = CONV.VoltsTodBm(MATH.Sqrt(power_accum/2.0), 50.0);
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_complex;
 // MeasVoltageRMS      = freq_domain[(my_bins)] ;



       
//    IntS TimeDomainSize = time_domain.GetSize();
//    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
//    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
// ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
//
//    FloatM      Pout ;    
//    FloatM      TriggerPout ;    
//    IntS        my_bins;
//    IntS        nonezero        = 0;
//    my_bins             = RF_MATH.ComputeBinNumber( nh_bb_frequency, nh_sample_rate, nh_samples[SITE_1]); 
//ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//
//    FloatM              temp_array;
//    freq_domain         = MATH.Sqrt((MATH.PowerFFT(time_domain)+1e-18)/2.0);
//    MeasVoltageRMS      = freq_domain[(my_bins)] ;
//ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
//    Pout                = CONV.VoltsTodBm ((freq_domain[(my_bins)]), 50.0);
//ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");
//
//    temp_array          = (Pout);           // just cann't use Pout_Array because it is unsize!!!!!!!!
//    CalcMeasPower       = temp_array ;
//    MeasPower           = CalcMeasPower ;
//    freq_domain         = freq_domain_meas;
 
ProfileTT::SnapProfileTTime("Dig_Nighthawk_Syntax");

}
void NhBbDig::NhBbDigMsrCW2Ddc ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, UnsignedM deci_ratio, FloatS ddc_if_freq, IntS trigger_option, FloatS TriggerLevel , FloatS nh_dig_lvl,   IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup )
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("DigMeasure_StartSyntax");
    static BoolS    first_run               = true;
    static BoolS    scale_waveform          = false;
    static BoolS    load_waveform           = true;
    Sites           SavedSites              = ActiveSites;
    SiteIter        site_iter               = SavedSites.Begin();

    UnsignedM       Decimation_Ratio        = deci_ratio ;
    FloatS          Sample_Rate             = nh_sample_rate; 
    FloatM          Sample_Rate_Eff         = nh_sample_rate/deci_ratio; // AWG_CW_SAMPLE_RATE;
    IntM            Sample_Size             = (nh_samples);      // AWG_CW_WAVEFORM_SIZE;
    IntM            Sample_Size_complex     = Sample_Size*2;
    FloatS          Capture_Time            = Sample_Size[*(ActiveSites.Begin())]/Sample_Rate_Eff[*(ActiveSites.Begin())];
   
    IntS            Num_Avg_Power           = 1;
    IntS            Num_Avg_Utp             = 1;
    FloatM          FF                      = Sample_Rate_Eff/(Sample_Size);
    FloatM1D        time_domain_sim;
    FloatM1D        time_domain_complex;
    FloatM1D        freq_domain_complex;  
    FloatS          DigDdcIf_Freq           = ddc_if_freq; // 0.10MHz;
 
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {    
       time_domain_sim.Resize (Sample_Size_complex[*site_iter]);
       time_domain_complex.Resize (Sample_Size_complex[*site_iter]);
       freq_domain_complex.Resize (Sample_Size[*site_iter]);
    }

    FloatS          DigOffset               = 0.0V ;
    FloatS          tone_amp                = nh_dig_lvl;
    FloatS          tone_phase              = 0.0;
    BoolM1D         nh_port_timeout;
    BoolM1D         nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;

    FloatS          Dig_Z0                  = 50.0 ;  //dig Impedance
    FloatS          DigDbm50                = -6.0dBm;
    printf("DSPDIG.Power :    %f\n", double(DigDbm50));
    FloatS          DigVrms;
    FloatS          DigRange;
    FloatM          CalcMeasPower;
    FloatM          power_accum;
    FloatM          noise_power;
    FloatM          snr;
 
    if      ( Average_Mode == RF_AVERAGE_POWER )
    {
        Num_Avg_Power   = Num_Avg;
    }
    else if ( Average_Mode == RF_AVERAGE_UTP )
    {
        Num_Avg_Utp     = Num_Avg;
    }
 
    if (false)
    {
                    DigVrms         = MATH.Sqrt ( MATH.Pow( 10.0, DigDbm50/10.0 ) / 1000.0 * 50.0); //Vrms wrt 50Ohms
                    DigRange        = DigVrms* MATH.Sqrt(2.0) ;                                     //dBm in Volts Peak
    }
    else
    {
                    DigVrms         = nh_dig_lvl;
                    DigRange        = nh_dig_lvl;
    }
    printf("DSPDIG.Voltage :  %f\n", double(DigVrms));

    if (nh_Dig_50ohm)
    {
        DigRange    = 2.0 * DigRange;  
        Dig_Z0      = 50.0 ;
    }
    printf("DSPDIG.Range :    %f\n", double(DigRange));

    if (ShowDetails_Dig)
    {
        printf("dig Unison\n");
    }
    DSP.Initialize( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspInitialize");
    printf("DSPDIG.FS :             %f\n", double(Sample_Rate));
    printf("DSPDIG.FS_Eff :         %f\n", double(Sample_Rate_Eff[*(ActiveSites.Begin())]));
        IntS        number_samples = time_domain.GetSize();
    printf("DSPDIG.N :              %f\n", double(number_samples));
    printf("DSPDIG.CaptureTime :    %f\n", double(Capture_Time));
    
 // DSP.DefineWaveform          ( msr_bb_cpl_waveform , nh_port );
    DSP.DefineComplexWaveform   ( msr_bb_cpl_waveform , nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DefineMeasure");

    DSP.SetSampleRate           ( msr_bb_cpl_waveform , Sample_Rate );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetSampleRate");

    DSP.SetDecimationRatio      ( msr_bb_cpl_waveform, Decimation_Ratio ); //  Needed for now...
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDecimationRatio");
    DSP.SetPoints               ( msr_bb_cpl_waveform, nh_samples );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetPoints");
    DSP.EnableDownconversionMode( nh_port, nh_bb_frequency, DigDdcIf_Freq);
ProfileTT::SnapProfileTTimeDetail("DigMeasure_EnableDownConversion");
   
    FloatM  nh_port_filter_frq = 100.0MHz;
    DSP.SetFilter               ( msr_bb_cpl_waveform, DSP_FILTER_BANDPASS, nh_port_filter_frq );

 // DSP.SetDigitizer     (nh_port, Sample_Rate, Decimation_Ratio , Sample_Size , Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode , 1 , MATH.Abs(RfIfFreq ) , RF_IF_FREQUENCY , RfDdcIf_Freq);


    DSP.SetDUTImpedance         ( nh_port, Dig_Z0 );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetDUTImpedence");

    DSP.SetRange                ( msr_bb_cpl_waveform, DigRange );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetRange");
    if ( DigOffset == 0.0 ) 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_GROUND );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetModeOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }
    else 
    {
        DSP.SetOffsetMode       ( nh_port, DSP_OFFSET_DUT );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetOffset");
        DSP.SetCommonModeOffset ( nh_port, DigOffset );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetCommonModeOffset");
    }

    DSP.Select                  ( msr_bb_cpl_waveform, nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspSelect");
//  DSP.SetClockSource          ( MsrPin, DSP_CLOCK_INTERNAL );
    DSP.Connect                 ( nh_port, DSP_TO_DUT , DSP_MODE_SE );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspConnect");

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
     // DSP.SetEnvelopeTriggerLevel ( nh_port, TriggerLevel, 0.005s,  DSP_TRIGGER_RISING , 0 );
        DSP.SetEnvelopeTriggerLevel ( nh_port, TriggerLevel, 0.001,   DSP_TRIGGER_RISING , 0 );
        DSP.SetTriggerDelay         ( nh_port, -0.00000242 );
        DSP.SetTriggerDelay         ( nh_port, +0.00000242 );
        DSP.ConnectTrigger          ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 2)
    {
        DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING );
     // DSP.ConnectDUTTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_LOW );
    }
    else if (trigger_option == 3)
    {
    printf("DSPDIG_TRIGGER.Check 1  %\n");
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

    DSP.Prepare             ();
ProfileTT::SnapProfileTTimeDetail("DigMeasure_Prepare");
    
    DSP.SetTimeout           ( 1000ms );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_SetTimeout");
    
    FloatM              MySimMeasData;
    power_accum = 0.0;
    noise_power = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        DSP.Start               ( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DspStart");
        TIME.Wait               (nh_wait_time);                
ProfileTT::SnapProfileTTimeDetail("DigMeasure_TimeWait");
        nh_port_timeout = DSP.Wait( nh_port );
ProfileTT::SnapProfileTTimeDetail("DigMeasure_DigWait");
        nh_port_timeout.Print();
   
// ** READ/PROCESS ** //
        DSP.ReadWaveform( msr_bb_cpl_waveform , nh_port, time_domain_complex, time_domain_sim, DSP_DATA_TYPE_ALL );
        time_domain_complex *= 1.0;
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigData");

        nh_port_over_range = DSP.ReadOverrangeFlag  (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
    //  DSP.ReadTriggerSkew     (nh_port, nh_port_skew_data );
//ProfileTT::SnapProfileTTimeDetail("Measure_ReadDiSkew");

        BoolM       is_burst_sig;
        IntM        start_index;
        IntM1D      burst_index;
        FloatM      start_index_time;
        FloatM1D    burst_index_time;

        if (false) //  IF dc_if is not 0.0MHz
        {
            freq_domain_complex = MATH.ComplexFFT(time_domain_complex)  + 1e-18;
            FloatM1D temp_array (nh_samples[SITE_1]/2+1);
            temp_array          = freq_domain_complex.Slice (0, nh_samples-1);        
            time_domain         = MATH.InverseFFT(temp_array);
            freq_domain         = RF_MATH.ConvertTOdBm (time_domain);
        }
        else
        {
            FloatM1D temp_array;
            MD_MATH.Envelope    (time_domain_complex, temp_array);
            time_domain = temp_array;

            RfEnvelope dig_cap_env;
            dig_cap_env.CreateFromCplxTime(time_domain_complex,Sample_Rate_Eff[*(ActiveSites.Begin())] );
          //IntM  start_indx = dig_cap_env.GetBurstStartIndex( 20e-6, -20.0);//                // use the smoother rate in sec
         // is_burst_sig        = dig_cap_env.IsBurstSignal();
            start_index         = dig_cap_env.GetBurstStartIndex( 20e-6);//                // use the smoother rate in sec
            burst_index         = dig_cap_env.GetBurstIndices( (2.0/Sample_Rate_Eff[*(ActiveSites.Begin())]), 10.0 );//                // use the smoother rate in sec
            start_index_time    = start_index/Sample_Rate_Eff;
            burst_index_time    = burst_index/Sample_Rate_Eff;
            
         // std::hex(start_indx[*(ActiveSites.Begin())] );
            printf("DSPDIG.FS :             %f\n", double(Sample_Rate));
            VSAPlotter::PLOT.BasicLine( "TestPlotComplex", "TestPlot1",     "DigEnvBBWaveform", time_domain);
                      
        }
        freq_domain_complex = MATH.ComplexPowerFFT(time_domain_complex)  + 1e-18;
ProfileTT::SnapProfileTTimeDetail("Measure_ComplexCalculation");

        SavedSites              = ActiveSites;
        site_iter               = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Timed Out:\n", int(*site_iter));
                printf("******************************************:\n");
             // time_domain[*site_iter] =0.3V + 0.0000001nV;
            }
            else
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Measured:\n", int(*site_iter));
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain_complex[*site_iter][0]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("Digitizer Site %d BurstStartBin     %f\n", int(*site_iter), double(start_index[*site_iter]));
                printf("Digitizer Site %d BurstStartTime    %f\n", int(*site_iter), double(start_index_time[*site_iter]));
                printf("Digitizer Site %d BurstStopBin      %f\n", int(*site_iter), double(burst_index[*site_iter][0]));
                printf("Digitizer Site %d BurstStopBin      %f\n", int(*site_iter), double(burst_index[*site_iter][1]));
                printf("Digitizer Site %d BurstStopTime     %f\n", int(*site_iter), double(burst_index_time[*site_iter][0]));
                printf("Digitizer Site %d BurstStopTime     %f\n", int(*site_iter), double(burst_index_time[*site_iter][1]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter][0]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }

        power_accum += freq_domain_complex[0];
        noise_power += (MATH.Sum(freq_domain_complex) - freq_domain_complex[0]); 

        //Debug
     // freq_domain_complex = MATH.Log(time_domain_complex)*10;
    }
    
    power_accum /= double(Num_Avg_Power);
    noise_power /= double(Num_Avg_Power); 
    snr         =  MATH.Log((power_accum/FF)/(noise_power/(FF*Sample_Size-1)))*10.0;

    SavedSites              = ActiveSites;
    site_iter               = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        printf("******************************************:\n");
        printf("Digitizer Power:  %f\n", double(power_accum[*site_iter]));
        printf("Digitizer Noise:  %f\n", double(noise_power[*site_iter]));
        printf("Digitizer SNR:    %f\n", double(snr[*site_iter]));
        printf("******************************************:\n");
    }
    
    CalcMeasPower       = CONV.VoltsTodBm(MATH.Sqrt(power_accum/2.0), 50.0);
    MeasPower           = CalcMeasPower ;
 // MeasVoltageRMS      = freq_domain[(my_bins)] ;

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR );
    }
    else if (trigger_option == 2)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_START_TOGETHER );
    }
    else if (trigger_option == 3)
    {
    printf("DSPDIG_TRIGGER.Check 1  %\n");
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_START );
    }
    else if (trigger_option == 4)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_AWG_START );
    }
    else if (trigger_option == 5)
    {
        DSP.DisconnectTrigger       ( nh_port, DSP_TRIGGER_AWG_START );
    }


       
//    IntS TimeDomainSize = time_domain.GetSize();
//    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
//    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
// ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
//
//    FloatM      Pout ;    
//    FloatM      TriggerPout ;    
//    IntS        my_bins;
//    IntS        nonezero        = 0;
//    my_bins             = RF_MATH.ComputeBinNumber( nh_bb_frequency, nh_sample_rate, nh_samples[SITE_1]); 
//ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//
//    FloatM              temp_array;
//    freq_domain         = MATH.Sqrt((MATH.PowerFFT(time_domain)+1e-18)/2.0);
//    MeasVoltageRMS      = freq_domain[(my_bins)] ;
//ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
//    Pout                = CONV.VoltsTodBm ((freq_domain[(my_bins)]), 50.0);
//ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");
//
//    temp_array          = (Pout);           // just cann't use Pout_Array because it is unsize!!!!!!!!
//    CalcMeasPower       = temp_array ;
//    MeasPower           = CalcMeasPower ;
//    freq_domain         = freq_domain_meas;
 
ProfileTT::SnapProfileTTime("Dig_Nighthawk_Syntax");

}
