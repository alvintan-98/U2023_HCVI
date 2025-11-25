// Singleton which contains current value of VerilogSim at beginning of Test
// rrvt 6/28/01


#ifndef verilogSim_hxx
#define verilogSim_hxx



#include "mtplib/mtp_boolean.h"





class VerilogSim {

static VerilogSim* singleton;
static boolean     diagUsesHardware;

  VerilogSim();

public:

  static void create() {if (!singleton) singleton = new VerilogSim;}

  static void kill() 
                {if (singleton) {delete singleton; singleton = 0;} diagUsesHardware = TRUE;}

 ~VerilogSim() {}

  friend boolean diagUseHW();
  };




inline boolean diagUseHW() {return VerilogSim::diagUsesHardware;}

#endif

