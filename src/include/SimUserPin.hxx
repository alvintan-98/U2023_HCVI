//
// this class is for pattern simulation pin usage
// 5-6-92 VG
//

#ifndef PATTERN_SIM_PIN
#define PATTERN_SIM_PIN

#ifndef PIN_GROUP_ID_HXX
#include "Pgid.hxx"
#endif

class SimUserPin
{
  protected :
   EV_Pgid pgid;
   int effective_pin_index;
   char status_flag;
 
  public :
   SimUserPin();                        // constructor
   SimUserPin ( EV_Pgid cpgid, int epin_index = -1 );  // constructor
   ~SimUserPin();                       // destructor
   void set_pgid ( EV_Pgid cpgid );      // establish pgid value
   void set_epin_index( int pin_index ); // establish epin index value
   EV_Pgid get_pgid();         // return pgid
   int get_pin_number();       // return pin number
   char* get_signal_name();    // return signal (pin) name
   int get_epin_index();       // return epin index value
   void set_status_flag( char value );
   char get_status_flag();
};

#endif


