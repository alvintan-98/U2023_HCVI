#include    "NhSource.h"

StringS     msr_cw_comment         = "NightHawk_Simple_Source";

NhMsrCW NHMSRCW;

NhMsrCW::NhMsrCW()
{
}

NhMsrCW::~NhMsrCW()
{
} 

void NhMsrCW::NhRFMsrCW_ResBW  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("Measure_StartSyntax");
 
    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    IntS            Sample_Size             = AWG_CW_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = AWG_CW_SAMPLE_RATE;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             = 50.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;
    Sites           SavedSites              = ActiveSites;
    SiteIter        site_iter               = SavedSites.Begin();

    if ( nh_frequency <= 299MHz ) 
    {
       RfIfFreq                = +63.00MHz;
       RfIfFilFreq             = 200.0MHz;
       Dig_Filter_Frequency    = 200.0MHz;
    }

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

//    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
//ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
//    RF.ResolveSetup     (measure_cw_setup);
//ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");
    
    if (false)
    {
        RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));

        RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 

    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
////  printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
//  printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
    RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
    complete_cal_factor = rf_cal_factor + if_cal_factor;
            
    RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
    TIME.Wait           (nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
    nh_port_timeout = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");

    FloatM              MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n ");
//    RF.ReadPower        (nh_port, MeasPower, MySimMeasData);
 // printf("MeasureNightHawk Test 10:\n");
    RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");

    IntS TimeDomainSize = time_domain.GetSize();
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
// printf("MeasureNightHawk Test 11:\n");

    //IF_Freq_Array 
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//    my_bins             = 1000; 
 // printf("Calculate BIN number:            %f\n", double(my_bins));
 // printf("MeasureNightHawk Test 12:\n");

    FloatM              temp_array;
    freq_domain         = MATH.PowerFFT(time_domain);
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
//    temp_array          = freq_domain[my_bins];
//    Pout                = CONV.VoltsTodBm (MATH.Sqrt(temp_array/2.0)+0.000001nV, 50.0);
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        TriggerPout[*site_iter] = 2.*((freq_domain[*site_iter][my_bins])*(freq_domain[*site_iter][my_bins]));
        if (nh_port_timeout[*site_iter]) 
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
            printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][my_bins]));
            printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
            printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
            printf("******************************************:\n");
        }
        if (nh_port_over_range[*site_iter]) 
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
            printf("******************************************:\n");
         // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
        }
    }

    temp_array          = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
    temp_array          = (Pout + complete_cal_factor + nh_power_lvl_offset);           // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
 // printf("MeasureNightHawk Test 13:\n");

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax");
   
}

void NhMsrCW::NhRFMsrModeCW_ResBW  ( PinM nh_port, FloatS nh_frequency , NhSetupType nh_measure_mode , FloatS DSA_VAL1, FloatS DSA_VAL2 ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("Measure_StartSyntax");
 
    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    IntS            Sample_Size             = AWG_CW_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = AWG_CW_SAMPLE_RATE;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             = 50.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;
    Sites           SavedSites              = ActiveSites;
    SiteIter        site_iter               = SavedSites.Begin();

    if ( nh_frequency <= 299MHz ) 
    {
       RfIfFreq                = +63.00MHz;
       RfIfFilFreq             = 200.0MHz;
       Dig_Filter_Frequency    = 200.0MHz;
    }

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

//    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
//ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
//    RF.ResolveSetup     (measure_cw_setup);
//ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");
    
    if (false)
    {
     // RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );

        switch (nh_measure_mode)
        {
            case NH_SOURCE_GG:
     //         RF.SetMeasure    (nh_port, RF_SCALAR, RF_GAIN_GAIN, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
                break;
            case NH_SOURCE_TG:                    
     //         RF.SetMeasure    (nh_port, nh_frequency, RF_THRU_GAIN, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
                break;
            case NH_SOURCE_TT:                    
     //         RF.SetMeasure    (nh_port, nh_frequency, RF_THRU_THRU, DSA_VAL1, DSA_VAL2, DSA_VAL3 );
                break;
            default:
                break;
        }          
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
     // RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));

        switch (nh_measure_mode)
        {
            case NH_MEASURE_GG:
                RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_GAIN_GAIN, DSA_VAL1, DSA_VAL2 , UTL_VOID ,  RF_SYNC_MODE_SYNCHRONOUS );
                break;
            case NH_MEASURE_TG:                    
                RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_GAIN_THRU, DSA_VAL1, DSA_VAL2 , UTL_VOID ,  RF_SYNC_MODE_SYNCHRONOUS );
                break;
            case NH_MEASURE_TT:                    
                RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_THRU_THRU, DSA_VAL1, DSA_VAL2 , UTL_VOID ,  RF_SYNC_MODE_SYNCHRONOUS );
                break;
            default:
                break;
        }          
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");

        RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 

    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
////  printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
//  printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
    RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
    complete_cal_factor = rf_cal_factor + if_cal_factor;
            
    RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
    TIME.Wait           (nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
    nh_port_timeout = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");

    FloatM              MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n ");
//    RF.ReadPower        (nh_port, MeasPower, MySimMeasData);
 // printf("MeasureNightHawk Test 10:\n");
    RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");

    IntS TimeDomainSize = time_domain.GetSize();
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
// printf("MeasureNightHawk Test 11:\n");

    //IF_Freq_Array 
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//    my_bins             = 1000; 
 // printf("Calculate BIN number:            %f\n", double(my_bins));
 // printf("MeasureNightHawk Test 12:\n");

    FloatM              temp_array;
    freq_domain         = MATH.PowerFFT(time_domain);
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
//    temp_array          = freq_domain[my_bins];
//    Pout                = CONV.VoltsTodBm (MATH.Sqrt(temp_array/2.0)+0.000001nV, 50.0);
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        TriggerPout[*site_iter] = 2.*((freq_domain[*site_iter][my_bins])*(freq_domain[*site_iter][my_bins]));
        if (nh_port_timeout[*site_iter]) 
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
            printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][my_bins]));
            printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
            printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
            printf("******************************************:\n");
        }
        if (nh_port_over_range[*site_iter]) 
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
            printf("******************************************:\n");
         // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
        }
    }

    temp_array          = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
    temp_array          = (Pout + complete_cal_factor + nh_power_lvl_offset);           // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
 // printf("MeasureNightHawk Test 13:\n");

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax");
   
}

void NhMsrCW::NhRFMsrCWDdc_ResBW  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("MeasureDdc_StartSyntax");

    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    
    FloatS          Capture_Time            = 0;
    FloatS          Decimation_Ratio        = Cpl_Decimation_Ratio;
    FloatS          Sample_Rate             = Cpl_Sample_Rate; 
    FloatS          Sample_Rate_Eff         = Cpl_Sample_Rate/Cpl_Decimation_Ratio; // AWG_CW_SAMPLE_RATE;
    IntS            Sample_Size             = Cpl_Sample_Size;      // AWG_CW_WAVEFORM_SIZE;
    IntS            Sample_Size_complex     = Sample_Size*2;
    IntS            Num_Avg_Power           = 1;
    IntS            Num_Avg_Utp             = 1;
    FloatS          FF                      = Sample_Rate_Eff/(Sample_Size);
    FloatM1D        time_domain_sim         (Sample_Size_complex);
    FloatM1D        time_domain_complex     (Sample_Size_complex);
    FloatM1D        fred_domain_complex     (Sample_Size);  
    FloatS          MaxRfLevel              =   5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             =  50.0MHz;
    FloatS          RfDdcIf_Freq            =   0.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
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
 
    FloatM          Pout ;    
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    BoolM           using_ddc = false;
    UnsignedM       nh_port_skew_data;
    Sites           SavedSites  = ActiveSites;
    SiteIter        site_iter   = SavedSites.Begin();

    if ( nh_frequency <= 299MHz ) 
    {
       RfIfFreq                = +63.00MHz;
       RfIfFilFreq             = 200.0MHz;
       Dig_Filter_Frequency    = 200.0MHz;
    }

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
    RF.ResolveSetup     (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");
    
    RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");

    RF.SetDigitizer     (nh_port, Sample_Rate, Decimation_Ratio , Sample_Size , Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode , 1 , MATH.Abs(RfIfFreq ) , RF_IF_FREQUENCY , RfDdcIf_Freq);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
            
    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
////  printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
////  printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
    RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
    complete_cal_factor = rf_cal_factor + if_cal_factor;

    FloatM              MySimMeasData;
    power_accum = 0.0;
    noise_power = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
        Capture_Time = (Sample_Size/Sample_Rate_Eff) *Num_Avg_Utp;
        TIME.Wait(Capture_Time);
        TIME.Wait(nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
        nh_port_timeout = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");
        RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain_complex, time_domain_sim );
        time_domain_complex *= 1.0;
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
        RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
        RF.ReadDigitizerTriggerSkew     (nh_port, nh_port_skew_data );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigSkew");

        fred_domain_complex = MATH.ComplexPowerFFT(time_domain_complex)  + 1e-18;
ProfileTT::SnapProfileTTimeDetail("Measure_ComplexCalculation");

        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter]) 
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
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(fred_domain_complex[*site_iter][0]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }

        power_accum += fred_domain_complex[0];
        noise_power += (MATH.Sum(fred_domain_complex) - fred_domain_complex[0]); 

        //Debug
     // fred_domain_complex = MATH.Log(time_domain_complex)*10;
    }
    
    power_accum /= double(Num_Avg_Power);
    noise_power /= double(Num_Avg_Power); 
    snr         =  MATH.Log((power_accum/FF)/(noise_power/(FF*Sample_Size-1)))*10.0;

    printf("******************************************:\n");
    printf("Digitizer Power:  %f\n", double(power_accum[SITE_1]));
    printf("Digitizer Noise:  %f\n", double(noise_power[SITE_1]));
    printf("Digitizer SNR:    %f\n", double(snr[SITE_1]));
    printf("******************************************:\n");

    CalcMeasPower       = CONV.VoltsTodBm(MATH.Sqrt(power_accum/2.0), 50.0) + complete_cal_factor + nh_power_lvl_offset ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = fred_domain_complex;

//    IntS TimeDomainSize = time_domain_complex.GetSize();
//    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
//    freq_domain_meas    = MATH.ComplexFFT(time_domain_complex);
// ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
//// printf("MeasureNightHawk Test 11:\n");
//
//
//
//
//
//
//    //IF_Freq_Array 
//    FloatM      Pout ;    
//    FloatM      TriggerPout ;    
//    IntS        my_bins;
//    IntS        nonezero        = 0;
//    my_bins             = 0; // RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
//ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
////    my_bins             = 1000; 
// // printf("Calculate BIN number:            %f\n", double(my_bins));
// // printf("MeasureNightHawk Test 12:\n");
//
//    FloatM              temp_array;
//    freq_domain         = MATH.PowerFFT(time_domain);
//ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
//    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
////    temp_array          = freq_domain[my_bins];
////    Pout                = CONV.VoltsTodBm (MATH.Sqrt(temp_array/2.0)+0.000001nV, 50.0);
//ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");
//
//
//    temp_array          = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
//    temp_array          = (Pout + complete_cal_factor + nh_power_lvl_offset);           // just cann't use Pout_Array because it is unsize!!!!!!!!
//    CalcMeasPower       = temp_array ;
//    MeasPower           = CalcMeasPower ;
//    freq_domain         = freq_domain_meas;
// // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
// // printf("MeasureNightHawk Test 13:\n");

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax");
   
}

void NhMsrCW::NhRFMsrModeCWDdc_ResBW  ( PinM nh_port, FloatS nh_frequency , NhSetupType nh_measure_mode , FloatS DSA_VAL1, FloatS DSA_VAL2 ,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("MeasureDdc_StartSyntax");

    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    
    FloatS          Capture_Time            = 0;
    FloatS          Decimation_Ratio        = Cpl_Decimation_Ratio;
    FloatS          Sample_Rate             = Cpl_Sample_Rate; 
    FloatS          Sample_Rate_Eff         = Cpl_Sample_Rate/Cpl_Decimation_Ratio; // AWG_CW_SAMPLE_RATE;
    IntS            Sample_Size             = Cpl_Sample_Size;      // AWG_CW_WAVEFORM_SIZE;
    IntS            Sample_Size_complex     = Sample_Size*2;
    IntS            Num_Avg_Power           = 1;
    IntS            Num_Avg_Utp             = 1;
    FloatS          FF                      = Sample_Rate_Eff/(Sample_Size);
    FloatM1D        time_domain_sim         (Sample_Size_complex);
    FloatM1D        time_domain_complex     (Sample_Size_complex);
    FloatM1D        fred_domain_complex     (Sample_Size);  
    FloatS          MaxRfLevel              =   5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             =  50.0MHz;
    FloatS          RfDdcIf_Freq            =   0.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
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
 
    FloatM          Pout ;    
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    BoolM           using_ddc = false;
    UnsignedM       nh_port_skew_data;
    Sites           SavedSites  = ActiveSites;
    SiteIter        site_iter   = SavedSites.Begin();

    if ( nh_frequency <= 299MHz ) 
    {
       RfIfFreq                = +63.00MHz;
       RfIfFilFreq             = 200.0MHz;
       Dig_Filter_Frequency    = 200.0MHz;
    }

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
    RF.ResolveSetup     (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");
    
//    RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
    switch (nh_measure_mode)
    {
         case NH_MEASURE_GG:
            RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_GAIN_GAIN, DSA_VAL1, DSA_VAL2 ,  RF_SYNC_MODE_SYNCHRONOUS );
            break;
        case NH_MEASURE_TG:                    
            RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_GAIN_THRU, DSA_VAL1, DSA_VAL2 ,  RF_SYNC_MODE_SYNCHRONOUS );
            break;
        case NH_MEASURE_TT:                    
            RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_THRU_THRU, DSA_VAL1, DSA_VAL2 ,  RF_SYNC_MODE_SYNCHRONOUS );
            break;
        default:
            break;
    }          
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");

    RF.SetDigitizer     (nh_port, Sample_Rate, Decimation_Ratio , Sample_Size , Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode , 1 , MATH.Abs(RfIfFreq ) , RF_IF_FREQUENCY , RfDdcIf_Freq);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
            
    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
////  printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
////  printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
    RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
    complete_cal_factor = rf_cal_factor + if_cal_factor;

    FloatM              MySimMeasData;
    power_accum = 0.0;
    noise_power = 0.0;
    for(unsigned i = 0;i<Num_Avg_Power;i++)
    {
        RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
        Capture_Time = (Sample_Size/Sample_Rate_Eff) *Num_Avg_Utp;
        TIME.Wait(Capture_Time);
        TIME.Wait(nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
        nh_port_timeout = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");
        RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain_complex, time_domain_sim );
        time_domain_complex *= 1.0;
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
        RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
        RF.ReadDigitizerTriggerSkew     (nh_port, nh_port_skew_data );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigSkew");

        fred_domain_complex = MATH.ComplexPowerFFT(time_domain_complex)  + 1e-18;
ProfileTT::SnapProfileTTimeDetail("Measure_ComplexCalculation");

        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter]) 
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
                printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(fred_domain_complex[*site_iter][0]));
                printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(0));
                printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
                printf("******************************************:\n");
            }
            if (nh_port_over_range[*site_iter]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
                printf("******************************************:\n");
             // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
            }
        }

        power_accum += fred_domain_complex[0];
        noise_power += (MATH.Sum(fred_domain_complex) - fred_domain_complex[0]); 

        //Debug
     // fred_domain_complex = MATH.Log(time_domain_complex)*10;
    }
    
    power_accum /= double(Num_Avg_Power);
    noise_power /= double(Num_Avg_Power); 
    snr         =  MATH.Log((power_accum/FF)/(noise_power/(FF*Sample_Size-1)))*10.0;

    printf("******************************************:\n");
    printf("Digitizer Power:  %f\n", double(power_accum[SITE_1]));
    printf("Digitizer Noise:  %f\n", double(noise_power[SITE_1]));
    printf("Digitizer SNR:    %f\n", double(snr[SITE_1]));
    printf("******************************************:\n");

    CalcMeasPower       = CONV.VoltsTodBm(MATH.Sqrt(power_accum/2.0), 50.0) + complete_cal_factor + nh_power_lvl_offset ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = fred_domain_complex;

//    IntS TimeDomainSize = time_domain_complex.GetSize();
//    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
//    freq_domain_meas    = MATH.ComplexFFT(time_domain_complex);
// ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
//// printf("MeasureNightHawk Test 11:\n");
//
//
//
//
//
//
//    //IF_Freq_Array 
//    FloatM      Pout ;    
//    FloatM      TriggerPout ;    
//    IntS        my_bins;
//    IntS        nonezero        = 0;
//    my_bins             = 0; // RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
//ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
////    my_bins             = 1000; 
// // printf("Calculate BIN number:            %f\n", double(my_bins));
// // printf("MeasureNightHawk Test 12:\n");
//
//    FloatM              temp_array;
//    freq_domain         = MATH.PowerFFT(time_domain);
//ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
//    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
////    temp_array          = freq_domain[my_bins];
////    Pout                = CONV.VoltsTodBm (MATH.Sqrt(temp_array/2.0)+0.000001nV, 50.0);
//ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");
//
//
//    temp_array          = (Pout + cal_factor_if + cal_factor_rf + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
//    temp_array          = (Pout + complete_cal_factor + nh_power_lvl_offset);           // just cann't use Pout_Array because it is unsize!!!!!!!!
//    CalcMeasPower       = temp_array ;
//    MeasPower           = CalcMeasPower ;
//    freq_domain         = freq_domain_meas;
// // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
// // printf("MeasureNightHawk Test 13:\n");

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax");
   
}

void NhMsrCW::NhRFMsrCW_IfResBW  ( PinM nh_port, FloatS nh_frequency , FloatS nh_if_frequency, FloatS nh_if_bw, FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("Measure_StartSyntax");

    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if_diff;
    FloatM          cal_factor_if_path;
    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    
    IntS            Sample_Size             = AWG_CW_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = AWG_CW_SAMPLE_RATE;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFilFreq             = 50.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;
    Sites           SavedSites              = ActiveSites;
    SiteIter        site_iter               = SavedSites.Begin();

    if ( nh_if_frequency >= 50.0MHz ) 
    {
       RfIfFilFreq             = 250.0MHz;
       Dig_Filter_Frequency    = 250.0MHz;
    }

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
    RF.ResolveSetup     (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");
    
    if (false)
    {
        RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_if_frequency, RF_FILTER_LOW_PASS,   RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));

        RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 
            
    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");

//    cal_factor_rf       = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
//    cal_factor_if       = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
//    RF.ReadCalFactorsIF( nh_port , nh_if_frequency, cal_factor_if_path);
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfPathCalfactor");
// // cal_factor_if_diff = 10.0*MATH.Log(cal_factor_if_path - cal_factor_if + 1.0e-19);
//    cal_factor_if_diff = (cal_factor_if_path - cal_factor_if );

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
    RF.ReadCalFactorsIF( nh_port , nh_if_frequency, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
    complete_cal_factor = rf_cal_factor + if_cal_factor;

printf("******************************************:\n");
RF.ReadCalFactorsIF( nh_port , nh_if_frequency, if_cal_factor);
printf("RF.ReadCalFactorsIF( nh_port , nh_if_frequency, if_cal_factor);\n");
printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequency));
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factor[*site_iter]));
}
printf("******************************************:\n");

printf("******************************************:\n");
SavedSites  = ActiveSites;
site_iter   = SavedSites.Begin();
FloatS1D nh_if_frequencys;
nh_if_frequencys.Resize(3);
nh_if_frequencys[0] = nh_if_frequency*1;
nh_if_frequencys[1] = nh_if_frequency*2;
nh_if_frequencys[2] = nh_if_frequency*3;
FloatM1D if_cal_factors;
if_cal_factors.Resize(3);
//RF.ReadCalFactorsIF( nh_port , nh_if_frequencys, if_cal_factors);
printf("RF.ReadCalFactorsIF( nh_port , nh_if_frequencys, if_cal_factors);\n");
printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencys[0]));
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][0]));
}
site_iter   = SavedSites.Begin();
printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencys[1]));
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][1]));
}
site_iter   = SavedSites.Begin();
printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencys[2]));
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][2]));
}
printf("******************************************:\n");

printf("******************************************:\n");
SavedSites  = ActiveSites;
site_iter   = SavedSites.Begin();
FloatM1D nh_if_frequencysM1D;
nh_if_frequencysM1D.Resize(3);

for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    nh_if_frequencysM1D[*site_iter][0] = nh_if_frequency*1;
    nh_if_frequencysM1D[*site_iter][1] = nh_if_frequency*2;
    nh_if_frequencysM1D[*site_iter][2] = nh_if_frequency*3;
}
if_cal_factors = 0;
if_cal_factors.Resize(3);
//RF.ReadCalFactorsIF( nh_port , nh_if_frequencysM1D, if_cal_factors);
printf("RF.ReadCalFactorsIF( nh_port , nh_if_frequencys, nh_if_frequencysM1D);\n");
site_iter   = SavedSites.Begin();
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencysM1D[*site_iter][0]));
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][0]));
}
site_iter   = SavedSites.Begin();
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencysM1D[*site_iter][1]));
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][1]));
}
site_iter   = SavedSites.Begin();
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequencysM1D[*site_iter][2]));
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factors[*site_iter][2]));
}
printf("******************************************:\n");


printf("******************************************:\n");
SavedSites  = ActiveSites;
site_iter   = SavedSites.Begin();
//RF.ReadCalFactorsIF( nh_port , nh_if_frequency, nh_if_bw, if_cal_factor);
RF.ReadCalFactorsIF( nh_port , nh_if_frequency, 10MHz, if_cal_factor);
printf("RF.ReadCalFactorsIF( nh_port , nh_if_frequency, nh_if_bw, if_cal_factor);\n");
printf("RF.ReadCalFactorsIF IF Frequency:       %15.5f\n", double(nh_if_frequency));
for (; !site_iter.End(); ++site_iter) // Please Change to use one line
{
    printf("RF.ReadCalFactorsIF Site %d IF Calfactor:%15.5f\n", int(*site_iter), double(if_cal_factor[*site_iter]));
}
printf("******************************************:\n");


    TIME.Wait           (nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
    RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
    nh_port_timeout = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");

    FloatM              MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n ");
//    RF.ReadPower        (nh_port, MeasPower, MySimMeasData);
 // printf("MeasureNightHawk Test 10:\n");
    RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");

    IntS TimeDomainSize = time_domain.GetSize();
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
// printf("MeasureNightHawk Test 11:\n");

    //IF_Freq_Array 
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber(nh_if_frequency, Sample_Rate, Sample_Size); 
ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//    my_bins             = 1000; 
 // printf("Calculate BIN number:            %f\n", double(my_bins));
 // printf("MeasureNightHawk Test 12:\n");

    FloatM              temp_array;
    freq_domain         = MATH.PowerFFT(time_domain);
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
//    temp_array          = freq_domain[my_bins];
//    Pout                = CONV.VoltsTodBm (MATH.Sqrt(temp_array/2.0)+0.000001nV, 50.0);
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    SavedSites  = ActiveSites;
    site_iter   = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        if (true) 
        {
        // printf("******************************************:\n");
        // printf("RF.GetMeas  RFGAIN_Calfactor:      %f\n", double(cal_factor_rf[*site_iter]));
        // printf("RF.GetMeas  IFGAIN_Calfactor:      %f\n", double(cal_factor_if[*site_iter]));
        // printf("RF.GetMeas  IFPath_Calfactor:      %f\n", double(cal_factor_if_path[*site_iter]));
        // printf("RF.GetMeas  IFPath_Calfactor_Diff: %f\n", double(cal_factor_if_diff[*site_iter]));
        // printf("RF.GetMeas  IFFreq:                %f\n", double(nh_if_frequency));
           printf("******************************************:\n");
           printf("RF.GetMeas  RF_Calfactor:          %f\n", double(rf_cal_factor[*site_iter]));
           printf("RF.GetMeas  IF_Calfactor:          %f\n", double(if_cal_factor[*site_iter]));
           printf("RF.GetMeas  Complete_Calfactor:    %f\n", double(complete_cal_factor[*site_iter]));
           printf("******************************************:\n");
        }

        TriggerPout[*site_iter] = 2.*((freq_domain[*site_iter][my_bins])*(freq_domain[*site_iter][my_bins]));
        if (nh_port_timeout[*site_iter]) 
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has Timed Out:\n", int(*site_iter));
            printf("******************************************:\n");
         // time_domain[*site_iter] =0.3V + 0.0000001nV;
        }
        else
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has been Measured:\n", int(*site_iter));
            printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][my_bins]));
            printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
            printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
            printf("******************************************:\n");
        }
        if (nh_port_over_range[*site_iter]) 
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
            printf("******************************************:\n");
         // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
        }
    }

    if (false)
    {
        temp_array      = (Pout + cal_factor_if + cal_factor_rf + cal_factor_if_diff); // just cann't use Pout_Array because it is unsize!!!!!!!!
    }
    else
    {
        temp_array      = (Pout + complete_cal_factor ); // just cann't use Pout_Array because it is unsize!!!!!!!!
    }
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
 // printf("MeasureNightHawk Test 13:\n");

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax");
   
}

void NhMsrCW::NhRFMsrCW_ResBWTrig  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , IntS trigger_option, FloatS trigger_level, RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("Measure_StartSyntax");

    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    IntS            Sample_Size             = AWG_CW_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = AWG_CW_SAMPLE_RATE;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             = 20.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM           nh_port_timeout;

    if ( nh_frequency <= 299MHz ) 
    {
       RfIfFreq                = +61.00MHz;
       RfIfFilFreq             = 250.0MHz;
       Dig_Filter_Frequency    = 250.0MHz;
    }

    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
ProfileTT::SnapProfileTTimeDetail("Measure_DefineSetup");
    RF.ResolveSetup     (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_ResolveSetup");
    RF.SelectSetup      (measure_cw_setup);
ProfileTT::SnapProfileTTimeDetail("Measure_SelectSetup");

printf("MeasureNightHawk Test 1:\n");

    FloatM          nh_power_lvl_offset     = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
    RF.SetMeasureLevelOffset                ( nh_port, nh_power_lvl_offset );
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");
    
    if (false)
    {
        RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
ProfileTT::SnapProfileTTimeDetail("Measure_SetMeasureUser");
//        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));

        RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
ProfileTT::SnapProfileTTimeDetail("Measure_SetDigitizer");
//        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
////printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
////printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
//printf("RF.GetMeas       RFGain:         %f\n", double(rf_cal_factor[SITE_1]));
   RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
//printf("RF.GetMeas       RFGain:         %f\n", double(if_cal_factor[SITE_1]));
    complete_cal_factor = rf_cal_factor + if_cal_factor;
//printf("RF.GetMeas       RFGain:         %f\n", double(complete_cal_factor[SITE_1]));

    if      (trigger_option == 0)
    {
    
    }
    else if (trigger_option == 1)
    {
        RF.ConnectTrigger           ( nh_port, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING );
//        RF.SetEnvelopeTriggerLevel  ( nh_port, trigger_level, 1);      // ( nh_port, 0.001, 1);
    }
    else if (trigger_option == 2)
    {
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 3)
    {
printf("MeasureConnectDUTTriggerNightHawk Test 1:\n");
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_START         , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 4)
    {
        RF.ConnectTrigger           ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }
    else if (trigger_option == 5)
    {
        RF.ConnectDUTTrigger        ( nh_port, DSP_TRIGGER_AWG_START     , DSP_TRIGGER_RISING );
    }

ProfileTT::SnapProfileTTimeDetail("Measure_SetTrigger");

    RF.SetTimeout                ( RF_TimeOut);
ProfileTT::SnapProfileTTimeDetail("Measure_SetTimeOut");

    RF.SetInvalidMeasureValue    ( nh_port, -98.7654321 );
      
    RF.Prepare(); 		
ProfileTT::SnapProfileTTimeDetail("Measure_Prepare");
    TIME.Wait           (nh_wait_time);
ProfileTT::SnapProfileTTimeDetail("Measure_RfWait");
    RF.StartMeasure     (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");

    if (true)
    {
        nh_port_timeout     = RF.Wait             (nh_port);
        Sites           SavedSites  = ActiveSites;
        SiteIter        site_iter   = SavedSites.Begin();
        for (; !site_iter.End(); ++site_iter) // Please Change to use one line
        {
            if (nh_port_timeout[*site_iter]) 
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has Not Premeasured yet:\n", int(*site_iter));
                printf("******************************************:\n");
            }
            else
            {
                printf("******************************************:\n");
                printf("Digitizer Site %d Has PreMeasured:\n", int(*site_iter));
                printf("******************************************:\n");
            }
        }
    }

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax1");
   
}

void NhMsrCW::NhRFMsrCaptureCW_ResBWTrig  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup)
{
ProfileTT::SnapProfileTTime("ProgramTime");
ProfileTT::SnapProfileTTimeDetail("Measure_StartSyntax");

    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;
//  static StringS  measure_cw_setup        = msr_cw_comment; 

    FloatM          cal_factor_if;
    FloatM          cal_factor_rf;
    FloatM          rf_cal_factor;
    FloatM          if_cal_factor;
    FloatM          complete_cal_factor;
    IntS            Sample_Size             = AWG_CW_WAVEFORM_SIZE/1;
    FloatM1D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = AWG_CW_SAMPLE_RATE;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             = 50.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM           nh_port_over_range;
    BoolM           nh_port_timeout;
    BoolM           nh_port_over_range_sim;
    UnsignedM       nh_port_skew_data;

    nh_port_timeout     = RF.Wait             (nh_port);

    RF.SelectSetup  (measure_cw_setup);
printf("MeasureNightHawk Test 1:\n");

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
ProfileTT::SnapProfileTTimeDetail("Measure_GetCalfactor");

//    cal_factor_rf = RF.GetMeasureRFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetRfGain");
//printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
//    cal_factor_if = RF.GetMeasureIFGain( nh_port );
//ProfileTT::SnapProfileTTimeDetail("Measure_GetIfGain");
//printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));

    RF.ReadCalFactorsRF( nh_port , rf_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetRfCalfactorGain");
//printf("RF.GetMeas       RFGain:         %f\n", double(rf_cal_factor[SITE_1]));
   RF.ReadCalFactorsIF( nh_port , RfIfFreq, if_cal_factor);
ProfileTT::SnapProfileTTimeDetail("Measure_GetIfCalfactorGain");
//printf("RF.GetMeas       RFGain:         %f\n", double(if_cal_factor[SITE_1]));
    complete_cal_factor = rf_cal_factor + if_cal_factor;
//printf("RF.GetMeas       RFGain:         %f\n", double(complete_cal_factor[SITE_1]));

ProfileTT::SnapProfileTTimeDetail("Measure_StartMeasure");
    TIME.Wait           (1.0ms);
//    nh_port_timeout     = RF.Wait             (nh_port);
ProfileTT::SnapProfileTTimeDetail("Measure_WaitForRF");

    FloatM              MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n");
//    RF.ReadPower        (nh_port, MeasPower, MySimMeasData);
 // printf("MeasureNightHawk Test 10:\n");
 
printf("MeasureNightHawk Test 2:\n");
    RF.ReadTimeDomain               (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
ProfileTT::SnapProfileTTimeDetail("Measure_ReadTimeDomain");
    RF.ReadDigitizerOverrangeFlag   (nh_port, nh_port_over_range, nh_port_over_range_sim);
ProfileTT::SnapProfileTTimeDetail("Measure_ReadDigOverrange");
    RF.ReadDigitizerTriggerSkew     (nh_port, nh_port_skew_data );

    IntS TimeDomainSize = time_domain.GetSize();
    FloatM1D            freq_domain_meas(TimeDomainSize/2+1);
    freq_domain_meas    = RF_MATH.ConvertTOdBm(time_domain);
 ProfileTT::SnapProfileTTimeDetail("Measure_ConvertToDbm");
// printf("MeasureNightHawk Test 11:\n");

    //IF_Freq_Array 
    FloatM      Pout ;    
    FloatM      TriggerPout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
ProfileTT::SnapProfileTTimeDetail("Measure_ComputeBinNumber");
//    my_bins             = 1000; 
 // printf("Calculate BIN number:            %f\n", double(my_bins));
 // printf("MeasureNightHawk Test 12:\n");

    FloatM              temp_array;
    freq_domain         = MATH.PowerFFT(time_domain);
ProfileTT::SnapProfileTTimeDetail("Measure_PowerFft");
    Pout                = CONV.VoltsTodBm (MATH.Sqrt(freq_domain[(my_bins)]/2.0)+0.000001nV, 50.0);
//    printf("Data:            %f\n", double(freq_domain[SITE_1][(my_bins)]));
ProfileTT::SnapProfileTTimeDetail("Measure_VoltToDbm");

    Sites           SavedSites  = ActiveSites;
    SiteIter        site_iter   = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        TriggerPout[*site_iter] = 2.*((freq_domain[*site_iter][my_bins])*(freq_domain[*site_iter][my_bins]));
        if (nh_port_timeout[*site_iter]) 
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
            printf("Digitizer Site %d Value:            %f\n", int(*site_iter), double(freq_domain[*site_iter][my_bins]));
            printf("Digitizer Site %d Bin               %f\n", int(*site_iter), double(my_bins));
            printf("Digitizer Site %d Skew              %f\n", int(*site_iter), double(nh_port_skew_data[*site_iter]));
            printf("******************************************:\n");
        }
        if (nh_port_over_range[*site_iter]) 
        {
            printf("******************************************:\n");
            printf("Digitizer Site %d Has Overranged:\n", int(*site_iter));
            printf("******************************************:\n");
         // UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x508 );
        }
    }

    temp_array          = (Pout + complete_cal_factor + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;
    MeasPower           = CalcMeasPower ;
    freq_domain         = freq_domain_meas;
 // printf("Calculate RF Power Level:        %f\n", double(temp_array[SITE_1]));
 // printf("MeasureNightHawk Test 13:\n");

    RF.ConnectTrigger            ( nh_port, DSP_TRIGGER_START, DSP_TRIGGER_RISING );
    RF.DisconnectTrigger         ( nh_port, DSP_TRIGGER_START );

ProfileTT::SnapProfileTTime("Measure_Nighthawk_Syntax2");
   
}

void NhMsrCW::NhRFMsrCW_ResBW_M  ( PinML nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM1D &MeasPower, FloatM1D &CalcMeasPower, FloatM2D  &time_domain, FloatM2D  &freq_domain)
{
    UnsignedS       Loops                   = 1 ;
    BoolS           Low_Sampling            = false;
    static StringS  measure_cw_setup        = msr_cw_comment; 

    FloatM1D        cal_factor;
    IntS            Sample_Size             = 4096;
    FloatM2D        time_domain_sim         (Sample_Size);
    FloatS          Sample_Rate             = 102.4e6;
    FloatS          MaxRfLevel              = 5.0dBm;
    FloatS          RfIfFreq                = -41.00MHz;
    FloatS          RfIfFilFreq             = 50.0MHz;
    FloatS          Dig_Filter_Frequency    = Sample_Rate/2;
    RFPrecisionS    Precision_Type          = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode            = RF_AVERAGE_UTP;
 // RFAverageModeS  Average_Mode            = RF_AVERAGE_POWER;
    BoolM1D         nh_port_over_range;
    BoolM1D         nh_port_over_range_sim;

    FloatM          nh_power_lvl_offset = 0.0;
 // CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           

    RF.DefineSetup      (measure_cw_setup, nh_port, RF_MEASURE);
 // printf("MeasureNightHawk Test 1:\n ");
    RF.ResolveSetup     (measure_cw_setup);
 // printf("MeasureNightHawk Test 2:\n");
    RF.SelectSetup      (measure_cw_setup);
 // printf("MeasureNightHawk Test 3:\n");
    
    if (false)
    {
        RF.SetMeasure       (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false );
        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, RfIfFreq, RF_FILTER_LOW_PASS, RfIfFilFreq, RF_SYNC_MODE_SYNCHRONOUS );
        printf("RF.SetMeasureUser  MeasLvl:%f   Freq:%f   IfFreq:%f   FilFreq:%f\n", double(nh_power_lvl), double(nh_frequency), double(RfIfFreq), double(RfIfFilFreq));

        RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
        printf("RF.SetDigitizer  SamR:%f   N:%f   DigFilFreq:%f   NumAve:%f   Loops%f\n", double(Sample_Rate), double(Sample_Size), double(Dig_Filter_Frequency), double(Num_Avg), double(Loops) );
    } 

    cal_factor = RF.GetMeasureRFGain( nh_port );

    FloatM1D RfMeasFreq             = RF.GetMeasureFrequency        (nh_port);
    FloatM1D RfMeasIfFreq           = RF.GetMeasureIFFrequency      (nh_port);
    FloatM1D RfMeasLoFreq           = RF.GetMeasureLOFrequency      (nh_port);
    FloatM1D RfMeasLoOffset         = RF.GetMeasureLOOffset         (nh_port);
    FloatM1D RfMeasLevel            = RF.GetMeasureLevel            (nh_port);
    FloatM1D RfMeasBin              = RF.GetMeasureBin              (nh_port);
    FloatM1D RfMeasSamples          = RF.GetMeasureSamples          (nh_port);
    FloatM1D RfMeasResBW            = RF.GetMeasureResolutionBandwidth(nh_port);
    FloatM1D RfMeasAves             = RF.GetMeasureAverages         (nh_port);
    RFAverageModeM1D RfMeasAveMode  = RF.GetMeasureAverageMode (nh_port);
    FloatM1D RfMeasSampleRate       = RF.GetMeasureSampleRate       (nh_port);
    RFMeasureModeM1D RfMeasMode     = RF.GetMeasureMode          (nh_port);
    RFFilterTypeM1D  RfIfFilType    = RF.GetMeasureFilterType    (nh_port);
    FloatM1D RfMeasInvalidMeas      = RF.GetInvalidMeasureValue    (nh_port);

    FloatM1D RfDigCarrierFreq       = RF.GetDigitizerCarrier        (nh_port);
    FloatM1D RfDigLOFreq            = RF.GetDigitizerLOFrequency    (nh_port);
    FloatM1D RfDigIFFreq            = RF.GetDigitizerIFFrequency    (nh_port);
    FloatM1D RfDigConvRate          = RF.GetDigitizerConverterRate  (nh_port);
    FloatM1D RfDigFilterFreq        = RF.GetDigitizerFilterFrequency(nh_port);
    FloatM1D RfDigLoops             = RF.GetDigitizerLoops          (nh_port);
    FloatM1D RfDigDecRatio          = RF.GetDigitizerDecimationRatio(nh_port);
    RFPrecisionM1D RfDigPer         = RF.GetDigitizerPrecision      (nh_port);

    IntS number_pins                = nh_port.GetNumPins();

    if  (true)
    {
        for ( int pin_num = 0 ; pin_num <  number_pins; pin_num++)
        {
            printf("RF.GetMeas       Freq:           %f\n", double(RfMeasFreq[SITE_1][pin_num]));
            printf("RF.GetMeas       IfFreq:         %f\n", double(RfMeasIfFreq[SITE_1][pin_num]));
            printf("RF.GetMeas       LoFreq:         %f\n", double(RfMeasLoFreq[SITE_1][pin_num]));
            printf("RF.GetMeas       LoOffset:       %f\n", double(RfMeasLoOffset[SITE_1][pin_num]));
            printf("RF.GetMeas       Level:          %f\n", double(RfMeasLevel[SITE_1][pin_num]));
            printf("RF.GetMeas       Bin:            %f\n", double(RfMeasBin[SITE_1][pin_num]));
            printf("RF.GetMeas       Samples:        %f\n", double(RfMeasSamples[SITE_1][pin_num]));
            printf("RF.GetMeas       ResBW:          %f\n", double(RfMeasResBW[SITE_1][pin_num]));
            printf("RF.GetMeas       Averages:       %f\n", double(RfMeasAves[SITE_1][pin_num]));
            printf("RF.GetMeas       AverageMode:    %f\n", double(RfMeasAveMode[SITE_1][pin_num]));
            printf("RF.GetMeas       SampleRate:     %f\n", double(RfMeasSampleRate[SITE_1][pin_num]));
            printf("RF.GetMeas       MeasMode:       %f\n", double(RfMeasMode[SITE_1][pin_num]));
            printf("RF.GetMeas       FilType:        %f\n", double(RfIfFilType[SITE_1][pin_num]));
            printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor[SITE_1][pin_num]));
            printf("RF.GetMeas       invslidMeas:    %f\n", double(RfMeasInvalidMeas[SITE_1][pin_num]));

            printf("RF.GetDigitizer  CarrierFreq:   %f\n", double(RfDigCarrierFreq[SITE_1][pin_num]));
            printf("RF.GetDigitizer  LOFreq:        %f\n", double(RfDigLOFreq[SITE_1][pin_num]));
            printf("RF.GetDigitizer  IfFreq:        %f\n", double(RfDigIFFreq[SITE_1][pin_num]));
            printf("RF.GetDigitizer  ConverterRate: %f\n", double(RfDigConvRate[SITE_1][pin_num]));
            printf("RF.GetDigitizer  DigFilterFreq: %f\n", double(RfDigFilterFreq[SITE_1][pin_num]));
            printf("RF.GetDigitizer  Loops:         %f\n", double(RfDigLoops[SITE_1][pin_num]));
            printf("RF.GetMeasure    Samples:       %f\n", double(RfMeasSamples[SITE_1][pin_num]));  
            printf("RF.GetMeasure    Dec Ratio:     %f\n", double(RfDigDecRatio[SITE_1][pin_num]));  
            printf("RF.GetMeasure    Percision:     %f\n", double(RfDigPer[SITE_1][pin_num]));  
       }
    }
            
    RF.Prepare(); 		
 // printf("MeasureNightHawk Test 5:\n");
    TIME.Wait           (nh_wait_time);
 // printf("MeasureNightHawk Test 6:\n");
    RF.Wait             (nh_port);
 // printf("MeasureNightHawk Test 7:\n ");
    RF.StartMeasure     (nh_port);
 // printf("MeasureNightHawk Test 8:\n ");
    TIME.Wait           (0e-3);

    FloatM1D            MySimMeasData;
 // printf("MeasureNightHawk Test 9:\n ");
    RF.ReadPower        (nh_port, MeasPower, MySimMeasData);
    printf("MeasureNightHawk Test 10:\n");
    RF.ReadTimeDomain   (nh_port, RF_DATA_RAW, time_domain, time_domain_sim );
    RF.ReadDigitizerOverrangeFlag (nh_port, nh_port_over_range, nh_port_over_range_sim);

    IntS TimeDomainSize = time_domain.GetSize();
    FloatM2D            freq_domain_meas(TimeDomainSize/2+1);
 
    printf("MeasureNightHawk Test 11:\n");

    //IF_Freq_Array 
    FloatM1D    Pout ;    
    IntS        my_bins;
    IntS        nonezero        = 0;
    my_bins             = RF_MATH.ComputeBinNumber(RfIfFreq, Sample_Rate, Sample_Size); 
 // my_bins             = 1000; 
    printf("Calculate BIN number:%f\n", double(my_bins));
    printf("MeasureNightHawk Test 12:\n");
 
    FloatM1D            temp_array;
    FloatM1D            bin_value;

    for ( int pin_num = 0 ; pin_num <  number_pins; pin_num++)
    {
        freq_domain     = MATH.PowerFFT(time_domain[pin_num]);
    }
    freq_domain_meas    = MATH.Log(freq_domain*10.0+0.000001nV) * 10.0 ;        

    bin_value           = freq_domain[my_bins];
    bin_value           = MATH.Sqrt((bin_value)/2.0);
    Pout                = CONV.VoltsTodBm ((bin_value)+0.000001nV, 50.0);
    temp_array          = (Pout + cal_factor + nh_power_lvl_offset); // just cann't use Pout_Array because it is unsize!!!!!!!!
    CalcMeasPower       = temp_array ;

    for ( int pin_num = 0 ; pin_num <  number_pins; pin_num++)
    {
        printf("Calculate RF Power Level:%f\n", double(temp_array[SITE_1][pin_num]));
    }

    freq_domain       = freq_domain_meas;

 // printf("MeasureNightHawk Test 13:\n");
   
}

void NhMsrCW::NhRFMsrCW_UserResBW  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS LO_Offset, FloatS OccupiedBandwidth,  FloatS Sample_Rate, UnsignedS Sample_Size, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time )
{
    UnsignedS       Loops =1 ;
    BoolS           Low_Sampling= false;
    static StringS  measure_cw_setup =msr_cw_comment; 
    FloatS          nh_resbw_meas   = 1kHz;
    
    //FloatM1D time_domain            (Sample_Size);
    FloatS          Dig_Filter_Frequency   = Sample_Rate/2;
    RFPrecisionS    Precision_Type   = RF_HIGH_PRECISION;
    RFAverageModeS  Average_Mode     = RF_AVERAGE_UTP;

    FloatM          nh_power_lvl_offset = 0.0;
    CALFACTORNH.GetCalFactor_LB_MSR         (nh_port, nh_frequency, nh_power_lvl_offset);           
    
    RF.DefineSetup 	    (measure_cw_setup, nh_port, RF_MEASURE);
    RF.ResolveSetup	    (measure_cw_setup);
    RF.SelectSetup      (measure_cw_setup);
    
    if (true)
    {
        RF.SetMeasure       (nh_port, RF_REFLECTED, nh_power_lvl, nh_frequency, nh_resbw_meas, Num_Avg, RF_AVERAGE_POWER, RF_SYNC_MODE_ASYNCHRONOUS, false, false );
    }
    else
    {
        RF.SetMeasureUser   (nh_port, RF_SCALAR, nh_power_lvl, nh_frequency, LO_Offset, OccupiedBandwidth ,RF_Performance);
    }   
    
    RF.SetDigitizer     (nh_port, Sample_Rate, Sample_Size, Dig_Filter_Frequency, Precision_Type, Num_Avg, Average_Mode, Loops, Low_Sampling);
        
    RF.Prepare(); 		
    TIME.Wait           (nh_wait_time);
    RF.Wait             (nh_port);
    RF.StartMeasure     (nh_port);
    TIME.Wait           (0e-3);
    
}

double MeasureRxCalfactor(IntS  digChannel, double sig_power_in, unsigned UtpAverages, unsigned PowerAverages, double ifFreq)
{
    
    double FS = 102.4MHz;  
    unsigned deciRatio =   256;
    double FsEff = FS/deciRatio;
    //unsigned N = 4096*8/deciRatio;
    unsigned N = 4096*2/deciRatio;
    
    unsigned N_CPLX = N*2;
    FloatS FF = FsEff/(FloatS((double)N));
    FloatS1D fdCplx(N);
    FloatS1D capCplx(N_CPLX);
  
    FloatS IF_FREQ = fabs(ifFreq);  
    unsigned AVGS = 1;
    FloatS powerAccum;
    FloatS sig_power_msr;
    FloatS capTime;
    FloatS noisePower;
    FloatS snr;
     
    powerAccum = 0.0;
    noisePower = 0.0;
    for(unsigned i = 0;i<PowerAverages;i++)
    {

     // RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, 41MHz, DIG_FREQ_IF, 0.0);       
     // RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, IF_FREQ, DIG_FREQ_IF, 0.0);       
        capTime = (N/FsEff) *UtpAverages;
        TIME.Wait(capTime*4.0);
     // RFNH.DIG.ReadWaveform( digChannel, N_CPLX, capCplx);
        capCplx*=2.0; //DDC is used    
        fdCplx = MATH.ComplexPowerFFT(capCplx)+1e-18;
        powerAccum += fdCplx[0]; 
        noisePower+= (MATH.Sum(fdCplx) - fdCplx[0]); 
        
        //Debug
        fdCplx = MATH.Log(fdCplx)*10.0;
        
     }   
     powerAccum/=(double)PowerAverages;
     noisePower/=(double)PowerAverages;
     snr = MATH.Log((powerAccum/FF)/(noisePower/(FF*N-1)))*10.0;
     if(snr<60.0)
        TIME.Wait(1us);
     //printf("^^^^^^^^Capture SNR = %fdB\n", snr.GetScalarValue());
     sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(powerAccum/2.0), 50.0);
     return( sig_power_in - sig_power_msr);

}

double MeasurePower(IntS  digChannel, unsigned UtpAverages, unsigned PowerAverages, double ifFreq)
{
    
    double FS = 81.92MHz;  
    unsigned deciRatio = 256;
    double FsEff = FS/deciRatio;
    unsigned N = 4096*2/deciRatio;
    
    unsigned N_CPLX = N*2;
    FloatS FF = FS/(FloatS((double)N));
    FloatS1D fdCplx(N);
    FloatS1D capCplx(N_CPLX);
  
    FloatS IF_FREQ = fabs(ifFreq);  
    unsigned AVGS = 1;
    FloatS powerAccum;
    FloatS sig_power_msr;
    FloatS capTime;
     
    powerAccum = 0.0;
    for(unsigned i = 0;i<PowerAverages;i++)
    {

     // RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, 41MHz, DIG_FREQ_IF, 0.0);       
     // RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, IF_FREQ, DIG_FREQ_IF, 0.0);       
        capTime = (N/FsEff) *UtpAverages;
        TIME.Wait(capTime*4.0);
     // RFNH.DIG.ReadWaveform( digChannel, N_CPLX, capCplx);
        capCplx*=2.0; //DDC is used    
        fdCplx = MATH.ComplexPowerFFT(capCplx)+1e-18;
        powerAccum += fdCplx[0];            
     }   
     powerAccum/=(double)PowerAverages;
     sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(powerAccum/2.0), 50.0);
     return(   sig_power_msr);

}
