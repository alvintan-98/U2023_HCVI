#include "PTDI.h"
#include "Label.h"
#include <assert.h>

#ifndef WIN32
#include <unistd.h>
#include <stdio.h>
#else
#include <afx.h>
#endif

#include <string>
#include <errno.h>

// copy;
PTDI::PTDI(const PTDI &ptdi) : Dlink()
{
    Init();
    *this = ptdi;
}

// create;
PTDI::PTDI(const char *fileName,   
	   const char *toolName,   
	   const char *toolVersion,
	   const char *comment)
{
    Init();

    File       (fileName);
    Tool       (toolName);
    ToolVersion(toolVersion);
    Comment    (comment);
}

// load from binary file;
PTDI::PTDI(istream *in,
	   MsgList *ml)
{
    Init();

    assert(in);
    assert(ml);

    try
    {
	if (!BinaryFile::Read32BitLong(in, &m_fileMagic))
	{
	    m_fileMagic = 0;

	    NewErrorMsg(msg, "pattern tracking information - ");
	    AddMsgType(msg);

	    msg += "unable to read file magic number - aborting";
	    ml->AddMsg(msg);
	    return;
	}

	if (m_fileMagic != FILE_MAGIC)
	{

	    NewErrorMsg(msg, "pattern tracking information - ");
	    AddMsgType(msg);

	    msg += "bad magic number - aborting";
	    ml->AddMsg(msg);
	    return;
	}

	if (!BinaryFile::Read32BitLong(in, &m_fileVersion))
	{
	    m_fileVersion = 0;

	    NewErrorMsg(msg, "pattern tracking information - ");
	    AddMsgType(msg);

	    msg += "unable to read file version number";
	    ml->AddMsg(msg);
	}

	if (!(m_fileVersion >= 1 && m_fileVersion <= FILE_VERSION))
	{
	    NewErrorMsg(msg, "pattern tracking information - ");
	    AddMsgType(msg);

	    msg += "bad file version number '";
	    msg += m_fileVersion;
	    msg += "' - aborting";
	    ml->AddMsg(msg);
	    return;
	}

	if (m_fileVersion >= 5)
	{
	    if (!BinaryFile::Read32BitLong(in, &m_ddType))
	    {
		NewErrorMsg(msg, "pattern tracking information - ");
		AddMsgType(msg);

		msg += "unable to read pattern target type";
		msg += "' - aborting";
		ml->AddMsg(msg);
		return;
	    }
	}

	Label *l;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	      
	m_hostName = l->Name();
	delete l;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	m_fileSourceName = l->Name();
	delete l;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	m_toolName = l->Name();
	delete l;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	m_toolVersion = l->Name();
	delete l;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	m_userName = l->Name();
	delete l;

	uint32_t t;
	if (!BinaryFile::Read32BitLong(in, &t))
	{
	    t = 0;
	    NewErrorMsg(msg, "pattern tracking information - ");
	    AddMsgType(msg);

	    msg += "unable to read creation date";
	    ml->AddMsg(msg);
	    return;
	}
	m_createTime = t;

	l = new Label(in, ml);
	if (ml->AddedMsgs())
	{
	    delete l;
	    return;
	}
	m_comment = l->Name();
	delete l;
    }
    catch (...)
    {
	throw;
    }
}


// member access;
unsigned int 
PTDI::GetDDType  (void)            const
{
    return m_ddType;
}

unsigned int 
PTDI::FileMagic  (void)            const
{
    return m_fileMagic;
}

unsigned int 
PTDI::FileVersion(void)            const
{
    return m_fileVersion;
}

void          
PTDI::Host       (const char   *v)
{
    if (!v || !*v)
    {
	char buf[256];
	unsigned int n = sizeof(buf);
	memset(buf, 0, sizeof(buf));
#ifdef WIN32
	GetComputerName(buf, &n);
#else
	gethostname(buf, n);
#endif
	m_hostName = buf;
    }
    else
    {
	m_hostName = v;
    }
}

void          
PTDI::File       (const char   *v)
{
    if (v && *v) m_fileSourceName = v;
}


void          
PTDI::Tool       (const char   *v)
{
    if (v && *v) m_toolName = v;
}

void          
PTDI::ToolVersion(const char   *v)
{
    if (v && *v) m_toolVersion = v;
}

void          
PTDI::User       (const char   *v)
{
    if (!v || !*v)
    {
#if defined(WIN32)
	char buf[256];
	unsigned int n = sizeof(buf);
	memset(buf, 0, sizeof(buf));
	GetUserName(buf, &n);
	m_userName = buf;
#else
	const char *t = (const char *)0;

	t = cuserid(NULL);
	if (t && *t)
	{
	    m_userName = t; 
	}

#endif
    }
    else
    {
	m_userName = v;
    }
}

#ifdef UNUSED_TEST_PTDI_CODE
void          
PTDI::CreateTime (time_t        v)
{
    m_createTime = v;
}
#endif // UNUSED_TEST_PTDI_CODE

void          
PTDI::Comment    (const char   *v)
{
    if (v && *v) m_comment = v;
}

// comparision;

bool
PTDI::SamePTDI       (const PTDI   &ptdi)  const
{
    return (SameFileMagic  (ptdi)  &&
	    SameFileVersion(ptdi)  &&
	    SameHost       (ptdi)  &&
	    SameFile       (ptdi)  &&
	    SameTool       (ptdi)  &&
	    SameToolVersion(ptdi)  &&
	    SameUser       (ptdi)  &&
	    SameCreateTime (ptdi)  &&
	    SameComment    (ptdi)) ? 1 : 0;
}

bool 
PTDI::SameFileMagic  (const PTDI   &ptdi)  const
{
    return (m_fileMagic == ptdi.m_fileMagic) ? 1 : 0;
}

bool 
PTDI::SameFileVersion(const PTDI   &ptdi)  const
{
    return (m_fileVersion == ptdi.m_fileVersion) ? 1 : 0;
}

bool 
PTDI::SameHost       (const PTDI   &ptdi)  const
{
    return (m_hostName == ptdi.m_hostName) ? 1 : 0;
}

bool 
PTDI::SameFile       (const PTDI   &ptdi)  const
{
    return (m_fileSourceName == ptdi.m_fileSourceName) ? 1 : 0;
}

bool 
PTDI::SameUser       (const PTDI   &ptdi)  const
{
    return (m_userName == ptdi.m_userName) ? 1 : 0;
}

bool 
PTDI::SameTool       (const PTDI   &ptdi)  const
{
    return (m_toolName == ptdi.m_toolName) ? 1 : 0;
}

bool 
PTDI::SameToolVersion(const PTDI   &ptdi)  const
{
    return (m_toolVersion == ptdi.m_toolVersion) ? 1 : 0;
}

bool 
PTDI::SameCreateTime (const PTDI   &ptdi)  const
{
    return (m_createTime == ptdi.m_createTime) ? 1 : 0;
}

#ifdef UNUSED_TEST_PTDI_CODE
bool 
PTDI::SameCreateTime (time_t    t) const
{
    return (m_createTime == t) ? 1 : 0;
}
#endif // UNUSED_TEST_PTDI_CODE
bool 
PTDI::SameComment    (const PTDI   &ptdi)  const
{
    return (m_comment == ptdi.m_comment) ? 1 : 0;
}

bool 
PTDI::operator==     (const PTDI   &ptdi)  const
{
    return (SamePTDI(ptdi)) ? 1 : 0;
}

bool 
PTDI::operator!=     (const PTDI   &ptdi)  const
{
    return (*this == ptdi) ? 0 : 1;
}
 
const PTDI &
PTDI::operator=(const PTDI &ptdi)
{
    m_fileMagic        = ptdi.m_fileMagic;     
    m_fileVersion      = ptdi.m_fileVersion;   
                                          
    m_hostName         = ptdi.m_hostName;      
    m_fileSourceName   = ptdi.m_fileSourceName;
    m_toolName         = ptdi.m_toolName;      
    m_toolVersion      = ptdi.m_toolVersion;   
    m_userName         = ptdi.m_userName;      
    m_createTime       = ptdi.m_createTime;    
    m_comment          = ptdi.m_comment;

    return *this;
}

#ifdef TEST_PTDI

int
main(int argc, char **argv)
{
    PTDI  ptdi1(argv[0],
		"TEST_PTDI object test harness",
		"1.32");

    PTDI *ptdi2 = new PTDI;
    ptdi2->CreateTime(ptdi1.CreateTime());

    if ( ptdi1 == *ptdi2)         return 1;
    if (!ptdi1.SameHost(*ptdi2))  return 1;
    if (!ptdi1.SameUser(*ptdi2))  return 1;
    if (!ptdi1.SameFile(argv[0])) return 1;

    delete ptdi2;

    char *fileName  = "PTDI.dat";
    char *asciiFile = "PTDI.txt";

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    ptdi1.WriteBinary(&bout);
    bout.close();

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    MsgList ml;
    ptdi2 = new PTDI(&bin, &ml);
    bin.close();

    if ( ptdi1 != *ptdi2)               return 1;
    if (!ptdi1.SameHost       (*ptdi2)) return 1;
    if (!ptdi1.SameFile       (*ptdi2)) return 1;
    if (!ptdi1.SameTool       (*ptdi2)) return 1;
    if (!ptdi1.SameToolVersion(*ptdi2)) return 1;
    if (!ptdi1.SameUser       (*ptdi2)) return 1;
    if (!ptdi1.SameCreateTime (*ptdi2)) return 1;

    delete ptdi2;

    ptdi2 = new PTDI(ptdi1);

    if ( ptdi1 != *ptdi2)               return 1;
    if (!ptdi1.SameHost       (*ptdi2)) return 1;
    if (!ptdi1.SameFile       (*ptdi2)) return 1;
    if (!ptdi1.SameTool       (*ptdi2)) return 1;
    if (!ptdi1.SameToolVersion(*ptdi2)) return 1;
    if (!ptdi1.SameUser       (*ptdi2)) return 1;
    if (!ptdi1.SameCreateTime (*ptdi2)) return 1;

    delete ptdi2;

#ifdef WIN32
    Sleep(1000);
#else
    sleep(1);
#endif

    ptdi2 = new PTDI(argv[0],
		     "TEST_PTDI object test harness",
		     "1.32");

    if ( ptdi1 == *ptdi2)               return 1;
    if (!ptdi1.SameHost       (*ptdi2)) return 1;
    if (!ptdi1.SameFile       (*ptdi2)) return 1;
    if (!ptdi1.SameTool       (*ptdi2)) return 1;
    if (!ptdi1.SameToolVersion(*ptdi2)) return 1;
    if (!ptdi1.SameUser       (*ptdi2)) return 1;
    if ( ptdi1.SameCreateTime (*ptdi2)) return 1;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    ptdi1.WriteASCII(&aout);
    ptdi2->WriteASCII(&aout);

    aout.close();

    delete ptdi2;

    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
