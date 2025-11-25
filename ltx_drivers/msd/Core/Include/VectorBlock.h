#ifndef __VectorBlock_h__
#define __VectorBlock_h__

#include "Array.h"

#include "PTDIList.h"
#include "PatternInfo.h"
#include "VectorLabelList.h"
#include "TimingSetList.h"
#include "PatternLabel.h"
#include "WaveFormList.h"
#include "PatternExecMode.h"
#include "Vector.h"
#include "ExtMicroCodeBlock.h"
#include "Sect.h"
#include "LowSpeedModeData.h"
#include <vector>
using std::vector;

typedef struct
{
     unsigned int m_tsetIndex;
     unsigned int m_lineNum;
} VectorExtInfo;

typedef struct
{
     unsigned char  m_state;
     unsigned char  m_opCodeType;
     unsigned char  m_condArgType;
     unsigned char  m_numericArgType;
     a32BitLong     m_value;
     unsigned char  m_data[1];
} VectorInfo;

class LowSpeedModeData;

class PatternExport VectorBlock : public Array
{
 public:

     // create;
     VectorBlock (const PatternHeader *ph,
		  VectorBlockType      type       = VBT_NOTSET,
		  unsigned int        baseOffset = 0);

     // copy;
     VectorBlock (const VectorBlock  &vb);

     // load from binary file;
     VectorBlock (istream             *in,
		  MsgList             *ml,
		  const PatternHeader *ph,
		  unsigned int       baseOffset);

     // parse;
     VectorBlock (SourceFile            *sf,
		  MsgList               *ml,
		  const PatternHeader   *ph,
		  unsigned int         *curOffset,
		  const Sect            *sect = (const Sect *)0);

     ~VectorBlock();


#ifdef TEST_VectorBlock
     bool           RefCount            (unsigned int  index)    const;
#endif
     bool           SuitableForLVM      (unsigned int  index)    const;
     bool           SuitableForLVM      (const VectorInfo *vi)    const;
     bool           SuitableForDPM      (unsigned int  index)    const;
     bool           SuitableForDPM      (const VectorInfo *vi)    const;
     bool           SuitableForDPMSwitch (unsigned int  index)    const;
     bool           SuitableForDPMTrans  (const VectorInfo *vi)    const;

     unsigned int   SuitableForCPMO     (unsigned int  index)    const;
     bool           SuitableForDPMO     (unsigned int  index)    const;

     // also sets Suiatble for DPM, DPMO, KA, etc.
     void           SetSuitableForLVM   (unsigned int  index);

     unsigned int  NumVectors          (void)                     const;

     bool           RefCount            (unsigned int  index,
					 bool           rc);
     bool           SetRefCount         (unsigned int  index);

     const VectorBlockType Type         (void)                const;
     Sect                 *GetSect      (void) const { return m_sect; }

     // sets reference bit on all vectors;
     // used prior to splitting the block;
     // into SVM and LVM blocks;

     void          SetReferenceBit      (MsgList               *ml,
					 const VectorLabelList *vll);

 protected:

     // can throw CMemoryException;
     void          AddVector     (VectorBlock            *vb,
				  unsigned int           index,
				  MsgList                *ml);

 public:

     // can throw CMemoryException;
     void           AddVectors          (SourceFile            *sf,
					 MsgList               *ml,
					 const PatternHeader   *ph);

     void           ParseVector         (SourceFile            *sf,
					 MsgList               *ml,
					 const PatternHeader   *ph);

     unsigned int BaseOffset           (void) const;

     unsigned int PhysicalAddress      (void)                       const;

     // special load function;
 public:

     // Split into SVM and LVM memory; start split at first SuitableForLVM vector;
     // Pass previous block type, because pointer to previous vector block in the list
     // will not be available. Also need vector label list to adjust label offsets
     // if new vectors need to be inserted for split.
     VectorBlock * SplitIntoSVMandLVM(MsgList *ml, VectorBlockType prevBlockType);

     // post process block check
     // check basic vector block integrity - min max block size
     // do not care about having transition vectors to the following block
     // does not check for illegal vectors - these were checked when added
     // to the block
     // returns true if valid
     bool ValidateBlock     (MsgList *ml) const;

     // given this block type if there is a previous block type
     // figure out what is appropriate for out block type
     // and set it if possible
     // this may split the block
     bool CalculateType     (MsgList *ml);

     // if you want ot verify that
     // there are enough cycles of nop and rep at end of this block
     // and that type is CPM or SVM - does not verify that the next block is DPM or SVM
     // returns false if not CPM or SVM or there are not enough cycles or the proper number of nops
     // to make a transition
     bool ValidateTransition(MsgList *ml = (MsgList *)0) const;

     // comparision;

     bool          SameVectorBlock     (const VectorBlock     &vb)  const;

     bool          SamePhysicalAddress (const VectorBlock     &vb)  const;

     bool          SameVectorBlockType (const VectorBlock     &vb)  const;
     bool          SameVectorBlockType (const VectorBlockType &vbt) const;

     bool          operator==          (const VectorBlockType &vbt) const;
     bool          operator!=          (const VectorBlockType &vbt) const;

     bool          operator==          (const VectorBlock     &vb)  const;
     bool          operator!=          (const VectorBlock     &vb)  const;

     const VectorBlock &operator=(const VectorBlock &vb);

     void DeleteAll(void);

     VectorInfo        *GetVectorInfo    (unsigned int index) const;
     VectorExtInfo     *GetExtVectorInfo (unsigned int index) const;
     ExtMicroCodeBlock *GetExtMicroCodeBlock(void) const { return m_xmcb; }



     void UpdateCycleCount();
     unsigned int  NumCycles(void) const {return m_numCycles;}
	 LowSpeedModeData* GetLowSpeedModeData() const {return m_lsmData;}
	const PinList* DspSendPins() const {return m_lsmData->GetDspSendPins();}
	const PinList* RegSendPins() const {return m_lsmData->GetRegSendPins();}
 private:

     unsigned int  GetDataSetSize(void)               const;
     unsigned int  GetBaseDataSetSize(void)           const;

     void AdjustVectorOffsets(unsigned int startAfter, unsigned int adjustment);
     void SplitAndAddVector(VectorBlock* vb, unsigned int index, MsgList* ml, unsigned int& offsetAdjustment);
     VectorBlock * IntSplitIntoSVMandLVM_CX(MsgList *ml, VectorBlockType prevBlockType);
     VectorBlock * IntSplitIntoCPMandDPM_FX(MsgList *ml, VectorBlockType prevBlockType);

	 void BuildPinList();
     void UpdateLowSpeedModeData(unsigned int offset);
	 void UpdateLoopCounterMode();

     void Init(void) 
	  { 
	       m_sect          = (Sect *)0;
	       m_numVectors    = 0;
	       m_patternHeader = (PatternHeader *)0;
	       m_xmcb          = (ExtMicroCodeBlock *)0;
	       m_baseOffset    = 0;
	       m_physAddr      = 0;
           m_numCycles     = 0;
		   m_lsmData = (LowSpeedModeData*) 0;
	  }

     Sect                *m_sect;
     uint32_t             m_numVectors;
     const PatternHeader *m_patternHeader;
     ExtMicroCodeBlock   *m_xmcb;
     unsigned int        m_baseOffset;
     unsigned int        m_physAddr;
     uint32_t             m_numCycles;
     static unsigned int g_cyclesSinceLastInit;
     vector<unsigned int> m_pinList;
	 LowSpeedModeData    *m_lsmData;
};

#endif
