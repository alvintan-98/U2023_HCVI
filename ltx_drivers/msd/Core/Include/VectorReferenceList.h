#ifndef __VectorReferenceList_h__
#define __VectorReferenceList_h__

#include "PatternDll.h"
#include "VectorReference.h"

class PatternExport VectorReferenceList 
{
 public:

     // create;
     VectorReferenceList();

     // copy;
     VectorReferenceList(const VectorReferenceList &vrl);

     // load from binary file;
     VectorReferenceList(istream *in,
			 MsgList *ml);

     ~VectorReferenceList();

     // member access;


	 
#ifdef UNUSED_TEST_VectorReferenceList_CODE
     const VectorReference *FindVectorReference (unsigned int offset) const;
#endif // UNUSED_TEST_VectorReferenceList_CODE
     const VectorReference *FirstVectorReference(void)                 const;

     const VectorReference *AddVectorReference  (unsigned int offset);
     const VectorReference *AddVectorReference  (const VectorReference &vr);
     // comparison;
     bool SameVectorReferenceList(const VectorReferenceList &vrl) const;

     bool operator==(const VectorReferenceList &vrl) const;
     bool operator!=(const VectorReferenceList &vrl) const;

     const VectorReferenceList &operator=(const VectorReferenceList &vrl);

 protected:

     const VectorReference *AddVectorReference(VectorReference *vr);

 private:

     void Init(void) { m_vectorReferenceList = (VectorReference *)0; }

     VectorReference *m_vectorReferenceList;
};

#endif
