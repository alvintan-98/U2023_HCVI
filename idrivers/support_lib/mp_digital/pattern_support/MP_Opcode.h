#pragma once
#include <string>

namespace MP_OPCODE
{
    enum OPCODE_INSTR_FIELDS_MAX
    {
        OPERAND_MAX                	= 1 << 20,  // 20 bits
        OPCODE_MAX                 	= 1 << 5,   // 5 bits
        CONDITION_MAX             	= 1 << 3,   // 3 bits
        DATA_CAP_CTRL_MAX         	= 1 << 2,   // 2 bits
        FAIL_CAP_CTRL_MAX         	= 1 << 2,   // 2 bits

        OPERAND_12_BIT_MAX			= 0xFFF,
        OPERAND_20_BIT_MAX			= 0xFFFFF,
        OPERAND_31_BIT_MAX			= 0x7FFFFFFF,
        OPERAND_32_BIT_MAX			= 0xFFFFFFFF,

        LOOP_HIGH_COUNT_STRAT_BIT	= 20
    };

    enum OPCODE_INSTR_START_BIT_START_BIT_MASK
    {
        OPERAND_START_BIT_MASK              = 0,    // bit[19:0]
        FAIL_CAP_CTRL_START_BIT_MASK        = 20,   // bit[23:22]
        DATA_CAP_CTRL_START_BIT_MASK        = 22,   // bit[23:22]
        OPCODE_START_BIT_MASK               = 24,   // bit[28:24]
        CONDITION_START_BIT_MASK            = 29,   // bit[31:29]
        MSB_BIT_MASK                        = 32
    };

    const unsigned int MAX_MP_LOOP_COUNT = 0x7FFFFFFF;
    const unsigned int MIN_MP_LOOP_COUNT = 2;

    const unsigned int MAX_MP_RPT_COUNT = 0x7FFFFFFF;
    const unsigned int MIN_MP_RPT_COUNT = 1;

    // MPT Opcodes.
    enum Opcode
    {
        Inc                 = 0x00,
        IndirRpt            = 0x01,
        Rpt                 = 0x02,
        ScanIndirRpt        = 0x03, 
        ScanRpt             = 0x04, 
        Halt                = 0x05,
        HaltFail            = 0x06,
        CondSetFlag         = 0x07,
        CondClearFlag       = 0x08,
        Trigger             = 0x09,
        Jump                = 0x0A, // may have a conditional part
        JumpKA              = 0x0B,
        FrameLoopStart1     = 0x0C, // does not support conditional execution
        CondLoopEnd1        = 0x0D, // operand == upper 12 bits of count
        FrameLoopStart2     = 0x0E, // does not support conditional execution
        CondLoopEnd2        = 0x0F, // operand is upper 12 bits of count
        SinglePassMatch     = 0x10,
        Align               = 0x17,  
        FrameLoopStart1MTD  = 0x11, // does not support conditional execution
        FrameLoopStart2MTD  = 0x12, // does not support conditional execution
	FrmHeadMTD          = 0x13  // start of frame used for cpu loop
    };


    enum MPMtdType {
	MP_SingleTimeDomain = 0,
	MP_MultiTimeDomain = 1
    };

    // PVPG Conditional Opcodes.
    enum CondOpcode
    {
        UnCond              = 0x0,
        CPUFlag             = 0x1,
        SeqF	            = 0x2,
        UserFlag1           = 0x3,
        UserFlag2           = 0x4,
        UserFlag3           = 0x5,
    };

    enum FCsetting
    {
        FC_NOP              = 0x0,
        FC_LOG_CYCLE        = 0x1,
        FC_LOG_OFF          = 0x2,
        FC_ON_CONTINUOUS    = 0x3, 
    };

    typedef struct LookupTable {
            unsigned int id;
            std::string str;
    } LookupTable;


/*
    namespace DSPG_CONTROL {
        enum DspgControl
        {
            NOP,
            NEXT,
            LOOP_EXIT,
            RESERVED
        };
     }
*/

    namespace DATA_CAPTURE_CONTROL {
		enum DataCaptureControl
		{
			NOP,
			CAPTURE_THIS_CYCLE,
			CAPTURE_OFF,
			CAPTURE_THIS_AND_FOLLOWING
		};
    }

    namespace PVPG_VECTOR_CACHE {
		enum PVPG_VECTOR_CACHE_ENUM
		{
			VECTOR_CACHE_BLOCK_SIZE = 128,	// 128 vectors for each vector cache block
  
         // 12 regular jump caches which are numbers 4-15, number 16 is for KA.
			NUM_JUMP_TGT_CACHE_MAX = 12,	// number of cache blocks for JUMP target cache section.

			NUM_JUMP_TGT_CACHE_OFFSET = 4,

			MAX_NESTED_LOOP = 2,

			VECTOR_LOAD_BOUNDARY = 8
		};
    }

    namespace SEQ_STAT_FLG {
	    enum SEQ_STAT_FLG_ENUM
	    {
	        SEQ_STAT_FLG_MATCH	= 0x001,  
	        SEQ_STAT_FLG_TC		= 0x004,
	        SEQ_STAT_FLG_IFAIL	= 0x008,
	        SEQ_STAT_FLG_CPU	= 0x010,
	        SEQ_STAT_FLG_F1		= 0x020,
	        SEQ_STAT_FLG_F2		= 0x040,
	        SEQ_STAT_FLG_F3		= 0x080,
	        SEQ_STAT_FLG_SEQF	= 0x100,
		SEQ_STAT_FLG_FRM_START  = 0x200
	    };
    }
}


