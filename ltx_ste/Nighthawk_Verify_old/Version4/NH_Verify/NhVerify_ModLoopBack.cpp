#include    "UnisonDiag.h"
#include    "Unison.h"
#include    "NhSource.h"

#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     10.0MHz

#define     manual_check            false
#define     measure_harmonic        false
#define     OutputOffset            6.0
#define     outset_compare          0.00
#define     measure_spec_lvl        0.0

#define     i_mul                   100000
#define     j_mul                   100


void SweepNh1_SrcMOD_CompareOutput  ( PinM SRC, PinM MSR, NhSrcModTypeSel_ext SrcModulation, IntS SrcWaveNum, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test , BoolS use_freq_list )
{

    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage1;
    double          rf_rms_voltage2;
    bool            measure_bb_tones = false;
    bool            measure_lo       = false;
    
    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( numpoints == 1 && numpointsp == 1 )
    {
        num_points   = num_points  -1;
        num_points_p = num_points_p -1;
    }    
    else if ( numpoints == 1 )
    {
        num_points   = num_points  -1;
    }
    else if ( numpointsp == 1 )
    {
        num_points_p = num_points_p -1;   
    }
    
    unsigned        i , i_count; 
    unsigned        j , j_count; 
    unsigned        z , z_count;
    
    FloatS          Output_PwrNH1;
    FloatS          Output_PwrNH1_LO;
    FloatS          Output_PwrNH1x2;
    FloatS          Output_PwrNH1x3;

    FloatS          Output_PwrNH2;
    FloatS          Output_PwrNH2_usb;
    FloatS          Output_PwrNH2_lsb;
    FloatS          Output_PwrNH2_car;
    FloatS          Output_PwrNH2_LO;
    FloatS          Output_PwrNH2x2;
    FloatS          Output_PwrNH2x3;

    FloatS1D        FreqData                (num_points);                 // Frequency Data
    FloatS2D        MeasData1               (num_points, num_points_p);  // Fundmental Meas 1
    FloatS2D        MeasData2               (num_points, num_points_p);  // 2nd Harmonic Meas
    FloatS2D        MeasData3               (num_points, num_points_p);  // 3rd Harmonic Meas
    FloatS2D        MeasData4               (num_points, num_points_p);  // Src Det Output Voltage
    FloatS2D        MeasData4p              (num_points, num_points_p);  // Src Det Output Voltage
    FloatS2D        MeasData5               (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData_usb            (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData_lsb            (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData_car            (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData_cs             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData_sb             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData6               (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataLO1             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataLO2             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData1x2             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData1x3             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataDiff1x2         (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataDiff1x3         (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData2x2             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasData2x3             (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataDiff2x2         (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        MeasDataDiff2x3         (num_points, num_points_p);  // Nrpz Meas
    FloatS2D        DiffData1               (num_points, num_points_p);  
    FloatS2D        DiffDataLO1             (num_points, num_points_p);  
    FloatS2D        DiffDataLO2             (num_points, num_points_p);  

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatM1D        DigTimeDomain           (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain           (AWG_CW_WAVEFORM_SIZE/2+1);

    FloatM1D        MeasDataEVM             (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasDataAll1            (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_usb        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_lsb        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_car        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_cs         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_sb         (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasDataAll1x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll1x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll1x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll1x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll1_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll1_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3p           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    
    FloatM1D        MeasDataAll_v1          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_v2          (num_points*num_points_p);  // Fundmental Meas 1

    FloatS1D        MeasDataErrorAll1       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinDataAll1             (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErDataAll1           (num_points*num_points_p);  // Fundmental Meas 1
    

    FloatM1D        MeasDataErrorAll2       (num_points*num_points_p);  // Fundmental Meas 1
	 FloatM1D        LinDataAll2             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll2           (num_points*num_points_p);  // Fundmental Meas 1
    
	
	 FloatS1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-130dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_nrpz;        
    FloatM          msr_diff;        

    StringS         test_bin        = "Fail";
    
    FloatM          msr_vpwr1;        
    FloatM          msr_pwr_nh1;        
    FloatM          msr_pwr_nh1_previous;
    FloatM          msr_pwr_nh1_lo;        
    FloatM          msr_pwr_nh1_lo_diff;        
    FloatM          msr_err1;        
    FloatM          msr_lin1;        
    FloatM          msr_lin1_err;        
    FloatM          msr_pwr_nh1_2;        
    FloatM          msr_pwr_nh1_3;        
    FloatM          msr_pwr_diff_nh1_2;        
    FloatM          msr_pwr_diff_nh1_3;        


    FloatM          msr_pwr_nh2;        
    FloatM          msr_pwr_nh2_usb;        
    FloatM          msr_pwr_nh2_lsb;        
    FloatM          msr_pwr_nh2_car;        
    FloatM          msr_pwr_nh2_cs;        
    FloatM          msr_pwr_nh2_sb;        
    FloatM          msr_vpwr2;        
    FloatM          msr_pwr_nh2_previous;
    FloatM          msr_err2;        
    FloatM          msr_pwr_nh2_lo;        
    FloatM          msr_pwr_nh2_lo_diff;        
    FloatM          msr_lin2;        
    FloatM          msr_lin2_err;        
    FloatM          msr_pwr_nh2_2;        
    FloatM          msr_pwr_nh2_3;        
    FloatM          msr_pwr_diff_nh2_2;        
    FloatM          msr_pwr_diff_nh2_3;        

    BoolM           test_failed     = false;
    BoolS           debug           = false;
    FloatM1D        raw_time_domain;
    FloatM1D        caled_freq_domain;

    StringS         Loopback_test   = "CwLoopBackTest";
    
    StringS         SrcModLoopBack  = "SrcModLoopBack";
    
    StringS         comment         = "NightHawk_Verify_Program";
    StringS         comment_usb     = "NightHawk_Verify_Program";
    StringS         comment_car     = "NightHawk_Verify_Program";
    StringS         comment_lsb     = "NightHawk_Verify_Program";
    StringS         comment_sb      = "NightHawk_Verify_Program";
    StringS         comment_cs      = "NightHawk_Verify_Program";
    StringS         comment_nh      = "NightHawk_Verify_Program";
    StringS         comment_lo      = "NightHawk_Verify_Program";
    StringS         comment_lo_diff = "NightHawk_Verify_Program";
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

    UnsignedS       SRC_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn SpecAnalyzer;
   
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

    RF.Initialize();
    z       = 0;
    z_count = z;
    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    for ( i_count = 1 ; i_count <=  num_points ; i_count++ )
    {
        current_frequency = start_freq + ((i_count-1)*(frequency_res));
        printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

        msr_pwr_previous     = 0;
        msr_pwr_nh1_previous = 0;
        msr_pwr_nh2_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));

            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
       
            ExpectedDataAll[z_count] = current_power + 0.;

            TIME.StartTimer();

            static BoolS first_run = true;

            if (show_test_details)
            {
                printf("Src Unison\n");
            }

            comment         = "URF_Driver_SrcMOD_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_nh      = "URF_Driver_SrcMOD_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_usb     = "URF_Driver_SrcMOD_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_car     = "URF_Driver_SrcMOD_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lsb     = "URF_Driver_SrcMOD_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_sb      = "URF_Driver_SrcMOD_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_cs      = "URF_Driver_SrcMOD_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lo      = "URF_Driver_SrcMOD_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lo_diff = "URF_Driver_SrcMOD_MeasLODif_"         +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_nrpz    = "URF_Driver_SrcMOD_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_dif     = "URF_Driver_SrcMOD_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_err     = "URF_Driver_SrcMOD_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lin     = "URF_Driver_SrcMOD_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lin_err = "URF_Driver_SrcMOD_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_v       = "URF_Driver_SrcMOD_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment2_nh     = "URF_Driver_SrcMOD_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment3_nh     = "URF_Driver_SrcMOD_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment2        = "URF_Driver_SrcMOD_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment3        = "URF_Driver_SrcMOD_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    static StringS  source_cw_mod_setup =comment; 

            measure_lo       = true;
            measure_bb_tones = true;
 
            switch(SrcModulation)  // {NhSrc_Zigbee, NhSrc_Wifi}
            {
                case(NhSrc_Zigbee):
                {
                    NHSRCMOD.NhRfSrcModZigbee    ( SRC, current_frequency, 0MHz, SrcWaveNum,  AwgBbIWaveform, AwgBbQWaveform, current_power , rf_wait_test , SrcModLoopBack);

                    break;
                }
                case(NhSrc_Wifi):
                {
                    NHSRCMOD.NhRfSrcModWifi     ( SRC, current_frequency, 0MHz,  SrcWaveNum,  AwgBbIWaveform, AwgBbQWaveform, current_power , rf_wait_test , SrcModLoopBack);

                    break;
                }
                default:
                {
                     break;
                }
            }                

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

            FloatS detectorvoltage2             = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
            
            rf_rms_voltage2                     = double(detectorvoltage2);
            msr_vpwr2[SITE_1]                   = rf_rms_voltage2;
            msr_vpwr2[SITE_2]                   = RFDIAG.GetNighthawkRecvAdc(RMS, 3 , 10);;

            MeasData4p[i_count-1][j_count-1]    = rf_rms_voltage2;
            MeasDataAll_v2.Slice(z_count,z_count)= msr_vpwr2;
          
            FloatS driver_time                  = TIME.StopTimer();
            TIME.Wait   ( rf_wait_test );
 
            if  ( current_power > LO_Change_Power )
            {
                LO_Frequency = LO1_Frequency;
            }
            else
            {
                LO_Frequency = LO2_Frequency;
            }

            FloatS    meas_range = -15dBm; // - start_power + ((j_count-1)*(power_res));;
            if ( current_power < -190.0dBm )
            {
                meas_range = -40dBm;
            }

            FloatM                                  evm_meas2;
            FloatM                                  power_meas2;
            FloatM                                  calc_power_meas2;
            FloatM1D                                time_domain_meas2(AWG_CW_WAVEFORM_SIZE);
            FloatM1D                                freq_domain_meas2(AWG_CW_WAVEFORM_SIZE/2+1);
            IntS                                    number_measure_setups2;

            switch(SrcModulation)  // {NhSrc_Zigbee, NhSrc_Wifi}
            {
                case(NhSrc_Zigbee):
                {

                    NHMSRMOD.NhRFMsrMOD_Zigbee      ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, evm_meas2, Loopback_test);
                 // printf("Loopback EVM Zigbee Test:%u     EVF = %f\n", (i_count), double(evm_meas2[SITE_1]));

                    break;
                }
                case(NhSrc_Wifi):
                {

                    NHMSRMOD.NhRFMsrMOD_WiFi        ( MSR, current_frequency, SrcWaveNum, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, evm_meas2, Loopback_test);
                 // printf("Loopback EVM Zigbee Test:%u     EVF = %f\n", (i_count), double(evm_meas2[SITE_1]));
                     break;
                }
                default:
                {
                     break;
                }
            }                


            MeasDataEVM.Slice(z_count,z_count)      = evm_meas2;

            DigTimeDomain                           = time_domain_meas2;
            DigFreqDomain                           = freq_domain_meas2;
                
            Output_PwrNH2                           = calc_power_meas2[SITE_1] + outset_compare + OutputOffset;
            msr_pwr_nh2                             = calc_power_meas2 + outset_compare + OutputOffset;
            msr_err2                                = -1*(ExpectedDataAll[z_count] - Output_PwrNH2);
            MeasDataErrorAll2.Slice(z_count,z_count)= -1*(ExpectedDataAll[z_count] - msr_pwr_nh2);

            msr_lin2                                 = (msr_pwr_nh2_previous - msr_pwr_nh2);
            msr_lin2_err                             = msr_lin2 + power_res;
            if ( j_count == 1 )
            {
                msr_lin2                             = (-1*power_res);
                msr_lin2_err                         = 0.0;
            }
            LinDataAll2.Slice(z_count,z_count)       = msr_lin2;
            LinErDataAll2.Slice(z_count,z_count)     = msr_lin2_err;

            MeasData2[i_count-1][j_count-1]         = Output_PwrNH2;
            MeasDataAll2.Slice(z_count,z_count)     = msr_pwr_nh2;   

            FloatM          ll_mod                  = ExpectedDataAll[z_count] - 2.0dB;
            FloatM          hl_mod                  = ExpectedDataAll[z_count] + 2.0dB;
    
 //               printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
                
                DLOG.Value(evm_meas2,            0.0, 10.0,             "%", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
//              DLOG.Value(msr_pwr_nh1,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
//              DLOG.Value(msr_pwr_nh2,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
//						msr_diff = msr_pwr_nh1 - msr_pwr_nh2;
//                DLOG.Value(msr_diff,         	 ll, hl,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);
//
//                DLOG.Value(msr_lin1,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+4);
//                DLOG.Value(msr_lin1_err,         -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+5);
//                DLOG.Value(msr_lin2,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
//                DLOG.Value(msr_lin2_err,         -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+7);

            if ( false )
            {
                DLOG.Value(msr_vpwr1, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+18);
                DLOG.Value(msr_vpwr2, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+19);
            }
            
            msr_pwr_nh1_previous = msr_pwr_nh1;
            msr_pwr_nh2_previous = msr_pwr_nh2;
            msr_pwr_previous    = msr_pwr;
            z_count++;

        }
    }
    StringS comment_freq    = "URF_Driver_SrcMOD_FreqStep";
    StringS comment_power   = "URF_Driver_SrcMOD_PowerStep";
      
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+25);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+26);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = "dB";
    my_config.xaxisconfig.Multiplier 	= 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "%";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcMsrEVM";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;

    PLOT.Basic( "NhSrcSweep1",      "OutputEvmFrequency",     "NhData1",       MeasDataEVM,           my_config );

    my_config.plotconfig.Title 	        = "NhSrcMsrLevel";
    my_config.yaxisconfig.Label         = "dBm";
    PLOT.Basic( "NhSrcSweep2",      "OutputPowerfrequency",   "NH1",           MeasDataAll2,          my_config );
    PLOT.Basic( "NhSrcSweep2",      "OutputPowerFrequency",   "ExpectedData",  ExpectedDataAll,       my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData2",       LinDataAll2,             my_config );
    PLOT.Basic( "NhSrcLin1",        "LinearityErrorFrequency",  "LinNH2",        LinErDataAll2,           my_config );


//    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
//    PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH1",        MeasDataAll_v1,           my_config );
//    PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH2",        MeasDataAll_v2,           my_config );

//    printf("PlotIQData: %f\n", frequency_res);
//    my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
//    PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBIWaveform",      AwgBbIWaveform,        my_config );
//    PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBQWaveform",      AwgBbQWaveform,        my_config );

    if ( !DEBUG_DATA )
    {
        my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
        PlotConfiguration my_config      = PLOT.GetConfigLine();
        my_config.xaxisconfig.Label 		 = "Samples (N)";
        my_config.xaxisconfig.Units 		 = "";
        my_config.xaxisconfig.Multiplier = 1;   // (-1*power_res);

     // my_config.xaxisconfig.Multiplier = 19531.25;   // (-1*power_res);
     // my_config.xaxisconfig.Offset 	 = start_power;

        my_config.xaxisconfig.Precision  = 7;
        my_config.yaxisconfig.Label      = "TimeDomain (V)";
        my_config.yaxisconfig.Units 		 = "";
        my_config.yaxisconfig.Precision  = 7;
        my_config.plotconfig.SubTitle    = "";
        my_config.plotconfig.Legend      = PLOT_LEGEND_TOP_RIGHT;
        PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",       "DigTimeBBWaveform",  DigTimeDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
        my_config.xaxisconfig.Label 		 = "Frequency (Hz)";
        my_config.xaxisconfig.Units 		 = "";
        my_config.xaxisconfig.Multiplier = 1;   // (-1*power_res);


     // my_config.xaxisconfig.Multiplier = 19531.25;   // (-1*power_res);
     // my_config.xaxisconfig.Offset 	 = start_power;

        my_config.xaxisconfig.Precision  = 7;
        my_config.yaxisconfig.Label      = "Power (dBm)";
        my_config.yaxisconfig.Units 		 = "";
        my_config.yaxisconfig.Precision  = 7;
        my_config.plotconfig.SubTitle    = "";
        my_config.plotconfig.Legend      = PLOT_LEGEND_TOP_RIGHT;

        PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",       "DigFreqBBWaveform",  DigFreqDomain,        my_config );
    }

    fclose(datafile);
 // RF.Initialize();
}
