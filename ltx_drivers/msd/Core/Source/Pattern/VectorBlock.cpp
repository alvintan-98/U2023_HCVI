#include "VectorBlock.h"
#include "ScanLabel.h"

#include <assert.h>


#include <sstream>
#define ISSTREAM istringstream
#define OSSTREAM ostringstream
#define GSTR(a)  a.str().c_str();

#define MAX_VECTORBLOCKSIZE 8196

const unsigned int FX1_LDA_PIPELINE_COUNT = 64;
const unsigned int FX1_MIN_DPM_VECTOR_COUNT = 4;
const unsigned int FX1_MIN_LDA_TO_LLA_PIPELINE = 8;
unsigned int VectorBlock::g_cyclesSinceLastInit = ~0;

VectorBlock::VectorBlock (const PatternHeader *ph, VectorBlockType type, unsigned int baseOffset)
{
    Init();

    assert(ph);
    m_patternHeader = ph;
    m_baseOffset    = baseOffset;

    unsigned int nBytes = GetDataSetSize();

    m_sect = new Sect(type);
	m_lsmData = new LowSpeedModeData;

    try {
        Configure(nBytes, (const void *)0, MAX_VECTORBLOCKSIZE, (const void *)0);
    }
    catch(...) {
        throw;
    }
}

VectorBlock::VectorBlock (const VectorBlock &vb) : Array()
{
    Init();

    *this = vb;
}

// load from binary file;
VectorBlock::VectorBlock (istream *in, MsgList *ml, const PatternHeader *ph,
						  unsigned int baseOffset) : m_lsmData()
{
    Init();

    assert(in);
    assert(ml);
    assert(ph);

    m_patternHeader = ph;
    m_baseOffset    = baseOffset;

    try {
	uint32_t n = 0;

	const PTDI *ptdi = ph->GetPTDI();
	assert(ptdi);

	if (ptdi->FileVersion() < 7)
	{
	    if (!BinaryFile::Read32BitLong(in, &n))
	    {
		NewErrorMsg(msg, "Vector Block - ");
		AddMsgType(msg);
		msg += "unable to read block type - aborting";
		ml->AddMsg(msg);
		return;
	    }
	    m_sect = new Sect((VectorBlockType)n);
	}
	else
	{
	    m_sect = new Sect(in, ml, ph);
        if (ml->AddedMsgs())
        {
            delete m_sect;
            m_sect = (Sect *)0;
            return;
        }
	}

	if (ptdi->FileVersion() > 0x10) {
		m_lsmData = new LowSpeedModeData(in, ml);
		if (ml->AddedMsgs())
			return;
	}
	else {
		if (ptdi->FileVersion() > 7) {
			m_lsmData = new LowSpeedModeData;
			
			PinList dspSendPins(in, ml);
			if (ml->AddedMsgs())
				return;
			m_lsmData->SetDspSendPins(&dspSendPins);
		
			PinList regSendPins(in, ml);
			if (ml->AddedMsgs())
				return;			
			m_lsmData->SetRegSendPins(&regSendPins);
		}
		else {
			m_lsmData = new LowSpeedModeData;;
		}
	}
	
	m_xmcb = new ExtMicroCodeBlock(in, ml);
	if (ml->AddedMsgs())
	{
	    delete m_xmcb;
	    m_xmcb = (ExtMicroCodeBlock *)0;
	    return;
	}
	if (m_xmcb->NumExtMicroCodeLists() == 0)
	{
	    delete m_xmcb;
	    m_xmcb = (ExtMicroCodeBlock *)0;
	}

	if (!BinaryFile::Read32BitLong(in, &m_numVectors))
	{
	    m_numVectors = 0;
	    NewErrorMsg(msg, "Vector Block - ");
	    AddMsgType(msg);
	    msg += "unable to read number of vectors - aborting";
	    ml->AddMsg(msg);
	    return;
	}

    if (ptdi->FileVersion() < 9) {
        m_numCycles = 0;
    }
    else {
        if (!BinaryFile::Read32BitLong(in, &m_numCycles))
        {
            m_numCycles = 0;
            NewErrorMsg(msg, "Vector Block - ");
            AddMsgType(msg);
            msg += "unable to read number of cycles - aborting";
            ml->AddMsg(msg);
            return;
        }

    }

	unsigned int nBytes = GetDataSetSize();

	Configure(nBytes,
		  (const void *)0,
		  m_numVectors,
		  (const void *)0);

//	unsigned int rBytes;

	void *data = GetElement(0);

	if (m_numVectors && data)
	{
	    in->read((char *)data, m_numVectors * nBytes);
	    if (in->gcount() != int(m_numVectors * nBytes))
	    {
		NewErrorMsg(msg, "Vector Block - ");
		AddMsgType(msg);
		msg += "unable to read vector data - aborting";
		ml->AddMsg(msg);

		DeleteAll();
		return;
	    }
#if !defined(i386) && !defined(WIN32) && !defined(__linux__)
	    for(unsigned int i = 0; i < m_numVectors; i++)
	    {
		VectorExtInfo *vext;
		VectorInfo     *vi;

		unsigned char *element = (unsigned char *)GetElement(i);

		assert(element);
		 
		if (DDType::GetBinaryFileVersion() > 5)
		{
		    vext = (VectorExtInfo *)element;
		      
		    BinaryFile::Swab32BitLong((unsigned int *)&(vext->m_tsetIndex));
		    vi = (VectorInfo *)(element + sizeof(VectorExtInfo));
		}
		else
		{
		    vi = (VectorInfo *)element;		      
		}

		assert(vi);
		BinaryFile::Swab32BitLong((unsigned int *)&(vi->m_value));
	    }
#endif
	}

    if (0 == m_numCycles) {
        UpdateCycleCount();
    }

	if (ptdi->FileVersion() < 8) {
		UpdateLoopCounterMode();
	}
	
    }
    catch(...)
    {
    	DeleteAll();
    	throw;
    }
}

// parse;
VectorBlock::VectorBlock (SourceFile *sf, MsgList *ml, const PatternHeader *ph,
						  unsigned int *curOffset, const Sect *sect) : m_lsmData()
{
    Init();

    assert(ph);

    m_patternHeader      = ph;
    m_baseOffset         = *curOffset;
    unsigned int nBytes = GetDataSetSize();

    if (!sect)
        m_sect = new Sect;
    else
        m_sect = new Sect(*sect);
    m_lsmData = new LowSpeedModeData;

    try {
    	unsigned int maxVectors = 
    	    sf->LastSourceLineNum() - sf->CurSourceLineNum();
    
    	if (maxVectors > MAX_VECTORBLOCKSIZE) {
    	    maxVectors = MAX_VECTORBLOCKSIZE;
    	}
    
    	Configure(nBytes, (const void *)0, maxVectors, (const void *)0);
    	AddVectors(sf, ml, ph);
    	*curOffset = *curOffset + m_numVectors;
    }
    catch(...) {
        throw;
    }
}


VectorBlock::~VectorBlock()
{
    if (m_xmcb) {
        delete m_xmcb;
        m_xmcb = (ExtMicroCodeBlock *)0;
    }

    if (m_sect) {
        delete m_sect;
        m_sect = (Sect *)0;
    }

	if (m_lsmData) {
		delete m_lsmData;
		m_lsmData = (LowSpeedModeData*) 0;
	}
}


#ifdef TEST_VectorBlock
bool           
VectorBlock::RefCount            (unsigned int  index)    const
{
    VectorInfo     *vi = GetVectorInfo(index);
    assert(vi);

    return (vi && vi->m_state & VS_REF) ? 1 : 0;
}
#endif


bool           
VectorBlock::SuitableForLVM      (unsigned int  index)    const
{
    VectorInfo *vi = GetVectorInfo(index);
    return SuitableForLVM(vi);
}

bool           
VectorBlock::SuitableForLVM      (const VectorInfo *vi)    const
{
    return (vi && 
	    ((vi->m_state & VS_REF)   == 0) && 
	    ((vi->m_state & VS_LABEL) == 0) &&
	    (vi->m_state & VS_SUITABLEFORLVM)) ? 1 : 0;
}

bool           
VectorBlock::SuitableForDPM      (unsigned int  index)    const
{
    VectorInfo *vi = GetVectorInfo(index);
    return SuitableForDPM(vi);
}

bool           
VectorBlock::SuitableForDPM      (const VectorInfo *vi)    const
{
    return (vi && 
	    ((vi->m_state & VS_REF)   == 0) && 
	    ((vi->m_state & VS_LABEL) == 0) &&
	    (vi->m_state & VS_SUITABLEFORLVM)) ? 1 : 0;
}

bool VectorBlock::SuitableForDPMSwitch (unsigned int index) const
{
    // Vector on which switch to DPM takes place may have a label or reference to it
    VectorInfo *vi = GetVectorInfo(index);
    return (vi && (vi->m_state & VS_SUITABLE_LVM_SWITCH)) ? 1 : 0;
}

bool VectorBlock::SuitableForDPMTrans (const VectorInfo *vi) const
{
    // Vectors during transition to DPM can not have INIT extended microcode
    return (vi && ((vi->m_state & VS_BAD_FOR_LVM_TRANS) == 0) && 
                  ((vi->m_state & VS_REF) == 0) && 
                  ((vi->m_state & VS_LABEL) == 0)) ? 1 : 0;
}

unsigned int
VectorBlock::SuitableForCPMO     (unsigned int  index)    const
{
    VectorInfo *vi = GetVectorInfo(index);

    if (vi)
    {
	// do we jump outside of this block?
	if (vi->m_numericArgType == NUMERICARG_RELOFFSET)
	{
	    unsigned int rp = index - vi->m_value;
	    
	    if (rp < BaseOffset() || rp >= BaseOffset() + m_numVectors)
	    {
		return 1;
	    }
	}
	else if (vi->m_numericArgType == NUMERICARG_VECTORLABEL)
	{
	    // are we referenced from outside this block?
	    assert(m_patternHeader);
	    const VectorLabelList *vll = m_patternHeader->GetVectorLabelList();
	    assert(vll);

	    const VectorLabel *vl = vll->GetAtVectorLabel(vi->m_value);
	    assert(vl);

	    if (!vl->IsDefined() ||
		vl->Offset() < BaseOffset() || vl->Offset() >= BaseOffset() + m_numVectors)
	    {
		return 2;
	    }
	}

	if ((vi->m_state & VS_LABEL) ||
	    (vi->m_state & VS_REF))
	{
	    // are we referenced from outside this block?
	    assert(m_patternHeader);
	    const VectorLabelList *vll = m_patternHeader->GetVectorLabelList();
	    assert(vll);

	    // find first vector label at this offset
	    const VectorLabel *vl = vll->FindVectorLabel(BaseOffset() + index);

	    while(vl)
	    {
		if (vl->IsDefined() && vl->Offset() == BaseOffset() + index)
		{
		    const VectorReference *vr = vl->FirstVectorReference();
		    while(vr)
		    {
			if (vr->Offset() < BaseOffset() || vr->Offset() >= BaseOffset() + m_numVectors)
			{
			    return (vi->m_state & VS_REF) ? 3 : 4;; // vector is referenced from outside of block
			}
			vr = (const VectorReference *)vr->Next();
		    }
		}
		vl = (const VectorLabel *)vl->Next();
	    }
	}
	return 0;
    }
    return 5;
}

bool           
VectorBlock::SuitableForDPMO      (unsigned int  index)    const
{
    VectorInfo *vi = GetVectorInfo(index);
    return SuitableForLVM(vi);
}

void           
VectorBlock::SetSuitableForLVM   (unsigned int  index)
{
    VectorInfo *vi =  GetVectorInfo(index);
    if (!vi) 
        return;

    OpCodeType opCode = (OpCodeType) vi->m_opCodeType;

    if (DDType::GetDDType() == LTXFX_DD1) {
        // FX1 system
		// Complications with DVM patterns:
		// Vectors are executed in pairs, the opcode is always on the last vector and
		// any jusmps or labels would point to the first vector.
		// We will ignore the first vector of the pair here and perform
		// all checks when processing the second vector
		unsigned int dvmFactor;
		if (m_patternHeader->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) {
			if (index & 0x01) {
				// second vector in the pair
				dvmFactor = 2;
			}
			else {
				return;
			}
		}
		else {
			dvmFactor = 1;
		}
		
		bool hasInitInPrevVectors = false;
        if (g_cyclesSinceLastInit < FX1_MIN_LDA_TO_LLA_PIPELINE) {
            hasInitInPrevVectors = true;
            // can not put switch to DPM too close to INIT instruction
            if (OpCode::IsSimple(opCode)) {
                g_cyclesSinceLastInit++;
            } 
            else if (opCode == OPCODE_REP) {
                // may not be byte aligned!!
                signed int rptCount;
                memcpy((char *)&rptCount, (const char *)&(vi->m_value), sizeof(rptCount));
                g_cyclesSinceLastInit += rptCount;
            }
            else {
                // execution control opcode
                // can not really track cycle count after this.
                g_cyclesSinceLastInit = ~0;
            }
        } 

        bool isNopRptOpcode = (opCode == OPCODE_NOP) || (opCode == OPCODE_REP);

		VectorInfo* ref_vi = (dvmFactor == 1) ? vi : GetVectorInfo(index-1);
        bool isReferenced = (ref_vi->m_state & VS_REF) || (ref_vi->m_state & VS_LABEL);
        if (!isReferenced && (index+1-dvmFactor) > 0) {
            VectorInfo *vp =  GetVectorInfo(index-dvmFactor); 
            if (vp) {
                OpCodeType prevOpCode = (OpCodeType) vp->m_opCodeType;
                isReferenced = (prevOpCode == OPCODE_JSR) || 
                    (prevOpCode == OPCODE_CJSR) ||
                    (prevOpCode == OPCODE_JSRI) || 
                    (prevOpCode == OPCODE_CJSRI);
            }
        }                                      

        bool hasCPMOnlyOpcode = (opCode != OPCODE_NOP) && (opCode != OPCODE_REP) && 
            (opCode != OPCODE_HALT) && (opCode != OPCODE_KA);

        bool hasExecControlOpcode = !OpCode::IsSimple(opCode) && (opCode != OPCODE_REP);

        const ExtMicroCodeList *xmcl = (m_xmcb && (vi->m_state & VS_EXTMICROCODE)) ? 
            m_xmcb->FindExtMicroCodeList(index) : (const ExtMicroCodeList *)0;
        if (vi->m_state & VS_EXTMICROCODE) {
            assert(xmcl);
        }

        const ExtMicroCode *xm = (xmcl) ? xmcl->FirstExtMicroCode() : (const ExtMicroCode *)0;
        bool hasINITExtMicroCode = false;
        bool hasCPMOnlyExtMicrocode = false;
        while (xm) {
            switch (xm->Type()) {
            case XMC_DSPC: {
                hasINITExtMicroCode = true;
                // Locations up to FX1_MIN_LDA_TO_LLA_PIPELINE cycles before INIT 
                // are not suitable for DPM transition, have to be marked accordingly
                signed int i = index - dvmFactor;
                unsigned int cycleCount = 0;
                VectorInfo* lvi;
                OpCodeType lOpCode;
                bool done = false;
                VectorBlock* vb = this; // may have to step back one or more vector blocks
                while (cycleCount < FX1_MIN_LDA_TO_LLA_PIPELINE && vb && !done) {
                    while (cycleCount < FX1_MIN_LDA_TO_LLA_PIPELINE && i >= 0 &&  
                           (lvi = vb->GetVectorInfo(i)) && !done) {
                        lOpCode = (OpCodeType) lvi->m_opCodeType;
                        if (OpCode::IsSimple(lOpCode)) {
                            cycleCount++;
                        } 
                        else if (OPCODE_REP == lOpCode) {
                            // may not be byte aligned!!
                            signed int rptCount;
                            memcpy((char *)&rptCount, (const char *)&(lvi->m_value), sizeof(rptCount));
                            cycleCount += rptCount;
                        } 
                        else {
                            // do not have to worry about other opcodes, they can not be
                            // in the transition to DPM block anyway. Exit the loop
                            done = true;
                        }
                        lvi->m_state |= VS_BAD_FOR_LVM_TRANS;
                        lvi->m_state &= ~VS_SUITABLE_LVM_SWITCH;
                        i-=dvmFactor;
                    }
                    if (i < 0) {
                        vb = (VectorBlock*) vb->Prev();
                        if (vb)
                            i = vb->NumVectors() - 1;
                    }
                }                    
                g_cyclesSinceLastInit = 0;
                break;
            }
            case XMC_TSET: case XMC_NONE:
                break; // no restrictions on these xmc
            case XMC_MODE: case XMC_FLAG:
                // these extended microcodes are converted to normal
                // type I instrustions by the loader, so NOP is not really NOP on these vectors

                isNopRptOpcode = false; // fall through
            default:
                hasCPMOnlyExtMicrocode = true;
                //TO DO: allow register send to be used from DPM
                // Alexei G. : using register send / capture from DPM is temporarily
                // disabled, because background CPM generation logic for this case is not
                // implemented yet (07/05/2005)
				//            case XMC_WTC:
				//	   			  {
				//                switch (xm->GetWaveTypeOpcode())  {
				//                case WTC_HOLD:
				//                case WTC_START:
				//                case WTC_NEXT:
				//            		xm = (const ExtMicroCode *)xm->Next();
				//            		break;
				//                default:
				//					return;
				//                }
				//                break;
            }

            xm = (const ExtMicroCode *)xm->Next();
        }

        // Vectors, suitable for transition to DPM (LDA instruction)
        //      are marked with VS_SUITABLE_LVM_SWITCH flag.
        //      Restrictions on transition point placement:
        //      1. Must be a NOP vector. RPT vectors will be split later into NOP + RPT <n-1>
        //      2. Can not be closer than FX1_MIN_LDA_TO_LLA_PIPELINE cycles to INIT extended microcode

        // Vectors, not suitable for transition to DPM pipeline (64 cycles after LDA)
        //      are marked with VS_BAD_FOR_LVM_TRANS flag
        //      Restrictions for LDA pipeline:
        //      1. Can not have jumps or execution flow control instructions of any kind. 
        //         This is not hradware restriction, but without this we can not guarantee the
        //         proper pipeline legth
        //      2. Can not be destination of any jump or otherwise referenced from anywhere.
        //         This includes being a vector following JSR or JSRI instruction.
        //         Again, this is to prevent switching to DPM without proper LDA instruction.
        //      3. Can not be closer than FX1_MIN_LDA_TO_LLA_PIPELINE cycles to INIT extended microcode

        // Vectors, suitable for placing into DPM 
        //      are marked with VS_SUITABLEFORLVM flag.
        //      1. NOP and RPT instructions only
        //      2. Can not be referenced from anywhere or have labels
        //      3. Only timing set (T=) and DSP send (INIT) extended microcodes are allowed.
        //         Support for register send, capture and instrument trigger extended microcodes
        //         will be added later.

        if (isNopRptOpcode && !hasINITExtMicroCode && !hasInitInPrevVectors) {
            vi->m_state |= VS_SUITABLE_LVM_SWITCH;
        }

        if (hasExecControlOpcode || isReferenced || hasINITExtMicroCode || hasInitInPrevVectors) {
            vi->m_state |= VS_BAD_FOR_LVM_TRANS;
        }

        if (!hasCPMOnlyOpcode && !hasCPMOnlyExtMicrocode && !isReferenced) {
            vi->m_state |= VS_SUITABLEFORLVM;
        }

		if (2 == dvmFactor) {
			// need to mark the first vector in the pair as well
			vi = GetVectorInfo(index - 1);
            vi->m_state &= ~VS_BAD_FOR_LVM_TRANS;
            vi->m_state |= VS_SUITABLEFORLVM;
            vi->m_state &= ~VS_SUITABLE_LVM_SWITCH;			
		}
    } // end FX1 digital case
    else if (DDType::GetDDType() == STEPTECH_DD1) {
        if ((opCode != OPCODE_NOP && opCode != OPCODE_REP) || (vi->m_state & VS_REF)) {
            return;
        }

        if (index > 0) {
            VectorInfo *vp =  GetVectorInfo(index -1); 
            //vector right after JSR is NOT sutable for LVM
            if (vp) {
                OpCodeType prevOpCode = (OpCodeType) vp->m_opCodeType;
                if (prevOpCode == OPCODE_JSR || prevOpCode == OPCODE_CJSR ||
                    prevOpCode == OPCODE_JSRI || prevOpCode == OPCODE_CJSRI) 
                    return;                    
            }
        }

        const ExtMicroCodeList *xmcl = (m_xmcb && (vi->m_state & VS_EXTMICROCODE)) ? 
            m_xmcb->FindExtMicroCodeList(index) : (const ExtMicroCodeList *)0;

        if (vi->m_state & VS_EXTMICROCODE) {
            assert(xmcl);
        }

        const ExtMicroCode *xm = (xmcl) ? xmcl->FirstExtMicroCode() : (const ExtMicroCode *)0;
        while(xm) {
            switch(xm->Type()) {
            case XMC_CFLAG: {
                unsigned int cbits = xm->GetControlBits();
                if (cbits & (CF_SEQSYNCT0 | CF_SEQMASTER | CF_SBSYNC))
                    return;
                xm = (const ExtMicroCode *)xm->Next();
                break;
            }
            case XMC_NONE:
            case XMC_TSET: {
                xm = (const ExtMicroCode *)xm->Next();
                break;
            }
            default:
                return;
            }
        }
        vi->m_state |= VS_SUITABLEFORLVM;
    } // end DDP (CX) digital case
}


unsigned int  
VectorBlock::NumVectors          (void)                     const
{
    return m_numVectors;
}

bool           
VectorBlock::RefCount            (unsigned int  index,
				  bool           rc)
{
    bool        ret = 0;
    VectorInfo *vi  = GetVectorInfo(index);
    if (vi)
    {
	vi->m_state = (rc) ? (vi->m_state | VS_REF) : (vi->m_state & ~VS_REF);
	ret         = (vi->m_state & VS_REF) ? 1 : 0;
    }
    return ret;
}

bool           
VectorBlock::SetRefCount         (unsigned int  index)
{
    return RefCount(index, 1);
}



const VectorBlockType 
VectorBlock::Type         (void)                const
{
    return (m_sect) ? m_sect->GetSectType() : VBT_NOTSET;
}


// sets reference bit on all vectors;
// used prior to splitting the block;
// into SVM and LVM blocks;
void          
VectorBlock::SetReferenceBit(MsgList               *ml,
			     const VectorLabelList *vll)
{
    assert(ml);
    assert(vll);

    const VectorLabel *vl = vll->FirstVectorLabel();

    while(vl)
    {
	// isdefined and has references;
	if (vl->IsDefined() && vl->FirstVectorReference())
	{
	    SetRefCount(vl->Offset());
	}
	vl = (const VectorLabel *)vl->Next();
    }
}


void  
VectorBlock::AddVector(VectorBlock            *vb,
		       unsigned int           index,
		       MsgList                *ml)
{
    assert(vb);


    assert(vb->ElementSize() == ElementSize());


    try {
        unsigned int n = vb->NumElements();
        if ((vb->m_numVectors) + 1 >= n) {
            vb->AddElements((const void *)0, ((vb->m_numVectors)+1) - n);
        }
    }
    catch(...) {
        NewErrorMsg(msg, "vector block - ");
        AddMsgType(msg);
        msg += "unable to add vector - caught exception";
        ml->AddMsg(msg);

        throw;
    }

    VectorInfo    *vi  = GetVectorInfo(index);
    VectorExtInfo *vei = GetExtVectorInfo(index);
    assert(vi);

    VectorInfo    *vectorInfo    = vb->GetVectorInfo(vb->m_numVectors);
    VectorExtInfo *vectorExtInfo = vb->GetExtVectorInfo(vb->m_numVectors);
    assert(vectorInfo);

    unsigned int size = vb->GetBaseDataSetSize();
    memcpy(vectorInfo, vi, size);

    if (vectorExtInfo && vei) {
        memcpy(vectorExtInfo, vei, sizeof(VectorExtInfo));
    }

    const ExtMicroCodeList *xmcl = ((vi->m_state & VS_EXTMICROCODE) && m_xmcb)
	? m_xmcb->FindExtMicroCodeList(index)
	: (const ExtMicroCodeList *)0;

    try {
        if (xmcl) {
            if (!vb->m_xmcb) {
                vb->m_xmcb = new ExtMicroCodeBlock;
            }
            xmcl = vb->m_xmcb->AddExtMicroCodeList(*xmcl);
            ((ExtMicroCodeList *)xmcl)->Offset(vb->m_numVectors);
        }
    }
    catch(...) {
        NewErrorMsg(msg, "vector block - ");
        AddMsgType(msg);
        msg += "unable to add vector - caught exception";
        ml->AddMsg(msg);

        throw;
    }

    vb->UpdateLowSpeedModeData(vb->m_numVectors);
    (vb->m_numVectors)++;
}



void           
VectorBlock::AddVectors          (SourceFile            *sf,
				  MsgList               *ml,
				  const PatternHeader   *ph)
{
    assert(sf);
    assert(ml);
    assert(ph);

    const SourceLine *sl;

    VectorLabelList *vll = (VectorLabelList *)ph->GetVectorLabelList();
    assert(vll);

    const PatternLabel *pl = ph->GetPatternLabel();

    sl = sf->CurSourceLine();
    // TEMP need to stop at another .directive;

    while(sl && !ScanLabel::IsDirective(sl->Line()) && !Sect::IsDirective(sl->Line()) &&
	  m_numVectors < MAX_VECTORBLOCKSIZE)
    {
    	try
    	{
    	    if (m_baseOffset + m_numVectors == 0)
    	    {
    		VectorLabel nvl(pl->Name(),
    				VL_PATTERN | VL_DEFINED,
    				0);
    		vll->AddVectorLabel(nvl);
    	    }
    	    ParseVector(sf, ml, ph);

            if (m_numVectors > 0) {
                // m_numVectors can be 0 if the first vector in the block generated an error
                // check for DSP and Register send pins
                UpdateLowSpeedModeData(m_numVectors - 1);
            }

    	    sl = sf->NextSourceLine();
    	}
    	catch(...) {
    	    throw;
    	}
    }
}

void VectorBlock::BuildPinList()
{
    if (m_pinList.size() > 0)
		return;
	
	const PatternLabel *pl = m_patternHeader->GetPatternLabel();
	assert(pl);

    const ChannelMap* chmap = pl->FirstChannelMap();
    const Pin* pin;
    while (chmap) {
        pin = chmap->FirstPin();
        while (pin) {
			m_pinList.push_back(pin->Value());
            pin = (const Pin*) pin->Next();
        }
        chmap = (const ChannelMap*) chmap->Next();
    }
}

void VectorBlock::UpdateLowSpeedModeData(unsigned int offset)
{
	BuildPinList();
	
    VectorInfo *vi = GetVectorInfo(offset);
	ChannelValue cv;
    for (unsigned int pinIndex = 0; pinIndex < m_pinList.size(); pinIndex++) {
		if (pinIndex & 0x01) 
			cv = (ChannelValue)(vi->m_data[pinIndex >> 1] & 0x0F);
		else 
			cv = (ChannelValue) (vi->m_data[pinIndex >> 1] >> 4);

        if (ChannelData::IsDSPSendValue(cv))
            m_lsmData->AddDspSendPin(m_pinList[pinIndex]);
		else if (ChannelData::IsRegSendValue(cv))
			m_lsmData->AddRegSendPin(m_pinList[pinIndex]);
	}

	OpCodeType opCode = (OpCodeType) vi->m_opCodeType;
	
	if ((OPCODE_LCN1 == opCode) || (OPCODE_LCN2 == opCode) ||
		(OPCODE_LCN3 == opCode) || (OPCODE_LCN4 == opCode)) {
		m_lsmData->SetLoopCounterMode(LC_MODE_NO_RESET);
	}
	else if ((OPCODE_LCR1 == opCode) || (OPCODE_LCR2 == opCode) ||
			 (OPCODE_LCR3 == opCode) || (OPCODE_LCR4 == opCode)) {
		m_lsmData->SetLoopCounterMode(LC_MODE_RESET);
	}
}

void VectorBlock::UpdateLoopCounterMode()
{
	m_lsmData->SetLoopCounterMode(LC_MODE_NOT_SET);
    VectorInfo* vi;
    for (unsigned int ind = 0; ind < m_numVectors; ind++) {
        vi = GetVectorInfo(ind);

		OpCodeType opCode = (OpCodeType) vi->m_opCodeType;
		if ((OPCODE_LCN1 == opCode) || (OPCODE_LCN2 == opCode) ||
			(OPCODE_LCN3 == opCode) || (OPCODE_LCN4 == opCode)) {
			m_lsmData->SetLoopCounterMode(LC_MODE_NO_RESET);
			break;
		}
		else if ((OPCODE_LCR1 == opCode) || (OPCODE_LCR2 == opCode) ||
				 (OPCODE_LCR3 == opCode) || (OPCODE_LCR4 == opCode)) {
			m_lsmData->SetLoopCounterMode(LC_MODE_RESET);
			break;
		}
		// we don't have to deal with possibly conflicting loop counter modes here
		// this routine is called only when reading binary files version < 11,
		// which did not support LCRx opcodes anyway.
    }
}

unsigned int 
VectorBlock::BaseOffset(void) const
{
    return m_baseOffset;
}


unsigned int
VectorBlock::PhysicalAddress      (void)                       const
{
    return m_physAddr;
}

// Large Memory Type
#define LMT(a) (*a == VBT_LVM || *a == VBT_DPM || *a == VBT_DPMO)

// Split into SVM and LVM memory; start split at first SuitableForLVM vector;
VectorBlock* VectorBlock::IntSplitIntoSVMandLVM_CX(MsgList *ml, VectorBlockType prevBlockType)
{
    VectorBlockType  defSMT = VBT_SVM;
    VectorBlockType  defLMT = VBT_LVM;
    unsigned int    nPipes = 8;
    unsigned int    nopCount = 3;
    unsigned int    nopsBeforePipeCount = 2;
    unsigned int    nLVMVectors = 3;

    unsigned int    ddType = m_patternHeader->GetPTDI()->GetDDType();

    // this is an auto block
    // set default to small vector memory - any type of legal vector
    VectorBlockType  vbt = defSMT;

    if (VBT_LVM == prevBlockType && SuitableForLVM((unsigned int) 0))
        vbt = VBT_LVM;

    // create new block to hold the moved vectors
    VectorBlock* vb = new VectorBlock(m_patternHeader, vbt, m_baseOffset);

    // save vector block name - TEMP kludge
    delete vb->m_sect;
    vb->m_sect = new Sect(vbt, m_sect->Name(), m_sect->IsDefined());

    unsigned int i, n;
    n = m_numVectors;

    for (i = 0; i < n; i++) {
        if (SuitableForLVM(i)) {
            if (LMT(vb)) {
                AddVector(vb, i, ml);
            }
            else {
                // running on SVM | CPM or NOTSET block;
                // see if we have an LVM vector transition block;

                bool          bMakeLVMBlock    = 0;
                unsigned int startOffset      = i;
                unsigned int nSuiteableforLVM = 0;
                unsigned int nNops            = 0;

                // peek the next vectors until we satisfy the pipe line count;
                // make sure we have enough cycles;
                // do not start pipe count until after the nopsBeforePipeCopunt;

                while (!((nSuiteableforLVM >= nPipes) && 
                    (nNops >= nopCount))         && 
                    i < n)
                {
                    VectorInfo *vi = GetVectorInfo(i);

                    if (!SuitableForLVM(vi))
                        break;

                    if (vi->m_opCodeType == (unsigned char)OPCODE_REP) {
                        if (nNops >= nopsBeforePipeCount) {
                            // may not be byte aligned!!
                            signed int value;
                            memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));

                            // SPR 98212: if rep 2 appears in transition block on CX,
                            // fails are ignored in LVM block after 64k cycles
                            // Making sure that rep 2 does not appear in transition
                            // except immediately after 
                            if (STEPTECH_DD1 == ddType && 2 == value && nSuiteableforLVM > 0) 
                                break;

                            nSuiteableforLVM += value;
                        }
                        if (0 == nopCount) {
                            // "nop" is not requited for switch, but pipeline has to be counted from the next vector
                            nNops++;
                        }
                    }
                    else {
                        nNops++;
                        if (nNops >= nopsBeforePipeCount)
                            nSuiteableforLVM++;						
                    }
                    i++;
                }

                // make sure the next opcode is suitable for LVM;
                // and that we have enough nops and pipe lines;
                if (nSuiteableforLVM >= nPipes && 
                    nNops >= nopCount          && 
                    SuitableForLVM(i))
                {
                    // make sure LVM is at least nLVMVectors long

                    int lvmStart = i;
                    unsigned int j = i+1;
                    while(j < n) {
                        VectorInfo *vi = GetVectorInfo(j);
                        if (!SuitableForLVM(vi))
                            break;
                        j++;
                    }
                    if (j >= lvmStart+ nLVMVectors)	{
                        // the number of pipes has been satisfied;
                        // set the transition bit;
                        VectorInfo *sv = GetVectorInfo(startOffset);
                        sv->m_state |= VS_LVMTRANS;
                        bMakeLVMBlock = 1;
                    }
                }

                // move from v up but not including nv;
                // nv points to either a LVM capable vector;
                // and we are in transition, or it points to yet;
                // another SVM vector;
                // it will get taken care of in a moment;

                for( ; startOffset < i; startOffset++)
                    AddVector(vb, startOffset, ml);

                if (bMakeLVMBlock)	{
                    // make an LVM block;
                    VectorBlock *tmp_nvb = new VectorBlock(m_patternHeader, defLMT, m_baseOffset + i);

                    // get rid of any extra space;
                    vb->Resize(vb->m_numVectors);
                    vb->Add((Dlink *)tmp_nvb);
                    vb = tmp_nvb;
                }

                if (i < n)
                    AddVector(vb, i, ml);
            }
        }
        else {
            // was Large Memory Type and is now SVM;
            // set to platforms default small memory type
            if (LMT(vb)) {
                VectorBlock *tmp_nvb = new VectorBlock(m_patternHeader, defSMT, m_baseOffset + i);
                // get rid of any extra space;
                vb->Resize(vb->m_numVectors);
                vb->Add((Dlink *)tmp_nvb);
                vb = tmp_nvb;
            }
            AddVector(vb, i, ml);
        }
    }

    if (vb)	{
        // get rid of any extra space;
        vb->Resize(vb->m_numVectors);
    }
    return (VectorBlock *)vb->Head();
}

void VectorBlock::AdjustVectorOffsets(unsigned int startAfter, unsigned int adjustment)
{       
    // Adjust base offsets for subsequent vector blocks
    VectorBlock* vb = (VectorBlock*) Next();
    while (vb) {
        vb->m_baseOffset += adjustment;
        vb = (VectorBlock*) vb->Next();
    }
    
    VectorLabelList* vectorLabelList = (VectorLabelList*) m_patternHeader->GetVectorLabelList();
    vectorLabelList->AdjustVectorOffsets(startAfter, adjustment);
}

static void SetVectorRptCount(VectorInfo* vi, unsigned int rptCount)
{
    if (1 == rptCount) {
        vi->m_opCodeType = OPCODE_NOP; 
        memset(&(vi->m_value), 0, sizeof(vi->m_value)); // numeric value set to 0 for nop
        vi->m_numericArgType = NUMERICARG_NONE;
    }
    else {
        // change repeat count, not be byte aligned!!
        memcpy((char *)&(vi->m_value), (const char *)&rptCount, sizeof(vi->m_value));
    }
}

void VectorBlock::SplitAndAddVector(VectorBlock* vb, unsigned int i, MsgList* ml, unsigned int& offsetAdjustment)
{    
	unsigned int dvmFactor = (m_patternHeader->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) ? 2 : 1;
    if (VBT_CPM == vb->Type()) {
        // any vector can be added to CPM without trouble
		if (2 == dvmFactor)
			AddVector(vb, i - 1, ml);
        AddVector(vb, i, ml);
    }
    else if (VBT_DPM == vb->Type()) {
        // max DPM repeat count is small, so might need to split vector
        VectorInfo *vi = GetVectorInfo(i);
        OpCodeType opCode = (OpCodeType) vi->m_opCodeType;
        unsigned int rptCount;
        if (OPCODE_NOP == opCode){
			if (2 == dvmFactor)
				AddVector(vb, i - 1, ml);

            AddVector(vb, i, ml);
		}
        else if (OPCODE_REP == opCode) {
            // may not be byte aligned!!
            memcpy((char *)&rptCount, (const char *)&(vi->m_value), sizeof(rptCount));

            unsigned int maxDPMRptCount = DDType::GetMaxLongMemoryRepeatCount();
            VectorInfo* newVectorInfo;
            unsigned int addedCount = 0;
    
            while (rptCount > maxDPMRptCount) {
				if (2 == dvmFactor)
					AddVector(vb, i - 1, ml);

                AddVector(vb, i, ml);
                newVectorInfo = vb->GetVectorInfo(vb->NumVectors() - 1);
                SetVectorRptCount(newVectorInfo, maxDPMRptCount);
                rptCount -= maxDPMRptCount;
                addedCount += dvmFactor;
            }
    
			if (2 == dvmFactor)
				AddVector(vb, i - 1, ml);
            AddVector(vb, i, ml);
            if (addedCount > 0) {
                // need to adjust things only if vector was actually split into several
                newVectorInfo = vb->GetVectorInfo(vb->NumVectors() - 1);
                SetVectorRptCount(newVectorInfo, rptCount);
                AdjustVectorOffsets(m_baseOffset + i + offsetAdjustment, addedCount);        
                offsetAdjustment += addedCount;
            }
        }
        else {
            // stop can go to DPM, maybe some other instructions, see SetSuitableForLVM()
			if (2 == dvmFactor)
				AddVector(vb, i - 1, ml);
            AddVector(vb, i, ml);
        }
    }
    else {
        assert(0);
    }
}


VectorBlock* VectorBlock::IntSplitIntoCPMandDPM_FX(MsgList *ml, VectorBlockType prevBlockType)                                                   
{   
    VectorBlock     *vb;    
    VectorBlockType  vbt = VBT_CPM; // default start block type is CPM
	unsigned int dvmFactor = (m_patternHeader->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) ? 2 : 1;

    // if previous is DPM - can we stay DPM?
    if (VBT_DPM == prevBlockType) {
        if (SuitableForDPM((unsigned int) 0))     
            vbt = VBT_DPM;
    }
    else if (VBT_NOTSET == prevBlockType) {
        // we are the first block - we are in auto
        // see if we can start in DPM or DPMO memory
        if (m_numVectors >= FX1_MIN_DPM_VECTOR_COUNT * dvmFactor) {
            // do we have 4 DPM vectors?
            unsigned int i;
            for(i = 0; i < FX1_MIN_DPM_VECTOR_COUNT * dvmFactor; i += dvmFactor) {
                if (!SuitableForDPM(i))
                    break;
            }

            if (i >= FX1_MIN_DPM_VECTOR_COUNT * dvmFactor)
                vbt = VBT_DPM;
        }
    }

    // create new block to hold the moved vectors
    vb = new VectorBlock(m_patternHeader, vbt, m_baseOffset);

    // save vector block name - TEMP kludge
    delete vb->m_sect;
    vb->m_sect = new Sect(vbt, m_sect->Name(), m_sect->IsDefined());

    unsigned int i, n;

    // number of extra vectors inserted as result of splitting.
    unsigned int offsetAdjustment = 0;
    n = m_numVectors;

	// in DVM mode step through "meaningful" lines only
    for (i = dvmFactor - 1; i < n; i += dvmFactor) {
        if (VBT_DPM == vb->Type()) {
            // Running on DPM block
            if (SuitableForDPM(i)) {
                // Can stay in DPM, just add this vector to DPM block
                SplitAndAddVector(vb, i, ml, offsetAdjustment);
            }
            else {
                // Have to switch back to CPM
                VectorBlock *tmp_nvb = new VectorBlock(m_patternHeader, VBT_CPM, m_baseOffset + i + offsetAdjustment + (1 - dvmFactor));

                // get rid of any extra space in the completed DPM block
                vb->Resize(vb->m_numVectors);
                vb->Add((Dlink *)tmp_nvb);
                vb = tmp_nvb;

                // Process the current vector again, as it may be eligible
                // for becoming switching point back to DPM (like a single label in DPM block)
                i-=dvmFactor;
            }
        }
        else {
            // Running on CPM block. Attempt to switch to DPM
            if (SuitableForDPMSwitch(i)) {
                // current vector is suitable for switching
                // look ahead to see if pipeline and minimum DPM block size 
                // requirements are satisfied
                VectorInfo *vi = GetVectorInfo(i);
                OpCodeType opCode = (OpCodeType) vi->m_opCodeType;

                unsigned int switchOffset = i;
                unsigned int cyclesAfterLDA;
                unsigned int value;
                bool switchToDPM = false;

                if (OPCODE_NOP == opCode) 
                    cyclesAfterLDA = 0;
                else if (OPCODE_REP == opCode){
                    // attempting to switch on rpt vector
                    // This vector will be split into nop + rpt N-1, 
                    // giving additional N-1 cycles to satisfy LDA pipeline
                    // may not be byte aligned!!
                    memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));

                    cyclesAfterLDA = value - 1;
                }
                else {
                    // can not switch to DPM here, add vector to current CPM block
					if (2 == dvmFactor)
						AddVector(vb, i - 1, ml);
                    AddVector(vb, i, ml);
                    continue;
                }

                unsigned int lookAheadIndex = i + dvmFactor;
                while (cyclesAfterLDA < FX1_LDA_PIPELINE_COUNT && lookAheadIndex < n) {
                    vi = GetVectorInfo(lookAheadIndex);

                    if (!SuitableForDPMTrans(vi))
                        break;

                    opCode = (OpCodeType) vi->m_opCodeType;
                    if (opCode == OPCODE_REP) {
                        // may not be byte aligned!!
                        memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));
                        cyclesAfterLDA += value;
                    }
                    else {
                        cyclesAfterLDA++;
                    }
                    lookAheadIndex+=dvmFactor;
                }

                // make sure the next opcode is suitable for DVM;
                // and that we have enough nops and pipe lines;
                if (cyclesAfterLDA >= FX1_LDA_PIPELINE_COUNT && SuitableForDPM(lookAheadIndex)) {
                    // check if there will be enough DPM vectors
                    // to justify switching

                    unsigned int lvmStart = lookAheadIndex;
                    unsigned int dpmCount = 1;
                    while (dpmCount < FX1_MIN_DPM_VECTOR_COUNT * dvmFactor && (lvmStart + dpmCount) < n) {
                        if (!SuitableForDPM(lvmStart + dpmCount))
                            break;
                        dpmCount+=dvmFactor;
                    }

                    if (dpmCount >= FX1_MIN_DPM_VECTOR_COUNT * dvmFactor)	{
                        // the number of DPM vectors has been satisfied;
                        // set the transition bit;
                        VectorInfo *sv = GetVectorInfo(switchOffset);
                        sv->m_state |= VS_LVMTRANS;
                        switchToDPM  = true;
                    }
                }

                // vector at switchOffset goes to CPM anyway
				if (dvmFactor == 2)
					AddVector(vb, switchOffset - 1, ml);
                AddVector(vb, switchOffset, ml);

                if (switchToDPM) {
                    VectorInfo* origSwitchVectorInfo = GetVectorInfo(switchOffset);
                    opCode = (OpCodeType) origSwitchVectorInfo->m_opCodeType;
                    if (opCode == OPCODE_REP) {
						//DO TO: adjust for DVM mode
						
                        // can not put LDA on vector with rpt opcode
                        // have to split into nop + rpt N-1 or nop+nop

                        // may not be byte aligned!!
                        memcpy((char *)&value, (const char *)&(origSwitchVectorInfo->m_value), sizeof(value));

                        VectorInfo* nopVectorInfo = vb->GetVectorInfo(vb->NumVectors() - 1);
                        SetVectorRptCount(nopVectorInfo, 1);

						if (dvmFactor == 2)
							AddVector(vb, switchOffset - 1, ml);

						AddVector(vb, switchOffset, ml);
                        VectorInfo* rptVectorInfo = vb->GetVectorInfo(vb->NumVectors() - 1);
                        SetVectorRptCount(rptVectorInfo, value - 1);

                        // remove the switch point and reference marker on newly created vector
                        rptVectorInfo->m_state &= ~(VS_LVMTRANS | VS_REF | VS_LABEL | VS_BAD_FOR_LVM_TRANS); 
						if (2 == dvmFactor) {
							// remove the switch point and reference marker on DVM pair vector as well
							rptVectorInfo = vb->GetVectorInfo(vb->NumVectors() - 2);
							rptVectorInfo->m_state &= ~(VS_LVMTRANS | VS_REF | VS_LABEL | VS_BAD_FOR_LVM_TRANS);
						}
							
                        AdjustVectorOffsets(m_baseOffset + switchOffset + offsetAdjustment, dvmFactor);
                        offsetAdjustment += dvmFactor;
                    }

                    // vectors from switchOffset upto lookAheadIndex go to CPM anyway
                    // lookAheadIndex points to either a LVM capable vector
                    // and we are in transition, or it points to yet another SVM vector;
                    // it will get taken care of in a moment;

                    for(switchOffset++; switchOffset < lookAheadIndex + (1 - dvmFactor); switchOffset++)
                        AddVector(vb, switchOffset, ml);

                    if (switchToDPM)	{
                        // now make a DPM block;
                        VectorBlock *tmp_nvb = new VectorBlock(m_patternHeader, VBT_DPM, m_baseOffset + lookAheadIndex + (1 - dvmFactor) + offsetAdjustment);

                        // get rid of any extra space;
                        vb->Resize(vb->m_numVectors);
                        vb->Add((Dlink *)tmp_nvb);
                        vb = tmp_nvb;
                    }

                    if (lookAheadIndex < n)
                        SplitAndAddVector(vb, lookAheadIndex, ml, offsetAdjustment);

                    i = lookAheadIndex;                }
            }
            else {
                // can not switch to DPM here, add vector to current CPM block
				if (2 == dvmFactor)
					AddVector(vb, i - 1, ml);
                AddVector(vb, i, ml);
            }
        }
    }

    if (vb)	{
        // get rid of any extra space;
        vb->Resize(vb->m_numVectors);
    }
    return (VectorBlock *)vb->Head();
}


VectorBlock* VectorBlock::SplitIntoSVMandLVM(MsgList *ml, VectorBlockType prevBlockType)
{
	assert(m_patternHeader);
	assert(m_patternHeader->GetPatternInfo());

	// don't split a vector block that has been assigned to a memory type
	// other than auto
	if (*this != VBT_NOTSET)
		return new VectorBlock(*this);

	unsigned int ddType = m_patternHeader->GetPTDI()->GetDDType();

    switch (ddType) {
	case STEPTECH_DD1:
        return IntSplitIntoSVMandLVM_CX(ml, prevBlockType);

    case LTXFX_DD1:
        return IntSplitIntoCPMandDPM_FX(ml, prevBlockType);

	case MTEST_DUTIO_DD1:
		return new VectorBlock(*this); // only one type of memory
    }

    assert(0);

    // should not ever get here
	return (VectorBlock *) 0;
}

// comparision;

// post process block check
// check basic vector block integrity - min max block size
// do not care about having tranistion vectors to the following block
// does not check for illegal vectors - these were checked when added
// to the block
// returns true if valid
bool
VectorBlock::ValidateBlock     (MsgList             *ml) const
{
    assert(ml);

    switch (Type())
    {
    case VBT_NOTSET:
	// all okay
	break;
    case VBT_SVM:
	// all okay;
	break;
    case VBT_LVM:
	// make sure we have at least 3 vectors
	// this only a warning so return true
	if (m_numVectors < 3)
	{
	    NewWarningMsg(msg, "vector block '");
	    AddMsgType(msg);
	    const char *name = m_sect->Name();
	    if (!name || !*name)
	    {
		name = Sect::GetSectTypeName(Type());
	    }
	    msg += name;
	    msg += "' at offset ";
	    msg += BaseOffset();
	    msg += " does not meet minimum vector block size";
	    ml->AddMsg(msg);
	}
	break;
    case VBT_CPM:
	// all okay;
	break;
    case VBT_DPM:
	// make sure we have at least 4 vectors
	// this only a warning so return true
	if (m_numVectors < 4)
	{
	    NewWarningMsg(msg, "vector block '");
	    AddMsgType(msg);
	    const char *name = m_sect->Name();
	    if (!name || !*name)
	    {
		name = Sect::GetSectTypeName(Type());
	    }
	    msg += name;
		VectorExtInfo* vei = GetExtVectorInfo(0);
		if (vei) {
			msg += "' at line ";
			msg += vei->m_lineNum;
		}
		else {
			msg += "' at offset ";
			msg += BaseOffset();
		}
	    msg += " does not meet minimum vector block size";
	    ml->AddMsg(msg);
	}
	break;
    case VBT_CPMO:
	// make sure nothing gets referenced outside of this block
    {
	bool          valid = true;
	unsigned int index = 0;

	while(index < m_numVectors)
	{
	    unsigned int reason;
	    if ((reason = SuitableForCPMO(index)) != 0)
	    {
		NewWarningMsg(msg, "vector block '");
		AddMsgType(msg);
		const char *name = m_sect->Name();
		if (!name || !*name)
		{
		    name = Sect::GetSectTypeName(Type());
		}
		msg += name;
		VectorExtInfo* vei = GetExtVectorInfo(0);
		if (vei) {
			msg += "' at line ";
			msg += vei->m_lineNum;
		}
		else {
			msg += "' at offset ";
			msg += BaseOffset();
		}
		msg += " has non suitable '";
		msg += Sect::GetSectTypeName(VBT_CPMO);
		msg += "' vector '";

		OSSTREAM s;
		VectorInfo *vi = GetVectorInfo(index);

		// may not be byte aligned;
		signed int value;

		unsigned char counterArgType;
		signed int          cvalue;
		memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));

		OpCode::WriteASCII(&(vi->m_opCodeType),
				   &(vi->m_condArgType),
				   &(vi->m_numericArgType),
				   &value,
				   &counterArgType,
				   &cvalue,
				   &(ostream&)s,
				   m_patternHeader->GetVectorLabelList(),
				   BaseOffset() + index,
				   0,
				   1);
#if  !defined(WS6) && !defined(NEW_BUILD) && !defined(WIN32)
		msg += s.str().c_str() ;
#else
		msg += s.str() ;
#endif
		msg += "'";

		switch (reason)
		{
		case 1:
		    msg += " - references relative vector outside of block";
		    break;
		case 2:
		    msg += " - references vector label outside of block";
		    break;
		case 3:
		case 4:
		    msg += " - referenced by vector outside of block";
		    break;
		}

		ml->AddMsg(msg);
		valid = false;
	    }
	    index++;
	}
	return valid;
    }
    case VBT_DPMO:
    	// all okay - checks were done as vectors were added
        break;

    case VBT_KA: {

	// make sure we have 16 to 256 vector pipes
        if (m_patternHeader->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) {
            if (m_numVectors > 128) {
                NewErrorMsg(msg, "keep alive block '");
                AddMsgType(msg);
                const char *name = m_sect->Name();
                if (!name || !*name) {
                    name = Sect::GetSectTypeName(Type());
                }
                msg += name;
				VectorExtInfo* vei = GetExtVectorInfo(0);
				if (vei) {
					msg += "' at line ";
					msg += vei->m_lineNum;
				}
				else {
					msg += "' at offset ";
					msg += BaseOffset();
				}
                msg += " is too long. Maximum allowed length for DVM is 128 vectors.";
                ml->AddMsg(msg);
                return false;
            }
        }
        else {
            if (m_numVectors > 256) {
                NewErrorMsg(msg, "keep alive block '");
                AddMsgType(msg);
                const char *name = m_sect->Name();
                if (!name || !*name) {
                    name = Sect::GetSectTypeName(Type());
                }
                msg += name;
				VectorExtInfo* vei = GetExtVectorInfo(0);
				if (vei) {
					msg += "' at line ";
					msg += vei->m_lineNum;
				}
				else {
					msg += "' at offset ";
					msg += BaseOffset();
				}
                msg += " is too long. Maximum allowed length for SVM is 256 vectors.";
                ml->AddMsg(msg);
                return false;
            }
        }
        unsigned int numCycles = 0;
        unsigned int index  = 0;
        while (index < m_numVectors && numCycles < 16) {
	    const VectorInfo *vi = GetVectorInfo(index);
	    if (vi->m_opCodeType == (unsigned char)OPCODE_NOP)
                numCycles++;            
            else if (vi->m_opCodeType == (unsigned char)OPCODE_REP) {
                // may not be byte aligned!!
                signed int value;
                memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));
                numCycles += value;
            }
            else
                assert(0);
	    
            index++;
        }
        if (numCycles < 16) {
            NewErrorMsg(msg, "keep alive block '");
            AddMsgType(msg);
            const char *name = m_sect->Name();
            if (!name || !*name) {
                name = Sect::GetSectTypeName(Type());
            }
            msg += name;
			VectorExtInfo* vei = GetExtVectorInfo(0);
			if (vei) {
				msg += "' at line ";
				msg += vei->m_lineNum;
			}
			else {
				msg += "' at offset ";
				msg += BaseOffset();
			}
            msg += " has too few cycles. Minimum number of cycles is 16";
            ml->AddMsg(msg);
            return false;
        }
        break;
    }
    case VBT_CPMBG: case VBT_LAST:
        // all okay - internal block types, can not be created by user
        break;

    }

	const PinList* dspSendPins = m_lsmData->GetDspSendPins();
    if ((Type() == VBT_NOTSET || Type() == VBT_DPM) && dspSendPins && dspSendPins->NumPins() > 0) {
        // Set vectors that have pattern data or compare on DSP send pins as CPM vectors

        // build index of DSP send pins positions in vector data
        vector<int> pinIndex;
        const Pin* pin = dspSendPins->FirstPin();
        const PatternLabel* pl = m_patternHeader->GetPatternLabel();
        int i = -1;
        while (pin) {
            i = pl->FindPin(pin->Value());
            if (i >= 0)
                pinIndex.push_back(i);
            pin = (const Pin*) pin->Next();
        }

        VectorInfo* vi;
        int dataIndex;
        bool forcedCPM = false;
        for (unsigned int vectorIndex = 0; vectorIndex < m_numVectors; vectorIndex++) {
            vi = GetVectorInfo(vectorIndex);
            for (unsigned i = 0; i < pinIndex.size(); i++) {
                dataIndex = pinIndex[i];
                char pinState;
                if (dataIndex & 0x01) 
                    pinState = vi->m_data[dataIndex >> 1] & 0x0F;
                else 
                    pinState = vi->m_data[dataIndex >> 1] >> 4;

                if (pinState != CV_DSPSEND_NOINC && pinState != CV_DSPSEND_INC) {
                    vi->m_state &= ~VS_SUITABLEFORLVM;
                    forcedCPM = true;
                    break;
                }
            }
        }

        if (forcedCPM && Type() == VBT_DPM)
            return false;        

    }
    return true;
}

// if you want ot verify that
// there are enough cycles of nop and rep at end of this block
// and that type is CPM or SVM - does not verify that the next block is DPM or SVM
// returns false if not CPM or SVM or there are not enoughs cycles or the proper number of nops
// to make a transition
bool
VectorBlock::ValidateTransition(MsgList             *ml) const
{
    assert(m_sect);

    unsigned int npipes = 0;
    unsigned int nnops  = 0;

    signed int index  = (signed int) m_numVectors;

    const VectorInfo *vi = (const VectorInfo *)0;
	unsigned int dvmFactor = (m_patternHeader->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) ? 2 : 1;

    switch (Type())
    {
    case VBT_SVM:

	if (m_numVectors < 3)
	{
	    if (ml)
	    {
		NewErrorMsg(msg, "vector block '");
		AddMsgType(msg);
		const char *name = m_sect->Name();
		if (!name || !*name)
		{
		    name = Sect::GetSectTypeName(Type());
		}
		msg += name;
		msg += "' at offset ";
		msg += BaseOffset();
		msg += " does not have enough vectors for a block transition";
		ml->AddMsg(msg);
	    }
	    return false;
	}

	index--; // start at last vector;

	while (index >= 0)
	{
	    vi =  GetVectorInfo(index);
	    if (vi->m_opCodeType == (unsigned char)OPCODE_NOP)
	    {
		npipes++;
		nnops++;
		if (npipes >= 8 && nnops >= 2)
		    break;
	    }
	    else if (vi->m_opCodeType == (unsigned char)OPCODE_REP)
	    {
		// may not be byte aligned!!
		signed int value;
		memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));
		npipes += value;
	    }
	    else
	    {
		break;
	    }
	    index--;
	}

	if (vi->m_opCodeType == (unsigned char)OPCODE_NOP &&
	    npipes >= 8                                   &&
	    nnops  >= 2)
	{
	    return true;
	}
	else
	{
	    if (ml)
	    {
		NewErrorMsg(msg, "vector block '");
		AddMsgType(msg);
		const char *name = m_sect->Name();
		if (!name || !*name)
		{
		    name = Sect::GetSectTypeName(Type());
		}
		msg += name;
		msg += "' at offset ";
		msg += BaseOffset();
		msg += " does not have enough transition vectors for a block transition";
		ml->AddMsg(msg);
	    }
	}

	break;

    case VBT_CPM:
    case VBT_CPMO:
		if (m_numVectors < 2) {
			if (ml) {
				NewErrorMsg(msg, "vector block '");
				AddMsgType(msg);
				const char *name = m_sect->Name();
				if (!name || !*name) {
					name = Sect::GetSectTypeName(Type());
				}
				msg += name;
				VectorExtInfo* vei = GetExtVectorInfo(0);
				if (vei) {
					msg += "' at line ";
					msg += vei->m_lineNum;
				}
				else {
					msg += "' at offset ";
					msg += BaseOffset();
				}
				msg += " does not have enough vectors for a block transition";
				ml->AddMsg(msg);
			}
			return false;
		}

		index--; // start at last vector;
		while (index >= 0 && npipes < FX1_LDA_PIPELINE_COUNT) {
			vi =  GetVectorInfo(index);
			if (!SuitableForDPMTrans(vi))
				break;
		
			OpCodeType opCode = (OpCodeType) vi->m_opCodeType;
			if (opCode == OPCODE_REP) {
				// may not be byte aligned!!
				signed int value;
				memcpy((char *)&value, (const char *)&(vi->m_value), sizeof(value));
				npipes += value;
			}
			else {
				if (OpCode::IsSimple(opCode))
					++npipes;
				else
					break;
			}
			index-=dvmFactor;
		}

		if (npipes >= FX1_LDA_PIPELINE_COUNT)
			return true;

		if (ml) {
			NewErrorMsg(msg, "vector block '");
			AddMsgType(msg);
			const char *name = m_sect->Name();
			if (!name || !*name)
				name = Sect::GetSectTypeName(Type());

			msg += name;
			VectorExtInfo* vei = GetExtVectorInfo(0);
			if (vei) {
				msg += "' at line ";
				msg += vei->m_lineNum;
			}
			else {
				msg += "' at offset ";
				msg += BaseOffset();
			}
			msg += " does not have enough transition vectors for a block transition";
			ml->AddMsg(msg);
		}
		break;
	default:
		break;
    }
    return false;
}

bool          
VectorBlock::SameVectorBlock     (const VectorBlock     &vb)  const
{
    assert(m_patternHeader);
    assert(vb.m_patternHeader);

    const PatternLabel *pl1 = m_patternHeader->GetPatternLabel();
    const PatternLabel *pl2 = vb.m_patternHeader->GetPatternLabel();

    assert(pl1);
    assert(pl2);

    const void *v1;
    const void *v2;

    v1 = (const void *)GetVectorInfo(0);
    v2 = (const void *)vb.GetVectorInfo(0);

    unsigned int n1;
    unsigned int n2;

    n1 = m_numVectors;
    n2 = vb.m_numVectors;

    return (SameVectorBlockType(vb)                              &&
	    pl1->SamePatternLabel(*pl2)                          &&
	    n1 == n2                                             &&
	    SamePhysicalAddress(vb)                              &&
	    ((!v1 && !v2) ||
	     (v1 && v2 && memcmp(v1, v2, n1 * sizeof(VectorInfo)) == 0)))
	? 1 : 0;
}
	    
bool          
VectorBlock::SamePhysicalAddress(const VectorBlock     &vb)  const
{
    return (m_physAddr == vb.m_physAddr) ? 1 : 0;
}

bool          
VectorBlock::SameVectorBlockType (const VectorBlock     &vb)  const
{
    return (Type() == vb.Type()) ? true : false;
}

bool          
VectorBlock::SameVectorBlockType (const VectorBlockType &vbt) const
{
    return (Type() == vbt) ? true : false;
}

bool          
VectorBlock::operator==          (const VectorBlockType &vbt) const
{
    return SameVectorBlockType(vbt);
}

bool          
VectorBlock::operator!=          (const VectorBlockType &vbt) const
{
    return (*this == vbt) ? 0 : 1;
}


bool          
VectorBlock::operator==          (const VectorBlock     &vb)  const
{
    return SameVectorBlock(vb);
}

bool          
VectorBlock::operator!=          (const VectorBlock     &vb)  const
{
    return (*this == vb) ? 0 : 1;
}

    
const VectorBlock &
VectorBlock::operator=(const VectorBlock &vb)
{
	if (this==&vb) return *this;
    assert(vb.m_patternHeader);

    DeleteAll();
    
    m_patternHeader = vb.m_patternHeader;
    m_sect          = (vb.m_sect) ? new Sect(*vb.m_sect) : new Sect;
    m_baseOffset    = vb.m_baseOffset;
    m_physAddr      = vb.m_physAddr;

	m_lsmData = (vb.m_lsmData) ? new LowSpeedModeData(*vb.m_lsmData) : new LowSpeedModeData;

    try
    {
	Configure(vb.ElementSize(),
		  vb.GetElement(0),
		  vb.m_numVectors,
		  vb.GetDefaultElement());
	m_numVectors = vb.m_numVectors;

	if (vb.m_xmcb)
	{
	    m_xmcb = new ExtMicroCodeBlock(*vb.m_xmcb);
	}
    }
    catch(...)
    {
	DeleteAll();
	throw;
    }
    return *this;
}

void 
VectorBlock::DeleteAll(void)
{
    Array::DeleteAll();
    
    if (m_xmcb) {
    	delete m_xmcb;
    	m_xmcb = (ExtMicroCodeBlock *)0;
    }

    if (m_sect) {
    	delete m_sect;
    	m_sect = (Sect *)0;
    }

	if (m_lsmData) {
		delete m_lsmData;
		m_lsmData = (LowSpeedModeData*) 0;
	}
}

/* Alexei Goriainov
 * Beginning with version 6 of pattern files, each VectorInfo open record
 * is preceded by VectorExtInfo section.
 *  
 * |--------------------
 * |VectorExtInfo
 * |   m_tsetIndex
 * |   m_lineNum
 * |VectorInfo
 * |   
 * |   m_state
 * |   m_opCodeType
 * |   ...
 * |   m_data[0]
 * |   m_data[1]
 * |   ...
 * |   m_data[N]
 * |--------------------
 */

VectorInfo    *
VectorBlock::GetVectorInfo(unsigned int index) const
{
    VectorInfo     *vi;

    unsigned char *element = (unsigned char *)GetElement(index);

    if (!element)
    {
	return (VectorInfo *)0;
    }
		 
    if (DDType::GetBinaryFileVersion() > 5)
    {
	vi = (VectorInfo *)(element + sizeof(VectorExtInfo));
    }
    else
    {
	vi = (VectorInfo *)element;		      
    }
    return vi;
}

VectorExtInfo    *
VectorBlock::GetExtVectorInfo(unsigned int index) const
{
    if (DDType::GetBinaryFileVersion() <= 5)
        return (VectorExtInfo *)0;

    unsigned char *element = (unsigned char *)GetElement(index);

    if (!element)
        return (VectorExtInfo *)0;

    return (VectorExtInfo *)element;
}

unsigned int  
VectorBlock::GetBaseDataSetSize(void)               const
{
    assert(m_patternHeader);

    const PatternLabel *pl = m_patternHeader->GetPatternLabel();
    assert(pl);

    unsigned int numPins = pl->NumPins();
    unsigned int nBytes  = 0;

    nBytes +=  sizeof(VectorInfo);
    nBytes += (numPins & 0x1) ? (numPins+1)/2 : numPins/2;

    if (DDType::GetBinaryFileVersion() > 5) {
        // make sure VectorInfo end just before 4-byte boudary
        // so that we do not get bus errors whe accessing VectorExtInfo
        nBytes |= 0x3;
        nBytes += 1;
    }

    return nBytes;
}

unsigned int  
VectorBlock::GetDataSetSize(void)               const
{
    unsigned int nBytes  = GetBaseDataSetSize();

    if (DDType::GetBinaryFileVersion() > 5)
    {
        nBytes += sizeof(VectorExtInfo);
    }
    return nBytes;
}


void 
VectorBlock::ParseVector(SourceFile            *sf,
			 MsgList               *ml,
			 const PatternHeader   *ph)
{
    assert(sf);
    assert(ml);
    assert(ph);

    VectorLabelList       *vll = (VectorLabelList *)ph->GetVectorLabelList();
    const PatternLabel    *pl  = ph->GetPatternLabel();
    const TimingSetList   *tsl = ph->GetTimingSetList();
    const ChannelMapList  *cml = ph->GetChannelMapList();
     
    assert(vll);
    assert(pl);
    assert(pl->NumChannelMaps());
    assert(cml);

    unsigned char state = VS_NORMAL;

    const SourceLine *sl;
    sl = sf->CurSourceLine();

    assert(sl);

    char *s = (char *)sl->Line();

    while(*s && isspace(*s)) s++;

    while(VectorLabel::IsVectorLabel(s))
    {
	ml->ClearAddedCounters();
	VectorLabel vl(&s, ml, sf, sl);
	if (ml->AddedMsgs())
	{
	    NewErrorMsg(msg, "vector - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "ignoring bad vector label";
	    ml->AddMsg(msg);
	}
	else
	{
	    // no error check for dups;
	    VectorLabel *fvl = (VectorLabel *)vll->FindVectorLabel(vl.Name());
	    if (fvl)
	    {
		if (fvl->IsDefined())
		{
		    NewErrorMsg(msg, "vector - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "duplicate label definitions found for '";
		    msg += vl.Name();
		    msg += "' previous definition is at offset '";
		    msg += fvl->Offset();
		    msg += "'";
		    ml->AddMsg(msg);
		}
		else
		{
		    fvl->Offset(m_baseOffset + m_numVectors);
		    state |= VS_LABEL;
		}
	    }
	    else
	    {
		// not found - local label at offset;
		VectorLabel nvl(vl.Name(),
				VL_LOCAL | VL_DEFINED,
				m_baseOffset + m_numVectors);
		vll->AddVectorLabel(nvl);
		state |= VS_LABEL;
	    }
	}

	while(*s && isspace(*s)) s++;
	if (*s) 
	{
	    // only one vector label per line;
	    break;
	}
	else
	{
	    sl = sf->NextSourceLine();
	    if (sl)
	    {
		s = (char *)sl->Line();
		while(*s && isspace(*s)) s++;
	    }
	    else
	    {
		NewErrorMsg(msg, "vector - ");
		AddFileInfo(msg, sf, sl);
		msg += "unexpected end of file";
		msg += "adding halt vector";
		ml->AddMsg(msg);

	    }
	}
    }

    try
    {
	if (m_numVectors+1 >= NumElements())
	{
	    AddElements((const void *)0,
			(m_numVectors+1) - NumElements());
	}
    }
    catch(...)
    {
	NewErrorMsg(msg, "vector block - ");
	AddFileInfo(msg, sf, sl);
	msg += "unable to add vector - caught exception";
	ml->AddMsg(msg);

	throw;
//	return;  // supress warnings
    }

    // parse opcode;
    VectorInfo *vi = GetVectorInfo(m_numVectors);
    VectorExtInfo *vei = GetExtVectorInfo(m_numVectors);

    assert(vi);
    assert(vei);

    // set defaults;
    vi->m_state          = state;
    vi->m_opCodeType     = (unsigned char)OPCODE_HALT;
    vi->m_condArgType    = (unsigned char)CONDARG_NONE;
    vi->m_numericArgType = (unsigned char)NUMERICARG_NONE;
    // may not be byte aligned!!
    memset((char *)&(vi->m_value), '\0', 4);

    vei->m_lineNum = sl->LineNum();

    signed int value = 0;

    unsigned char counterArgType;
    signed int cvalue = 0;

    OpCode::Parse    (&(vi->m_opCodeType),
		      &(vi->m_condArgType),
		      &(vi->m_numericArgType),
		      &value,
		      &counterArgType,
		      &cvalue,
		      &s, ml, vll, m_baseOffset + m_numVectors, sf, sl);
    memcpy((char *)&(vi->m_value), (const char *)&value, sizeof(value));

	if (vi->m_opCodeType == OPCODE_LAST) {
		if (!ChannelData::IsChannelData(s)) {
			// we could not parse the opcode, and this does not look like channel data
			NewErrorMsg(msg, "invalid opcode \"");
			AddFileInfo(msg, sf, sl);
			char buff[256] = "";
			char* bp = buff;
			while (*s && !isspace(*s))
				*bp++ = *s++;
			*bp = '\0';
			msg += buff;
			msg += "\". Replacing with NOP to continue.";
			ml->AddMsg(msg);						
		}
		vi->m_opCodeType = OPCODE_NOP;
	}

    if (DDType::GetDDType() & LTXFX_DD1) {
        // Check that opcodes are at odd offsets only in DVM
        // m_baseOffset + m_numVectors = current vector offset
        if (ph->GetExecMode()->GetExecMode() == MSD_PATTERN_EXEC_DVM) {
            bool isOddOffset = (m_baseOffset + m_numVectors) & 0x01;
            // check for opcode
            if (vi->m_opCodeType != OPCODE_NOP && !isOddOffset) {
                NewErrorMsg(msg, "only NOP opcodes are allowed on even offsets in DVM patterns.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            }

            // check for label
            if ((state & VS_LABEL) && isOddOffset) {
                NewErrorMsg(msg, "labels are not allowed on odd offsets in DVM patterns.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            }

            // check for relative jump restrictions
            if ((vi->m_opCodeType == OPCODE_JMP   ||
                 vi->m_opCodeType == OPCODE_CJMP  ||
                 vi->m_opCodeType == OPCODE_JSR   ||
                 vi->m_opCodeType == OPCODE_CJSR  ||
                 vi->m_opCodeType == OPCODE_ENDL1 ||
                 vi->m_opCodeType == OPCODE_ENDL2 ||
                 vi->m_opCodeType == OPCODE_ENDL3 ||
                 vi->m_opCodeType == OPCODE_ENDL4) &&
                (vi->m_numericArgType == NUMERICARG_RELOFFSET) &&
                ((vi->m_value & 0x01) == 0)
                ) {
                NewErrorMsg(msg, "even relative jump offsets are not allowed in DVM patterns.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            }
        }

		// Check for LC/LCR opcode mismatch
		LoopCounterMode lcMode = m_lsmData->GetLoopCounterMode();
		if (lcMode != LC_MODE_NOT_SET) {
			if (((OPCODE_LCN1 == vi->m_opCodeType) || (OPCODE_LCN2 == vi->m_opCodeType) ||
				 (OPCODE_LCN3 == vi->m_opCodeType) || (OPCODE_LCN4 == vi->m_opCodeType))
				
				&& lcMode == LC_MODE_RESET) {
                NewErrorMsg(msg, "Using both LCx and LCRx opcodes is not allowed");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
			}

			if (((OPCODE_LCR1 == vi->m_opCodeType) || (OPCODE_LCR2 == vi->m_opCodeType) ||
				 (OPCODE_LCR3 == vi->m_opCodeType) || (OPCODE_LCR4 == vi->m_opCodeType))
				
				&& lcMode == LC_MODE_NO_RESET) {
                NewErrorMsg(msg, "Using both LCx and LCRx opcodes is not allowed");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
			}
		}
    }

    if (vi->m_numericArgType == NUMERICARG_RELOFFSET) {
        // convert relative jump offsets to label;
        // see if we have a label at this offset;
        // MA : don't look at offset 0, it might find an erroneous match with the first label
        const VectorLabel *vl = 0;
        signed int jumpOffset = m_baseOffset + m_numVectors + vi->m_value;
        if (jumpOffset)
             vl = vll->FindVectorLabel(jumpOffset);

        if (!vl) {
            char buf[20];
            sprintf(buf, "%s%lu", (const char *)RELATIVE_PREFIX, jumpOffset);
    
            VectorLabel nvl(buf, VL_LOCAL | VL_DEFINED, jumpOffset);
            vl = vll->AddVectorLabel(nvl);
        }
        vi->m_numericArgType = NUMERICARG_VECTORLABEL;
        vi->m_value          = (signed int)vl->Num(DLINK_NUM_BEFORE); 
        ((VectorLabel *)vl)->AddVectorReference(m_baseOffset + m_numVectors);
    
        if (vi->m_value < 0) {
            vi->m_value = 0;
            NewErrorMsg(msg, "numeric arg - ");
            AddFileInfo(msg, sf, sl);
            msg += "too many vector labels!";
            ml->AddMsg(msg);
        }
    }

    // high speed channel data parse;

    const ChannelMap *chmap          = pl->FirstChannelMap();
    unsigned int     nPinsDone      = 0;

    while(chmap)
    {
	unsigned int dataByteOffset = (nPinsDone & 0x1) 
	    ? (nPinsDone-1)/2 : nPinsDone/2;

	bool dataOdd        = (nPinsDone & 0x1) ? 1 : 0;

	ChannelData::Parse(&vi->m_data[0], 
			   dataByteOffset,
			   dataOdd,
			   &s, ml, chmap->NumPins(), sf, sl, 0);

	nPinsDone     += chmap->NumPins();

	chmap = (const ChannelMap *)chmap->Next();
    }


    // parse extended microcode;

    while(*s && isspace(*s)) s++;
    
    ExtMicroCodeList *extMicroCodeList = (ExtMicroCodeList *)0;

    while (*s)
    {
	ml->ClearAddedCounters();
	ExtMicroCode xm(&s, ml, ph, sf, sl);
	if (ml->AddedMsgs())
	{
	    NewErrorMsg(msg, "vector - ");
	    AddFileInfo(msg, sf, sl);

	    msg += "bad micro code - ignoring rest of line";
	    ml->AddMsg(msg);

	    while(*s) s++;
	}
	else if (xm.Type() != XMC_NONE)
	{
	    if (!extMicroCodeList)
	    {
		extMicroCodeList = new ExtMicroCodeList;
		extMicroCodeList->Offset(m_numVectors);
	    }
	    if (xm.Type() == XMC_TSET)
	    {
		const char *name = xm.GetTsetName();
		vei->m_tsetIndex = tsl->FindTimingSetReference(name);
	    }
	    extMicroCodeList->AddExtMicroCode(xm, ml);
	}
    }

    if (extMicroCodeList)
    {
	vi->m_state |= VS_EXTMICROCODE;
    }

    // add memory for extended microcode?;

    try
    {
	if (extMicroCodeList && extMicroCodeList->NumExtMicroCodes() > 0)
	{
	    if (!m_xmcb)
	    {
		m_xmcb = new ExtMicroCodeBlock;
	    }
	    m_xmcb->AddExtMicroCodeList(extMicroCodeList);
	}
	else if (extMicroCodeList)
	{
	    delete extMicroCodeList;
	}

    }
    catch(...)
    {
	NewErrorMsg(msg, "vector block - ");
	AddFileInfo(msg, sf, sl);
	msg += "unable to add extended microcode - caught exception";
	ml->AddMsg(msg);

	throw;
    }

    if (DDType::GetDDType() & LTXFX_DD1) {
        if (extMicroCodeList && extMicroCodeList->NumExtMicroCodes() > 0) {
            // can not have FLAG mixed with other Type I opcodes
            bool haveFlagExtMicroCode = false;
            bool haveModeExtMicroCode = false;
            bool haveINITExtMicroCode = false;
            const ExtMicroCode *xcode = extMicroCodeList->FirstExtMicroCode();
            XMCType uType;

            while (xcode) {
                uType = xcode->Type();
                haveModeExtMicroCode = haveModeExtMicroCode || (XMC_MODE == uType);
                haveFlagExtMicroCode = haveFlagExtMicroCode || (XMC_FLAG == uType);
                haveINITExtMicroCode = haveINITExtMicroCode || (XMC_DSPC == uType);
                xcode = (const ExtMicroCode*)xcode->Next();
            }

            if (haveFlagExtMicroCode && haveModeExtMicroCode) {
                NewErrorMsg(msg, "Can not have both FLAG and MODE extended microcodes in one line");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            }

            if (haveFlagExtMicroCode) {
                if (!(vi->m_opCodeType == OPCODE_NOP ||
                    vi->m_opCodeType == OPCODE_DCN1 ||
                    vi->m_opCodeType == OPCODE_DCN2 ||
                    vi->m_opCodeType == OPCODE_DCN3 ||
                    vi->m_opCodeType == OPCODE_DCN4)) {
                    NewErrorMsg(msg, "FLAG extended microcode can not be used with opcode other than NOP");
                    AddFileInfo(msg, sf, sl);
                    ml->AddMsg(msg);
                }
            }
            if (haveModeExtMicroCode) {
                if (vi->m_opCodeType != OPCODE_NOP &&
                    vi->m_opCodeType != OPCODE_DCN1 &&
                    vi->m_opCodeType != OPCODE_DCN2 &&
                    vi->m_opCodeType != OPCODE_DCN3 &&
                    vi->m_opCodeType != OPCODE_DCN4 &&
                    vi->m_opCodeType != OPCODE_HALT &&
                    vi->m_opCodeType != OPCODE_FAIL) {
                    NewErrorMsg(msg, "MODE extended microcode can not be used with opcode other than NOP");
                    AddFileInfo(msg, sf, sl);
                    ml->AddMsg(msg);
                }
            }

            if (haveINITExtMicroCode && (vi->m_opCodeType == OPCODE_REP)) {
                    NewErrorMsg(msg, "INIT extended microcode can not be used with RPT opcode.");
                    AddFileInfo(msg, sf, sl);
                    ml->AddMsg(msg);
            }
        }
    }

    SetSuitableForLVM(m_numVectors);

    // post error check for block type and opcodes
    VectorBlockType vbt = Type();
    if (((vbt == VBT_DPMO || vbt == VBT_KA)  && !SuitableForDPMO(m_numVectors)) ||
	((vbt == VBT_LVM  || vbt == VBT_DPM) && !SuitableForLVM (m_numVectors)))
    {
	NewErrorMsg(msg, "vector is not suitable for current section type '");
	AddFileInfo(msg, sf, sl);
	msg += Sect::GetSectTypeName(vbt);
	msg += "'";
	ml->AddMsg(msg);
    }
    else
    {
	// set up vector data;
	m_numVectors++;
    }
}

void VectorBlock::UpdateCycleCount()
{
    m_numCycles = 0;

    VectorBlockType vbt = Type();
    if (vbt != VBT_LVM && vbt != VBT_DPM && vbt != VBT_DPMO && vbt != VBT_KA)
        return;   

    unsigned int repCount = 0;
    VectorInfo* vi;
    for (unsigned int ind = 0; ind < m_numVectors; ind++) {
        vi = GetVectorInfo(ind);

        if (vi->m_opCodeType == OPCODE_NOP)
            repCount = 1;
        else {
            //take care of aligning
            memcpy((char *)&repCount, (const char *)&(vi->m_value), sizeof(repCount));
        }
        m_numCycles += repCount;
    }
}

#ifdef TEST_VectorBlock

int
main(int argc, char **argv)
{
    cout << "A VectorInfo struct size is: " << sizeof(VectorInfo) << " bytes\n";

    char *lines[] = 
    {
	{ ".chmap Data    = {1..7}"                 },
	{ ".chmap Address = {9..16}"                },
	{ ".chmap IO      = {17}"                   },
	{ ".extern begin"                           },
	{ ".pattern VectorDataTest Data Address IO" },
	{ "begin:"                                  },
	{ "       lcnt 10          VVVVVVV  Dx5     T A1=shift"  }, //0;
	{ "                        MMMMMMM  Dx5     S"  }, //1;
	{ "       jmp .+1          01LHWVM  Dx5     S"  }, //2;
	{ "end:"                                    }, 
	{ "endl:  endl begin       CxA  DxA     1"  }, //3;
	{ (char *)0 },
    };

    SourceFile    sf;
    unsigned int line;

    for (line = 0; lines[line]; line++)
    {
	sf.AddSourceLine(lines[line], line+1);
    }

    MsgList         ml;
    ChannelMapList  cml;
    VectorLabelList vll;

    ChannelMap data(&sf, &ml);
    cml.AddChannelMap(data);

    sf.NextSourceLine();
    ChannelMap address(&sf, &ml);
    cml.AddChannelMap(address);

    sf.NextSourceLine();
    ChannelMap io(&sf, &ml);
    cml.AddChannelMap(io);

    sf.NextSourceLine();
    VectorLabel begin(&sf, &ml);
    vll.AddVectorLabel(begin);
    
    sf.NextSourceLine();
    PatternLabel pl(&sf, &ml, &cml);

    sf.NextSourceLine();

    TimingSetList tsl;

    unsigned int curOffset = 0;

    PatternHeader ph;
    PTDI        ptdi;
    PatternInfo pi;
    ph.SetPTDI           (&ptdi);
    ph.SetPatternInfo    (&pi);
    ph.SetChannelMapList (&cml);
    ph.SetVectorLabelList(&vll);
    ph.SetTimingSetList  (&tsl);
    ph.SetPatternLabel   (&pl);
     
    VectorBlock vb(&sf, &ml, &ph, &curOffset);

    if (ml.NumMsgs()    != 0)         return 1;
    if (vb.NumVectors() != 4)         return 1;
    if (vb.Type()       != VBT_NOTSET)return 1;

    vb.SetReferenceBit(&ml, &vll);
    if (ml.NumMsgs()    != 0)         return 1;

    const OpCode     *oc;
    const NumericArg *na;

    Vector v = vb.GetAtVector(0);
    if ( v.SuitableForLVM())         return 1;
    if ( v.RefCount() != 1)          return 1;
    oc = v.GetOpCode();
    if (!oc)                          return 1;
    if (*oc != OPCODE_LCNT)           return 1;
    na = oc->GetNumericArg();
    if (!na)                          return 1;
    if ( na->Value() != 10)           return 1;

    v = vb.GetAtVector(1);
    if (!v.SuitableForLVM())         return 1;
    if ( v.RefCount() != 0)          return 1;
    oc = v.GetOpCode();
    if (!oc)                          return 1;
    if (*oc != OPCODE_NOP)            return 1;
    na = oc->GetNumericArg();
    if (!na)                          return 1;

    v = vb.GetAtVector(2);
    if ( v.SuitableForLVM())         return 1;
    if ( v.RefCount() != 0)          return 1;
    oc = v.GetOpCode();
    if (!oc)                          return 1;
    if (*oc != OPCODE_JMP)            return 1;
    na = oc->GetNumericArg();
    if (!na)                          return 1;
    if (*na  != NUMERICARG_VECTORLABEL) return 1;

    v = vb.GetAtVector(3);
    if ( v.SuitableForLVM())         return 1;
    if ( v.RefCount() != 1)          return 1;
    oc = v.GetOpCode();
    if (!oc)                          return 1;
    if (*oc != OPCODE_ENDL)           return 1;
    na = oc->GetNumericArg();
    if (!na)                          return 1;

    char *fileName  = "VectorBlock.dat";
    char *asciiFile = "VectorBlock.txt";

    ofstream bout(fileName, ios::out | ios :: binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    vb.WriteBinary(&bout);
    bout.close();

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    VectorBlock *vbp = new VectorBlock(&bin, &ml, &ph, 0);
    bin.close();

    if (vb != *vbp) return 1;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    vb.WriteASCII(&aout, &vll, 0);
    aout.write(";\r\n", 3);
    vbp->WriteASCII(&aout, &vll, 0);
    aout.close();

    delete vbp;

    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
