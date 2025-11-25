#ifndef __ScanVector_h__
#define __ScanVector_h__

#include "PatternDll.h"
#include "ChannelData.h"

class PatternExport ScanVector : public ChannelData
{
 public:

     // copy;
     ScanVector(const ScanVector  &ScanVector);

     // parse;
     ScanVector(char              **line,
		MsgList            *ml,
		unsigned int       numPins,
		const SourceFile   *sf = (const SourceFile *)0,
		const SourceLine   *sl = (const SourceLine *)0);

     // load from binary file;
     ScanVector(istream         *in,
		MsgList         *ml,
		unsigned int    numPins = 0);


 private:

     void Init(void) {;}

};

#endif
