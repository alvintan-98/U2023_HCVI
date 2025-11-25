#ifndef __PatternLabel_h__
#define __PatternLabel_h__

#include "PatternDll.h"
#include "VectorLabel.h"
#include "ChannelMapList.h"

class PatternExport PatternLabel : public VectorLabel
{
 public:

     // create from scratch;
     PatternLabel(const char           *label,
		  const ChannelMapList &cml);
     // copy;
     PatternLabel(const PatternLabel   &pl);

     // Parse
     PatternLabel(SourceFile           *sf,
		  MsgList              *ml, 
		  ChannelMapList       *cml);

     // load from binary file;
     // if throw Pattern data is invalid and the object must be deleted;
     PatternLabel(istream              *in,
		  MsgList              *ml);

     ~PatternLabel();


     const ChannelMap     *GetAtChannelMap  (unsigned int index) const;

     unsigned int         NumChannelMaps   (void)               const;
     unsigned int         NumPins          (void)               const;

     const ChannelMap     *FirstChannelMap  (void)               const;
     const ChannelMapList *GetChannelMapList(void)               const;

     int FindPin(unsigned int pinValue) const;

     // comparision;
     bool SamePatternLabel  (const PatternLabel   &pl) const;

     bool SameChannelMapList(const PatternLabel   &pl) const;
     bool SameChannelMapList(const ChannelMapList &cml) const;

     bool operator==        (const PatternLabel   &pl) const;
     bool operator!=        (const PatternLabel   &pl) const;

     bool operator==        (const ChannelMapList &cml) const;
     bool operator!=        (const ChannelMapList &cml) const;

     static bool    IsDirective  (const char *line);

     const SourceLine *ParsePatternContinue(SourceFile *sf,
					    MsgList    *ml);

 protected:

     const PatternLabel &operator=(const PatternLabel &pl);

 private:

     void Init(void) { m_cml     = (ChannelMapList *)0; 
     }

     // have to carry on to avoid warnings
     bool          operator==     (const VectorLabel &vl) const;
     bool          operator!=     (const VectorLabel &vl) const;

     bool          operator==     (const Label       &l)  const;
     bool          operator==     (const char        *s)  const;
     bool          operator!=     (const Label       &l)  const;
     bool          operator!=     (const char        *s)  const;

     bool          operator==     (unsigned char type)    const;
     bool          operator!=     (unsigned char type)    const;

     bool          operator==     (unsigned int offset)  const;
     bool          operator!=     (unsigned int offset)  const;

     bool operator==(const VectorReferenceList &vrl) const;
     bool operator!=(const VectorReferenceList &vrl) const;

     ChannelMapList *m_cml;
};

#endif
