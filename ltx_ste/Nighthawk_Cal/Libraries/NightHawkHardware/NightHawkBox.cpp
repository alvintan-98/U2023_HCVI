#include "NightHawkBox.h"

RfNh RFNH;

RfNh::RfNh()
{
    AWG.Initialize();
    FEM.Initialize();
    SRC.Initialize();
    SYNTH.Initialize();
      
           
    rxcaltable.clear();
    useNominalRxCalfactors.clear();
      
    useNominalRxCalfactors.resize(RFNH_PORTS);
    rxcaltable.resize(RFNH_PORTS);
  
    srcCalfactorsLoaded = false;
   
          
    LoadCalfactors();
     
    rxDsaCache = 31.75;
    ifDsaCache  = 31.75;
      
          
    srcFreqCache = 0Hz;
    srcGainPathCache = NH_THRU_THRU;
    dsa1Cache = 0.0;
    dsa2Cache = 0.0;
    dsa3Cache = 0.0;
    

} 
RfNh::~RfNh()
{
 

}
void RfNh::Initialize()
{

    AWG.Initialize();
    DIG.Initialize();
    FEM.Initialize();
    SRC.Initialize();




}
void RfNh::LoadCalfactors()
{
     StringS PartNumber, SerialNumber, Revision;
     RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    
     caltable.ReadFromFile((std::string)("/opt/ltx_nic/calfiles/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
  
    srcCalfactorsLoaded = true;

}

  
void RfNh::SetSource(NhPort port, double CarrierFreq, float dsa1, float dsa2, float dsa3,GainPath path )
{
    double offset = 0.0MHz;
        
    if(CarrierFreq >= 2.1GHz)
    { 
        if(CarrierFreq >= 4.2GHz)
        {
            if((path == NH_THRU_THRU)&&((dsa1+dsa2) > 35.0)  )
            {
                offset = 20MHz;
        
              //  printf("OFFSET!\n");
            }
                 
              
        }else
        {
         
          if((path == NH_THRU_THRU)&&((dsa1+dsa2) > 35.0)  )
          // if((path == NH_THRU_THRU)  )
           // if((path == NH_THRU_THRU)&&((dsa1+dsa2) > 60.0)  )
            {
                offset = 20MHz;
        
               // printf("OFFSET!\n");
            }
        
         
      
        }

    
    }
  // offset = 20MHz;
 //  SRC_FILT_ISOLATE=0xA8A8, SRC_FILT_6GHZ=0xB8B8, SRC_FILT_400MHZ=0xA8EC, SRC_FILT_900MHZ=0xECEC, SRC_FILT_2P5GHZ=0xFCAC, SRC_FILT_105MHZ=0xB8AC};
 
    //Setup the source filter
    SrcFilterPath filterToUse;
    filterToUse = SRC_FILT_6GHZ;
    
    //if(CarrierFreq<=2500MHz)  //Original
   //  if(CarrierFreq<=2600MHz)        //V3 calibration
    if(CarrierFreq<=2700MHz)        //V4 calibration trials
      filterToUse = SRC_FILT_2P5GHZ;
 //
     
   // if(CarrierFreq<920MHz)            //Original
   //  if(CarrierFreq<=930MHz)         //V3 of calibration
    if(CarrierFreq<=1050MHz)         //V4 of calibration trials. Tues Dec24, 2013
        filterToUse = SRC_FILT_900MHZ;
       
    if(CarrierFreq<=440MHz)
        filterToUse = SRC_FILT_400MHZ;
    
    if(CarrierFreq<=110MHz)
        filterToUse = SRC_FILT_105MHZ;
 //filterToUse = SRC_FILT_2P5GHZ;       
    SRC.FilterSelect(filterToUse);
     //SRC.FilterSelect(SRC_FILT_105MHZ);
    
    
    
    FloatS timeUpToSetSource;
    FloatS timeToSetSource;
    timeUpToSetSource = TIME.StopTimer();
    TIME.StartTimer();
    
    double srcFreq = CarrierFreq-offset;
   if (srcFreqCache!=srcFreq)
     {
        SYNTH.ProgramSrc( CarrierFreq-offset, POW_LVL_0 , AUTO_SEL,  true);
        srcFreqCache = srcFreq;   
     }
    timeToSetSource = TIME.StopTimer();
    TIME.StartTimer();
    
   // printf("Up to = %f     Time To  = %f\n", timeUpToSetSource.GetScalarValue(), timeToSetSource.GetScalarValue());
  
    if(path>=srcGainPathCache)   //Program DSA's first if increasing gain
    {
    
      double totalAttenBefore = dsa1Cache+dsa2Cache+dsa3Cache;
      double totalAttenNow = dsa1+dsa2+dsa3;
      
      double dsa1step = dsa1Cache-dsa1;
      double dsa2step = dsa2Cache-dsa2;
      double dsa3step = dsa3Cache-dsa3;
      
      std::vector<double> step;
      std::vector<double> steps;
      steps.push_back(dsa1step);
      steps.push_back(dsa2step);
      steps.push_back(dsa3step);
      step = steps;
      std::sort(steps.begin(), steps.end());
      
     // std::reverse(steps.begin(), steps.end());
      
      std::vector<double>::iterator vit;

#if 0     
      for(int i = 0;i<steps.size();i++)
      {
        printf("step %f  steps %f\n", step[i], steps[i]);
      
      }
#endif      
      
      for(int i = 0 ;i<steps.size();i++)
      {
          vit = std::find(step.begin(), step.end(), steps[i]); 
          
          unsigned dsanum = unsigned(vit-step.begin())+1;
          step[dsanum-1] = 999.99;
          switch(dsanum)
          {
            case(1):
                SRC.SetDSA(SRC_DSA1, dsa1);
//                printf("         @@ Prog DSA1\n");
                break;
            case(2):
                SRC.SetDSA(SRC_DSA2, dsa2);
//                printf("         @@ Prog DSA2\n");
                break;          
            case(3):
                FEM.SetDsa    (port, MSR_DSA_SRC, dsa3);   
//                printf("         @@ Prog DSA3\n");
                break;            
            default:
                FEM.SetDsa    (port, MSR_DSA_SRC, dsa3);    
       
                SRC.SetDSA(SRC_DSA1, dsa1);
                SRC.SetDSA(SRC_DSA2, dsa2);
//                printf("         @@ Prog DSAALL\n");
            
                break;
          
          
          }
        
        
      
      
      }
  
      
       
         
        
        dsa1Cache = dsa1;
        dsa2Cache = dsa2;
        dsa3Cache = dsa3;
    
  //Use thru gain
    if(CarrierFreq > 4.4GHz)
    {
        //GAIN_GAIN, THRU_GAIN, GAIN_THRU, THRU_THRU};
        switch(path)
        {
        case NH_GAIN_GAIN:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_HF, SRC_PA2_HIGH);
 
            break;
        case NH_THRU_GAIN:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_AMP_HF, SRC_PA2_HIGH);

            break;
        case NH_GAIN_THRU:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        case NH_THRU_THRU:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;
        default:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        }
        //NHSRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_HF, SRC_PA2_HIGH);
    } else
    {

        switch(path)
        {
        case NH_GAIN_GAIN:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_LF, SRC_PA2_HIGH);

            break;
        case NH_THRU_GAIN:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_AMP_LF, SRC_PA2_HIGH);

            break;
        case NH_GAIN_THRU:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        case NH_THRU_THRU:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;
        default:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        }

        //   NHSRC.PathSelect ( SRC_P1_AMP, SRC_P2_AMP_LF, SRC_PA2_HIGH);
    }
    
    
    }else
    {
    
        
  //Use thru gain
    if(CarrierFreq > 4.4GHz)
    {
        //GAIN_GAIN, THRU_GAIN, GAIN_THRU, THRU_THRU};
        switch(path)
        {
        case NH_GAIN_GAIN:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_HF, SRC_PA2_HIGH);
 
            break;
        case NH_THRU_GAIN:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_AMP_HF, SRC_PA2_HIGH);

            break;
        case NH_GAIN_THRU:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        case NH_THRU_THRU:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;
        default:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        }
        //NHSRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_HF, SRC_PA2_HIGH);
    } else
    {

        switch(path)
        {
        case NH_GAIN_GAIN:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_AMP_LF, SRC_PA2_HIGH);

            break;
        case NH_THRU_GAIN:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_AMP_LF, SRC_PA2_HIGH);

            break;
        case NH_GAIN_THRU:
            SRC.PathSelect ( SRC_P1_AMP , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        case NH_THRU_THRU:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;
        default:
            SRC.PathSelect ( SRC_P1_THRU , SRC_P2_THRU, SRC_PA2_HIGH);

            break;

        }

        //   NHSRC.PathSelect ( SRC_P1_AMP, SRC_P2_AMP_LF, SRC_PA2_HIGH);
    }
    
        SRC.SetDSA(SRC_DSA1, dsa1);
        SRC.SetDSA(SRC_DSA2, dsa2);
        FEM.SetDsa    (port, MSR_DSA_SRC, dsa3);   //Set FEM dsa to nominal state
    
        dsa1Cache = dsa1;
        dsa2Cache = dsa2;
        dsa3Cache = dsa3;
    
    
    }
    srcGainPathCache = path;
    
      FEM.SetFeMode (port, MSR_FE_SOURCE);
      FEM.SetDsa(port,  MSR_DSA_RX, 31.0);
      FEM.SetDsa(port, MSR_DSA_IF, 31.0);
      FEM.SetPath( port,  BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);




 
    
 //  printf("                                  *->  %f  %f  %f\n", dsa1, dsa2, dsa3);

    SRC.SetBBFilter(true);

    
    AWG.Connect(DAC_SRC);
    
    
    AWG.SetPeakOutputVoltagePoly(DAC_I, 0.5);
    AWG.SetPeakOutputVoltagePoly(DAC_Q, 0.5);
    
#if 0
    AWG.SetPeakOutputVoltage(DAC_I, 0.5);
    AWG.SetPeakOutputVoltage(DAC_Q, 0.5);
#endif


    AWG.SetOffsetVoltage(DAC_I,  0.0);
    AWG.SetOffsetVoltage(DAC_Q,  0.0);

   //AWG.SetStaticOutput(DAC_I, 0.707);  //0.707);
   // AWG.SetStaticOutput(DAC_Q, 0.707);  //0.707);

    AWG.SetStaticOutput(DAC_I_CORR, 0.0);
    AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    AWG.SetFullscaleCode(DAC_I_CORR, 0);
    AWG.SetFullscaleCode(DAC_Q_CORR, 0);


    //NHAWG.SetStaticOutput(DAC_I, 0.0);
    //NHAWG.SetStaticOutput(DAC_Q, 0.0);

    AWG.SetUpconverter(offset, POS_USB);

    AWG.ProgramStaticDCRegisters(DAC_I, 0.707);  //0.707);
    AWG.ProgramStaticDCRegisters(DAC_Q, 0.707);  //0.707);
    
  //  printf("Set Source Time = %f\n", TIME.StopTimer().GetScalarValue());
    
}

void RfNh::SetupReceiver(NhPort port, double CarrierFreq, double IfFreq, GainPath path, double rxdsa, double ifdsa, bool iffilter)
{
    DIG.ConnectToIf();

    MsrFilter filter = MSR_FILTER_BYPASS;
    if(CarrierFreq>1.6GHz)
        filter = MSR_FILTER_1P6;
    if(CarrierFreq>=3.1GHz)
        filter = MSR_FILTER_3P1;


    FEM.SetFeMode (port, MSR_FE_MEASURE);
    
    bool loadifdsa = false;
    bool loadrfdsa = false;
    if(ifDsaCache<=ifdsa)
        FEM.SetDsa    (port, MSR_DSA_IF, ifdsa);
    else
        loadifdsa=true;
    
    if(rxDsaCache<=rxdsa)
        FEM.SetDsa    (port, MSR_DSA_RX,rxdsa);
    else
        loadrfdsa=true;
        
        MsrIfFilter filt;
        
        if(iffilter)
            filt = MSR_IF_FILTER_65MHz;
         else
            filt = MSR_IF_FILTER_200MHz;
 

    switch(path)
    {
    case NH_GAIN_GAIN:
        FEM.SetPath   (port, PATH_ON, filter, PATH_ON, filt);
        break;
    case NH_GAIN_THRU:
        FEM.SetPath   (port, PATH_ON, filter, BYPASS, filt);
        break;
    case NH_THRU_GAIN:
        FEM.SetPath   (port, BYPASS, filter, PATH_ON, filt);
        break;
    case NH_THRU_THRU:
        FEM.SetPath   (port, BYPASS, filter, BYPASS, filt);
        break;
    default:
        break;
    }
    
    if(loadifdsa) FEM.SetDsa    (port, MSR_DSA_IF, ifdsa);
    if(loadrfdsa) FEM.SetDsa    (port, MSR_DSA_RX,rxdsa);
    
    SYNTH.ProgramMsr( CarrierFreq- IfFreq, POW_LVL_3);
    
    rxDsaCache = rxdsa;
    ifDsaCache = ifdsa;


}
 
float RfNh::SetupReceiver(NhPort port, double CarrierFreq, double IfFreq, double expectedLevelDbm, bool iffilter, bool returnCalibrated)
{
    double minIfDsa = 0.0;
    
    if(CarrierFreq<200MHz)
        minIfDsa = 15.0;

    GainPath rxpath = NH_GAIN_GAIN;
    if(expectedLevelDbm >= GG_MIN)
        rxpath = NH_GAIN_GAIN;
    if(expectedLevelDbm >= GT_MIN)
        rxpath = NH_GAIN_THRU;
    if(expectedLevelDbm >= TT_MIN)
        rxpath = NH_THRU_THRU;

    float nominalGain = 0;
    switch(rxpath)
    {
        case NH_GAIN_GAIN:
            nominalGain = nom_rx_gain[FREQINDEX(CarrierFreq)][3];
            // printf("RX Gain Gain\n");
            break;
        case NH_GAIN_THRU:
            nominalGain = nom_rx_gain[FREQINDEX(CarrierFreq)][1];
            // printf("RX  Gain Thru\n");
            break;
        case NH_THRU_GAIN:
            nominalGain = nom_rx_gain[FREQINDEX(CarrierFreq)][2];
         // printf("RX Thru Gain\n");
            break;
        case NH_THRU_THRU:
            nominalGain = nom_rx_gain[FREQINDEX(CarrierFreq)][0];
        // printf("RX Thru Thru\n");
            break;
        default:
            break;

    }
 // printf("Nominal Gain = %f  Expected Level = %f\n", nominalGain, expectedLevelDbm);   
    float attenuation = (expectedLevelDbm + nominalGain) - DIGITIZER_TARGET_LEVEL;
    
    float ifdsa;
    float rxdsa = 0.0;
    if(attenuation>31.0)
    {
          ifdsa = 31.0;
          rxdsa = ceil(attenuation-ifdsa);
    }
    else 
    {
//        if(attenuation<0)
//        {
//            ifdsa = 0.0;
//        }
//        else
//            ifdsa = ceil(attenuation);
            
        //Jan 23, 2013 to account for the FM band
        if(attenuation<minIfDsa)
        {
            ifdsa = minIfDsa;
        }
        else
            ifdsa = ceil(attenuation);
    } 
 
    if(rxdsa > 31.0)
        rxdsa = 31.0;

//   printf("ifdsa = %f\n", ifdsa);
//  printf("rxdsa = %f\n", rxdsa);
    SetupReceiver( port,  CarrierFreq,  IfFreq, rxpath,  rxdsa,  ifdsa, iffilter);

    float nominalCalfactor = (nominalGain - ifdsa - rxdsa)*-1.0;
    
    if (!returnCalibrated)
    {
    
     return(nominalCalfactor);
    
    }
    
   //  printf("Nominal Calfactor  = %f\n", nominalCalfactor);
//    if(useNominalRxCalfactors[FEM.PortToNum(port)-1])   
//    {
  //      printf("Using nominal RX calfactor\n");
     //   return(nominalCalfactor);
//    }
//    else    //Use real calfactors
//    {
//  //  printf("Fem port to num = %u\n", FEM.PortToNum(port));
    int sts;
     float rfcalf = caltable.Receiver[FEM.PortToNum(port)-1].GetCalfactor(CarrierFreq, caltable.Receiver[FEM.PortToNum(port)-1].MakeRxKey(rxpath, rxdsa), sts);
 //      float ifcalf = rxcaltable[FEM.PortToNum(port)-1].GetIfCalfactor(CarrierFreq, MakeIfKey(ifdsa));
       float ifcalf = caltable.Receiver[FEM.PortToNum(port)-1].GetIfCalfactor( caltable.Receiver[FEM.PortToNum(port)-1].MakeIfKey(ifdsa ));
//        
 // printf("Actual Calfactor  = %f\n", rfcalf+ifcalf);
//        
   printf("RF Calfactor = %f    IF Calfactor = %f               %f  %f\n", rfcalf, ifcalf, rxdsa, ifdsa);
//        
          return(rfcalf+ifcalf);
//    

     



//    }

}

double RfNh::SetSourceLevel(std::vector<unsigned> ports, double frequency, std::vector<double> levels)
{

    if(ports.size()!=levels.size())
    {
        fprintf(stderr, "ERROR: Num ports and Num Levels must be the same\n");
        return(0);
    }

   if(!AWG.IsCalibrated())
        AWG.Calibrate();
        
   if(!srcCalfactorsLoaded)
    {
     LoadCalfactors();

  
    }
    

    
    GainPath pathToUse;
    double maxpoutdsa = 10.0;
    
    
 #if 0  //OLD Rev3 
     if(frequency<3.7GHz) 
            {
            //mindsaval = round(freq*-4.52108e-9 + 15.77039 +3);
              maxpoutdsa =   round((pow(frequency/1e6, 5.0)*1.8948e-16) + (powf(frequency/1e6, 4.0)*-2.69697e-12)+(powf(frequency/1e6, 3.0)*1.31706e-8)+(powf(frequency/1e6, 2.0)*-2.63757e-5)+((frequency/1e6)*0.014890935)+17.57245736);
           
           }
           else
           {
                 if((frequency>5.2GHz))  //Commented Fri Mar29, 2013
                    maxpoutdsa = 4.0;
                else 
                    maxpoutdsa = 0.0;
            
           }
#endif
maxpoutdsa = min_dsa1_table[FREQINDEXMINDSA(frequency)];
 

    double averagelevel = 0.0;  //do we want to use median here??
#if 0       //average   
    for(unsigned portidx = 0; portidx<ports.size(); portidx++)
    {
        averagelevel += pow(10.0, levels[portidx]/10.0);

    }
    averagelevel = 10.0 * log10(averagelevel/(double)ports.size());
    sdsds
#elseif 0
    //use midpoint
    std::vector<double> templvls;
    templvls = levels;
sadsdfs
    std::sort(templvls.begin(), templvls.end());
    averagelevel = ((templvls[templvls.size()-1]-templvls[0])/2)+templvls[0];
#else
    //use maximum
    std::vector<double> templvls;
    templvls = levels;
 
    std::sort(templvls.begin(), templvls.end());
    averagelevel =  templvls[templvls.size()-1];

  //  printf("Use Maximum\n");
#endif
    //Set the range based on the average level
    // printf("Avg lvl = %f\n", averagelevel);
    pathToUse = NH_GAIN_GAIN;
    if(averagelevel<=-20.0)
    {
        pathToUse = NH_THRU_GAIN;
        maxpoutdsa = 0.0;
       // printf("NH_THRU_GAIN\n");
    }
    //if(averagelevel<=-50.0)
     if(averagelevel<=-35.0)   //When was this changed??
    {
        pathToUse = NH_THRU_THRU;
        maxpoutdsa = 0.0;
       // printf("NH_THRU_THRU\n");
    }

    unsigned long key = caltable.Source.MakeRangeKey( pathToUse,maxpoutdsa, 0.0);
      printf("Max Pout DSA = %f\n", maxpoutdsa);
    int sts;
    double maxPout = caltable.Source.GetCalfactor(frequency, key, sts);//Max Pout with the nominal DSA3 value
     printf("MaxPout = %f\n", maxPout);
    //GetDsa3Value(frequency, dsavalue);

    double totalAtten = maxPout - averagelevel;

  //   printf("Total Atten = %f\n", totalAtten);
    double dsa1val = 0.0;
    double dsa2val = 0.0;
    if(totalAtten< 0.0) //Less attenuation at dsa3 (We need more signal)
    {
        dsa1val = maxpoutdsa;
        dsa2val = 0.0;

    }
    else
    {
        //else all attenuation
        double attenToUse = round(totalAtten)+maxpoutdsa;  //we are using 1dB steps
  //  printf("Atten To Use = %f\n", attenToUse);


        dsa1val = attenToUse;
        dsa2val = 0.0;
        if(attenToUse >31)
        {

            //attenToUse =floor(totalAtten-31);
            attenToUse =floor(attenToUse-31);
            dsa1val = 31.0;
            dsa2val = attenToUse;
        }

        if(attenToUse > 31)
        {

            dsa2val = 31.0;

        }


    }
    //Lookup calfactor
    double calf  = caltable.Source.GetCalfactor(frequency, srccaltable.MakeRangeKey( pathToUse,dsa1val,dsa2val), sts);
    
    
    for(unsigned portidx=0;portidx<4;portidx++)
        NHMSR.SetDsa(NHMSR.ZeroBasedIndexToPort(portidx), MSR_DSA_SRC , 31.75);
 
    for(unsigned portidx=0; portidx<ports.size(); portidx++)
    {
        double outputdsa = levels[portidx]-calf;

   //  printf("DSA1 = %f  DSA2 = %f  Calf = %f  Output DSA = %f\n", dsa1val, dsa2val, calf, outputdsa);
    int sts;
        unsigned dsa3valuetouse = caltable.Source.GetFeDsaCalfactor(ports[portidx], frequency, outputdsa, sts); //           .GetDsaValue(frequency, outputdsa);
 
        double dd =   ((dsa3valuetouse)*0.25);
  printf("DSA1 = %f  DSA2 = %f  Calf = %f  Output DSA = %f  DSA3 = %f\n", dsa1val, dsa2val, calf, outputdsa, dd);

   //    printf("DSA3 Value Picked = %f\n", dd);

        RFNH.SetSource(NHMSR.IndexToPort(ports[portidx]), frequency,  dsa1val,  dsa2val,  dd,pathToUse );
 #if 0      
        if(portidx==0)
        {
            double atten = caltable.Source.GetFeDsaValue(ports[portidx], frequency, dsa3valuetouse);
            double dsaerror =caltable.Source.GetFeDsaError(ports[portidx], frequency, outputdsa);

            double err = levels[portidx] - calf-(outputdsa+dsaerror);
            printf("Error = %f  %f   %f %f  %f\n", err, dsaerror, atten,outputdsa+dsaerror, outputdsa );
            
             AWG.SetPeakOutputVoltagePoly(DAC_I, 0.5*pow(10, err/20));
    AWG.SetPeakOutputVoltagePoly(DAC_Q, 0.5*pow(10, err/20));
        
        }
#endif

    }

return(calf);

}





