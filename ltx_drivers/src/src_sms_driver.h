#ifndef SRC_SMS_DRIVER_H
#define SRC_SMS_DRIVER_H

#include "extm_wrapper_auto.h"

void clear_src_sms      (unsigned short*, unsigned short, const FP_clear_src__ *);
void connect_src_sms    (unsigned short*, unsigned short, const FP_connect_src__ *);
void define_src_sms     (unsigned short*, unsigned short, const FP_define_src__ *);
void disconnect_src_sms (unsigned short*, unsigned short, const FP_disconnect_src__ *);
void initialize_src_sms (unsigned short*, unsigned short, const FP_initialize_src__ *);
void load_src_sms       (unsigned short*, unsigned short, const FP_load_src__ *);
void read_src_sms       (int, unsigned short, const FP_read_src__ *, enum SRC_READ);
void set_src_sms        (unsigned short*, unsigned short, const FP_set_src__ *);
void select_src_sms     (unsigned short*, unsigned short, const FP_select_src__ *);
void start_src_sms      (unsigned short*, unsigned short, unsigned short*, unsigned short, const FP_start_src__ *);
void stop_src_sms       (unsigned short*, unsigned short, const FP_stop_src__ *);
void measure_src_sms    (unsigned short*, unsigned short, const FP_measure_src__ *);

#endif
