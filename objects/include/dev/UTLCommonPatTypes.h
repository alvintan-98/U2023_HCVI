/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <stdio.h>
#include <stdint.h>


/// @file 
/// @brief Defines enumerations shared between generic pattern objects and @ref ModelSupport APIs.
/// @ingroup ModelSupport
/// @par
/// This file contains pattern object related enumerations which are shared between the generic
/// pattern objects and Model Support API providing access to the pattern objects definition.

/// Translation Type enumeration used by @ref UTLPatternSupport model support object API.
enum UTL_TranslationType {
  LV_CompleteTranslation,  ///< Complete Pattern Translation required.
  LV_MicroInstrRpt,        ///< RPT Micro-Instruction was modified, added or removed.
  LV_MicroInstrOther,      ///< Non RPT Micro-Instruction was modified, added or removed.
  LV_PatternVecData,       ///< Vector Alias was modified.
  LV_LabelDelete,          ///< A label was removed from the pattern.
  LV_LabelAdd,             ///< A label was added to the pattern.
  LV_WFTidChange,          ///< A Waveform Reference was changed on a vector.
  LV_InsertVector,         ///< A Vector was inserted in the pattern.
  LV_DeleteVector,         ///< A Vector was removed from the pattern.  
  LV_ShiftPinData,         ///< The data vector data for a pin was shifed up or down.
  LV_DspRefChange,         ///< A Pin Reference was changed on a vector.
  LV_NoTranslation         ///< No Translation is required.
};


/// Pattern Content enumeration used by @ref UTLPatternType support object API.
enum UTLPatternContent {
    UTL_KAP_PAT =3,        ///< The pattern is a Keep Alive pattern.
    UTL_LOGIC_PAT =5,      ///< The pattern is a Logic pattern.
    UTL_SCAN_PAT=6,        ///< The pattern is a Scan pattern.
    UTL_USEQ_PAT=8,        ///< The pattern is a USEQ pattern.
    UTL_END_PATTERN_CONTENT_TYPES ///< Invalid pattern type.
};


//-----------------------------------------------------------------------------
// Pattern Source Selection Value Definition
//-----------------------------------------------------------------------------
/// Pattern Select enumeration used by @ref UTLPatSelectSupport support object API.
namespace UTL {
    enum PatSelField {
        PatSelPAT,                      ///< The data source is the parallel pattern.
        PatSelDSP,                      ///< The data source is the DSP send data.
        PatSelREG,                      ///< The data source is the Register send data
        PatSelSCANI,                    ///< The data source is the scan in data.
        PatSelSCANO,                    ///< The data source is the scan out data.
        PatSelAPG,                      ///< APG as data source.
        InvalidPatSel                   ///< Invalid data source.
    };
}



// ---------------------------------------------------------------------------
// UTL_ReferenceType enum - Pattern reference types
// ---------------------------------------------------------------------------
/// Pin Reference Type enumeration used by @ref UTLSrcPatVarSupport support object API.
enum UTL_ReferenceType {
    UTL_PAT_REF_DSPSend = 0,    ///< ReferenceType: DSP Send
    UTL_PAT_REF_RegSend = 1,    ///< ReferenceType: Reg Send
    UTL_PAT_REF_Capture = 2,    ///< ReferenceType: DSP Capture
    UTL_PAT_REF_Align = 3,      ///< ReferenceType: Align
    UTL_PAT_REF_ANY = 4,        ///< Used for support methods to info get any ref type in pattern
    UTL_PAT_REF_Invalid = 5,    ///< ReferenceType: Invalid
};

// -----------------------------------------------------------------------------------------------------------
//  Generic pattern compile defines
// -----------------------------------------------------------------------------------------------------------

/*
 * bit pattern for type1 instructions
 */
/// Generic Micro-Instruction bit enumeration used by @ref UTLPatternMicroInstrData support object API.
enum UTLGenericMicroInstr {
    UTL_GENERIC_NOP                    =   0x00000000, ///< NOP micro-instruction
    UTL_GENERIC_COND                   =   0x00000001, ///< COND micro-instruction
    UTL_GENERIC_JUMP_SUB               =   0x00000002, ///< JSR micro-instruction
    UTL_GENERIC_COND_JUMP_SUB          =   0x00000003, ///< CJSR micro-instruction
    UTL_GENERIC_JUMP                   =   0x00000004, ///< JMP micro-instruction
    UTL_GENERIC_COND_JUMP              =   0x00000005, ///< CJMP micro-instruction
    UTL_GENERIC_END_LOOPA              =   0x00000006, ///< ENDLOOPA micro-instruction
    UTL_GENERIC_END_LOOPB              =   0x00000007, ///< ENDLOOPB micro-instruction
    UTL_GENERIC_END_LOOPC              =   0x00000008, ///< ENDLOOPC micro-instruction
    UTL_GENERIC_END_LOOPD              =   0x00000009, ///< ENDLOOPD micro-instruction
    UTL_GENERIC_RET_SUB                =   0x0000000A, ///< RET micro-instruction
    UTL_GENERIC_REPEAT                 =   0x0000000B, ///< RPT micro-instruction
    UTL_GENERIC_START_LOOPA            =   0x0000000C, ///< LOOPA micro-instruction
    UTL_GENERIC_START_LOOPB            =   0x0000000D, ///< LOOPB micro-instruction
    UTL_GENERIC_START_LOOPC            =   0x0000000E, ///< LOOPC micro-instruction
    UTL_GENERIC_START_LOOPD            =   0x0000000F, ///< LOOPD micro-instruction
    UTL_GENERIC_MATCH_VECTOR           =   0x00000010, ///< MATCHVECTOR micro-instruction
    UTL_GENERIC_STOP_IDLE              =   0x00000013, ///< STOP_IDLE micro-instruction
    UTL_GENERIC_STOP_FAIL              =   0x00000014, ///< STOP_FAIL micro-instruction
    UTL_GENERIC_REPEAT_CPU             =   0x00000017, ///< RPT_CPU micro-instruction
    UTL_GENERIC_START_LOOP_CPU         =   0x00000018, ///< LOOP_CPU micro-instruction
    UTL_GENERIC_END_LOOP_CPU           =   0x00000019, ///< ENDLOOP_CPU micro-instruction
    UTL_GENERIC_COND_RET_SUB           =   0x0000001A, ///< CRET micro-instruction
    UTL_GENERIC_JUMP_SUB_INDIRECT      =   0x0000001B, ///< JSRI micro-instruction
    UTL_GENERIC_COND_JUMP_SUB_INDIRECT =   0x0000001C, ///< CJSRI micro-instruction
    UTL_GENERIC_LOAD_COUNTERA          =   0x0000001E, ///< LCA micro-instruction
    UTL_GENERIC_LOAD_COUNTERB          =   0x0000001F, ///< LCB micro-instruction
    UTL_GENERIC_LOAD_COUNTERC          =   0x00000020, ///< LCC micro-instruction
    UTL_GENERIC_LOAD_COUNTERD          =   0x00000021, ///< LCD micro-instruction
    UTL_GENERIC_END_CLOOPA             =   0x00000022, ///< CENDLOOPA micro-instruction 
    UTL_GENERIC_END_CLOOPB             =   0x00000023, ///< CENDLOOPB micro-instruction
    UTL_GENERIC_END_CLOOPC             =   0x00000024, ///< CENDLOOPC micro-instruction
    UTL_GENERIC_END_CLOOPD             =   0x00000025, ///< CENDLOOPD micro-instruction
    UTL_GENERIC_START_CLOOPA           =   0x00000026, ///< CLOOPA micro-instruction
    UTL_GENERIC_START_CLOOPB           =   0x00000027, ///< CLOOPB micro-instruction
    UTL_GENERIC_START_CLOOPC           =   0x00000028, ///< CLOOPC micro-instruction
    UTL_GENERIC_START_CLOOPD           =   0x00000029, ///< CLOOPD micro-instruction
    UTL_GENERIC_STOP_KEEP_ALIVE        =   0x0000002A, ///< STOP_KA micro-instruction
    UTL_GENERIC_SELECT                 =   0x0000002B, ///< SELECT micro-instruction
// the following micro instructions are introduced with Stinger (GX)
    UTL_GENERIC_START_LOOPE            =   0x0000002D, ///< LOOPE micro-instruction
    UTL_GENERIC_START_LOOPF            =   0x0000002E, ///< LOOPF micro-instruction
    UTL_GENERIC_START_LOOPG            =   0x0000002F, ///< LOOPG micro-instruction
    UTL_GENERIC_START_LOOPH            =   0x00000030, ///< LOOPH micro-instruction
    UTL_GENERIC_START_CLOOPE           =   0x00000031, ///< CLOOPE micro-instruction
    UTL_GENERIC_START_CLOOPF           =   0x00000032, ///< CLOOPF micro-instruction
    UTL_GENERIC_START_CLOOPG           =   0x00000033, ///< CLOOPG micro-instruction 
    UTL_GENERIC_START_CLOOPH           =   0x00000034, ///< CLOOPH micro-instruction 
    UTL_GENERIC_END_LOOPE              =   0x00000035, ///< ENDLOOPE micro-instruction
    UTL_GENERIC_END_LOOPF              =   0x00000036, ///< ENDLOOPF micro-instruction
    UTL_GENERIC_END_LOOPG              =   0x00000037, ///< ENDLOOPG micro-instruction
    UTL_GENERIC_END_LOOPH              =   0x00000038, ///< ENDLOOPH micro-instruction
    UTL_GENERIC_END_CLOOPE             =   0x00000039, ///< CENDLOOPE micro-instruction
    UTL_GENERIC_END_CLOOPF             =   0x0000003A, ///< CENDLOOPF micro-instruction
    UTL_GENERIC_END_CLOOPG             =   0x0000003B, ///< CENDLOOPG micro-instruction
    UTL_GENERIC_END_CLOOPH             =   0x0000003C, ///< CENDLOOPH micro-instruction
    UTL_GENERIC_USEQ                   =   0x0000003D, ///< USEQ micro-instruction
    UTL_GENERIC_USEQ_END               =   0x0000003E, ///< JSR micro-instruction
    UTL_GENERIC_USEQ_FAIL              =   0x0000003F, ///< JSR micro-instruction
// the following micro instruction is introduced for Tornado
    UTL_GENERIC_SINGLE_PASS_MATCH      =   0x00000040, ///< SPMATCH micro-instruction
    UTL_GENERIC_ARM                    =   0x00000041, ///< ARM micro-instruction
// bit patterns for type2 instructions
    UTL_GENERIC_DCA                     = 0x00000100, ///< CA-- micro-instruction
    UTL_GENERIC_DCB                     = 0x00000200, ///< CB-- micro-instruction
    UTL_GENERIC_DCC                     = 0x00000400, ///< CC-- micro-instruction
    UTL_GENERIC_DCD                     = 0x00000800, ///< CD-- micro-instruction
    UTL_GENERIC_FAIL_ENABLED            = 0x00010000, ///< FAIL_ON micro-instruction
    UTL_GENERIC_FAIL_DISABLED           = 0x00020000, ///< FAIL_OFF micro-instruction
    UTL_GENERIC_TEST_COUNT_ENABLE       = 0x00040000, ///< TC_ON micro-instruction
    UTL_GENERIC_TEST_COUNT_DISABLE      = 0x00080000, ///< TC_OFF micro-instruction
    UTL_GENERIC_FLAG                    = 0x00100000, ///< FLAG micro-instruction
    UTL_GENERIC_RESET_FLAG              = 0x00200000, ///< RESETFLAG micro-instruction
    UTL_GENERIC_FAIL_SEQF               = 0x00400000, ///< FAIL_SEQF micro-instruction
    UTL_GENERIC_WAIT_USEQ               = 0x00800000, ///< USEQ_WAIT micro-instruction
};

/// @cond DoNotProcess
#define UTL_GENERIC_TYPE1_MASK          0x0000007F
#define UTL_GENERIC_TYPE2_MASK          0x00FFFF00
/// @endcond

/*
 * bit pattern for type4 instructions
 */

/// Pin Reference instructions bit enumeration used by @ref UTLPatternMicroInstrData support object API.
enum UTLPinReferenceInstrs {
    UTL_GENERIC_RESYNC =  0x00000020, ///< RESYNC instruction
    UTL_GENERIC_TRIG   =  0x00000010, ///< TRIG instruction
    UTL_GENERIC_START  =  0x00000200, ///< START instruction
    UTL_GENERIC_NEXT   =  0x00000400, ///< NEXT instruction
    UTL_GENERIC_HOLD   =  0x00000800, ///< HOLD instruction
    UTL_GENERIC_ALIGN  =  0x00001000, ///< ALIGN instruction
};

/*
 * bit pattern for conditions
*/

/// Conditions for COND mico instructions. These are values returned by the GetOperand method of 
/// the  @ref UTLPatternMicroInstrData support object. Note: the GetOperand() method will only 
/// return these values if the Micro-Instruction is a COND instruction.
enum UTLMicroInstrConditions {
    UTL_COND_FAIL               = 0x40000002, ///< Fail condition
    UTL_COND_PASS               = 0x40000003, ///< pass condition
/// @cond DoNotProcess
    UTL_COND_NZCA               = 0x40000004,
    UTL_COND_NZCB               = 0x40000005,
    UTL_COND_NZCC               = 0x40000006,
    UTL_COND_NZCD               = 0x40000007,
/// @endcond
    UTL_COND_SEQF               = 0x4000000A, ///< SEQF condition
    UTL_COND_USBF               = 0x4000000B, ///< USBF condition
    UTL_COND_F1                 = 0x4000000C, ///< F1 condition
    UTL_COND_F2                 = 0x4000000D, ///< F2 condition
    UTL_COND_F3                 = 0x4000000E, ///< F3 condition
    UTL_COND_GF                 = 0x4000000F, ///< GF condition

    //    Remove if build is OK
    //    UTL_COND_CPU          = 0x40000010, 

    UTL_COND_ARMED              = 0x40000011, ///< ARMED condition
    UTL_COND_ARM_READY          = 0x40000012, ///< ARM_READY condition
/// @cond DoNotProcess
    UTL_COND_NOT_NZCA           = 0x40000104,
    UTL_COND_NOT_NZCB           = 0x40000105,
    UTL_COND_NOT_NZCC           = 0x40000106,
    UTL_COND_NOT_NZCD           = 0x40000107,
/// @endcond
    UTL_COND_NOT_SEQF           = 0x4000010A, ///< !SEQF condition
    UTL_COND_NOT_F1             = 0x4000010C, ///< !F1 condition
    UTL_COND_NOT_F2             = 0x4000010D, ///< !F2 condition
    UTL_COND_NOT_F3             = 0x4000010E, ///< !F2 condition
    UTL_COND_NOT_GF             = 0x4000010F, ///< !GF condition
    UTL_COND_NOT_ARMED          = 0x40000111, ///< !ARMED condition
    UTL_COND_NOT_ARM_READY      = 0x40000112, ///< !ARM_READY condition
};

/*
 * bit pattern for flags
 */
/// Flags bit fields to use as the operand for the SETFLAG or RESETFLAG micro-instructions. 
/// These are values returned by the GetOperand method of the  @ref UTLPatternMicroInstrData support 
/// object. Note: the GetOperand() method will only return these values if the Micro-Instruction is
/// a SETFLAG or RESETFLAG instruction.
enum UTLMicroInstrFlags {
    UTL_GENERIC_FLAG_F1         = 0x80000001, ///< F1 flag
    UTL_GENERIC_FLAG_F2         = 0x80000004, ///< F2 flag
    UTL_GENERIC_FLAG_F3         = 0x80000010, ///< F3 flag
    UTL_GENERIC_FLAG_CPU        = 0x80000100, ///< CPU flag
    UTL_GENERIC_FLAG_GF         = 0x80000400, ///< GF flag
    UTL_GENERIC_FLAG_SEQF       = 0x80001000, ///< SEQF flag
    UTL_GENERIC_FLAG_USBF       = 0x80004000, ///< USBF flag
    UTL_GENERIC_FLAG_ARMED      = 0x80010000, ///< ARMED flag
    UTL_GENERIC_FLAG_ARM_BUSY   = 0x80040000, ///< ARM_BUSY flag
/// @cond DoNotProcess
    UTL_GENERIC_FLAG_MASK       = 0x00055555, 
/// @endcond
};

/*
 * bit pattern for arm_types
*/
/// Arm micro-instruction types used by @ref UTLPatternMicroInstrData support object API.
/// These values are returned by the GetOperand() method of @ref UTLPatternMicroInstrData object
/// when the micro-instruction is ARM.
enum UTLArmInstrTypes {
    UTL_GENERIC_ARM_DDR3_DQS_WL   = 0x80000001, ///< DDR3_DQS_WL arm type
    UTL_GENERIC_ARM_LPDDR3_DQS_WL = 0x80000002, ///< LPDDR3_DQS_WL arm type
    UTL_GENERIC_ARM_LPDDR3_CA_TR  = 0x80000003, ///< LPDDR3_CA_TR arm type
};



// ---------------------------------------------------------------------------


/// Mux Mode type used by @ref UTLPatternSupport support object API.
enum UTL_MuxModeType {
    UTL_noMux,     ///< No mux
    UTL_DualMux,   ///< Dual mux mode
    UTL_QuadMux,   ///< Quad mux mode
    UTL_MuxInvalid  ///< Invalid mux mode
};


///  types used by @ref UTLPatternSupport support object API.
struct UTL_PatternTrigger
{
    int slotId;    ///< slot ID for the pattern trigger resource
    int segmentId; ///< System segment containing the pattern trigger resource
    int instance;  ///< Instance number of the pattern trigger resource within the segment
    UTL_PatternTrigger(int slotId_arg, int segmentId_arg, int instance_arg) : 
        slotId(slotId_arg), segmentId(segmentId_arg), instance(instance_arg) {}
};

/// Pattern task enumeration used by UTLModelInterface and instrument drivers.
enum UTL_PatternTask {
    UTL_LoadPattern,                  ///< Task to load the pattern object.
    UTL_RemapPattern,                 ///< Task to cause the pattern object to be re-read from the binary pattern file.
    UTL_DebugDumpPattern,             ///< Task to dump the contents of the pattern object to the data viewer.
    UTL_SetupPatternTranslation,      ///< Task to setup the translation for the instrument specific pattern.
    UTL_TranslatePattern,             ///< Task to translate the pattern to an instrument specific pattern.
    UTL_DestructPattern,              ///< Task to cause the instrument specific pattern to destruct.
    UTL_DestructPatternLV,            ///< Task to cause the instrument specific pattern load variation(s) to destruct.
    UTL_VerifyPattern,                ///< Task to verify the contents of the pattern memory for the instrument specific pattern.
    UTL_DebugDumpTimesetLookup,       ///< Task to dump the contents of the instrument specific timeset lookup object.
    UTL_CheckVecLicense               ///< Task to check the vector memory license.
};
