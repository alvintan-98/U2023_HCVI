
///////////////////////////////////////////////////////////
//
// Implementation for the Kalos 2 Micro-ram Assembler
//
///////////////////////////////////////////////////////////

#include <iostream>
#include "rt_pg_asm.h"
#include <rt_i960.h>
#include <binconv.h>
#include <ctype.h>
#include <stdio.h>

#ifdef Kalos_Tester
#include <rt_pg_internal.h>
#include "system/src/rtlib/rt_pg.h"
// #include "cscmndef.h"
#endif


///////////////////////////////////////////////////////////
//
static OmniUramImage omniUramImage;

///////////////////////////////////////////////////////////
// map uram word to register id
//
static RtAddress bankReg[N_URAM_WORDS] = {
	R_PG_URAM0,
	R_PG_URAM1,
	R_PG_URAM2,
	R_PG_URAM3,
	R_PG_URAM4,
	R_PG_URAM5,
	R_PG_URAM6,
	R_PG_URAM7,
	R_PG_URAM8,
	R_PG_URAM9,
	R_PG_URAM10,
	R_PG_URAM11,
	R_PG_URAM12,
	R_PG_URAM13
};

////////////////////////////////////////////////////////////
// uramInstruction
//
// This is basically just a struct. It has very little behavior.
// uramAssembler is the only user of this class so the data members
// are completely exposed.
//

//##ModelId=3FCF75D4021F
uramInstruction::uramInstruction()
{
	init();
}

//##ModelId=3FCF75D40298
void
uramInstruction::init(LPCSTR _text)
{
	addr=UI_NOADDRSET;
	lineno=0;
	flags=0;
	if (_text!=NULL)
		text=_text;
	else
		text.Empty();
	label_def.Empty();
	label_ref.Empty();
	memset(&urambits,0,sizeof(urambits));
	K2memwrite(&urambits,R_UR_CYC_CNT_EN,1);
	memset(&urammask,0,sizeof(urammask));
}

//##ModelId=3FCF75D40229
uramInstruction::~uramInstruction()
{
}

//##ModelId=3FCF75D40233
uramInstruction::uramInstruction(const uramInstruction& _ref)
{
	addr=_ref.addr;
	lineno=_ref.lineno;
	text=_ref.text;
	label_def=_ref.label_def;
	label_ref=_ref.label_ref;
	flags=_ref.flags;
	memcpy(&urambits,&_ref.urambits,sizeof(urambits));
	memcpy(&urammask,&_ref.urammask,sizeof(urammask));
}

//##ModelId=3FCF75D40265
uramInstruction&
uramInstruction::operator=(const uramInstruction& _ref)
{
	addr=_ref.addr;
	lineno=_ref.lineno;
	text=_ref.text;
	label_def=_ref.label_def;
	label_ref=_ref.label_ref;
	flags=_ref.flags;
	memcpy(&urambits,&_ref.urambits,sizeof(urambits));
	memcpy(&urammask,&_ref.urammask,sizeof(urammask));
	return *this;
}

//##ModelId=3FCF75D402DE
void
uramInstruction::write(RtAddress reg, uintptr_t value)	// 32_to_64_porting
{
	K2memwrite(&urambits,reg,value);
	K2memwrite(&urammask,reg,0xFFFFFFFF);
}

//##ModelId=3FCF75D4032E
UINT
uramInstruction::read(RtAddress reg)
{
	return K2memread(&urambits,reg);
}

//##ModelId=3FCF75D402D4
void
uramInstruction::dump()
{
	printf("\n%s\n",(LPCSTR)text);
	printf("addr=%d\n",addr);
	printf("lineno=%d\n",lineno);
	printf("flags=%u\n",flags); 
	for (unsigned i=0; i<sizeof(urambits)/sizeof(urambits.word[0]); i++)
		printf("uram[%d]=0x%08X\n",i,urambits.word[i]); 
	for (unsigned i=0; i<sizeof(urammask)/sizeof(urammask.word[0]); i++)
		printf("mask[%d]=0x%08X\n",i,urammask.word[i]);  
#ifdef Kalos_Host
	// The output can exceed Visual Studio 6 (SP4) Output Window
	// buffer resulting in some data being lost. The pause lets it keep up
	// with us. Dump is for debug only so this does not need to be robust.

	// cko need to find sleep function
	// Sleep(50);
#endif
}

////////////////////////////////////////////////////////////
// Constants for register sizes
//

//##ModelId=3FCF75B9031B
#define MAX_LD_VALUE    UCONST64(0xFFFFFFFFFF)    // 40 bits
#define MAX_CG_VALUE    UCONST64(0xFFFFFFFFFF)    // 40 bits
#define MAX_LC_VALUE    UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_RPT_VALUE   UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_REF_VALUE   UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_CYC_VALUE   UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_COMM_VALUE  UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_FLAG_VALUE  UCONST64(0xFFFFFFFFFF)    // 40 bits
#define MAX_SW_VALUE    UCONST64(0xFFFFFFFFFF)    // 40 bits
#define MAX_ANC_VALUE   UCONST64(0xFFFFFFFFFF)    // 40 bits
#define MAX_LBBR_VALUE  UCONST64(0x3F)            // 6 bits
#define MAX_LDRAM_VALUE UCONST64(0xFFFFFFFF)      // 32 bits
#define MAX_LMDR_VALUE  UCONST64(0x3FFFF)         // 18 bits
#define MAX_AVM_VALUE   UCONST64(0xFFFFFFFFFFFF)  // 48 bits
#define MAX_MATCH_VALUE (0xFFFF)                  // 16 bits
#define MAX_LVM_VALUE   (0xFFFFFFFF)              // 32 bits

///////////////////////////////////////////////////////////
// Data structs for each type of parser
//
// A "create" function is available for each class so
// the caller does not need to call "new". Calling "new"
// in GNU C++ (Tornado 2) consumes a lot of code space
// and EACH CALL is assigned a different block of memory on
// the caller's stack (for reasons not clear but both the
// Pentium and I960 compilers do this). For the case where
// "new" is called hundreds of times in a single function,
// the compiler allocates a huge amount of stack space at
// the top of the calling function. This can overflow the
// stack and cause a system crash. By embedding new inside
// a simple function no caller stack space is used.
//

struct s_Base
{
    //##ModelId=3FCF75CC012E
	virtual ~s_Base() {};
};

//##ModelId=3FCF75B902AD
struct s_BOOL : public s_Base
{
    //##ModelId=3FCF75CC00A1
	s_BOOL(RtAddress _r, int _v) : reg(_r),value(_v) {};
    //##ModelId=3FCF75CC00CA
	static s_BOOL* Create(RtAddress _r, int _v);
    //##ModelId=3FCF75CC00F2
	virtual ~s_BOOL() {};
    //##ModelId=3FCF75CC0029
	RtAddress reg;
    //##ModelId=3FCF75CC006F
	int value;
};

//##ModelId=3FCF75CC00CA
s_BOOL*
s_BOOL::Create(RtAddress _r, int _v)
{
	return new s_BOOL(_r,_v);
}

//##ModelId=3FCF75BA010A
struct s_ENUM : public s_Base
{
    //##ModelId=3FCF75CD0157
	s_ENUM(RtAddress _r, const en_pair* _p) : reg(_r),namelist(_p) {};
    //##ModelId=3FCF75CD019D
	static s_ENUM* Create(RtAddress _r, const en_pair* _p);
    //##ModelId=3FCF75CD01D9
	virtual ~s_ENUM() {};
    //##ModelId=3FCF75CD0099
	RtAddress reg;
    //##ModelId=3FCF75CD00EA
	const en_pair* namelist;
};

//##ModelId=3FCF75CD019D
s_ENUM*
s_ENUM::Create(RtAddress _r, const en_pair* _p)
{
	return new s_ENUM(_r,_p);
}

//##ModelId=3FCF75BA0327
struct s_NUM : public s_Base
{
    //##ModelId=3FCF75CF01E6
	s_NUM(RtAddress _r, UINT _mn, UINT _mx) :
		reg(_r),minval(_mn),maxval(_mx) {};
    //##ModelId=3FCF75CF0240
	static s_NUM* Create(RtAddress _r, UINT _mn, UINT _mx);
    //##ModelId=3FCF75CF02A4
	virtual ~s_NUM() {};
    //##ModelId=3FCF75CF00B1
	RtAddress reg;
    //##ModelId=3FCF75CF0101
	UINT minval;
    //##ModelId=3FCF75CF0179
	UINT maxval;
};

//##ModelId=3FCF75CF0240
s_NUM*
s_NUM::Create(RtAddress _r, UINT _mn, UINT _mx)
{
	return new s_NUM(_r,_mn,_mx);
}

//##ModelId=3FCF75BA039F
struct s_SET : public s_Base
{
    //##ModelId=3FCF75CF02EB
    enum  { E_NOINVRG = 0xFFFFFF };

    //##ModelId=3FCF75D0002F
	s_SET(const en_pair* _p, uintptr_t _inv=E_NOINVRG) : namelist(_p),invert_reg(_inv) {};	// 32_to_64_porting
    //##ModelId=3FCF75D00075
	static s_SET* Create(const en_pair* _p, uintptr_t _inv=E_NOINVRG);	// 32_to_64_porting
    //##ModelId=3FCF75D000BB
	virtual ~s_SET() {};
    //##ModelId=3FCF75CF0350
	const en_pair* namelist;
    //##ModelId=3FCF75CF03AA
	uintptr_t invert_reg;		// 32_to_64_porting
};

//##ModelId=3FCF75D00075
s_SET*
s_SET::Create(const en_pair* _p, uintptr_t _inv)	// 32_to_64_porting
{
	return new s_SET(_p,_inv);
}

//##ModelId=3FCF75BA0237
struct s_LOAD : public s_Base
{
    //##ModelId=3FCF75CE020D
	s_LOAD(UINT _cd, UINT64 _mn, UINT64 _mx) : ldcode(_cd),minval(_mn),maxval(_mx) {};
    //##ModelId=3FCF75CE025D
	static s_LOAD* Create(UINT _cd, UINT64 _mn, UINT64 _mx);
    //##ModelId=3FCF75CE02C1
	virtual ~s_LOAD() {};
    //##ModelId=3FCF75CE00EB
	UINT ldcode;
    //##ModelId=3FCF75CE0150
	UINT64 minval;
    //##ModelId=3FCF75CE01B3
	UINT64 maxval;
};

//##ModelId=3FCF75CE025D
s_LOAD*
s_LOAD::Create(UINT _cd, UINT64 _mn, UINT64 _mx)
{
	return new s_LOAD(_cd,_mn,_mx);
}

//##ModelId=3FCF75BA02AF
struct s_LVMDATA: public s_Base
{
    //##ModelId=3FCF75CE03C5
	s_LVMDATA(UINT64 _mn, UINT64 _mx) : minval(_mn),maxval(_mx) {};
    //##ModelId=3FCF75CF001A
	static s_LVMDATA* Create(UINT64 _mn, UINT64 _mx);
    //##ModelId=3FCF75CF0060
	virtual ~s_LVMDATA() {};
    //##ModelId=3FCF75CE0312
	UINT64 minval;
    //##ModelId=3FCF75CE0362
	UINT64 maxval;
};

//##ModelId=3FCF75CF001A
s_LVMDATA*
s_LVMDATA::Create(UINT64 _mn, UINT64 _mx)
{
	return new s_LVMDATA(_mn,_mx);
}

//##ModelId=3FCF75BA0182
struct s_GOTO : public s_Base
{
    //##ModelId=3FCF75CD0229
    enum  { GT_NOLOAD = 0xffff };

    //##ModelId=3FCF75CD03C4
	s_GOTO(UINT _cd, UINT _mn, UINT _mx) : ldcode(_cd),minval(_mn),maxval(_mx) {};
    //##ModelId=3FCF75CE0036
	static s_GOTO* Create(UINT _cd, UINT _mn, UINT _mx);
    //##ModelId=3FCF75CE009A
	virtual ~s_GOTO() {};
    //##ModelId=3FCF75CD028F
	UINT ldcode;
    //##ModelId=3FCF75CD02FD
	UINT minval;
    //##ModelId=3FCF75CD0361
	UINT maxval;
};

//##ModelId=3FCF75CE0036
s_GOTO*
s_GOTO::Create(UINT _cd, UINT _mn, UINT _mx)
{
	return new s_GOTO(_cd,_mn,_mx);
}

//##ModelId=3FCF75B8027A
struct cg_seg_regs
{
    //##ModelId=3FCF75CB010F
	RtAddress xReg;
    //##ModelId=3FCF75CB0169
	RtAddress yReg;
    //##ModelId=3FCF75CB01D7
	RtAddress zReg;
};

//##ModelId=3FCF75B9039E
struct s_CGFUNC : public s_Base
{
    //##ModelId=3FCF75CC01CE
	s_CGFUNC(const cg_seg_regs* _regs) : pRegs(_regs) {};
    //##ModelId=3FCF75CC01F6
	static s_CGFUNC* Create(const cg_seg_regs* _regs);
    //##ModelId=3FCF75CC0228
	virtual ~s_CGFUNC() {};
    //##ModelId=3FCF75CC016B
	const cg_seg_regs* pRegs;
};

//##ModelId=3FCF75CC01F6
s_CGFUNC*
s_CGFUNC::Create(const cg_seg_regs* _regs)
{
	return new s_CGFUNC(_regs);
}

//##ModelId=3FCF75BA0024
struct s_CGINV : public s_Base
{
    //##ModelId=3FCF75CC02E6
	s_CGINV();
    //##ModelId=3FCF75CC02F0
	static s_CGINV* Create();
    //##ModelId=3FCF75CC02FB
	virtual ~s_CGINV() {};
    //##ModelId=3FCF75CC027A
	const en_pair* set[6];
};

//##ModelId=3FCF75CC02F0
s_CGINV*
s_CGINV::Create()
{
	return new s_CGINV();
}

//##ModelId=3FCF75BA009C
struct s_CGLNK : public s_Base
{
    //##ModelId=3FCF75CD002B
	s_CGLNK();
    //##ModelId=3FCF75CD0035
	static s_CGLNK* Create();
    //##ModelId=3FCF75CD0049
	virtual ~s_CGLNK() {};
    //##ModelId=3FCF75CC034B
	RtAddress reg[6];
    //##ModelId=3FCF75CC03BA
	const en_pair* pEnum;
};

//##ModelId=3FCF75CD0035
s_CGLNK*
s_CGLNK::Create()
{
	return new s_CGLNK();
}

////////////////////////////////////////////////////////////
// uramAssembler constructor/destructor
//

//##ModelId=3FCF75D20096
#define NUIL (LPCSTR)NULL

uramAssembler::uramAssembler()
{
	defaults_opt=TRUE;
	cur_addr=0;
	bError=FALSE;
	tptr=NUIL;

	/////////////////////////////////////////////////////
	// Teach the assembler about each keyword.         //
	// Use the Create functions to avoid a stack crash //
	/////////////////////////////////////////////////////

	add("next",    &uramAssembler::parse_goto,   s_GOTO::Create(0,0,0));
	add("goto",    &uramAssembler::parse_goto,   s_GOTO::Create(1,0, S_PG_URAM0-1));
	add("call",    &uramAssembler::parse_goto,   s_GOTO::Create(2,0,S_PG_URAM0-1));
	add("ret",     &uramAssembler::parse_goto,   s_GOTO::Create(3,0,0));
	add("addr",    &uramAssembler::parse_goto,   s_GOTO::Create(s_GOTO::GT_NOLOAD,0, S_PG_URAM0-1));
	add("stop",    &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_STOP,1));
	add("!stop",   &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_STOP,0));
	static en_pair opcode_enum[] =
	{
		{ "inc",  0  },
		{ "bra",  1  },
		{ "call", 2  },
		{ "ret",  3  },
		{ "incc", 4  },
		{ "brac", 5  },
		{ "callc",6  },
		{ "retc", 7  },
		{ NUIL,   0  }
	};
	add("opcode", &uramAssembler::parse_opcode, s_ENUM::Create(R_UR_OPC,opcode_enum));

	static en_pair s0_enum[] =
	{
		{ "A",    0  },
		{ "B",    1  },
		{ "C",    2  },
		{ "D",    3  },
		{ "E",    4  },
		{ "F",    5  },
		{ "Acmp", 6  },
		{ "Bcmp", 7  },
		{ "Ccmp", 8  },
		{ "Dcmp", 9  },
		{ "Ecmp", 10 },
		{ "Fcmp", 11 },
		{ NUIL,   0  }
	};
	add("s0",      &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_BRA_CG_S0,s0_enum));
	add("s1",      &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_BRA_CG_S1,s0_enum));

	static en_pair set_stopon[] =
	{	// 32_to_64_porting
		{  "c",  reinterpret_cast<uintptr_t>(R_UR_STOP_FAIL)   },
		{  "m",  reinterpret_cast<uintptr_t>(R_UR_STOP_MAT)    },
		{  "b",  reinterpret_cast<uintptr_t>(R_UR_STOP_BRA)    },
		{  "!b", reinterpret_cast<uintptr_t>(R_UR_STOP_NO_BRA) },
		{ NUIL, 0                       }
	};
	add("stopon",  &uramAssembler::parse_set, s_SET::Create(set_stopon));

	static en_pair set_branch[] =
	{	// 32_to_64_porting
		{ "lc0",     reinterpret_cast<uintptr_t>(R_UR_BRA_LC0)         },
		{ "!lc0",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_LC0)      },
		{ "lc1",     reinterpret_cast<uintptr_t>(R_UR_BRA_LC1)         },
		{ "!lc1",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_LC1)      },
		{ "lc2",     reinterpret_cast<uintptr_t>(R_UR_BRA_LC2)         },
		{ "!lc2",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_LC2)      },
		{ "lc3",     reinterpret_cast<uintptr_t>(R_UR_BRA_LC3)         },
		{ "!lc3",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_LC3)      },
		{ "eq",      reinterpret_cast<uintptr_t>(R_UR_BRA_CG)          },
		{ "!eq",     reinterpret_cast<uintptr_t>(R_UR_BRA_NO_CG)       },
		{ "pf",      reinterpret_cast<uintptr_t>(R_UR_BRA_PF)          },
		{ "!pf",     reinterpret_cast<uintptr_t>(R_UR_BRA_NO_PF)       },
		{ "sf",      reinterpret_cast<uintptr_t>(R_UR_BRA_SF)          },
		{ "!sf",     reinterpret_cast<uintptr_t>(R_UR_BRA_NO_SF)       },
		{ "anc",     reinterpret_cast<uintptr_t>(R_UR_BRA_ANC_BZ)      },
		{ "!anc",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_ANC_BZ)   },
		{ "lv",      reinterpret_cast<uintptr_t>(R_UR_BRA_LVM)         },
		{ "!lv",     reinterpret_cast<uintptr_t>(R_UR_BRA_NO_LVM)      },
		{ "dram",    reinterpret_cast<uintptr_t>(R_UR_BRA_DRAM_BZ)     },
		{ "!dram",   reinterpret_cast<uintptr_t>(R_UR_BRA_NO_DRAM_BZ)  },
		{ "emu0",    reinterpret_cast<uintptr_t>(R_UR_BRA_EM0_ECR)     },
		{ "!emu0",   reinterpret_cast<uintptr_t>(R_UR_BRA_NO_EM0_ECR)  },
		{ "emu1",    reinterpret_cast<uintptr_t>(R_UR_BRA_EM1_ECR)     },
		{ "!emu1",   reinterpret_cast<uintptr_t>(R_UR_BRA_NO_EM1_ECR)  },
		{ "blk0",    reinterpret_cast<uintptr_t>(R_UR_BRA_BLK0)        },
		{ "!blk0",   reinterpret_cast<uintptr_t>(R_UR_BRA_NO_BLK0)     },
		{ "blk1",    reinterpret_cast<uintptr_t>(R_UR_BRA_BLK1)        },
		{ "!blk1",   reinterpret_cast<uintptr_t>(R_UR_BRA_NO_BLK1)     },
		{ "mdf",     reinterpret_cast<uintptr_t>(R_UR_BRA_MDF)         },
		{ "!mdf",    reinterpret_cast<uintptr_t>(R_UR_BRA_NO_MDF)      },
		{ "f",       reinterpret_cast<uintptr_t>(R_UR_BRA_FLG)         },
		{ "!f",      reinterpret_cast<uintptr_t>(R_UR_BRA_NO_FLG)      },
		{ "m",       reinterpret_cast<uintptr_t>(R_UR_BRA_MAT)         },
		{ "!m",      reinterpret_cast<uintptr_t>(R_UR_BRA_NO_MAT)      },
		{ "h",       reinterpret_cast<uintptr_t>(R_UR_BRA_HLD)         },
		{ NUIL,      0                          }
	};
	add("cond",    &uramAssembler::parse_set,    s_SET::Create(set_branch,reinterpret_cast<uintptr_t>(R_UR_BRA_INV)));	// 32_to_64_porting
	add("if",      &uramAssembler::parse_if,     s_SET::Create(set_branch,reinterpret_cast<uintptr_t>(R_UR_BRA_INV)));

	add("bra_inv", &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_BRA_INV,1));
	add("!bra_inv",&uramAssembler::parse_bool,   s_BOOL::Create(R_UR_BRA_INV,0));
	add("rpt",     &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_RPT,1));
	add("!rpt",    &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_RPT,0));
	add("hold",    &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_HLD,1));
	add("!hold",   &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_HLD,0));
	add("ref_bra", &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_REF_BRA_EN,1));
	add("!ref_bra",&uramAssembler::parse_bool,   s_BOOL::Create(R_UR_REF_BRA_EN,0));
	add("load",    &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_LD_EN,1));
	add("!load",   &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_LD_EN,0));

	add("lce",     &uramAssembler::parse_load,   s_LOAD::Create( 0, 0, MAX_CG_VALUE));
	add("lcp",     &uramAssembler::parse_load,   s_LOAD::Create( 1, 0, MAX_CG_VALUE));
	add("lci",     &uramAssembler::parse_load,   s_LOAD::Create( 2, 0, MAX_CG_VALUE));
	add("lcc",     &uramAssembler::parse_load,   s_LOAD::Create( 3, 0, MAX_CG_VALUE));
	add("lc",      &uramAssembler::parse_load,   s_LOAD::Create( 4, 0, MAX_CG_VALUE));
	add("lrp",     &uramAssembler::parse_load,   s_LOAD::Create( 6, 0, MAX_RPT_VALUE));
	add("llc",     &uramAssembler::parse_load,   s_LOAD::Create( 7, 0, MAX_LC_VALUE));
	add("lrr",     &uramAssembler::parse_load,   s_LOAD::Create( 8, 0, MAX_REF_VALUE));
	add("lia",     &uramAssembler::parse_load,   s_LOAD::Create( 9, 0, S_PG_URAM0-1));
	add("lcyc",    &uramAssembler::parse_load,   s_LOAD::Create(10, 0, MAX_CYC_VALUE));
	add("lcycc",   &uramAssembler::parse_load,   s_LOAD::Create(11, 0, MAX_CYC_VALUE));
	add("lcom",    &uramAssembler::parse_load,   s_LOAD::Create(12, 0, MAX_COMM_VALUE));
	add("lsf",     &uramAssembler::parse_load,   s_LOAD::Create(13, 0, MAX_FLAG_VALUE));
	add("lcf",     &uramAssembler::parse_load,   s_LOAD::Create(14, 0, MAX_FLAG_VALUE));
	add("lfe",     &uramAssembler::parse_load,   s_LOAD::Create(15, 0, MAX_FLAG_VALUE));
	add("lsw",     &uramAssembler::parse_load,   s_LOAD::Create(16, 0, MAX_SW_VALUE));
	add("lanc",    &uramAssembler::parse_load,   s_LOAD::Create(17, 0, MAX_ANC_VALUE));
	add("lbbr",    &uramAssembler::parse_load,   s_LOAD::Create(18, 0, MAX_LBBR_VALUE));
	add("ldram",   &uramAssembler::parse_load,   s_LOAD::Create(19, 0, MAX_LDRAM_VALUE));
	add("lmdr",    &uramAssembler::parse_load,   s_LOAD::Create(20, 0, MAX_LMDR_VALUE));
	add("loadval", &uramAssembler::parse_load,   s_LOAD::Create(99, 0, MAX_LD_VALUE));
	static en_pair loadcmd_enum[] =
	{
		{ "lce",    0  },
		{ "lcp",    1  },
		{ "lci",    2  },
		{ "lcc",    3  },
		{ "lc",     4  },
		{ "lrp",    6  },
		{ "llc",    7  },
		{ "lrr",    8  },
		{ "lia",    9  },
		{ "lcyc",  10  },
		{ "lcycc", 11  },
		{ "lcom",  12  },
		{ "lsf",   13  },
		{ "lcf",   14  },
		{ "lfe",   15  },
		{ "lsw",   16  },
		{ "lanc",  17  },
		{ "lbbr",  18  },
		{ "ldram", 19  },
		{ "lmdr",  20  },
		{ NUIL,     0  }
	};
	add("loadcmd", &uramAssembler::parse_loadcmd, s_ENUM::Create(R_UR_LD_OPC,loadcmd_enum));

	add("ld@eoc",  &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_LD_EOC,1));
	add("ld@boc",  &uramAssembler::parse_bool,   s_BOOL::Create(R_UR_LD_EOC,0));

	static en_pair set_lgrps[] =
	{	// 32_to_64_porting
		{  "A", reinterpret_cast<uintptr_t>(R_UR_LD_CGA) },
		{  "B", reinterpret_cast<uintptr_t>(R_UR_LD_CGB) },
		{  "C", reinterpret_cast<uintptr_t>(R_UR_LD_CGC) },
		{  "D", reinterpret_cast<uintptr_t>(R_UR_LD_CGD) },
		{  "E", reinterpret_cast<uintptr_t>(R_UR_LD_CGE) },
		{  "F", reinterpret_cast<uintptr_t>(R_UR_LD_CGF) },
		{ NUIL, 0                 }
	};
	add("lgrps",   &uramAssembler::parse_set,    s_SET::Create(set_lgrps));

	static en_pair set_lsegs[] =
	{	// 32_to_64_porting
		{  "X", reinterpret_cast<uintptr_t>(R_UR_LD_CG_X) },
		{  "Y", reinterpret_cast<uintptr_t>(R_UR_LD_CG_Y) },
		{  "Z", reinterpret_cast<uintptr_t>(R_UR_LD_CG_Z) },
		{  "0", reinterpret_cast<uintptr_t>(R_UR_LD_CG_X) },
		{  "1", reinterpret_cast<uintptr_t>(R_UR_LD_CG_Y) },
		{  "2", reinterpret_cast<uintptr_t>(R_UR_LD_CG_Z) },
		{  "3", reinterpret_cast<uintptr_t>(R_UR_LD_LC3)  },
		{ NUIL, 0                  }
	};
	add("lsegs",   &uramAssembler::parse_set,    s_SET::Create(set_lsegs));

	static cg_seg_regs main_regs[] =
	{
		{ R_UR_CGAX_MAIN, R_UR_CGAY_MAIN, R_UR_CGAZ_MAIN },
		{ R_UR_CGBX_MAIN, R_UR_CGBY_MAIN, R_UR_CGBZ_MAIN },
		{ R_UR_CGCX_MAIN, R_UR_CGCY_MAIN, R_UR_CGCZ_MAIN },
		{ R_UR_CGDX_MAIN, R_UR_CGDY_MAIN, R_UR_CGDZ_MAIN },
		{ R_UR_CGEX_MAIN, R_UR_CGEY_MAIN, R_UR_CGEZ_MAIN },
		{ R_UR_CGFX_MAIN, R_UR_CGFY_MAIN, R_UR_CGFZ_MAIN }
	};
	add("main",    &uramAssembler::parse_cgfunc, s_CGFUNC::Create(main_regs));

	static cg_seg_regs alt_regs[] =
	{
		{ R_UR_CGAX_ALT, R_UR_CGAY_ALT, R_UR_CGAZ_ALT },
		{ R_UR_CGBX_ALT, R_UR_CGBY_ALT, R_UR_CGBZ_ALT },
		{ R_UR_CGCX_ALT, R_UR_CGCY_ALT, R_UR_CGCZ_ALT },
		{ R_UR_CGDX_ALT, R_UR_CGDY_ALT, R_UR_CGDZ_ALT },
		{ R_UR_CGEX_ALT, R_UR_CGEY_ALT, R_UR_CGEZ_ALT },
		{ R_UR_CGFX_ALT, R_UR_CGFY_ALT, R_UR_CGFZ_ALT }
	};
	add("alt",     &uramAssembler::parse_cgfunc, s_CGFUNC::Create(alt_regs));

	add("inv",     &uramAssembler::parse_cginv,  s_CGINV::Create());
	add("lnk",     &uramAssembler::parse_cglnk,  s_CGLNK::Create());

	static en_pair set_csegs[] =
	{	// 32_to_64_porting
		{  "X", reinterpret_cast<uintptr_t>(R_UR_CG_CMPX) },
		{  "Y", reinterpret_cast<uintptr_t>(R_UR_CG_CMPY) },
		{  "Z", reinterpret_cast<uintptr_t>(R_UR_CG_CMPZ) },
		{ NUIL, 0                  }
	};
	add("csegs",   &uramAssembler::parse_set,    s_SET::Create(set_csegs));

	add("inv@eoc",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_CG_INV_EOC,1));
	add("inv@boc",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_CG_INV_EOC,0));
	add("eset",      &uramAssembler::parse_eset, s_NUM::Create(R_UR_TS,0,S_TG_TS_RAM_A-1));
	add("tset",      &uramAssembler::parse_num,  s_NUM::Create(R_UR_TS,0,S_TG_TS_RAM_A-1));
	add("fset",      &uramAssembler::parse_num,  s_NUM::Create(R_UR_FS,0,S_TG_FS_RAM_A-1));

	// Source Select has extra bits in URAM that are not
	// in the hardware. Used for diagnostic purposes.
	UINT n_ss_bits = RtGetRegMaskWidth(R_UR_SS);
	UINT max_ss_val = (1U<<n_ss_bits)-1;
	add("sset",      &uramAssembler::parse_num,  s_NUM::Create(R_UR_SS,0,max_ss_val));

	add("lvmstart",  &uramAssembler::parse_lvm,  s_NUM::Create(R_PG_URAM9,0,MAX_LVM_VALUE));
	add("lvmcount",  &uramAssembler::parse_lvm,  s_NUM::Create(R_PG_URAM10,0,MAX_LVM_VALUE));
	add("lvmdata",   &uramAssembler::parse_avm,  s_LVMDATA::Create(0,MAX_AVM_VALUE));
	add("dset_m",    &uramAssembler::parse_num,  s_NUM::Create(R_UR_DS_M,0,S_PG_DG_RAM0_M-1));
	add("dset_n",    &uramAssembler::parse_num,  s_NUM::Create(R_UR_DS_N,0,S_PG_DG_RAM0_N-1));
	add("sync",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_SCOP,1));
	add("!sync",     &uramAssembler::parse_bool, s_BOOL::Create(R_UR_SCOP,0));
	add("stv",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_STV,1));
	add("!stv",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_STV,0));
	add("ign",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_IGNF,1));
	add("!ign",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_IGNF,0));
	add("scf",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_PF_EN,1));
	add("!scf",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_PF_EN,0));
	add("lcnt",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_LVM_CNTR_EN,1));
	add("!lcnt",     &uramAssembler::parse_bool, s_BOOL::Create(R_UR_LVM_CNTR_EN,0));
	add("dbm",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_DBM_EN,1));
	add("!dbm",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_DBM_EN,0));
	add("ecr",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_ECR_EN,1));
	add("!ecr",      &uramAssembler::parse_bool, s_BOOL::Create(R_UR_ECR_EN,0));
	add("lvm",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_LVM_EN,1));
	add("svm",       &uramAssembler::parse_bool, s_BOOL::Create(R_UR_LVM_EN,0));
	add("fca_en",    &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_A_EN,1));
	add("!fca_en",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_A_EN,0));
	add("fca_rst",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_A_RST,1));
	add("!fca_rst",  &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_A_RST,0));
	add("fcb_en",    &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_B_EN,1));
	add("!fcb_en",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_B_EN,0));
	add("fcb_rst",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_B_RST,1));
	add("!fcb_rst",  &uramAssembler::parse_bool, s_BOOL::Create(R_UR_FC_B_RST,0));

	static en_pair enum_scram[] =
	{
		{  "A", 0 },
		{  "B", 1 },
		{  "C", 2 },
		{  "D", 3 },
		{  "E", 4 },
		{  "F", 5 },
		{  "0", 0 },
		{  "1", 1 },
		{  "2", 2 },
		{  "3", 3 },
		{  "4", 4 },
		{  "5", 5 },
		{  "6", 6 },
		{  "7", 7 },
		{ NUIL, 0 }
	};
	add("addr_m",  &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_ADD_M,enum_scram));
	add("addr_n",  &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_ADD_N,enum_scram));
	add("data_m",  &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_DAT_M,enum_scram));
	add("data_n",  &uramAssembler::parse_enum,   s_ENUM::Create(R_UR_DAT_N,enum_scram));

	add("mat",           &uramAssembler::parse_num,  s_NUM::Create(R_UR_MAT,0,MAX_MATCH_VALUE));
	add("cfgsel",        &uramAssembler::parse_num,  s_NUM::Create(R_UR_EM_CFG_SEL,0,3));
	add("ref_ld",  &uramAssembler::parse_bool, s_BOOL::Create(R_UR_REF_LD_EN,1));
	add("!ref_ld", &uramAssembler::parse_bool, s_BOOL::Create(R_UR_REF_LD_EN,0));
	add("ref_cnt",   &uramAssembler::parse_bool, s_BOOL::Create(R_UR_REF_CNT_EN,1));
	add("!ref_cnt",  &uramAssembler::parse_bool, s_BOOL::Create(R_UR_REF_CNT_EN,0));

	static en_pair set_rstloop[] =
	{	// 32_to_64_porting
		{  "0", reinterpret_cast<uintptr_t>(R_UR_RST_LC0) },
		{  "1", reinterpret_cast<uintptr_t>(R_UR_RST_LC1) },
		{  "2", reinterpret_cast<uintptr_t>(R_UR_RST_LC2) },
		{  "3", reinterpret_cast<uintptr_t>(R_UR_RST_LC3) },
		{ NUIL, 0                  }
	};
	add("lc_rst",       &uramAssembler::parse_set,   s_SET::Create(set_rstloop));
	add("mat_rst",      &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_RST_MAT,1));
	add("!mat_rst",     &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_RST_MAT,0));
	add("mdfsel",       &uramAssembler::parse_num,   s_NUM::Create(R_UR_MD_MDF_SEL,0,15));
	add("mdset",        &uramAssembler::parse_mdset, s_NUM::Create(R_UR_MD_SET_SEL,0,3));
	add("md_ld",        &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_MD_SET_EN,1));
	add("!md_ld",       &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_MD_SET_EN,0));
	add("memsel",       &uramAssembler::parse_num,   s_NUM::Create(R_UR_EMU_MEM_SEL,0,7));
	add("no_cyc",       &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_CYC_CNT_EN,0));
	add("!no_cyc",      &uramAssembler::parse_bool,  s_BOOL::Create(R_UR_CYC_CNT_EN,1));
}

//##ModelId=3FCF75D200A0
uramAssembler::~uramAssembler()
{
	t_keyword_map::iterator it;
	for (it=keyword_map.begin(); it!=keyword_map.end(); it++)
	{
		const s_Base* pMem = it->second.second;
		delete pMem;
	}
}

//##ModelId=3FCF75D200AA
BOOL
uramAssembler::init(BOOL bDefaults)
{
	pattern.clear();
	defaults_opt=bDefaults;
	cur_addr=0;
	bError=FALSE;
	lineno=0;
	bRelocated=FALSE;
	return TRUE;
}

////////////////////////////////////////////////////////////
// uramAssembler top-level
//

//
// Compile one line of text (micro-instruction) into the
// uram raw image
//
//##ModelId=3FCF75D2010E
BOOL
uramAssembler::compile(const char* _text)
{
	//
	// Create a new micro-instruction
	//
	instr.init(_text);
	lineno++;
	instr.lineno=lineno;

	//
	// Scan for labels and address overrides
	//
	if (label_scan()==FALSE)
	{
		bError=TRUE;
		return FALSE;
	}
	if (instr.addr==uramInstruction::UI_NOADDRSET)
		instr.addr=cur_addr;
	else
		cur_addr=instr.addr;
	cur_addr++;

	//
	// Scan the keywords
	//
	if (keyword_scan()==FALSE)
	{
		bError=TRUE;
		return FALSE;
	}

	//
	// Add the instruction to the pattern
	//
	pattern.push_back(instr);

	return TRUE;
}


//
// Load the entire pattern into hardware
//
//##ModelId=3FCF75D200D2
BOOL
uramAssembler::load(UINT omni, int uramstart)
{
	//
	// If a syntax error exists in the pattern do
	// not load it. The user need only check the
	// return status of load() when assembling
	// a pattern.
	//
	if (bError)
		return FALSE;

	//
	// load can only be called once. Label resolve
	// and pattern relocation can be done only once.
	//
	if (bRelocated)
	{
		printf("RT PG Assembler Error: load can be called only once\n");
		bError=TRUE;
	}
	bRelocated=TRUE;

	//
	// Resolve the labels
	//
	unsigned ui;
	for (ui=0; ui<pattern.size(); ui++)
	{
		const CString& key=pattern[ui].label_ref;
		if (key.IsEmpty())
			continue;
		unsigned l;
		for (l=0; l<pattern.size(); l++)
		{
			if (pattern[l].label_def==key)
			{
				pattern[ui].write(R_UR_BRA_ADD,pattern[l].addr);
				break;
			}
		}
		if (l>=pattern.size())
		{
			printf("RT PG Assembler Error at Line %d (addr %d)\n",
				pattern[ui].lineno,pattern[ui].addr+uramstart);
			printf("%s\n",(LPCSTR)pattern[ui].text);
			printf("Label %s not defined\n",(LPCSTR)pattern[ui].label_ref);
			bError=TRUE;
		}
	}
	if (bError)
		return FALSE;

	//
	// Relocate the pattern to the uramstart address
	//
	for (ui=0; ui<pattern.size(); ui++)
	{
		// address to load
		pattern[ui].addr += uramstart;
		if (pattern[ui].addr >= S_PG_URAM0)
		{
			printf("RT PG Assembler Error at Line %d (addr %d)\n",
				pattern[ui].lineno,pattern[ui].addr);
			printf("%s\n",(LPCSTR)pattern[ui].text);
			printf("Load address of %d exceeds uram capacity\n",pattern[ui].addr);
			bError=TRUE;
			return FALSE;
		}

		// branch address
		if (pattern[ui].flags&FLG_ADDR)
		{
			UINT a = pattern[ui].read(R_UR_BRA_ADD);
			a += uramstart;
			pattern[ui].write(R_UR_BRA_ADD,a);
		}
	}

	//
	// load the pattern using burst writes for a block of addresses
	//
	int minaddr=S_PG_URAM0, maxaddr=0;
	for (ui=0; ui<pattern.size(); ui++)
	{
		//
		// Locate a block, bstart is the index for the start, ui is
		// the index for the last instruction in the block. If the
		// block is 1 ui=bstart;
		//
		int bstart=ui;
		if (pattern[ui].addr < minaddr)
			minaddr = pattern[ui].addr;
		for (ui++; ui<pattern.size() && pattern[ui].addr==pattern[ui-1].addr+1; ui++)
			;
		ui--;
		if (pattern[ui].addr > maxaddr)
			maxaddr = pattern[ui].addr;

		//
		// Allocate the burst mode buffers.
		//
		int blksize=ui-bstart+1;
		UINT* buf = new UINT[blksize];
		ASSERT(buf);
		UINT* fromhw = (UINT*)NULL;
		if (defaults_opt==FALSE)
		{
			fromhw = new UINT[blksize];
			ASSERT(fromhw);
		}

		omniUramImage.clear ( );

		//
		// Load the hardware one uram word at a time so burst mode can
		// be used. "buf" (write buffer) holds the image to load. If defaults
		// are not to be applied the operation runs in overlay mode.
		//
		for (int bank=0; bank<N_URAM_WORDS; bank++)
		{
			for (int elem=0; elem<blksize; elem++)
				buf[elem] = pattern[bstart+elem].urambits.word[bank];

#ifdef Kalos_Tester
			if (defaults_opt==FALSE)
			{
				int i;
				//
				// Overlay mode
				//
				// Scan the masks for this bank. If they are all zero
				// then this bank is not being modified. No need to read
				// or write anything. Skip to the next bank.
				//
				BOOL bNeedToWrite=FALSE;
				for (i=0; i<blksize; i++)
				{
					if (pattern[bstart+i].urammask.word[bank])
					{
						bNeedToWrite=TRUE;
						break;
					}
				}
				if (!bNeedToWrite)
					continue;

				//
				// Read the hardware into a temporary buffer then copy the
				// bits not specified in the pattern to the write buffer.
				// When modifying all OMNIs read from OMNI0.
				//
				UINT r_sect=omni;
				if (r_sect==OMNI)
					r_sect=OMNI0;
				K2burstread(r_sect,bankReg[bank],pattern[bstart].addr,blksize,fromhw);
				for (i=0; i<blksize; i++)
				{
					UINT mask = pattern[bstart+i].urammask.word[bank];
					buf[i] = (buf[i]&mask) | (fromhw[i]&~mask);
				}
			}


			omniUramImage.add ( bankReg[bank],pattern[bstart].addr,blksize,buf);

			K2burstwrite(omni,bankReg[bank],pattern[bstart].addr,blksize,buf);
#endif
		}

		//
		// Deallocate the buffers
		//
		delete [] buf;
		if (fromhw)
			delete [] fromhw;

		//
		// Revise the inuse variables for ShowBitz
		//
		rt_asm_set_profile(minaddr,maxaddr-minaddr+1);
	}

	return TRUE;
}
////////////////////////////////////////////////////////////
// micro-instruction scanners
//

//##ModelId=3FCF75D20136
BOOL
uramAssembler::label_scan()
{
	init_text_routines(instr.text);

	//
	// Find each label. At most one label name
	// and one address value can be specified.
	//
	while (txt_find(":")==TRUE)
	{
		LPCSTR pos_colon=tptr;
		tptr--;
		txt_rtoken();
		if (cur_token.IsEmpty())
		{
			OutputError("Missing label name");
			return FALSE;
		}

		unsigned int val;
		if (str2int(cur_token,val)==TRUE)
		{
			//
			// address value
			//
			if (instr.addr==uramInstruction::UI_NOADDRSET)
				instr.addr=val;
			else
			{
				OutputError("Address value already specified");
				return FALSE;
			}

		}
		else
		{
			//
			// label name
			//
			if (instr.label_def.IsEmpty()==TRUE)
			{
				int i=1;
				for (t_pattern::iterator it=pattern.begin(); it!=pattern.end(); it++,i++)
				{
					//
					// Make sure it has not already been defined
					//
					if (it->label_def==cur_token)
					{
						CString msg;
						msg.Format("Label redefined, first definition at line %d",i);
						OutputError(msg);
						return FALSE;
					}
				}
				instr.label_def=cur_token;
			}
			else
			{
				OutputError("Only one label per instruction");
				return FALSE;
			}
		}

		//
		// Erase the text that contained the label
		// and reposition the scanner after the colon.
		//
		LPTSTR pModify=instr.text.GetBuffer(0) + (pos_token-pos_begin);
		memset(pModify,' ',pos_colon-pos_token+1);
		tptr=pos_colon+1;
	}

	return TRUE;
}

//##ModelId=3FCF75D2015E
BOOL
uramAssembler::keyword_scan()
{
	//
	// Initialize the text routines
	//
	init_text_routines(instr.text);

	//
	// Read each token
	//
	while (txt_token()==TRUE)
	{
		//
		// Locate the assembler keyword
		//
		cur_keyword=cur_token;
		t_keyword_map::iterator item;
		item = keyword_map.find(cur_keyword);
		if (item==keyword_map.end())
		{
			OutputError("Unrecognized token");
			return FALSE;
		}

		//
		// Invoke the parser for the keyword
		//
		PARSE_PTR pFunc = item->second.first;
		const s_Base* pDesc = item->second.second;
		if ((this->*pFunc)(pDesc)==FALSE)
			return FALSE;
	}

	return TRUE;
}

////////////////////////////////////////////////////////////
// Diagnostic routines
//

//##ModelId=3FCF75D302A0
void
uramAssembler::OutputError(LPCSTR msg,int offset)
{
	printf("RT PG Assembler Error at Line %d (addr %d",lineno,instr.addr);
	if (instr.label_def.IsEmpty()==FALSE)
		printf(", label %s)\n",(LPCSTR)instr.label_def);
	else
		printf(")\n");
	printf("%s\n",pos_begin);
	char* buf = new char[strlen(pos_begin)+1];
	ASSERT(buf);
	int i;
	for (i=0; i<pos_token+offset-(LPCSTR)instr.text; i++)
		buf[i]=' ';
	buf[i] = '\0';
	printf("%s^\n",buf);
	printf("%s%s\n",buf,msg);
	delete [] buf;
}

//##ModelId=3FCF75D302F0
void
uramAssembler::dump()
{
	// dump results
	unsigned ui;
	for (ui=0; ui<pattern.size(); ui++)
		pattern[ui].dump();
}

////////////////////////////////////////////////////////////
// uramAssembler text processing routines
//

//##ModelId=3FCF75D300C9
#define DL_WHITESPACE " \t"
#define DL_ALPHA "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DL_NUM "01234567890"

void
uramAssembler::init_text_routines(LPCSTR text)
{
	pos_begin=text;

	tptr=pos_begin;
	pos_token=pos_begin;
}

//
// Advance the text pointer to the first character
// not in the set of characters in "delims".
//
//##ModelId=3FCF75D300F1
void
uramAssembler::txt_skip(LPCSTR delims)
{
	ASSERT(tptr);
	while (*tptr!=0 && strchr(delims,*tptr)!=NULL)
		tptr++;
}

//
// Move the text pointer backwards (reverse) to the first character
// not in the set of characters in "delims". If the head of the
// text is encountered the return value is pos_begin-1.
//
//##ModelId=3FCF75D30192
void
uramAssembler::txt_rskip(LPCSTR delims)
{
	ASSERT(tptr);
	while (tptr>=pos_begin && strchr(delims,*tptr)!=NULL)
		tptr--;
}

//
// Advance the text pointer to the first character
// in the set of characters in "delims".
//
//##ModelId=3FCF75D30124
BOOL
uramAssembler::txt_find(LPCSTR delims)
{
	ASSERT(tptr);
	while (*tptr!='\0' && strchr(delims,*tptr)==NULL)
		tptr++;
	return *tptr!='\0';
}

//
// Advance the text pointer to the next non-token
// character, store the value in the member "cur_token".
// Returns TRUE if a token was found, FALSE if no more tokens.
// Tokens are always converted to lower case. This is how
// the assembler is case-insensitive.
//
//##ModelId=3FCF75D30156
BOOL
uramAssembler::txt_token()
{
	txt_skip(DL_WHITESPACE);
	ASSERT(tptr);
	pos_token=tptr;
	for (; ; tptr++)
	{
		int c=*tptr;
		if (c>='a' && c<='z')
			continue;
		if (c>='A' && c<='Z')
			continue;
		if (c>='0' && c<='9')
			continue;
		if (c=='!')
			continue;
		if (c=='@')
			continue;
		if (c=='_')
			continue;
		break;
	}

	int numChars = tptr-pos_token;

	// alphanumeric word
	if (numChars>0)
	{
		LPTSTR pBuf = cur_token.GetBuffer(numChars);
		strncpy(pBuf,pos_token,numChars);
		cur_token.ReleaseBuffer(numChars);
		cur_token.MakeLower();
		return TRUE;
	}

	// single character
	if (*tptr)
	{
		cur_token=*tptr++;
		return TRUE;
	}

	// End of text
	cur_token.Empty();
	return FALSE;
}

//
// Return the current position of the scanner
//
//##ModelId=3FCF75D301D8
int
uramAssembler::txt_getpos()
{
	return tptr-pos_begin;
}

//
// Reset the current position of the scanner. Intended for
// rescanning the same text multiple times.
//
//##ModelId=3FCF75D301E2
void
uramAssembler::txt_setpos(int pos)
{
	tptr=pos_begin+pos;
}

//
// Advance the text pointer to the first character not
// in the set charset, store the value in the member "cur_token".
// Returns TRUE if a token was found, FALSE if the token is empty.
// Tokens are always converted to lower case. This is how
// the assembler is case-insensitive.
//
//##ModelId=3FCF75D3016A
BOOL
uramAssembler::txt_token(LPCSTR charset)
{
	txt_skip(DL_WHITESPACE);
	ASSERT(tptr);
	pos_token=tptr;
	while (*tptr!=0 && strchr(charset,*tptr)!=NULL)
		tptr++;
	int numChars = tptr-pos_token;
	LPTSTR pBuf = cur_token.GetBuffer(numChars);
	strncpy(pBuf,pos_token,numChars);
	cur_token.ReleaseBuffer(numChars);
	cur_token.MakeLower();
	return numChars>0;
}

//
// Move the text pointer backwards to the next non-token
// character, store the value in the member "cur_token".
// Returns TRUE if a token was found, FALSE if no more tokens.
// Tokens are always converted to lower case. This is how
// the assembler is case-insensitive.
//
// If there are no more tokens tptr points before the head
// of the text. The reverse routines can still be called, but
// the text routines must be re-initialized before any
// of the forward routines can be called.
//
// Calling txt_rtoken() immediately after txt_token will
// return the same token as txt_token. The reverse is
// also true.
//
//##ModelId=3FCF75D301C4
BOOL
uramAssembler::txt_rtoken()
{
	txt_rskip(DL_WHITESPACE);
	ASSERT(tptr);
	pos_token=tptr;
	for (; tptr>=pos_begin; tptr--)
	{
		int c=*tptr;
		if (c>='a' && c<='z')
			continue;
		if (c>='A' && c<='Z')
			continue;
		if (c>='0' && c<='9')
			continue;
		if (c=='!')
			continue;
		if (c=='@')
			continue;
		if (c=='_')
			continue;
		break;
	}
	int numChars = pos_token-tptr;

	// alphanumeric word
	if (numChars>0)
	{
		pos_token=tptr+1;
		LPTSTR pBuf = cur_token.GetBuffer(numChars);
		strncpy(pBuf,pos_token,numChars);
		cur_token.ReleaseBuffer(numChars);
		cur_token.MakeLower();
		return TRUE;
	}

	// single character
	if (tptr>=pos_begin)
	{
		cur_token=*tptr--;
		return TRUE;
	}

	// beginning of text
	cur_token.Empty();
	return FALSE;

}

//
// Scan a [set] expression matching the characters with those in
// the en_pair array. Each bit in result corresponds to one entry
// in the en_pair array. The first element is bit 0 in result,
// the second element is bit 1, and so on. If the bit is set
// then the keyword occurred in the expression. If the bit is
// clear the keyword did not occur.
//
// Returns TRUE if the expression was parsed correctly, FALSE
// if an error occurred. This function displays the error message
// so the caller can just return.
//
//##ModelId=3FCF75D30214
BOOL
uramAssembler::txt_bracket(const en_pair* pMap, UINT64& result, UINT& nBits)
{
	//
	// Initialize the bitlist with one bit for each element
	// in the en_pair array.
	//
	int numItems=0;
	const en_pair* p;
	for (p=pMap; p->name; p++)
		numItems++;
	ASSERT(numItems<=64);
	result=0;
	nBits=numItems;

	//
	// Open the expression
	//
	txt_token();
	if (cur_token!='[')
	{
		OutputError("missing [ to open set");
		return FALSE;
	}

	//
	// Scan the expression looking for substrings which match the
	// ones in the en_pair array. whitespace and comma are always
	// ignored, but can resolve ambiguities if keywords in en_pair are
	// substrings of other keywords. For example, if there is an entry
	// for "A", "B", and "AB", then the expression [AB] would match A
	// and B if AB appears at the end of en_pair, or it would match AB
	// if AB was at the head of en_pair. To force A and B for this case
	// [A B] or [A,B] would have to be used.
	//
	int pos=0;
	int lastpos=-1;
	while (txt_skip(DL_WHITESPACE ","),*tptr)
	{
		BOOL bFound=FALSE;

		//
		// Normal exit
		//
		if (*tptr==']')
		{
			tptr++;
			return TRUE;
		}

		//
		// Enable a range
		//
		if (*tptr=='-')
		{
			lastpos=pos;
			tptr++;
			continue;
		}

		//
		// Search for a match in the en_pair array
		//
		const en_pair* p;
		for (pos=0,p=pMap; p->name; p++,pos++)
		{
			if (strncmpNoCase(tptr,p->name,strlen(p->name))==0)
			{
				tptr+=strlen(p->name);
				if (lastpos==-1)
					result |= UCONST64(1)<<pos;
				else
				{
					if (lastpos>pos)
					{
						int x=lastpos;
						lastpos=pos;
						pos=x;
					}
					for (int i=lastpos; i<=pos; i++)
						result |= UCONST64(1)<<i;
					lastpos=-1;
				}
				bFound=TRUE;
				break;
			}
		}

		//
		// No match
		//
		if (bFound==FALSE)
		{
			pos_token=tptr;
			OutputError("Unrecognized identifier");
			return FALSE;
		}
	}

	//
	// End of text encountered before ]
	//
	pos_token=tptr;
	OutputError("missing ] to close set");
	return FALSE;
}

////////////////////////////////////////////////////////////
// uramAssembler parser routines for each type of keyword
//

//##ModelId=3FCF75D20172
void
uramAssembler::add(LPCSTR keyword, PARSE_PTR parse_func, s_Base* pData)
{
	keyword_map[keyword] = make_pair(parse_func,pData);
}

//
// BOOL type - Keyword sets a bitfield to 0 or 1. This type
// has no argument.
//
//##ModelId=3FCF75D201D6
BOOL
uramAssembler::parse_bool(const s_Base* pData)
{
	const s_BOOL* pDesc = dynamic_cast<const s_BOOL*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_bool\n");
		ASSERT(FALSE);
		return FALSE;
	}
	instr.write(pDesc->reg,pDesc->value);
	return TRUE;
}

//
// ENUM type - Argument is a string mapped to a value.
//
//##ModelId=3FCF75D20208
BOOL
uramAssembler::parse_enum(const s_Base* pData)
{
	const s_ENUM* pDesc = dynamic_cast<const s_ENUM*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_enum\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Get the value as text
	//
	txt_skip(DL_WHITESPACE "=");
	if (txt_token()==FALSE)
	{
		OutputError("Missing Value");
		return FALSE;
	}

	//
	// Scan the list of legal values
	//
	for (const en_pair* pItems=pDesc->namelist; pItems->name; pItems++)
	{
		if (cur_token.CompareNoCase(pItems->name)==0)
		{
			instr.write(pDesc->reg,pItems->value);
			return TRUE;
		}
	}

	//
	// Not Found
	//
	CString msg;
	msg.Format("Unrecognized enum %s",(LPCSTR)cur_token);
	OutputError(msg);
	return FALSE;
}

//
// NUM type - Argument is a numeric value (32 bits max)
//
//##ModelId=3FCF75D20231
BOOL
uramAssembler::parse_num(const s_Base* pData)
{
	const s_NUM* pDesc = dynamic_cast<const s_NUM*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_num\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Get the value as text
	//
	txt_skip(DL_WHITESPACE "=");
	if (txt_token()==FALSE)
	{
		OutputError("Missing Value");
		return FALSE;
	}

	//
	// Convert the value and range check it.
	//
	unsigned int value;
	if (str2int(cur_token, value)==FALSE)
	{
		OutputError("Invalid numeric value");
		return FALSE;
	}
	if (value<pDesc->minval || value>pDesc->maxval)
	{
		CString msg;
		msg.Format("value outside the range [0x%X,0x%X]",pDesc->minval,
			pDesc->maxval);
		OutputError(msg);
		return FALSE;
	}

	//
	// Write the uram
	//
	instr.write(pDesc->reg,value);

	return TRUE;
}

//
// SET type - Argument is a bracket enclosed set of names separated
// by whitespace, comma, or nothing if no subsets exist in the list of
// legal names. A range can be specified with the - character.
//
// Set supports three modes of operation, SET, ADD, and REMOVE indicated
// using "=", "+=", and "-=" between the keyword and argument.
//
//##ModelId=3FCF75D20263
BOOL
uramAssembler::parse_set(const s_Base* pData)
{
	enum { M_ADD=1, M_REMOVE=2, M_SET=3 };
	int mode=M_SET;
	const s_SET* pDesc = dynamic_cast<const s_SET*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_set\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Get the operation
	//
	txt_token("+-=");
	if (cur_token=="+=")
		mode=M_ADD;
	else if (cur_token=="-=")
		mode=M_REMOVE;
	else if (cur_token=="=")
		mode=M_SET;
	else if (cur_token.IsEmpty())
		mode=M_SET;
	else
	{
		OutputError("Unrecognized operator, must be =, +=, or -=");
		return FALSE;
	}

	//
	// Special syntax for branch conditions. If the expression
	// is prefixed with '!' then set the invert_reg register
	// to 1 unless the mode is M_REMOVE in which case the
	// register is set to 0.
	//
	if (pDesc->invert_reg != s_SET::E_NOINVRG)
	{
		if (txt_token("!"))
		{
			instr.write((RtAddress)pDesc->invert_reg,mode!=M_REMOVE?1:0);
		}
	}

	//
	// Parse the expression
	//
	UINT64 bits;
	UINT nBits;
	if (txt_bracket(pDesc->namelist,bits,nBits)==FALSE)
		return FALSE;

	//
	// Write the uram image based on the fields specified
	// in the expression.
	//
	UINT i;
	switch (mode)
	{
	//
	// SET
	// If the field is in the expression set it to 1, otherwise clear it.
	//
	case M_SET:
		for (i=0; pDesc->namelist[i].name!=NULL; i++)
			instr.write((RtAddress)pDesc->namelist[i].value,0);
		for (i=0; i<nBits; i++)
		{
			if (bits&(UCONST64(1)<<i))
				instr.write((RtAddress)pDesc->namelist[i].value,1);
		}
		break;

	//
	// ADD
	// Set only the fields specified, leave the others alone
	//
	case M_ADD:
		for (i=0; i<nBits; i++)
		{
			if (bits&(UCONST64(1)<<i))
				instr.write((RtAddress)pDesc->namelist[i].value,1);
		}
		break;

	//
	// REMOVE
	// Clear the fields specified, leave the others alone
	//
	case M_REMOVE:
		for (i=0; i<nBits; i++)
		{
			if (bits&(UCONST64(1)<<i))
				instr.write((RtAddress)pDesc->namelist[i].value,0);
		}
		break;
	default:
		ASSERT(FALSE);
	}

	return TRUE;
}

//
// LOAD type - Similar to NUM but customized for the load keywords.
// It accepts a 64 bit value and programs the load data, load bit,
// and load commnand.
//
//##ModelId=3FCF75D20295
BOOL
uramAssembler::parse_load(const s_Base* pData)
{
	const s_LOAD* pDesc = dynamic_cast<const s_LOAD*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_load\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Make sure only one load command per instruction
	//
	if (instr.flags&FLG_LCMD)
	{
		OutputError("load command already specified");
		return FALSE;
	}

	//
	// Get the value as text
	//
	txt_skip(DL_WHITESPACE "=");
	if (txt_token()==FALSE)
	{
		OutputError("Missing Value");
		return FALSE;
	}

	//
	// Convert the value and range check it.
	//
	UINT64 value;
	if (str2int64(cur_token, value)==FALSE)
	{
		OutputError("Invalid numeric value");
		return FALSE;
	}
	if (value<pDesc->minval || value>pDesc->maxval)
	{
		CString msg;
		msg.Format("value outside the range [0x%08X%08X,0x%08X%08X]",
			(unsigned)(pDesc->minval>>32),(unsigned)pDesc->minval,
			(unsigned)(pDesc->maxval>>32),(unsigned)pDesc->maxval);
		OutputError(msg);
		return FALSE;
	}

	//
	// Write the uram (loadcmd is a special case, only set load value)
	//
	if (pDesc->ldcode!=99)
	{
		instr.write(R_UR_LD_EN,1);
		instr.write(R_UR_LD_OPC,pDesc->ldcode);
	}
	instr.write(R_UR_LD_DAT0,(unsigned)value);
	instr.write(R_UR_LD_DAT1,(unsigned)(value>>32));
	instr.flags |= FLG_LCMD;

	return TRUE;
}

//
// GOTO type - Specific for the goto (i.e. call, goto, next if) keywords
//
//##ModelId=3FCF75D202C7
BOOL
uramAssembler::parse_goto(const s_Base* pData)
{
	const s_GOTO* pDesc = dynamic_cast<const s_GOTO*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_goto\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Write the branch operation
	//
	if (pDesc->ldcode!=s_GOTO::GT_NOLOAD)
	{
		if (instr.flags&FLG_OPC)
		{
			OutputError("Branch opcode already specified");
			return FALSE;
		}
		instr.write(R_UR_OPC,pDesc->ldcode);
		instr.flags |= FLG_OPC;
	}

	//
	// Parse the uram address to branch to.
	// This is disabled by setting minval==maxval
	//
	if (pDesc->minval!=pDesc->maxval)
	{
		if (instr.flags&FLG_ADDR)
		{
			OutputError("Address already specified");
			return FALSE;
		}
		txt_skip(DL_WHITESPACE "=");
		if (txt_token()==FALSE)
		{
			OutputError("Missing Value");
			return FALSE;
		}

		//
		// Convert the value and range check it.
		//
		UINT value;
		if (str2int(cur_token, value)==TRUE)
		{
			// numeric
			if (value<pDesc->minval || value>pDesc->maxval)
			{
				CString msg;
				msg.Format("value outside the range [0x%08X,0x%08X]",
					pDesc->minval,pDesc->maxval);
				OutputError(msg);
				return FALSE;
			}
			instr.write(R_UR_BRA_ADD,value);
		}
		else
		{
			// label reference - resolve at load time
			instr.label_ref=cur_token;
		}
		instr.flags |= FLG_ADDR;
	}

	return TRUE;
}

//
// For the "opcode" keyword. Just an ENUM type with a check
// if an opcode has already been specified.
//
//##ModelId=3FCF75D3003D
BOOL
uramAssembler::parse_opcode(const s_Base* pData)
{
	if (instr.flags&FLG_OPC)
	{
		OutputError("Branch opcode already specified");
		return FALSE;
	}
	instr.flags |= FLG_OPC;

	return parse_enum(pData);
}

//
// For the "loadcmd" keyword. Just an ENUM type with a check
// if a load command has already been specified.
//
//##ModelId=3FCF75D3006F
BOOL
uramAssembler::parse_loadcmd(const s_Base* pData)
{
	//
	// Make sure only one load command per instruction
	//
	if (instr.flags&FLG_LCMD)
	{
		OutputError("load command already specified");
		return FALSE;
	}
	instr.flags |= FLG_LCMD;

	return parse_enum(pData);
}

static en_pair cgfunc_codes[] =
{
	{  "A", 0 },
	{  "B", 0 },
	{  "C", 0 },
	{  "D", 0 },
	{  "E", 0 },
	{  "F", 0 },
	{ NUIL, 0 }
};

enum {
	CGFUNC_NOCHANGE=-1,
	CGFUNC_ILLEGAL=-2
};

//##ModelId=3FCF75D30278
int
uramAssembler::MapCgfuncCode(int chr)
{
	int func=CGFUNC_ILLEGAL;
	switch (chr)
	{
	case 'h' : func=0;
			   break;
	case 'i' : func=1;
			   break;
	case 'd' : func=2;
			   break;
	case '+' : func=3;
			   break;
	case '-' : func=4;
			   break;
	case 'p' : func=5;
			   break;
	case 'l' : func=6;
			   break;
	case 'x' : func=CGFUNC_NOCHANGE;
			   break;
	}
	return func;
}

//
// CGFUNC type - Counter Group function (main/alt)
//
//##ModelId=3FCF75D202EF
BOOL
uramAssembler::parse_cgfunc(const s_Base* pData)
{
	int x_func=CGFUNC_NOCHANGE;
	int y_func=CGFUNC_NOCHANGE;
	int z_func=CGFUNC_NOCHANGE;

	const s_CGFUNC* pDesc = dynamic_cast<const s_CGFUNC*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_cgfunc\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Parse the set of counters
	//
	UINT64 bits;
	UINT nBits;
	if (txt_bracket(cgfunc_codes,bits,nBits)==FALSE)
		return FALSE;

	//
	// Parse the counter function
	//
	txt_skip(DL_WHITESPACE "=");
	if (txt_token(DL_ALPHA DL_NUM "+-")==FALSE)
	{
		OutputError("Missing counter function");
		return FALSE;
	}
	z_func=MapCgfuncCode(cur_token[0]);
	if (z_func==CGFUNC_ILLEGAL)
	{
		CString msg;
		msg.Format("Illegal %scounter function",cur_token.GetLength()==1?"":"Z ");
		OutputError(msg);
		return FALSE;
	}
	switch (cur_token.GetLength())
	{
	case 1:
		y_func=z_func;
		x_func=z_func;
		break;
	case 3:
		y_func=MapCgfuncCode(cur_token[1]);
		if (y_func==CGFUNC_ILLEGAL)
		{
			OutputError("Illegal Y counter function",1);
			return FALSE;
		}
		x_func=MapCgfuncCode(cur_token[2]);
		if (x_func==CGFUNC_ILLEGAL)
		{
			OutputError("Illegal X counter function",2);
			return FALSE;
		}
		break;
	default:
		OutputError("Counter functions must be 1 or 3 characters");
		return FALSE;
	}

	//
	// Program the counter bits in uram
	//
	const cg_seg_regs* pRegs = pDesc->pRegs;
	for (UINT i=0; i<nBits; i++,pRegs++)
	{
		if ((bits&(UCONST64(1)<<i))==0)
			continue;
		if (x_func!=CGFUNC_NOCHANGE)
			instr.write(pRegs->xReg,x_func);
		if (y_func!=CGFUNC_NOCHANGE)
			instr.write(pRegs->yReg,y_func);
		if (z_func!=CGFUNC_NOCHANGE)
			instr.write(pRegs->zReg,z_func);
	}

	return TRUE;
}

//
// CGINV type - Counter Group Invert
//
//##ModelId=3FCF75D20317
BOOL
uramAssembler::parse_cginv(const s_Base* pData)
{
	const s_CGINV* pDesc = dynamic_cast<const s_CGINV*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_cginv\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Parse the set of counters
	//
	UINT64 bits;
	UINT nBits;
	if (txt_bracket(cgfunc_codes,bits,nBits)==FALSE)
		return FALSE;

	//
	// Parse the remaining text for each enabled counter
	// using parse_set(). Each counter rescans the same
	// text.
	//
	int pos = txt_getpos();
	for (unsigned i=0; i<nBits; i++)
	{
		if ((bits&(UCONST64(1)<<i))==0)
			continue;
		txt_setpos(pos);
		s_SET set(pDesc->set[i]);
		if (parse_set(&set)==FALSE)
			return FALSE;
	}

	return TRUE;
}

//
// CGLNK type - Counter Group Link
//
//##ModelId=3FCF75D20349
BOOL
uramAssembler::parse_cglnk(const s_Base* pData)
{
	const s_CGLNK* pDesc = dynamic_cast<const s_CGLNK*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_cglnk\n");
		ASSERT(FALSE);
		return FALSE;
	}

	//
	// Parse the set of counters
	//
	UINT64 bits;
	UINT nBits;
	if (txt_bracket(cgfunc_codes,bits,nBits)==FALSE)
		return FALSE;

	//
	// Parse the remaining text for each enabled counter
	// using parse_enum(). Each counter rescans the same
	// text.
	//
	int pos = txt_getpos();
	for (UINT i=0; i<nBits; i++)
	{
		if ((bits&(UCONST64(1)<<i))==0)
			continue;
		txt_setpos(pos);
		s_ENUM enuum(pDesc->reg[i],pDesc->pEnum);
		if (parse_enum(&enuum)==FALSE)
			return FALSE;
	}

	return TRUE;
}

//
// IF type - Overload of the SET type specific for the "if" keyword
//
//##ModelId=3FCF75D20371
BOOL
uramAssembler::parse_if(const s_Base* pData)
{
	// Parse as if branch
	if (parse_set(pData)==FALSE)
		return FALSE;

	// Promote the PC operation to be conditional
	UINT c = instr.read(R_UR_OPC);
	c |= 4;
	instr.write(R_UR_OPC,c);
	return TRUE;
}

//
// LVM type - Overload of the NUM type specific for the "lvm" keyword
//
//##ModelId=3FCF75D20399
BOOL
uramAssembler::parse_lvm(const s_Base* pData)
{
	if (instr.flags&FLG_AVM)
	{
		OutputError("Algorithmic vector mode already specified");
		return FALSE;
	}

	// Parse as if num
	if (parse_num(pData)==FALSE)
		return FALSE;

	instr.flags |= FLG_LVM;
	return TRUE;
}

//
// AVM type - Overload of the NUM type specific for the "avm" keyword
//
//##ModelId=3FCF75D203CB
BOOL
uramAssembler::parse_avm(const s_Base* pData)
{
	const s_LVMDATA* pDesc = dynamic_cast<const s_LVMDATA*>(pData);
	if (pDesc==NULL)
	{
		printf("Invalid description pointer to parse_lvmdata\n");
		ASSERT(FALSE);
		return FALSE;
	}

	if (instr.flags&FLG_LVM)
	{
		OutputError("LVM mode already specified");
		return FALSE;
	}

	//
	// Get the value as text
	//
	txt_skip(DL_WHITESPACE "=");
	if (txt_token()==FALSE)
	{
		OutputError("Missing Value");
		return FALSE;
	}

	//
	// Convert the value and range check it.
	//
	UINT64 value;
	if (str2int64(cur_token, value)==FALSE)
	{
		OutputError("Invalid numeric value");
		return FALSE;
	}
	if (value<pDesc->minval || value>pDesc->maxval)
	{
		CString msg;
		msg.Format("value outside the range [0x%08X%08X,0x%08X%08X]",
			(unsigned)(pDesc->minval>>32),(unsigned)pDesc->minval,
			(unsigned)(pDesc->maxval>>32),(unsigned)pDesc->maxval);
		OutputError(msg);
		return FALSE;
	}

	//
	// Write the uram
	//
	instr.write(R_PG_URAM9,(unsigned)value);
	instr.write(R_PG_URAM10,(unsigned)(value>>32));
	instr.flags |= FLG_AVM;

	return TRUE;
}

//
// MDSET type - Overload of the NUM type specific for the "mdset" keyword
//
//##ModelId=3FCF75D30015
BOOL
uramAssembler::parse_mdset(const s_Base* pData)
{
	// Parse as if num
	if (parse_num(pData)==FALSE)
		return FALSE;

	// Set the mdset bit
	instr.write(R_UR_MD_SET_EN,1);
	return TRUE;
}

//
// eset type - Set TSET and FSET to the same value
//
//##ModelId=3FCF75D30097
BOOL
uramAssembler::parse_eset(const s_Base* pData)
{
	// Parse as if num for UR_TS
	if (parse_num(pData)==FALSE)
		return FALSE;

	// Make UR_FS the same as UR_TS
	instr.write(R_UR_FS,instr.read(R_UR_TS));
	return TRUE;
}

////////////////////////////////////////////////////////////
// Data structure for counter group invert (s_CGINV class)
//
// 32_to_64_porting
static en_pair inv_a[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGAX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGAY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGAZ_INV) },
	{ NUIL, 0                   }
};
static en_pair inv_b[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGBX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGBY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGBZ_INV) },
	{ NUIL, 0                   }
};
static en_pair inv_c[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGCX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGCY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGCZ_INV) },
	{ NUIL, 0                   }
};
static en_pair inv_d[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGDX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGDY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGDZ_INV) },
	{ NUIL, 0                   }
};
static en_pair inv_e[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGEX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGEY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGEZ_INV) },
	{ NUIL, 0                   }
};
static en_pair inv_f[] =
{
	{  "X", reinterpret_cast<uintptr_t>(R_UR_CGFX_INV) },
	{  "Y", reinterpret_cast<uintptr_t>(R_UR_CGFY_INV) },
	{  "Z", reinterpret_cast<uintptr_t>(R_UR_CGFZ_INV) },
	{ NUIL, 0                   }
};
//##ModelId=3FCF75CC02E6
s_CGINV::s_CGINV()
{
	set[0]=inv_a;
	set[1]=inv_b;
	set[2]=inv_c;
	set[3]=inv_d;
	set[4]=inv_e;
	set[5]=inv_f;
};

////////////////////////////////////////////////////////////
// Data structure for counter group link (s_CGLNK class)
//

static en_pair lnk_enum[] =
{
	{ "none",  0 },
	{ "zy",    4 },
	{ "yz",    5 },
	{ "zyx",   6 },
	{ "yzx",   7 },
	{ "xz",    8 },
	{ "zx",    9 },
	{ "xzy",  10 },
	{ "zxy",  11 },
	{ "yx",   12 },
	{ "xy",   13 },
	{ "yxz",  14 },
	{ "xyz",  15 },
	{ NUIL,    0 }
};
//##ModelId=3FCF75CD002B
s_CGLNK::s_CGLNK()
{
	reg[0]=R_UR_CGA_LK;
	reg[1]=R_UR_CGB_LK;
	reg[2]=R_UR_CGC_LK;
	reg[3]=R_UR_CGD_LK;
	reg[4]=R_UR_CGE_LK;
	reg[5]=R_UR_CGF_LK;
	pEnum=lnk_enum;
};


////////////////////////////////////////////////////////////
// uramAssembler C interface
//

static uramAssembler the_asm;
static int pat_base;
static int pat_size;


STATUS
rt_asm_init(BOOL bDefaults)
{
	return the_asm.init(bDefaults)?OK:ERROR;
}

STATUS
rt_asm_uram(const char* text)
{
	return the_asm.compile(text)?OK:ERROR;
}

STATUS
rt_asm_load(UINT omni, int uramStart)
{
#ifdef Kalos_Tester
	const char funid[] = "rt_asm_load";
	if (rt_is_valid_omni(TRUE,omni,funid)==FALSE)
		return ERROR;
#endif
	return the_asm.load(omni,uramStart)?OK:ERROR;
}

void
rt_asm_set_profile(int baseAddr, int patsize)
{
	pat_base = baseAddr;
	pat_size = patsize;
}

// for debug only, displays the internal state
// of the assembler.
void
rt_asm_dump()
{
	the_asm.dump();
}

const OmniUramImage&
rt_asm_getUramImage( )
{
    return omniUramImage;
}

