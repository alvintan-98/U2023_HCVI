//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_MODULE_H
#define RF32_MODULE_H

#include "../diag/UTLRFCommon.h"
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"

namespace UTL
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // dsa max attenuation
  const double RF32_DSA_MAX_ATTENUATION = 31.75;

  // dsa min attenuation
  const double RF32_DSA_NO_ATTENUATION = 0.00;


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // ENUMERATIONS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // module type
  enum RF32_MODULE_TYPE
  {
    RF32_MODULE_MUX = 0,
    RF32_MODULE_PORT,
    RF32_MODULE_NONE
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_MODULE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_MODULE : public LTXC::RFSystem::MsbModule // RFSystem area allows python debug dump access interactively
  {
    public:
      // constructor
      RF32_MODULE(LTXC::Xseries::RF_BrickModule&, RF_BRICK brick, RF_MODULE module);

      virtual ~RF32_MODULE() {}

      // reset module
      void Reset(const bool full = true);
      virtual void reset(LTXC::Core::HWContext&, bool full = true);
  
      // program any DSA
      void SetDSA(const unsigned short bits, const double dsa, bool roundDSA = false);
       
      // return brick #
      RF_BRICK GetBrick() { return Brick; }
      
      // return module #
      RF_MODULE GetModule() { return Module; }
  
      // return revision
      unsigned short GetRevision() { return Revision; }
  
      // return type
      virtual RF32_MODULE_TYPE GetType() = 0;
  
      // return dsa
      double GetDSA(const unsigned short index) { return DSA[index-1]; }
  
      // return gain
      bool GetGain(const RF_PORT port);
  
      // return terminated
      bool GetTerminated(const RF_PORT port);
  
      // write register
      void WriteReg16(const unsigned short address, const unsigned short value);
  
      // read register
      unsigned short ReadReg16(const unsigned short address, const unsigned short sim_value);
  
      // return module version
      std::string ReadVersion();

      // dump
      virtual void Dump();
  
    private:
  
      // brick # (RF_BRICK_1..RF_BRICK_4)
      const RF_BRICK Brick;
  
      // module # (PORT=RF_MODULE_1..RF_MODULE_4, MUX=RF_MODULE_1..RF_MODULE_3, HMM=RF_MODULE_1..RF_MODULE_3, TEST=RF_MODULE_1..RF_MODULE_8)
      const RF_MODULE Module;
  
      // revision #
      unsigned short Revision;
  
      // DSA cache
      double DSA[8];
  };

}

#endif
