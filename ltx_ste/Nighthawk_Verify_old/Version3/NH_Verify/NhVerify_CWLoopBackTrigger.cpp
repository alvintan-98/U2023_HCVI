#include    "UnisonDiag.h"
#include    "Unison.h"
#include    "other.h"
#include    "NhSource.h"

#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     10.0MHz

#define     manual_check            false
#define     simple_mode             false
#define     measure_harmonic        true
#define     OutputOffset            7.0
#define     SigGen_Offset           2.2
#define     outset_compare          0.00 // 2.93  //  0.0  // -1.55
#define     measure_spec_lvl        0.0
#define     MeasureRangeChangeOver  -160dBm

#define     i_mul                   100000
#define     j_mul                   100


void SweepNh1_SrcCWO_TriggerOutput  ( PinM SRC, PinM MSR, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS trigger_level,  BoolS rf_src_normal, FloatS rf_wait_test , BoolS use_freq_list )
{

ProfileTT::SnapProfileTTime(StringS(__func__) + "_start");

    StringS1D       RfSetups        = RF.GetSetups();
    IntS            number_setups   = RfSetups.GetSize();
    printf("RF.Setup Available:    %d\n", int(number_setups));
    for ( int setup_num = 0 ; setup_num <  number_setups; setup_num++)
    {
        printf("RF.Setup Delete:    "+(RfSetups[setup_num])+"\n");
        RF.DeleteSetup              (RfSetups[setup_num]);
    }    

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

    UnsignedS       SRC_port1       = 1;
    UnsignedS       SRC_port2       = 3;
    UnsignedS       MSR_port1       = 2;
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

    RunTime.SetActiveSites(SITE_1);
    Sites   SaveSites = ActiveSites;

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
            static StringS  source_cw_mod_setup =comment; 

            measure_lo       = !simple_mode;
            measure_bb_tones = !simple_mode;
 
            FloatS1D    MHz_waveformI;
            FloatS1D    MHz_waveformQ;
ProfileTT::SnapProfileTTime             ("BeforeSource2");
            if (rf_src_normal)
            {
                NHSRCCW.NhRfSrcCW           (SRC, current_frequency, current_power , RF_PERFORMANCE_HIGH_LINEARITY , rf_wait_test, Loopback1_test);
            }
            else
            {
                NHSRCMOD.NhRfSrcModCwTrig   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, 0, 0, current_power, rf_wait_test, true,  Loopback2_test );
            }
ProfileTT::SnapProfileTTime             ("NHSource2");

            IntS    NumSourceSetups;
            NHMISCRF.NhRfCheckSetups                ( SRC,  NH_SOURCE, NumSourceSetups );

            AwgBbIWaveform           = MHz_waveformI;
            AwgBbQWaveform           = MHz_waveformQ;

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

if (!simple_mode) 
{
            FloatS              detectorvoltage4; 
            detectorvoltage4                    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFS, 10); //DET_RF_VOUT_SRC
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
            detectorvoltage8                    = RFDIAG.GetNighthawkSrcAdc(RF_BRICK_1, IQ_LG_DET, 10);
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

            FloatS    meas_range = 0.123456789dBm; //- ((j_count-1)*(1));
            if ( current_power < MeasureRangeChangeOver )   // -60.0dBm
            {
                meas_range = -40dBm;
            }

                FloatM                                  power_meas2;
                FloatM                                  calc_power_meas2;
                FloatM1D                                time_domain_meas2(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                                freq_domain_meas2(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                                    number_measure_setups2;
ProfileTT::SnapProfileTTime("BeforeMeasure2");
                NHMSRCW.NhRFMsrCW_ResBWTrig             ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, 1 , trigger_level, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas2, Loopback2_test);
                NHMSRCW.NhRFMsrCaptureCW_ResBWTrig      ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, power_meas2, calc_power_meas2, time_domain_meas2, freq_domain_meas2, Loopback2_test);
                NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups2 );
ProfileTT::SnapProfileTTime("NHMeasure2");

//         UnsignedS overrange_value1 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x888 );
//         printf("Digitizer CH 1 REG %x Has hardware timeout:\n", int(overrange_value1));
//         UnsignedS overrange_value2 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x88C );
//         printf("Digitizer CH 2 REG %x Has hardware timeout:\n", int(overrange_value2));
//         UnsignedS overrange_value3 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x890 );
//         printf("Digitizer CH 3 REG %x Has hardware timeout:\n", int(overrange_value3));
//         UnsignedS overrange_value4 = RFDIAG.ReadNighthawkRegister    ( RF_BRICK_1, 0x894 );
//         printf("Digitizer CH 4 REG %x Has hardware timeout:\n", int(overrange_value4));

if (!simple_mode) 
{
            FloatS              detectorvoltage5; 
            detectorvoltage5                    = RFDIAG.GetNighthawkSynthAdc(RF_BRICK_1, DET_RFM, 10); //DET_RF_VOUT_SRC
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
            detectorvoltage6    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port1, 10);
            msr_vpwr6[SITE_1]   = detectorvoltage6;
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_5");
            detectorvoltage6    = RFDIAG.GetNighthawkRecvAdc(RMS, MSR_port2, 10);
            msr_vpwr6[SITE_2]   = detectorvoltage6;
            rf_rms_voltage6     = double(detectorvoltage6);
ProfileTT::SnapProfileTTimeDetail   ("Detector_Meas_6");
            MeasDataAll_v2.Slice(z_count,z_count)= msr_vpwr6;
ProfileTT::SnapProfileTTime         ("Detector_MeasureLogDet3");
}
               
                DigTimeDomain                           = time_domain_meas2;
                DigFreqDomain                           = freq_domain_meas2;
                
                msr_pwr_nh2                             = calc_power_meas2 + outset_compare + OutputOffset;
                msr_err2                                = -1*(ExpectedDataAll[z_count] - msr_pwr_nh2);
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
                MeasDataAll2.Slice(z_count,z_count)      = msr_pwr_nh2;
    
                FloatM          ll_mod = ExpectedDataAll[z_count] - 2.0dB;
                FloatM          hl_mod = ExpectedDataAll[z_count] + 2.0dB;

                NHMISCRF.StopNhRfWaveform       (SRC, Loopback2_test);                
                RF.DeleteSetup                  ( Loopback2_test );
    
 //               printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
                DLOG.Value(msr_pwr_nh2,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);

                DLOG.Value(msr_lin2,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                DLOG.Value(msr_lin2_err,         -1.0, 1.0,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+7);
                        
            if ( false )
            {
                DLOG.Value(msr_vpwr4, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+22);
                DLOG.Value(msr_vpwr8, 0.0, 5.0,              "V", comment_v4,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+23);
                DLOG.Value(msr_vpwr5, 0.0, 5.0,              "V", comment_v2,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+24);
                DLOG.Value(msr_vpwr6, 0.0, 5.0,              "V", comment_v3,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+25);
            }

            msr_pwr_nh1_previous = msr_pwr_nh1;
            msr_pwr_nh2_previous = msr_pwr_nh2;
            msr_pwr_previous    = msr_pwr;
            z_count++;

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

//    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData1",       MeasDataAll1,           my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData2",       MeasDataAll2,           my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData",  ExpectedDataAll,        my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcSweep1",      "OutputPowerDiff",          "DiffData",      MeasDataAll_diff1_2,    my_config );

    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
//    VSAPlotter::PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH1",        MeasDataErrorAll1,       my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH2",        MeasDataErrorAll2,       my_config );
    
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
//    VSAPlotter::PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH1",        MeasDataAll_v1,           my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "NH2",        MeasDataAll_v2,           my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
//    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData1",       LinDataAll1,             my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData2",       LinDataAll2,             my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityErrorFrequency",  "LinNH1",        LinErDataAll1,           my_config );
//    VSAPlotter::PLOT.Basic( "NhSrcLin1",        "LinearityErrorFrequency",  "LinNH2",        LinErDataAll2,           my_config );


    if ( true )
    {
        my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
//        VSAPlotter::PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBIWaveform",      AwgBbIWaveform,       my_config );
//        VSAPlotter::PLOT.Basic( "NhAwgBbWavform1",   "AwgLoadedWaveform",         "AwgBBQWaveform",      AwgBbQWaveform,       my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
        VSAPlotter::PLOT.Basic( "NhDigTimeWavform1", "DigMeasTimeWaveform",       "DigTimeBBWaveform",  DigTimeDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
        VSAPlotter::PLOT.Basic( "NhDigFreqWavform1", "DigMeasFreqWaveform",       "DigFreqBBWaveform",  DigFreqDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhDrcPhaseNoisePlot";
//        VSAPlotter::PLOT.Basic      ( "NhDrcOutput", "DrcOutputPhaseNoise1",     "DrcOutputWaveform1",  PhaseNoisePlotDRC_Freq,        my_config );
//        VSAPlotter::PLOT.Basic      ( "NhDrcOutput", "DrcOutputPhaseNoise2",     "DrcOutputWaveform2",  PhaseNoisePlotDRC,             my_config );

    }

    fclose(datafile);

ProfileTT::SnapProfileTTime(__func__);
 
 RF.Initialize();
}
