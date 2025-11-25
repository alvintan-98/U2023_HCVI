///////////////////////////////////////////////////////////////////
//Name:          UTL_IQModulatorCal.h
//Purpose:       I/Q Modulator optimization DSP library
//Author:        Bill Corley
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct30, 2013    Created
//
///////////////////////////////////////////////////////////////////
//
//Revision 1.6? 2014/11/11  jkondel
//Added ModDemodLib interface. Speedup some of the calculations
//
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCal.h,v 1.5 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCal.h,v $
//$Log: IQModulatorCal.h,v $
//Revision 1.5  2014/10/29 18:17:31  wcorley
//Single port cal working, procedures for calfile generation, waveform correctinon and combo defined
//hummingbird detection added
//calfile [3~generated according to rf freaq filter freq rf and awg cal dates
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
#include "UTL_IQModulatorCalData.h"
#include "UTL_ModDemodHardware.h"
 
namespace UTL {
    namespace APPS {
        
    namespace MDIQCALIBRATION {

        class IQModulatorCal
        {
        public:
            IQModulatorCal();
            ~IQModulatorCal();
            
            void SetCalRunImmediate(const bool &runImmediate){m_runCalImmediate = runImmediate;};     //JPK
            
            IntS BuildCalibratedIandQ ( const PinM &srcPort , FloatM1D &iInAry , FloatM1D &qInAry , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS BuildCalibratedIandQ ( const PinM &srcPort , FloatS1D &iInAry , FloatS1D &qInAry , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS CalibrateIqWaveforms ( const PinM& srcPort , FloatM1D &iInAry , FloatM1D &qInAry , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS GenerateIqCalfactors ( const PinM& srcPort , FloatS &awgFilterFreq , FloatS &rfFreq );
        
            FloatM CubicSpline ( FloatM1D &yAry , FloatS &x );
            void LinearInterp ( FloatM1D &yAry , FloatS &x, FloatM &result );       //JPK: Added to reduce number of copy operations
            void LinearInterp ( FloatM1D &yAry , double &x, FloatM &result );
            IntS ReadIqErrorArray (                     FloatM1D &calAry , FloatS &bandwidth , FloatS &fourierFreq , FloatS &rfFreq , int chirpIndex );
            IntS ReadIqErrorArray2( const PinM srcPort , FloatM1D &calAry , FloatS &bandwidth , FloatS &fourierFreq , FloatS &rfFreq , int chirpIndex );
            IntS BuildCalibratedIandQ ( FloatS1D &inAry , FloatS1D &qInAry , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS BuildCalibratedIandQ ( FloatM1D &InAry , FloatM1D &qInAry , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS BuildCalibratedIandQ ( FloatS1D &inAry , FloatM1D &calAry , FloatM1D &iCplx , FloatM1D &qCplx  , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq );
            IntS BuildCalibratedIandQ ( const PinM &srcPort , FloatS1D &inAry , FloatM1D &calAry , FloatM1D &iCplx , FloatM1D &qCplx  , FloatM1D &iOut , FloatM1D &qOut , FloatS &clockRate , FloatS &maxFrequency , FloatS &awgFiltFreq , FloatS &rfFreq);
            IntS CorrectSystemGroupDelay   ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian );
            IntS CorrectSystemGroupDelay1P ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian );
            IntS CorrectSystemIqError ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &iQErrorSaved , FloatM1D &groupDelayCartesain );
            IntS CorrectSystemIqError1P ( const PinM& srcPort , const PinM& msrPort , const FloatS rfFreq , int chirpIndex , FloatM1D &iQErrorSaved , FloatM1D &groupDelayCartesain );
            IntS MakeChirpScaled ( FloatM1D &iChirpAry , FloatM1D &qChirpAry , FloatM1D &freqAry , const FloatS angle , int chirpIndex , const BoolS upperSideband , const BoolS lowerSideband , const BoolS dcBin , const IntS minBin , const IntS maxBin );
            IntS InitData ( );
            IntS BuildIqErrorArray ( const IntS k , int chirpIndex , FloatM1D &iChirpAry , FloatM1D &qChirpAry , FloatM1D &iFreqAry , FloatM1D &qFreqAry , FloatM1D &cplxSrcErr , FloatM1D &cplxSrcErrAcc  );
            IntS MakeIqErrorArray ( const BoolS upperSideband  , int chirpIndex , FloatM1D &freqAry , FloatM1D &cplxFreqRef , FloatM1D &cplxFreqData , FloatM1D &cplxSrcErr , FloatM1D &complexRf ,  FloatM1D &phaseLine , FloatM1D &groupDelay );
            IntS PolyRegressionDouble ( FloatM1D &inAry , int offset , int increment , int length , FloatM1D &outAry );
            IntS CorrectSystemO2Errors ( const PinM& srcPort , const PinM& msrPort , int chirpIndex , const FloatS rfFreq , FloatM1D &groupDelayCartesian , FloatS &awgSampRate , FloatS &digSampRate , FloatS &moFreq , FloatM1D &iAry , FloatM1D &qAry , FloatS1D &refAry );
            IntS ReSample  ( const IntS& upSample , const IntS& downSample , const FloatS1D& inAry , FloatS1D& outAry );
            IntS ReSampleM ( const IntS& upSample , const IntS& downSample , const FloatM1D& inAry , FloatM1D& outAry );
            IntS RotateM1D ( int shift , FloatM1D &inAry );
            UnsignedS GetAwghsbCalDate ( StringS awgPinName );
            UnsignedS GetDragonRfCalDate ( );
            UnsignedM GetGenNums ( PinM SRC );
            IntS GetDigitizerType (  );
            
            UnsignedS PortIsOdd   (const UnsignedS sPort);
            UnsignedM GetChanNum (PinM Pin, IntM eraseSize);
            
        private:
            std::map< int, chirpDataStruct > chirpData ;
            FloatM1D groupDelayCartesian;
            
            bool    m_runCalImmediate;      //JPK
            
            ModDemodHw m_HardwareAccess;
        };

        }           //end Namespace for MdLib
         
    }; // namespace APPS
};     // namespace UTL
