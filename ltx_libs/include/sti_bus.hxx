// sti_bus.hxx
// Open Platform Bus Class

#ifdef ClassDoc

NAME

     STI_BUS

SYNOPSIS 


DESCRIPTION

    The STI_BUS  class is designed to be instantiated once for each
    type of buses.  It specifies the interfaces to the bus.

METHODS

    Above methods (except for inlines) are described in tc_drivers/tc_step_bus.cxx

REVISION HISTORY

    11-Apr-02   dlr     Created

#endif  // ClassDoc


#ifndef STI_BUS_HXX
#define STI_BUS_HXX


class STI_BUS
{
  public:

  STI_BUS() {};

  virtual ~STI_BUS() {};  //just in case ever needed
  

  /* New API Stuff */
    
  virtual unsigned int WriteRegister (unsigned short slot, unsigned short offset, unsigned short data) = 0;
  virtual unsigned int ReadBoxRegister (unsigned short box,  unsigned short module, unsigned short offset,  unsigned short *data)= 0;
  virtual unsigned int WriteBoxRegister(unsigned short box,  unsigned short module, unsigned short offset,  unsigned short data)= 0;
  virtual unsigned int ReadRegister (unsigned short slot, unsigned short offset,  unsigned short *data)= 0;
  virtual unsigned int WriteBlock   (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data, unsigned short inc)= 0;
  virtual unsigned int ReadBlock    (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data)= 0;
  virtual unsigned int WriteDutBusRegister(unsigned short offset,  unsigned short data)= 0;
  virtual unsigned int ReadDutBusRegister (unsigned short offset,  unsigned short *data)= 0;
 
  virtual void status ( void ) = 0;

  private:

};


#define STI_TH1_BOX     0x0F
#define MAX_BOXES       0x0F 
#define MAX_TH_1_SLOTS   32
#define STI_DEF_MODULE  0x0


#endif //STI_BUS_HXX
