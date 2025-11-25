#pragma once
/*************************************************************************\
* (c) Copyright 2016-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_generator.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-09-07 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf_library.h"
#include "rohde-schwarz/SGS/InstrumentDriver/rssgs.h"
#include <set>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RFS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // DEFINITIONS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  // models
  enum MODEL
  {
    MODEL_SGS100A_6G_ATN_MOD,
    MODEL_SGS100A_12G,
    MODEL_SGS100A_12G_ATN,
    MODEL_SGS100A_20G,
    MODEL_SGS100A_20G_ATN_MOD,
    MODEL_SGS100A_40G_ATN_MOD,
    MODEL_SGS100A_12G_ATN_MOD,
    MODEL_NUM
  };

  // commands  
  enum COMMAND
  {
    EVENT_COUNTER,
    EXTERNAL_REFERENCE,
    EXTERNAL_REFERENCE_FREQUENCY,
    EXTERNAL_REF_OUTPUT_FREQUENCY,
    FAST_SETTINGS,
    FAST_SYNC,
    FREQUENCY,
    FREQUENCY_AND_LEVEL,
    IDS,
    INTERNAL_REFERENCE,
    LEVEL,
    MODULATION_OFF,
    MODULATION_ON,
    OPERATION_COMPLETE,
    OPTIONS_ID,
    OUTPUT_OFF,
    OUTPUT_ON,
    REFERENCE,
    RESET,
    SELF_TEST,
    SELF_TEST_RESULT,
    SELF_TEST_START,
    SYSTEM_ERROR_ALL,
    SYSTEM_ERROR_STATIC,
    TRIGGER_MODE,
    ALC,
    EXTERNAL_REFERENCE_OUTPUT,
    IQ_WIDEBAND_MODE,
    COMMAND_NUM
  };

  // lo generator info
  struct LO_DATA
  {
      double if_frequency;
      double offset;
      double frequency;
      double level;
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS GENERATOR
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class GENERATOR : public LIBRARY
  {
    public:

      // constructor
      GENERATOR(MODEL model, int address, int serial, double min_level, double max_level, double min_freq, double max_freq, double min_freq_mod, double delay, double delay_atten = 0.0, bool fastMode = true);
    
      // virtual methods
      virtual void Initialize(bool full = true, double frequency = 0.0, double level = 0.0, double input_ref = 10e6, double output_ref = 10e6);
      virtual bool SetFrequencyAndLevel(double frequency, double level, bool fast_sync = true);
      virtual bool SetModulation(bool modulation);

      enum ALC_MODE {ALC_ON = 0, ALC_OFF, ALC_TABLE_ON, ALC_AUTO};
      virtual bool SetAlcMode(ALC_MODE alcMode);
      virtual bool SetIQWidebandMode(bool modeToSet);

      virtual bool SendCommand(COMMAND command, double data1 = -1e-20, double data2 = -1e-20, bool fast_sync = true) { return false; }
      virtual bool SendCommand(std::string command)                                                                  { return false; }
      virtual std::string ReadResponse()                                                                             { return std::string(""); }
      virtual ~GENERATOR()                                                                                           { }

      // methods
      bool CanModulate()                              { return _min_freq_mod > 0.0; }
      void Frequency(double frequency)                { _freq = frequency; }
      double Frequency( void )                        { return _freq; }
      void Level(double level)                        { _level = level; }
      double Level( void )                            { return _level; }
      void Modulation(bool modulation)                { _modulation = modulation; }
      bool Modulation()                               { return _modulation; }
      void AlcMode(ALC_MODE alcMode)                  { _alcMode = alcMode; }
      ALC_MODE AlcMode() const                        { return _alcMode; }
      void InternalAlcMode(ALC_MODE alcMode)          { _internal_alcMode = alcMode; }
      ALC_MODE InternalAlcMode() const                { return _internal_alcMode; }
      void Result(std::string result)                 { _result = result; }
      std::string Result()                            { return _result; }
      MODEL Model()                                   { return _model; }
      int Address()                                   { return _address; }
      int Serial()                                    { return _serial; }
      bool FastMode()                                 { return _fastMode; }
      double GetMinLevel()                            { return _min_level; }
      double GetMaxLevel()                            { return _max_level; }
      double GetMinFrequency(bool modulation = false) { return modulation ? _min_freq_mod : _min_freq; }
      double GetMaxFrequency()                        { return _max_freq; }
      double GetDelay()                               { return _delay; }
      double GetDelayAttenuator()                     { return _delay_atten; }
      double GetLastLevel()                           { return _last_level; }
      void SetLastLevel(double level)                 { _last_level = level; }
      void SetExtension()                             { _extension = true; }
      bool HasExtension()                             { return _extension; }
      
      void SetExternalRefFrequencies(double inputRefFreq, double outputRefFreq);
      bool hasBeenInit ()                             { return _has_been_init; }
      
      bool IQWidebandMode()                           { return _IQWidebandMode; }
      void IQWidebandMode(bool mode)                  { _IQWidebandMode = mode; } 

      const char *communicationTypeName(); // Type of Interface: PCIe, USB, TCPIP
      static std::string getModelName(MODEL);

      GENERATOR(const GENERATOR&) = delete; // No copies
      GENERATOR &operator=(const GENERATOR&) = delete; // No assignment

    private:
      const MODEL _model;
      const int _address;
      const int _serial;
      bool _fastMode;
      std::string _result;
      double _min_level;
      double _max_level;
      double _min_freq;
      double _max_freq;
      double _min_freq_mod;
      double _freq;
      double _level;
      bool _modulation;
      ALC_MODE _alcMode;
      ALC_MODE _internal_alcMode;
      double _delay;
      double _delay_atten;
      double _last_level;
      bool _extension;
      bool _has_been_init;
      bool _IQWidebandMode;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS : public GENERATOR
  {
    public:
      SGS(MODEL model, int address, int serial, double min_level, double max_level, double min_freq, double max_freq, double min_freq_mod, double delay, double delay_atten = 0.0);
      virtual ~SGS();
      
      static bool Init(int serial, int& handle, bool isSystemGen=true); // Returns new handle to the SGS generator.

      bool SendCommand(COMMAND command, double data1 = -1e-20, double data2 = -1e-20, bool fast_sync = true);
      bool SendCommand(std::string command);
      std::string ReadResponse();

      SGS(const SGS&) = delete; // No copies 
      SGS &operator=(const SGS&) = delete; // No assignment
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_6G_ATN_MOD
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_6G_ATN_MOD : public SGS
  {
    public:
      SGS100A_6G_ATN_MOD(int address, int serial = 0) : SGS(MODEL_SGS100A_6G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 6e9, 80e6, 400e-6) {}
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_12G
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_12G : public SGS
  {
    public:
      SGS100A_12G(int address, int serial = 0) : SGS(MODEL_SGS100A_12G, address, serial, -20.0, +25.0, 1e6, 12.75e9, 0.0, 400e-6) {}
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_12G_ATN
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_12G_ATN : public SGS
  {
    public:
      SGS100A_12G_ATN(int address, int serial = 0) : SGS(MODEL_SGS100A_12G_ATN, address, serial, -120.0, +25.0, 1e6, 12.75e9, 0.0, 400e-6) {}
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_12G_ATN_MOD
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_12G_ATN_MOD : public SGS
  {
    public:
      SGS100A_12G_ATN_MOD(int address, int serial = 0) : SGS(MODEL_SGS100A_12G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 12.75e9, 80e6, 400e-6) {}
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_20G
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_20G : public SGS
  {
    public:
      SGS100A_20G(int address, int serial = 0);
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_20G_ATN_MOD
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_20G_ATN_MOD : public SGS
  {
    public:
      SGS100A_20G_ATN_MOD(int address, int serial = 0);
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS SGS100A_40G_ATN_MOD
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class SGS100A_40G_ATN_MOD : public SGS
  {
    public:
      SGS100A_40G_ATN_MOD(int address, int serial = 0);
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS LO_GEN_SINGLETON
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //Singleton class to return a single instance of the LO Generator class. Used now that we support Raven and Cardinal on the same system
  //and do not want to create two instances for the same LO
  class LO_GEN_SINGLETON {
  public:
      static SGS100A_12G* getLOInstance(int serial = 0);

      LO_GEN_SINGLETON() = delete;
      LO_GEN_SINGLETON(const LO_GEN_SINGLETON&) = delete;
      LO_GEN_SINGLETON &operator=(const LO_GEN_SINGLETON&) = delete; 
  };
}

