#include "OpCode.h"
#include "MatchWord.h"

#include <assert.h>
#include <ctype.h>

#include <string>

OpCodeList opCodeList[] = 
{
    { 
	OPCODE_NOP,   "nop", 
	{ 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    { 
	OPCODE_LCNT,   "lcnt", 
	{ 
	    OPCODEARGS_NUM, 
	    OPCODEARGS_NUM, 
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
	OPCODE_ENDL,   "endl", 
	{ 
	    OPCODEARGS_ADDRESS, 
	    OPCODEARGS_ADDRESS, 
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
	OPCODE_JMP,   "jmp",           
	{
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    { 
	OPCODE_CJMP,  "cjmp",          
	{
	    OPCODEARGS_COND_ADDRESS,
	    OPCODEARGS_COND_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    { 
	OPCODE_JSR,   "jsr", 
	{
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    { 
	OPCODE_CJSR,  "cjsr",  
	{
	    OPCODEARGS_COND_ADDRESS,
	    OPCODEARGS_COND_ADDRESS,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    { 
	OPCODE_RTN,   "rtn",  
	{ 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR 
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
    OPCODE_RTN,   "ret",  
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR 
    },
    LTXFX_DD1
    },
    { 
	OPCODE_CRTN,  "crtn",
	{ 
	    OPCODEARGS_COND, 
	    OPCODEARGS_COND, 
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR 
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
    OPCODE_CRTN,  "cret",
    { 
        OPCODEARGS_COND, 
        OPCODEARGS_COND, 
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR 
    },
    LTXFX_DD1
    },
    { 
	OPCODE_HALT,  "halt", 
	{ 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR 
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },

    { 
    OPCODE_FAIL,  "stop fail", // "stop fail" has to be before "Stop" for proper parsing
    {
        OPCODEARGS_NONE,
        OPCODEARGS_NONE,
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1 
    },

    { 
	OPCODE_HALT,  "stop", 
	{ 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE, 
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR 
	},
	LTXFX_DD1
    },
    { 
	OPCODE_CWAIT, "cwait",         
	{
	    OPCODEARGS_COND,
	    OPCODEARGS_COND,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
	OPCODE_REP,   "rep",           
	{
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },
    { 
	OPCODE_REP,   "rpt",           
	{
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1
    },    
    { 
	OPCODE_KA,    "ka",            
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    },
    
    { 
	OPCODE_RCODE, "rcode",         
	{
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1
    },

    { 
	OPCODE_LWAL,  "lwal",          
	{
	    OPCODEARGS_WAVELABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LWAH,  "lwah",          
	{
	    OPCODEARGS_WAVELABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LWLH,  "lwlh",          
	{
	    OPCODEARGS_WAVELABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LWLL,  "lwll",          
	{
	    OPCODEARGS_WAVELABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },


    { 
	OPCODE_LSAL,  "lsal",          
	{
	    OPCODEARGS_SCANLABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LWAH,  "lsah",          
	{
	    OPCODEARGS_SCANLABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LSLH,  "lslh",          
	{
	    OPCODEARGS_SCANLABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1
    },
    
    { 
	OPCODE_LSLL,  "lsll",          
	{
	    OPCODEARGS_SCANLABEL,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 
    },
    
    
    { 
	OPCODE_JMPI,  "jmpi",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | LTXFX_DD1
    },
    
    { 
	OPCODE_JSRI,  "jsri",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | LTXFX_DD1
    },
    

    { 
	OPCODE_CJSRI, "cjsri",         
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    
    { 
	OPCODE_COND,  "cond",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_COND,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },

    { 
	OPCODE_LCN1,  "lc1",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_LCN2,  "lc2",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_LCN3,  "lc3",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_LCN4,  "lc4",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    
    { 
	OPCODE_DCN1,  "dc1",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_DCN2,  "dc2",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_DCN3,  "dc3",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_DCN4,  "dc4",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },

    {
    OPCODE_FLAG, "_flag" ,// internal FX1 digital opcode
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1
    },

    {
    OPCODE_MODE, "_mode", // internal FX1 digital opcode
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1
    },

    {
    OPCODE_LDA,  "_lda", // internal FX1 digital opcode
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_ADDRESS,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1
    },

    {
    OPCODE_SDP,  "_sdp", // internal FX1 digital opcode
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1
    },

    {
    OPCODE_LLA,  "_lla", // internal FX1 digital opcode
    { 
        OPCODEARGS_NONE, 
        OPCODEARGS_NONE, 
        OPCODEARGS_ADDRESS,
        OPCODEARGS_ERROR
    },
    LTXFX_DD1
    },

    { 
	OPCODE_ENDL1,  "endl1",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_ENDL2,  "endl2",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_ENDL3,  "endl3",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_ENDL4,  "endl4",          
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ADDRESS,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },

    { 
	OPCODE_LCR1,  "lcr1",
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_LCR2,  "lcr2",
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1
    },
    { 
	OPCODE_LCR3,  "lcr3",
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    { 
	OPCODE_LCR4,  "lcr4",
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NUM,
	    OPCODEARGS_ERROR
	},
	LTXFX_DD1 
    },
    
    // leave last;
    { 
	OPCODE_LAST, (const char *)0,
	{
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_NONE,
	    OPCODEARGS_ERROR
	},
	STEPTECH_DD1 | MTEST_DUTIO_DD1 | LTXFX_DD1
    }
};

static unsigned int tindx[] = 
{ 
    3, // 0x0 -- NA - force assert error
    0, // 0x1 (STEPTECH_DD1    = index 0 in opcodelist allowed table
    1, // 0x2 (MTEST_DUTIO_DD1 = index 1 
    3, // 0x3 -- NA
    2  // 0x4 (LTXFX_DD1       = index 2
};

#define PLATFORM tindx[DDType::GetDDType()]

// copy;
OpCode::OpCode(const OpCode &opCode)
{
    Init();

    *this = opCode;
}

// create;
OpCode::OpCode(OpCodeType        opCodeType,
	       const CondArg    &condArg,
	       const NumericArg &numericArg)
{
    Init();

    assert(opCodeType <  OPCODE_LAST);
    assert(DDType::GetDDType() > 0 && DDType::GetDDType() <= MAX_DDTYPE);

    m_opCodeType = (unsigned char)opCodeType;

    const OpCodeList *opcodeEntry = GetOpCodeEntry(opCodeType);
    assert(opcodeEntry != (const OpCodeList *)0);

    switch (opcodeEntry->opCodeArgs[PLATFORM])
    {
    case OPCODEARGS_NONE:
    {
	m_condArg    = new CondArg(CONDARG_NONE);
	m_numericArg = new NumericArg(NUMERICARG_NONE, 0);
	m_counterArg = new NumericArg(NUMERICARG_NONE, 0);
	break;
    }
    case OPCODEARGS_COND:
    {
	m_condArg    = new CondArg(condArg);
	m_numericArg = new NumericArg(NUMERICARG_NONE, 0);
	m_counterArg = new NumericArg(NUMERICARG_NONE, 0);
	break;
    }
    case OPCODEARGS_COND_ADDRESS:
    case OPCODEARGS_COND_NUM:
    {
	m_condArg    = new CondArg(condArg);
	m_numericArg = new NumericArg(numericArg);
	m_counterArg = new NumericArg(NUMERICARG_NONE, 0);
	break;
    }
    case OPCODEARGS_WAVELABEL:
    case OPCODEARGS_SCANLABEL:
    case OPCODEARGS_ADDRESS:
    case OPCODEARGS_NUM:
    {
	m_condArg    = new CondArg(CONDARG_NONE);
	m_numericArg = new NumericArg(numericArg);
	m_counterArg = new NumericArg(NUMERICARG_NONE, 0);
	break;
    }
    default:
    {
	assert(0);
    }
    }
}


// parse;
// [ \t]*[!]<op flag>;
OpCode::OpCode(char            **line,
	       MsgList          *ml,
	       VectorLabelList  *vll,
	       unsigned int     curOffset, 
	       const SourceFile *sf,
	       const SourceLine *sl)
{
    Init();

    assert(line && *line);
    assert(ml);

    m_condArg    = new CondArg   (CONDARG_NONE);
    m_numericArg = new NumericArg(NUMERICARG_NONE, 0);
    m_counterArg = new NumericArg(NUMERICARG_NONE, 0);

    Parse(&m_opCodeType, 
	  m_condArg->GetCondArgData(),
	  m_numericArg->GetNumericArgTypeData(),
	  m_numericArg->GetNumericArgValueData(),
	  m_counterArg->GetNumericArgTypeData(),	  
	  m_counterArg->GetNumericArgValueData(),
	  line,
	  ml,
	  vll,
	  curOffset,
	  sf,
	  sl);
}

void 
OpCode::Parse(unsigned char    *opCodeType,
	      unsigned char    *condArg,
	      unsigned char    *numericArgType,
	      signed int             *value,
	      unsigned char    *counterArgType,
	      signed int             *cvalue,
	      char            **line,
	      MsgList          *ml,
	      VectorLabelList  *vll,
	      unsigned int     curOffset, 
	      const SourceFile *sf,
	      const SourceLine *sl)
{
    assert(line && *line);
    assert(ml);
    assert(opCodeType);
    assert(condArg);
    assert(numericArgType);
    assert(counterArgType);
    assert(value);
    assert(cvalue);

    char *s = *line;

    // get proper list - must have DDType set in order to parse correctly
    const OpCodeList *l_opCodeList = OpCode::GetOpCodeList();

    while(*s && isspace(*s)) s++;

    while(*s && l_opCodeList->opCodeString) {
	if (MatchWord::IgnoreCaseAndSpace(&s, l_opCodeList->opCodeString))
            break;
        
	l_opCodeList++;
    }

    *opCodeType = l_opCodeList->opCodeType;
    ml->ClearAddedCounters();

    if (!DDType::Allowed(l_opCodeList->ddType)) {
    	NewErrorMsg(msg, "opcode");
    	AddFileInfo(msg, sf, sl);
        msg += " \"";
        msg += l_opCodeList->opCodeString;
        msg += " \" - ";
    	msg += "is not supported by the target dynamic digital subsystem.";
        const OpCodeList* correctEntry = GetOpCodeEntry(l_opCodeList->opCodeType, DDType::GetDDType());
        if (correctEntry) {
            msg += " Use \"";
            msg += correctEntry->opCodeString;
            msg += "\" opcode instead.";
        }
        else {
            if (DDType::GetDDType() == LTXFX_DD1) {
                switch (l_opCodeList->opCodeType) {
                case OPCODE_LCNT: msg += " Use \"LC1\" opcode instead.";
                    break;
                case OPCODE_ENDL: msg += " Use \"LCNT1\" opcode instead.";
                    break;
                default:
                    ;
                }
            }
        }
	ml->AddMsg(msg);
    }

    switch (l_opCodeList->opCodeArgs[PLATFORM])
    {
    case OPCODEARGS_COND:
    case OPCODEARGS_COND_ADDRESS:
    case OPCODEARGS_COND_NUM:
    {
	CondArg::Parse(condArg, &s, ml, sf, sl);
	if (ml->AddedMsgs())
	{
        	    NewErrorMsg(msg, "opcode");
        	    AddFileInfo(msg, sf, sl);
                msg += " \"";
                msg += l_opCodeList->opCodeString;
                msg += " \" - ";
	    msg += "expected conditional flag";
	    ml->AddMsg(msg);
	    *condArg = (unsigned char)CONDARG_C1;
	}
	break;
    }
    default:
    {
	*condArg = (unsigned char)CONDARG_NONE;
    }
    }

    switch (l_opCodeList->opCodeArgs[PLATFORM])
    {
    case OPCODEARGS_SCANLABEL:
    {
	NumericArg::Parse(numericArgType, value,
			  &s, ml, vll, curOffset, sf, sl, 
			  VL_SCAN);

	if (ml->AddedMsgs() ||
	    (*numericArgType != NUMERICARG_RELOFFSET &&
	     *numericArgType != NUMERICARG_VECTORLABEL))
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "expected scan label";
	    msg += " - defaulting to 'unknown'";
	    ml->AddMsg(msg);

	    VectorLabel unknown("unknown", VL_SCAN);
	    const VectorLabel *vl = vll->FindVectorLabel(unknown.Name());
	    if (!vl)
	    {
		vl = vll->AddVectorLabel(unknown);
	    }
	    *numericArgType = NUMERICARG_RELOFFSET;
	    *value          = vl->Num(DLINK_NUM_BEFORE);
	}
	break;
    }

    case OPCODEARGS_WAVELABEL:
    {
	NumericArg::Parse(numericArgType, value,
			  &s, ml, vll, curOffset, sf, sl, 
			  VL_WAVE);

	if (ml->AddedMsgs() ||
	    (*numericArgType != NUMERICARG_RELOFFSET &&
	     *numericArgType != NUMERICARG_VECTORLABEL))
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "expected wave label";
	    msg += " - defaulting to 'unknown'";
	    ml->AddMsg(msg);

	    VectorLabel unknown("unknown", VL_SCAN);
	    const VectorLabel *vl = vll->FindVectorLabel(unknown.Name());
	    if (!vl)
	    {
		vl = vll->AddVectorLabel(unknown);
	    }
	    *numericArgType = NUMERICARG_RELOFFSET;
	    *value          = vl->Num(DLINK_NUM_BEFORE);
	}
	break;
    }
    case OPCODEARGS_COND_ADDRESS:
    case OPCODEARGS_ADDRESS:
//    case OPCODEARGS_ADDRESS_COUNTER:
    {
	NumericArg::Parse(numericArgType, value,
			  &s, ml, vll, curOffset, sf, sl, VL_LOCAL);
	if (ml->AddedMsgs() ||
	    (*numericArgType != NUMERICARG_RELOFFSET &&
	     *numericArgType != NUMERICARG_VECTORLABEL))
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "expected relative offset or vector label";
	    msg += " - defaulting to '.'";
	    ml->AddMsg(msg);

	    *numericArgType = NUMERICARG_RELOFFSET;
	    *value          = 0;
	}
	break;
    }
    case OPCODEARGS_NUM:
//    case OPCODEARGS_NUM_COUNTER:
    {
	NumericArg::Parse(numericArgType,
			  value,
			  &s, ml, vll, curOffset, sf, sl);
	if (ml->AddedMsgs() ||
	    *numericArgType != NUMERICARG_ABSNUMBER)
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "expected numeric arg - defaulting to '0'";
	    ml->AddMsg(msg);

	    *numericArgType = NUMERICARG_ABSNUMBER;
	    *value          = 0;
	}

	///////////// : checking for 'rep 0' - illegal ////////////////
	if ((*opCodeType == OPCODE_REP)&&(*value == 0)) 
	{
	    NewErrorMsg(msg, "REP 0 is illegal ");
	    AddFileInfo(msg, sf, sl);
	    ml->AddMsg(msg);
	}

	///////////// : checking for 'rep 1' case and if true change to nop////////////////
	if ((*opCodeType == OPCODE_REP)&&(*value == 1)) 
	{
	    *opCodeType = OPCODE_NOP;
	    *numericArgType =OPCODEARGS_NONE;
	    *value = 0;
	}
	
	break;
    }
    default:
    {
	*numericArgType = NUMERICARG_NONE;
	*value          = 0;
	break;
    }
    }

/*
    switch (l_opCodeList->opCodeArgs[PLATFORM])
    {
    case OPCODEARGS_NUM_COUNTER:
    case OPCODEARGS_ADDRESS_COUNTER:
    {
	NumericArg::Parse(counterArgType,
			  cvalue,
			  &s, ml, vll, curOffset, sf, sl);
	if (ml->AddedMsgs() ||
	    *counterArgType != NUMERICARG_ABSNUMBER)
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "expected counter - defaulting to '1'";
	    ml->AddMsg(msg);

	    *counterArgType  = NUMERICARG_ABSNUMBER;
	    *cvalue          = 1;
	}
	    
	// set opcode to alias for lcnt && endl
	// otherwise we need to increate the size of record for opcode fields
	if (*cvalue < 1 || *cvalue > 4)
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "counter values for '";
	    msg += DDType::CurTarget();
	    msg += "' out of range! - defaulting to '1'";
	    ml->AddMsg(msg);

	    *counterArgType  = NUMERICARG_ABSNUMBER;
	    *cvalue          = 1;
	}
	if (l_opCodeList->opCodeType == OPCODE_LCNT)
	{
	    *opCodeType = (OpCodeType)(((unsigned int)OPCODE_LCN1) + *cvalue - 1);
	}
	else if (l_opCodeList->opCodeType == OPCODE_ENDL)
	{
	    *opCodeType = (OpCodeType)(((unsigned int)OPCODE_ENDL1) + *cvalue - 1);
	}
	else
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "internal configuration error";
	    ml->AddMsg(msg);

	    *counterArgType  = NUMERICARG_ABSNUMBER;
	    *cvalue          = 1;
	}
    }
    default:
    {
	*counterArgType = NUMERICARG_NONE;
	*cvalue          = 0;
	break;
    }
    }
*/
    *line = s;
}


// load from binary file;
OpCode::OpCode(istream          *in,
	       MsgList          *ml)
{
    Init();

    assert(in);
    assert(ml);

    try
    {
	unsigned char c;
	in->read((char *)&c, 1);
	if (in->gcount() != 1)
	{
	    c = OPCODE_NOP;

	    NewErrorMsg(msg, "opcode - ");
	    AddMsgType(msg);

	    msg += "unable to read opcode type - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_opCodeType          = (c & 0x3F);
	NumericArgType naType = (NumericArgType)((c & 0xC0) >> 6);

	m_condArg             = new CondArg   (in, ml);
	m_numericArg          = new NumericArg(in, ml, naType);
    }
    catch(...)
    {
	if (m_condArg)
	{
	    delete m_condArg;
	    m_condArg = (CondArg *)0;
	}
	if (m_numericArg)
	{
	    delete m_numericArg;
	    m_numericArg = (NumericArg *)0;
	}
	m_condArg    = new CondArg   (CONDARG_NONE);
	m_numericArg = new NumericArg(NUMERICARG_NONE, 0);
	m_counterArg = new NumericArg(NUMERICARG_NONE, 0);
	m_opCodeType = (unsigned char)OPCODE_NOP;
	throw;
    }

    const OpCodeList *opCodeEntry = OpCode::GetOpCodeEntry(m_opCodeType);

    if (!opCodeEntry)
    {
	NewErrorMsg(msg, "opcode - ");
	AddMsgType(msg);
	msg += "'";
	msg += m_opCodeType; // TEMP would like to get a better display string here;
	msg += "' ";
	msg += "not supported by the target dynamic digital subsystem - setting opcode to 'nop'";
	ml->AddMsg(msg);
	m_opCodeType = OPCODE_NOP;
    }
    else if (!DDType::Allowed(opCodeEntry->ddType))
    {
	NewErrorMsg(msg, "opcode - ");
	AddMsgType(msg);
	msg += "'";
	msg += opCodeEntry->opCodeString;
	msg += "' ";
	msg += "not supported by the target dynamic digital subsystem - setting opcode to 'nop'";
	ml->AddMsg(msg);
	m_opCodeType = OPCODE_NOP;
    }
}

// delete;
OpCode::~OpCode()
{
    if (m_condArg)
    {
	delete m_condArg;
	m_condArg = (CondArg *)0;
    }
    if (m_numericArg)
    {
	delete m_numericArg;
	m_numericArg = (NumericArg *)0;
    }
    if (m_counterArg)
    {
	delete m_counterArg;
	m_counterArg = (NumericArg *)0;
    }
}

#ifdef TEST_OpCode
// save as file;
void              
OpCode::WriteBinary   (ostream *out)         const
{
    assert(out);


    const OpCodeList *opCodeEntry = OpCode::GetOpCodeEntry(m_opCodeType);
    assert(opCodeEntry);

	unsigned char oc;
	if (m_numericArg)
	{
	    oc = ((unsigned char)m_numericArg->Type() << 6) & 0xC0;
	}
	oc |=  (unsigned char)(m_opCodeType & 0x3F);
	out->write((const char *)&oc, 1);

	if (m_condArg)
	{
	    m_condArg->WriteBinary(out);
	}
	else
	{
	    CondArg ca(CONDARG_NONE);
	    ca.WriteBinary(out);
	}
	if (m_numericArg)
	{
	    m_numericArg->WriteBinary(out);
	}
	else
	{
	    NumericArg na(NUMERICARG_NONE, 0);
	    na.WriteBinary(out);
	}
}
#endif
void 
OpCode::WriteASCII    (const unsigned char    *opCodeType,
		       const unsigned char    *condArg,
		       const unsigned char    *numericArgType,
		       const signed int             *value,
		       const unsigned char    *,
		       const signed int             *,
		       ostream                *out,
		       const VectorLabelList  *vll,
		       unsigned int           curOffset,
		       bool                    dddFmt,
		       bool                    singleSpace)
{
    assert(out);

	const OpCodeList *opCodeEntry = OpCode::GetOpCodeEntry(*opCodeType);
    if (!opCodeEntry) {
        (*out) << "OpType:" << *opCodeType << endl;
    }
    assert(opCodeEntry && opCodeEntry->opCodeString);

	unsigned int oldPos = out->tellp();
	out->write(opCodeEntry->opCodeString, strlen(opCodeEntry->opCodeString));

    if (condArg && (*condArg & ~CONDARG_INVERT) != CONDARG_NONE) {
		out->write(" ", 1);
		CondArg::WriteASCII(condArg, out);
    }
	//    else {
    //    if (!singleSpace) {
	//		out->write(" ", 1);
	//	    CondArg ca(CONDARG_NONE);
	//	    ca.WriteASCII(out);
	//	}
	//}

	if (numericArgType && (*numericArgType != NUMERICARG_NONE) && value)
	{
		out->write(" ", 1);
	    NumericArg::WriteASCII(numericArgType, value, out, vll, curOffset);
	}
	if (!singleSpace)
	{
	    unsigned int curPos = out->tellp();
				       
	    if (!dddFmt) {
			signed int n = curPos - oldPos;
			while(n < 17) {
				out->write(" ", 1);
				n++;
			}
			out->write(" ", 1);
	    }
	    else {
			out->write("\t", 1);
	    }
    }
}


bool              
OpCode::SameOpCode    (const OpCode     &opCode)     const
{
    return (SameOpCodeType(opCode) && 
	    SameCondArg   (opCode) &&
	    SameNumericArg(opCode)) ? 1 : 0;
}

bool              
OpCode::SameOpCodeType      (const OpCode     &opCode)     const
{
    return (m_opCodeType == opCode.m_opCodeType) ? 1 : 0;
}

bool              
OpCode::SameOpCodeType      (const OpCodeType  oct)    const
{
    return (m_opCodeType == (unsigned char)oct) ? 1 : 0;
}


bool              
OpCode::SameCondArg   (const OpCode &opCode) const
{
    return ((!m_condArg && !opCode.m_condArg) ||
	    (opCode.m_condArg && m_condArg && 
	     m_condArg->SameCondArg(*opCode.m_condArg)))
	? 1 : 0;
}

bool              
OpCode::SameCondArg   (const CondArg    &condArg)    const
{
    return (m_condArg && m_condArg->SameCondArg(condArg)) ? 1 : 0;
}

//

bool              
OpCode::SameNumericArg(const OpCode &opCode) const
{
    return ((!opCode.m_numericArg && !m_numericArg) ||
	    (opCode.m_numericArg && m_numericArg && 
	     m_numericArg->SameNumericArg(*opCode.m_numericArg))) 
	? 1 : 0;
}


bool              
OpCode::SameNumericArg(const NumericArg &numericArg) const
{
    return (m_numericArg && m_numericArg->SameNumericArg(numericArg)) ? 1 : 0;
}


bool              
OpCode::SameNumericArgType (NumericArgType    nat)        const
{
    return ((m_numericArg && m_numericArg->SameNumericArgType(nat)) ||
	    (!m_numericArg && nat == NUMERICARG_NONE))
	? 1 : 0;
}


bool              
OpCode::operator==    (const OpCode &opCode) const
{
    return (SameOpCode(opCode)) ? 1 : 0;

}


bool              
OpCode::operator==    (OpCodeType    opCodeType) const
{
    return (SameOpCodeType(opCodeType)) ? 1 : 0;
}

bool              
OpCode::operator==    (const CondArg &condArg) const
{
    return (SameCondArg(condArg)) ? 1 : 0;
}

bool              
OpCode::operator==    (const NumericArg &numericArg) const
{
    return (SameNumericArg(numericArg)) ? 1 : 0;
}

bool              
OpCode::operator!=    (const OpCode &opCode) const
{
    return (*this == opCode) ? 0 : 1;
}

bool              
OpCode::operator!=    (OpCodeType    opCodeType) const
{
    return (*this == opCodeType) ? 0 : 1;
}

bool              
OpCode::operator!=    (const CondArg &condArg) const
{
    return (*this == condArg) ? 0 : 1;
}

bool              
OpCode::operator!=    (const NumericArg &numericArg) const
{
    return (*this == numericArg) ? 0 : 1;
}

bool              
OpCode::operator==         (const NumericArgType &nat) const
{
    return SameNumericArgType(nat);
}

bool              
OpCode::operator!=         (const NumericArgType &nat) const
{
    return (*this == nat) ? 0 : 1;
}

const OpCode &
OpCode::operator=(const OpCode &opCode)
{
	if (this==&opCode) return *this;
    if (m_condArg)
    {
	delete m_condArg;
	m_condArg = (CondArg *)0;
    }
    if (m_numericArg)
    {
	delete m_numericArg;
	m_numericArg = (NumericArg *)0;
    }

    m_opCodeType = opCode.m_opCodeType;

    if (opCode.m_condArg)
    {
	m_condArg = new CondArg(*(opCode.m_condArg));
    }

    if (opCode.m_numericArg)
    {
	m_numericArg = new NumericArg(*(opCode.m_numericArg));
    }

    return *this;
}

const OpCodeList *
OpCode::GetOpCodeList(unsigned int ddType)
{
    // set current active DDType by default
    // otherwise use the DDType asked for

    if (ddType == 0 || ddType >= MAX_DDTYPE)
	ddType = DDType::GetDDType();

    // make sure we have a proper DDType;
    assert(ddType <= MAX_DDTYPE);

    return opCodeList;
}

const OpCodeList *
OpCode::GetOpCodeEntry(const OpCodeType type, unsigned int ddType)
{
    assert(type <  OPCODE_LAST);
    if (!ddType) 
        ddType = DDType::GetDDType();

    const OpCodeList *l_opCodeList = OpCode::GetOpCodeList(ddType);
    assert(l_opCodeList);

    // find it;
    while(((l_opCodeList->opCodeType != type) || 
           (l_opCodeList->opCodeType == type && (l_opCodeList->ddType & ddType) == 0)) &&
          l_opCodeList->opCodeString != (const char *)0) {

        l_opCodeList++;
    }

    // if not found return null
    return (l_opCodeList->opCodeString != (const char *)0) 
	? l_opCodeList : (const OpCodeList *)0;
}

const OpCodeList *
OpCode::GetOpCodeEntry(const unsigned char type, unsigned int ddType)
{
    return OpCode::GetOpCodeEntry((const OpCodeType)type, ddType);
}

bool OpCode::IsSimple(OpCodeType opCode)
{
    return 
    (opCode == OPCODE_NOP) ||
    (opCode == OPCODE_LCNT) ||
    (opCode == OPCODE_RCODE) ||

    (opCode == OPCODE_COND) ||
    (opCode == OPCODE_LCN1) ||
    (opCode == OPCODE_LCN2) ||
    (opCode == OPCODE_LCN3) ||
    (opCode == OPCODE_LCN4) ||
    (opCode == OPCODE_DCN1) ||
    (opCode == OPCODE_DCN2) ||
    (opCode == OPCODE_DCN3) ||
    (opCode == OPCODE_DCN4) ||

    (opCode == OPCODE_FLAG) ||
    (opCode == OPCODE_MODE);

}

#ifdef TEST_OpCode

int
main(int argc, char **argv)
{

    char *line1 = "nop ";
    char *line2 = "lcnt 55 ";
    char *line3 = "endl .+5 ";
    char *line4 = "jmp foo" ;
    char *line5 = "cjmp AF bar ";
    char *line6 = "jsr bar ";
    char *line7 = "cjsr !SDM bar ";
    char *line8 = "rtn ";
    char *line9 = "crtn PF ";
    char *line10 = "halt ";
    char *line11 = "cwait C2 ";
    char *line12 = "rep 88 ";

    char *s;

    VectorLabel foo("foo", VL_DEFINED, 100);
    VectorLabelList vll;

    vll.AddVectorLabel(foo);

    MsgList       ml;
    unsigned int curOffset = 50;

    OpCode           *oc;
    const CondArg    *ca;
    const NumericArg *na;

    char *fileName  = "OpCode.dat";
    char *asciiFile = "OpCode.txt";

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    s = line1;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0)      { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_NOP )     { cout << "failed\n"; return 1; }
    if ( !ca)                    { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)    { cout << "failed\n"; return 1; }
    if ( !na)                    { cout << "failed\n"; return 1; }
    if ( *na != NUMERICARG_NONE) { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line2;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_LCNT )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()    != NUMERICARG_ABSNUMBER) { cout << "failed\n"; return 1; }
    if ( na->Value()   != 55)                   { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line3;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_ENDL )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()    != NUMERICARG_VECTORLABEL) { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line4;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_JMP  )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()  != NUMERICARG_VECTORLABEL)   { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line5;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_CJMP )                   { cout << "failed\n"; return 1; }
    if (!ca)                                    { cout << "failed\n"; return 1; }
    if ( ca->Type() != CONDARG_AF)              { cout << "failed\n"; return 1; }
    if ( ca->IsInverted())                      { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()  != NUMERICARG_VECTORLABEL) { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line6;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_JSR )                    { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()  != NUMERICARG_VECTORLABEL) { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line7;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_CJSR )                   { cout << "failed\n"; return 1; }
    if (!ca)                                    { cout << "failed\n"; return 1; }
    if ( ca->Type() != CONDARG_SDM)             { cout << "failed\n"; return 1; }
    if (!ca->IsInverted())                      { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()  != NUMERICARG_VECTORLABEL) { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line8;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_RTN  )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }
    if ( !na)                                   { cout << "failed\n"; return 1; }
    if ( *na != NUMERICARG_NONE)                { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line9;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_CRTN )                   { cout << "failed\n"; return 1; }
    if (!ca)                                    { cout << "failed\n"; return 1; }
    if ( ca->Type() != CONDARG_PF)              { cout << "failed\n"; return 1; }
    if ( ca->IsInverted())                      { cout << "failed\n"; return 1; }
    if ( !na)                                   { cout << "failed\n"; return 1; }
    if ( *na != NUMERICARG_NONE)                { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }


    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line10;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_HALT )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if ( !na)                                   { cout << "failed\n"; return 1; }
    if ( *na != NUMERICARG_NONE)                { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line11;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();
    if ( *oc != OPCODE_CWAIT )                  { cout << "failed\n"; return 1; }
    if (!ca)                                    { cout << "failed\n"; return 1; }
    if ( ca->Type() != CONDARG_C2)              { cout << "failed\n"; return 1; }
    if ( ca->IsInverted())                      { cout << "failed\n"; return 1; }
    if ( !na)                                   { cout << "failed\n"; return 1; }
    if ( *na != NUMERICARG_NONE)                { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    delete oc;

    s = line12;
    oc = new OpCode(&s, &ml, &vll, curOffset);

    ca = oc->GetCondArg();
    na = oc->GetNumericArg();

    if ( ml.NumMsgs() != 0) { cout << "failed\n"; return 1; }

    if ( *oc != OPCODE_REP  )                   { cout << "failed\n"; return 1; }
    if ( !ca)                                   { cout << "failed\n"; return 1; }
    if ( *ca != CONDARG_NONE)                   { cout << "failed\n"; return 1; }
    if (vll.NumVectorLabels() != 3)             { cout << "failed\n"; return 1; }
    if (!na)                                    { cout << "failed\n"; return 1; }
    if ( na->Type()  != NUMERICARG_ABSNUMBER)   { cout << "failed\n"; return 1; }
    if ( na->Value()   != 88)                   { cout << "failed\n"; return 1; }

    oc->WriteASCII(&aout, &vll, curOffset);
    aout.write("\r\n", 2);

    aout.close();

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	{ cout << "failed\n"; return 1; }
    }

    oc->WriteBinary(&bout);

    bout.close();

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	{ cout << "failed\n"; return 1; }
    }

    OpCode noc(&bin, &ml);
    bin.close();

    if (noc != *oc) { cout << "failed\n"; return 1; }
    if (noc.Type()   != oc->Type())   { cout << "failed\n"; return 1; }

    const CondArg *c1, *c2;

    c1 = noc.GetCondArg();
    c2 = oc->GetCondArg();

    if (!c1 || !c2) { cout << "failed\n"; return 1; }

    const NumericArg *n1, *n2;

    n1 = noc.GetNumericArg();
    n2 = oc->GetNumericArg();

    if (!n1 || !n2)                             { cout << "failed\n"; return 1; }
    if ( n1->Type()  != NUMERICARG_ABSNUMBER)   { cout << "failed\n"; return 1; }
    if ( n1->Value()   != 88)                   { cout << "failed\n"; return 1; }
    if (*n1 != *n2)                             { cout << "failed\n"; return 1; }

    delete oc;

    cout << "passed\n";
    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
