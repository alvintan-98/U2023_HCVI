////////////////////////////////////////////////////////////////////////////////
// File:        vthctl_DcvPmu.h
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////
//
#ifndef INC_VTHCTL_DCVPMU
#define INC_VTHCTL_DCVPMU


#include "../thc_DcvPmu/thc_DcvPmu.h"
//#include "dev/ThctlBoardCalData.h"

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class vthctl_dcvpmu : public thc_dcvpmu
{
  public:
  // vthctl_dcvpmu();
  // vthctl_dcvpmu(unsigned int cage, int slot);
  // ~vthctl_dcvpmu();

  // virtual bool    init(int slot);

   // For Phoenix / THCTL, the generic PMU is implemented only for the slot
   // and channel overloads (not for channel-only, which is deprecated).
   //
  // virtual bool    connect_channel(int slot, unsigned short channel);
  //  virtual bool    disconnect_channel(int slot, unsigned short channel);
  virtual bool close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
  virtual bool close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);
  virtual bool open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
  virtual bool open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);

protected:
  // writeReg to write specific registers. This is used internally in the function for Vthctl and Thctl objects.
  // This is pure virtual and has to be implemented by the derived class.
  virtual void  writeReg_S0CSR( unsigned int slot, unsigned int data);
  virtual void  writeReg_S1CSR( unsigned int slot, unsigned int data);
  virtual void  writeReg_S2CSR( unsigned int slot, unsigned int data);
  virtual void  writeReg_S3CSR( unsigned int slot, unsigned int data);
  virtual void  writeReg_VSRC( unsigned int slot, unsigned int data);
  virtual unsigned int get_thc_index_for_slot(int slot);
  virtual unsigned int get_thc_for_slot(int slot);

};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_VTHCTL_DCVPMU */
