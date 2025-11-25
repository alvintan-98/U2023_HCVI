#ifndef __ExtMicroCodeList_h__
#define __ExtMicroCodeList_h__

#include "PatternDll.h"
#include "ExtMicroCode.h"

class PatternExport ExtMicroCodeList : public Dlink
{
 public:

     // create;
     ExtMicroCodeList(unsigned int offset = 0);

     // copy;
     ExtMicroCodeList(const ExtMicroCodeList &xml);

     // Load from binary file;
     ExtMicroCodeList(istream                *in,
		      MsgList                *ml);

     ~ExtMicroCodeList();
     // member access;

     unsigned int       NumExtMicroCodes   (void)                const;
     const ExtMicroCode *FirstExtMicroCode  (void)                const;

     const ExtMicroCode *AddExtMicroCode  (const ExtMicroCode &xm,
					   MsgList            *ml = (MsgList *)0);

     unsigned int       Offset    (void)                  const;
     unsigned int       Offset    (unsigned int offset);

     // comparison;

     bool SameExtMicroCodeList(const ExtMicroCodeList &exml) const;

     bool operator==          (const ExtMicroCodeList &exml) const;
     bool operator!=          (const ExtMicroCodeList &exml) const;

 protected:

     const ExtMicroCodeList &operator=(const ExtMicroCodeList &exml);

 private:

     void Init(void) { m_offset           = 0;
     m_extMicroCodeList = (ExtMicroCode *)0; 
     m_lastExtMicroCode = (ExtMicroCode *)0; 
     }

     uint32_t m_offset;
     ExtMicroCode *m_extMicroCodeList;
     ExtMicroCode *m_lastExtMicroCode;
};

#endif
