#include    "UnisonDiag.h"
#include    "ModDemod.h"
#include    "NhSource.h"
#define     use_PXA                 false
#define     spec_rbw                10Hz
#define     spec_span               10KHz
#define     test_power_off          -100.0
#define     test_frequency_off      78.0e6
#define     test_frequency_off_ljc  200.00e6
#define     test_frequency_off_awg    0.00e6

void PushBack(FloatS value, FloatS1D &array)
{
    array.Resize(array.GetSize()+1, SV_CONTENT_KEEP);
    array[array.GetSize()-1] = value;
}

TMResultM CalibrateSrcGenRF ( BoolS SrcSigGenerator, BoolS MeasPowerMeter, FloatS start_power , FloatS stop_power, UnsignedS numpointsp)
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    if (false)
    {
        RF.DriverCommand ("DATAVIEWER_ON");
    }
    else
    {
        RF.DriverCommand ("DATAVIEWER_OFF");
    }

    StringS         comment             = "NightHawk_Verify_Program";
    StringS         comment_err         = "NightHawk_Verify_Program";
    StringS         test_bin            = "Fail";
    BoolM           test_failed         = false;
    FloatM          Output_Pwr;
    FloatM          Output_PwrErr;

    UnsignedS       num_points_p        = numpointsp + 1;
    double          power_res;
    FloatS          result; 
    FloatS          error; 
    FloatS          error_v; 
    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS          power_range;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;

    NhPowerMeter    meter;
    CalDmm          dmm_meter;
    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    if (MeasPowerMeter)
    {
    }
    else
    {
        GpibSpecAn SpecAnalyzer;
        GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
    }  

    Sites   SaveSites = ActiveSites;
    PinM    SRC       = "NH_Loopback_Msr";
    
    RunTime.SetActiveSites(SITE_1);
    int returnval = system("xmessage -buttons OK Please Connect Signal Generator with 10db Pad directly to NRPZ-31 Power Meter. Press OK when ready\n");

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res    = ( stop_power - start_power ) / double(num_points_p-1);
    }

    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt" , freq_list, Ascii);
    IntS        number_freq = freq_list.GetSize();
    freq_list[44]     = 3.450GHz;
    freq_list[46]     = 3.555GHz;
    freq_list[50]     = 4.405GHz;
    freq_list[52]     = 4.956GHz;
    freq_list[55]     = 5.652GHz;
    freq_list[56]     = 5.850GHz;
    
 // number_freq = 1;
    IntS        start_num   = Ver_1_CalSigGen;
   
    printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
    for ( int freq_num = 0 ; freq_num < number_freq; freq_num++)
    {
        printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
        current_frequency    = freq_list[freq_num];
     // PushBack(current_frequency,     cal_freq_list);

        for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
        {
            current_power = start_power + ((pwr_num-1)*(power_res));
         // current_voltage = start_voltage + ((pwr_num-1)*(voltage_res));
         // current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);
            printf("Power Number: %u     Test Power = %f     Test Voltage = %f\n", (pwr_num), double(current_power), double(current_voltage));
 
            comment         = "URF_Driver_SignalGeneratorRf_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_err     = "URF_Driver_SignalGeneratorRfEr_"      +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dB";

            if (SrcSigGenerator)
            {
                if ( current_frequency < 1MHz)
                {
                    current_frequency    = 1MHz;
                }

                gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 1 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(FloatS(current_frequency/1Hz)));
                gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);

            }
            else
            {
                NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY  , 50ms, "SourceSetup");
            }
            TIME.Wait(2ms);
            
            if (MeasPowerMeter)
            {
                power_range = current_power + 3.0;
                
                FloatS avg_w (0.0);
                
                // CSV added in power averaging below -30.0dBm
                if ( power_range < -30.0dBm ) {
                
                  avg_w = 0.0;
                  IntS avgs;
                  for ( avgs=0; avgs<16; ++avgs ) {
                    result = meter.MeasurePowerDbm     ( current_frequency , power_range );
                    avg_w = avg_w + MATH.Pow( 10.0, result/10.0);
                  }
                  avg_w = avg_w / avgs;
                  result = 10.0 * MATH.Log( avg_w );
                
                }
                else
                  result      = meter.MeasurePowerDbm     ( current_frequency , power_range );
                error       = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));

            }
            else
            {
                power_range = current_power + 3.0;
                power_range = 10.0;
                result = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , power_range );
                error  = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));
            
            }

            PushBack(current_frequency,     cal_freq_list);
            PushBack(error,                 cal_factor1);

            FloatM          ll_mod =    current_power - (5.0);
            FloatM          hl_mod =    current_power + (5.0);
            FloatM          llerr_mod = -(5.0);
            FloatM          hlerr_mod =  (5.0);

            Output_Pwr      = result + 10.00;
            Output_PwrErr   = error - 10.00;
            TestResult |= DLOG.Value( UTL_VOID, Output_Pwr,      ll_mod,      hl_mod    , "dBm", comment      , UTL_VOID, TestFailed, start_num + (1*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+0);
            TestResult |= DLOG.Value( UTL_VOID, Output_PwrErr,   llerr_mod,   hlerr_mod , "dB",  comment_err  , UTL_VOID, TestFailed, start_num + (1*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+1);

            if (SrcSigGenerator)
            {
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                gpibGen_send_freq_string    ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
            }
            else
            {
                NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
            }
            TIME.Wait(100ms);
   
        }
    }

    StringS testername = SYS.GetTesterName();
    StringS CalFactorPath = SYS.GetProgramPath() + "CalibrationFactors/" + testername;
    StringS cmd = "mkdir -p " + CalFactorPath;
    if (SYS.Command(cmd) != 0) {
        printf("Error!  Cannot create directory %s\n", (const char *)CalFactorPath);
        return(TM_FAIL);
    }

    MD_MATH.WriteFloatArray ( CalFactorPath + "/FreqCal.NightHawkCTListRFRev1.CableCF_SN",            cal_freq_list, Ascii);
    MD_MATH.WriteFloatArray ( CalFactorPath + "/SrcCal.NightHawkCTListRFRev1.0dBm.CableCF_SN",        cal_factor1,   Ascii);
    return(TestResult);

}

TMResultM CalibrateSrcGenAWG ( BoolS SrcSigGenerator, BoolS MeasPowerMeter, FloatS start_voltage , FloatS stop_voltage, UnsignedS numpointsp)
{
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    if (false)
    { 
        RF.DriverCommand ("DATAVIEWER_ON");
    }
    else
    {
        RF.DriverCommand ("DATAVIEWER_OFF");
    }

    StringS         comment             = "NightHawk_Verify_Program";
    StringS         comment_err         = "NightHawk_Verify_Program";
    StringS         test_bin            = "Fail";
    BoolM           test_failed         = false;
    FloatM          Output_Pwr;
    FloatM          Output_PwrErr;

    UnsignedS       num_points_p        = numpointsp + 1;
    double          voltage_res;
    FloatS          result; 
    FloatS          error; 
    FloatS          error_v; 
    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS          power_range;
    FloatS1D        freq_list;
    FloatS1D        freq_list2;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_freq_list2;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;

    NhPowerMeter    meter;
    CalDmm          dmm_meter;
    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    if (MeasPowerMeter)
    {
    }
    else
    {
        GpibSpecAn SpecAnalyzer;
        GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
    }  

    Sites   SaveSites = ActiveSites;
    PinM    SRC       = "NH_Loopback_Msr";
    
    RunTime.SetActiveSites(SITE_1);
    int returnval = system("xmessage -buttons OK Please Connect Signal Generator with 10db Pad directly to NRPZ-31 Power Meter. Press OK when ready\n");

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        voltage_res = 0.;
    }
    else
    {
        voltage_res    = ( stop_voltage - start_voltage ) / double(num_points_p-1);
    }

    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListAWG.txt" , freq_list, Ascii);
    IntS        number_freq = freq_list.GetSize();
 // number_freq = 1;
 
    IntS        start_num   = Ver_2_CalSigGenAwg;
    
    printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
    for ( int freq_num = 0 ; freq_num < number_freq; freq_num++)
    {
        printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
        current_frequency    = freq_list[freq_num];
        PushBack(current_frequency,     cal_freq_list);

        for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
        {
         // current_power = start_power + ((pwr_num-1)*(power_res));
            current_voltage = start_voltage + ((pwr_num-1)*(voltage_res));
            current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);
            printf("Power Number: %u     Test Power = %f     Test Voltage = %f\n", (pwr_num), double(current_power), double(current_voltage));

            comment         = "URF_Driver_SignalGeneratorAwg_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
            comment_err     = "URF_Driver_SignalGeneratorAwgEr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
 
            if (SrcSigGenerator)
            {
                if ( current_frequency < 10MHz)
                {
                    current_frequency    = 10MHz;
                }

                gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 1 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(FloatS(current_frequency/1Hz)));
                gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
            }
            else
            {
                NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
            }
            TIME.Wait(10ms);
            
            if (MeasPowerMeter)
            {
                power_range = current_power + 3.0;
                result      = meter.MeasurePowerDbm     ( current_frequency , power_range );
                error       = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));

            }
            else
            {
                power_range = current_power + 3.0;
                power_range = 10.0;
                result = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , power_range );
                error  = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));
            
            }

            PushBack(error,             cal_factor1);

            FloatM          ll_mod =    current_voltage - (current_voltage*0.15);
            FloatM          hl_mod =    current_voltage + (current_voltage*0.15);
            FloatM          llerr_mod = -(current_voltage*0.15);
            FloatM          hlerr_mod =  (current_voltage*0.15);

            Output_Pwr      = (CONV.dBmToVolts(result+10.0, 50)*(MATH.Sqrt(2)));
            Output_PwrErr   = current_voltage - Output_Pwr;
            TestResult |= DLOG.Value( UTL_VOID, Output_Pwr,      ll_mod,      hl_mod    , "V", comment      , UTL_VOID, TestFailed, start_num + (1*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+0);
            TestResult |= DLOG.Value( UTL_VOID, Output_PwrErr,   llerr_mod,   hlerr_mod , "V", comment_err  , UTL_VOID, TestFailed, start_num + (1*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+1);

            if (SrcSigGenerator)
            {
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                gpibGen_send_freq_string    ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
            }
            else
            {
                NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
            }
            TIME.Wait(1ms);
   
        }
    }

    StringS testername = SYS.GetTesterName();
    StringS CalFactorPath = SYS.GetProgramPath() + "CalibrationFactors/" + testername;
    StringS cmd = "mkdir -p " + CalFactorPath;
    if (SYS.Command(cmd) != 0) {
        printf("Error!  Cannot create directory %s\n", (const char *)CalFactorPath);
        return(TM_FAIL);
    }

    MD_MATH.WriteFloatArray ( CalFactorPath + "/FreqCal.NightHawkCTListAwgRev1.CableCF_SN",            cal_freq_list, Ascii);
    MD_MATH.WriteFloatArray ( CalFactorPath + "/SrcCal.NightHawkCTListAwgRev1.0dBm.CableCF_SN",        cal_factor1,   Ascii);

    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListDIG.txt" , freq_list2, Ascii);
    number_freq = freq_list2.GetSize();
 // number_freq = 1;
    
    printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
    for ( int freq_num = 0 ; freq_num < number_freq; freq_num++)
    {
        printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list2[freq_num]));
        current_frequency    = freq_list2[freq_num];
        PushBack(current_frequency,     cal_freq_list2);

        for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
        {
         // current_power = start_power + ((pwr_num-1)*(power_res));
            current_voltage = start_voltage + ((pwr_num-1)*(voltage_res));
            current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);
            printf("Power Number: %u     Test Power = %f     Test Voltage = %f\n", (pwr_num), double(current_power), double(current_voltage));

            comment         = "URF_Driver_SignalGeneratorDig_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
            comment_err     = "URF_Driver_SignalGeneratorDigEr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
 
            if (SrcSigGenerator)
            {
                if ( current_frequency < 10MHz)
                {
                    current_frequency    = 10MHz;
                }
                gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 1 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(FloatS(current_frequency/1Hz)));
                gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
            }
            else
            {
                NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
            }
            TIME.Wait(10ms);
            
            if (MeasPowerMeter)
            {
                power_range = current_power + 3.0;
                result      = meter.MeasurePowerDbm     ( current_frequency , power_range );
                error       = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));

            }
            else
            {
                power_range = current_power + 3.0;
                power_range = 10.0;
                result = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , power_range );
                error  = current_power - result;
                printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(result), double(error));
            
            }

            PushBack(error,             cal_factor2);

            FloatM          ll_mod =    current_voltage - (current_voltage*0.15);
            FloatM          hl_mod =    current_voltage + (current_voltage*0.15);
            FloatM          llerr_mod = -(current_voltage*0.15);
            FloatM          hlerr_mod =  (current_voltage*0.15);

            Output_Pwr      = (CONV.dBmToVolts(result+10.0, 50)*(MATH.Sqrt(2)));
            Output_PwrErr   = current_voltage - Output_Pwr;
            TestResult |= DLOG.Value( UTL_VOID, Output_Pwr,      ll_mod,      hl_mod    , "V", comment      , UTL_VOID, TestFailed, start_num + (2*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+0);
            TestResult |= DLOG.Value( UTL_VOID, Output_PwrErr,   llerr_mod,   hlerr_mod , "V", comment_err  , UTL_VOID, TestFailed, start_num + (2*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+1);

            if (SrcSigGenerator)
            {
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                gpibGen_send_freq_string    ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
            }
            else
            {
                NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
            }
            TIME.Wait(1ms);
   
        }
    }

    MD_MATH.WriteFloatArray ( CalFactorPath + "/FreqCal.NightHawkCTListDigRev1.CableCF_SN",            cal_freq_list2, Ascii);
    MD_MATH.WriteFloatArray ( CalFactorPath + "/SrcCal.NightHawkCTListDigRev1.0dBm.CableCF_SN",        cal_factor2,    Ascii);

    return(TestResult);

}

TMResultM CalibrateSrcPort ( PinM SRC , MeasureMethodType_ext MeasurementType , BoolS ModulateSRC, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , BoolS SinglePort  )
{
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_cw_setup     =comment; 
    static StringS  source_mod_setup    =comment; 
    static StringS  source_off_setup    =comment; 
    static StringS  measure_rf_setup    =comment; 
    PinM            MSR = "NhLoopRF";

    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        if (ModulateSRC)
        {
            RF.DefineSetup  ( source_mod_setup,     SRC, RF_SOURCE_MOD  );
            RF.ResolveSetup ( source_mod_setup );
        }
        else
        {
            RF.DefineSetup  ( source_cw_setup,      SRC, RF_SOURCE_CW  );
            RF.ResolveSetup ( source_cw_setup );
        }
        RF.DefineSetup  ( measure_rf_setup,         MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_rf_setup );
        firstRun = false;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = 10000000;
    double          power_res;

    FloatS          current_frequency;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;

    NhPowerMeter    meter;
    GpibSpecAn      SpecAnalyzer;

    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    switch (MeasurementType)
    {
        case PowerMeter:

            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;

        default:
            break;
    }          

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res    = ( stop_power - start_power ) / double(num_points_p-1);
    }

    StringS testername = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt" ,    freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    freq_list[44]     = 3.450GHz;
    freq_list[46]     = 3.555GHz;
    freq_list[50]     = 4.405GHz;
    freq_list[52]     = 4.956GHz;
    freq_list[55]     = 5.652GHz;
    freq_list[56]     = 5.850GHz;

    if (false)
    {
        number_freq     = 1;
        freq_list[0]    = 2.435GHz;
        cal_factor1[0]  = cal_factor1[29];
    }

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_PwrV;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllVrms         (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM          power_meas;
    FloatM          calc_power_meas;
    FloatM1D        time_domain_meas(AWG_CW_WAVEFORM_SIZE);
    FloatM1D        freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl       (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl       (Cpl_Sample_Size);
    FloatS1D        MHz_waveformI;
    FloatS1D        MHz_waveformQ;
    UnsignedM       loop_count  = 0;
    int             ReturnSiteVal;
    
    if (SinglePort)
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        if(!SinglePort)
        {
            switch (MeasurementType)
            {
                case PowerMeter:
                    ReturnSiteVal = system("xmessage -buttons OK Please Connect NRPZ Sensor to Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                    break;
                case SpectrumAnalyzer_1:
                    ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                    break;
                case NightHawkRF:
                    ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                    break;
    
                default:
                    break;
            }          
        }

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(current_frequency));

            for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
            {
                current_power = start_power + ((pwr_num-1)*(power_res));
                
                if ( current_frequency <= 299MHz ) 
                {
                    current_power = current_power + FM_SrcPwrShift;
                }
                
                printf("Power Number: %u     Test Power = %f\n", (pwr_num), double(current_power));

                comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_v       = "URF_Driver_NhSrcCw_MeasPowerV_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                start_num       = Ver_3_VerRfSrcPorts;
                             
                if (ModulateSRC)
                {
                    NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, baseband_mod_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power , rf_wait_Time, true, source_mod_setup );                

                 }
                else
                {
                    NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_SNR  , rf_wait_Time, source_cw_setup );
                }

                TIME.Wait(5ms);

                FloatS  meas_range  = 10dBm;                
                meas_range          = current_power + 3.0dB;

                switch (MeasurementType)
                {
                    case PowerMeter:
                        Output_Pwr[*s1]     = meter.MeasurePowerDbm         ( current_frequency   , current_power + 3.0 );
                        if (( Output_Pwr[*s1]     <= (current_power - 5.0dB )) || ( Output_Pwr[*s1]     <= (current_power + 5.0dB )))
                        {
                            Output_Pwr[*s1]     = meter.MeasurePowerDbm     ( current_frequency   , current_power + 3.0 );
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn      ( current_frequency   , meas_range , 1  );
                        Output_Pwr[*s1]     = Output_Pwr[*s1] + cal_factor1[freq_num];
                        if (( Output_Pwr[*s1]     <= (current_power - 5.0dB )) || ( Output_Pwr[*s1]     <= (current_power + 5.0dB )))
                        {
                            Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range , 1 );
                            Output_Pwr[*s1]     = Output_Pwr[*s1] + cal_factor1[freq_num];
                        }
                        break;
                    case NightHawkRF:                    
                        NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_Time, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_rf_setup);
                        Output_Pwr[*s1]             = calc_power_meas[*s1];
                        break;

                    case NightHawkRF_DDC:                    
                        NHMSRCW.NhRFMsrCWDdc_ResBW  ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                        Output_Pwr[*s1]             = calc_power_meas[*s1];
                        break;
            
                    default:
                        break;
                }          
                Output_PwrV[*s1]                 = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);               
               
                if (true)
                {
                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                }

                Output_PwrErr[*s1]  = Output_Pwr[*s1] - current_power;                
                printf("PortCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_Pwr[*s1]), double(Output_PwrErr[*s1]));

                FreqDataAll[*s1][z_count]       = current_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;

                MeasDataAllVrms[*s1][z_count]   = Output_PwrV[*s1];

                FloatM          ll_mod          =    current_power - limit_value;
                FloatM          hl_mod          =    current_power + limit_value;
                FloatM          llerr_mod       = -limit_value;
                FloatM          hlerr_mod       =  limit_value;
 
                TestResult |= DLOG.Value( SRC, Output_Pwr,      ll_mod,      hl_mod    , "dBm", comment      , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+1);
                TestResult |= DLOG.Value( SRC, Output_PwrErr,   llerr_mod,   hlerr_mod , "dB",  comment_err  , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+2);
                TestResult |= DLOG.Value( SRC, Output_PwrV,     0.002,       5.00,       "V",   comment_v    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+3);

                z_count++;
            }
        }
        if (ModulateSRC)
        {
            NHSRCMOD.NhRfSrcModCw   (SRC, FloatS(test_frequency_off), baseband_mod_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, FloatS(test_power_off) , rf_wait_Time, true, source_mod_setup );                
        }
        else
        {
            NHSRCCW.NhRfSrcCW       (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_Time, source_cw_setup );
        }
        RF.Terminate(SRC);
    }

    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";
    DataFile+= "_"+SerialNumber+"_03_SourcePortCalibration_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
    DataFile+= StringS(testertemp)+"_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case NightHawkRF:
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    NHMISCRF.SaveMeasDataFile7  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , TempDataAll , MeasDataAllVrms , DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Error";
    PLOT.Basic( "NhSrcPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    switch (MeasurementType)
    {
        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
    
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    return(TestResult);

}

TMResultM CalibrateMsrMultiPort ( PinM MSR , BoolS SourceSigGen, BoolS MeasureDDC, FloatS start_power , FloatS stop_power, UnsignedS numpointsp, BoolS use_splitter )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    RF.Initialize();
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  measure_cw_setup     =comment; 
    static StringS  measure_off_setup    =comment; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( measure_cw_setup,     MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_cw_setup );
        RF.DefineSetup  ( measure_off_setup,    MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_off_setup );
        firstRun = false;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = 10000000;
    double          power_res;

    FloatS          current_frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin            = "Fail";
    BoolM           test_failed         = false;
    FloatM1D        DigTimeDomain       (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain       (AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl   (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl   (Cpl_Sample_Size);

    if (SourceSigGen)
    {
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
    }
    else
    {

    }  

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res    = ( stop_power - start_power ) / double(num_points_p-1);
    }

    StringS testername = SYS.GetTesterName();
    if (use_splitter)
    {
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt",                                                         freq_list,      Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListRev1.0dBm.SplitterCableCF_SN",         cal_factor1,    Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListRev1.n40dBm.SplitterCableCableCF_SN",  cal_factor2,    Ascii);
    }
    else
    {
        if (false)
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt",                                                     freq_list,      Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListRev1.0dBm.CableCF_SN",             cal_factor1,    Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListRev1.n40dBm.CableCF_SN",           cal_factor2,    Ascii);
            freq_list[44]     = 3.450GHz;
            freq_list[46]     = 3.555GHz;
            freq_list[50]     = 4.405GHz;
            freq_list[52]     = 4.956GHz;
            freq_list[55]     = 5.652GHz;
            freq_list[56]     = 5.850GHz;
        }
        else
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt",                                                     freq_list,      Ascii);
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/FreqCal.NightHawkCTListRFRev1.CableCF_SN" ,              freq_list,      Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListRFRev1.0dBm.CableCF_SN",           cal_factor1,    Ascii);
//StringS calfile_name = SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt";
//calfile_name.Print();
            freq_list[44]     = 3.450GHz;
            freq_list[46]     = 3.555GHz;
            freq_list[50]     = 4.405GHz;
            freq_list[52]     = 4.956GHz;
            freq_list[55]     = 5.652GHz;
            freq_list[56]     = 5.850GHz;
        }
    }
    IntS number_freq    = freq_list.GetSize();
    IntS number_cf      = cal_factor1.GetSize();
    printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
    printf("Total Number of Calibration Factors:     %d\n",  int(number_cf));
    if (false)
    {
        number_freq     = 1;
        freq_list[0]    = 2.5GHz;
    }

    if (false)
    {
        number_freq     = 1;
        freq_list[0]    = 2.435GHz;
        cal_factor1[0]  = cal_factor1[29];
    }

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_PwrV;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllVrms         (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1
    
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        z       = 0;
        z_count = z;
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        int ReturnSiteVal = system("xmessage -buttons OK Please Connect Signal Generator to RF Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
//z_count = 41*47;
//        for ( int freq_num = 47 ; freq_num <  48; freq_num++)
        {
            if( freq_num == 1597 )
            {
                freq_num = 1597;
                
            }    

            current_frequency    = freq_list[freq_num];
         // current_frequency    = freq_list[z_count];
            PushBack(current_frequency,     cal_freq_list);
//            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(current_frequency));

            for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
            {
                current_power = start_power + ((pwr_num-1)*(power_res));
                current_power_offset = cal_factor1[z_count];
//                IntS zc = z_count;
//                zc.Print();
                
                if ( current_frequency <= 2.99MHz ) 
                {
                    current_power = current_power - 10.0dB;
                }                
//                printf("Power Number: %u     Test Power = %f\n", (pwr_num), double(current_power));
//                printf("Power Number: %u     Test Power = %f\n", (z_count), double(current_power));
                comment         = "URF_Driver_NhMsrCw_MeasSigGen_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhMsrCw_MeasSigGenEr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_v       = "URF_Driver_NhMsrCw_MeasSigGenV_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                start_num       = Ver_4_VerRfMsrPorts;

                FloatS                      meas_range = current_power + 3.0dBm;      
                                         // meas_range = 5.0dBm;
                FloatM                      power_meas;
                FloatM                      calc_power_meas;
                FloatM1D                    time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                    freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                        number_measure_setups;

                if (z_count == 1595 )
                {
                TIME.Wait(1ms);
                }
// current_power = -40.0;
// current_power_offset.Print();
 
                if ( current_frequency <= 2.99MHz ) 
                {
                    Output_Pwr                      = current_power;
                }
                else
                {
                    if (SourceSigGen)
                    {
                        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 1 );
                        std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                        std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
//                        printf("SRC Spec Freq: %f     Level: %f    OffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset));

                        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side_B , 1 );
                        junk_string                 = std::string (CONV.FloatToString(FloatS(current_power)));
                        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side_B , junk_string.c_str()   , junk_string.size(), 0 );
                        junk_string2                = std::string (CONV.FloatToString(current_frequency/1Hz));
                        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side_B , junk_string2.c_str()  , junk_string2.size(), 0);
//                        printf("SRC B Spec Freq: %f     Level: %f    OffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset));

                    }
                    else
                    {
                    }                    
                    TIME.Wait(1ms);
                    ProfileTT::SnapProfileTTime("Test_StartCW Meas");
                    
                    if (MeasureDDC)
                    {
                        NHMSRCW.NhRFMsrCWDdc_ResBW  ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_cw_setup );                            
                        Output_Pwr[*s1]             = calc_power_meas[*s1] + current_power_offset;                    
                    }
                    else
                    {
                        NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_Time, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_setup);
                        Output_Pwr[*s1]             = calc_power_meas[*s1] + current_power_offset;
                        DigTimeDomain[*s1]          = time_domain_meas[*s1];
                        DigFreqDomain[*s1]          = freq_domain_meas[*s1] + current_power_offset;
                    }
//                    Output_PwrV[*s1]           = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);
                }
                
                FloatS                          temp1, temp2;
                Output_Pwr_Temp1[*s1]           = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5[*s1]           = temp1;
                Output_Pwr_Temp6[*s1]           = temp2;
                                          
                Output_PwrErr[*s1]              = Output_Pwr[*s1] - current_power;                

                FreqDataAll[*s1][z_count]       = current_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_Pwr[*s1] - current_power;
                FreqDataAll[*s1][z_count]       = current_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataAllVrms[*s1][z_count]   = Output_PwrV[*s1];

                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;
//                printf("PortCal Port: %2d   Measure Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure NightHawk = %7.3f[dBm] Measure Error = %7.3f[dB]\n", int(*s1), double(FreqDataAll[*s1][z_count]/1.0MHz), double(IdealDataAll[*s1][z_count]), double(MeasDataAll[*s1][z_count]), double(MeasDataErrorAll[*s1][z_count]));

                FloatM          ll_mod =    current_power - limit_value;
                FloatM          hl_mod =    current_power + limit_value;
                FloatM          llerr_mod = -limit_value;
                FloatM          hlerr_mod =  limit_value;
 
                TestResult |= DLOG.Value( MSR, Output_Pwr,      ll_mod,      hl_mod    , "dBm", comment      , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+1);
                TestResult |= DLOG.Value( MSR, Output_PwrErr,   llerr_mod,   hlerr_mod , "dB",  comment_err  , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+2);
//                TestResult |= DLOG.Value( MSR, Output_PwrV,     0.0,         5.00,       "V",   comment_v    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+3);
                z_count++;
            }
        }
        RF.Terminate(MSR);
        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
        std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
        std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
        printf("SRC Spec Freq: %f     Level: %f\n", double(test_frequency_off), double(test_power_off));

        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side_B , 0 );
        junk_string                 = std::string (CONV.FloatToString(FloatS(test_power_off)));
        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side_B , junk_string.c_str()   , junk_string.size(), 0 );
        junk_string2                = std::string (CONV.FloatToString(test_frequency_off/1Hz));
        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side_B , junk_string2.c_str()  , junk_string2.size(), 0);
        printf("SRC B Spec Freq: %f     Level: %f\n", double(test_frequency_off), double(test_power_off));
    }

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";
    DataFile+= "_"+SerialNumber+"_04_MeasureAllPortsCalibration_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
    DataFile+= StringS(testertemp)+"_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
    
    if (SourceSigGen)
    {
        DataFile+= "_SG";
    }
    else
    {
        DataFile+= "_NH";
    }
    NHMISCRF.SaveMeasDataFile7  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , TempDataAll , MeasDataAllVrms , DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhMsrPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_LEFT;

    PLOT.Basic( "NhMsrSrcSweep1",   "MeasurePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhMsrSrcSweep1",   "MeasurePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	    = "NhMsrPortLevel_Error";
    PLOT.Basic( "NhMsrSweepError1", "MeasurePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    my_config.xaxisconfig.Precision  = 7;
    my_config.yaxisconfig.Label      = "TimeDomain (V)";
    my_config.yaxisconfig.Units 		 = "";
    my_config.yaxisconfig.Precision  = 7;
    my_config.plotconfig.SubTitle    = "";
    my_config.plotconfig.Legend      = PLOT_LEGEND_TOP_RIGHT;

    if (MeasureDDC)
    {
        PLOT.Basic( "NhDigTimeCplWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  DigTimeDomain_cpl, my_config );
    }
    else
    {
        PLOT.Basic( "NhDigTimeWavform1",    "DigMeasTimeWaveform",      "DigTimeWaveform",  DigTimeDomain,     my_config );
    }

    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
    my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
    if (MeasureDDC)
    {
        PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,   my_config );
    }
    else
    {
        PLOT.Basic( "NhDigFreqSweepWavform",    "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain,        my_config );
    }    
    return(TestResult);

}

TMResultM CalibrateModulationPort ( PinM SRC, PinM MSR, NhModulationType_ext modulation_type, IntS mod_test_number, FloatS start_power , FloatS stop_power, UnsignedS numpointsp, FloatS NoiseImpairmentDb)
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    MSR.Print();

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         test_modulation     = "NightHawk_Verify_Program";
    StringS         comment             = "NightHawk_Verify_Program";
    StringS         comment_err         = "NightHawk_Verify_Program";
    StringS         comment_evm         = "NightHawk_Verify_Program";
    BoolS           firstRun            = true;
    FloatS1D        freq_list;
    FloatS          waveform_pkave;
    FloatS          waveform_iqskew;
    FloatS          waveform_samplerate;

    static StringS  source_cw_setup     =comment; 
    static StringS  measure_cw_setup    =comment; 
    static StringS  measure_off_setup   =comment; 
    
    static Dot11OfdmWaveformData        WaveData_WIFI_A;
    static Dot11OfdmWaveformData        WaveData_WIFI_AC80;
    static Dot11OfdmWaveformData        WaveData_WIFI_AC160;
    static Dot11OfdmWaveformData        WaveData_WIFI_B;
    static Dot11OfdmWaveformData        WaveData_WIFI_G;
    static Dot11OfdmWaveformData        WaveData_WIFI_N;

    if (true){
        SitesContext cxt(LOADED_SITES_TYPE);
        firstRun = true;        
        VSA.Library.SetExecutionMode    (MODE_PARALLEL);
        switch(modulation_type)  // {NhSrc_Zigbee, NhSrc_Wifi}
        {
            case(NH_ZIGBEE):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+ZIGBEE_FREQ_LIST,              freq_list,      Ascii);
                test_modulation                 ="Zigbee_Mod";
                VSA.WAVE.LoadWaveformFile       (ZIGBEE_WAVEFORM, WAVEFORM_PATH + "ZigBeeOqpsk.urf");
                waveform_pkave                  = 0.0;  //  WaveData_WIFI_A.bbPeakToAverage
                VSA.WAVE.PlotRfWaveform         (ZIGBEE_WAVEFORM);                     
                break;
           }
            case(NH_WCDMA):
            {
                test_modulation                 ="WCDMA_Mod";
                break;
            }
            case(NH_WIFI_A):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_A_FREQ_LIST,              freq_list,      Ascii);
                test_modulation                 ="802.11A_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_A_WAVEFORM, WAVEFORM_PATH + "WLAN_54MBPS_16SYMBOLS.urf");
                VSA.WAVE.PlotRfWaveform         (WLAN_A_WAVEFORM);            
                WaveData_WIFI_A                 = VSA.DOT11.A.GetWaveformData(WLAN_A_WAVEFORM);
                waveform_pkave                  = WaveData_WIFI_A.bbPeakToAverage;
                waveform_samplerate             = WaveData_WIFI_A.bbSampleRate;
                VSA.Math.NoiseImpairment        (NoiseImpairmentDb, WaveData_WIFI_A.iArray, WaveData_WIFI_A.qArray);
                break;
            }
            case(NH_WIFI_AC80):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_AC80_FREQ_LIST,           freq_list,      Ascii);
                test_modulation                 ="802.11AC80_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_AC80_WAVEFORM, WAVEFORM_PATH + "DOT11AC_80M_MCS9.urf");
                VSA.WAVE.PlotRfWaveform         (WLAN_AC80_WAVEFORM);            
                WaveData_WIFI_AC80              = VSA.DOT11.AC.GetWaveformData(WLAN_AC80_WAVEFORM);
                waveform_pkave                  = WaveData_WIFI_AC80.bbPeakToAverage;
                VSA.Math.NoiseImpairment        (NoiseImpairmentDb, WaveData_WIFI_AC80.iArray, WaveData_WIFI_AC80.qArray);
                break;
            }
            case(NH_WIFI_AC160):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_AC160_FREQ_LIST,          freq_list,      Ascii);
                test_modulation                 ="802.11AC160_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_AC160_WAVEFORM, WAVEFORM_PATH + "DOT11AC_160M_MCS8.urf");
                VSA.WAVE.PlotRfWaveform         (WLAN_AC160_WAVEFORM);            
                WaveData_WIFI_AC160             = VSA.DOT11.AC.GetWaveformData(WLAN_AC160_WAVEFORM);
                waveform_pkave                  = WaveData_WIFI_AC160.bbPeakToAverage;
                VSA.Math.NoiseImpairment        (NoiseImpairmentDb, WaveData_WIFI_AC160.iArray, WaveData_WIFI_AC160.qArray);
                break;
            }
            case(NH_WIFI_B):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_B_FREQ_LIST,              freq_list,      Ascii);
                test_modulation                 ="802.11B_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_B_WAVEFORM, WAVEFORM_PATH + "ZigBeeOqpsk.urf");
                waveform_pkave                  = WaveData_WIFI_AC80.bbPeakToAverage;
                VSA.WAVE.PlotRfWaveform         (WLAN_B_WAVEFORM);            
                break;
            }
            case(NH_WIFI_G):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_G_FREQ_LIST,              freq_list,      Ascii);
                test_modulation                 ="802.11G_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_G_WAVEFORM, WAVEFORM_PATH + "WLAN_54MBPS_16SYMBOLS.urf");
                VSA.WAVE.PlotRfWaveform         (WLAN_G_WAVEFORM);            
                WaveData_WIFI_G                 = VSA.DOT11.A.GetWaveformData(WLAN_G_WAVEFORM);
                waveform_pkave                  = WaveData_WIFI_G.bbPeakToAverage;
                VSA.Math.NoiseImpairment        (NoiseImpairmentDb, WaveData_WIFI_G.iArray, WaveData_WIFI_G.qArray);
                break;
            }
            case(NH_WIFI_N):
            {
                MD_MATH.GetFloatArray           ( SYS.GetProgramPath()+WLAN_N_FREQ_LIST,              freq_list,      Ascii);
                test_modulation                 ="802.11N_Mod";
                VSA.WAVE.LoadWaveformFile       (WLAN_N_WAVEFORM, WAVEFORM_PATH + "WLAN_54MBPS_16SYMBOLS.urf");
                VSA.WAVE.PlotRfWaveform         (WLAN_N_WAVEFORM);            
                WaveData_WIFI_N                 = VSA.DOT11.A.GetWaveformData(WLAN_N_WAVEFORM);
                waveform_pkave                  = WaveData_WIFI_N.bbPeakToAverage;
                VSA.Math.NoiseImpairment        (NoiseImpairmentDb, WaveData_WIFI_N.iArray, WaveData_WIFI_N.qArray);
                break;
            }
           default:
           {
                break;
            }
        }                                       
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = Ver_9_VerModulation;
    double          power_res;

    FloatS          current_frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin            = "Fail";
    BoolM           test_failed         = false;
    FloatM1D        DigTimeDomain       (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain       (AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl   (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl   (Cpl_Sample_Size);
    Sites           used_sites;
    
    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res    = ( stop_power - start_power ) / double(num_points_p-1);
    }

    StringS testername = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    cal_factor1[0]  = cal_factor1[29];

    IntS number_freq    = freq_list.GetSize();
    IntS number_cf      = cal_factor1.GetSize();
    printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
    printf("Total Number of Calibration Factors:     %d\n",  int(number_cf));
    printf("Modulation Number:                       %d\n",  int(mod_test_number));

    if (false)
    {
        number_freq     = 1;
        freq_list[0]    = 2.435GHz;
        cal_factor1[0]  = cal_factor1[29];
    }

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Meas_EVM;
    FloatM          Output_PwrV1;
    FloatM          Output_PwrV2;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM2D        MeasDataAllVrms         (1, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasEVMDataAll          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1

    Sites   SaveSites = ActiveSites;

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        int ReturnSiteVal = system("xmessage -buttons OK Please Connect NightHawk loppback connections.  NHRF1 to NHRF2 and NHRF3 to NHRF4. Press OK when ready\n");
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {

            current_frequency    = freq_list[freq_num];  // current_frequency    = freq_list[z_count];
            PushBack(current_frequency,     cal_freq_list);
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(current_frequency));

            for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
            {
                current_power = start_power + ((pwr_num-1)*(power_res));
                current_power_offset = cal_factor1[z_count];
                
                if ( current_frequency <= 2.99MHz ) 
                {
                    current_frequency   = 300MHz;
                    current_power       = current_power - 10.0dB;
                }                
                printf("Power Number: %u     Test Power = %f\n", (pwr_num), double(current_power));
                printf("Power Number: %u     Test Power = %f\n", (z_count), double(current_power));
                printf("Power Number: %u     Peak to Average Power = %f\n", (z_count), double(waveform_pkave));
                comment         = "URF_Driver_NhSrc_"+test_modulation+"_MsrNH_Power_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhSrc_"+test_modulation+"_MsrNH_PowerError_"  +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_evm     = "URF_Driver_NhSrc_"+test_modulation+"_MsrNH_Evm_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                start_num       = Ver_9_VerModulation;

                FloatS                      meas_range = current_power;      // Get Peak to Ave.
                FloatM                      power_meas;
                FloatM                      calc_power_meas;
                FloatM1D                    time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                    freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                        number_measure_setups;

                if ( current_frequency <= 2.99MHz ) 
                {
                    Output_Pwr                      = current_power;
                }
                else
                {

                ZigbeeEvmData   zigbee_results;
                OfdmEvmData     ofdm_results;
                
                RfPowerSpectrum spectrum;
                RfEnvelope      myEnvelope;
                FloatM          autoChannelPower;
                FloatM          channelPower;
                FloatM          avgEnvelopePower;
                firstRun        = true;
                switch(modulation_type) 
                {
                    case(NH_ZIGBEE):
                    {
                        printf("Source Zigbee start\n");
                        VSA.ZIGBEE.SourceWaveform   (SRC, ZIGBEE_WAVEFORM,  current_frequency, current_power, true);
                        printf("Source Zigbee end\n");
                        break;
                    }
                    case(NH_WCDMA):
                    {
                     // NHSRCMOD.NhRfSrcModWifi     (SRC, current_frequency, 0MHz,  SrcWaveNum,  AwgBbIWaveform, AwgBbQWaveform, current_power , rf_wait_test , SrcModLoopBack);    
                        break;
                    }
                    case(NH_WIFI_A):
                    {
                        printf("Source WLAN A start\n");
                        VSA.DOT11.A.SourceWaveform  (SRC,                  WLAN_A_WAVEFORM, current_frequency, current_power, true);
                     // VSA.DOT11.AC.SourceWaveform (SRC, WaveData_WIFI_A, WLAN_A_WAVEFORM, current_frequency, current_power, true);
                        printf("Source WLAN A end\n");
                        break;
                    }
                    case(NH_WIFI_AC80):
                    {
                        printf("Source WLAN AC80 start\n");
                        VSA.DOT11.AC.SourceWaveform (SRC, WaveData_WIFI_AC80, WLAN_AC80_WAVEFORM, current_frequency, current_power, true);
                        
                       printf("Source WLAN AC80 end\n");
                        break;
                    }
                    case(NH_WIFI_AC160):
                    {
                        printf("Source WLAN AC160 start\n");
                        VSA.DOT11.AC.SourceWaveform (SRC, WaveData_WIFI_AC160, WLAN_AC160_WAVEFORM, current_frequency, current_power, true);
                        printf("Source WLAN AC160 end\n");
                        break;
                    }
                    case(NH_WIFI_G):
                    {
                        printf("Source WLAN G start\n");
                        VSA.DOT11.A.SourceWaveform  (SRC, WLAN_G_WAVEFORM ,  current_frequency, current_power, true);
                        printf("Source WLAN A end\n");
                        break;
                    }
                    case(NH_LTE):
                    {
                        break;
                    }
                    default:
                    {
                         break;
                    }
                }                

                IntS number_setups;
             // NHMISCRF.NhRfCheckSetups ( SRC,  NH_SOURCE, number_setups );

             // int ReturnSiteVal = system("xmessage -buttons OK Please Connect Signal Generator to All NightHawk Ports. Press OK when ready\n");
                TIME.Wait(10ms);
                ProfileTT::SnapProfileTTime("Test_StartModulation Meas");

                switch(modulation_type)  // {NhSrc_Zigbee, NhSrc_Wifi}
                {
                    case(NH_ZIGBEE):
                    {
                        printf("Measure Zigbee start\n");
                        VSA.ZIGBEE.EvmMeasureSetup  (MSR, meas_range+waveform_pkave, current_frequency, VSA.WAVE.GetBasebandPeriod(ZIGBEE_WAVEFORM)*2);
                        TIME.Wait(2ms);
                        VSA.ZIGBEE.Measure();

                        myEnvelope              = VSA.ZIGBEE.GetMeasureEnvelope();
                        autoChannelPower        = VSA.ZIGBEE.GetChannelPower(current_frequency, true);
                        spectrum                = VSA.ZIGBEE.GetMeasurePowerSpectrum(10KHz);
                        channelPower            = spectrum.GetBandPower(current_frequency, 2.44MHz);
                        avgEnvelopePower        = myEnvelope.GetAveragePower();
                        VSA.ZIGBEE.GetEvm       (ZIGBEE_FREQ_CORR_ON, zigbee_results, true);
                        myEnvelope.Plot("testplot");

                        Meas_EVM                = zigbee_results.evm;
                        Output_Pwr              = channelPower;
                        
                        spectrum.Plot();
                        printf("Measure Zigbee end\n");
                        break;
                    }
                    case(NH_WIFI_A):
                    {
                        printf("Measure WLAN A start\n");                        
                        VSA.DOT11.A.EvmMeasureSetup     (MSR, meas_range+waveform_pkave, current_frequency, WaveData_WIFI_A);
                     // VSA.DOT11.A.EvmMeasureSetup     (MSR, meas_range, current_frequency, WaveData_WIFI_A);
                        TIME.Wait(2ms);
                        VSA.DOT11.A.Measure();

                        myEnvelope              = VSA.DOT11.A.GetMeasureEnvelope();
                        spectrum                = VSA.DOT11.A.GetMeasurePowerSpectrum(100kHz);
                        channelPower            = VSA.DOT11.A.GetChannelPower(current_frequency, true,  true, "802.11a20 Spectrum");
                        avgEnvelopePower        = myEnvelope.GetAveragePower();
                        VSA.DOT11.A.GetEvm      (WaveData_WIFI_A,AMP_ON_PHASE_ON,LONG_TRAINING_ONLY, ofdm_results, true);
                        myEnvelope.Plot("testplot");

                        Meas_EVM                = ofdm_results.evm;
                        Output_Pwr              = channelPower;
                        
                        spectrum.Plot();
                        printf("Measure WLAN A end\n");
                        break;
                    }
                    case(NH_WIFI_AC80):
                    {
                        printf("Measure WLAN AC80 start\n");                        
                        VSA.DOT11.AC.EvmMeasureSetup    (MSR, meas_range+waveform_pkave, current_frequency, WaveData_WIFI_AC80, DOT11AC_CHAN_HT_80MHZ);
                        TIME.Wait(2ms);
                        VSA.DOT11.AC.Measure();

                        myEnvelope              = VSA.DOT11.AC.GetMeasureEnvelope();
                     // channelPower            = VSA.DOT11.AC.GetChannelPower(current_frequency, DOT11AC_CHAN_HT_80MHZ, true, true, "802.11ac Spectrum");
                        channelPower            = VSA.DOT11.AC.GetChannelPower(current_frequency, true, true, "802.11ac Spectrum");
                        spectrum                = VSA.DOT11.AC.GetMeasurePowerSpectrum(100kHz);
                        avgEnvelopePower        = myEnvelope.GetAveragePower();
                        VSA.DOT11.AC.GetEvm     (WaveData_WIFI_AC80,AMP_ON_PHASE_ON, ofdm_results, true);
                        Meas_EVM                = ofdm_results.evm;
                        Output_Pwr              = channelPower;
                                               
                        myEnvelope.Plot("testplot");
                        spectrum.GetBandPower (current_frequency, 76MHz );
                        spectrum.Plot();
                        printf("Measure WLAN AC80 end\n");
                        break;
                    }
                    case(NH_WIFI_AC160):
                    {
                        printf("Measure WLAN AC160 start\n");                        
                        current_power_offset    = VSA.WAVE.GetBasebandPeakToAverage (WLAN_AC160_WAVEFORM)-10.0;
                        VSA.DOT11.AC.EvmMeasureSetup    (MSR, meas_range+waveform_pkave, current_frequency, WaveData_WIFI_AC160, DOT11AC_CHAN_HT_160MHZ);
                        TIME.Wait(2ms);
                        VSA.DOT11.AC.Measure();

                        myEnvelope              = VSA.DOT11.AC.GetMeasureEnvelope();
                        channelPower            = VSA.DOT11.AC.GetChannelPower(current_frequency, DOT11AC_CHAN_HT_160MHZ, false, "802.11ac Spectrum");
                        spectrum                = VSA.DOT11.AC.GetMeasurePowerSpectrum(100kHz);
                        avgEnvelopePower        = myEnvelope.GetAveragePower();
                        VSA.DOT11.AC.GetEvm     (WaveData_WIFI_AC160,AMP_ON_PHASE_ON, ofdm_results, true);
                        Meas_EVM                = ofdm_results.evm;
                        Output_Pwr              = channelPower;                        
                        
                        myEnvelope.Plot("testplot");
                        Output_Pwr =  spectrum.GetBandPower (current_frequency, 155MHz );
                        spectrum.Plot();
                        printf("Measure WLAN AC160 end\n");
                        break;
                    }
                    case(NH_WIFI_G):
                    {
                        printf("Measure WLAN G start\n");
                        VSA.DOT11.A.EvmMeasureSetup     (MSR, meas_range+waveform_pkave, current_frequency, WaveData_WIFI_G);
                        TIME.Wait(2ms);
                        VSA.DOT11.A.Measure();

                        myEnvelope              = VSA.DOT11.A.GetMeasureEnvelope();
                        spectrum                = VSA.DOT11.A.GetMeasurePowerSpectrum(20MHz);
                        channelPower            = VSA.DOT11.A.GetChannelPower(current_frequency, true,  true, "802.11g20 Spectrum");
                        avgEnvelopePower        = myEnvelope.GetAveragePower();
                        VSA.DOT11.A.GetEvm      (WaveData_WIFI_G,AMP_ON_PHASE_ON,LONG_TRAINING_ONLY, ofdm_results, true);
                        myEnvelope.Plot("testplot");

                        Meas_EVM                = ofdm_results.evm;
                        Output_Pwr              = channelPower;
                        
                        spectrum.Plot();
                        printf("Measure WLAN G end\n");
                        break;
                    }                    
                    case(NH_WCDMA):
                    {
    
                        break;
                    }
                    case(NH_WFI):
                    {
    
                        break;
                    }
                    case(NH_LTE):
                    {
                        break;
                    }
                    default:
                    {
                         break;
                    }
                }                

                if(firstRun)    
                {
                    firstRun = false;
                }

                }
                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                                          
                Output_PwrErr                   = Output_Pwr - current_power;                

                Sites   SaveSites = ActiveSites;
                for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
                {
                    FreqDataAll[*s1][z_count]       = current_frequency;
                    IdealDataAll[*s1][z_count]      = current_power;
                    MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                    MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                    MeasEVMDataAll[*s1][z_count]    = Meas_EVM[*s1];
                    TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                    TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                    TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                    TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                    TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                    TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;

                    Output_PwrV1[*s1]               = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);               
                 // Output_PwrV2[*s1]               = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);               
                    MeasDataAllVrms[*s1][0][z_count]= Output_PwrV1[*s1];
                    printf("PortCal Port: %2d   Measure Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure NightHawk = %7.3f[dBm] Measure Error = %7.3f[dB]\n", int(*s1), double(FreqDataAll[*s1][z_count]/1.0MHz), double(IdealDataAll[*s1][z_count]), double(MeasDataAll[*s1][z_count]), double(MeasDataErrorAll[*s1][z_count]));
                }
                FloatM          ll_mod              =    current_power - (5.0*limit_value);
                FloatM          hl_mod              =    current_power + (5.0*limit_value);
                FloatM          llerr_mod           = -(5.0*limit_value);
                FloatM          hlerr_mod           =  (5.0*limit_value);
                IntS            dlog_test_number;
 
                if (true)
                {
                    TestResult |= DLOG.Value( MSR, Meas_EVM,        0.0,         5.0,        "%",   comment_evm  , UTL_VOID, TestFailed, start_num + (mod_test_number*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+0);
                    TestResult |= DLOG.Value( MSR, Output_Pwr,      ll_mod,      hl_mod    , "dBm", comment      , UTL_VOID, TestFailed, start_num + (mod_test_number*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+1);
                    TestResult |= DLOG.Value( MSR, Output_PwrErr,   llerr_mod,   hlerr_mod , "dB",  comment_err  , UTL_VOID, TestFailed, start_num + (mod_test_number*1000000) + (i_mul*freq_num)+(j_mul*pwr_num)+2);
                }
                else
                {
                    dlog_test_number    = (start_num + ((mod_test_number)*1000000) + ((i_mul)*freq_num)+(j_mul*pwr_num)+0);
                    TestResult |= DLOG.Value( MSR, Meas_EVM,        0.0,         5.0,        "%",   comment_evm  , UTL_VOID, TestFailed, dlog_test_number);
                }
                z_count++;
            }
        }
        RF.Terminate(MSR);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";

    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + mod_test_number);

    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";
    DataFile+= "_"+SerialNumber+"_10_ModulationAllPortsCalibration_Mod_"+CONV.IntToString(int(mod_test_number))+"_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
    DataFile+= StringS(testertemp)+"_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
    
    if (false)
    {
        DataFile+= "_SG";
    }
    else
    {
        DataFile+= "_NH";
    }
    NHMISCRF.SaveMeasDataFile8  ( NhBoxDetails , test_modulation, FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , MeasEVMDataAll , TempDataAll , MeasDataAllVrms , DataFile );
    printf(DataFile+"\n");

    VSAPlotter::PlotConfiguration my_config         = VSAPlotter::PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhMsrPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_LEFT;

    VSAPlotter::PLOT.Basic( "NhMsrSrcSweep1",   "MeasurePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    VSAPlotter::PLOT.Basic( "NhMsrSrcSweep1",   "MeasurePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    VSAPlotter::PLOT.Basic( "NhMsrSrcSweep1",   "MeasurePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	    = "NhMsrPortLevel_Error";
    VSAPlotter::PLOT.Basic( "NhMsrSweepError1", "MeasurePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );
    
    my_config.plotconfig.Title 	    = "NhMsrPortEvm";
    VSAPlotter::PLOT.Basic( "NhMsrSweepEvm",    "MeasureEvm",                "LinSpecAn",    MeasEVMDataAll,    my_config );

    my_config.xaxisconfig.Precision  = 7;
    my_config.yaxisconfig.Label      = "TimeDomain (V)";
    my_config.yaxisconfig.Units 		 = "";
    my_config.yaxisconfig.Precision  = 7;
    my_config.plotconfig.SubTitle    = "";
    my_config.plotconfig.Legend      = PLOT_LEGEND_TOP_RIGHT;

    VSAPlotter::PLOT.Basic( "NhDigTimeWavform1",    "DigMeasTimeWaveform",      "DigTimeWaveform",  DigTimeDomain,     my_config );
 
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
    my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
    VSAPlotter::PLOT.Basic( "NhDigFreqSweepWavform",    "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain,        my_config );

    return(TestResult);
}

TMResultM  CalibrateLjcPort ( PinM LJC , BoolS MeasPowerMeter, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , BoolS SinglePort  )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_off     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_ljc_setup        = "NhSourceLjc"; 
    static StringS  source_ljc_off_setup    = "NhSourceLjcOff"; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_ljc_setup,     LJC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_ljc_setup );
        RF.DefineSetup  ( source_ljc_off_setup, LJC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_ljc_off_setup );
        firstRun = true;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = 10000000;
    double          power_res;

    FloatS          current_frequency;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "LJC_Verify_Pass";
    BoolM           test_failed     = false;

    NhPowerMeter    meter;
    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    if (MeasPowerMeter)
    {
    }
    else
    {
        GpibSpecAn SpecAnalyzer;
        GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
    }  

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res    = ( stop_power - start_power ) / double(num_points_p-1);
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListLJC.txt",  freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
 // number_freq = 1;

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_PwrV;
    FloatM          Output_PwrOff;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataVAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1
    start_num       = Ver_5_VerLjcPort;

    RF.Initialize();

    if (SinglePort)
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;

    if (MeasPowerMeter)
    {
        Output_PwrOff  = meter.MeasurePowerDbm  ( 200.0MHz   , 10.0dBm );
        comment_off    = "URF_Driver_NhLjcCw_MeasLJC_Off_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
        TestResult |= DLOG.Value( LJC, Output_PwrOff,      -100.0dBm, -40.0dBm, "dBm", comment_off      , UTL_VOID, TestFailed, start_num + start_num + (i_mul*1)+(j_mul*1)+0);
    }
 
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        int ReturnSiteVal = system("xmessage -buttons OK Please Connect NRPZ Sensor to Port NH_LJC. Press OK when ready\n");
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

     // int returnval = system("xmessage -buttons OK Please connect NRPZ Sensor to Port N. Press OK when ready\n");

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int pwr_num = 1 ; pwr_num <=  num_points_p ; pwr_num++ )
            {
                current_power = start_power + ((pwr_num-1)*(power_res));
                printf("Power Number: %u     Test Power = %f\n", (pwr_num), double(current_power));

                comment         = "URF_Driver_NhLjcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhLjcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_v       = "URF_Driver_NhLjcCw_V_Power_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                             
                NHLJC.NhRfSrcLjc        (LJC, current_frequency, current_power,   rf_wait_Time, source_ljc_setup);
                TIME.Wait(5ms);
                
                FloatS  meas_range = 10dBm;                
                if (MeasPowerMeter)
                {
                    Output_Pwr[*s1]     = meter.MeasurePowerDbm         ( current_frequency   , current_power + 3.0 );

                }
                else
                {
                    Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn      ( current_frequency   , meas_range );
                    Output_Pwr[*s1]     = Output_Pwr[*s1] + cal_factor1[freq_num];
                }
                if ( Output_Pwr[*s1]     <= (current_power - 5.0dB ))
                {
                    if (MeasPowerMeter)
                    {
                        Output_Pwr[*s1]     = meter.MeasurePowerDbm     ( current_frequency   , current_power + 3.0 );
                    }
                    else
                    {
                        Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range );
                        Output_Pwr[*s1]     = Output_Pwr[*s1] + cal_factor1[freq_num];
                    }
                }
                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;

                Output_PwrV[*s1]                 = RFDIAG.GetNighthawkSynthAdc  ( RF_BRICK_1, DET_RFL, 10 );               
              
                Output_PwrErr[*s1]  = Output_Pwr[*s1] - current_power;                
                printf("PortCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_Pwr[*s1]), double(Output_PwrErr[*s1]));

                FreqDataAll[*s1][z_count]       = current_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataVAll[*s1][z_count]      = Output_PwrV[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;

                FloatM          ll_mod =    current_power - limit_value;
                FloatM          hl_mod =    current_power + limit_value;
                FloatM          llerr_mod = -limit_value;
                FloatM          hlerr_mod =  limit_value;

                if (freq_num == 0)
                {
                                ll_mod =    current_power - (2*limit_value);
                                hl_mod =    current_power + (2*limit_value);
                                llerr_mod = -(2*limit_value);
                                hlerr_mod =  (2*limit_value);                
                }                
 
                TestResult |= DLOG.Value( LJC, Output_Pwr,      ll_mod,      hl_mod    , "dBm", comment      , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+1);
                TestResult |= DLOG.Value( LJC, Output_PwrErr,   llerr_mod,   hlerr_mod , "dB",  comment_err  , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+2);
                TestResult |= DLOG.Value( LJC, Output_PwrV,     0.5,         2.50,       "V",   comment_v    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*pwr_num)+3);
                z_count++;  // Spur 126.258176MHz
            }
        }
        NHLJC.NhRfSrcLjc    (LJC, (test_frequency_off_ljc), (test_power_off), rf_wait_Time, source_ljc_off_setup);
        RF.DisconnectDutClk (LJC);
        if (MeasPowerMeter)
        {
            Output_PwrOff  = meter.MeasurePowerDbm  ( test_frequency_off_ljc   , 10.0dBm );
            comment_off    = "URF_Driver_NhLjcCw_MeasLJC_Disconnect_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            TestResult |= DLOG.Value( LJC, Output_PwrOff,      -100.0dBm, -40.0dBm, "dBm", comment_off      , UTL_VOID, TestFailed, start_num + start_num + (i_mul*1)+(j_mul*1)+4);
        }
    }

    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";

    TestResult |= DLOG.Value( LJC, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+"_"+testerOs2+"_";
    DataFile+=  "_"+SerialNumber+"_05_LowJitterClockOutputPower_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+= StringS(testertemp)+"_";
    DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
    printf(DataFile+"\n");

    if (MeasPowerMeter)
    {
        DataFile+= "_PM";
    }
    else
    {
        DataFile+= "_SA";
    }
    NHMISCRF.SaveMeasDataFile1  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , MeasDataVAll, DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhLjcPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

    PLOT.Basic( "NhLjcPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhLjcPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	        = "NhLjcPortLevel_Error";
    PLOT.Basic( "NhLjcPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );
    
 // return(test_failed);
    return(TestResult);

}



TMResultM CalibrateAwgPortSimul ( PinM AWG , MeasureMethodType_ext MeasurementType, BoolS DSP_50Ohm_CONN, FloatS start_voltage , FloatS stop_voltage, UnsignedS numpointsv, BoolS source_dc  )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_off     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment_v_err   = "NightHawk_Verify_Program";
    StringS         comment_dc      = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_awg_setup        = "NhSourceAwg"; 
    static StringS  source_dig_setup        = "NhSourceDig"; 
    PinM            DIG = "NhLoopDIG";

    UnsignedS       num_points_v        = numpointsv +1;
    int             start_num           = 10000000;
    double          voltage_res;

    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    FloatS1D        data;
    FloatS1D        data2;
    FloatM          voltage_meas;
    FloatM          power_meas;
    FloatM          calc_voltage_meas;
    FloatS          DigRange;
    FloatS          SamRate;                             
    FloatS          SamSize;                             
    UnsignedM       SamSizeM;                             
    FloatM1D        time_domain_meas;
    FloatM1D        freq_domain_meas;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    StringS         id;
    IntS            mdo_sample;
    
    CalDmm          dmm_meter;
    NhPowerMeter    meter;
    TekMdo4000      mdo_osc;

    switch (MeasurementType)
    {
        case DmmMeter:
            dmm_meter.InitMeter();
            break;
        case PowerMeter:

            break;
        case MDO_Oscilloscope:
            mdo_osc.Connect(TEK_IP_ADDR, TEK_IP_PORT);
            id = mdo_osc.Idn();
            id.Print();
            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;
        case NightHawkDIG:
            break;
        default:
            break;
    }          

    if ( numpointsv == 1 )
    {
        num_points_v = num_points_v -1;   
    }

    if  ( num_points_v < 2 )
    {
        voltage_res = 0.;
    }
    else
    {
        voltage_res    = ( stop_voltage - start_voltage ) / double(num_points_v-1);
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListAWG.txt",  freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    
    if (source_dc)
    {
        number_freq     = 1;
        freq_list[0]    = 10.0MHz;
        freq_list[0]    = 40MHz;  //40nS 5.0Gs/s
        freq_list[0]    = 1kHz;   // 2mS 500ks/S
    }

    cal_factor1[0]  = 0.0;
    SamRate         = 102.4MHz;     // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1024000;      // AWG_CW_WAVEFORM_SIZE                       
    SamRate         = 104.8576MHz;  // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1048576;      // AWG_CW_WAVEFORM_SIZE                       
    SamSize         = (double)SamSizeM[SITE_1];                                                  

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_V;
    FloatM          Output_VRms;
    FloatM          Output_DcV;
    FloatM          Output_VOff;
    FloatM          Output_VErr;
    FloatM          Output_Pwr;
    FloatM          Output_PwrOff;
    FloatM          Output_PwrErr;
    IntS            PLOT1_Return;
    IntS            PLOT2_Return;
    FloatM2D        TempDataAll             (6, number_freq*num_points_v);
    FloatM1D        FreqDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataVAll           (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVErrorAll       (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVDcAll          (number_freq*num_points_v);  // Fundmental Meas 1
    FloatS1D        nh_bbi_waveform;
    FloatS1D        nh_bbi_loaded_waveform;
    int             ReturnSiteVal;
    Sites           used_sites;
    FloatS          dmm_meas;
    
    DSP.Initialize(AWG);
    DSP.DeleteAllWaveforms();

    StringS HeadType        = SYS.GetTestHeadType();
    FloatS  MeasureVFactor ;
    FloatS  MeasurePFactor ;
    if ( HeadType == "DMD" ) 
    {
        MeasureVFactor = 2.0;
        MeasurePFactor = 6.0;
    }
    else
    {
        switch (MeasurementType)
        {
            case DmmMeter:

                break;
            case SignalGenerator:
                used_sites = SITE_4;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkRF:
                break;
            case NightHawkAWG:
                used_sites = SITE_1 + SITE_2;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkDIG:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            default:
                break;
        }
        MeasureVFactor = 1.0;    
        MeasurePFactor = 0.0;    
    }
    
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        switch (MeasurementType)
        {
            case PowerMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect NRPZ Sensor to Port NHRF_1. Press OK when ready\n");
                break;
            case MDO_Oscilloscope:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case SpectrumAnalyzer_1:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkRF:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkDIG:
             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            case DmmMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect DMM to AWG Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                break;
            default:
                break;
        }          
        
        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {        
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int v_num = 1 ; v_num <=  num_points_v ; v_num++ )
            {
                current_voltage = start_voltage + ((v_num-1)*(voltage_res));
                current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);

                printf("Voltage Number: %u     Test Voltage = %f\n", (v_num), double(current_voltage));

                if (source_dc)
                {
                    comment         = "URF_Driver_NhAwgCw_MeasPower_"           +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"         +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v       = "URF_Driver_NhAwgCw_MeasPeakVoltage_"     +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v_err   = "URF_Driver_NhAwgCw_MeasPeakVoltageEr_"   +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_dc      = "URF_Driver_NhAwgCw_MeasDcOffset_"        +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                }
                else
                {
                    comment         = "URF_Driver_NhAwgCw_MeasPower_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v       = "URF_Driver_NhAwgCw_MeasPeakVoltage_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v_err   = "URF_Driver_NhAwgCw_MeasPeakVoltageEr_"   +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_dc      = "URF_Driver_NhAwgCw_MeasDcOffset_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                }

                switch (MeasurementType)
                {
                    case DmmMeter:
                        start_num       = Ver_6_VerAwgPortDcDmm;
                        break;
                    case NightHawkDIG:
                        if (source_dc)
                        {
                            start_num   = Ver_7_VerAwgPortDc;
                        }
                        else
                        {
                            start_num   = Ver_8_VerAwgPortAc;
                        }
                        break;
                    default:
                        start_num       = 1000000000;
                        break;
                }          
                             
                NHBBAWG.NhBbAwgSrcCW    (AWG, DSP_50Ohm_CONN, current_frequency, SamRate, SamSize, 0,  current_voltage, 0.0, source_dc, nh_bbi_loaded_waveform, dsp_wait_Time, source_awg_setup);                

             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");

                FloatS  meas_range = 10dBm;                
                switch (MeasurementType)
                {
                    case DmmMeter:
                        dmm_meas            = dmm_meter.MeasureV( 10 );
                        if (DSP_50Ohm_CONN)
                        {
                            dmm_meas        = dmm_meas/2;
                        }
                        else
                        {
                            dmm_meas        = dmm_meas;
                        }
                        Output_V[*s1]       = dmm_meas;
                        Output_VRms[*s1]    = Output_V[*s1]/(MATH.Sqrt(2));
                        Output_Pwr[*s1]     = CONV.VoltsTodBm (Output_VRms[*s1], 50.0); 
                        Output_DcV[*s1]     = Output_V[*s1];
                        printf("DMM Voltage Measure: %u     Test Voltage = %f\n", (v_num), double(dmm_meas));
                        break;
                    case MDO_Oscilloscope:
                        PLOT1_Return                = mdo_osc.ReadDisplayData_F(CH1, current_frequency, current_voltage, data);    
                     // printf("Plot 1 Measure Status: %u\n", int(PLOT1_Return));
                     // PLOT.TimeArray("Scope", "trace1", "ch1", data);
                        PLOT2_Return                = mdo_osc.ReadDisplayData_F(CH2, current_frequency, current_voltage, data2);
                     // printf("Plot 2 Measure Status: %u\n", int(PLOT2_Return));
                     // PLOT.TimeArray("Scope", "trace1", "ch2", data2);

                        mdo_sample                  = data.GetSize();
                        time_domain_meas.Resize(mdo_sample);
                        time_domain_meas[SITE_1]    = data;
                        time_domain_meas[SITE_2]    = data2;
                        freq_domain_meas            = RF_MATH.ConvertTOdBm(time_domain_meas);
                        Output_VRms                 = MATH.RMS(time_domain_meas);
                        Output_V                    = Output_VRms*(MATH.Sqrt(2));
                        Output_Pwr                  = CONV.VoltsTodBm (Output_VRms, 50.0);
                        Output_DcV                  = MATH.Average( time_domain_meas );     
                        if (source_dc)
                        {
                            Output_V                = Output_DcV;
                        }
                        break;
                    case PowerMeter:
                        Output_Pwr          = meter.MeasurePowerDbm    ( current_frequency   , current_power + 3.0 );
                        if ( Output_Pwr     <= (current_power - 5.0dB ))
                        {
                            Output_Pwr      = meter.MeasurePowerDbm     ( current_frequency   , current_power + 3.0 );                        
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range );
                        Output_Pwr          = Output_Pwr + cal_factor1[freq_num];
                        if ( Output_Pwr     <= (current_power - 5.0dB ))
                        {
                            Output_Pwr      = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range );
                            Output_Pwr      = Output_Pwr + cal_factor1[freq_num];                
                        }
                        break;
                    case NightHawkRF:
                        break;

                    case NightHawkDIG:
                        DigRange = 0.3V;
                        time_domain_meas.Resize(SamSize);
                        freq_domain_meas.Resize(SamSize/2+1);
                        NHBBDIG.NhBbDigMsrCW    (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, DigRange, source_dc, NhMeasDspUtpAve, RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1])*MeasureVFactor;
                        break;
                        
                    case NightHawkDIG_DDC:
                        NHBBDIG.NhBbDigMsrCWDdc (DIG, DSP_50Ohm_CONN , current_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, current_voltage, NhMeasDspUtpAve , RF_AVERAGE_UTP , dsp_wait_Time , voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V            = (voltage_meas*(MATH.Sqrt(2)));                
                        Output_Pwr          = power_meas;                
                        Output_DcV          = MATH.Average( time_domain_meas );
                        break;
                        
                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                Output_VErr[*s1]                = (Output_V[*s1]) - current_voltage;                
                Output_PwrErr[*s1]              = Output_Pwr[*s1] - current_power;                

                FreqDataAll[*s1][z_count]       = current_frequency;                                       
                IdealDataAll[*s1][z_count]      = current_power;
                IdealDataVAll[*s1][z_count]     = current_voltage;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataVAll[*s1][z_count]      = Output_V[*s1];
                MeasDataVErrorAll[*s1][z_count] = Output_VErr[*s1];
                MeasDataVDcAll[*s1][z_count]    = Output_DcV[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);

                FloatM          ll_mod    =  current_voltage - (current_voltage*0.20);
                FloatM          hl_mod    =  current_voltage + (current_voltage*0.20);
                FloatM          llerr_mod = -(current_voltage*0.20);
                FloatM          hlerr_mod =  (current_voltage*0.20);
                FloatM          llp_mod   =  (current_power - 1.0);
                FloatM          hlp_mod   =  (current_power + 1.0);
                FloatM          llperr_mod=  (- 1.0);
                FloatM          hlperr_mod=  (+ 1.0);
                FloatM          lldc_mod  =  (- 20.0mV);
                FloatM          hldc_mod  =  (+ 20.0mV);
                if (source_dc)
                {
                                lldc_mod  =  ll_mod;
                                hldc_mod  =  hl_mod;
                }
                TestResult |= DLOG.Value( AWG, Output_V,      ll_mod,     hl_mod,       "V",   comment_v     , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+1);
                TestResult |= DLOG.Value( AWG, Output_VErr,   llerr_mod,  hlerr_mod,    "V",   comment_v_err , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+2);
                TestResult |= DLOG.Value( AWG, Output_DcV,    lldc_mod,   hldc_mod,     "V",   comment_dc    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+3);

                if (!source_dc)
                {
                    TestResult |= DLOG.Value( AWG, Output_Pwr,    llp_mod,    hlp_mod,      "dBm", comment       , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+4);
                    TestResult |= DLOG.Value( AWG, Output_PwrErr, llperr_mod, hlperr_mod,   "dB",  comment_err   , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+5);
                }
                z_count++;  // Spur 126.258176MHz
            }
        }
        NHBBAWG.NhBbAwgSrcCW    (AWG, true , test_frequency_off_awg, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, 0, 0.0  , 0.0         , source_dc, nh_bbi_waveform , rf_wait_Time , source_awg_setup);
        DSP.Disconnect(AWG, DSP_TO_DUT);

        switch (MeasurementType)
        {
            case PowerMeter:
                Output_PwrOff  = meter.MeasurePowerDbm  ( test_frequency_off_awg   , 10.0dBm );
                comment_off    = "URF_Driver_NhAwgCw_MeasAwg_Disconnect_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                DLOG.Value(Output_PwrOff,  -100.0dBm, -40.0dBm, "dBm", comment_off,       test_bin, test_failed, start_num + (i_mul*1)+(j_mul*1)+3);
                break;
            case SpectrumAnalyzer_1:
                break;
            case NightHawkRF:
                break;

            case NightHawkDIG:
                break;

            default:
                break;
        }          
    }
    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+"_"+testerOs2+"_";
    
    if (source_dc)
    {

        switch (MeasurementType)
        {
            case DmmMeter:
                DataFile+=  "_"+SerialNumber+"_06_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
            case NightHawkDIG:
                DataFile+=  "_"+SerialNumber+"_07_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
        }          
    }
    else
    {
        DataFile+=  "_"+SerialNumber+"_08_AwgOutputVoltageAC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    
    DataFile+=  (CONV.FloatToString((start_voltage)))+"dBm_to_"+CONV.FloatToString((stop_voltage))+"dBm_Step"+CONV.FloatToString(FloatS(voltage_res))+"dB_";
    DataFile+=  StringS(testertemp)+"_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dBm";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Pwr";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Error";
    PLOT.Basic( "NhAwgPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "Vp";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_V";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "SpecAnData",   MeasDataVAll,      my_config );
    PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "ExpectedData", IdealDataVAll,     my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_VError";
    PLOT.Basic( "NhAwgPortVSweepError", "SourcePowerError",         "LinSpecAn",    MeasDataVErrorAll, my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "V";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_DC";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortVSweepDC",    "SourcePowerFrequency",     "SpecAnData",   MeasDataVDcAll,      my_config );

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case DmmMeter:
            DataFile+= "_DMM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case MDO_Oscilloscope:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_MDO_OSC";
            break;

        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            time_domain_meas = nh_bbi_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  time_domain_meas, my_config );
            }

            my_config.plotconfig.Title 	       = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	   = 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		     = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            DataFile+= "_NHRF";
            break; 
        case NightHawkDIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_NHDIG";
            break;

        case NightHawkDIG_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigDDCTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (true)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
         // PLOT.Basic( "NhDigFreqDDCCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
            DataFile+= "_NHDIG_DDC";
            break;
            
        default:
            break;
    }          

//  NHMISCRF.SaveMeasDataFile4  ( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    NHMISCRF.SaveMeasDataFile4_2( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    printf(DataFile+"\n");
    
    return(TestResult);
}


TMResultM CalibrateAwgPortTrigSimul ( PinM AWG , MeasureMethodType_ext MeasurementType, BoolS DSP_50Ohm_CONN, FloatS start_voltage , FloatS stop_voltage, IntS trigger_type, FloatS trigger_level, UnsignedS numpointsv, BoolS source_dc  )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_off     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment_v_err   = "NightHawk_Verify_Program";
    StringS         comment_dc      = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_awg_setup        = "NhSourceAwg"; 
    static StringS  source_dig_setup        = "NhSourceDig"; 
    PinM            DIG = "NhLoopDIG";

    UnsignedS       num_points_v        = numpointsv +1;
    int             start_num           = 10000000;
    double          voltage_res;

    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    FloatS1D        data;
    FloatS1D        data2;
    FloatM          voltage_meas;
    FloatM          power_meas;
    FloatM          calc_voltage_meas;
    FloatS          DigRange;
    FloatS          SamRate;                             
    FloatS          SamSize;                             
    FloatS          DdcIf;                             
    UnsignedM       SamSizeM;                             
    UnsignedM       DeciRatio;                             
    FloatM1D        time_domain_meas;
    FloatM1D        time_domain_meas2;
    FloatM1D        time_domain_env;
    FloatM1D        time_domain_env2;
    FloatM          settle_time;
    FloatM1D        freq_domain_meas;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    StringS         id;
    IntS            mdo_sample;
    
    CalDmm          dmm_meter;
    NhPowerMeter    meter;
    TekMdo4000      mdo_osc;

    switch (MeasurementType)
    {
        case DmmMeter:
            break;
        case PowerMeter:
            break;
        case MDO_Oscilloscope:
            break;
        case SpectrumAnalyzer_1:
            break;
        case NightHawkRF:
            break;
        case NightHawkDIG:
            break;
        default:
            break;
    }          

    if ( numpointsv == 1 )
    {
        num_points_v = num_points_v -1;   
    }

    if  ( num_points_v < 2 )
    {
        voltage_res = 0.;
    }
    else
    {
        voltage_res    = ( stop_voltage - start_voltage ) / double(num_points_v-1);
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListAWG.txt",  freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    
    if (source_dc)
    {
        number_freq     = 1;
        freq_list[0]    = 10.0MHz;
        freq_list[0]    = 40MHz;  //40nS 5.0Gs/s
        freq_list[0]    = 1kHz;   // 2mS 500ks/S
    }

    number_freq     = 1;
    freq_list[0]    = 10.0MHz;

    cal_factor1[0]  = 0.0;
    SamRate         = 102.4MHz;     // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1024000;      // AWG_CW_WAVEFORM_SIZE                       
 // SamRate         = 104.8576MHz;  // AWG_CW_SAMPLE_RATE                          
 // SamSizeM        = 1048576;      // AWG_CW_WAVEFORM_SIZE                       
    SamSize         = (double)SamSizeM[SITE_1];                                                  

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_V;
    FloatM          Output_VRms;
    FloatM          Output_DcV;
    FloatM          Output_VOff;
    FloatM          Output_VErr;
    FloatM          Output_Pwr;
    FloatM          Output_PwrOff;
    FloatM          Output_PwrErr;
    IntS            PLOT1_Return;
    IntS            PLOT2_Return;
    FloatM2D        TempDataAll             (6, number_freq*num_points_v);
    FloatM1D        FreqDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataVAll           (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVErrorAll       (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVDcAll          (number_freq*num_points_v);  // Fundmental Meas 1
    FloatS1D        nh_bbi_waveform;
    FloatS1D        nh_bbi_loaded_waveform;
    int             ReturnSiteVal;
    Sites           used_sites;
    FloatS          dmm_meas;
    
    DSP.Initialize(AWG);
    DSP.DeleteAllWaveforms();

    StringS HeadType        = SYS.GetTestHeadType();
    FloatS  MeasureVFactor ;
    FloatS  MeasurePFactor ;
    if ( HeadType == "DMD" ) 
    {
        MeasureVFactor = 2.0;
        MeasurePFactor = 6.0;
    }
    else
    {
        switch (MeasurementType)
        {
            case DmmMeter:

                break;
            case SignalGenerator:
                used_sites = SITE_4;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkRF:
                break;
            case NightHawkAWG:
                used_sites = SITE_1 + SITE_2;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkDIG:
            //  ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            default:
                break;
        }
        MeasureVFactor = 1.0;    
        MeasurePFactor = 0.0;    
    }
    
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        switch (MeasurementType)
        {
            case PowerMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect NRPZ Sensor to Port NHRF_1. Press OK when ready\n");
                break;
            case MDO_Oscilloscope:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case SpectrumAnalyzer_1:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkRF:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkDIG:
             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            case DmmMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect DMM to AWG Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                break;
            default:
                break;
        }          
        
        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {        
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int v_num = 1 ; v_num <=  num_points_v ; v_num++ )
            {
                current_voltage = start_voltage + ((v_num-1)*(voltage_res));
                current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);

                printf("Voltage Number: %u     Test Voltage = %f Test Power = %f\n", (v_num), double(current_voltage), double(current_power));

                if (source_dc)
                {
                    comment         = "URF_Driver_NhAwgCw_MeasPower_"           +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"         +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v       = "URF_Driver_NhAwgCw_MeasPeakVoltage_"     +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v_err   = "URF_Driver_NhAwgCw_MeasPeakVoltageEr_"   +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_dc      = "URF_Driver_NhAwgCw_MeasDcOffset_"        +CONV.FloatToString(0.0MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                }
                else
                {
                    comment         = "URF_Driver_NhAwgCw_MeasPower_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v       = "URF_Driver_NhAwgCw_MeasPeakVoltage_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_v_err   = "URF_Driver_NhAwgCw_MeasPeakVoltageEr_"   +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                    comment_dc      = "URF_Driver_NhAwgCw_MeasDcOffset_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                }

                switch (MeasurementType)
                {
                    case DmmMeter:
                        start_num       = Ver_6_VerAwgPortDcDmm;
                        break;
                    case NightHawkDIG:
                        if (source_dc)
                        {
                            start_num   = Ver_7_VerAwgPortDc;
                        }
                        else
                        {
                            start_num   = Ver_8_VerAwgPortAc;
                        }
                        break;
                    default:
                        start_num       = 1000000000;
                        break;
                }          
                             
                NHBBAWG.NhBbAwgSrcCW_Pulse    (AWG, DSP_50Ohm_CONN, current_frequency, SamRate, SamSize, 0,  current_voltage, 0.0, source_dc, nh_bbi_loaded_waveform, dsp_wait_Time, source_awg_setup);                

             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");

                FloatS  meas_range = 10dBm;                
                switch (MeasurementType)
                {
                    case DmmMeter:
                        break;
                    case MDO_Oscilloscope:
                        break;
                    case PowerMeter:
                        break;
                    case SpectrumAnalyzer_1:
                        break;
                    case NightHawkRF:
                        break;

                    case NightHawkDIG:
                        DigRange = 0.3V;
                        time_domain_meas.Resize(SamSize);
                        freq_domain_meas.Resize(SamSize/2+1);
                     // NHBBDIG.NhBbDigMsrCW        (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM,                            DigRange, source_dc, NhMeasDspUtpAve, RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        NHBBDIG.NhBbDigMsrCW        (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM,                            DigRange, source_dc, 1,               RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1])*MeasureVFactor;
                        break;

                    case NightHawkDIG_TRIG:
                        DigRange = 0.3V;
                        time_domain_meas.Resize(SamSize);
                        time_domain_meas2.Resize(SamSize);
                        freq_domain_meas.Resize((SamSize)/2+1);
                     // NHBBDIG.NhBbDigMsrCWTrig    (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, trigger_type , trigger_level,    DigRange, source_dc, NhMeasDspUtpAve, RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                     // NHBBDIG.NhBbDigMsrCW        (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM,                                  DigRange, source_dc, 1,               RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        NHBBDIG.NhBbDigMsrCW2       (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, trigger_type , trigger_level,    DigRange, source_dc, 1,               RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1])*MeasureVFactor;
                        time_domain_meas2   = 0.0;
                        MD_MATH.Envelope    ( time_domain_meas, time_domain_meas2,  time_domain_env );
                        time_domain_env2    = CONV.VoltsTodBm   ( ((time_domain_env)/(MATH.Sqrt(2))) + 0.19nV  , 50.0 );

                        settle_time         = MATH.SettlingTimeCalc (LEVEL_SETTLING, time_domain_meas, SamRate, 4, 90.0 , time_domain_env );
                        time_domain_env2    = CONV.VoltsTodBm   ( ((time_domain_env)/(MATH.Sqrt(2))) + 0.19nV  , 50.0 );

                        time_domain_meas2   = 0.0;
                        break;
                  
                      case NightHawkDIG_DDC_TRIG:
                        DigRange    = 0.3V;
                        DeciRatio   = 256;
                        SamRate     = 102.4MHz;
                        SamSizeM    = SamSize/DeciRatio;
                        DdcIf       = 0.100MHz;
                        DdcIf       = 0.00MHz;
                        
                        time_domain_meas.Resize(SamSizeM[SITE_1]);
                        time_domain_meas2.Resize(SamSizeM[SITE_1]);
                        freq_domain_meas.Resize((SamSizeM[SITE_1])/2+1);
                        NHBBDIG.NhBbDigMsrCW2Ddc    (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, DeciRatio, DdcIf, trigger_type, trigger_level,    DigRange,  1,               RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );

                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1])*MeasureVFactor;
                        time_domain_meas2   = 0.0;

                        MD_MATH.Envelope    ( time_domain_meas, time_domain_meas2,  time_domain_env );
                        time_domain_env2    = CONV.VoltsTodBm   ( ((time_domain_env)/(MATH.Sqrt(2))) + 0.19nV  , 50.0 );

                        settle_time         = MATH.SettlingTimeCalc (LEVEL_SETTLING, time_domain_meas, SamRate, 4, 90.0 , time_domain_env );
                        time_domain_env2    = CONV.VoltsTodBm   ( ((time_domain_env)/(MATH.Sqrt(2))) + 0.19nV  , 50.0 );

                        time_domain_meas2   = 0.0;
                        break;
                  
                  case NightHawkDIG_DDC:
                        NHBBDIG.NhBbDigMsrCWDdc     (DIG, DSP_50Ohm_CONN , current_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE,             current_voltage, NhMeasDspUtpAve , RF_AVERAGE_UTP , dsp_wait_Time , voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V            = (voltage_meas*(MATH.Sqrt(2)));                
                        Output_Pwr          = power_meas;                
                        Output_DcV          = MATH.Average( time_domain_meas );
                        break;
                        
                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                Output_VErr[*s1]                = (Output_V[*s1]) - current_voltage;                
                Output_PwrErr[*s1]              = Output_Pwr[*s1] - current_power;                

                FreqDataAll[*s1][z_count]       = current_frequency;                                       
                IdealDataAll[*s1][z_count]      = current_power;
                IdealDataVAll[*s1][z_count]     = current_voltage;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataVAll[*s1][z_count]      = Output_V[*s1];
                MeasDataVErrorAll[*s1][z_count] = Output_VErr[*s1];
                MeasDataVDcAll[*s1][z_count]    = Output_DcV[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);

                FloatM          ll_mod    =  current_voltage - (current_voltage*0.20);
                FloatM          hl_mod    =  current_voltage + (current_voltage*0.20);
                FloatM          llerr_mod = -(current_voltage*0.20);
                FloatM          hlerr_mod =  (current_voltage*0.20);
                FloatM          llp_mod   =  (current_power - 1.0);
                FloatM          hlp_mod   =  (current_power + 1.0);
                FloatM          llperr_mod=  (- 1.0);
                FloatM          hlperr_mod=  (+ 1.0);
                FloatM          lldc_mod  =  (- 20.0mV);
                FloatM          hldc_mod  =  (+ 20.0mV);
                if (source_dc)
                {
                                lldc_mod  =  ll_mod;
                                hldc_mod  =  hl_mod;
                }
                TestResult |= DLOG.Value( AWG, Output_V,      ll_mod,     hl_mod,       "V",   comment_v     , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+1);
                TestResult |= DLOG.Value( AWG, Output_VErr,   llerr_mod,  hlerr_mod,    "V",   comment_v_err , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+2);
                TestResult |= DLOG.Value( AWG, Output_DcV,    lldc_mod,   hldc_mod,     "V",   comment_dc    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+3);

                if (!source_dc)
                {
                    TestResult |= DLOG.Value( AWG, Output_Pwr,    llp_mod,    hlp_mod,      "dBm", comment       , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+4);
                    TestResult |= DLOG.Value( AWG, Output_PwrErr, llperr_mod, hlperr_mod,   "dB",  comment_err   , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+5);
                }
                z_count++;  // Spur 126.258176MHz
            }
        }
        NHBBAWG.NhBbAwgSrcCW_Pulse    (AWG, true , test_frequency_off_awg, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, 0, 0.0  , 0.0         , source_dc, nh_bbi_waveform , rf_wait_Time , source_awg_setup);
        DSP.Stop      (AWG);
        DSP.Disconnect(AWG, DSP_TO_DUT);

        switch (MeasurementType)
        {
            case PowerMeter:
                Output_PwrOff  = meter.MeasurePowerDbm  ( test_frequency_off_awg   , 10.0dBm );
                comment_off    = "URF_Driver_NhAwgCw_MeasAwg_Disconnect_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                DLOG.Value(Output_PwrOff,  -100.0dBm, -40.0dBm, "dBm", comment_off,       test_bin, test_failed, start_num + (i_mul*1)+(j_mul*1)+3);
                break;
            case SpectrumAnalyzer_1:
                break;
            case NightHawkRF:
                break;

            case NightHawkDIG:
                break;

            default:
                break;
        }          
    }
    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+"_"+testerOs2+"_";
    
    if (source_dc)
    {

        switch (MeasurementType)
        {
            case DmmMeter:
                DataFile+=  "_"+SerialNumber+"_06_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
            case NightHawkDIG:
                DataFile+=  "_"+SerialNumber+"_07_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
        }          
    }
    else
    {
        DataFile+=  "_"+SerialNumber+"_08_AwgOutputVoltageAC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    
    DataFile+=  (CONV.FloatToString((start_voltage)))+"dBm_to_"+CONV.FloatToString((stop_voltage))+"dBm_Step"+CONV.FloatToString(FloatS(voltage_res))+"dB_";
    DataFile+=  StringS(testertemp)+"_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    VSAPlotter::PlotConfiguration my_config         = VSAPlotter::PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dBm";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Pwr";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    VSAPlotter::PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    VSAPlotter::PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Error";
    VSAPlotter::PLOT.Basic( "NhAwgPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "Vp";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_V";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    VSAPlotter::PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "SpecAnData",   MeasDataVAll,      my_config );
    VSAPlotter::PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "ExpectedData", IdealDataVAll,     my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_VError";
    VSAPlotter::PLOT.Basic( "NhAwgPortVSweepError", "SourcePowerError",         "LinSpecAn",    MeasDataVErrorAll, my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "V";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_DC";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    VSAPlotter::PLOT.Basic( "NhAwgPortVSweepDC",    "SourcePowerFrequency",     "SpecAnData",   MeasDataVDcAll,      my_config );

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case DmmMeter:
            DataFile+= "_DMM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case MDO_Oscilloscope:
            DataFile+= "_MDO_OSC";
            break;
        case NightHawkRF:
            DataFile+= "_NHRF";
            break; 
        case NightHawkDIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            VSAPlotter::PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                VSAPlotter::PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_NHDIG";
            break;

        case NightHawkDIG_TRIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            VSAPlotter::PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                VSAPlotter::PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            my_config.plotconfig.Title 	        = "NhSrcDigEmnvWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform4", "DigMeasEnvWaveform",     "DigEnvBBWaveform",  time_domain_env,  my_config );
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform5", "DigMeasEnv2Waveform",    "DigEnv2BBWaveform", time_domain_env2, my_config );

            DataFile+= "_NHDIG";
            break;

        case NightHawkDIG_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            VSAPlotter::PLOT.Basic( "NhDigDDCTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                VSAPlotter::PLOT.Basic( "NhAwgLoadWavform4", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigDDCTFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,        my_config );
            DataFile+= "_NHDIG_DDC";
            break;
            
         case NightHawkDIG_DDC_TRIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            VSAPlotter::PLOT.Basic( "NhDigDDCTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

          // time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                VSAPlotter::PLOT.Basic( "NhAwgLoadWavform4", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigDDCTFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,        my_config );
            DataFile+= "_NHDIG_DDC";
 
            my_config.plotconfig.Title 	        = "NhSrcDigEmnvWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform4", "DigMeasEnvWaveform",     "DigEnvBBWaveform",  time_domain_env,  my_config );
            VSAPlotter::PLOT.Basic( "NhDigFreqWavform5", "DigMeasEnv2Waveform",    "DigEnv2BBWaveform", time_domain_env2, my_config );

            break;
         default:
            break;
    }          

//  NHMISCRF.SaveMeasDataFile4  ( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
 // NHMISCRF.SaveMeasDataFile4_2( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    printf(DataFile+"\n");
    
    return(TestResult);
}

TMResultM CalibrateDigPortSimul2 ( PinM DIG , MeasureMethodType_ext MeasurementType, BoolS DSP_50Ohm_CONN, FloatS start_voltage , FloatS stop_voltage, UnsignedS numpointsv, BoolS source_dc  )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_off     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment_v_err   = "NightHawk_Verify_Program";
    StringS         comment_dc      = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_awg_setup        = "NhSourceAwg"; 
    static StringS  source_dig_setup        = "NhSourceDig"; 

    UnsignedS       num_points_v        = numpointsv +1;
    int             start_num           = 10000000;
    double          voltage_res;

    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    FloatS1D        data;
    FloatS1D        data2;
    FloatM          voltage_meas;
    FloatM          power_meas;
    FloatM          calc_voltage_meas;
    FloatS          DigRange;
    FloatS          SamRate;                             
    FloatS          SamSize;                             
    UnsignedM       SamSizeM;                             
    FloatM1D        time_domain_meas;
    FloatM1D        freq_domain_meas;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    StringS         id;
    IntS            mdo_sample;
    
    CalDmm          dmm_meter;
    NhPowerMeter    meter;
    TekMdo4000      mdo_osc;

    switch (MeasurementType)
    {
        case DmmMeter:
            dmm_meter.InitMeter();
            break;
        case PowerMeter:

            break;
        case MDO_Oscilloscope:
            mdo_osc.Connect(TEK_IP_ADDR, TEK_IP_PORT);
            id = mdo_osc.Idn();
            id.Print();
            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;
        case NightHawkDIG:
            break;
        default:
            break;
    }          

    if ( numpointsv == 1 )
    {
        num_points_v = num_points_v -1;   
    }

    if  ( num_points_v < 2 )
    {
        voltage_res = 0.;
    }
    else
    {
        voltage_res    = ( stop_voltage - start_voltage ) / double(num_points_v-1);
    }

    StringS testername = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListAWG.txt",  freq_list,      Ascii);
 // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListAwgRev1.0dBm.CableCF_SN",   cal_factor1,    Ascii);

    IntS        number_freq = freq_list.GetSize();
    
    if (source_dc)
    {
        number_freq     = 1;
        freq_list[0]    = 10.0MHz;
        freq_list[0]    = 40MHz;  //40nS 5.0Gs/s
        freq_list[0]    = 1kHz;   // 2mS 500ks/S
    }

    cal_factor1[0]  = 0.0;
    SamRate         = 102.4MHz;     // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1024000;      // AWG_CW_WAVEFORM_SIZE                       
    SamRate         = 104.8576MHz;  // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1048576;      // AWG_CW_WAVEFORM_SIZE                       
    SamSize         = (double)SamSizeM[SITE_1];                                                  

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_V;
    FloatM          Output_VRms;
    FloatM          Output_DcV;
    FloatM          Output_VOff;
    FloatM          Output_VErr;
    FloatM          Output_Pwr;
    FloatM          Output_PwrOff;
    FloatM          Output_PwrErr;
    IntS            PLOT1_Return;
    IntS            PLOT2_Return;
    FloatM2D        TempDataAll             (6, number_freq*num_points_v);
    FloatM1D        FreqDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataVAll           (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVErrorAll       (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVDcAll          (number_freq*num_points_v);  // Fundmental Meas 1
    FloatS1D        nh_bbi_waveform;
    FloatS1D        nh_bbi_loaded_waveform;
    int             ReturnSiteVal;
    Sites           used_sites;
    FloatS          dmm_meas;
    
    DSP.DeleteAllWaveforms();

    StringS HeadType        = SYS.GetTestHeadType();
    FloatS  MeasureVFactor ;
    FloatS  MeasurePFactor ;
    if ( HeadType == "DMD" ) 
    {
        MeasureVFactor = 2.0;
        MeasurePFactor = 6.0;
    }
    else
    {
        switch (MeasurementType)
        {
            case DmmMeter:

                break;
            case SignalGenerator:
                used_sites = SITE_4;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkRF:
                break;
            case NightHawkAWG:
                used_sites = SITE_1 + SITE_2;
                RunTime.SetActiveSites(used_sites);        
                break;
            case NightHawkDIG:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            default:
                break;
        }
        MeasureVFactor = 1.0;    
        MeasurePFactor = 0.0;    
    }
    
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        switch (MeasurementType)
        {
            case PowerMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect NRPZ Sensor to Port NHRF_1. Press OK when ready\n");
                break;
            case MDO_Oscilloscope:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case SpectrumAnalyzer_1:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkRF:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");
                break;
            case NightHawkDIG:
             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to AWG1 to DIG1, and AWG2 to DIG2. Press OK when ready\n");
                break;
            case DmmMeter:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect DMM to AWG Port NHRF_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                break;
            default:
                break;
        }          
        
        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {        
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int v_num = 1 ; v_num <=  num_points_v ; v_num++ )
            {
                current_voltage = start_voltage + ((v_num-1)*(voltage_res));
                current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);
                current_power_offset = cal_factor1[z_count];

                printf("Voltage Number: %u     Test Voltage = %f\n", (v_num), double(current_voltage));

                comment         = "URF_Driver_NhAwgCw_MeasPower_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_v       = "URF_Driver_NhAwgCw_MeasPeakVoltage_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_v_err   = "URF_Driver_NhAwgCw_MeasPeakVoltageEr_"   +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_dc      = "URF_Driver_NhAwgCw_MeasDcOffset_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";

                switch (MeasurementType)
                {
                    case DmmMeter:
                        start_num       = Ver_6_VerAwgPortDcDmm;
                        break;
                    case NightHawkDIG:
                        if (source_dc)
                        {
                            start_num   = Ver_7_VerAwgPortDc;
                        }
                        else
                        {
                            start_num   = Ver_8_VerAwgPortAc;
                        }
                        break;
                    default:
                        start_num       = 1000000000;
                        break;
                }          
                             
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 1 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power+current_power_offset)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                printf("SRC Spec Freq: %f     Level: %f    OffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset));

             // ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");

                FloatS  meas_range = 10dBm;                
                switch (MeasurementType)
                {
                    case DmmMeter:
                        dmm_meas            = dmm_meter.MeasureV( 10 );
                        if (DSP_50Ohm_CONN)
                        {
                            dmm_meas        = dmm_meas/2;
                        }
                        else
                        {
                            dmm_meas        = dmm_meas;
                        }
                        Output_V[*s1]       = dmm_meas;
                        Output_VRms[*s1]    = Output_V[*s1]/(MATH.Sqrt(2));
                        Output_Pwr[*s1]     = CONV.VoltsTodBm (Output_VRms[*s1], 50.0); 
                        Output_DcV[*s1]     = Output_V[*s1];
                        printf("DMM Voltage Measure: %u     Test Voltage = %f\n", (v_num), double(dmm_meas));
                        break;
                    case MDO_Oscilloscope:
                        PLOT1_Return                = mdo_osc.ReadDisplayData_F(CH1, current_frequency, current_voltage, data);    
                     // printf("Plot 1 Measure Status: %u\n", int(PLOT1_Return));
                     // PLOT.TimeArray("Scope", "trace1", "ch1", data);
                        PLOT2_Return                = mdo_osc.ReadDisplayData_F(CH2, current_frequency, current_voltage, data2);
                     // printf("Plot 2 Measure Status: %u\n", int(PLOT2_Return));
                     // PLOT.TimeArray("Scope", "trace1", "ch2", data2);

                        mdo_sample                  = data.GetSize();
                        time_domain_meas.Resize(mdo_sample);
                        time_domain_meas[SITE_1]    = data;
                        time_domain_meas[SITE_2]    = data2;
                        freq_domain_meas            = RF_MATH.ConvertTOdBm(time_domain_meas);
                        Output_VRms                 = MATH.RMS(time_domain_meas);
                        Output_V                    = Output_VRms*(MATH.Sqrt(2));
                        Output_Pwr                  = CONV.VoltsTodBm (Output_VRms, 50.0);
                        Output_DcV                  = MATH.Average( time_domain_meas );     
                        if (source_dc)
                        {
                            Output_V                = Output_DcV;
                        }
                        break;
                    case PowerMeter:
                        Output_Pwr          = meter.MeasurePowerDbm    ( current_frequency   , current_power + 3.0 );
                        if ( Output_Pwr     <= (current_power - 5.0dB ))
                        {
                            Output_Pwr      = meter.MeasurePowerDbm     ( current_frequency   , current_power + 3.0 );                        
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range );
                        Output_Pwr          = Output_Pwr + cal_factor1[freq_num];
                        if ( Output_Pwr     <= (current_power - 5.0dB ))
                        {
                            Output_Pwr      = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range );
                            Output_Pwr      = Output_Pwr + cal_factor1[freq_num];                
                        }
                        break;
                    case NightHawkRF:
                        break;

                    case NightHawkDIG:
                        DigRange = 0.3V;
                        time_domain_meas.Resize(SamSize);
                        freq_domain_meas.Resize(SamSize/2+1);
                        NHBBDIG.NhBbDigMsrCW    (DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, DigRange, source_dc, NhMeasDspUtpAve, RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1])*MeasureVFactor;
                        break;
                        
                    case NightHawkDIG_DDC:
                        NHBBDIG.NhBbDigMsrCWDdc (DIG, DSP_50Ohm_CONN , current_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, current_voltage, NhMeasDspUtpAve , RF_AVERAGE_UTP , dsp_wait_Time , voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );
                        Output_V            = (voltage_meas*(MATH.Sqrt(2)));                
                        Output_Pwr          = power_meas;                
                        Output_DcV          = MATH.Average( time_domain_meas );
                        break;
                        
                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                Output_VErr[*s1]                = (Output_V[*s1]) - current_voltage;                
                Output_PwrErr[*s1]              = Output_Pwr[*s1] - current_power;                

                FreqDataAll[*s1][z_count]       = current_frequency;                                       
                IdealDataAll[*s1][z_count]      = current_power;
                IdealDataVAll[*s1][z_count]     = current_voltage;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataVAll[*s1][z_count]      = Output_V[*s1];
                MeasDataVErrorAll[*s1][z_count] = Output_VErr[*s1];
                MeasDataVDcAll[*s1][z_count]    = Output_DcV[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);

                FloatM          ll_mod    =  current_voltage - (current_voltage*0.05);
                FloatM          hl_mod    =  current_voltage + (current_voltage*0.05);
                FloatM          llerr_mod = -(current_voltage*0.05);
                FloatM          hlerr_mod =  (current_voltage*0.05);
                FloatM          llp_mod   =  (current_power - 1.0);
                FloatM          hlp_mod   =  (current_power + 1.0);
                FloatM          llperr_mod=  (- 1.0);
                FloatM          hlperr_mod=  (+ 1.0);
                FloatM          lldc_mod  =  (- 2.0mV);
                FloatM          hldc_mod  =  (+ 2.0mV);
                if (source_dc)
                {
                                lldc_mod  =  ll_mod;
                                hldc_mod  =  hl_mod;
                }
                TestResult |= DLOG.Value( DIG, Output_V,      ll_mod,     hl_mod,       "V",   comment_v     , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+1);
                TestResult |= DLOG.Value( DIG, Output_VErr,   llerr_mod,  hlerr_mod,    "V",   comment_v_err , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+2);
                TestResult |= DLOG.Value( DIG, Output_DcV,    lldc_mod,   hldc_mod,     "V",   comment_dc    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+3);
                TestResult |= DLOG.Value( DIG, Output_Pwr,    llp_mod,    hlp_mod,      "dBm", comment       , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+4);
                TestResult |= DLOG.Value( DIG, Output_PwrErr, llperr_mod, hlperr_mod,   "dB",  comment_err   , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+5);

                z_count++;  // Spur 126.258176MHz
            }
        }

        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
        std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
        std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
        printf("SRC Spec Freq: %f     Level: %f\n", double(test_frequency_off), double(test_power_off));

        switch (MeasurementType)
        {
            case PowerMeter:
                Output_PwrOff  = meter.MeasurePowerDbm  ( test_frequency_off_awg   , 10.0dBm );
                comment_off    = "URF_Driver_NhAwgCw_MeasAwg_Disconnect_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                DLOG.Value(Output_PwrOff,  -100.0dBm, -40.0dBm, "dBm", comment_off,       test_bin, test_failed, start_num + (i_mul*1)+(j_mul*1)+3);
                break;
            case SpectrumAnalyzer_1:
                break;
            case NightHawkRF:
                break;

            case NightHawkDIG:
                break;

            default:
                break;
        }          
    }
    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+"_"+testerOs2+"_";
    
    if (source_dc)
    {

        switch (MeasurementType)
        {
            case DmmMeter:
                DataFile+=  "_"+SerialNumber+"_06_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
            case NightHawkDIG:
                DataFile+=  "_"+SerialNumber+"_07_AwgOutputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
                break;
        }          
    }
    else
    {
        DataFile+=  "_"+SerialNumber+"_08_AwgOutputVoltageAC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    
    DataFile+=  (CONV.FloatToString((start_voltage)))+"dBm_to_"+CONV.FloatToString((stop_voltage))+"dBm_Step"+CONV.FloatToString(FloatS(voltage_res))+"dB_";
    DataFile+=  StringS(testertemp)+"_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dBm";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Pwr";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhAwgPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Error";
    PLOT.Basic( "NhAwgPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "Vp";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_V";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "SpecAnData",   MeasDataVAll,      my_config );
    PLOT.Basic( "NhAwgPortVSweep",      "SourcePowerFrequency",     "ExpectedData", IdealDataVAll,     my_config );
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_VError";
    PLOT.Basic( "NhAwgPortVSweepError", "SourcePowerError",         "LinSpecAn",    MeasDataVErrorAll, my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "V";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_DC";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhAwgPortVSweepDC",    "SourcePowerFrequency",     "SpecAnData",   MeasDataVDcAll,      my_config );

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case DmmMeter:
            DataFile+= "_DMM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case MDO_Oscilloscope:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_MDO_OSC";
            break;

        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            time_domain_meas = nh_bbi_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  time_domain_meas, my_config );
            }

            my_config.plotconfig.Title 	       = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	   = 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		     = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            DataFile+= "_NHRF";
            break; 
        case NightHawkDIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (false)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_NHDIG";
            break;

        case NightHawkDIG_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigDDCTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            time_domain_meas = nh_bbi_loaded_waveform;
            my_config.plotconfig.Title 	        = "NhSrcAwgTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            if (true)
            {
                PLOT.Basic( "NhAwgLoadWavform1", "AwgLoadTimeWaveform",      "AwTimeWaveform",  nh_bbi_loaded_waveform, my_config );
            }

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
         // PLOT.Basic( "NhDigFreqDDCCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
            DataFile+= "_NHDIG_DDC";
            break;
            
        default:
            break;
    }          

//  NHMISCRF.SaveMeasDataFile4  ( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    NHMISCRF.SaveMeasDataFile4_2( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    printf(DataFile+"\n");
    
    return(TestResult);
}


TMResultM CalibrateDigPortSimul ( PinM DIG , MeasureMethodType_ext MeasurementType, BoolS DSP_50Ohm_CONN, FloatS range_voltage , FloatS start_voltage , FloatS stop_voltage, UnsignedS numpointsv, BoolS source_dc  )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_off     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment_v_err   = "NightHawk_Verify_Program";
    StringS         comment_dc      = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_awg_setup        = "NhSourceAwgDig"; 
    static StringS  source_dig_setup        = "NhSourceDig"; 
    PinM            AWG = "NhLoopAWG";

    UnsignedS       num_points_v        = numpointsv +1;
    int             start_num           = 10000000;
    double          voltage_res;

    FloatS          current_frequency;
    FloatS          current_voltage;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    FloatS1D        data;
    FloatS1D        data2;
    FloatM          voltage_meas;
    FloatM          power_meas;
    FloatM          calc_voltage_meas;
    FloatS          DigRange;
    FloatS          SamRate;                             
    FloatS          SamSize;                             
    UnsignedM       SamSizeM;                             
    FloatM1D        time_domain_meas;
    FloatM1D        freq_domain_meas;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    StringS         id;
    IntS            mdo_sample;
    
    CalDmm          dmm_meter;
    NhPowerMeter    meter;
    TekMdo4000      mdo_osc;

    switch (MeasurementType)
    {
        case DmmMeter:
            dmm_meter.InitMeter();
            break;
        case SignalGenerator:
            GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
            break;
        default:
            break;
    }          

    if ( numpointsv == 1 )
    {
        num_points_v = num_points_v -1;   
    }

    if  ( num_points_v < 2 )
    {
        voltage_res = 0.;
    }
    else
    {
        voltage_res    = ( stop_voltage - start_voltage ) / double(num_points_v-1);
    }

    StringS testername = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/FreqCal.NightHawkCTListDigRev1.CableCF_SN",        freq_list,     Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListDigRev1.0dBm.CableCF_SN",    cal_factor1,   Ascii);
    IntS        number_freq     = freq_list.GetSize();
    IntS        number_factors  = cal_factor1.GetSize();
 // number_freq                 = 1;

    if (source_dc)
    {
        number_freq     = 1;
        freq_list[0]    = 10.0MHz;
        freq_list[0]    = 40MHz;    //40nS 5.0Gs/s
        freq_list[0]    = 100kHz;   // 2mS 500ks/S
        freq_list[0]    = 1MHz;     // 2mS 500ks/S
    }

    for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
    {        
      printf("Calibration Frequency %d :  %f MHz\n", int(freq_num),  double((freq_list[freq_num])/1MHz));
    }

    SamRate         = 104.8576MHz;  // AWG_CW_SAMPLE_RATE                          
    SamSizeM        = 1048576;      // AWG_CW_WAVEFORM_SIZE                       
    SamSize         = (double)SamSizeM[SITE_1];                                                  

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_V;
    FloatM          Output_VRms;
    FloatM          Output_DcV;
    FloatM          Output_VOff;
    FloatM          Output_VErr;
    FloatM          Output_Pwr;
    FloatM          Output_PwrOff;
    FloatM          Output_PwrErr;
    IntS            PLOT1_Return;
    IntS            PLOT2_Return;
    FloatM2D        TempDataAll             (6, number_freq*num_points_v);
    FloatM1D        FreqDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        IdealDataVAll           (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVAll            (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVErrorAll       (number_freq*num_points_v);  // Fundmental Meas 1
    FloatM1D        MeasDataVDcAll          (number_freq*num_points_v);  // Fundmental Meas 1
    FloatS1D        nh_bbi_waveform;
    FloatS1D        nh_bbi_loaded_waveform;
    int             ReturnSiteVal;
    Sites           used_sites;
    FloatS          dmm_meas;
    std::string     junk_string;
    std::string     junk_string2;
 
    DSP.Initialize(AWG);
 // RF.Initialize();
    DSP.DeleteAllWaveforms();

    StringS HeadType        = SYS.GetTestHeadType();
    FloatS  MeasureVFactor ;
    FloatS  MeasurePFactor ;
    if ( HeadType == "DMD" ) 
    {
        MeasureVFactor = 2.0;
        MeasurePFactor = 6.0;
    }
    else
    {
        switch (MeasurementType)
        {
            case DmmMeter:
                used_sites = SITE_3;
                RunTime.SetActiveSites(used_sites);        
                break;
            case SignalGenerator:
//                used_sites = SITE_1;
//                RunTime.SetActiveSites(used_sites);        
                break;
            default:
                break;
        }
        MeasureVFactor = 1.0;    
        MeasurePFactor = 0.0;    
    }

    switch (MeasurementType)
    {
        case SignalGenerator:
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/SrcCal.NightHawkCTListDigRev1.0dBm.CableCF_SN",                cal_factor1,   Ascii);
            break;
        case NightHawkRF:
            break;
        case NightHawkAWG:
            break;
        default:
            break;
    }             

    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = %d\n", int(*s1), int(*s1));
        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        printf("Total Number of Calibration Calfactors:  %d\n",  int(number_factors));

        switch (MeasurementType)
        {
            case NightHawkRF:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Loopback cable to Port NHRF_1. Press OK when ready\n");
                break;
            case SignalGenerator:
                ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Port NHDIG_"+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
                break;
            default:
                break;
        }          
        
        z       = 0;
        z_count = z;

        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {        
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int v_num = 1 ; v_num <=  num_points_v ; v_num++ )
            {
                printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
                current_voltage = start_voltage + ((v_num-1)*(voltage_res));
                current_power   = CONV.VoltsTodBm ((current_voltage/(MATH.Sqrt(2))), 50.0);
                printf("Voltage Number: %u     Test Voltage = %f\n", (v_num), double(current_voltage));

                comment         = "URF_Driver_NhDigCw_MeasPower_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_err     = "URF_Driver_NhDigCw_MeasPowerEr_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_v       = "URF_Driver_NhDigCw_MeasPeakVoltage_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_v_err   = "URF_Driver_NhDigCw_MeasPeakVoltageEr_"   +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                comment_dc      = "URF_Driver_NhDigCw_MeasDcOffset_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "V";
                start_num       = 10000000;                             

                IntS cal_factor_num = 0;
                switch (MeasurementType)
                {
                    case DmmMeter:
                        break;
                    case SignalGenerator:   
                        if ( current_frequency < 0.1MHz)
                        {
                            current_frequency  = 0.1MHz;
                        }
                        cal_factor_num = ((freq_num)*(num_points_v)+(v_num-1));
                        printf("CalfactorNum: %u     Test Voltage = %f\n", int(cal_factor_num), double(cal_factor1[cal_factor_num]));
                        gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 1 );
                        junk_string                 = std::string (CONV.FloatToString(FloatS(current_power+cal_factor1[cal_factor_num])));
                        gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                        junk_string2                = std::string (CONV.FloatToString(FloatS(current_frequency/1Hz)));
                        gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                        TIME.Wait(5ms);
                        break;
               }          

                FloatS   meas_range = 10dBm;                
                DigRange            = 0.3V;
                DigRange            = range_voltage;
                time_domain_meas.Resize(SamSize);
                freq_domain_meas.Resize(SamSize/2+1);
                NHBBDIG.NhBbDigMsrCW                ( DIG, DSP_50Ohm_CONN , current_frequency, SamRate, SamSizeM, DigRange, source_dc, NhMeasDspUtpAve, RF_AVERAGE_UTP, dsp_wait_Time, voltage_meas, power_meas, time_domain_meas, freq_domain_meas, source_dig_setup );

                switch (MeasurementType)
                {
                    case DmmMeter:
                        dmm_meas            = dmm_meter.MeasureV( 10 );
                        if (DSP_50Ohm_CONN)
                        {
                            dmm_meas        = dmm_meas/2;
                        }
                        else
                        {
                            dmm_meas        = dmm_meas;
                        }
                        Output_V[*s1]       = dmm_meas;
                        Output_VRms[*s1]    = Output_V[*s1]/(MATH.Sqrt(2));
                        Output_Pwr[*s1]     = CONV.VoltsTodBm (Output_VRms[*s1], 50.0); 
                        Output_DcV[*s1]     = Output_V[*s1];
                        printf("DMM Voltage Measure: %u     Test Voltage = %f\n", (v_num), double(dmm_meas));
                        break;

                    default:
                        Output_V[*s1]       = (voltage_meas[*s1]*(MATH.Sqrt(2)))*MeasureVFactor;
                        Output_Pwr[*s1]     = power_meas[*s1]+MeasurePFactor; 
                        Output_DcV[*s1]     = MATH.Average( time_domain_meas[*s1] )*MeasureVFactor;
                        break;
                }

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1[*s1]           = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4[*s1]           = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                       	          RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        , temp2 );
                Output_Pwr_Temp5[*s1]           = temp1;
                Output_Pwr_Temp6[*s1]           = temp2;
                
                Output_VErr[*s1]                = (Output_V[*s1]) - current_voltage;                
                Output_PwrErr[*s1]              = Output_Pwr[*s1] - current_power;                

                FreqDataAll[*s1][z_count]       = current_frequency;                                       
                IdealDataAll[*s1][z_count]      = current_power;
                IdealDataVAll[*s1][z_count]     = current_voltage;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                MeasDataVAll[*s1][z_count]      = Output_V[*s1];
                MeasDataVErrorAll[*s1][z_count] = Output_VErr[*s1];
                MeasDataVDcAll[*s1][z_count]    = Output_DcV[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;

                FloatM          ll_mod    =  current_voltage - (current_voltage*0.20);
                FloatM          hl_mod    =  current_voltage + (current_voltage*0.20);
                FloatM          llerr_mod = -(current_voltage*0.20);
                FloatM          hlerr_mod =  (current_voltage*0.20);
                FloatM          llp_mod   =  (current_power - 3.0);
                FloatM          hlp_mod   =  (current_power + 3.0);
                FloatM          llperr_mod=  (- 3.0);
                FloatM          hlperr_mod=  (+ 3.0);
                FloatM          lldc_mod  =  (- 20.0mV);
                FloatM          hldc_mod  =  (+ 20.0mV);
                if (source_dc)
                {
                                lldc_mod  =  ll_mod;
                                hldc_mod  =  hl_mod;
                }
                TestResult |= DLOG.Value( AWG, Output_V,      ll_mod,     hl_mod,       "V",   comment_v     , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+1);
                TestResult |= DLOG.Value( AWG, Output_VErr,   llerr_mod,  hlerr_mod,    "V",   comment_v_err , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+2);
                TestResult |= DLOG.Value( AWG, Output_DcV,    lldc_mod,   hldc_mod,     "V",   comment_dc    , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+3);
                TestResult |= DLOG.Value( AWG, Output_Pwr,    llp_mod,    hlp_mod,      "dBm", comment       , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+4);
                TestResult |= DLOG.Value( AWG, Output_PwrErr, llperr_mod, hlperr_mod,   "dB",  comment_err   , UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*v_num)+5);
                z_count++; 
            }
        }

        switch (MeasurementType)
        {
            case SignalGenerator:
                junk_string                 = std::string (CONV.FloatToString(FloatS(test_power_off)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                junk_string2                = std::string (CONV.FloatToString(FloatS(test_frequency_off/1Hz)));
                gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 0 );
                break;
            case NightHawkRF:
                break;
            default:
                break;
        }          
    }
    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+"_"+testerOs2+"_";
    
    if (source_dc)
    {
        DataFile+=  "_"+SerialNumber+"_09_DIGInputVoltageDC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    else
    {
        DataFile+=  "_"+SerialNumber+"_09_DIGIntputVoltageAC_Tests_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    
    DataFile+=  (CONV.FloatToString((start_voltage)))+"dBm_to_"+CONV.FloatToString((stop_voltage))+"dBm_Step"+CONV.FloatToString(FloatS(voltage_res))+"dB_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dBm";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_Pwr";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
 // my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
    PLOT.Basic( "NhDigPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhDigPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
    my_config.plotconfig.Title 	        = "NhDigPortLevel_Error";
    PLOT.Basic( "NhDigPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "Vp";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgPortLevel_V";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhDigPortVSweep",      "SourcePowerFrequency",     "SpecAnData",   MeasDataVAll,      my_config );
    PLOT.Basic( "NhDigPortVSweep",      "SourcePowerFrequency",     "ExpectedData", IdealDataVAll,     my_config );
    my_config.plotconfig.Title 	        = "NhDigPortLevel_VError";
    PLOT.Basic( "NhDigPortVSweepError", "SourcePowerError",         "LinSpecAn",    MeasDataVErrorAll, my_config );

    my_config.xaxisconfig.Label 		   = "VoltageStep";
    my_config.xaxisconfig.Units 		   = ""; 
    my_config.xaxisconfig.Multiplier 	 = MATH.Abs(voltage_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "V";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhDigPortLevel_DC";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_BOT_RIGHT;
    PLOT.Basic( "NhDigPortVSweepDC",    "SourcePowerFrequency",     "SpecAnData",   MeasDataVDcAll,      my_config );

    switch (MeasurementType)
    {
        case DmmMeter:
            DataFile+= "_DMM";
            break;
        case SignalGenerator:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas,  my_config );

            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Units 		   = ""; 
            my_config.xaxisconfig.Offset 	     = 0;
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "dBm";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	       = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",     "DigFreqBBWaveform", freq_domain_meas,  my_config );

            DataFile+= "_NHDIG";
            break;
        default:
            break;
    }          

    NHMISCRF.SaveMeasDataFile4  ( NhBoxDetails, FreqDataAll, IdealDataAll, MeasDataAll, MeasDataErrorAll, IdealDataVAll, MeasDataVAll, MeasDataVErrorAll, MeasDataVDcAll, DataFile );
    printf(DataFile+"\n");
    
    return(TestResult);
}

TMResultM CalibrateSrcBBOffsetPort ( PinM SRC , MeasureMethodType_ext MeasurementType , RFPerformanceS RF_Performance , FloatS test_power, FloatS start_bb_freq , FloatS stop_bb_freq, FloatS measure_if_freq, UnsignedS numpointsp , BoolS SinglePort, BoolS meas_all , BoolS shift_lo , BoolS single_freq , IntS test_sequence )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_cw_setup     ="CwSoure"; 
    static StringS  source_off_setup    ="CwSourceOff"; 
    static StringS  measure_rf_setup    ="CwMeasure"; 

    static StringS  comment_skew    = "NightHawk_Verify_Program";
    static StringS  comment_usb     = "NightHawk_Verify_Program";
    static StringS  comment_car     = "NightHawk_Verify_Program";
    static StringS  comment_lsb     = "NightHawk_Verify_Program";
    static StringS  comment_sb      = "NightHawk_Verify_Program";
    static StringS  comment_cs      = "NightHawk_Verify_Program";

    PinM            MSR = "NhLoopRF";

    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_off_setup );
        RF.DefineSetup  ( measure_rf_setup,    MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_rf_setup );
        firstRun = false;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = 10000000;
    double          bb_res;

    FloatS          test_frequency;
    FloatS          current_frequency;
    FloatS          current_bb_frequency;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;


    NhPowerMeter    meter;
    GpibSpecAn      SpecAnalyzer;

    switch (MeasurementType)
    {
        case PowerMeter:

            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;

        default:
            break;
    }          

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        bb_res = 0.;
    }
    else
    {
        bb_res    = ( stop_bb_freq - start_bb_freq ) / double(num_points_p-1);
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt" ,                 freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN", cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    freq_list[44]     = 3.450GHz;
    freq_list[46]     = 3.555GHz;
    freq_list[50]     = 4.405GHz;
    freq_list[52]     = 4.956GHz;
    freq_list[55]     = 5.652GHz;
    freq_list[56]     = 5.850GHz;

    if (single_freq)
    {
        number_freq     = 2;
        freq_list[0]    = 2.435GHz;
        freq_list[1]    = 4.201GHz;
        cal_factor1[0]  = cal_factor1[0];
        cal_factor1[1]  = cal_factor1[0];
    }

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_Pwr_l;
    FloatM          Output_Pwr_c;
    FloatM          Output_Pwr_u;
    FloatM          Output_Pwr_cs;
    FloatM          Output_Pwr_ss;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_l           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_c           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_u           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_ss          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_cs          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1

    FloatM          power_meas;
    FloatM          calc_power_meas;
    FloatM1D        time_domain_meas(AWG_CW_WAVEFORM_SIZE);
    FloatM1D        freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl       (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl       (Cpl_Sample_Size);
    FloatS1D        MHz_waveformI;
    FloatS1D        MHz_waveformQ;
    UnsignedM       loop_count  = 0;
    Sites            used_sites;

    if (SinglePort)
    {
     // used_sites = SITE_1 + SITE_3;
        used_sites = SITE_1;
        RunTime.SetActiveSites(used_sites);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {
//            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int bb_num = 1 ; bb_num <=  num_points_p ; bb_num++ )
            {
                current_power           = test_power;
                current_bb_frequency    = start_bb_freq + ((bb_num-1)*(bb_res));
                
                if ( current_frequency <= 299MHz ) 
                {
                    current_power = current_power - 10.0dB;
                }
                
//                printf("BB Number: %u     Test Power = %f\n", (bb_num), double(current_bb_frequency));

                 FloatS offset_freq_bounds (0.0);  // We will use this to avoid going over the edge of a cal band
                 
                 if ( current_frequency == 76MHz )
                    offset_freq_bounds = 2MHz;

                 if ( current_frequency == 110MHz )
                    offset_freq_bounds = -2MHz;                 

                 if ( current_frequency == 300MHz )
                    offset_freq_bounds = 2MHz;                 

                 if ( current_frequency == 2700MHz )
                    offset_freq_bounds = -2MHz;                 

                 if ( current_frequency == 3400MHz )
                    offset_freq_bounds = 2MHz;                 

                 if ( current_frequency == 3600MHz )
                    offset_freq_bounds = -2MHz;                 

                 if ( current_frequency == 4200MHz )
                    offset_freq_bounds = 2MHz;                 

                 if ( current_frequency == 6000MHz )
                    offset_freq_bounds = -2MHz;                 
                 
                 current_frequency = current_frequency + offset_freq_bounds;
                 
                 if (shift_lo)
                 {
                    test_frequency          = current_frequency;
                 }
                 else
                 {
                    test_frequency          = current_frequency + current_bb_frequency;
                 }

                comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_usb     = "URF_Driver_NhSrcCw_MeasNh_usb_"        +CONV.FloatToString((test_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_car     = "URF_Driver_NhSrcCw_MeasNh_car_"        +CONV.FloatToString((test_frequency-current_bb_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_lsb     = "URF_Driver_NhSrcCw_MeasNh_lsb_"        +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_sb      = "URF_Driver_NhSrcCw_MeasNh_ssbs_"       +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_cs      = "URF_Driver_NhSrcCw_MeasNh_css_"        +CONV.FloatToString(((test_frequency-current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";

                start_num       = 10000000;
                             
                FloatS1D    MHz_waveformI;
                FloatS1D    MHz_waveformQ;
                UnsignedM   loop_count  = 0;

                NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, current_bb_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_Performance , current_power , rf_wait_Time, shift_lo, source_cw_setup );                
                TIME.Wait(5ms);

                FloatS  meas_range = 10dBm;                

                switch (MeasurementType)
                {
                    case PowerMeter:
                        Output_Pwr[*s1]     = meter.MeasurePowerDbm         ( test_frequency   , current_power + 3.0 );
                     // NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_Time, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_setup);
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = meter.MeasurePowerDbm     ( test_frequency   , current_power + 3.0 );
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn      ( test_frequency   , meas_range , 1);
                        Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn  ( test_frequency   , meas_range );
                            Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        }

                        break;
                    case NightHawkRF:
                        NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR        , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                     // NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_LINEARITY  , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                        Output_Pwr[*s1]             = calc_power_meas[*s1];
                        break;

                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        , temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                if (meas_all)
                {
                    switch (MeasurementType)
                    {
                        case SpectrumAnalyzer_1:
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 1);
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 1);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 1);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 0);
                            TIME.Wait(50ms);
                            break;

                        case NightHawkRF:
                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency - ( 2*current_bb_frequency), measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_l[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency -     current_bb_frequency , measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_c[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency                            , measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_u[*s1]          = calc_power_meas[*s1];
                            break;

                        default:
                            break;
                    }          
                    MeasDataAll_l[*s1][z_count] = Output_Pwr_l[*s1];
                    MeasDataAll_c[*s1][z_count] = Output_Pwr_c[*s1];
                    MeasDataAll_u[*s1][z_count] = Output_Pwr_u[*s1];
                    Output_Pwr_ss[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_l[*s1];
                    Output_Pwr_cs[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_c[*s1];
                    MeasDataAll_ss[*s1][z_count] = Output_Pwr_ss[*s1];
                    MeasDataAll_cs[*s1][z_count] = Output_Pwr_cs[*s1];                        
                }
                
                Output_PwrErr[*s1]  = Output_Pwr[*s1] - current_power;                
//                printf("PortCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_Pwr[*s1]), double(Output_PwrErr[*s1]));

                FreqDataAll[*s1][z_count]       = test_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);

                FloatM          ll_mod =    current_power - 2.;
                FloatM          hl_mod =    current_power + 2.;
                FloatM          llerr_mod = -2.;
                FloatM          hlerr_mod =  2.;
 
                if (current_frequency < 300.00MHz )
                {
                    ll_mod =    current_power - 4.;
                    hl_mod =    current_power + 4.;
                    llerr_mod = -4.;
                    hlerr_mod =  4.;                
                }
 
                TestResult |= DLOG.Value( MSR, Output_Pwr,    ll_mod   , hl_mod   , "dBm", comment,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+1);
                TestResult |= DLOG.Value( MSR, Output_PwrErr, llerr_mod, hlerr_mod, "dB",  comment_err,  UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+2);
                if (meas_all)
                {                
                    TestResult |= DLOG.Value( MSR, Output_Pwr_l,  -120.0,     -20.0,    "dBm", comment_lsb,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+3);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_c,  -120.0,     -20.0,    "dBm", comment_car,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+4);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_u,  ll_mod,     hl_mod,   "dBm", comment_usb,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+5);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_ss, 10.0,       120.0,    "dBm", comment_sb,       UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+6);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_cs, 10.0,       120.0,    "dBm", comment_cs,       UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+7);
               }           
                z_count++;
            }
        }
        NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, source_off_setup);
        RF.Terminate(SRC);
    }

    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);


    StringS verify_path = TestProg.GetDirectory();
    verify_path         = verify_path + "../NIghtHawkVerify_Data/";
    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";


    if (  RF_Performance ==  RF_PERFORMANCE_HIGH_SNR )
    {
        DataFile+= "_"+SerialNumber+"_11_"+CONV.IntToString(test_sequence)+"_ModulationCWLoopback_HighSNR_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    else
    {
        DataFile+= "_"+SerialNumber+"_11_"+CONV.IntToString(test_sequence)+"_ModulationCWLoopback_HighLIN_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }

    DataFile+= (CONV.FloatToString((start_bb_freq)/1MHz))+"MHz_to_"+CONV.FloatToString((stop_bb_freq)/1MHz)+"MHz_Step"+CONV.FloatToString(FloatS(bb_res))+"MHz_";
    DataFile+= (CONV.FloatToString((current_power)))+"dBm_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case NightHawkRF:
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    NHMISCRF.SaveMeasDataFile3  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , MeasDataAll_u, MeasDataAll_c, MeasDataAll_l, MeasDataAll_cs, MeasDataAll_ss, TempDataAll , DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*bb_res);
    my_config.xaxisconfig.Offset 	      = start_bb_freq;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Error";
    PLOT.Basic( "NhSrcPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    if ( meas_all )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll_u,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll_c,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll_l,        my_config );

        my_config.plotconfig.Title 	   = "NhSrcModCWMsrSuppression";
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhCarSup",     MeasDataAll_cs,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhSS_Sup",     MeasDataAll_ss,        my_config );
    }

    switch (MeasurementType)
    {
        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            DataFile+= "_NH";
            break;

        case NightHawkRF_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
    
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

     return(TestResult);
   
}

TMResultM CalibrateSrcBBOffsetPort_Trig ( PinM SRC , MeasureMethodType_ext MeasurementType , RFPerformanceS RF_Performance , FloatS test_power, IntS trigger_type, FloatS trigger_level, FloatS start_bb_freq , FloatS stop_bb_freq, FloatS measure_if_freq, UnsignedS numpointsp , BoolS SinglePort, BoolS meas_all , BoolS shift_lo , BoolS single_freq , IntS test_sequence )
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_cw_setup     ="CwSoure"; 
    static StringS  source_off_setup    ="CwSourceOff"; 
    static StringS  measure_rf_setup    ="CwMeasure"; 

    static StringS  comment_skew    = "NightHawk_Verify_Program";
    static StringS  comment_usb     = "NightHawk_Verify_Program";
    static StringS  comment_car     = "NightHawk_Verify_Program";
    static StringS  comment_lsb     = "NightHawk_Verify_Program";
    static StringS  comment_sb      = "NightHawk_Verify_Program";
    static StringS  comment_cs      = "NightHawk_Verify_Program";

    PinM            MSR = "NhLoopRF";

    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_off_setup );
        RF.DefineSetup  ( measure_rf_setup,    MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_rf_setup );
        firstRun = false;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    int             start_num           = 10000000;
    double          bb_res;

    FloatS          test_frequency;
    FloatS          current_frequency;
    FloatS          current_bb_frequency;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;


    NhPowerMeter    meter;
    GpibSpecAn      SpecAnalyzer;

    switch (MeasurementType)
    {
        case PowerMeter:

            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;

        default:
            break;
    }          

    if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }

    if  ( num_points_p < 2 )
    {
        bb_res = 0.;
    }
    else
    {
        bb_res    = ( stop_bb_freq - start_bb_freq ) / double(num_points_p-1);
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt" ,                 freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN", cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    freq_list[44]     = 3.450GHz;
    freq_list[46]     = 3.555GHz;
    freq_list[50]     = 4.405GHz;
    freq_list[52]     = 4.956GHz;
    freq_list[55]     = 5.652GHz;
    freq_list[56]     = 5.850GHz;

    if (single_freq)
    {
        number_freq     = 2;
        freq_list[0]    = 2.435GHz;
        freq_list[1]    = 4.201GHz;
        cal_factor1[0]  = cal_factor1[0];
        cal_factor1[1]  = cal_factor1[0];
    }
        number_freq     = 1;

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_Pwr_l;
    FloatM          Output_Pwr_c;
    FloatM          Output_Pwr_u;
    FloatM          Output_Pwr_cs;
    FloatM          Output_Pwr_ss;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_l           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_c           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_u           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_ss          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_cs          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1

    FloatM          power_meas;
    FloatM          calc_power_meas;
    FloatM1D        time_domain_meas(AWG_CW_WAVEFORM_SIZE);
    FloatM1D        freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl       (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl       (Cpl_Sample_Size);
    FloatS1D        MHz_waveformI;
    FloatS1D        MHz_waveformQ;
    UnsignedM       loop_count  = 0;
    Sites            used_sites;

    if (SinglePort)
    {
     // used_sites = SITE_1 + SITE_3;
        used_sites = SITE_1;
        RunTime.SetActiveSites(used_sites);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int bb_num = 1 ; bb_num <=  num_points_p ; bb_num++ )
            {
                current_power           = test_power;
                current_bb_frequency    = start_bb_freq + ((bb_num-1)*(bb_res));
                
                if ( current_frequency <= 299MHz ) 
                {
                    current_power = current_power - 10.0dB;
                }
                
//                printf("BB Number: %u     Test Power = %f\n", (bb_num), double(current_bb_frequency));

                 if (shift_lo)
                 {
                    test_frequency          = current_frequency;
                 }
                 else
                 {
                    test_frequency          = current_frequency + current_bb_frequency;
                 }

                comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_usb     = "URF_Driver_NhSrcCw_MeasNh_usb_"        +CONV.FloatToString((test_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_car     = "URF_Driver_NhSrcCw_MeasNh_car_"        +CONV.FloatToString((test_frequency-current_bb_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_lsb     = "URF_Driver_NhSrcCw_MeasNh_lsb_"        +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_sb      = "URF_Driver_NhSrcCw_MeasNh_ssbs_"       +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_cs      = "URF_Driver_NhSrcCw_MeasNh_css_"        +CONV.FloatToString(((test_frequency-current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";

                start_num       = 10000000;
                             
                FloatS1D    MHz_waveformI;
                FloatS1D    MHz_waveformQ;
                UnsignedM   loop_count  = 0;

                NHSRCMOD.NhRfSrcModCw_Pulse   (SRC, current_frequency, current_bb_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_Performance , current_power , rf_wait_Time, shift_lo, source_cw_setup );                
                TIME.Wait(5ms);

                FloatS  meas_range = 10dBm;                

                switch (MeasurementType)
                {
                    case PowerMeter:
                        Output_Pwr[*s1]     = meter.MeasurePowerDbm         ( test_frequency   , current_power + 3.0 );
                     // NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_Time, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_setup);
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = meter.MeasurePowerDbm     ( test_frequency   , current_power + 3.0 );
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn      ( test_frequency   , meas_range , 1);
                        Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn  ( test_frequency   , meas_range );
                            Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        }

                        break;
                    case NightHawkRF:
                        NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR        , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                     // NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_LINEARITY  , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                        Output_Pwr[*s1]             = calc_power_meas[*s1];
                        break;

                    case NightHawkRF_TRIG:
                        NHMSRCW.NhRFMsrCWDdc_IfResBW_Trig ( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, trigger_type, trigger_level, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR        , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                     // NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency, measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_LINEARITY  , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                        Output_Pwr[*s1]             = calc_power_meas[*s1];
                        break;

                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        , temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                if (meas_all)
                {
                    switch (MeasurementType)
                    {
                        case SpectrumAnalyzer_1:
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 1);
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 1);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 1);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 0);
                            TIME.Wait(50ms);
                            break;

                        case NightHawkRF:
                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency - ( 2*current_bb_frequency), measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_l[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency -     current_bb_frequency , measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_c[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency                            , measure_if_freq, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_u[*s1]          = calc_power_meas[*s1];
                            break;

                        default:
                            break;
                    }          
                    MeasDataAll_l[*s1][z_count] = Output_Pwr_l[*s1];
                    MeasDataAll_c[*s1][z_count] = Output_Pwr_c[*s1];
                    MeasDataAll_u[*s1][z_count] = Output_Pwr_u[*s1];
                    Output_Pwr_ss[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_l[*s1];
                    Output_Pwr_cs[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_c[*s1];
                    MeasDataAll_ss[*s1][z_count] = Output_Pwr_ss[*s1];
                    MeasDataAll_cs[*s1][z_count] = Output_Pwr_cs[*s1];                        
                }
                
                Output_PwrErr[*s1]  = Output_Pwr[*s1] - current_power;                
                printf("PortCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_Pwr[*s1]), double(Output_PwrErr[*s1]));

                FreqDataAll[*s1][z_count]       = test_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);

                FloatM          ll_mod =    current_power - 2.;
                FloatM          hl_mod =    current_power + 2.;
                FloatM          llerr_mod = -2.;
                FloatM          hlerr_mod =  2.;
 
                if (current_frequency < 300.00MHz )
                {
                    ll_mod =    current_power - 4.;
                    hl_mod =    current_power + 4.;
                    llerr_mod = -4.;
                    hlerr_mod =  4.;                
                }
 
                TestResult |= DLOG.Value( MSR, Output_Pwr,    ll_mod   , hl_mod   , "dBm", comment,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+1);
                TestResult |= DLOG.Value( MSR, Output_PwrErr, llerr_mod, hlerr_mod, "dB",  comment_err,  UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+2);
                if (meas_all)
                {                
                    TestResult |= DLOG.Value( MSR, Output_Pwr_l,  -120.0,     -20.0,    "dBm", comment_lsb,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+3);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_c,  -120.0,     -20.0,    "dBm", comment_car,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+4);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_u,  ll_mod,     hl_mod,   "dBm", comment_usb,      UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+5);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_ss, 10.0,       120.0,    "dBm", comment_sb,       UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+6);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_cs, 10.0,       120.0,    "dBm", comment_cs,       UTL_VOID, TestFailed, start_num + (i_mul*test_sequence)+(j_mul*freq_num)+(z_mul*bb_num)+7);
               }           
                z_count++;
            }
        }
        NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, source_off_setup);
        RF.Terminate(SRC);
    }

    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);


    StringS verify_path = TestProg.GetDirectory();
    verify_path         = verify_path + "../NIghtHawkVerify_Data/";
    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";


    if (  RF_Performance ==  RF_PERFORMANCE_HIGH_SNR )
    {
        DataFile+= "_"+SerialNumber+"_11_"+CONV.IntToString(test_sequence)+"_ModulationCWLoopback_HighSNR_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }
    else
    {
        DataFile+= "_"+SerialNumber+"_11_"+CONV.IntToString(test_sequence)+"_ModulationCWLoopback_HighLIN_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    }

    DataFile+= (CONV.FloatToString((start_bb_freq)/1MHz))+"MHz_to_"+CONV.FloatToString((stop_bb_freq)/1MHz)+"MHz_Step"+CONV.FloatToString(FloatS(bb_res))+"MHz_";
    DataFile+= (CONV.FloatToString((current_power)))+"dBm_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case NightHawkRF:
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    NHMISCRF.SaveMeasDataFile3  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , MeasDataAll_u, MeasDataAll_c, MeasDataAll_l, MeasDataAll_cs, MeasDataAll_ss, TempDataAll , DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*bb_res);
    my_config.xaxisconfig.Offset 	      = start_bb_freq;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Error";
    PLOT.Basic( "NhSrcPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    if ( meas_all )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll_u,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll_c,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll_l,        my_config );

        my_config.plotconfig.Title 	   = "NhSrcModCWMsrSuppression";
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhCarSup",     MeasDataAll_cs,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhSS_Sup",     MeasDataAll_ss,        my_config );
    }

    switch (MeasurementType)
    {
        case NightHawkRF_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            DataFile+= "_NH";
            break;

        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
    
            DataFile+= "_NH";
            break;

        case NightHawkRF_TRIG:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
    
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

     return(TestResult);
   
}

TMResultM CalibrateSrcBBOffsetPort_II ( PinM SRC , MeasureMethodType_ext MeasurementType , RFPerformanceS RF_Performance , FloatS test_power, FloatS start_bb_freq , FloatS stop_bb_freq, UnsignedS numpointsp , FloatS start_bb_if_freq , FloatS stop_bb_if_freq,  UnsignedS numpointsp2 , BoolS SinglePort, BoolS meas_all , BoolS shift_lo , BoolS single_freq , BoolS shift_source , BoolS source_siggen)
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

    RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;

    static StringS  source_cw_setup     ="CwSoure"; 
    static StringS  source_off_setup    ="CwSourceOff"; 
    static StringS  measure_rf_setup    ="CwMeasure"; 

    static StringS  comment_skew    = "NightHawk_Verify_Program";
    static StringS  comment_usb     = "NightHawk_Verify_Program";
    static StringS  comment_car     = "NightHawk_Verify_Program";
    static StringS  comment_lsb     = "NightHawk_Verify_Program";
    static StringS  comment_sb      = "NightHawk_Verify_Program";
    static StringS  comment_cs      = "NightHawk_Verify_Program";

    PinM            MSR = "NhLoopRF";

    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_off_setup );
        RF.DefineSetup  ( measure_rf_setup,    MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_rf_setup );
        firstRun = false;
    }

    UnsignedS       num_points_p        = numpointsp +1;
    UnsignedS       num_points_p2       = numpointsp2 +1;
    int             start_num           = 10000000;
    double          bb_res;

    FloatS          test_frequency;
    FloatS          current_frequency;
    FloatS          current_bb_frequency;
    FloatS          current_bb_if_frequency;
    FloatS          current_power;
    FloatS1D        freq_list;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        fundamental;
    FloatS1D        calfactor;
    FloatS1D        calfactor_ck;
    IntS            file_ok;
    IntS            i_count;
    unsigned        z , z_count;
    StringS         test_bin        = "Modulation_Verify_Fail";
    BoolM           test_failed     = false;


    NhPowerMeter    meter;
    GpibSpecAn      SpecAnalyzer;

    switch (MeasurementType)
    {
        case PowerMeter:

            break;
        case SpectrumAnalyzer_1:
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
            break;
        case NightHawkRF:
            break;

        default:
            break;
    }          

    if (shift_source)
    {
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
        else
        {
            num_points_p = num_points_p;
        }
    }
    else
    {
        if ( numpointsp2 == 1 )
        {
            num_points_p = num_points_p2 -1;   
        }
        else
        {
            num_points_p = num_points_p2;
        }
    }
    
    if  ( num_points_p < 2 )
    {
        bb_res = 0.;
    }
    else
    {
        if (shift_source)
        {
            bb_res    = ( stop_bb_freq - start_bb_freq ) / double(num_points_p-1);
        }
        else
        {
            bb_res    = ( stop_bb_if_freq - start_bb_if_freq ) / double(num_points_p-1);
        }
    }

    StringS testername      = SYS.GetTesterName();
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyList.txt" ,    freq_list,      Ascii);
    MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/"+testername+"/CableCal.CableCF_SN",   cal_factor1,    Ascii);
    IntS        number_freq = freq_list.GetSize();
    freq_list[44]     = 3.450GHz;
    freq_list[46]     = 3.555GHz;
    freq_list[50]     = 4.405GHz;
    freq_list[52]     = 4.956GHz;
    freq_list[55]     = 5.652GHz;
    freq_list[56]     = 5.850GHz;

    if (single_freq)
    {
        number_freq     = 2;
        freq_list[0]    = 2.435GHz;
        freq_list[1]    = 3.45GHz;
        cal_factor1[0]  = cal_factor1[0];
        cal_factor1[1]  = cal_factor1[0];
    }

    FloatM          Output_Pwr_Temp1;
    FloatM          Output_Pwr_Temp2;
    FloatM          Output_Pwr_Temp3;
    FloatM          Output_Pwr_Temp4;
    FloatM          Output_Pwr_Temp5;
    FloatM          Output_Pwr_Temp6;
    FloatM          Output_Pwr;
    FloatM          Output_Pwr_l;
    FloatM          Output_Pwr_c;
    FloatM          Output_Pwr_u;
    FloatM          Output_Pwr_cs;
    FloatM          Output_Pwr_ss;
    FloatM          Output_PwrErr;
    FloatM2D        TempDataAll             (6, number_freq*num_points_p);
    FloatM1D        FreqDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_l           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_c           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_u           (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_ss          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_cs          (number_freq*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (number_freq*num_points_p);  // Fundmental Meas 1

    FloatM          power_meas;
    FloatM          calc_power_meas;
    FloatM1D        time_domain_meas(AWG_CW_WAVEFORM_SIZE);
    FloatM1D        freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    FloatM1D        DigTimeDomain_cpl       (Cpl_Sample_Size_Complex);
    FloatM1D        DigFreqDomain_cpl       (Cpl_Sample_Size);
    FloatS1D        MHz_waveformI;
    FloatS1D        MHz_waveformQ;
    UnsignedM       loop_count  = 0;
    Sites            used_sites;

    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    if (SinglePort)
    {
     // used_sites = SITE_1 + SITE_3;
        used_sites = SITE_1;
        RunTime.SetActiveSites(used_sites);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        z       = 0;
        z_count = z;

        printf("Total Number of Calibration Frequencies: %d\n",  int(number_freq));
        for ( int freq_num = 0 ; freq_num <  number_freq; freq_num++)
        {
            printf("Calibration Frequency %d :  %f\n", int(freq_num),  double(freq_list[freq_num]));
            current_frequency    = freq_list[freq_num];
            PushBack(current_frequency,     cal_freq_list);

            for ( int bb_num = 1 ; bb_num <=  num_points_p ; bb_num++ )
            {
                current_power           = test_power;

                if (shift_source)
                {
                    current_bb_frequency        = start_bb_freq + ((bb_num-1)*(bb_res));
                    current_bb_if_frequency     = start_bb_if_freq;
                }
                else
                { 
                    current_bb_frequency        = start_bb_freq;
                    current_bb_if_frequency     = start_bb_if_freq + ((bb_num-1)*(bb_res));
                }
      
                if ( current_frequency <= 299MHz ) 
                {
                    current_power = current_power - 10.0dB;
                }
                
//                printf("BB Number: %u     Test Power = %f\n", (bb_num), double(current_bb_frequency));

                 if (shift_lo)
                 {
                    test_frequency          = current_frequency;
                 }
                 else
                 {
                    test_frequency          = current_frequency + current_bb_frequency;
                 }

                comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(test_frequency/1MHz)+ "MHz_at_IF_"+CONV.FloatToString(current_bb_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_usb     = "URF_Driver_NhSrcCw_MeasNh_usb_"        +CONV.FloatToString((test_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_car     = "URF_Driver_NhSrcCw_MeasNh_car_"        +CONV.FloatToString((test_frequency-current_bb_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_lsb     = "URF_Driver_NhSrcCw_MeasNh_lsb_"        +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_sb      = "URF_Driver_NhSrcCw_MeasNh_ssbs_"       +CONV.FloatToString((test_frequency-(2*current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                comment_cs      = "URF_Driver_NhSrcCw_MeasNh_css_"        +CONV.FloatToString(((test_frequency-current_bb_frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";

                if (shift_source)
                {
                    start_num       = 123000000;
                }
                else
                {
                    start_num       = 124000000;                
                }
                             
                FloatS1D    MHz_waveformI;
                FloatS1D    MHz_waveformQ;
                UnsignedM   loop_count  = 0;

                if (source_siggen)
                {
                    if ( current_frequency < 10MHz)
                    {
                        current_frequency    = 10MHz;
                    }
                    gpibGen_set_rf_state        ( GPIB_Addr_Gen , GPIB_Src_Side , 1 );
                    std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                    gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                    std::string junk_string2    = std::string (CONV.FloatToString(FloatS(current_frequency/1Hz)));
                    gpibGen_send_freq_string    (GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                }
                else
                {
                    if (false)
                    {
                        NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, "SourceSetup");
                    }
                    else
                    {
                        NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, current_bb_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_Performance , current_power , rf_wait_Time, shift_lo, source_cw_setup );                
                    }
                }

                TIME.Wait(5ms);

                FloatS  meas_range = 10dBm;                

                switch (MeasurementType)
                {
                    case PowerMeter:
                        Output_Pwr[*s1]     = meter.MeasurePowerDbm         ( test_frequency   , current_power + 3.0 );
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = meter.MeasurePowerDbm     ( test_frequency   , current_power + 3.0 );
                        }
                        break;
                    case SpectrumAnalyzer_1:
                        Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn      ( test_frequency   , meas_range , 1);
                        Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        if ( Output_Pwr[*s1]     <= (current_power - 15.0dB ))
                        {
                            Output_Pwr[*s1]     = GPIBSPECAN.SetMeasSpecAn  ( test_frequency   , meas_range );
                            Output_Pwr[*s1]     = Output_Pwr[*s1]  + cal_factor1[freq_num];
                        }

                        break;
                    case NightHawkRF:
                     // NHMSRCW.NhRFMsrCWDdc_ResBW      ( MSR, test_frequency,                                  meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                        NHMSRCW.NhRFMsrCWDdc_IfResBW    ( MSR, test_frequency, current_bb_if_frequency, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );
                        Output_Pwr[*s1]                 = calc_power_meas[*s1];
                        break;

                    default:
                        break;
                }          

                FloatS                          temp1, temp2;
                Output_Pwr_Temp1                = RFDIAG.GetNighthawkSrcAdc     ( RF_BRICK_1 , LG_DET_TEMP  , 10 );
                Output_Pwr_Temp2                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TL       , 10 );
                Output_Pwr_Temp3                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TS       , 10 );
                Output_Pwr_Temp4                = RFDIAG.GetNighthawkSynthAdc   ( RF_BRICK_1 , DET_TM       , 10 );
                                    	             RFDIAG.GetNighthawkBoardTemp  ( RF_BRICK_1 , temp1        ,  temp2 );
                Output_Pwr_Temp5                = temp1;
                Output_Pwr_Temp6                = temp2;
                
                if (meas_all)
                {
                    switch (MeasurementType)
                    {
                        case SpectrumAnalyzer_1:
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 1);
                            Output_Pwr_l[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency - ( 2*current_bb_frequency) , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 1);
                            Output_Pwr_c[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency -     current_bb_frequency  , meas_range , 0);
                            TIME.Wait(50ms);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 1);
                            Output_Pwr_u[*s1]   = GPIBSPECAN.SetMeasSpecAn  ( test_frequency                             , meas_range , 0);
                            TIME.Wait(50ms);
                            break;

                        case NightHawkRF:
                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency - ( 2*current_bb_frequency), current_bb_if_frequency, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_l[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency -     current_bb_frequency , current_bb_if_frequency, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_c[*s1]          = calc_power_meas[*s1];

                            NHMSRCW.NhRFMsrCWDdc_IfResBW( MSR, test_frequency                            , current_bb_if_frequency, 0.0kHz, meas_range, 1kHz, NhMeasUtpAve , RF_AVERAGE_UTP, RF_PERFORMANCE_HIGH_SNR , rf_wait_Time , power_meas, calc_power_meas, DigTimeDomain_cpl, DigFreqDomain_cpl,  measure_rf_setup );                            
                            Output_Pwr_u[*s1]          = calc_power_meas[*s1];
                            break;

                        default:
                            break;
                    }          

                    MeasDataAll_l[*s1][z_count] = Output_Pwr_l[*s1];
                    MeasDataAll_c[*s1][z_count] = Output_Pwr_c[*s1];
                    MeasDataAll_u[*s1][z_count] = Output_Pwr_u[*s1];

                    Output_Pwr_ss[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_l[*s1];
                    Output_Pwr_cs[*s1]           = Output_Pwr_u[*s1] - Output_Pwr_c[*s1];
                    MeasDataAll_ss[*s1][z_count] = Output_Pwr_ss[*s1];
                    MeasDataAll_cs[*s1][z_count] = Output_Pwr_cs[*s1];                        

                }
                
                Output_PwrErr[*s1]  = Output_Pwr[*s1] - current_power;                
//                printf("PortCal First Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_Pwr[*s1]), double(Output_PwrErr[*s1]));

                FreqDataAll[*s1][z_count]       = test_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_Pwr[*s1];
                MeasDataErrorAll[*s1][z_count]  = Output_PwrErr[*s1];
                TempDataAll[*s1][0][z_count]    = (Output_Pwr_Temp1[*s1])*500.0 - 275;
                TempDataAll[*s1][1][z_count]    = (Output_Pwr_Temp2[*s1])*500.0 - 275;
                TempDataAll[*s1][2][z_count]    = (Output_Pwr_Temp3[*s1])*500.0 - 275;
                TempDataAll[*s1][3][z_count]    = (Output_Pwr_Temp4[*s1])*500.0 - 275;
                TempDataAll[*s1][4][z_count]    = (Output_Pwr_Temp5[*s1]);//*500.0 - 275;
                TempDataAll[*s1][5][z_count]    = (Output_Pwr_Temp6[*s1]);//*500.0 - 275;

                FloatM          ll_mod =    current_power - 2.;
                FloatM          hl_mod =    current_power + 2.;
                FloatM          llerr_mod = -2.;
                FloatM          hlerr_mod =  2.;
 
                TestResult |= DLOG.Value( MSR, Output_Pwr,    ll_mod   , hl_mod   , "dBm", comment,      UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+1);
                TestResult |= DLOG.Value( MSR, Output_PwrErr, llerr_mod, hlerr_mod, "dB",  comment_err,  UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+2);
                if (meas_all)
                {                
                    TestResult |= DLOG.Value( MSR, Output_Pwr_l,  -120.0,     -30.0,    "dBm", comment_lsb,      UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+3);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_c,  -120.0,     -30.0,    "dBm", comment_car,      UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+4);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_u,  ll_mod,     hl_mod,   "dBm", comment_usb,      UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+5);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_ss, 20.0,       100.0,    "dBm", comment_sb,       UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+6);
                    TestResult |= DLOG.Value( MSR, Output_Pwr_cs, 20.0,       100.0,    "dBm", comment_cs,       UTL_VOID, TestFailed, start_num + (i_mul*freq_num)+(j_mul*bb_num)+7);
               }           
                z_count++;
            }
        }

        if (source_siggen)
        {
            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
            std::string junk_string     = std::string (CONV.FloatToString(FloatS(test_power_off)));
            gpibGen_send_level_string   ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
            std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
            gpibGen_send_freq_string    ( GPIB_Addr_Gen , GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
        }
        else
        {
            NHSRCCW.NhRfSrcCW           (SRC, FloatS(test_frequency_off), FloatS(test_power_off) , RF_PERFORMANCE_HIGH_LINEARITY , 50ms, source_off_setup);
            RF.Terminate(SRC);
        }



    }

    RunTime.SetActiveSites(SaveSites);

    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    IntM                        nh_box_serial;
    nh_box_serial               = CONV.StringToInt(SerialNumber);
    StringS comment_nhboxser    = "URF_Driver_NhDigCw_MeasPower_"+testername+"_"+testerOs+"_"+testerOs2+"_SerialNumber";
    TestResult |= DLOG.Value( UTL_VOID, nh_box_serial,      0, 99999999, "", comment_nhboxser,   UTL_VOID, TestFailed, Ver_0_NhBoxInfo + 0);

    StringS DataFile = text_file_location ;
    DataFile+= testername+"_"+testerOs+"_"+testerOs2+"_";


    if (  RF_Performance ==  RF_PERFORMANCE_HIGH_SNR )
    {
        if (shift_source)
        {
            DataFile+= "_"+SerialNumber+"_11_4_ModulationCWLoopback_HighSNR_SFTSRC_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
        }
        else
        {
            DataFile+= "_"+SerialNumber+"_11_5_ModulationCWLoopback_HighSNR_SFTMSR_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";       
        }
    }
    else
    {
        if (shift_source)
        {
            DataFile+= "_"+SerialNumber+"_11_4_ModulationCWLoopback_HighLIN_SFTMSR_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
        }
        else
        {
            DataFile+= "_"+SerialNumber+"_11_5_ModulationCWLoopback_HighLIN_SFTMSR_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
        }
    }

    DataFile+= (CONV.FloatToString((start_bb_freq)/1MHz))+"MHz_to_"+CONV.FloatToString((stop_bb_freq)/1MHz)+"MHz_Step"+CONV.FloatToString(FloatS(bb_res))+"MHz_";
    DataFile+= (CONV.FloatToString((current_power)))+"dBm_";
    DataFile+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
    DataFile+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));

    switch (MeasurementType)
    {
        case PowerMeter:
            DataFile+= "_PM";
            break;
        case SpectrumAnalyzer_1:
            DataFile+= "_SA";
            break;
        case NightHawkRF:
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    NHMISCRF.SaveMeasDataFile3  ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , MeasDataAll_u, MeasDataAll_c, MeasDataAll_l, MeasDataAll_cs, MeasDataAll_ss, TempDataAll , DataFile );
    printf(DataFile+"\n");

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*bb_res);
    my_config.xaxisconfig.Offset 	      = start_bb_freq;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Cal";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "SpecAnData",   MeasDataAll,       my_config );
    PLOT.Basic( "NhSrcPortSweep",       "SourcePowerFrequency",     "ExpectedData", IdealDataAll,      my_config );
   
    my_config.plotconfig.Title 	        = "NhSrcPortLevel_Error";
    PLOT.Basic( "NhSrcPortSweepError",  "SourcePowerError",         "LinSpecAn",    MeasDataErrorAll,  my_config );

    if ( meas_all )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll_u,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll_c,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll_l,        my_config );

        my_config.plotconfig.Title 	   = "NhSrcModCWMsrSuppression";
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhCarSup",     MeasDataAll_cs,        my_config );
        PLOT.Basic( "NhSrcPortSweepAll2",   "OutputPower_SrcModCw",      "NhSS_Sup",     MeasDataAll_ss,        my_config );
    }

    switch (MeasurementType)
    {
        case NightHawkRF:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
            PLOT.Basic( "NhDigFreqWavform1",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  freq_domain_meas,        my_config );

            DataFile+= "_NH";
            break;

        case NightHawkRF_DDC:
            my_config.plotconfig.Title 	        = "NhSrcDigTimeWaveform";
            my_config.xaxisconfig.Multiplier 	= 1;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "TimeDomain (V)";
            my_config.yaxisconfig.Units 		   = "";
            my_config.yaxisconfig.Precision     = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",      "DigTimeWaveform",  time_domain_meas, my_config );

            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
            my_config.plotconfig.Title 	        = "NhSrcDigCplFreqWaveform";
            PLOT.Basic( "NhDigFreqCplSweepWavform",  "DigMeasFreqWaveform",     "DigFreqBBWaveform",  DigFreqDomain_cpl,        my_config );
    
            DataFile+= "_NH";
            break;

        default:
            break;
    }          

    return(TestResult);

}
