
#if !defined(_PHX_XADAPTER_UTILS_H_)
#define _PHX_XADAPTER_UTILS_H_

class PhxXAdapterUtils {

public:

static void generateEvant(  unsigned int slot, unsigned int line);

static void PhxWriteReg(unsigned int regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data);
static unsigned int PhxReadReg(unsigned int regAddr,
      unsigned int slot,
      unsigned int segment);

static void controlXAdapterCalRelays(unsigned int slot, bool state);
static void controlXAdapterCalRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi);
static void controlXAdapterAbusRelays(unsigned int slot,
      bool adapter_analog_1,
      bool adapter_analog_2,
      bool adapter_analog_3,
      bool adapter_analog_4);

static void controlDVMRelays(unsigned int slot, bool state);
static void controlDVMRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi
      );

static void controlSync(unsigned int slot, 
      unsigned int line, 
      bool receive, 
      bool enable);

static bool isPhoenixSystem (void);

};   // class PhxXAdapterUtils 

#endif
