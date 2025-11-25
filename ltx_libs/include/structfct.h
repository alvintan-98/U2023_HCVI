/* 
**  structfct.h -- Include file for structfct.c
**
*/

#ifndef STRUCTFCT_PH 
#define STRUCTFCT_PH 

enum {
    STRUCT_LOW_LIMIT = 3,
    STRUCT_HIGH_LIMIT,
    STRUCT_SIM_VALUE,
    STRUCT_UNITS,
    STRUCT_FAIL_BIN,
    STRUCT_LEN_TEST_PINS,
    STRUCT_TEST_PINS,
    STRUCT_TEST_TEXT
};

//note: those macros use class (BG_CadenceEngine) member struct_offset, when they
//are used inside class functions they should work, they can not be used outside
//of class environment
#define struct_major_id(p)      *((LWORD *)(p))
#define struct_minor_id(p)      *((LWORD *)(p) + 1)

#define struct_test_result(p)    (INT *) ((BYTE *)(p) + 2 * sizeof(LWORD))

#define struct_double_low_limit(p)   (DOUBLE *) ((BYTE *)(p) + struct_offset[STRUCT_LOW_LIMIT])
#define struct_double_high_limit(p)  (DOUBLE *) ((BYTE *)(p) + struct_offset[STRUCT_HIGH_LIMIT])
#define struct_double_sim_value(p)   (DOUBLE *) ((BYTE *)(p) + struct_offset[STRUCT_SIM_VALUE])

#define struct_integer_low_limit(p)  (INT *) ((BYTE *)(p) + struct_offset[STRUCT_LOW_LIMIT])
#define struct_integer_high_limit(p) (INT *) ((BYTE *)(p) + struct_offset[STRUCT_HIGH_LIMIT])
#define struct_integer_sim_value(p)  (INT *) ((BYTE *)(p) + struct_offset[STRUCT_SIM_VALUE])

#define struct_units(p)          (STRING *) ((BYTE *)(p) + struct_offset[STRUCT_UNITS])
#define struct_fail_bin(p)       (STRING *) ((BYTE *)(p) + struct_offset[STRUCT_FAIL_BIN])

#define struct_len_test_pins(p) *(WORD *) ((BYTE *)(p) + struct_offset[STRUCT_LEN_TEST_PINS])
#define struct_test_pins(p)      (WORD *) ((BYTE *)(p) + struct_offset[STRUCT_TEST_PINS])

#define struct_test_text(p)      (STRING *) ((BYTE *)(p) + struct_offset[STRUCT_TEST_TEXT])

#define struct_boolean_sim_value(p)   (WORD *) ((BYTE *)(p) + struct_offset[STRUCT_SIM_VALUE])


#endif
