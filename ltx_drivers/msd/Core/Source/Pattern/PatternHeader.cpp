#include "PatternHeader.h"

#include <assert.h>

PatternHeader::PatternHeader()
{
     Init();
}

PatternHeader::~PatternHeader()
{
}

const PTDI            *
PatternHeader::GetPTDI           (void) const
{
     return m_ptdi;
}

const PatternInfo     *
PatternHeader::GetPatternInfo    (void) const
{
     return m_patternInfo;
}

const ChannelMapList  *
PatternHeader::GetChannelMapList (void) const
{
     return m_channelMapList;
}

const VectorLabelList *
PatternHeader::GetVectorLabelList(void) const
{
     return m_vectorLabelList;
}

const TimingSetList   *
PatternHeader::GetTimingSetList  (void) const
{
     return m_timingSetList;
}

const PatternLabel    *
PatternHeader::GetPatternLabel   (void) const
{
     return m_patternLabel;
}

const WaveTypeList    *
PatternHeader::GetWaveTypeList   (void) const
{
     return m_waveTypeList;
}

const WaveFormList    *
PatternHeader::GetWaveFormList   (void) const
{
     return m_waveFormList;
}

const PatternExecMode    *
PatternHeader::GetExecMode   (void) const
{
     return m_execMode;
}

/////

void  
PatternHeader::SetPTDI           (const PTDI            *ptdi)
{
     m_ptdi = ptdi;
}

void  
PatternHeader::SetPatternInfo    (const PatternInfo     *pi)
{
     m_patternInfo = pi;
}

void  
PatternHeader::SetChannelMapList (const ChannelMapList  *cml)
{
     m_channelMapList = cml;
}

void  
PatternHeader::SetVectorLabelList(const VectorLabelList *vll)
{
     m_vectorLabelList = vll;
}

void  
PatternHeader::SetTimingSetList  (const TimingSetList   *tsl)
{
     m_timingSetList = tsl;
}

void  
PatternHeader::SetPatternLabel   (const PatternLabel    *pl)
{
     m_patternLabel = pl;
}

void  
PatternHeader::SetWaveTypeList   (const WaveTypeList    *wtl)
{
     m_waveTypeList = wtl;
}

void  
PatternHeader::SetWaveFormList   (const WaveFormList    *wfl)
{
     m_waveFormList = wfl;
}

void  
PatternHeader::SetExecMode   (const PatternExecMode    *exm)
{
     m_execMode = exm;
}

bool    
PatternHeader::IsDirective  (const char *line)
{
    if (!line || !*line) 
        return 0;

    while(*line &&  isspace(*line)) line++;  

    return ('.' == *line);
}

#ifdef TEST_PatternHeader

int
main(int argc, char **argv)
{
     return 1;
}

#endif
