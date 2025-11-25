#include "include/gpib.h"
#include "include/op_bus.hxx"



class OpGPIBDevice
{
public:
  OpGPIBDevice ( void );
  OpGPIBDevice ( unsigned short addr );
  OpGPIBDevice ( const char * dev_name );
  OpGPIBDevice ( OpGPIBDevice& dev );
  OpGPIBDevice ( OpGPIBDevice& dev, unsigned short instances );
  
private:
  unsigned short address;
};



class GPIB : public OP_BUS
{
public:

  GPIB();

  //////////////////////////////////////////////////////////
  //
  // interface to GPIB  
  //
  /////////////////////////////////////////////////////////

  unsigned int initialize(  );
  
  void set_regs(VOLATILE GPIB_REGS  *gpRegs){this->gpib_regs = gpRegs;}

  unsigned int set_timeout( const float tmout_msec );
  
  unsigned int trigger( const unsigned short address );
  unsigned int trigger( const unsigned short *address );
  
  unsigned int device_clear( );
  unsigned int device_clear( unsigned short address );
  unsigned int device_clear( unsigned short *address );
  
  unsigned int talk( const unsigned short address, const char *message,
                      const int eoi = true, const char END_char = '\0' );
  unsigned int talk( const unsigned short address, const char *data,
                      unsigned int data_length, const int eoi = true );
  unsigned int talk( const unsigned short *address, const char *data,
                      unsigned int data_length, const int eoi = true );
  
  unsigned int listen_complete( const unsigned short address, char *buf,
                                 unsigned int buf_len, int *end,
                                 const ListenFlag listen_flag, unsigned int *bytes_read,
                                 const char END_char = '\0');

  unsigned int listen( const unsigned short address, char *buf,
                        unsigned int buf_len, int *end,
                        const ListenFlag listen_flag, unsigned int *bytes_read,
                        const char END_char = '\0');
  
  unsigned int init_hardware ( void );
  
  unsigned int remote_enable ( const int remote );
  
  unsigned int unl_unt ( void );
  
  unsigned int read_state ( char *buf );
  
  unsigned int give ( const unsigned short address );
  
  unsigned int setup_address ( const unsigned short address );
  
  unsigned int serial_poll ( const unsigned short address, unsigned char *spb );
  
  unsigned int send_command ( unsigned char command );

  void status ( void );

private:
  int        controller_id;
  GPIB_TYPE  gpib_type;

  VOLATILE GPIB_REGS  *gpib_regs;

  int           isTimedOut;
  int           isRemoteEnabled;
  float         timeoutInSec;
  unsigned int loopsToWait;

  unsigned char read_byte ( int *eoi_flag );
  void          send_byte ( unsigned char data, int eoi );

  unsigned int send_ascii_data   ( const char *data, const int eoi, const char END_char );
  unsigned int send_binary_data  ( const char *data, const int eoi, unsigned int data_len   );

  void          config_for_talk   (  const unsigned short dest_addr  );
  void          config_for_talk   (  const unsigned short *dest_addr );
  void          config_for_listen (  const unsigned short src_addr   );

  void          device    ( unsigned char mode, unsigned char dev );
  void          wait_for_cic ( void );
  int           wait_output_ready ( void );
};



extern GPIB gpib_bus;
