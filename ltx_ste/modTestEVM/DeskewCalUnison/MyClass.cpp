#include "MyClass.h"
#include "RF_math.h"

#include <unistd.h>
#include <time.h>
//#include "PlotWrapper.h"

#include <iostream>
#include <iomanip>
#include <fstream>
 
using namespace std;
ofstream    myfile; 

static StringS calFilePath      ("/opt/ltx_nic/calfiles/");
static StringS calFileName      ("deskewCalFile_"+SYS.GetTesterName()+".cal");
static StringS calFilePathName  (calFilePath+calFileName);
    
    void closeCalFile()
    {
        myfile.close();
        StringS message="\tClosed file "+calFilePathName;
        message.Print();
    }
    
    void runCal()
    {
        //put tester-specific comments in the calfile:
        dlogHeader();
 
        FloatS      freqStart       ("freqStart");
        FloatS      freqStop        ("freqStop");
        FloatS      freqStep        ("freqStep"); 
        BoolS       incidentPath    ("incidentPath");
        
        IntS        numFreqs    = (freqStop-freqStart)/freqStep +1; 
        FloatS      freq        = freqStart;
        
        FloatM3D    results             (numFreqs, 3, 3);// 3 LPFs 3 cal_values
        FloatM1D    cal_values          (3,1);  //mag/phase/skew
        FloatM1D    cal_values_1st_pass (3,0);  //mag/phase/skew
        
        for (int i=0; i<numFreqs; i++)
        {
            freq = freqStart + freqStep*i;
//            StringS message = " Calibrating " + freq.GetText()+"Hz..."; message.Print();//shows cal progress
            cout << fixed << setprecision(6) << right;// globaly set fixed floating mode, precision and right justify
            cout<< " Calibrating " << setw(20)<<freq/1MHz << " MHz ..."<< endl;
            
            // do the cal for all LPFs at this freq:
            //10Mhz swg lpf
            if (incidentPath)
            {
//                Calibrate_IQ_Static_inc(freq, 10MHz, cal_values);
//                cal_values_1st_pass = cal_values;
//                Calibrate_IQ_Skew_inc(freq, 10MHz, cal_values);   
//                //keep mag from 1st pass:
//                cal_values.SetValue(0,cal_values_1st_pass[0]);

                Calibrate_IQ_Static_inc_MK  (freq, 10MHz, cal_values);  //SPR'ed
//cout << fixed << setprecision(3) << right;// globaly set fixed floating mode, precision and right justify
//cout
//    << setw(20)<<cal_values[0]
//    << setw(10)<<cal_values[1]
//    << setw(10)<<cal_values[2]/1ns
//    <<endl;
                
                cal_values_1st_pass = cal_values;
                Calibrate_IQ_Static_inc_MK  (freq, 10MHz, cal_values);   
//cout
//    << setw(20)<<cal_values[0]
//    << setw(10)<<cal_values[1]
//    << setw(10)<<cal_values[2]/1ns
//    <<endl;
                //keep mag from 1st pass:
                cal_values.SetValue (0,cal_values_1st_pass[0]);
            }
            else
                Calibrate_IQ_Static(freq, 10MHz, cal_values);
                
            results.SetValue    (i,0,cal_values);
            cal_values = 1;

            //50MHz lpf
            if (incidentPath)
            {
//                    Calibrate_IQ_Static_inc(freq, 50MHz, cal_values);  
//                    cal_values_1st_pass = cal_values;
//                    Calibrate_IQ_Skew_inc(freq, 50MHz, cal_values);   
//                    //keep mag from 1st pass:
//                    cal_values.SetValue(0,cal_values_1st_pass[0]);
                    
                Calibrate_IQ_Static_inc_MK(freq, 50MHz, cal_values);  //SPR'ed
                cal_values_1st_pass = cal_values;
                Calibrate_IQ_Static_inc_MK(freq, 50MHz, cal_values);   
                //keep mag from 1st pass:
                cal_values.SetValue(0,cal_values_1st_pass[0]);                
            }
            else    
                Calibrate_IQ_Static(freq, 50MHz, cal_values); 
                
            results.SetValue(i,1,cal_values);
            cal_values = 1;
            
            //100Mhz swg lpf:
            if (incidentPath)
            {
//                Calibrate_IQ_Static_inc(freq, 100MHz, cal_values); 
//                cal_values_1st_pass = cal_values;
//                Calibrate_IQ_Skew_inc(freq, 100MHz, cal_values);   
//                //keep mag from 1st pass:
//                cal_values.SetValue(0,cal_values_1st_pass[0]);

                Calibrate_IQ_Static_inc_MK(freq, 100MHz, cal_values);  //SPR'ed
                cal_values_1st_pass = cal_values;
                Calibrate_IQ_Static_inc_MK(freq, 100MHz, cal_values);   
                //keep mag from 1st pass:
                cal_values.SetValue(0,cal_values_1st_pass[0]);
            }
            else
                Calibrate_IQ_Static(freq, 100MHz, cal_values);
                
            results.SetValue(i,2,cal_values); 
            cal_values = 1;            
        } //end for
        
        dlogResults(results, freqStart, freqStep);
        //done, close calfile
        closeCalFile();
    } //end of runCal()   
    
    void        Calibrate_IQ_Static     (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata)
    {   //JK method rewritten by MK: multisite in Unison over loopback:
            //	DECLARE RF SETUPS ONCE FOR ALL LOADED SITES:    
        static BoolS firstRun = true;
        static StringS  RFSetup1 = "deskewCal";
        static StringS  awg_wave_ptr = "AWG_MTONE"+swg_lpf.GetText();
        
        static FloatS bb_fs     = 40MHz;
        static FloatS freq_if   = 20MHz;
        static IntS   utp_avgs  = 512;//32;
        
        if (!SYS.TesterSimulated())
        {
            PinM RFpin("RF_GEN");
            PinM RFmeas("RF_MEAS");
           
            if (firstRun) 
            {
                SitesContext cxt(LOADED_SITES_TYPE);
    
                RF.DefineSetup  ( RFSetup1, RFpin,  RF_SOURCE_MOD, RF_GEN_PER_PORT );
  
                RF.DefineSetup  ( RFSetup1, RFmeas, RF_MEASURE );

                RF.ResolveSetup ( RFSetup1 );
                RF.SelectSetup  ( RFSetup1 );
                
                firstRun = false;
            } //end if first_run
            
            //define awg waveforms:
            RF.DefineWaveform(awg_wave_ptr, RFpin, bb_fs, swg_lpf, RF_MODULATION_I_Q, RF_TONE_1);
            //create and load awg iq 90deg outaphase multitone waveforms required for filter check test:
            static IntS   sz = 32768*2;
            static FloatS1D i_wave(sz,0), q_wave(sz,0);
            static FloatS1D i_utp(sz/4), q_utp(sz/4);
            static FloatS1D harm_set(sz/4,0);
            static IntS in_size = harm_set.GetSize();
            
            VP.GenerateRamp(0,1,harm_set,1,in_size);
            FloatS bandwidth_mtone(34MHz);//, bandwidth_signal(24MHz);
            if (swg_lpf < 16MHz)
            {
                //bandwidth_signal = 8MHz;
                bandwidth_mtone = 10MHz;
            }
            IntS bins_mtone = RF_MATH.ComputeBinNumber( bandwidth_mtone/2, bb_fs, in_size);

            RF_MATH.CreateMultitone (i_utp, harm_set.Slice(0, bins_mtone), false, 0);
            RF_MATH.CreateMultitone (q_utp, harm_set.Slice(0, bins_mtone), false, -90);
           
            i_wave.Slice(0,in_size-1) = i_utp;
            i_wave.Slice(in_size,in_size*2-1) = i_utp;
            q_wave.Slice(in_size*2,in_size*3-1) = q_utp;
            q_wave.Slice(in_size*3,in_size*4-1) = q_utp;      
            RF_MATH.NormalizeToRss(i_wave, q_wave);
            RF.LoadWaveform (awg_wave_ptr, i_wave, q_wave, RF_TONE_1);

            RF.SelectSetup  ( RFSetup1 );
            RF.EnableModulation (RFpin);
            RF.SetSource(RFpin, 0dBm, rf_freq);

            RF.ConnectAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);  
            //connect same trigger to source and measure:
            RF.ConnectTrigger(RFpin, DSP_TRIGGER_START, "my_sync_ref", DSP_TRIGGER_RISING, RF_MODULATION_I_Q, RF_TONE_1);
     
            RF.SetMeasureUser(RFmeas, RF_SCALAR, 0dBm, rf_freq, -freq_if, RF_FILTER_LOW_PASS, 40MHz);
            RF.SetDigitizer(RFmeas, bb_fs, sz, 40MHz, RF_HIGH_PRECISION, utp_avgs, RF_AVERAGE_UTP, 1, freq_if, RF_IF_FREQUENCY, 0);//RF_LO_FREQUENCY, -freq_if);
            //RF.SetDigitizer(RFpin, bb_fs, sz, 40MHz, RF_HIGH_PRECISION, utp_avgs, RF_AVERAGE_UTP, 1, freq_if, RF_LO_FREQUENCY, 0.0);
            
            RF.ConnectTrigger(RFmeas, DSP_TRIGGER_START, "my_sync_ref");


            RF.SelectWaveform(awg_wave_ptr, RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare(); 
            
            RF.StartAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.StartMeasure(RFmeas);
            PinM triggerPin("TriggerPin");
            SYS.ConnectSyncRef(triggerPin , "my_sync_ref");
            TIME.Wait(10ms);
            FloatS capture_time(in_size*4*utp_avgs*8/bb_fs);
            SYS.GenerateTrigger(triggerPin);
            TIME.Wait(capture_time);
            
            //readback and process:
            FloatM1D complex_readback(sz*2, 99.9);
            RF.ReadTimeDomain(RFmeas, RF_DATA_RAW, complex_readback, UTL_VOID);
            
            //debug - math gives the same results as in Cadence!
            if (false)
            {
                FloatS1D complex_readback_s1d(131072);
                RF_MATH.GetArrayBinaryLegacy("/u/mkutsman/Anadigics/debug_131072.bin",complex_readback_s1d);
                complex_readback = complex_readback_s1d;
            }
            FloatM1D i_cap = complex_readback.Slice(complex_readback.GetSize()/8, 3*complex_readback.GetSize()/8-1);
            FloatM1D q_cap = complex_readback.Slice(complex_readback.GetSize()/8+complex_readback.GetSize()/2, 3*complex_readback.GetSize()/8+complex_readback.GetSize()/2 -1);
           
            FloatM1D cfft_i = MATH.ComplexFFT(i_cap);
            FloatM1D cfft_q = MATH.ComplexFFT(q_cap);
            cfft_i.Slice(0,1) = 0.000000001nV;
            cfft_q.Slice(0,1) = 0.000000001nV;
            
            FloatM1D cdiv = MATH.ComplexDivide(cfft_i, cfft_q);
            FloatM1D mag(in_size), phase(in_size);
            
            RF_MATH.MagPhaseProfile (cdiv, mag , phase, DEG);

            //mag
            caldata.SetValue(0, MATH.Average(mag.Slice(1,bins_mtone-1)));  //avg mag imb
            //phase
            FloatM1D best_fit_phase = MATH.BestFitLine(phase.Slice(0,bins_mtone/4-1));
            caldata.SetValue(1, -best_fit_phase[0]);  //avg phase imb
            //time skew:
            IntS SMOOTH_WIDTH = 1024;
            FloatS1D smoother(SMOOTH_WIDTH, 1.0/SMOOTH_WIDTH);       
            FloatM1D phased = phase.Slice(0,bins_mtone-1);
            FloatM1D phase_correction = MATH.FirFilter(phased, smoother);
            VP.PickElements(phase_correction, SMOOTH_WIDTH-1, 1, bins_mtone-1, phased, 0, 1, bins_mtone);       
            FloatM1D c = MATH.Rad(phased.Slice(1,bins_mtone-1)) - MATH.Rad(phased.Slice(0,bins_mtone-2));    
            static FloatS dpi(MATH.Rad(FloatS(180.0)));
            FloatS temp = bb_fs*2*dpi/in_size;
            c= c/(double)temp;
            caldata.SetValue(2, MATH.Average(c.Slice(1,bins_mtone-1-SMOOTH_WIDTH-2) ) );
       
            //clean up
            RF.DisconnectTrigger(RFmeas,DSP_TRIGGER_START);
            RF.DisconnectTrigger(RFpin, DSP_TRIGGER_START,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.StopAWG(RFpin,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisableModulation(RFpin);
        } //end if (!SYS.TesterSimulated())
    } //end of Calibrate_IQ_Static()

    void        Calibrate_IQ_Static_inc (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata)
    {   //JK method rewritten by MK: multisite in Unison over incident path:
            //	DECLARE RF SETUPS ONCE FOR ALL LOADED SITES:    
        static BoolS    firstRun        = true;
        static StringS  RFSetup1        = "deskewCal_inc";
        static StringS  awg_wave_ptr    = "AWG_MTONE"+swg_lpf.GetText();
        
        static FloatS   bb_fs     = 40MHz;
        static FloatS   freq_if   = 20MHz;
        static IntS     utp_avgs  = 512;//32;
        
        if (!SYS.TesterSimulated())
        {
            PinM    RFpin       ("RF_GEN");
            PinM    triggerPin  ("TriggerPin");

            if (firstRun) 
            { 
                SitesContext cxt(LOADED_SITES_TYPE);   
                RF.DefineSetup  ( RFSetup1, RFpin,  RF_SOURCE_MOD, RF_GEN_PER_PORT );
  
                RF.DefineSetup  ( RFSetup1, RFpin, RF_MEASURE );

                RF.ResolveSetup ( RFSetup1 );
                RF.SelectSetup  ( RFSetup1 );
                
                firstRun = false;
            } //end if first_run
            
            //define awg waveforms:
            RF.DefineWaveform   (awg_wave_ptr, RFpin, bb_fs, swg_lpf, RF_MODULATION_I_Q, RF_TONE_1);
            //create and load awg iq 90deg outaphase multitone waveforms required for filter check test:
            static IntS     sz = 32768*2;
            static FloatS1D i_wave  (sz   ,0) , q_wave  (sz  ,0);
            static FloatS1D i_utp   (sz/4   ) , q_utp   (sz/4  );
            static FloatS1D harm_set(sz/4 ,0);
            static IntS     in_size = harm_set.GetSize();
            
            VP.GenerateRamp(0,1,harm_set,1,in_size);
            FloatS  bandwidth_mtone(34MHz);//, bandwidth_signal(24MHz);
            if (swg_lpf < 16MHz)
            {
                //bandwidth_signal = 8MHz;
                bandwidth_mtone = 10MHz;
            }
            IntS    bins_mtone = RF_MATH.ComputeBinNumber( bandwidth_mtone/2., bb_fs, in_size);

            RF_MATH.CreateMultitone (i_utp, harm_set.Slice(0, bins_mtone), false,   0);
            RF_MATH.CreateMultitone (q_utp, harm_set.Slice(0, bins_mtone), false, -90);
           
            i_wave.Slice(        0,in_size  -1) = i_utp;
            i_wave.Slice(in_size  ,in_size*2-1) = i_utp;
            q_wave.Slice(in_size*2,in_size*3-1) = q_utp;
            q_wave.Slice(in_size*3,in_size*4-1) = q_utp;
            
            RF_MATH.NormalizeToRss(i_wave, q_wave);
            RF.LoadWaveform (awg_wave_ptr, i_wave, q_wave, RF_TONE_1);

            RF.SelectSetup      (RFSetup1);
            RF.EnableModulation (RFpin);
         // RF.DisableModulation (RFpin);   
            RF.SetSource        (RFpin, 0dBm, rf_freq);

            RF.ConnectAWG       (RFpin, RF_MODULATION_I_Q, RF_TONE_1);  
            //connect same trigger to source and measure:
            RF.ConnectTrigger   (RFpin, DSP_TRIGGER_START, "my_sync_ref", DSP_TRIGGER_RISING, RF_MODULATION_I_Q, RF_TONE_1);
     
            RF.SetMeasureUser   (RFpin, RF_INCIDENT, 0dBm-6dB, rf_freq, -freq_if, RF_FILTER_LOW_PASS, 40MHz);
            RF.SetDigitizer     (RFpin, bb_fs, sz, 40MHz, RF_HIGH_PRECISION, utp_avgs, RF_AVERAGE_UTP, 1, freq_if, RF_IF_FREQUENCY, 0);//RF_LO_FREQUENCY, -freq_if);
            
            RF.ConnectTrigger   (RFpin, DSP_TRIGGER_START, "my_sync_ref");


            RF.SelectWaveform   (awg_wave_ptr, RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare          (); 
            
            RF.StartAWG         (RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.StartMeasure     (RFpin);
            
            SYS.ConnectSyncRef  (triggerPin , "my_sync_ref");

            TIME.Wait(10ms);            
            SYS.GenerateTrigger (triggerPin);
            
            FloatS  capture_time (in_size*4*utp_avgs*8/bb_fs);
            TIME.Wait(capture_time);
            
            //readback and process:
            FloatM1D    complex_readback(sz*2, 99.9);
            RF.ReadTimeDomain   (RFpin, RF_DATA_RAW, complex_readback, UTL_VOID);
            
            //debug - math gives the same results as in Cadence!
            if (false)
            {
                FloatS1D    complex_readback_s1d(131072);
                RF_MATH.GetArrayBinaryLegacy    ("/u/mkutsman/Anadigics/debug_131072.bin",complex_readback_s1d);
                complex_readback = complex_readback_s1d;
            }
            FloatM1D i_cap = complex_readback.Slice(complex_readback.GetSize()/8                             , 3*complex_readback.GetSize()/8                              -1);
            FloatM1D q_cap = complex_readback.Slice(complex_readback.GetSize()/8+complex_readback.GetSize()/2, 3*complex_readback.GetSize()/8+complex_readback.GetSize()/2 -1);
           
            FloatM1D    cfft_i = MATH.ComplexFFT(i_cap);
            FloatM1D    cfft_q = MATH.ComplexFFT(q_cap);
            cfft_i.Slice(0,1) = 0.000000001nV;
            cfft_q.Slice(0,1) = 0.000000001nV;
            
            FloatM1D    cdiv = MATH.ComplexDivide(cfft_i, cfft_q);
            FloatM1D    mag(in_size), phase(in_size);
            
            RF_MATH.MagPhaseProfile (cdiv, mag , phase, DEG);

            //mag
            caldata.SetValue    ( 0, MATH.Average (mag.Slice(1,bins_mtone-1)) );  //avg mag imb
            //phase
            FloatM1D best_fit_phase = MATH.BestFitLine(phase.Slice(0,bins_mtone/4-1));
            caldata.SetValue    ( 1, -best_fit_phase[0]);  //avg phase imb
            //time skew:
            IntS SMOOTH_WIDTH = 1024;
            FloatS1D    smoother(SMOOTH_WIDTH, 1.0/SMOOTH_WIDTH);       
            FloatM1D    phased           = phase.Slice(0,bins_mtone-1);
            FloatM1D    phase_correction = MATH.FirFilter(phased, smoother);
            VP.PickElements(phase_correction, SMOOTH_WIDTH-1, 1, bins_mtone-1, phased, 0, 1, bins_mtone);       
            FloatM1D c = MATH.Rad(phased.Slice(1,bins_mtone-1)) - MATH.Rad(phased.Slice(0,bins_mtone-2));    
            static FloatS dpi(MATH.Rad(FloatS(180.0)));
            c= c/ double((bb_fs/in_size)*2.0*dpi );
            caldata.SetValue(2, MATH.Average(c.Slice(1,bins_mtone-1-SMOOTH_WIDTH-2) ) );
       
            //clean up
            RF.DisconnectTrigger    (RFpin, DSP_TRIGGER_START);
            RF.DisconnectTrigger    (RFpin, DSP_TRIGGER_START,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.StopAWG              (RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisableModulation    (RFpin);
        } //end if (!SYS.TesterSimulated())
    } //end of Calibrate_IQ_Static_inc()



    void        dlogResults (const FloatM3D &caldata, FloatS freqStart, FloatS freqStep)
    {
        //dlog in this format:
        /*
        # rfGen  filter_MHz rfFreq_MHz      skew_sec  phase_deg  mag
              1          10   2400.000      1.005      2.132    -0.425 
              1          10   2500.000      1.005      2.132    -0.425 

              1          50   2400.000      1.005      2.132    -0.425 
              1          50   2500.000      1.005      2.132    -0.425 

              1         100   2400.000      1.005      2.132    -0.425 
              1         100   2500.000      1.005      2.132    -0.425 

              2          10   2400.000      1.005      2.132    -0.425 
              2          10   2500.000      1.005      2.132    -0.425 
                .
                .
                .
        */
        StringS data_header("#\trfGen\tfilter_MHz\trfFreq_MHz\tskew_sec\tphase_deg\tmag");
        //DLOG.Text(data_header);
        myfile << "\n"+data_header;
        IntS num_freqs = caldata.GetSize()/9; //9 = 3 LPFs * 3 calfactors
        //
        Sites SaveSites = ActiveSites; // get a copy of ActiveSites so I can iterate on it
        //
        for (SiteIter sp = SaveSites.Begin(); !sp.End(); ++sp) {
            SITE s = sp.GetValue();
            FloatS3D data = caldata[s];
            IntS generator;
            if (s==SITE_1)
                generator = 1;
            else if  (s==SITE_2)
                generator = 2;
            else if  (s==SITE_3)
                generator = 3;
            else
                generator = 4;
            RunTime.SetActiveSites(s);
            //dlog 10MHz
            for (IntS i = 0; i<num_freqs; i++)
            {
                FloatS skew = data[i][0][2];
                FloatS phase = data[i][0][1];
                FloatS mag = data[i][0][0];
                
                FloatS freq = (freqStart+freqStep*i)/1MHz;
                //DLOG.Text("\t"+generator.GetText()+"\t 10 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText());    
                myfile << "\n\t"+generator.GetText()+"\t 10 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText();    
                StringS comment("RFGEN"+generator.GetText()+" "+freq.GetText()+"MHz 10MHz LPF");
                DLOG.Value(mag,0.5,1.5,UTL_VOID,"mag "+comment,"Fail");
                DLOG.Value(phase,-5,5,"deg","phase "+comment,"Fail");
                DLOG.Value(skew,-10e-9,10e-9,"nS","skew "+comment,"Fail");
            }            
            //DLOG.Text("\t");
            myfile << "\n\t";
             //dlog 50MHz
            for (IntS i = 0; i<num_freqs; i++)
            {
                FloatS skew = data[i][1][2];
                FloatS phase = data[i][1][1];
                FloatS mag = data[i][1][0];
                
                FloatS freq = (freqStart+freqStep*i)/1MHz;
                //DLOG.Text("\t"+generator.GetText()+"\t 50 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText());    
                myfile << "\n\t"+generator.GetText()+"\t 50 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText();
                StringS comment("RFGEN"+generator.GetText()+" "+freq.GetText()+"MHz 50MHz LPF");
                DLOG.Value(mag,0.5,1.5,UTL_VOID,"mag "+comment,"Fail");
                DLOG.Value(phase,-5,5,"deg","phase "+comment,"Fail");
                DLOG.Value(skew,-10e-9,10e-9,"nS","skew "+comment,"Fail");
            }               
            //DLOG.Text("\t");
            myfile << "\n\t";
             //dlog 100MHz
            for (IntS i = 0; i<num_freqs; i++)
            {
                FloatS skew = data[i][2][2];
                FloatS phase = data[i][2][1];
                FloatS mag = data[i][2][0];
                
                FloatS freq = (freqStart+freqStep*i)/1MHz;
                //DLOG.Text("\t"+generator.GetText()+"\t 100 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText());    
                myfile << "\n\t"+generator.GetText()+"\t 100 \t\t"+freq.GetText()+"\t\t"+skew.GetText()+"\t"+phase.GetText()+"\t"+mag.GetText();
                StringS comment("RFGEN"+generator.GetText()+" "+freq.GetText()+"MHz 100MHz LPF");
                DLOG.Value(mag,0.5,1.5,UTL_VOID,"mag "+comment,"Fail");
                DLOG.Value(phase,-5,5,"deg","phase "+comment,"Fail");
                DLOG.Value(skew,-10e-9,10e-9,"nS","skew "+comment,"Fail");
            }             
            //DLOG.Text("\n");
            myfile << "\n\n\t";
        }//end for (SiteItr ...       
        RunTime.SetActiveSites(SaveSites);
    } //end void dlogResults()
    
    void        dlogHeader()
    {
        //rename calfile, erase spaces, open it:
        if (SYS.TesterSimulated())
            calFilePathName = SYS.GetProgramPath()+calFileName;
        IntS space = calFilePathName.Find(" ");
        if (space>0)
            calFilePathName.Replace(space,1,"_");
        space = calFilePathName.Find(" ");
        if (space>0)
            calFilePathName.Replace(space,1,"_");
        space = calFilePathName.Find(" ");   
        if (space>0)
          calFilePathName.Replace(space,1,"_");
        //open calfile:
        myfile.open (calFilePathName);
        StringS message("\tOpened file "+calFilePathName);
        message.Print();

        StringS calProgram = "# CalProgram \t\t\t"+SYS.GetProgramPath()+SYS.GetProgramFileName();
        //DLOG.Text(calProgram);
        myfile << calProgram;
        
        StringS version = "# Version \t\t\t0.0";
        //DLOG.Text(version);
        myfile << "\n"+version;
        
        StringS freqsFile = "# CalFreqListFile \t\tOperator Variables";
        //DLOG.Text(freqsFile);
        myfile << "\n"+freqsFile;

//        StringS name = "jj";
//        StringS user = "# UserName \t\t\t"+name;
//        DLOG.Text(user);

        StringS testerName = "# Tester_Name \t\t\t"+SYS.GetTesterName();      
        //DLOG.Text(testerName);   
        myfile << "\n"+testerName;
  
        StringS testerType = "# Tester_Type \t\t\t"+SYS.GetTestHeadType();      
        //DLOG.Text(testerType); 
        myfile << "\n"+testerType;
        
        StringS testerOS = "# Tester_OS \t\t\t"+SYS.GetTesterOS();      
        //DLOG.Text(testerOS);    
        myfile << "\n"+testerOS;

        //get date+time
        time_t rawtime;
        struct tm * timeinfo;
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        StringS date(asctime(timeinfo));
        //
        //StringS date(__DATE__);
        //DLOG.Text("# Date \t\t\t\t"+date); 
        myfile << "\n# Date \t\t\t\t"+date;
         
        //StringS time(__TIME__); 
        //DLOG.Text("# Time \t\t\t\t"+time); 
        //myfile << "\n# Time \t\t\t\t"+time;

        IntSL swgSlots = getRfSwgSlotNumbers("RF_GEN");
        IntS num_swgs = swgSlots.GetSize();
        StringS num_rf_w_swg = "# RFGeneratorsConnectedToSWGs \t"+num_swgs.GetText();
        //DLOG.Text(num_rf_w_swg); 
        myfile << num_rf_w_swg;
        
        //StringS slot_num = "# SWG_slot# \t\t\t"+swgSlots;
        //DLOG.Text(slot_num);
        
       //SWG info:
       StringS swgInfo("# SWGs: \n"+GetSwgInfo());
       //DLOG.Text(swgInfo);
       myfile << "\n"+swgInfo;  
       //RF gen info:
       StringS genInfo("# RF generators: \n"+GetGenInfo());
       //DLOG.Text(genInfo);  
       myfile << "\n"+genInfo;    
       // RF connection map:
       StringS connectInfo("# RF to SWG Connections(# behind SWGHSB is the slot number): \n"+GetConnectionMap());
       //DLOG.Text(connectInfo);       
       myfile << "\n"+connectInfo;
       StringS note("# note: one blank line separates filer freqs\n#\ttwo blank lines separate generator number"); 
       //DLOG.Text(note); 
       myfile << "\n"+note;
       //DLOG.Text("# ");
       myfile << "\n# ";
    }

    IntSL       getRfSwgSlotNumbers(PinM RFpin)
    {
        SitesContext cxt(LOADED_SITES_TYPE);
        PinML swg1, dig1, swg2, dig2;
        RF.GetDSPLoopbackPins(RFpin, RF_MODULATION_I, RF_TONE_1, swg1, dig1);  
        RF.GetDSPLoopbackPins(RFpin, RF_MODULATION_I, RF_TONE_2, swg2, dig2);  
        
        IntM swg_slot_num1=swg1[0].GetSlotNumber();
        IntM swg_slot_num2=swg2[0].GetSlotNumber();
        
        IntS1D unique_SWGs(4);
        IntSL  list(8);
        int i=0;
        
        for (SiteIter sp = LoadedSites.Begin(); !sp.End(); ++sp) {
            SITE s = sp.GetValue();
            IntS slot_num1 = swg_slot_num1[s];
            //slot_num1.Print();
            IntS slot_num2 = swg_slot_num2[s];
            if (slot_num1>0)
            {
                list[i]=slot_num1;
                i++;   
            }    
            if (slot_num2>0)  
            {
                list[i]=slot_num2;
                i++;
            }
        } //end for
        
        list.DescendingSort(true);
        for (IntS i = 0; i<list.GetSize(); i++)
        {
            if (list[i] < 1)
            {
                list.Resize(list.GetSize()-1, SV_CONTENT_KEEP);
             
             }
        }
        list.AscendingSort(true); //remove redundants
            
        return (list);
    }
    
    void        disableSites()
    {   
        IntSL swgSlots = getRfSwgSlotNumbers("RF_GEN");
        IntS num_swgs = swgSlots.GetSize();
        Adapterboard myPins("FourGenerators");
        PinM measPin("RF_MEAS");
        if (num_swgs<4)
        {
               if (num_swgs == 3)
                    myPins="sites3";
               if (num_swgs == 2)
               {
                    if (measPin.Valid())
                        myPins="sites2";
                    else
                        myPins="TwoGeneratorsOneBrick";   
               }     
               if (num_swgs == 1)
               {
                    if (measPin.Valid())
                        myPins="sites1";
                    else
                        myPins="OneGeneratorOneBrick";     
               }         
               if (num_swgs == 0)
               {
                    StringS err("unison_config file is missing SWG I/Q connections to RF gen!");
                    ERR.ReportError(ERR_GENERIC_ADVISORY,err,num_swgs, SITE_1, UTL_VOID);                  
               } 
             
        } //end if (num_swgs<4)
        TestProg.SetActiveAdapterboard(myPins);
        StringS message="\n\n Found "+num_swgs.GetText()+" SWG board(s) connected to RF in unison_config file.\n";
        message.Print();
        
    }//end of disableSites()


//return all swg info in a string
StringS     GetSwgInfo()
{           
    SitesContext cxt(LOADED_SITES_TYPE);
 
    StringS fileContents = RF_MATH.ReadAsciiFile("/opt/ltx_nic/user_data/.utl_iu_all_output");
    StringS swg(" 1157 "); //SWG
    IntS pos, ret1, ret2;
    
    StringS swgInfo("#  Slot  P/N Pfx   Part   Var  Rev   Serial   Status     Filter               Name");
    
    for (SiteIter sp = LoadedSites.Begin(); !sp.End(); ++sp) {
        SITE s = sp.GetValue();
        
        pos = fileContents.Find(swg, ret2);
        ret1 = fileContents.RFind("\n", pos);
        ret2 = fileContents.Find("\n", pos);
        
        StringS swg1 = "#"+fileContents.Substring(ret1+1,ret2-ret1-1);
        swgInfo+="\n"+swg1;       
        
    }
     
    return(swgInfo);
} //end of StringS GetSwgInfo()

//return all rf gen info in a string
StringS     GetGenInfo()
{           
    SitesContext cxt(LOADED_SITES_TYPE);
 
    StringS fileContents = RF_MATH.ReadAsciiFile("/opt/ltx_nic/user_data/.utl_iu_all_output");
    StringS gen(" rf_gen "); 
    IntS pos, ret1, ret2;
    
    StringS swgInfo("#  Slot  P/N Pfx   Part   Var  Rev   Serial   Status     Filter               Name");
    
    for (SiteIter sp = LoadedSites.Begin(); !sp.End(); ++sp) {
        SITE s = sp.GetValue();
        
        pos = fileContents.Find(gen, ret2);
        ret1 = fileContents.RFind("\n", pos);
        ret2 = fileContents.Find("\n", pos);
        
        StringS swg1 = "#"+fileContents.Substring(ret1+1,ret2-ret1-1);
        
        swgInfo+="\n"+swg1;       
        
    }
     
    return(swgInfo);
} //end of StringS GetSwgInfo()    

void        removeSemiCol(StringS &fileContents)
{
    const char *semi={"\n;"};
    IntS pos=fileContents.Find(semi, 0);
    IntS ret1_pos, ret2_pos;
    for (IntS i=0; i< 1000;i++)
    {
       if (pos>0) {
        ret1_pos = fileContents.RFind("\n", pos);
        ret2_pos = fileContents.Find("\n", pos+1);
        //debug
        //StringS debug_str = fileContents.Substring(pos+1,ret2_pos-ret1_pos);
        //debug_str.Print();
        
        fileContents.Erase(pos+1,ret2_pos-ret1_pos);
      
        pos=fileContents.Find(semi, pos);
       } 
        
    } //end while
}

StringS     GetConnectionMap()
{
   StringS fileContents = RF_MATH.ReadAsciiFile("/opt/ltx_nic/pwrup/unison_config");
   removeSemiCol(fileContents);
    IntS pos, ret1, ret2, gen_num;
    StringS swgInfo("");//("#  Slot  P/N Pfx   Part   Var  Rev   Serial   Status     Filter               Name");
    ret2 = fileContents.Find("[RF_Connection_Map]", gen_num);
    for (SiteIter sp = LoadedSites.Begin(); !sp.End(); ++sp) {
        SITE s = sp.GetValue();
        gen_num++;
        //StringS gen="generator "+gen_num.GetText();
        const char *gen = {"RFGEN"+gen_num.GetText()};
        pos = fileContents.Find(gen, ret2);
        ret1 = fileContents.RFind("\n", pos);
        ret2 = fileContents.Find("\n", pos);
        ret2 = fileContents.Find("\n", ret2+1);
       
        StringS swg1 = fileContents.Substring(ret1+1,ret2-ret1-1);
        
        IntS get_ret1 = swg1.Find("\n");
        StringS line1 = swg1.Substring(0,get_ret1);
        line1="#\t"+line1+"\n";

        IntS get_ret2 = swg1.Find("\n",get_ret1+1);
        StringS line2 = swg1.Substring(get_ret1+1,get_ret2-get_ret1-1);
        line2="#\t"+line2+"\n";
    
        swgInfo+=line1+line2;       
    }
    swgInfo+="#";
    return(swgInfo);
} //end of GetConnectionMap()


    void        Calibrate_IQ_Skew_inc(FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata)
    {   //2nd pass over incident path to get better phase imb and time skew:
            //	DECLARE RF SETUPS ONCE FOR ALL LOADED SITES:    
        static BoolS firstRun = true;
        static StringS  RFSetup1 = "deskewCal_inc";
        static StringS  awg_wave_ptr = "AWG_MTONE"+swg_lpf.GetText();
        
        static FloatS bb_fs     = 40MHz;
        static FloatS freq_if   = 20MHz;
        static IntS   utp_avgs  = 512;//32;
        if (!SYS.TesterSimulated())
        {
            PinM RFpin("RF_GEN");
            if (firstRun) 
            {
                SitesContext cxt(LOADED_SITES_TYPE);   
                RF.DefineSetup  ( RFSetup1, RFpin,  RF_SOURCE_MOD, RF_GEN_PER_PORT );
  
                RF.DefineSetup  ( RFSetup1, RFpin, RF_MEASURE );

                RF.ResolveSetup ( RFSetup1 );
                RF.SelectSetup  ( RFSetup1 );
                
                firstRun = false;
            } //end if first_run
            
            //define awg waveforms:
            RF.DefineWaveform(awg_wave_ptr, RFpin, bb_fs, swg_lpf, RF_MODULATION_I_Q, RF_TONE_1);
            //create and load awg iq 90deg outaphase multitone waveforms required for filter check test:
            static IntS   sz = 32768*2;
            static FloatM1D i_wave(sz,0), q_wave(sz,0);
            static FloatS1D i_utp(sz/4), q_utp(sz/4);
            static FloatS1D harm_set(sz/4,0);
            static IntS in_size = harm_set.GetSize();
            
            VP.GenerateRamp(0,1,harm_set,1,in_size);
            FloatS bandwidth_mtone(34MHz);//, bandwidth_signal(24MHz);
            if (swg_lpf < 16MHz)
            {
                //bandwidth_signal = 8MHz;
                bandwidth_mtone = 10MHz;
            }
            IntS bins_mtone = RF_MATH.ComputeBinNumber( bandwidth_mtone/2., bb_fs, in_size);

            RF_MATH.CreateMultitone (i_utp, harm_set.Slice(0, bins_mtone), false, 0);
            RF_MATH.CreateMultitone (q_utp, harm_set.Slice(0, bins_mtone), false, -90);
           
            i_wave.Slice(0,in_size-1) = i_utp;
            i_wave.Slice((int)in_size,in_size*2-1) = i_utp;
            q_wave.Slice((int)in_size*2,in_size*3-1) = q_utp;
            q_wave.Slice((int)in_size*3,in_size*4-1) = q_utp;    
            //apply mag imb:
            i_wave = i_wave/caldata[0];
            //apply phase imb:
            //i_wave = i_wave - q_wave*MATH.Sin(MATH.Rad(caldata[1]));
            //q_wave = q_wave*MATH.Cos(MATH.Rad(caldata[1]));
                       
            RF_MATH.NormalizeToRss(i_wave, q_wave);
            RF.LoadWaveform (awg_wave_ptr, i_wave, q_wave, RF_TONE_1);

            RF.SelectSetup  ( RFSetup1 );
            RF.EnableModulation (RFpin);
         // RF.DisableModulation (RFpin);   
            RF.SetSource(RFpin, 0dBm, rf_freq);

            RF.ConnectAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);  
            //connect same trigger to source and measure:
            RF.ConnectTrigger(RFpin, DSP_TRIGGER_START, "my_sync_ref", DSP_TRIGGER_RISING, RF_MODULATION_I_Q, RF_TONE_1);
     
            RF.SetMeasureUser(RFpin, RF_INCIDENT, 0dBm-6dB, rf_freq, -freq_if, RF_FILTER_LOW_PASS, 40MHz);
            RF.SetDigitizer(RFpin, bb_fs, sz, 40MHz, RF_HIGH_PRECISION, utp_avgs, RF_AVERAGE_UTP, 1, freq_if, RF_IF_FREQUENCY, 0);//RF_LO_FREQUENCY, -freq_if);
            
            RF.ConnectTrigger(RFpin, DSP_TRIGGER_START, "my_sync_ref");


            RF.SelectWaveform(awg_wave_ptr, RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare(); 
            
            RF.StartAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.StartMeasure(RFpin);
            PinM triggerPin("TriggerPin");
            SYS.ConnectSyncRef(triggerPin , "my_sync_ref");
            TIME.Wait(10ms);
            FloatS capture_time(in_size*4*utp_avgs*8/bb_fs);
            SYS.GenerateTrigger(triggerPin);
            TIME.Wait(capture_time);
            
            //readback and process:
            FloatM1D complex_readback(sz*2, 99.9);
            RF.ReadTimeDomain(RFpin, RF_DATA_RAW, complex_readback, UTL_VOID);
            
            //debug - math gives the same results as in Cadence!
            if (false)
            {
                FloatS1D complex_readback_s1d(131072);
                RF_MATH.GetArrayBinaryLegacy("/u/mkutsman/Anadigics/debug_131072.bin",complex_readback_s1d);
                complex_readback = complex_readback_s1d;
            }
            FloatM1D i_cap = complex_readback.Slice(complex_readback.GetSize()/8, 3*complex_readback.GetSize()/8-1);
            FloatM1D q_cap = complex_readback.Slice(complex_readback.GetSize()/8+complex_readback.GetSize()/2, 3*complex_readback.GetSize()/8+complex_readback.GetSize()/2 -1);
           
            FloatM1D cfft_i = MATH.ComplexFFT(i_cap);
            FloatM1D cfft_q = MATH.ComplexFFT(q_cap);
            cfft_i.Slice(0,1) = 0.000000001nV;
            cfft_q.Slice(0,1) = 0.000000001nV;
            
            FloatM1D cdiv = MATH.ComplexDivide(cfft_i, cfft_q);
            FloatM1D mag(in_size), phase(in_size);
            
            RF_MATH.MagPhaseProfile (cdiv, mag , phase, DEG);

            //mag
            caldata.SetValue(0, MATH.Average(mag.Slice(1,bins_mtone-1)));  //avg mag imb
            //phase
            FloatM1D best_fit_phase = MATH.BestFitLine(phase.Slice(0,bins_mtone/4-1));
            caldata.SetValue(1, -best_fit_phase[0]);  //avg phase imb
            //time skew:
            IntS SMOOTH_WIDTH = 1024;
            FloatS1D smoother(SMOOTH_WIDTH, 1.0/SMOOTH_WIDTH);       
            FloatM1D phased = phase.Slice(0,bins_mtone-1);
            FloatM1D phase_correction = MATH.FirFilter(phased, smoother);
            VP.PickElements(phase_correction, SMOOTH_WIDTH-1, 1, bins_mtone-1, phased, 0, 1, bins_mtone);       
            FloatM1D c = MATH.Rad(phased.Slice(1,bins_mtone-1)) - MATH.Rad(phased.Slice(0,bins_mtone-2));    
            static FloatS dpi(MATH.Rad(FloatS(180.0)));
            c= c/double((bb_fs/in_size)*2.0*dpi );
            caldata.SetValue(2, MATH.Average(c.Slice(1,bins_mtone-1-SMOOTH_WIDTH-2) ) );
       
            //clean up
            RF.DisconnectTrigger(RFpin,DSP_TRIGGER_START);
            RF.DisconnectTrigger(RFpin, DSP_TRIGGER_START,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.StopAWG(RFpin,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisableModulation(RFpin);
        } //end if (!SYS.TesterSimulated())
    } //end of Calibrate_IQ_Skew_inc()

    void        Calibrate_IQ_Static_inc_MK      (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata)
    {   //JK method rewritten by MK: multisite in Unison over incident path:
            //	DECLARE RF SETUPS ONCE FOR ALL LOADED SITES:    
        static BoolS firstRun = true;
        static StringS  RFSetup1 = "deskewCal_inc_mk";
        static StringS  awg_wave_ptr = "AWG_MTONE"+swg_lpf.GetText();
        
        static FloatS bb_fs     = 246MHz;
        static IntS   utp_avgs  = 256;//512;//32;
        if (!SYS.TesterSimulated())
        {
            PinM RFpin("RF_GEN");
            if (firstRun) 
            {
                SitesContext cxt(LOADED_SITES_TYPE);   
                RF.DefineSetup  ( RFSetup1, RFpin,  RF_SOURCE_MOD, RF_GEN_PER_PORT );
  
                RF.DefineSetup  ( RFSetup1, RFpin, RF_MEASURE );

                RF.ResolveSetup ( RFSetup1 );
                RF.SelectSetup  ( RFSetup1 );
                
                firstRun = false;
            } //end if first_run
            
            //define awg waveforms:
            RF.DefineWaveform(awg_wave_ptr, RFpin, bb_fs, swg_lpf, RF_MODULATION_I_Q, RF_TONE_1);
            //create and load awg iq 90deg outaphase multitone waveforms required for filter check test:
            static IntS   sz = 32768*2;

            static FloatM1D i_wave(sz,0), q_wave(sz,0);
            static FloatS1D i_utp(sz/4), q_utp(sz/4);
            static FloatS1D harm_set(sz/4,0);
            static IntS in_size = harm_set.GetSize();
            static FloatS freq_if   = 41MHz + 82MHz/sz;
//freq_if.Print();
            VP.GenerateRamp(0,1,harm_set,1,in_size);
            FloatS bandwidth_mtone(bb_fs/3-82MHz/sz);//34MHz
            if (swg_lpf < 16MHz)
            {
                bandwidth_mtone = 10MHz;
            }
            if (swg_lpf > 80MHz)
            {
                bandwidth_mtone = 160MHz;
            }
            IntS bins_mtone = RF_MATH.ComputeBinNumber( bandwidth_mtone/2., bb_fs, in_size);

            RF_MATH.CreateMultitone (i_utp, harm_set.Slice(0, bins_mtone), false, 0);
            RF_MATH.CreateMultitone (q_utp, harm_set.Slice(0, bins_mtone), false, -90);
            
//                //debug:
//                FloatS1D mod_ary(i_utp.GetSize());
//                IntS bin = RF_MATH.ComputeBinNumber(freq_if, bb_fs, i_utp.GetSize());
//                RF_MATH.ModulateOntoCarrier(i_utp, i_utp,mod_ary,bin,0);
//                FloatS1D dbm_ary = RF_MATH.ConvertTOdBm(mod_ary);
           
            i_wave.Slice(0,in_size-1) = i_utp;
            i_wave.Slice((int)in_size,in_size*2-1) = i_utp;
            q_wave.Slice((int)in_size*2,in_size*3-1) = q_utp;
            q_wave.Slice((int)in_size*3,in_size*4-1) = q_utp; 
            //apply mag imb:
            i_wave = i_wave/caldata[0];
            RF_MATH.NormalizeToRss(i_wave, q_wave);
            RF.LoadWaveform (awg_wave_ptr, i_wave, q_wave, RF_TONE_1);

            RF.SelectSetup  ( RFSetup1 );
            RF.EnableModulation (RFpin);
            RF.SetSource(RFpin, 0dBm, rf_freq);

            RF.ConnectAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);  
            //connect same trigger to source and measure:
            RF.ConnectTrigger(RFpin, DSP_TRIGGER_START, "my_sync_ref", DSP_TRIGGER_RISING, RF_MODULATION_I_Q, RF_TONE_1);
     
            RF.SetMeasureUser(RFpin, RF_INCIDENT, -3dBm, rf_freq, -freq_if, RF_FILTER_LOW_PASS, bb_fs);
            RF.SetDigitizer(RFpin, bb_fs, sz, bb_fs, RF_HIGH_PRECISION, utp_avgs, RF_AVERAGE_UTP,1, false);//, 1, freq_if, RF_IF_FREQUENCY, 0);//RF_LO_FREQUENCY, -freq_if);
            
            RF.ConnectTrigger(RFpin, DSP_TRIGGER_START, "my_sync_ref"); 


            RF.SelectWaveform(awg_wave_ptr, RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare(); 
            
            RF.StartAWG (RFpin, RF_MODULATION_I_Q, RF_TONE_1);
            RF.StartMeasure(RFpin);
            PinM triggerPin("TriggerPin");
            SYS.ConnectSyncRef(triggerPin , "my_sync_ref");
            TIME.Wait(10ms);
            FloatS capture_time(in_size*4*utp_avgs*8/bb_fs);
            SYS.GenerateTrigger(triggerPin);
            TIME.Wait(capture_time);
            
            //readback and process:
            FloatM1D simple_readback(sz, 99.9);
            //FloatM1D complex_readback(sz*2, 99.9);
            RF.ReadTimeDomain(RFpin, RF_DATA_RAW, simple_readback, UTL_VOID);
            //RF.ReadTimeDomain(RFpin, RF_DATA_CALIBRATED, simple_readback, UTL_VOID);
            
            FloatM1D i_cap = simple_readback.Slice(simple_readback.GetSize()/8, 3*simple_readback.GetSize()/8-1);
            FloatM1D q_cap = simple_readback.Slice(simple_readback.GetSize()/8+simple_readback.GetSize()/2, 3*simple_readback.GetSize()/8+simple_readback.GetSize()/2 -1);
           
            //RF_MATH.DownconvertToBaseband(i_cap,
           
            FloatM1D cfft_i = MATH.FFT(i_cap);
            FloatM1D cfft_q = MATH.FFT(q_cap);
            cfft_i.Slice(0,1) = 0.000000001nV;
            cfft_q.Slice(0,1) = 0.000000001nV;
            
            FloatM1D cdiv_ = MATH.ComplexDivide(cfft_i, cfft_q);
            IntS carrier_bin = RF_MATH.ComputeBinNumber(freq_if, bb_fs, cdiv_.GetSize());
            FloatM1D cdiv = cdiv_.Slice(carrier_bin*2+2,cdiv_.GetSize()-1) *(-1.0);
            //VP.Reverse(cdiv,1,cdiv.GetSize()-1);
            
            FloatM1D mag(in_size), phase(in_size);
            
            RF_MATH.MagPhaseProfile (cdiv, mag , phase, DEG);

            //mag
            caldata.SetValue(0, MATH.Average(mag.Slice(1,bins_mtone-1)));  //avg mag imb
// PLOT.Basic      ( __func__   , "mag"      , "mag"       , mag                          );  
// PLOT.Basic      ( __func__   , "mag"      , "mag_r"     , mag.Slice(1,bins_mtone-1)    );  
 
            //phase
            FloatM1D    best_fit_phase = MATH.BestFitLine(phase.Slice(0,bins_mtone/4-1));
            caldata.SetValue(1, -best_fit_phase[0]);  //avg phase imb !!!! NOT AVERAGED
//caldata.SetValue(1, -MATH.Average(best_fit_phase));  //avg phase imb
 
// PLOT.Basic      ( __func__   , "best_fit_phase"      , "best_fit_phase"     , best_fit_phase               );  
// PLOT.Basic      ( __func__   , "best_fit_phase"      , "best_fit_phase_r"   , phase.Slice(0,bins_mtone/4-1));  

            //time skew:
            IntS SMOOTH_WIDTH = 1024;
            if (swg_lpf < 16MHz)
                SMOOTH_WIDTH=64;
            FloatS1D smoother(SMOOTH_WIDTH, 1.0/SMOOTH_WIDTH);       
            FloatM1D phased = phase.Slice(0,bins_mtone-1);
            FloatM1D phase_correction = MATH.FirFilter(phased, smoother);
            VP.PickElements(phase_correction, SMOOTH_WIDTH-1, 1, bins_mtone-1, phased, 0, 1, bins_mtone);       
            FloatM1D c = MATH.Rad(phased.Slice(1,bins_mtone-1)) - MATH.Rad(phased.Slice(0,bins_mtone-2));    
            static FloatS dpi(MATH.Rad(FloatS(180.0)));
            c= c/ double((bb_fs/in_size)*2.0*dpi );
            caldata.SetValue(2, MATH.Average(c.Slice(1,bins_mtone-1-SMOOTH_WIDTH-2) ) );
//PLOT.Basic      ( __func__   , "c"      , "c"       , c                                      );  
//PLOT.Basic      ( __func__   , "c"      , "c_r"     , c.Slice(1,bins_mtone-1-SMOOTH_WIDTH-2) );  
       
            //clean up
            RF.DisconnectTrigger(RFpin,DSP_TRIGGER_START);
            RF.DisconnectTrigger(RFpin, DSP_TRIGGER_START,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.StopAWG(RFpin,  RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisableModulation(RFpin);
        } //end if (!SYS.TesterSimulated())
    } //end of Calibrate_IQ_Static_inc_MK()


