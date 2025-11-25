#ifndef __DDTypes_h__
#define __DDTypes_h__

#include "PatternDll.h"

// DD Type used for parsing - allows dd specific opcodes, 
// pattern data types and ext microcodes to used or ignored
// Set to singlke bit only these values get ored

#define STEPTECH_DD1    0x0001 // StepTech DD First Version (Default)
#define MTEST_DUTIO_DD1 0x0002 // MTest DutIO DD First Version
#define LTXFX_DD1       0x0004 // LTX FX DD First Version
#define MAX_DDTYPE      LTXFX_DD1
#define MAX_DDTYPES     3

#include <cstdio>
#include <cstdlib>
#include <cstring>



class PatternExport DDType
{
public:
    // get and set the parse langugage type
    // default type is STEPTECH_DD1

    static void          SetDDType(unsigned int type);
    static unsigned int GetDDType(void);
    static bool          Allowed(unsigned int type);
    static const char  * CurTarget(void);

    static unsigned int GetShortMemorySize();
    static unsigned int GetLongMemorySize();

    static const char* GetShortMemoryName();
    static const char* GetLongMemoryName();
    static unsigned int GetMaxLongMemoryRepeatCount();

    static void          SetBinaryFileVersion(unsigned int version);
    static unsigned int GetBinaryFileVersion(void);
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
