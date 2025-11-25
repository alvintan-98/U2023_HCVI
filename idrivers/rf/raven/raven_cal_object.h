//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_cal_object.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "Unison.h"
#include "dev/UTLRFCalObject.h"


namespace RAVEN
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CALFACTORS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  enum RAVEN_CAL_FACTOR
  {
    RAVEN_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN,
    RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN,
    RAVEN_SCALAR_MEASURE_RF_PATH_GAIN,
    RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN,
    RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN,
    RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN,
    RAVEN_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET,
    RAVEN_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET,
    RAVEN_SCALAR_MEASURE_INCIDENT_COUPLER_PATH_GAIN,
    RAVEN_NOISE_MEASURE,
    RAVEN_NOISE_SOURCE_AND_MEASURE,
    RAVEN_NOISE_SOURCE,
    RAVEN_VECTOR_ONE_PORT_ERROR_TERM,
    RAVEN_VECTOR_TWO_PORT_ERROR_TERM,
    RAVEN_AWG_MODULATION,
    RAVEN_NOISE_SOURCE_GAMMA,
    RAVEN_NOISE_MEASURE_GAMMA,
    RAVEN_COEFFICIENT_NUM
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS RAVEN_CAL_OBJECT
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RAVEN_CAL_OBJECT : public UTL_CAL_OBJECT
  {
    public:
      RAVEN_CAL_OBJECT(int num_bricks);
      ~RAVEN_CAL_OBJECT();
  
      BoolS SetupCalObject(RFCalibrationScopeS scope, PinML ports = UTL_VOID, BoolS use_service_fff = false, BoolS use_default_fff = false);
      RFCalPortFreqList* GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED, RFPortListRestrictionS FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP, 
                                     fffMap(*myFuncPtr)(fffMap myFFFMaps) = NULL);
      RFCalPortFreqList* GetSweptPortList(
          RFSetupModeS Mode,
          fffSweptMap(*mySweptFuncPtr)(fffSweptMap myFFFSweptMaps),
          RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED,
          RFPortListRestrictionS FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP, 
          fffMap(*myFuncPtr)(fffMap myFFFMaps) = NULL);
  
    private:
      void createFFFMaps(BoolS use_service_fff, BoolS use_default_fff);
      bool AddToMap(int port, double frequency, int mode, int port2 = 0);
      void CopyFFF(std::string filename);

      void Debug(const char* format, ...);
  
      int _num_bricks;
  
      bool _debug;
      bool _debug_file;
  };
}
