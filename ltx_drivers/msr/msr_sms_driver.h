#ifndef MSR_SMS_DRIVER_H
#define MSR_SMS_DRIVER_H

#include "extm_wrapper_auto.h"

void clear_msr_sms      (unsigned short*, unsigned short, const FP_clear_msr__ *);
void connect_msr_sms    (unsigned short*, unsigned short, const FP_connect_msr__ *);
void define_msr_sms     (unsigned short*, unsigned short, const FP_define_msr__ *);
void disconnect_msr_sms (unsigned short*, unsigned short, const FP_disconnect_msr__ *);
void initialize_msr_sms (unsigned short*, unsigned short, const FP_initialize_msr__ *);
void read_msr_sms       (int, unsigned short, const FP_read_msr__ *, enum MSR_READ);
void set_msr_sms        (unsigned short*, unsigned short, const FP_set_msr__ *);
void select_msr_sms     (unsigned short*, unsigned short, const FP_select_msr__ *);
void start_msr_sms      (unsigned short*, unsigned short, unsigned short*, unsigned short, const FP_start_msr__ *);
bool wait_msr_sms       (int, unsigned short, const FP_wait_msr__ *);
void measure_msr_sms    (unsigned short*, unsigned short, const FP_measure_msr__ *);

#endif
