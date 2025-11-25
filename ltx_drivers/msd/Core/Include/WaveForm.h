#ifndef __WaveForm_h__
#define __WaveForm_h__

#include "PatternDll.h"
#include "Label.h"
#include "WaveTypeList.h"
#include "DDTypes.h"
#include "Label.h"
#include "PatternDll.h"

class PatternExport WaveForm : public Label
{
 public:

     // create default
     WaveForm();

     // create specific
     WaveForm(const char            *name,
	      const WaveType        &wt);

     // copy;
     WaveForm(const WaveForm &wf);

     // load from Binary
     WaveForm(istream    *in,
	      MsgList    *ml);

     // parse - used for .waveform <name> <wavetype name>
     WaveForm(char                  **line, 
	      MsgList                *ml, 
	      const WaveTypeList     *wtl,
	      const SourceFile       *sf       = (const SourceFile *)0,
	      const SourceLine       *sl       = (const SourceLine *)0);

     ~WaveForm();

     // save to ...
     void WriteASCII (ostream *out, const CommentLine *cl) const;

     // returns true if .wavetype statement
     static bool IsDirective(const char *s);

     const WaveType       *GetWaveType      (void) const { return m_waveType; }
     
     bool                  SameWaveForm     (const WaveForm &wf)  const;

     bool                  operator==       (const WaveForm &wf)  const;
     bool                  operator!=       (const WaveForm &wf)  const;

     const WaveForm       &operator=        (const WaveForm &wf);

 private:

     void Init(void)
	  {
	       m_waveType            = (WaveType *)0;
	       m_vectorReferenceList = (VectorReferenceList *)0;
	  }

     WaveType            *m_waveType;
     VectorReferenceList *m_vectorReferenceList;

     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;
};

#endif
