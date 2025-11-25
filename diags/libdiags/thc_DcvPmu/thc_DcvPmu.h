////////////////////////////////////////////////////////////////////////////////
// File:        thc_DcvPmu.h
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
// 2016- Feb 02 Moved the version from /vobs/diags/libdiags/thctl_DcvPmu/thctl_DcvPmu.h to 
//               /vobs/diags/libdiags/thc_DcvPmu/thc_DcvPmu.h
//               This is a base class that contains the common between Thctl and Thcbp (Vtap, BackPlane)
////////////////////////////////////////////////////////////////////////////////
//
#ifndef INC_THC_DCVPMU
#define INC_THC_DCVPMU

#include "DcvPmu.h"
#include "dev/ThctlBoardCalData.h"


// Max number of THC per tester, in a single-CPU configuration.
const unsigned int  MAX_NUM_THC = 2;

// This is slot number within a single crate / IMA.
// For slot number assignments, see
// http://appswiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
const unsigned int  THC_UTL_SLOT_NUM = 30;

const unsigned int NUM_ADC_VALUES = 65536;
const double MIN_ADC_VOLTAGE = -10.0;
const double MAX_ADC_VOLTAGE =  10.0;

typedef enum
{
      gateOff
    , gateOn
} GateOnOff;

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class thc_dcvpmu : public DcvPmu
{
public:
  thc_dcvpmu();
  thc_dcvpmu(unsigned int cage, int slot);
  ~thc_dcvpmu();

   virtual bool    init(int slot);

   // For Phoenix / THC, the generic PMU is implemented only for the slot
   // and channel overloads (not for channel-only, which is deprecated).
   //
   virtual bool    connect_channel(int slot, unsigned short channel);
   virtual bool    disconnect_channel(int slot, unsigned short channel);

   virtual bool    connect_force(int slot, unsigned short channel);
   virtual bool    disconnect_force(int slot, unsigned short channel);
   virtual bool    connect_sense(int slot, unsigned short channel);
   virtual bool    disconnect_sense(int slot, unsigned short channel);

   // SPR 130821:  Remove default value for abus / cbus argument on the
   // 3-argument overloaded functions here.  This was causing ambiguous
   // overloads when compiling the client diags.  We cannot remove the older,
   // channel-only overloads at this time, since it might break ASLX diags.
   virtual bool    close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
   virtual bool    close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);
   virtual bool    open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
   virtual bool    open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);

   virtual bool    close_relay_cal_bus(int slot, unsigned short channel);
   virtual bool    open_relay_cal_bus(int slot, unsigned short channel);

   virtual bool    close_local_ground_sense(int slot);
   virtual bool    open_local_ground_sense(int slot);

   virtual bool    gate_on(int slot, unsigned short channel);
   virtual bool    gate_off(int slot, unsigned short channel);

   virtual bool    force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);

   virtual bool    set_measure_mode_voltage(int slot, unsigned short channel, double vrange);
   virtual bool    set_measure_mode_current(int slot, unsigned short channel, double irange);
   virtual bool    measure(int slot, unsigned short channel, double *result);
   virtual bool    measure_average(int slot, unsigned short channel,
                   int num_samples, double sample_period,
                   double *average, double *stdev = 0);
   virtual bool    measure_setup(int slot, unsigned short channel, int instance,
                   int num_samples, double sample_period, bool must_use_hw);
   virtual bool    read_measured(int slot, unsigned short channel, int instance,
                   int num_samples, std::vector<double> &result);
   virtual bool    is_pmu_calibrated(int slot);

protected:
   unsigned int    cage_no[MAX_NUM_THC];
   unsigned int    slot_no[MAX_NUM_THC];

   unsigned int    first_channel;
   unsigned int    last_channel;

   double          max_positive_voltage;
   double          max_negative_voltage;
   double          max_positive_current;
   double          max_negative_current;

   MeasureMode     meas_mode[MAX_NUM_THC];
   ForceMode       force_mode[MAX_NUM_THC];
   int             m_vsrc_polarity[MAX_NUM_THC];   // Isrc polarity is opposite of Vsrc polarity in hdwr
   double          m_force_voltage[MAX_NUM_THC];
   double          m_force_current[MAX_NUM_THC];
   double          m_voltage_range[MAX_NUM_THC];
   UTL::THCTL_I_RANGES  m_current_range[MAX_NUM_THC];
   GateOnOff       m_gate_state[MAX_NUM_THC];

   bool            dcvpmu_object_init();
   bool            valid_channel(unsigned short channel, const char *calling_func=NULL);

  // writeReg to write specific registers. This is used internally in the function for Thcbp and Thctl objects.
  // This is pure virtual and has to be implemented by the derived class.
  virtual void  writeReg_S0CSR( unsigned int slot, unsigned int data)=0;
  virtual void  writeReg_S1CSR( unsigned int slot, unsigned int data)=0;
  virtual void  writeReg_S2CSR( unsigned int slot, unsigned int data)=0;
  virtual void  writeReg_S3CSR( unsigned int slot, unsigned int data)=0;
  virtual void  writeReg_VSRC( unsigned int slot, unsigned int data)=0;


   // Shadow relay / switch states for THC DC subsystem.  Shadow (cache)
   // state is necessary, because writing of user switch selections to THC
   // hardware is deferred until gate_on() is called.  The shadow memory for
   // this class is separate from the shadow memory (if any) in the Unison
   // drivers.
   //
   // We define here a shadow state of all switches manipulated by the generic
   // PMU, but not for all switches on the THC.  The naming convention for
   // shadow variables is "sdw_" followed by the bit field name from the XDB
   // bit charts (just the root name, without the prefix and suffix, which are
   // very repetitive).
   //
   // logic sense:  true == closed, false == open
   //
   // TODO:  Make shadow mem an array, and add support for multiple THC per
   // tester.
   // TODO:  Make sure each one of these is properly initialized by the class
   // init function.

   // Use a nested class for shadow memory.
   class ShadowMem {
      public:
   // Vmeas
   bool sdw_mlf_blf;
   bool sdw_mhf_bhf;
   bool sdw_mlf_gnd;

   // Vforce
   bool sdw_vhs_bhs;
   bool sdw_vhf_bhf;
   bool sdw_vls_bls;
   bool sdw_vlf_blf;
   bool sdw_vlf_gnd;

   // Iforce
   bool sdw_ihf_bhf;
   bool sdw_ihg_bhg;

   // analog bus
   bool sdw_blf_bab1;
   bool sdw_bls_bab2;
   bool sdw_bhf_bab3;
   bool sdw_bhs_bab4;
   bool sdw_bhf_bab1;
   bool sdw_bhs_bab2;
   bool sdw_bhs_bhf;
   bool sdw_bls_blf;
   bool sdw_bls_gnd;
   bool sdw_blf_gnd;
   bool sdw_bhf_200k;
   bool sdw_bhf_20k;

	 // Misc
   bool sdw_o_bhf_blf;
   bool sdw_r_bhf_blf;
   bool sdw_o_bhf_dhf;
   bool sdw_r_bhf_dhf;

   // Pending switch states:  pending is one step removed from shadow state.
   // Shadow state should always match the hardware state, unless there's been
   // a hardware failure or driver error.  As an example, pending states are
   // set when the diag calls close_relay_cal_bus(), but the hardware (and the
   // sdw state) are not updated until the diag calls gate_on().  See the
   // generic PMU API spec for further info.
   bool pending_vforce;
   bool pending_iforce;
   double pending_force_voltage;
   double pending_force_current;
   double pending_voltage_range;
   UTL::THCTL_I_RANGES pending_current_range;
   ForceMode pending_force_mode;
   };
   ShadowMem sdw[MAX_NUM_THC];

   // Private member functions.  These are intended for use only by other
   // class member functions.
   bool check_thc_busy(int slot, std::string function);
   UTL::THCTL_I_RANGES findIRangeEnum(int slot, const double irange);
   virtual unsigned int get_thc_index_for_slot(int slot);
   virtual unsigned int get_thc_for_slot(int slot);

};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_THC_DCVPMU */
