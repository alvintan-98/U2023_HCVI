#include    "UnisonDiag.h"
#include    "Unison.h"
#include    <string>

#include    "NightHawkBox.h"
#include    "AWG.h"
#include    "SRC.h"
#include    "FEM.h"
#include    "SYNTH.h"
#include    "DIG.h"
#include    "NhSource.h"
#include    "ModDemodZigbee.h"

#include    "PlotWrapper.h"
#include    "ModDemod.h"

#include    "SpecAn_440X.h"
#include    "PowerMeter.h"
#include    "gpib_generator.h"


#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     10.0MHz

#define     manual_check            true
#define     measure_both            false
#define     measure_spec            true
#define     measure_nh              false
#define     measure_nrpz            false
#define     measure_harmonic        false
#define     measure_bb_tones        false
#define     measure_lo              false
#define     OutputOffset            0.0
#define     SpecAn_Offset           1.5
#define     SigGen_Offset           2.1
#define     outset_compare          0.0  //  0.0  // -1.55
#define     measure_spec_lvl        0.0
#define     MeasPort_Offset         0.0
#define     NhMeasUtpAve            512
#define     SingleFrequency         true
#define     FreqNum                 12-1

#define     i_mul                   100000
#define     j_mul                   100


void SweepNhSrcOutput  ( PinM SRC, PinM MSR, NhRfMode_ext rf_driver_mode ,  NhSrcFunctionSel_ext func_sel , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test, BoolS use_freq_list )
{

    FloatS          current_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    FloatS          current_cable_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;
    FloatS1D        cable_freq_list;
    FloatS1D        cable_factor1;

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;
    
    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/FreqCal.NightHawkCTListRev1.CableCF_SN",        cal_freq_list,   Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/SrcCal.NightHawkCTListRev1.0dBm.CableCF_SN",    cal_factor1,     Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/SrcCal.NightHawkCTListRev1.n40dBm.CableCF_SN",  cal_factor2,     Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/FreqCableCal.CableCF_SN",                       cable_freq_list, Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/CableCal.CableCF_SN",                           cable_factor1,   Ascii);

        num_points   = cal_freq_list .GetSize();
        if (SingleFrequency) { num_points   = 1; }
        num_points_p = num_points_p ;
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
    
    FloatS          Output_PwrMTR;
    FloatS          Output_PwrSPEC;
    FloatS          Output_PwrSPEC_LO;
    FloatS          Output_PwrSPECx2;
    FloatS          Output_PwrSPECx3;
    FloatS          Output_PwrNH;
    FloatS          Output_PwrNH_usb;
    FloatS          Output_PwrNH_lsb;
    FloatS          Output_PwrNH_car;
    FloatS          Output_PwrNH_LO;
    FloatS          Output_PwrNHx2;
    FloatS          Output_PwrNHx3;

    FloatS1D        FreqData                (num_points);                 // Frequency Data
    FloatS2D        MeasData1               (num_points, num_points_p);  // Fundmental Meas 1
    FloatS2D        MeasData2               (num_points, num_points_p);  // 2nd Harmonic Meas
    FloatS2D        MeasData3               (num_points, num_points_p);  // 3rd Harmonic Meas
    FloatS2D        MeasData4               (num_points, num_points_p);  // Src Det Output Voltage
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

    FloatS1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_usb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_lsb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_car         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_cs          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_sb          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAllx2           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAllx3           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAllx2       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAllx3       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_LO          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll_LO      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x2           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x3           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x2       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x3       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    FloatS          test_power_off = -100dBm;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-100dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_nh;        
    FloatM          msr_pwr_nh_usb;        
    FloatM          msr_pwr_nh_lsb;        
    FloatM          msr_pwr_nh_car;        
    FloatM          msr_pwr_nh_cs;        
    FloatM          msr_pwr_nh_sb;        
    FloatM          msr_pwr_nh_lo;        
    FloatM          msr_pwr_nh_lo_diff;        
    FloatM          msr_pwr_nh_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_pwr_nh_2;        
    FloatM          msr_pwr_nh_3;        
    FloatM          msr_pwr_diff_spec_2;        
    FloatM          msr_pwr_diff_spec_3;        
    FloatM          msr_pwr_diff_nh_2;        
    FloatM          msr_pwr_diff_nh_3;        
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

    UnsignedS       SRC_port        = 1;
    UnsignedS       MSR_port        = 2;

    GpibSpecAn SpecAnalyzer;

    GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
      GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
      GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
//      GPIB.Talk       (GPIB_Addr_SpecAn, "*RST" );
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

    z       = 0;
    z_count = z;
    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);

    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    for ( i_count = 1 ; i_count <=  num_points ; i_count++ )
    {
        if ( use_freq_list )
        {
            current_frequency = cal_freq_list[i_count-1];
            if (SingleFrequency) { current_frequency = cal_freq_list[FreqNum]; }
            current_cable_offset = cable_factor1[i_count-1];
            if (SingleFrequency) { current_cable_offset = cable_factor1[FreqNum]; }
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
            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
       
            switch(func_sel)
            {
                case(NH_SRC_CW):
                {
                    SynthPllPower power_lvl_val;

                    ExpectedDataAll[z_count] = current_power + 0.;

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            static BoolS first_run = true;

                            if (show_test_details)
                            {
                                printf("Src Unison\n");
                            }

                            comment         = "URF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nh      = "URF_Driver_SrcCw_MeasNh_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_usb     = "URF_Driver_SrcCw_MeasNh_usb_"+CONV.FloatToString((current_frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_car     = "URF_Driver_SrcCw_MeasNh_car_"+CONV.FloatToString((current_frequency-BB_Offset_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lsb     = "URF_Driver_SrcCw_MeasNh_lsb_"+CONV.FloatToString((current_frequency-(2*BB_Offset_Frequency))/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lo      = "URF_Driver_SrcCw_MeasLO_"+CONV.FloatToString((current_frequency+LO_Frequency)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_dif     = "URF_Driver_SrcCw_MeasDif_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_err     = "URF_Driver_SrcCw_MeasPowerEr_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin     = "URF_Driver_SrcCw_MeasLin_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin_err = "URF_Driver_SrcCw_MeasLinErr_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_v       = "URF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            static StringS  source_cw_setup ="SourceCW1"; 
    
                            if (true)
                            {
                                RF.DefineSetup  ( source_cw_setup, SRC, RF_SOURCE_CW);
                                RF.ResolveSetup ( source_cw_setup );
                                RF.SetTimeout   (1);
                                first_run       = true;
                            }

                            RF.SelectSetup  (source_cw_setup);
                            if (false)
                            {
                                source_cw_setup.Print();
                            }
                            power_lvl       = double(current_power);
                            RF.SetSource    (SRC, power_lvl, current_frequency, RF_PERFORMANCE_HIGH_LINEARITY );
                            RF.Prepare      ();
                            TIME.Wait       (rf_wait_test);
        
                            FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                            rf_rms_voltage          = double(detectorvoltage);

                            break;
                        }
                        case(UseURfDriver2):
                        {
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
                            comment_v       = "URF_Driver_SrcCw_MeasV_"             +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2_nh     = "URF_Driver_SrcCw_MeasNh_2ndHar_"     +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3_nh     = "URF_Driver_SrcCw_MeasNh_3rdHar_"     +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"   +CONV.FloatToString((current_frequency*2)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"   +CONV.FloatToString((current_frequency*3)/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            static StringS  source_cw_setup =comment; 
 
                            if (true)
                            {
                                NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power, rf_wait_test, source_cw_setup);
                            }
                            else
                            {
                                FloatS1D    MHz_waveformI;
                                FloatS1D    MHz_waveformQ;
                                NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, current_power, rf_wait_test, true ,source_cw_setup );
                                AwgBbIWaveform           = MHz_waveformI;
                                AwgBbQWaveform           = MHz_waveformQ;
                            }

                            FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                            rf_rms_voltage          = double(detectorvoltage);

                            break;
                        }
                        case(UseNhRfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src NHApps\n");
                            }
    
//                            if (!RFNH.AWG.IsCalibrated())
//                            {
//                                RFNH.AWG.Calibrate();
//                            }
    
                            comment         = "URF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nh      = "URF_Driver_SrcCw_MeasNh_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_dif     = "URF_Driver_SrcCw_MeasDif_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_err     = "URF_Driver_SrcCw_MeasPowerEr_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin     = "URF_Driver_SrcCw_MeasLin_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin_err = "URF_Driver_SrcCw_MeasLinErr_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_v       = "URF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";

                            FloatS  level   = current_power;  //Cable loss factor
                            std::vector<double>   levels;
                            std::vector<unsigned> ports;

                            if (true)
                            {
                                ports.push_back(SRC_port);
//                                levels.push_back(level.GetScalarValue());
     
                             // ports.push_back(1);
                             // ports.push_back(2);
                             // ports.push_back(3);
                             // ports.push_back(4);
                             // levels.push_back(level.GetScalarValue());
                             // levels.push_back(level.GetScalarValue()+0);
                             // levels.push_back(level.GetScalarValue()+0);
                             // levels.push_back(level.GetScalarValue()+0);
                            }

//                            RFNH.NhSrcRf_MS         (current_frequency , current_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                         // RFNH.SetSource          (NH_P2, current_frequency, 20.0dBm, 0.0dBm, 10.0dBm, NH_GAIN_GAIN ) ;
                         // RFNH.SetSourceLevel     (ports, current_frequency, levels );

                            FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                            rf_rms_voltage          = double(detectorvoltage);
    
                            break;
                        }
                        case(UseNhDiagDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src Diagnostic Driver\n");
                            }
                            comment                 = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "DiagRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "DiagRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "DiagRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "DiagRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "DiagRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
//                            RFNH.NhSrcRfDiag_MS     ( current_frequency , current_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            break;
                        }
                        case(UseSigGen):
                        {
                            if (show_test_details)
                            {
                                printf("Src Diagnostic Driver\n");
                            }
                            comment                 = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "DiagRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "DiagRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "DiagRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "DiagRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "DiagRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
    
                         // RFNH.NhSrcRfDiag_MS     ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
    
                            std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
    
                            std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str() , junk_string2.size(), 0);



                            break;
                        }
                        case(DebugDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Debug Driver\n");
                            }
    
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen,  2 , 1 );
    
                            std::string junk_string = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen, 2 , junk_string.c_str() , junk_string.size(), 0 );
    
                            std::string junk_string2 = std::string (CONV.FloatToString(current_frequency));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen , 2 , junk_string2.c_str() , junk_string2.size(), 0);
    
                            break;
                        }
                        default:
                        {
                            break;
                        }
 
                    }


                }
            
                break;

                case(NH_SRC_MOD_CW):
                {
                    SynthPllPower power_lvl_val;

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            static BoolS first_run = true;
                            RF.Initialize();
    
                            if (show_test_details)
                            {
                                printf("Src Unison\n");
                            }
                            comment         = "URF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif     = "URF_Driver_SrcCw_MeasDif_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v       = "URF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            static StringS  source_cw_setup =comment; 

                        //  NHSRCMOD.NhRfSrcModCw  ( SRC, current_frequency, 1.0MHz, power_lvl, rf_wait_test );
                            FloatS1D    MHz_waveformI;
                            FloatS1D    MHz_waveformQ;
                            NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, 10.0MHz, MHz_waveformI, MHz_waveformQ, current_power, rf_wait_test, true , source_cw_setup );

                            if (true)
                            {
                                    RF.DefineSetup  ( source_cw_setup, SRC, RF_SOURCE_CW);
                                    RF.ResolveSetup ( source_cw_setup );
                                    RF.SetTimeout   (1);
                                    first_run       = true;
                            }

                            RF.SelectSetup  (source_cw_setup);
                            if (false)
                            {
                                source_cw_setup.Print();
                            }
                        
                            RF.SetSource    (SRC, power_lvl, current_frequency, RF_PERFORMANCE_HIGH_LINEARITY );
                            RF.Prepare      ();
                            TIME.Wait       (rf_wait_test);
        
                            break;
                        }
                        case(UseNhRfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src NHApps\n");
                            }
    
//                            if (!RFNH.AWG.IsCalibrated())
//                            {
//                               RFNH.AWG.Calibrate();
//                            }
    
                            comment                 = "AppsRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "AppsRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "AppsRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "AppsRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "AppsRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "AppsRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
//                            RFNH.NhSrcRf_MS         ( current_frequency , current_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                         // RFNH.SetSource          (NH_P2, current_frequency, 20.0dBm, 0.0dBm, 10.0dBm, NH_GAIN_GAIN ) ;
    
                            break;
                        }
                        case(UseNhDiagDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src Diagnostic Driver\n");
                            }
                            comment                 = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "DiagRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "DiagRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "DiagRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "DiagRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "DiagRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
//                            RFNH.NhSrcRfDiag_MS     ( current_frequency , current_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            break;
                        }
                        case(UseSigGen):
                        {
                            if (show_test_details)
                            {
                                printf("Src Diagnostic Driver\n");
                            }
                            comment                 = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "DiagRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "DiagRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "DiagRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "DiagRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "DiagRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
    
                         // RFNH.NhSrcRfDiag_MS     ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );

                            std::string junk_string = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
    
                            std::string junk_string2 = std::string (CONV.FloatToString(current_frequency/1Hz));
                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str() , junk_string2.size(), 0);
    
    

                            break;
                        }
                        case(DebugDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Debug Driver\n");
                            }
    
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen,  2 , 1 );
    
                            std::string junk_string = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen, 2 , junk_string.c_str() , junk_string.size(), 0 );
    
                            std::string junk_string2 = std::string (CONV.FloatToString(current_frequency));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen , 2 , junk_string2.c_str() , junk_string2.size(), 0);

                            break;
                        }
                        default:
                        {
                            break;
                        }
     
                    }

                }
            
                break;
           
            default:
                break;
            }            
                
            FloatS driver_time = TIME.StopTimer();
            if (print_time_driver)
            {
                printf("Driver Time: = %f\n", (double)driver_time);
            }
            TIME.Wait   ( rf_wait_test );

            FreqData [i_count-1]       = current_frequency; 

//            if ( rf_driver_mode != UseURfDriver )
            if ( true )
            {
                msr_vpwr                           = rf_rms_voltage;
                MeasData4[i_count-1][j_count-1]    = rf_rms_voltage;
                MeasDataAll3[z_count]              = rf_rms_voltage;
            }

            if  ( current_power > LO_Change_Power )
            {
                LO_Frequency = LO1_Frequency;
            }
            else
            {
                LO_Frequency = LO2_Frequency;
            }
            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

            if  (measure_nrpz)
            {
                Output_PwrMTR                   = meter.MeasurePowerDbm     ( current_frequency , power_lvl) + OutputOffset;
                msr_nrpz                        = Output_PwrMTR;
                MeasData5[i_count-1][j_count-1] = Output_PwrMTR;
            }

            if  (measure_spec)
            {

                FloatS    meas_range = 10dBm;
                if ( current_power < -60.0dBm )
                {
                    meas_range = -60dBm;
                }

                if ( use_freq_list )
                {
                    Output_PwrSPEC                  = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range ) + current_cable_offset;
                    printf("Frequency Measure SpecAn Number: %u   Measure Frequency: %f     Measure Power = %f    Cable CF = %f\n", (j_count),double(current_frequency), double(Output_PwrSPEC), double(current_cable_offset));
                }
                else
                {
                    Output_PwrSPEC                  = GPIBSPECAN.SetMeasSpecAn  ( current_frequency   , meas_range ) + OutputOffset + SpecAn_Offset;
                }

                msr_pwr                         = Output_PwrSPEC;

                MeasData1[i_count-1][j_count-1] = Output_PwrSPEC;
                MeasDataAll[z_count]            = Output_PwrSPEC;
                msr_err_specan                  = -1*(ExpectedDataAll[z_count] - Output_PwrSPEC);
                MeasDataErrorSpecAnAll[z_count] = -1*(ExpectedDataAll[z_count] - Output_PwrSPEC);

                msr_lin_specan                  = msr_pwr_previous - msr_pwr;
                msr_lin_specan_err              = msr_lin_specan + power_res;
                if ( j_count == 1 )
                {
                    msr_lin_specan              = (-1*power_res);
                    msr_lin_specan_err          = 0.0;
                }
                LinSpecAnDataAll[z_count]       = msr_lin_specan[SITE_1];
                LinErSpecAnDataAll[z_count]     = msr_lin_specan_err[SITE_1];
 
                if ( measure_lo ) 
                {

                    Output_PwrSPEC_LO                   = GPIBSPECAN.SetMeasSpecAn  ( current_frequency + LO_Frequency , meas_range ) + OutputOffset + SpecAn_Offset;
                    msr_pwr_lo                          = Output_PwrSPEC_LO;
                    MeasDataLO1[i_count-1][j_count-1]   = Output_PwrSPEC_LO;
                    MeasDataAll_LO[z_count]             = Output_PwrSPEC_LO;

                    msr_pwr_lo_diff                     = Output_PwrSPEC - Output_PwrSPEC_LO;
                    DiffDataLO1[i_count-1][j_count-1]   = Output_PwrSPEC - Output_PwrSPEC_LO;
                    MeasDataDiffAll_LO[z_count]         = Output_PwrSPEC - Output_PwrSPEC_LO;

                }
 
                if ( measure_harmonic ) 
                {
                    Output_PwrSPECx2                = GPIBSPECAN.SetMeasSpecAn  ( current_frequency*2 , meas_range ) + OutputOffset + SpecAn_Offset;
                    Output_PwrSPECx3                = GPIBSPECAN.SetMeasSpecAn  ( current_frequency*3 , meas_range ) + OutputOffset + SpecAn_Offset;
                    MeasData2[i_count-1][j_count-1] = Output_PwrSPECx2;
                    MeasData3[i_count-1][j_count-1] = Output_PwrSPECx3;
                    MeasDataAllx2[z_count]          = Output_PwrSPECx2;
                    MeasDataAllx3[z_count]          = Output_PwrSPECx3;
                    msr_pwr2                        = Output_PwrSPECx2;
                    msr_pwr3                        = Output_PwrSPECx3;                    
                    msr_pwr_diff_spec_2             = Output_PwrSPEC - Output_PwrSPECx2;
                    msr_pwr_diff_spec_3             = Output_PwrSPEC - Output_PwrSPECx3;
                    MeasDataDiff1x2 [i_count-1][j_count-1]= Output_PwrSPEC - Output_PwrSPECx2;
                    MeasDataDiff1x3 [i_count-1][j_count-1]= Output_PwrSPEC - Output_PwrSPECx3;                    
                    MeasDataDiffAllx2 [z_count]     = Output_PwrSPEC - Output_PwrSPECx2;
                    MeasDataDiffAllx3 [z_count]     = Output_PwrSPEC - Output_PwrSPECx3;                    
                }
            }

            if  (measure_nh)
            {

                FloatS    meas_range = 10dBm;
                if ( current_power < -160.0dBm )
                {
                    meas_range = -40dBm;
                    
                }

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM                                  power_meas;
                FloatM                                  calc_power_meas;
                FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                                    number_measure_setups;
                NHMSRCW.NhRFMsrCW_ResBW                 ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
             // NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups );

                DigTimeDomain                           = time_domain_meas;
                DigFreqDomain                           = freq_domain_meas;
                
                Output_PwrNH                            = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                msr_pwr_nh                              = Output_PwrNH;
                msr_err                                 = -1*(ExpectedDataAll[z_count] - Output_PwrNH);
                MeasDataErrorAll[z_count]               = -1*(ExpectedDataAll[z_count] - Output_PwrNH);

                msr_lin                                 = (msr_pwr_nh_previous - msr_pwr_nh);
                msr_lin_err                             = msr_lin + power_res;
                if ( j_count == 1 )
                {
                    msr_lin                             = (-1*power_res);
                    msr_lin_err                         = 0.0;
                }
                LinDataAll[z_count]                     = msr_lin[SITE_1];
                LinErDataAll[z_count]                   = msr_lin_err[SITE_1];

                MeasData6[i_count-1][j_count-1]         = Output_PwrNH;
                MeasDataAll2[z_count]                   = Output_PwrNH;
    
                if ( measure_lo ) 
                {
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency + LO_Frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                    Output_PwrNH_LO                     = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    msr_pwr_nh_lo                       = Output_PwrNH_LO;
                    MeasDataLO2[i_count-1][j_count-1]   = Output_PwrNH_LO;
                    MeasDataAll2_LO[z_count]            = Output_PwrNH_LO;

                    msr_pwr_nh_lo_diff                  = Output_PwrNH - Output_PwrNH_LO;
                    DiffDataLO2[i_count-1][j_count-1]   = Output_PwrNH - Output_PwrNH_LO;
                    MeasDataDiffAll2_LO[z_count]        = Output_PwrNH - Output_PwrNH_LO;

                }

                if ( measure_bb_tones ) 
                {
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                    Output_PwrNH_usb                    = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    MeasData_usb                        = Output_PwrNH_usb;
                    MeasData_usb[i_count-1][j_count-1]  = Output_PwrNH_usb;
                    MeasDataAll_usb[z_count]            = Output_PwrNH_usb;
                    msr_pwr_nh_usb                      = Output_PwrNH_usb;

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - BB_Offset_Frequency , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                    Output_PwrNH_car                    = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    MeasData_car                        = Output_PwrNH_car;
                    MeasData_car[i_count-1][j_count-1]  = Output_PwrNH_car;
                    MeasDataAll_car[z_count]            = Output_PwrNH_car;
                    msr_pwr_nh_car                      = Output_PwrNH_car;

                    MeasData_cs                         = Output_PwrNH_usb - Output_PwrNH_car;
                    MeasData_cs [i_count-1][j_count-1]  = Output_PwrNH_usb - Output_PwrNH_car;
                    MeasDataAll_cs[z_count]             = Output_PwrNH_usb - Output_PwrNH_car;
                    msr_pwr_nh_cs                       = Output_PwrNH_usb - Output_PwrNH_car;

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - (2*BB_Offset_Frequency) , meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                    Output_PwrNH_lsb                    = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    MeasData_lsb                        = Output_PwrNH_lsb;
                    MeasData_lsb[i_count-1][j_count-1]  = Output_PwrNH_lsb;
                    MeasDataAll_lsb[z_count]            = Output_PwrNH_lsb;
                    msr_pwr_nh_lsb                      = Output_PwrNH_lsb;

                    MeasData_sb                         = Output_PwrNH_usb - Output_PwrNH_lsb;
                    MeasData_sb [i_count-1][j_count-1]  = Output_PwrNH_usb - Output_PwrNH_lsb;
                    MeasDataAll_sb[z_count]             = Output_PwrNH_usb - Output_PwrNH_lsb;
                    msr_pwr_nh_sb                       = Output_PwrNH_usb - Output_PwrNH_lsb;

                }

                if ( measure_harmonic ) 
                {
                    if ( (current_frequency*2) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*2, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                        Output_PwrNHx2                      = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                   }
                    else
                    {
                         Output_PwrNHx2                      = Output_PwrNH - 54.321;                   
                    }                  
                    MeasData2x2[i_count-1][j_count-1]       = Output_PwrNHx2;
                    msr_pwr_nh_2                            = Output_PwrNHx2;
                    MeasDataAll2x2[z_count]                 = Output_PwrNHx2;
                    msr_pwr_diff_nh_2                       = Output_PwrNH - Output_PwrNHx2;
                    MeasDataDiff2x2 [i_count-1][j_count-1]  = Output_PwrNH - Output_PwrNHx2;
                    MeasDataDiffAll2x2 [z_count]            = Output_PwrNH - Output_PwrNHx2;
 
                    if ( (current_frequency*3) <= 6.0GHz )
                    {
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*3, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                        Output_PwrNHx3                      = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    }
                    else
                    {
                        Output_PwrNHx3                      = Output_PwrNH - 54.321;
                    }
                    MeasData2x3[i_count-1][j_count-1]       = Output_PwrNHx3;
                    msr_pwr_nh_3                            = Output_PwrNHx3;
                    MeasDataAll2x3[z_count]                 = Output_PwrNHx3;
                    msr_pwr_diff_nh_3                       = Output_PwrNH - Output_PwrNHx3;
                    MeasDataDiff2x3 [i_count-1][j_count-1]  = Output_PwrNH - Output_PwrNHx3;                    
                    MeasDataDiffAll2x3 [z_count]            = Output_PwrNH - Output_PwrNHx3;                    

                }
            }

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }

            if  (measure_spec && measure_nrpz)
            {
                msr_diff                        = msr_pwr - msr_nrpz;
                DiffData1[i_count-1][j_count-1] = msr_diff[SITE_1];                        
                if ( measure_harmonic ) 
                {
                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm] MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3), double(rf_rms_voltage));
                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm]  MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3),double(rf_rms_voltage));
 
                }
                else
                {

                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
                }
            }
            else if  (measure_spec && measure_nh)
            {
                msr_diff                        = msr_pwr - msr_pwr_nh;
                DiffData1[i_count-1][j_count-1] = msr_diff[SITE_1];                        
                if ( measure_harmonic ) 
                {
                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm] MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3), double(rf_rms_voltage));
                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm]  MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3),double(rf_rms_voltage));
 
                }
                else
                {

//                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
//                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
                }
            }
            else if (measure_spec)
            {
                if ( measure_harmonic ) 
                {
                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm] MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3), double(rf_rms_voltage));
                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   MaxLvl x2 SpecAn: %7.3f[dBm]  MaxLvl x3 SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(Output_PwrSPECx2), double(Output_PwrSPECx3),double(rf_rms_voltage));
 
                }
                else
                {

//                    printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
//                    fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(rf_rms_voltage));
                }
            
            }
            else if (measure_nrpz)
            {
                printf("Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl PwrMeter: = %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrMTR), double(rf_rms_voltage));
                fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %8.2f[MHz]  MaxLvl PwrMeter: = %7.3f[dBm]   RmsDet: = %7.3f[V]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrMTR), double(rf_rms_voltage));            
            }

            if ( rf_driver_mode == UseSigGen )
            {
                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );

                current_power = -100.0dBm;
                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );

                current_frequency = 1MHz;
                std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
                    
            }
 
            if  (measure_spec && measure_nrpz)
            {
                DLOG.Value(msr_pwr,  ll, hl,                "dBm", comment,      test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_nrpz, ll, hl,                "dBm", comment_nrpz, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
                DLOG.Value(msr_diff, -5.0, 5.0,             "dB",  comment_dif,  test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);
                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr-msr_pwr2, 30., 120., "dBm", comment2, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+5);
                    DLOG.Value(msr_pwr-msr_pwr3, 30., 120., "dBm", comment3, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                }
            }
            else if  (measure_spec && measure_nh)
            {
                printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin[SITE_1]),        double(msr_lin_err[SITE_1]));

                DLOG.Value(msr_pwr,             ll, hl,              "dBm", comment,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_pwr_nh,          ll, hl,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
                DLOG.Value(msr_diff,            -5.0, 5.0,           "dB",  comment_dif,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);
                DLOG.Value(msr_err_specan,      -0.75, 0.75,         "dB",  comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+4);
                DLOG.Value(msr_err,             -0.75, 0.75,         "dB",  comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+5);
                DLOG.Value(msr_lin_specan,      lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                DLOG.Value(msr_lin,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+7);
                DLOG.Value(msr_lin_specan_err,  -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+8);
                DLOG.Value(msr_lin_err,         -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+9);
                if ( measure_lo ) 
                {
                    DLOG.Value(msr_pwr_lo,          ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+10);
                    DLOG.Value(msr_pwr_nh_lo,       ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+11);
                    DLOG.Value(msr_pwr_lo_diff,     ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+12);
                    DLOG.Value(msr_pwr_nh_lo_diff,  ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+13);
                }
                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr2,            ll, hl,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+14);
                    DLOG.Value(msr_pwr3,            ll, hl,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+15);
                    DLOG.Value(msr_pwr_nh_2,        ll, hl,          "dBm", comment2_nh,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+16);
                    DLOG.Value(msr_pwr_nh_3,        ll, hl,          "dBm", comment3_nh,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+17);
                    DLOG.Value(msr_pwr_diff_spec_2, 30., 90.,        "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+18);
                    DLOG.Value(msr_pwr_diff_spec_3, 30., 90.,        "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+19);
                    DLOG.Value(msr_pwr_diff_nh_2,   30., 90.,        "dBm", comment2_nh,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+20);
                    DLOG.Value(msr_pwr_diff_nh_3,   30., 90.,        "dBm", comment3_nh,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+21);
                }
            }
            else if (measure_nh)
            {

                FloatM          ll_mod = ExpectedDataAll[z_count] - 2.0dB;
                FloatM          hl_mod = ExpectedDataAll[z_count] + 2.0dB;
    
                printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
//                DLOG.Value(msr_pwr_nh,          ll, hl,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
                DLOG.Value(msr_pwr_nh,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);

//                DLOG.Value(msr_diff,            -5.0, 5.0,           "dB",  comment_dif,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);
//                DLOG.Value(msr_err,             -0.75, 0.75,         "dB",  comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+4);
                DLOG.Value(msr_lin,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                DLOG.Value(msr_lin_err,         -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+8);
                if ( measure_lo ) 
                {
                    DLOG.Value(msr_pwr_lo,          ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+11);
                    DLOG.Value(msr_pwr_nh_lo_diff,  ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+13);
                }
                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr_nh_2,        ll, hl,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+16);
                    DLOG.Value(msr_pwr_nh_3,        ll, hl,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+17);
                    DLOG.Value(msr_pwr_diff_nh_2,   20., 90.,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+20);
                    DLOG.Value(msr_pwr_diff_nh_3,   20., 90.,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+21);
                }
            }            
            else if (measure_spec)
            {
                printf("Error SpecAn Check Frequency Number: %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin[SITE_1]),        double(msr_lin_err[SITE_1]));
                DLOG.Value(msr_pwr,             ll, hl,              "dBm", comment,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
                DLOG.Value(msr_err_specan,      -0.75, 0.75,         "dB",  comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+5);
                DLOG.Value(msr_lin_specan,      lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+7);
                DLOG.Value(msr_lin_specan_err,  -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+9);
                if ( measure_lo ) 
                {
                    DLOG.Value(msr_pwr_lo,          ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+10);
                    DLOG.Value(msr_pwr_lo_diff,     ll, hl,          "dBm", comment_lo,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+12);
                }
                if ( measure_harmonic ) 
                {
                    DLOG.Value(msr_pwr2,            ll, hl,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+14);
                    DLOG.Value(msr_pwr3,            ll, hl,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+15);
                    DLOG.Value(msr_pwr_diff_spec_2, 30., 90.,          "dBm", comment2,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+18);
                    DLOG.Value(msr_pwr_diff_spec_3, 30., 90.,          "dBm", comment3,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+19);
                }
            }
            else if (measure_nrpz)
            {
                DLOG.Value(msr_nrpz, ll, hl,                "dBm", comment_nrpz, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
            }
//            if ( rf_driver_mode != UseURfDriver )
            if ( true )
            {
                DLOG.Value(msr_vpwr, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+22);
            }

            if ( measure_bb_tones )
            {
                DLOG.Value(msr_pwr_nh_usb,        ll, hl, "dBm", comment_usb,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+23);
                DLOG.Value(msr_pwr_nh_car,        ll, hl, "dBm", comment_car,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+24);
                DLOG.Value(msr_pwr_nh_lsb,        ll, hl, "dBm", comment_lsb,          test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+25);
                DLOG.Value(msr_pwr_nh_cs,         30, 80, "dBm", comment_cs,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+26);
                DLOG.Value(msr_pwr_nh_sb,         30, 80, "dBm", comment_sb,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+27);
            }
            
            msr_pwr_nh_previous = msr_pwr_nh;
            msr_pwr_previous    = msr_pwr;
            z_count++;

        }
    }
    StringS comment_freq    = "URF_Driver_SrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_SrcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0GHz, 6.0GHz, "MHz", comment_freq,  test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+28);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+29);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = "dB";
    my_config.xaxisconfig.Multiplier 	= 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "NhSrcMsrLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;

  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
//    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData",       MeasDataAll2,           my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );
//    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH",        MeasDataErrorAll,       my_config );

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

    my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
    PLOT.Basic( "NhDigTimeWavform1",       "DigMeasTimeWaveform",    "DigTimeBBWaveform",  DigTimeDomain,        my_config );

    my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
    PLOT.Basic( "NhDigFreqWavform1",       "DigMeasFreqWaveform",    "DigFreqBBWaveform",  DigFreqDomain,        my_config );


    fclose(datafile);
 // RF.Initialize();
}

void SweepNhMsrInput  ( PinM MSR, NhRfMode_ext rf_driver_mode ,  NhFunctionSel_ext func_sel , NhModulationType_ext sel_nh_mod , PinM NhPortUsed, FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test , BoolS test_loopback, BoolS use_freq_list )
{

    if (false)
    {
        RF.DriverCommand ("DATAVIEWER_ON");
    }
    else
    {
        RF.DriverCommand ("DATAVIEWER_OFF");
    }
    
    FloatS          current_frequency;
    FloatS          current_power;
    FloatS          current_power_offset;
    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;
    FloatS1D        cal_freq_list;
    FloatS1D        cal_factor1;
    FloatS1D        cal_factor2;

    UnsignedS       num_points   = numpoints  +1;
    UnsignedS       num_points_p = numpointsp +1;

    if ( use_freq_list )
    {
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/FreqCal.NightHawkCTListRev1.CableCF_SN",        cal_freq_list, Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/SrcCal.NightHawkCTListRev1.0dBm.CableCF_SN",    cal_factor1,   Ascii);
        MD_MATH.GetFloatArray   ( "/u/wtelesfo/Test_Development/NightHawkCal/CalibrationFactors/SrcCal.NightHawkCTListRev1.n40dBm.CableCF_SN",  cal_factor2,   Ascii);
        num_points   = cal_freq_list .GetSize();
        if (SingleFrequency) { num_points   = 1; }
        num_points_p = num_points_p ;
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
    FloatS          test_power_off      = -100dBm;
    FloatS          test_frequency_off  = 1.0MHz;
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

    IntS            nhport_number;
    NhPort          nhport_used;
    DigChannel      nhdig_used;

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

    if (measure_both)
    {
      GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
      GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
    }

    RF.Initialize();

    if (measure_nrpz) 
    {
        NhPowerMeter meter;
    }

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
    FloatM  lin_limh =  1.0+(-1*power_res);
    FloatM  lin_liml = -1.0+(-1*power_res);
    
    printf("Frequency Points:   %d\n", int(num_points));
    printf("Power Level Points: %d\n", int(num_points_p));

    for ( i_count = 1 ; i_count <=  num_points ; i_count++ )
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
            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));

            ExpectedDataAll[z_count] = current_power + outset_compare + 0.;
       
            switch(func_sel)
            {
                case(NH_MSR_CW):
                {
                    SynthPllPower power_lvl_val;

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }

                            RF.Initialize();

                            comment         = "URF_Driver_SrcCw_MeasSpec_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nh      = "URF_Driver_SrcCw_MeasNh_"         +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_nrpz    = "URF_Driver_SrcCw_MeasNrpz_"       +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_dif     = "URF_Driver_SrcCw_MeasDif_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_err     = "URF_Driver_SrcCw_MeasPowerEr_"    +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin     = "URF_Driver_SrcCw_MeasLin_"        +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_lin_err = "URF_Driver_SrcCw_MeasLinErr_"     +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment_v       = "URF_Driver_SrcCw_MeasV_"          +CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment2        = "URF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            comment3        = "URF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_at_"+CONV.FloatToString(current_power)+ "dBm";
                            static StringS  source_cw_setup =comment; 

                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                            std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power+current_power_offset)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str()   , junk_string.size(), 0 );
                            std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str()  , junk_string2.size(), 0);

                            FloatS                      meas_range = current_power + 3.0dBm;       // current_power + 5.0dBm;
                         // FloatS                      meas_range = 5.0dBm;       // current_power + 5.0dBm;
                            FloatM                      power_meas;
                            FloatM                      calc_power_meas;
                            FloatM1D                    time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                            FloatM1D                    freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                            IntS                        number_measure_setups;
                            NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, source_cw_setup);
                         // NHMISCRF.NhRfCheckSetups    ( MSR       ,  NH_MEASURE, number_measure_setups );

                            power_meas                  = power_meas      + MeasPort_Offset;
                            calc_power_meas             = calc_power_meas + MeasPort_Offset;
    
                            DigTimeDomain               = time_domain_meas;
                            DigFreqDomain               = freq_domain_meas;

                            if (false)
                            {
                                RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);
                            }
    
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
                         // DLOG.Value                  (MSR, power_meas,       ll, hl,  "dBm", comment,    test_bin, test_failed, (100*j)+1);
                         // DLOG.Value                  (MSR, calc_power_meas,  ll, hl,  "dBm", comment,    test_bin, test_failed, (100*j)+2);

                            FloatM          ll_mod = ExpectedDataAll[z_count] - 2.0dB;
                            FloatM          hl_mod = ExpectedDataAll[z_count] + 2.0dB;

                         // DLOG.Value(msr_pwr,             ll, hl,              "dBm", comment,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
                         // DLOG.Value(msr_pwr_nh,          ll_mod, hl_mod,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
                         // DLOG.Value(msr_diff,            -5.0, 5.0,           "dB",  comment_dif,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+3);
                            DLOG.Value(msr_err,             -2.00, 2.00,         "dB",  comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+4);
                         // DLOG.Value(msr_lin,             lin_liml, lin_limh,  "dB",  comment_lin,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+6);
                         // DLOG.Value(msr_lin_err,         -0.75, 0.75,         "dB",  comment_lin_err,   test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+8);
                            
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
                            junk_string                 = std::string (CONV.FloatToString(test_power_off));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
                            junk_string2                = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
  
                            my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
                            PLOT.Basic( "NhDigTimeWavform1",       "DigMeasTimeWaveform",    "DigTimeBBWaveform",  DigTimeDomain,        my_config );

                            my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
                            PLOT.Basic( "NhDigFreqWavform1",       "DigMeasFreqWaveform",    "DigFreqBBWaveform",  DigFreqDomain,        my_config );

                            DEBUG.Breakpoint("MeasVerify", "Test_1");
 
                            break;
                        }
                        case(UseNhRfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src NHApps\n");
                            }

//                            RFNH.DIG.Initialize();
    
                            double      IF_FREQ     = 20MHz;  //20.48MHz;
                            double      gen_power   = 0.0;
                            double      FS          = 81.92MHz;
                            unsigned    N           = 8192;
                            unsigned    AVGS        = 1;
                            UnsignedS   bin         = MD_MATH.BinNumberReal(IF_FREQ, FS, N);
 
                            FloatS1D    cap(N);
                            FloatS1D    fd(N/2+1);
                            FloatS1D    fdb(N/2+1);
    
                            double      sig_power_msr;
                            double      calf;
    
                            FloatS1D    spectrum    (N);
                            FloatS1D    envelope    (N);
                            double      digpowersrc, rxcalfactor_gt, rxcalfactor_tt;

                            if          ( NhPortUsed == "RFNH1" )
                            {
                                nhport_number   = 1;
                                nhport_used     = NH_P1;
                                nhdig_used      = DIG_CHAN_1;
                            }
                            else if     ( NhPortUsed == "RFNH2" )
                            {
                                nhport_number   = 2;
                                nhport_used     = NH_P2;
                                nhdig_used      = DIG_CHAN_2;
                            }
                                else if     ( NhPortUsed == "RFNH3" )
                            {
                                nhport_number   = 3;
                                nhport_used     = NH_P3;
                                nhdig_used      = DIG_CHAN_3;
                            }
                            else  if    ( NhPortUsed == "RFNH4" )
                            {
                                nhport_number   = 4;
                                nhport_used     = NH_P4;
                                nhdig_used      = DIG_CHAN_4;
                            }

                            if (test_loopback)
                            {
                                comment                     = "AppsRF_Driver_MsrCw_LoopBack_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_Port"+CONV.IntToString(nhport_number);

//                                if (!RFNH.AWG.IsCalibrated())
//                                {
//                                    RFNH.AWG.Calibrate();
//                                }
//                                RFNH.SetSource             ( nhport_used, current_frequency, 20.0dBm, 0.0dBm , 0.0dBm, NH_GAIN_GAIN ) ;
                              // RFNH.NhSrcRf_MS            ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            }
                            else
                            {
                                comment                     = "AppsRF_Driver_MsrCw_SigGen_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_Port"+CONV.IntToString(nhport_number);
                                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                                std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(),   0);
                                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
                            }

//                            RFNH.SetupReceiver      ( nhport_used, current_frequency, IF_FREQ, NH_THRU_THRU, 0.0, 20.0 );
                            if (test_loopback)
                            {
//                                RFNH.FEM.SetFeMode  ( nhport_used, MSR_FE_LPBK);
                            }
                            else
                            {
//                                RFNH.FEM.SetFeMode  ( nhport_used, MSR_FE_MEASURE);
                            }

                            TIME.Wait(rf_wait_test);

                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }
           
                            //Take reference measurement
//                            RFNH.DIG.CaptureCW      (nhdig_used, FS, N, 8, cap );

                            fd                      = MATH.PowerFFT(cap)+1e-18;
                            fdb                     = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug
                            sig_power_msr           = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
                            printf("MSR Port Sweep Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(sig_power_msr));

                            MeasDataTimeDomain          = cap;
                            msr_pwr                     = sig_power_msr;

                            FreqData [i_count-1]       = current_frequency; 
                            j = i_count;

                            if (test_loopback)
                            {

                                MeasData1[i_count-1]        = sig_power_msr;
                                DLOG.Value                  (NhPortUsed, msr_pwr, -20.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100000*nhport_number)+(100*j)+i_count);
//                                if (!RFNH.AWG.IsCalibrated())
//                                {
//                                    RFNH.AWG.Calibrate();
//                                }

//                                 RFNH.SetSource             ( nhport_used, RFNH_AMP_MIN_FREQ, RFNH_DSA_MAX_ATTEN, RFNH_DSA_MAX_ATTEN , RFNH_DSA_MAX_ATTEN, NH_THRU_GAIN ) ;
                              // RFNH.NhSrcRf_MS            ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            }
                            else
                            {
                                MeasData2[i_count-1]        = sig_power_msr;
                                DLOG.Value                  (NhPortUsed, msr_pwr, -20.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100000*nhport_number)+(1000*j)+i_count);
    
                                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
                                std::string junk_string3    = std::string (CONV.FloatToString(FloatS(test_power_off)));
                                std::string junk_string4    = std::string (CONV.FloatToString(FloatS(test_frequency_off)/1Hz));
                                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string3.c_str() , junk_string3.size(), 0);
                                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string4.c_str() , junk_string4.size(), 0);
                            }
                            break;
                        }

                        case(UseNhDiagDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }
                            break;
                        }

                        case(DebugDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Debug Driver\n");
                            }


                            break;
                        }
                        default:
                        {
                            break;
                        }

                    }

                    FloatS driver_time = TIME.StopTimer();
                    if (print_time_driver)
                    {
                        printf("Driver Time: = %f\n", (double)driver_time);
                    }

                    TIME.Wait   ( rf_wait_test );

                 // FloatS Output_Pwr       = GPIBSPECAN.SetMeasSpecAn( current_frequency , 10.0 );
                 // printf("MSR LO Measure SpecAn Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(Output_Pwr));
            
                    break;
                }

                case(NH_MSR_MOD):
                {
                    SynthPllPower power_lvl_val;
                    printf("MeasureNightHawk Test Start:\n");

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }

                            comment                     = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";

                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                            std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
                            std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str() , junk_string2.size(), 0);
    
                            FloatS                      meas_range = 0.0dBm;
                            FloatM                      power_meas;
                            FloatM                      calc_power_meas;
                            FloatM1D                    time_domain_meas(4096);
                            FloatM1D                    freq_domain_meas(4096/2+1);
                            NHMSRCW.NhRFMsrCW_ResBW     ( MSR, current_frequency, meas_range, 1kHz, 1, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, "source_cw_setup");
                            MeasDataTimeDomain          = time_domain_meas;
                        
                            msr_pwr                     = power_meas;
                         // MeasData1[i_count-1]        = power_meas[0];
                            
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }

                            j = i_count;
                            DLOG.Value                  (MSR, msr_pwr, 0.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100*j)+1);

                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
                            junk_string                 = std::string (CONV.FloatToString(FloatS(test_power_off)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
                            junk_string2                = std::string (CONV.FloatToString(test_frequency_off/1Hz));
                            gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
    
                            break;
                        }
                        case(UseNhRfDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Src NHApps\n");
                            }

                            double      IF_FREQ     = 16.0MHz;  //20MHz;  //20.48MHz;
                            double      gen_power   = 0.0;
                            double      FS          = 64.0MHz;   //81.92MHz;
                            unsigned    N           = 32768;
                            unsigned    AVGS        = 1;
                            UnsignedS   bin         = MD_MATH.BinNumberReal(IF_FREQ, FS, N);
    
                            FloatS1D    cap(N);
                            FloatS1D    fd(N/2+1);
                            FloatS1D    fdb(N/2+1);

                            double      sig_power_msr;
                            double      calf;
        
                            FloatS1D    spectrum    (N);
                            FloatS1D    envelope    (N);
                            double      digpowersrc, rxcalfactor_gt, rxcalfactor_tt;
    
                            if          ( NhPortUsed == "RFNH1" )
                            {
                                nhport_number   = 1;
                                nhport_used     = NH_P1;
                                nhdig_used      = DIG_CHAN_1;
                            }
                            else if     ( NhPortUsed == "RFNH2" )
                            {
                                nhport_number   = 2;
                                nhport_used     = NH_P2;
                                nhdig_used      = DIG_CHAN_2;
                            }
                            else if     ( NhPortUsed == "RFNH3" )
                            {
                                nhport_number   = 3;
                                nhport_used     = NH_P3;
                                nhdig_used      = DIG_CHAN_3;
                            }
                            else  if    ( NhPortUsed == "RFNH4" )
                            {
                                nhport_number   = 4;
                                nhport_used     = NH_P4;
                                nhdig_used      = DIG_CHAN_4;
                            }

                            if (test_loopback)
                            {
                            // Place code for modulated signals
    
                                comment                     = "AppsRF_Driver_MsrCw_LoopBack_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_Port"+CONV.IntToString(nhport_number);

//                                if (!RFNH.AWG.IsCalibrated())
//                                {
//                                    RFNH.AWG.Calibrate();
//                                }
//                                 RFNH.SetSource             ( nhport_used, current_frequency, 20.0dBm, 0.0dBm , 0.0dBm, NH_GAIN_GAIN ) ;
//                              // RFNH.NhSrcRf_MS            ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
    
                            // Waveform Source

                                UnsignedS N_AWG =  8192;
                                FloatS    FS_AWG = 16MHz; //245.76MHz/2;
                                FloatS    FF = FS_AWG/N_AWG;
            
                                FloatS1D iwave(N_AWG), qwave(N_AWG);
 
                                MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_i.bin", iwave);
                                MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_q.bin", qwave);
                
                                MD_MATH.NormalizeToRss(iwave, qwave);

                                //2.5GHz use these values with filter HI
                                MD_MATH.QuadraturePhaseCorrection(iwave, qwave,0.493+2.9);   //1.5 degrees according to vsa
                                qwave*=MATH.Pow(FloatS(10.0), FloatS((0.122-0.028)/20.0));
                                //VSA.SkewIQ(iwave, qwave, 80MHz, 12ps);
                                MD_MATH.NormalizeToRss(iwave, qwave);

//                                NHAWG.SetAwgMode    (DAC_NORMAL);
//                                NHAWG.PlayWaveform  (iwave, qwave , FS_AWG, 0);
//                                NHAWG.SetClockDelay (15, 0);
                            // Waveform Source
    
                            }
                            else
                            {
                                comment                     = "AppsRF_Driver_MsrCw_SigGen_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz_Port"+CONV.IntToString(nhport_number);
                                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                                std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
                                std::string junk_string2    = std::string (CONV.FloatToString(current_frequency/1Hz));
                                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(),   0);
                                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
                            }

//                            RFNH.SetupReceiver      ( nhport_used, current_frequency, -IF_FREQ, NH_GAIN_THRU, 0.0, 15.0 );
                            if (test_loopback)
                            {
//                                RFNH.FEM.SetFeMode  ( nhport_used, MSR_FE_LPBK);
                             // RFNH.FEM.SetFeMode  ( nhport_used, MSR_FE_SOURCE);
                                printf("Src NHApps Modulation Test\n");
                            }
                            else
                            {
//                                RFNH.FEM.SetFeMode  ( nhport_used, MSR_FE_MEASURE);
                            }

                            TIME.Wait(rf_wait_test);
    
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }
           
                            //Take reference measurement
                         // RFNH.DIG.CaptureCW      (nhdig_used, FS, N, 1, cap );
    

    double timeout = (double)(N/FS)*1;
    timeout *=4;    //some overhead
//    RFNH.DIG.StartCapture    ( N,  1,  timeout);
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }

//            RFNH.DIG.ReadWaveform    ( nhdig_used,   N, cap);
 
 
                            if(manual_check)
                            {
                                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                            }

                            FloatM1D zigbee_results(4);
                            FloatM1D zigbee_constel(N/2);
                            ZigbeeEvmData results;
        
//                            VSA.ZIGBEE.Evm        (cap, IF_FREQ, FS, ZIGBEE_FREQ_CORR_OFF, zigbee_results, zigbee_constel);
//                            VSA.ZIGBEE.Evm        (cap, 0.0,     FS, ZIGBEE_FREQ_CORR_OFF, zigbee_results,        true);
                            VSA.ZIGBEE.Evm        (cap, IF_FREQ, FS, ZIGBEE_FREQ_CORR_OFF, results,              false);
    
                           PLOT.Constellation      ("MyPlot5","MyGrid5","MyTrace5",     zigbee_constel, false);
                        
                            fd                      = MATH.PowerFFT(cap)+1e-18;
                            fdb                     = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug
                            
                            PLOT.Spectrum          ("MyPlot7","MyGrid7","MyTrace7",     fdb);
                  
                            sig_power_msr           = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
                            printf("MSR Port Sweep Freq: %f     MaxLevel: %f   Result(dBm):  = %f\n", double(current_frequency), double(5.0), double(sig_power_msr));

                            MeasDataTimeDomain          = cap;
                            msr_pwr                     = sig_power_msr;
    
                            FreqData [i_count-1]       = current_frequency; 
                            j = i_count;

                            if (test_loopback)
                            {
                                MeasData1[i_count-1]        = sig_power_msr;
                                MeasData3[i_count-1]        = FloatS(zigbee_results[SITE_1][0]);
                               
                                DLOG.Value                  (NhPortUsed, msr_pwr,              -20.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100000*nhport_number)+(100*j)+i_count);
                                DLOG.Value                  (NhPortUsed, FloatM(zigbee_results[0]), -20.0, 5.0,  "%",   comment,    test_bin, test_failed, (100000*nhport_number)+(101*j)+i_count);
//                                if (!RFNH.AWG.IsCalibrated())
//                                {
//                                    RFNH.AWG.Calibrate();
//                                }
//                                RFNH.SetSource             ( nhport_used, RFNH_AMP_MIN_FREQ, RFNH_DSA_MAX_ATTEN, RFNH_DSA_MAX_ATTEN , RFNH_DSA_MAX_ATTEN, NH_THRU_GAIN ) ;
                            // RFNH.NhSrcRf_MS            ( current_frequency , test_power , NH_SRC_HI_LIN , rf_wait_test , rf_rms_voltage);
                            }
                            else
                            {
                                MeasData2[i_count-1]        = sig_power_msr;
                                DLOG.Value                  (NhPortUsed, msr_pwr, -20.0, 5.0,  "dBm", comment,    test_bin, test_failed, (100000*nhport_number)+(1000*j)+i_count);

                                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
                                std::string junk_string3    = std::string (CONV.FloatToString(FloatS(-100.0dBm)));
                                std::string junk_string4    = std::string (CONV.FloatToString(FloatS(test_frequency_off)/1Hz));
                                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string3.c_str() , junk_string3.size(), 0);
                                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string4.c_str() , junk_string4.size(), 0);
                            }
                            break;
                        }

                        case(UseNhDiagDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Msr Diagnostic Driver\n");
                            }
    
                         // RFDIAG.SetNighthawkSynthMsr (RF_BRICK_1, -4.0dBm , current_frequency);
    
                            break;
                        }

                        case(DebugDriver):
                        {
                            if (show_test_details)
                            {
                                printf("Debug Driver\n");
                            }


                            break;
                        }
                        default:
                        {
                            break;
                        }

                    }

                    FloatS driver_time = TIME.StopTimer();
                    if (print_time_driver)
                    {
                        printf("Driver Time: = %f\n", (double)driver_time);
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
                   
                FloatS driver_time = TIME.StopTimer();
                if (print_time_driver)
                {
                    printf("Driver Time: = %f\n", (double)driver_time);
                }

 
            }

            TIME.Wait   ( rf_wait_test );
            msr_pwr_nh_previous = msr_pwr_nh;
            msr_pwr_previous    = msr_pwr;
            z_count++;
       }
    }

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
    
//    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "SpecAnData",   MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData",       MeasDataAll,            my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
//    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinSpecAn",    MeasDataErrorSpecAnAll, my_config );
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH",        MeasDataErrorAll,       my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
//    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "SpecAnData",   LinSpecAnDataAll,       my_config );
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
//    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinSpecAn",    LinErSpecAnDataAll,     my_config );
    PLOT.Basic( "NhSrcLinError1",   "LinearityErrorFrequency",  "LinNH",        LinErDataAll,           my_config );

    DEBUG.Breakpoint("MeasVerify", "Test_2");

    fclose(datafile);
 // RF.Initialize();
}

void SweepNh1074Output  ( NhRfMode_ext rf_driver_mode ,  NhSrcFunctionSel_ext func_sel , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test )
{

    FloatS          current_frequency;
    FloatS          current_1074_frequency;
    FloatS          LO_Frequency;
    FloatS          current_power;

    FloatS          Frequency_1074 = 10.0MHz;

    double          frequency_res;
    double          power_res;
    double          power_lvl;
    double          rf_rms_voltage;

    UnsignedS       num_points   = numpoints +1;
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
    
    FloatS          Output_PwrMTR;
    FloatS          Output_PwrSPEC;
    FloatS          Output_PwrSPEC_LO;
    FloatS          Output_PwrSPECx2;
    FloatS          Output_PwrSPECx3;
    FloatS          Output_PwrNH;
    FloatS          Output_PwrNH_usb;
    FloatS          Output_PwrNH_lsb;
    FloatS          Output_PwrNH_car;
    FloatS          Output_PwrNH_LO;
    FloatS          Output_PwrNHx2;
    FloatS          Output_PwrNHx3;

    FloatS1D        FreqData                (num_points);                 // Frequency Data
    FloatS1D        FreqData_1074           (num_points);                 // Frequency Data
    
    FloatS2D        MeasData1               (num_points, num_points_p);  // Fundmental Meas 1
    FloatS2D        MeasData2               (num_points, num_points_p);  // 2nd Harmonic Meas
    FloatS2D        MeasData3               (num_points, num_points_p);  // 3rd Harmonic Meas
    FloatS2D        MeasData4               (num_points, num_points_p);  // Src Det Output Voltage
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

    FloatS1D        AwgBbWaveform           (AWG_CW_WAVEFORM_SIZE);  // Fundmental Meas 1
    FloatM1D        DigTimeDomain           (AWG_CW_WAVEFORM_SIZE);
    FloatM1D        DigFreqDomain           (AWG_CW_WAVEFORM_SIZE/2+1);

    FloatS1D        MeasDataAll             (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_usb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_lsb         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_car         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_cs          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_sb          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAllx2           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAllx3           (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAllx2       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAllx3       (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll_LO          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll_LO      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x2          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2x3          (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x2      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2x3      (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll2_LO         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataDiffAll2_LO     (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataAll3            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        ExpectedDataAll         (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        MeasDataErrorSpecAnAll  (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinDataAll              (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinSpecAnDataAll        (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErDataAll            (num_points*num_points_p);  // Fundmental Meas 1
    FloatS1D        LinErSpecAnDataAll      (num_points*num_points_p);  // Fundmental Meas 1

    FloatS          rbw;
    FloatS          test_power_off = -100dBm;
    IntS            num_utp_avgs;
                        //snap_timer (" ignore");

    FloatM          ll              = power_lvl-100dB;
    FloatM          hl              = power_lvl+10dB;
    FloatM          msr_pwr;        
    FloatM          msr_pwr_lo;        
    FloatM          msr_pwr_lo_diff;        
    FloatM          msr_pwr_previous;        
    FloatM          msr_pwr_nh;        
    FloatM          msr_pwr_nh_usb;        
    FloatM          msr_pwr_nh_lsb;        
    FloatM          msr_pwr_nh_car;        
    FloatM          msr_pwr_nh_cs;        
    FloatM          msr_pwr_nh_sb;        
    FloatM          msr_pwr_nh_lo;        
    FloatM          msr_pwr_nh_lo_diff;        
    FloatM          msr_pwr_nh_previous;
    FloatM          msr_pwr2;        
    FloatM          msr_pwr3;        
    FloatM          msr_pwr_nh_2;        
    FloatM          msr_pwr_nh_3;        
    FloatM          msr_pwr_diff_spec_2;        
    FloatM          msr_pwr_diff_spec_3;        
    FloatM          msr_pwr_diff_nh_2;        
    FloatM          msr_pwr_diff_nh_3;        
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

    PinM            SRC             = "RFNH1";
    UnsignedS       SRC_port        = 1;
    
    PinM            MSR             = "RFNH2";
    UnsignedS       MSR_port        = 2;

    GpibSpecAn SpecAnalyzer;

  //GPIBSPECAN.ClearSpecAn     ();
    if (measure_spec)
    {
      GPIB.Initialize (GPIB_Addr_Gen   , GPIB_EOS_DEFAULT,0x0A );
      GPIB.Initialize (GPIB_Addr_SpecAn, GPIB_EOS_DEFAULT,0x0A );
      GPIB.Talk       (GPIB_Addr_SpecAn, "*RST" );
      TIME.Wait       (1.0s);
    }

    NhPowerMeter meter;
   
    int counter;
    unsigned portnum = 1;
    printf("\n");
            
    FILE *datafile = NULL;
 // std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceSG.meas_Run_SpecAnRef_Cable_";
 // std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceSG.meas_debug_";
 // std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceGG.MeasNrpz.ds1p10ds2p0ds3p10_";
    std::string filename = "/u/wtelesfo/Test_Development/NightHawkCal/DATA/1074_Debug/1074Debug.SrcSigGenMeasSpecAn._";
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

    if ( true )
    {

        current_power = start_power;
        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
        TIME.Wait   ( 100.0ms );

        std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power)));
        gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );

        std::string junk_string2    = std::string (CONV.FloatToString(Frequency_1074));
        gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);

        gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                    
    }

    for ( i_count = 1 ; i_count <=  num_points ; i_count++ )
    {
        current_frequency       = start_freq + ((i_count-1)*(frequency_res));
        current_1074_frequency  = ( current_frequency ) * (107.3741824);
        
        printf("Frequency Number: %u     Test Reference Freq =      %f\n", (i_count), double(current_frequency));

        msr_pwr_previous    = 0;
        msr_pwr_nh_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));
            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));

       
            switch(func_sel)
            {
                case(NH_SRC_CW):
                {
                    SynthPllPower power_lvl_val;

                    ExpectedDataAll[z_count] = current_power + 0.;

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            break;
                        }
                        case(UseURfDriver2):
                        {

                            break;
                        }
                        case(UseNhRfDriver):
                        {
    
                            break;
                        }
                        case(UseNhDiagDriver):
                        {

                            break;
                        }
                        case(UseSigGen):
                        {
                           if (show_test_details)
                            {
                                printf("Src Signal Generator \n");
                            }
                            comment                 = "DiagRF_Driver_SrcCw_MeasSpec_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_nrpz            = "DiagRF_Driver_SrcCw_MeasNrpz_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_dif             = "DiagRF_Driver_SrcCw_MeasDiff_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment_v               = "DiagRF_Driver_SrcCw_MeasV_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment2                = "DiagRF_Driver_SrcCw_MeasSpec_2ndHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";
                            comment3                = "DiagRF_Driver_SrcCw_MeasSpec_3rdHar_"+CONV.FloatToString(current_frequency/1MHz)+ "MHz";

//                            FloatS  Start_Freq_1074 = 10.0MHz;
//                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
//                            std::string junk_string     = string (CONV.FloatToString(FloatS(current_power+SigGen_Offset)));
//                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str()   , junk_string.size(), 0 );
//                            std::string junk_string2    = string (CONV.FloatToString(Start_Freq_1074/1Hz));
//                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str()  , junk_string2.size(), 0);
//
//                            TIME.Wait   ( 100.0ms );
                                                       
                            gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 1 );
                            std::string junk_string     = std::string (CONV.FloatToString(FloatS(current_power+SigGen_Offset)));
                            gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str()   , junk_string.size(), 0 );
                            std::string junk_string2    = std::string (CONV.FloatToString(current_frequency));
                            gpibGen_send_freq_string    (GPIB_Addr_Gen  , 0 , junk_string2.c_str()  , junk_string2.size(), 0);

                            break;
                        }
                        case(DebugDriver):
                        {
    
                            break;
                        }
                        default:
                        {
                            break;
                        }
 
                    }


                }
            
                break;

                case(NH_SRC_MOD_CW):
                {
                    SynthPllPower power_lvl_val;

                    TIME.StartTimer();
                    switch(rf_driver_mode)  // { UseURfDriver , UseNhRfDriver , UseNhDiagDriver }
                    {
                        case(UseURfDriver):
                        {
                            break;
                        }
                        case(UseNhRfDriver):
                        {
    
                            break;
                        }
                        case(UseNhDiagDriver):
                        {
                            break;
                        }
                        case(UseSigGen):
                        {

                            break;
                        }
                        case(DebugDriver):
                        {

                            break;
                        }
                        default:
                        {
                            break;
                        }
     
                    }

                }
            
                break;
           
            default:
                break;
            }            
                
            FloatS driver_time = TIME.StopTimer();
            if (print_time_driver)
            {
                printf("Driver Time: = %f\n", (double)driver_time);
            }
            TIME.Wait   ( rf_wait_test );

            FreqData [i_count-1]       = current_frequency; 

//            if ( rf_driver_mode != UseURfDriver )
            if ( true )
            {
                msr_vpwr                           = rf_rms_voltage;
                MeasData4[i_count-1][j_count-1]    = rf_rms_voltage;
                MeasDataAll3[z_count]              = rf_rms_voltage;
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
            }

            if  (measure_spec)
            {

                FloatS    meas_range = 10dBm;
                if ( current_power < -60.0dBm )
                {
                    meas_range = -60dBm;
                }

                Output_PwrSPEC                  = GPIBSPECAN.SetMeasSpecAn2  ( current_1074_frequency   , meas_range ) + OutputOffset + SpecAn_Offset; 
                msr_pwr                         = Output_PwrSPEC;
                printf("Frequency Number: %u     Test 1074 Reference Freq = %f\n", (i_count), double(current_1074_frequency));

                MeasData1[i_count-1][j_count-1] = Output_PwrSPEC;
                MeasDataAll[z_count]            = Output_PwrSPEC;
  
                msr_pwr_nh                      = current_1074_frequency;
                MeasData2[i_count-1][j_count-1] = current_1074_frequency;
                MeasDataAll2[z_count]           = current_1074_frequency;
  
                msr_err_specan                  = -1*(ExpectedDataAll[z_count] - Output_PwrSPEC);
                MeasDataErrorSpecAnAll[z_count] = -1*(ExpectedDataAll[z_count] - Output_PwrSPEC);

                msr_lin_specan                  = msr_pwr_previous - msr_pwr;
                msr_lin_specan_err              = msr_lin_specan + power_res;
                if ( j_count == 1 )
                {
                    msr_lin_specan              = (-1*power_res);
                    msr_lin_specan_err          = 0.0;
                }
                LinSpecAnDataAll[z_count]       = msr_lin_specan[SITE_1];
                LinErSpecAnDataAll[z_count]     = msr_lin_specan_err[SITE_1];
 
            }

            if  (measure_nh)
            {

            }

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }


            printf("Src LO Measure Test Number: %3u  Freq: %20.15f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %20.15f[MHz]\n",            (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(current_1074_frequency));
            fprintf(datafile, "Src LO Measure Test Number: %3u  Freq: %20.15f[MHz]  MaxLvl SpecAn: %7.3f[dBm]   RmsDet: = %20.15f[MHz]\n", (i_count), double(current_frequency/1.0MHz), double(Output_PwrSPEC), double(current_1074_frequency));

 
            if ( false )
            {
//                gpibGen_set_rf_state        ( GPIB_Addr_Gen ,  0 , 0 );
//
//                current_power = -100.0dBm;
//                std::string junk_string     = string (CONV.FloatToString(FloatS(current_power)));
//                gpibGen_send_level_string   ( GPIB_Addr_Gen , 0 , junk_string.c_str() , junk_string.size(), 0 );
//
//                current_frequency = 1MHz;
//                std::string junk_string2    = string (CONV.FloatToString(current_frequency));
//                gpibGen_send_freq_string    ( GPIB_Addr_Gen , 0 , junk_string2.c_str() , junk_string2.size(), 0);
                    
            }
 
           DLOG.Value(msr_pwr,             ll, hl,              "dBm", comment,           test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+1);
           DLOG.Value(msr_pwr_nh,          ll, hl,              "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);

            if ( true )
            {
                DLOG.Value(msr_vpwr, 0.0, 5.0,              "V", comment_v,    test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+22);
            }

            
            msr_pwr_nh_previous = msr_pwr_nh;
            msr_pwr_previous    = msr_pwr;
            z_count++;

        }
    }
    StringS comment_freq    = "URF_Driver_SrcCw_FreqStep";
    StringS comment_power   = "URF_Driver_SrcCw_PowerStep";
   
    printf("FrequencyStep: %f\n", frequency_res);
   
    DLOG.Value(FloatM(frequency_res*1Hz), 0.0Hz, 10000Hz, "Hz", comment_freq,  test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+28);
    DLOG.Value(FloatM(-1.0*power_res),    0.0,    105.0,  "dB",  comment_power, test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+29);

    PlotConfiguration my_config         = PLOT.GetConfigLine();
    my_config.xaxisconfig.Label 		   = "PowerStep";
    my_config.xaxisconfig.Units 		   = "dB";
    my_config.xaxisconfig.Multiplier 	= 1;   // (-1*power_res);
    my_config.xaxisconfig.Offset 	      = start_power;
    my_config.xaxisconfig.Precision     = 7;
    my_config.yaxisconfig.Label         = "dB";
    my_config.yaxisconfig.Precision 	   = 7;
    my_config.plotconfig.Title 	        = "1074_PowerLevel";
    my_config.plotconfig.SubTitle       = "";
    my_config.plotconfig.Legend         = PLOT_LEGEND_TOP_RIGHT;
  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "1074Power",   MeasDataAll,            my_config );

    my_config.plotconfig.Title 	    = "1074_Frequency";
    PLOT.Basic( "NhSrcSweep2",      "OutputPowerFrequency",     "1074Freq",       MeasDataAll2,           my_config );



    fclose(datafile);
 // RF.Initialize();
}
