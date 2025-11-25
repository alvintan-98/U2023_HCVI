#ifndef __ExtMicroCodeBlock_h__
#define __ExtMicroCodeBlock_h__

#include "PatternDll.h"
#include "ExtMicroCodeList.h"

class PatternExport ExtMicroCodeBlock
{
 public:

     // create;
     ExtMicroCodeBlock();

     // copy;
     ExtMicroCodeBlock(const ExtMicroCodeBlock &xmcb);

     // load from binary file;
     ExtMicroCodeBlock(istream *in,
		       MsgList *ml);

     ~ExtMicroCodeBlock();

     unsigned int NumExtMicroCodeLists(void) const;

     const ExtMicroCodeList *FindExtMicroCodeList (unsigned int offset) const;

     const ExtMicroCodeList *AddExtMicroCodeList(const ExtMicroCodeList &xml);

     const ExtMicroCodeBlock &operator=(const ExtMicroCodeBlock &xmcb);

     // call this and loose rights to the object pointer;
     // i.e. do not delete it!
     const ExtMicroCodeList *AddExtMicroCodeList(ExtMicroCodeList *xml);

 private:

     void Init(void) { m_num             = 0;
     m_fxmcl           = (ExtMicroCodeList *)0; 
     m_lxmcl           = (ExtMicroCodeList *)0; 
     m_lastFoundOffset = 0;
     m_lastFound       = (ExtMicroCodeList *)0; 
     m_lastGetAtIndex  = 0;
     m_lastGetAt       = (ExtMicroCodeList *)0; 
     }

     unsigned int    m_num;
     ExtMicroCodeList *m_fxmcl;
     ExtMicroCodeList *m_lxmcl;
     unsigned int    m_lastFoundOffset;
     ExtMicroCodeList *m_lastFound;
     unsigned int    m_lastGetAtIndex;
     ExtMicroCodeList *m_lastGetAt;
};

#endif
