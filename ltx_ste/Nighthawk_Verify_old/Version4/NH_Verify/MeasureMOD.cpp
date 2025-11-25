#include    "NhSource.h"
#include    "ModDemod.h"

#define     AWG_MOD_WAVEFORM_SIZE           4096*8      // 16384    // 4096             
#define     AWG_MOD_SAMPLE_RATE             16.0MHz    // 102.4MHz // 160.0MHz       

StringS     msr_mod_comment         = "NightHawk_Simple_Source";

NhMsrMod NHMSRMOD;

NhMsrMod::NhMsrMod()
{
}

NhMsrMod::~NhMsrMod()
{
}

void NhMsrMod::NhRFMsrMOD_Zigbee  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, FloatM &meas_evm_result,  StringS  measure_mod_setup)
{
    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    IntS            DECIMATE_BY             = 4;  // Don't change this, as its not working yet
    UnsignedS       N                       = 2048 * DECIMATE_BY;
    UnsignedS       Base_N                  = 2048;
    FloatS          Sample_Rate             = 16MHz;
    FloatS          FFreq                   = Sample_Rate/Base_N;

    IntS            Sample_Size             = AWG_MOD_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = 16.0MHz;
    FloatS          RfDdcIf_Freq            = 0MHz;  // To turn off DDC set to IFFReq
    FloatS          RfIfFilFreq             = 65MHz;
    FloatS          DigFilFreq              = 100MHz;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;  // RF_AVERAGE_POWER
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;

    FloatM          nh_power_lvl_offset     = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           

    BoolS            using_ddc;
    UnsignedS        sample_pts;
    UnsignedS        sample_pts_real;
    if ( RfDdcIf_Freq == MATH.Abs(RfIfFreq ) ) 
    {
        sample_pts = N;
        sample_pts_real = sample_pts;
        using_ddc = false;
    }
    else 
    {
        sample_pts = 2*N;
        sample_pts_real = sample_pts/2;
        using_ddc = true;
    }


    RF.DefineSetup      (measure_mod_setup, nh_port, RF_MEASURE);
 // printf("MeasureNightHawk Test 1:\n ");
    RF.ResolveSetup     (measure_mod_setup);
 // printf("MeasureNightHawk Test 2:\n");
    RF.SelectSetup      (measure_mod_setup);
 // printf("MeasureNightHawk Test 3:\n");
    
    if (false)
    {
        RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, -RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);

//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
        //** Using DDC to DC
        if (using_ddc)
        {
            RF.SetDigitizer     (nh_port, Sample_Rate*DECIMATE_BY, DECIMATE_BY , sample_pts_real , DigFilFreq, RF_HIGH_PRECISION , Num_Avg , RF_AVERAGE_UTP , 1 , RfIfFreq , RF_IF_FREQUENCY , RfDdcIf_Freq);
        }
        else
        {
            RF.SetDigitizer     (nh_port, Sample_Rate*DECIMATE_BY,               sample_pts_real , DigFilFreq, RF_HIGH_PRECISION , Num_Avg , RF_AVERAGE_UTP , 1 , false );
        }
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 

    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
 // printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
    cal_factor_if = RF.GetMeasureIFGain( nh_port );
 // printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    NHMISCRF.DetailMeasure       ( false, nh_port );
            
    RF.Prepare(); 		
 // printf("MeasureNightHawk Test 5:\n");
    TIME.Wait           (nh_wait_time);
 // printf("MeasureNightHawk Test 6:\n");
    RF.StartMeasure     (nh_port);
 // printf("MeasureNightHawk Test 7:\n ");
    TIME.Wait           (1.0ms);
 // printf("MeasureNightHawk Test 8:\n ");
    RF.Wait             (nh_port);

    FloatM              MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n ");
 // printf("MeasureNightHawk Test 10:\n");

    FloatM1D             cap( sample_pts );

    if (false)
    {
        std::cout<<" IF="<<RF.GetMeasureIFFrequency( nh_port )<<std::endl;
        std::cout<<" LO="<<RF.GetMeasureLOFrequency( nh_port )<<std::endl;

        std::cout<<" ConverterRate="<<RF.GetDigitizerConverterRate( nh_port )<<std::endl;
        std::cout<<" DecimationRatio="<<RF.GetDigitizerDecimationRatio( nh_port )<<std::endl;
        std::cout<<" CarrierFreq="<<RF.GetDigitizerCarrier( nh_port )<<std::endl;
        std::cout<<" DigIF="<<RF.GetDigitizerIFFrequency( nh_port )<<std::endl;
        std::cout<<" NCO="<<RF.GetDigitizerLOFrequency( nh_port )<<std::endl;
        std::cout<<" DigPts="<<RF.GetMeasureSamples( nh_port )<<std::endl;
    }
    
    RF.ReadTimeDomain               (nh_port, RF_DATA_RAW , cap , UTL_VOID );
//  RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);

    if (false)
//    if (nh_port_over_range[SITE_1])
    {
        printf("******************************************:\n");
        printf("Digitizer Has Overanged:\n");
        printf("******************************************:\n");
    }

    time_domain         = cap;
    IntS TimeDomainSize = time_domain.GetSize();
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 // printf("MeasureNightHawk Test 11:\n");

    ZigbeeEvmData results;
    VSA.ZIGBEE.Evm      (cap, RfDdcIf_Freq, Sample_Rate, ZIGBEE_FREQ_CORR_OFF, results, false);
    meas_evm_result = results.evm;

    //IF_Freq_Array 
    FloatM      Pout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber((MATH.Abs(RfIfFreq )), Sample_Rate, Sample_Size); 
//    my_bins             = 1000; 
 // printf("Calculate BIN number:            %f\n", double(my_bins));
 // printf("MeasureNightHawk Test 12:\n");

    FloatM              temp_array;
    freq_domain         = MATH.PowerFFT(time_domain);
    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
    temp_array          = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = MATH.ComplexFFT(time_domain);
    freq_domain         = freq_domain_meas;
 // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
 // printf("MeasureNightHawk Test 13:\n");
   
}

void NhMsrMod::NhRFMsrMOD_WiFi  ( PinM nh_port, FloatS nh_frequency , IntS wifi_waveform, FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, FloatM &meas_evm_result,  StringS  measure_mod_setup)
{
    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    IntS            DECIMATE_BY             = 4;        // Don't change this, as its not working yet
    UnsignedS       N                       = 2048 * DECIMATE_BY;
    UnsignedS       Base_N                  = 2048;
    UnsignedS       Base_N_ReSample         = 2048;
    FloatS          Sample_Rate             = 16MHz;
    FloatS          ReSample_Rate           = 16MHz;
    FloatS          FFreq                   = Sample_Rate/Base_N;
    FloatS          WaveformBW              = 5MHz;

    IntS            Sample_Size             = AWG_MOD_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatM1D        cap                     (Sample_Size);
    FloatM1D        cplxcap                 (Sample_Size);
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = 16.0MHz;
    FloatS          RfDdcIf_Freq            = 0MHz;     // To turn off DDC set to IFFReq
    FloatS          RfIfFilFreq             = 65MHz;

    UnsignedS       Dig_N                   = Sample_Size;
    FloatS          DigSample_Rate          = 100MHz;
    FloatS          DigFilFreq              = 100MHz;
    FloatS          DigFFreq                = Sample_Size/Base_N;

    FloatM          Pout ;    
    IntS            my_bin_c, my_bin_l, my_bin_h;
    IntS            nonezero                = 0;

    UnsignedS       RAT                     = UnsignedS((unsigned)(FFreq/DigFFreq));
    FloatS          FN                      = DigSample_Rate/2.0;
    FloatS          FF2                     = FFreq/3.0;

    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;  // RF_AVERAGE_POWER
    UnsignedS       OFFSET                  = MATH.Abs(IntS((int)(RfIfFreq/FFreq + 0.5)) ) ;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           

    if      ( wifi_waveform == 1 ) //  802.11 AC
    {
        printf("***************Waveform WIFI 802.11 Setup  = %f\n");

        N               = 16384;
        Base_N          = 16384;
        Sample_Rate     = 160MHz;
        WaveformBW      = 80MHz;
        FFreq           = Sample_Rate/Base_N;
        DECIMATE_BY     = 1;
        Num_Avg         = 256;
        
        Dig_N           = 49152   ;              // 39936       ;       //    3*N 3*16384 = 49152
        DigFFreq        = FFreq/5.0;             // = FS/(N*5) = 1Mhz/512 = 1953.125hz
        DigSample_Rate  = DigFFreq*Dig_N ;       // = FS*3/5   = 160*3/5  = 96MHz
        RfDdcIf_Freq    =   120MHz;              // To turn off DDC set to IFFReq
        RfIfFreq        =  -120MHz;              // 52.1875MHz;           //  52.1875MHz+ 78.125kHz *200 ;
        RfIfFilFreq     =  200MHz;
        DigFilFreq      =  100MHz;
        OFFSET          = MATH.Abs(IntS((int)(RfIfFreq/FFreq + 0.5)) ) ;
        RAT             = UnsignedS((unsigned)(FFreq/DigFFreq));
    }
    else if ( wifi_waveform == 2 ) //  802.11 N
    {
        printf("***************Waveform WIFI 2  = %f\n");

        N               = 11264;
        Base_N          = 11264;
        Sample_Rate     = 80MHz;
        WaveformBW      = 40MHz;
        FFreq           = Sample_Rate/Base_N;
        DECIMATE_BY     = 1;
        Num_Avg         = 1;
        
        Dig_N           = N;                    // 39936       ;       //    3*N 3*16384 = 49152
        DigFFreq        = FFreq/DECIMATE_BY;    // = FS/(N*5) = 1Mhz/512 = 1953.125hz
        DigSample_Rate  = DigFFreq*Dig_N ;      // = FS*3/5   = 160*3/5  = 96MHz
        RfDdcIf_Freq    =   20MHz;              // To turn off DDC set to IFFReq
        RfIfFreq        =  -20MHz;              // 52.1875MHz;           //  52.1875MHz+ 78.125kHz *200 ;
        RfIfFilFreq     =  200MHz;
        DigFilFreq      =  200MHz;
        OFFSET          = MATH.Abs(IntS((int)(RfIfFreq/FFreq + 0.5)) ) ;
        RAT             = UnsignedS((unsigned)(FFreq/DigFFreq));
    }
    else if ( wifi_waveform == 3 ) //  802.11 A/G
    {
        printf("***************Waveform WIFI 3  = %f\n");

        N               = 8192/2;
        Base_N          = 8192/2;
        Sample_Rate     = 80MHz/2;
        WaveformBW      = 20MHz;
        FFreq           = Sample_Rate/Base_N;
        DECIMATE_BY     = 1;
        Num_Avg         = 1;
        
        Dig_N           = N;                    // 39936       ;       //    3*N 3*16384 = 49152
        DigFFreq        = FFreq/DECIMATE_BY;    // = FS/(N*5) = 1Mhz/512 = 1953.125hz
        DigSample_Rate  = DigFFreq*Dig_N ;      // = FS*3/5   = 160*3/5  = 96MHz
        RfDdcIf_Freq    =    0MHz;              // To turn off DDC set to IFFReq
        RfIfFreq        =  -20MHz;              // 52.1875MHz;           //  52.1875MHz+ 78.125kHz *200 ;
        RfIfFilFreq     =  200MHz;
        DigFilFreq      =  200MHz;
        OFFSET          = MATH.Abs(IntS((int)(RfIfFreq/FFreq + 0.5)) ) ;
        RAT             = UnsignedS((unsigned)(FFreq/DigFFreq));
    }
    else if ( wifi_waveform == 4 ) //  802.11 B
    {
        printf("***************Waveform WIFI 4  = %f\n");

        N               = 43728;
        Base_N          = 43728;
        Sample_Rate     = 88MHz;
        WaveformBW      = 22MHz;
        FFreq           = Sample_Rate/Base_N;
        DECIMATE_BY     = 1;
        Num_Avg         = 1;
        
        Dig_N           = N;                    // 39936       ;       //    3*N 3*16384 = 49152
        DigFFreq        = FFreq/1.0;            // = FS/(N*5) = 1Mhz/512 = 1953.125hz
        DigSample_Rate  = DigFFreq*Dig_N ;      // = FS*3/5   = 160*3/5  = 96MHz
        RfDdcIf_Freq    =   Sample_Rate/4;      // To turn off DDC set to IFFReq
        RfIfFreq        =  -Sample_Rate/4;      // 52.1875MHz;           //  52.1875MHz+ 78.125kHz *200 ;
        RfIfFilFreq     =  200MHz;
        DigFilFreq      =  200MHz;
        OFFSET          = MATH.Abs(IntS((int)(RfIfFreq/FFreq + 0.5)) ) ;
        RAT             = UnsignedS((unsigned)(FFreq/DigFFreq));
    }
    cap.Resize(Dig_N);
    ReSample_Rate       = Sample_Rate;
    Base_N_ReSample     = UnsignedS((unsigned)(ReSample_Rate/FFreq + 0.5));
    cplxcap.Resize(Base_N_ReSample*2);
       
    BoolS           using_ddc;
    UnsignedS       sample_pts;
    UnsignedS       sample_pts_real;
    if ( RfDdcIf_Freq == MATH.Abs(RfIfFreq ) ) 
    {
        sample_pts      = Dig_N;
        sample_pts_real = sample_pts;
        using_ddc       = false;
        if(ShowDetails_Measure)
        {
            printf("MeasureNightHawk Test Do not use DDC:\n");
            printf("RfIfFreq:       %f\n", double(RfIfFreq));
            printf("RfDdcIf_Freq:   %f\n", double(RfDdcIf_Freq));
            printf("ReSample_Rate:  %f\n", double(ReSample_Rate));
            printf("Dig_N:          %f\n", double(Dig_N));
            printf("DigSample_Rate: %f\n", double(DigSample_Rate));
            printf("OFFSET:         %f\n", double(OFFSET));
            printf("RAT:            %f\n", double(RAT));
            printf("WaveformBW:     %f\n", double(WaveformBW));
            printf("my_bin_c:       %f\n", double(my_bin_c));
            printf("my_bin_l:       %f\n", double(my_bin_l));
            printf("my_bin_h:       %f\n", double(my_bin_h));
        }
    }
    else 
    {
        sample_pts      = 2*Dig_N;
        sample_pts_real = sample_pts/2;
        using_ddc       = true;
        if(ShowDetails_Measure)
        {
            printf("MeasureNightHawk Test use DDC:\n");
            printf("RfIfFreq:       %f\n", double(RfIfFreq));
            printf("RfDdcIf_Freq:   %f\n", double(RfDdcIf_Freq));
            printf("ReSample_Rate:  %f\n", double(ReSample_Rate));
            printf("Points:         %f\n", double(sample_pts));
            printf("Point_Real:     %f\n", double(sample_pts_real));
            printf("DigSample_Rate: %f\n", double(DigSample_Rate));
            printf("OFFSET:         %f\n", double(OFFSET));
            printf("RAT:            %f\n", double(RAT));
            printf("WaveformBW:     %f\n", double(WaveformBW));
            printf("my_bin_c:       %f\n", double(my_bin_c));
            printf("my_bin_l:       %f\n", double(my_bin_l));
            printf("my_bin_h:       %f\n", double(my_bin_h));
        }
    }

    FloatS c_freq   = MATH.Abs(RfIfFreq);
    FloatS l_freq   = MATH.Abs(RfIfFreq)-(WaveformBW/2);
    FloatS h_freq   = MATH.Abs(RfIfFreq)+(WaveformBW/2);
    my_bin_c        = RF_MATH.ComputeBinNumber(c_freq, DigSample_Rate, sample_pts); 
    my_bin_l        = RF_MATH.ComputeBinNumber(l_freq, DigSample_Rate, sample_pts); 
    my_bin_h        = RF_MATH.ComputeBinNumber(h_freq, DigSample_Rate, sample_pts); 

//    printf("PowerBin_L: %f\n", double(my_bin_l));
//    printf("PowerBin_L: %f\n", double(my_bin_c));
//    printf("PowerBin_L: %f\n", double(my_bin_h));

//    printf("DigSample_Size_Capture: %f\n", double(cap.GetSize()));
//    printf("DigSample_Size_Capture: %f\n", double(cplxcap.GetSize()));

    RF.DefineSetup      (measure_mod_setup, nh_port, RF_MEASURE);
    RF.ResolveSetup     (measure_mod_setup);
    RF.SelectSetup      (measure_mod_setup);
    
    if (false)
    {
        RF.SetMeasure           (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
        if(ShowDetails_Measure)
        {
            printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
        }
    }
    else
    {
        RF.SetMeasureUser       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
        if(ShowDetails_Measure)
        {
            printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
        }
        //** Using DDC to DC
        if (using_ddc)
        {
            RF.SetDigitizer     (nh_port, DigSample_Rate*DECIMATE_BY, DECIMATE_BY , sample_pts_real , DigFilFreq, RF_HIGH_PRECISION , Num_Avg , RF_AVERAGE_UTP , 1 , MATH.Abs(RfIfFreq ) , RF_IF_FREQUENCY , RfDdcIf_Freq);
            if(ShowDetails_Measure)
            {
                printf("RF.SetDigitizer DDC SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(DigFilFreq), double(Num_Avg), double(Loops) );
            }
        }
        else
        {
            RF.SetDigitizer     (nh_port, DigSample_Rate*DECIMATE_BY,               sample_pts_real , DigFilFreq, RF_HIGH_PRECISION , Num_Avg , RF_AVERAGE_UTP , 1 , false );
            if(ShowDetails_Measure)
            {
                printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(DigFilFreq), double(Num_Avg), double(Loops) );
            }
        }
    } 

    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
    cal_factor_if = RF.GetMeasureIFGain( nh_port );

    NHMISCRF.DetailMeasure      (false, nh_port );
           
    RF.Prepare(); 		
    TIME.Wait                   (nh_wait_time);
    RF.StartMeasure             (nh_port);
    TIME.Wait                   (1.0ms);
    RF.Wait                     (nh_port);

    if (ShowDetails_Measure)
    {
        std::cout<<" IF="               <<RF.GetMeasureIFFrequency( nh_port )<<std::endl;
        std::cout<<" LO="               <<RF.GetMeasureLOFrequency( nh_port )<<std::endl;
        std::cout<<" ConverterRate="    <<RF.GetDigitizerConverterRate( nh_port )<<std::endl;
        std::cout<<" DecimationRatio="  <<RF.GetDigitizerDecimationRatio( nh_port )<<std::endl;
        std::cout<<" CarrierFreq="      <<RF.GetDigitizerCarrier( nh_port )<<std::endl;
        std::cout<<" DigIF="            <<RF.GetDigitizerIFFrequency( nh_port )<<std::endl;
        std::cout<<" NCO="              <<RF.GetDigitizerLOFrequency( nh_port )<<std::endl;
        std::cout<<" DigPts="           <<RF.GetMeasureSamples( nh_port )<<std::endl;
    }

    if (using_ddc)
    {
        RF.ReadTimeDomain               (nh_port, RF_DATA_RAW , cplxcap , UTL_VOID );
    }
    else
    {
        RF.ReadTimeDomain               (nh_port, RF_DATA_RAW , cap     , UTL_VOID );
    }
    
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
    
    time_domain                     = cap;
    IntS TimeDomainSize             = time_domain.GetSize();
    FloatM1D freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas                = RF_MATH.ConvertTOdBm(time_domain);

    if (false)  // (nh_port_over_range[SITE_1])
    {
        printf("******************************************:\n");
        printf("Digitizer Has Overanged:\n");
        printf("******************************************:\n");
    }

    if      ( wifi_waveform == 1 ) //  802.11 AC
    {
        printf("***************Waveform WIFI 802.11AC  = %f\n");
        FloatS1D                    tone_array_i(16384), tone_array_q(16384);
        FloatM1D                    cplxRef(16032);
        FloatM                      MySimMeasData;
        MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_i.bin", tone_array_i);
        MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_q.bin", tone_array_q);
        VSA.Math.InterleaveComplex  (tone_array_i.Slice(0, 16031), tone_array_q.Slice(0, 16031), cplxRef);
 
        VSA.DOT11.AC.ResequenceTimeDomainToComplex(cap, cplxcap, OFFSET, RAT);
        time_domain                 = cplxcap;
     
        FloatM1D spectrum(cplxcap.GetSize()/2);
        FloatM1D spectrumShift(cplxcap.GetSize()/2);
        spectrum = MATH.Log( MATH.ComplexPowerFFT(cplxcap)+1e-18)*10.0;
        VSA.Math.FftShift(spectrum, spectrumShift);
        freq_domain_meas            = spectrumShift;

        if (DEBUG_DATA)
        {
            VSAPlotter::PLOT.BasicLine  ("802.11ac", "Capture",             "cap",      cap);
            VSAPlotter::PLOT.BasicLine  ("802.11ac", "CaptureCplx",         "capcplx",  cplxcap);
            VSAPlotter::PLOT.BasicLine  ("802.11ac", "CaptureCplxSpectrum", "spectrum", spectrumShift);
        }
    
        OfdmEvmData results;
        VSA.DOT11.AC.Evm(cplxcap, cplxRef, DOT11AC_CHAN_HT_80MHZ, AMP_ON_PHASE_ON, 0.0, ReSample_Rate, LONG_TRAINING_ONLY, DOT11_FREE_RUN, results, DEBUG_DATA);
        meas_evm_result = results.evm;
      
    }
    else if ( wifi_waveform == 2 ) //  802.11 N
    {
        printf("***************Waveform WIFI 2  = %f\n");

        FloatS1D                    cplxRef(N*2);
        MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/N/MHZ40/dot11n_ht_mm_mcs7_40MBW_11264_x2_80Mhz_cplx_ref.bin",  cplxRef);
        FloatM1D                    cplxRefm = cplxRef;

        VSA.DOT11.AC.ResequenceTimeDomainToComplex(cap, cplxcap, OFFSET, RAT);
        time_domain                 = cap;

        FloatM1D spectrum           (time_domain.GetSize()/2);
        spectrum                    = MATH.Log( MATH.PowerFFT(cap)+1e-18)*10.0;
        freq_domain_meas            = spectrum;

        if (DEBUG_DATA)
        {
            VSAPlotter::PLOT.BasicLine ("802.11n", "Capture",               "cap",      cap);
            VSAPlotter::PLOT.BasicLine ("802.11n", "CaptureCplxSpectrum",   "spectrum", spectrum);
        }

        OfdmEvmData     results;
        StringS         evm_note = "802.11n_Data";
        VSA.DOT11.N.Evm (cplxcap, cplxRefm, DOT11N_CHAN_HT_40MHZ, AMP_ON_PHASE_ON, 20.0MHz, Sample_Rate,  LONG_TRAINING_AND_DATA, DOT11_FREE_RUN, results, DEBUG_DATA, evm_note);
     // VSA.DOT11.N.Evm (cplxcap, cplxRefm, DOT11N_CHAN_HT_GF_40MHZ, AMP_ON_PHASE_ON, 0.0, Sample_Rate/2.0,  LONG_TRAINING_AND_DATA, DOT11_FREE_RUN, results, DEBUG_DATA, evm_note);
        meas_evm_result = results.evm;
    }
    else if ( wifi_waveform == 3 ) //  802.11 A
    {
        printf("***************Waveform WIFI 3  = %f\n");
        FloatS1D                    tone_array_i(N*2), tone_array_q(N*2);
        FloatM1D                    cplxRef(N*2);
        FloatM                      MySimMeasData;
        MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/A_G/bb_i_54Mbps.bin", tone_array_i);
        MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"WAVES/802_11/A_G/bb_q_54Mbps.bin", tone_array_q);



        FloatS1D                    ideci(N), qdeci(N);
        ideci                       =  MATH.Decimate(tone_array_i, 2);
        qdeci                       =  MATH.Decimate(tone_array_q, 2);
        VSA.Math.InterleaveComplex  (ideci, qdeci, cplxRef);
        FloatM1D cplxRefm           = cplxRef.Slice(0, 6751);
   
        time_domain                 = cplxcap;
        FloatM1D                    spectrum(cplxcap.GetSize()/2);
        FloatM1D                    spectrumShift(cplxcap.GetSize()/2);
        spectrum                    = MATH.Log( MATH.ComplexPowerFFT(cplxcap)+1e-18)*10.0;
        VSA.Math.FftShift           (spectrum, spectrumShift);
        freq_domain_meas            = spectrumShift;

        OfdmEvmData     results;
        VSA.DOT11.A.Evm (cplxcap, cplxRefm, AMP_ON_PHASE_ON, 0.0, ReSample_Rate/2.0,  LONG_TRAINING_AND_DATA,DOT11_FREE_RUN, results, DEBUG_DATA);
        meas_evm_result = results.evm;
    }
    else if ( wifi_waveform == 4 ) //  802.11 B
    {
        printf("***************Waveform WIFI 4  = %f\n");

        time_domain                 = cap;
        FloatM1D spectrum           (time_domain.GetSize()/2);
        spectrum                    = MATH.Log( MATH.PowerFFT(cap)+1e-18)*10.0;
        freq_domain_meas            = spectrum;

        if (DEBUG_DATA)
        {
            VSAPlotter::PLOT.BasicLine ("802.11b", "Capture",               "cap",      cap);
            VSAPlotter::PLOT.BasicLine ("802.11b", "CaptureCplxSpectrum",   "spectrum", spectrum);
        }

        BqpskEvmData    results;
        FloatS1D        Filt(256, 0.0);
                        Filt[0] = 1.0;
        StringS         evm_note = "802.11b_Data";

        VSA.DOT11.B.Evm(cap, Filt, DOT11B_2MBPS, ReSample_Rate, BQPSK_DATA_REAL, BQPSK_FREQ_CORR_ON, results, DEBUG_DATA, "TX EVM");
        meas_evm_result = results.evm;

    }

    FloatM                      temp_array;
    FloatM                      temp_v_array = 0;

    if (using_ddc)
    {
        freq_domain             = MATH.ComplexPowerFFT(time_domain);
    }
    else
    {
        freq_domain             = MATH.PowerFFT(time_domain);
    }
          
    unsigned        i , i_count; 
    for ( i_count = 1 ; i_count <=  (my_bin_h-my_bin_l) ; i_count++ )
    {
        temp_v_array            = temp_v_array + freq_domain[(my_bin_l+i_count-1)];            
    }
        
    Pout                        = CONV.VoltsTodBm (MATH.Sqrt(temp_v_array/2.0)+0.000001nV, 50.0);
    temp_array                  = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); 
    CalcMeasPower               = temp_array ;
    MeasPower                   = CalcMeasPower ;
    freq_domain                 = freq_domain_meas;

   
}
