//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_MicroInstObj.cpp
// Created: Oct 25, 2010
// Description:
//


#include <MemoryDescriptor.hxx>
#include "XS_MicroInstObj.h"
#include <tr_error_handler.h>
#include <UTLDriverManager.h>
#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;

#undef TPA
struct XS_DpmRepeatLookupT * XS_DpmMicroInstObj::RptLookup  = NULL;


// ***************************************************************************************
//     XS_XS_MicroInstObjManager class
// ***************************************************************************************


XS_MicroInstObjManager* XS_MicroInstObjManager::m_instance = 0;    // static singleton pointer

XS_MicroInstObjManager::XS_MicroInstObjManager()
{
}

XS_MicroInstObjManager::~XS_MicroInstObjManager()
{
  for (std::vector<XS_MicroInstObj*>::iterator iter(m_micro_instArray.begin()); iter != m_micro_instArray.end(); ++iter) {
    if (*iter) {
      delete *iter;
    }
  }
  m_micro_instArray.clear();
}

XS_MicroInstObjManager * XS_MicroInstObjManager::Instance()
{
  if (m_instance == NULL) {
    m_instance = new XS_MicroInstObjManager();
  }
  return m_instance;
}

// get pointer to XS_MicroInstObjinstance, or create one if missing
XS_MicroInstObj* XS_MicroInstObjManager::
GetMicroInstObj(unsigned int mId, UTLPatternContent pat_content)
{
  if (mId < 0)
    return NULL;
  
  // if mId is beyond the array bounds, resize the array
  if (mId >= m_micro_instArray.size())
    m_micro_instArray.resize(mId + 1);
  
  // if needed, create an instance of XS_MicroInstObj
  if (m_micro_instArray[mId] == NULL) {

    switch (pat_content) {
    case XS_CPM_PAT: 
      m_micro_instArray[mId] = new XS_CpmMicroInstObj(mId);
      break;
    case XS_DPM_PAT:
    case UTL_KAP_PAT:
      m_micro_instArray[mId] = new XS_DpmMicroInstObj(mId);
      break;
    }
  }  
  return m_micro_instArray[mId];
}

void XS_MicroInstObjManager::
ClearMicroInstObj(int mId)
{
    if ((mId >= 0) && (mId < m_micro_instArray.size()) && (m_micro_instArray[mId] != NULL)) {
        delete m_micro_instArray[mId];
        m_micro_instArray[mId] = NULL; 
    }
}


// ***************************************************************************************
//     XS_MicroInstObj class
// ***************************************************************************************

XS_MicroInstObj::
XS_MicroInstObj():
  MicroInstId(-1)
  
{
}

XS_MicroInstObj::
XS_MicroInstObj(int microid):
  MicroInstId(microid)
  
{
}

XS_MicroInstObj::
~XS_MicroInstObj()
  
{
}

// -----------------------------------------------------------------------------
// This method adds a the localids which correspond to the bits parsed for
// instructions which use ids to represent reference names (SyncRef, DspControlRef)
// The localids are added to the loadbits array at the specified index. If the
// instruction contains an localid greater than 30, multiple entries will be 
// added to the loadbits array. The first entry will have bit 31 set and bits
// 0-29 will contain the number of extra words needed to represent the localids.
// If the set_init_bit parameter is TRUE, bit 30 will be set in the loadbits 
// first word and the inputbits2 will also be used. The inputbits array contains
// the globalids, inputbits2 is used only if set_init_bit is TRUE. The return 
// will be 0 if there we no errors.
// -----------------------------------------------------------------------------

int XS_MicroInstObj::
AddRefInstr(int& inst_index, 
	    VIntArray& loadbits,
	    VBitArray& inputbits)
{
  int status = 0;

  VBitArray output_bits = inputbits;
  int largest_bit = output_bits.LargestDefined();
  if (largest_bit <= 28)
    {
      if (largest_bit >= 0)
	// all the bits fit in one word
	  loadbits[inst_index] = output_bits.GetArray()[0];
      else
	  loadbits[inst_index] = 0;
      inst_index++;
    }
    
  else   {
      // output multiple words to the array.
      int num_extra_words = 1;
      if (largest_bit > 32)
	  num_extra_words = largest_bit/32 +1;

      // fill the first word with the extend bit and the initbit and num_extra words
      loadbits[inst_index] = (EVP_EXTEND_BIT | num_extra_words);
      inst_index++;
      
      // write the extra words to the array
      int* bit_words = output_bits.GetArray();
      for (int index = 0; index < num_extra_words; index++) {
	  loadbits[inst_index] = bit_words[index];
	  inst_index++;
      }
  }

  return status;
}

unsigned32 XS_MicroInstObj::
EVm_VX6GetType2Inst (int type2_ins)
{
	unsigned32 inst = 0;
	int type2_cmd = type2_ins & EVi_VX6_CPM_TYPE2_MASK;
	if (type2_cmd != 0) {
		for (int ii = 0; ii < EV_DIM (VX6_CPMMicroType2Bits); ii++)
			if (VX6_CPMMicroType2Bits[ii].inst & type2_cmd)
				inst |= VX6_CPMMicroType2Bits[ii].ins_data;
	}
	return inst;
}

unsigned32 XS_MicroInstObj::
EVm_VX6GetType3Data (unsigned32 type3_ins)
{
	unsigned32 inst = 0;
	int type3_cmd = type3_ins & EVi_VX6_CPM_TYPE3_MASK;
	if (type3_cmd != 0) {
		for (int ii = 0; ii < EV_DIM (VX6_CPMMicroType3Bits); ii++)
			if (VX6_CPMMicroType3Bits[ii].inst & type3_cmd)
				inst |= VX6_CPMMicroType3Bits[ii].ins_data;
	}
	return inst;
}

int16 XS_MicroInstObj::
EVm_VX6GetFLOGData (unsigned32 type2_ins)
{
	int16 inst = 0;
	if ((type2_ins != 0) && (((type2_ins & EVi_VX6_FLOG) == EVi_VX6_FLOG) || ((type2_ins & EVi_VX6_FLOGX2) == EVi_VX6_FLOGX2))) {
		if ((type2_ins & EVi_VX6_FLOG) == EVi_VX6_FLOG)
			inst |= VX6_CPMMicroFLOGBits[1].inst;
		if ((type2_ins & EVi_VX6_FLOGX2) == EVi_VX6_FLOGX2)
			inst |= VX6_CPMMicroFLOGBits[1].inst << 8;
	}
	return inst;
}

namespace {
	std::map<unsigned, unsigned> uInstLookupType1 = {
		{ UTL_GENERIC_NOP,                      EVi_VX6_NOP },
		{ UTL_GENERIC_COND,                     EVi_VX6_CPM_COND },
		{ UTL_GENERIC_JUMP_SUB,                 EVi_VX6_CPM_JSR },
		{ UTL_GENERIC_COND_JUMP_SUB,            EVi_VX6_CPM_CJSR },
		{ UTL_GENERIC_JUMP,                     EVi_VX6_CPM_JMP },
		{ UTL_GENERIC_COND_JUMP,                EVi_VX6_CPM_CJMP },
		{ UTL_GENERIC_END_LOOPA,                EVi_VX6_CPM_ENDL1 },
		{ UTL_GENERIC_END_LOOPB,                EVi_VX6_CPM_ENDL2 },
		{ UTL_GENERIC_END_LOOPC,                EVi_VX6_CPM_ENDL3 },
		{ UTL_GENERIC_END_LOOPD,                EVi_VX6_CPM_ENDL4 },
		{ UTL_GENERIC_RET_SUB,                  EVi_VX6_CPM_RET },
		{ UTL_GENERIC_REPEAT,                   EVi_VX6_RPT },
		{ UTL_GENERIC_START_LOOPA,              EVi_VX6_CPM_LC1 },
		{ UTL_GENERIC_START_LOOPB,              EVi_VX6_CPM_LC2 },
		{ UTL_GENERIC_START_LOOPC,              EVi_VX6_CPM_LC3 },
		{ UTL_GENERIC_START_LOOPD,              EVi_VX6_CPM_LC4 },
		{ UTL_GENERIC_STOP_IDLE,                EVi_VX6_CPM_STOP },
		{ UTL_GENERIC_STOP_FAIL,                EVi_VX6_CPM_STOPFAIL },
		{ UTL_GENERIC_JUMP_SUB_INDIRECT,        EVi_VX6_CPM_JSRI },
		{ UTL_GENERIC_STOP_KEEP_ALIVE,          EVi_VX6_CPM_KA  },
		{ UTL_GENERIC_LOAD_COUNTERA,            EVi_VX6_CPM_LC1 },
		{ UTL_GENERIC_LOAD_COUNTERB,            EVi_VX6_CPM_LC2 },
		{ UTL_GENERIC_LOAD_COUNTERC,            EVi_VX6_CPM_LC3 },
		{ UTL_GENERIC_LOAD_COUNTERD,            EVi_VX6_CPM_LC4 },
		{ UTL_GENERIC_COND_JUMP_SUB_INDIRECT,   EVi_VX6_CPM_CJSRI },
	};

	std::map<unsigned, unsigned> uInstLookupType2 = {
	    { UTL_GENERIC_DCA,	EVi_VX6_DC1 },
	    { UTL_GENERIC_DCB,	EVi_VX6_DC2 },
            { UTL_GENERIC_DCC,	EVi_VX6_DC3 },
            { UTL_GENERIC_DCD,	EVi_VX6_DC4 },
	    { UTL_GENERIC_FAIL_ENABLED,  EVi_VX6_FAIL_ENABLED },
	    { UTL_GENERIC_FAIL_DISABLED, EVi_VX6_FAIL_DISABLED },
	    { UTL_GENERIC_TEST_COUNT_ENABLE, EVi_VX6_TEST_COUNT_ENABLE},
	    { UTL_GENERIC_TEST_COUNT_DISABLE, EVi_VX6_TEST_COUNT_DISABLE},
	    { UTL_GENERIC_FLAG, EVi_VX6_FLAG },	
	    { UTL_GENERIC_RESET_FLAG, EVi_VX6_FLAG },
	};
}

// Convert generic Microinstructions to VX6-specific micro-instructions, as
// needed in the FX1 (VX6) diag pattenr loader.
unsigned XS_MicroInstObj::genericToVx6InstType1(int type1_ins)
{
	type1_ins &= UTL_GENERIC_TYPE1_MASK;
	if (uInstLookupType1.find(type1_ins) == uInstLookupType1.end()) {
		std::ostringstream buff;
		buff << "Generic Type1 inst = " << type1_ins;
		COSMOS_THROW(Cosmos::OutOfBounds,
			"Error:  Unsupported Microinstruction.", buff.str());
	}
	return uInstLookupType1[type1_ins];
}

// Convert generic Microinstructions to VX6-specific micro-instructions, as
// needed in the FX1 (VX6) diag pattenr loader.
unsigned XS_MicroInstObj::genericToVx6InstType2(int type2_ins)
{
        unsigned xsType2 = 0;
 	type2_ins &= UTL_GENERIC_TYPE2_MASK;

 	if (type2_ins != 0) {
	    std::map<unsigned, unsigned>::iterator type2Iter;
	    for (type2Iter = uInstLookupType2.begin(); type2Iter != uInstLookupType2.end(); type2Iter++) {
		unsigned genericInst = type2Iter->first;
		if ((type2_ins & genericInst) != 0)
		    xsType2 |= type2Iter->second;
		
	    }
	    return xsType2;
	}

	return 0;
}



// ***************************************************************************************
//     XS_CpmMicroInstObj class
// ***************************************************************************************


XS_CpmMicroInstObj::
XS_CpmMicroInstObj():
  XS_MicroInstObj(-1)
  
{
}

XS_CpmMicroInstObj::
XS_CpmMicroInstObj(int microid):
  XS_MicroInstObj(microid)
  
{
}

XS_CpmMicroInstObj::
~XS_CpmMicroInstObj()
  
{
}

bool XS_CpmMicroInstObj::
LoadSyncRefs(const UTLInstrPatVarSupport& pattern_lv)
{
    XS_PatternLV* xs_patlv = XS_PatternLVManager::Instance()->GetPatternLV(pattern_lv.GetID());
    if (xs_patlv == NULL) return false;
    UTLSrcPatVarSupport src_patlv = pattern_lv.GetSourcePatLV();
    UTLPatternSupport utlpat = src_patlv.GetParent();
    int LoadAddr = xs_patlv->GetPhysicalAddr();
    int dataRatio = xs_patlv->GetDataRatio();

    evReg.Write (CBALL, 0, 0x8); // turn the execute bit off so that CPMPTR does not auto-increment
    //
    // Get the per-vector triggers from the source pattern.
    std::map<int, std::vector<std::pair<int,int> > > sync_ref_usages;
    src_patlv.GetSyncRefUsages (sync_ref_usages);
    //
    // Get the board allocation of pattern triggers from the patternlv
    const std::map<int, std::vector<UTL_PatternTrigger> >& syncRefMapping = xs_patlv->GetSyncRefMapping();
    for (std::map<int, std::vector<std::pair<int,int> > >::const_iterator sync_ref_usages_iter = sync_ref_usages.begin();
          sync_ref_usages_iter != sync_ref_usages.end(); sync_ref_usages_iter++)
    {
        int syncRefId = sync_ref_usages_iter->first;
        std::vector<std::pair<int,int> > sync_ref_vecs = sync_ref_usages_iter->second;
        std::map<int, std::vector<UTL_PatternTrigger> >::const_iterator syncRefMappingLB = syncRefMapping.lower_bound(syncRefId);
        // SyncRef has had a trigger resource allocated, skip it.
        if (syncRefMappingLB == syncRefMapping.end() || syncRefMappingLB->first != syncRefId)
            continue;
        const std::vector<UTL_PatternTrigger>& triggers = syncRefMappingLB->second;
        for (std::vector<UTL_PatternTrigger>::const_iterator triggersIter = triggers.begin(); 
              triggersIter != triggers.end(); triggersIter++)
        {
            int tchan = XS_PatternLV::GetTesterChannelForSlot(triggersIter->slotId);
            //
            // Build a list of bools describing whether or not each vector contains this SyncRef.
            // GetPatternSize is in terms of vector data size, we want microinstruction data size
            // so divide by data ratio.
            int numVectors = xs_patlv->GetPatternSize(); 
            vector<bool> vector_has_trigger(numVectors, false);
            vector<bool> vector_has_resync(numVectors, false);
            // Iterator over the source pattern vectors which contain this SyncRef
            for (std::vector<std::pair<int, int> >::const_iterator sync_ref_vecs_iter = sync_ref_vecs.begin();
                 sync_ref_vecs_iter != sync_ref_vecs.end(); sync_ref_vecs_iter++)
            {
                int vector_offset = sync_ref_vecs_iter->first;
                int micro_instruction_id = sync_ref_vecs_iter->second;
                int dest_begin_vec = -1, dest_end_vec = -1;
                UTLPatternMicroInstrData microInstrData = src_patlv.GetMicroInstrData(micro_instruction_id);

                // Get the CPM patternlv vectors which correspond to this source pattern vector
                if (xs_patlv->GetGenericDestAddress(vector_offset, dest_begin_vec, dest_end_vec) != XS_CPM_PAT)
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "sync vector is not in CPM pattern"); // should never happen
		dest_begin_vec *= dataRatio;
		dest_end_vec *= dataRatio;
                for (int dest_vec = dest_begin_vec; dest_vec <= dest_end_vec; dest_vec++)
                {
                    if (microInstrData.ContainsResync())
                        vector_has_resync[dest_vec] = true; 
                    if (microInstrData.ContainsTrig())
                        vector_has_trigger[dest_vec] = true; 
                }
            }
            //
            // Each CTCCON register covers 4 vectors, so we only need to read/write it 
            // every 4th vector. CTCCON has no write protect bits, so we need to do a
            // read, modify, write.
            int lastDiv4Loc = -1;     // remember what cpm location / 4 is currently
            bool needToWrite = false; // track whether ctccon needs to be written
            uint32_t ctccon = 0;      // the current value of ctccon
            //
            // iterate over the pattern vectors
            for (int dest_vec = 0; dest_vec < numVectors; dest_vec++)
            {
                int cpmLocation = dest_vec + LoadAddr;
                //
                // We've passed onto a different div4 location, write the ctccon value
                // if it was changed, update the CPMPTR and read the ctccon value for that 
                // location.
                if (cpmLocation / 4 != lastDiv4Loc)
                {
                    if (needToWrite)
                    {   // last ctccon value needs to be written out
                        evReg.Write(CTCCON, tchan, ctccon); 
                        needToWrite = false;
                    }
                    evReg.Write(CPMPTR, 0, cpmLocation);
                    ctccon = evReg.Read(CTCCON, tchan);
                    lastDiv4Loc = cpmLocation / 4; // remember which div4 location we are on
                }
                //
                // The pattern trigger bits in the ctccon register for cycle 0, 1, 2, 3
                static int ctcconTriggerBits[] = { 27, 19, 11, 3 };
                static int ctcconResyncBits[] = {31, 23, 15, 7 };

                bool pattern_trig_set = (ctccon & (0x1 << ctcconTriggerBits[cpmLocation%4]));
                bool pattern_resync_set = (ctccon & (0x1 << ctcconResyncBits[cpmLocation%4]));
                if (pattern_trig_set != vector_has_trigger[dest_vec])
                {   // the pattern trigger bit is in the wrong state, toggle it.
                    ctccon ^= (0x1 << ctcconTriggerBits[cpmLocation%4]);
                    needToWrite = true; // we changed the value, we will need to write the register
                }
                if (pattern_resync_set != vector_has_resync[dest_vec])
                {   // the pattern resync bit is in the wrong state, toggle it.
                    ctccon ^= (0x1 << ctcconResyncBits[cpmLocation%4]);
                    needToWrite = true; // we changed the value, we will need to write the register
                }
            }
            if (needToWrite)
            {
                evReg.Write(CTCCON, tchan, ctccon); 
                needToWrite = false;
            }
        }
    }
    return true;
}
 
bool XS_CpmMicroInstObj::
LoadBlock (vector<XSmicro_instr_id> Ids,
	   int Pid, 
	   int Offset, 
	   const UTLInstrPatVarSupport& pattern_lv, 
	   EV_MemoryDescriptor* mem_desc, 
	   int data_ratio,
	   char *field_chars,
	   char *used_field_chars)
{

        bool status = true;

	if ((UTL_DRIVER_MANAGER::NotInReset() == false) || Ids.size() > EV_MAX_CPM_SIZE) return false;
 	XS_MicroInstTable* micro_table = XS_MicroInstDataManager::Instance()->GetMicroInstTable(pattern_lv.GetID());
	if (micro_table == NULL) return false;

	XS_PatternLV* xs_patlv = XS_PatternLVManager::Instance()->GetPatternLV(pattern_lv.GetID());
	if (xs_patlv == NULL) return false;
	xs_patlv->ClearSelectInfo();

	UTLSrcPatVarSupport src_patlv = pattern_lv.GetSourcePatLV();
	UTLPatternSupport utlpat = src_patlv.GetParent();

	int send_pipeline = utlpat.GetPatternSendPipeline();
	int match_pipeline = utlpat.GetPatternMatchPipeline();

	/* For Vx6 mode, there are micro instructions every other cycle. So we have to half the
	   number of vectors and process every other Id starting at zero. */

	if (!Ids.empty()) {

	        bool contains_dsprefs = xs_patlv->ContainsDspSendMicroInstr();
		int vector_block_size = UTLPatternSupport::GetVectorBlockSize();

		// make the buffer big enough for the worst case pattern. This is an X2
		// pattern which each vector expands to 4 vectors. Divide by 2 because
		// there is one micro-instruction for each vector pair.
		int buffer_size = vector_block_size* MAX_X2_EXPANSION /2;
		int32 InstBuff[EV_VECTOR_BLOCK_SIZE * 4];	// IGINS instructions
		int16 DataBuff[EV_VECTOR_BLOCK_SIZE * 4];	// IGDAT data
		unsigned32 T3Buff[EV_VECTOR_BLOCK_SIZE * 4];	// DPACM (LDA, SDP, LLA)
		char TrigBuff[EV_VECTOR_BLOCK_SIZE * 4];	// For loading either CPM or DPM of the TSINT scope sync channel.
		char T4Buff[EV_VECTOR_BLOCK_SIZE * 4];		// SWCCPM (0x80), SWCDPM (0x40)
                int16 T5Buff[EV_VECTOR_BLOCK_SIZE * 4];         // APG X Field instructions
                int16 T5bBuff[EV_VECTOR_BLOCK_SIZE * 4];        // APG Z Field instructions
                int16 T6Buff[EV_VECTOR_BLOCK_SIZE * 4];         // APG Y Field instructions
                int16 T7Buff[EV_VECTOR_BLOCK_SIZE * 4];         // APG D Field instructions
                int16 T8Buff[EV_VECTOR_BLOCK_SIZE * 4];         // APG E Field instructions
                int16 T7bBuff[EV_VECTOR_BLOCK_SIZE * 4];        // APG F Field instructions
                int16 T8bBuff[EV_VECTOR_BLOCK_SIZE * 4];        // APG G Field instructions
		int16 T9Buff[EV_VECTOR_BLOCK_SIZE * 4];		// Global Field instructions (STR, RCL)
		int16 T5DataBuff[EV_VECTOR_BLOCK_SIZE * 4];	// APG X Field instruction data
		int16 T6DataBuff[EV_VECTOR_BLOCK_SIZE * 4];	// APG Y Field instruction data
		int16 FLOGBuff[EV_VECTOR_BLOCK_SIZE * 4];       // FLOG Flag Buffer
		(void) memset (InstBuff, (char) 0, sizeof (InstBuff));
		(void) memset (DataBuff, (char) 0, sizeof (DataBuff));
		(void) memset (T3Buff, (char) 0, sizeof (T3Buff));
		(void) memset (TrigBuff, (char) 0, sizeof (TrigBuff));
		(void) memset (T4Buff, (char) 0, sizeof (T4Buff));
		(void) memset (T5Buff, (char) APG_INVALID, sizeof (T5Buff));
		(void) memset (T5bBuff, (char) APG_INVALID, sizeof (T5bBuff));
		(void) memset (T6Buff, (char) APG_INVALID, sizeof (T6Buff));
		(void) memset (T7Buff, (char) APG_INVALID, sizeof (T7Buff));
		(void) memset (T7bBuff, (char) APG_INVALID, sizeof (T7bBuff));
		(void) memset (T8Buff, (char) APG_INVALID, sizeof (T8Buff));
		(void) memset (T8bBuff, (char) APG_INVALID, sizeof (T8bBuff));
		(void) memset (T9Buff, (char) APG_INVALID, sizeof (T9Buff));
		(void) memset (T5DataBuff, (char) 0, sizeof (T5DataBuff));
		(void) memset (T6DataBuff, (char) 0, sizeof (T6DataBuff));
		(void) memset (FLOGBuff, (char) APG_INVALID, sizeof (FLOGBuff));
		// Use the Segment Object to check what type of sync bus triggers 
		// we can support for this test program.


		VInt2dArray local_resolved_refs(-1);
		VIntArray gtol_trigrefid_lookup(-1, 1, 1);
		int* vlsi_resolved_refs = NULL;

		int num_local_refids = 0;
		VIntArray tr_boards(-1, 1, 1);
		int32 tr_resource = -1;
		int tr_resolved = FALSE;

		// create an arrray of the pgids which are used for each of the DspControlRefs
		// Also create a global to local dspcontrolrefid lookup.
		VIntArray gtol_dsprefid_lookup(-1, 32, 32);
		
		int dsp_next_index = 0;
		int dsp_hold_index = 0;
		int dsp_start_index = 0;
		int dsp_end_index = 0;
		int dsp_begin_index = 0;

		VIntArray DSPNextInstr(0, 128, EV_VECTOR_BLOCK_SIZE*4);
		VIntArray DSPHoldInstr(0, 128, EV_VECTOR_BLOCK_SIZE*4);
		VIntArray DSPStartInstr(0, 128, EV_VECTOR_BLOCK_SIZE*4);
		VIntArray DSPEndInstr(0, 128, EV_VECTOR_BLOCK_SIZE*4);
		VIntArray DSPBeginInstr(0, 128, EV_VECTOR_BLOCK_SIZE*4);
		VIntArray PinsPerDspControlRef (-1, 128, 32);

		boolean PatternHasDspControlInstrs = FALSE;
		int num_pin_refs = src_patlv.GetNumPinReferences(UTL_PAT_REF_ANY);;
		if (num_pin_refs > 0) {
		    PatternHasDspControlInstrs = TRUE;
		    PinsPerDspControlRef.PreSize(num_pin_refs+1);
		    
		    for(int pin_ref_index = 0; pin_ref_index < num_pin_refs; pin_ref_index++) {
			int pinRefId = src_patlv.GetPinReferenceId(UTL_PAT_REF_ANY, pin_ref_index);
			UTL_ReferenceType pinRefType = src_patlv.GetPinReferenceType(pinRefId);
			const UTL::PinML pinml_pins = src_patlv.GetPinReferencePins(UTL_PAT_REF_ANY, pin_ref_index);
			utl_IPinML ipins = UTL_GetInternalPinML(pinml_pins);
			int pgid = ipins.GetPgid();
			
			int32 pin_info = pgid | (pinRefType << 28);
			PinsPerDspControlRef[pin_ref_index] = pin_info;
		    }
		}

		// Need to use round_up to handle the case when previous block had odd number
		// of expanded vectors. Under that case, the micro-instruction of the first
		// expanded vector of the current block was also loaded as pair with the last
		// expanded vector of the previous block. Hence for current block, there will
		// be one less expanded vector to load.
		int add_on = Offset & 1;
		int round_up = (add_on) ? 0 : 1;
		int dvm_mult = data_ratio;
		int actual_num_vecs = (data_ratio == 2) ? (Ids.size() + round_up) >> 1 : Ids.size();
		int actual_offset = (data_ratio == 2) ? (Offset + 1) >> 1 : Offset;
		boolean displayed_tr_error = FALSE;
		boolean displayed_board_error = FALSE;

		for (int vec = 0; vec < actual_num_vecs; vec++) 
		  {
		    XSmicro_instr_id OneId = (data_ratio == 2) ? Ids[(vec << 1) + add_on] : Ids[vec];		    
		    if (OneId.id.inst_id < XS_MICRO_ID_LAST || OneId.id.inst_id == XS_MICRO_ID_SHD ) 
		      {
			XSPatternMicroInstrData* micro_data = (XSPatternMicroInstrData*) micro_table->GetMicroInstData(OneId.id.inst_id);
			if (micro_data != NULL) 
			  {
			    unsigned32 inst = micro_data->GetInstr();
			    if ((micro_data->GetValue() == 1) && ((EVm_VX6GetType1Inst (inst) == EVi_VX6_CPM_RPT_INST) ||
							   (EVm_VX6GetType1Inst (inst) == EVi_VX6_CPM_RPTP_INST))) 
			      {
				InstBuff[vec] = EVm_VX6GetType2Inst (inst);
				DataBuff[vec] = (micro_data->GetValue () & 0xFFFF);
			      }
			    else 
			      {
				InstBuff[vec] = EVm_VX6GetType1Inst (inst) | EVm_VX6GetType2Inst (inst);
				DataBuff[vec] = EVm_VX6GetType1Data (inst) | (micro_data->GetValue () & 0xFFFF);
			      }
			    
			    if (TR_DEBUG (PATTERN_LV, BIT_28, 0))
			      {
				if ((inst == EVi_VX6_CPM_LCR1) || (inst == EVi_VX6_CPM_LCR2) || 
				    (inst == EVi_VX6_CPM_LCR3) || (inst == EVi_VX6_CPM_LCR4)) 
				  {
				    EV_WARNING2 (FALSE, 
						 "LCR instructions used. Counter %d will be reloaded with original value of %d on terminal count.", 
						 inst - EVi_VX6_CPM_LCR1 + 1, micro_data->GetValue ());
				  }
			      }

			    /* FLOGs are parsed and stuffed into FLOGBuff */
			    FLOGBuff[vec] =  EVm_VX6GetFLOGData(inst);

			    int dspseg = 0;
			    if (((micro_data->GetType3Instrs() & EVi_VX6_SELECT) == EVi_VX6_SELECT) && contains_dsprefs == false)
			      // contains an init instruction but does not have any dsp references, nop the init statement.
			      T3Buff[vec] =0;
			    else {
			      /* Type 3 instruction are parsed and stuffed into instr3 */
			      T3Buff[vec] = EVm_VX6GetType3Data (micro_data->GetType3Instrs()) & 0xe0000000;	// Only even cycle details to be passed here

		    	      // check to see if this is a select instruction, if it is add it to the list of select instructions
			      // in the XS_PatternLV object;
			      if ((micro_data->GetType3Instrs() & EVi_VX6_SELECT) == EVi_VX6_SELECT) {
				  xs_patlv->AddSelectInfo(vec*data_ratio,DataBuff[vec]);
			      }
			    }
				


			    /* Put a data 1 on the vector with the TR micro instruction, data 0 otherwise. */
			    TrigBuff[vec] = (micro_data->GetType3Instrs() & EVi_VX6_CPMTRIG) ? 1 : 0;			// Even cycle uses the lower  4 bits (Bit 3-0)
			    TrigBuff[vec] |= ((micro_data->GetType3Instrs() & EVi_VX6_SLOG) ? 8 : 0);
 			    if (data_ratio == 2) 
			      {
				TrigBuff[vec] |= (micro_data->GetType3Instrs() & EVi_VX6_CPMTRIG_ON_ODD) ? 0x10 : 0;	// Odd  cycle uses the upper 4 bits (Bit 7-4)
				TrigBuff[vec] |= ((micro_data->GetType3Instrs() & EVi_VX6_SLOG_ODD) ? 0x80 : 0);
			      }

			    /* Type 4 instruction are parsed and stuffed into instr4 */
			    T4Buff[vec] = micro_data->GetType4Instrs() & EVi_VX6_CPM_TYPE4_MASK;
					
			    // If the pattern does not contain any Dsp Control Instructions, 
			    // skip this section.
			    if(true == PatternHasDspControlInstrs)  {
				// At this time we are only doing DSP Send so are only interested in
				// Next and Hold controls.  This section will expand later with
				// Reg Send and Capture

				bool nextProcessed = false;
				if(true == micro_data->ContainsStart()) {
				    VBitArray& startused = micro_data->GetStartUsed();					    
				    AddRefInstr(dsp_start_index, DSPStartInstr, startused);
				    if (data_ratio == 2) {
					// start is loaded as start/next
					dsp_next_index++;  // even index for next is blank
					AddRefInstr(dsp_next_index, DSPNextInstr, startused);
					dsp_start_index++; // odd index for start is blank
					nextProcessed = true;
				    }
				}
				else
				    dsp_start_index += dvm_mult;


				if (nextProcessed == false) {
				    if(true == micro_data->ContainsNext())  {
					VBitArray& nextused = micro_data->GetNextUsed();
					AddRefInstr(dsp_next_index, DSPNextInstr, nextused);
					if (data_ratio == 2)
					    AddRefInstr(dsp_next_index, DSPNextInstr, nextused);
				    }
				    else
					dsp_next_index += dvm_mult;
				}
					
				if(true == micro_data->ContainsHold())  {
				    VBitArray& holdused = micro_data->GetHoldUsed();
				    AddRefInstr(dsp_hold_index, DSPHoldInstr, holdused);
				    if (data_ratio == 2)
					AddRefInstr(dsp_hold_index, DSPHoldInstr, holdused);
				}
				else
				    dsp_hold_index += dvm_mult;
				
				
				dsp_begin_index += dvm_mult;
				dsp_end_index += dvm_mult;
				
			    } // if true == PatternHasDspControlInstrs

			  } 
			else 
			  {
			    status = false;
			  } // if (Parse (Str, mem_desc))

		      } 
		    else 
		      {

			if(true == PatternHasDspControlInstrs) 
			  {
			    dsp_next_index += dvm_mult;
			    dsp_hold_index += dvm_mult;
			    dsp_start_index += dvm_mult;
			    dsp_begin_index += dvm_mult;
			    dsp_end_index += dvm_mult;
			  }
			  
			if (OneId.id.repeat_count > 1) 
			  {
			    int repeat_cnt = OneId.id.repeat_count;
			    if ( OneId.id.inst_id == XS_MICRO_ID_RPT || OneId.id.inst_id == XS_MICRO_ID_RPT_DPM || OneId.id.inst_id == XS_MICRO_ID_RPT_MATCH) {
			      InstBuff[vec] = EVm_VX6GetType1Inst (EVi_VX6_RPT);
			      if (OneId.id.inst_id == XS_MICRO_ID_RPT_DPM)
				repeat_cnt = send_pipeline;
			      if (OneId.id.inst_id == XS_MICRO_ID_RPT_MATCH) 
				repeat_cnt = match_pipeline;
			    }
			    else if ( OneId.id.inst_id == XS_MICRO_ID_RPTP || OneId.id.inst_id == XS_MICRO_ID_RPTP_DPM || OneId.id.inst_id == XS_MICRO_ID_RPTP_MATCH) {
			      InstBuff[vec] = EVm_VX6GetType1Inst (EVi_VX6_CPM_RPTP);
			      if (OneId.id.inst_id == XS_MICRO_ID_RPTP_DPM)
				repeat_cnt = send_pipeline;
			      if (OneId.id.inst_id == XS_MICRO_ID_RPTP_MATCH) 
				repeat_cnt = match_pipeline;
			      } 

			    DataBuff[vec] = repeat_cnt;
			  }

		      } // if (OneId.id.inst_id < XS_MICRO_ID_LAST ...

		  } // for (int vec = 0 ...

		if (TR_DEBUG (PATTERN_LV, BIT_28, 0)) 
		  {
		    fprintf (stderr, "CPM MicroInstr for Pid %d, Offset %d - status = %s\n", Pid, actual_offset, EV_NS(BooleanName (status)));
		    for (int ii = 0; ii < actual_num_vecs; ii++)
			fprintf (stderr, "    %4d : 0x%08X  0x%04X  0x%02X\n", ii, InstBuff[ii], DataBuff[ii], T3Buff[ii]);

		  }

                int x_Pgid, y_Pgid, z_Pgid, d_Pgid, e_Pgid, f_Pgid, g_Pgid;
                x_Pgid = y_Pgid = z_Pgid = d_Pgid = e_Pgid = f_Pgid = g_Pgid = EV_Pgid::NIL;    /* Initialize the Pgid's to NULL */
#if 0		
		//
		// Update UOX !!!
		//   When we support APG we will turn this stuff on.
		//

		/* Make sure that the PinGroup's representing all the APG pin-lists are loaded in TPA */
		if (mem_desc != NULL) 
		  {
		    /* loop for each of the pin-list which could be defined */
		    for (int counter = 0; counter < APG_FIELDS_CNT; counter++) 
		      {
			const EV_Pgid &pgid = mem_desc->GetPgid(apg_fields[counter].field_code);
			if (pgid.Valid()) 
		          {
			    EV_PinGroupData *pg_pins = ev_PG_Get_Group_Data (pgid);
			    if (pg_pins != NULL && !(pg_pins -> GetStatus ())) 
			      {
				/* if not in hardware yet, then send to hardware */
				load_pin_group (pgid, (tr_int_array) pg_pins -> GetPinArray (),
						pg_pins -> NumOfPins (), __FILE__, __LINE__, TRUE);
				pg_pins -> SetStatus (TRUE);    /* set the flag to true */
			      }

			    /* Set the appopriate Pgid's in to the header for TPA. */
			    switch (apg_fields[counter].field_code) 
			      {
			        case EVMD_ADDRESS_FIELD_ATTR:
				    x_Pgid = (int)pgid;
				    break;
			        case EVMD_SADDRESS_FIELD_ATTR:
				    y_Pgid = (int)pgid;
				    break;
			        case EVMD_BANK_FIELD_ATTR:
				    z_Pgid = (int)pgid;
				    break;
			        case EVMD_DATA_FIELD_ATTR:
				    d_Pgid = (int)pgid;
				    break;
			        case EVMD_EDATA_FIELD_ATTR:
				    e_Pgid = (int)pgid;
				    break;
			        case EVMD_FDATA_FIELD_ATTR:
				    f_Pgid = (int)pgid;
				    break;
			        case EVMD_GDATA_FIELD_ATTR:
				    g_Pgid = (int)pgid;
				    break;
			        default:
				    break;
			      }
			  } // if (pgid.Valid()

		      } // for (int counter = 0 ...

		  } // if (mem_desc != NULL)
#endif

		int IBuffSize = actual_num_vecs * sizeof (int32);
		int DBuffSize = actual_num_vecs * sizeof (int16);
		int pad = 0;
		if ((DBuffSize % 4) != 0)
		    pad = sizeof (int16);  //pad so that Type3BuffSize will be on 4 byte boundary

		int Type3BuffSize = actual_num_vecs * sizeof (unsigned32);
		int TrigBuffSize = actual_num_vecs * sizeof (char);
		int Type4BuffSize = actual_num_vecs * sizeof (char);
		int pad2 = 0;
		if(0 != ((TrigBuffSize + Type4BuffSize) % 4))
		  pad2 = sizeof(int16);  //pad so that partial_load and NumTRBoards will be on 4 byte boundary

		int Type5BuffSize = actual_num_vecs * sizeof (int16);
		int Type9EnableSize = sizeof(int16);
		int FLOGBuffSize = actual_num_vecs * sizeof (int16);
		int pad3 = 0;
		if(0 != ((Type9EnableSize + FLOGBuffSize) % 4))
		  pad3 = sizeof(int16);  //pad so that DSPNextBuffSize will be on 4 byte boundary
		

		int DSPNextBuffSize = dsp_next_index * sizeof(int32);
		int DSPHoldBuffSize = dsp_hold_index * sizeof(int32);
		int DSPStartBuffSize = dsp_start_index * sizeof(int32);
		int DSPBeginBuffSize = dsp_begin_index * sizeof(int32);
		int DSPEndBuffSize = dsp_end_index * sizeof(int32);
		int NumDspControlRefs = PinsPerDspControlRef.LargestDefined()+1;
		int DSPControlRefBuffSize =  NumDspControlRefs * sizeof(int32);
		int NumTRBoards = tr_boards.LargestDefined() +1;
		int TrBoardIdSize = NumTRBoards* sizeof(int);

		int trans_num;
		// size of buffer for the type1-8 instructions
		int Type1to8size = IBuffSize + DBuffSize + pad + Type3BuffSize + TrigBuffSize + Type4BuffSize + pad2 +
		                   sizeof(int) + sizeof(NumTRBoards) + TrBoardIdSize + (Type5BuffSize * 10);

		// make sure the per pin DSP control data is written to all the loaded sites.
		// Site list will be restored after tr_send_packet.
		{    	
		    // enforce LoadedSites for the duration of this scope
		    UTL::SitesContext site_cxt(UTL::LOADED_SITES_TYPE);

		struct ev_pattern_levels_rpc *Rpc = (struct ev_pattern_levels_rpc *) alloca(sizeof(struct ev_pattern_levels_rpc) + 
											    Type1to8size + 
											    Type9EnableSize + 
											    FLOGBuffSize + 
											    pad3 + 
											    DSPNextBuffSize + 
											    DSPHoldBuffSize + 
											    DSPStartBuffSize + 
											    DSPBeginBuffSize +
											    DSPEndBuffSize +
											    DSPControlRefBuffSize + 
											    6*sizeof(int));

		Rpc -> data_type = evP_UINST_DATA_PACKET;	/* stuff RPC header */
		Rpc -> pid = Pid;

		// Need to pass the actual_offset and actual_num_vecs, as the micro-instructions are always aligned with Even vector
		// i.e., the above logic (of add_on), would not allow uInst to be spilt across two separate blocks
		// Note : The uInst are only stored at the even vector address (for the even-odd pair).
		Rpc -> offset = actual_offset;
		Rpc -> num_vecs = actual_num_vecs;
		Rpc -> size = Type1to8size;
		Rpc -> num_pins = 0;
		Rpc -> VSegmentId = pattern_lv.GetDomainId ();
		Rpc -> flags = 0;
		Rpc -> exec_mode = data_ratio;
		if (tr_resource >= 0)
		  Rpc -> tr_resource= tr_resource;
		else
		  Rpc -> tr_resource = -1;

		Rpc -> x_Pgid = x_Pgid;
		Rpc -> y_Pgid = y_Pgid;
		Rpc -> z_Pgid = z_Pgid;
		Rpc -> d_Pgid = d_Pgid;
		Rpc -> e_Pgid = e_Pgid;
		Rpc -> f_Pgid = f_Pgid;
		Rpc -> g_Pgid = g_Pgid;

		char* p = ((char*) Rpc) + sizeof (struct ev_pattern_levels_rpc);

		// Update UOX !!!
		//   Temporary until APG is supported
		//
		int16 TmpType9_Enable = 0;

		memcpy(p, (char *) InstBuff, IBuffSize);       p += IBuffSize;
		memcpy (p, (char *) DataBuff, DBuffSize);      p += (DBuffSize + pad);
		memcpy (p, (char *) T3Buff, Type3BuffSize);    p += Type3BuffSize;
		memcpy (p, (char *) TrigBuff, TrigBuffSize);   p += TrigBuffSize;
		memcpy (p, (char *) T4Buff, Type4BuffSize);    p += Type4BuffSize + pad2;

		int partial_load = FALSE;
		memcpy (p, (char *) &partial_load, sizeof(int));    p += sizeof(int);

		// send boards used to resolve tr
		int* trboards = tr_boards.GetArray();
		memcpy (p, (char*) &NumTRBoards, sizeof(int)); p += sizeof(int);
		memcpy (p, (char*) trboards, TrBoardIdSize); p += TrBoardIdSize;

		memcpy (p, (char *) T5Buff, Type5BuffSize);    p += Type5BuffSize;
		memcpy (p, (char *) T5bBuff, Type5BuffSize);   p += Type5BuffSize;
		memcpy (p, (char *) T6Buff, Type5BuffSize);    p += Type5BuffSize;
		memcpy (p, (char *) T7Buff, Type5BuffSize);    p += Type5BuffSize;
		memcpy (p, (char *) T7bBuff, Type5BuffSize);   p += Type5BuffSize;
		memcpy (p, (char *) T8Buff, Type5BuffSize);    p += Type5BuffSize;
		memcpy (p, (char *) T8bBuff, Type5BuffSize);   p += Type5BuffSize;
		memcpy (p, (char *) T9Buff, Type5BuffSize);    p += Type5BuffSize;
		memcpy (p, (char *) T5DataBuff, Type5BuffSize); p += Type5BuffSize;
		memcpy (p, (char *) T6DataBuff, Type5BuffSize); p += Type5BuffSize;
		memcpy (p, (char *) &TmpType9_Enable, Type9EnableSize); p+= Type9EnableSize;
// ---> Temporary		memcpy (p, (char *) &Type9_Enable, Type9EnableSize); p+= Type9EnableSize;
		memcpy (p, (char *) FLOGBuff, FLOGBuffSize);    p += FLOGBuffSize + pad3;


		int32* dsp_next_instr = DSPNextInstr.GetArray();
		int32* dsp_hold_instr = DSPHoldInstr.GetArray();
		int32* dsp_start_instr = DSPStartInstr.GetArray();
		int32* dsp_begin_instr = DSPBeginInstr.GetArray();
		int32* dsp_end_instr = DSPEndInstr.GetArray();
		int32* pins_per_dspref = PinsPerDspControlRef.GetArray();
		
		memcpy (p, (char *) &dsp_next_index, sizeof(int));      p += sizeof(int);
		memcpy (p, (char *) dsp_next_instr, DSPNextBuffSize);   p += DSPNextBuffSize;
		memcpy (p, (char *) &dsp_hold_index, sizeof(int));      p+= sizeof(int);
		memcpy (p, (char *) dsp_hold_instr, DSPHoldBuffSize);   p += DSPHoldBuffSize;
		memcpy (p, (char *) &dsp_start_index, sizeof(int));     p += sizeof(int);
		memcpy (p, (char *) dsp_start_instr, DSPStartBuffSize); p += DSPStartBuffSize;
		memcpy (p, (char *) &dsp_begin_index, sizeof(int));     p += sizeof(int);
		memcpy (p, (char *) dsp_begin_instr, DSPBeginBuffSize); p += DSPBeginBuffSize;
		memcpy (p, (char *) &dsp_end_index, sizeof(int));     p += sizeof(int);
		memcpy (p, (char *) dsp_end_instr, DSPEndBuffSize); p += DSPEndBuffSize;
		memcpy (p, (char *) &NumDspControlRefs , sizeof(int));  p += sizeof(int);
		memcpy (p, (char *) pins_per_dspref, DSPControlRefBuffSize); p+= DSPControlRefBuffSize;

		

		ev_PT_load_vectors(Rpc, NULL);
 
		} // Restore site list

                
                LoadSyncRefs(pattern_lv);
	}
	
	//---> Update UOX !!! 
	//        APG not supported yet -- 
	//Type9_Enable = 0;

	return status;

}
	



// ***************************************************************************************
//     XS_DpmMicroInstObj class
// ***************************************************************************************


XS_DpmMicroInstObj::
XS_DpmMicroInstObj():
    XS_MicroInstObj(-1)
{
}

XS_DpmMicroInstObj::
XS_DpmMicroInstObj(int microid):
  XS_MicroInstObj(microid)  
{
}

XS_DpmMicroInstObj::
~XS_DpmMicroInstObj()
  
{
}


#define EVm_NUM_REPEAT          2047           /* Number of repeats is (2 to the 11th) - 1 */

void XS_DpmMicroInstObj::
ReadyRepeats ()
{
    // The algorithm is as follows:
    // 1) XNOR bit 0 and bit 2.  
    // 2) Left Shift 11 bit word
    // 3) Place the XNOR value in bit 10 of new word.  
    if (RptLookup == NULL) {
	RptLookup = new struct XS_DpmRepeatLookupT[EVm_NUM_REPEAT];
    	unsigned counter = 0;
	RptLookup[0].RandomValue = 0;
	RptLookup[0].ActualRepeat = 0;
	for (int ii = (EVm_NUM_REPEAT - 1); ii > 0; ii--) {
	 
	    // only want to shift 11 bits of the counter.
	    unsigned bit0 = counter & BIT_0;
	    unsigned bit2 = (counter & BIT_2) >> 2;
	    unsigned bit10 = ((~(bit0 ^ bit2)) << 10) & BIT_10;
	    counter >>= 1; // left shift the counter
	    counter = ((counter & 0x3FF) | bit10) & 0x7FF; // OR pieces to create new counter
	    
	    RptLookup[ii].RandomValue = counter;
	    RptLookup[counter].ActualRepeat = ii;
 	}
    }
}

int XS_DpmMicroInstObj::
GetRandomRepeat (int user_repeat)
{
    int ret_value = 0x7ff; // this is a magic value that indicates background vectors.
                           // background vectors will pass in 0x7ff, and it will faill
                           // the following if, so 0x7ff will be returned.
    if ((user_repeat >= 0) && (user_repeat < EVm_NUM_REPEAT)) {
	ReadyRepeats ();
	ret_value = RptLookup[user_repeat].RandomValue;
    }
    return ret_value;
}

int XS_DpmMicroInstObj::
GetActualRepeat (int random_repeat)
{
    int ret_value = 0x7ff; // this is a magic value that indicates background vectors.
                           // background vectors will pass in 0x7ff, and it will faill
                           // the following if, so 0x7ff will be returned.
    if ((random_repeat >= 0) && (random_repeat < EVm_NUM_REPEAT)) {
	ReadyRepeats ();
	ret_value = RptLookup[random_repeat].ActualRepeat + 1;
    }
    return ret_value;
}



extern int32 XS_load_vectors (void *parameter_ptr, fifo_ptr);
 
bool XS_DpmMicroInstObj::
LoadBlock (vector<XSmicro_instr_id> Ids,
	   int Pid, 
	   int Offset, 
	   const UTLInstrPatVarSupport& pattern_lv, 
	   EV_MemoryDescriptor* mem_desc, 
	   int data_ratio,
	   char *field_chars,
	   char *used_field_chars)
{
  boolean status = TRUE;

  if (UTL_DRIVER_MANAGER::NotInReset() == false) return FALSE;

  XS_MicroInstTable* micro_table = XS_MicroInstDataManager::Instance()->GetMicroInstTable(pattern_lv.GetID());
  if (micro_table == NULL) return false;

  /* For Vx6 mode, there are micro instructions every other cycle. So we have to half the
     number of vectors and process every other Id starting at zero. */

  UTLSrcPatVarSupport src_patlv = pattern_lv.GetSourcePatLV();
  UTLPatternSupport utlpat = src_patlv.GetParent();
  int send_pipeline = utlpat.GetPatternSendPipeline();
  int match_pipeline = utlpat.GetPatternMatchPipeline();

  if (!Ids.empty()) 
    {
      int add_on = Offset & 1;
      int round_up = (add_on) ? 0 : 1;
      int actual_num_vecs = (data_ratio == 2) ? (Ids.size() + round_up) >> 1 : Ids.size();
      int orig_start_offset = Offset + ((data_ratio == 2) ? add_on : 0);
      int actual_offset = orig_start_offset;
      int num_vecs_remaining = actual_num_vecs;

      int num_loops = (actual_num_vecs-1)/EV_VECTOR_BLOCK_SIZE +1;
      int block_size = 0;

      XS_PatternLV * xspatlv = XS_PatternLVManager::Instance()->GetPatternLV(GetId());
      // UDIG HELP need to modify for new syncref mapping
      VInt2dArray* resolved_syncrefs = NULL;
      int* resolved_refs = NULL;
      int32 tr_resource = -1;

      for (int loop_count = 0; loop_count < num_loops; loop_count++)
	{
	  int32 local_flags = 0;
	  int block_offset = loop_count * EV_VECTOR_BLOCK_SIZE;
	  if (loop_count > 0)
	    {
	      // check to see if we are in the middle of a scan chain, this will be true if the previous
	      // vector is an shd and the first vector if this group is is an shd.
	      XSmicro_instr_id first_vecId = Ids[block_offset];
	      XSmicro_instr_id prev_vecId = Ids[block_offset-1];
	      if (first_vecId.id.inst_id == XS_MICRO_ID_SHD && prev_vecId.id.inst_id == XS_MICRO_ID_SHD)
		local_flags |= evP_InScanChain;
	    }

	  block_size = EV_VECTOR_BLOCK_SIZE;
	  if (num_vecs_remaining < EV_VECTOR_BLOCK_SIZE)
	    block_size = num_vecs_remaining;
	  
	  actual_offset = orig_start_offset + (block_offset * ((data_ratio == 2) ? 2 : 1));
	  
	  int16 InstBuff[EV_VECTOR_BLOCK_SIZE];
	  char TrigBuff[EV_VECTOR_BLOCK_SIZE];
	  memset (TrigBuff, (char) 0, sizeof (TrigBuff));
	  memset (InstBuff, (char) 0, sizeof (InstBuff));
	  
	  for (int vec = 0; vec < block_size; vec++) 
	    {
	      XSmicro_instr_id OneId = (data_ratio == 2) ? Ids[((vec+block_offset) << 1) + add_on] : Ids[vec + block_offset];
	      /*
	       * DPM micro instruction consists of either SHD or RPT. Anything else is the TR instruction.
	       */
	      if (OneId.id.inst_id < XS_MICRO_ID_LAST) 
		{
		    XSPatternMicroInstrData* micro_data = (XSPatternMicroInstrData*)micro_table->GetMicroInstData(OneId.id.inst_id);
		  int16 rpt = OneId.id.repeat_count;
		  if (micro_data != NULL) 
		    {
		      if (((micro_data->GetInstr() & EVi_TYPE1_INSTR_MASK) == EVi_VX6_RPT) && (rpt > 1)) 
			{
			  InstBuff[vec] = GetRandomRepeat (rpt - 1);
			}
		      else if (((micro_data->GetInstr() & EVi_TYPE1_INSTR_MASK) == EVi_VX6_DPM_SHD) && (rpt > 0)) 
			{
			  InstBuff[vec] = GetRandomRepeat (rpt - 1) | 0x8000;
			  local_flags |= evP_ScanBlock;
			} 
		      else 
			{
			  InstBuff[vec] = 0;
			}
		      // if no hardware support for TR then give error.
		      // Still pass down the data to the tpa.
		      if ((micro_data->GetType3Instrs() & EVi_VX6_DPMTRIG) && (tr_resource < 0)) {
			  char buff1[BUFSIZ];
			  char buff2[BUFSIZ];
			  char buff3[BUFSIZ];
			  sprintf (buff1, "Pattern %s contains TR micro instructions at vector %d with insufficient hardware.\n",
				   EV_NS((const char*)src_patlv.GetName().c_str()), vec);
			  sprintf (buff2, "This segment needs %d digital boards to support TR instructions.\n",
				   EVST_TRTrigBrd + 1);
			  sprintf (buff3, "TR instructions will not be loaded in the hardware.\n");
			  tr_error_handler (ERR_ADVISORY, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, __FILE__, __LINE__, buff1, buff2, buff3); 
		      }
		      /* Program TR micro instruction, data 0 otherwise */
		      TrigBuff[vec] = ((micro_data->GetType3Instrs() & EVi_VX6_DPMTRIG) ? 1 : 0);
		      TrigBuff[vec] |= ((micro_data->GetType3Instrs() & EVi_VX6_DPMSLOG) ? 8 : 0);
		      if (data_ratio == 2) {
			  TrigBuff[vec] |= (micro_data->GetType3Instrs() & EVi_VX6_DPMTRIG_ON_ODD) ? 0x10 : 0;	// Odd  cycle uses the upper 4 bits (Bit 7-4)
		      	  TrigBuff[vec] |= (micro_data->GetType3Instrs() & EVi_VX6_DPMSLOG_ON_ODD) ? 0x80 : 0;	// Odd  cycle uses the upper 4 bits (Bit 7-4)
		      }
		    } 
		  else 
		    {
		      InstBuff[vec] = 0;
		      status = FALSE;
		    }
		} 
	      else 
		{
		  InstBuff[vec] = 0;     /* NOP micro instruction */
		  int16 rpt = OneId.id.repeat_count;
		  if ((OneId.id.inst_id == XS_MICRO_ID_RPT ||
		       OneId.id.inst_id == XS_MICRO_ID_RPT_DPM ||
		       OneId.id.inst_id == XS_MICRO_ID_RPT_MATCH) && rpt > 1) {
		    if (rpt == EVp_DPMOS_INSTR)
			InstBuff[vec] = rpt;	/* Special instruction for background vector */
		    else {
		      if (OneId.id.inst_id == XS_MICRO_ID_RPT_DPM)
			rpt = send_pipeline;
		      else if (OneId.id.inst_id == XS_MICRO_ID_RPT_MATCH)
			rpt = match_pipeline;

			InstBuff[vec] = GetRandomRepeat (rpt - 1);	/* RPT micro instruction */
		    }
		  }
		  else 
		    if (OneId.id.inst_id == XS_MICRO_ID_SHD && rpt > 0) 
		      {
			local_flags |= evP_ScanBlock;
			InstBuff[vec] = GetRandomRepeat (rpt - 1);
			InstBuff[vec] |= 0x8000;	/* SHD micro instruction */
			/* This bit position in recognized by file ev_pt_load.cxx
			 * in function ev_pt_load_uinst (). Changing the position
			 * of this bit requires a similar update down there.
			 */
		      }
		}
	    }

	  int IBuffSize = block_size * sizeof (int16);
	  int TBuffSize = block_size * sizeof (char);
	  int trans_num;
	  struct ev_pattern_levels_rpc *Rpc = (struct ev_pattern_levels_rpc *) alloca(sizeof(struct ev_pattern_levels_rpc) + IBuffSize + TBuffSize);
	  Rpc -> data_type = evP_UINST_DATA_PACKET;	/* stuff RPC header */
	  Rpc -> pid = Pid;
	  Rpc -> offset = actual_offset;
	  Rpc -> num_vecs = block_size;
	  Rpc -> size = IBuffSize + TBuffSize;
	  Rpc -> num_pins = 0;
	  Rpc -> VSegmentId = pattern_lv.GetDomainId ();
	  Rpc -> flags = local_flags;
	  Rpc -> exec_mode = data_ratio;
	  Rpc -> tr_resource = tr_resource;
	  Rpc -> x_Pgid = Rpc -> y_Pgid = Rpc -> d_Pgid = Rpc -> e_Pgid = EV_Pgid::NIL;	/* Initialize the Pgid's to NULL */
	  memcpy (((char *) Rpc) + sizeof (struct ev_pattern_levels_rpc), (char *) InstBuff, IBuffSize);
	  memcpy (((char *) Rpc) + sizeof (struct ev_pattern_levels_rpc) + IBuffSize, (char *) TrigBuff, TBuffSize);

	  XS_load_vectors(Rpc, NULL);

	  num_vecs_remaining -= block_size;
	}
    }
  return status;
}
