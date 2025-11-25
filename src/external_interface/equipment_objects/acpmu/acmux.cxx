//##############################################################################
//  Module:  acmux.cxx
//  Created: GJL  12-21-1994
//  History:
//     9-21-2000 -Aday- Added function use_talk that sends the gpib talk commands.  This function
//                      takes a delay time.  The delay time is what the acmux needs to process the
//                      command it received.  The delay time that is in the call is the MEASURED
//                      time that the acmux took to process the command.
//##############################################################################

#include <gpib.hxx>
#include <acmux.hxx>
#include <string.h>

static char     poll_status, error_text[80] = "", gpib_message[80] = "";
static int      errorCode, length;
static eV_timer timer;
const double    command_finish_time_margin = 0.000200; // Additonal time for margin LTXun13323.

//### eVt_acmux::eVt_acmux ***********************************************************************************************
eVt_acmux::eVt_acmux(int head_number, boolean concurrent_mode) {
    object_ok = FALSE;
    if (head_number < 1 || head_number > 2) {
        TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_acmux::eVt_acmux - Invalid head number %d (s/b 1 or 2)", head_number);
        return;
    }
    current_delay_time = 0.0;
    current_start_time = ev_GetTime();
//---- Determine what the GPIB address of the ACMUX is:
int gpib_address = 10;
    if (concurrent_mode) // 10 for both heads
         gpib_address = 9 + head_number;  // 10 for head 1, 11 for head 2
//---- Create a GPIB object and initialize the bus:
    acmux_gpib = new eVt_gpib(eV_gpib_sys_bus, gpib_address, head_number);
    if (!acmux_gpib->valid()) {
        TR_DEBUG0(GPIB_COMMAND, BIT_0, FALSE, "eVt_acmux::eVt_acmux -  Unable to validate GPIB object");
        return;
    }
    acmux_gpib->initialize();
    acmux_gpib->remote_enable();
//---- See if the hardware is attached:
    acmux_gpib->serial_poll(poll_status);
    if (!acmux_gpib->error(errorCode, error_text)) { // ACMUX is ok
        object_ok = TRUE;
        object_head_number = 0;   // initially no head is assumed selected and no connections are assumed
        connInp1 = NO_CONNECTION;   connInp2 = NO_CONNECTION;
        connCal1 = NO_CONNECTION;   connCal2 = NO_CONNECTION;
        connArm1 = NO_CONNECTION;   connArm2 = NO_CONNECTION;
//---- Initialize the ACMUX box for this head:
        set_head(head_number);
        reset();
        connect(CH1_MUX,  TRUE);
        connect(CH2_MUX,  TRUE);
        connect(ARM1_OFF, TRUE);
        connect(ARM2_OFF, TRUE);
    } // ACMUX is ok
    else TR_DEBUG2(GPIB_COMMAND, BIT_0, FALSE, "eVt_acmux::eVt_acmux -  GPIB object has a %s error, code = %d!", EV_NS(error_text), errorCode);
} // eVt_acmux::eVt_acmux

//### eVt_acmux::~eVt_acmux ***********************************************************************************************
eVt_acmux::~eVt_acmux(void) {
    delete(acmux_gpib);
} // eVt_acmux::~eVt_acmux

//### eVt_acmux::busy **************************************************************************************************
boolean eVt_acmux::busy(void) {
    if (!object_ok)
        return(FALSE); // non-valid ACMUX is not busy
//---- Wait for the acmux to finish the command processing.  LTXun13323
    wait_delay_time();
    acmux_gpib->serial_poll(poll_status);
    if (acmux_gpib->error(errorCode, error_text))
        return(FALSE); // non-valid ACMUX is not busy
    return((boolean)(((int)poll_status & 0x80) == 0x80));
} // eVt_acmux::busy

//### eVt_acmux::update_conn ************************************************************************************************
boolean eVt_acmux::update_conn(eVt_acmux_connect request, eVt_acmux_connect& current, const char* text_command, double delay_time) {
    if (request != current) {
        use_talk(text_command, delay_time);
        current = request;
        return(TRUE); // indicates new path was selected
    }
    return(FALSE);           // indicates no new path was selected
} // eVt_acmux::update_conn

//### eVt_acmux::connect ************************************************************************************************
boolean eVt_acmux::connect(eVt_acmux_connect conn, boolean wait_for_settle) {
    if (!object_ok)
        return(FALSE);
boolean newPath = FALSE;
    switch(conn) {
        case ARM1_CHAN2 : newPath = update_conn (conn, connArm1, "ARM1 CHAN2", 0.000520+command_finish_time_margin);  break;
        case ARM1_DIRECT: newPath = update_conn(conn, connArm1, "ARM1 DIRECT", 0.000360+command_finish_time_margin);  break;
        case ARM1_OFF   : newPath = update_conn(conn, connArm1, "ARM1 OFF",    0.000420+command_finish_time_margin);  break;
        case ARM1_SYNC1 : newPath = update_conn(conn, connArm1, "ARM1 SYNC1",  0.000450+command_finish_time_margin);  break;
        case ARM1_SYNC2 : newPath = update_conn(conn, connArm1, "ARM1 SYNC2",  0.000490+command_finish_time_margin);  break;
        case ARM2_CHAN2 : newPath = update_conn(conn, connArm2, "ARM2 CHAN2",  0.000660+command_finish_time_margin);  break;
        case ARM2_DIRECT: newPath = update_conn(conn, connArm2, "ARM2 DIRECT", 0.000500+command_finish_time_margin);  break;
        case ARM2_OFF   : newPath = update_conn(conn, connArm2, "ARM2 OFF",    0.000560+command_finish_time_margin);  break;
        case ARM2_SYNC1 : newPath = update_conn(conn, connArm2, "ARM2 SYNC1",  0.000590+command_finish_time_margin);  break;
        case ARM2_SYNC2 : newPath = update_conn(conn, connArm2, "ARM2 SYNC2",  0.000624+command_finish_time_margin);  break;
        case CAL1_DIRECT: newPath = update_conn(conn, connCal1, "CAL1 DIRECT", 0.000630+command_finish_time_margin);  break;
        case CAL1_MUX   : newPath = update_conn(conn, connCal1, "CAL1 MUX",    0.000640+command_finish_time_margin);  break;
        case CAL2_DIRECT: newPath = update_conn(conn, connCal2, "CAL2 DIRECT", 0.000660+command_finish_time_margin);  break;
        case CAL2_MUX   : newPath = update_conn(conn, connCal2, "CAL2 MUX",    0.000680+command_finish_time_margin);  break;
        case CH1_DIRECT : newPath = update_conn(conn, connInp1, "CH1 DIRECT",  0.000250+command_finish_time_margin);  break;
        case CH1_MUX    : newPath = update_conn(conn, connInp1, "CH1 MUX",     0.000270+command_finish_time_margin);  break;
        case CH2_DIRECT : newPath = update_conn(conn, connInp2, "CH2 DIRECT",  0.000280+command_finish_time_margin);  break;
        case CH2_MUX    : newPath = update_conn(conn, connInp2, "CH2 MUX",     0.000290+command_finish_time_margin);  break;
    } // switch connection
    if (wait_for_settle)
        while(busy()) timer.delay(0.0005);
    return(newPath);
} // eVt_acmux::connect

//### eVt_acmux::context *********************************************************************************************
void eVt_acmux::context(void) {
    if (!object_ok)
        return;
    set_head(object_head_number);
    while (busy())
        timer.delay(0.0005);
} // eVt_acmux::context
//### eVt_acmux::identify ******************************************************************************************
boolean eVt_acmux::identify(int& major_rev, int& minor_rev, int& jumpers) {
//---- Initialize the values in case of early return:
    major_rev = minor_rev = jumpers = 0;
    if (!object_ok)
        return(FALSE);
    use_talk("*IDN?", 0.000400+command_finish_time_margin); // wait for command to be processed by acmux LTXun13323
//---- Wait for the acmux to finish the command processing.  LTXun13323
    wait_delay_time();
    acmux_gpib->listen(gpib_message, length);
    if (acmux_gpib->error(errorCode, error_text))
        return(FALSE); // ACMUX is not responding
    major_rev = (int)(gpib_message[10] - '0');
    minor_rev = (int)(gpib_message[12] - '0');
    jumpers   = (int)(gpib_message[14] - '0');
    return(TRUE);
} // eVt_acmux::identify

//### eVt_acmux::reset **************************************************************************************************
void eVt_acmux::reset(void) {
    if (!object_ok)
        return;
    use_talk("*RST", 0.000370+command_finish_time_margin);  // wait for command to be processed by acmux LTXun13323
} // eVt_acmux::reset

//### eVt_acmux::set_head *********************************************************************************************
void eVt_acmux::set_head(int head_number) {
    if (!object_ok)
        return;
    if (head_number == object_head_number)   // is this head already selected?
        return;                          //  yes, so don't set it again
    if (head_number == 1 || head_number == 2)
        object_head_number = head_number;
    else return;
    use_talk((char *)(object_head_number == 2 ? "HEAD 2" : "HEAD 1"), 0.000120+command_finish_time_margin);  // wait for timer to be processed by acmux LTXun13323 
} // eVt_acmux::set_head

//### eVt_acmux::valid *********************************************************************************************
boolean eVt_acmux::valid(void) const {
    return(object_ok);
} // eVt_acmux::valid

//### eVt_acmux::use_talk *********************************************************************************************
void eVt_acmux::use_talk(const char* command, double new_delay_time) {
    if (command == NULL)
        return;
// Wait for the acmux to finish the command processing.  LTXun13323
    wait_delay_time();
    acmux_gpib->talk(command);
// Set new values for delay_time and start_time.
    current_delay_time = new_delay_time > 0 ? new_delay_time : 0;
    current_start_time = ev_GetTime();
} // eVt_acmux::use_talk

//### eVt_acmux::check_delay_time **************************************************************************************
void eVt_acmux::wait_delay_time() const {
// Wait for the acmux to finish the command processing.
double present_delay_time = current_start_time + current_delay_time - ev_GetTime();
    if (present_delay_time > 0)
        timer.delay(present_delay_time);
}
