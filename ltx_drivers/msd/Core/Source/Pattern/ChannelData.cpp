#include "ChannelData.h"
#include <assert.h>
#include <string>
#include <ctype.h>
#include <stdlib.h>

// same order as ChannelValue enum!!
ChannelValueList g_CXChannelValueList[] =
{
    { "0" , STEPTECH_DD1 | MTEST_DUTIO_DD1 }, // CV_0, drive low
    { "1" , STEPTECH_DD1 | MTEST_DUTIO_DD1 }, // CV_1, drive high
    { "L" , STEPTECH_DD1                   }, // CV_L, expect low
    { "H" , STEPTECH_DD1                   }, // CV_H, expect high
    { "W" , STEPTECH_DD1                   }, // CV_W, drive from send memory
    { "V" , STEPTECH_DD1                   }, // CV_V, expect valid
    { "M" , STEPTECH_DD1                   }, // CV_M, mask 
    { "T" , STEPTECH_DD1                   }, // CV_T, expect mid-band
    { "S" , STEPTECH_DD1                   }, // CV_S,
    { "-" , STEPTECH_DD1                   }, // CV_REP, repeat previous cycle
    { ">" ,                MTEST_DUTIO_DD1 }, // CV_SEND,
    { "<" ,                MTEST_DUTIO_DD1 }, // CV_RECORD,
    { "I" , 0                              }, // CV_I,
    { "R" , 0                              }, // CV_R,
    { "C" , 0                              }, // CV_C,
    { (const char *)0 , 0 }                   // CV_BADCHANNEL = 0xF // leave last;Leave last;
};

// same order as ChannelValue enum!!
ChannelValueList g_FXChannelValueList[] =
{
    { "0" , LTXFX_DD1 }, // CV_0, drive low
    { "1" , LTXFX_DD1 }, // CV_1, drive high
    { "L" , LTXFX_DD1 }, // CV_L, expect low
    { "H" , LTXFX_DD1 }, // CV_H, expect high
    { "W" , LTXFX_DD1 }, // CV_W, drive from send memory
    { "V" , LTXFX_DD1 }, // CV_V, expect valid
    { "X" , LTXFX_DD1 }, // CV_M, mask 
    { "M" , LTXFX_DD1 }, // CV_T, expect mid-band
    { "N" , LTXFX_DD1 }, // CV_S,       DSP send without auto-increment
    { "-" , LTXFX_DD1 }, // CV_REP, repeat previous cycle
    { "S" , LTXFX_DD1 }, // CV_SEND     DSP send with auto-increment
    { "D" , LTXFX_DD1 }, // CV_DSPCOMP_INC,
    { "I",  LTXFX_DD1 }, // CV_I, drive register send inverted
    { "R",  LTXFX_DD1 }, // CV_R, compare register send
    { "C",  LTXFX_DD1 }, // CV_C, compare register send inverted
	{ "Q",  LTXFX_DD1 }, // CV_DSPCOMP_NOINC
    { (const char *)0 , 0 } // Leave last;
};

const ChannelValueList *
ChannelData::GetChannelValueList(void)
{
    if (DDType::GetDDType() == LTXFX_DD1) 
        return &g_FXChannelValueList[0];
    else
        return &g_CXChannelValueList[0];
}

// copy;
ChannelData::ChannelData(const ChannelData  &channelData) : Dlink()
{
    Init();

    *this = channelData;
}

// create;

// data must point to buffer numPins in size (long form);
ChannelData::ChannelData(const ChannelValue *data,
			 unsigned int       numPins)
{
    Init();

    if (numPins && data)
    {
	unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;
	m_data    = new unsigned char [nBytes];
	m_numPins = numPins;
	memset(m_data, 0, nBytes);

	unsigned int i;
	for(i=0; i < m_numPins; i++)
	{
	    assert(data[i] <= CV_LAST);

	    unsigned int byte = (i & 0x1) ? (i-1)/2 : i/2;
	    assert(byte < nBytes);

	    if (i & 0x1)
	    {
		m_data[byte] = (m_data[byte] & 0xF0) | (data[i] & 0xF);
	    }
	    else
	    {
		m_data[byte] = (m_data[byte] & 0x0F) | ((data[i] & 0xF) << 4);
	    }
	}
    }
}

ChannelData::ChannelData(const unsigned char *data,
			 unsigned int        numPins)
{
    Init();

    if (numPins && data)
    {
	unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;
	m_data    = new unsigned char [nBytes];
	m_numPins = numPins;
	memcpy(m_data, data, nBytes);
    }
}

// create state for all pins as the same state (short form);
ChannelData::ChannelData(ChannelValue        data,
			 unsigned int       numPins)
{
    Init();

    assert(data <= CV_LAST);

    if (numPins)
    {
	unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;
	m_data    = new unsigned char [nBytes];
	m_numPins = numPins;
	memset(m_data, 0, nBytes);

	unsigned char nData = (data & 0xF) | ((data & 0xF) << 4);
	memset(m_data, nData, nBytes);
    }
}
    

// create drive (0) or compare (1) based on numeric value;
ChannelData::ChannelData(unsigned int       n,
			 ChannelDriveState   driveCompare,
			 unsigned int       numPins)
{
    Init();

    if (numPins)
    {
	unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;
	m_data    = new unsigned char [nBytes];
	m_numPins = numPins;
	memset(m_data, 0, nBytes);

	ChannelValue cv[2];
	if (driveCompare == CHANNELSTATE_DRIVE)
	{
	    cv[0] = CV_0;
	    cv[1] = CV_1;
	}
	else 
	{
	    cv[0] = CV_L;
	    cv[1] = CV_H;
	}

	signed int i;
	for(i=m_numPins-1; i >= 0; i--)
	{
	    unsigned int byte = (i & 0x1) ? (i-1)/2 : i/2;
	    assert(byte < nBytes);

	    ChannelValue ncv = cv[n & 0x1];

	    if (i & 0x1)
	    {
		m_data[byte] = (m_data[byte] & 0xF0) | ((unsigned char)ncv & 0xF);
	    }
	    else
	    {
		m_data[byte] = (m_data[byte] & 0x0F) | (((unsigned char)ncv & 0xF) << 4);
	    }
	    n = n >> 1;
	}
    }
}

// parse;
ChannelData::ChannelData(char               **line,
			 MsgList             *ml,
			 const ChannelData   *previousChannelData,
			 const SourceFile    *sf,
			 const SourceLine    *sl,
			 unsigned int         scanOnly)
{
    Init();

    assert(previousChannelData);

    ChannelData cd(line, 
		   ml, 
		   previousChannelData->GetChannelData(),
		   previousChannelData->NumPins(),
		   sf,
		   sl,
		   scanOnly);

    *this = cd;
}

// parse;
ChannelData::ChannelData(char               **line,
			 MsgList             *ml,
			 const unsigned char *previousChannelValues,
			 unsigned int        numPins,
			 const SourceFile    *sf,
			 const SourceLine    *sl,
			 unsigned int         scanOnly)
{
    Init();

    assert(line && *line);
    assert(ml);

    unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;

    if (numPins)
    {
	m_data    = new unsigned char [nBytes];
	m_numPins = numPins;

	if (previousChannelValues)
	{
	    memcpy(m_data, previousChannelValues, nBytes);
	}
	else
	{
	    memset(m_data, 0, nBytes);
	}
    }

    ChannelData::Parse(m_data, 0, 0, line, ml, m_numPins, sf, sl, scanOnly);
}

bool ChannelData::IsChannelData(const char* s)
{
    while(*s && isspace(*s)) s++;

	if ((*s == 'D' || *s == 'C' || *s == 'd' || *s == 'c') &&
		(*(s+1) == 'o' || *(s+1) == 'd' || *(s+1) == 'x' ||
		 *(s+1) == 'O' || *(s+1) == 'D' || *(s+1) == 'X')) {
		// numeric form;
		return true;
	}
	else {
	    unsigned int i;
		const ChannelValueList* channelValueList = GetChannelValueList();
		for(i = 0; channelValueList[i].channelString; i++) {
			if (*channelValueList[i].channelString == *s) {
				return true;
			}
		}
		return false;
	}
}

// higher speed special data parser;
// memory allocated elsewhere;
void 
ChannelData::Parse(unsigned char       *data,
		   unsigned int        byteOffset,
		   unsigned int        dataOdd,
		   char                **line,
		   MsgList             *ml,
		   unsigned int        numPins,
		   const SourceFile    *sf,
		   const SourceLine    *sl,
		   unsigned int         scanOnly,
		   bool                 noDefault)
{
    assert(line && *line);
    assert(ml);
    const ChannelValueList* channelValueList = GetChannelValueList();
    unsigned int nBytes = (numPins & 0x1) ? (numPins+1)/2 : numPins/2;

    char *s = *line;

    while(*s && isspace(*s)) s++;

    if (scanOnly)
    {

	if (DDType::Allowed(MTEST_DUTIO_DD1))
	{
	    NewErrorMsg(msg, "opcode - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "scan is not supported by the target dynamic digital subsystem";
	    ml->AddMsg(msg);
	}

	unsigned int p;
	for(p=0; p < numPins; p++)
	{
	    unsigned int byte = (p & 0x1) ? (p-1)/2 : p/2;
	    assert(byte < nBytes);

	    byte += byteOffset;

	    if (dataOdd &&
		p > 0   &&
		p & 0x1)
	    {
		byte++;
	    }

	    unsigned int i;
	    ChannelValue cv = CV_0;

	    for(i = 0; channelValueList[i].channelString; i++)
	    {
		if (*channelValueList[i].channelString == *s)
		{
		    cv = (ChannelValue)i;
		    break;
		}
	    }
	    if (!channelValueList[i].channelString)
	    {
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
		msg += "invalid channel value";
		if (*s)
		{
		    msg += " '";
		    msg += *s;
		    msg += "'";
		}
		if (!noDefault)
		{
		    msg += " defaulting to '";
		    msg += channelValueList[cv].channelString;
		    msg += "'";
		}
		ml->AddMsg(msg);
	    }
	    if (cv == CV_W ||
		cv == CV_S ||
		cv == CV_RECORD)
	    {
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
		msg += "invalid channel value '";
		msg += channelValueList[cv].channelString;
		msg += "' scan values can not be 'W', 'S' or 'R'";
		if (!noDefault)
		{
		    msg += " - defaulting to '0'";
		}
		ml->AddMsg(msg);
		cv = CV_0;
	    }
	    if ((dataOdd && ((p+1) & 0x1)) || 
		(!dataOdd && (p & 0x1)))
	    {
		data[byte] = 
		    (data[byte] & 0xF0) | (cv & 0xF);
	    }
	    else
	    {
		data[byte] = 
		    (data[byte] & 0x0F) | ((cv & 0xF) << 4);
	    }
	    s++;
	    while(*s && isspace(*s)) s++;
	}

	if (p < numPins)
	{
	    NewWarningMsg(msg, "channel value - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "missing ";
	    msg += numPins - p;
	    msg += " channel value";
	    if (numPins - p > 1)
	    {
		msg += "s";
	    }
	    msg += " expected '";
	    msg += numPins;
	    msg += "' values - defaulting remaining channels to '-'";
	    ml->AddMsg(msg);
	    while(p+1 < numPins)
	    {
		unsigned int byte = (p & 0x1) ? (p-1)/2 : p/2;
		assert(byte < nBytes);

		byte += byteOffset;

		if (dataOdd &&
		    p > 0   &&
		    p & 0x1)
		{
		    byte++;
		}

		if ((dataOdd && ((p+1) & 0x1)) || 
		    (!dataOdd && (p & 0x1)))
		{
		    data[byte] = 
			(data[byte] & 0xF0) | (CV_REP & 0xF);
		}
		else
		{
		    data[byte] 
			= (data[byte] & 0x0F) | (unsigned char)((CV_REP & 0xF) << 4);
		}
	    }
	}
	*line = s;
	return;
    }

    if ((*s == 'D' || *s == 'C' || *s == 'd' || *s == 'c') &&
	(*(s+1) == 'o' || *(s+1) == 'd' || *(s+1) == 'x' ||
	 *(s+1) == 'O' || *(s+1) == 'D' || *(s+1) == 'X'))
    {
	// numeric form;

	unsigned int n = 0;

	ChannelValue cv[2];
	if (*s == 'D' || *s == 'd')
	{
	    cv[0] = CV_0;
	    cv[1] = CV_1;
	}
	else 
	{
	    cv[0] = CV_L;
	    cv[1] = CV_H;

	    if (!DDType::Allowed(channelValueList[cv[0]].ddType) ||
		!DDType::Allowed(channelValueList[cv[1]].ddType))
	    {
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
		msg += "numeric compare states not supported by the target dynamic digital subsystem";
		ml->AddMsg(msg);

		// switch to drive 1, 0
		cv[0] = CV_0;
		cv[1] = CV_1;
	    }
	}

	if (!isspace(*(s+2)))
	{
	    switch(*(s+1))
	    {
	    case 'x':
	    case 'X':
	    {
		n = strtoul(s+2, &s, 16);
		break;
	    }
	    case 'o':
	    case 'O':
	    {
		n = strtoul(s+2, &s, 8);
		break;
	    }
	    case 'd':
	    case 'D':
	    {
		n = strtoul(s+2, &s, 10);
		break;
	    }
	    }
	}

	signed int i;
	for(i=numPins-1; i >=0; i--)
	{
	    unsigned int byte = (i & 0x1) ? (i-1)/2 : i/2;
	    assert(byte < nBytes);

	    byte += byteOffset;

	    if (dataOdd &&
		i > 0   &&
		i & 0x1)
	    {
		byte++;
	    }

	    ChannelValue ncv = cv[n & 0x1];

	    if ((dataOdd && ((i+1) & 0x1)) || 
		(!dataOdd && (i & 0x1)))
	    {
		data[byte] = 
		    (data[byte] & 0xF0) | 
		    ((unsigned char)ncv & 0xF);
	    }
	    else
	    {
		data[byte] = 
		    (data[byte] & 0x0F) | 
		    (((unsigned char)ncv & 0xF) << 4);
	    }
	    n = n >> 1;
	}
    }
    else if (*s && (isspace(*(s+1)) || !*(s+1)))
    {
	// short form;
	unsigned int i;
	ChannelValue cv = CV_0;

	for(i = 0; channelValueList[i].channelString; i++)
	{
	    if (*channelValueList[i].channelString == *s)
	    {
		cv = (ChannelValue)i;
		break;
	    }
	}

	if (!channelValueList[i].channelString)
	{
	    NewErrorMsg(msg, "channel value - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "invalid channel value";
	    if (*s)
	    {
		msg += " '";
		msg += *s;
		msg += "'";
	    }
	    if (!noDefault)
	    {
		msg += " defaulting to '";
		msg += channelValueList[cv].channelString;
		msg += "'";
	    }
	    ml->AddMsg(msg);
	}
	else
	{
	    cv = (ChannelValue)i;
	    assert(cv <= CV_LAST);

	    if (!DDType::Allowed(channelValueList[i].ddType))
	    {
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
		if (*s)
		{
		    msg += "'";
		    msg += *s;
		    msg += "' ";
		}
		msg += "not supported by the target dynamic digital subsystem";
		ml->AddMsg(msg);
	    }

	    unsigned int p;
	    for(p=0; p < numPins; p++)
	    {
		unsigned int byte = (p & 0x1) ? (p-1)/2 : p/2;
		assert(byte < nBytes);

		byte += byteOffset;

		if (dataOdd &&
		    p > 0   &&
		    p & 0x1)
		{
		    byte++;
		}

		if ((dataOdd && ((p+1) & 0x1)) || 
		    (!dataOdd && (p & 0x1)))
		{
		    data[byte] 
			= (data[byte] & 0xF0) | (cv & 0xF);
		}
		else
		{
		    data[byte] = 
			(data[byte] & 0x0F) | ((cv & 0xF) << 4);
		}
	    }

	}
	if (*s) s++;
    }
    else
    {
	// long form;
	ChannelValue  cv = CV_0;
	unsigned int p;
	for(p=0; *s && p < numPins; p++)
	{
	    unsigned int byte = (p & 0x1) ? (p-1)/2 : p/2;

	    byte += byteOffset;

	    if (dataOdd &&
		p > 0   &&
		p & 0x1)
	    {
		byte++;
	    }

	    unsigned int i;
	    for(i = 0; channelValueList[i].channelString; i++)
	    {
		if (*channelValueList[i].channelString == *s)
		{
		    cv = (ChannelValue)i;
		    break;
		}
	    }
	    
	    if (!channelValueList[i].channelString)
	    {
		cv = CV_0;
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
		msg += "invalid channel value";
		if (*s)
		{
		    msg += " '";
		    msg += *s;
		    msg += "'";
		}
		if (!noDefault)
		{
		    msg += " defaulting to '";
		    msg += channelValueList[cv].channelString;
		    msg += "'";
		}
		ml->AddMsg(msg); 
	    }
	    else
	    {
		cv = (ChannelValue)i;
		assert(cv <= CV_LAST);
	    }

	    if (!DDType::Allowed(channelValueList[cv].ddType))
	    {
		NewErrorMsg(msg, "channel value - ");
		AddFileInfo(msg, sf, sl);
	    msg += "'";
	    msg += channelValueList[cv].channelString;
	    msg += "' ";
		msg += "not supported by the target dynamic digital subsystem";
		ml->AddMsg(msg);
	    }

	    if ((dataOdd && ((p+1) & 0x1)) || 
		(!dataOdd && (p & 0x1)))
	    {
		data[byte] 
		    = (data[byte] & 0xF0) | (cv & 0xF);
	    }
	    else
	    {
		data[byte] = 
		    (data[byte] & 0x0F) | ((cv & 0xF) << 4);
	    }
	    s++;
	    if (isspace(*s))
	    {
		p++; //pin is processed
		break;
	    }
	}

	if (p < numPins)
	{
	    NewWarningMsg(msg, "channel value - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "missing ";
	    msg += numPins - p;
	    msg += " channel value";
	    if (numPins - p > 1)
	    {
		msg += "s";
	    }
	    msg += " expected '";
	    msg += numPins;
	    msg += "' values - defaulting remaining channels to '-'";
	    ml->AddMsg(msg);
	    for (p++; p < numPins; p++)
	    {
		unsigned int byte = (p & 0x1) ? (p-1)/2 : p/2;


		byte += byteOffset;

		if (dataOdd &&
		    p > 0   &&
		    p & 0x1)
		{
		    byte++;
		}

		if ((dataOdd && ((p+1) & 0x1)) || 
		    (!dataOdd && (p & 0x1)))
		{
		    data[byte] = 
			(data[byte] & 0xF0) | (cv & 0xF);
		}
		else
		{
		    data[byte] = 
			(data[byte] & 0x0F) | ((cv & 0xF) << 4);
		}
	    }
	}
    }

    *line = s;
}

	
// load from binary file;
// can throw CFileException;
ChannelData::ChannelData(istream         *in,
			 MsgList         *ml,
			 unsigned int    numPins)
{
    Init();

    assert(in);
    assert(ml);
    const ChannelValueList* channelValueList = GetChannelValueList();

    try
    {
	uint32_t n;

	if (numPins == 0)
	{
	    // old form;
	    n = 0;
	    if (!BinaryFile::Read32BitLong(in, &n))
	    {
		n = 0;

		NewErrorMsg(msg, "channel data - ");
		AddMsgType(msg);

		msg += "unable to read number of channel data states "
		    "- setting to zero";
		ml->AddMsg(msg);
	    }
	}
	else
	{
	    n = numPins;
	}

	if (n)
	{
	    m_numPins            = n;
	    unsigned int nBytes = (m_numPins & 0x1) 
		? (m_numPins+1)/2 
		: m_numPins/2;

	    m_data               = new unsigned char [nBytes];

	    in->read((char *)m_data, nBytes);
	    if (in->gcount() != int(nBytes))
	    {
		memset(m_data, 0, nBytes);
		
		NewErrorMsg(msg, "channel data - ");
		AddMsgType(msg);

		msg += "unable to read the channel data - setting to drive 0";
		ml->AddMsg(msg);
	    }

	    unsigned int i;
	    for(i = 0; i < m_numPins; i++)
	    {
		unsigned int byte = (i & 0x1) ? (i-1)/2 : i/2;

		ChannelValue cv    = (i & 0x1) ? 
		    (ChannelValue)(m_data[byte] & 0xF) 
		    : (ChannelValue)((m_data[byte]>>4) & 0xF);

		if (cv > CV_LAST)
		{
		    // bad file;
		    m_data[byte] = (i & 0x1) 
			? m_data[byte] & 0xF0 : m_data[byte] & 0x0F;

		    NewErrorMsg(msg, "channel data - ");
		    AddMsgType(msg);

		    msg += "bad channel drive state '";
		    msg += (i & 0x1) ? (unsigned int)(m_data[byte] & 0xF0) 
			: (unsigned int)((m_data[byte] & 0x0F) >> 4);
		    msg += "' setting to drive 0";
		    ml->AddMsg(msg);
		}
		else if (!DDType::Allowed(channelValueList[cv].ddType))
		{
		    NewErrorMsg(msg, "channel value - ");
		    AddMsgType(msg);
		    msg += "'";
		    msg += channelValueList[cv].channelString;
		    msg += "' ";
		    msg += "not supported by the target dynamic digital subsystem";
		    msg += "' setting to drive 0";
		    ml->AddMsg(msg);

		    m_data[byte] = (i & 0x1) 
			? m_data[byte] & 0xF0 : m_data[byte] & 0x0F;
		}
	    }
	}
    }
    catch(...)
    {
	if (m_data)
	{
	    delete[] m_data;
	    m_data    = (unsigned char *)0;
	    m_numPins = 0;
	}
	throw;
    }
}


// delete;
ChannelData::~ChannelData()
{
    if (m_data)
    {
	delete[] m_data;
	m_data    = (unsigned char *)0;
	m_numPins = 0;
    }
}
// member access;
// return 0xFF is index > chmap->NumPins();
ChannelValue        
ChannelData::GetAtChannelValue(unsigned int index) const
{
    if (m_data && index < m_numPins)
    {
	unsigned int byte = (index & 0x1) ? (index-1)/2 : index/2;
	ChannelValue  cv   = (index & 0x1) ? (ChannelValue)(m_data[byte] & 0x0F) 
	    : (ChannelValue)((m_data[byte] & 0xF0) >> 4);
	return cv;
    }
    return CV_BADCHANNEL;
}

unsigned int       
ChannelData::NumPins        (void)                const
{
    return m_numPins;
}

const unsigned char *
ChannelData::GetChannelData (void)                const
{
    return m_data;
}
	
bool                
ChannelData::SameChannelData  (const ChannelData &cd) const
{
    if (m_numPins == cd.m_numPins)
    {
	if (m_numPins)
	{
	    assert(m_data && cd.m_data);
	    unsigned int nBytes = (m_numPins & 0x1) ? (m_numPins+1)/2 : m_numPins/2;

	    if (memcmp(m_data, cd.m_data, nBytes) ==0)
	    {
		return 1;
	    }
	    return 0;
	}

	assert(!m_data && !cd.m_data);

	return 1;
    }
    return 0;
}

bool                
ChannelData::operator==     (const ChannelData &cd) const
{
    return (SameChannelData(cd)) ? 1 : 0;
}

bool                
ChannelData::operator!=     (const ChannelData &cd) const
{
    return (*this == cd) ? 0 : 1;
}

const ChannelData &
ChannelData::operator=(const ChannelData &channelData)
{
	if (this==&channelData) return *this;
    if (m_data)
    {
	delete m_data;
	m_data    = (unsigned char *)0;
	m_numPins = 0;
    }

    if (channelData.m_numPins)
    {
	assert(channelData.m_data);

	m_numPins = channelData.m_numPins;
	unsigned int nBytes = (m_numPins & 0x1) ? (m_numPins+1)/2 : m_numPins/2;
	m_data    = new unsigned char[channelData.m_numPins];

	memcpy(m_data, channelData.m_data, nBytes);
    }

    return *this;
}
    
#ifdef TEST_ChannelData

int
main(int argc, char **argv)
{
    char *line1 = "Cx5";
    char *line2 = "-";
    char *line3 = "T";
    char *line4 = "-1HLWVMT";

    unsigned int numPins = 8;

    char *fileName  = "ChannelData.dat";
    char *asciiFile = "ChannelData.txt";

    MsgList ml;

    char *s;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }


    ChannelData  *c1;
    ChannelData  *c2;

    s = line1;

    c1 = new ChannelData(&s, &ml, (const unsigned char *)0, numPins);

    if (ml.NumMsgs()           != 0)             return 1;
    if (c1->GetAtChannelValue(0) != CV_L)          return 1;
    if (c1->GetAtChannelValue(1) != CV_L)          return 1;
    if (c1->GetAtChannelValue(2) != CV_L)          return 1;
    if (c1->GetAtChannelValue(3) != CV_L)          return 1;
    if (c1->GetAtChannelValue(4) != CV_L)          return 1;
    if (c1->GetAtChannelValue(5) != CV_H)          return 1;
    if (c1->GetAtChannelValue(6) != CV_L)          return 1;
    if (c1->GetAtChannelValue(7) != CV_H)          return 1;
    if (c1->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c1->NumPins()          != numPins)       return 1;

    c1->WriteASCII(&aout);
    aout.write("\r\n", 2);

    s = line2;

    c2 = new ChannelData(&s, &ml, c1);

    if (ml.NumMsgs()           != 0)             return 1;
    if (c2->GetAtChannelValue(0) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(1) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(2) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(3) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(4) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(5) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(6) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(7) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    c2->WriteASCII(&aout);
    aout.write("\r\n", 2);
    delete c2;

    s = line3;

    c2 = new ChannelData(&s, &ml, c1);

    if (ml.NumMsgs()           != 0)             return 1;
    if (c2->GetAtChannelValue(0) != CV_T)        return 1;
    if (c2->GetAtChannelValue(1) != CV_T)        return 1;
    if (c2->GetAtChannelValue(2) != CV_T)        return 1;
    if (c2->GetAtChannelValue(3) != CV_T)        return 1;
    if (c2->GetAtChannelValue(4) != CV_T)        return 1;
    if (c2->GetAtChannelValue(5) != CV_T)        return 1;
    if (c2->GetAtChannelValue(6) != CV_T)        return 1;
    if (c2->GetAtChannelValue(7) != CV_T)        return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    c2->WriteASCII(&aout);
    aout.write("\r\n", 2);
    delete c2;

    s = line4;

    c2 = new ChannelData(&s, &ml, c1);

    if (ml.NumMsgs()           != 0)             return 1;
    if (c2->GetAtChannelValue(0) != CV_REP)      return 1;
    if (c2->GetAtChannelValue(1) != CV_1)        return 1;
    if (c2->GetAtChannelValue(2) != CV_H)        return 1;
    if (c2->GetAtChannelValue(3) != CV_L)        return 1;
    if (c2->GetAtChannelValue(4) != CV_W)        return 1;
    if (c2->GetAtChannelValue(5) != CV_V)        return 1;
    if (c2->GetAtChannelValue(6) != CV_M)        return 1;
    if (c2->GetAtChannelValue(7) != CV_T)        return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    c2->WriteASCII(&aout);
    aout.write("\r\n", 2);
    delete c2;

    aout.close();

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    c1->WriteBinary(&bout);
    bout.close();

#ifdef V3
    ifstream bin(fileName, ios::in | ios::binary);
#else
    ifstream bin(fileName, ios::in | ios::binary | ios::nocreate);
#endif
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    c2 = new ChannelData(&bin, &ml);
    bin.close();

    if (*c1 != *c2)                              return 1;
    if (c2->GetAtChannelValue(0) != CV_L)          return 1;
    if (c2->GetAtChannelValue(1) != CV_L)          return 1;
    if (c2->GetAtChannelValue(2) != CV_L)          return 1;
    if (c2->GetAtChannelValue(3) != CV_L)          return 1;
    if (c2->GetAtChannelValue(4) != CV_L)          return 1;
    if (c2->GetAtChannelValue(5) != CV_H)          return 1;
    if (c2->GetAtChannelValue(6) != CV_L)          return 1;
    if (c2->GetAtChannelValue(7) != CV_H)          return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    delete c2;

    c2 = new ChannelData(*c1);

    if (*c1 != *c2)                              return 1;
    if (c2->GetAtChannelValue(0) != CV_L)          return 1;
    if (c2->GetAtChannelValue(1) != CV_L)          return 1;
    if (c2->GetAtChannelValue(2) != CV_L)          return 1;
    if (c2->GetAtChannelValue(3) != CV_L)          return 1;
    if (c2->GetAtChannelValue(4) != CV_L)          return 1;
    if (c2->GetAtChannelValue(5) != CV_H)          return 1;
    if (c2->GetAtChannelValue(6) != CV_L)          return 1;
    if (c2->GetAtChannelValue(7) != CV_H)          return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    delete c2;

    c2 = new ChannelData(0x5, CHANNELSTATE_DRIVE, numPins);
			 
    if (*c1 == *c2)                              return 1;
    if (c2->GetAtChannelValue(0) != CV_0)          return 1;
    if (c2->GetAtChannelValue(1) != CV_0)          return 1;
    if (c2->GetAtChannelValue(2) != CV_0)          return 1;
    if (c2->GetAtChannelValue(3) != CV_0)          return 1;
    if (c2->GetAtChannelValue(4) != CV_0)          return 1;
    if (c2->GetAtChannelValue(5) != CV_1)          return 1;
    if (c2->GetAtChannelValue(6) != CV_0)          return 1;
    if (c2->GetAtChannelValue(7) != CV_1)          return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    delete c2;

    c2 = new ChannelData(CV_S, numPins);
    if (c2->GetAtChannelValue(0) != CV_S)          return 1;
    if (c2->GetAtChannelValue(1) != CV_S)          return 1;
    if (c2->GetAtChannelValue(2) != CV_S)          return 1;
    if (c2->GetAtChannelValue(3) != CV_S)          return 1;
    if (c2->GetAtChannelValue(4) != CV_S)          return 1;
    if (c2->GetAtChannelValue(5) != CV_S)          return 1;
    if (c2->GetAtChannelValue(6) != CV_S)          return 1;
    if (c2->GetAtChannelValue(7) != CV_S)          return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    delete c2;

    c2 = new ChannelData(c1->GetChannelData(), c1->NumPins());
    if (*c1 != *c2)                              return 1;
    if (c2->GetAtChannelValue(0) != CV_L)          return 1;
    if (c2->GetAtChannelValue(1) != CV_L)          return 1;
    if (c2->GetAtChannelValue(2) != CV_L)          return 1;
    if (c2->GetAtChannelValue(3) != CV_L)          return 1;
    if (c2->GetAtChannelValue(4) != CV_L)          return 1;
    if (c2->GetAtChannelValue(5) != CV_H)          return 1;
    if (c2->GetAtChannelValue(6) != CV_L)          return 1;
    if (c2->GetAtChannelValue(7) != CV_H)          return 1;
    if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
    if (c2->NumPins()          != numPins)       return 1;

    delete c2;
    delete c1;

    return 0;
}

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
