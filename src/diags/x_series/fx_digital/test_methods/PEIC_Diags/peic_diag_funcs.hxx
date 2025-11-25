// Copyright (C) LTX Corporation 2003
//          ALL RIGHTS RESERVED
//
// Author: Nat Greco
// Module: peic_diag_funcs.hxx
// Created: April 1, 2003
// Description:  Library to be used with PeicDiagsTM

#ifndef PEIC_DIAG_FUNCS_HXX
#define PEIC_DIAG_FUNCS_HXX

#include <dcvPinFilter.hxx>



#define STORED_STATE_OFF  if( EV_CURTP -> GetSSFlag( ) ) EV_CURTP -> SetSSFlag ( FALSE ) ;
#define MAX_RELAY_LOOP 64

static const int numPpmuAvgs = 10;

void BreakPoint_Levels(boolean TestRslt, const char *brk_str);


struct PecVerOpt_struct{
   EV_Pgid                         test_pins;
   boolean                         Test_enable;
   float                           Impedance_verify_I;
   int                             Relay_loop_count;
   int                             Guardband;
   boolean                         Factory_Relay_Test;
   dcv_BoardType                   boardType;
   boolean                         Enable_path_resistance_test;
//      boolean                         Enable_temperature_test;
//      boolean                         Enable_relay_test;
//      boolean                         Enable_PE_load_mode_test;
//      boolean                         Enable_PE_output_test;
   PecVerOpt_struct()
   {
      Test_enable = false;
      Impedance_verify_I = 0.0;
      Relay_loop_count = 0;
      Guardband = 0;
      Factory_Relay_Test = false;
      boardType = Pec_FX;
      Enable_path_resistance_test = false;
   }
};

void ProcessRepeatInfo(double *values, int num_vals,
                              double *min_val, double *max_val,
                              double *slope_val, double *stddev_val,
                              double *ave_val);


// getTestID_Off -- Get offset to add to test ID depending on board type.
int32 getTestID_Off(dcv_BoardType brdType);

const int32 testPointInc = 100000;


#endif
