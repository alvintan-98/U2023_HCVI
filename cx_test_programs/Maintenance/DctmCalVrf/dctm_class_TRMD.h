//-----------------------------------------------------------------------------
//
//  Module : dctm_class_TRMD.hxx
//  Purpose:  Header for TRMD class
//
//-----------------------------------------------------------------------------
// Class to facilitate TRMD Theremal Module Temperature Control


#ifndef _DCTM_TRMD_HXX_
#define _DCTM_TRMD_HXX_


#include <IDrivers.h>

#include <diagDlogHelper.h>


// Class definition
class TRMD
{
private:

    DCV::DiagCriteriaFlt  _DlogF;    // Singleton
    Dctm* _pDctmDriver;              // Set in constructor
    bool _IsTesterSimulated;         // Set in constructor
    double _ServoCalSetPoint;           // Set o.o in constructor, Set in ApplyServoCalSetPoint
    diagDlogHelper*  _pDlog;
public:
    TRMD( Dctm* pdctmdriver, bool istestersimulated ); 
    ~TRMD( );
    double DetermineServoCalSetPoint( int boardslotnum );
    double MeasureTemperature( int boardslotnum, int samplespermeasure, double secondsbetweensamples );
    bool ApplyServoCalSetPoint( int boardslotnum, DctmBoard* pDctmBoard, DctmCalibration* pDctmCalibration, double setpoint );
    double GetAppliedServoCalSetPoint();

};

#endif // _DCTM_TRMD_HXX_
