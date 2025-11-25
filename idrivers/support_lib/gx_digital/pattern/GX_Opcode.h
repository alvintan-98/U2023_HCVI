#pragma once
#include <string>
#include "dev/UTLPatternSupport.h"  // Needed for UTL_MICRO_REF_JMP, UTL_MICRO_REF_JSR

#define GX_SendPipeline  192
#define GX_MatchPipeline 165

class GX_RPTiVecInfo {
 public:
    GX_RPTiVecInfo(): vecLocation(0xFFFFFFFF), vecUsage(0) {}
    GX_RPTiVecInfo(unsigned int vecLoc, int usage): vecLocation(vecLoc), vecUsage(usage) { }
    unsigned int getVecLocation() const {return vecLocation; }
    int getVecUsage() const { return vecUsage; }
    void incVecUsage (int usage = 1) { vecUsage += usage; }
    void decVecUsage (int usage = 1) { vecUsage -= usage; }
    void setVecLocation(unsigned int loc) { vecLocation = loc; }
 private:
    unsigned int vecLocation;
    int          vecUsage;
};


namespace GX_OPCODE
{
    enum OPCODE_INSTR_FIELDS_MAX
    {
        TIME_SET_MAX               	= 1 << 8,   // 8 bits
        PAT_SRC_SEL_MAX            	= 1 << 8,   // 8 bits
        DSP_CTRL_MAX               	= 1 << 2,   // 2 bits
        RSP_CTRL_MAX               	= 1 << 2,   // 2 bits
        FAIL_CNT_MAX              	= 1 << 4,   // 4 bits
        SCOPE_TRIGGER_MAX          	= 1,     // 1 bit
        TSU_ARM_MAX               	= 1,     // 1 bit
        FREQ_MEAS_TRIGGER_MAX      	= 1,     // 1 bit
        OPERAND_MAX                	= 1 << 20,  // 20 bits
        OPCODE_MAX                 	= 1 << 5,   // 5 bits
        CONDITION_MAX             	= 1 << 3,   // 3 bits
        DATA_CAP_CTRL_MAX         	= 1 << 2,   // 2 bits
        HIST_CAP_CTRL_MAX         	= 1 << 2,   // 2 bits

        OPERAND_12_BIT_MAX			= 0xFFF,
        OPERAND_20_BIT_MAX			= 0xFFFFF,
        OPERAND_31_BIT_MAX			= 0x7FFFFFFF,
        OPERAND_32_BIT_MAX			= 0xFFFFFFFF,

        LOOP_HIGH_COUNT_STRAT_BIT	= 20
    };

    enum OPCODE_INSTR_START_BIT_START_BIT_MASK
    {
        TIME_SET_START_BIT_MASK             = 0,    // bit[7:0]
        PAT_SRC_SEL_START_BIT_MASK          = 8,    // bit[15:8]
        DSP_CTRL_START_BIT_MASK             = 16,   // bit[17:16]
        RSP_CTRL_START_BIT_MASK             = 18,   // bit[19:18]
        RSVD0_START_BIT_MASK                = 20,   // bit[21:20]
        FAIL_CNT_START_BIT_MASK             = 22,   // bit[25:22]
        SCOPE_TRIGGER_START_BIT_MASK        = 26,   // bit[26]
        TSU_ARM_START_BIT_MASK              = 27,   // bit[27]
        FREQ_MEAS_TRIGGER_START_BIT_MASK    = 28,   // bit[28]
        RSVD1_START_BIT_MASK                = 29,   // bit[31:29]
        OPERAND_START_BIT_MASK              = 32,   // bit[51:32]
        OPCODE_START_BIT_MASK               = 52,   // bit[56:52]
        CONDITION_START_BIT_MASK            = 57,   // bit[59:57]
        DATA_CAP_CTRL_START_BIT_MASK        = 60,   // bit[61:60]
        HIST_CAP_CTRL_START_BIT_MASK        = 62,   // bit[63:62]
        END_START_BIT_MASK                  = 64,
        MSB_BIT_MASK                        = 32
    };

    // PVG Opcodes.
    enum Opcode
    {
        Inc                 = 0x00,
        CondIndirRpt        = 0x01,
        CondRpt             = 0x02,
        Halt                = 0x05,
        HaltFail            = 0x06,
        CondSetFlag         = 0x07,
        CondClearFlag       = 0x08,
        CondTrigger         = 0x09,
        CondJump            = 0x0A,
        JumpKA              = 0x0B,
        FrameLoopStart      = 0x0C, // does not support conditional execution
        CondLoopEnd         = 0x0D,

        CondJSR             = 0x11,
        CondJSRI            = 0x12, // Jump subroutine indirect
        CondJSRM            = 0x13, //  Jump subroutine MSPG
        Return              = 0x14,
        Select              = 0x15,
        Eval                = 0x16,
        OpcodeExit          = 0x17,
	FrameLoopHead       = 0xE,
	UseqFrame           = 0xF,

    };

    enum GXMtdType {
	GX_SingleTimeDomain = 0,
	GX_MultiTimeDomain = 1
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
        MspgBsy             = 0x6,
        CondEval            = 0x7,

        CondOpcodeExit      = 0x8
    };

    typedef struct LookupTable {
            unsigned int id;
            std::string str;
    } LookupTable;

    namespace DSPG_CONTROL {
		enum DspgControl
		{
			NOP,
			NEXT,
			LOOP_EXIT,
			RESERVED
		};
    }
    namespace RSPG_CONTROL {
		enum RspgControl
		{
			NOP,
			NEXT,
			LOOP_EXIT,
			RESERVED
		};
    }
    namespace DATA_CAPTURE_CONTROL {
		enum DataCaptureControl
		{
			NOP,
			CAPTURE_THIS_CYCLE,
			CAPTURE_OFF,
			CAPTURE_THIS_AND_FOLLOWING
		};
    }

    namespace MSPG_SOT {
    	enum MSPG_SOT_ENUM
    	{
    		MAX_MSPG_SOT_ENTRY = 128
    	};
    }

    namespace PVPG_VECTOR_CACHE {
		enum PVPG_VECTOR_CACHE_ENUM
		{
			VECTOR_CACHE_BLOCK_SIZE = 128,	// 128 vectors for each vecrtor cache block
			NUM_JUMP_JSRI_TGT_CACHE_BLOCK = 32,	// number of cache blocks for JUMP/JSRI target cache section.
												// Physically there is 36 cache blocks. But for safety reason,
												// there are only 32 allowed for use

			NUM_JUMP_TGT_CACHE_BLOCK = 1,
			NUM_JSRI_TGT_CACHE_BLOCK = 2,

			MAX_NESTED_LOOP = 8,
			MAX_NESTED_JSR = 4,

			MSPG_MS_RAM_SIZE = 1024,

			VECTOR_LOAD_BOUNDARY = 8,

			MAX_RPTi_RAM_SIZE = 1024
		};
    }

    namespace SEQ_STAT_FLG {
	    enum SEQ_STAT_FLG_ENUM
	    {
	        SEQ_STAT_FLG_MATCH      = 0x001,
	        SEQ_STAT_FLG_TC		= 0x004,
	        SEQ_STAT_FLG_IFAIL	= 0x008,
	        SEQ_STAT_FLG_CPU	= 0x010,
	        SEQ_STAT_FLG_F1		= 0x020,
	        SEQ_STAT_FLG_F2		= 0x040,
	        SEQ_STAT_FLG_F3		= 0x080,
	        SEQ_STAT_FLG_SEQF	= 0x100,
	        SEQ_STAT_FLG_FRM_START	= 0x200,
		SEQ_STAT_FLG_DEADDUT    = 0x800,
	    };
	    enum SEQ_STAT_FLG_BIT_ENUM
	    {
	        SEQ_STAT_FLG_MATCH_BIT     = 0,
	        SEQ_STAT_FLG_TC_BIT	   = 2,
	        SEQ_STAT_FLG_IFAIL_BIT	   = 3,
	        SEQ_STAT_FLG_CPU_BIT	   = 4,
	        SEQ_STAT_FLG_F1_BIT	   = 5,
	        SEQ_STAT_FLG_F2_BIT	   = 6,
	        SEQ_STAT_FLG_F3_BIT	   = 7,
	        SEQ_STAT_FLG_SEQF_BIT	   = 8,
	        SEQ_STAT_FLG_FRM_START_BIT = 9,
	        SEQ_STAT_FLG_MBSY_BIT	   = 10,
	    };
    }
}

namespace GX_STGPAT {
	namespace COMPRESSED_VECTR_LOAD_ENUM {
		const unsigned int COMPRESSED_DATA_PACKET_WIDTH	= 32;
		const unsigned int COMPRESSED_VLD_FRAME_HEADER 	= 0xDC0DE;
		const unsigned int SIGNAL_ID_LEN					= 12;
		const unsigned int CRC8_POLYNOMIAL 				= 0x1D5;
		const uint64_t CRC32_POLYNOMIAL 				= 0x104C11DB7ULL;
	}

    enum VLD_STREAM_KEYWORD {
        PAR_STRM_KW = 0x1,	// parallel vector stream
        END_STRM_KW = 0xE,	// End of packet
        DSPL_STRM_KW = 0x2,	// Serial LSB first stream
        DSPM_STRM_KW = 0x3,	// Serial MSB first stream
        DSPAR_STRM_KW = 0x4,	// Parallel data word for DSP
        SCAN_STRM_KW = 0x5,	// Serial SCAN stream
        OPC_STRM_KW = 0x6,	// Opcode stream
        IOS_STRM_KW = 0x7,	// IO control set (Tornado)
        MSPG_STRM_KW = 0x8,	// MSPG segment type
        MODI_STRM_KW = 0x9,	// Modification Stream for opcode/parameter fields
    };

    namespace VLD_STREAM_UNCOMPRESSED_PV_ENUM {
        const unsigned int PAR_SHIFT = 28;
        const unsigned int SIG_ID_SHIFT = 16;
        const unsigned int END_SHIFT = 28;
        const unsigned int MAX_VEC_LEN = 0x2FFF;
    }

    namespace OPC_LOAD_ENUM {
        const unsigned int NUM_WORD_OPC_DATA_BUF = 0x4004;  // (8K * 2 + 4) : 8K vector block we will have 8K microinstructions, 64-bit (2 words) for each instruction
        const unsigned int NUM_WORD_MODI_OPC_DATA_BUF = 0xA004; // (8K * 5 + 4) : VecAddr, WriteEnLsb, WriteEnMsb, OPCLsb and OPCMsb for each vector micro change
    }

    namespace GWID_DAT_ENUM {
		const unsigned int PAR_MAX_GWID = 4096;
		const unsigned int SCAN_MAX_GWID = 256 * 4; // 256 x 8 for 4-cell ID
		const unsigned int NUM_PAT_DATA_PER_ENTRY = 8;
		const unsigned int NUM_SCAN_DATA_PER_ENTRY = 16;
        const unsigned int NUM_BIT_PER_GWID_PER_VEC = 4;   // 4-bit per vector GWID
        const unsigned int NUM_BIT_SCAN_PER_GWID_PER_VEC = 2;   // 2-bit per vector GWID
        const unsigned int MAX_SCAN_GWID_ENTRY = 256;
        const unsigned int NUM_SCAN_VEC_PER_GWID = 4;
        const unsigned int NUM_SCAN_GWID_LOAD_ADDR = MAX_SCAN_GWID_ENTRY / NUM_SCAN_VEC_PER_GWID;
    }

    namespace PAT_SEL_ENUM {
		const unsigned int MAX_PAT_SEL = 256;
    }

    namespace RPTI_MEM_ENUM {
		const unsigned int MAX_RPTI = 1024;
    }

    namespace PAT_SEL_ENUM {
    	const unsigned int ABC_PVPG = 0;
    	const unsigned int A_DSPG_BC_PVPG = 1;
    	const unsigned int A_RSPG_BC_PVPG = 2;
    	const unsigned int AB_DSPG_C_PVPG = 3;
    	const unsigned int DEFAULT = ABC_PVPG;
    }

    namespace LABEL_TYPE_ENUM
    {
        const unsigned int JMP_TYPE = UTL_MICRO_REF_JMP;
    	const unsigned int SUBR_TYPE = UTL_MICRO_REF_JSR;
    	const unsigned int MSPG_TYPE = UTL_MICRO_REF_JSR+1;
        const unsigned int REGULAR_TYPE = MSPG_TYPE + 1;
    };

    namespace STGPAT_LIMIT_ENUM
    {
    	const unsigned int DSP_MIN_CYCLE = GX_SendPipeline;
    	const unsigned int RSP_MIN_CYCLE = 2;
    };

    namespace STGPAT_DATA_MASK_ENUM
    {
    	const unsigned int PAR_DATA_MASK = 0x7;
    	const unsigned int SCAN_DATA_MASK = 0x3;	// STGPAT defines both ScanIn and ScanOut using 2-bit data
    											// internally although 1-bit for ScanIn and 2-bit for ScanOut data are in pattern.
    };

    namespace STGPAT_DCMP_CSR_MODE_ENUM
    {
    	const unsigned int PAR_MODE = 0x0;
    	const unsigned int SCAN_MODE = 0x1;
    }

    namespace STGPAT_CH_SLICE_SODIMM_ENUM
    {
    	const unsigned int PAR_SIZE_PER_CH_SLICE = 64;	// in 32-bit
        const unsigned int PAR_DATA_SIZE_PER_CH_SLICE = 48;  // in 32-bit
    	const unsigned int PAR_NUM_VEC_PER_CH_SLICE = 8;
    	const unsigned int SCAN_BIT_SIZE_PER_SEG_PER_CH = 256;
    	const unsigned int SCAN_SIZE_PER_SEG_PER_CH = 8;	// in 32-bit
    	const unsigned int OPCODE_SIZE_PER_VEC = 2; // in 32-bit
    }

    const uint64_t GX1_MEMORY_SIZE =  0x08000000; // 4G bytes physical memory = 1G words of 32-bits = 128M vectors

    namespace LOAD_MODULO_ENUM {
    	const unsigned int PARALLEL_PATTERN_LOAD_MODULO = 8;  // Parallel Pattern allocations must start on a modulo-8 vector boundary
    	const unsigned int SCAN_PATTERN_LOAD_MODULO = 8;      // Scan Pattern allocations must start on a modulo-8 vector boundary
    	const unsigned int SOT_LOAD_MODULO  = 1;              // Parallel and Scan Segment Order Tables must be aligned on a modulo-1 vector boundary
    }

    namespace PAT_DATA_MASK_ENUM {
    	const unsigned int PAR_DATA_MASK = 0x7;	// 3-bit data
    	const unsigned int SCAN_DATA_MASK = 0x3;	// 2-bit data
    }

    const unsigned int MAX_GX_LOOP_COUNT = 0x7FFFFFFF;
    const unsigned int MIN_GX_LOOP_COUNT = 2;

    const unsigned int MAX_GX_20_BIT_COUNT = 0x000FFFFF;
    const unsigned int MAX_GX_RPT_COUNT = 0x7FFFFFFF;
    const unsigned int MIN_GX_RPT_COUNT = 1;

    const unsigned int MAX_GX_KAP_VEC_COUNT = 128;
    const unsigned int MIN_GX_KAP_VEC_COUNT = 4;
    const unsigned int MIN_GX_KAP_CYCLE_COUNT = 4;

    const unsigned int MIN_GX_TOTAL_SCAN_LEN_PER_PATTERN = 128;

    const unsigned int MIN_GX_MSPG_SUB_VEC = 3;

    const unsigned int OPERAND_MASK     = 0x000FFFFF;
    const unsigned int OPCODE_MASK      =  0x01F00000;
    const unsigned int OPCODE_SHIFT_BIT = 20;
    const unsigned int COND_MASK        =  0x0E000000;
    const unsigned int COND_SHIFT_BIT = 25;

    const unsigned int RPTI_VALUE_MASK          = 0x000003FF;
    const unsigned int RPTI_MAX_COUNT           = 0x00000400;
    const unsigned int RPTI_MAX_HW_RPT_VALUE    = 0xFFFFFFFE;

    const unsigned int WORD_SIZE = 32;

    const unsigned int UNCOMP_NUM_PAR_VEC_PER_WORD = 8;
    const unsigned int UNCOMP_SCAN_TO_PAR_BIT_RATIO = 2;
    const unsigned int NUM_SCAN_VEC_PER_VEC_DATA = 4;	// 4 scan vectors compressed to a single int16

    const unsigned int SEQ_INSTR_LEN = 64;

    const unsigned int VLD_STREAM_VEC_LEN = 0xFFFF;
}
