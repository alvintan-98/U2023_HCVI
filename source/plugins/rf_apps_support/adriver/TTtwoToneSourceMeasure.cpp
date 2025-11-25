
// Not currently used, according to Bill Corley

///////////////////////////////////////////////////////////////////
//Name:          
//Purpose:        
//Author:        
//Copyright:      
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
// 
///////////////////////////////////////////////////////////////////

#include "include/rfAppsSupport.h"
#include "TTIQModulatorCalV3.h"
#include "Unison.h"
using namespace std;
using namespace LTXC;

std::map< StringS , ttDataStructx > ttData ;
FloatS msrRate;
FloatM1D spectAry;
FloatM1D capAry;
FloatS fourierFreq = 100.0e+3 ;
IntS digN;
RFFilterTypeS rfFilter;
IP3_EXTENDED_RESULTS ip3ExtendedResults;
BoolS useVsa = false;
StringS sitesAtInit;
/////////////////////////////////////////////////////////////
//
//
/////////////////////////////////////////////////////////////
TwoToneSourceMeasure::TwoToneSourceMeasure()
{

    
}
TwoToneSourceMeasure::~TwoToneSourceMeasure()
{
 
    
}
IP3_RESULTS TwoToneSourceMeasure::SourceAndMeasureTwoTone ( PinM srcPin , PinM msrPin , FloatS rfFreq , FloatS toneLevel , FloatS msrLevel , FloatS toneSpacing , BoolS splitMode )
    {
    IntS i;
    IP3_RESULTS ip3results ;
    FloatS srcRate = 250 MHz; //ttData.srcRate;
//    FloatS msrRate = RunTime.TestForLicenseFeature("HBF400")//ttData.srcRate;
    FloatS DIG_IF = 20000;
//    IntS digN = msrRate / fourierFreq;
    IntS decRatio = 2;
    IntS averages = 510;
//    FloatM1D CapAry ( digN * 2 );
//    FloatM1D spectAry ( digN * 2 );
    IntS offsetBins = digN * 2 * toneSpacing / msrRate;
    StringS strToneSpacing = CONV.IntToString ( int ( toneSpacing / fourierFreq ) );
    StringS strRfFreq = CONV.IntToString ( int ( rfFreq / fourierFreq ) );
    SiteIter si;
    StringM CalIDString;
    IntM portNumM = IQCX.GetChanNum (srcPin);
    for ( si = ActiveSites.Begin ( ) ; !si.End ( ) ; ++si )
        {
        IntS portNum = portNumM [ *si ];
        CalIDString [ *si ] = "TT_" + portNum.GetText ( ) + "_" + strToneSpacing;
        }
    StringS IDString = "TT_" + srcPin.GetText ( ) + "_" + strToneSpacing + "_" + strRfFreq;
    FloatS srcFiltFreq = 100 MHz; //ttData.srcFiltFreq;
    FloatS srcLevel = toneLevel + 6.0206 dB + IQCX.GetSwgCableLoss ( toneSpacing );  // + peak to rms of waveform;
    UnsignedS gcf = IQCX.GreatestCommonFactor ( UnsignedS ( int ( toneSpacing ) ) , UnsignedS ( int ( srcRate ) ) );
    UnsignedS toneBin = toneSpacing / gcf;
    UnsignedS blockSz = srcRate / gcf;
    for ( i = 1 ; i < 9 ; i *= 2 )
        if ( ( ( i * blockSz ) % 8 ) == 0 ) break ;
    toneBin *= i;
    blockSz *= i;
    UnsignedS aryOffset = blockSz * int ( ( srcLevel - TT_SRC_MINIMUM ) / TT_CAL_INCREMENT );
    FloatM1D iAry ( blockSz * TT_CAL_LEVELS );
    FloatM1D qAry ( blockSz * TT_CAL_LEVELS );
//    ttData.clear ( );
    StringM1D loadedWaveforms = RF.GetWaveforms ( srcPin );
    StringS waveName = IDString + "_" + aryOffset.GetText( );
    StringS rfSetup;
    if( BuildRfSetupId ( srcPin , msrPin , "b" , rfSetup ) )
        {
        SitesContext		cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( rfSetup , srcPin, RF_SOURCE_MOD , splitMode ?  RF_GEN_SPLIT : RF_GEN_PER_PORT );
        RF.DefineSetup  ( rfSetup , msrPin , RF_MEASURE );	
        RF.ResolveSetup ( rfSetup );
        }
		RF.SelectSetup      ( rfSetup );
    RF.SetPathMode      ( msrPin , RF_PATH_NORMAL );
    RF.SetMeasureUser   ( msrPin , msrPin == srcPin ? RF_INCIDENT : RF_SCALAR , msrLevel + 6 , rfFreq - DIG_IF, 0.0  , rfFilter, 100 MHz, 100 MHz , RF_PERFORMANCE_HIGH_LINEARITY      );
    RF.SetDigitizer     ( msrPin , msrRate  , 2 , 4000  , DSPFilterTypeS ( DSP_FILTER_BYPASS ) , 150 MHz , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , DIG_IF , RF_IF_FREQUENCY , 0.0 , false , false );  
//    RFTRIG.ExecBeforeMeasurePrepare ( MSR );
    RF.Prepare ();
//    RFTRIG.ExecAfterMeasurePrepare ( MSR );
    FloatM1D testAry ( blockSz );
    FloatM1D aI ( blockSz );
    FloatM1D aQ ( blockSz );
    BoolS firstSite = true;
    if ( splitMode )
        for ( si = ActiveSites.Begin ( ) ; !si.End( ) ; ++si )
            {
            if ( ttData.find ( waveName + portNumM [ *si ].GetText ( ) ) == ttData.end ( ) )
                {
                if ( firstSite )
                    {
                    IQCX.ReadWaveErrorFile_TwoTone_General ( srcPin , CalIDString , iAry , qAry , rfFreq , toneSpacing , srcLevel , srcFiltFreq , srcRate , msrRate , splitMode );
                    ttData [ waveName + portNumM [ *si ].GetText ( ) ];
                    firstSite = false;
                    }
                RF.DefineWaveform   ( waveName + portNumM [ *si ].GetText ( ) , srcPin , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
                aI = iAry [ *si ].Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) );
                aQ = qAry [ *si ].Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) );
                RF.LoadWaveform     ( waveName + portNumM [ *si ].GetText ( ) , aI , aQ , RF_TONE_1 );
//                RF.LoadWaveform     ( waveName + portNumM [ *si ].GetText ( ) , iAry [ *si ].Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , qAry [ *si ].Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , RF_TONE_1 );
                testAry = iAry [ *si ].Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) );
                }
            RF.EnableModulation ( srcPin );
            RF.SetSource        ( srcPin , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_LINEARITY );
            RF.ConnectAWG       ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
            RF.SelectWaveform   ( waveName + portNumM [ *si ].GetText ( ) , srcPin , RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare ();
            RF.StartAWG ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
            TIME.Wait ( 0.002 );
            RF.StartMeasure     ( msrPin );
            RF.Wait             ( msrPin );
            RF.ReadTimeDomain   ( msrPin , RF_DATA_CALIBRATED , capAry , UTL_VOID );
            spectAry [ *si ] = MATH.ComplexFFT ( capAry [ *si ] );
            }
    else
        {
        if ( ttData.find ( waveName ) == ttData.end ( ) )
            {
            IQCX.ReadWaveErrorFile_TwoTone_General ( srcPin , CalIDString , iAry , qAry , rfFreq , toneSpacing , srcLevel , srcFiltFreq , srcRate , msrRate , splitMode );
            RF.DefineWaveform   ( waveName , srcPin , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
            RF.LoadWaveform     ( waveName , iAry.Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , qAry.Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , RF_TONE_1 );
            ttData [ waveName ];
            testAry = iAry.Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) );
            }
        RF.EnableModulation ( srcPin );
        RF.SetSource        ( srcPin , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_LINEARITY );
        RF.ConnectAWG       ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        RF.SelectWaveform   ( waveName , srcPin , RF_MODULATION_I_Q, RF_TONE_1);
        RF.Prepare ();
        RF.StartAWG ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        TIME.Wait ( 0.002 );
        RF.StartMeasure     ( msrPin );
        RF.Wait             ( msrPin );
        RF.ReadTimeDomain   ( msrPin , RF_DATA_CALIBRATED , capAry , UTL_VOID );
        spectAry = MATH.ComplexFFT ( capAry );
        }
    spectAry = 20 * MATH.Log ( MATH.Abs ( spectAry ) + 1e-18 ) + 10;
    ip3results = CalculateIP3 ( spectAry , offsetBins );       
    return ( ip3results );
    }

BoolS TwoToneSourceMeasure::SetTwoToneSource ( PinM srcPin , FloatS rfFreq , FloatM toneLevel , FloatS toneSpacing , BoolS splitMode ) //, RfTriggerSource triggerSource = NO_RF_TRIGGER_SOURCE)
    {   
//    VSA.HW.SetSourceSplitMode   ( splitMode ); 
//    VSA.HW.SetSourceRangingMode ( RF_RANGE_HIGH_LINEARITY );
//    VSA.HW.SetMeasureRangingMode( RF_RANGE_HIGH_LINEARITY );
//    VSA.HW.SetSourcePowerMode   ( RF_POWER_PEAK );
    StringS currentSites;
    for ( SiteIter si = ActiveSites.Begin ( ) ; !si.End ( ) ; ++si )
        currentSites = IQCX.SiteToString ( si ) ;
    StringS rfSetup;
    if( BuildRfSetupId ( srcPin , srcPin , "s" , rfSetup ) )
        {
        SitesContext		cxt(LOADED_SITES_TYPE);
        RF.DefineSetup  ( rfSetup , srcPin, RF_SOURCE_MOD , splitMode ?  RF_GEN_SPLIT : RF_GEN_PER_PORT );
      //  RF.DefineSetup  ( rfSetup , msrPin , RF_MEASURE );	
        RF.ResolveSetup ( rfSetup );
        }
		RF.SelectSetup      ( rfSetup );   IntS i;
    StringS strToneSpacing = CONV.IntToString ( int ( toneSpacing / 100000 ) );
    StringS strRfFreq = CONV.IntToString ( int ( rfFreq / 1000000 ) );
    SiteIter si;
    StringM CalIDString;
    for ( si = ActiveSites.Begin ( ) ; !si.End ( ) ; ++si )
        {

        IntM portNumM = IQCX.GetChanNum (srcPin);
        IntS portNum = portNumM [ *si ];
        CalIDString [ *si ] = "TT_" + portNum.GetText ( ) + "_" + strToneSpacing;
        }

    StringS IDString = "TT_" + srcPin.GetText ( ) + "_" + strToneSpacing + "_" + strRfFreq;
    FloatS srcRate = 250 MHz; //ttData.srcRate;
//    FloatS msrRate = 400 MHz; //ttData.srcRate;
    FloatS srcFiltFreq = 100 MHz; //ttData.srcFiltFreq;
    FloatS toneOffset = 6.0206 dB + IQCX.GetSwgCableLoss ( toneSpacing );
    FloatS ttToneMin = IQCX.GetTtToneMinimum (  );
    FloatM srcLevel = toneLevel + toneOffset;  // + peak to rms of waveform;
    UnsignedS gcf = IQCX.GreatestCommonFactor ( UnsignedS ( int ( toneSpacing ) ) , UnsignedS ( int ( srcRate ) ) );
    UnsignedS toneBin = toneSpacing / gcf;
    UnsignedS blockSz = srcRate / gcf;
    for ( i = 1 ; i < 9 ; i *= 2 )
        if ( ( ( i * blockSz ) % 8 ) == 0 ) break ;
    toneBin *= i;
    blockSz *= i;
    UnsignedM aryOffset = ( ( toneLevel - ttToneMin ) / TT_CAL_INCREMENT );
    FloatM1D iAry ( blockSz );
    FloatM1D qAry ( blockSz );
//    ttData.clear ( );
    Sites aSites = ActiveSites;
    StringS siteStr;
    for ( SiteIter si = ActiveSites.Begin ( ) ; !si.End ( ) ; ++si )
        siteStr +=  "_" + CONV.IntToString ( IQCX.SiteToInteger ( si ) );
    StringS waveName = IDString + "_" + aryOffset.GetText( ) + siteStr;
    if ( useVsa )   
        {
        BoolS loadWaveform = false;
        if ( ttData.find ( waveName ) == ttData.end ( ) )
            {
            IQCX.ReadWaveErrorFile_TwoTone_General ( srcPin , CalIDString , iAry , qAry , rfFreq , toneSpacing , srcLevel , srcFiltFreq , srcRate , msrRate , splitMode );
            ttData [ waveName ] ;
            loadWaveform = true;
            }
//        VSA.HW.SourceWaveform ( srcPin , waveName , rfFreq , srcLevel , iAry.Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , qAry.Slice ( int ( aryOffset ) , int ( aryOffset + blockSz - 1 ) ) , srcRate , srcFiltFreq , loadWaveform , triggerSource , 0 );
        }
    else
        {    
        if ( ttData.find ( waveName ) == ttData.end ( ) )
            {
            IQCX.ReadWaveErrorFile_TwoTone_General ( srcPin , CalIDString , iAry , qAry , rfFreq , toneSpacing , srcLevel , srcFiltFreq , srcRate , msrRate , aryOffset , splitMode );
            RF.DefineWaveform   ( waveName , srcPin , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
            RF.LoadWaveform     ( waveName , iAry , qAry , RF_TONE_1 );
            ttData [ waveName ] ;
            }
        RF.SelectWaveform   ( waveName , srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        RF.EnableModulation ( srcPin );
        RF.SetSource        ( srcPin , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_LINEARITY );
        RF.Prepare          ( );
        RF.ConnectAWG       ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        RF.StartAWG         ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        //cout << IDString << "   " << aryOffset << "   " << blockSz << "   " << srcLevel << endl;
//        loadedWaveforms = RF.GetWaveforms ( srcPin );
//        for ( IntS i = 0 ; i < loadedWaveforms.GetSize ( ) ; ++i )
//            {
//            cout << i <<".\t " << loadedWaveforms [ i ] << endl;
//            }
        }
    return ( true );
    }
    
IP3_RESULTS TwoToneSourceMeasure::MeasureIP3 ( PinM SRC , PinM MSR , FloatM toneLevel , FloatS toneSpacing , FloatS rfFreq , const FloatS measureWait ) //, RfTriggerSource triggerSource = NO_RF_TRIGGER_SOURCE)
    {
    StringS rfSetup;
   if( BuildRfSetupId ( MSR , MSR , "m" , rfSetup ) )
        {
        SitesContext		cxt(LOADED_SITES_TYPE);
     //   RF.DefineSetup  ( rfSetup , srcPin, RF_SOURCE_MOD , splitMode ?  RF_GEN_SPLIT : RF_GEN_PER_PORT );
        RF.DefineSetup  ( rfSetup , MSR , RF_MEASURE );	
        RF.ResolveSetup ( rfSetup );
        }
		RF.SelectSetup      ( rfSetup );
    IntS i;
    IP3_RESULTS ip3results;
    FloatS DIG_IF = 20000;
//    FloatM1D CapAry ( digN * 2 );
    IntS decRatio = 2;
    IntS averages = 510;
    IntS offsetBins = digN * 2 * toneSpacing / msrRate;
    if ( useVsa )
        {
//        VSA.HW.MeasureSetup ( MSR , toneLevel + 9 , rfFreq , - DIG_IF , msrRate / 2.0 , digN , averages , 150MHz , DSPFilterTypeS ( DSP_FILTER_BYPASS ) , 100MHz , DIG_IF , triggerSource);
//        VSA.HW.PrintHardwareSetup();
//        TIME.Wait ( 0.02 );
//        VSA.HW.StartMeasure     (  );
//        VSA.HW.WaitForMeasure   ( 5.0 );
//        capAry = VSA.HW.GetMeasureTimeDomain( true );
        }
    else
        {
        RF.SetPathMode      ( MSR , RF_PATH_NORMAL );
        RF.SetMeasureUser   ( MSR , MSR == SRC ? RF_INCIDENT : RF_SCALAR  , toneLevel + 6 , rfFreq - DIG_IF , 0.0  , rfFilter, 100 MHz, 100 MHz , RF_PERFORMANCE_HIGH_LINEARITY      );
        RF.SetDigitizer     ( MSR , msrRate  , 2 , digN  , DSPFilterTypeS ( DSP_FILTER_BYPASS ) , 150 MHz , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , DIG_IF , RF_IF_FREQUENCY , 0.0 , false , false );  
//        RFTRIG.ExecBeforeMeasurePrepare ( MSR );
        RF.Prepare ();
//        RFTRIG.ExecAfterMeasurePrepare ( MSR );
//        RFTRIG.ExecAfterPrepare ( );
        TIME.Wait ( measureWait );
        RF.StartMeasure ( MSR );
        RF.Wait ( MSR );
        RF.ReadTimeDomain   ( MSR , RF_DATA_CALIBRATED , capAry , UTL_VOID );
        }
    spectAry = MATH.ComplexFFT ( capAry );
    spectAry = 20 * MATH.Log ( MATH.Abs ( spectAry ) + 1e-18 ) + 10;
    //VSA.HW.PrintHardwareSetup();
    ip3results = CalculateIP3 ( spectAry , offsetBins );    
    
    ip3ExtendedResults.centerFrequency = rfFreq;
    ip3ExtendedResults.fundamentalFrequencyUpper = rfFreq + toneSpacing / 2;
    ip3ExtendedResults.fundamentalFrequencyLower = rfFreq - toneSpacing / 2;
    ip3ExtendedResults.im3FrequencyUpper = rfFreq + 3 * toneSpacing / 2;
    ip3ExtendedResults.im3FrequencyLower = rfFreq - 3 * toneSpacing / 2;

    return ( ip3results );
    }
    
IP3_EXTENDED_RESULTS TwoToneSourceMeasure::GetIp3ExtendedResults ( )
    {
    return ( ip3ExtendedResults );
    }
    
IP3_RESULTS TwoToneSourceMeasure::CalculateIP3 ( const FloatM1D &inWave , IntS offsetBins )
    {
    IntS hi1Real;
    IntS hi1Imag;
    IntS hi3Real;
    IntS hi3Imag;
    IntS sZ = inWave.GetSize ( );
    FloatM1D magWave;
    FloatM ip3;
    FloatM h1TonePwr;
    FloatM h1TonePwrU;
    FloatM h1TonePwrL;
    FloatM h3TonePwr;
    FloatM h3TonePwrU;
    FloatM h3TonePwrL;
    IP3_RESULTS ip3results;
    h1TonePwrU =   ( MATH.Pow ( 10 , inWave [      offsetBins     ] / 10 )  
                   + MATH.Pow ( 10 , inWave [      offsetBins + 1 ] / 10 ) );
                   
    h1TonePwrL =   ( MATH.Pow ( 10 , inWave [ sZ - offsetBins     ] / 10 )
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins + 1 ] / 10 ) );
                   
    h1TonePwr  =   ( h1TonePwrU + h1TonePwrL ) / 2;
    
    h3TonePwrU =   ( MATH.Pow ( 10 , inWave [      offsetBins * 3     ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [      offsetBins * 3 + 1 ] / 10 ) );
                   
    h3TonePwrL =   ( MATH.Pow ( 10 , inWave [ sZ - offsetBins * 3     ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins * 3 + 1 ] / 10 ) );
    
    h3TonePwr  =   ( h3TonePwrU + h3TonePwrL ) / 2;
    
    FloatM h1dB  = 10 * MATH.Log ( h1TonePwr  );
    FloatM h1dBU = 10 * MATH.Log ( h1TonePwrU );
    FloatM h1dBL = 10 * MATH.Log ( h1TonePwrL );
    FloatM h3dB  = 10 * MATH.Log ( h3TonePwr  );
    FloatM h3dBU = 10 * MATH.Log ( h3TonePwrU );
    FloatM h3dBL = 10 * MATH.Log ( h3TonePwrL );
    
    ip3ExtendedResults.ip3Upper = h1dBU + ( h1dBU - h3dBU ) / 2; 
    ip3ExtendedResults.ip3Lower = h1dBL + ( h1dBL - h3dBL ) / 2; 
    ip3ExtendedResults.fundamentalPowerUpper = h1dBU;
    ip3ExtendedResults.fundamentalPowerLower = h1dBL;
    ip3ExtendedResults.im3PowerUpper = h3dBU;
    ip3ExtendedResults.im3PowerLower = h3dBL;
    
    ip3results.ip3 = h1dB + ( h1dB - h3dB ) / 2;           
    ip3results.fundamentalPower =  h1dB;
    ip3results.im3Power =  h3dB;  
    return ( ip3results );
    }
void TwoToneSourceMeasure::CalculateInputIP3 ( IP3_RESULTS &ip3results , FloatM singleToneInputPower )
    {
    FloatM levelOffset = ip3results.fundamentalPower - singleToneInputPower;
    ip3results.ip3 -= levelOffset;
    ip3results.fundamentalPower -= levelOffset;
    ip3results.im3Power -= levelOffset;   
    ip3ExtendedResults.ip3Upper -= levelOffset; 
    ip3ExtendedResults.ip3Lower -= levelOffset; 
    ip3ExtendedResults.fundamentalPowerUpper -= levelOffset;
    ip3ExtendedResults.fundamentalPowerLower -= levelOffset;
    ip3ExtendedResults.im3PowerUpper -= levelOffset;
    ip3ExtendedResults.im3PowerLower -= levelOffset;
    }
void TwoToneSourceMeasure::CalculateOutputIP3 ( IP3_RESULTS &ip3results , FloatM outputPathLoss )
    {
    FloatM levelOffset = outputPathLoss;
    ip3results.ip3 -= levelOffset;
    ip3results.fundamentalPower -= levelOffset;
    ip3results.im3Power -= levelOffset;   
    ip3ExtendedResults.ip3Upper -= levelOffset;
    ip3ExtendedResults.ip3Lower -= levelOffset;
    ip3ExtendedResults.fundamentalPowerUpper -= levelOffset;
    ip3ExtendedResults.fundamentalPowerLower -= levelOffset;
    ip3ExtendedResults.im3PowerUpper -= levelOffset;
    ip3ExtendedResults.im3PowerLower -= levelOffset;
    }
void  TwoToneSourceMeasure::InitalizeTwoToneWaveforms (  )
    {
    sitesAtInit = "";
    for ( SiteIter si = ActiveSites.Begin ( ) ; !si.End ( ) ; ++si )
        sitesAtInit = IQCX.SiteToString ( si ) ;
    ttData.clear ( );
    cout << endl << TWO_TONE_SRC_MSR_REVISION_STRING << endl;
    cout << "Two Tone Sourece Measure Library is initialized." << endl << endl;    
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
    rfFilter = isRaven ? RF_FILTER_NONE : RF_FILTER_LOW_PASS;
    msrRate = ( RunTime.TestForLicenseFeature("HBF400") || isRaven ) ? 400 MHz : 250 MHz;
    if ( msrRate == 250 MHz ) 
        cout << "400MHz Hummingbird ADC license is not found.  Maximum tone spacing is reduced from 66MHz to 41MHz." << endl;
    digN = int ( msrRate / fourierFreq );
    spectAry.Resize ( digN * 2 );
    capAry.Resize ( digN * 2 );
    RemoveRFSetupIds (  );
    IQCX.SetSitesType ( LOADED_SITES_TYPE );
//    IQCX.SelectSitesType ( );
    }
BoolS TwoToneSourceMeasure::BuildRfSetupId ( PinM &srcPin , PinM &msrPin , StringS idStr , StringS &rfSetupString )
    {
    string s1;
    string s2;
    BoolS s;
    rfSetupString = "TTSetup-" + idStr + "-" + srcPin.GetName ( ) + "-" + msrPin.GetName ( );
    StringS1D setupList;
    setupList = RF.GetSetups(  );
    IntS listSz = setupList.GetSize ( );
    int i;
    for ( i = 0 ; i < listSz ; ++i )
        {
        s1 = rfSetupString;
        s2 = setupList [ i ];
//        cout << s1 << "  " << s2 << endl;
        if ( s1.compare ( s2 ) == 0 ) 
            return false;
        }
    return true;
    }
BoolS TwoToneSourceMeasure::RemoveRFSetupIds (  )
     {
     string s1;
     string s2;
     BoolS s;
     StringS rfSetupStr= "TTSetup-" ;//+  srcPin.GetName ( ) + "-" + msrPin.GetName ( );
     StringS1D setupList;
     setupList = RF.GetSetups(  );
     IntS listSz = setupList.GetSize ( );
     IntS i;
     for ( i = 0 ; i < listSz ; ++i )
         {
         s1 = rfSetupStr;
         s2 = setupList [ i ];
 //        cout << s1 << "  " << s2 << endl;
               IntS compNum = s2.find_first_not_of ( s1 ) ;
         if ( compNum  > 7 )
            {
            RF.DeleteSetup ( setupList [ i ] );
            cout << "RF Setup: " << setupList [ i ] << " is removed." << endl;
            }
        }
     return true;
     }
FloatM1D TwoToneSourceMeasure::GetTwoToneIQSpectrum ( )
    {
    FloatM1D outAry;
    outAry = spectAry;
    IQCX.Rotate ( outAry.GetSize ( ) / 2 , outAry );
    return ( outAry );
    }
FloatM1D TwoToneSourceMeasure::GetTwoTonePowerSpectrum ( )
    {
    FloatM1D outAry;
    outAry = MATH.ComplexPowerFFT ( capAry );
    outAry = 10 * MATH.Log ( outAry + 10e-18 );
    IQCX.Rotate ( outAry.GetSize ( ) / 2 , outAry );
    return ( outAry );
    }
FloatM1D TwoToneSourceMeasure::GetTwoToneCplxTime ( )
    {
    return ( capAry );
    }
FloatS TwoToneSourceMeasure::GetTwoToneMsrFourierFreq( )
    {
    return fourierFreq;
    }
FloatS TwoToneSourceMeasure::GetTwoToneMsrSampleRate( )
    {
    FloatS sampleRate = msrRate / 2;
    return sampleRate;
    }
