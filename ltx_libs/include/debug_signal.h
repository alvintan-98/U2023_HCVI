/* debug_signal.h
 * 
 *  Copyright 2000, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  00-01-20    wbm     Created sun extended signal debug capability 
 */
#pragma once

#include "stdio.h"

int setup_signal_debug(int signal_number, FILE *debug_channel, 
    void (*user_signal_handler)(int user_signal_number) );
