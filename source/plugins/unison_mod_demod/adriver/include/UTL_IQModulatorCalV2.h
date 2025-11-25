///////////////////////////////////////////////////////////////////
//Name:          UTL_IQModulatorCalV2.h
//Purpose:       I/Q Modulator optimization DSP library
//Author:        Bill Corley
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct30, 2013    Created
//
///////////////////////////////////////////////////////////////////
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCal.h,v 1.5 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCal.h,v $
//$Log: IQModulatorCal.h,v $
//Revision 1.5  2014/10/29 18:17:31  wcorley
//Single port cal working, procedures for calfile generation, waveform correctinon and combo defined
//hummingbird detection added
//calfile e[3~generated according to rf freaq filter freq rf and awg cal dates
//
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
#include "UTL_ModDemodLte.h"
#include "UTL_ModDemodDot11AC.h"
#include "UTL_ModDemodCdma2k.h"
#include "UTL_ModDemodWcdma.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_IQModulatorCalDataV2.h"

namespace UTL {
    namespace APPS {

        namespace IQCALV2 {

        class IQModulatorCalx
        {
        public:
            IQModulatorCalx();
            ~IQModulatorCalx();
            
            
            BoolS ReadWaveErrorFile_LTE_General( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
            BoolS ReadWaveErrorFileGeneral( const PinM &srcPort , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
        
            IntS CorrectWaveform_LTE_General( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
            IntS CorrectWaveformGeneral( const PinM &srcPort , const StringS &wfmName , FloatM1D &iArray, FloatM1D &qArray, const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode);
         
        
        
            IntS CorrectWaveError_LTE_General( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
            IntS CorrectWaveErrorGeneral( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
         
           
            BoolS ReadWaveErrorFile_CDMA_General( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode = false );
            IntS CorrectWaveform_CDMA_General( const PinM& srcPort , const StringS& wfmName , FloatM1D &iAry  , FloatM1D &qAry  , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const BoolS &splitMode );
            IntS CorrectWaveError_CDMA_General( const PinM& srcPort , const PinM& msrPort , const StringS& wfmName , FloatM1D &refAry , FloatM1D &iAry , FloatM1D &qAry , const FloatS rfFreq , const FloatS ifFreq , const FloatS srcFiltFreq , const FloatS srcRate , const FloatS msrRate , const UnsignedS m , const BoolS &splitMode );
        
        
        private:
        
            std::map< int, chirpDataStructx > chirpData ;
            FloatM1D groupDelayCartesian;
            FloatM1D magPhaseErrorCartesian;
        
            ModDemodHw m_HardwareAccess;
        
            IntS RotateWaveToReference ( FloatM1D &inWave , FloatM1D &refWave );
            IntS CorrectSystemGroupDelay1P ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian , FloatM1D &magPhaseErrorCartesian , const BoolS &splitMode = false);
        
            IntS MakeChirpScaled ( FloatM1D &iChirpAry , FloatM1D &qChirpAry , FloatM1D &freqAry , const FloatS angle , int chirpIndex , const BoolS upperSideband , const BoolS lowerSideband , const BoolS dcBin , const IntS minBin , const IntS maxBin );
            IntS InitData ( );
        
            IntS ReSample  ( const IntS& upSample , const IntS& downSample , const FloatS1D& inAry , FloatS1D& outAry );
            IntS ReSampleM ( const IntS& upSample , const IntS& downSample , const FloatM1D& inAry , FloatM1D& outAry );
            IntS ReSampleCplx ( const IntS& upSample , const IntS& downSample , const FloatM1D& inAry , FloatM1D& outAry );
            IntS ReSampleCplx ( const IntS& upSample , const IntS& downSample , const FloatS1D& inAry , FloatS1D& outAry );
            IntS ResequenceToCplx ( FloatM1D &capAry , FloatM1D &cplxAry , UnsignedS carrierBin , UnsignedS rat );
        
            IntS RotateM1D ( int shift , FloatM1D &inAry );
            IntS RotateS1D ( int shift , FloatS1D &inAry );
            
            IntS Rotate ( int shift , FloatM1D &inAry );
        
            UnsignedS GetAwghsbCalDate ( StringS awgPinName );
            UnsignedS GetDragonRfCalDate ( );
            UnsignedM GetGenNums ( PinM SRC );
            IntS GetDigitizerType (  );
        
            IntS Derivative ( FloatM1D &inAry , FloatM1D &dxAry );
            UnsignedS ComplexMultiply  ( FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS lenggth );
            UnsignedS SComplexMultiply ( FloatM1D &inAry1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS lenggth );
            UnsignedS ComplexDivide    ( FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length );
            UnsignedS ComplexAdd       ( FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length );
            UnsignedS ComplexSubtract  ( FloatM1D &inAry1 , UnsignedS offset1 , UnsignedS increment1 , FloatM1D &inAry2 , UnsignedS offset2 , UnsignedS increment2 , FloatM1D &outAry ,  UnsignedS offset3 , UnsignedS increment3 , UnsignedS length );
            UnsignedS ComplexSet       ( FloatM1D &inVal  , int offset1 , FloatM1D &outAry , int offset2 , int increment2 , int length );
            UnsignedS ComplexSet       ( FloatS1D &inVal , int offset1 , FloatS1D &outAry , int offset2 , int increment2 , int length );
        
            UnsignedS ComplexSum       ( FloatM1D &outVal , UnsignedS offset1 , FloatM1D &inAry , UnsignedS offset2 , UnsignedS increment2 , UnsignedS length );
            UnsignedS ComplexConjugate ( FloatM1D &inAry , FloatM1D &outAry );
        
            IntS RotateToReference      ( int spectrumSz , FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave );
            FloatM CalcTimeDomainError  ( int spectrumSz , FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave );
            IntS RotateToReferenceJames ( int spectrumSz , int correctSz, FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave , FloatM &errval );
            IntS RotateWaveToReferenceTD ( FloatM1D &inWave , FloatM1D &refWave );
            IntS CreateMagPhasePredistortionArray ( const PinM& srcPort , const FloatS rfFreq , int chirpIndex , const FloatS demodRate ,  FloatM1D &distAry, const BoolS &splitMode = false );
            IntS CompensateDragonRFSrcMagPhase ( int maxBin , int chirpIndex , FloatS &srcFourierFreq , FloatM1D &magPhaseCartesianSimulated );
            IntS LinearRegessionXY (  FloatM1D &xAry , FloatM1D &yAry , FloatM &slope ,FloatM &offset );
            UnsignedS GreatestCommonFactor ( UnsignedS &inA , UnsignedS &inB );
            double AvgSegment ( double *inAry , int indexStart , int indexStop );
            
            IntS GetFilter ( FloatM1D &filtAry , FloatS sampleRate , FloatM refBw , IntS nPoints );
            IntS GetFilter ( FloatM1D &filtAry , FloatS sampleRate , FloatS startBand , FloatS stopBand , IntS nPoints );
            IntS GetFilter2 ( FloatM1D &filtAry , FloatS sampleRate , FloatS startBand , FloatS stopBand , IntS nPoints );
            IntS GetFilter ( FloatM1D &filtAry , FloatS sampleRate , FloatS startBand , FloatS lowerMidBand , FloatS upperMidBand , FloatS stopBand , IntS nPoints );
            
        };
        extern IQModulatorCalx IQCX;

        }  // namespace IQCALV2
        
    }; // namespace APPS
};     // namespace UTL
