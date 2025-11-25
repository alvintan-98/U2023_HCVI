#ifndef __PTDI_h__
#define __PTDI_h__

#include "MsgList.h"
#include "DDTypes.h"

#include <time.h>

#ifndef NEW_BUILD
#include <iostream>
#include <fstream>

#include <string>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


#else

#include <stdlib.h>
#include <stdio.h>


using std::string;
using std::istream ;
using std::ostream ;

#endif /* NEW_BUILD */

using namespace std;

#define FILE_MAGIC   0x0899
// Version 8 supports DSP send pin list in vector blocks and pattern
// Version 9 supports storing DPM cycle count
// Version 0x10 supports pattern execution modes (DVM)
// Version 0x11 supports storing low speed mode data as separate object in VectorBlock
#define FILE_VERSION 0x0011

class PatternExport PTDI : public Dlink
{
public:

    // copy;
    PTDI(const PTDI &ptdi);

    // create;
    PTDI(const char *fileName    = (const char *)0,
	 const char *toolName    = (const char *)0,
	 const char *toolVersion = (const char *)0,
	 const char *comment     = (const char *)0);

    // load from binary file;
    PTDI(istream *in,
	 MsgList *ml);


    // member access;

    unsigned int GetDDType  (void)            const;
    unsigned int FileMagic  (void)            const;
    unsigned int FileVersion(void)            const;
    const char   *Comment    (void)            const;

	void          Host       (const char   *v);
    void          File       (const char   *v);
    void          Tool       (const char   *v);
    void          ToolVersion(const char   *v);
    void          User       (const char   *v);
#ifdef UNUSED_TEST_PTDI_CODE
    void          CreateTime (time_t        v);
#endif // UNUSED_TEST_PTDI_CODE
    void          Comment    (const char   *v);

    // comparision;
    bool SamePTDI       (const PTDI   &ptdi)  const;

    bool SameFileMagic  (const PTDI   &ptdi)  const;
    bool SameFileVersion(const PTDI   &ptdi)  const;
    bool SameHost       (const PTDI   &ptdi)  const;
    bool SameFile       (const PTDI   &ptdi)  const;
    bool SameUser       (const PTDI   &ptdi)  const;
    bool SameTool       (const PTDI   &ptdi)  const;
    bool SameToolVersion(const PTDI   &ptdi)  const;
    bool SameCreateTime (const PTDI   &ptdi)  const;
#ifdef UNUSED_TEST_PTDI_CODE
    bool SameCreateTime (time_t        cTime) const;
#endif // UNUSED_TEST_PTDI_CODE
	
    bool SameComment    (const PTDI   &ptdi)  const;
    bool operator==     (const PTDI   &ptdi)  const;
    bool operator!=     (const PTDI   &ptdi)  const;
     
protected:

    const PTDI &operator=(const PTDI &ptdi);

private:

    void Init(void) 
	{ 
	    m_ddType      = DDType::GetDDType();
	    m_fileMagic   = FILE_MAGIC;
	    m_fileVersion = FILE_VERSION;
	    m_createTime  = time(0);
	    Host((const char *)0);
	    User((const char *)0);
	}

    uint32_t m_ddType;
    uint32_t m_fileMagic;
    uint32_t m_fileVersion;

    string m_hostName;
    string m_fileSourceName;
    string m_evaFileName;
    string m_toolName;
    string m_toolVersion;
    string m_userName;
    time_t m_createTime;
    string m_comment;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
