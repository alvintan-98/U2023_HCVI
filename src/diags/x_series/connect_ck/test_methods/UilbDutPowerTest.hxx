/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef    _UILBDUTSITECHECKER_H_
#define    _UILBDUTSITECHECKER_H_

#include "InitTester.h"               // For GetIDriverPointer()
#include "LbSupport.h"                // For DcvLoadboardInterface

#undef  AUTONUM
#define AUTONUM       (-10000)
#define DUTIO_AUTONUM (-10000)

// These values are chosen so that "trumping" works by bitwise "or",
// and the default constructor value (0) == untested.
typedef enum {
	Untested_result      = 0,
	Pass_result          = 1,
	Skipped_result       = 3,
	Fail_result          = 7
} trumped_result;

static inline trumped_result  operator|(trumped_result  a, trumped_result b)
{ return trumped_result((int) a | (int)b); }
static inline trumped_result& operator|=(trumped_result &a, trumped_result b)
{ a = (a | b); return a; }

typedef	trumped_result UilbDutIoTest(int InstSlot);

// DutIO test functions have the same parameter types as the typedef, above.
trumped_result Qtmu_connect_ck   (int InstSlot);
trumped_result UilbAwgHrTest     (int InstSlot);
trumped_result UilbAwghsbTest    (int InstSlot);
trumped_result UilbDigHrTest     (int InstSlot);
trumped_result UilbDighsbTest    (int InstSlot);
trumped_result UilbDsqTest       (int InstSlot);
trumped_result UilbHcoviTest     (int InstSlot);
trumped_result UilbHvdpOrDpcTest (int InstSlot);
trumped_result UilbHvviTest      (int InstSlot);
trumped_result UilbOviTest       (int InstSlot);
trumped_result UilbSbaSsbaTest   (int InstSlot);
trumped_result UilbVi16BTest     (int InstSlot);
trumped_result UilbVi16Test      (int InstSlot);
trumped_result UilbDutPowerTest  (int InstSlot);
trumped_result HvvixDutIoTest    (int InstSlot);

#ifdef     FX1
trumped_result UilbPecFxTest     (int InstSlot);
trumped_result UilbTmbdFxTest    (int InstSlot);
trumped_result UilbHsioTest      (int InstSlot);
#endif  /* FX1 */

#endif  /* _UILBDUTSITECHECKER_H_ */
