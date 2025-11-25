//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-09-29 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "include/dev/UnisonDriver.h"
#include "user/UnisonRFCommon.h"        // RFAutoCalConnectModeS

// /vobs/testscape


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFS NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_CLOSE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_CLOSE : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>
  {
    public:
      AUTOCAL_CLOSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>(property_id, description, RF_AUTOCAL_OK) {}
      void Read(RFAutoCalStatusS& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_CONNECT
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class AUTOCAL_POWER_READ_DATA;
    public:
      AUTOCAL_CONNECT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

      /// Instance(1..32) based connect as opposed to the utl_IPinML interface
      void Connect(RF_AUTOCAL_CONNECT_MODE mode, int instA, int instB);
      void PrepareToZeroMeters();
    protected:
      RF_AUTOCAL_CONNECT_MODE _mode;
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_CONNECT_MODE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE>
  {
    public:
      AUTOCAL_CONNECT_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER : public UTL_PROPERTY_STRUCT
  {
    public:
      AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description) {}
      void Write(const UTL_GENERIC_STRUCT& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_EXTERNAL_SOURCE_ON_OFF
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_EXTERNAL_SOURCE_ON_OFF : public UTL_PROPERTY_ENUM_S<RF_EXTERNAL_SOURCE>
  {
    public:
      AUTOCAL_EXTERNAL_SOURCE_ON_OFF(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description);
      void Write(const RFExternalSourceS& mode);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER : public UTL_PROPERTY_INT_S
  {
    public:
      AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_S(property_id, description, 0) {}
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_FACTORS_READ
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_FACTORS_READ : public UTL_PROPERTY_FLOAT_PM2D
  {
      int ComputeValueSize(int numFreqs, RFAutoCalConnectModeS mode);
    public:
      AUTOCAL_FACTORS_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
      void Read(const utl_IPinML& pins, FloatM2D& value);
      int ReadInternal(const utl_IPinML& pins, FloatM2D& value);
      // Largest return type is noise: 8 s-parameters and 1 ENR
      // (Unless FrequencyStop specified, in which case size is data dependent.)
      const int DefaultMaxResultSize1 = 17;
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_FACTORS_READ_DATA
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_FACTORS_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
  {
      friend class AUTOCAL_FACTORS_READ;
    public:
      AUTOCAL_FACTORS_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
      void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    protected:
      FloatM1D _frequencies;
      FloatM1D _frequencies2;
      RFAutoCalConnectModeS _mode;
      PinML _pin;
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_FILEINFO
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_FILEINFO : public UTL_PROPERTY_BOOL_S
  {
    public:
      AUTOCAL_FILEINFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S(property_id, description, true) {}
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_NOISE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_NOISE : public UTL_PROPERTY_ENUM_S<RF_NOISE_SOURCE>
  {
    public:
      AUTOCAL_NOISE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description);
      void Write(const RFNoiseSourceS& noise);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_OPEN
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_OPEN : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>
  {
    public:
      AUTOCAL_OPEN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>(property_id, description, RF_AUTOCAL_OK) {}
      void Read(RFAutoCalStatusS& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_POWER_READ
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
  {
    public:
      AUTOCAL_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF_PORT::RF_PORT_NUM, 0.0) {}
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_POWER_READ_DATA
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_POWER_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
  {
    public:
      AUTOCAL_POWER_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_RELAY_COUNT
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_RELAY_COUNT : public UTL_PROPERTY_UNSIGNED_S1D
  {
    public:
      AUTOCAL_RELAY_COUNT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_UNSIGNED_S1D(property_id, description) {}
      void Read(UnsignedS1D& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_SERIAL
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_SERIAL : public UTL_PROPERTY_STRING_S
  {
    public:
      AUTOCAL_SERIAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S(property_id, description, 0) {}
      void Read(StringS& serial);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_TYPE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_TYPE : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_TYPE>
  {
    public:
      AUTOCAL_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description);
      void Read(RFAutoCalTypeS& value);
  };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AUTOCAL_ZERO_POWER_METERS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class AUTOCAL_ZERO_POWER_METERS : public UTL_PROPERTY_INT
  {
    public:
      AUTOCAL_ZERO_POWER_METERS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT(property_id, description) {}
      void Write(const int& value);
  };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // FREQUENCY_DOMAIN_READ_DATA
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class FREQUENCY_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            FREQUENCY_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :  UTL_PROPERTY_STRUCT_PINML(property_id, description)
            {
                _fft_type = RF_LOG_DBM;
                _data_mode = RF_DATA_RAW;
            }
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            RF_FREQUENCY_DOMAIN_MODE _fft_type;
            RF_DATA_MODE _data_mode;
    };

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // MODIFY_CAL_FILE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class MODIFY_CAL_FILE : public UTL_PROPERTY_STRUCT
  {
    public:
      MODIFY_CAL_FILE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description) {}
      bool Validate (const UTL_GENERIC_STRUCT& value) const;
      void Write (const UTL_GENERIC_STRUCT& value);
  };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // TIME_DOMAIN_READ_DATA
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class TIME_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            TIME_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            UnsignedM _offset;
            unsigned long _samples;
            RF_DATA_MODE _data_mode;
            FloatM1D _mult_factor;
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // USER_MEASURE_READ_DATA
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class USER_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            USER_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            FloatS1D _bandwidths;
            FloatS1D _frequencies;
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // VECTOR_MEASURE_READ_DATA
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class VECTOR_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            VECTOR_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description)
            {
                _result_type = RF_VECTOR_CARTESIAN;
                _data_mode = RF_DATA_CALIBRATED;
            }
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            RF_VECTOR_RESULT_TYPE _result_type;
            RF_DATA_MODE _data_mode;
            FloatS1D _frequencies;
            BoolS1D _isMuxDsaMaxAtFreq; // Range 2 has 2 cal points because mux DSA changes from 0.0 to max attenuation (31.5) dB -- need to know to apply  correct calfactor for cal point
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // PROPERTIES
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class PROPERTIES
  {
    public:

      // singleton
      static PROPERTIES* Instance()
      {
        if (!_instance)
          _instance = new PROPERTIES();
        return _instance;
      }

      // property objects
      AUTOCAL_CLOSE* AutocalClose()                                               { return dynamic_cast<AUTOCAL_CLOSE*>(_pr[UTL_RF_PR_AUTOCAL_CLOSE]); }
      AUTOCAL_CONNECT* AutocalConnect()                                           { return dynamic_cast<AUTOCAL_CONNECT*>(_pr[UTL_RF_PR_AUTOCAL_CONNECT]); }
      AUTOCAL_CONNECT_MODE* AutocalConnectMode()                                  { return dynamic_cast<AUTOCAL_CONNECT_MODE*>(_pr[UTL_RF_PR_AUTOCAL_CONNECT_MODE]); }
      AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER* AutocalExternalSourceFreqPower()        { return dynamic_cast<AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER*>(_pr[UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER]); }
      AUTOCAL_EXTERNAL_SOURCE_ON_OFF* AutocalExternalSourceOnOff()                { return dynamic_cast<AUTOCAL_EXTERNAL_SOURCE_ON_OFF*>(_pr[UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF]); }
      AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER* AutocalExternalSourceSerialNumber()  { return dynamic_cast<AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER*>(_pr[UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER]); }
      AUTOCAL_FACTORS_READ* AutocalFactorsRead()                                  { return dynamic_cast<AUTOCAL_FACTORS_READ*>(_pr[UTL_RF_PR_AUTOCAL_FACTORS_READ]); }
      AUTOCAL_FACTORS_READ_DATA* AutocalFactorsReadData()                         { return dynamic_cast<AUTOCAL_FACTORS_READ_DATA*>(_pr[UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA]); }
      AUTOCAL_FILEINFO* AutocalFileInfo()                                         { return dynamic_cast<AUTOCAL_FILEINFO*>(_pr[UTL_RF_PR_AUTOCAL_FILEINFO]); }
      AUTOCAL_NOISE* AutocalNoise()                                               { return dynamic_cast<AUTOCAL_NOISE*>(_pr[UTL_RF_PR_AUTOCAL_NOISE]); }
      AUTOCAL_OPEN* AutocalOpen()                                                 { return dynamic_cast<AUTOCAL_OPEN*>(_pr[UTL_RF_PR_AUTOCAL_OPEN]); }
      AUTOCAL_POWER_READ* AutocalPowerRead()                                      { return dynamic_cast<AUTOCAL_POWER_READ*>(_pr[UTL_RF_PR_AUTOCAL_POWER_READ]); }
      AUTOCAL_POWER_READ_DATA* AutocalPowerReadData()                             { return dynamic_cast<AUTOCAL_POWER_READ_DATA*>(_pr[UTL_RF_PR_AUTOCAL_POWER_READ_DATA]); }
      AUTOCAL_RELAY_COUNT* AutocalRelayCount()                                    { return dynamic_cast<AUTOCAL_RELAY_COUNT*>(_pr[UTL_RF_PR_AUTOCAL_RELAY_COUNT]); }
      AUTOCAL_SERIAL* AutocalSerial()                                             { return dynamic_cast<AUTOCAL_SERIAL*>(_pr[UTL_RF_PR_AUTOCAL_SERIAL]); }
      AUTOCAL_TYPE* AutocalType()                                                 { return dynamic_cast<AUTOCAL_TYPE*>(_pr[UTL_RF_PR_AUTOCAL_TYPE]); }
      AUTOCAL_ZERO_POWER_METERS* AutocalZeroPowerMeters()                         { return dynamic_cast<AUTOCAL_ZERO_POWER_METERS*>(_pr[UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS]); }
      FREQUENCY_DOMAIN_READ_DATA* FrequencyDomainReadData()                       { return dynamic_cast<FREQUENCY_DOMAIN_READ_DATA*>(_pr[UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA]); }
      MODIFY_CAL_FILE* ModifyCalFile()                                            { return dynamic_cast<MODIFY_CAL_FILE*>(_pr[UTL_RF_PR_MODIFY_CAL_FILE]); }
      TIME_DOMAIN_READ_DATA* TimeDomainReadData()                                 { return dynamic_cast<TIME_DOMAIN_READ_DATA*>(_pr[UTL_RF_PR_TIME_DOMAIN_READ_DATA]); }
      USER_MEASURE_READ_DATA* UserMeasureReadData()                               { return dynamic_cast<USER_MEASURE_READ_DATA*>(_pr[UTL_RF_PR_USER_MEASURE_READ_DATA]); }
      VECTOR_MEASURE_READ_DATA* VectorMeasureReadData()                           { return dynamic_cast<VECTOR_MEASURE_READ_DATA*>(_pr[UTL_RF_PR_VECTOR_MEASURE_READ_DATA]); }

      // add property
      UTL_PROPERTY* Add(UTL_RF_PR id)
      {
        if (!_pr[id])
        {
          UTL_PROPERTY_DESCRIPTION cc       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ);
          UTL_PROPERTY_DESCRIPTION rd       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE);
          UTL_PROPERTY_DESCRIPTION rd_cc    = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE);
          UTL_PROPERTY_DESCRIPTION rd_wr    = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);
          UTL_PROPERTY_DESCRIPTION wr       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_VALIDATE);
          UTL_PROPERTY_DESCRIPTION wr_cc    = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_VALIDATE);
          UTL_PROPERTY_DESCRIPTION wr_vl    = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_CACHE);
          UTL_PROPERTY_DESCRIPTION wr_vl_cc = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ);
          switch (id)
          {
            case UTL_RF_PR_AUTOCAL_CLOSE:                         _pr[id] = new AUTOCAL_CLOSE(id, rd);                            break;
            case UTL_RF_PR_AUTOCAL_CONNECT:                       _pr[id] = new AUTOCAL_CONNECT(id, wr_vl_cc);                    break;
            case UTL_RF_PR_AUTOCAL_CONNECT_MODE:                  _pr[id] = new AUTOCAL_CONNECT_MODE(id, rd_cc);                  break;
            case UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER:    _pr[id] = new AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER(id, wr_cc);    break;
            case UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF:        _pr[id] = new AUTOCAL_EXTERNAL_SOURCE_ON_OFF(id, wr_vl_cc);     break;
            case UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER: _pr[id] = new AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER(id, wr_cc); break;
            case UTL_RF_PR_AUTOCAL_FACTORS_READ:                  _pr[id] = new AUTOCAL_FACTORS_READ(id, rd);                     break;
            case UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA:             _pr[id] = new AUTOCAL_FACTORS_READ_DATA(id, rd_wr);             break;
            case UTL_RF_PR_AUTOCAL_FILEINFO:                      _pr[id] = new AUTOCAL_FILEINFO(id, cc);                         break;
            case UTL_RF_PR_AUTOCAL_NOISE:                         _pr[id] = new AUTOCAL_NOISE(id, wr_vl_cc);                      break;
            case UTL_RF_PR_AUTOCAL_OPEN:                          _pr[id] = new AUTOCAL_OPEN(id, rd);                             break;
            case UTL_RF_PR_AUTOCAL_POWER_READ:                    _pr[id] = new AUTOCAL_POWER_READ(id, cc);                       break;
            case UTL_RF_PR_AUTOCAL_POWER_READ_DATA:               _pr[id] = new AUTOCAL_POWER_READ_DATA(id, wr_vl_cc);            break;
            case UTL_RF_PR_AUTOCAL_RELAY_COUNT:                   _pr[id] = new AUTOCAL_RELAY_COUNT(id, rd_cc);                   break;
            case UTL_RF_PR_AUTOCAL_SERIAL:                        _pr[id] = new AUTOCAL_SERIAL(id, rd_cc);                        break;
            case UTL_RF_PR_AUTOCAL_TYPE:                          _pr[id] = new AUTOCAL_TYPE(id, rd_cc);                          break;
            case UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS:             _pr[id] = new AUTOCAL_ZERO_POWER_METERS(id, wr_cc);             break;
            case UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA:            _pr[id] = new FREQUENCY_DOMAIN_READ_DATA(id, wr);               break;
            case UTL_RF_PR_MODIFY_CAL_FILE:                       _pr[id] = new MODIFY_CAL_FILE(id, wr_vl);                       break;
            case UTL_RF_PR_TIME_DOMAIN_READ_DATA:                 _pr[id] = new TIME_DOMAIN_READ_DATA(id, wr);                    break;
            case UTL_RF_PR_USER_MEASURE_READ_DATA:                _pr[id] = new USER_MEASURE_READ_DATA(id, wr);                   break;
            case UTL_RF_PR_VECTOR_MEASURE_READ_DATA:              _pr[id] = new VECTOR_MEASURE_READ_DATA(id, wr);                 break;
            default: break;
          }
        }
        return _pr[id];
      }

    private:

      // constructor
      PROPERTIES()
      {
        for (int i = 0 ; i < 200 ; i++)
          _pr[i] = NULL;
      }

      // pointer to singleton
      static PROPERTIES* _instance;

      // properties array
      UTL_PROPERTY* _pr[200];
  };

} // namespace RFS
