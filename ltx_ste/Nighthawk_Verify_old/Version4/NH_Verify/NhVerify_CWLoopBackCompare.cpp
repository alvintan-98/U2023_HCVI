#include    "Unison.h"
#include    "other.h"
#include    "NhSource.h"

#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     1.0MHz

#define     simple_mode             false
#define     measure_harmonic        false
#define     measure_spec_lvl        0.0
#define     MeasureRangeChangeOver  -55dBm

#define     write_data_file         true

void SweepNh1_SrcCWO_CompareOutput  ( PinM SRC, PinM MSR, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test , BoolS use_freq_list )
{

ProfileTT::SnapProfileTTime(StringS(__func__) + "_start");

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

    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage1;
    double          rf_rms_voltage2;
    double          rf_rms_voltage3;
    double          rf_rms_voltage4;
    double          rf_rms_voltage5;
    double          rf_rms_voltage6;
    double          rf_rms_voltage7;
    double          rf_rms_voltage8;
    bool            measure_bb_tones = false;
    bool            measure_lo       = false;

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
 
    if ( use_freq_list )
    {
    
    }
 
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
    
    FloatS1D        PhaseNoisePlotDRC_Freq;
    FloatS1D        PhaseNoisePlotDRC;
    FloatS1D        PhaseNoisePlotDRC_Both;

    FloatS1D        PhaseNoisePlotDRC1_F;
    FloatS1D        PhaseNoisePlotDRC1_P;
    FloatS1D        PhaseNoisePlotDRC2_F;
    FloatS1D        PhaseNoisePlotDRC2_P;
    FloatS1D        PhaseNoisePlotDRC3_F;
    FloatS1D        PhaseNoisePlotDRC3_P;
    FloatS1D        PhaseNoisePlotDRC4_F;
    FloatS1D        PhaseNoisePlotDRC4_P;
    FloatS1D        PhaseNoisePlotDRC5_F;
    FloatS1D        PhaseNoisePlotDRC5_P;
    FloatS1D        PhaseNoisePlotDRC1_Both;
    FloatS1D        PhaseNoisePlotDRC2_Both;
    FloatS1D        PhaseNoisePlotDRC3_Both;
    FloatS1D        PhaseNoisePlotDRC4_Both;
    FloatS1D        PhaseNoisePlotDRC5_Both;
    
    FloatS1D        FreqData                (num_points);               // Frequency Data

    FloatS1D        AwgBbIWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatS1D        AwgBbQWaveform          (AWG_CW_WAVEFORM_SIZE);     // Fundmental Meas 1
    FloatM1D        DigTimeDomain           (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain           (AWG_CW_WAVEFORM_SIZE/2+1);

    FloatM1D        MeasDataAll1            (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        MeasDataAll_diff1_2     (num_points*num_points_p);  // Fundmental Meas 1
    
    FloatM1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_usb        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_lsb        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_car        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_cs         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_sb         (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        MeasDataAll1x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll1x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll1x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll1x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll1_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll1_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll3p           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
   
    FloatM1D        MeasDataAll_v1          (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasDataAll_v2          (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        MeasDataErrorAll1       (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinDataAll1             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll1           (num_points*num_points_p);  // Fundmental Meas 1

    FloatM1D        MeasDataErrorAll2       (num_points*num_points_p);  // Fundmental Meas 1
	 FloatM1D        LinDataAll2             (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErDataAll2           (num_points*num_points_p);  // Fundmental Meas 1
	
	 FloatM1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatM1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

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
    FloatM          msr_vpwr3;        
    FloatM          msr_vpwr4;        
    FloatM          msr_vpwr5;        
    FloatM          msr_vpwr6;        
    FloatM          msr_vpwr7;        
    FloatM          msr_vpwr8;        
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

    StringS         Loopback1_test   = "CwLoopBackTest";
    StringS         Loopback2_test   = "CwModLoopBackTest";

    StringM1D       LoopDataAll             (num_points);
    StringM1D       LoopErrorDataAll        (num_points);
    StringM1D       LoopDataAll_m           (num_points);
    StringM1D       LoopErrorDataAll_m      (num_points);

    FloatM1D        MeasureDataAll1            (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataAll2            (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorAll1       (num_points_p);  // Fundmental Meas 1
    FloatM1D        MeasureDataErrorAll2       (num_points_p);  // Fundmental Meas 1
    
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
    StringS         comment_v2      = "NightHawk_Verify_Program";
    StringS         comment_v3      = "NightHawk_Verify_Program";
    StringS         comment_v4      = "NightHawk_Verify_Program";
    StringS         comment2        = "NightHawk_Verify_Program";
    StringS         comment3        = "NightHawk_Verify_Program";
    StringS         comment2_nh     = "NightHawk_Verify_Program";
    StringS         comment3_nh     = "NightHawk_Verify_Program";

    UnsignedS       SRC_port1       = 3;
    UnsignedS       SRC_port2       = 3;
    UnsignedS       MSR_port1       = 4;
    UnsignedS       MSR_port2       = 4;

    GpibSpecAn SpecAnalyzer;

    if (false)
    {
        RF.DriverCommand("IO_DELAY_ON");
        DSP.DriverCommand("IO_DELAY_ON");
    }
    else
    {
        RF.DriverCommand("IO_DELAY_OFF");
        DSP.DriverCommand("IO_DELAY_OFF");
    }
            
    RF.Initialize();

    RunTime.SetActiveSites(SITE_1);
    Sites   SaveSites = ActiveSites;
   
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

    z       = 0;
    z_count = z;
    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    for ( i_count = 1 ; i_count <=  num_points ; i_count++ )
    {
        current_frequency = start_freq + ((i_count-1)*(frequency_res));
        printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

        msr_pwr_previous    = 0;
        msr_pwr_nh1_previous = 0;
        msr_pwr_nh2_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));
         // current_power = start_power;//+ ((j_count-1)*(power_res));
            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
       
            ExpectedDataAll[z_count] = current_power + 0.;

            TIME.StartTimer();

            static BoolS first_run = true;

            if (show_test_details)
            {
                printf("Src Unison\n");
            }
            comment         = "URF_Driver_SrcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_nh      = "URF_Driver_SrcCw_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_usb     = "URF_Driver_SrcCw_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_car     = "URF_Driver_SrcCw_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lsb     = "URF_Driver_SrcCw_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_sb      = "URF_Driver_SrcCw_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_cs      = "URF_Driver_SrcCw_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lo      = "URF_Driver_SrcCw_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_dif     = "URF_Driver_SrcCw_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_err     = "URF_Driver_SrcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lin     = "URF_Driver_SrcCw_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_lin_err = "URF_Driver_SrcCw_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_v       = "URF_Driver_SrcCw_MeasSynthSrcV_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_v2      = "URF_Driver_SrcCw_MeasSynthMsrV_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_v3      = "URF_Driver_SrcCw_MeasFemMsrRmsV_"    +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment_v4      = "URF_Driver_SrcCw_MeasSrcIQ_V_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment2_nh     = "URF_Driver_SrcCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment3_nh     = "URF_Driver_SrcCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
            static StringS  source_cw_setup ="CwCompareSource"; 
 
            // Normal CW measure
//if ((GetIntOpVar("TimingMode"))>0){ProfileTT::SnapProfileTTime("BeforeSource1");}
ProfileTT::SnapProfileTTime         ("BeforeSource1");
            NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, Loopback1_test);
ProfileTT::SnapProfileTTime         ("NHSource1");

            if  (false) // (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

            FloatS                              detectorvoltage1; 
if (!simple_mode) 
{
         // detectorvoltage1                    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFS, 10); //DET_RF_VOUT_SRC
            msr_vpwr1[SITE_1]                   = detectorvoltage1;
            msr_vpwr1[SITE_2]                   = detectorvoltage1;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_1");
            rf_rms_voltage1                     = double(detectorvoltage1);
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr1;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet1");
}

if (!simple_mode) 
{
            FloatS                              detectorvoltage7; 
         // detectorvoltage7                    = RFDIAG.GetNighthawkSrcAdc(RF_BRICK_1, IQ_LG_DET, 10);
            msr_vpwr7[SITE_1]                   = detectorvoltage7;
            msr_vpwr7[SITE_2]                   = detectorvoltage7;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_1");
            rf_rms_voltage7                     = double(detectorvoltage7);
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr7;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet1");
}

           TIME.Wait   ( 5ms );
ProfileTT::SnapProfileTTime("RFWait1");

            FreqData [i_count-1]       = current_frequency; 

            if  ( current_power > LO_Change_Power )
            {
                LO_Frequency = LO1_Frequency;
            }
            else
            {
                LO_Frequency = LO2_Frequency;
            }

            FloatS    meas_range = 10dBm; //- ((j_count-1)*(1));
            if ( current_power < MeasureRangeChangeOver )   // -60.0dBm
            {
                meas_range = -45dBm;
            }
//meas_range = 10dBm;
//meas_range = -45dBm;

                FloatM                                  power_meas1;
                FloatM                                  calc_power_meas1;
                FloatM1D                                time_domain_meas1(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                                freq_domain_meas1(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                                    number_measure_setups1;
ProfileTT::SnapProfileTTime("BeforeMeasure");
                NHMSRCW.NhRFMsrCW_ResBW                 ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas1, calc_power_meas1, time_domain_meas1, freq_domain_meas1, Loopback1_test);
ProfileTT::SnapProfileTTime("NHMeasure1");
            // NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups1);
if (!simple_mode) 
{
            FloatS              detectorvoltage2; 
         // detectorvoltage2    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFM,  10); //DET_RF_VOUT_MSR
            msr_vpwr2[SITE_1]   = detectorvoltage2;
            msr_vpwr2[SITE_2]   = detectorvoltage2;
            rf_rms_voltage2     = double(detectorvoltage2);
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_6");
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr2;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet3");
}
if (!simple_mode) 
{
            FloatS              detectorvoltage3; 
         // detectorvoltage3    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port1, 10);
            msr_vpwr3[SITE_1]   = detectorvoltage3;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_5");
         // detectorvoltage3    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port2, 10);
            msr_vpwr3[SITE_2]   = detectorvoltage3;
            rf_rms_voltage3     = double(detectorvoltage3);
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_6");
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr3;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet3");
}

                DigTimeDomain                           = time_domain_meas1;
                DigFreqDomain                           = freq_domain_meas1;
    
                msr_pwr_nh1                                     = calc_power_meas1;
                MeasureDataAll1.Slice(j_count-1,j_count-1)      = calc_power_meas1;
                msr_err1                                        = -1*(ExpectedDataAll[z_count] - msr_pwr_nh1);
                MeasDataErrorAll1.Slice(z_count,z_count)        = -1*(ExpectedDataAll[z_count] - msr_pwr_nh1);
                MeasureDataErrorAll1.Slice(j_count-1,j_count-1) = -1*(ExpectedDataAll[z_count] - msr_pwr_nh1);

                msr_lin1                                = (msr_pwr_nh1_previous - msr_pwr_nh1);
                msr_lin1_err                            = msr_lin1 + power_res;
                if ( j_count == 1 )
                {
                    msr_lin1                            = (-1*power_res);
                    msr_lin1_err                        = 0.0;
                }

                LinDataAll1.Slice(z_count,z_count)      = msr_lin1;
                LinErDataAll1.Slice(z_count,z_count)    = msr_lin1_err;
                MeasDataAll1.Slice(z_count,z_count)     = msr_pwr_nh1;
    
                if ( measure_harmonic ) 
                {
                    if ( (current_frequency*2) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW              ( MSR       , current_frequency*2, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas1, calc_power_meas1, time_domain_meas1, freq_domain_meas1, Loopback1_test);
                        msr_pwr_nh1_2                        = calc_power_meas1;
                    }
                    else
                    {
                         msr_pwr_nh1_2                       = -100.0;                   
                    }                  
                    MeasDataAll1x2.Slice(z_count,z_count)    = msr_pwr_nh1_2;
                    msr_pwr_diff_nh1_2                       = msr_pwr_nh1 - msr_pwr_nh1_2;
                    MeasDataDiffAll1x2.Slice(z_count,z_count)= msr_pwr_nh1 - msr_pwr_nh1_2;

ProfileTT::SnapProfileTTime("NHMeasureHar2");
 
                    if ( (current_frequency*3) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW              ( MSR       , current_frequency*3, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas1, calc_power_meas1, time_domain_meas1, freq_domain_meas1, Loopback1_test);
                        msr_pwr_nh1_3                        = calc_power_meas1;
                    }
                    else
                    {
                        msr_pwr_nh1_3                        = -100.0;
                    }
                    MeasDataAll1x3.Slice(z_count,z_count)    = msr_pwr_nh1_3;
                    msr_pwr_diff_nh1_3                       = msr_pwr_nh1 - msr_pwr_nh1_3;
                    MeasDataDiffAll1x3.Slice(z_count,z_count)= msr_pwr_nh1 - msr_pwr_nh1_3;                    

ProfileTT::SnapProfileTTime("NHMeasureHar3");

                }

            NHMISCRF.StopNhRfWaveform       (SRC, Loopback1_test);                
            RF.DeleteSetup                  ( Loopback1_test );

            if (show_test_details)
            {
                printf("Src Unison\n");
            }
                    comment         = "URF_Driver_SrcCw_MeasSpec_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_nh      = "URF_Driver_SrcCw_MeasNh_"            +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_usb     = "URF_Driver_SrcCw_MeasNh_usb_"        +CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_car     = "URF_Driver_SrcCw_MeasNh_car_"        +CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lsb     = "URF_Driver_SrcCw_MeasNh_lsb_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_sb      = "URF_Driver_SrcCw_MeasNh_ssbs_"       +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_cs      = "URF_Driver_SrcCw_MeasNh_css_"        +CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lo      = "URF_Driver_SrcCw_MeasLO_"            +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lo_diff = "URF_Driver_SrcCw_MeasLODif_"         +CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_dif     = "URF_Driver_SrcCw_MeasDif_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_err     = "URF_Driver_SrcCw_MeasPowerEr_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lin     = "URF_Driver_SrcCw_MeasLin_"           +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_lin_err = "URF_Driver_SrcCw_MeasLinErr_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_v       = "URF_Driver_SrcCw_MeasSynthSrcV_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_v2      = "URF_Driver_SrcCw_MeasSynthMsrV_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_v3      = "URF_Driver_SrcCw_MeasFemMsrRmsV_"    +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment_v4      = "URF_Driver_SrcCw_MeasSrcIQ_V_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment2_nh     = "URF_Driver_SrcCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment3_nh     = "URF_Driver_SrcCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                    static StringS  source_cw_mod_setup =comment; 

            measure_lo       = !simple_mode;
            measure_bb_tones = !simple_mode;
 
            FloatS1D    MHz_waveformI;
            FloatS1D    MHz_waveformQ;
            FloatM1D    MHz_waveformIs;
            FloatM1D    MHz_waveformQs;

ProfileTT::SnapProfileTTime         ("BeforeSource2");
            UnsignedM   loop_count  = 0;

            NHSRCMOD.NhRfSrcModCw        (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR,  current_power, rf_wait_test, true , Loopback2_test  );
         // NHSRCMOD.SourceWaveformJames ( SRC, Loopback2_test, current_frequency, current_power, MHz_waveformIs, MHz_waveformQs, 49.0MHz, true );
ProfileTT::SnapProfileTTime         ("NHSource2");

            AwgBbIWaveform           = MHz_waveformI;
            AwgBbQWaveform           = MHz_waveformQ;

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

if (!simple_mode) 
{
            FloatS              detectorvoltage4; 
         // detectorvoltage4                    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFS, 10); //DET_RF_VOUT_SRC
            msr_vpwr4[SITE_1]                   = detectorvoltage4;
            msr_vpwr4[SITE_2]                   = detectorvoltage4;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_1");
            rf_rms_voltage4                     = double(detectorvoltage4);
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr4;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet2");
}

if (!simple_mode) 
{
            FloatS                              detectorvoltage8; 
         // detectorvoltage8                    = RFDIAG.GetNighthawkSrcAdc(RF_BRICK_1, IQ_LG_DET, 10);
            msr_vpwr8[SITE_1]                   = detectorvoltage8;
            msr_vpwr8[SITE_2]                   = detectorvoltage8;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_1");
            rf_rms_voltage8                     = double(detectorvoltage8);
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr8;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet1");
}
          
            TIME.Wait   ( 5ms );
ProfileTT::SnapProfileTTime("RFWait2");
 
            if  ( current_power > LO_Change_Power )
            {
                LO_Frequency = LO1_Frequency;
            }
            else
            {
                LO_Frequency = LO2_Frequency;
            }


                FloatM                                  power_meas2;
                FloatM                                  calc_power_meas2;
                FloatM1D                                time_domain_meas2(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                                freq_domain_meas2(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                                    number_measure_setups2;
ProfileTT::SnapProfileTTime("BeforeMeasure2");
                NHMSRCW.NhRFMsrCW_ResBW                 ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
             // NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups2 );
ProfileTT::SnapProfileTTime("NHMeasure2");

if (!simple_mode) 
{
            FloatS              detectorvoltage5; 
         // detectorvoltage5                    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFM, 10); //DET_RF_VOUT_SRC
            msr_vpwr5[SITE_1]                   = detectorvoltage5;
            msr_vpwr5[SITE_2]                   = detectorvoltage5;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_1");
            rf_rms_voltage5                     = double(detectorvoltage5);
            MeasDataAll_v1.Slice(z_count,z_count)= msr_vpwr5;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet2");
}            
if (!simple_mode) 
{
            FloatS              detectorvoltage6; 
         // detectorvoltage6    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port1, 10);
            msr_vpwr6[SITE_1]   = detectorvoltage6;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_5");
         // detectorvoltage6    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port2, 10);
            msr_vpwr6[SITE_2]   = detectorvoltage6;
            rf_rms_voltage6     = double(detectorvoltage6);
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_6");
            MeasDataAll_v2.Slice(z_count,z_count)= msr_vpwr6;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet3");
}

                DigTimeDomain                           = time_domain_meas2;
                DigFreqDomain                           = freq_domain_meas2;
                
                MeasureDataAll2.Slice(j_count-1,j_count-1)  = calc_power_meas2;
                msr_pwr_nh2                             = calc_power_meas2;
                msr_err2                                = -1*(ExpectedDataAll[z_count] - msr_pwr_nh2);
                MeasDataErrorAll2.Slice(z_count,z_count)= -1*(ExpectedDataAll[z_count] - msr_pwr_nh2);
                MeasureDataErrorAll2.Slice(j_count-1,j_count-1)  = -1*(ExpectedDataAll[z_count] - msr_pwr_nh2);

                msr_lin2                                 = (msr_pwr_nh2_previous - msr_pwr_nh2);
                msr_lin2_err                             = msr_lin2 + power_res;
                if ( j_count == 1 )
                {
                    msr_lin2                             = (-1*power_res);
                    msr_lin2_err                         = 0.0;
                }
                LinDataAll2.Slice(z_count,z_count)       = msr_lin2;
                LinErDataAll2.Slice(z_count,z_count)     = msr_lin2_err;
                MeasDataAll2.Slice(z_count,z_count)      = msr_pwr_nh2;
    
                if ( measure_lo ) 
                {
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency + LO_Frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                    msr_pwr_nh2_lo                      = calc_power_meas2;
                    MeasDataAll2_LO.Slice(z_count,z_count)= msr_pwr_nh2_lo;

                    msr_pwr_nh2_lo_diff                 = msr_pwr_nh2 - msr_pwr_nh2_lo;
                    MeasDataDiffAll2_LO.Slice(z_count,z_count)= msr_pwr_nh2 - msr_pwr_nh2_lo;
ProfileTT::SnapProfileTTime("NHMeasure2Lo");
                }

                if ( measure_bb_tones ) 
                {
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                    msr_pwr_nh2_usb                     = calc_power_meas2;
                    MeasDataAll2_usb.Slice(z_count,z_count)= msr_pwr_nh2_usb;
ProfileTT::SnapProfileTTime("NHMeasure2");

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - BB_Offset_Frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                    msr_pwr_nh2_car                     = calc_power_meas2;
                    MeasDataAll2_car.Slice(z_count,z_count)= msr_pwr_nh2_car;

                    MeasDataAll2_cs.Slice(z_count,z_count)= msr_pwr_nh2_usb - msr_pwr_nh2_car;
                    msr_pwr_nh2_cs                       = msr_pwr_nh2_usb - msr_pwr_nh2_car;
ProfileTT::SnapProfileTTime("NHMeasure2Car");

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - (2*BB_Offset_Frequency) , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                    msr_pwr_nh2_lsb                    = calc_power_meas2;
                    MeasDataAll2_lsb.Slice(z_count,z_count)= msr_pwr_nh2_lsb;

                    MeasDataAll2_sb.Slice(z_count,z_count)= msr_pwr_nh2_usb - msr_pwr_nh2_lsb;
                    msr_pwr_nh2_sb                       = msr_pwr_nh2_usb - msr_pwr_nh2_lsb;
ProfileTT::SnapProfileTTime("NHMeasure2Lsb");
                }

                if ( measure_harmonic ) 
                {
                    if ( (current_frequency*2) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*2, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                        msr_pwr_nh2_2                       = calc_power_meas2;
                   }
                    else
                    {
                         msr_pwr_nh2_2                      = -100.0; // msr_pwr_nh2                 
                    }                  
                    MeasDataAll2x2.Slice(z_count,z_count)   = msr_pwr_nh2_2;
                    msr_pwr_diff_nh2_2                      = msr_pwr_nh2 - msr_pwr_nh2_2;
                    MeasDataDiffAll2x2.Slice(z_count,z_count)= msr_pwr_nh2 - msr_pwr_nh2_2;
ProfileTT::SnapProfileTTime("NHMeasureHar2");
 
                    if ( (current_frequency*3) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*3, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                        msr_pwr_nh2_3                       = calc_power_meas2;
                    }
                    else
                    {
                        msr_pwr_nh2_3                       = -100.0;
                    }
                    MeasDataAll2x3.Slice(z_count,z_count)   = msr_pwr_nh2_3;
                    msr_pwr_diff_nh2_3                      = msr_pwr_nh2 - msr_pwr_nh2_3;
                    MeasDataDiffAll2x3.Slice(z_count,z_count)= msr_pwr_nh2 - msr_pwr_nh2_3;                    
ProfileTT::SnapProfileTTime("NHMeasureHar3");
                }

                FloatM          ll_mod = ExpectedDataAll[z_count] - 2.0dB;
                FloatM          hl_mod = ExpectedDataAll[z_count] + 2.0dB;

                NHMISCRF.StopNhRfWaveform       (SRC, Loopback2_test);                
                RF.DeleteSetup                  ( Loopback2_test );
    
 //               printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
                DLOG.Value(msr_pwr_nh1,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_pwr_nh2,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);

						msr_diff = msr_pwr_nh1 - msr_pwr_nh2;
                MeasDataAll_diff1_2.Slice(z_count,z_count)= msr_diff;
                DLOG.Value(msr_diff,         	 ll, hl,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);

                DLOG.Value(msr_lin1,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+4);
                DLOG.Value(msr_lin1_err,         -1.0, 1.0,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+5);
                DLOG.Value(msr_lin2,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                DLOG.Value(msr_lin2_err,         -1.0, 1.0,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+7);
                if ( measure_lo ) 
                {
                    DLOG.Value(msr_pwr_nh2_lo,       ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+8);
                    DLOG.Value(msr_pwr_nh2_lo_diff,  ll, hl,          "dBm", comment_lo_diff,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+9);
                }
                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr_nh1_2,        ll, hl,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+10);
                    DLOG.Value(msr_pwr_nh1_3,        ll, hl,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+11);
                    DLOG.Value(msr_pwr_diff_nh1_2,   20., 120.,        "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+12);
                    DLOG.Value(msr_pwr_diff_nh1_3,   20., 120.,        "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+13);
                    DLOG.Value(msr_pwr_nh2_2,        ll, hl,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+14);
                    DLOG.Value(msr_pwr_nh2_3,        ll, hl,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+15);
                    DLOG.Value(msr_pwr_diff_nh2_2,   20., 120.,        "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+16);
                    DLOG.Value(msr_pwr_diff_nh2_3,   20., 120.,        "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+17);
                }
                        
            if ( true )
            {
                DLOG.Value(msr_vpwr1, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+18);
                DLOG.Value(msr_vpwr7, 0.0, 5.0,              "V", comment_v4,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+19);
                DLOG.Value(msr_vpwr2, 0.0, 5.0,              "V", comment_v2,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+20);
                DLOG.Value(msr_vpwr3, 0.0, 5.0,              "V", comment_v3,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+21);
                DLOG.Value(msr_vpwr4, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+22);
                DLOG.Value(msr_vpwr8, 0.0, 5.0,              "V", comment_v4,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+23);
                DLOG.Value(msr_vpwr5, 0.0, 5.0,              "V", comment_v2,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+24);
                DLOG.Value(msr_vpwr6, 0.0, 5.0,              "V", comment_v3,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+25);
            }

            if ( measure_bb_tones )
            {
                DLOG.Value(msr_pwr_nh2_usb,        ll, hl, "dBm", comment_usb,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+26);
                DLOG.Value(msr_pwr_nh2_car,        ll, hl, "dBm", comment_car,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+27);
                DLOG.Value(msr_pwr_nh2_lsb,        ll, hl, "dBm", comment_lsb,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+28);
                DLOG.Value(msr_pwr_nh2_cs,         30, 80, "dBm", comment_cs,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+29);
                DLOG.Value(msr_pwr_nh2_sb,         30, 80, "dBm", comment_sb,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+30);
            }
            
            msr_pwr_nh1_previous = msr_pwr_nh1;
            msr_pwr_nh2_previous = msr_pwr_nh2;
            msr_pwr_previous    = msr_pwr;
            z_count++;

        }
  
        StringS filename   = text_file_location;
        StringS testername = SYS.GetTesterName();
        StringS testerOs   = SYS.GetTesterOS();
        UnsignedS TestMonth;
        UnsignedS TestDay;
        UnsignedS TestYear;
        TIME.GetDate( TestMonth, TestDay, TestYear );

        Sites   SaveSites = ActiveSites;
        for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
        {

            filename+= testername+"_"+testerOs+"_"+SerialNumber+"_LoopBackPowerSweep_Port"+(CONV.UnsignedToString(UnsignedS(*s1)))+"_";
            filename+= (CONV.FloatToString((current_frequency)))+"Hz_";            
            filename+= (CONV.FloatToString((start_power)))+"dBm_to_"+CONV.FloatToString((stop_power))+"dBm_Step"+CONV.FloatToString(FloatS(power_res))+"dB_";
            filename+= (CONV.UnsignedToString(TestYear))+(CONV.UnsignedToString(TestMonth))+(CONV.UnsignedToString(TestDay));
            filename+= ".txt";
            LoopDataAll[*s1][i_count-1] = filename;

            if (write_data_file)
            {
                printf(filename+"\n");
                MD_MATH.WriteFloatArray ( filename , MeasureDataAll1[*s1],             Ascii);                
            }

        }
 
    }
    StringS comment_freq    = "URF_Driver_SrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_SrcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+31);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+32); 

ProfileTT::SnapProfileTTime("Dlog");

    VSAPlotter::PlotConfiguration my_config  = VSAPlotter::PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		        = "PowerStep";
    my_config.xaxisconfig.Units 		        = "dB";
    my_config.xaxisconfig.Multiplier 	     = 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	          = start_power;
    my_config.xaxisconfig.Precision         = 7;
    my_config.yaxisconfig.Label             = "dB";
    my_config.yaxisconfig.Precision 	       = 7;
    my_config.plotconfig.Title 	            = "NhSrcMsrLevel";
    my_config.plotconfig.SubTitle           = "";
    my_config.plotconfig.Legend             = PLOT_LEGEND_TOP_RIGHT;

    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData1",       MeasDataAll1,           my_config );
    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData2",       MeasDataAll2,           my_config );
    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData",  ExpectedDataAll,        my_config );
    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerDiff",          "DiffData",      MeasDataAll_diff1_2,    my_config );

    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    VSAPlotter::PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH1",        MeasDataErrorAll1,       my_config );
    VSAPlotter::PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH2",        MeasDataErrorAll2,       my_config );

    if ( measure_bb_tones )
    {
        my_config.plotconfig.Title 	   = "NhSrcModCWMsrLevel";
        VSAPlotter::PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhUsbPwr",     MeasDataAll2_usb,        my_config );
        VSAPlotter::PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhCarPwr",     MeasDataAll2_car,        my_config );
        VSAPlotter::PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCw",      "NhlsbPwr",     MeasDataAll2_lsb,        my_config );
        VSAPlotter::PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCwSup",   "NhCarSup",     MeasDataAll2_cs,        my_config );
        VSAPlotter::PLOT.Basic( "NhSrcMODCWSweep1",    "OutputPower_SrcModCwSup",    "NhSS_Sup",     MeasDataAll2_sb,        my_config );
    }

    if ( measure_lo )
    {
        my_config.plotconfig.Title 	   = "NhSrcMsrLevel_LO";
        VSAPlotter::PLOT.Basic( "NhSrcSweepLO1",    "OutputPower_SrcLO",         "LinNH",        MeasDataAll2_LO,       my_config );
        VSAPlotter::PLOT.Basic( "NhSrcSweepLO1",    "OutputPower_SrcLODiff",     "LinNH",        MeasDataDiffAll2_LO,   my_config );
    }
    
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
    VSAPlotter::PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH1",        MeasDataAll_v1,           my_config );
    VSAPlotter::PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH2",        MeasDataAll_v2,           my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData1",       LinDataAll1,             my_config );
    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData2",       LinDataAll2,             my_config );
    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityErrorFrequency",  "LinNH1",        LinErDataAll1,           my_config );
    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityErrorFrequency",  "LinNH2",        LinErDataAll2,           my_config );

    if ( measure_harmonic ) 
    {
        my_config.plotconfig.Title 	   = "NhSrc_Harmonics";
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcH2Diff",     "LinNH1_H2",       MeasDataDiffAll1x2,   my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcH2Diff",     "LinNH2_H2",       MeasDataDiffAll2x2,   my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcH3Diff",     "LinNH1_H3",       MeasDataDiffAll1x3,   my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcH3Diff",     "LinNH2_H3",       MeasDataDiffAll2x3,   my_config );
//
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "ExpectedData",   ExpectedDataAll,      my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH1_H2",       MeasDataAll1x2,       my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH2_H2",       MeasDataAll2x2,       my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH1_H3",       MeasDataAll1x3,       my_config );
//        VSAPlotter::PLOT.Basic( "NhSrcSweepHar1",    "OutputPower_SrcLO",         "LinNH2_H3",       MeasDataAll2x3,       my_config );
    }

    if ( false )
    {
        my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
        VSAPlotter::PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBIWaveform",      AwgBbIWaveform,       my_config );
        VSAPlotter::PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBQWaveform",      AwgBbQWaveform,       my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
        VSAPlotter::PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",       "DigTimeBBWaveform",  DigTimeDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
        VSAPlotter::PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",       "DigFreqBBWaveform",  DigFreqDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhDrcPhaseNoisePlot";
        VSAPlotter::PLOT.Basic      ( "NhDrcOutput", "DrcOutputPhaseNoise1",     "DrcOutputWaveform1",  PhaseNoisePlotDRC_Freq,        my_config );
        VSAPlotter::PLOT.Basic      ( "NhDrcOutput", "DrcOutputPhaseNoise2",     "DrcOutputWaveform2",  PhaseNoisePlotDRC,             my_config );

//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_8192_IfFreq_16.384MHz_c.txt", PhaseNoisePlotDRC_Freq, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_8192_IfFreq_16.384MHz_b.txt", PhaseNoisePlotDRC     , Ascii  );
//
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/DRCPN_20120808_NightHawk_DigDirect_20.0000MHz_NumSam_131072_DigFS_ 8MHz_IfFreq_F.txt", PhaseNoisePlotDRC1_F, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/DRCPN_20120808_NightHawk_DigDirect_20.0000MHz_NumSam_131072_DigFS_ 8MHz_IfFreq_P.txt", PhaseNoisePlotDRC1_P, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_131072_IfFreq_8.192MHz_F.txt", PhaseNoisePlotDRC2_F, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_131072_IfFreq_8.192MHz_P.txt", PhaseNoisePlotDRC2_P, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_262144_IfFreq_8.192MHz_F.txt", PhaseNoisePlotDRC3_F, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_262144_IfFreq_8.192MHz_P.txt", PhaseNoisePlotDRC3_P, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_524288_IfFreq_8.192MHz_F.txt", PhaseNoisePlotDRC4_F, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_524288_IfFreq_8.192MHz_P.txt", PhaseNoisePlotDRC4_P, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_1015808_IfFreq_8.192MHz_F.txt", PhaseNoisePlotDRC5_F, Ascii  );
//    MD_MATH.GetFloatArray("/u/wtelesfo/Test_Development/NightHawk_Data/PhaseNoise/DutRef/20121107/SpecData/4MHz/NHDRC_20121107_NightHawk_20.0000MHz_NumSam_1015808_IfFreq_8.192MHz_P.txt", PhaseNoisePlotDRC5_P, Ascii  );
//
//    PhaseNoisePlotDRC_Both.Resize((PhaseNoisePlotDRC_Freq.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC_Freq, 0, 1, PhaseNoisePlotDRC_Both, 0, 2, PhaseNoisePlotDRC_Freq.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC     , 0, 1, PhaseNoisePlotDRC_Both, 1, 2, PhaseNoisePlotDRC.GetSize()-1);
//
//    PhaseNoisePlotDRC1_Both.Resize((PhaseNoisePlotDRC1_F.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC1_F, 0, 1, PhaseNoisePlotDRC1_Both, 0, 2, PhaseNoisePlotDRC1_F.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC1_P, 0, 1, PhaseNoisePlotDRC1_Both, 1, 2, PhaseNoisePlotDRC1_P.GetSize()-1);
//    PhaseNoisePlotDRC2_Both.Resize((PhaseNoisePlotDRC2_F.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC2_F, 0, 1, PhaseNoisePlotDRC2_Both, 0, 2, PhaseNoisePlotDRC2_F.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC2_P, 0, 1, PhaseNoisePlotDRC2_Both, 1, 2, PhaseNoisePlotDRC2_P.GetSize()-1);
//    PhaseNoisePlotDRC3_Both.Resize((PhaseNoisePlotDRC3_F.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC3_F, 0, 1, PhaseNoisePlotDRC3_Both, 0, 2, PhaseNoisePlotDRC3_F.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC3_P, 0, 1, PhaseNoisePlotDRC3_Both, 1, 2, PhaseNoisePlotDRC3_P.GetSize()-1);
//    PhaseNoisePlotDRC4_Both.Resize((PhaseNoisePlotDRC4_F.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC4_F, 0, 1, PhaseNoisePlotDRC4_Both, 0, 2, PhaseNoisePlotDRC4_F.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC4_P, 0, 1, PhaseNoisePlotDRC4_Both, 1, 2, PhaseNoisePlotDRC4_P.GetSize()-1);
//    PhaseNoisePlotDRC5_Both.Resize((PhaseNoisePlotDRC5_F.GetSize())*2);
//    VP.Pick(PhaseNoisePlotDRC5_F, 0, 1, PhaseNoisePlotDRC5_Both, 0, 2, PhaseNoisePlotDRC5_F.GetSize()-1);
//    VP.Pick(PhaseNoisePlotDRC5_P, 0, 1, PhaseNoisePlotDRC5_Both, 1, 2, PhaseNoisePlotDRC5_P.GetSize()-1);
//            
//    VSAPlotter::PlotConfiguration my_config2    = VSAPlotter::PLOT.GetConfigLine();
//    my_config2.xaxisconfig.Label 		            = "Frequency(Hz)";
//    my_config2.xaxisconfig.Units 		            = "";
//    my_config2.xaxisconfig.Multiplier 	        = 1;   // (-1*power_res);
//    my_config2.xaxisconfig.Offset 	            = start_power;
//    my_config2.xaxisconfig.Precision            = 7;
//    my_config2.yaxisconfig.Label                = "PhaseNoise(dBc/Hz)";
//    my_config2.yaxisconfig.Precision 	          = 7;
//    my_config2.plotconfig.Title 	              = "DRC_PhaseNoise";
//    my_config2.plotconfig.SubTitle              = "";
//    my_config2.plotconfig.Legend                = PLOT_LEGEND_TOP_RIGHT;
//
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz";
// // VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise",  PhaseNoisePlotDRC_Both, my_config2);
//    
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "OriginalData20120807",          PhaseNoisePlotDRC1_Both, my_config2);
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise131072_N",    PhaseNoisePlotDRC2_Both, my_config2);
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise262144_N",    PhaseNoisePlotDRC3_Both, my_config2);
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise524288_N",    PhaseNoisePlotDRC4_Both, my_config2);
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise1015808_N",   PhaseNoisePlotDRC5_Both, my_config2);
//    
//
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz_Original";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN1", "DrcOutputPhaseNoise", "OriginalData20120807",         PhaseNoisePlotDRC1_Both, my_config2);
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz_131072_Sam";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN2", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise131072_N",   PhaseNoisePlotDRC2_Both, my_config2);
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz_262144_Sam";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN3", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise262144_N",   PhaseNoisePlotDRC3_Both, my_config2);
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz_524288_Sam";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN4", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise524288_N",   PhaseNoisePlotDRC4_Both, my_config2);
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz_1015808_Sam";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputPN5", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise1015808_N",  PhaseNoisePlotDRC5_Both, my_config2);
//
//    my_config2.plotconfig.Title 	              = "NightHawk_DutReference_PhaseNoisePlot_20MHz";
//    VSAPlotter::PLOT.BasicXY ("NhDrcOutputSpec", "DrcOutputPhaseNoise", "Drc20MHz_PhasNoise",  PhaseNoisePlotDRC4_Both, my_config2);

    }

    fclose(datafile);

ProfileTT::SnapProfileTTime(__func__);
 
// RF.Initialize();
}
