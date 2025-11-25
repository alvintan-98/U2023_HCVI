#ifndef ACMUX_HXX
#define ACMUX_HXX
//##############################################################################
//  The eVt_acmux class is used to communicate to the ACMUX controller.  A description is as follows:                         //
//  Public member functions:
//    busy          Returns TRUE if the ACMUX is busy, FALSE otherwise.
//    connect       Connects the ACMUX in the specified manner.  The connection types available are specified in the
//                  eVt_acmux_connect enumeration.  Optionally, this routine will wait for the ACMUX relays to settle.
//    context       Sets the ACMUX to the proper context for this object.  This function should be called whenever
//                  there is a possibility that the head number may have been changed.  This function will update
//                  the context as quickly as possible and will wait for any relay settling time that may be necessary.
//    get_head      Returns the presently connected head number.
//    get_relays    Returns the the bit values of the relay drive bits.  Bits <15:0> will contain the RD16 through RD1
//                  values of the ACMUX respectively.
//    identify      Asks the ACMUX to identify itself.  The revision of the software on the ACMUX  is passed back as
//                  well as the option jumper OPT2 and OPT1 values.  The function  returns TRUE if the ACMUX is present
//                  and functioning, FALSE otherwise.
//    reset         Resets the ACMUX to the default configuration for the presently selected head.
//    set_head      Connects the ACMUX to the specified head.
//    set_relays    Sets the relay drive bits on the ACMUX to the specified values.  Bits <15:0> will contain the RD16
//                  through RD1 values of the ACMUX respectively
//    valid         Returns TRUE if this object is valid (good), FALSE otherwise.
//##############################################################################

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(GPIB_HXX)
#include <gpib.hxx>
#endif

class eVt_acmux {
public:
    enum eVt_acmux_connect {
        NO_CONNECTION = 0, // Indicate no connection or unknown connection
        ARM1_CHAN2,
        ARM1_DIRECT,
        ARM1_OFF,
        ARM1_SYNC1,
        ARM1_SYNC2,
        ARM2_CHAN2,
        ARM2_DIRECT,
        ARM2_OFF,
        ARM2_SYNC1,
        ARM2_SYNC2,
        CAL1_DIRECT,
        CAL1_MUX,
        CAL2_DIRECT,
        CAL2_MUX,
        CH1_DIRECT,
        CH1_MUX,
        CH2_DIRECT,
        CH2_MUX
    };// eVt_acmux_connect

    eVt_acmux(int head_number = 1, boolean concurrent_mode = FALSE);
    ~eVt_acmux(void);
    boolean    busy(void);
    boolean    connect(eVt_acmux_connect connection, boolean wait_for_settle = FALSE);
    boolean    update_conn(eVt_acmux_connect req, eVt_acmux_connect &curr, const char *txt_cmd, double delay_time );
    void       context(void);
    int        get_head(void) const;
    boolean    identify(int& major_rev, int& minor_rev, int& jumpers);
    void       reset(void);
    void       set_head(int head_number = 1);
    void       set_relays(unsigned16 relay_values);
    boolean    valid(void) const;

/*************************************************************************************
  current_delay_time and current_start_time are used for the amount of time to wait
  before sending the acmux anything else.  The function use_talk is used to set the
  two variables. use_talk is used to send a gpib talk command to the acmux hardware.
  The function wait_delay_time is used to wait for the acmux to 
  process the command before doing something else.
  ***********************************************************************************/
private:
    eVt_acmux(eVt_acmux&);   // Declared so the compiler won't generate a default instance
    void              operator = (eVt_acmux&); // Declared so the compiler won't generate a default instance
    void              use_talk(const char *command, double new_delay_time);
    void              wait_delay_time() const;
    eVt_gpib*         acmux_gpib;          // The GPIB object pointer to the ACMUX
    int               object_head_number;  // This objects head number
    boolean           object_ok;           // ACMUX object is valid.
    eVt_acmux_connect connInp1;            // what is input 1 connected to
    eVt_acmux_connect connInp2;            // what is input 2 connected to
    eVt_acmux_connect connCal1;            // what is cal 1 connected to
    eVt_acmux_connect connCal2;            // what is cal 2 connected to
    eVt_acmux_connect connArm1;            // what is arm 1 connected to
    eVt_acmux_connect connArm2;            // what is arm 2 connected to
    double            current_delay_time;  // holds the current delay time
    double            current_start_time;  // holds the current start time the command was given
};// eVt_acmux
#endif
