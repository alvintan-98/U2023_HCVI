/********************************************************
 *      file    :       hw_signal.cxx
 *      purpose :       deals with the signals that 
 *                      interrupts when talking to TPA.
 ********************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <ev_signal.hxx>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_BUS_FAULTED 0x7FFF

static int vme_timeout = 0;
static int bus_faulted = 0;
static int bus_state = 0;
static int timeout_state = 0;
static int previous = 0;

static SIG_PF prev_bus;
static SIG_PF prev_alarm;


