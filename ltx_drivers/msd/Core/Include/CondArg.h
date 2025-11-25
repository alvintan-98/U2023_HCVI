#ifndef __CondArg_h__
#define __CondArg_h__

#include "PatternDll.h"
#include "SourceFile.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"

#include <iostream>
#include <fstream>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


#define CONDARG_INVERT 0x80

// to add a new conditional arg:
// 1: add to the end of CondArgType
//    - do not change the order or you will break existing pattern data files;
// 2: update the CONDARG_LAST define by setting it to your new enum name
// 3: update condArgList[] in CondArg.cpp;
//    - keep the order the same as the CondArgType enum list

typedef enum
{
    CONDARG_NONE = 0x00, // default cond arg;
    CONDARG_TR, CONDARG_TRUE = CONDARG_TR,
    CONDARG_AF,
    CONDARG_C1,
    CONDARG_C2,
    CONDARG_DM,
    CONDARG_DG,
    CONDARG_WG,
    CONDARG_SM,
    CONDARG_PF,
    CONDARG_SDM,
    CONDARG_PP, // PROM-Programming pulse in-progress
    CONDARG_PI, // PMU-Integrating current measurement in-progress
    CONDARG_AA, // Analog-Acquisition sampling burst in-progress
    CONDARG_PA, // PDM-Acquisition count burst in-progress
    CONDARG_NZC1,
    CONDARG_NZC2,
    CONDARG_NZC3,
    CONDARG_NZC4,
    CONDARG_GF, CONDARG_GFLAG = CONDARG_GF,
    CONDARG_F1,
    CONDARG_F2,
    CONDARG_F3,
    CONDARG_FAIL,
    CONDARG_S1, CONDARG_CONT = CONDARG_S1,
    CONDARG_PASS,
    CONDARG_SEQF,
    CONDARG_FALSE,

    CONDARG_LAST // keep last
} CondArgType;

typedef struct 
{
    const char *condArgString;
    unsigned int ddType;
} CondArgList;

// ordered in CONDARG_<type> order;
extern CondArgList condArgList[];

class PatternExport CondArg
{
public:

    // copy;
    CondArg(const CondArg &condArg);

    // create;
    CondArg(CondArgType      condArg, 
	    unsigned int     invert = 0);


    // load from binary file;
    CondArg(istream          *in,
	    MsgList          *ml);


#ifdef TEST_CondArg
    void           WriteASCII (ostream *out)           const;
#endif
    bool           IsType     (CondArgType condType)   const;
    bool           SameCondArg(const CondArg &condArg) const;

    bool           operator== (const CondArg &condArg) const;
    bool           operator== (CondArgType    condArg) const;
    bool           operator!= (const CondArg &condArg) const;
    bool           operator!= (CondArgType    condArg) const;

    unsigned char *GetCondArgData(void);

    static void Parse(unsigned char   *condArg,
		      char           **line,
		      MsgList          *ml,
		      const SourceFile *sf = (SourceFile *)0,
		      const SourceLine *sl = (SourceLine *)0);

    static void WriteASCII (const unsigned char   *condArg,
			    ostream               *out);

    const CondArg &operator=(const CondArg &condArg);

private:

    void Init(void) { m_condArg = CONDARG_NONE; }

    unsigned char m_condArg;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
