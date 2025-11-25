// op_bus.hxx
// Open Platform Bus Class

#ifdef ClassDoc

NAME

     OP_BUS

SYNOPSIS 


DESCRIPTION

    The OP_BUS  class is designed to be instantiated once for each
    type of buses.  It specifies the interfaces to the bus.

METHODS

    Above methods (except for inlines) are described in tc_drivers/fusion_gpib.cxx

REVISION HISTORY

    01-Apr-02   kyo     Created

#endif  // ClassDoc


#ifndef OP_BUS_HXX
#define OP_BUS_HXX

enum ListenFlag
{
  ListenFlagFixedSize    = 0,
  ListenFlagEOI          = 0x1,
  ListenFlagEndChar      = 0x2,
  ListenFlagBoth         = ListenFlagEOI | ListenFlagEndChar
};


class OP_BUS
{
  public:

  OP_BUS() {};

  virtual ~OP_BUS() {};  //just in case ever needed

  // initialize 
  virtual unsigned int    initialize ( void ) = 0;

  //interface control methods
  virtual unsigned int    set_timeout( const float tmout_msec ) = 0;
  
  //trigger methods
  virtual unsigned int    trigger( const unsigned short address ) = 0;
  virtual unsigned int    trigger( const unsigned short *address ) = 0;
  //  virtual unsigned int    trigger( const OpGPIBDevice& dev ) = 0;
  //  virtual unsigned int    trigger( const OpGPIBDeviceList &devList ) = 0;
  
  //device clear methods
  virtual unsigned int    device_clear( ) = 0;
  virtual unsigned int    device_clear( unsigned short address ) = 0;
  virtual unsigned int    device_clear( unsigned short *address ) = 0;
  //  virtual unsigned int    device_clear( const OpGPIBDevice& dev ) = 0;
  //  virtual unsigned lon     device_clear( const OpGPIBDeviceList& lst ) = 0;
  
  //talking methods
  virtual unsigned int    talk( const unsigned short address, const char *message,
                                 const int eoi, const char END_char = '\0' ) = 0;

  virtual unsigned int    talk( const unsigned short address, const char *data,
                                 unsigned int data_length, const int eoi = 1 ) = 0;

  virtual unsigned int    talk( const unsigned short *address, const char *data,
                                 unsigned int data_length, const int eoi = 1 ) = 0;

  //  virtual unsigned int    talk( const OpGPIBDevice& dev, const char *const msg,
  //                                 const int end = 1, const char END_char = '\0' ) = 0;
  //  virtual unsigned int    talk( const OpGPIBDeviceList& lst, const char *const msg,
  //                                 const int end = 1, const char END_char = '\0' ) = 0;
  //  virtual unsigned int    send_binary( const OpGPIBDeviceList& lst, const char *const data,
  //                                        const unsigned int data_len, const int end = 1 ) = 0;
  //  virtual unsigned int    send_binary( const OpGPIBDevice& dev, const char *const data,
  //                                        const unsigned int data_length, const int end ) = 0;
  
  //listening methods
  virtual unsigned int    listen( const unsigned short address, char *buf,   
                                   unsigned int buf_len, int *end,  
                                   const ListenFlag listen_flag, 
                                   unsigned int *bytes_read, const char END_char = '\0' ) = 0;
 //  virtual unsigned int    listen( const OpGPIBDevice& dev, char *const buf,
  //                                   const unsigned int buf_len, int &end,
  //                                   const LstnFlg lstn_flg, const char END_char = '\0' ) = 0;
    
  //  virtual unsigned int    receive_binary( const OpGPIBDevice& dev, char *const buf,
  //                                           const unsigned int buf_len, unsigned int  &bytes_rcvd,
  //                                           int &end, const LstnFlg lstn_flg = LstnFlgEOI ) = 0;
  
  //serial poll
  //  virtual unsigned int    poll( const OpGPIBDevice &dev, unsigned short &status ) = 0;
  
  //wait for SRQ from the device
  //  virtual unsigned int    wait_for_srq( const OpGPIBDevice& dev, const unsigned int tmout_msec,
  //                                         unsigned short &status, int &timed_out ) = 0;
  
  //  static  const char       *errorMsg( const unsigned int err );
  
  virtual unsigned int  init_hardware ( void ) = 0;
  virtual unsigned int  remote_enable ( const int remote ) = 0;
  virtual unsigned int  unl_unt ( void ) = 0;
  virtual unsigned int  read_state ( char *buf ) = 0;
  virtual unsigned int  give ( const unsigned short address ) = 0;
  virtual unsigned int  setup_address ( const unsigned short address ) = 0;
  virtual unsigned int  serial_poll ( const unsigned short address, unsigned char *spb ) = 0;
  virtual unsigned int  send_command ( unsigned char command ) = 0;
  
  // used for debugging
  virtual void status ( void ) = 0;

  private:
  //  OP_BUS( OpGPIB& );                      //no copy constructor
  //  OP_BUS&     operator =( OP_BUS& );      //nor assign operator allowed
};




#endif //OP_BUS_HXX
