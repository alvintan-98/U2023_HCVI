//#include    "UnisonDiag.h"
#include    "Unison.h"
#include    <string>

#include    "NhSource.h"
//#include    "ModDemodZigbee.h"
//#include    "PlotWrapper.h"
//#include    "ModDemod.h"
//#include    "AgilentPXA.h"
//#include    "SpecAn_440X.h"
//#include    "PowerMeter.h"
//#include    "gpib_generator.h"


#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     1.0MHz

#define     measure_spec            true
#define     measure_nrpz            false

#define     measure_harmonic        false
#define     measure_bb_tones        true
#define     measure_lo              false

#define     OutputOffset            0.0
#define     measure_spec_lvl        0.0
#define     FreqNum                 29-1
#define     Frequency_one           2435.0MHz  //2435.0MHz 
#define     FreqStart               1  // 1


#define     spec_rbw                10Hz
#define     spec_span               10KHz
#define     use_PXA                 false
#define     write_data_file         false

#define     text_test_description   "_NhSourceSpecAnMeasureAllFreq_"

#define     test_power_off          -100.0
#define     test_frequency_off      50.0e6

void SweepNhSrcOutputMaxMin_Ext  ( PinM SRC, NhSrcFunctionSel_ext func_sel , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS max_power , FloatS min_power, FloatS rf_wait_test, BoolS use_freq_list , BoolS SingleFrequency, BoolS MaxOnly , BoolS SinglePort , BoolS MeasPwrMeter)
{
    ProfileTT::SnapProfileTTimeDetail("SweepTests_Start");

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;
 
    static StringS  source_cw_setup     =comment; 
    static StringS  source_cw_mod_setup =comment; 
    static StringS  source_off_setup    =comment; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_cw_mod_setup, SRC, RF_SOURCE_MOD );
        RF.ResolveSetup ( source_cw_mod_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_off_setup );
        firstRun = false;
    }
   
    int             start_num = 10000000;
    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_cable_offset;
    FloatS          source_output_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;
    FloatS1D        cable_factor2;
    FloatS1D        cable_factor3;


    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = 2;
    
    if (MaxOnly)
    {
                    num_points_p = 1;
    }
    
    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN",        cable_freq_list, Ascii);
        if (use_PXA)
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN123321",     cable_factor1,   Ascii);
        }
        else
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",           cable_factor1,   Ascii);
        }
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/Port4_SrcCalFactor_AllFreq",    cable_factor2,   Ascii);
     // MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/SpecAn_Offset_AllFreq",         cable_factor3,   Ascii);
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/MsrEr.PMtoSA.AllPorts",         cable_factor3,   Ascii);
        cable_freq_list[44]     = 3.450GHz;
        cable_freq_list[46]     = 3.555GHz;
        cable_freq_list[50]     = 4.405GHz;
        cable_freq_list[52]     = 4.956GHz;
        cable_freq_list[55]     = 5.652GHz;
        cable_freq_list[56]     = 5.850GHz;

        num_points   = cable_freq_list .GetSize();
        if (SingleFrequency) { num_points   = 1; }
    }
    else
    {
        if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
    } 
    
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    power_res = max_power - min_power;

    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatM          Output_PwrSPEC;
    FloatM          Output_PwrSPEC_Error;

    FloatM1D        FreqData                (num_points);                 // Frequency Data
    FloatM1D        MeasDataMax             (num_points);
    FloatM1D        MeasDataMin             (num_points); 

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1

    FloatM1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        ExpectedDataMax         (num_points);  // Fundmental Meas 1
    FloatM1D        ExpectedDataMin         (num_points);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-120dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_max_pwr;        
    FloatM          msr_min_pwr;        
    
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_spec;        
    FloatM          msr_pwr_spec_previous;
    FloatM          msr_nrpz;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;


    GpibSpecAn SpecAnalyzer;
    AgilentPxa  specan;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
        if (use_PXA)
        {
         // specan.Connect("159.75.112.26", 5025);
            specan.Connect("159.75.112.25", 5025);
            StringS id = specan.Idn();
            id.Print();
            specan.Reset();        
        }
        else
        {
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
        }
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
        TIME.Wait       (1.0s);
    }

    NhPowerMeter meter;
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    if (SinglePort)
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

     // RF.Initialize();
        z       = 0;
        z_count = z;
        if (FreqStart != 1 )
        {
            z_count = (FreqStart*2)-2;
        }

        int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
        {
            if ( use_freq_list )
            {
                current_frequency = cable_freq_list[i_count-1];
                if (SingleFrequency) { current_frequency = cable_freq_list[FreqNum]; }

                if (true)
                {
                    current_cable_offset = cable_factor3[i_count-1];
                    if (SingleFrequency) { current_cable_offset = cable_factor3[FreqNum] ; }
                }
                else
                {
                    current_cable_offset = cable_factor1[i_count-1] + cable_factor3[i_count-1];
                    if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum] + cable_factor3[FreqNum] ; }
                }
                
                source_output_offset = cable_factor2[i_count-1];
                if (SingleFrequency) { source_output_offset = cable_factor2[FreqNum]; }
            
            }
            else
            {
                current_frequency    = start_freq + ((i_count-1)*(frequency_res));
                source_output_offset = 0.0;
                current_cable_offset = 0.0;
            }
            printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

            msr_pwr_previous      = 0;
            msr_pwr_spec_previous = 0;

            for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
            {
                if (j_count == 1 )
                {
                    current_power        = max_power;
                    ExpectedDataMax[*s1] = max_power;
                    if ( current_frequency <= 299MHz ) 
                    {
                        current_power        = max_power - 15.;
                        ExpectedDataMax[*s1] = max_power - 15.;
                    }
                    if ( current_frequency >= 4.9GHz ) 
                    {
                        current_power        = max_power - 2.;
                        ExpectedDataMax[*s1] = max_power - 2.;
                    }
                }
                else
                {
                    current_power        = min_power;
                    ExpectedDataMin[*s1] = min_power;
                    if ( current_frequency <= 299MHz ) 
                    {
                        current_power        = max_power - 0.;
                        ExpectedDataMax[*s1] = min_power - 0.;
                    }
                    if ( current_frequency >= 4.9GHz ) 
                    {
                        current_power        = max_power - 0.;
                        ExpectedDataMax[*s1] = min_power - 0.;
                    }
                }
                   
                switch(func_sel)
                {
                    case(NH_SRC_CW):
                    {

                        ExpectedDataAll[*s1][z_count] = current_power + 0.;

                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Src Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCW");

                        comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num = 10000000;
                            
                        if (true )
                        {
                            NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power, RF_PERFORMANCE_HIGH_LINEARITY,  rf_wait_test, source_cw_setup);
                        }
                        else
                        {
                            NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power + cable_factor2[i_count-1], RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, source_cw_setup);
                        }

                    }          
                        break;

                    case(NH_SRC_MOD_CW):
                    {

                        ExpectedDataAll[*s1][z_count] = current_power + 0.;

                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Src Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCWMod");

                        comment         = "URF_Driver_NhSrcCwMod_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhSrcCwMod_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num = 20000000;
                            
                        FloatS1D    MHz_waveformI;
                        FloatS1D    MHz_waveformQ;
                        UnsignedM   loop_count  = 0;

                        NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true , source_cw_mod_setup  );
                        AwgBbIWaveform           = MHz_waveformI;
                        AwgBbQWaveform           = MHz_waveformQ;

                    }
           
                        break;
           
                    default:
                        break;
                }            
                printf("Power Number: %u     Test Power = %f    Offset Power = %f\n", (j_count), double(current_power), double(source_output_offset));
                
                FreqData[*s1][i_count-1]       = current_frequency; 
                TIME.Wait       (rf_wait_test);

                if  (MeasPwrMeter)
                {
                    Output_PwrSPEC[*s1]         = meter.MeasurePowerDbm ( current_frequency , current_power + 3.0 );
                    Output_PwrSPEC_Error[*s1]   =  Output_PwrSPEC[*s1] - current_power;
                    printf("Ouput PMeter Measure Source Freq: %8.2f[MHz]  PwrLvl: %7.3f[dBm]  Measure PwrMeter = %7.3f[dBm] Measure Error = %7.3f[dB]\n", double(current_frequency/1.0MHz), double(current_power), double(Output_PwrSPEC[*s1]), double(Output_PwrSPEC_Error[*s1]));
                }                
                else
                {

                    FloatS    meas_range = 10dBm;
                    if ( current_power < -170.0dBm )
                    {
                        meas_range = -65dBm;
                    }

                    if (use_PXA)
                    {
                        Output_PwrSPEC[*s1]      = specan.MeasurePower       ( current_frequency, spec_span, spec_rbw, meas_range ) + current_cable_offset + OutputOffset; 
                    }
                    else
                    {
                        Output_PwrSPEC[*s1]      = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , i_count-1 ) + current_cable_offset + OutputOffset;
                    }
                    printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC[*s1]), double(current_cable_offset));
             
                    if ( Output_PwrSPEC[*s1]     <= (ExpectedDataAll[*s1][z_count] - 30.0dB ))
                    {
                        if (use_PXA)
                        {
                            Output_PwrSPEC[*s1]      = specan.MeasurePower       ( current_frequency, spec_span, spec_rbw, meas_range ) + current_cable_offset + OutputOffset; 
                        }
                        else
                        {
                            Output_PwrSPEC[*s1]      = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , i_count-1 ) + current_cable_offset + OutputOffset;
                        }
                        printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC[*s1]), double(current_cable_offset));
                    }
                }

                if ( current_frequency <= 2.99MHz ) 
                {
                   Output_PwrSPEC[*s1]               = current_power;
                }

                msr_pwr[*s1]                         = Output_PwrSPEC[*s1];
                MeasDataAll[*s1][z_count]            = Output_PwrSPEC[*s1];
                msr_err_specan[*s1]                  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                MeasDataErrorSpecAnAll[*s1][z_count] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
   
                if (j_count == 1 )
                {
                    msr_max_pwr[*s1]                 = Output_PwrSPEC[*s1];
                    MeasDataMax[*s1][i_count-1]      = Output_PwrSPEC[*s1];
                }
                else
                {
                    msr_min_pwr[*s1]                 = Output_PwrSPEC[*s1];
                    MeasDataMin[*s1][i_count-1]      = Output_PwrSPEC[*s1];
                }

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM          ll_mod = ExpectedDataAll[z_count] - limit_value;
                FloatM          hl_mod = ExpectedDataAll[z_count] + limit_value;
 
                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f\n", (i_count), double(current_frequency), power_res);
             // DLOG.Value(msr_pwr,                     ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_err_specan,              -limit_value, limit_value,  "dB",  comment_err,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+2);

                msr_pwr_spec_previous = msr_pwr_spec;
                msr_pwr_previous    = msr_pwr;
                printf("RunComplete:   %d\n", int(z_count));
                z_count++;

            }
        }

        if ( reset_hardware )
        {
            switch(func_sel)
            {
                case(NH_SRC_CW):
                {
                    NHSRCCW.NhRfSrcCW       (SRC, current_frequency, test_power_off, RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, source_off_setup);
                }          
                    break;

                case(NH_SRC_MOD_CW):
                {
                    FloatS1D    MHz_waveformI;
                    FloatS1D    MHz_waveformQ;
                    UnsignedM   loop_count  = 0;
                    NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, test_power_off, MHz_waveformI, MHz_waveformQ, loop_count , RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true, source_off_setup );
                }
                    break;
           
                default:
                    break;
            }            
            RF.Terminate(SRC);
       }
    }
    RunTime.SetActiveSites(SaveSites);
    
    StringS comment_freq    = "URF_Driver_NhSrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhSrcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+17);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier    = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = max_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dBm";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;
  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

    my_config.plotconfig.Title 	    = "NhSrcMaxPower";
    PLOT.Basic( "NhSrcSweepMaxPower", "OutputPower",            "SpecAn",       MeasDataMax,     my_config );
    PLOT.Basic( "NhSrcSweepMaxPower", "OutputPower",            "ExpectedMax",  ExpectedDataMax, my_config );

    my_config.plotconfig.Title 	    = "NhSrcMinPower";
    PLOT.Basic( "NhSrcSweepMinPower", "OutputPower",            "SpecAn",       MeasDataMin,     my_config );
    PLOT.Basic( "NhSrcSweepMinPower", "OutputPower",            "ExpectedMax",  ExpectedDataMin, my_config );

    fclose(datafile);
}

void SweepNhSrcOutput_Ext  ( PinM SRC, NhSrcFunctionSel_ext func_sel , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test, BoolS use_freq_list , BoolS SinglePort , BoolS SingleFrequency )
{
    RF.Initialize();
    ProfileTT::SnapProfileTTimeDetail("SweepTests_Start");

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_usb     = "NightHawk_Verify_Program";
    StringS         comment_car     = "NightHawk_Verify_Program";
    StringS         comment_lsb     = "NightHawk_Verify_Program";
    StringS         comment_sb      = "NightHawk_Verify_Program";
    StringS         comment_cs      = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_lo      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";
    StringS         comment2_nh     = "NightHawk_Verify_Program";
    StringS         comment3_nh     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;
    
    int             start_num = 20000000;
    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_cable_offset;
    FloatS          source_output_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;
    FloatS1D        cable_factor2;
    FloatS1D        cable_factor3;

    static StringS  source_cw_setup     = "NhSourceCw"; 
    static StringS  source_cw_mod_setup = "NhSourceMod"; 
    static StringS  source_off_setup    = "NhSourceOff"; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_cw_mod_setup, SRC, RF_SOURCE_MOD );
        RF.ResolveSetup ( source_cw_mod_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_off_setup );
        firstRun = true;
    }

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( use_freq_list )
    {
     // MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN",           cable_freq_list, Ascii);
     // MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN20130319",   cable_freq_list, Ascii);
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN20130329",   cable_freq_list, Ascii);
        if (use_PXA)
        {
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN123321",         cable_factor1,   Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",               cable_factor1,   Ascii);
        }
        else
        {
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",               cable_factor1,   Ascii);
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN20130319",       cable_factor1,   Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN20130329",       cable_factor1,   Ascii);
        }
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/SpecAn_Offset_AllFreq",             cable_factor2,   Ascii);
     // MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/Port4_SrcCalFactor_AllFreq",        cable_factor3,   Ascii);
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/Port1_SrcCalFactor_AllFreq",        cable_factor3,   Ascii);
        cable_freq_list[44]     = 3.450GHz;
        cable_freq_list[46]     = 3.555GHz;
        cable_freq_list[50]     = 4.405GHz;
        cable_freq_list[52]     = 4.956GHz;
        cable_freq_list[55]     = 5.652GHz;
        cable_freq_list[56]     = 5.850GHz;

        num_points   = cable_freq_list .GetSize();
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    } 
    
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_power - start_power ) / double(num_points_p-1);
    }

    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatM          Output_PwrMTR;
    FloatM          Output_PwrSPEC_LO;
    FloatM          Output_PwrSPEC;
    FloatM          Output_PwrSPEC_usb;
    FloatM          Output_PwrSPEC_lsb;
    FloatM          Output_PwrSPEC_car;
    FloatM          Output_PwrSPEC_lo;
    FloatM          Output_PwrSPECx2;
    FloatM          Output_PwrSPECx3;

    FloatM1D        FreqData                (num_points);               // Frequency Data

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1

    StringS         IdealDataAll            ;
    StringS         IdealErrorDataAll       ;
    StringS         IdealDataAll_m          ;
    StringS         IdealErrorDataAll_m     ;
    StringM1D       LoopDataAll             (num_points);
    StringM1D       LoopErrorDataAll        (num_points);
    StringM1D       LoopDataAll_m           (num_points);
    StringM1D       LoopErrorDataAll_m      (num_points);
       
    FloatM1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_usb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_lsb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_car         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_cs          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_sb          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllx2           (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllx3           (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAllx2       (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAllx3       (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_LO          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll_LO      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasureIdealDataAll        (num_points_p);
    FloatS1D        MeasureIdealErrorDataAll   (num_points_p);
    FloatM1D        MeasureDataAll             (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorSpecAnAll  (num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;

    FloatM          ll              = power_lvl-120dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_spec;        
    FloatM          msr_pwr_spec_usb;        
    FloatM          msr_pwr_spec_lsb;        
    FloatM          msr_pwr_spec_car;        
    FloatM          msr_pwr_spec_cs;        
    FloatM          msr_pwr_spec_sb;        
    FloatM          msr_pwr_spec_lo;        
    FloatM          msr_pwr_spec_lo_diff;        
    FloatM          msr_pwr_spec_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_pwr_spec_2;        
    FloatM          msr_pwr_spec_3;        
    FloatM          msr_pwr_diff_spec_2;        
    FloatM          msr_pwr_diff_spec_3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    UnsignedS       SRC_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn      SpecAnalyzer;
    AgilentPxa      specan;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
        if (use_PXA)
        {
         // specan.Connect("159.75.112.26", 5025);
            specan.Connect("159.75.112.25", 5025);
            StringS id = specan.Idn();
            id.Print();
            specan.Reset();        
        }
        else
        {
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
        }
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
        TIME.Wait       (1.0s);
    }
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    if ( SinglePort) 
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

     // RF.Initialize();
        z       = 0;
        z_count = z;
        if (FreqStart != 1 )
        {
            z_count = (FreqStart*num_points_p)-1;
        }
        if ( !SinglePort) 
        {
           int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        }

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
        {
            if ( use_freq_list )
            {
                current_frequency    = cable_freq_list[i_count-1];
                if (SingleFrequency) { current_frequency = cable_freq_list[FreqNum]; }

                if (false)
                {
                    current_cable_offset = cable_factor1[i_count-1];
                    if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum]; }
                }
                else
                {
                    current_cable_offset = cable_factor1[i_count-1] + cable_factor2[i_count-1];
                    if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum] + cable_factor2[FreqNum]; }
                }
current_cable_offset = 0.0;
                source_output_offset = cable_factor3[i_count-1];
                if (SingleFrequency) { source_output_offset = cable_factor3[FreqNum]; }               

            }
            else
            {
                current_frequency    =  start_freq + ((i_count-1)*(frequency_res));
                current_cable_offset =  0.0;
                source_output_offset =  0.0;
            }
            if (SingleFrequency) { current_frequency = Frequency_one; }
            printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

            msr_pwr_previous      = 0;
            msr_pwr_spec_previous = 0;

            for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
            {
                current_power = start_power + ((j_count-1)*(power_res));
                
                if ( current_frequency <= 299MHz ) 
                {
                    current_power = current_power - 15.0dB;
                }
                if ( current_frequency >= 4.9GHz ) 
                {
                    current_power = current_power - 2.0dB;
                }
                       
                switch(func_sel)
                {
                    case(NH_SRC_CW):
                    {    
                        ExpectedDataAll[*s1][z_count] = current_power + 0.;
    
                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Src Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCW");

                        comment         = "URF_Driver_NhSrcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nh      = "URF_Driver_NhSrcCw_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_usb     = "URF_Driver_NhSrcCw_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_car     = "URF_Driver_NhSrcCw_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lsb     = "URF_Driver_NhSrcCw_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_sb      = "URF_Driver_NhSrcCw_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_cs      = "URF_Driver_NhSrcCw_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lo      = "URF_Driver_NhSrcCw_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nrpz    = "URF_Driver_NhSrcCw_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_dif     = "URF_Driver_NhSrcCw_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhSrcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin     = "URF_Driver_NhSrcCw_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin_err = "URF_Driver_NhSrcCw_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_v       = "URF_Driver_NhSrcCw_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2_nh     = "URF_Driver_NhSrcCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3_nh     = "URF_Driver_NhSrcCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2        = "URF_Driver_NhSrcCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3        = "URF_Driver_NhSrcCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num       = 30000000;
                            
                        NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power + source_output_offset , RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, source_cw_setup);

                    }
            
                    break;

                    case(NH_SRC_MOD_CW):
                    {    
                        ExpectedDataAll[*s1][z_count] = current_power + 0.;
    
                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Src Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCWMod");

                        comment         = "URF_Driver_NhSrcCwMod_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nh      = "URF_Driver_NhSrcCwMod_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_usb     = "URF_Driver_NhSrcCwMod_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_car     = "URF_Driver_NhSrcCwMod_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lsb     = "URF_Driver_NhSrcCwMod_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_sb      = "URF_Driver_NhSrcCwMod_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_cs      = "URF_Driver_NhSrcCwMod_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lo      = "URF_Driver_NhSrcCwMod_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nrpz    = "URF_Driver_NhSrcCwMod_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_dif     = "URF_Driver_NhSrcCwMod_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhSrcCwMod_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin     = "URF_Driver_NhSrcCwMod_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin_err = "URF_Driver_NhSrcCwMod_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_v       = "URF_Driver_NhSrcCwMod_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2_nh     = "URF_Driver_NhSrcCwMod_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3_nh     = "URF_Driver_NhSrcCwMod_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2        = "URF_Driver_NhSrcCwMod_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3        = "URF_Driver_NhSrcCwMod_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num       = 40000000;
                            
                        FloatS1D    MHz_waveformI;
                        FloatS1D    MHz_waveformQ;
                        UnsignedM   loop_count  = 0;
                        NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, loop_count , RF_PERFORMANCE_HIGH_SNR, current_power + source_output_offset , rf_wait_test, true, source_cw_mod_setup);
                        AwgBbIWaveform           = MHz_waveformI;
                        AwgBbQWaveform           = MHz_waveformQ;    
                    }
           
                        break;
           
                    default:
                        break;
                    }            
                    printf("Power Number: %u     Test Power = %f    Offset Power = %f\n", (j_count), double(current_power), double(source_output_offset));

                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);
                 // rf_rms_voltage          = double(detectorvoltage);
                
                    FreqData[*s1][i_count-1]       = current_frequency; 

                    if ( true )
                    {
                        msr_vpwr[*s1]                      = rf_rms_voltage;
                        MeasDataAll3[*s1][z_count]         = rf_rms_voltage;
                    }

                    if  ( current_power > LO_Change_Power )
                    {
                        LO_Frequency = LO1_Frequency;
                    }
                    else
                    {
                        LO_Frequency = LO2_Frequency;
                    }

                    if  (measure_nrpz)
                    {
                        NhPowerMeter meter;
                        Output_PwrMTR[*s1]              = meter.MeasurePowerDbm     ( current_frequency , power_lvl) + OutputOffset;
                        msr_nrpz[*s1]                   = Output_PwrMTR[*s1];
                    }

                    if  (measure_spec)
                    {
    
//                        FloatS    meas_range = 10dBm;
//                        if      ( current_power <= -90.0dBm )
//                        {
//                            meas_range = -85dBm;
//                        }
//                        else if ( current_power <=-60.0dBm )
//                        {
//                            meas_range = -55dBm;
//                        }
//                        else 
//                        {
//                            meas_range = 10dBm;
//                        }

                    FloatS    meas_range = 10dBm;
                    if ( current_power < -170.0dBm )
                    {
                        meas_range = -65dBm;
                    }

             // meas_range = 5dBm;

                        if (use_PXA)
                        {
                            Output_PwrSPEC[*s1]          = specan.MeasurePowerT      ( current_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + current_cable_offset; 
                         // Output_PwrSPEC[*s1]          = specan.MeasurePower       ( current_frequency, 10.0MHz, 10Hz, -80.0 ) + current_cable_offset; 
                        }
                        else
                        {
                            Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                         // Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                        }
                        printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC[*s1]), double(current_cable_offset));

                        if  (manual_check)
                        {
                            int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                        }
       
                        msr_pwr[*s1]                         = Output_PwrSPEC[*s1];
    
                        MeasureIdealDataAll[j_count-1]       = ExpectedDataAll[*s1][j_count-1];
                        MeasDataAll[*s1][z_count]            = Output_PwrSPEC[*s1];
                        MeasureDataAll[*s1][j_count-1]       = Output_PwrSPEC[*s1];
                        msr_err_specan[*s1]                  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasDataErrorSpecAnAll[*s1][z_count] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasureDataErrorSpecAnAll[*s1][j_count-1] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasureIdealErrorDataAll[j_count-1]  = 0.0;
                        
                        msr_lin_specan[*s1]                  = msr_pwr_previous[*s1] - msr_pwr[*s1];
                        msr_lin_specan_err[*s1]              = msr_lin_specan[*s1] + power_res;
                        if ( j_count == 1 )
                        {
                            msr_lin_specan[*s1]              = (-1*power_res);
                            msr_lin_specan_err[*s1]          = 0.0;
                        }
                        LinSpecAnDataAll[*s1][z_count]       = msr_lin_specan[*s1];
                        LinErSpecAnDataAll[*s1][z_count]     = msr_lin_specan_err[*s1];
        
                        if ( measure_lo && (func_sel == NH_SRC_MOD_CW)) 
                        {
    
                            if (use_PXA)
                            {
                                Output_PwrSPEC_LO[*s1]          = specan.MeasurePowerT      ( current_frequency + LO_Frequency, spec_span, spec_rbw, meas_range , j_count-1 ); 
                            }
                            else
                            {
                                Output_PwrSPEC_LO[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency + LO_Frequency, meas_range , j_count-1 ) ;
                            }
                            msr_pwr_lo[*s1]                          = Output_PwrSPEC_LO[*s1];
                            MeasDataAll_LO[*s1][z_count]             = Output_PwrSPEC_LO[*s1];
    
                            msr_pwr_lo_diff[*s1]                     = Output_PwrSPEC[*s1] - Output_PwrSPEC_LO[*s1];
                            MeasDataDiffAll_LO[*s1][z_count]         = Output_PwrSPEC[*s1] - Output_PwrSPEC_LO[*s1];

                        }

                        FloatM                                  power_meas;
                        FloatM                                  calc_power_meas;
                        FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                        FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    
                        if ( measure_bb_tones && (func_sel == NH_SRC_MOD_CW)) 
                        {
                            if (use_PXA)
                            {
                                Output_PwrSPEC_usb[*s1]                = specan.MeasurePowerT      ( current_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) ; 
                            }   
                            else
                            {
                                Output_PwrSPEC_usb[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( current_frequency , meas_range , j_count-1 ) ;
                            }
                            MeasDataAll_usb[*s1][z_count]            = Output_PwrSPEC_usb[*s1];
                            msr_pwr_spec_usb[*s1]                    = Output_PwrSPEC_usb[*s1];
    
                            if (use_PXA)
                            {
                                Output_PwrSPEC_car[*s1]                = specan.MeasurePowerT      ( current_frequency - BB_Offset_Frequency, spec_span, spec_rbw, meas_range , j_count-1 ) ; 
                            }
                            else
                            {
                                Output_PwrSPEC_car[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( current_frequency - BB_Offset_Frequency, meas_range , j_count-1 );
                            }
                            MeasDataAll_car[*s1][z_count]            = Output_PwrSPEC_car[*s1];
                            msr_pwr_spec_car[*s1]                    = Output_PwrSPEC_car[*s1];

                            MeasDataAll_cs[*s1][z_count]             = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_car[*s1];
                            msr_pwr_spec_cs[*s1]                     = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_car[*s1];
    
                            if (use_PXA)
                            {
                                Output_PwrSPEC_lsb[*s1]                = specan.MeasurePowerT      ( current_frequency - (2*BB_Offset_Frequency), spec_span, spec_rbw, meas_range , j_count-1 ) ; 
                            }
                            else
                            {
                                Output_PwrSPEC_lsb[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( current_frequency - (2*BB_Offset_Frequency), meas_range , j_count-1 );
                            }
                            MeasDataAll_lsb[*s1][z_count]            = Output_PwrSPEC_lsb[*s1];
                            msr_pwr_spec_lsb[*s1]                    = Output_PwrSPEC_lsb[*s1];
        
                            MeasDataAll_sb[*s1][z_count]             = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_lsb[*s1];
                            msr_pwr_spec_sb[*s1]                     = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_lsb[*s1];
                        }

                        if ( measure_harmonic ) 
                        {
                            if (use_PXA)
                            {
                                Output_PwrSPECx2[*s1]            = specan.MeasurePowerT      ( current_frequency*2, spec_span, spec_rbw, meas_range , j_count-1 ) ; 
                                Output_PwrSPECx3[*s1]            = specan.MeasurePowerT      ( current_frequency*3, spec_span, spec_rbw, meas_range , j_count-1 ) ; 
                            }
                            else
                            {
                                Output_PwrSPECx2[*s1]            = GPIBSPECAN.SetMeasSpecAn  ( current_frequency*2, meas_range , j_count-1 ) ;
                                Output_PwrSPECx3[*s1]            = GPIBSPECAN.SetMeasSpecAn  ( current_frequency*3, meas_range , j_count-1 ) ;
                            }
                            MeasDataAllx2[*s1][z_count]          = Output_PwrSPECx2[*s1];
                            MeasDataAllx3[*s1][z_count]          = Output_PwrSPECx3[*s1];
                            msr_pwr2[*s1]                        = Output_PwrSPECx2[*s1];
                            msr_pwr3[*s1]                        = Output_PwrSPECx3[*s1];           
                        
                            msr_pwr_diff_spec_2[*s1]             = Output_PwrSPEC[*s1] - Output_PwrSPECx2[*s1];
                            msr_pwr_diff_spec_3[*s1]             = Output_PwrSPEC[*s1] - Output_PwrSPECx3[*s1];
                            MeasDataDiffAllx2[*s1] [z_count]     = Output_PwrSPEC[*s1] - Output_PwrSPECx2[*s1];
                            MeasDataDiffAllx3[*s1] [z_count]     = Output_PwrSPEC[*s1] - Output_PwrSPECx3[*s1];                    
    
    
                        }
                }

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM          ll_mod = ExpectedDataAll[*s1][z_count] - limit_value;
                FloatM          hl_mod = ExpectedDataAll[*s1][z_count] + limit_value;

                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[*s1]),        double(msr_lin_specan_err[*s1]));
//                DLOG.Value(msr_pwr,                     ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+1);
                    DLOG.Value(msr_err_specan,              -limit_value, limit_value,  "dB",  comment_err,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+2);

                if ( false )
                {
                    DLOG.Value(msr_lin_specan,              lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+3);
                    DLOG.Value(msr_lin_specan_err,          -limit_value, limit_value,  "dB",  comment_lin_err,   test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+4);
                    DLOG.Value(msr_vpwr,                0.0, 5.0,       "V", comment_v,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+5);
                }

                if ( measure_lo && (func_sel == NH_SRC_MOD_CW)) 
                {
                    DLOG.Value(msr_pwr_lo,              ll, hl,         "dBm", comment_lo,        test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+6);
                    DLOG.Value(msr_pwr_lo_diff,         ll, hl,         "dBm", comment_lo,        test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+7);
                }

                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr2,                ll, hl,         "dBm", comment2,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+8);
                    DLOG.Value(msr_pwr3,                ll, hl,         "dBm", comment3,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+9);
                    DLOG.Value(msr_pwr_diff_spec_2,     30., 120.,      "dBm", comment2,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+10);
                    DLOG.Value(msr_pwr_diff_spec_3,     30., 120.,      "dBm", comment3,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+11);
                }

                if ( measure_bb_tones && (func_sel == NH_SRC_MOD_CW))
                {
                    DLOG.Value(msr_pwr_spec_usb,        ll, hl,         "dBm", comment_usb,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+12);
                    DLOG.Value(msr_pwr_spec_car,        ll, hl,         "dBm", comment_car,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+13);
                    DLOG.Value(msr_pwr_spec_lsb,        ll, hl,         "dBm", comment_lsb,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+14);
                    DLOG.Value(msr_pwr_spec_cs,         30, 80,         "dBm", comment_cs,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+15);
                    DLOG.Value(msr_pwr_spec_sb,         30, 80,         "dBm", comment_sb,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+16);
                }
            
                msr_pwr_spec_previous = msr_pwr_spec;
                msr_pwr_previous    = msr_pwr;
                z_count++;
            }

            StringS filename   = text_file_location;
            StringS testername = SYS.GetTesterName();
            StringS testerOs   = SYS.GetTesterOS();
            UnsignedS TestMonth;
            UnsignedS TestDay;
            UnsignedS TestYear;
            UnsignedS TestHour;
            UnsignedS TestMin;
            UnsignedS TestSec;
            TIME.GetDate( TestMonth, TestDay, TestYear );
            TIME.GetTime( TestHour,  TestMin, TestSec );

            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataAll[*s1],             Ascii);                
            }


            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll_m[*s1][i_count-1] = filename;


            power_sweep_name  = "PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            power_sweep_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweep_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            power_sweep_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
            
            PlotConfiguration my_config         = PLOT.GetConfigLine();
            my_config.xaxisconfig.Label 		     = "PowerStep";
            my_config.xaxisconfig.Units 		     = ""; // "dB";
            my_config.xaxisconfig.Multiplier 	   = (-1*power_res);
            my_config.xaxisconfig.Offset 	     = start_power;
            my_config.xaxisconfig.Precision      = 7;
            my_config.yaxisconfig.Label         = "dB";
            my_config.yaxisconfig.Precision 	   = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

            my_config.plotconfig.Title 	        = power_sweep_name;
            PLOT.Basic( "NhSrcSweepPorts",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
            PLOT.Basic( "NhSrcSweepPorts",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
            filename = text_file_location;
            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataErrorSpecAnAll[*s1],  Ascii);
            }

            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll_m[*s1][i_count-1] = filename;

            power_sweeperror_name  = "PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+text_test_description;
            power_sweeperror_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweeperror_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
            power_sweeperror_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));

            my_config.plotconfig.Title 	        = power_sweeperror_name;
            PLOT.Basic( "NhSrcSweepErrorPorts", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

        }
   
        if (reset_hardware)
        {
            switch(func_sel)
            {
                case(NH_SRC_CW):
                {
                    NHSRCCW.NhRfSrcCW       (SRC, current_frequency, test_power_off, RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, source_off_setup);
                }          
                    break;

                case(NH_SRC_MOD_CW):
                {
                    FloatS1D    MHz_waveformI;
                    FloatS1D    MHz_waveformQ;
                    UnsignedM   loop_count  = 0;
                    NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, test_power_off, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true , source_off_setup );
                }
                    break;
           
                default:
                    break;
            }       
    
            RF.Terminate(SRC);

        }            

        StringS filename   = text_file_location;
        StringS testername = SYS.GetTesterName();
        StringS testerOs   = SYS.GetTesterOS();
        UnsignedS TestMonth;
        UnsignedS TestDay;
        UnsignedS TestYear;
        UnsignedS TestHour;
        UnsignedS TestMin;
        UnsignedS TestSec;
        TIME.GetDate( TestMonth, TestDay, TestYear );
        TIME.GetTime( TestHour,  TestMin, TestSec );
        
        filename+= testername+"_"+testerOs+"_"+testerOs2+"_";
        filename+= SerialNumber+"_AllData"+StringS(text_test_description)+"_";
        filename+= (CONV.FloatToString((start_freq)))+"Hz_to_"+CONV.FloatToString((stop_freq))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_";
        filename+= (CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasDataAll[*s1], Ascii);                
  
    }
    
    if (write_data_file)
    {
        StringS filename   = text_file_location;
        StringS testername = SYS.GetTesterName();
        StringS testerOs   = SYS.GetTesterOS();
        UnsignedS TestMonth;
        UnsignedS TestDay;
        UnsignedS TestYear;
        UnsignedS TestHour;
        UnsignedS TestMin;
        UnsignedS TestSec;
        TIME.GetDate( TestMonth, TestDay, TestYear );
        TIME.GetTime( TestHour,  TestMin, TestSec );
        
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll        = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll_m      = filename;
        printf(filename+"\n");

        filename = text_file_location;
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll   = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealErrorDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll_m = filename;
        printf(filename+"\n");


        StringS DataFile = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll , IdeadataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll_m , IdealDataAll_m, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepError_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll, IdeaErrordataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepErrorM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll_m, IdealErrorDataAll_m, DataFile );
    }

    StringS comment_freq    = "URF_Driver_NhSrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhSrcCw_PowerStep";
    StringS comment_nh_box  = "URF_NigtHawk_Module";
   
    printf("FrequencyStep: %f\n", frequency_res);

   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz",   comment_freq,   test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+17);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",    comment_power,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);
    DLOG.Value(FloatM(nh_module_sn),      0.0,    99999999.0, "" , comment_nh_box, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

    if ( measure_bb_tones )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll_usb,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll_car,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll_lsb,        my_config );

        my_config.plotconfig.Title 	   = "NhSrcModCWMsrSuppression";
        PLOT.Basic( "NhSrcMODCWSweep2",    "OutputPower_SrcModCw",      "NhCarSup",     MeasDataAll_cs,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep2",    "OutputPower_SrcModCw",      "NhSS_Sup",     MeasDataAll_sb,        my_config );
    }

    if ( measure_lo )
    {
        my_config.plotconfig.Title 	   = "NhSrcMsrLevel_LO";
        PLOT.Basic( "NhSrcSweepLO1",    "OutputPower_SrcLO",         "LinSpecAn",    MeasDataAll_LO,        my_config );
        PLOT.Basic( "NhSrcSweepLO1",    "OutputPower_SrcLO",         "LinNH",        MeasDataAll2_LO,       my_config );

        my_config.plotconfig.Title 	   = "NhSrcMsrLevel_LO_Diff";
        PLOT.Basic( "NhSrcSweepLO2",    "OutputPower_SrcLODiff",     "LinSpecAn",    MeasDataDiffAll_LO,    my_config );
        PLOT.Basic( "NhSrcSweepLO2",    "OutputPower_SrcLODiff",     "LinNH",        MeasDataDiffAll2_LO,   my_config );
   }
    
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
    PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "LinNH",        MeasDataAll3,           my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "SpecAnData",   LinSpecAnDataAll,       my_config );
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinSpecAn",    LinErSpecAnDataAll,     my_config );
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    if ( measure_harmonic ) 
    {
        my_config.plotconfig.Title 	   = "NhSrc_Harmonics";
        PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "ExpectedData",   ExpectedDataAll,      my_config );
        PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinSpecAnH2",    MeasDataAllx2,        my_config );
        PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH_H2",       MeasDataAll2x2,       my_config );
        PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinSpecAnH3",    MeasDataAllx3,        my_config );
        PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH_H3",       MeasDataAll2x3,       my_config );

        my_config.plotconfig.Title 	   = "NhSrc_Harmonics_Diff";
        PLOT.Basic( "NhSrcSweepHar2",    "OutputPower_SrcLODiff",     "LinSpecAnH2",    MeasDataDiffAllx2,    my_config );
        PLOT.Basic( "NhSrcSweepHar2",    "OutputPower_SrcLODiff",     "LinNH_H2",       MeasDataDiffAll2x2,   my_config );
        PLOT.Basic( "NhSrcSweepHar2",    "OutputPower_SrcLODiff",     "LinSpecAnH3",    MeasDataDiffAllx3,    my_config );
        PLOT.Basic( "NhSrcSweepHar2",    "OutputPower_SrcLODiff",     "LinNH_H3",       MeasDataDiffAll2x3,   my_config );
    }
    my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
    PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBIWaveform",  AwgBbIWaveform,        my_config );
    PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBQWaveform",  AwgBbQWaveform,        my_config );

    fclose(datafile);
}

void SweepNhSrcModOutput_Ext  ( PinM SRC , FloatS rf_source_freq , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test, BoolS use_freq_list , BoolS SinglePort , BoolS SingleFrequency , BoolS ShiftLo )
{
    RF.Initialize();
    ProfileTT::SnapProfileTTimeDetail("SweepTests_Start");

    StringS testerheadtype = SYS.GetTestHeadType();
    
    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    printf("\n");
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");
    if ( testerheadtype == "DMDx" ) 
    {
        printf("TestHead:     DMDx"+testerheadtype+"\n");
    }
    else if ( testerheadtype == "DMD" ) 
    {
        printf("TestHead:     DMD"+testerheadtype+"\n");
    }
    else
    {
        printf("TestHead:     Bench"+testerheadtype+"\n");
    }
    
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_usb     = "NightHawk_Verify_Program";
    StringS         comment_car     = "NightHawk_Verify_Program";
    StringS         comment_lsb     = "NightHawk_Verify_Program";
    StringS         comment_sb      = "NightHawk_Verify_Program";
    StringS         comment_cs      = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_lo      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";
    StringS         comment2_nh     = "NightHawk_Verify_Program";
    StringS         comment3_nh     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;
    
    int             start_num = 20000000;
    FloatS          current_frequency;
    FloatS          measure_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_cable_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;

    static StringS  source_cw_setup     = "NhSourceCw"; 
    static StringS  source_cw_mod_setup = "NhSourceMod"; 
    static StringS  source_off_setup    = "NhSourceOff"; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_cw_mod_setup, SRC, RF_SOURCE_MOD );
        RF.ResolveSetup ( source_cw_mod_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_off_setup );
        firstRun = true;
    }

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN",        cable_freq_list, Ascii);
        if (use_PXA)
        {
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN123321", cable_factor1,   Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN", cable_factor1,   Ascii);
        }
        else
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",       cable_factor1,   Ascii);
        }
        cable_freq_list[44]     = 3.450GHz;
        cable_freq_list[46]     = 3.555GHz;
        cable_freq_list[50]     = 4.405GHz;
        cable_freq_list[52]     = 4.956GHz;
        cable_freq_list[55]     = 5.652GHz;
        cable_freq_list[56]     = 5.850GHz;

        num_points   = cable_freq_list .GetSize();
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    } 
    
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_power - start_power ) / double(num_points_p-1);
    }

    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatM          Output_PwrMTR;
    FloatM          Output_PwrSPEC_LO;
    FloatM          Output_PwrSPEC;
    FloatM          Output_PwrSPEC_usb;
    FloatM          Output_PwrSPEC_lsb;
    FloatM          Output_PwrSPEC_car;
    FloatM          Output_PwrSPEC_lo;
    FloatM          Output_PwrSPECx2;
    FloatM          Output_PwrSPECx3;

    FloatM1D        FreqData                (num_points);               // Frequency Data

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1

    StringS         IdealDataAll            ;
    StringS         IdealErrorDataAll       ;
    StringS         IdealDataAll_m          ;
    StringS         IdealErrorDataAll_m     ;
    StringM1D       LoopDataAll             (num_points);
    StringM1D       LoopErrorDataAll        (num_points);
    StringM1D       LoopDataAll_m           (num_points);
    StringM1D       LoopErrorDataAll_m      (num_points);
    
    
    FloatM1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_usb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_lsb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_car         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_cs          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_sb          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllx2           (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAllx3           (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAllx2       (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAllx3       (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_LO          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll_LO      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasureIdealDataAll        (num_points_p);
    FloatS1D        MeasureIdealErrorDataAll   (num_points_p);
    FloatM1D        MeasureDataAll             (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorSpecAnAll  (num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;

    FloatM          ll              = power_lvl-120dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_spec;        
    FloatM          msr_pwr_spec_usb;        
    FloatM          msr_pwr_spec_lsb;        
    FloatM          msr_pwr_spec_car;        
    FloatM          msr_pwr_spec_cs;        
    FloatM          msr_pwr_spec_sb;        
    FloatM          msr_pwr_spec_lo;        
    FloatM          msr_pwr_spec_lo_diff;        
    FloatM          msr_pwr_spec_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_pwr_spec_2;        
    FloatM          msr_pwr_spec_3;        
    FloatM          msr_pwr_diff_spec_2;        
    FloatM          msr_pwr_diff_spec_3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    UnsignedS       SRC_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn      SpecAnalyzer;
    AgilentPxa      specan;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
        if (use_PXA)
        {
         // specan.Connect("159.75.112.26", 5025);
            specan.Connect("159.75.112.25", 5025);
            StringS id = specan.Idn();
            id.Print();
            specan.Reset();        
        }
        else
        {
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
        }
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
        TIME.Wait       (1.0s);
    }
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    if ( SinglePort) 
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

     // RF.Initialize();
        z       = 0;
        z_count = z;
        if (FreqStart != 1 )
        {
            z_count = (FreqStart*num_points_p)-1;
        }
        if ( !SinglePort) 
        {
           int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        }

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
        {
            if ( use_freq_list )
            {
                current_frequency = cable_freq_list[i_count-1];
                if (SingleFrequency) { current_frequency = cable_freq_list[FreqNum]; }
           
                current_cable_offset = cable_factor1[i_count-1];
                if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum]; }
            }
            else
            {
                current_frequency = start_freq + ((i_count-1)*(frequency_res));
            }
            if (SingleFrequency) { current_frequency = Frequency_one; }
            printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(rf_source_freq));
            printf("Frequency Number: %u     Offset Test Freq = %f\n", (i_count), double(current_frequency));

            msr_pwr_previous      = 0;
            msr_pwr_spec_previous = 0;

            for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
            {
                current_power = start_power + ((j_count-1)*(power_res));
                printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
           
                        ExpectedDataAll[*s1][z_count] = current_power + 0.;
    
                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Src Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCWMod");

                        comment         = "URF_Driver_NhSrcCwMod_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nh      = "URF_Driver_NhSrcCwMod_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_usb     = "URF_Driver_NhSrcCwMod_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_car     = "URF_Driver_NhSrcCwMod_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lsb     = "URF_Driver_NhSrcCwMod_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_sb      = "URF_Driver_NhSrcCwMod_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_cs      = "URF_Driver_NhSrcCwMod_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lo      = "URF_Driver_NhSrcCwMod_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nrpz    = "URF_Driver_NhSrcCwMod_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_dif     = "URF_Driver_NhSrcCwMod_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhSrcCwMod_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin     = "URF_Driver_NhSrcCwMod_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin_err = "URF_Driver_NhSrcCwMod_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_v       = "URF_Driver_NhSrcCwMod_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2_nh     = "URF_Driver_NhSrcCwMod_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3_nh     = "URF_Driver_NhSrcCwMod_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2        = "URF_Driver_NhSrcCwMod_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3        = "URF_Driver_NhSrcCwMod_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num       = 40000000;
                            
                        FloatS1D    MHz_waveformI;
                        FloatS1D    MHz_waveformQ;
                        UnsignedM   loop_count  = 0;
                        NHSRCMOD.NhRfSrcModCw   (SRC, rf_source_freq, current_frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, ShiftLo , source_cw_mod_setup );
                        AwgBbIWaveform           = MHz_waveformI;
                        AwgBbQWaveform           = MHz_waveformQ;    
                    

                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS,  int(*s1) , 10);
                 // rf_rms_voltage          = double(detectorvoltage);
                
                    FreqData[*s1][i_count-1]       = rf_source_freq; //current_frequency; 

                    if ( true )
                    {
                        msr_vpwr[*s1]                      = rf_rms_voltage;
                        MeasDataAll3[*s1][z_count]         = rf_rms_voltage;
                    }

                    if  ( current_power > LO_Change_Power )
                    {
                        LO_Frequency = LO1_Frequency;
                    }
                    else
                    {
                        LO_Frequency = LO2_Frequency;
                    }

                    if  (measure_nrpz)
                    {
                        NhPowerMeter meter;
                        Output_PwrMTR[*s1]              = meter.MeasurePowerDbm     ( rf_source_freq , power_lvl) + OutputOffset;
                        msr_nrpz[*s1]                   = Output_PwrMTR[*s1];
                    }

                    if  (measure_spec)
                    {
    
                        FloatS    meas_range = 10dBm;
                        if      ( current_power <= -90.0dBm )
                        {
                            meas_range = -85dBm;
                        }
                        else if ( current_power <=-60.0dBm )
                        {
                            meas_range = -55dBm;
                        }
                        else 
                        {
                            meas_range = 10dBm;
                        }
                meas_range = 5dBm;


                        if (ShiftLo)
                        {
                            measure_frequency = rf_source_freq;
                        }
                        else
                        {                       
                            measure_frequency = rf_source_freq + current_frequency;
                        }

                        if ( use_freq_list )
                        {
                            if (use_PXA)
                            {
                                Output_PwrSPEC[*s1]          = specan.MeasurePowerT      ( measure_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + current_cable_offset + OutputOffset; 
                             // Output_PwrSPEC[*s1]          = specan.MeasurePower       ( current_frequency, 10.0MHz, 10Hz, -80.0 ) + current_cable_offset; 
                            }
                            else
                            {
                                Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( measure_frequency, meas_range , j_count-1 ) + current_cable_offset + OutputOffset;
                             // Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                            }
                            printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(rf_source_freq), double(Output_PwrSPEC[*s1]), double(current_cable_offset));
                        }
                        else
                        {
                            if (use_PXA)
                            {
                                Output_PwrSPEC[*s1]          = specan.MeasurePowerT      ( measure_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + OutputOffset; 
                            }
                            else
                            {
                                Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( measure_frequency, meas_range , j_count-1 ) + OutputOffset;
                            }
                        }
                        if  (manual_check)
                        {
                            int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                        }
       
                        msr_pwr[*s1]                         = Output_PwrSPEC[*s1];
    
                        MeasureIdealDataAll[j_count-1]       = ExpectedDataAll[*s1][j_count-1];
                        MeasDataAll[*s1][z_count]            = Output_PwrSPEC[*s1];
                        MeasureDataAll[*s1][j_count-1]       = Output_PwrSPEC[*s1];
                        msr_err_specan[*s1]                  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasDataErrorSpecAnAll[*s1][z_count] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasureDataErrorSpecAnAll[*s1][j_count-1] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                        MeasureIdealErrorDataAll[j_count-1]  = 0.0;
                        
                        msr_lin_specan[*s1]                  = msr_pwr_previous[*s1] - msr_pwr[*s1];
                        msr_lin_specan_err[*s1]              = msr_lin_specan[*s1] + power_res;
                        if ( j_count == 1 )
                        {
                            msr_lin_specan[*s1]              = (-1*power_res);
                            msr_lin_specan_err[*s1]          = 0.0;
                        }
                        LinSpecAnDataAll[*s1][z_count]       = msr_lin_specan[*s1];
                        LinErSpecAnDataAll[*s1][z_count]     = msr_lin_specan_err[*s1];
        
                        FloatM                                  power_meas;
                        FloatM                                  calc_power_meas;
                        FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                        FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    
                        if ( measure_bb_tones ) 
                        {

                            if (ShiftLo)
                            {
                                measure_frequency = rf_source_freq;
                            }
                            else
                            {                       
                                measure_frequency = rf_source_freq + current_frequency;
                            }

                            if (use_PXA)
                            {
                                Output_PwrSPEC_usb[*s1]                = specan.MeasurePowerT      ( measure_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + OutputOffset; 
                            }   
                            else
                            {
                                Output_PwrSPEC_usb[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( measure_frequency , meas_range , j_count-1 ) + OutputOffset;
                            }
                            MeasDataAll_usb[*s1][z_count]            = Output_PwrSPEC_usb[*s1];
                            msr_pwr_spec_usb[*s1]                    = Output_PwrSPEC_usb[*s1];
    
                            if (ShiftLo)
                            {
                                measure_frequency = rf_source_freq - current_frequency;
                            }
                            else
                            {                       
                                measure_frequency = rf_source_freq;
                            }

                            if (use_PXA)
                            {
                                Output_PwrSPEC_car[*s1]                = specan.MeasurePowerT      ( measure_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + OutputOffset; 
                            }
                            else
                            {
                                Output_PwrSPEC_car[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( measure_frequency, meas_range , j_count-1 ) + OutputOffset;
                            }
                            MeasDataAll_car[*s1][z_count]            = Output_PwrSPEC_car[*s1];
                            msr_pwr_spec_car[*s1]                    = Output_PwrSPEC_car[*s1];

                            MeasDataAll_cs[*s1][z_count]             = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_car[*s1];
                            msr_pwr_spec_cs[*s1]                     = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_car[*s1];

                            if (ShiftLo)
                            {
                                measure_frequency = rf_source_freq - (2*current_frequency);
                            }
                            else
                            {                       
                                measure_frequency = rf_source_freq - current_frequency;
                            }

                            if (use_PXA)
                            {
                                Output_PwrSPEC_lsb[*s1]                = specan.MeasurePowerT      ( measure_frequency , spec_span, spec_rbw, meas_range , j_count-1 ) + OutputOffset; 
                            }
                            else
                            {
                                Output_PwrSPEC_lsb[*s1]                = GPIBSPECAN.SetMeasSpecAn  ( measure_frequency , meas_range , j_count-1 ) + OutputOffset;
                            }
                            MeasDataAll_lsb[*s1][z_count]            = Output_PwrSPEC_lsb[*s1];
                            msr_pwr_spec_lsb[*s1]                    = Output_PwrSPEC_lsb[*s1];
        
                            MeasDataAll_sb[*s1][z_count]             = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_lsb[*s1];
                            msr_pwr_spec_sb[*s1]                     = Output_PwrSPEC_usb[*s1] - Output_PwrSPEC_lsb[*s1];
                        }
                }

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM          ll_mod = ExpectedDataAll[*s1][z_count] - limit_value;
                FloatM          hl_mod = ExpectedDataAll[*s1][z_count] + limit_value;

                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[*s1]),        double(msr_lin_specan_err[*s1]));
                DLOG.Value(msr_pwr,                     ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_err_specan,              -limit_value, limit_value,  "dB",  comment_err,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+2);
                DLOG.Value(msr_lin_specan,              lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+3);
                DLOG.Value(msr_lin_specan_err,          -limit_value, limit_value,  "dB",  comment_lin_err,   test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+4);

                if ( true )
                {
                    DLOG.Value(msr_vpwr,                0.0, 5.0,       "V", comment_v,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+5);
                }

                if ( measure_bb_tones )
                {
                    DLOG.Value(msr_pwr_spec_usb,        ll, hl,         "dBm", comment_usb,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+12);
                    DLOG.Value(msr_pwr_spec_car,        ll, hl,         "dBm", comment_car,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+13);
                    DLOG.Value(msr_pwr_spec_lsb,        ll, hl,         "dBm", comment_lsb,          test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+14);
                    DLOG.Value(msr_pwr_spec_cs,         30, 80,         "dBm", comment_cs,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+15);
                    DLOG.Value(msr_pwr_spec_sb,         30, 80,         "dBm", comment_sb,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+16);
                }
            
                msr_pwr_spec_previous = msr_pwr_spec;
                msr_pwr_previous    = msr_pwr;
                z_count++;
            }

            StringS filename   = text_file_location;
            StringS testername = SYS.GetTesterName();
            StringS testerOs   = SYS.GetTesterOS();
            UnsignedS TestMonth;
            UnsignedS TestDay;
            UnsignedS TestYear;
            UnsignedS TestHour;
            UnsignedS TestMin;
            UnsignedS TestSec;
            TIME.GetDate( TestMonth, TestDay, TestYear );
            TIME.GetTime( TestHour,  TestMin, TestSec );

            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataAll[*s1],             Ascii);                
            }


            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll_m[*s1][i_count-1] = filename;


            power_sweep_name  = "PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweep_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweep_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            power_sweep_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
            
            PlotConfiguration my_config         = PLOT.GetConfigLine();
            my_config.xaxisconfig.Label 		     = "PowerStep";
            my_config.xaxisconfig.Units 		     = ""; // "dB";
            my_config.xaxisconfig.Multiplier 	   = (-1*power_res);
            my_config.xaxisconfig.Offset 	     = start_power;
            my_config.xaxisconfig.Precision      = 7;
            my_config.yaxisconfig.Label         = "dB";
            my_config.yaxisconfig.Precision 	   = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

            my_config.plotconfig.Title 	        = power_sweep_name;
            PLOT.Basic( "NhSrcSweepPorts",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
            PLOT.Basic( "NhSrcSweepPorts",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
            filename = text_file_location;
            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataErrorSpecAnAll[*s1],  Ascii);
            }

            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll_m[*s1][i_count-1] = filename;

            power_sweeperror_name  = "PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweeperror_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweeperror_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
            power_sweeperror_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));

            my_config.plotconfig.Title 	        = power_sweeperror_name;
            PLOT.Basic( "NhSrcSweepErrorPorts", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

        }
   
        if (reset_hardware)
        {
            FloatS1D    MHz_waveformI;
            FloatS1D    MHz_waveformQ;
            
            UnsignedM   loop_count  = 0;
            NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, test_power_off, MHz_waveformI, MHz_waveformQ, loop_count , RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true , source_off_setup);   
            RF.Terminate(SRC);

        }            
  
    }
    
    if (write_data_file)
    {
        StringS filename   = text_file_location;
        StringS testername = SYS.GetTesterName();
        StringS testerhead = SYS.GetTestHeadType();
        StringS testerOs   = SYS.GetTesterOS();
        UnsignedS TestMonth;
        UnsignedS TestDay;
        UnsignedS TestYear;
        UnsignedS TestHour;
        UnsignedS TestMin;
        UnsignedS TestSec;
        TIME.GetDate( TestMonth, TestDay, TestYear );
        TIME.GetTime( TestHour,  TestMin, TestSec );
        
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll        = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll_m      = filename;
        printf(filename+"\n");

        filename = text_file_location;
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll   = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealErrorDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll_m = filename;
        printf(filename+"\n");


        StringS DataFile = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll , IdeadataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll_m , IdealDataAll_m, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepError_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll, IdeaErrordataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepErrorM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll_m, IdealErrorDataAll_m, DataFile );
    }

    StringS comment_freq    = "URF_Driver_NhSrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhSrcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+17);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

    if ( measure_bb_tones )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll_usb,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll_car,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll_lsb,        my_config );

        my_config.plotconfig.Title 	   = "NhSrcModCWMsrSuppression";
        PLOT.Basic( "NhSrcMODCWSweep2",    "OutputPower_SrcModCw",      "NhCarSup",     MeasDataAll_cs,        my_config );
        PLOT.Basic( "NhSrcMODCWSweep2",    "OutputPower_SrcModCw",      "NhSS_Sup",     MeasDataAll_sb,        my_config );
    }
    
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
    PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "LinNH",        MeasDataAll3,           my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "SpecAnData",   LinSpecAnDataAll,       my_config );
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinSpecAn",    LinErSpecAnDataAll,     my_config );
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );
  
    my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
    PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBIWaveform",  AwgBbIWaveform,        my_config );
    PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBQWaveform",  AwgBbQWaveform,        my_config );


    fclose(datafile);
}


void SweepNhMsrInput_Ext  ( PinM SRC, PinM MSR, NhRfMode_ext rf_driver_mode ,  NhFunctionSel_ext func_sel , NhModulationType_ext sel_nh_mod , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test , BoolS test_loopback, BoolS use_freq_list, BoolS SingleFrequency)
{

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");

    if (false)
    {
        RF.DriverCommand ("DATAVIEWER_ON");
    }
    else
    {
        RF.DriverCommand ("DATAVIEWER_OFF");
    }

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";

    BoolS           firstRun        = true;
    
    int             start_num = 10000000;
    FloatS          current_frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_msr_power_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        cal_factor3;
    FloatS1D        cal_factor4;
    FloatS1D        cal_factor5;

    static StringS  source_cw_setup      =comment; 
    static StringS  measure_cw_setup     =comment; 
    static StringS  measure_cw_mod_setup =comment; 
    static StringS  source_off_setup     =comment; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,      SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( measure_cw_setup,     MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_cw_setup );
        RF.DefineSetup  ( measure_cw_mod_setup, MSR, RF_MEASURE );
        RF.ResolveSetup ( measure_cw_mod_setup );
        RF.DefineSetup  ( source_off_setup,     MSR, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_off_setup );
        firstRun = false;
    }

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;

    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FreqCall.NightHawkCTListRev1.CableCF_SN",       cal_freq_list, Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcCal.NightHawkCTListRev1.0dBm.CableCF_SN",    cal_factor1,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcCal.NightHawkCTListRev1.n40dBm.CableCF_SN",  cal_factor2,   Ascii);
     // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcEr.Port4SourcePowerError",                   cal_factor3,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcEr.Port4SourcePowerErrorShort",              cal_factor3,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN20130322",                   cal_factor4,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SpecAn_Offset_AllFreq",                         cal_factor5,   Ascii);
        num_points   = cal_freq_list .GetSize();
        cal_freq_list[44]     = 3.450GHz;
        cal_freq_list[46]     = 3.555GHz;
        cal_freq_list[50]     = 4.405GHz;
        cal_freq_list[52]     = 4.956GHz;
        cal_freq_list[55]     = 5.652GHz;
        cal_freq_list[56]     = 5.850GHz;
        
        for ( int freq_count = 1 ; freq_count <=  num_points ; freq_count++ )
        {
            current_frequency = cal_freq_list[freq_count-1];
          // printf("Frequency Number: %u     Test Freq = %f\n", (freq_count), double(current_frequency));
        
        }
        
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
 
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_power - start_power ) / double(num_points_p-1);
    }
    
    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
 
    FloatS1D        FreqData(num_points);   // Frequency Data
    FloatS1D        MeasData1(num_points);  // Fundmental Meas 1
    FloatS1D        MeasData2(num_points);  // 2nd Harmonic Meas
    FloatS1D        MeasData3(num_points);  // 3rd Harmonic Meas
    FloatS1D        MeasData4(num_points);  // Src Det Output Voltage
    FloatS1D        MeasData5(num_points);  // Nrpz Meas
    FloatS1D        DiffData1(num_points);  

    FloatM1D        MeasDataTimeDomain;
    FloatM1D        MeasDataFreqDomain;
    FloatM2D        MeasDataTimeDomain_m;
    FloatM2D        MeasDataFreqDomain_m;

    FloatS1D        AwgBbWaveform           (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatM1D        DigTimeDomain           (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain           (AWG_CW_WAVEFORM_SIZE/2+1);

    FloatS1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1
    
    FloatS          rbw;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-100dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_nh;        
    FloatM          msr_pwr_nh_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin;        
    FloatM          msr_lin_err;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    IntS            nhport_number;

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // = "dB";
    my_config.xaxisconfig.Multiplier 	 = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 5;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	    = 5;
    my_config.plotconfig.Title 	        = "NhMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;

    GpibSpecAn SpecAnalyzer;

    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    printf("MeasureNightHawk Start:\n");
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    z       = 0;
    z_count = z;
    if (FreqStart != 1 )
    {
        z_count = (FreqStart*num_points_p)-1;
    }

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);
    
    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    RunTime.SetActiveSites(SITE_2);
    Sites   SaveSites = ActiveSites;

    for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
    {
        if ( use_freq_list )
        {
            current_frequency = cal_freq_list[i_count-1];
            if (SingleFrequency) { current_frequency = cal_freq_list[FreqNum]; }
        }
        else
        {
            current_frequency = start_freq + ((i_count-1)*(frequency_res));
        }
        printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

        msr_pwr_previous    = 0;
        msr_pwr_nh_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));
            if ( current_power <= -40)
            {
                current_power_offset = cal_factor2[i_count-1];
                if (SingleFrequency) { current_power_offset = cal_factor2[FreqNum]; }
            }
            else
            {
                current_power_offset = cal_factor1[i_count-1];
                if (SingleFrequency) { current_power_offset = cal_factor1[FreqNum]; }
            }

            current_msr_power_offset = cal_factor4[i_count-1];
            if (SingleFrequency) { current_msr_power_offset = cal_factor4[FreqNum]; }

            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));

            ExpectedDataAll[z_count] = current_power + 0.;


//pl       
            switch(func_sel)
            {
                case(NH_MSR_CW):
                {
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }

                            comment         = "URF_Driver_NhMsr_MeasSpec_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nh      = "URF_Driver_NhMsr_MeasNh_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nrpz    = "URF_Driver_NhMsr_MeasNrpz_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_dif     = "URF_Driver_NhMsr_MeasDif_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_err     = "URF_Driver_NhMsr_MeasPowerEr_"    +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin     = "URF_Driver_NhMsr_MeasLin_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin_err = "URF_Driver_NhMsr_MeasLinErr_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_v       = "URF_Driver_NhMsr_MeasV_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2        = "URF_Driver_NhMsr_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3        = "URF_Driver_NhMsr_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            static StringS  measure_cw_setup =comment; 
                            start_num = 50000000;

                            FloatS                      meas_range = current_power + 3.0dBm;       // current_power + 5.0dBm;
                         // FloatS                      meas_range = 5.0dBm;       // current_power + 5.0dBm;
                            FloatM                      power_meas;
                            FloatM                      calc_power_meas;
                            FloatM1D                    time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                            FloatM1D                    freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                            IntS                        number_measure_setups;

                            if ( current_frequency <= 299MHz ) 
                            {
                                calc_power_meas          = ExpectedDataAll[z_count];
                            }
                            else
                            {
                                if (test_loopback)
                                {
                                    current_power_offset    = cal_factor3[i_count-1];
                                    if (SingleFrequency) { current_power_offset    = cal_factor3[FreqNum] ; } // current_power_offset = cal_factor2[FreqNum]; }
                                    NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power+current_power_offset , RF_PERFORMANCE_HIGH_LINEARITY ,  rf_wait_test, source_cw_setup);
                                    printf("SRC NH Freq: %f     Level: %f    OffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset));
                                }
                                else
                                {
                                    gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 1 );
                                    std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power+current_power_offset)));
                                    gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                                    std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                                    gpibGen_send_freq_string    ( GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                                    printf("SRC Spec Freq: %f     Level: %f    OffsetLevel: %f   MsrOffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset), double(current_msr_power_offset));
                                }
                            
                                ProfileTT::SnapProfileTTime("Test_StartCW Meas");
                                NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_setup);
                             // NHMISCRF.NhRfCheckSetups    ( MSR       ,  NH_MEASURE, number_measure_setups );
    
                                calc_power_meas             = calc_power_meas + current_msr_power_offset;
                            }

                            printf("Frequency Meas Number: %u     Measure Range = %f  Measure Power = %f\n", (i_count), double(meas_range), double(calc_power_meas[SITE_1]));
                            power_meas                  = calc_power_meas ; // power_meas;
                            calc_power_meas             = calc_power_meas ;
    
                            DigTimeDomain               = time_domain_meas;
                            DigFreqDomain               = freq_domain_meas;
    
                            MeasDataTimeDomain          = time_domain_meas;
                            MeasDataFreqDomain          = freq_domain_meas;
                            msr_pwr                     = power_meas;
                            
                            msr_pwr_nh                  = calc_power_meas[SITE_1];
                            MeasData1[i_count-1]        = power_meas[SITE_1];
                            MeasDataAll[z_count]        = calc_power_meas[SITE_1];

                            msr_err                         = -1*(ExpectedDataAll[z_count] - msr_pwr_nh);
                            MeasDataErrorAll[z_count]       = -1*(ExpectedDataAll[z_count] - msr_pwr_nh[SITE_1]);

                            msr_lin                         = (msr_pwr_nh_previous - msr_pwr_nh);
                            msr_lin_err                     = msr_lin + power_res;
                            if ( j_count == 1 )
                            {
                                msr_lin                     = (-1*power_res);
                                msr_lin_err                 = 0.0;
                            }
                            LinDataAll[z_count]             = msr_lin[SITE_1];
                            LinErDataAll[z_count]           = msr_lin_err[SITE_1];
    
                            printf("Msr finished\n");
                           
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }

                            j = i_count;

                            FloatM          ll_mod = ExpectedDataAll[z_count] - limit_value;
                            FloatM          hl_mod = ExpectedDataAll[z_count] + limit_value;

                            DLOG.Value(msr_pwr,           ll_mod,hl_mod,              "dBm", comment,           test_bin, test_failed, start_num +(i_mul*i_count)+(j_mul*j_count)+21);
                            if (false)
                            {
                                DLOG.Value(msr_err,     -limit_value, limit_value,  "dB",  comment_err,        test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+22);
                                DLOG.Value(msr_lin,      lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+23);
                                DLOG.Value(msr_lin_err, -limit_value, limit_value,  "dB",  comment_lin_err,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+24);
                            }

                            TIME.Wait   ( rf_wait_test );                            
                            
                            if (false)
                            {
                                my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
                                PLOT.Basic( "NhDigTimeWavform1",       "DigMeasTimeWaveform",    "DigTimeBBWaveform",  DigTimeDomain,        my_config );

                                my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
                                PLOT.Basic( "NhDigFreqWavform1",       "DigMeasFreqWaveform",    "DigFreqBBWaveform",  DigFreqDomain,        my_config );
                            }
                            RunTime.Breakpoint("MeasVerify", "Test_1");
 
                            break;
                        }
                        default:
                        {
                            break;
                        }

                    }

                    TIME.Wait   ( rf_wait_test );

                 // FloatS Output_Pwr       = GPIBSPECAN.SetMeasSpecAn( current_frequency , 10.0 );
                 // printf("MSR LO Measure SpecAn Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(Output_Pwr));
            
                    break;
                }

                case(NH_MSR_MOD):
                {
                    printf("MeasureNightHawk Test Start:\n");

                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }

                            comment                     = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";

                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 1 );
                            std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
                            std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
    
                            FloatS                      meas_range = 0.0dBm;
                            FloatM                      power_meas;
                            FloatM                      calc_power_meas;
                            FloatM1D                    time_domain_meas(4096);
                            FloatM1D                    freq_domain_meas(4096/2+1);
                            NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, 1, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_mod_setup);
                            MeasDataTimeDomain          = time_domain_meas;
                        
                            msr_pwr                     = power_meas;
                         // MeasData1[i_count-1]        = power_meas[0];
                            
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }

                            j = i_count;
                            DLOG.Value                  (MSR, msr_pwr, 0.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100*j)+31);

                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
                            junk_string                 = std::string (CONV.FloatToString(FloatS(test_power_off)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
                            junk_string2                = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
    
                            break;
                        }
                        default:
                        {
                            break;
                        }

                    }

                    TIME.Wait   ( rf_wait_test );

                 // FloatS Output_Pwr       = GPIBSPECAN.SetMeasSpecAn( current_frequency , 10.0 );
                 // printf("MSR LO Measure SpecAn Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(Output_Pwr));
                
                break;
                }
                default:
                {           
                    break;
                }                           
            }

            TIME.Wait   ( rf_wait_test );
            msr_pwr_nh_previous = msr_pwr_nh;
            msr_pwr_previous    = msr_pwr;
            z_count++;
        }

        if (test_loopback)
        {
            NHSRCCW.NhRfSrcCW           (SRC, test_frequency_off, test_power_off, RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, source_cw_setup);
        }
        else
        {                            
            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
            std::string junk_string     = std::string (CONV.FloatToString(test_power_off));
            gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
            std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
            gpibGen_send_freq_string    ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);
        }

    }

    StringS comment_freq    = "URF_Driver_NhMsrCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhMsrCw_PowerStep";

    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+41);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+42);

    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // = "dB";
    my_config.xaxisconfig.Multiplier 	 = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 5;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	    = 5;
    my_config.plotconfig.Title 	        = "NhMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData",       MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH",        MeasDataErrorAll,       my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    RunTime.Breakpoint("MeasVerify", "Test_2");

    fclose(datafile);
}

void SweepNhMsrInputTriggered_Ext  ( PinM MSR,  FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS trigger_level , FloatS rf_wait_test , BoolS use_freq_list, BoolS SingleFrequency)
{

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    FloatS nh_module_sn = CONV.StringToFloat(SerialNumber);
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");

    if (false)
    {
        RF.DriverCommand ("DATAVIEWER_ON");
    }
    else
    {
        RF.DriverCommand ("DATAVIEWER_OFF");
    }

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";

    BoolS           firstRun        = true;
    
    int             start_num = 10000000;
    FloatS          current_frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_msr_power_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        cal_factor3;
    FloatS1D        cal_factor4;
    FloatS1D        cal_factor5;
    firstRun        = true;


    static StringS  measure_cw_setup     ="NightHawkMsr_TrigInternal"; 
    RF.DeleteSetup  (measure_cw_setup);
    if (firstRun)
    {
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( measure_cw_setup,     MSR, RF_MEASURE  );
        RF.ResolveSetup ( measure_cw_setup );
        firstRun = true;
    }

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;

    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FreqCall.NightHawkCTListRev1.CableCF_SN",       cal_freq_list, Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcCal.NightHawkCTListRev1.0dBm.CableCF_SN",    cal_factor1,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcCal.NightHawkCTListRev1.n40dBm.CableCF_SN",  cal_factor2,   Ascii);
     // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcEr.Port4SourcePowerError",                   cal_factor3,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SrcEr.Port4SourcePowerErrorShort",              cal_factor3,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN20130322",                   cal_factor4,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/SpecAn_Offset_AllFreq",                         cal_factor5,   Ascii);
        num_points   = cal_freq_list .GetSize();
        cal_freq_list[44]     = 3.450GHz;
        cal_freq_list[46]     = 3.555GHz;
        cal_freq_list[50]     = 4.405GHz;
        cal_freq_list[52]     = 4.956GHz;
        cal_freq_list[55]     = 5.652GHz;
        cal_freq_list[56]     = 5.850GHz;
        
        for ( int freq_count = 1 ; freq_count <=  num_points ; freq_count++ )
        {
            current_frequency = cal_freq_list[freq_count-1];
          // printf("Frequency Number: %u     Test Freq = %f\n", (freq_count), double(current_frequency));
        
        }
        
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
 
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_power - start_power ) / double(num_points_p-1);
    }
    
    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
 
    FloatS1D        FreqData(num_points);   // Frequency Data
    FloatS1D        MeasData1(num_points);  // Fundmental Meas 1
    FloatS1D        MeasData2(num_points);  // 2nd Harmonic Meas
    FloatS1D        MeasData3(num_points);  // 3rd Harmonic Meas
    FloatS1D        MeasData4(num_points);  // Src Det Output Voltage
    FloatS1D        MeasData5(num_points);  // Nrpz Meas
    FloatS1D        DiffData1(num_points);  

    FloatM1D        MeasDataTimeDomain;
    FloatM1D        MeasDataFreqDomain;
    FloatM2D        MeasDataTimeDomain_m;
    FloatM2D        MeasDataFreqDomain_m;

    FloatS1D        AwgBbWaveform           (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatM1D        DigTimeDomain           (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain           (AWG_CW_WAVEFORM_SIZE/2+1);

    FloatS1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1
    
    FloatS          rbw;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-100dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_nh;        
    FloatM          msr_pwr_nh_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin;        
    FloatM          msr_lin_err;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    IntS            nhport_number;

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // = "dB";
    my_config.xaxisconfig.Multiplier 	 = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 5;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	    = 5;
    my_config.plotconfig.Title 	        = "NhMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;

    GpibSpecAn SpecAnalyzer;

    GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );

    printf("MeasureNightHawk Start:\n");
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    z       = 0;
    z_count = z;
    if (FreqStart != 1 )
    {
        z_count = (FreqStart*num_points_p)-1;
    }

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);
    
    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

//    RunTime.SetActiveSites(SITE_2);
//    Sites   SaveSites = ActiveSites;

    for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
    {
        if ( use_freq_list )
        {
            current_frequency = cal_freq_list[i_count-1];
            if (SingleFrequency) { current_frequency = cal_freq_list[FreqNum]; }
        }
        else
        {
            current_frequency = start_freq + ((i_count-1)*(frequency_res));
        }
        printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

        msr_pwr_previous    = 0;
        msr_pwr_nh_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));
            if ( current_power <= -40)
            {
                current_power_offset = cal_factor2[i_count-1];
                if (SingleFrequency) { current_power_offset = cal_factor2[FreqNum]; }
            }
            else
            {
                current_power_offset = cal_factor1[i_count-1];
                if (SingleFrequency) { current_power_offset = cal_factor1[FreqNum]; }
            }

            current_msr_power_offset = cal_factor4[i_count-1];
            if (SingleFrequency) { current_msr_power_offset = cal_factor4[FreqNum]; }

            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));

            ExpectedDataAll[z_count] = current_power + 0.;

            if (show_test_details)
            {
                printf("Msr Diagnostic Driver\n");
            }

            comment         = "URF_Driver_NhMsr_MeasSpec_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_nh      = "URF_Driver_NhMsr_MeasNh_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_nrpz    = "URF_Driver_NhMsr_MeasNrpz_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_dif     = "URF_Driver_NhMsr_MeasDif_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_err     = "URF_Driver_NhMsr_MeasPowerEr_"    +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lin     = "URF_Driver_NhMsr_MeasLin_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lin_err = "URF_Driver_NhMsr_MeasLinErr_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_v       = "URF_Driver_NhMsr_MeasV_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment2        = "URF_Driver_NhMsr_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment3        = "URF_Driver_NhMsr_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            static StringS  measure_cw_setup =comment; 
            start_num = 50000000;

            FloatS                      meas_range = current_power + 3.0dBm;       // current_power + 5.0dBm;
         // FloatS                      meas_range = 5.0dBm;       // current_power + 5.0dBm;
            FloatM                      power_meas;
            FloatM                      calc_power_meas;
            FloatM1D                    time_domain_meas(AWG_CW_WAVEFORM_SIZE);
            FloatM1D                    freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
            IntS                        number_measure_setups;

            if ( current_frequency <= 299MHz ) 
            {
                calc_power_meas          = ExpectedDataAll[z_count];
            }
            else
            {
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 1 );
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power+current_power_offset)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str()   , junk_string.size(), 0 );
                std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                gpibGen_send_freq_string    ( GPIB_Addr_Gen  , GPIB_Src_Side , junk_string2.c_str()  , junk_string2.size(), 0);
                printf("SRC Spec Freq: %f     Level: %f    OffsetLevel: %f   MsrOffsetLevel: %f\n", double(current_frequency), double(current_power), double(current_power_offset), double(current_msr_power_offset));
                            
                ProfileTT::SnapProfileTTime("Test_StartCW Meas");
                if (true)
                {
                    NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, measure_cw_setup);
                 // NHMISCRF.NhRfCheckSetups    ( MSR       ,  NH_MEASURE, number_measure_setups );
                }
                else
                {
                    NHMSRCW.NhRFMsrCW_ResBWTrig             ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, 1 , trigger_level, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, measure_cw_setup);
                    NHMSRCW.NhRFMsrCaptureCW_ResBWTrig      ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas,  measure_cw_setup);
                }
             // NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups );

    
                calc_power_meas             = calc_power_meas + current_msr_power_offset;
            }

            printf("Frequency Meas Number: %u     Measure Range = %f  Measure Power = %f\n", (i_count), double(meas_range), double(calc_power_meas[SITE_1]));
            power_meas                  = calc_power_meas ; // power_meas;
            calc_power_meas             = calc_power_meas ;
    
            DigTimeDomain               = time_domain_meas;
            DigFreqDomain               = freq_domain_meas;

            MeasDataTimeDomain          = time_domain_meas;
            MeasDataFreqDomain          = freq_domain_meas;
            msr_pwr                     = power_meas;
                            
            msr_pwr_nh                  = calc_power_meas[SITE_1];
            MeasData1[i_count-1]        = power_meas[SITE_1];
            MeasDataAll[z_count]        = calc_power_meas[SITE_1];

            msr_err                         = -1*(ExpectedDataAll[z_count] - msr_pwr_nh);
            MeasDataErrorAll[z_count]       = -1*(ExpectedDataAll[z_count] - msr_pwr_nh[SITE_1]);

            msr_lin                         = (msr_pwr_nh_previous - msr_pwr_nh);
            msr_lin_err                     = msr_lin + power_res;
            if ( j_count == 1 )
            {
                msr_lin                     = (-1*power_res);
                msr_lin_err                 = 0.0;
            }
            LinDataAll[z_count]             = msr_lin[SITE_1];
            LinErDataAll[z_count]           = msr_lin_err[SITE_1];
    
            printf("Msr finished\n");
                           
            if(manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

            j = i_count;

            FloatM          ll_mod = ExpectedDataAll[z_count] - limit_value;
            FloatM          hl_mod = ExpectedDataAll[z_count] + limit_value;

             DLOG.Value(msr_pwr,           ll_mod,hl_mod,              "dBm", comment,           test_bin, test_failed, start_num +(i_mul*i_count)+(j_mul*j_count)+21);
            if (false)
            {
                DLOG.Value(msr_err,     -limit_value, limit_value,  "dB",  comment_err,        test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+22);
                DLOG.Value(msr_lin,      lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+23);
                DLOG.Value(msr_lin_err, -limit_value, limit_value,  "dB",  comment_lin_err,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+24);
            }

            TIME.Wait   ( rf_wait_test );                            
                         
            if (false)
            {
                my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
                PLOT.Basic( "NhDigTimeWavform1",       "DigMeasTimeWaveform",    "DigTimeBBWaveform",  DigTimeDomain,        my_config );

                my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
                PLOT.Basic( "NhDigFreqWavform1",       "DigMeasFreqWaveform",    "DigFreqBBWaveform",  DigFreqDomain,        my_config );
            }

            RunTime.Breakpoint("MeasVerify", "Test_1");
            TIME.Wait   ( rf_wait_test );

         // FloatS Output_Pwr       = GPIBSPECAN.SetMeasSpecAn( current_frequency , 10.0 );
         // printf("MSR LO Measure SpecAn Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(Output_Pwr));
         
            TIME.Wait   ( rf_wait_test );
            msr_pwr_nh_previous = msr_pwr_nh;
            msr_pwr_previous    = msr_pwr;
            z_count++;
        }
        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  GPIB_Src_Side , 0 );
        std::string junk_string     = std::string (CONV.FloatToString(test_power_off));
        gpibGen_send_level_string   ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string.c_str() , junk_string.size(), 0 );
        std::string junk_string2    = std::string (CONV.FloatToString(test_frequency_off/1Hz));
        gpibGen_send_freq_string    ( GPIB_Addr_Gen ,  GPIB_Src_Side , junk_string2.c_str() , junk_string2.size(), 0);        

    }

    StringS comment_freq    = "URF_Driver_NhMsrCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhMsrCw_PowerStep";

    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+41);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+42);

    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // = "dB";
    my_config.xaxisconfig.Multiplier 	 = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 5;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	    = 5;
    my_config.plotconfig.Title 	        = "NhMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData",       MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH",        MeasDataErrorAll,       my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    RunTime.Breakpoint("MeasVerify", "Test_2");

    fclose(datafile);
}


void SweepNhLjcOutput_Ext  ( PinM LJC, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test, BoolS use_freq_list , BoolS UsePowerMeter , BoolS SinglePort , BoolS SingleFrequency )
{
    RF.Initialize();
    ProfileTT::SnapProfileTTimeDetail("SweepTests_Start");

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_usb     = "NightHawk_Verify_Program";
    StringS         comment_car     = "NightHawk_Verify_Program";
    StringS         comment_lsb     = "NightHawk_Verify_Program";
    StringS         comment_sb      = "NightHawk_Verify_Program";
    StringS         comment_cs      = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_lo      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";
    StringS         comment2_nh     = "NightHawk_Verify_Program";
    StringS         comment3_nh     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;
    IntS            number_freq;
    
    int             start_num = 20000000;
    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_cable_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;

    static StringS  source_ljc_setup     = "NhSourceLjc"; 
    static StringS  source_ljc_off_setup    = "NhSourceLjcOff"; 
    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_ljc_setup,     LJC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_ljc_setup );
        RF.DefineSetup  ( source_ljc_off_setup,    LJC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_ljc_off_setup );
        firstRun = true;
    }

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( use_freq_list )
    {
     // MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN",        cable_freq_list, Ascii);
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListLJC.txt",           cable_freq_list, Ascii);
        if (use_PXA)
        {
         // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN123321", cable_factor1,   Ascii);
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN", cable_factor1,   Ascii);
        }
        else
        {
            MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",       cable_factor1,   Ascii);
        }
//        cable_freq_list[33-1] = 4.956GHz;
//        cable_freq_list[35-1] = 5.652GHz;

        num_points   = cable_freq_list .GetSize();
        number_freq  = int(num_points);
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    } 
    
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_power - start_power ) / double(num_points_p-1);
    }

    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatM          Output_PwrMTR;
    FloatM          Output_PwrSPEC_LO;
    FloatM          Output_PwrSPEC;
    FloatM          Output_PwrSPEC_usb;
    FloatM          Output_PwrSPEC_lsb;
    FloatM          Output_PwrSPEC_car;
    FloatM          Output_PwrSPEC_lo;
    FloatM          Output_PwrSPECx2;
    FloatM          Output_PwrSPECx3;

    FloatM1D        FreqData                (num_points);               // Frequency Data

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1

    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
 // StringS         IdealDataAll            ;
    StringS         IdealErrorDataAll       ;
    StringS         IdealDataAll_m          ;
    StringS         IdealErrorDataAll_m     ;
    StringM1D       LoopDataAll             (num_points);
    StringM1D       LoopErrorDataAll        (num_points);
    StringM1D       LoopDataAll_m           (num_points);
    StringM1D       LoopErrorDataAll_m      (num_points);
    
    
    FloatM1D        FreqDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasureIdealDataAll        (num_points_p);
    FloatS1D        MeasureIdealErrorDataAll   (num_points_p);
    FloatM1D        MeasureDataAll             (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorSpecAnAll  (num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;

    FloatM          ll              = power_lvl-120dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_spec;        
    FloatM          msr_pwr_spec_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    UnsignedS       LJC_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn      SpecAnalyzer;
    AgilentPxa      specan;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
        if (use_PXA)
        {
            specan.Connect("159.75.112.25", 5025);
            StringS id = specan.Idn();
            id.Print();
            specan.Reset();        
        }
        else
        {
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
        }
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
        TIME.Wait       (1.0s);
    }
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/LJC.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    if ( SinglePort) 
    {
        RunTime.SetActiveSites(SITE_3);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

     // RF.Initialize();
        z       = 0;
        z_count = z;
        if (FreqStart != 1 )
        {
            z_count = (FreqStart*num_points_p)-1;
        }
        if ( !SinglePort) 
        {
           int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        }

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
        {
            if ( use_freq_list )
            {
                current_frequency = cable_freq_list[i_count-1];
                if (SingleFrequency) { current_frequency = cable_freq_list[FreqNum]; }
           
//                current_cable_offset = cable_factor1[i_count-1];
//                if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum]; }
            }
            else
            {
                current_frequency    = start_freq + ((i_count-1)*(frequency_res));
                current_cable_offset = 0.0;
            }
                current_cable_offset = 0.0;
            if (SingleFrequency) { current_frequency = Frequency_one; }
            printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

            msr_pwr_previous      = 0;
            msr_pwr_spec_previous = 0;

            for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
            {
                current_power = start_power + ((j_count-1)*(power_res));
                printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
           
                        ExpectedDataAll[*s1][z_count] = current_power + 0.;
    
                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Ljc Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCW");

                        comment         = "URF_Driver_NhLjcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nh      = "URF_Driver_NhLjcCw_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_usb     = "URF_Driver_NhLjcCw_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_car     = "URF_Driver_NhLjcCw_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lsb     = "URF_Driver_NhLjcCw_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_sb      = "URF_Driver_NhLjcCw_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_cs      = "URF_Driver_NhLjcCw_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lo      = "URF_Driver_NhLjcCw_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_nrpz    = "URF_Driver_NhLjcCw_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_dif     = "URF_Driver_NhLjcCw_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_err     = "URF_Driver_NhLjcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin     = "URF_Driver_NhLjcCw_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_lin_err = "URF_Driver_NhLjcCw_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment_v       = "URF_Driver_NhLjcCw_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2_nh     = "URF_Driver_NhLjcCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3_nh     = "URF_Driver_NhLjcCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment2        = "URF_Driver_NhLjcCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        comment3        = "URF_Driver_NhLjcCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                        start_num       = 30000000;
                            
                        NHLJC.NhRfSrcLjc       (LJC, current_frequency, current_power, rf_wait_test, source_ljc_setup);

 
                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFL,  10);
                 // rf_rms_voltage          = double(detectorvoltage);
                
                    FreqData[*s1][i_count-1]       = current_frequency; 

                    if ( true )
                    {
                        msr_vpwr[*s1]                      = rf_rms_voltage;
                        MeasDataAll3[*s1][z_count]         = rf_rms_voltage;
                    }

                    if (  UsePowerMeter  )
                    {
                        NhPowerMeter meter;
                        Output_PwrMTR[*s1]              = meter.MeasurePowerDbm     ( current_frequency , power_lvl) + OutputOffset;
                        msr_nrpz[*s1]                   = Output_PwrMTR[*s1];
                        msr_pwr[*s1]                    = Output_PwrMTR[*s1];
                        Output_PwrSPEC[*s1]             = Output_PwrMTR[*s1];
                    }
                    else
                    { 
                        FloatS    meas_range = 10dBm;
                        if      ( current_power <= -90.0dBm )
                        {
                            meas_range = -85dBm;
                        }
                        else if ( current_power <=-60.0dBm )
                        {
                            meas_range = -55dBm;
                        }
                        else 
                        {
                            meas_range = 10dBm;
                        }
                meas_range = 20dBm;

                        if (use_PXA)
                        {
                            Output_PwrSPEC[*s1]          = specan.MeasurePowerT      ( current_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + current_cable_offset; 
                         // Output_PwrSPEC[*s1]          = specan.MeasurePower       ( current_frequency, 10.0MHz, 10Hz, -80.0 ) + current_cable_offset; 
                        }
                        else
                        {
                            Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                         // Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                        }
                        printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC[*s1]), double(current_cable_offset));
       
                        msr_pwr[*s1]                         = Output_PwrSPEC[*s1];
        
                        FloatM                                  power_meas;
                        FloatM                                  calc_power_meas;
                        FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                        FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    
                }
                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                MeasureIdealDataAll[j_count-1]       = ExpectedDataAll[*s1][j_count-1];
                MeasDataAll[*s1][z_count]            = Output_PwrSPEC[*s1];
                MeasureDataAll[*s1][j_count-1]       = Output_PwrSPEC[*s1];
                msr_err_specan[*s1]                  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                MeasDataErrorSpecAnAll[*s1][z_count] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                MeasureDataErrorSpecAnAll[*s1][j_count-1] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                MeasureIdealErrorDataAll[j_count-1]  = 0.0;

                FreqDataAll[*s1][z_count]       = current_frequency;
                IdealDataAll[*s1][z_count]      = current_power;
                MeasDataAll[*s1][z_count]       = Output_PwrSPEC[*s1];
                MeasDataErrorAll[*s1][z_count]  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
                
                msr_lin_specan[*s1]                  = msr_pwr_previous[*s1] - msr_pwr[*s1];
                msr_lin_specan_err[*s1]              = msr_lin_specan[*s1] + power_res;
                if ( j_count == 1 )
                {
                    msr_lin_specan[*s1]              = (-1*power_res);
                    msr_lin_specan_err[*s1]          = 0.0;
                }
                LinSpecAnDataAll[*s1][z_count]       = msr_lin_specan[*s1];
                LinErSpecAnDataAll[*s1][z_count]     = msr_lin_specan_err[*s1];

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM          ll_mod = ExpectedDataAll[*s1][z_count] - limit_value;
                FloatM          hl_mod = ExpectedDataAll[*s1][z_count] + limit_value;

                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[*s1]),        double(msr_err_specan[*s1]));
//                DLOG.Value(msr_nrpz,                    ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+0);
//                DLOG.Value(msr_pwr,                     ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_err_specan,              -limit_value, limit_value,  "dB",  comment_err,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+2);
//                DLOG.Value(msr_lin_specan,              lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+3);
//                DLOG.Value(msr_lin_specan_err,          -limit_value, limit_value,  "dB",  comment_lin_err,   test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+4);
//                DLOG.Value(msr_vpwr,                0.0, 5.0,       "V", comment_v,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+5);
            
                msr_pwr_spec_previous = msr_pwr_spec;
                msr_pwr_previous    = msr_pwr;
                z_count++;
            }

            StringS filename   = text_file_location;
            StringS testername = SYS.GetTesterName();
            StringS testerOs   = SYS.GetTesterOS();
            UnsignedS TestMonth;
            UnsignedS TestDay;
            UnsignedS TestYear;
            UnsignedS TestHour;
            UnsignedS TestMin;
            UnsignedS TestSec;
            TIME.GetDate( TestMonth, TestDay, TestYear );
            TIME.GetTime( TestHour,  TestMin, TestSec );

            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataAll[*s1],             Ascii);                
            }


            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopDataAll_m[*s1][i_count-1] = filename;


            power_sweep_name  = "PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweep_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweep_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            power_sweep_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
            
            PlotConfiguration my_config         = PLOT.GetConfigLine();
            my_config.xaxisconfig.Label 		     = "PowerStep";
            my_config.xaxisconfig.Units 		     = ""; // "dB";
            my_config.xaxisconfig.Multiplier 	   = (-1*power_res);
            my_config.xaxisconfig.Offset 	     = start_power;
            my_config.xaxisconfig.Precision      = 7;
            my_config.yaxisconfig.Label         = "dB";
            my_config.yaxisconfig.Precision 	   = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

            my_config.plotconfig.Title 	        = power_sweep_name;
            PLOT.Basic( "NhLjcSweepPorts",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
            PLOT.Basic( "NhLjcSweepPorts",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
            filename = text_file_location;
            filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataErrorSpecAnAll[*s1],  Ascii);
            }

            filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
            filename+= ".txt";
            LoopErrorDataAll_m[*s1][i_count-1] = filename;

            power_sweeperror_name  = "PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweeperror_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweeperror_name += (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
            power_sweeperror_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));

            my_config.plotconfig.Title 	        = power_sweeperror_name;
            PLOT.Basic( "NhLjcSweepErrorPorts", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

        }
   
        if (reset_hardware)
        {
            NHLJC.NhRfSrcLjc    (LJC, current_frequency, test_power_off, rf_wait_test, source_ljc_off_setup);
            RF.DisconnectDutClk  (LJC);

        }            
  
    }

    StringS testername = SYS.GetTesterName();
    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+testerOs2+"_";
    DataFile+=  "_"+SerialNumber+"_LowJitterClockOutputPower_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
    NHMISCRF.SaveMeasDataFile   ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , DataFile );
    printf(DataFile+"\n");
    
    if (write_data_file)
    {
        StringS filename   = text_file_location;
        StringS testername = SYS.GetTesterName();
        StringS testerOs   = SYS.GetTesterOS();
        UnsignedS TestMonth;
        UnsignedS TestDay;
        UnsignedS TestYear;
        UnsignedS TestHour;
        UnsignedS TestMin;
        UnsignedS TestSec;
        TIME.GetDate( TestMonth, TestDay, TestYear );
        TIME.GetTime( TestHour,  TestMin, TestSec );
        
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll        = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_Ideal_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealDataAll_m      = filename;
        printf(filename+"\n");

        filename = text_file_location;
        filename+= testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll   = filename;
        printf(filename+"\n");
        MD_MATH.WriteFloatArray ( filename , MeasureIdealErrorDataAll,             Ascii);                

        filename = testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_IdealError_";
        filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
        filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB";
        filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
        filename+= ".txt";
        IdealErrorDataAll_m = filename;
        printf(filename+"\n");


        StringS DataFile = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweep_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll , IdeadataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+testerOs2+"_"+SerialNumber+"_PowerSweepM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopDataAll_m , IdealDataAll_m, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepError_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
     // NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll, IdeaErrordataAll, DataFile );

        DataFile    = text_file_location ;
        DataFile+=  testername+"_"+testerOs+"_"+"_"+SerialNumber+"_PowerSweepErrorM_NumFreqs_"+CONV.FloatToString(double(num_points))+"_";
        DataFile+=  (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
        DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
        NHMISCRF.SaveDataFile  ( NhBoxDetails, LoopErrorDataAll_m, IdealErrorDataAll_m, DataFile );
    }

    StringS comment_freq    = "URF_Driver_NhLjcCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhLjcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+17);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhLjcMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

  
    PLOT.Basic( "NhLjcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhLjcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhLjcMsrLevel_Error";
    PLOT.Basic( "NhLjcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

    my_config.plotconfig.Title 	    = "NhLjcMsrLevel_V";
    PLOT.Basic( "NhLjcSweepVoltage1", "OutputPowerVoltage",     "LinNH",        MeasDataAll3,           my_config );

    my_config.plotconfig.Title 	    = "NhLjcLin";
    PLOT.Basic( "NhLjcLin1",        "LinearityFrequency",       "SpecAnData",   LinSpecAnDataAll,       my_config );
    PLOT.Basic( "NhLjcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhLjcLin_Error";
    PLOT.Basic( "NhLjcLinError1",   "LinearityErrorFrequency",  "LinSpecAn",    LinErSpecAnDataAll,     my_config );
    PLOT.Basic( "NhLjcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    fclose(datafile);
}

void SweepNhAwgOutput_Ext  ( PinM SRC_AWG, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_voltage , FloatS stop_voltage, UnsignedS numpointsp , FloatS awg_wait_test, BoolS use_freq_list , BoolS SinglePort , BoolS SingleFrequency )
{
    RF.Initialize();
    ProfileTT::SnapProfileTTimeDetail("SweepTests_Start");

    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    StringS     power_sweep_name;
    StringS     power_sweeperror_name;
    StringS1D   NhBoxDetails(3);

 // RFDIAG.GetNighthawkBoardInfo     (RF_BRICK_1, PartNumber, SerialNumber, Revision);
    NhBoxDetails[0] = PartNumber;
    NhBoxDetails[1] = SerialNumber;
    NhBoxDetails[2] = Revision;
    
    printf("PartNumber:   "+PartNumber+"\n");
    printf("SerialNumber: "+SerialNumber+"\n");
    printf("Revision:     "+Revision+"\n");

    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_usb     = "NightHawk_Verify_Program";
    StringS         comment_car     = "NightHawk_Verify_Program";
    StringS         comment_lsb     = "NightHawk_Verify_Program";
    StringS         comment_sb      = "NightHawk_Verify_Program";
    StringS         comment_cs      = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_lo      = "NightHawk_Verify_Program";
    StringS         comment_nrpz    = "NightHawk_Verify_Program";
    StringS         comment_dif     = "NightHawk_Verify_Program";
    StringS         comment_err     = "NightHawk_Verify_Program";
    StringS         comment_lin     = "NightHawk_Verify_Program";
    StringS         comment_lin_err = "NightHawk_Verify_Program";
    StringS         comment_v       = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";
    StringS         comment2_nh     = "NightHawk_Verify_Program";
    StringS         comment3_nh     = "NightHawk_Verify_Program";
    BoolS           firstRun        = true;
    IntS            number_freq;
    
    int             start_num       = 20000000;
    FloatS          off_frequency   =   0MHz;
    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_voltage;
    FloatS          current_voltage_offset;
    FloatS          current_cable_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;

    static StringS  source_awg_setup        = "NhSourceAwg"; 
    static StringS  source_awg_off_setup    = "NhSourceAwgOff"; 

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/FrequencyListAWG.txt",           cable_freq_list, Ascii);
//        cable_freq_list[33-1] = 4.956GHz;
//        cable_freq_list[35-1] = 5.652GHz;

        num_points   = cable_freq_list .GetSize();
        number_freq  = int(num_points);
        if (SingleFrequency) { num_points   = 1; }
        if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    }
    else
    {
        if ( numpoints == 1 && numpointsp == 1 )
        {
            num_points   = num_points   -1;
            num_points_p = num_points_p -1;
        }    
        else if ( numpoints == 1 )
        {
            num_points   = num_points   -1;
        }
        else if ( numpointsp == 1 )
        {
            num_points_p = num_points_p -1;   
        }
    } 
    
    if  ( num_points < 2 )
    {
        frequency_res = 0.;
    }
    else
    {
        frequency_res = ( stop_freq - start_freq ) / double(num_points-1);
    }

    if  ( num_points_p < 2 )
    {
        power_res = 0.;
    }
    else
    {
        power_res = ( stop_voltage - start_voltage ) / double(num_points_p-1);
    }

    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatM          Output_PwrMTR;
    FloatM          Output_PwrSPEC_LO;
    FloatM          Output_PwrSPEC;
    FloatM          Output_PwrSPEC_usb;
    FloatM          Output_PwrSPEC_lsb;
    FloatM          Output_PwrSPEC_car;
    FloatM          Output_PwrSPEC_lo;
    FloatM          Output_PwrSPECx2;
    FloatM          Output_PwrSPECx3;

    FloatM1D        FreqData                (num_points);               // Frequency Data

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1

    FloatM1D        IdealDataAll            (number_freq*num_points_p);  // Fundmental Meas 1
    StringS         IdealErrorDataAll       ;
    StringS         IdealDataAll_m          ;
    StringS         IdealErrorDataAll_m     ;
    StringM1D       LoopDataAll             (num_points);
    StringM1D       LoopErrorDataAll        (num_points);
    StringM1D       LoopDataAll_m           (num_points);
    StringM1D       LoopErrorDataAll_m      (num_points);
    
    FloatM1D        FreqDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasureIdealDataAll        (num_points_p);
    FloatS1D        MeasureIdealErrorDataAll   (num_points_p);
    FloatM1D        MeasureDataAll             (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorSpecAnAll  (num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;

    FloatM          ll              = power_lvl-120dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_spec;        
    FloatM          msr_pwr_spec_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        
    FloatM          msr_err;        
    FloatM          msr_err_specan;        
    FloatM          msr_lin_specan;        
    FloatM          msr_lin_specan_err;        
    FloatM          msr_vpwr;        
    StringS         test_bin        = "Fail";
    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    UnsignedS       AWG_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn      SpecAnalyzer;
    AgilentPxa      specan;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
        if (use_PXA)
        {
            specan.Connect("159.75.112.25", 5025);
            StringS id = specan.Idn();
            id.Print();
            specan.Reset();        
        }
        else
        {
            GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
        }
        GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
        TIME.Wait       (1.0s);
    }
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/AWG.MeasNrpz.ds1p10ds2p0ds3p10_";
    filename+=CONV.UnsignedToString(UnsignedS(num_points))+"_Port_"+CONV.UnsignedToString(UnsignedS(portnum));
    filename+=".txt";
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    if ( SinglePort) 
    {
        RunTime.SetActiveSites(SITE_1);
    }
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

     // DSP.Initialize();
        z       = 0;
        z_count = z;
        if (FreqStart != 1 )
        {
            z_count = (FreqStart*num_points_p)-1;
        }
        if ( !SinglePort) 
        {
           int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
        }

        RunTime.SetActiveSites(*s1);
        printf("Active Sites: %d     Port Used = \n", int(*s1));

        for ( i_count = FreqStart ; i_count <=  num_points ; i_count++ )
        {
            if ( use_freq_list )
            {
                current_frequency = cable_freq_list[i_count-1];
                if (SingleFrequency) { current_frequency = cable_freq_list[FreqNum]; }
           
                current_cable_offset = cable_factor1[i_count-1];
                if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum]; }
            }
            else
            {
                current_frequency    = start_freq + ((i_count-1)*(frequency_res));
                current_cable_offset = 0.0;
            }
                current_cable_offset = 0.0;
            if (SingleFrequency) { current_frequency = Frequency_one; }
            printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

            msr_pwr_previous      = 0;
            msr_pwr_spec_previous = 0;

            for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
            {
                current_voltage = start_voltage + ((j_count-1)*(power_res));
                printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_voltage));
           
                        ExpectedDataAll[*s1][z_count] = current_voltage + 0.;
    
                        static BoolS first_run = true;

                        if (show_test_details)
                        {
                            printf("Awg Unison\n");
                        }
                        ProfileTT::SnapProfileTTime("Test_StartCW");

                        comment         = "URF_Driver_NhAwgCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_nh      = "URF_Driver_NhAwgCw_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_usb     = "URF_Driver_NhAwgCw_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_car     = "URF_Driver_NhAwgCw_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_lsb     = "URF_Driver_NhAwgCw_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_sb      = "URF_Driver_NhAwgCw_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_cs      = "URF_Driver_NhAwgCw_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_lo      = "URF_Driver_NhAwgCw_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_nrpz    = "URF_Driver_NhAwgCw_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_dif     = "URF_Driver_NhAwgCw_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_err     = "URF_Driver_NhAwgCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_lin     = "URF_Driver_NhAwgCw_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_lin_err = "URF_Driver_NhAwgCw_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment_v       = "URF_Driver_NhAwgCw_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment2_nh     = "URF_Driver_NhAwgCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment3_nh     = "URF_Driver_NhAwgCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment2        = "URF_Driver_NhAwgCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        comment3        = "URF_Driver_NhAwgCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_voltage)+ "dBm";
                        start_num       = 30000000;
                            
                        FloatS1D        nh_bbi_waveform;
                     // NHBBAWG.NhBbAwgSrcCW    (SRC_AWG, current_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, current_voltage, nh_bbi_waveform , awg_wait_test , source_awg_setup);
                        NHBBAWG.NhBbAwgSrcCW    (SRC_AWG, true , current_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, 0, 0.01, 0.0, false, nh_bbi_waveform , awg_wait_test , source_awg_setup);

           int ReturnSiteVal = system("xmessage -buttons OK Please Connect Spectrum Analyzer to Site "+(CONV.FloatToString((*s1)))+". Press OK when ready\n");
 
                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFL,  10);
                 // rf_rms_voltage          = double(detectorvoltage);
                
                    FreqData[*s1][i_count-1]       = current_frequency; 

                    int returnval = system("xmessage -buttons OK Break for AWG manual check. Press OK when ready\n");


                    if ( false )
                    {
                        msr_vpwr[*s1]                      = rf_rms_voltage;
                        MeasDataAll3[*s1][z_count]         = rf_rms_voltage;
                    }

                 // if  (measure_nrpz)
                    if ( false )
                    {
                        NhPowerMeter meter;
                        Output_PwrMTR[*s1]              = meter.MeasurePowerDbm     ( current_frequency , power_lvl) + OutputOffset;
                        msr_nrpz[*s1]                   = Output_PwrMTR[*s1];
                        msr_pwr[*s1]                    = Output_PwrMTR[*s1];
                        Output_PwrSPEC[*s1]             = Output_PwrMTR[*s1];
                    }

                 // if  (measure_spec)
                    if ( false )
                    { 
    
                        FloatS    meas_range = 10dBm;
                        if      ( current_voltage <= -90.0dBm )
                        {
                            meas_range = -85dBm;
                        }
                        else if ( current_voltage <=-60.0dBm )
                        {
                            meas_range = -55dBm;
                        }
                        else 
                        {
                            meas_range = 10dBm;
                        }
                meas_range = 20dBm;

                        if (use_PXA)
                        {
                            Output_PwrSPEC[*s1]          = specan.MeasurePowerT      ( current_frequency, spec_span, spec_rbw, meas_range , j_count-1 ) + current_cable_offset; 
                         // Output_PwrSPEC[*s1]          = specan.MeasurePower       ( current_frequency, 10.0MHz, 10Hz, -80.0 ) + current_cable_offset; 
                        }
                        else
                        {
                            Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                         // Output_PwrSPEC[*s1]          = GPIBSPECAN.SetMeasSpecAn  ( current_frequency, meas_range , j_count-1 ) + current_cable_offset;
                        }
                        printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC[*s1]), double(current_cable_offset));

                        if  (manual_check)
                        {
                            int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                        }
       
                        msr_pwr[*s1]                         = Output_PwrSPEC[*s1];
        
                        FloatM                                  power_meas;
                        FloatM                                  calc_power_meas;
                        FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                        FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
    
                    }

//                MeasureIdealDataAll[j_count-1]       = ExpectedDataAll[*s1][j_count-1];
//                MeasDataAll[*s1][z_count]            = Output_PwrSPEC[*s1];
//                MeasureDataAll[*s1][j_count-1]       = Output_PwrSPEC[*s1];
//                msr_err_specan[*s1]                  = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
//                MeasDataErrorSpecAnAll[*s1][z_count] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
//                MeasureDataErrorSpecAnAll[*s1][j_count-1] = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
//                MeasureIdealErrorDataAll[j_count-1]  = 0.0;
//
//                FreqDataAll[*s1][z_count]           = current_frequency;
//                IdealDataAll[*s1][z_count]          = current_voltage;
//                MeasDataAll[*s1][z_count]           = Output_PwrSPEC[*s1];
//                MeasDataErrorAll[*s1][z_count]      = -1*(ExpectedDataAll[*s1][z_count] - Output_PwrSPEC[*s1]);
//                
//                msr_lin_specan[*s1]                  = msr_pwr_previous[*s1] - msr_pwr[*s1];
//                msr_lin_specan_err[*s1]              = msr_lin_specan[*s1] + power_res;
//                if ( j_count == 1 )
//                {
//                    msr_lin_specan[*s1]              = (-1*power_res);
//                    msr_lin_specan_err[*s1]          = 0.0;
//                }
//                LinSpecAnDataAll[*s1][z_count]       = msr_lin_specan[*s1];
//                LinErSpecAnDataAll[*s1][z_count]     = msr_lin_specan_err[*s1];

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM          ll_mod = ExpectedDataAll[*s1][z_count] - limit_value;
                FloatM          hl_mod = ExpectedDataAll[*s1][z_count] + limit_value;

                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[*s1]),        double(msr_lin_specan_err[*s1]));
//                DLOG.Value(msr_nrpz,                    ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+0);
//                DLOG.Value(msr_pwr,                     ll_mod, hl_mod,             "dBm", comment,           test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_err_specan,              -limit_value, limit_value,  "dB",  comment_err,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+2);
//                DLOG.Value(msr_lin_specan,              lin_liml, lin_limh,         "dB",  comment_lin,       test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+3);
//                DLOG.Value(msr_lin_specan_err,          -limit_value, limit_value,  "dB",  comment_lin_err,   test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+4);
//                DLOG.Value(msr_vpwr,                0.0, 5.0,       "V", comment_v,    test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+5);
            
                msr_pwr_spec_previous = msr_pwr_spec;
                msr_pwr_previous    = msr_pwr;
                z_count++;
            }

            StringS filename   = text_file_location;
            StringS testername = SYS.GetTesterName();
            StringS testerOs   = SYS.GetTesterOS();
            UnsignedS TestMonth;
            UnsignedS TestDay;
            UnsignedS TestYear;
            UnsignedS TestHour;
            UnsignedS TestMin;
            UnsignedS TestSec;
            TIME.GetDate( TestMonth, TestDay, TestYear );
            TIME.GetTime( TestHour,  TestMin, TestSec );

            power_sweep_name  = "PowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweep_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweep_name += (CONV.FloatToString((start_voltage)))+"V_to_"+CONV.FloatToString((stop_voltage))+"V_Step"+CONV.FloatToString(FloatS(power_res))+"V_";
            power_sweep_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
            
            PlotConfiguration my_config         = PLOT.GetConfigLine();
            my_config.xaxisconfig.Label 		   = "PowerStep";
            my_config.xaxisconfig.Units 		   = ""; // "dB";
            my_config.xaxisconfig.Multiplier 	= (-1*power_res);
            my_config.xaxisconfig.Offset 	     = start_voltage;
            my_config.xaxisconfig.Precision     = 7;
            my_config.yaxisconfig.Label         = "V";
            my_config.yaxisconfig.Precision 	   = 7;
            my_config.plotconfig.SubTitle       = "";
            my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
            my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

            my_config.plotconfig.Title 	        = power_sweep_name;
            PLOT.Basic( "NhAwgSweepPorts",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
            PLOT.Basic( "NhAwgSweepPorts",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
            power_sweeperror_name  = "PowerSweepError_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            power_sweeperror_name += (CONV.FloatToString((current_frequency)))+"Hz_";            
            power_sweeperror_name += (CONV.FloatToString((start_voltage)))+"V_to_"+CONV.FloatToString((stop_voltage))+"V_Step"+CONV.FloatToString(FloatS(power_res))+"V_";
            power_sweeperror_name += (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));

            my_config.plotconfig.Title 	        = power_sweeperror_name;
            PLOT.Basic( "NhAwgSweepErrorPorts", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

        }
   
        if (reset_hardware)
        {
            FloatS1D                nh_bbi_waveform;
            NHBBAWG.NhBbAwgSrcCW    (SRC_AWG, true , off_frequency, AWG_CW_SAMPLE_RATE, AWG_CW_WAVEFORM_SIZE, 0, 0.0V, 0.0, false, nh_bbi_waveform , awg_wait_test , source_awg_setup);
            DSP.Disconnect          (SRC_AWG, DSP_TO_DUT );
        }            
  
    }

    StringS testername = SYS.GetTesterName();
    StringS testerOs   = SYS.GetTesterOS();
    UnsignedS TestMonth;
    UnsignedS TestDay;
    UnsignedS TestYear;
    UnsignedS TestHour;
    UnsignedS TestMin;
    UnsignedS TestSec;
    TIME.GetDate( TestMonth, TestDay, TestYear );
    TIME.GetTime( TestHour,  TestMin, TestSec );

    StringS DataFile = text_file_location ;
    DataFile+=  testername+"_"+testerOs+testerOs2+"_";
    DataFile+=  SerialNumber+"_LowJitterClockOutputPower_NumFreqs_"+CONV.FloatToString(double(number_freq))+"_";
    DataFile+=  (CONV.FloatToString((start_voltage)))+"V_to_"+CONV.FloatToString((stop_voltage))+"V_Step"+CONV.FloatToString(FloatS(power_res))+"V_";
    DataFile+=  (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay))+"_"+(CONV.UnsignedToString(TestHour))+(CONV.UnsignedToString(TestMin))+(CONV.UnsignedToString(TestSec));
    NHMISCRF.SaveMeasDataFile   ( NhBoxDetails , FreqDataAll , IdealDataAll, MeasDataAll, MeasDataErrorAll , DataFile );
    printf(DataFile+"\n");
        
    StringS comment_freq    = "URF_Driver_NhAwgCw_FreqStep";
    StringS comment_power   = "URF_Driver_NhAwgCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+17);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, start_num + (i_mul*i_count)+(j_mul*j_count)+18);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = ""; // "dB";
    my_config.xaxisconfig.Multiplier 	 = (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_voltage;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "V";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhAwgMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
    my_config.plotconfig.Legend         = PLOT_NO_LEGEND;

  
    PLOT.Basic( "NhAwgSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhAwgSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhAwgMsrLevel_Error";
    PLOT.Basic( "NhAwgSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );

    my_config.plotconfig.Title 	    = "NhAwgMsrLevel_V";
    PLOT.Basic( "NhAwgSweepVoltage1", "OutputPowerVoltage",     "LinNH",        MeasDataAll3,           my_config );

    my_config.plotconfig.Title 	    = "NhAwgLin";
    PLOT.Basic( "NhAwgLin1",        "LinearityFrequency",       "SpecAnData",   LinSpecAnDataAll,       my_config );
    PLOT.Basic( "NhAwgin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhAwgLin_Error";
    PLOT.Basic( "NhAwgLinError1",   "LinearityErrorFrequency",  "LinSpecAn",    LinErSpecAnDataAll,     my_config );
    PLOT.Basic( "NhAwgLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    fclose(datafile);
}
