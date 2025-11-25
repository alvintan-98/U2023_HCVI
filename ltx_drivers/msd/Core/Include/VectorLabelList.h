#ifndef __VectorLabelList_h__
#define __VectorLabelList_h__

#include "PatternDll.h"
#include "VectorLabel.h"

class PatternExport VectorLabelList 
{
 public:

     VectorLabelList() { Init(); }
     VectorLabelList(const VectorLabelList &vll);

     // load from binary file;
     VectorLabelList(istream *in,
		     MsgList *ml);

     ~VectorLabelList();


     const VectorLabel *GetAtVectorLabel(unsigned int index) const;

     unsigned int      NumVectorLabels (void)               const;
     const VectorLabel *FirstVectorLabel(void)               const;
     const VectorLabel *FindVectorLabel (const char *name)   const;

     const VectorLabel *FindVectorLabel (unsigned int offset) const;

     const VectorLabel *AddVectorLabel  (const VectorLabel &label);

     // comparision;
     bool SameVectorLabelList(const VectorLabelList &vll) const;

     bool operator==         (const VectorLabelList &vll) const;
     bool operator!=         (const VectorLabelList &vll) const;

     void            ConvertToLocalName   (const char      *preFix);
     void AdjustVectorOffsets(unsigned int startAfter, unsigned int adjustment);
 private:

     const VectorLabel *AddVectorLabel  (VectorLabel *label);

     const VectorLabelList &operator=   (const VectorLabelList &vll);

 private:

     void Init(void) { m_vectorLabelList = (VectorLabel *)0; }

     VectorLabel *m_vectorLabelList;
};


#endif
