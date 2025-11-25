#ifndef _URAM_ASSEMBLER_H
#define _URAM_ASSEMBLER_H

///////////////////////////////////////////////////////////
// Header file for the PG micro-ram assembler. Should only
// be included by the assembler itself. The public API
// is in include/rt_pg_uram.h.
//

#include <deque>
#include <map>

#include "rt_pg_uram.h"


#ifdef Kalos_Tester
#include <CString.h>
// #include "Include/Common/cscmndef.h"
#define TRACE rt_printf
#endif

using namespace std;

///////////////////////////////////////////////////////////
// General purpose map from name to number
//
//##ModelId=3FCF75B802F2
struct en_pair
{
    //##ModelId=3FCF75CB026D
	LPCSTR name;
    //##ModelId=3FCF75CB02B4
	uintptr_t value;		// 32_to_64_porting
};


///////////////////////////////////////////////////////////
// One micro-instruction
//
enum 
{ 
	FLG_OPC     = 0x0001,   // pc opcode specified
	FLG_ADDR    = 0x0002,   // branch address specified
	FLG_LCMD    = 0x0004,   // load command specified
	FLG_LVM     = 0x0008,   // lvm keyword specified
	FLG_AVM     = 0x0010,   // avm keyword specified
};

//##ModelId=3FCF75BC02A7
class uramInstruction
{
public:
    //##ModelId=3FCF75D3032C
    enum  { UI_NOADDRSET = -1 };

    //##ModelId=3FCF75D30386
	int addr;
    //##ModelId=3FCF75D3039A
	int lineno;
    //##ModelId=3FCF75D303B9
	CString text;
    //##ModelId=3FCF75D40022
	CString label_def;
    //##ModelId=3FCF75D40086
	CString label_ref;
    //##ModelId=3FCF75D400E0
	UINT flags;
    //##ModelId=3FCF75D40162
	rt_uram_instr urambits;
    //##ModelId=3FCF75D401BC
	rt_uram_instr urammask;
public:
    //##ModelId=3FCF75D4021F
	uramInstruction();
    //##ModelId=3FCF75D40229
	~uramInstruction();
    //##ModelId=3FCF75D40233
	uramInstruction(const uramInstruction& _ref);
    //##ModelId=3FCF75D40265
	uramInstruction& operator=(const uramInstruction& _ref);
    //##ModelId=3FCF75D40298
	void init(LPCSTR _text=(LPCSTR)NULL);
    //##ModelId=3FCF75D402D4
	void dump();
    //##ModelId=3FCF75D402DE
	void write(RtAddress reg, uintptr_t value);		// 32_to_64_porting
    //##ModelId=3FCF75D4032E
	UINT read(RtAddress reg);
};

///////////////////////////////////////////////////////////
// The assembler class
//

struct s_Base;

//##ModelId=3FCF75BC015D
class uramAssembler
{
public:
    //##ModelId=3FCF75D20096
	uramAssembler();
    //##ModelId=3FCF75D200A0
	~uramAssembler();
    //##ModelId=3FCF75D200AA
	BOOL init(BOOL bDefaults);
    //##ModelId=3FCF75D200D2
	BOOL load(UINT omni, int uramstart);
	// Compilers
public:
    //##ModelId=3FCF75D2010E
	BOOL compile(const char* _text);
protected:
    //##ModelId=3FCF75D20136
	BOOL label_scan();
    //##ModelId=3FCF75D2015E
	BOOL keyword_scan();

	// Keyword Parsers
protected:
    //##ModelId=3FCF75BC01CB
	typedef BOOL (uramAssembler::*PARSE_PTR)(const s_Base* pData);
    //##ModelId=3FCF75D20172
	void add(LPCSTR keyword, PARSE_PTR parse_func, s_Base* pData);
    //##ModelId=3FCF75D201D6
	BOOL parse_bool(const s_Base* pData);
    //##ModelId=3FCF75D20208
	BOOL parse_enum(const s_Base* pData);
    //##ModelId=3FCF75D20231
	BOOL parse_num(const s_Base* pData);
    //##ModelId=3FCF75D20263
	BOOL parse_set(const s_Base* pData);
    //##ModelId=3FCF75D20295
	BOOL parse_load(const s_Base* pData);
    //##ModelId=3FCF75D202C7
	BOOL parse_goto(const s_Base* pData);
    //##ModelId=3FCF75D202EF
	BOOL parse_cgfunc(const s_Base* pData);
    //##ModelId=3FCF75D20317
	BOOL parse_cginv(const s_Base* pData);
    //##ModelId=3FCF75D20349
	BOOL parse_cglnk(const s_Base* pData);
    //##ModelId=3FCF75D20371
	BOOL parse_if(const s_Base*  pData);
    //##ModelId=3FCF75D20399
	BOOL parse_lvm(const s_Base* pData);
    //##ModelId=3FCF75D203CB
	BOOL parse_avm(const s_Base* pData);
    //##ModelId=3FCF75D30015
	BOOL parse_mdset(const s_Base* pData);
    //##ModelId=3FCF75D3003D
	BOOL parse_opcode(const s_Base* pData);
    //##ModelId=3FCF75D3006F
	BOOL parse_loadcmd(const s_Base* pData);
    //##ModelId=3FCF75D30097
	BOOL parse_eset(const s_Base* pData);

	// Keyword map
public:
    //##ModelId=3FCF75BC0211
	typedef map<const CString, pair<PARSE_PTR,const s_Base*> > t_keyword_map;
    //##ModelId=3FCF75BC024D
	typedef deque<uramInstruction> t_pattern;	
protected:
    //##ModelId=3FCF75D10081
	t_keyword_map keyword_map;
	// Current pattern
    //##ModelId=3FCF75D100D2
	t_pattern pattern;

	// Text scanners
protected:
    //##ModelId=3FCF75D300C9
	void init_text_routines(LPCSTR text);
    //##ModelId=3FCF75D300F1
	void txt_skip(LPCSTR delims);
    //##ModelId=3FCF75D30124
	BOOL txt_find(LPCSTR delims);
    //##ModelId=3FCF75D30156
	BOOL txt_token();
    //##ModelId=3FCF75D3016A
	BOOL txt_token(LPCSTR charset);
    //##ModelId=3FCF75D30192
	void txt_rskip(LPCSTR delims);
    //##ModelId=3FCF75D301C4
	BOOL txt_rtoken();
    //##ModelId=3FCF75D301D8
	int txt_getpos();
    //##ModelId=3FCF75D301E2
	void txt_setpos(int pos);
    //##ModelId=3FCF75D30214
	BOOL txt_bracket(const en_pair* pMap, UINT64& result, UINT& nBits);
    //##ModelId=3FCF75D30278
	int MapCgfuncCode(int chr);

	// Diagnostics
protected:
    //##ModelId=3FCF75D302A0
	void OutputError(LPCSTR msg, int offset=0);
public:
    //##ModelId=3FCF75D302F0
	void dump();

	// Attributes
protected:
    //##ModelId=3FCF75D10135
	BOOL defaults_opt;
    //##ModelId=3FCF75D10167
	int cur_addr;
    //##ModelId=3FCF75D1018F
	BOOL bError;
    //##ModelId=3FCF75D101C2
	uramInstruction instr;
    //##ModelId=3FCF75D10212
	LPCSTR tptr;          // current scan position in text
    //##ModelId=3FCF75D10276
	LPCSTR pos_token;     // position of token start
    //##ModelId=3FCF75D102DA
	LPCSTR pos_begin;     // position of start of text
    //##ModelId=3FCF75D1033E
	CString cur_token;    // current token
    //##ModelId=3FCF75D103AC
	CString cur_keyword;  // current keyword
    //##ModelId=3FCF75D20028
	int lineno;           // scan line number
    //##ModelId=3FCF75D20064
	BOOL bRelocated;      // flag indicating relocation
};

#endif

