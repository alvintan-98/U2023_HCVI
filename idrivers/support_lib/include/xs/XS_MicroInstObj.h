//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_MicroInstObj.hxx
// Created: Aug 21, 1997
// Description:
//

#pragma once

#ifndef XS_MICRO_INST_OBJ_H
#define XS_MICRO_INST_OBJ_H

#include "support_lib/xs_pattern_translator/XS_MicroInstDef.h"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"

class EV_MemoryDescriptor;

#define EVi_TYPE1_INSTR_MASK    0x00000FFF

#define EVi_VX6_CPM_RPT_INST 0x00000008
#define EVi_VX6_CPM_RPTP_INST 0x00000018
#define APG_INVALID 0x00  // set to NOP.


struct VX6_CPMMicroType1Data {
	unsigned32 inst;
	unsigned16 data;
};

static struct VX6_CPMMicroType1Data VX6_CPMMicroType1Bits[] = {
	{0x00000000, 0x0000},	       /* EVi_VX6_NOP */
	{EVi_VX6_CPM_RPT_INST, 0x0000},	       /* EVi_VX6_CPM_RPT */
	{0x00000001, 0x0000},	       /* EVi_VX6_CPM_COND */
	{0x00002006, 0x0000},	       /* EVi_VX6_CPM_JSR */
	{0x00000006, 0x0000},	       /* EVi_VX6_CPM_CJSR */
	{0x00002004, 0x0000},	       /* EVi_VX6_CPM_JMP */
	{0x00000004, 0x0000},	       /* EVi_VX6_CPM_CJMP */
	{0x00000104, 0x0000},	       /* EVi_VX6_CPM_ENDL1 */
	{0x00000204, 0x0000},	       /* EVi_VX6_CPM_ENDL2 */
	{0x00000404, 0x0000},	       /* EVi_VX6_CPM_ENDL3 */
	{0x00000804, 0x0000},	       /* EVi_VX6_CPM_ENDL4 */
	{0x00003000, 0x0000},	       /* EVi_VX6_CPM_RET */
	{0x00001000, 0x0000},	       /* EVi_VX6_CPM_CRET */
	{0x00003006, 0x0000},	       /* EVi_VX6_CPM_JSRI */
	{0x00001006, 0x0000},	       /* EVi_VX6_CPM_CJSRI */
	{EVi_VX6_CPM_RPTP_INST, 0x0000},	       /* EVi_VX6_CPM_RPTP */
	{0x00000020, 0x0000},	       /* EVi_VX6_CPM_FLAG */
	{0x00000040, 0x0000},	       /* EVi_VX6_CPM_MODE */
	{0x00000180, 0x0000},	       /* EVi_VX6_CPM_LC1 */
	{0x00000280, 0x0000},	       /* EVi_VX6_CPM_LC2 */
	{0x00000480, 0x0000},	       /* EVi_VX6_CPM_LC3 */
	{0x00000880, 0x0000},	       /* EVi_VX6_CPM_LC4 */
	{0x00000180, 0x0000},	       /* EVi_VX6_CPM_LCR1, same bit code as LC1, but must set IGTSMD via low speed */
	{0x00000280, 0x0000},	       /* EVi_VX6_CPM_LCR2 */
	{0x00000480, 0x0000},	       /* EVi_VX6_CPM_LCR3 */
	{0x00000880, 0x0000},	       /* EVi_VX6_CPM_LCR4 */
	{0x00000040, 0x8000},	       /* EVi_VX6_CPM_STOP */
	{0x00000040, 0xC000},	       /* EVi_VX6_CPM_STOPFAIL */
	{0x00000000, 0x0000},          /* EVi_VX6_CPM_MEMLOG */
};

struct VX6_CPMMicroType2Data {
	unsigned32 inst;
	unsigned32 ins_data;
};


static struct VX6_CPMMicroType2Data VX6_CPMMicroType2Bits[] = {
	{EVi_VX6_DC1,                0x00000100},
	{EVi_VX6_DC2,                0x00000200},
	{EVi_VX6_DC3,                0x00000400},
	{EVi_VX6_DC4,                0x00000800},
	{EVi_VX6_FAIL_ENABLED,       0x00000040},   // this instruction is not really type2 is a  Mode instruction translated from FAIL_ON
	{EVi_VX6_FAIL_DISABLED,      0x00000040},   // this instruction is not really type2 is a  Mode instruction translated from FAIL_OFF
	{EVi_VX6_TEST_COUNT_ENABLE,  0x00000040},   // this instruction is not really type2 is a  Mode instruction translated from TC_ON
	{EVi_VX6_TEST_COUNT_DISABLE, 0x00000040},   // this instruction is not really type2 is a  Mode instruction translated from TC_OFF
	{EVi_VX6_FLAG,               0x00000020},   // this instruction is not really type2 is a  Mode instruction translated from SetFlag, ResetFlag
};


struct VX6_CPMMicroType3Data {
	unsigned32 inst;
	unsigned32 ins_data;
};


static struct VX6_CPMMicroType3Data VX6_CPMMicroType3Bits[] = {
	{EVi_VX6_LDA, 		0x80000000},
	{EVi_VX6_SDP, 		0x40000000},
	{EVi_VX6_LLA, 		0x20000000},
	{EVi_VX6_CPMTRIG, 	EVi_VX6_CPMTRIG_uCode},
	{EVi_VX6_SELECT,   	0x20000000},		// DSP Send 3GL+ INIT uinst to set DPM address
	{EVi_VX6_LADDR,         0x08000000},
        {EVi_VX6_LCNTR,         0x09000000},
	{EVi_VX6_CADDR,         0x0A000000},
	{EVi_VX6_CCNTR,         0x0B000000}
};

struct VX6_CPMMicroType5Data {
	char inst;
};

static struct VX6_CPMMicroType5Data VX6_CPMMicroFLOGBits[] = {
	{APG_INVALID},	/* Do not program TPA     */
	{0x01}		/* Bit for CTCCON Next Instruction  */
};





// ***************************************************************************************
//     XS_MicroInstObj class
// ***************************************************************************************

class XS_MicroInstObj {
  public:
    XS_MicroInstObj();
    XS_MicroInstObj(int microid);
    virtual ~XS_MicroInstObj() = 0;

    virtual bool LoadBlock (std::vector<XSmicro_instr_id> Ids,
			    int Pid, 
			    int Offset, 
			    const UTLInstrPatVarSupport& patlv, 
			    EV_MemoryDescriptor* mem_desc = NULL, 
			    int data_ratio = 1,
			    //MicroInstParser::FieldCharType *field_chars = NULL, 
			    char *field_chars = NULL, 
			    char *used_field_chars = NULL) = 0;

	
    // -----------------------------------------------------------------------------
    // This method adds a the localids which correspond to the bits parsed for
    // instructions which use ids to represent reference names (TriggerRef, DspControlRef)
    // The localids are added to the loadbits array at the specified index. If the
    // instruction contains an localid greater than 30, multiple entries will be 
    // added to the loadbits array. The first entry will have bit 31 set and bits
    // 0-29 will contain the number of extra words needed to represent the localids.
    // If the set_init_bit parameter is TRUE, bit 30 will be set in the loadbits 
    // first word and the inputbits2 will also be used. The inputbits array contains
    // the globalids, inputbits2 is used only if set_init_bit is TRUE. The return 
    // will be 0 if there we no errors.
    // -----------------------------------------------------------------------------
    int AddRefInstr(int& inst_index,
		    VIntArray& loadbits,
		    VBitArray& inputbits);
  
    static inline unsigned32 EVm_VX6GetType1Inst (int type1_ins) { return VX6_CPMMicroType1Bits[(type1_ins & EVi_VX6_CPM_TYPE1_MASK)].inst; }
    static unsigned32 VX6GetType1Inst (int type1_ins) { return VX6_CPMMicroType1Bits[(type1_ins & EVi_VX6_CPM_TYPE1_MASK)].inst; }
    static inline unsigned16 EVm_VX6GetType1Data (int type1_ins) { return VX6_CPMMicroType1Bits[(type1_ins & EVi_VX6_CPM_TYPE1_MASK)].data; }
    static unsigned16 VX6GetType1Data (int type1_ins) { return VX6_CPMMicroType1Bits[(type1_ins & EVi_VX6_CPM_TYPE1_MASK)].data; }
    static unsigned16 VX6GetType2Data (int type2_ins) { return VX6_CPMMicroType2Bits[(type2_ins)].ins_data; }
    static unsigned32 EVm_VX6GetType2Inst (int type2_ins);
    static unsigned32 EVm_VX6GetType3Data (unsigned32 type3_ins);
    int16 EVm_VX6GetFLOGData (unsigned32 type2_ins);
    static unsigned genericToVx6InstType1(int type1_ins);
    static unsigned genericToVx6InstType2(int type2_ins);

    int GetId() const { return MicroInstId; }

  private:
    int MicroInstId;
};


// ***************************************************************************************
//     XS_CpmMicroInstObj class
// ***************************************************************************************

class XS_CpmMicroInstObj:public XS_MicroInstObj {
  public:
    XS_CpmMicroInstObj();
    XS_CpmMicroInstObj(int microid);
    ~XS_CpmMicroInstObj();

    bool LoadSyncRefs(const UTLInstrPatVarSupport& pattern_lv);

    virtual bool LoadBlock (std::vector<XSmicro_instr_id> Ids,
			    int Pid, 
			    int Offset, 
			    const UTLInstrPatVarSupport& patlv, 
			    EV_MemoryDescriptor* mem_desc = NULL, 
			    int data_ratio = 1,
			    //MicroInstParser::FieldCharType *field_chars = NULL, 
			    char *field_chars = NULL, 
			    char *used_field_chars = NULL);

};

// ***************************************************************************************
//     XS_DpmMicroInstObj class
// ***************************************************************************************

struct XS_DpmRepeatLookupT {
    unsigned16  RandomValue;                            /* Psuedo random value - forward lookup */
    unsigned16  ActualRepeat;                           /* User repeat value - reverse lookup */
};

class XS_DpmMicroInstObj:public XS_MicroInstObj {
  public:
    XS_DpmMicroInstObj();
    XS_DpmMicroInstObj(int microid);
    ~XS_DpmMicroInstObj();

    virtual bool LoadBlock (std::vector<XSmicro_instr_id> Ids,
			    int Pid, 
			    int Offset, 
			    const UTLInstrPatVarSupport& patlv, 
			    EV_MemoryDescriptor* mem_desc = NULL, 
			    int data_ratio = 1,
			    //MicroInstParser::FieldCharType *field_chars = NULL, 
			    char *field_chars = NULL, 
			    char *used_field_chars = NULL);

    static int GetRandomRepeat (int user_repeat);
    static int GetActualRepeat (int random_repeat);

  private:
    static struct XS_DpmRepeatLookupT *RptLookup;
    static void ReadyRepeats ();


};

// ***************************************************************************************
//     XS_MicroInstObjManager class
// ***************************************************************************************

class XS_MicroInstObjManager{
   public:
        ~XS_MicroInstObjManager();

        // returns singleton instance
        static XS_MicroInstObjManager * Instance(); 

        // get PatternExec instance for pId, or create one if necessary
        XS_MicroInstObj * GetMicroInstObj(unsigned int mId, UTLPatternContent pat_content);

        // clear out cached instruction class
        void ClearMicroInstObj(int mId);

   private:
        XS_MicroInstObjManager();

        static XS_MicroInstObjManager * m_instance;
        std::vector<XS_MicroInstObj*>  m_micro_instArray;
};
#endif
