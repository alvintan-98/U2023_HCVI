#include    "Unison.h"
#include    "NhSource.h"

#define     Sample_Size             8192*4
#define     LO_Change_Power         -89.0dBm
#define     LO1_Frequency           -0.00MHz
#define     LO2_Frequency           -20.00MHz
#define     BB_Offset_Frequency     1.0MHz

#define     manual_check            false
#define     measure_harmonic        false
#define     measure_lo              false
#define     OutputOffset            0.0  // 1.0
#define     outset_compare          0.0  // 2.93  //  0.0  // -1.55

#define     FreqNum                 2-1

#define     i_mul                   100000
#define     j_mul                   100


void SweepNh1_SrcCWOutput  (  PinM SRC, PinM MSR, NhSrcTypeSel_ext func_sel , FloatS start_freq , FloatS stop_freq , UnsignedS numpoints, FloatS start_power , FloatS stop_power, UnsignedS numpointsp , FloatS rf_wait_test , BoolS SingleFrequency, BoolS use_freq_list )
{

    StringS         comment             = "NightHawk_Verify_Program";
    StringS         comment_usb         = "NightHawk_Verify_Program";
    StringS         comment_car         = "NightHawk_Verify_Program";
    StringS         comment_lsb         = "NightHawk_Verify_Program";
    StringS         comment_sb          = "NightHawk_Verify_Program";
    StringS         comment_cs          = "NightHawk_Verify_Program";
    StringS         comment_nh          = "NightHawk_Verify_Program";
    StringS         comment_lo          = "NightHawk_Verify_Program";
    StringS         comment_nrpz        = "NightHawk_Verify_Program";
    StringS         comment_dif         = "NightHawk_Verify_Program";
    StringS         comment_err         = "NightHawk_Verify_Program";
    StringS         comment_lin         = "NightHawk_Verify_Program";
    StringS         comment_lin_err     = "NightHawk_Verify_Program";
    StringS         comment_v           = "NightHawk_Verify_Program";
    StringS         comment2            = "NightHawk_Verify_Program";
    StringS         comment3            = "NightHawk_Verify_Program";
    StringS         comment2_nh         = "NightHawk_Verify_Program";
    StringS         comment3_nh         = "NightHawk_Verify_Program";
    static StringS  source_cw_setup     =comment; 
    static StringS  source_cw_mod_setup =comment; 
    static StringS  source_off_setup    =comment; 
    BoolS           firstRun            = true;

    if (firstRun){
        SitesContext cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( source_cw_setup,     SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_cw_setup );
        RF.DefineSetup  ( source_cw_mod_setup, SRC, RF_SOURCE_MOD  );
        RF.ResolveSetup ( source_cw_mod_setup );
        RF.DefineSetup  ( source_off_setup,    SRC, RF_SOURCE_CW  );
        RF.ResolveSetup ( source_off_setup );
        firstRun = false;
    }

    StringS testerheadtype      = SYS.GetTestHeadType();
    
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
    bool            measure_bb_tones = false;

    UnsignedS       num_points   = numpoints +1;
    UnsignedS       num_points_p = numpointsp +1;

    if ( use_freq_list )
    {
     // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN",           cable_freq_list, Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/FreqCableCal.CableCF_SN20130319",   cable_freq_list, Ascii);
     // MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN",               cable_factor1,   Ascii);
        MD_MATH.GetFloatArray   ( SYS.GetProgramPath()+"CalibrationFactors/CableCal.CableCF_SN20130319",       cable_factor1,   Ascii);
//        MD_MATH.GetFloatArray       ( SYS.GetProgramPath()+"CalibrationFactors/MsrEr.PMtoSA.AllPorts",             cable_factor3,   Ascii);
        cable_freq_list[33-1] = 4.956GHz;
//        cable_freq_list[34-1] = 4.956GHz;
        cable_freq_list[35-1] = 5.652GHz;
//        cable_freq_list[35-1] = 4.956GHz;
//        cable_freq_list[36-1] = 4.956GHz;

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


    StringS         Loopback_test   = "CwLoopBackTest";
    
    UnsignedS       SRC_port        = 3;    
    UnsignedS       MSR_port        = 4;

    GpibSpecAn SpecAnalyzer;
   
    int counter;
    unsigned portnum = 1;
    printf("\n");


    RunTime.SetActiveSites(SITE_1);
    Sites   SaveSites = ActiveSites;

            
    FILE *datafile = NULL;
 // std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceSG.meas_Run_SpecAnRef_Cable_";
 // std::string filename = "/u/wtelesfo/Test_Development/DemodExample/data/SourceSG.meas_debug_";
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
        printf("Frequency Number: %u     Test Freq = %f\n", (i_count), double(current_frequency));

        msr_pwr_previous    = 0;
        msr_pwr_nh_previous = 0;

        for ( j_count = 1 ; j_count <=  num_points_p ; j_count++ )
        {
            current_power = start_power + ((j_count-1)*(power_res));

            if ( current_frequency <= 299MHz ) 
            {
                current_power = current_power + FM_SrcPwrShift;
            }

            printf("Power Number: %u     Test Power = %f\n", (j_count), double(current_power));
       
            switch(func_sel)
            {
                case(NhSrcCw):
                {

                    ExpectedDataAll[z_count] = current_power + 0.;

                    TIME.StartTimer();

                    static BoolS first_run = true;
                    RF.Initialize();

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
 
                    NHSRCCW.NhRfSrcCW       (SRC, current_frequency, current_power, RF_PERFORMANCE_HIGH_LINEARITY ,  rf_wait_test, Loopback_test);

                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                 // rf_rms_voltage          = double(detectorvoltage);

                    break;
                }

                case(NhSrcCwMod):
                {

                    ExpectedDataAll[z_count] = current_power + 0.;

                    TIME.StartTimer();

                    static BoolS first_run = true;
                    RF.Initialize();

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

                    measure_bb_tones        = true;
                    UnsignedM   loop_count  = 0;
 
                    FloatS1D    MHz_waveformI;
                    FloatS1D    MHz_waveformQ;
                    NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true,  Loopback_test );
                    AwgBbIWaveform           = MHz_waveformI;
                    AwgBbQWaveform           = MHz_waveformQ;

                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                 // rf_rms_voltage          = double(detectorvoltage);

                    break;
                }
                case(NhSrcCwModRamp):
                {

                    ExpectedDataAll[z_count] = current_power + 0.;

                    TIME.StartTimer();

                    static BoolS first_run = true;
                    RF.Initialize();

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
 
                    FloatS1D    MHz_waveformI;
                    FloatS1D    MHz_waveformQ;
                    UnsignedM   loop_count  = 0;
                    
                    NHSRCMOD.NhRfSrcModCw   (SRC, current_frequency, BB_Offset_Frequency, MHz_waveformI, MHz_waveformQ, loop_count, RF_PERFORMANCE_HIGH_SNR, current_power, rf_wait_test, true , Loopback_test );
                    AwgBbIWaveform           = MHz_waveformI;
                    AwgBbQWaveform           = MHz_waveformQ;

                 // FloatS detectorvoltage  = RFDIAG.GetNighthawkRecvAdc(RMS, SRC_port , 10);
                 // rf_rms_voltage          = double(detectorvoltage);

                    break;
                }
           
                default:
                {
                    break;
                }
            }            
                
            FloatS driver_time = TIME.StopTimer();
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


                FloatS    meas_range = 10dBm;
                if ( current_power < -190.0dBm )
                {
                    meas_range = -40dBm;
                    
                }
               
meas_range = current_power + 5.0;
meas_range = 20.0;

                if  (manual_check)
                {
                    int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
                }

                FloatM                                  power_meas;
                FloatM                                  calc_power_meas;
                FloatM1D                                time_domain_meas(AWG_CW_WAVEFORM_SIZE);
                FloatM1D                                freq_domain_meas(AWG_CW_WAVEFORM_SIZE/2+1);
                IntS                                    number_measure_setups;
                NHMSRCW.NhRFMsrCW_ResBW                 ( MSR, current_frequency, meas_range, 1kHz, NhMeasUtpAve, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
             // NHMISCRF.NhRfCheckSetups                ( MSR,  NH_MEASURE, number_measure_setups );

                DigTimeDomain                           = time_domain_meas;
                DigFreqDomain                           = freq_domain_meas;

            if ( current_frequency <= 2.99MHz ) 
            {
                calc_power_meas[SITE_1] = ExpectedDataAll[z_count] ;
            }
                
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
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency + LO_Frequency , meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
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
                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency , meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
                    Output_PwrNH_usb                    = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    MeasData_usb                        = Output_PwrNH_usb;
                    MeasData_usb[i_count-1][j_count-1]  = Output_PwrNH_usb;
                    MeasDataAll_usb[z_count]            = Output_PwrNH_usb;
                    msr_pwr_nh_usb                      = Output_PwrNH_usb;

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - BB_Offset_Frequency , meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
                    Output_PwrNH_car                    = calc_power_meas[SITE_1] + outset_compare + OutputOffset;
                    MeasData_car                        = Output_PwrNH_car;
                    MeasData_car[i_count-1][j_count-1]  = Output_PwrNH_car;
                    MeasDataAll_car[z_count]            = Output_PwrNH_car;
                    msr_pwr_nh_car                      = Output_PwrNH_car;

                    MeasData_cs                         = Output_PwrNH_usb - Output_PwrNH_car;
                    MeasData_cs [i_count-1][j_count-1]  = Output_PwrNH_usb - Output_PwrNH_car;
                    MeasDataAll_cs[z_count]             = Output_PwrNH_usb - Output_PwrNH_car;
                    msr_pwr_nh_cs                       = Output_PwrNH_usb - Output_PwrNH_car;

                    NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency - (2*BB_Offset_Frequency) , meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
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
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*2, meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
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
                        NHMSRCW.NhRFMsrCW_ResBW             ( MSR       , current_frequency*3, meas_range, 1kHz, 256, RF_PERFORMANCE_HIGH_SNR, rf_wait_test, power_meas, calc_power_meas, time_domain_meas, freq_domain_meas, Loopback_test);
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

            if  (manual_check)
            {
                int returnval = system("xmessage -buttons OK Break for manual check. Press OK when ready\n");
            }


                FloatM          ll_mod = ExpectedDataAll[z_count] - 1.0dB;
                FloatM          hl_mod = ExpectedDataAll[z_count] + 1.0dB;
    
                printf("Error Check Frequency Number:        %u     Test Freq = %f  Test Step = %f MeasStep %f   MeasError: %f\n", (i_count), double(current_frequency), power_res, double(msr_lin_specan[SITE_1]), double(msr_lin_specan_err[SITE_1]));
             // DLOG.Value(msr_pwr_nh,          ll_mod, hl_mod,      "dBm", comment_nh,        test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);
                DLOG.Value(msr_err,             -0.75, 0.75,         "dBm", comment_err,       test_bin, test_failed, (i_mul*i_count)+(j_mul*j_count)+2);

            if ( false )
            {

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

//            if ( rf_driver_mode != UseURfDriver )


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

  
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "NhData",       MeasDataAll2,           my_config );
    PLOT.Basic( "NhSrcSweep1",      "OutputPowerFrequency",     "ExpectedData", ExpectedDataAll,        my_config );
   
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_Error";
    PLOT.Basic( "NhSrcSweepError1", "OutputPowerError",         "LinNH",        MeasDataErrorAll,       my_config );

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
        PLOT.Basic( "NhSrcSweepLO1",    "OutputPower_SrcLO",         "LinNH",        MeasDataAll2_LO,       my_config );

        my_config.plotconfig.Title 	   = "NhSrcMsrLevel_LO_Diff";
        PLOT.Basic( "NhSrcSweepLO2",    "OutputPower_SrcLODiff",     "LinNH",        MeasDataDiffAll2_LO,   my_config );
   }
    
    my_config.plotconfig.Title 	    = "NhSrcMsrLevel_V";
    PLOT.Basic( "NhSrcSweepVoltage1", "OutputPowerVoltage",     "LinNH",        MeasDataAll3,           my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin";
    PLOT.Basic( "NhSrcLin1",        "LinearityFrequency",       "NhData",       LinDataAll,             my_config );

    my_config.plotconfig.Title 	    = "NhSrcLin_Error";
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

    if ( measure_bb_tones )
    {
        my_config.plotconfig.Title 	    = "NhSrcAwgWaveform";
        PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBIWaveform",  AwgBbIWaveform,        my_config );
        PLOT.Basic( "NhAwgBbWavform1",       "AwgLoadedWaveform",        "AwgBBQWaveform",  AwgBbQWaveform,        my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigTimeWaveform";
        PLOT.Basic( "NhDigTimeWavform1",       "DigMeasTimeWaveform",    "DigTimeBBWaveform",  DigTimeDomain,        my_config );

        my_config.plotconfig.Title 	    = "NhSrcDigFreqWaveform";
        PLOT.Basic( "NhDigFreqWavform1",       "DigMeasFreqWaveform",    "DigFreqBBWaveform",  DigFreqDomain,        my_config );
    }

    fclose(datafile);
 // RF.Initialize();
}
