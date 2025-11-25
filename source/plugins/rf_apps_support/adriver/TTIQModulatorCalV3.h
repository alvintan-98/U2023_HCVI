///////////////////////////////////////////////////////////////////
//Name:          IQModulatorCal.h
//Purpose:       I/Q Modulator optimization DSP library
//Author:        Bill Corley
//Copyright:     (c) LTXC 2013 - 2017
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct30, 2013    Created
//
///////////////////////////////////////////////////////////////////
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCal.h,v 1.5 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCal.h,v $
//$Log: IQModulatorCal.h,v $
//Revision 1.18 20170406 wcorley 
//Added 5 x 20MHz LTE CA capability.
//
//Revision 1.15 2017/02/27 wcorley
//Sped up band limiting filter for LTE.
//Revision 1.14 2017/02/13 wcorley
//Added     SelectSitesType ( ); which sets site type enum to other than default SELECTED_SITES_TYPE.
//
//Revision 1.5  2014/10/29 18:17:31  wcorley
//Single port cal working, procedures for calfile generation, waveform correction and combo defined
//hummingbird detection added
//calfile e[3~generated according to rf freaq filter freq rf and awg cal dates
//Revision 1.4  2014/09/30 15:39:55  wcorley
//Digitizer frequency changes to accomodate hummingbird when present DIGHSB 102.4MHz, Hummingbird 204.8MHz.
//
//Revision 1.3  2014/08/12 14:06:21  wcorley
//Finished for first customer.  Linear interpolation replaces spline .  Multisite debugged.
//
//Revision 1.2  2014/08/07 19:40:48  wcorley
//Fixed include ModDemod.h problem, speedup in progress
//
//Revision 1.1  2014/08/06 18:25:33  wcorley
//Initial revision
//
///////////////////////////////////////////////////////////////////

#pragma once

#include "Unison.h"
#include "UnisonRelease.h"
#include "TTIQModulatorCalDataV3.h"
#include "include/rfAppsSupport.h"
#include "Unison.h"
//#include "lowPass.h"
#define IQ_CAL_REVISION_STRING "IQ Cal V2.5 20190124"
#define TT_CAL_LEVELS 360
#define TT_CAL_INCREMENT 0.1
#define TT_SRC_MINIMUM -24
//#include "../ModDemodLib/API/ModDemodHardware.h"
//TT_DATA_STRUCT ttDataStruct;

//namespace IQCalV3
//{

namespace LTXC { 
class IQModulatorCalxy
{
public:
    IQModulatorCalxy();
    ~IQModulatorCalxy();
 
    BoolS ReadWaveErrorFile_CDMA_General    ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    BoolS ReadWaveErrorFile_CATV_General    ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    BoolS ReadWaveErrorFile_LTE_General     ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    BoolS ReadWaveErrorFileGeneral          ( const PinM &srcPort , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    BoolS ReadWaveErrorFileGeneral          ( const PinM &iChan ,  const PinM &qChan , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    IntS  ReadWaveErrorFile_TwoTone_General ( const PinM& srcPort , const StringM& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS toneSpacing , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
    IntS  ReadWaveErrorFile_TwoTone_General ( const PinM& srcPort , const StringM& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS toneSpacing , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedM aryOffset , const BoolS &splitMode = false );

    IntS CorrectWaveform_CDMA_General    ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveform_CATV_General    ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveform_LTE_General     ( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveformGeneral          ( const PinM &srcPort , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveformGeneral          ( const PinM &iChan , const PinM &qChan , const PinM &msrPort , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveform_TwoTone_General ( const PinM &srcPort ,                       const StringS &wfmName , FloatS toneSpacing , FloatM1D &iArray , FloatM1D &qArray , const FloatS rfFreq , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
    IntS CorrectWaveform_TwoTone_General ( const PinM &srcPort , const PinM &msrPort , const StringS &wfmName , FloatS toneSpacing , FloatM1D &iArray , FloatM1D &qArray , const FloatS rfFreq , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode , const IntS &si );
    IntS CorrectWaveform_TwoTone_General ( const PinM &srcPort , const PinM &msrPort ,                          FloatS toneSpacing , FloatM1D &iArray , FloatM1D &qArray , const FloatS rfFreq , const FloatM rfLevel , const FloatS srcFiltFreq , const FloatS srcRate ,                        const BoolS &splitMode );

    IntS CorrectWaveError_CDMA_General   ( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry   , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
    IntS CorrectWaveError_CATV_General   ( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry   , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
    IntS CorrectWaveError_LTE_General    ( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry   , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
    IntS CorrectWaveErrorGeneral         ( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry   , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
    IntS CorrectWaveErrorGeneral         ( const PinM &iChan , const PinM &qChan , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry   , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
    IntS CorrectWaveError_TwoTone_General( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatS toneSpacing , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatM rfLevel, const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode , const SiteIter siteToSave );
    IntS CorrectWaveError_TwoTone        ( const PinM& srcPort , const PinM& msrPort , FloatS toneSpacing , const FloatS rfFreq , BoolS splitMode , const SiteIter si );

    FloatM GetRmsError ( );
    IntS GetCalibratedSiteAs_IntS ( );
    BoolS InventoryUnitPresent ( StringS idString   );
    void SetIqCalProgramName   ( StringS nameString );
    void ForceCalibration ( );
    FloatM GetRxRange ( );
    FloatM CreateMultitone ( FloatS1D amplitudeArray , FloatS1D frequencyArray , FloatS sampleRate , FloatS centerFrequency , FloatS fourierFreq , FloatM1D &iAry , FloatM1D &qAry , FloatM1D &refAry , IntS numTries , IntS randomSeed );
    void SetSitesType ( SiteContextTypeS IqmSitesType);
    void InterleaveComplex ( FloatS1D &iAry , FloatS1D &qAry , FloatS1D &cplxAry );
    void InterleaveComplex ( FloatM1D &iAry , FloatM1D &qAry , FloatM1D &cplxAry );
    FloatS FindSignalBandEdges ( FloatS1D inWave , FloatS srcSampleRate , FloatS &highEdge , FloatS &lowEdge );
    BoolS SetTwoToneSource (  PinM srcPin , FloatS rfFreq , FloatS toneLevel , FloatS toneSpacing , BoolS splitMode  );
    BoolS CalibrateTwoToneSource ( PinM srcPin , PinM msrPin , FloatS rfFreq , FloatS toneSpacing , BoolS splitMode );
    UnsignedS GreatestCommonFactor ( UnsignedS inA , UnsignedS inB );
    std::map< StringS , ttDataStructx > ttData ;
    void GetTTCalSet ( FloatS2D &ttCalPairs );
    void GetTTPerPortCalSet ( FloatS2D &ttCalQuints );
    void SetTTPwrRange ( FloatS1D ttCalQuint );

    IntS ReadIQCalFileCreationTime ( const PinM& srcPort , const StringS& wfmName , const FloatS rfFreq , const FloatS srcFiltFreq , const FloatS srcRate , const BoolS &splitMode );
    IntS SetCalStartTime ( );
    IntS GetCalStartTime ( );
    UnsignedM GetChanNum ( PinM pin );
    BoolS RfGenPresent ( IntS rfGenNumber );
    IntS Rotate ( int shift , FloatM1D &inAry );
    IntS Rotate ( int shift , FloatS1D &inAry );
    FloatS GetSwgCableLoss ( FloatS toneSpacing );
    FloatS GetTtToneMinimum (  );
    StringS SiteToString ( SiteIter &siterator );
    IntS SiteToInteger ( SiteIter &siterator );

private:

    std::map< int, chirpDataStructx > chirpData ;
    FloatM1D groupDelayCartesian;
    FloatM1D magPhaseErrorCartesian;


//    ModDemodHw m_HardwareAccess;

    IntS RotateWaveToReference ( FloatM1D &inWave , FloatM1D &refWave );
    IntS CorrectSystemGroupDelay1P ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian , const BoolS &splitMode = false);
     IntS CorrectSystemGroupDelay1P ( const PinM &iChan , const PinM &qChan , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian , const BoolS &splitMode = false);
   IntS CorrectSystemGroupDelay ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcSampleRate , const FloatS awgFilterFreq , FloatM1D &groupDelaySaved , FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian, const BoolS &splitMode );

    IntS MakeChirpScaled ( FloatM1D &iChirpAry , FloatM1D &qChirpAry , FloatM1D &freqAry , const FloatS angle , int chirpIndex , const BoolS upperSideband , const BoolS lowerSideband , const BoolS dcBin , const IntS minBin , const IntS maxBin );
    IntS InitData ( );

    IntS ReSizeSpectrumCplx ( const FloatM1D& inAry , FloatM1D& outAry );
    IntS ReSizeSpectrumCplx ( const FloatS1D& inAry , FloatS1D& outAry );
    IntS ReSampleCplx ( const FloatM1D& inAry , FloatM1D& outAry );
    IntS ReSampleCplx ( const FloatS1D& inAry , FloatS1D& outAry );
    IntS ResequenceToCplx ( FloatM1D &capAry , FloatM1D &cplxAry , UnsignedS carrierBin , UnsignedS rat );

    UnsignedS GetAwghsbCalDate ( );
    UnsignedS GetDragonRfCalDate ( );
    UnsignedM GetGenNums ( PinM SRC , BoolS splitMode );
    IntS GetDigitizerType (  );
    IntS Derivative ( FloatM1D &inAry , FloatM1D &dxAry );
    UnsignedS SComplexMultiply ( FloatM1D &inAry1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS lenggth );
    UnsignedS ComplexDivide    ( FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length );
    UnsignedS ComplexSet       ( FloatS1D &inVal  , int offset1 , FloatS1D &outAry , int offset2 , int increment2 , int length );
    UnsignedS ComplexSet       ( FloatM1D &inVal  , int offset1 , FloatM1D &outAry , int offset2 , int increment2 , int length );
    UnsignedS ComplexConjugate ( FloatM1D &inAry , FloatM1D &outAry );

    FloatM CalcTimeDomainError         ( int spectrumSz , FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave );
    FloatM CalcTimeDomainErrorTwoTone  ( int spectrumSz , FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave );
    IntS CreateMagPhasePredistortionArray ( const PinM &srcPort , const PinM &msrPort , const FloatS rfFreq , int chirpIndex , const FloatS demodRate ,  FloatM1D &distAry, const BoolS &splitMode = false );
    IntS CreateMagPhasePredistortionArray ( const PinM &iChan , const PinM &qChan , const PinM &msrPort , const FloatS rfFreq , int chirpIndex , const FloatS demodRate ,  FloatM1D &distAry, const BoolS &splitMode = false );
    IntS CreateMagPhasePredistortionArray ( const PinM &srcPort                       , const FloatS rfFreq , int chirpIndex , const FloatS demodRate ,  FloatM1D &distAry, const BoolS &splitMode = false );
    IntS CompensateDragonRFSrcMagPhase ( int maxBin , int chirpIndex , FloatS &srcFourierFreq , FloatM1D &magPhaseCartesianSimulated );
    IntS LinearRegessionXY (  FloatM1D &xAry , FloatM1D &yAry , FloatM &slope ,FloatM &offset );
    double AvgSegment ( double *inAry , int indexStart , int indexStop );

    IntS GetFilter ( FloatM1D &filtAry , FloatS sampleRate , FloatM refBw , IntS nPoints );
    IntS GetFilterA ( FloatM1D &filtAry , FloatS sampleRate , FloatS startBand , FloatS stopBand , IntS nPoints );
    IntS numTwos ( IntS aSz );

    IntS DefineRfSetupAndDisconnectTriggers ( PinM srcPort , PinM msrPort , StringS setupName , BoolS splitMode );
    IntS DefineRfSetupAndDisconnectTriggers ( const PinM &iChan , const PinM &qChan , PinM msrPort , StringS setupName , BoolS splitMode );
    void NormalizeToRss ( FloatS1D &ary1 , FloatS1D &ary2 );
    void NormalizeToRss ( FloatM1D &ary1 , FloatM1D &ary2 );
    void NormalizeToRss ( FloatS1D &cplxAry );
    void NormalizeToRss ( FloatM1D &cplxAry );
    void WriteFloatArray ( StringS filePathname , FloatS1D fAry );
    void GetFloatArray ( StringS filePathname , FloatS1D fAry );
    SITE GetCalibratedSite ( );
    IntS BuildKeyedWaveform ( FloatM1D &iAry , FloatM1D &qAry , FloatM1D &iAryK , FloatM1D &qAryK );
    void SelectSitesType ( );
    IntS SaveIQCalFile ( const PinM &srcPort , const StringS &wfmName, const BoolS &splitMode , const FloatS &rfFreq , const FloatS &ifFreq , const FloatS &srcFiltFreq , IntS &inSz , FloatM1D &inErrAcc , FloatM &rmsError );
    IntS SaveIQCalFile ( const PinM& iChan , const PinM& qChan , const StringS &wfmName, const BoolS &splitMode , const FloatS &rfFreq , const FloatS &ifFreq , const FloatS &srcFiltFreq , IntS &inSz , FloatM1D &inErrAcc , FloatM &rmsError );
    IntS ReadIQCalFile ( const PinM& srcPort , const StringS& wfmName , FloatM1D &inErrAcc , int inSz , const FloatS rfFreq , const FloatS srcFiltFreq , const FloatS srcRate , const BoolS &splitMode );
    IntS ReadIQCalFile ( const StringS& wfmName , FloatM1D &inErrAcc , int inSz , const FloatS rfFreq , const FloatS srcFiltFreq , const FloatS srcRate , const BoolS &splitMode );
    BoolS IsRmsErrorTooHigh ( FloatS maxAcceptableError , FloatM rmsError , BoolS  splitMode );
    void AdjustSrcLevel ( const FloatM1D &capAry , UnsignedS &k , FloatM &srcLevel , double peakMax , double peakMin );
    IntS CheckForValidErrorValue ( IntS &srcSz , UnsignedS &k , IntS &errCount , FloatM &rmsError , FloatM &rmsErrorOld , FloatM1D &inErrAcc , FloatM1D &errAry , FloatM1D &iqRef , FloatM1D &inAryCplxCorr , FloatM1D &iAry , FloatM1D &qAry );
    void LimitSpectrumCplx ( int spectrumSz , FloatM1D &inWave );
    void SetTwoToneFlag ( BoolS boolValue );
    StringS GetIqCorrectionPathName ( );
   
};

extern IQModulatorCalxy IQCX;

};     // namespace LTXC
