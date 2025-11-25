#ifndef QDIAG_EXEC_HXX
#define QDIAG_EXEC_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: diag_exec.hxx - header file for the quick_diag class.

	Created: Todd Kemmerling  August 28, 1991

    History:
	 9/04/91 -mpb- Chanded structs for DPS to allow for 3 DPS types.
	 9/05/91 -mpb- Added pin level tests to quick_diag class.
	 9/18/91 -mpb- Removed MAX_PIN_READINGS and added MAX_LEVELS_TYPES.
	10/20/92 -mpb- Added structs and data members for summary.
 ***************************************************************************/

#ifndef TR_TYPEDEFS
#endif
#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

class Chrptr1dArray;

#define QUICKDIAG_MAX_TESTS 17
#define QUICKDIAG_POSSIBLE_TESTS 25
#define MAX_VI_TESTS 6
#define MAX_PS_TESTS 3
#define MAX_PS_READINGS 34
#define MAX_LEVELS_TYPES 10    // 9 + 1 DUMMY for location 0. 

typedef struct 
  {
    tr_float_t min;
    tr_float_t target;
    tr_float_t max;
  } exp_vals;


typedef struct 
  {
    tr_float_t start;
    tr_float_t stop;
    tr_float_t increment;
    tr_float_t tolerance;
  } test_values;

typedef struct
  { 
    exp_vals psv[MAX_PS_TESTS][MAX_PS_READINGS];
  } exp_psvals;

typedef struct
  {
    int fails;
    boolean tested;
  } sumrec1;

typedef struct
  {
    int fails;
    int ntests;
    boolean tested;
  } sumrec2;


class quick_diag
{
  private:
    exp_vals ad_vals[8];
    exp_vals vi_vals[MAX_VI_TESTS][16];
    exp_psvals ps_vals[3];
    exp_vals pin_vals[MAX_LEVELS_TYPES][3];
    int line;       /* used to keep track of the lines of datalogging */
    int index;
    int test_array[25];
    int last_test;
    sumrec1 ADSUM;
    sumrec1 PMUSUM[PMU_PER_TPA];
    sumrec2 DPSSUM[DPS_PER_TPA_ARRAYSIZE];
    sumrec2 REFSUM[10];  // One location per reference tested.  Location 0 is a dummy location.
        
  public:
    quick_diag();
    int  get_max_tests();
    int  get_first_test();
    int  get_next_test();
    int  get_memsize();
};
     
#endif
