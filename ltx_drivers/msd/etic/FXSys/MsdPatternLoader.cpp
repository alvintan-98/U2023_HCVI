#include "MsdPatternLoader.h"

#include <EVm_ChanMapImp.h>
#include <EVm_Iterator.h>
#include <vector>
#include <algorithm>
#include <sys/stat.h>

const unsigned int MsdPatternLoader::MAX_AVAILABLE_CPM = 4 * 1024 - 1  ;
string MsdPatternLoader::m_patternDir;

MsdPatternLoader::MsdPatternLoader(const char* patternName, MSD_PATTERN_LOAD_MODE mode) : 
    m_patternName(""), m_patternFile(NULL), m_mode(MSD_LOAD_DEFAULT), 
    m_cpmVectorCount(0), m_dpmVectorCount(0), m_verbose(0)
{
    SetPatternName(patternName);
    SetLoadMode(mode);

}

MsdPatternLoader::MsdPatternLoader(FXPatternLoadData* patternFile)
{
	m_patternFile = patternFile;
    SetPatternName(m_patternFile->GetName());
}

void MsdPatternLoader::SetPatternName(const char* patternName)
{
    if (patternName) {
        m_patternName = patternName;
    }
    else
        m_patternName = "";
}


EV_Pgid CopyPgidToPersistent(const EV_Pgid& from)
{
    if (IS_PGID(((int)from)))
    {
        EV_Pgid to = MSDCreatePgid(); // Pgid allocated NOT from a temporary pool
        MSDUnlockPgid(to); // needed before changing contents of pin group
    
        MsdPinIterator i(from);
        for (i.Start(); !i.Done(); i.Next())
            if (msd_is_valid_pin(i.Pin()))
                to += i.Pin();
    
        MSDLockPgid(to); // contents of the pin group are now fixed and tied to a permanent int pin group ID
        return to;
    }
    else
        return from;
}



MsdPatternLoader::~MsdPatternLoader()
{

}

