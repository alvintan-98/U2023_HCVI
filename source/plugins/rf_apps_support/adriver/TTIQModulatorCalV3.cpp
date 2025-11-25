 
//Name:          IQModulatorCal.cpp
//Purpose:       I/Q Modulgetator optimization DSP library
//Author:        Bill Corley
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct30, 2013    Created
//
///////////////////////////////////////////////////////////////////
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCal.cpp,v 1.16 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCal.cpp,v $
//$Log: IQModulatorCal.cpp,v $

//Revision 1.18 2017/04/06 wcorley 
//Added 5 x 20MHz LTE CA capability.
//
//Revision 1.16 2017/03/14 wcorley
//Two tone beta.

//Revision 1.15 2017/02/27 wcorley
//Added     improved filter function.

//Revision 1.14 2017/02/13 wcorley
//Added     SelectSitesType ( ); which sets site type enum to other than default SELECTED_SITES_TYPE.
//Revision 1.7  2014/10/29 18:17:31  wcorley
//Single port cal working, procedures for calfile generation, waveform correction and combo defined
//hummingbird detection added
//calfile e[3~generated according to rf freaq filter freq rf and awg cal dates
//
//Revision 1.6  2014/09/30 15:39:55  wcorley
//Digitizer frequency changes to accomodate hummingbird when present DIGHSB 102.4MHz, Hummingbird 204.8MHz.
//
//Revision 1.5  2014/08/14 18:21:27  wcorley
//Revisions for Upsample and Downsample by one error, RF.TriggerDisconnect function
//
//Revision 1.4  2014/08/12 19:26:47  wcorley
//Removed debug printf statements
//
//Revision 1.3  2014/08/12 14:05:02  wcorley
//Finished for first customer.  Linear interpolation replaces spline .  Multisite debugged.
//
//Revision 1.2  2014/08/07 19:39:11  wcorley
//Fixed include ModDemod.h problem, speedup in progress
//
//Revision 1.1  2014/08/06 18:25:33  wcorley
//Initial revision
//
//Rev
//
///////////////////////////////////////////////////////////////////
#include "genericDlog.h"
#include "PinSupport.h"
#include "TTIQModulatorCalV3.h"
#include "dev/DcvApiDiagSupport.h"
#include "Source/IDrivers/Multipliers.h"  // should be last
#include <complex>
#include <stdio.h>
//#undef USING_U4
#ifdef USING_U4
#else
    #define cout std::cout
    #define endl std::endl
#endif
using namespace std;
using namespace LTXC;

FloatM rmsIqError;
IntS calibratedSiteAs_IntS;
SITE calibratedSite;
BoolS m_useS   = false;
BoolS forceCalibration = false;
StringS IqCorrectionPathName;
StringS IqCalProgramFileName;
IQModulatorCalxy LTXC::IQCX;
BoolS iqCorrectionSitesTypeSelected = false;
BoolS iqCorrectionSitesTypeSet = false;
FloatM rxRange;
SiteContextTypeS iqCorrrectionSitesType = SELECTED_SITES_TYPE;
SiteContextTypeS setupSitesType = LOADED_SITES_TYPE;
SiteContextTypeS iqCorrectionForcedSitesType = SELECTED_SITES_TYPE;
//std::map< StringS , ttDataStructx > ttDat
BoolS m_useSplitMode = false;
BoolS twoToneFlag = false;
BoolS ttCalCfgOpen = false;
static IntS calStartTime;
IP3_RESULTS ip3Results;
static UnsignedS ttCalLevels = TT_CAL_LEVELS;
static FloatS ttCalIncrement = TT_CAL_INCREMENT;
static FloatS ttSrcMinimum = TT_SRC_MINIMUM;



IP3_RESULTS CalculateIP3 ( const FloatM1D &inWave , IntS offsetBins )
    {
    IntS hi1Real;
    IntS hi1Imag;
    IntS hi3Real;
    IntS hi3Imag;
    IntS sZ = inWave.GetSize ( );
    FloatM1D magWave;
    FloatM ip3;
    FloatM h1TonePwr;
    FloatM h3TonePwr;
    IP3_RESULTS ip3results;
    h1TonePwr =    ( MATH.Pow ( 10 , inWave [      offsetBins     ] / 10 )  
                   + MATH.Pow ( 10 , inWave [      offsetBins + 1 ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins     ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins + 1 ] / 10 ) ) / 2;
               
    h3TonePwr   =  ( MATH.Pow ( 10 , inWave [      offsetBins * 3     ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [      offsetBins * 3 + 1 ] / 10 )
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins * 3     ] / 10 ) 
                   + MATH.Pow ( 10 , inWave [ sZ - offsetBins * 3 + 1 ] / 10 ) ) / 2;
    
    FloatM h1dB = 10 * MATH.Log ( h1TonePwr );
    FloatM h3dB = 10 * MATH.Log ( h3TonePwr );
    ip3results.ip3 = h1dB + ( h1dB - h3dB ) / 2;           
    ip3results.fundamentalPower =  h1dB;
    ip3results.im3Power =  h3dB;  
    return ( ip3results );
    }

IQModulatorCalxy::IQModulatorCalxy ()
    {
    IntS i = 1;
    iqCorrrectionSitesType = SELECTED_SITES_TYPE;
    setupSitesType = LOADED_SITES_TYPE;
    IqCalProgramFileName = "";
    forceCalibration = false;
    InitData();
    }
IQModulatorCalxy::~IQModulatorCalxy ()
    {

    }

IntS IQModulatorCalxy::CheckForValidErrorValue ( IntS &srcSz , UnsignedS &k , IntS &errCount , FloatM &rmsError , FloatM &rmsErrorOld , FloatM1D &inErrAcc , FloatM1D &errAry , FloatM1D &iqRef , FloatM1D &inAryCplxCorr , FloatM1D &iAry , FloatM1D &qAry )
    {
    BoolS saveResults = true;
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        if ( isnan ( float ( rmsError [ *si ] ) ) )
            saveResults = false;
            
    if ( saveResults )
        {
        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            if ( rmsError [ *si ] >  rmsErrorOld [ *si ] * 1.4 )
               break;
        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            if ( rmsError [ *si ] <  rmsErrorOld [ *si ] )
                rmsErrorOld [ *si ] = rmsError [ *si ];

        IntS kk = 4;
        inErrAcc += ( ( k >= kk ) ? errAry * ( 0.2 + 0.8 / ( k - kk + 1 ) ) : errAry );
        errAry.Clear ( );
        inAryCplxCorr = iqRef + inErrAcc;
    
        IQCX.NormalizeToRss ( inAryCplxCorr );
        VP.Pick ( inAryCplxCorr , 0 , 2 , iAry , 0 , 1 , srcSz / 2 );
        VP.Pick ( inAryCplxCorr , 1 , 2 , qAry , 0 , 1 , srcSz / 2 );
        }
    else
        {
        cout << "\n\nERROR: nan " << errCount << "  " << k <<"\n\n";
        ++errCount;
        k -= 1;
        }
    if ( errCount > 10 )
        {
        return ( 1 );
        }
    return ( 0 );
    }

IntS ReSample ( const IntS& upSample , const IntS& downSample , const FloatM1D& inAry ,  FloatM1D& outAry )
    {
    FloatM1D bigAry;
    if ( upSample > 1 )
        bigAry = MATH.UpSample ( inAry , upSample ,UP_SAMPLE_IDEAL );
    else 
        bigAry = inAry;
        
    if ( downSample > 1 )
        outAry = MATH.Decimate ( bigAry , downSample );
    else
        outAry = bigAry;
        
    IntS outSz = outAry.GetSize( 0 );
    return ( outSz );
    }



IntS IQModulatorCalxy::CreateMagPhasePredistortionArray ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , const FloatS demodRate , FloatM1D &distAry, const BoolS &splitMode )
    {
    int                 i;
    int                 j;
    //int                 k;
    int                 length;
    int                 localMaxBin;
    //int                 srcSz;
    //int                 msrSz;
    double              binFreq;
    double              splineOffset;
    FloatS              fourierFreq;
    FloatS              bandwidth;
    FloatM1D            groupDelay;
    IntS                maxBin = IntS   ( chirpData [ chirpIndex ].maxBin );
    FloatS              sff    = FloatS ( chirpData [ chirpIndex ].srcFourierFreq );

    fourierFreq = demodRate / ( distAry.GetSize() / 2.0 );
    bandwidth = sff * maxBin;
    if ( bandwidth > demodRate / 2 )
        bandwidth = 0.99 * demodRate / 2;
    groupDelay.Resize  ( 2 * ( 2 * maxBin + 1 ) );
    groupDelayCartesian.Resize  ( 2 * ( 2 * maxBin + 1 ) );
    magPhaseErrorCartesian.Resize  ( 2 * ( 2 * maxBin + 1 ) );
    FloatM1D magPhaseErrorCartesianSim;
    magPhaseErrorCartesianSim.Resize  ( 2 * ( 2 * maxBin + 1 ) );

    CorrectSystemGroupDelay1P ( srcPort , msrPort , rfFreq , chirpIndex , groupDelay , groupDelayCartesian , magPhaseErrorCartesian, splitMode );

    FloatM1D iqOffset ( 2 );
    FloatM1D cplxOne ( 2 );
    cplxOne.SetValue ( 0 , 1 );
    iqOffset.SetValue ( 0 , ( magPhaseErrorCartesian [ 2 *  maxBin - 2 ] + magPhaseErrorCartesian [ 2 *  maxBin + 2 ] ) / 2.0 );
    iqOffset.SetValue ( 1 , ( magPhaseErrorCartesian [ 2 *  maxBin - 1 ] + magPhaseErrorCartesian [ 2 *  maxBin + 3 ] ) / 2.0 );
    IQCX.ComplexDivide ( cplxOne , 0 , 1 , iqOffset , 0 , 1 , iqOffset ,  0 , 1 , 1 );
    IQCX.SComplexMultiply ( iqOffset , magPhaseErrorCartesian , 0 , 1 , magPhaseErrorCartesian , 0 , 1 , 2 * maxBin + 1 );
    IQCX.ComplexSet ( cplxOne , 0 , magPhaseErrorCartesian , maxBin , 1 , 1 );
    CompensateDragonRFSrcMagPhase ( maxBin , chirpIndex , sff , magPhaseErrorCartesianSim );
    IQCX.ComplexDivide ( magPhaseErrorCartesian , 0 , 1 , magPhaseErrorCartesianSim , 0 , 1 , magPhaseErrorCartesian , 0 , 1 , 2 * maxBin + 1 );
    if ( srcPort != msrPort ) 
        magPhaseErrorCartesian = magPhaseErrorCartesianSim;
    length = distAry.GetSize ( 1 );
    double ffloc = fourierFreq;
    localMaxBin = int ( bandwidth / ffloc );
    distAry = 0.0;
    double *inptr, *zgarbage;
    double *calptr;
    for(SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
        magPhaseErrorCartesian[*siterator].GetPointers(inptr, zgarbage);
        distAry[*siterator].GetPointers(calptr, zgarbage);
        for ( i = -localMaxBin + 1 ; i < localMaxBin -1 ; ++i )
            {
            binFreq = ffloc *  i ;
            j = 2 * roundf ( 0.5 + ( binFreq + 0.0001 ) / sff ) + 2 * maxBin - 2;

            splineOffset = -( ( sff * (    ( j ) - 2.0 * maxBin - 2 ) )/2.0 - binFreq ) / sff;

            calptr [ 2 * i + length / 2     ] = inptr [ ( j - 2 ) + 2 ] * ( 2.0 - splineOffset ) + inptr [ ( j - 2 ) + 4 ] * ( splineOffset - 1 );
            calptr [ 2 * i + length / 2 + 1 ] = inptr [ ( j - 1 ) + 2 ] * ( 2.0 - splineOffset ) + inptr [ ( j - 1 ) + 4 ] * ( splineOffset - 1 );
            }
        }
    IQCX.Rotate ( length/2 , distAry );
    return ( 0 );
    }
IntS IQModulatorCalxy::CorrectSystemGroupDelay1P ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved , FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian, const BoolS &splitMode )
{
    int srcSz;
    int msrSz;
   // int idx;

    InitData();
    FloatS sff          = FloatS ( chirpData [ chirpIndex ].srcFourierFreq );
    FloatS mff          = FloatS ( chirpData [ chirpIndex ].msrFourierFreq );
    IntS   minBin       = IntS   ( chirpData [ chirpIndex ].minBin );
    IntS   maxBin       = IntS   ( chirpData [ chirpIndex ].maxBin );
    IntS   co           = IntS   ( chirpData [ chirpIndex ].carrierOffsetBin );
    IntS   bs           = IntS   ( chirpData [ chirpIndex ].binSpacing );
    IntS   bsc          = IntS   ( chirpData [ chirpIndex ].binSpacingCplx );
    FloatS df           = FloatS ( chirpData [ chirpIndex ].digitizerFreq );
    FloatS sf           = FloatS ( chirpData [ chirpIndex ].sourceFreq );
    srcSz        =        ( chirpData [ chirpIndex ].srcSz );
    msrSz        =        ( chirpData [ chirpIndex ].msrSz );
    FloatM as           =        ( chirpData [ chirpIndex ].angleScalar );
    IntS   mbo          = IntS   ( chirpData [ chirpIndex ].msrBinOffset );
    IntS   mbs          = IntS   ( chirpData [ chirpIndex ].msrBinSpacing );
    FloatS moFreq       = FloatS ( chirpData [ chirpIndex ].msrOffsetFreq );
    FloatS srcFiltFreq  = FloatS ( chirpData [ chirpIndex ].srcFilterFreq );

    int i;
    int j;
    IntS k = 0;
    IntS l = 0;
    IntS s = 0;
    float angle = 0.0;
    float angleIncrement = 360.0/7.0;
    FloatM1D iChirpAry ;
    FloatM1D qChirpAry ;
    FloatM1D freqAry ;
    FloatM1D complexRf;
    FloatM1D cplxFreqRef;
    FloatM1D cplxFreqData;
    FloatM1D phaseLine;
    FloatM1D phaseRef;
    FloatM1D phaseLineAcc;
    FloatM1D phaseLineFinal;
    FloatM1D magLine;
    FloatM1D magLineAcc;
    FloatM1D magLineFinal;
    //int return_codes=0;
    StringS IDString = "esIstNichtAllesGoldWasGlaenzt";
    FloatS srcLevel = 0.0;
    FloatS peakToAvg = 0.0;
    UnsignedS averages = 256;
    //FloatS bbFilterFreq = 199MHz;
    FloatS bbFilterFreq = 199 MHz;
    FloatM1D capAry;
    complexRf.Resize ( 2 * msrSz );
    cplxFreqData.Resize ( 2 * ( 2 * maxBin + 1 ) );
    cplxFreqRef.Resize  ( 2 * ( 2 * maxBin + 1 ) );
    phaseLine.Resize ( 2 * maxBin + 1 );
    phaseLineAcc.Resize ( 2 * maxBin + 1 );
    phaseLineFinal.Resize ( 2 * maxBin + 1 );
    magLine.Resize ( 2 * maxBin + 1 );
    magLineAcc.Resize ( 2 * maxBin + 1 );
    magLineFinal.Resize ( 2 * maxBin + 1 );
    iChirpAry.Resize ( srcSz     , SV_CONTENT_LOSE );
    qChirpAry.Resize ( srcSz     , SV_CONTENT_LOSE );
    FloatM  rbRfCalF;
    FloatM1D cplxErrWave;
    cplxErrWave.Resize  ( 2 * srcSz );
    FloatM1D cplxSrcWave;
    cplxSrcWave.Resize  ( 2 * srcSz );

    FloatM1D cplxOne ( 2 );
    cplxOne.SetValue ( 0, 1.0 );
    cplxOne.SetValue ( 1, 0.0 );
    IQCX.ComplexSet ( cplxOne , 0 , cplxErrWave , 0 , 1 , srcSz );

//    DefineRfSetupAndDisconnectTriggers ( srcPort ,  msrPort , "IQ2" , splitMode );
//    SitesContext cxt ( iqCorrectionForcedSitesType );
    RF.DefineSetup  ( "IQ2" , srcPort , RF_SOURCE_MOD , RF_GEN_PER_PORT );
    RF.DefineSetup      ( "IQ2" , msrPort , RF_MEASURE );
    RF.ResolveSetup     ( "IQ2" );
    phaseLineFinal = 0.0;
    magLineFinal = 0.0;
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
//    RFFilterTypeS rfFilter = ( isRaven ? RF_FILTER_HIGH_PASS : RF_FILTER_LOW_PASS );
RFFilterTypeS rfFilter = isRaven ? RF_FILTER_NONE : RF_FILTER_LOW_PASS;
    FloatS digFiltFreq = ( isRaven ? FloatS ( 300 MHz ) : df );
DSPFilterTypeS dspFilter = DSP_FILTER_BYPASS; //( digFiltFreq == 150MHz ? DSP_FILTER_BANDPASS : DSP_FILTER_BYPASS );
    for ( angle = 0.0 ; angle < 359.0 ; angle += angleIncrement )
    {
        printf(".");
        phaseLineAcc = 0.0;
        magLineAcc = 0.0;
        for ( k = 0 ; k < 16 ; ++k )
        {
            s = MakeChirpScaled ( iChirpAry , qChirpAry , freqAry , FloatS ( angle ), chirpIndex , BoolS ( true ) , BoolS ( true ) , BoolS ( true ) , minBin , maxBin );
            VP.ComplexMultiply ( freqAry , 1 , cplxErrWave , 1 , cplxSrcWave , 1 , srcSz );
            cplxSrcWave = MATH.InverseComplexFFT ( cplxSrcWave );
            VP.Pick ( cplxSrcWave , 0 , 2 , iChirpAry , 0 , 1 , srcSz );
            VP.Pick ( cplxSrcWave , 1 , 2 , qChirpAry , 0 , 1 , srcSz );
            IQCX.NormalizeToRss( iChirpAry , qChirpAry );

            RF.SelectSetup  ( "IQ2" );
            RF.StopAWG          ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetMeasureUser   ( msrPort, srcPort == msrPort ? RF_INCIDENT : RF_SCALAR , srcPort == msrPort ? srcLevel : srcLevel + 6 , rfFreq - moFreq, 0.0 , RFFilterTypeS ( rfFilter ) , bbFilterFreq, bbFilterFreq , RF_PERFORMANCE_HIGH_SNR      );
//            RF.SetDigitizer     ( msrPort , df , IntS (msrSz), digFiltFreq , RF_HIGH_PRECISION , averages, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer     ( msrPort , df , IntS (msrSz), DSPFilterTypeS ( dspFilter ) , digFiltFreq , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , false );  
            RF.DefineWaveform   ( IDString, srcPort , sf , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform     ( IDString, iChirpAry , qChirpAry , RF_TONE_1);
            RF.EnableModulation ( srcPort );
#if 0   // bjwhite
						cout << "srcPort = " << srcPort << endl;
						cout << "srcLevel = " << srcLevel << endl;
						cout << "rfFreq = " << rfFreq << endl;
#endif
            RF.SetSource        ( srcPort , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_SNR );
            //RF.SetSource        ( srcPort , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_LINEARITY );  // did not help, bjwhite
            RF.SelectSetup      ( "IQ2" );
            RF.SelectWaveform   ( IDString, srcPort                                           , RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
            RF.ConnectAWG       ( srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
            RF.StartAWG         ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);

            if(k<1)
                TIME.Wait(20 ms);// first measure
            TIME.Wait(2 ms);

            RF.StartMeasure     ( msrPort );
            RF.SetTimeout((msrSz/df)*averages*1.5);
            RF.Wait ( msrPort );

            RF.ReadTimeDomain   ( msrPort , RF_DATA_RAW, capAry, UTL_VOID);
            FloatM1D specCapAry = 20*MATH.Log(MATH.Abs ( MATH.ComplexFFT ( capAry ) ) +1e-18 );
/*            cplxFreqData.Resize ( freqAry.GetSize ( ) );
            IQCX.ResequenceToCplx ( capAry , cplxFreqData , mbo , mbs );
            cplxFreqData = MATH.ComplexFFT ( cplxFreqData );
            RotateWaveToReference ( freqAry , cplxFreqData );
            Rotate ( -maxBin * 2 , cplxFreqData );
            Rotate ( -maxBin * 2 , freqAry );
            VP.ComplexDivide ( cplxFreqData , 1 , freqAry , 1 , cplxFreqData , 1 , 2 * maxBin  );
            Rotate ( maxBin * 2 , cplxFreqData );
            Rotate ( maxBin * 2 , freqAry );
*/
          
            
            
            
            
            VP.Pick ( capAry , 0 , 1 , complexRf , 0 , 2 , msrSz );
            complexRf = MATH.ComplexFFT ( complexRf );
            Rotate ( mbo * 2 , complexRf );
            cplxFreqData = 0.0;
            if ( complexRf.GetSize ( ) == 2560 )
                TIME.Wait ( 1.0 );
            VP.Pick( complexRf , 0                       ,   mbs * 2 , cplxFreqData , 2 * maxBin     ,   2 , maxBin + 1 );
            VP.Pick( complexRf , 1                       ,   mbs * 2 , cplxFreqData , 2 * maxBin + 1 ,   2 , maxBin + 1 );
//            VP.Pick( complexRf , 2 * msrSz - mbs * 2     , - mbs * 2 , cplxFreqData , 2 * maxBin - 2 , - 2 , maxBin     );
//            VP.Pick( complexRf , 2 * msrSz - mbs * 2 + 1 , - mbs * 2 , cplxFreqData , 2 * maxBin - 1 , - 2 , maxBin     );
            VP.Pick( complexRf , 2 * msrSz - mbs * 2 * maxBin      ,  mbs * 2 , cplxFreqData , 0 , 2 , maxBin     );
            VP.Pick( complexRf , 2 * msrSz - mbs * 2 * maxBin  + 1 ,  mbs * 2 , cplxFreqData , 1 , 2 , maxBin     );

            VP.Pick( freqAry , 0                   ,   bsc , cplxFreqRef , 2 * maxBin     ,   2 , maxBin + 1 );
            VP.Pick( freqAry , 1                   ,   bsc , cplxFreqRef , 2 * maxBin + 1 ,   2 , maxBin + 1 );
            VP.Pick( freqAry , 2 * srcSz - bsc * maxBin     ,  bsc , cplxFreqRef , 0 ,  2 , maxBin     );
            VP.Pick( freqAry , 2 * srcSz - bsc * maxBin + 1 ,  bsc , cplxFreqRef , 1 ,  2 , maxBin     );


            IQCX.NormalizeToRss( cplxFreqData );
            RotateWaveToReference ( cplxFreqData , cplxFreqRef );

            VP.ComplexDivide ( cplxFreqData , 1 , cplxFreqRef , 1 , cplxFreqData , 1 , 2 * maxBin + 1 );
            cplxFreqData = CONV.CartesianToPolar ( cplxFreqData );
            VP.Pick( cplxFreqData , 1 , 2  , phaseLine , 0 , 1 , 2 * maxBin + 1 );
            VP.Pick( cplxFreqData , 0 , 2  , magLine , 0 , 1 , 2 * maxBin + 1 );

            double phaseOffset;
            double *pPhaseLine;
            double *zGarbage;

            j = int ( maxBin * 2 );
            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                phaseLine[ *si ].GetPointers ( pPhaseLine , zGarbage );
                phaseOffset = 0.0;
                for ( i = 0  ; i < j  ; ++i )
                {
                    if ( pPhaseLine [ i + 1 ] + phaseOffset <  pPhaseLine [ i ] - 180.0 )
                        phaseOffset += 360.0;
                    else if ( pPhaseLine [ i + 1 ] + phaseOffset >  pPhaseLine [ i ] + 180.0 )
                        phaseOffset -= 360.0;
                    pPhaseLine [ i + 1 ] += phaseOffset;
                }
            }

            i += 1;

            phaseRef = MATH.BestFitLine ( phaseLine );
            phaseLine = phaseLine - phaseRef;
            phaseLineAcc += phaseLine;
            magLineAcc += magLine;

        }
        phaseLineAcc = phaseLineAcc / FloatM ( double ( k ) );
        phaseLineFinal += phaseLineAcc;
        magLineFinal += magLineAcc;
    }
    phaseLineFinal = phaseLineFinal * angleIncrement / 360.0;
    magLineFinal.SetValue ( maxBin , ( magLineFinal [ maxBin - 1 ] + magLineFinal [ maxBin + 1 ] ) / 2.0 );
    magLineFinal =  MATH.Max ( magLineFinal ) / magLineFinal ;

    groupDelaySaved = phaseLineFinal;
    groupDelayCartesian = 1.0;
    VP.Pick (  groupDelaySaved , 0 , 1 , groupDelayCartesian    , 1 , 2 , 2 * maxBin + 1 );
    VP.Pick ( - groupDelaySaved , 0 , 1 , magPhaseErrorCartesian , 1 , 2 , 2 * maxBin + 1 );
    VP.Pick (     magLineFinal , 0 , 1 , magPhaseErrorCartesian , 0 , 2 , 2 * maxBin + 1 );
    groupDelayCartesian    = CONV.PolarToCartesian ( groupDelayCartesian );
    magPhaseErrorCartesian = CONV.PolarToCartesian ( magPhaseErrorCartesian );
    magPhaseErrorCartesian.SetValue ( 2 * maxBin     , 1 );
    magPhaseErrorCartesian.SetValue ( 2 * maxBin + 1 , 0 );
    RF.DeleteWaveform(IDString);
    return ( 0 );
}  


void SrcNMsrSetup ( StringS setupStr , StringS IDString , PinM srcPort , PinM msrPort , FloatS rfFreq , FloatS ifFreq , FloatS moFreq , FloatS bbFilterFreq , FloatS srcFiltFreq , DSPFilterTypeS dspFilter , FloatS srcRate , FloatS msrRate , FloatM srcLevel , FloatM msrLevel , FloatM1D &iAry , FloatM1D &qAry , IntS capSz , IntS averages )
    {
    RF.SelectSetup  ( setupStr );
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
    RFFilterTypeS rfFilter = isRaven ? RF_FILTER_NONE : RF_FILTER_LOW_PASS;
    RF.SetMeasureUser   ( msrPort , srcPort == msrPort ? RF_INCIDENT : RF_SCALAR , msrLevel , rfFreq  , -ifFreq - moFreq , rfFilter, bbFilterFreq, bbFilterFreq ,  srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SetDigitizer     ( msrPort , msrRate , capSz  , DSPFilterTypeS ( dspFilter ) , msrRate /2  , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , false , false , false );
    RF.Prepare();

    RF.DefineWaveform   ( IDString , srcPort , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
    RF.LoadWaveform     ( IDString , iAry , qAry , RF_TONE_1 );
    RF.EnableModulation ( srcPort );
    RF.SetSource        ( srcPort , srcLevel , rfFreq , srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SelectWaveform   ( IDString , srcPort , RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG       ( srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
    }
void SrcNMsrSetup ( StringS setupStr , StringS IDString , PinM srcPort , PinM msrPort , FloatS rfFreq , FloatS ifFreq , FloatS moFreq , FloatS bbFilterFreq , FloatS srcFiltFreq , DSPFilterTypeS dspFilter , FloatS srcRate , FloatS msrRate , IntS decRatio , FloatM srcLevel , FloatM msrLevel , FloatM1D iAry , FloatM1D qAry , IntS capSz , IntS averages )
    {
    RF.SelectSetup  ( setupStr );
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
    RFFilterTypeS rfFilter = isRaven ? RF_FILTER_NONE : RF_FILTER_LOW_PASS;
    RF.SetMeasureUser   ( msrPort , srcPort == msrPort ? RF_INCIDENT : RF_SCALAR , msrLevel , rfFreq  , -ifFreq - moFreq , rfFilter, bbFilterFreq, bbFilterFreq , srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SetDigitizer     ( msrPort , msrRate * decRatio , decRatio , capSz / 2  , DSPFilterTypeS ( dspFilter ) , ifFreq , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , ifFreq + moFreq  , RF_IF_FREQUENCY , 0.0 , false , false );  
    RF.Prepare();

    RF.DefineWaveform   ( IDString , srcPort , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
    RF.LoadWaveform     ( IDString , iAry , qAry , RF_TONE_1 );
    RF.EnableModulation ( srcPort );
    RF.SetSource        ( srcPort , srcLevel , rfFreq , srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SelectWaveform   ( IDString , srcPort , RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG       ( srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
    }
    
IntS IQModulatorCalxy::CorrectWaveError_TwoTone ( const PinM& srcPort , const PinM& msrPort , FloatS toneSpacing , const FloatS rfFreq , BoolS splitMode , const SiteIter si )
{
    StringS wfmName = "TT_HAHA";
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
    FloatS msrRate = RunTime.TestForLicenseFeature("HBF400") || isRaven ? 400 MHz : 250 MHz;
    if ( msrRate == 250 MHz )
        cout << "400MHz Hummingbird ADC license is not found.  Maximum tone spacing is reduced from 66MHz to 41MHz." << endl;
//msrRate = 250MHz;
    FloatS fourierFreq = 0.1 MHz;
    FloatM1D iAry ( 5000 );
    FloatM1D qAry ( 5000 );
    FloatS srcFiltFreq = 100 MHz;
    FloatS srcRate = 250 MHz;
    FloatM rfLevel = 0;
    UnsignedS m = 5;
    return IQModulatorCalxy::CorrectWaveError_TwoTone_General ( srcPort , msrPort , wfmName , toneSpacing ,iAry , qAry , rfFreq , rfLevel , srcFiltFreq , srcRate , msrRate , m , splitMode , si );
}

 IntS IQModulatorCalxy::CorrectWaveError_TwoTone_General ( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatS toneSpacing , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode , const SiteIter siteToSave )
{
    
    //Operator sets which cal config entries to calibrate.
    bool calAll;
    bool calStale;

    if( !DCVAPI::DiagSupportAPI::GetCharParameter("CalAll", calAll))
      cout<<"Internal Error: Characaterization Parameter CalAll not found, defaulting to " << calAll << endl;
    if( !DCVAPI::DiagSupportAPI::GetCharParameter ("CalStale", calStale))
      cout<<"Internal Error: Characaterization Parameter CalStale not found, defaulting to " << calStale << endl;
    StringS strToneSpacing = CONV.IntToString ( int ( toneSpacing / 100000 ) );

    Sites savedSites = ActiveSites;
    SiteIter si = ActiveSites.Begin();
//    RunTime.SetActiveSites ( *siteToSave );
    IntM portNumM = GetChanNum ( srcPort );

    IntS portNum = portNumM [ *si ];
    StringS ttWaveId = "TT_" + portNum.GetText() + "_" + strToneSpacing;
    IntS calType = IQCX.ReadIQCalFileCreationTime ( srcPort , ttWaveId , rfFreq , srcFiltFreq , srcRate , splitMode );
//    RunTime.SetActiveSites ( savedSites );
    
    if ( calType == 3 ) // Duplicate entries can occur when creating cal files for both sites.
        return ( 3 );  // if newer than program start -> already newly calibrated, do nothing.
    else if ( calAll                      );  // If not newer that program start time, calibrate.
    else if ( calStale && ( calType == 1 ) ); // If not newer than last SWG or RF cal, calibrate ( normal case ).
    else if ( calType == 2 );                 // Calibrate if new addition to cal config file.
    else return ( 1 );
                  
    int refSz;
    int capSz;
    IntS inSz;
    int aSz;
    int bSz;
   // int i;
    //int j;
    int chirpIndex;
    UnsignedS g;
    UnsignedS k;
    UnsignedS k1;
    UnsignedS k2;
    //IntS msrSz              = 0;
    UnsignedS averages      = 510;
    UnsignedS gcf;
    IntS upSample;
    IntS downSample;
    IntS rat                = m;
    IntS offsetBins         = ( rat - 1 ) / 2;
    FloatM srcLevel         = rfLevel ; //-23.0;
    FloatM msrLevel         = srcLevel - 10;
    FloatS bbFilterFreq     = 200 MHz; //Hummingbird
    UnsignedS decRatio;
    FloatS mRate            = msrRate ;
    for ( decRatio = 2 ; srcRate * decRatio < mRate ; decRatio *= 2 );
    IntS iqSz = 5000; //( GetDigitizerType ( ) == 1 ? 1280 : 5000 );// DIGHSB : Hummingbird
    refSz = iqSz * 2;
    IntS toneBin = int ( double ( iqSz ) * toneSpacing / ( srcRate * 2 ) );
    UnsignedM genNums = GetGenNums (  srcPort , splitMode );
    cout << "Building Two Tone Correction Factors for RF Port " << portNum.GetText() << " ToneSpacing " << toneSpacing / 1000000.0 << "MHz, RF Frequency " << rfFreq /1000000.0 << "MHz." ;
    cout << " Filter " << srcFiltFreq << " gen " << genNums[*si] ;
    cout << " split mode " << splitMode ;
    cout << endl;
    FloatM1D refAry ( refSz );
    refAry = 0.0;
    refAry.SetValue ( refSz - toneBin * 2       ,  0.707 );
    refAry.SetValue ( refSz - toneBin * 2 + 1   ,  0.707 );
    refAry.SetValue (         toneBin * 2       ,  0.707 );
    refAry.SetValue (         toneBin * 2 + 1   ,  0.707 );

    refAry = MATH.InverseComplexFFT ( refAry );    
    BoolS True = true;
    BoolS False = false;
    FloatS ifFreq = ( toneSpacing < 3.5 MHz ? 25.6 MHz : 0 MHz );
    FloatS digFilterFreq    = 100 MHz;
    StringS IDString        = "EsIstNichtAllesGoldWasGlaenzt";
    iAry.Resize ( iqSz );
    qAry.Resize ( iqSz );
    aSz = iqSz ;
    bSz = refSz;
    FloatM1D refAryA ( bSz );
    FloatS twoPI = 2.0 * MATH.Rad ( 180 );
    for ( IntS ii = 0 ; ii < bSz ; ii += refSz )
        VP.Pick ( refAry , 0 , 1 , refAryA , ii , 1 , refSz );
    IQCX.NormalizeToRss ( refAryA );
    FloatM1D iAryA ( aSz );
    FloatM1D qAryA ( aSz );
    FloatM1D iAryB;
    FloatM1D qAryB; 
    VP.Pick ( refAryA , 0 , 2 , iAryA , 0 , 1 , aSz );//
    VP.Pick ( refAryA , 1 , 2 , qAryA , 0 , 1 , aSz );
    
    if ( SYS.TesterSimulated ( ) )
        {
        iAry = iAryA;
        qAry = qAryA;
        return ( 0 );
        }
    UnsignedS srcSz = aSz;
    capSz                   = 4 * aSz * rat * mRate / srcRate ;// * 4  because keyed wave is 4X input ary size
    FloatS moFreq           = offsetBins * mRate / capSz; 
    IntS ifBin              = capSz * ( ifFreq + moFreq ) / mRate;
    FloatM1D capAryLong ( capSz );
    FloatM1D capAry ( capSz / 4 );
    FloatM1D distAry ( bSz * 4 );
    FloatM1D outAryLong ( bSz * 4 );
    FloatM1D outAry ( bSz );
    FloatM1D errAry ( bSz );
    FloatM1D errAryOld ( bSz );
    PinM awgPins;
    PinM digPins;
    FloatM1D inErrAry  (  bSz );
    FloatM1D inErrAcc  ( bSz );    
    FloatM1D inAryCplx ( bSz );
    FloatM1D inAryCplxCorr ( bSz );
    IQCX.NormalizeToRss( iAry , qAry );
    VP.Pick ( iAryA , 0 , 1 , inAryCplx , 0 , 2 , aSz );
    VP.Pick ( qAryA , 0 , 1 , inAryCplx , 1 , 2 , aSz );
    IntS keyedRefSz = BuildKeyedWaveform ( iAryA , iAryA , iAryB , qAryB );
    FloatM1D keyedRef ( keyedRefSz * 2 );
    VP.Pick ( iAryB , 0 , 1 , keyedRef , 0 , 2 , keyedRefSz );
    VP.Pick ( qAryB , 0 , 1 , keyedRef , 1 , 2 , keyedRefSz );
    
    inAryCplx = MATH.ComplexFFT ( inAryCplx );
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );

    
//    chirpIndex = ( isRaven ? IQC_RVN_TT : IQC_CHIRP_TT );
    chirpIndex = msrRate == 250 MHz ? IQC_CHIRP_TT_250 : IQC_CHIRP_TT;
    
                   
    IntS                maxBin = IntS   ( chirpData [ chirpIndex ].maxBin );
    FloatS              sff    = FloatS ( chirpData [ chirpIndex ].srcFourierFreq );
    FloatS              bw = sff * maxBin;
    IntS                corBins = 0.95 * aSz / 2.0;

    DefineRfSetupAndDisconnectTriggers ( srcPort ,  msrPort , "IQTT" , splitMode );
    SitesContext cxt( iqCorrectionForcedSitesType );

    CreateMagPhasePredistortionArray ( srcPort , msrPort , rfFreq , chirpIndex , srcRate , distAry , splitMode );
    FloatM1D spectrumCorr ( bSz );
    FloatM rmsErrorOld = 10;
    FloatM1D logSpectrumAry ( bSz );
    FloatM rmsError;
    IntS calLevel = 0;
    IntS maxLines = toneSpacing < msrRate / 10 ? 5 : ( toneSpacing < msrRate / 8 ? 4 : 3 );
    IntS numValues = maxLines * 4;
    IntS calArySz = numValues * ttCalLevels;
    IntS j1 = 0;
    IntS j3;
    cout << "numValues = " << numValues << " ttCalLevels = " << ttCalLevels
      << " calArySz = " << calArySz << endl;   // bjwhite
    FloatM1D calAry ( calArySz ); 
    srcLevel = ttSrcMinimum - ttCalIncrement + IQCX.GetSwgCableLoss ( toneSpacing );
    for ( j3 = 0 ; j3 < ttCalLevels  ; ++j3 )
        {
        srcLevel += ttCalIncrement;
        IntS errCount = 0;
        BoolS firstLoop = true;
        if  ( j3 % 25 == 0 ) cout << "\n Single Tone Level "  <<  srcLevel - 6 - IQCX.GetSwgCableLoss ( toneSpacing ) << "   Measure Level " << msrLevel;
//        if  ( j3 % 25 == 0 ) cout << "\n Single Tone Level "  <<  srcLevel - 6  << "   Measure Level " << msrLevel;
//        if  ( j3 % 25 == 0 ) cout << "\n Single Tone Level "  <<  IQCX.GetSwgCableLoss ( 160MHz ) << "   Measure Level " << msrLevel;
        if  ( j3 % 25 == 0 ) cout << ( "" );  
        for ( k = 0 ; k < 15 ; ++k )   // what is magic about 15?  15 Src levels? bjwhite
            {
            BuildKeyedWaveform ( iAryA , qAryA , iAryB , qAryB );
                            
             SrcNMsrSetup ( "IQTT" , IDString , srcPort , msrPort , rfFreq , ifFreq , moFreq , bbFilterFreq , srcFiltFreq , DSP_FILTER_BYPASS , srcRate , msrRate , srcLevel , msrLevel , iAryB , qAryB , capSz , averages );
              
            RF.StartAWG         ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);
            if(k<1) 
                TIME.Wait(20 ms);// first measure
            TIME.Wait(2 ms);
                
            RF.StartMeasure     ( msrPort );
            RF.SetTimeout(5.0);
            RF.ReadTimeDomain   ( msrPort , RF_DATA_RAW, capAryLong , UTL_VOID );
            IQCX.ResequenceToCplx ( capAryLong , outAryLong , ifBin , rat );
            outAryLong = MATH.ComplexFFT ( outAryLong );
            outAryLong = MATH.ComplexMultiply ( outAryLong , distAry );
            outAryLong = MATH.InverseComplexFFT ( outAryLong );
//                FloatM1D spectCapAry =20 * MATH.Log ( MATH.Abs (  MATH.ComplexFFT ( outAryLong ) +1e-18 ) );
//                spectCapAry -= MATH.Max ( spectCapAry ); 
                
            if ( msrLevel < 23 )
                {
                FloatS maxxLevel =  MATH.Max ( MATH.Abs ( capAryLong [*si] ) );
                if ( maxxLevel > 0.5 )
                    {
                    msrLevel  += 1.0;
                    if ( k > 0 ) k -= 1;
//                    cout << "\n Measure Level: " << msrLevel << "   Single Tone Level "  <<  srcLevel -9 ;
                    }
                else if ( maxxLevel < 0.15 ) 
                    {
                    msrLevel  -= 1.0;
                    if ( k > 0 ) k -= 1;
//                    cout << "\n Measure Level: " << msrLevel << "   Single Tone Level "  <<  srcLevel -9 ;
                    }
                }
    
            RF.StopAWG          ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);
            
            rmsError = IQCX.CalcTimeDomainErrorTwoTone ( corBins , outAryLong , keyedRef , errAry );          
            VP.Pick ( outAryLong , 0 , 1 , outAry , 0 , 1 , bSz );
            logSpectrumAry = 20 * MATH.Log ( MATH.Abs ( MATH.ComplexFFT ( outAry ) ) +1e-18 );
            logSpectrumAry -= MATH.Max (logSpectrumAry );
            IntS kk = 5;
            inErrAcc -= ( ( k >= kk ) ? errAry * ( 0.30 + 0.7 / ( k - kk + 1 ) ) : errAry );
            inErrAcc.SetValue ( 0 , 0 );
            inErrAcc.SetValue ( 1 , 0 );
    
            inAryCplxCorr = MATH.InverseComplexFFT( inAryCplx + inErrAcc );
    //        FloatM1D spectCapAry = MATH.ComplexFFT ( inErrAcc );
    
//                FloatM1D spectrumCorr ( bSz );
                FloatM1D logSpectrumCorr ( bSz );
                spectrumCorr = MATH.ComplexFFT ( inAryCplxCorr );
    //            logSpectrumCorr = 20 * MATH.Log ( MATH.Abs ( spectrumCorr +1e-18 ) );
    //            logSpectrumCorr -= MATH.Max ( logSpectrumCorr );
            IQCX.NormalizeToRss ( inAryCplxCorr );
            VP.Pick ( inAryCplxCorr , 0 , 2 , iAryA , 0 , 1 , srcSz  );
            VP.Pick ( inAryCplxCorr , 1 , 2 , qAryA , 0 , 1 , srcSz  );
            FloatS maxError = 0.0;
            ip3Results = CalculateIP3 ( logSpectrumAry , toneBin * 2 );
            FloatM h1h3Ratio = ip3Results.im3Power - ip3Results.fundamentalPower;
            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                if ( maxError > h1h3Ratio [ *si ] )
                    maxError = h1h3Ratio [ *si ];
            if ( maxError >-65 && k > 3 )
                TIME.Wait ( 0.001 );
//            cout << maxError;
            if ( maxError < -80 )
                {
                k = 16;
                }   
            }

	//return ( 0 );// TODO remove me.

        IntS j = calLevel * numValues;
        ++calLevel;
    //        cout << "   " << j << "   " << j3 << endl;
        for ( j1 = 0 ; j1 < maxLines  ; ++j1 )
            {
            calAry.SetValue (                2 * j1 + j     , spectrumCorr [       2 * toneBin * ( 1 + j1 )     ] );
            calAry.SetValue (                2 * j1 + j + 1 , spectrumCorr [       2 * toneBin * ( 1 + j1 ) + 1 ] );
            calAry.SetValue ( maxLines * 2 + 2 * j1 + j     , spectrumCorr [ bSz - 2 * toneBin * ( 1 + j1 )     ] );
            calAry.SetValue ( maxLines * 2 + 2 * j1 + j + 1 , spectrumCorr [ bSz - 2 * toneBin * ( 1 + j1 ) + 1 ] );       
            }

        // This is here to allow SMC+ breakpoints and reset button
        // functionality.
        // TODO:  Eventually, measurements and cal values should
        // be datalogged here.
        utl_IPinML iPins = UTL_GetInternalPinML(srcPort);
        utl_IPinMLIter iPinItr = iPins.Begin();
        int slot = (*iPinItr).GetBoardSlot();
        int chan = (*iPinItr).GetBoardChannel();
        DCV::GenericDlog::DLogPassMessage(slot, chan, 0/*testID*/, "", "");

        TIME.Wait ( 0.0001 );
        }  // for j3 (ttcalLevels)
    cout << endl;
//    savedSites = ActiveSites;
    inSz = calAry.GetSize ( ) / 2;
    IQCX.SetTwoToneFlag ( true );
//    RunTime.SetActiveSites ( *siteToSave );
//    Sites usedSite  = ActiveSites;
    IQCX.SaveIQCalFile ( srcPort , ttWaveId , splitMode , rfFreq , ifFreq , srcFiltFreq , inSz , calAry , rmsError );
//    RunTime.SetActiveSites ( savedSites );
    IQCX.SetTwoToneFlag ( false );
    RF.DeleteWaveform ( IDString );
    return ( 0 );
}
FloatM IQModulatorCalxy::CalcTimeDomainErrorTwoTone ( int spectrumSz , FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave )
    {
    //int j;
    int i;
   // int activeSz;
    FloatM1D cplxZero ( 2 );
    cplxZero = 0.0;
    IQCX.NormalizeToRss ( inWave );
    FloatM1D refSpectrum = MATH.ComplexFFT ( refWave );
    FloatM1D inSpectrum = MATH.ComplexFFT ( inWave );
    RotateWaveToReference ( inSpectrum , refSpectrum );  //get close
    inSpectrum  = MATH.InverseComplexFFT ( inSpectrum );
    inWave = inSpectrum;
    refSpectrum = refWave;
    IntS specSz = inSpectrum.GetSize ( ) / 4;
    inSpectrum.Resize  ( specSz , SV_CONTENT_KEEP );
    refSpectrum.Resize ( specSz , SV_CONTENT_KEEP );
    inSpectrum  = MATH.ComplexFFT ( inSpectrum  );
    refSpectrum = MATH.ComplexFFT ( refSpectrum );
   
//    inWave = MATH.InverseComplexFFT ( inSpectrum );
    UnsignedS arySz = inSpectrum.GetSize ();
    refSpectrum = CONV.CartesianToPolar ( refSpectrum , UNITS_DEGREES );
    inSpectrum = CONV.CartesianToPolar ( inSpectrum , UNITS_DEGREES );
    
    double maxMag;
    int maxBin;
    int binPm;
    int binPa;
    //int binNm;
    int binNa;
    maxMag = 0.0;
    double x;
    double y;
    double z;
    double *ptr_refSpectrum;
    double *ptr_inSpectrum;
    double *ptr_phaseLine;
    double *ptr_cplxSrcErr;
    double *zGarbage;
    SiteIter si = ActiveSites.Begin ( );
    refSpectrum[ *si ].GetPointers ( ptr_refSpectrum , zGarbage );
    for ( i = 0 ; i < arySz / 2 ; i += 2 )
        if ( ptr_refSpectrum [ i ] > maxMag )
            {
            maxMag = ptr_refSpectrum [ i ];
            maxBin = i;
            }
            
    binPm = maxBin;
    binPa = maxBin + 1;
    //binNm = arySz - maxBin;
    binNa = arySz - maxBin + 1;
    FloatM1D cplxSrcErr ( arySz );
    IntS stopTone = 6;
    
    FloatM angDiff;
    FloatS a1;
    FloatS a2;
    FloatM angAvg;
    for ( si = ActiveSites.Begin (  ) ; !si.End (  ) ; ++si ) 
        {
        inSpectrum [ *si ].GetPointers ( ptr_inSpectrum  , zGarbage );
        a1 = ptr_inSpectrum [ binPa ];
        a2 = ptr_inSpectrum [ binNa ];
        while ( a1 - a2 > 180.0 )
            a2 += 360.0;
        while ( a1 - a2 < -180.0 )
            a2 -= 360.0;
        angDiff [ *si ] = a2 - a1;
        angAvg [ *si ] = ( a1 + a2 ) / 2.0 - 45.0;
        }
    IQCX.Rotate ( arySz / 2 , inSpectrum );
    y = double ( arySz );
    FloatM1D phaseLine ( arySz );
    for ( si = ActiveSites.Begin (  ) ; !si.End (  ) ; ++si ) 
        {
        z = y * angDiff [ *si ] / double ( binPm );
        inSpectrum [ *si ].GetPointers ( ptr_inSpectrum  , zGarbage );
        phaseLine [ *si ].GetPointers ( ptr_phaseLine  , zGarbage );
        for ( i = 1 ; i < arySz ; i += 2 )
            {
            x = 0.5 * z * ( double ( i - 1 ) / y -0.5 ) - angAvg [ *si ];
            ptr_phaseLine [ i ] = x;
            ptr_phaseLine [ i - 1 ] = x;
            ptr_inSpectrum [ i ] += x ;
            }
        }
    IQCX.Rotate ( arySz / 2 , inSpectrum );
    
    inSpectrum = CONV.PolarToCartesian ( inSpectrum );
    FloatM1D cplxSrcPolar = inSpectrum;
    FloatM residualError = 0.0;
//    inWave = MATH.InverseComplexFFT ( inSpectrum );
    cplxSrcErr = 0.0;
    for ( si = ActiveSites.Begin (  ) ; !si.End (  ) ; ++si ) 
        {
        inSpectrum [ *si ].GetPointers ( ptr_inSpectrum  , zGarbage );
        cplxSrcErr [ *si ].GetPointers ( ptr_cplxSrcErr  , zGarbage );
        ptr_cplxSrcErr [ 0 ] = ptr_inSpectrum [ 0 ];
        ptr_cplxSrcErr [ 1 ] = ptr_inSpectrum [ 1 ];
        for ( i = binPm * 2 ; i < binPm * stopTone ; i += binPm )
            {
            ptr_cplxSrcErr [ i     ] = ptr_inSpectrum [ i     ];
            ptr_cplxSrcErr [ i + 1 ] = ptr_inSpectrum [ i + 1 ];
            residualError [ *si ] += ptr_inSpectrum [ i     ] * ptr_inSpectrum [ i     ] + ptr_inSpectrum [ i + 1 ] * ptr_inSpectrum [ i + 1 ];
            }
        for ( i = arySz - binPm * 2 ; i > arySz - binPm * stopTone ; i -= binPm )
            {
            ptr_cplxSrcErr [ i     ] = ptr_inSpectrum [ i     ];
            ptr_cplxSrcErr [ i + 1 ] = ptr_inSpectrum [ i + 1 ];
            residualError [ *si ] += ptr_inSpectrum [ i     ] * ptr_inSpectrum [ i     ] + ptr_inSpectrum [ i + 1 ] * ptr_inSpectrum [ i + 1 ];
            }
        }
    errWave = cplxSrcErr ;
// //cout << scalar1 << corr2 << endl;
    residualError = MATH.Sqrt ( residualError );
    return ( residualError );
    }



IntS IQModulatorCalxy::CompensateDragonRFSrcMagPhase ( int maxBin , int chirpIndex , FloatS &srcFourierFreq , FloatM1D &magPhaseCartesianSimulated )
{
    FloatM1D magLineSimulated;
    FloatM1D phaseLineSimulated;
    magLineSimulated.Resize   ( 2 * maxBin + 1 );
    phaseLineSimulated.Resize ( 2 * maxBin + 1 );
    FloatM cableLossFactor = 0.000027; //0.0000140;
    FloatM channelTiltFactor = 0.000000003;  //0.000000003; // 0.0000000012;
    FloatM phaseSlope  =  0.20;
    FloatM phaseCube =  -14.0;
    FloatM phaseFifth =  34.0;
    FloatM binLevel;
    FloatM binPhase;
    FloatM binPhaseCenterMag = 10.0;
    FloatM binPhaseCenterWidth = 1.0 ;
    FloatM x;
    int k;
    FloatM filterModelMaxFreq = FloatS ( chirpData [ chirpIndex ].srcFilterFreq ) * 0.8;

    for ( k = 0 ; k < 2 * maxBin + 1 ; ++k )
    {
        FloatM binFreq = ( srcFourierFreq * ( k - maxBin ));
        if ( binFreq != 0.0 )
            binLevel = channelTiltFactor * binFreq + MATH.Pow ( 10.0 , cableLossFactor * MATH.Sqrt ( MATH.Abs ( binFreq ) ) );
        else
            binLevel = 1.0;
        magLineSimulated.SetValue ( k , binLevel );
        x = binFreq / filterModelMaxFreq ;
        binPhase = phaseSlope * x  + phaseCube * x * x * x + phaseFifth * x * x * x * x * x ;
        phaseLineSimulated.SetValue ( k , binPhase );
    }
    VP.Pick ( magLineSimulated   , 0 , 1 , magPhaseCartesianSimulated , 0 , 2 , ( 2 * maxBin + 1 ) );
    VP.Pick ( phaseLineSimulated , 0 , 1 , magPhaseCartesianSimulated , 1 , 2 , ( 2 * maxBin + 1 ) );
    magPhaseCartesianSimulated = CONV.PolarToCartesian ( magPhaseCartesianSimulated );
    return ( 0 );

}
FloatS IQModulatorCalxy::GetSwgCableLoss ( FloatS toneSpacing )
    {
    FloatS cableLossFactor = 0.000027; //0.0000140;
    FloatS channelTiltFactor = 0.00000000;  //0.000000003; // 0.0000000012;
    FloatS binLevel;
    FloatS binFreq = toneSpacing / 2.0;
    binLevel = 20 * MATH.Log ( channelTiltFactor * binFreq + MATH.Pow ( 10.0 , cableLossFactor * MATH.Sqrt ( MATH.Abs ( binFreq ) ) ) );
    return ( binLevel );
    }
IntS IQModulatorCalxy::CorrectSystemGroupDelay ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcSampleRate , const FloatS awgFilterFreq , FloatM1D &groupDelaySaved , FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian, const BoolS &splitMode )
{
    int srcSz;
    int msrSz;
    //int idx;

    srcSz               = 40960;
    FloatS sff          = srcSampleRate / srcSz ;
    FloatS mff          = sff / 5;
    IntS   minBin       = 1;
    IntS   maxBin       = awgFilterFreq / sff;
    IntS   co           = 0;
    IntS   bs           = 1;
    IntS   bsc          = 2;
    FloatS df           = srcSampleRate > 200 MHz ? 4 * srcSampleRate / 5 : srcSampleRate;
    FloatS sf           = srcSampleRate;
    msrSz               = 2 * srcSz * df / srcSampleRate;
    FloatM as           = 4.2;
    IntS   mbs          = sff / mff ;
    FloatS moFreq       = ifFreq;
    IntS   mbo          = 2 + 5 * ( ifFreq / sff );
    FloatS srcFiltFreq  = awgFilterFreq;

    int i;
    int j;
    IntS k = 0;
    IntS l = 0;
    IntS s = 0;
    float angle = 0.0;
    float angleIncrement = 360.0/7.0;
    FloatM1D iChirpAry ;
    FloatM1D qChirpAry ;
    FloatM1D freqAry ;
    FloatM1D complexRf;
    FloatM1D cplxFreqRef;
    FloatM1D cplxFreqData;
    FloatM1D phaseLine;
    FloatM1D phaseRef;
    FloatM1D phaseLineAcc;
    FloatM1D phaseLineFinal;
    FloatM1D magLine;
    FloatM1D magLineAcc;
    FloatM1D magLineFinal;
   // int return_codes=0;
    StringS IDString = "esIstNichtAllesGoldWasGlaenzt";
    FloatS srcLevel = 0.0;
    FloatS peakToAvg = 0.0;
    UnsignedS averages = 256;
    FloatS bbFilterFreq = 199 MHz;
    FloatM1D capAry;
    complexRf.Resize ( 2 * msrSz );
    cplxFreqData.Resize ( 2 * ( 2 * maxBin + 1 ) );
    cplxFreqRef.Resize  ( 2 * ( 2 * maxBin + 1 ) );
    phaseLine.Resize ( 2 * maxBin + 1 );
    phaseLineAcc.Resize ( 2 * maxBin + 1 );
    phaseLineFinal.Resize ( 2 * maxBin + 1 );
    magLine.Resize ( 2 * maxBin + 1 );
    magLineAcc.Resize ( 2 * maxBin + 1 );
    magLineFinal.Resize ( 2 * maxBin + 1 );
    iChirpAry.Resize ( srcSz     , SV_CONTENT_LOSE );
    qChirpAry.Resize ( srcSz     , SV_CONTENT_LOSE );
    FloatM  rbRfCalF;
    FloatM1D cplxErrWave;
    cplxErrWave.Resize  ( 2 * srcSz );
    FloatM1D cplxSrcWave;
    cplxSrcWave.Resize  ( 2 * srcSz );

    FloatM1D cplxOne ( 2 );
    cplxOne.SetValue ( 0, 1.0 );
    cplxOne.SetValue ( 1, 0.0 );
    IQCX.ComplexSet ( cplxOne , 0 , cplxErrWave , 0 , 1 , srcSz );
IntS chirpIndex = 1;
    DefineRfSetupAndDisconnectTriggers ( srcPort ,  msrPort , "IQ2" , splitMode );
    SitesContext cxt ( iqCorrrectionSitesType );
    phaseLineFinal = 0.0;
    magLineFinal = 0.0;
    BoolS isRaven = IQCX.InventoryUnitPresent ( "RAVEN" );
//    RFFilterTypeS rfFilter = ( isRaven ? RF_FILTER_HIGH_PASS : RF_FILTER_LOW_PASS );
RFFilterTypeS rfFilter = RF_FILTER_LOW_PASS;
    FloatS digFiltFreq = ( isRaven ? FloatS ( 300 MHz ) : df );
DSPFilterTypeS dspFilter = DSP_FILTER_BYPASS; //( digFiltFreq == 150MHz ? DSP_FILTER_BANDPASS : DSP_FILTER_BYPASS );
    for ( angle = 0.0 ; angle < 359.0 ; angle += angleIncrement )
    {
        printf(".");
        phaseLineAcc = 0.0;
        magLineAcc = 0.0;
        for ( k = 0 ; k < 16 ; ++k )
        {
            s = MakeChirpScaled ( iChirpAry , qChirpAry , freqAry , FloatS ( angle ), chirpIndex , BoolS ( true ) , BoolS ( true ) , BoolS ( true ) , minBin , maxBin );
            VP.ComplexMultiply ( freqAry , 1 , cplxErrWave , 1 , cplxSrcWave , 1 , srcSz );
            cplxSrcWave = MATH.InverseComplexFFT ( cplxSrcWave );
            VP.Pick ( cplxSrcWave , 0 , 2 , iChirpAry , 0 , 1 , srcSz );
            VP.Pick ( cplxSrcWave , 1 , 2 , qChirpAry , 0 , 1 , srcSz );
            IQCX.NormalizeToRss( iChirpAry , qChirpAry );

            SitesContext cxt ( iqCorrrectionSitesType );
            RF.SelectSetup  ( "IQ2" );
            RF.StopAWG         ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);
            RF.DefineWaveform   (IDString, srcPort , sf , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform     (IDString, iChirpAry , qChirpAry , RF_TONE_1);
            RF.EnableModulation ( srcPort );
            RF.SetSource        (srcPort , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_SNR );
            RF.SelectSetup  ( "IQ2" );
            RF.SelectWaveform   (IDString, srcPort                                           , RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetMeasureUser   ( msrPort, srcPort == msrPort ? RF_INCIDENT : RF_SCALAR , srcPort == msrPort ? srcLevel : srcLevel + 6 , rfFreq - moFreq, 0.0 , RFFilterTypeS ( rfFilter ) , bbFilterFreq, bbFilterFreq , RF_PERFORMANCE_HIGH_SNR      );
//            RF.SetDigitizer     ( msrPort , df , IntS (msrSz), digFiltFreq , RF_HIGH_PRECISION , averages, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer     ( msrPort , df , IntS (msrSz), DSPFilterTypeS ( dspFilter ) , digFiltFreq , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , false );  
            RF.Prepare();
            RF.ConnectAWG       (srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
            RF.StartAWG         ( srcPort , RF_MODULATION_I_Q, RF_TONE_1);

            if(k<1)
                TIME.Wait(20 ms);// first measure
            TIME.Wait(2 ms);

            RF.StartMeasure     ( msrPort );
            RF.SetTimeout((msrSz/df)*averages*1.5);
            RF.Wait ( msrPort );

            RF.ReadTimeDomain   ( msrPort , RF_DATA_RAW, capAry, UTL_VOID);
            FloatM1D specCapAry = 20*MATH.Log(MATH.Abs ( MATH.ComplexFFT ( capAry ) ) +1e-18 );
/*            cplxFreqData.Resize ( freqAry.GetSize ( ) );
            IQCX.ResequenceToCplx ( capAry , cplxFreqData , mbo , mbs );
            cplxFreqData = MATH.ComplexFFT ( cplxFreqData );
            RotateWaveToReference ( freqAry , cplxFreqData );
            Rotate ( -maxBin * 2 , cplxFreqData );
            Rotate ( -maxBin * 2 , freqAry );
            VP.ComplexDivide ( cplxFreqData , 1 , freqAry , 1 , cplxFreqData , 1 , 2 * maxBin  );
            Rotate ( maxBin * 2 , cplxFreqData );
            Rotate ( maxBin * 2 , freqAry );
  */
          
            
            
            
            
            VP.Pick ( capAry , 0 , 1 , complexRf , 0 , 2 , msrSz );
            complexRf = MATH.ComplexFFT ( complexRf );
            Rotate ( mbo * 2 , complexRf );
            cplxFreqData = 0.0;
            if ( complexRf.GetSize ( ) == 2560 )
                TIME.Wait ( 1.0 );
            VP.Pick( complexRf , 0                       ,   mbs * 2 , cplxFreqData , 2 * maxBin     ,   2 , maxBin + 1 );
            VP.Pick( complexRf , 1                       ,   mbs * 2 , cplxFreqData , 2 * maxBin + 1 ,   2 , maxBin + 1 );
//            VP.Pick( complexRf , 2 * msrSz - mbs * 2     , - mbs * 2 , cplxFreqData , 2 * maxBin - 2 , - 2 , maxBin     );
//            VP.Pick( complexRf , 2 * msrSz - mbs * 2 + 1 , - mbs * 2 , cplxFreqData , 2 * maxBin - 1 , - 2 , maxBin     );
            VP.Pick( complexRf , 2 * msrSz - mbs * 2 * maxBin      ,  mbs * 2 , cplxFreqData , 0 , 2 , maxBin     );
            VP.Pick( complexRf , 2 * msrSz - mbs * 2 * maxBin  + 1 ,  mbs * 2 , cplxFreqData , 1 , 2 , maxBin     );

            VP.Pick( freqAry , 0                   ,   bsc , cplxFreqRef , 2 * maxBin     ,   2 , maxBin + 1 );
            VP.Pick( freqAry , 1                   ,   bsc , cplxFreqRef , 2 * maxBin + 1 ,   2 , maxBin + 1 );
            VP.Pick( freqAry , 2 * srcSz - bsc * maxBin     ,  bsc , cplxFreqRef , 0 ,  2 , maxBin     );
            VP.Pick( freqAry , 2 * srcSz - bsc * maxBin + 1 ,  bsc , cplxFreqRef , 1 ,  2 , maxBin     );


            IQCX.NormalizeToRss( cplxFreqData );
            RotateWaveToReference ( cplxFreqData , cplxFreqRef );

            VP.ComplexDivide ( cplxFreqData , 1 , cplxFreqRef , 1 , cplxFreqData , 1 , 2 * maxBin + 1 );
            cplxFreqData = CONV.CartesianToPolar ( cplxFreqData );
            VP.Pick( cplxFreqData , 1 , 2  , phaseLine , 0 , 1 , 2 * maxBin + 1 );
            VP.Pick( cplxFreqData , 0 , 2  , magLine , 0 , 1 , 2 * maxBin + 1 );

            double phaseOffset;
            double *pPhaseLine;
            double *zGarbage;

            j = int ( maxBin * 2 );
            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                phaseLine[ *si ].GetPointers ( pPhaseLine , zGarbage );
                phaseOffset = 0.0;
                for ( i = 0  ; i < j  ; ++i )
                {
                    if ( pPhaseLine [ i + 1 ] + phaseOffset <  pPhaseLine [ i ] - 180.0 )
                        phaseOffset += 360.0;
                    else if ( pPhaseLine [ i + 1 ] + phaseOffset >  pPhaseLine [ i ] + 180.0 )
                        phaseOffset -= 360.0;
                    pPhaseLine [ i + 1 ] += phaseOffset;
                }
            }

            i += 1;

            phaseRef = MATH.BestFitLine ( phaseLine );
            phaseLine = phaseLine - phaseRef;
            phaseLineAcc += phaseLine;
            magLineAcc += magLine;

        }
        phaseLineAcc = phaseLineAcc / FloatM ( double ( k ) );
        phaseLineFinal += phaseLineAcc;
        magLineFinal += magLineAcc;
    }
    phaseLineFinal = phaseLineFinal * angleIncrement / 360.0;
    magLineFinal.SetValue ( maxBin , ( magLineFinal [ maxBin - 1 ] + magLineFinal [ maxBin + 1 ] ) / 2.0 );
    magLineFinal =  MATH.Max ( magLineFinal ) / magLineFinal ;

    groupDelaySaved = phaseLineFinal;
    groupDelayCartesian = 1.0;
    VP.Pick (  groupDelaySaved , 0 , 1 , groupDelayCartesian    , 1 , 2 , 2 * maxBin + 1 );
    VP.Pick ( - groupDelaySaved , 0 , 1 , magPhaseErrorCartesian , 1 , 2 , 2 * maxBin + 1 );
    VP.Pick (     magLineFinal , 0 , 1 , magPhaseErrorCartesian , 0 , 2 , 2 * maxBin + 1 );
    groupDelayCartesian    = CONV.PolarToCartesian ( groupDelayCartesian );
    magPhaseErrorCartesian = CONV.PolarToCartesian ( magPhaseErrorCartesian );
    magPhaseErrorCartesian.SetValue ( 2 * maxBin     , 1 );
    magPhaseErrorCartesian.SetValue ( 2 * maxBin + 1 , 0 );
    RF.DeleteWaveform(IDString);
    return ( 0 );
}




IntS IQModulatorCalxy::MakeChirpScaled ( FloatM1D &iChirpAry , FloatM1D &qChirpAry , FloatM1D &freqAry , const FloatS angle , int chirpIndex , const BoolS upperSideband , const BoolS lowerSideband , const BoolS dcBin , const IntS minBin , const IntS maxBin )
{
    FloatM1D waveAry;
    int srcSz;
    //int msrSz;
    SiteIter siterator;
   // int sitecount;
    double as;
    FloatS sff    = FloatS ( chirpData [ chirpIndex ].srcFourierFreq );
    FloatS mff    = FloatS ( chirpData [ chirpIndex ].msrFourierFreq );
    IntS   co     = IntS   ( chirpData [ chirpIndex ].carrierOffsetBin );
    IntS   bs     = IntS   ( chirpData [ chirpIndex ].binSpacing );
    IntS   bsc    = IntS   ( chirpData [ chirpIndex ].binSpacingCplx );
    FloatS df     = FloatS ( chirpData [ chirpIndex ].digitizerFreq );
    FloatS sf     = FloatS ( chirpData [ chirpIndex ].sourceFreq );
    srcSz  =        ( chirpData [ chirpIndex ].srcSz );
    //msrSz  =        ( chirpData [ chirpIndex ].msrSz );
    as     =        ( chirpData [ chirpIndex ].angleScalar );
    FloatS srcFiltFreq  = FloatS ( chirpData [ chirpIndex ].srcFilterFreq );

    freqAry.Resize   ( srcSz * 2 , SV_CONTENT_LOSE );
    waveAry.Resize   ( srcSz * 2 , SV_CONTENT_LOSE );

    FloatM1D inAry ( 2 );
    inAry.SetValue ( 1 , FloatM ( angle ) );
    inAry.SetValue ( 0 , 1.0 );
    FloatS1D xAry ( 2 );
    xAry [ 0 ] = 1.0 ;
    double *pxAry , *zgarbage;
    xAry.GetPointers ( pxAry , zgarbage );
    FloatS1D fAry ( srcSz * 2 );
    double *pfAry ;
    fAry.GetPointers ( pfAry , zgarbage );
    FloatS1D yAry ( srcSz * 2 );
    double *pyAry ;
    yAry.GetPointers ( pyAry , zgarbage );
    int kk;
   // int ii;
    int ll;
    int mm;
    FloatM angleScalar = FloatM ( 2.95 );
    IntM i = IntM ( 2 * co );
    IntM j = i + 1;
    IntM k;
    IntM l;
    IntM m;

    if ( dcBin )
    {
        freqAry.Slice ( i , j ) = inAry ;
    }

    if ( upperSideband )
    {
        for  ( kk = minBin ; kk <= maxBin ; ++kk )
        {
            ll = co * 2 + bsc * kk;
            mm = ll + 1;
            pfAry [ ll ] = 1.0;
            pfAry [ mm ] = angle + double ( kk * kk ) / as ;
        }
    }

    if ( lowerSideband )
    {
        for ( kk = minBin ; kk <= maxBin ; ++kk )
        {
            ll = srcSz * 2 - ( co * 2 + bsc * kk );
            mm = ll + 1;
            pfAry [ ll ] = 1.0;
            pfAry [ mm ] = angle + double ( kk * kk ) / as ;
        }
    }
    freqAry =CONV.PolarToCartesian ( fAry );

    waveAry = MATH.InverseComplexFFT ( freqAry );
    VP.Pick ( waveAry , 0 , 2 , iChirpAry , 0 , 1 , srcSz );
    VP.Pick ( waveAry , 1 , 2 , qChirpAry , 0 , 1 , srcSz );

    IQCX.NormalizeToRss( iChirpAry , qChirpAry );

    return ( 0 );
}
IntS IQModulatorCalxy::InitData ( )
{
    //printf("Trace->InitData()\n");
    //int sz = sizeof(chirpData)/sizeof(chirpDataStruct);
    //printf("Size Of ChirpData %i\n", sz);
    
    chirpData.clear();
    IntS hummingBirdMultiplier = 2;
    chirpDataStructx tempdata;
    
    tempdata.srcFourierFreq    = IQC_10MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_10MHz_MSR_F_FREQ;
    tempdata.maxBin            = IQC_10MHz_MAX_BIN;
    tempdata.minBin            = IQC_10MHz_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_10MHz_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_10MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_10MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_10MHz_DIG_FREQ;
    tempdata.sourceFreq        = IQC_10MHz_SRC_FREQ;
    tempdata.msrSz             = IQC_10MHz_MSR_SZ;
    tempdata.srcSz             = IQC_10MHz_SRC_SZ;
    tempdata.angleScalar       = IQC_10MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_10MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_10MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_10MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_10MHz_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LO] = tempdata;
    
    tempdata.srcFourierFreq    = IQC_50MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_50MHz_MSR_F_FREQ;
    tempdata.maxBin            = IQC_50MHz_MAX_BIN;
    tempdata.minBin            = IQC_50MHz_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_50MHz_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_50MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_50MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_50MHz_DIG_FREQ;
    tempdata.sourceFreq        = IQC_50MHz_SRC_FREQ;
    tempdata.msrSz             = IQC_50MHz_MSR_SZ;
    tempdata.srcSz             = IQC_50MHz_SRC_SZ;
    tempdata.angleScalar       = IQC_50MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_50MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_50MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_50MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_50MHz_SRC_FILTER_FREQ;    
    chirpData[IQC_CHIRP_MD] = tempdata;
             
    tempdata.srcFourierFreq    = IQC_100MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_100MHz_MSR_F_FREQ;
    tempdata.maxBin            = IQC_100MHz_MAX_BIN;
    tempdata.minBin            = IQC_100MHz_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_100MHz_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_100MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_100MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_100MHz_DIG_FREQ;
    tempdata.sourceFreq        = IQC_100MHz_SRC_FREQ;
    tempdata.msrSz             = IQC_100MHz_MSR_SZ;
    tempdata.srcSz             = IQC_100MHz_SRC_SZ;
    tempdata.angleScalar       = IQC_100MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_100MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_100MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_100MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_100MHz_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_HI] = tempdata;

    tempdata.srcFourierFreq    = IQC_AC160_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_AC160_MSR_F_FREQ;
    tempdata.maxBin            = IQC_AC160_MAX_BIN;
    tempdata.minBin            = IQC_AC160_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_AC160_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_AC160_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_AC160_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_AC160_DIG_FREQ;
    tempdata.sourceFreq        = IQC_AC160_SRC_FREQ;
    tempdata.msrSz             = IQC_AC160_MSR_SZ;
    tempdata.srcSz             = IQC_AC160_SRC_SZ;
    tempdata.angleScalar       = IQC_AC160_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_AC160_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_AC160_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_AC160_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_AC160_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC160] = tempdata;

    tempdata.srcFourierFreq    = IQC_AC80_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_AC80_MSR_F_FREQ;
    tempdata.maxBin            = IQC_AC80_MAX_BIN;
    tempdata.minBin            = IQC_AC80_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_AC80_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_AC80_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_AC80_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_AC80_DIG_FREQ;
    tempdata.sourceFreq        = IQC_AC80_SRC_FREQ;
    tempdata.msrSz             = IQC_AC80_MSR_SZ;
    tempdata.srcSz             = IQC_AC80_SRC_SZ;
    tempdata.angleScalar       = IQC_AC80_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_AC80_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_AC80_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_AC80_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_AC80_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC80]  = tempdata;

    tempdata.srcFourierFreq    = IQC_AC40_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_AC40_MSR_F_FREQ;
    tempdata.maxBin            = IQC_AC40_MAX_BIN;
    tempdata.minBin            = IQC_AC40_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_AC40_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_AC40_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_AC40_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_AC40_DIG_FREQ;
    tempdata.sourceFreq        = IQC_AC40_SRC_FREQ;
    tempdata.msrSz             = IQC_AC40_MSR_SZ;
    tempdata.srcSz             = IQC_AC40_SRC_SZ;
    tempdata.angleScalar       = IQC_AC40_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_AC40_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_AC40_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_AC40_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_AC40_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC40]  = tempdata;

    tempdata.srcFourierFreq    = IQC_AC20_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_AC20_MSR_F_FREQ;
    tempdata.maxBin            = IQC_AC20_MAX_BIN;
    tempdata.minBin            = IQC_AC20_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_AC20_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_AC20_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_AC20_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_AC20_DIG_FREQ;
    tempdata.sourceFreq        = IQC_AC20_SRC_FREQ;
    tempdata.msrSz             = IQC_AC20_MSR_SZ;
    tempdata.srcSz             = IQC_AC20_SRC_SZ;
    tempdata.angleScalar       = IQC_AC20_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_AC20_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_AC20_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_AC20_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_AC20_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC20]  = tempdata;

    tempdata.srcFourierFreq    = IQC_TT_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_TT_MSR_F_FREQ;
    tempdata.maxBin            = IQC_TT_MAX_BIN;
    tempdata.minBin            = IQC_TT_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_TT_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_TT_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_TT_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_TT_DIG_FREQ;
    tempdata.sourceFreq        = IQC_TT_SRC_FREQ;
    tempdata.srcSz             = IQC_TT_SRC_SZ;
    tempdata.msrSz             = IQC_TT_MSR_SZ;
    tempdata.angleScalar       = IQC_TT_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_TT_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_TT_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_TT_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_TT_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_TT]= tempdata;

    tempdata.srcFourierFreq    = IQC_TT_250_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_TT_250_MSR_F_FREQ;
    tempdata.maxBin            = IQC_TT_250_MAX_BIN;
    tempdata.minBin            = IQC_TT_250_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_TT_250_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_TT_250_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_TT_250_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_TT_250_DIG_FREQ;
    tempdata.sourceFreq        = IQC_TT_250_SRC_FREQ;
    tempdata.srcSz             = IQC_TT_250_SRC_SZ;
    tempdata.msrSz             = IQC_TT_250_MSR_SZ;
    tempdata.angleScalar       = IQC_TT_250_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_TT_250_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_TT_250_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_TT_250_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_TT_250_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_TT_250]= tempdata;

    tempdata.srcFourierFreq    = IQC_CT_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_CT_MSR_F_FREQ;
    tempdata.maxBin            = IQC_CT_MAX_BIN;
    tempdata.minBin            = IQC_CT_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_CT_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_CT_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_CT_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_CT_DIG_FREQ;
    tempdata.sourceFreq        = IQC_CT_SRC_FREQ;
    tempdata.srcSz             = IQC_CT_SRC_SZ;
    tempdata.msrSz             = IQC_CT_MSR_SZ;
    tempdata.angleScalar       = IQC_CT_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_CT_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_CT_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_CT_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_CT_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_CT]= tempdata;

    tempdata.srcFourierFreq    = IQC_LTE245_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_LTE245_MSR_F_FREQ;
    tempdata.maxBin            = IQC_LTE245_MAX_BIN;
    tempdata.minBin            = IQC_LTE245_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_LTE245_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_LTE245_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_LTE245_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_LTE245_DIG_FREQ;
    tempdata.sourceFreq        = IQC_LTE245_SRC_FREQ;
    tempdata.srcSz             = IQC_LTE245_SRC_SZ;
    tempdata.msrSz             = IQC_LTE245_MSR_SZ;
    tempdata.angleScalar       = IQC_LTE245_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_LTE245_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_LTE245_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_LTE245_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_LTE245_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE245]= tempdata;

    tempdata.srcFourierFreq    = IQC_RVN_TT_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_RVN_TT_MSR_F_FREQ;
    tempdata.maxBin            = IQC_RVN_TT_MAX_BIN;
    tempdata.minBin            = IQC_RVN_TT_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_RVN_TT_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_RVN_TT_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_RVN_TT_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_RVN_TT_DIG_FREQ;
    tempdata.sourceFreq        = IQC_RVN_TT_SRC_FREQ;
    tempdata.srcSz             = IQC_RVN_TT_SRC_SZ;
    tempdata.msrSz             = IQC_RVN_TT_MSR_SZ;
    tempdata.angleScalar       = IQC_RVN_TT_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_RVN_TT_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQC_RVN_TT_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_RVN_TT_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQC_RVN_TT_SRC_FILTER_FREQ;
    chirpData[IQC_RVN_TT]= tempdata;

    return ( 0 );
}  
IntS IQModulatorCalxy::LinearRegessionXY (  FloatM1D &xAry , FloatM1D &yAry , FloatM &slope ,FloatM &offset )
{
    IntS length = xAry.GetSize ( );
    FloatM xAvg = MATH.Average ( xAry );
    FloatM yAvg = MATH.Average ( yAry );
    FloatM xSum = MATH.Sum ( xAry );
    FloatM ySum = MATH.Sum ( yAry );
    FloatM xySum  = MATH.Sum ( xAry * yAry );
    FloatM xSqSum = MATH.Sum ( xAry * xAry );
    FloatM sxx = xSqSum - ( xSum * xSum / length );
    FloatM sxy = xySum  - ( xSum * ySum / length );
    slope = sxy / sxx;
    offset = yAvg - slope * xAvg;
    return ( 0 );
}

IntS IQModulatorCalxy::Rotate ( int shift , FloatM1D &inAry )
{

    int arySz;
    arySz = inAry.GetSize ();
    if ( shift % arySz == 0 )
        return ( IntS ( arySz ) );

    while ( shift < 0 ) shift += arySz ;
    while ( shift >= arySz ) shift -= arySz;
    FloatM1D scratchAry ( arySz );
    VP.Pick ( inAry , shift , 1 , scratchAry , 0 , 1 , arySz - shift );
    VP.Pick ( inAry , 0 , 1 , scratchAry , arySz - shift , 1 , shift );
    inAry = scratchAry;
    return ( IntS ( arySz ) );
}

IntS IQModulatorCalxy::Rotate ( int shift , FloatS1D &inAry )
{
    int arySz;
    arySz = inAry.GetSize ();
    while ( shift < 0 ) shift += arySz ;
    while ( shift >= arySz ) shift -= arySz;
    if ( shift == 0 )
        return ( 0 );
    FloatS1D scratchAry ( arySz );
    if ( arySz == 0 )
        arySz =0;
    VP.Pick ( inAry , shift , 1 , scratchAry , 0 , 1 , arySz - shift );
    VP.Pick ( inAry , 0 , 1 , scratchAry , arySz - shift , 1 , shift );
    inAry = scratchAry;
    return ( IntS ( arySz ) );
}


BoolS IQModulatorCalxy::RfGenPresent ( IntS rfGenNumber )
{
    // Find SWGs used with RF
    IntS bytesRead;
    IntS bytes;
    IntS posOfRFGEN;
    IntS i;
    IntS j;
    IntS k;
    UnsignedS1D calDates ( 4 );
    IntS p;
    IntS l;
    StringS1D awgCfg ( 4 );
    StringS   genNumS;
    IntS      genNum;
    IntS file1;
    StringS cmd;
    StringS1D s(10);
    UnsignedS1D str( 256 );
    IntS cmdOk;
    StringS genNumIn = rfGenNumber.GetText ( );
    BoolS genFound = false;
    // There has to be a more robust way to do this.  bjw
    // However, the RF generators do not appear in the ConfigDisplay.py -disprsrc
    // output.
    cmd = "grep RFGEN /ltx/testers/" + SYS.GetTesterName() + "/pwrup/unison_config | grep _I | grep SWGHSB > /tmp/scratch.tmp ";
    cmdOk = SYS.Command ( cmd );
    if ( IO.Exist ( "/tmp/scratch.tmp" ) )
        {
        file1 = IO.Open ( "/tmp/scratch.tmp" , "r" );
        for ( i = 0 ; i < 4 ; ++i )
            {
            bytesRead = IO.ReadLine ( file1 , awgCfg [ i ] );
            bytes = IO.Scan ( awgCfg [ i ] , "%s %s %s %s %s %s %s" , s[0] , s[1] ,s[2] ,s[3] ,s[4] ,s[5] ,s[6] );
            if ( bytesRead < 1 ) break;
            if ( s[0] != ";" )
                {
                for ( j = 0 ; j < 7 ; ++j )
                    {
                    posOfRFGEN = s[j].Find ( "RFGEN" ) ;
                    if ( posOfRFGEN >= 0 )
                        {
                        if ( s[j].Find ( genNumIn ) > 0 )
                            genFound = true;
                        break;
                        }
                    }
                }
            if ( bytesRead < 1 ) break;
            }
        IO.Close ( file1 );
        cmd = "rm /tmp/scratch.tmp ";
        cmdOk = SYS.Command ( cmd );
        }
    return ( genFound );
    }

UnsignedS IQModulatorCalxy::GetAwghsbCalDate (  )
{
    // Find SWGs used with RF
    IntS bytesRead;
    IntS bytes;
    IntS posOfSWG;
    IntS i;
    IntS j;
    IntS k;
    UnsignedS1D calDates ( 4 );
    IntS p;
    IntS l;
    StringS1D awgCfg ( 4 );
    StringS1D slotNum ( 4 );
    IntS file1;
    StringS cmd;
    StringS1D s(10);
    UnsignedS1D str( 256 );
    IntS cmdOk;
    slotNum = "x";
    cmd = "grep RFGEN /ltx/testers/" + SYS.GetTesterName() + "/pwrup/unison_config | grep _I | grep SWGHSB > /tmp/scratch.tmp ";
    cmdOk = SYS.Command ( cmd );
    if ( IO.Exist ( "/tmp/scratch.tmp" ) )
    {
        file1 = IO.Open ( "/tmp/scratch.tmp" , "r" );
        for ( i = 0 ; i < 4 ; ++i )
        {
            bytesRead = IO.ReadLine ( file1 , awgCfg [ i ] );
            bytes = IO.Scan ( awgCfg [ i ] , "%s %s %s %s %s %s %s" , s[0] , s[1] ,s[2] ,s[3] ,s[4] ,s[5] ,s[6] );
            if ( bytesRead < 1 ) break;
            if ( s[0] != ";" )
            {
                for ( j = 1 ; j < 7 ; ++j )
                {
                    posOfSWG = s[j].Find ( "WGHSB" ) ;
                    if ( posOfSWG > 0 )
                    {
                        s[j].Replace ( 0 , 6 , "" );
                        l = s[j].Length();
                        p = s[j].Find ( "_" );
                        s[j].Replace ( p , l - p , "" );
                        slotNum [ i ] = s[j];
                        break;
                    }
                }
            }
            if ( bytesRead < 1 ) break;
        }
        IO.Close ( file1 );
        cmd = "rm /tmp/scratch.tmp ";
        cmdOk = SYS.Command ( cmd );
    }


    for ( i = 0 ; i < 4 ; ++i )
    {
        s = "";
        if ( slotNum [ i ] != "x" )
            // TODO:  update to look for getenv("CALFILES")
            if ( IO.Exist ( "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/awghsb-" + slotNum [ i ] ) )
            {
                file1 = IO.Open ( "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/awghsb-" + slotNum [ i ] , "r" );
                UnsignedS byte;
                l=0;
                bytes = IO.Read ( file1 , str , BIG_ENDIAN_UNS32 );
                IO.Close ( file1 );
                for ( j = 0 ; j < 64 ; ++j )
                {
                    for ( k = 0 ; k < 4 ; ++k )
                    {
                        byte = ( str [ j ] >> ( 8 * ( 3 - k ) ) ) & 0xFF;
                        if ( byte >= 0x30 and byte <= 0x39 )
                        {
                            l += 1;
                            s[0] = s[0] + CONV.UnsignedToString ( byte &0xF );
                        }
                        else
                        {
                            l = 0;
                            s[0] = "";
                        }
                        if ( l >= 10 )
                            break;
                    }
                    if ( l >= 10 )
                        break;
                }
            }
        calDates [i] = CONV.StringToUnsigned ( s[0] );
    }

    return ( MATH.Max ( calDates ) );
}

UnsignedS IQModulatorCalxy::GetDragonRfCalDate ( )
{
    UnsignedS1D str( 8 );
    UnsignedS calDate;
    IntS bytes;
    IntS file1;
    // TODO:  update to look for getenv("CALFILES")
    if ( IO.Exist ( "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration"  ) )
    {
        file1 = IO.Open ( "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration" , "r" );
        UnsignedS byte;
        bytes = IO.Read ( file1 , str , NO_CONVERT );
        IO.Close ( file1 );
        calDate = ( ( str [ 3 ] << 16 ) & 0xFFFF0000 ) + ( ( str [ 2 ] >> 16 ) & 0xFFFF );
    }
    return ( calDate );
}


UnsignedS PortIsOdd   (const UnsignedS sPort)
{
    // return 1 if odd, 0 if even
    if (sPort % 2) return(1);
    return(0);
}

UnsignedS PortIsZero   (const UnsignedS sPort)
{
    // return 1 if odd, 0 if even
    if (sPort == 0) return(1);
    return(0);
}


UnsignedM IQModulatorCalxy::GetGenNums ( PinM SRC , BoolS splitMode )
{
    // set deskew per site
    SitesContext cxt ( iqCorrrectionSitesType );

    UnsignedS   srcGenI;
    UnsignedM   srcGen;
    
    UnsignedM   srcChan     = GetChanNum ( SRC );

    BoolS       firstOdd    = true;
    BoolS       firstEven   = true;

    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        if (splitMode)
        {
            firstOdd = true;
            firstEven = true;
        } //RF_GEN_SPLIT mode only uses gen 1 or 2
        if (PortIsOdd (srcChan[*si]) )
        {
            if  (firstOdd)
            {
                srcGen [*si] = 1;
                firstOdd  = false;
            }
            else
            {
                srcGen [*si] = 3;
            }   //RF_GEN_PER_PORT mode
        }
        else
        {
            if  (firstEven)
            {
                srcGen [*si] = 2;
                firstEven = false;
            }
            else
            {
                srcGen [*si] = 4;
            }   //RF_GEN_PER_PORT mode
        }
        srcGenI = srcGen [*si];
    }
    return (srcGen);
}


IntS IQModulatorCalxy::RotateWaveToReference ( FloatM1D &inWave , FloatM1D &refWave )
{
    //int i;
    int arySz;
    arySz = inWave.GetSize( 1 );
    FloatM1D corWave ( arySz );
    VP.Pick ( inWave , 1 , 2 , corWave , 1 , 2 , arySz / 2 );
    corWave *= -1;
    VP.Pick ( inWave , 0 , 2 , corWave , 0 , 2 , arySz / 2 );
    VP.ComplexMultiply ( refWave , 1 ,corWave , 1 , corWave , 1 , arySz / 2 );
    corWave = MATH.InverseComplexFFT ( corWave );
    IntM maxIndex;
    maxIndex = VP.IndexAbsMax ( corWave , 1 , arySz );
    inWave = MATH.InverseComplexFFT ( inWave );
    FloatS1D t ( arySz );
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        int s ;
        s = -maxIndex [ *si ];
        s = 2 * ( s / 2 );
        t = inWave [ *si ];
        Rotate ( s , t );
        inWave [ *si ] = t;
    }
    inWave = MATH.ComplexFFT ( inWave );

    return ( arySz );
}

UnsignedS IQModulatorCalxy::SComplexMultiply (  FloatM1D &inAry1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length )
{
    FloatM1D in1 ( length * 2 );
    FloatM1D in2 ( length * 2 );

    FloatM1D s ( length );
    s = inAry1 [ 0 ];
    VP.Pick  ( s , 0 , 1 , in1 , 0 , increment2 * 2 , length );
    s = inAry1 [ 1 ];
    VP.Pick  ( s , 0 , 1 , in1 , 1 , increment2 * 2 , length );
    VP.Pick ( inAry2 , offset2 * 2      ,increment2 * 2 , in2 , 0 , 2 , length );
    VP.Pick ( inAry2 , offset2 * 2 + 1 , increment2 * 2 , in2 , 1 , 2 , length );
    in1 = MATH.ComplexMultiply ( in1 , in2 );
    VP.Pick ( in1 , 0 , 2 , outAry , offset3 * 2     , increment3 * 2 , length );
    VP.Pick ( in1 , 1 , 2 , outAry , offset3 * 2 + 1 , increment3 * 2 , length );
    return  ( length );
}

UnsignedS IQModulatorCalxy::ComplexDivide (  FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length )
{
    FloatM1D in1 ( length * 2 );
    FloatM1D in2 ( length * 2 );
    VP.Pick ( inAry1 , offset1 * 2     , increment1 * 2 , in1 , 0 , 2 , length );
    VP.Pick ( inAry1 , offset1 * 2 + 1 , increment1 * 2 , in1 , 1 , 2 , length );
    VP.Pick ( inAry2 , offset2 * 2     , increment2 * 2 , in2 , 0 , 2 , length );
    VP.Pick ( inAry2 , offset2 * 2 + 1 , increment2 * 2 , in2 , 1 , 2 , length );
    in1 = MATH.ComplexDivide  ( in1 , in2 );
    VP.Pick ( in1 , 0 , 2 , outAry , offset3 * 2     , increment3 * 2 , length );
    VP.Pick ( in1 , 1 , 2 , outAry , offset3 * 2 + 1 , increment3 * 2 , length );
    return  ( length );
}

UnsignedS IQModulatorCalxy::ComplexSet ( FloatM1D &inVal , int offset1 , FloatM1D &outAry , int offset2 , int increment2 , int length )
    {
    FloatM s;
    FloatM1D scr ( length * 2 );
    s = inVal [ 2 * offset1     ];
    VP.Set ( s , scr , 1 , length );
    VP.Pick ( scr , 0 , 1 , outAry , offset2 * 2     , increment2 * 2 , length );
    s = inVal [ 2 * offset1 + 1 ];
    VP.Set ( s , scr , 1 , length );
    VP.Pick ( scr , 0 , 1 , outAry , offset2 * 2 + 1 , increment2 * 2 , length );
    return ( length);
    }
UnsignedS IQModulatorCalxy::ComplexSet ( FloatS1D &inVal , int offset1 , FloatS1D &outAry , int offset2 , int increment2 , int length )
    {
    FloatS s;
    FloatS1D scr ( length );
    s = inVal [ 2 * offset1     ];
    VP.Set ( s , scr , 1 , length );
    VP.Pick ( scr , 0 , 1 , outAry , offset2 * 2     , increment2 * 2 , length );
    s = inVal [ 2 * offset1 + 1 ];
    VP.Set ( s , scr , 1 , length );
    VP.Pick ( scr , 0 , 1 , outAry , offset2 * 2 + 1 , increment2 * 2 , length );
    return ( length);
    }

double IQModulatorCalxy::AvgSegment ( double *inAry , int indexStart , int indexStop )
    {
    double avgVal;
    int i;
    avgVal = 0.0;
    for ( i = indexStart ; i < indexStop ; ++i )
        avgVal += inAry [ i ];
    avgVal /= ( 1 + indexStop - indexStart );
    return ( avgVal );
    }
IntS IQModulatorCalxy::ResequenceToCplx ( FloatM1D &capAry , FloatM1D &cplxAry , UnsignedS carrierBin , UnsignedS rat )
    {
    UnsignedS capArySz = capAry.GetSize ( );
    UnsignedS cplxArySz = cplxAry.GetSize ( );
    FloatM1D capSpectrum ( capArySz * 2 );
    FloatM1D cplxSpectrum ( cplxArySz );
    capSpectrum = 0.0;
    VP.Pick ( capAry , 0 , 1 , capSpectrum , 0 , 2 , capArySz );
    capSpectrum = MATH.ComplexFFT ( capSpectrum );
    Rotate ( carrierBin * 2 , capSpectrum );
    UnsignedS cnt = ( cplxArySz  < capArySz / rat ? cplxArySz / 4 : capArySz / 4 / rat );
    VP.Pick ( capSpectrum , 0                          ,   rat * 2 , cplxSpectrum , 0 , 2 , cnt );
    VP.Pick ( capSpectrum , 1                          ,   rat * 2 , cplxSpectrum , 1 , 2 , cnt );
    VP.Pick ( capSpectrum , ( capArySz - rat * cnt ) * 2     ,  rat * 2 , cplxSpectrum , cplxArySz - cnt * 2     , 2 , cnt );
    VP.Pick ( capSpectrum , ( capArySz - rat * cnt ) * 2 + 1 ,  rat * 2 , cplxSpectrum , cplxArySz - cnt * 2 + 1 , 2 , cnt );
    cplxAry = MATH.InverseComplexFFT ( cplxSpectrum );
    return ( 0 );
    }

UnsignedS IQModulatorCalxy::GreatestCommonFactor ( UnsignedS inA , UnsignedS inB )
    {
    UnsignedS   i;
    UnsignedS   j;
    UnsignedS   k;

    i = inA;
    j = inB;

    for  ( k = i % j ;  k > 0 ; k = i % j )
    {
        i = j;
        j = k;
    }
    return ( j ) ;
    }




IntS IQModulatorCalxy::SaveIQCalFile ( const PinM &srcPort , const StringS &wfmName, const BoolS &splitMode , const FloatS &rfFreq , const FloatS &ifFreq , const FloatS &srcFiltFreq , IntS &inSz , FloatM1D &inErrAcc , FloatM &rmsError )
    {
    IntS intRfFreq;
    intRfFreq = int (rfFreq * 1.0e-6 );
    IntS intIfFreq;
    intIfFreq = int (ifFreq * 1.0e-3 );
    IntS intFilt;
    intFilt = int ( srcFiltFreq * 1.0e-6 );
    UnsignedM genNums = GetGenNums (  srcPort , splitMode );
    UnsignedS uTime = time ( NULL );
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS x;
    StringS1D awgChanName ( 4 );
    IntS j = 0;
    IntS uDate = time ( NULL );
 //cout << endl;
    SiteIter sKeep;
    FloatS leastErr = 1000000.0;
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        if ( leastErr > rmsError [ *si ])
            {
            leastErr = rmsError [ *si ];
            sKeep = si;
            }
    
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {
        awgCalDate = IQCX.GetAwghsbCalDate ( );
        rfCalDate = IQCX.GetDragonRfCalDate ( );
        
        IqCorrectionPathName = GetIqCorrectionPathName ( ); //"/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/"+SYS.GetProgramFileName();

        if ( !IO.Exist ( IqCorrectionPathName ) );
            {
	      StringS cmd1 =  "mkdir -p " + IqCorrectionPathName;
	      cout << " SYS.Command (" << cmd1 <<")"<<endl;
            SYS.Command( cmd1 );
	      StringS cmd2 =  "chmod 777 " + IqCorrectionPathName;
            SYS.Command (cmd2 );
 	      cout << " SYS.Command (" << cmd2 <<")"<<endl;

	      ///SYS.Command( "mkdir -p " + IqCorrectionPathName );
	      ///SYS.Command ( "chmod 777 " + IqCorrectionPathName );
            }

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString ( intRfFreq ) + "_" + CONV.IntToString ( intFilt ) + "_" + CONV.UnsignedToString ( genNums [ *si ] ) + "_" + CONV.UnsignedToString ( splitMode ) ;
 //TIME.StartTimer ( ); 
        IntS file1 = IO.Open ( calPath , "w" );
//        cout << IO.GetErrorText ( IO.GetErrorNumber ( ) ) << endl << calPath << endl;
        if ( twoToneFlag ) IO.Print ( file1 , "0 \n" );
        IO.Print ( file1 , "%d \n" , uDate );
        IO.Print ( file1 , "%d \n" , inSz * 2 );
        if ( twoToneFlag )
            {
            IO.Print ( file1 , "%u \n" , ttCalLevels );
            IO.Print ( file1 , "%f \n" , ttCalIncrement );
            IO.Print ( file1 , "%f \n" , ttSrcMinimum );
            }
        SiteIter sSaved;
        sSaved = splitMode ? sKeep : si;
        IO.Print ( file1 , "%15.8e \n" , inErrAcc [ *sSaved ] );
        IO.Close ( file1 );
        ++j;
        cout << calPath << " saved.\n    With residual error: " << rmsError [ *sSaved ] * 100 << "pct. \n\n" << endl;
        rmsIqError [ *si ] = rmsError [ *sSaved ] * 100.0;
        }
//cout << "cal time " << TIME.StopTimer ( ) << endl;
    calibratedSite = *sKeep;
    calibratedSiteAs_IntS = SiteToInteger ( sKeep );    
    return ( 0 );
    }

IntS IQModulatorCalxy::ReadIQCalFile( const PinM& srcPort , const StringS& wfmName , FloatM1D &inErrAcc , int inSz , const FloatS rfFreq , const FloatS srcFiltFreq , const FloatS srcRate , const BoolS &splitMode )
{
   // int i;
    int j;
    int chirpIndex;
    IntS retValue = 0;
//    int inSz;
    inErrAcc.Resize ( inSz , SV_CONTENT_LOSE );
    FloatS1D inAry;
    inAry.Resize ( inSz , SV_CONTENT_LOSE );
    
    IntS intRfFreq;
    intRfFreq = int (rfFreq * 1.0e-6 );
    UnsignedM genNums = GetGenNums ( srcPort , splitMode );
    if ( splitMode )
        genNums = 1;
    UnsignedS numValues;
    UnsignedS uTime = time ( NULL );
    UnsignedS IqCalDate;
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS x;
    StringS1D awgChanName ( 4 );
    j = 0;
    IntS uDate = time ( NULL );

    chirpIndex = ( srcFiltFreq > 50.0 MHz ? IQC_CHIRP_HI :
                   srcFiltFreq > 10.0 MHz ? IQC_CHIRP_MD : IQC_CHIRP_LO );
                              
    IntS intFilt;
    intFilt = int ( chirpData [ chirpIndex ].srcFilterFreq * 1.0e-6 );
                 
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        { 
        awgCalDate = IQCX.GetAwghsbCalDate ( );
        rfCalDate = IQCX.GetDragonRfCalDate ( );
        
        IqCorrectionPathName = GetIqCorrectionPathName ( );//"/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/"+SYS.GetProgramFileName();
        if ( IO.Exist ( IqCorrectionPathName ) );
        else
            {
	      StringS cmd1 =  "mkdir -p " + IqCorrectionPathName;
	      cout << " SYS.Command (" << cmd1 <<")"<<endl;
            SYS.Command( cmd1 );
	      StringS cmd2 =  "chmod 777 " + IqCorrectionPathName;
            SYS.Command (cmd2 );
 	      cout << " SYS.Command (" << cmd2 <<")"<<endl;
	      //SYS.Command( "mkdir -p " + IqCorrectionPathName );
	      //SYS.Command ( "chmod 777 " + IqCorrectionPathName );
            }
        
        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString ( intRfFreq ) + "_" + CONV.IntToString ( intFilt ) + "_" + CONV.UnsignedToString ( genNums [ *si ] ) + "_" + CONV.UnsignedToString ( splitMode && !twoToneFlag ) ;

        if ( IO.Exist ( calPath ) )
            {
            IntS file1 = IO.Open ( calPath , "r" );
            IO.Scan ( file1 , "%u" , IqCalDate );
            if ( IqCalDate == 0 )
                IO.Scan ( file1 , "%u" , IqCalDate );
            IO.Close ( file1 );
            if ( IqCalDate < awgCalDate || IqCalDate < rfCalDate )
                retValue = 1;
            }
        else     
            return ( 2 );

        cout << "IQ Correction Factors read from:" << endl;
        cout << calPath << endl;
            
        IntS file1 = IO.Open ( calPath , "r" );
        BoolS twoToneLevelStored = false;
        IO.Scan ( file1 , "%u" , IqCalDate );
        if ( IqCalDate == 0 )
            {
            IO.Scan ( file1 , "%u" , IqCalDate );
            twoToneLevelStored = true;
            }
        IO.Scan ( file1 , "%u" , numValues );
        if ( twoToneLevelStored )
            {
            IO.Scan ( file1 , "%u" , ttCalLevels );
            IO.Scan ( file1 , "%f" , ttCalIncrement );
            IO.Scan ( file1 , "%f" , ttSrcMinimum );
            }
        BoolS shrinkAry = false;
        if ( numValues > inSz )
            {
            inAry.Resize ( numValues );
            shrinkAry = true;
            }
            
        inAry = 0;
        IO.Scan ( file1 , "%f" , inAry );
        if ( shrinkAry )
            inAry.Resize ( inSz , SV_CONTENT_KEEP );
        if ( inAry.GetSize ( ) > numValues )
            {
            FloatS1D avgValue = MATH.ComplexFFT ( inAry.Slice ( 0 ,numValues - 1 ) );
            VP.SAdd ( avgValue [ 0 ] , inAry.Slice ( numValues , inAry.GetSize ( ) - 1 ) , 2 , inAry.Slice ( numValues  , inAry.GetSize ( ) - 1 ) , 2 , ( inAry.GetSize ( ) - numValues ) / 2 );
            VP.SAdd ( avgValue [ 1 ] , inAry.Slice ( numValues + 1 , inAry.GetSize ( ) - 1 ) , 2 , inAry.Slice ( numValues + 1 , inAry.GetSize ( ) - 1 ) , 2 , ( inAry.GetSize ( ) - numValues ) / 2  );
            }
        inErrAcc [ *si ] = inAry;
        IO.Close ( file1 );
        ++j;
        } 
        return ( retValue );    
}

IntS IQModulatorCalxy::ReadWaveErrorFile_TwoTone_General  ( const PinM& srcPort , const StringM& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS toneSpacing , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode )
{
    int i;
    int j1;
    int j2;
    //int inSz;
    //inSz = 2 * iAry.GetSize ( );
    IntS maxLines = toneSpacing < msrRate / 10 ? 5 : ( toneSpacing < msrRate / 8 ? 4 : 3 );
    IntS numValues = maxLines * 4;
    IntS calArySz = ttCalLevels * numValues;
    IntS retValue = 0;
    FloatM1D refAry ( calArySz ) ;
    FloatM1D mrxAry ( calArySz ) ;
    IQCX.SetTwoToneFlag ( true );
    SiteIter si;
    Sites usedSites = ActiveSites;
    for ( si = usedSites.Begin ( ) ; !si.End ( ) ; ++si )
        {
        RunTime.SetActiveSites ( *si );
        retValue = IQCX.ReadIQCalFile( srcPort  , wfmName [ *si ] , mrxAry   , calArySz , rfFreq , srcFiltFreq , srcRate , splitMode );
        RunTime.SetActiveSites ( usedSites );
        refAry [ *si ] = mrxAry [ * si ];
        }
    RunTime.SetActiveSites ( usedSites );
    IQCX.SetTwoToneFlag ( false );
    
    if ( retValue == 1 )
        {
        cout << "WARNING!!! Two Tone Calfactors are stale.  Two tone im3 products my be higher than expected." << endl << endl;
        }
//    IntS numValues = refAry.GetSize ( );
    UnsignedS gcf = IQCX.GreatestCommonFactor ( UnsignedS ( int ( toneSpacing ) ) , UnsignedS ( int ( srcRate ) ) );
    IntS toneBin = toneSpacing / gcf;
    IntS blockSz = srcRate / gcf;
    for ( i = 1 ; i < 9 ; i *= 2 )
        if ( ( ( i * blockSz ) % 8 ) == 0 ) break ;
    toneBin *= i;
    blockSz *= i * 2;
    IntS arySz = blockSz * ttCalLevels;
//    IntS maxLines = arySz / blockSz;
    IntS j = ttCalLevels * numValues;
    FloatM1D calAry ( arySz );

    if ( retValue == 2 )
        {
        cout << endl << "WARNING!!! Two Tone Calfactors do not exist.  Two tone source im3 products will be higher than expected." << endl;
        for ( j2 = 0 ; j2 < ttCalLevels  ; ++j2 )
            {
            for ( j1 = 0 ; j1 < 1  ; ++j1 )
                {
                
                calAry.SetValue (           toneBin * ( 1 + j1 ) + blockSz * j2     , MATH.Sqrt ( 0.125 ) );
                calAry.SetValue (           toneBin * ( 1 + j1 ) + blockSz * j2 + 1 , MATH.Sqrt ( 0.125 ) );
                calAry.SetValue ( blockSz - toneBin * ( 1 + j1 ) + blockSz * j2     , MATH.Sqrt ( 0.125 ) );
                calAry.SetValue ( blockSz - toneBin * ( 1 + j1 ) + blockSz * j2 + 1 , MATH.Sqrt ( 0.125 ) );
                }
            calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) = MATH.InverseComplexFFT ( calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) );
            }
        }
    else
        {
        for ( j2 = 0 ; j2 < ttCalLevels  ; ++j2 )
            {
            for ( j1 = 0 ; j1 < maxLines  ; ++j1 )
                {
                
                calAry.SetValue (           toneBin * ( 1 + j1 ) + blockSz * j2     , refAry [                2 * j1 + j2 * 4 * maxLines      ] );
                calAry.SetValue (           toneBin * ( 1 + j1 ) + blockSz * j2 + 1 , refAry [                2 * j1 + j2 * 4 * maxLines  + 1 ] );
                calAry.SetValue ( blockSz - toneBin * ( 1 + j1 ) + blockSz * j2     , refAry [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines      ] );
                calAry.SetValue ( blockSz - toneBin * ( 1 + j1 ) + blockSz * j2 + 1 , refAry [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines  + 1 ] );
                }
            calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) = MATH.InverseComplexFFT ( calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) );
            }
        }
    VP.Pick ( calAry , 0 , 2 , iAry , 0 , 1 , arySz / 2 );
    VP.Pick ( calAry , 1 , 2 , qAry , 0 , 1 , arySz / 2 );
      
    return ( retValue );
}
IntS IQModulatorCalxy::ReadWaveErrorFile_TwoTone_General  ( const PinM& srcPort , const StringM& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS toneSpacing , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedM aryOffset , const BoolS &splitMode )
{
    int i;
    int j1;
    int j2;
    //int inSz;
    //inSz = 2 * iAry.GetSize ( );
    IntS maxLines = toneSpacing < msrRate / 10 ? 5 : ( toneSpacing < msrRate / 8 ? 4 : 3 );
    IntS numValues = maxLines * 4;
    IntS calArySz = ttCalLevels * numValues;
    IntS retValue = 0;
    FloatM1D refAry ( calArySz ) ;
    FloatM1D mrxAry ( calArySz ) ;
    IQCX.SetTwoToneFlag ( true );
    SiteIter si;
    SiteContextTypeS oldSitesType = iqCorrrectionSitesType;
    Sites usedSites = ActiveSites;
    for ( si = usedSites.Begin ( ) ; !si.End ( ) ; ++si )
        {
        iqCorrrectionSitesType = LOADED_SITES_TYPE;
        RunTime.SetActiveSites ( *si );
        retValue = IQCX.ReadIQCalFile( srcPort  , wfmName [ *si ] , mrxAry   , calArySz , rfFreq , srcFiltFreq , srcRate , splitMode );
        RunTime.SetActiveSites ( usedSites );
        iqCorrrectionSitesType = oldSitesType;
        refAry [ *si ] = mrxAry [ * si ];
        }
    RunTime.SetActiveSites ( usedSites );
    IQCX.SetTwoToneFlag ( false );
    PinM awgPins , digPins;
    RF.GetDSPLoopbackPins ( srcPort , RF_MODULATION_I , RF_TONE_1 , awgPins , digPins );
    if ( retValue == 1 )
        {
        cout << "WARNING!!! Two Tone Calfactors are stale.  Two tone im3 products my be higher than expected." << endl << endl;
        }
//    IntS numValues = refAry.GetSize ( );
    UnsignedS gcf = IQCX.GreatestCommonFactor ( UnsignedS ( int ( toneSpacing ) ) , UnsignedS ( int ( srcRate ) ) );
    IntS toneBin = toneSpacing / gcf;
    IntS blockSz = srcRate / gcf;
    for ( i = 1 ; i < 9 ; i *= 2 )
        if ( ( ( i * blockSz ) % 8 ) == 0 ) break ;
    toneBin *= i;
    blockSz *= i * 2;
    IntS arySz = blockSz; // * ttCalLevels;
//    IntS maxLines = arySz / blockSz;
    IntS j = ttCalLevels * numValues;
    FloatM1D calAry ( arySz );

    if ( retValue == 2 )
        {
        cout << endl << "WARNING!!! Two Tone Calfactors do not exist.  Two tone source im3 products will be higher than expected." << endl;
        for ( j1 = 0 ; j1 < 1  ; ++j1 )
            {
            calAry.SetValue (           toneBin * ( 1 + j1 )     , MATH.Sqrt ( 0.125 ) );
            calAry.SetValue (           toneBin * ( 1 + j1 ) + 1 , MATH.Sqrt ( 0.125 ) );
            calAry.SetValue ( blockSz - toneBin * ( 1 + j1 )     , MATH.Sqrt ( 0.125 ) );
            calAry.SetValue ( blockSz - toneBin * ( 1 + j1 ) + 1 , MATH.Sqrt ( 0.125 ) );
            }
        calAry = MATH.InverseComplexFFT ( calAry );
//        calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) = MATH.InverseComplexFFT ( calAry.Slice ( int ( j2 * blockSz ) , int ( j2 * blockSz ) + blockSz - 1 ) );
        }
    else
        {
        FloatS1D refMax ( arySz );
        FloatS1D refMin ( arySz );
        FloatS err1;
        FloatS err2;
        FloatS err3;
        FloatS err4;
        FloatS maxErr1 = -1;
        FloatS maxErr2 = -1;
        FloatS maxErr3 = -1;
        FloatS maxErr4 = -1;
        FloatS minErr1 =  1;
        FloatS minErr2 =  1;
        FloatS minErr3 =  1;
        FloatS minErr4 =  1;
        Sites usedSites = ActiveSites;
        if ( splitMode )
              for ( j1 = 0 ; j1 < 1  ; ++j1 )
                {
                refMax [                2 * j1     ] = -1;
                refMax [                2 * j1 + 1 ] = -1;
                refMax [ maxLines * 2 + 2 * j1     ] = -1;
                refMax [ maxLines * 2 + 2 * j1 + 1 ] = -1;
                refMin [                2 * j1     ] = -1;
                refMin [                2 * j1 + 1 ] = -1;
                refMin [ maxLines * 2 + 2 * j1     ] = -1;
                refMin [ maxLines * 2 + 2 * j1 + 1 ] = -1;
                }
       
        for ( si = usedSites.Begin ( ) ; !si.End ( ) ; ++si )
            {
            j2 = aryOffset[*si];
            if (splitMode)
                {
                for ( j1 = 0 ; j1 < maxLines  ; ++j1 )
                    {
                    if ( refMax [                2 * j1     ] < refAry[*si] [                2 * j1 + j2 * 4 * maxLines     ] ) refMax [                2 * j1     ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines     ];
                    if ( refMax [                2 * j1 + 1 ] < refAry[*si] [                2 * j1 + j2 * 4 * maxLines + 1 ] ) refMax [                2 * j1 + 1 ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines + 1 ];
                    if ( refMax [ maxLines * 2 + 2 * j1     ] < refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines     ] ) refMax [ maxLines * 2 + 2 * j1     ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines     ];
                    if ( refMax [ maxLines * 2 + 2 * j1 + 1 ] < refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines + 1 ] ) refMax [ maxLines * 2 + 2 * j1 + 1 ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines + 1 ];
                    }
                for ( j1 = 0 ; j1 < maxLines  ; ++j1 )
                    {
                    if ( refMin [                2 * j1     ] < refAry[*si] [                2 * j1 + j2 * 4 * maxLines     ] ) refMin [                2 * j1     ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines     ];
                    if ( refMin [                2 * j1 + 1 ] < refAry[*si] [                2 * j1 + j2 * 4 * maxLines + 1 ] ) refMin [                2 * j1 + 1 ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines + 1 ];
                    if ( refMin [ maxLines * 2 + 2 * j1     ] < refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines     ] ) refMin [ maxLines * 2 + 2 * j1     ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines     ];
                    if ( refMin [ maxLines * 2 + 2 * j1 + 1 ] < refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines + 1 ] ) refMin [ maxLines * 2 + 2 * j1 + 1 ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines + 1 ];
                    }
                }
            else
                {
                for ( j1 = 0 ; j1 < maxLines  ; ++j1 )
                    {
                    calAry[*si][           toneBin * ( 1 + j1 )     ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines     ];
                    calAry[*si][           toneBin * ( 1 + j1 ) + 1 ] = refAry[*si] [                2 * j1 + j2 * 4 * maxLines + 1 ];
                    calAry[*si][ blockSz - toneBin * ( 1 + j1 )     ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines     ];
                    calAry[*si][ blockSz - toneBin * ( 1 + j1 ) + 1 ] = refAry[*si] [ maxLines * 2 + 2 * j1 + j2 * 4 * maxLines + 1 ];
                    }
                }
            }
        
        RunTime.SetActiveSites ( usedSites );
        if ( splitMode )
            calAry = MATH.InverseComplexFFT ( refMax + refMin ) / 2;
        else
            calAry = MATH.InverseComplexFFT ( calAry );
        }
    VP.Pick ( calAry , 0 , 2 , iAry , 0 , 1 , arySz / 2 );
    VP.Pick ( calAry , 1 , 2 , qAry , 0 , 1 , arySz / 2 );
      
    return ( retValue );
}


IntS IQModulatorCalxy::DefineRfSetupAndDisconnectTriggers ( PinM srcPort , PinM msrPort , StringS setupName , BoolS splitMode )
{
    SitesContext cxt ( setupSitesType );
    if ( IQCX.InventoryUnitPresent ( "RF16" ) )
        RF.DefineSetup  ( setupName , srcPort , RF_SOURCE_MOD );
    else
        if(splitMode)
            RF.DefineSetup  ( setupName , srcPort , RF_SOURCE_MOD , RF_GEN_SPLIT);
        else
            RF.DefineSetup  ( setupName , srcPort , RF_SOURCE_MOD , RF_GEN_PER_PORT );
    RF.DefineSetup      ( setupName , msrPort , RF_MEASURE );
    RF.ResolveSetup     ( setupName );
    RF.SelectSetup      ( setupName );        
    StringS TesterOS = SYS.GetTesterOS ( );
    if ( !( TesterOS == "U4.3.1" || TesterOS == "U4.3.0" || IQCX.InventoryUnitPresent ( "RF16" ) )  )
        RF.DisconnectTrigger ( msrPort , DSP_TRIGGER_ENVELOPE_DETECTOR );
    RF.DisconnectTrigger     ( msrPort , DSP_TRIGGER_START );
    RF.DisconnectTrigger     ( srcPort , DSP_TRIGGER_START , RF_MODULATION_I_Q , RF_TONE_1);
    return 0;
}

void IQModulatorCalxy::NormalizeToRss ( FloatS1D &ary1 , FloatS1D &ary2 ) 
{       // use Normalize_to_rss instead        
    FloatS1D  rssAry = MATH.Sqrt ( ary1 * ary1 + ary2 * ary2 );    
    FloatS    maxValue = MATH.Max ( rssAry );
    if ( maxValue > 0 ) 
        {
        ary1 = ary1 / maxValue;
        ary2 = ary2 / maxValue;
        }
}
void IQModulatorCalxy::NormalizeToRss ( FloatM1D &ary1 , FloatM1D &ary2 ) 
{       // use Normalize_to_rss instead        
    FloatM1D  rssAry = MATH.Sqrt ( ary1 * ary1 + ary2 * ary2 );    
    FloatM    maxValue = MATH.Max ( rssAry );
    if ( maxValue > 0 ) 
        {
        ary1 = ary1 / maxValue;
        ary2 = ary2 / maxValue;
        }
}
void IQModulatorCalxy::NormalizeToRss ( FloatS1D &cplxAry )
{
    IntS cplxSz = cplxAry.GetSize ( );
    FloatS1D ary1 ( cplxSz / 2 );
    FloatS1D ary2 ( cplxSz / 2 );
    VP.Pick ( cplxAry , 0 , 2 , ary1 , 0 , 1 , cplxSz / 2 );
    VP.Pick ( cplxAry , 1 , 2 , ary2 , 0 , 1 , cplxSz / 2 );
    NormalizeToRss ( ary1, ary2 );
    VP.Pick ( ary1 , 0 , 1 , cplxAry , 0 , 2 , cplxSz / 2 );
    VP.Pick ( ary2 , 0 , 1 , cplxAry , 1 , 2 , cplxSz / 2 );
}
void IQModulatorCalxy::NormalizeToRss ( FloatM1D &cplxAry )
{
    IntS cplxSz = cplxAry.GetSize ( );
    FloatM1D ary1 ( cplxSz / 2 );
    FloatM1D ary2 ( cplxSz / 2 );
    VP.Pick ( cplxAry , 0 , 2 , ary1 , 0 , 1 , cplxSz / 2 );
    VP.Pick ( cplxAry , 1 , 2 , ary2 , 0 , 1 , cplxSz / 2 );
    NormalizeToRss ( ary1, ary2 );
    VP.Pick ( ary1 , 0 , 1 , cplxAry , 0 , 2 , cplxSz / 2 );
    VP.Pick ( ary2 , 0 , 1 , cplxAry , 1 , 2 , cplxSz / 2 );
}


StringS IQModulatorCalxy::SiteToString ( SiteIter &siterator )
{
    stringstream siteStr;
    siteStr << siterator << endl;
    char str[20];
    siteStr.getline ( str , 20 , '\n');
    StringS strs = str;
    return ( strs );
}
IntS IQModulatorCalxy::SiteToInteger ( SiteIter &siterator )
{
    StringS strs = SiteToString ( siterator );
    IntS siteNum;
    siteNum = 0;
    strs.Replace ( 0 , 5 , "" );
    siteNum = CONV.StringToInt ( strs );
    return ( siteNum );
}
FloatM IQModulatorCalxy::GetRmsError ( )
    {
    return ( rmsIqError );
    }
SITE IQModulatorCalxy::GetCalibratedSite ( )
    {
    return ( calibratedSite );
    }
IntS IQModulatorCalxy::GetCalibratedSiteAs_IntS ( )
    {
    return ( calibratedSiteAs_IntS );
    }
IntS IQModulatorCalxy::BuildKeyedWaveform ( FloatM1D &iAry , FloatM1D &qAry , FloatM1D &iAryK , FloatM1D &qAryK )
{
    double piLoc;
    int ii;
    FloatS toneBin;
    double inSzDouble;
    int inSz;
    int numRpts;
    piLoc = MATH.Rad ( 180 );
    inSz = iAry.GetSize ( );
    inSzDouble = double ( inSz );
    numRpts = 4;
    IntS kSz = inSz * numRpts;
    iAryK.Resize ( kSz );
    qAryK.Resize ( kSz );
    SiteIter si = ActiveSites.Begin();
    FloatS1D binAry = MATH.MagFFT ( iAry [ *si ]);
    FloatS1D xtm = MATH.Xtrm ( binAry );
    toneBin = xtm [ 1 ];
    FloatS1D chrpAry ( inSz );
    FloatS iAcc = 0;
    for ( ii = 0  ; ii < inSz ; ++ii )
        {
        iAcc += toneBin * 4 * piLoc * ( ii - inSz / 2 );
        chrpAry [ ii ] = 0.7071 * MATH.Cos ( ( iAcc ) / inSzDouble  / inSzDouble );
        }
        
    for ( IntS i = 0 ; i < numRpts ; ++i )
        {    
        VP.Pick ( iAry , 0 , 1 , iAryK , i * inSz , 1 , inSz );
        VP.Pick ( qAry , 0 , 1 , qAryK , i * inSz , 1 , inSz );
        }
        
        VP.Pick ( chrpAry , 0 , 1 , iAryK , inSz * numRpts / 2 , 1 , inSz );
        VP.Pick ( chrpAry , 0 , 1 , qAryK , inSz * numRpts / 2 , 1 , inSz );
        
//    double *iPtr , *qPtr , *zgarbage;
//    for(SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
//        {
//        iAryK [ *siterator ].GetPointers ( iPtr , zgarbage );
//        qAryK [ *siterator ].GetPointers ( qPtr , zgarbage );
//    
//        for ( ii = 0 ; ii < inSz ; ++ii )
//            {
//            iPtr [ ii + inSz * numRpts / 2 ] *= 0.5 + 0.5 * MATH.Cos ( 201 * piLoc * double ( ii ) / inSzDouble );
//            qPtr [ ii + inSz * numRpts / 2 ] *= 0.5 + 0.5 * MATH.Cos ( 201 * piLoc * double ( ii ) / inSzDouble );
//            }
//        }
    return ( kSz );
}
    
void IQModulatorCalxy::SelectSitesType ( )
{
    if ( iqCorrectionSitesTypeSet )
        {
        iqCorrrectionSitesType = iqCorrectionForcedSitesType;
        iqCorrectionSitesTypeSelected = true;  
        }
    if ( !iqCorrectionSitesTypeSelected  )
        {
        if ( IO.Exist ( SYS.GetProgramPath ( ) + "/LOADED_SITES_TYPE" ) )
            iqCorrrectionSitesType = LOADED_SITES_TYPE;
        else if ( IO.Exist ( SYS.GetProgramPath ( ) + "/ACTIVE_SITES_TYPE" ) )
            iqCorrrectionSitesType = ACTIVE_SITES_TYPE;
//        else if ( IO.Exist ( "/ltx/testers/" + SYS.GetTesterName( ) + "/calfiles/IqCorrection/ACTIVE_SITES_TYPE" ) )
//            iqCorrrectionSitesType = ACTIVE_SITES_TYPE;
//        else if ( IO.Exist ( "/ltx/testers/" + SYS.GetTesterName( ) + "/calfiles/IqCorrection/LOADED_SITES_TYPE" ) )
//            iqCorrrectionSitesType = LOADED_SITES_TYPE;
        else
            iqCorrrectionSitesType = SELECTED_SITES_TYPE;
        iqCorrectionSitesTypeSelected = true;  
        }            
        
        iqCorrrectionSitesType = ACTIVE_SITES_TYPE;  //only one site in cal, always active sites type wdc 4/1/2019

}

void IQModulatorCalxy::SetSitesType ( SiteContextTypeS IqmSitesType )
    {
//    iqCorrectionForcedSitesType = IqmSitesType;
    iqCorrectionForcedSitesType = ACTIVE_SITES_TYPE; //only one site in cal, always active sites type wdc 4/1/2019
    iqCorrectionSitesTypeSet = true;
    }
    
BoolS IQModulatorCalxy::InventoryUnitPresent ( StringS idString )
{

#ifdef USING_U4

    return(SYS.InventoryUnitPresent(idString));

#else

    for(int slot = 0;slot<400;slot++)
        {
        BoolS valid;
        StringS1D hwString = SYS.GetHardwareType(slot, valid);
        if(valid && hwString.GetSize())
            {
//            printf("Slot %i:    ", slot); 
//            hwString.Print();
            for(int i = 0;i<hwString.GetSize();i++)
                if(hwString[i] == idString)
                    return(true);
            }
        }
#endif

    return(false);
}

void IQModulatorCalxy::SetIqCalProgramName ( StringS nameString )
    {
    IqCalProgramFileName = nameString;
    }
void IQModulatorCalxy::ForceCalibration ( )
    {
    forceCalibration = true;
    }
FloatM IQModulatorCalxy::GetRxRange ( )
    {
    return rxRange;
    }
FloatM IQModulatorCalxy::CreateMultitone ( FloatS1D amplitudeArray , FloatS1D frequencyArray , FloatS sampleRate , FloatS centerFrequency , FloatS fourierFreq , FloatM1D &iAry , FloatM1D &qAry , FloatM1D &refAry , IntS numTries , IntS randomSeed )
{
    int binSpacing;
    int i;
    int j;
    double angle;
    IntS numFreqs = amplitudeArray.GetSize ( );
    FloatS peakToAverageRatio = 1.0;
    if ( numFreqs != frequencyArray.GetSize ( ) )
        {
     //cout << "frequencyArray and amplitudeArray must be the same size." << endl;
     //cout << "from: IQModulatorCalV3/CreateMultitone" << endl;
        return peakToAverageRatio;
        }
    FloatS peakToAverageRatioOld = 1000;
    IntS numTones = amplitudeArray.GetSize ( );
    FloatS maxFreq = MATH.Max ( MATH.Abs ( frequencyArray - centerFrequency ) );
    if ( maxFreq > 100 MHz )
        {
     //cout << "Maximum difference between any frequency in frequencyArray and centerFrequency cannot exceed 100MHz." << endl;
     //cout << "from: IQModulatorCalV3/CreateMultitone" << endl;
        return peakToAverageRatio;
        }
    IntS arySz = int ( sampleRate / fourierFreq );
    iAry.Resize ( arySz );
    qAry.Resize ( arySz );
    refAry.Resize ( 2 * arySz );
    FloatS1D scratchAry ( 2 * arySz );
    MATH.Randomize ( randomSeed );
    for ( i = 0 ; i < numTries ; ++i )
        {
        scratchAry = 0.0;
        for ( j = 0 ; j < numTones ; ++ j )
            {
            IntS binNum = arySz + 2 * ( ( frequencyArray [ j ] - centerFrequency ) / fourierFreq  );
            angle = MATH.Rnd ( ) * 360.0;
            scratchAry [ binNum     ] = MATH.Cos ( angle ) * amplitudeArray [ j ];
            scratchAry [ binNum + 1 ] = MATH.Sin ( angle ) * amplitudeArray [ j ];
            }
        Rotate ( ( 2 * binSpacing ) * ( numTones / 2 ) , scratchAry );
        scratchAry = MATH.InverseComplexFFT ( scratchAry );
        NormalizeToRss ( scratchAry );
        peakToAverageRatio = 1.0 / MATH.Average ( MATH.Abs ( scratchAry ) );
        if ( peakToAverageRatioOld > peakToAverageRatio )
            {
            peakToAverageRatioOld = peakToAverageRatio;
            refAry = scratchAry;
            }
        }
    VP.Pick ( refAry , 0 , 2 , iAry , 0 , 1 , arySz );
    VP.Pick ( refAry , 1 , 2 , qAry , 0 , 1 , arySz );
    return ( peakToAverageRatio );
}
    

BoolS IQModulatorCalxy::SetTwoToneSource ( PinM srcPin , FloatS rfFreq , FloatS toneLevel , FloatS toneSpacing , BoolS splitMode )
{    
    //get chan number and gen number
    IntS i;
    StringS strToneSpacing = CONV.IntToString ( int ( toneSpacing / 100000 ) );
    StringS strRfFreq = CONV.IntToString ( int ( rfFreq / 1000000 ) );
    StringS IDString = "TT_" + srcPin.GetText ( ) + "_" + strToneSpacing + "_" + strRfFreq;
    FloatS srcRate = 250 MHz; //ttData.srcRate;
    FloatS msrRate = 400 MHz; //ttData.srcRate;
    FloatS srcFiltFreq = 100 MHz; //ttData.srcFiltFreq;
    FloatS srcLevel = toneLevel + 6.0206 dB;  // + peak to rms of waveform;
    UnsignedS gcf = IQCX.GreatestCommonFactor ( UnsignedS ( int ( toneSpacing ) ) , UnsignedS ( int ( srcRate ) ) );
    UnsignedS toneBin = toneSpacing / gcf;
    UnsignedS blockSz = srcRate / gcf;
    for ( i = 1 ; i < 9 ; i *= 2 )
        if ( ( ( i * blockSz ) % 8 ) == 0 ) break ;
    toneBin *= i;
    blockSz *= i;
    UnsignedS aryOffset = blockSz * int ( ( srcLevel - ttSrcMinimum + IQCX.GetSwgCableLoss ( toneSpacing ) ) / ttCalIncrement );
    FloatM1D iAry ( blockSz * ttCalLevels );
    FloatM1D qAry ( blockSz * ttCalLevels );
    ttData.clear ( );
    if ( ( ttData.find ( IDString ) == ttData.end ( ) ) ? true : false )
        {
        IQCX.ReadWaveErrorFile_TwoTone_General ( srcPin , IDString , iAry , qAry , rfFreq , toneSpacing , srcLevel , srcFiltFreq , srcRate , msrRate , splitMode );
        RF.DefineWaveform   ( IDString , srcPin , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
        RF.LoadWaveform     ( IDString , iAry , qAry , RF_TONE_1 );
        ttData [ IDString ] ;
        }
    RF.EnableModulation ( srcPin );
    RF.SetSource        ( srcPin , srcLevel , rfFreq , RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SelectWaveform   ( IDString , srcPin , aryOffset , blockSz , RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG       ( srcPin , RF_MODULATION_I_Q, RF_TONE_1 );

    return ( true );
}
void IQModulatorCalxy::SetTwoToneFlag ( BoolS boolValue )
    {
    twoToneFlag = boolValue;
    }
StringS IQModulatorCalxy::GetIqCorrectionPathName ( )
{
    char const * calfiles_e = getenv("CALFILES");
    StringS twoToneDir = "TwoToneCalfiles";
    if (calfiles_e )
      return ( StringS(calfiles_e) + "/IqCorrection/" + ( twoToneFlag ? twoToneDir : SYS.GetProgramFileName ( ) ) );
    else
      return ( "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/" + ( twoToneFlag ? twoToneDir : SYS.GetProgramFileName ( ) ) );

}
void IQModulatorCalxy::GetTTCalSet ( FloatS2D &ttCalPairs )
{
    if ( !ttCalCfgOpen )
        {
        int i;
        //int ioErrNum;
        FloatS x;
        StringS inString;
        StringS ttCalPathname;
        char const * calfiles_e = getenv("CALFILES");
        if (calfiles_e)
            ttCalPathname = StringS(calfiles_e) + "/TwoToneCorrectionCfg";
        else
            ttCalPathname = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/TwoToneCorrectionCfg";
#ifdef DEBUG
        cout << "two-tone cal file name = " << ttCalPathname << endl;
#endif
        
        if ( IO.Exist ( ttCalPathname ) );
        else
            {
            SYS.Command( "touch " + ttCalPathname );
            SYS.Command ( "chmod 777 " + ttCalPathname );
            IntS file1 = IO.Open ( ttCalPathname , "w");
            IO.Print ( file1 , "-- This is the two tone correction configuration file.\n" );
            IO.Print ( file1 , "-- Each entry in the file represents an RF center frequency and tone separation pair.\n" );
            IO.Print ( file1 , "-- The first entry has been made for you below.\n" );
            IO.Print ( file1 , "-- Enter RF frequency in MHz, rounded to the nearest MHz.\n" );
            IO.Print ( file1 , "-- Enter tone separation MHz, quantized to the nearest 0.1 MHz.\n" );
            IO.Print ( file1 , "-- rfFreq   toneSeparation\n" );
            IO.Print ( file1 , "5800   2.5\n" );
            IO.Close ( file1 );
            cout << "\nTwo Tone Correction Configuration created:" << endl << ttCalPathname << ".\n";
            cout << "One cal pair is included. Please modify this first entry and add entries below as needed.\n";
            }
        
        ttCalPairs.Resize ( 4 , 2 , SV_CONTENT_LOSE );
        if ( IO.Exist ( ttCalPathname ) )
            {
            IntS file1 = IO.Open ( ttCalPathname , "r" );
            for ( i = 0 ; i < 6 ; ++i )
                IO.ReadLine ( file1 , inString );
            
            i = 0;
            while ( IO.GetErrorNumber ( ) == 0 )
                {
                IO.Scan ( file1 , "%f" , x );
                if ( IO.GetErrorNumber ( ) != 0 ) break;
                ttCalPairs [ i ] [ 0 ] = x;
                IO.Scan ( file1 , "%f" , x );
                ttCalPairs [ i ] [ 1 ] = x;  
                ++i;
                //ioErrNum = IO.GetErrorNumber ( );
                }
            IO.Close ( file1 );
            ttCalPairs.Resize ( i , 2 , SV_CONTENT_KEEP );
            cout << endl << i << " Two Tone Correction Configuration pair" << ( i == 1 ? " has" : "s have" ) << " been read from:" << endl << ttCalPathname << ".\n\n";
            }        
        }
}
void IQModulatorCalxy::GetTTPerPortCalSet ( FloatS2D &ttCalQuints )
{
    if ( !ttCalCfgOpen )
        {
        int i;
       // int j;
        int ioErrNum;
        StringS ioErrStr;
        FloatS v;
        FloatS w;
        FloatS x;
        FloatS y = -21;
        FloatS z = 5;
        StringS inString;
        char const * calfiles_e = getenv("CALFILES");
        StringS ttCalPathname;
        if (calfiles_e)
          ttCalPathname = StringS(calfiles_e) + "/TwoToneCorrectionPerPortCfg";
        else
          ttCalPathname = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/TwoToneCorrectionPerPortCfg";
#ifdef DEBUG
        cout << "two-tone port config file name = " << ttCalPathname << endl;
#endif
        
        if ( IO.Exist ( ttCalPathname ) );
        else
            {
            SYS.Command( "touch " + ttCalPathname );
            SYS.Command ( "chmod 777 " + ttCalPathname );
            IntS file1 = IO.Open ( ttCalPathname , "w");
            IO.Print ( file1 , "-- This is the two tone correction per port configuration file.\n" );
            IO.Print ( file1 , "-- Each entry in the file represents an RF port,  RF center frequency and tone separation triplet.\n" );
            IO.Print ( file1 , "-- The first entry has been made for you below.\n" );
            IO.Print ( file1 , "-- Enter RF port number as an integer.\n" );
            IO.Print ( file1 , "-- Enter RF frequency in MHz, rounded to the nearest MHz.\n" );
            IO.Print ( file1 , "-- Enter tone separation MHz, quantized to the nearest 0.1 MHz.\n" );
            IO.Print ( file1 , "-- portNumber rfFreq   toneSeparation\n" );
            IO.Print ( file1 , "   4         12000     10\n" );
            IO.Close ( file1 );
            cout << "\nTwo Tone Correction Per Port Configuration created:" << endl << ttCalPathname << ".\n";
            cout << "One cal triplet is included. Please modify this first entry and add entries below as needed.\n";
            }
        
        ttCalQuints.Resize ( 40000 , 5 , SV_CONTENT_LOSE );
        if ( IO.Exist ( ttCalPathname ) )
            {
            IntS file1 = IO.Open ( ttCalPathname , "r" );
            i = 0;
            while ( IO.GetErrorNumber ( ) != 9 )
                {
                IO.ReadLine ( file1 , inString );
                ioErrNum = IO.GetErrorNumber ( );
                ioErrStr = IO.GetErrorText ( ioErrNum );
                v = 0;
                y = TT_SRC_MINIMUM - 6;
                z = y + double ( TT_CAL_LEVELS * TT_CAL_INCREMENT );
                StringS str;
                IO.Scan ( inString , "%s" , str );
                if ( str != "--" )
                    {
                    IO.Scan ( inString , "%f%f%f%f%f" , v , w , x , y , z );
                    if ( v == 0 ) break;
//                    cout << v << w << x << y << z  << endl;
                    ttCalQuints [ i ] [ 0 ] = v;
                    ttCalQuints [ i ] [ 1 ] = w;
                    ttCalQuints [ i ] [ 2 ] = x;
                    ttCalQuints [ i ] [ 3 ] = y;
                    ttCalQuints [ i ] [ 4 ] = z;
                    ++i;
                    inString = IO.GetErrorText ( ioErrNum );
                    }
                }
            IO.Close ( file1 );
            ttCalQuints.Resize ( i , 5 , SV_CONTENT_KEEP );
            cout << endl << i << " Two Tone Correction Configuration quints" << ( i == 1 ? " has" : "s have" ) << " been read from:" << endl << ttCalPathname << ".\n\n";
            }        
        }
}
IntS IQModulatorCalxy::ReadIQCalFileCreationTime ( const PinM& srcPort , const StringS& wfmName , const FloatS rfFreq , const FloatS srcFiltFreq , const FloatS srcRate , const BoolS &splitMode )
{
   // int i;
    //int j;
    int chirpIndex;
    IntS retValue = 0;
    PinM digPins;
//    int inSz;
    
    IntS intRfFreq;
    intRfFreq = int (rfFreq * 1.0e-6 );
    UnsignedM genNums = GetGenNums (  srcPort , splitMode );
    UnsignedS numValues;
    UnsignedS uTime = time ( NULL );
    UnsignedS IqCalDate;
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS x;
    StringS1D awgChanName ( 4 );
    //j = 0;
    IntS uDate = time ( NULL );

    chirpIndex = ( srcFiltFreq > 50.0 MHz ? IQC_CHIRP_HI :
                   srcFiltFreq > 10.0 MHz ? IQC_CHIRP_MD : IQC_CHIRP_LO );
                              
    IntS intFilt;
    intFilt = int ( chirpData [ chirpIndex ].srcFilterFreq * 1.0e-6 );
    StringS fileName;
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        { 
        awgCalDate = IQCX.GetAwghsbCalDate ( );
        rfCalDate = IQCX.GetDragonRfCalDate ( );
        twoToneFlag = true;
        IqCorrectionPathName = GetIqCorrectionPathName ( );//"/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/"+SYS.GetProgramFileName();
        twoToneFlag = false;

        if ( IO.Exist ( IqCorrectionPathName ) );
        else
            {
	      StringS cmd1 =  "mkdir -p " + IqCorrectionPathName;
	      cout << " SYS.Command (" << cmd1 <<")"<<endl;
            SYS.Command( cmd1 );
	      StringS cmd2 =  "chmod 777 " + IqCorrectionPathName;
            SYS.Command (cmd2 );
 	      cout << " SYS.Command (" << cmd2 <<")"<<endl;
            }

        fileName = "/IqCorr_" + wfmName + "_" + CONV.IntToString ( intRfFreq ) + "_" + CONV.IntToString ( intFilt ) + "_" + CONV.UnsignedToString ( genNums [ *si ] ) + "_" + CONV.UnsignedToString ( splitMode ) ;
        StringS calPath = IqCorrectionPathName + fileName;
        if ( IO.Exist ( calPath ) )
            {
            IntS file1 = IO.Open ( calPath , "r" );
            IO.Scan ( file1 , "%u" , IqCalDate );
            if ( IqCalDate == 0 )
                IO.Scan ( file1 , "%u" , IqCalDate );
            IO.Close ( file1 );
            if ( IqCalDate > calStartTime )
                retValue = 3;
            if ( IqCalDate < awgCalDate || IqCalDate < rfCalDate )
                retValue = 1;
            }
        else     
            retValue = 2;
        }
        cout << "retValue  " << retValue << "  " << fileName << endl;
        return ( retValue );    
}
IntS IQModulatorCalxy::SetCalStartTime ( )
    {
    calStartTime = time ( NULL );
    return ( calStartTime );
    }
IntS IQModulatorCalxy::GetCalStartTime ( )
    {
    return ( calStartTime );
    }
UnsignedM IQModulatorCalxy::GetChanNum ( PinM pin )
    {
    // get channel number from pin the hard way!
    SitesContext cxt ( iqCorrrectionSitesType );
    StringS     srcChanStr;
    UnsignedM   srcChan;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {
        srcChanStr = pin.GetChannelName(*si);
        IntS len = srcChanStr.Length();
        srcChanStr.Erase ( 0 , int ( len )- 2 );
        IntS pos = srcChanStr.Find ( "_" );
        if ( pos >= 0 )
        srcChanStr.Erase ( 0 , 1 );
        srcChan[*si]= UnsignedS (srcChanStr );
        }
    return (srcChan);
    }
void IQModulatorCalxy::SetTTPwrRange ( FloatS1D ttCalQuint )
    {
    ttSrcMinimum = ttCalQuint [ 3 ] + 6;
    ttCalLevels = int ( ( ttCalQuint [ 4 ] - ttCalQuint [ 3 ] ) / ttCalIncrement );
    }
FloatS IQModulatorCalxy::GetTtToneMinimum (  )
    {
    return ( ttSrcMinimum - 6 );
    }
