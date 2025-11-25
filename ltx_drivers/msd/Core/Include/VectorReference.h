#ifndef __VectorReference_h__
#define __VectorReference_h__

#include "PatternDll.h"
#include "Dlink.h"
#include "SourceFile.h"

#include <iostream>
#include <fstream>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


class PatternExport VectorReference : public Dlink
{
 public:

     // copy;
     VectorReference(const VectorReference &vr);

     // create;
     VectorReference(unsigned int offset);

     // load from binary file;
     VectorReference(istream *in,
		     MsgList *ml);

     ~VectorReference();


     // member functions;
     unsigned int    Offset     (void)                           const;

     unsigned int    Offset     (unsigned int         offset);
     unsigned int    IncrOffset (unsigned int         offset);
     VectorReference &IncrOffset (const VectorReference &vr);

     VectorReference &operator=  (unsigned int          offset);
     VectorReference &operator=  (const VectorReference &vr);

     VectorReference &operator+= (const VectorReference &vr);
     VectorReference &operator+= (unsigned int          offset);

     // comparison;
     bool             SameVectorReference(unsigned int offset)      const;
     bool             SameVectorReference(const VectorReference &vr) const;
    
     bool             operator== (unsigned int offset)           const;
     bool             operator!= (unsigned int offset)           const;
    
     bool             operator== (const VectorReference &vr)      const;
     bool             operator!= (const VectorReference &vr)      const;

 protected:


 private:

     void Init(void) { m_offset = 0; }

     uint32_t m_offset;
};

#endif
