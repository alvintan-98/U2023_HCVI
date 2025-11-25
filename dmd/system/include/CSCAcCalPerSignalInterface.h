#pragma once
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc.,
//
//
//   file:   CSCAcCalPerSignalInterface.h
//
//-----------------------------------------------------------------------------

#if !defined( __CSC_ACCAL_PER_SIGNAL_INTERFACE_H__ )
#define __CSC_ACCAL_PER_SIGNAL_INTERFACE_H__

#include <time.h>

#include <string>
#include <vector>
#include <map>

class CSCAcCalPerSignalInterface {

 public:
    virtual ~CSCAcCalPerSignalInterface() {}

    virtual void getSelectedInstrument(unsigned int &slot) = 0;
        
   //-------------------------------------------------------------------
   //
    virtual void setCalibratedState ( bool  calibratedState ) = 0;

    virtual void getCalibratedState ( bool& calibratedState ) = 0;
    
   //-------------------------------------------------------------------
   //
    virtual void setAcCalRevLevel ( unsigned int majorNumber,
			    unsigned int minorNumber) = 0;

    virtual void getAcCalRevLevel ( unsigned int& majorNumber,
			    unsigned int& minorNumber ) = 0;

   //-------------------------------------------------------------------
   //
    virtual void setCalibrationDate ( const time_t& date ) = 0;

    virtual void getCalibrationDate ( time_t& date ) = 0;
    
   //-------------------------------------------------------------------
   //
    virtual void setAcCalVenusType ( unsigned int venusType ) = 0;

    virtual void getAcCalVenusType ( unsigned int& venusType ) = 0;

   //-------------------------------------------------------------------
   //
    virtual void setAcCalTimeScale ( double timeScale ) = 0;

    virtual void getAcCalTimeScale ( double& timeScale ) = 0;

   //-------------------------------------------------------------------
   //
    virtual void setCalibrationData ( const std::string&                              edgeTypeName,
				      const std::vector< std::vector<unsigned int> >& calValues) = 0;

    virtual void getCalibrationData ( const std::string&                        edgeTypeName,
				      std::vector< std::vector<unsigned int> >& calValues) = 0;

   //-------------------------------------------------------------------
   //
    virtual void saveCalibrationData ( ) = 0;

    virtual void setAcCalTypeLegacyCommonNode ( ) = 0;

   //-------------------------------------------------------------------
    virtual bool isMixedAcCalTimingTypes ( ) = 0;
    
    virtual const std::string& getAcCalSerialNum ( ) = 0;

    //-------------------------------------------------------------------
};

#endif // __CSC_ACCAL_PER_SIGNAL_INTERFACE_H__
