//---------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_module.h
//---------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "rf/diag/RFDiag.h"
#include "rf/diag/UTLRFCommon.h"
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"

namespace RAVEN
{
  //---------------------------------------------------------------------------------------------------------------------------------------------------------
  // module type
  enum RAVEN_MODULE_TYPE
  {
    RAVEN_MODULE_SRCMUX = 0,
    RAVEN_MODULE_LOMUX,
    RAVEN_MODULE_PORT,
    RAVEN_MODULE_NONE
  };
  
  //---------------------------------------------------------------------------------------------------------------------------------------------------------
  class RAVEN_MODULE : public LTXC::RFSystem::MsbModule // RFSystem area allows python debug dump access interactively
  {
  public:
      RAVEN_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_BRICK brick, UTL::RF_MODULE module);
      virtual ~RAVEN_MODULE() {}

      void Reset(const bool full = true);
      virtual void reset(LTXC::Core::HWContext&, bool full = true);
  
      void SetDigitalPotentiometer(unsigned potentiometer, unsigned channel, unsigned char value);

      void SetDSA(unsigned short bits, const double dsa);
      double GetDSA(unsigned short index) const;
  
      UTL::RF_BRICK   GetBrick() const { return Brick; }
      UTL::RF_MODULE GetModule() const { return Module; }
      int          GetRevision() const { return Revision; }
  
      virtual RAVEN_MODULE_TYPE GetType() = 0;
  
      void WriteReg16(unsigned short address, unsigned short value);
      unsigned short ReadReg16(unsigned short address, unsigned short sim_value);
  
      virtual void Dump();
  
    private:
      const UTL::RF_BRICK Brick;
      const UTL::RF_MODULE Module;  // Port / Mux / Test module 1..x ID.

      unsigned short Revision; // Read from Firmware at startup.
  
      double DSA[8]; // Our DSA memory
  };

}
//---------------------------------------------------------------------------------------------------------------------------------------------------------
