#ifndef __ChannelMapList_h__
#define __ChannelMapList_h__

#include "PatternDll.h"
#include "ChannelMap.h"

class PatternExport ChannelMapList 
{
 public:
  
     // create from scratch;
     ChannelMapList() { Init(); }

     // create from the eva file;
     ChannelMapList(FILE *evaFile, bool w);

	
     // copy;
     ChannelMapList(const ChannelMapList &cml);

     // parse;
     // [[ \t]*<channel map name> | <pin list>]*
     ChannelMapList(char                **line,
		    MsgList              *ml,
		    const ChannelMapList *cml, // used to look up <chmap name>
		    const SourceFile     *sf = (const SourceFile *)0,
		    const SourceLine     *sl = (const SourceLine *)0); 

     // load from binary file;
     ChannelMapList(istream              *in,
		    MsgList              *ml);

     ~ChannelMapList();


     //parse pin data from the eva file
     void EvaParsePin      (FILE *evaFile); 
     void EvaParseWidePin  (FILE *evaFile); 
     void EvaParsePinGroup (bool w);
     void EvaReadPinGroup (FILE *evaFile);
     int ResolveEvaPinGroupList();

     const ChannelMap  *GetAtChannelMap(unsigned int index) const;

     unsigned int      NumChannelMaps (void)               const;
     unsigned int      NumPins        (void)               const;

     const ChannelMap  *FirstChannelMap(void)               const;
     const ChannelMap  *FindChannelMap (const char *name)   const;

     const ChannelMap  *AddChannelMap  (const ChannelMap &chmap);

     // comparision;
     bool SameChannelMapList(const ChannelMapList &channelMapList) const;

     bool operator==        (const ChannelMapList &channelMapList) const;
     bool operator!=        (const ChannelMapList &channelMapList) const;

 protected:

     const ChannelMap  *AddChannelMap  (ChannelMap *chmap);

     const ChannelMapList &operator=   (const ChannelMapList &cml);

 private:

     void Init(void);

     ChannelMap     *m_channelMapList;
     unsigned int   m_numPins;
};


#endif
