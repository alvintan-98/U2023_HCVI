#ifndef __Vector_h__
#define __Vector_h__

#include "PatternDll.h"
#include "VectorLabelList.h"
#include "OpCode.h"
#include "VectorData.h"
#include "ExtMicroCodeList.h"

PatternExport extern const unsigned char VS_NORMAL;
PatternExport extern const unsigned char VS_REF;                // vector is being referenced
PatternExport extern const unsigned char VS_LVMTRANS;           // vector is NOP and is followed;
                                                                // by two more NOP vectors as start 
                                                                // of LVM transition
PatternExport extern const unsigned char VS_SUITABLEFORLVM;     // Vector is suitable for large vector memory
PatternExport extern const unsigned char VS_EXTMICROCODE;       // Vector has ExtMicroCodeList;
PatternExport extern const unsigned char VS_LABEL;              // Vector has label;
PatternExport extern const unsigned char VS_BREAK;              // Vector has breakpoint set;
PatternExport extern const unsigned char VS_BAD_FOR_LVM_TRANS;  // Vector can be in the transition to DPM period
PatternExport extern const unsigned char VS_SUITABLE_LVM_SWITCH;// Vector can be switching point to DPM

class PatternExport Vector : public Dlink
{
 public:

     // copy;
     Vector(const Vector &vector);

     // create;
     Vector(unsigned int           curOffset,
	    const OpCode           *opCode,
	    const VectorData       *vectorData,
	    const ExtMicroCodeList *extMicroCodeList); 

     // parse;
     // [<vector label>] <opcode> <vector data> [<extended microcode>];
     Vector(SourceFile            *sf,
	    MsgList               *ml,
	    const PatternHeader   *ph,
	    unsigned int          curOffset);

     // load from binary file;
     Vector(istream               *in,
	    MsgList               *ml,
	    unsigned int          nBlocks    = 0,
	    unsigned int         *nBlockSize = (unsigned int *)0);

     ~Vector();

#ifdef TEST_Vector
     // save to file;
     void                   WriteBinary (ostream *out,
					 bool   compact = 0)         const;
#endif

     // member access;

     const OpCode          *GetOpCode         (void)                 const;
     const VectorData      *GetVectorData     (void)                 const;

    
     // new members;

     void                   SetSuitableForLVM (void);

     // comparision;
     bool       SameVector         (const Vector          &v)   const;

     bool       SameState          (const Vector          &v)   const;

     bool       SameOpCode         (const Vector          &v)   const;
     bool       SameOpCode         (const OpCode          &oc)  const;

     bool       SameOpCodeType     (OpCodeType             oct) const;
     bool       SameNumericArg     (const NumericArg      &na)  const;

     bool       SameNumericArgType (NumericArgType         nat) const;


     bool       SameVectorData     (const Vector          &v)   const;    
     bool       SameVectorData     (const VectorData      &vd)  const;    

     bool       SameExtMicroCodeList(const Vector           &v)   const;
     bool       SameExtMicroCodeList(const ExtMicroCodeList &xml) const;

     bool       operator==         (const Vector          &v)   const;
     bool       operator!=         (const Vector          &v)   const;

     bool       operator==         (const OpCode          &oc)  const;
     bool       operator!=         (const OpCode          &oc)  const;
 
     bool       operator==         (OpCodeType             oct) const;
     bool       operator!=         (OpCodeType             oct) const;

     bool       operator==         (const NumericArg      &na)  const;
     bool       operator!=         (const NumericArg      &na)  const;

     bool       operator==         (NumericArgType         nat) const;
     bool       operator!=         (NumericArgType         nat) const;

     bool       operator==         (const VectorData      &vd)  const;
     bool       operator!=         (const VectorData      &vd)  const;

     bool       operator==         (const ExtMicroCodeList xml) const;
     bool       operator!=         (const ExtMicroCodeList xml) const;

     const Vector          &operator=         (const Vector &vector);

 protected:


 private:

     void Init(void) { m_state            = VS_NORMAL;
     m_opCode           = (OpCode      *)0;
     m_vectorData       = (VectorData  *)0;
     m_extMicroCodeList = (ExtMicroCodeList *)0;
     }

     OpCode           *m_opCode;
     VectorData       *m_vectorData;
     ExtMicroCodeList *m_extMicroCodeList;
     unsigned char     m_state;
};

#endif
