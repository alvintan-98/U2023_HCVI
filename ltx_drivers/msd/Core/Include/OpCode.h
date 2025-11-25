#ifndef __OpCode_h__
#define __OpCode_h__

#include "PatternDll.h"
#include "SourceFile.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"
#include "CondArg.h"
#include "NumericArg.h"
#include "DDTypes.h"

// to add an opcode
// 1: add enum to OpCodeType
//    - do not change the order or you will break 
//      existing pattern data files!!
// 2: update the OPCODE_LAST define by setting it your new enum name;
// 3: update opCodeList[] in OpCode.cpp;
//    - keep the parsing table order the same as the enum table order;

typedef enum
{
    OPCODE_NOP  = 0x00,
    OPCODE_LCNT,
    OPCODE_ENDL,
    OPCODE_JMP,
    OPCODE_CJMP,
    OPCODE_JSR,
    OPCODE_CJSR,
    OPCODE_RTN,
    OPCODE_CRTN,
    OPCODE_HALT,
    OPCODE_CWAIT,
    OPCODE_REP,

    OPCODE_KA,
    OPCODE_RCODE,

    OPCODE_LWAL,
    OPCODE_LWAH,
    OPCODE_LWLH,
    OPCODE_LWLL,

    OPCODE_LSAL,
    OPCODE_LSAH,
    OPCODE_LSLH,
    OPCODE_LSLL,

    OPCODE_JMPI,
    OPCODE_JSRI,
    OPCODE_CJSRI,
    OPCODE_FAIL,
    OPCODE_COND,
    OPCODE_LCN1,
    OPCODE_LCN2,
    OPCODE_LCN3,
    OPCODE_LCN4,
    OPCODE_DCN1,
    OPCODE_DCN2,
    OPCODE_DCN3,
    OPCODE_DCN4,

    OPCODE_FLAG, // internal FX1 digital opcode
    OPCODE_MODE, // internal FX1 digital opcode

    OPCODE_LDA,  // internal FX1 digital opcode
    OPCODE_SDP,  // internal FX1 digital opcode
    OPCODE_LLA,  // internal FX1 digital opcode

    OPCODE_ENDL1, // internal FX1 digital opcode
    OPCODE_ENDL2, // internal FX1 digital opcode
    OPCODE_ENDL3, // internal FX1 digital opcode
    OPCODE_ENDL4, // internal FX1 digital opcode

    OPCODE_LCR1,
    OPCODE_LCR2,
    OPCODE_LCR3,
    OPCODE_LCR4,

    // Leave Last!
    OPCODE_LAST
} OpCodeType;

typedef enum
{
    OPCODEARGS_NONE = 0x00,
    OPCODEARGS_COND,
    OPCODEARGS_ADDRESS,
    OPCODEARGS_COND_ADDRESS,
    OPCODEARGS_NUM,
    OPCODEARGS_COND_NUM,
    OPCODEARGS_WAVELABEL,
    OPCODEARGS_SCANLABEL,
    OPCODEARGS_ERROR           // force assert error - see tindx table in OpCode.cpp
} OpCodeArgs;
    
typedef struct 
{
    OpCodeType     opCodeType;
    const char    *opCodeString;
    OpCodeArgs     opCodeArgs[MAX_DDTYPES+1];
    unsigned int  ddType;
} OpCodeList;


class PatternExport OpCode 
{
public:

    // copy;
    OpCode(const OpCode     &opCode);

    // create;
    OpCode(OpCodeType        opCodeType,
	   const CondArg    &condArg,
	   const NumericArg &numericArg);

    // parse;
    // [ \t]*[!]<op flag>;
    OpCode(char            **line,
	   MsgList          *ml,
	   VectorLabelList  *vll,
	   unsigned int     curOffset, 
	   const SourceFile *sf = (const SourceFile *)0,
	   const SourceLine *sl = (const SourceLine *)0);

    // load from binary file;
    OpCode(istream          *in,
	   MsgList          *ml);

    // delete;
    ~OpCode();

    // save as file;
#ifdef TEST_OpCode
    void              WriteBinary   (ostream *out)                 const;
#endif

    bool              SameOpCode         (const OpCode     &opCode)     const;

    bool              SameOpCodeType     (const OpCode     &opCode)     const;
    bool              SameOpCodeType     (OpCodeType        oct)        const;

    bool              SameCondArg        (const OpCode     &opCode)     const;
    bool              SameCondArg        (const CondArg    &condArg)    const;

    bool              SameNumericArg     (const OpCode     &opCode)     const;
    bool              SameNumericArg     (const NumericArg &numericArg) const;

    bool              SameNumericArgType (NumericArgType    nat)        const;

    bool              operator==         (const OpCode     &opCode)     const;
    bool              operator!=         (const OpCode     &opCode)     const;

    bool              operator==         (OpCodeType       opCodeType)  const;
    bool              operator!=         (OpCodeType       opCodeType)  const;

    bool              operator==         (const CondArg    &condArg)    const;
    bool              operator!=         (const CondArg    &condArg)    const;

    bool              operator==         (const NumericArg &numericArg) const;
    bool              operator!=         (const NumericArg &numericArg) const;

    bool              operator==         (const NumericArgType &nat) const;
    bool              operator!=         (const NumericArgType &nat) const;

    // high speed parser;
    static void Parse(unsigned char    *opCodeType,
		      unsigned char    *condArg,
		      unsigned char    *numericArgType,
		      signed int             *value,
		      unsigned char    *counterArgType,
		      signed int             *cvalue,
		      char            **line,
		      MsgList          *ml,
		      VectorLabelList  *vll,
		      unsigned int     curOffset, 
		      const SourceFile *sf = (const SourceFile *)0,
		      const SourceLine *sl = (const SourceLine *)0);

    static void WriteASCII    (const unsigned char    *opCodeType,
			       const unsigned char    *condArg,
			       const unsigned char    *numericArgType,
			       const          signed int    *value,
			       const unsigned char    *counterArgType,
			       const          signed int    *cvalue,
			       ostream                *out,
			       const VectorLabelList  *vll,
			       unsigned int           curOffset,
			       bool                    dddFmt = 0,
			       bool                    singleSpace = 0);



    const OpCode &operator=(const OpCode &opCode);

    static const OpCodeList  *GetOpCodeList(unsigned int ddType = 0);
    static const OpCodeList  *GetOpCodeEntry(const OpCodeType    type, unsigned int ddType = 0);
    static const OpCodeList  *GetOpCodeEntry(const unsigned char type, unsigned int ddType = 0);

    // true if opcode is a single tester cycle instruction 
    // that doew alter execution path (not a jump of any kind)
    static bool IsSimple(OpCodeType opCode);
private:

    void Init(void) { m_opCodeType = OPCODE_NOP; 
    m_condArg    = (CondArg *)0;
    m_numericArg = (NumericArg *)0; 
    m_counterArg = (NumericArg *)0;
    }

    unsigned char  m_opCodeType;
    CondArg       *m_condArg;
    NumericArg    *m_numericArg;
    NumericArg    *m_counterArg;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
