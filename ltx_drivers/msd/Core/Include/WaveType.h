#ifndef __WaveType_h__
#define __WaveType_h__

#include "ChannelMapList.h"
#include "VectorReferenceList.h"

typedef enum
{
     WS_DSPSEND,
     WS_REGSEND,
     WS_CAPTURE,
     WS_LAST       // Leave Last
} WaveSource;

typedef enum
{
     WM_PARALLEL,
     WM_SERIALMSB,
     WM_SERIALLSB,
	 WM_UNDEFINED,
     WM_LAST       // Leave Last
} WaveMode;

class PatternExport WaveType : public Label
{
 public:

     // create default
     WaveType();

     // create specific
     WaveType(const char            *name,
	      WaveSource             ws,
	      WaveMode               wm,
	      unsigned int          length,
	      unsigned int          width,
	      const ChannelMapList  *cml);

     // copy;
     WaveType(const WaveType &wt);

     // load from Binary
     WaveType(istream    *in,
	      MsgList    *ml);

     // parse - used for .wavetype <name> <wavesource> <wavemode> <length> vectors <width> bits = { <channel map list> }
     WaveType(char                  **line, 
	      MsgList                *ml, 
	      const ChannelMapList   *cml,
	      const SourceFile       *sf       = (const SourceFile *)0,
	      const SourceLine       *sl       = (const SourceLine *)0);

     ~WaveType();

     // returns true if .wavetype statement
     static bool IsDirective(const char *s);
	 static const unsigned int UNDEFINED_VALUE;

     WaveSource            GetWaveSource    (void) const { return m_waveSource;     }
     WaveMode              GetWaveMode      (void) const { return m_waveMode;       }
     unsigned int         GetLength        (void) const { return m_length;         }
     unsigned int         GetWidth         (void) const { return m_width;          }
     const ChannelMapList *GetChannelMapList(void) const { return m_channelMapList; }
     
     bool                  SameWaveType     (const WaveType &wt)  const;

     bool                  operator==       (const WaveType &wt)  const;
     bool                  operator!=       (const WaveType &wt)  const;

     const WaveType       &operator=        (const WaveType &wt);

 private:

     void Init(void)
	  {
	       m_waveSource          = WS_DSPSEND;
	       m_waveMode            = WM_UNDEFINED;
	       m_length              = UNDEFINED_VALUE;
	       m_width               = UNDEFINED_VALUE;
	       m_channelMapList      = (ChannelMapList *)0;
	       m_vectorReferenceList = (VectorReferenceList *)0;
	  }

     WaveSource           m_waveSource;
     WaveMode             m_waveMode;
     uint32_t             m_length;
     uint32_t             m_width;
     ChannelMapList      *m_channelMapList;
     VectorReferenceList *m_vectorReferenceList;

     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;

};

#endif

