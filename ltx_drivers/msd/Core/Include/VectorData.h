#ifndef __VectorData_h__
#define __VectorData_h__

#include "PatternDll.h"
#include "ChannelData.h"
#include "PatternLabel.h"
#include "Dlink.h"

class PatternExport VectorData : public Dlink
{
 public:

     // copy;
     VectorData(const VectorData  &vectorData);

     // create;
     VectorData(unsigned int       numChannelMaps,
		const ChannelData **channelData);

     // parse;
     VectorData(char              **line,
		MsgList            *ml,
		const PatternLabel *pl,
		const VectorData   *previousVectorData,
		const SourceFile   *sf = (const SourceFile *)0,
		const SourceLine   *sl = (const SourceLine *)0);

     // load from binary file;
     VectorData(istream           *in,
		MsgList           *ml,
		unsigned int      nBlocks     = 0,
		unsigned int     *nBlockSizes = (unsigned int *)0);

     ~VectorData();

     // save to file;
#ifdef TEST_VectorData
     void               WriteBinary      (ostream     *out,
					  bool         compact = 0) const;
#endif
     // member access;
    
     unsigned int      NumChannelMaps   (void)               const;
     const ChannelData *GetAtChannelData (unsigned int index) const;
    
     bool               SameVectorData   (const VectorData &vectorData) const;

     bool               operator==       (const VectorData &vectorData) const;
     bool               operator!=       (const VectorData &vectorData) const;

 protected:

     const VectorData  &operator=        (const VectorData &vectorData);

 private:

     void Init(void) { m_numChannelMaps = 0;
     m_channelData    = (ChannelData **)0;
     }

     unsigned int   m_numChannelMaps;
     ChannelData   **m_channelData;
};

#endif  
