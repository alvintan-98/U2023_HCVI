
#include "BBCommon.h"
#include "NHVerifyLibrary.h"

#define     DSP_TimeOut                     500ms
#define     AWG_Min_Voltage                 180mV
#define     DIG_Min_SampleFreq              40MHz
#define     Cpl_Decimation_Ratio            256
#define     Cpl_Sample_Rate                 102.4MHz/1.
#define     Cpl_Sample_Size                 4096*2/Cpl_Decimation_Ratio

using namespace std;

StringS     AwgBbWaveformName     = "NightHawk_BB_Awg_Source";
StringS     DigBbWaveformName     = "NightHawk_BB_Dig_Measure";
StringS     DigBbCplWaveformName = "NightHawk_BB_Dig_cpl_Measure";


void BBComAwgSource(PinM nh_port, BoolS nh_awg_50ohm, FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D& nh_bbi_waveform, FloatS nh_wait_time, StringS source_awg_setup)
{
    static BoolS first_run       = true;
    static BoolS scale_waveform  = false;
    static BoolS load_waveform   = true;
    FloatS awg_fres    = 0.0;
    FloatS tone_amp    = nh_amplitude;
    FloatS tone_phase  = 0.0;
    FloatS AWG_Z0      = 50.0;  //Awg Impedance
    FloatS AwgDbm50    = -6.0dBm;
    FloatS AwgVrms;
    FloatS AwgRange;
    AwgVrms = nh_amplitude;
    AwgRange = nh_amplitude;

    if(nh_awg_50ohm)
    {
        AwgRange = 1.0 * AwgRange;
        AWG_Z0 = 50.0;
    }

    DSP.Initialize(nh_port);

    BBComAwgCreateWaveform(nh_port, nh_bb_frequency, nh_sample_rate, nh_samples, tone_amp, tone_phase, AwgBbWaveformName, nh_bbi_waveform, load_waveform, scale_waveform, source_dc, loop_count);
    IntS number_samples = nh_bbi_waveform.GetSize();
    awg_fres = nh_sample_rate / double(number_samples);

    APP_TRACE("Power:  AwgDbm50      ", AwgDbm50)
    APP_TRACE("Voltage:AwgVrms       ", AwgVrms)
    APP_TRACE("Range:  AwgRange      ", AwgRange)
    APP_TRACE("N:      number_samples", number_samples)
    APP_TRACE("FS:     nh_sample_rate", nh_sample_rate)
    APP_TRACE("FRES:   awg_fres      ", awg_fres)

    DSP.SetDUTImpedance(nh_port, AWG_Z0);

    if(true)
    {
        if(AwgRange < AWG_Min_Voltage)
        {
            DSP.SetGain(nh_port, 1.0, DSP_ANALOG_GAIN);
            FloatS  AwgRangeDigital;
            AwgRangeDigital = AwgRange / AWG_Min_Voltage;
            DSP.SetGain(nh_port, AwgRangeDigital, DSP_DIGITAL_GAIN);
            DSP.SetRange(AwgBbWaveformName, AWG_Min_Voltage);
        }
        else
        {
            DSP.SetGain(nh_port, 1.0, DSP_DIGITAL_GAIN);
            DSP.SetGain(nh_port, 1.0, DSP_ANALOG_GAIN);
            DSP.SetRange(AwgBbWaveformName, AwgRange);
        }
    }
    else
    {
        DSP.SetGain(nh_port, nh_amplitude, DSP_AUTO_GAIN);
        DSP.SetRange(AwgBbWaveformName, 1.0);
    }

    DSP.SetCommonModeOffset(nh_port, nh_dc_offset);

    DSP.Connect(nh_port, DSP_TO_DUT, DSP_MODE_SE);  // Connect AWG to DUT Site

    DSP.Select(AwgBbWaveformName, nh_port);

    DSP.SetSampleRate(AwgBbWaveformName, nh_sample_rate);

    DSP.Prepare();
    TIME.Wait(10ms);

    DSP.SetTimeout(DSP_TimeOut);
    TIME.Wait(nh_wait_time);

    DSP.Start(nh_port);
    TIME.Wait(nh_wait_time);

} // BBComAwgSource



void BBComAwgCreateWaveform(PinM nh_port, FloatS nh_bb_frequency, FloatS& Sample_Rate, UnsignedS Samples, FloatS tone_amp, FloatS tone_phase, StringS my_bb_waves_name, FloatS1D& my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count)
{

    //  Create and load Baseband Waveform
    FloatS1D  tone_array_i(Samples);
    FloatS1D  tone_array_q(Samples);
    FloatS1D  tone_array_i_new;
    FloatS1D  tone_array_q_new;
    FloatS Sample_Rate_New;
    FloatS samplesS = Samples;
    IntS swg_tone_bin = int(samplesS * nh_bb_frequency / Sample_Rate); //RF_MATH.ComputeBinNumber(nh_bb_frequency , Sample_Rate, Samples);
    tone_amp = 1.0;


    if(load_wave)
    {
        tone_array_i[swg_tone_bin * 2] = MATH.Cos(MATH.Rad(tone_phase)) * (tone_amp);
        tone_array_i[swg_tone_bin * 2 + 1] = MATH.Sin(MATH.Rad(tone_phase)) * (tone_amp);
        tone_array_i                     = MATH.InverseFFT(tone_array_i);
        tone_array_q                     = tone_array_i;

        FloatS n_interp;
        //TODO: NHMISCRF.CheckWaveform      (tone_array_i, tone_array_q, Sample_Rate, tone_array_i_new, tone_array_q_new, Sample_Rate_New , n_interp);
        IntS         number_samples = tone_array_i_new.GetSize();
        Sample_Rate                 = Sample_Rate_New;

        if(source_dc)
        {
            tone_array_i_new           = 1.0;
        }

        DSP.DisableInterpolationMode(nh_port);
        DSP.EnableInterpolationMode(nh_port);

        DSP.DefineWaveform(my_bb_waves_name,  nh_port);
        if(scale_waveform)
        {
            DSP.LoadNormalizedWaveform(my_bb_waves_name,  tone_array_i_new,   true);
            // DSP.LoadWaveform  (my_bb_waves_name,  tone_array_i_new,   true);
        }
        else
        {
            DSP.LoadNormalizedWaveform(my_bb_waves_name,  tone_array_i_new);
            // DSP.LoadWaveform  (my_bb_waves_name,  tone_array_i_new        );
        }
        DSP.SetLoopCount(my_bb_waves_name,  loop_count);
        DSP.SetInterpolationRatio(my_bb_waves_name,  1);
        DSP.SetStaticDCOutputOnStop(nh_port,      0.0);

        my_bbi_waveform.Resize(number_samples);
        my_bbi_waveform                 = tone_array_i_new;

    }

} // BBComAwgCreateWaveform



void BBComDigMeasure(PinM nh_port, BoolS nh_Dig_50ohm, FloatS nh_bb_frequency, FloatS nh_sample_rate, UnsignedM nh_samples, FloatS nh_dig_lvl, FloatS DigOffset, BoolS source_dc, IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time, FloatM& MeasVoltageRMS,  FloatM& MeasPower, FloatM1D& time_domain, FloatM1D& freq_domain, StringS  source_dig_setup)
{

    static BoolS    first_run       = true;
    static BoolS    scale_waveform  = false;
    static BoolS    load_waveform   = true;

//    FloatS          DigOffset       = 0.0V;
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

    FloatS          Dig_Z0          = 50.0;  //dig Impedance
    FloatS          DigDbm50        = -6.0dBm;
    FloatS          DigVrms;
    FloatS          DigRange;
    FloatM          CalcMeasPower;
    FloatM          power_accum;
    FloatM          noise_power;
    FloatM          snr;
    //Sites           SavedSites      = ActiveSites;
    //SiteIter        site_iter       = SavedSites.Begin();
    IntS            TimeDomainSize;
    //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
    //{
    //    TimeDomainSize  = IntS((int)nh_samples[*site_iter]);
    //}
    TimeDomainSize  = IntS((int)nh_samples[SITE_1]);

    double          deciRatioFrac   = 0;
    double          deciStagesFrac  = 0;
    double          deciStages      = 0;
    double          deciRatio       = 1;
    double          freqRes         = 1;
    UnsignedM       DecimationRatio = 1; // 256;

    if(nh_sample_rate   <= DIG_Min_SampleFreq)
    {
        deciRatioFrac   = DIG_Min_SampleFreq / nh_sample_rate;
        deciStagesFrac  = log2(deciRatioFrac);
        deciStages      = ceil(deciStagesFrac);
        deciRatio       = double(pow(2, deciStages));
        Sample_Rate_Eff = nh_sample_rate * deciRatio;

        if((Sample_Rate_Eff == DIG_Min_SampleFreq) && deciStages < 8)     //Force the 62.5MHz case use 1 stage
        {
            Sample_Rate_Eff *= 2.0;
            deciRatio       *= 2;
            deciStages++;
        }
        //SavedSites          = ActiveSites;
        //site_iter           = SavedSites.Begin();
        //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
        //{
        //    freqRes         = Sample_Rate_Eff / deciRatio / double(nh_samples[*site_iter]);
        //}
        freqRes = Sample_Rate_Eff / deciRatio / double(nh_samples[SITE_1]);
        if( APPTrace)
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
    //SavedSites          = ActiveSites;
    //site_iter           = SavedSites.Begin();

    if(Average_Mode == RF_AVERAGE_POWER)
    {
        Num_Avg_Power   = Num_Avg;
    }
    else if(Average_Mode == RF_AVERAGE_UTP)
    {
        Num_Avg_Utp     = Num_Avg;
    }

    DigVrms         = nh_dig_lvl;
    //DigRange        = nh_dig_lvl;
    FloatS DigIn = nh_dig_lvl+DigOffset;
    DigIn = MATH.Abs(DigIn);
    DigRange        = DigIn;
    APP_TRACE( "DigRange", DigRange)


    if(nh_Dig_50ohm)
    {
        DigRange    = 2.0 * DigRange;
        Dig_Z0      = 50.0;
    }

    if( APPTrace )
    {
        printf("dig Unison\n");
    }
   // DSP.Initialize(nh_port);

    time_domain.Resize(TimeDomainSize);
    freq_domain.Resize(TimeDomainSize / 2 + 1);
    FloatM1D            freq_domain_meas(TimeDomainSize / 2 + 1);
    FloatM1D            time_domain_sim(TimeDomainSize);
    IntS        number_samples = TimeDomainSize; //time_domain.GetSize();

    if( APPTrace )
    {
        printf("DSPDIG.Power :    %f\n", double(DigDbm50));
        printf("DSPDIG.Sample_Rate_Eff :  %f\n", double(Sample_Rate_Eff));
        //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
        //{
        //    printf("DSPDIG.DecimationRatio :  %f\n", double(DecimationRatio[*site_iter]));
        //}
        printf("DSPDIG.DecimationRatio :  %f\n", double(DecimationRatio[SITE_1]));
        printf("DSPDIG.Voltage :          %f\n", double(DigVrms));
        printf("DSPDIG.Range :            %f\n", double(DigRange));
        printf("DSPDIG.FS :               %f\n", double(nh_sample_rate));
        printf("DSPDIG.N :                %f\n", double(number_samples));
    }

    DSP.DefineWaveform(DigBbWaveformName, nh_port);

    DSP.SetSampleRate(DigBbWaveformName, nh_sample_rate);

    DSP.SetDecimationRatio(DigBbWaveformName, DecimationRatio); //  Needed for now...

    DSP.SetPoints(DigBbWaveformName, nh_samples);

    DSP.SetUTPAveraging(DigBbWaveformName, Num_Avg_Utp);

    DSP.SetInvalidMeasureValue(nh_port, 1.234567);

    DSP.SetDUTImpedance(nh_port, Dig_Z0);

    DSP.SetRange(DigBbWaveformName, DigRange);

    DSP.SetCommonModeOffset(nh_port, DigOffset);

    DSP.Select(DigBbWaveformName, nh_port);

    DSP.Connect(nh_port, DSP_TO_DUT, DSP_MODE_SE);

    DSP.Prepare();
    TIME.Wait(10ms);

    DSP.SetTimeout(1000ms);

    FloatM      Pout;
    FloatM      TriggerPout;
    IntS        my_bins;
    IntS        nonezero    = 0;

    if(source_dc)
    {
        my_bins         = 0;
    }
    else
    {
        //SavedSites          = ActiveSites;
        //site_iter           = SavedSites.Begin();
        //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
        //{
        //    FloatS samplesS = (nh_samples[*site_iter] * DecimationRatio[*site_iter]);
        //    my_bins = int(samplesS * nh_bb_frequency / nh_sample_rate); // my_bins = RF_MATH.ComputeBinNumber(nh_bb_frequency, nh_sample_rate, (nh_samples[*site_iter] * DecimationRatio[*site_iter]));
        //}
        FloatS samplesS = (nh_samples[SITE_1] * DecimationRatio[SITE_1]);
        my_bins = int(samplesS * nh_bb_frequency / nh_sample_rate); // my_bins = RF_MATH.ComputeBinNumber(nh_bb_frequency, nh_sample_rate, (nh_samples[*site_iter] * DecimationRatio[*site_iter]));
    }

    //time_domain.Resize(TimeDomainSize);
    //freq_domain.Resize(TimeDomainSize / 2 + 1);
    //FloatM1D            freq_domain_meas(TimeDomainSize / 2 + 1);
    //FloatM1D            time_domain_sim(TimeDomainSize);
    Num_Avg_Power = 1;
    FloatM              temp_array;
    FloatS              dig_capture_time;
    //SavedSites          = ActiveSites;
    //site_iter           = SavedSites.Begin();
    //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
    //{
    //    dig_capture_time = double(Num_Avg_Utp) * (double(nh_samples[*site_iter]) / nh_sample_rate);
    //}
    dig_capture_time = double(Num_Avg_Utp) * (double(nh_samples[SITE_1]) / nh_sample_rate);
    power_accum = 0.0;
    noise_power = 0.0;
    freq_domain = 0.0;
    for( unsigned i = 0; i < Num_Avg_Power; i++ )
    {
        DSP.Start(nh_port);

        TIME.Wait(dig_capture_time);
 
        nh_port_timeout     = DSP.Wait(nh_port);
        nh_port_timeout.Print();

// ** READ/PROCESS ** //
        DSP.ReadDigitizerTriggerSkew(nh_port, nh_port_skew_data);

        DSP.ReadWaveform(DigBbWaveformName, nh_port, time_domain, time_domain_sim, DSP_DATA_TYPE_ALL);

        nh_port_over_range  = DSP.ReadOverrangeFlag(nh_port);
        //freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
        freq_domain_meas    = MATH.Sqrt((MATH.PowerFFT(time_domain) + 1e-18) / 50.0);
        for( int i=0; i<(TimeDomainSize/2+1); i++)
        {
            freq_domain_meas[SITE_1][i] = 10 * log10( freq_domain_meas[SITE_1][i]/0.001 );
        }

        freq_domain         += MATH.Sqrt((MATH.PowerFFT(time_domain) + 1e-18) / 2.0);
        power_accum         += freq_domain[(my_bins)];
        noise_power         += (MATH.Sum(freq_domain) - freq_domain[(my_bins)]);
        //SavedSites          = ActiveSites;
        //site_iter = SavedSites.Begin();
        //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
        {
            //if(nh_port_timeout[*site_iter][0])
            if(nh_port_timeout[SITE_1][0])
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Timed Out:\n", int (SITE_1));
                printf("******************************************:\n");
                // time_domain[*site_iter] =0.3V + 0.0000001nV;
            }
            else
            {
                if( APPTrace)
                {
                    printf("******************************************:\n");
                    printf("Digitizer Site %d Has Measured:\n", int (SITE_1));
                    printf("Digitizer Site %d Value:            %f\n", int (SITE_1), double(freq_domain[SITE_1][(my_bins)]));
                    printf("Digitizer Site %d Bin               %f\n", int (SITE_1), double(my_bins));
                    printf("Digitizer Site %d Peak Time Domain  %f\n", int (SITE_1), double(MATH.Max(time_domain[SITE_1])));
                    printf("Digitizer Site %d Peak to Peak      %f\n", int (SITE_1), double(MATH.Max(time_domain[SITE_1])) * 2);
                    printf("Digitizer Site %d RMS               %f\n", int (SITE_1), double(MATH.Max(time_domain[SITE_1]))*2.0 * MATH.Sqrt(2.0));
                    printf("Digitizer Site %d Skew              %f\n", int (SITE_1), double(nh_port_skew_data[SITE_1]));
                    printf("******************************************:\n");
                }            
            }
            //if(nh_port_over_range[*site_iter][0])
            if(nh_port_over_range[SITE_1][0])
            {
                printf("******************************************:\n");
                //printf("Digitizer Site %d Has Overranged:\n", int (*site_iter));
                printf("Digitizer Site %d Has Overranged:\n", int (SITE_1));
                printf("******************************************:\n");
                // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }
    }
    freq_domain         = (freq_domain / double(Num_Avg_Power));
    MeasVoltageRMS      = freq_domain[(my_bins)];
    Pout                = CONV.VoltsTodBm((freq_domain[(my_bins)]), 50.0);

    temp_array          = (Pout);           // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array;
    MeasPower           = CalcMeasPower;
    freq_domain         = freq_domain_meas;

    power_accum         /= double(Num_Avg_Power);
    noise_power         /= double(Num_Avg_Power);
    //SavedSites          = ActiveSites;
    //site_iter           = SavedSites.Begin();
    //for(; !site_iter.End(); ++site_iter ) // Please Change to use one line
    {
        Sample_Rate_Eff = nh_sample_rate / double(DecimationRatio[SITE_1]);
        FF              = Sample_Rate_Eff / double(nh_samples[SITE_1]);
        snr             =  MATH.Log((power_accum / FF) / (noise_power / (FF * nh_samples - 1))) * 10.0;
        if( APPTrace)
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Voltage:  %f\n", int (SITE_1), double(power_accum[SITE_1]));
            printf("Digitizer Site %d Noise:    %f\n", int (SITE_1), double(noise_power[SITE_1]));
            printf("Digitizer Site %d SNR:      %f\n", int (SITE_1), double(snr[SITE_1]));
            printf("******************************************:\n");
        }
    }

    if( APPTrace)
    {
        source_dig_setup.Print();
        printf("NhdigPort Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]\n", double(nh_bb_frequency / 1.0MHz), double(tone_amp), double(tone_phase));
    }

} // BBComDigMeasure


FloatM BBComDigMeasureDc(PinM digPin, FloatS digRate, UnsignedM digSamples, FloatS digVRng, FloatS digVoltage, FloatS digOffset, IntS Num_Avg, FloatS digWait )
{
    APP_TRACE( "Enter BBComDigMeasureDc", "" )
    // Define a waveform to contain the digitized input signal

    /*  Already programmed 
    DSP.SetDUTImpedance(nh_port, Dig_Z0);
    DSP.Connect(nh_port, DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetTimeout(1000ms);
    DSP.ReadDigitizerTriggerSkew(nh_port, nh_port_skew_data);
    DSP.SetFilter(WaveformName, DSP_FILTER_BYPASS, 50e6);  //50e6 forces dig filter to bypass?
    DSP.SetOffsetMode(digPin, DSP_OFFSET_GROUND);
    */
    UnsignedM  DecimationRatio = 1; 
    //DSP.SetDecimationRatio(DigBbWaveformName, DecimationRatio); //  Needed for now...
    IntS Num_Avg_Utp = Num_Avg;
    //DSP.SetUTPAveraging(DigBbWaveformName, Num_Avg_Utp);
    //DSP.SetInvalidMeasureValue(digPin, 1.234567);

    DSP.DefineWaveform( DigBbWaveformName, digPin ); 
    DSP.SetSampleRate( DigBbWaveformName, digRate); 
    DSP.DisableDownconversionMode(digPin);  

    //FloatS digRange = 2 * MATH.Abs(digVoltage + digOffset);
    FloatS digRange = MATH.Abs(digVoltage ); 
    if( digVRng!=0.0)
    {
        digRange = digVRng;
    }
    APP_TRACE( "Set digRange", digRange )
    DSP.SetRange( DigBbWaveformName, digRange);					 
    DSP.SetDecimationRatio(DigBbWaveformName, DecimationRatio); //  Needed for now...
    DSP.SetUTPAveraging(DigBbWaveformName, Num_Avg_Utp);
    DSP.SetInvalidMeasureValue(digPin, 1.234567);

    DSP.SetPoints( DigBbWaveformName, digSamples); 
    DSP.DisableLowSamplingMode(digPin); 
    DSP.SetCommonModeOffset(digPin, digOffset);              
                  

    // Select and prepare waveform
    DSP.Select( DigBbWaveformName, digPin);
    DSP.Prepare();

    if(digWait!=0.0)
    {
        TIME.Wait( digWait);
    }

    FloatM1D getRngM1D = DSP.GetRange( DigBbWaveformName, digPin );
    APP_TRACE( "Get digRange", getRngM1D )
    	
    // Start the digitizer and wait for capture to finish
    FloatS captureTimeS = ((float)digSamples[SITE_1]/(float)digRate) * 1.05 ;
	DSP.SetTimeout( captureTimeS);
    DSP.Start(digPin);
    //TIME.Wait( captureTimeS);
    BoolM1D dig_timeout = DSP.Wait(digPin);
    if( dig_timeout[SITE_1] == true)
    {
        cout << "**********************************" << endl;
        cout << "*** ERROR *** Digitizer Timeout!" << endl;
        cout << "**********************************" << endl;
    }

    // Read back data using sized SV array
    //UnsignedM skewData = 0;
    //DSP.ReadDigitizerTriggerSkew( digPin, skewData);
    FloatM simDataM = 0.0;
    int numSamps = digSamples[SITE_1];
    FloatM1D digRdgsM1D( numSamps);
    FloatM1D simDataM1D( numSamps);
    //DSP.ReadWaveform( DigBbWaveformName, digPin, digRdgsM1D, simDataM);
    DSP.ReadWaveform( DigBbWaveformName, digPin, digRdgsM1D, simDataM1D, DSP_DATA_TYPE_ALL);
    
    FloatM1D digRngM1D = DSP.GetRange( DigBbWaveformName, digPin );
    BoolM1D overRangeM1D  = DSP.ReadOverrangeFlag(digPin);
    FloatM averageRdgM = MATH.Average( digRdgsM1D);
    APP_TRACE( "averageRdgM", averageRdgM )

    if( APPTrace)
    {
        for(int i=0; i<50; i+=10)
        {
            cout << "digRdgsM1D[SITE_1][<<" << i << "] = " << digRdgsM1D[SITE_1][i] << endl;
        }
        cout << "Max = " << MATH.Max(digRdgsM1D[SITE_1]) << endl;
        cout << "Min = " << MATH.Min(digRdgsM1D[SITE_1]) << endl;
        cout << "DSP Filter Type =" << DSP.GetFilter( DigBbWaveformName, digPin) << endl;
        cout << "Range = " << digRngM1D  << endl;
        cout << "DSP Filter Type =" << DSP.GetFilter( DigBbWaveformName, digPin) << endl;
    }

    if( ExpandedDatalog || (overRangeM1D[SITE_1][0]==true) ) 
    {
        cout << "Dig Max = " << MATH.Max(digRdgsM1D[SITE_1]) << endl;
        cout << "Dig Min = " << MATH.Min(digRdgsM1D[SITE_1]) << endl;
        cout << "averageRdgM  = "   << averageRdgM  << endl;
        cout << "Range = "   << digRngM1D  << endl;
        if( overRangeM1D[SITE_1][0])
        {
            cout << "*** ERROR Digitizer Overranged! ***" << endl;
        }
    } 

    return( averageRdgM);

} // BBComDigMeasureDC



//------------------------------------------------------------------------------
double BBComSqrtSumSqs( FloatS1D& freqDomainArray, int freqDomainLen, int fundBin, int startBin, int stopBin, bool includeDC, 
                   bool includeFund, bool includeHarms, bool includeNoise, double binFreq )
{
        double binSqSum=0.0;
        double binSum=0.0;

        // check input arguments
        if( freqDomainArray==0) return( 9999.1);
        if( freqDomainLen<=0) return( 9999.2);
        if( fundBin<=0) return( 9999.3);
        if( fundBin>freqDomainLen || startBin>freqDomainLen || startBin>freqDomainLen ) return( 9999.4 ); 

        if( startBin<0) startBin=0;
        if( stopBin<=0) stopBin=freqDomainLen;

        // calculate the sum
        for( int bin=startBin; bin<stopBin; bin++)
        {
            bool add2SqSum=false;

            // ignore the first bin
            if( (bin>=(fundBin-1) && bin<fundBin) || (bin>fundBin && (bin<=fundBin+1)) ) continue;

            // RSS the bin values to be included
            if( bin==0)
            {
               // DC
               if( includeDC==true) add2SqSum=true;
            }
            else if( bin%fundBin==0 )
            {
                // fundamental or harmonic
                if( bin==fundBin )
                {
                    // fundamental
                    if( includeFund==true) { add2SqSum=true;}
                }
                else
                {
                    // harmonic
                    if( includeHarms==true ){ add2SqSum=true;}
                }
            }
            else
            {
                // Noise
                if( includeNoise==true) add2SqSum=true;
            }

            // Sum the Squares
            if( add2SqSum==true) 
            {
                binSqSum += freqDomainArray[bin] * freqDomainArray[bin];
            }
                
        }
        binSum=sqrt( binSqSum );

        return( binSum);
} // BBComSqrtSumSqs




////////////////////////
/// Reference from DCTM
////////////////////////
///
//_DSP_FundamentalBin = (int)( _DUTSource_FundamentalFrequency/_DSP_SampleRate * _DSP_TimeDomainLen + 0.50 );

// Fundamental Amplitude
//_DSP_Amplitude = _DSP_FreqDomainMagArray[_DSP_FundamentalBin];

// _DSP_Utp = _DSP_TimeDomainLen / _DSP_SampleRate;
// _DSP_BinFreq = 1.0/_DSP_Utp;
// 
// Full Noise 
//_DSP_FullNoise = (1.0/sqrt(2.0)) * BBComSqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/1, /*stop*/_DSP_FreqDomainLen, 
//                                                       /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, /*AWeight*/false, _DSP_BinFreq );  // Full Fourier Spectrum


// Use Non-A-Weighting for full spectrum
//_DSP_SNRF = 20.0*log10( _DSP_Amplitude / (sqrt(2.0)*_DSP_FullNoise) );        // Signal to Noise Ratio across Nyquist

/*
        for(unsigned long bin=1; bin<=_DSP_FreqDomainLen; bin++)
        {
            if( bin==_DSP_FundamentalBin ) continue;

            // Full Band - from 2nd harmonic to Nyquist
            if( _DSP_FreqDomainMagArray[bin]>_DSP_MaxSpurF && bin>=_DSP_FundamentalBin*2 )
            {
                _DSP_MaxSpurF=_DSP_FreqDomainMagArray[bin];
                _DSP_MaxSpurBinF = bin;
            }
        }
*/
// Full Band - from 2nd harmonic to Nyquist
//_DSP_SFDRF = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / _DSP_MaxSpurF );

// THD
//_DSP_THD = 20.0*log10( BBComSqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop at 10th harm*/(10*_DSP_FundamentalBin<=_DSP_AudioNoiseBWHiBin)?(10*_DSP_FundamentalBin):_DSP_AudioNoiseBWHiBin,
//                                           /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/false, /*AWeight*/_Enable_AWeight_THD_ACSource_Spectrum, _DSP_BinFreq ) / _DSP_FreqDomainMagArray[_DSP_FundamentalBin] );  




FloatM DebugBBComDigMeasureDc( PinM digPin, FloatS digRate, UnsignedM digSamples, FloatS digVoltage, FloatS digOffset, IntS Num_Avg )
{
    APP_TRACE( "Enter BBComDigMeasureDc", "" )
    // Define a waveform to contain the digitized input signal

    /*  Already programmed 
    DSP.SetDUTImpedance(nh_port, Dig_Z0);
    DSP.Connect(nh_port, DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetTimeout(1000ms);
    DSP.ReadDigitizerTriggerSkew(nh_port, nh_port_skew_data);
    DSP.SetFilter(WaveformName, DSP_FILTER_BYPASS, 50e6);  //50e6 forces dig filter to bypass?
    DSP.SetOffsetMode(digPin, DSP_OFFSET_GROUND);
    */
    UnsignedM  DecimationRatio = 1; 
    //DSP.SetDecimationRatio(DigBbWaveformName, DecimationRatio); //  Needed for now...
    IntS Num_Avg_Utp = 1;
    //DSP.SetUTPAveraging(DigBbWaveformName, Num_Avg_Utp);
    //DSP.SetInvalidMeasureValue(digPin, 1.234567);

    DSP.DefineWaveform( DigBbWaveformName, digPin ); 
    DSP.SetSampleRate( DigBbWaveformName, digRate); 
    DSP.DisableDownconversionMode(digPin);  

    //FloatS digRange = 2 * MATH.Abs(digVoltage + digOffset);
    FloatS digRange = MATH.Abs(digVoltage ); // meet the minimum when max Vin is 0???.
    APP_TRACE( "Set digRange", digRange )
    DSP.SetRange( DigBbWaveformName, digRange);					 
    DSP.SetDecimationRatio(DigBbWaveformName, DecimationRatio); //  Needed for now...
    DSP.SetUTPAveraging(DigBbWaveformName, Num_Avg_Utp);
    DSP.SetInvalidMeasureValue(digPin, 1.234567);

    DSP.SetPoints( DigBbWaveformName, digSamples); 
    DSP.DisableLowSamplingMode(digPin); 
    DSP.SetCommonModeOffset(digPin, digOffset);              
                  

    // Select and prepare waveform
    DSP.Select( DigBbWaveformName, digPin);
    DSP.Prepare();
    TIME.Wait(5000ms);

    FloatM1D getRngM1D = DSP.GetRange( DigBbWaveformName, digPin );
    APP_TRACE( "Get digRange", getRngM1D )
    	
    // Start the digitizer and wait for capture to finish
    FloatS captureTimeS = ((float)digSamples[SITE_1]/(float)digRate) * 1.05 ;
	DSP.SetTimeout( captureTimeS);
    DSP.Start(digPin);
    //TIME.Wait( captureTimeS);
    BoolM1D dig_timeout = DSP.Wait(digPin);
    if( dig_timeout[SITE_1] == true)
    {
        cout << "**********************************" << endl;
        cout << "*** ERROR *** Digitizer Timeout!" << endl;
        cout << "**********************************" << endl;
    }
TIME.Wait(5000ms);
    // Read back data using sized SV array
    //UnsignedM skewData = 0;
    //DSP.ReadDigitizerTriggerSkew( digPin, skewData);
    FloatM simDataM = 0.0;
    int numSamps = digSamples[SITE_1];
    FloatM1D digRdgsM1D( numSamps);
    FloatM1D simDataM1D( numSamps);
    //DSP.ReadWaveform( DigBbWaveformName, digPin, digRdgsM1D, simDataM);
    DSP.ReadWaveform( DigBbWaveformName, digPin, digRdgsM1D, simDataM1D, DSP_DATA_TYPE_ALL);
    
    if( APPTrace)
    {
        for(int i=0; i<200; i+=10)
        {
            cout << "digRdgsM1D[SITE_1][<<" << i << "] = " << digRdgsM1D[SITE_1][i] << endl;
        }
        cout << "Max = " << MATH.Max(digRdgsM1D[SITE_1]) << endl;
        cout << "Min = " << MATH.Min(digRdgsM1D[SITE_1]) << endl;
        cout << "DSP Filter Type =" << DSP.GetFilter( DigBbWaveformName, digPin) << endl;
    }

    BoolM1D overRangeM1D  = DSP.ReadOverrangeFlag(digPin);
    if(overRangeM1D[SITE_1][0])
    {
        // determine Dig Range
        FloatM1D digRngM1D = DSP.GetRange( DigBbWaveformName, digPin );
        cout << "**********************************" << endl;
        cout << "*** ERROR *** Digitizer Overrange!" << endl;
        cout << "*** Range " << digRngM1D  << endl;
        cout << "*** Max = " << MATH.Max(digRdgsM1D[SITE_1]) << endl;
        cout << "*** Min = " << MATH.Min(digRdgsM1D[SITE_1]) << endl;
        cout << "*** DSP Filter Type =" << DSP.GetFilter( DigBbWaveformName, digPin) << endl;
        cout << "**********************************" << endl;
    }

    FloatM averageRdgM = MATH.Average( digRdgsM1D);
    APP_TRACE( "averageRdgM", averageRdgM )

    return( averageRdgM);

} // DebugBBComDigMeasureDC

