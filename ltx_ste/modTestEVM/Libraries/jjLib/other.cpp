// other treasures
//

#ifndef OTHER_H
 #include "other.h"
#endif  

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <stdio.h>

using namespace std;

/////////////////////////////////////////////////////////////////

void        Wait_ms         (const FloatS&      Time){
// wait for x ms

    TIME.Wait(Time/1000.);

}
/////////////////////////////////////////////////////////////////


Sites       IntToSites      (const int          siteI){

    Sites   TempSites = NO_SITES;        
    if (siteI&  1) {TempSites = TempSites + SITE_1;}
    if (siteI&  2) {TempSites = TempSites + SITE_2;}
    if (siteI&  4) {TempSites = TempSites + SITE_3;}
    if (siteI&  8) {TempSites = TempSites + SITE_4;}
    if (siteI& 16) {TempSites = TempSites + SITE_5;}
    if (siteI& 32) {TempSites = TempSites + SITE_6;}
    if (siteI& 64) {TempSites = TempSites + SITE_7;}
    if (siteI&128) {TempSites = TempSites + SITE_8;}
    if (siteI&256) {TempSites = TempSites + SITE_9;}

    return (TempSites);
}

Sites       IntToSite       (const int          siteI){

    Sites   TempSites = NO_SITES;        
    switch (siteI){
        case (1):   TempSites = SITE_1; break;
        case (2):   TempSites = SITE_2; break;
        case (3):   TempSites = SITE_3; break;
        case (4):   TempSites = SITE_4; break;
        case (5):   TempSites = SITE_5; break;
        case (6):   TempSites = SITE_6; break;
        case (7):   TempSites = SITE_7; break;
        case (8):   TempSites = SITE_8; break;
        default:    cout<<left<< setw(15)<<"MOO IntToSite"; break;
    }
    return (TempSites);
}
StringS     IntToPortS      (const IntS         portI){

    StringS rfpStr;
    UnsignedS portU = portI;
    if  (portI<=9) rfpStr = "RF0"+CONV.UnsignedToString(portU);
    else           rfpStr = "RF" +CONV.UnsignedToString(portU);

    return (rfpStr);
}
StringS     PortToPortS     (const UnsignedS    portI){

    int     nLoadedSites    = LoadedSites.GetNumSites();
    StringS portS;
    
    //portS = "RF_LB_" ;
    
    
    if      (nLoadedSites==1){
        if  (portI<=9) portS = "RF0";
        else           portS = "RF" ;
    }
    
    if  (nLoadedSites==8){
        if  (portI<=9) portS = "PP0";
        else           portS = "PP";
    }
    
    return (portS+CONV.UnsignedToString(portI));
    
}
UnsignedS   GetLbPort       (const UnsignedS    sPort){
    // return partner port of loopbacl load board
    // 1-2,2-1,3-4,4-3...31-31,32-31
        if (sPort % 2) return(sPort + 1);
        else           return(sPort - 1);
        
}
/////////////////////////////////////////////////////////////////

UnsignedS   GetRfAvgN       (const FloatS       rfMsrRng){
            // set avgN depending on rfLevel
            
            if (rfMsrRng > -65dBm)   return( 1) ;
            else {
                UnsignedS avgn = 1 << int((-rfMsrRng-65dBm)/6.);  //avgN = 2^( (-rfLevel-75dBm)/6. )  
                if (avgn>512) avgn = 512;
                return( avgn );           
            }
}

/////////////////////////////////////////////////////////////////

FloatS      FloatMtoFloatS  (const FloatM       floatMv){

        SiteIter    si = ActiveSites.Begin();  // first active site 
        FloatS  fSv = floatMv[*si];
        return ( fSv );

}

FloatM      GetRfCalFactor  (const PinM   MSR) {

        FloatM      rbRfMsrRfGain   ;
        FloatM      rbRfMsrIfGain   ;
        FloatM      rbRfCalF        ;

        // get rf cal factor
        rbRfMsrRfGain   = RF.GetMeasureRFGain  (MSR);
        rbRfMsrIfGain   = RF.GetMeasureIFGain  (MSR);
//        rbRfCalF        = -1.*(rbRfMsrRfGain + rbRfMsrIfGain); //rf32
//      RF.ReadCalFactorsRF ( MSR , rbRfCalF );  // read back rf cal factor

        rbRfCalF        =     (rbRfMsrRfGain + rbRfMsrIfGain); //nh

//        cout<<"rbRfCalF"
//            <<setw(10)<< rbRfMsrRfGain
//            <<setw(10)<< rbRfMsrIfGain
//            <<setw(10)<< rbRfCalF
//            <<endl;
        

        return ( rbRfCalF );

}


void        Print_getRFMsr  (const PinM  &MSR) {       
//---------------------------------------------------------------------------------

    RFMeasureModeM  rbRFMsrMode     = RF.GetMeasureMode                 (MSR);
    RFAverageModeM  rbRFAvgMode     = RF.GetMeasureAverageMode          (MSR);

    FloatM          rbRfMsrLvl      = RF.GetMeasureLevel                (MSR);
    FloatM          rbRfMsrLvlOffset= RF.GetMeasureLevelOffset          (MSR);
    FloatM          rbRfMsrFreq     = RF.GetMeasureFrequency            (MSR);
    FloatM          rbRfMsrLOFtrq   = RF.GetMeasureLOFrequency          (MSR);
    FloatM          rbRfMsrLOOffset = RF.GetMeasureLOOffset             (MSR);


    RFFilterTypeM   rfRfMsrFiltType = RF.GetMeasureFilterType           (MSR); 
    FloatM          rbRfMsrFilFreq  = RF.GetMeasureFilterFrequency      (MSR);


  //rf msr ------------------------------------
cout<<"******************************************************************************"<<endl
    <<"rfMsrPin\t\t\t"          << MSR                      <<endl

  //  <<"CurrentSetup\t\t\t"      << RF.GetCurrentSetup ()    <<endl
    <<"ResourceMode\t\t\t"      << RF.GetResourceMode (MSR) <<endl
    <<"SetupMode\t\t\t"         << RF.GetSetupMode    (MSR) <<endl
    <<"MeasureMode\t\t\t"       << RF.GetMeasureMode  (MSR) <<endl
    <<"AverageMode\t\t\t"       << RF.GetMeasureAverageMode  (MSR) <<endl
    <<"AverageMode\t\t\t"       << rbRFAvgMode.GetEnumName() <<endl

<<endl;



        IO.Print(IO.Stdout, "rbRfMsrLvl         %15.3f dBm\t" , rbRfMsrLvl );
        IO.Print(IO.Stdout, "rbRfMsrFreq        %15.6f MHz\n" , rbRfMsrFreq/1.0MHz );
        IO.Print(IO.Stdout, "rbRfMsrLvlOffset   %15.3f dB \t" , rbRfMsrLvlOffset );
        IO.Print(IO.Stdout, "rbRfMsrLOFreq      %15.6f MHz\n" , rbRfMsrLOFtrq/1.0MHz );

        IO.Print(IO.Stdout, "\t\t\t\t\t");
        IO.Print(IO.Stdout, "rbRfMsrLOOffset    %15.6f MHz\n" , rbRfMsrLOOffset/1.0MHz );

        cout<<"------------------------------------------------------------------------------"<<endl;
        cout<<  rfRfMsrFiltType<<"\t";
        IO.Print(IO.Stdout, "rbRfMsrFilFreq     %15.6f MHz\n" , rbRfMsrFilFreq/1.0MHz );

    FloatM          rbRfMsrDipFreq  = RF.GetMeasureDiplexerFrequency    (MSR);
    FloatM          rbRfMsrBW       = RF.GetMeasureOccupiedBandwidth    (MSR);
        IO.Print(IO.Stdout, "rbRfMsrDipFreq     %15.6f MHz\t" , rbRfMsrDipFreq/1.0MHz );
        IO.Print(IO.Stdout, "rbRfMsrBW          %15.6f MHz\n" , rbRfMsrBW/1.0MHz );

    FloatM          rbRfMsrRfGain      = RF.GetMeasureRFGain              (MSR);
    FloatM          rbRfMsrIfGain      = RF.GetMeasureIFGain              (MSR);
        IO.Print(IO.Stdout, "rbRfMsrRfGain      %15.3f dB\t" , rbRfMsrRfGain );
        IO.Print(IO.Stdout, "rbRfMsrIfGain      %15.3f dB\n" , rbRfMsrIfGain );

    UnsignedM       rbRfMsrHarmN     = RF.GetMeasureHarmonic             (MSR);
        IO.Print(IO.Stdout, "rbRfMsrHarmN %9d\n" , rbRfMsrHarmN );
        
    FloatS          rbRfTimeout     = RF.GetTimeout                     ();
    FloatM          rbRfInvMsrVal   = RF.GetInvalidMeasureValue         (MSR);
        IO.Print(IO.Stdout, "rbRfTimeout        %15.3f ms \t" ,rbRfTimeout*1000. );
        IO.Print(IO.Stdout, "rbRfInvMsrVal      %15.3f dBm\n" ,rbRfInvMsrVal );

  // dsp -------------------------------
        cout<<"------------------------------------------------------------------------------"<<endl;
    FloatM          rbRfMsrFs       = RF.GetMeasureSampleRate           (MSR);
    FloatM          rbRfMsrFres     = RF.GetMeasureResolutionBandwidth  (MSR);
        IO.Print(IO.Stdout, "rbRfMsrFs          %15.6f MHz\t" , rbRfMsrFs/1.0MHz );
        IO.Print(IO.Stdout, "rbRfMsrFres        %15.3f kHz\n" , rbRfMsrFres/1.0kHz );

    UnsignedM       rbRfMsrAvgN     = RF.GetMeasureAverages             (MSR);
    UnsignedM       rbRfMsrN        = RF.GetMeasureSamples              (MSR);
    UnsignedM       rbRfMsrM        = RF.GetMeasureBin                  (MSR);
        IO.Print(IO.Stdout, "rbRfMsrM    %9d  " , rbRfMsrM );
        IO.Print(IO.Stdout, "rbRfMsrN    %9d  " , rbRfMsrN );
        IO.Print(IO.Stdout, "rbRfMsrAvgN %9d\n" , rbRfMsrAvgN );

    FloatM          rbRfDigCarr     = RF.GetDigitizerCarrier            (MSR);
    FloatM          rbRfDigIFFreq   = RF.GetDigitizerIFFrequency        (MSR);
    FloatM          rbRfDigLOFreq   = RF.GetDigitizerLOFrequency        (MSR);
    FloatM          rbRfDigConvRate = RF.GetDigitizerConverterRate      (MSR);
    FloatM          rbRfDigFilFreq  = RF.GetDigitizerFilterFrequency    (MSR);    
        IO.Print(IO.Stdout, "rbRfDigCarr        %15.6f MHz\n" , rbRfDigCarr/1.0MHz );
        IO.Print(IO.Stdout, "rbRfDigIFFreq      %15.6f MHz\n" , rbRfDigIFFreq/1.0MHz );
        IO.Print(IO.Stdout, "rbRfDigLOFreq      %15.6f MHz\n" , rbRfDigLOFreq/1.0MHz );
        IO.Print(IO.Stdout, "rbRfDigConvRate    %15.6f MHz\n" , rbRfDigConvRate/1.0MHz );
        IO.Print(IO.Stdout, "rbRfDigFilFreq     %15.6f MHz\n" , rbRfDigFilFreq/1.0MHz );

    UnsignedM       rbRfDigDecRatio = RF.GetDigitizerDecimationRatio    (MSR);
    UnsignedM       rbRfDigLoops    = RF.GetDigitizerLoops              (MSR);
        IO.Print(IO.Stdout, "rbRfDigDecRatio    %9d  " , rbRfDigDecRatio );
        IO.Print(IO.Stdout, "rbRfDigLoops       %9d\n" , rbRfDigLoops );

    RFPrecisionM    rfRfDigPrecision= RF.GetDigitizerPrecision          (MSR); 
        cout<<  rfRfDigPrecision<<"\n";

  // noise ----------------------------------
        cout<<"------------------------------------------------------------------------------"<<endl;
    FloatM          rbRfNoiseDutGain = RF.GetMeasureNoiseDUTGain         (MSR);
    FloatM          rbRfNoiseSrcFreq = RF.GetMeasureNoiseSourceFrequency (MSR);

        IO.Print(IO.Stdout, "rbRfNoiseDutGain    %15.3f dB \t" , rbRfNoiseDutGain );
        IO.Print(IO.Stdout, "rbRfNoiseSrcFreq    %15.6f MHz\n" , rbRfNoiseSrcFreq/1.0MHz );

  // vector ----------------------------------
        cout<<"------------------------------------------------------------------------------"<<endl;
    RFSequenceModeM    rfRfSeqMode   = RF.GetMeasureSequenceMode         (MSR); 
        cout<<  rfRfSeqMode<<"\n";

    FloatM          rbRfMsrVecWait  = RF.GetMeasureVectorWait            (MSR);
        IO.Print(IO.Stdout, "rbRfMsrVecWait    %15.3f ms\n" , rbRfMsrVecWait*1000. );
        cout<<"------------------------------------------------------------------------------"<<endl;

//cout<<"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"<<endl;
cout<<""<<endl;

}












/////////////////////////////////////////////////////////////////

void        simp_plot_mk    (const BasicVar &myvar, const StringS &varname, const PLOT_DISPLAY_TYPE plot_type){

  // workspace, plot persistance aids
  if (RunTime.GetStorageData(varname).GetSize() < 30 )
    {
      RunTime.GetStorageData(varname).Resize(30);
      RunTime.GetStorageData(varname)[0] = IntS(-1);    // workspace    PlotWS      myws
      RunTime.GetStorageData(varname)[1] = IntS(-1);    // plot         DataPlot    myplot  
      RunTime.GetStorageData(varname)[2] = IntS(-1);    // not used
      RunTime.GetStorageData(varname)[3] = IntS(-1);
      RunTime.GetStorageData(varname)[4] = IntS(-1);
      RunTime.GetStorageData(varname)[5] = IntS(-1);
    }

//--------------------------------------------
   
  PlotWS myws;  // create seed workspace
   
  // create and or reuse workspace
  int ws_handle = RunTime.GetStorageData(varname)[0].GetIntS();    
  if ( ws_handle > -1 )
    {
      myws = PlotWS::Find(ws_handle);  // find the existing ws and make it our own
    }
   
  if (!myws.IsShownAsTab()) // we created the ws, capture its handle for
    {                         // subsequent runs
      ws_handle = myws.GetWorkspaceHandle();
      RunTime.GetStorageData(varname)[0] = IntS(ws_handle);
    }

//--------------------------------------------  
  DataPlot myplot; // create seed plot
   
  int plot_handle = RunTime.GetStorageData(varname)[1].GetIntS();
  if (plot_handle > -1 ) // create and or reuse plot
    {
      myplot = DataPlot::Find(plot_handle);
    }

  if (!myplot.IsInFinder())  // its empty, install configuration
  { 
    /*if  ((plot_type == PAIRS_PLUSES_PLOT) or (plot_type == PAIRS_CIRCLES_PLOT) or (plot_type == PAIRS_LINE_PLOT) )
    {
      PlotAxisConfig    xa( PLOT_AXIS_LINEAR, PLOT_AUTO_SCALE );
      xa.SetTicks(8,4);
      myplot.ConfigureAxis(X_PLOT_AXIS, 0, xa);
      
      PlotAxisConfig    ya( PLOT_AXIS_LINEAR, PLOT_AUTO_SCALE );
      ya.SetTicks(8,4);
      myplot.ConfigureAxis(Y_PLOT_AXIS, 0, ya);   
    }
    else
    {        
      // Configure the plot
      PlotAxisConfig    xa( PLOT_AXIS_INDEX, PLOT_SCALE_ON_FIRST );
      xa.SetTicks(8,4);
      myplot.ConfigureAxis(X_PLOT_AXIS, 0, xa);
      
      PlotAxisConfig    ya( PLOT_AXIS_LINEAR, PLOT_SCALE_ON_FIRST );
      ya.SetTicks(8,4);
      myplot.ConfigureAxis(Y_PLOT_AXIS, 0, ya);      
    }//end if  (plot_type ==  */
    
     //after UOPSB.WW20111007:
      PlotAxisConfig    xa(PLOT_SCALE_ON_FIRST );
      xa.SetTicks(8,4);
      myplot.ConfigureAxis  (X_PLOT_AXIS, 0, xa);
      
      PlotAxisConfig    ya(PLOT_SCALE_ON_FIRST );
      ya.SetTicks(8,4);
      myplot.ConfigureAxis  (Y_PLOT_AXIS, 0, ya); 
     
    myplot.AddToFinder  (varname);    // make it show up in the filmstrip
    myws.AddPlot        (myplot);     // add plot to workspace
    
    // capture plot handle for subsequent runs
    plot_handle = myplot.GetPlotHandle();
    RunTime.GetStorageData(varname)[1] = IntS(plot_handle);    
  }//end if (!myplot.IsInFinder()) 


  if ( plot_handle > -1 )  // always add data
    {
      // Configure the data
      myplot.SetData        ( varname, myvar );
      myplot.ConfigureData  ( varname, PlotDataConfig (plot_type) );      
    }

  if (ws_handle > -1 && !myws.IsShownAsTab() )
    {
      myws.SetAsTab(varname); // make a plotter tab in the TestTool
    }
     
  myws.SelectWorkspaceTab();  // make this tab visible
}

/////////////////////////////////////////////////////////////////

void        TimeToDbm       (const FloatM1D &timeMSa, FloatM1D &dbmMSa,  int filterN){
//-----------------------------------------------------------------------------------------
//   10.0*log(v_rms*v_rms/50.0)+30.0
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_pk *v_pk *10.0)
//or 20.0*log(v_pk * sqr(10.0))

    dbmMSa = MATH.PowerFFT(timeMSa);
    
    if (filterN>1){       
        if (filterN%2 == 0) filterN++; //make it odd
                      
        FloatM1D fW ( filterN , 1.0);
        FloatM1D tW = MATH.FirFilterOpen (dbmMSa , fW);     // filter pwr array   

        int timeSize   = timeMSa.GetSize();

        dbmMSa.Slice (0,timeSize/2) =  tW.Slice (filterN/2 , timeSize/2 + filterN/2);    
        dbmMSa.Slice (0,filterN/2)  =  dbmMSa [filterN/2 +1];
        dbmMSa.Slice (timeSize/2 - filterN/2, timeSize/2)  =  dbmMSa [timeSize/2 - filterN/2 -1];   

//cout
//    <<right<<setw(FW)<< 0                   <<right<<setw(FW)<< timeSize/2
//    <<right<<setw(FW)<< filterN/2           <<right<<setw(FW)<< timeSize/2 + filterN/2
//    <<right<<setw(FW)<< timeMSa.GetSize()   <<right<<setw(FW)<< filterN
//    <<right<<setw(FW)<< tW.GetSize()        <<right<<setw(FW)<< dbmMSa.GetSize()
//<<endl;    
    
    }
    dbmMSa       = MATH.Log( dbmMSa *10.0 +1fV) *10.0 ; // convert to dbm

}
void        TimeToDbm       (const FloatS1D &time_a , FloatS1D &dbm_a ,  int filterN){
//-----------------------------------------------------------------------------------------
//   10.0*log(v_rms*v_rms/50.0)+30.0
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_pk *v_pk *10.0)
//or 20.0*log(v_pk * sqr(10.0))

    dbm_a = MATH.PowerFFT(time_a);
    
    if (filterN>1){       
        if (filterN%2 == 0) filterN++; //make it odd
                      
        FloatS1D fW ( filterN , 1.0);
        FloatS1D tW = MATH.FirFilterOpen (dbm_a , fW);     // filter pwr array   

        int timeSize   = time_a.GetSize();

        dbm_a.Slice (0,timeSize/2) =  tW.Slice (filterN/2 , timeSize/2 + filterN/2);    
        dbm_a.Slice (0,filterN/2)  =  dbm_a [filterN/2 +1];
        dbm_a.Slice (timeSize/2 - filterN/2, timeSize/2)  =  dbm_a [timeSize/2 - filterN/2 -1];   

//cout <<right
//    <<setw(FW)<< 0                   <<setw(FW)<< timeSize/2
//    <<setw(FW)<< filterN/2           <<setw(FW)<< timeSize/2 + filterN/2
//    <<setw(FW)<< time_a.GetSize()    <<setw(FW)<< filterN
//    <<setw(FW)<< tW.GetSize()        <<setw(FW)<< dbm_a.GetSize()
//<<endl;    
    
    }
    dbm_a       = MATH.Log( dbm_a *10.0 + 1fV) *10.0 ; // convert to dbm

}


void        TimeToDbmComplex(const FloatM1D &timeMSa, FloatM1D &dbmMSa,  int filterN){
//-----------------------------------------------------------------------------------------
//   10.0*log(v_rms*v_rms/50.0)+30.0
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_pk *v_pk *10.0)
//or 20.0*log(v_pk * sqr(10.0))

    if(dbmMSa.GetSize() != timeMSa.GetSize()/2)
        dbmMSa.Resize(timeMSa.GetSize()/2);

    FloatM1D    tempMSa( timeMSa.GetSize()/2 );
    tempMSa = MATH.ComplexPowerFFT(timeMSa);

    // shift spectrum
    VP.PickElements (tempMSa, tempMSa.GetSize()/2, 1, tempMSa.GetSize()-1, dbmMSa , 0,1, tempMSa.GetSize());

//dbmMSa    = 1.0;; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
    if (filterN>1){       
//        if (filterN%2 == 0) filterN++; //make it odd
        if (filterN%2 != 0) filterN++; //make it even
                      
        FloatM1D fW ( filterN , 1.0);
//        FloatM1D tW = MATH.FirFilterOpen (dbmMSa , fW );     // filter pwr array   
        FloatM1D tW = MATH.FirFilter (dbmMSa , fW);     // filter pwr array   

        int timeSize   = timeMSa.GetSize();
//dbmMSa    = 0.0;; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

        VP.Pick( tW , filterN/2, 1,  dbmMSa, filterN/2, 1 , timeSize/2-filterN);
 
        FloatM   fv ;
        FloatM1D za ( filterN/2) ;
        
        fv = dbmMSa [filterN/2];
        za = fv;
        VP.Pick( za ,         0, 1,  dbmMSa, 0        , 1 , filterN/2);
        
        fv = dbmMSa [timeSize/2-1-filterN/2];
        za = fv;      
        VP.Pick( za ,         0, 1,  dbmMSa, timeSize/2-filterN/2, 1 , filterN/2);

//        VP.Pick(Array1,Start1,Incr1, Array2, Start2, Incr2, Len);
//        dbmMSa.Slice (0,timeSize/2) =  tW.Slice (filterN/2 , timeSize/2 + filterN/2);    
//        dbmMSa.Slice (0,filterN/2)  =  dbmMSa [filterN/2 +1];
//        dbmMSa.Slice (timeSize/2 - filterN/2, timeSize/2)  =  dbmMSa [timeSize/2 - filterN/2 -1];   

//        dbm_a   [1:size/2+1] = t_w [ filter_n/2 + 1 : filter_n/2 + size/2+1 ]
//        dbm_a   [1                  :filter_n/2 + 1]              = 0.
//        dbm_a   [size/2+1-filter_n/2:size/2+1]  = 0.




//UnsignedS FW = 10;
//cout
//    <<"aaa"
//    <<right<<setw(FW)<< dbmMSa.GetSize()
//    <<right<<setw(FW)<< tW.GetSize()
//    <<right<<setw(FW)<< filterN/2
//    <<right<<setw(FW)<< filterN/2 + timeSize/2
//    <<right<<setw(FW)<< timeSize/2-filterN/2
//<<endl;    
//cout
//    <<"MMMM"
//    <<right<<setw(FW)<< 0                   <<right<<setw(FW)<< timeSize/2
//    <<right<<setw(FW)<< filterN/2           <<right<<setw(FW)<< timeSize/2 + filterN/2
//    <<right<<setw(FW)<< timeMSa.GetSize()   <<right<<setw(FW)<< filterN
//    <<right<<setw(FW)<< tW.GetSize()        <<right<<setw(FW)<< dbmMSa.GetSize()
//<<endl;    
     
    }
    dbmMSa       = MATH.Log( dbmMSa *10.0 ) *10.0 ; // convert to dbm

}

void        TimeToPwrComplex(const FloatM1D &timeMSa, FloatM1D &pwrMSa){
//-----------------------------------------------------------------------------------------
// converts complex time array to pwr array and shifta the spectrum

    if(pwrMSa.GetSize() != timeMSa.GetSize()/2)
       pwrMSa.Resize      (timeMSa.GetSize()/2);

    FloatM1D    tempMSa( timeMSa.GetSize()/2 );
    tempMSa = MATH.ComplexPowerFFT(timeMSa);

    // shift spectrum
    VP.PickElements (tempMSa, tempMSa.GetSize()/2, 1, tempMSa.GetSize()-1, pwrMSa , 0,1, tempMSa.GetSize());

}



void        PwrToDbm        (const FloatM1D &pwrMSa , FloatM1D &dbmMSa,  int filterN){
//-----------------------------------------------------------------------------------------
//   10.0*log(v_rms*v_rms/50.0)+30.0
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_rms*v_rms*20.0)
//or 10.0*log(v_pk *v_pk *10.0)
//or 20.0*log(v_pk * sqr(10.0))

//    pwrMSa = MATH.PowerFFT(timeMSa);

dbmMSa = pwrMSa;
    
    if (filterN>1){       
        if (filterN%2 == 0) filterN++; //make it odd
                      
        FloatM1D fW ( filterN , 1.0);
        FloatM1D tW = MATH.FirFilterOpen (dbmMSa , fW);     // filter pwr array   

        int timeSize   = (dbmMSa.GetSize() -1 ) *2;

        dbmMSa.Slice (0,timeSize/2) =  tW.Slice (filterN/2 , timeSize/2 + filterN/2);    
        dbmMSa.Slice (0,filterN/2)  =  dbmMSa [filterN/2 +1];
        dbmMSa.Slice (timeSize/2 - filterN/2, timeSize/2)  =  dbmMSa [timeSize/2 - filterN/2 -1];   

//cout
//    <<right<<setw(FW)<< 0                   <<right<<setw(FW)<< timeSize/2
//    <<right<<setw(FW)<< filterN/2           <<right<<setw(FW)<< timeSize/2 + filterN/2
//    <<right<<setw(FW)<< timeMSa.GetSize()   <<right<<setw(FW)<< filterN
//    <<right<<setw(FW)<< tW.GetSize()        <<right<<setw(FW)<< dbmMSa.GetSize()
//<<endl;    
    
    }
    dbmMSa       = MATH.Log( dbmMSa *10.0 ) *10.0 ; // convert to dbm

}




/////////////////////////////////////////////////////////////////
void        Scale_XsinX     (FloatS1D &I_array, FloatS1D &Q_array){ 
//-----------------------------------------------------------------------------------------------------
        FloatS  RFMATH_PI = MATH.Rad(FloatS(180.0));
        int     harm;
        FloatS  x;
        int     in_size;

        in_size     = I_array.GetSize();
        I_array     = MATH.FFT(I_array);
        Q_array     = MATH.FFT(Q_array);
        
        for (harm = 1; harm < in_size/2-1; harm++) {
                x = RFMATH_PI*harm/in_size;
                I_array[2*harm  ] = x/MATH.Sin(x) * I_array[2*harm  ];              
                I_array[2*harm+1] = x/MATH.Sin(x) * I_array[2*harm+1];                
                Q_array[2*harm  ] = x/MATH.Sin(x) * Q_array[2*harm  ];              
                Q_array[2*harm+1] = x/MATH.Sin(x) * Q_array[2*harm+1];              
        }
        I_array = MATH.InverseFFT(I_array);
        Q_array = MATH.InverseFFT(Q_array);

}





FloatM1D    ShiftSpectrum   (const FloatM1D &complexMSa){
//-----------------------------------------------------------------------------------------
// shifts complex spectrum to center it 

    FloatM1D    shiftedMSa( complexMSa.GetSize());

    // shift spectrum
    VP.PickElements (complexMSa, complexMSa.GetSize()/2, 1, complexMSa.GetSize()-1, shiftedMSa , 0,1, complexMSa.GetSize());
    return (shiftedMSa);

}




void        SortWave        (const FloatM1D &inWaveMSa,  UnsignedS m,  UnsignedS n, FloatM1D &outWaveMSa){
// resample inWaveMSa into primitive wave outWaveMSa
    SiteIter     si = LoadedSites.Begin();  // first loaded site
    UnsignedS   i;
    UnsignedS   j   = 0;
    UnsignedS   m1  = 0;
//--------- find sort step ---------------------

    while (j != 1){
        j = j + m;   
        if (m1 >  n) cout<<     "m and n are not relatively prime -- from SortWave";
        if (j  >= n)  j=j-n;
        m1=m1+1;
//        cout
//            <<setw(FW)<<j
//            <<setw(FW)<<m
//            <<setw(FW)<<m1
//            <<endl;       
    }

//    j  = 0
//    m1 = 0
//    while j<>1 do
//        j = j+m
//        if m1 > n then
//            println(stdout,"m and n are not relatively prime -- from Sort_wave")
//            return
//        end_if
//        if j >= n then
//            j = j - n
//        end_if
//        m1 = m1 +1
//    end_while

//--------- sort ---------------------
    outWaveMSa.Resize(n);

    j = 0;
    for (i = 0; i < n; ++i){
        outWaveMSa[*si][i]  =   inWaveMSa[*si][j];
        j = j + m1;   
        if (j  > n)  j=j-n;
    }

//    j = 1
//    for i = 1 to n  do
//        out_wave[i] = in_wave[j]
//        j = j + m1
//        if j > n then
//            j = j - n
//        end_if
//    end_for
//
//
//end_body
//

}


FloatS      CalcPAR         (const FloatS1D &i_ary, const FloatS1D &q_ary ){
// calc peak to average in db
    FloatS      peak_to_avg;
    UnsignedS   Num_point = i_ary.GetSize();
    FloatS1D    complex_iq  ( Num_point*2);
    FloatS1D    mgsq_ary    ( Num_point);
    
    VP.Pick (i_ary      , 0, 1, complex_iq, 0, 2, Num_point);
    VP.Pick (q_ary      , 0, 1, complex_iq, 1, 2, Num_point);
    VP.Mgsq (complex_iq ,    1, mgsq_ary  ,    0, Num_point);

    peak_to_avg = 10.0*MATH.Log(MATH.Max ( mgsq_ary ) / MATH.Average(mgsq_ary));
    
    return (peak_to_avg);
}


/////////////////////////////////////////////////////////////////

UnsignedS   IsOdd           (const UnsignedS sPort){
    // return 1 if odd, 0 if even
        if (sPort % 2) return(1);
        else           return(0);      
}
UnsignedS   IsEven          (const UnsignedS sPort){
    // return 0 if odd, 1 if even
        if (sPort % 2) return(0);
        else           return(1);    
}

FloatS      MSEfficiency    (const FloatS testTimeSS , const FloatS testTimeMS , const UnsignedS   nSitesMS){

    if  (nSitesMS   <  1)             { cout<<"nSitesMS   must be >0 "<< nSitesMS   <<endl            ;  return (  0.0);}
    if  (nSitesMS   == 1)             {                                                               ;  return (100.0);} // single site efficiency is 100%
    if  (testTimeSS <= 0.)            { cout<<"testTimeSS must be >0 "<< testTimeSS <<endl            ;  return (  0.0);}
    if  (testTimeSS >= testTimeMS)    { cout<<"testTimeMS must be > testTimeSS "<< testTimeMS <<endl  ;  return (  0.0);}
    
    FloatS  mse;
    FloatS  nsites = nSitesMS;
    mse = 100.0 * (1.0 - (testTimeMS - testTimeSS)/ (( nsites -1.0)*testTimeSS) );
    return (mse);
}



/////////////////////////////////////////////////////////////////

void        CalcStats       (const  FloatS1D &in_a , FloatS1D  &stat_a){


    FloatS  avgS           = MATH.Average  (in_a);
    FloatS  stdS           = MATH.Sigma    (in_a);
    FloatS  minS           = MATH.Min      (in_a);
    FloatS  maxS           = MATH.Max      (in_a);

//    UnsignedS    size    = stat_a.GetSize();
    
        stat_a  [0] = avgS;
        stat_a  [1] = stdS;
        stat_a  [2] = minS;
        stat_a  [3] = maxS;
        stat_a  [4] = maxS-minS;

//    cout<< "in_a   CalcStats    = " << in_a     <<endl;
//    cout<< "stat_a CalcStats    = " << stat_a   <<endl<<endl;

}

void        CalcStats       (const  FloatM1D &in_a , FloatM1D  &stat_a){


    FloatM  avgM           = MATH.Average  (in_a);
    FloatM  stdM           = MATH.Sigma    (in_a);
    FloatM  minM           = MATH.Min      (in_a);
    FloatM  maxM           = MATH.Max      (in_a);

//    UnsignedS    size    = stat_a.GetSize();
    
        stat_a.SetValue (0 , avgM) ;
        stat_a.SetValue (1 , stdM);
        stat_a.SetValue (2 , minM);
        stat_a.SetValue (3 , maxM);
        stat_a.SetValue (4 , maxM-minM);

//    cout<< "in_a   CalcStats    = " << in_a     <<endl;
//    cout<< "stat_a CalcStats    = " << stat_a   <<endl<<endl;

}






void        PrintStats      (const  StringS  &inStr, BoolS printHeader, const  FloatS1D &in_a , FloatS1D  &stat_a ){

    unsigned    FW      = 10;   // field width for cout
    unsigned    HW      = 20;   // header field width for cout

    if (printHeader){
        StringS t_str  = "------------------------";
        
        cout    <<setw(HW)<< t_str << "--------------------------------------------------"  << endl;
        cout    <<setw(HW)<< ""    << "       avg       std       min       max       rng"  << endl;
        cout    <<setw(HW)<< t_str << "--------------------------------------------------"  << endl;
      
    }

    CalcStats       (in_a , stat_a);

    cout    <<setw(HW)<<left<< inStr <<right
            <<setw(FW)<< stat_a [0]
            <<setw(FW)<< stat_a [1]
            <<setw(FW)<< stat_a [2]
            <<setw(FW)<< stat_a [3]
            <<setw(FW)<< stat_a [4]
    << endl;

}
void        PrintStats      (const  StringS  &inStr, BoolS printHeader, const  FloatM1D &in_a , FloatM1D  &stat_a ){

    unsigned    FW      = 10;   // field width for cout
    unsigned    HW      = 20;   // header field width for cout

    if (printHeader){
        StringS t_str  = "------------------------";
        
        cout    <<setw(HW)<< t_str << "--------------------------------------------------"  << endl;
        cout    <<setw(HW)<< ""    << "       avg       std       min       max       rng"  << endl;
        cout    <<setw(HW)<< t_str << "--------------------------------------------------"  << endl;
      
    }
        
    CalcStats       (in_a , stat_a);

    SiteIter    si = LoadedSites.Begin();  // first loaded site
    for (si = LoadedSites.Begin(); !si.End(); ++si)    {
    }
    
        cout    <<setw(HW)<<left<< inStr <<right
                <<setw(FW)<< stat_a [0]
                <<setw(FW)<< stat_a [1]
                <<setw(FW)<< stat_a [2]
                <<setw(FW)<< stat_a [3]
                <<setw(FW)<< stat_a [4]
        << endl;

}



/////////////////////////////////////////////////////////////////

void        Bit2Word        (const  UnsignedS1D &bit_a , UnsignedS1D &word_a , UnsignedS nBits){
//-------------------------------------------------------------------------------------------
//-- This procedure will convert an array of bits to an array of words 
//-- The modulo of the word array is passed as "bits" parameter
//-------------------------------------------------------------------------------------------
    unsigned    FW      = 10;   // field width for cout


UnsignedS  i,j,k, size;

word_a  = 0;
k       = 0;
size    = bit_a.GetSize();
size = size -1;

for ( j = 0 ; j < (size) ; j = j + nBits){
    for (i=0 ; i<nBits ; ++i){
    
cout    <<right
        <<setw(FW)<< i
        <<setw(FW)<< j
        <<setw(FW)<< k
        <<setw(FW)<< word_a[k]
        <<setw(FW)<< bit_a [j]
<< endl;


//        word_a[k] += bit_a [j+i] * (2
//        word_array [k] = word_array [k] + bit_array[j+i]*(2^( n_bits -i))
//        -- println(stdout,k,word_array[k],bit_array[j+i])

    }

cout<< endl;

    ++k;
}

//procedure Bit_to_word ( bit_array  , word_array , n_bits ) 
//-------------------------------------------------------------------------------------------
//-- This procedure will convert an array of bits to an array of words 
//-- The modulo of the word array is passed as "bits" parameter
//-------------------------------------------------------------------------------------------
//
//in      integer     : bit_array[?]
//out     integer     : word_array[?]
//in      integer     : n_bits
//
//local
//    integer : i,j,k, size
//end_local
//
//body
//
//word_array=0
//k=1
//for j=0 to size-1 by n_bits do
//    for i=1 to n_bits do
//        word_array [k] = word_array [k] + bit_array[j+i]*(2^( n_bits -i))
//        -- println(stdout,k,word_array[k],bit_array[j+i])
//    end_for
//    k=k+1
//end_for
//
//size=size/ n_bits
//
//end_body






}
void        Word2Bit        (const  UnsignedS1D &word_a , UnsignedS1D &bit_a , UnsignedS nBits){
//-------------------------------------------------------------------------------------------
//-- This procedure will convert an array of words to an array of bits 
//-- The MSB of the first word array element will be the first bit of the bit array
//-- The modulo of the word array is passed in as "bits" parameter
//-- The "size" parameter indicates the size of the word array. It gets modified
//-- by the procedure to the size of the bit array
//-------------------------------------------------------------------------------------------
    unsigned    FW      = 10;   // field width for cout

UnsignedS  i,j,k, size;

bit_a   = 0;
k       = 0;
size    = word_a.GetSize();
size    = size -1;

for ( i = 0 ; i < (size) ; ++i){
    for (j=1 ; j<nBits ; ++j){
 
 //            bit_array [ n_bits *i+j] = (word_array[i+1] & 2^( n_bits -j))/2^( n_bits -j)

        cout    <<right
                <<setw(FW)<< i
                <<setw(FW)<< j
                <<setw(FW)<< k
                <<setw(FW)<< word_a[k]
                <<setw(FW)<< bit_a [j]
        << endl;
    }
}

//procedure Word_to_bit ( word_array , n_bits , bit_array  ) 
//
//in      integer     : word_array    [?]
//out     integer     : bit_array     [?]
//in      integer     : n_bits
//
//local
//    integer     : i , j , size
//end_local
//
//body
//
//    size = dimsize ( word_array , 1 )
//
//    for i=0 to size-1 do
//        for j=1 to n_bits do
//            bit_array [ n_bits *i+j] = (word_array[i+1] & 2^( n_bits -j))/2^( n_bits -j)
//        end_for
//    end_for
//
//    size = size * n_bits
//
//end_body
//


}
void        BrakeHere       (const  BoolS  enableBreak){

    if (enableBreak){
        int returnval = system("xmessage -buttons OK BREAKPOINT\n");
//        int returnval = system("gdialog  --title BREAKPOINT  --msgbox  moo");
    }
    
}
/////////////////////////////////////////////////////////////////



/////////////////////////////////////////////////
float       byteswapper_float   (float  data){
    union {
        float f_data;
        unsigned char MyByte[sizeof(float)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return(outdata.f_data);

}
double      byteswapper_double  (double data){
    union {
        double f_data;
        unsigned char MyByte[sizeof(double)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[7] = indata.MyByte[0];
    outdata.MyByte[6] = indata.MyByte[1];
    outdata.MyByte[5] = indata.MyByte[2];
    outdata.MyByte[4] = indata.MyByte[3];
    outdata.MyByte[3] = indata.MyByte[4];
    outdata.MyByte[2] = indata.MyByte[5];
    outdata.MyByte[1] = indata.MyByte[6];
    outdata.MyByte[0] = indata.MyByte[7];
    return(outdata.f_data);

}





int         WriteArray          (const StringS& file_path, const FloatS1D& data, const FileFormat& data_format){
// -----------------------------------------------------------------------------------------------------------------------

    IntS    status = O_STS_OK;
    
    if(data_format != ASC) {

        std::string     filestring  = (std::string) file_path;
        FILE            *thefile    = NULL;
                        thefile     = fopen (filestring.c_str(), "wb");

        if(!thefile) {fprintf ( stderr, "ERROR! Unable To Open File %s\n", filestring.c_str() );    return  (O_FILE_READ_ERROR);}

        unsigned long   data_size = data.GetSize();
        unsigned long   idx       = 0;
        float           temp , tempswap;
        double          tempd, tempswapd;

        switch(data_format) {
        case(BES):  //Cadence
            for(idx=0; idx<data_size; idx++) {
                temp        = (float)data[idx];
                tempswap    = byteswapper_float (temp);
                fwrite  (&tempswap, 1, sizeof(tempswap), thefile);
            }
            break;
        case(LED):
            for(idx=0; idx<data_size; idx++) {
                tempd       = data[idx];
                fwrite  (&tempd   , 1, sizeof(tempd)  , thefile);
            }
            break;
        case(BED):      //BigEndianDouble
            for(idx=0; idx<data_size; idx++) {
                tempd       =  data[idx];
                tempswapd   = byteswapper_double(tempd);
                fwrite  (&tempswapd, 1, sizeof(tempswapd), thefile);
            }
            break;
        default:
            break;
        }

        fclose(thefile);

         StringS     message = "# O'K -- Wrote data to  BINARY file "+ file_path;
         message.Print();

    } else   //Do the ascii case
    {




    }

    return(O_STS_OK);
}

int         GetArray            (const StringS& file_path, FloatS1D& data, const FileFormat& data_format){
    IntS status = O_STS_OK;
    if(data_format != ASC)
    {
        IntS FileHandle = IO.Open (file_path, "r");
        if(FileHandle==0)
        {
            std::string filename;
            filename = (std::string)file_path;
            fprintf(stderr, "ERROR! Unable To Open File %s\n", filename.c_str());
            return(O_FILE_READ_ERROR);
        }
        ConvertFromS conversion_type = NO_CONVERT;

        switch(data_format)
        {
        case(BES):                      //BigEndianSingle
            conversion_type = BIG_ENDIAN_FLOAT;
            break;
        case(LED):       //LittleEndianDouble
            conversion_type = NO_CONVERT;
            break;
        case(BED):      //BigEndianDouble
            conversion_type = BIG_ENDIAN_DOUBLE;
            break;
        default:
            conversion_type = NO_CONVERT;
            break;
        }


        status = IO.Read (FileHandle, data, conversion_type);
        IO.Close(FileHandle);
    } else   //Do the ascii case
    {




    }



    return(O_STS_OK);
}



StringS     ToStringS           (const StringS formatStr, const FloatM floatMv){

//    int     nSites    = LoadedSites.GetNumSites();
//    int     nSites    = ActiveSites.GetNumSites();
    StringS outStr;
    
//    IO.Print(outStr,"%10.3f",evmZigbee); 
    IO.Print(outStr,formatStr,floatMv); 
    return (outStr);
    
}


void        GetActiveSiteVector (vector<int> &activeSiteVector) {

    // create vector that contains list of active sites
//    std::vector<IntS>   activeSiteVector;
    for (SiteIter si = ActiveSites.Begin() ; !si.End(); ++si){
        IntS    siteNum = IntS(si.GetValue());
        activeSiteVector.push_back  (siteNum); 
    }

//    std::cout<< "activeSiteVector = ";   
//    for (int i=0; i<activeSiteVector.size(); ++i) {std::cout<< " " << activeSiteVector [i];}
//    std::cout  <<endl;
    
//    return (activeSiteVector);

}
UnsignedM   GetChannel          (PinM Pin , IntM eraseSize){
    // get channel number from pin the hard way!

    SitesContext cxt (LOADED_SITES_TYPE);
    
    StringM     srcChanStr;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {srcChanStr[*si] = Pin.GetChannelName(*si);}
    srcChanStr.Erase(0,eraseSize);
    
    UnsignedM   srcChan;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {srcChan[*si] = UnsignedS (srcChanStr [*si] );}

    return (srcChan);
}





BoolS       IsValidNhFreq       (FloatS rfFreq){

    if  (   
            ((rfFreq>=   76MHz) &&  (rfFreq<=  110MHz)) ||
            ((rfFreq>=  300MHz) &&  (rfFreq<=  440MHz)) ||
            ((rfFreq>=  470MHz) &&  (rfFreq<=  930MHz)) ||
            ((rfFreq>= 1200MHz) &&  (rfFreq<= 1600MHz)) ||
            ((rfFreq>= 2100MHz) &&  (rfFreq<= 2550MHz)) ||
            ((rfFreq>= 4200MHz) &&  (rfFreq<= 6000MHz))    
        )
        { return(1);}   //     valid NH freq
    else{ return(0);}   // not valid NH freq
    
    
}




/////////////////////////////////////////////////////////////////



FloatM      CalcPAE             (FloatM measuredPwrIn, FloatM measuredPwrOut, FloatM measudredItotal, FloatM supplyV){
//----------------------------------------------------------------------------------------------------------------

    FloatM  rfPwr_mW        = MATH.Pow(10.0, measuredPwrOut/10.0) - MATH.Pow(10.0, measuredPwrIn/10.0 );
    FloatM  dcPwr_mW        = measudredItotal*supplyV *1000.;
    FloatM  measudredPAE    = rfPwr_mW/dcPwr_mW *100.;

    return(measudredPAE);
}

FloatM      CalcPAE             (FloatM measuredPwrIn, FloatM measuredPwrOut, FloatM measudredDCpwr){
//----------------------------------------------------------------------------------------------------------------

    FloatM  rfPwr_mW        = MATH.Pow(10.0, measuredPwrOut/10.0) - MATH.Pow(10.0, measuredPwrIn/10.0 );
    FloatM  dcPwr_mW        = measudredDCpwr *1000.;
    FloatM  measudredPAE    = rfPwr_mW/dcPwr_mW *100.;

    return(measudredPAE);
}


