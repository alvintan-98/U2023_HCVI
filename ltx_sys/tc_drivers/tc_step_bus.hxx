#include "include/sti_bus.hxx"
#include "include/sti_bus.h"



class STI : public STI_BUS
{
public:

  STI();

  //////////////////////////////////////////////////////////
  //
  // interface to STI  
  //
  /////////////////////////////////////////////////////////

   
    
  /* New API Stuff */
  unsigned int WriteBoxRegister(unsigned short box,  unsigned short module, unsigned short offset,  unsigned short data);
  unsigned int ReadBoxRegister (unsigned short box,  unsigned short module, unsigned short offset,  unsigned short *data);
  unsigned int WriteRegister(unsigned short slot, unsigned short offset,  unsigned short data);
  unsigned int ReadRegister (unsigned short slot, unsigned short offset,  unsigned short *data);
  unsigned int WriteBlock   (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data, unsigned short inc);
  unsigned int ReadBlock    (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data);
  unsigned int WriteDutBusRegister(unsigned short offset,  unsigned short data);
  unsigned int ReadDutBusRegister (unsigned short offset,  unsigned short *data);

  void status ( void );

private:
    STI_BUS_PTRS TC_STI_func_ptrs;
    bool bus_ok;


};


extern STI sti_bus;


