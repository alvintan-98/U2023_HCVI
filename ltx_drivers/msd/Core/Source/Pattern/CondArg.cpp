#include "CondArg.h"
#include "DDTypes.h"
#include "MatchWord.h"

#include <assert.h>

#include <string>

CondArgList condArgList[] =
{
    {  "  " , STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "TRUE" , STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "AF" , STEPTECH_DD1 },
    {  "C1" , STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "C2" , STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "DM" , STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "TA1", STEPTECH_DD1 },
    {  "TA0", STEPTECH_DD1 },
    {  "SM" , STEPTECH_DD1 },
    {  "PF" , STEPTECH_DD1 },
    {  "SDM", STEPTECH_DD1 | MTEST_DUTIO_DD1 },
    {  "PP",                 MTEST_DUTIO_DD1 }, // PROM-Programming pulse in-progress
    {  "PI",                 MTEST_DUTIO_DD1 }, // PMU-Integrating current measurement in-progress
    {  "AA",                 MTEST_DUTIO_DD1 }, // Analog-Acquisition sampling burst in-progress
    {  "PA",                 MTEST_DUTIO_DD1 }, // PDM-Acquisition count burst in-progress
    {  "NZC1", LTXFX_DD1 },
    {  "NZC2", LTXFX_DD1 },
    {  "NZC3", LTXFX_DD1 },
    {  "NZC4", LTXFX_DD1 },
    {  "GF",   LTXFX_DD1 },
    {  "F1",   LTXFX_DD1 },
    {  "F2",   LTXFX_DD1 },
    {  "F3",   LTXFX_DD1 },
    {  "FAIL", LTXFX_DD1 },
    {  "CONT", LTXFX_DD1 },
    {  "PASS", LTXFX_DD1 },
    {  "SEQF", LTXFX_DD1 },
    {  "FALSE", LTXFX_DD1 },

    { (const char *)0, 0 } // keep last
};

// copy;
CondArg::CondArg(const CondArg &condArg)
{
    Init();

    *this = condArg;
}

// create;
CondArg::CondArg(CondArgType condArg, unsigned int invert)
{
    Init();

    condArg = (CondArgType )((unsigned char)condArg & ~CONDARG_INVERT);

    assert(condArg < CONDARG_LAST &&
	   (unsigned)condArg < (sizeof(condArgList) / sizeof(CondArgList)));

    if (condArg == CONDARG_FALSE) {
        condArg = CONDARG_TRUE;
        invert = !invert;
    }

    if (invert)
    {
	m_condArg = (unsigned char)condArg | CONDARG_INVERT;
    }
    else
    {
	m_condArg = (unsigned char)condArg & ~CONDARG_INVERT;
    }
}

#define Abort ml->AddMsg(msg); *line = s; return;


void 
CondArg::Parse(unsigned char   *condArg,
	       char           **line,
	       MsgList          *ml,
	       const SourceFile *sf,
	       const SourceLine *sl)
{
    assert(line && *line);
    assert(ml);
    assert(condArg);

    char *s = *line;

    unsigned char invert = 0;
    while(*s && isspace(*s)) s++;
    if (*s == '!')
    {
	invert = CONDARG_INVERT;
	s++;
    }

    unsigned int i;
    for(i = 1; condArgList[i].condArgString; i++)
    {
	if (MatchWord::IgnoreCaseAndSpace(&s, condArgList[i].condArgString))
	{
	    if (!DDType::Allowed(condArgList[i].ddType))
	    {
		NewErrorMsg(msg, "cond arg - ");
		AddFileInfo(msg, sf, sl);
		msg += "'";
		msg += condArgList[i].condArgString;
		msg += "' not supported by the target dynamic digital subsystem";
		ml->AddMsg(msg);
	    }
	    else
	    {
            if (i == CONDARG_FALSE) {
                i = CONDARG_TRUE;
                invert = (invert) ? 0 : CONDARG_INVERT;
            }
            *condArg  = (unsigned char)i | invert;
	    }
	    break;
	}
    }
    if (!condArgList[i].condArgString)
    {
	NewErrorMsg(msg, "cond arg - ");
	AddFileInfo(msg, sf, sl);
	msg += "missing or invalid conditional argument";
	Abort;
    }
    *line = s;
}


// load from binary file;
CondArg::CondArg(istream      *in,
		 MsgList      *ml)
{
    Init();

    assert(in);

    try
    {
	uint32_t n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    m_condArg = CONDARG_NONE;

	    NewErrorMsg(msg, "conditional arg - ");
	    AddMsgType(msg);

	    msg += "unable to read conditional argument value - aborting";
	    ml->AddMsg(msg);
	}
	else if ((m_condArg & ~CONDARG_INVERT) >= CONDARG_LAST)
	{
	    //bad file;
	    m_condArg = CONDARG_NONE;

	    NewErrorMsg(msg, "conditional arg - ");
	    AddMsgType(msg);

	    msg += "bad conditional argument value  - aborting";
	    ml->AddMsg(msg);
	}
	else if (!DDType::Allowed(condArgList[n & ~CONDARG_INVERT].ddType))
	{
	    NewErrorMsg(msg, "cond arg - ");
	    AddMsgType(msg);
	    msg += "'";
	    msg += condArgList[n & ~CONDARG_INVERT].condArgString;
	    msg += "' not supported by the target dynamic digital subsystem";
	    ml->AddMsg(msg);
	}
	else
	{
	    m_condArg = (CondArgType)n;
	}
    }
    catch(...)
    {
	throw;
    }
}


#ifdef TEST_CondArg
void          
CondArg::WriteASCII (ostream *out) const
{
    assert(out);

    CondArg::WriteASCII(&m_condArg, out);
}
#endif

void 
CondArg::WriteASCII (const unsigned char   *condArg,
		     ostream               *out)
{
    assert(out);
    assert(condArg);

    unsigned int type = (unsigned int)(*condArg & ~CONDARG_INVERT);

    assert(type < CONDARG_LAST &&
	   type < (sizeof(condArgList) / sizeof(CondArgList)));

    try
    {
		if (*condArg & CONDARG_INVERT)
	    out->write("!", 1);
		out->write(condArgList[type].condArgString, strlen(condArgList[type].condArgString));
    }
    catch(...)
    {
	throw;
    }
}

bool          
CondArg::IsType        (CondArgType condType) const
{
    return ((condType  & ~CONDARG_INVERT) == 
	    (m_condArg & ~CONDARG_INVERT)) ? 1 : 0;
}

bool           
CondArg::SameCondArg(const CondArg &condArg) const
{
    return (m_condArg == condArg.m_condArg) ? 1 : 0;
}

bool           
CondArg::operator==(const CondArg &condArg) const
{
    return (SameCondArg(condArg));
}

bool           
CondArg::operator==(CondArgType    condArgType) const
{
    return (IsType(condArgType)) ? 1 : 0;
}

bool           
CondArg::operator!=(const CondArg &condArg) const
{
    return (*this == condArg) ? 0 : 1;
}

bool           
CondArg::operator!=(CondArgType    condArg) const
{
    return (*this == condArg) ? 0 : 1;
}

unsigned char *
CondArg::GetCondArgData(void)
{
    return &m_condArg;
}

const CondArg &
CondArg::operator=(const CondArg &condArg)
{
    m_condArg = condArg.m_condArg;
    return *this;
}

#ifdef TEST_CondArg

int
main(int argc, char **argv)
{
    CondArg af(CONDARG_AF);

    if (!af.IsType(CONDARG_AF)) return 1;
    if ( af.IsType(CONDARG_DM)) return 1;
    if ( af.IsType(CONDARG_PF)) return 1;
    if ( af.IsType(CONDARG_WG)) return 1;
    if ( af.IsType(CONDARG_SDM)) return 1;
    if ( af.IsType(CONDARG_C1)) return 1;
    if ( af.IsType(CONDARG_C2)) return 1;
    if ( af.IsInverted())       return 1;

    char *line = " !DM,";

    MsgList ml;

    CondArg dm(&line, &ml);

    if (ml.NumMsgs())           return 1;
    if (*line != ',')           return 1;
    if (!dm.IsType(CONDARG_DM)) return 1;
    if ( dm.IsType(CONDARG_AF)) return 1;
    if ( dm.IsType(CONDARG_PF)) return 1;
    if ( dm.IsType(CONDARG_WG)) return 1;
    if ( dm.IsType(CONDARG_SDM)) return 1;
    if ( dm.IsType(CONDARG_C1)) return 1;
    if ( dm.IsType(CONDARG_C2)) return 1;
    if (!dm.IsInverted())       return 1;

    if (  af == dm)  return 1;
    if (!(af != dm)) return 1;

    CondArg dm2(CONDARG_DM);

    if (  dm2 == dm)  return 1;
    if (!(dm2 != dm)) return 1;

    char *fileName = "CondArg.dat";

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    dm.WriteBinary(&bout);
    bout.close();

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    CondArg *ca = new CondArg(&bin, &ml);
    bin.close();

    if (*ca != dm)                return 1;
    if (*ca == af)                return 1;
    if (!ca->IsInverted())        return 1;
    if (ca->Type() != CONDARG_DM) return 1;

    CondArg af2(af);

    if (af2 != af) return 1;

    char *asciiFile = "CondArg.txt";

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    af.WriteASCII(&aout);
    aout.close();
    
    delete ca;

    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
