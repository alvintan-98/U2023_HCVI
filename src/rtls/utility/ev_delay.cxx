/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.
 
   ***************************************************************************** */

#include <tm_globals.hxx>
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"

//############################################################### EVt_delay
//#  This function executes a TPA delay.                                  #
//#########################################################################
void EVt_delay(const float value, const char* TM_id, const char* file, const int32 line) {

    const float MAX_RTLS_DELAY_VALUE = 0.4;  // seconds
    float delay_value = value;
    const char *bad_number_string = testForBadNumber(delay_value);

    if (bad_number_string != NULL) {
        float bad_value_constraint = MAX_RTLS_DELAY_VALUE * 50.0; // Ensure an effect is noticeable, but not too excessive.
        static char buff1[1024];   /* 'static' prevents stack overflow issues */
        sprintf (buff1, "Unresolved time delay value (%ss) is not allowed. Time delay value defaults to (%5.3fs).", EV_NS(bad_number_string), bad_value_constraint);
        tr_error_handler (ERR_ADVISORY, TR_DELAY, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, EV_NS(buff1));
        delay_value = bad_value_constraint;  // Constrain value to prevent "apparent" hang, but program continues (reference SPR 98791).
    }

    int counter = (int)(delay_value / MAX_RTLS_DELAY_VALUE);
    for (int count = counter; count > 0; count--)
        if (TM_id == NULL)
             write_float(TTDLY, MAX_RTLS_DELAY_VALUE, ev_MinorId::NIL, file, line);
        else write_float(TTDLY, MAX_RTLS_DELAY_VALUE, TM_id, file, line);
    if (TM_id == NULL)
         write_float(TTDLY, delay_value - counter * MAX_RTLS_DELAY_VALUE, ev_MinorId::NIL, file, line);
    else write_float(TTDLY, delay_value - counter * MAX_RTLS_DELAY_VALUE, TM_id, file, line);
    //---- Dummy read to force a wait for time delay on the TPA server:
    (void)read_float(TTDLY, "Time_delay", __FILE__, __LINE__);

} // End of EVt_delay...
