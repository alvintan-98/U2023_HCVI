#pragma once
#if !defined(_PHX_UTILS_H_)
#define _PHX_UTILS_H_

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument

class PhxUtils {
public:

static void PhxWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data);

static signed int PhxReadReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment);


static void controlPhoenixAdapterRelays(unsigned int slot, bool state);
static void controlPhoenixAdapterRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi);

static void controlDVMRelays(unsigned int slot, bool state);
static void controlDVMRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi
      );

static void controlDvmMIRelay(unsigned int slot, bool state);
static void controlDvmMVRelay(unsigned int slot, bool state);
static void controlRefMuxRelays(unsigned int slot, bool state);
static void controlK1Relay(unsigned int slot, bool state);
static void controlK16Relay(unsigned int slot, bool state);
static void controlK47K5Rlay(unsigned int slot, bool state);
static bool isPhoenixSystem (void);
static bool isVtapSystem (void);
typedef enum {trig_phoenix, trig_d10_bus, trig_d10_star} TriggerType;
static TriggerType whatTrigger (void);

static void msLoadboardPower(unsigned int module, bool onOff);
enum {eventa_ref = 20, clk50_ref, high_ref};
static void connectMSReference(unsigned int slot);
static void connectMSRelayTree(unsigned int slot, bool tVer = false);
static void setupPaddleBoard(unsigned int slot, unsigned long long chanSelect);
static LTXC::Core::Instrument *getMainStreet (int module);
static bool rightFingerBoard (LTXC::Core::Instrument *mainStreet, int slot, std::string fbName);

static void DmdBus_waitMicroSecDly(int slot, int waitMicroSec);
static void DmdBus_waitMilliSecDly(int slot, double waitMilliSec);
static void DmdBus_waitSecDly(int slot, double waitSec);

// setMSSduSlot() establishes the slot (within the module)
// which should be used for subsequent MsSduWriteReg() and MsSduReadReg()
static void setMSSduSlot (LTXC::Core::Instrument &lbrd);
static void MsSduWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int module, unsigned int data); 
static signed int MsSduReadReg (LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int module);

static int fingerDashNum;

private:
static void DmdBus_waitMicroSecDly(int slot, double waitMicroSec) {
		// This is used to prevent caller passes in the floating point delay time.
}

};   // class PhxUtils 

#endif
