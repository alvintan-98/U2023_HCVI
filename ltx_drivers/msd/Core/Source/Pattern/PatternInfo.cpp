#include "PatternInfo.h"
#include "SourceFile.h"
#include "DDTypes.h"
#include <assert.h>

// create;
PatternInfo::PatternInfo()
{
    Init();
}

// copy;

PatternInfo::PatternInfo(const PatternInfo &pi)
{
    Init();

    *this = pi;
}

// Load from binary file;
PatternInfo::PatternInfo(istream *in, MsgList *ml)
{
    Init();

    assert(in);
    assert(ml);

    try
    {
	uint32_t n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of channels in pattern - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numChannelsInPattern = n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of total vectors - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numTotalVectors = n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of SVM vectors - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numSVMVectors = n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of LVM vectors - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numLVMVectors = n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of scan patterns - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numScanPatterns = n;

	n = 0;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "pattern info - ");
	    AddMsgType(msg);

	    msg += "unable to read number of scan vectors - aborting";
	    ml->AddMsg(msg);
	    return;
	}
	m_numScanVectors = n;

	if (DDType::GetDDType() == LTXFX_DD1)
	{
	    unsigned char c;
	    in->read((char *)&c, 1);
	    m_VLSI = (c) ? true : false;
	}
    }
    catch(...)
    {
	throw;
    }
}


PatternInfo::~PatternInfo()
{
}

    
    
unsigned int 
PatternInfo::NumChannelsInPattern(unsigned int n)
{
    m_numChannelsInPattern = n;
    return m_numChannelsInPattern;
}

unsigned int 
PatternInfo::NumTotalVectors     (unsigned int n)
{
    m_numTotalVectors = n;
    return m_numTotalVectors;
}

unsigned int 
PatternInfo::NumSVMVectors       (unsigned int n)
{
    m_numSVMVectors = n;
    return m_numSVMVectors;
}

unsigned int 
PatternInfo::NumLVMVectors       (unsigned int n)
{
    m_numLVMVectors = n;
    return m_numLVMVectors;
}

unsigned int 
PatternInfo::NumScanPatterns     (unsigned int n)
{
    m_numScanPatterns = n;
    return m_numScanPatterns;
}

unsigned int 
PatternInfo::NumScanVectors      (unsigned int n)
{
    m_numScanVectors = n;
    return m_numScanVectors;
}


void          
PatternInfo::SuitableForVLSI     (bool          tf)
{
    m_VLSI = tf;
}

// comparison;
bool          
PatternInfo::SamePatternInfo     (const PatternInfo &pi) const
{
    return (m_numChannelsInPattern == pi.m_numChannelsInPattern &&
	    m_numTotalVectors      == pi.m_numTotalVectors      &&
	    m_numSVMVectors        == pi.m_numSVMVectors        &&
	    m_numLVMVectors        == pi.m_numLVMVectors        &&
	    m_numScanPatterns      == pi.m_numScanPatterns      &&
	    m_numScanVectors       == pi.m_numScanVectors       &&
	    m_VLSI                 == pi.m_VLSI)
	? 1 : 0;
}

bool          
PatternInfo::operator==          (const PatternInfo &pi) const
{
    return SamePatternInfo(pi);
}

bool          
PatternInfo::operator!=          (const PatternInfo &pi) const
{
    return (*this == pi) ? 0 : 1;
}

const PatternInfo &
PatternInfo::operator=(const PatternInfo &pi)
{
    m_numChannelsInPattern = pi.m_numChannelsInPattern;
    m_numTotalVectors      = pi.m_numTotalVectors;
    m_numSVMVectors        = pi.m_numSVMVectors;
    m_numLVMVectors        = pi.m_numLVMVectors;
    m_numScanPatterns      = pi.m_numScanPatterns;
    m_numScanVectors       = pi.m_numScanVectors;
    m_VLSI                 = pi.m_VLSI;

    return *this;
}

#ifdef TEST_PatternInfo

int
main(int argc, char **argv)
{
    PatternInfo pi1;

    pi1.NumChannelsInPattern(5);
    pi1.NumTotalVectors(15);
    pi1.NumSVMVectors(11);
    pi1.NumLVMVectors(4);
    pi1.NumScanPatterns(3);
    pi1.NumScanVectors(100);

    char *fileName  = "PatternInfo.dat";
    char *asciiFile = "PatternInfo.txt";

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    pi1.WriteBinary(&bout);
    bout.close();

    MsgList ml;

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    PatternInfo *pi2;

    pi2 = new PatternInfo(&bin, &ml);
    bin.close();

    if (ml.NumMsgs())                                              return 1;
    if (pi1 != *pi2)                                               return 1;
    if (pi1.NumChannelsInPattern() != pi2->NumChannelsInPattern()) return 1;
    if (pi1.NumChannelsInPattern() != 5)                           return 1;
    if (pi1.NumTotalVectors() != pi2->NumTotalVectors())           return 1;
    if (pi1.NumTotalVectors() != 15)                               return 1;
    if (pi1.NumSVMVectors() != pi2->NumSVMVectors())               return 1;
    if (pi1.NumSVMVectors() != 11)                                 return 1;
    if (pi1.NumLVMVectors() != pi2->NumLVMVectors())               return 1;
    if (pi1.NumLVMVectors() != 4)                                  return 1;
    if (pi1.NumScanPatterns() != pi2->NumScanPatterns())           return 1;
    if (pi1.NumScanPatterns() != 3)                                return 1;
    if (pi1.NumScanVectors() != pi2->NumScanVectors())             return 1;
    if (pi1.NumScanVectors() != 100)                               return 1;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    pi2->WriteASCII(&aout);
    pi1.WriteASCII(&aout);

    aout.close();

    delete pi2;

    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */

