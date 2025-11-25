#ifndef RDBUPARSE_HXX
#define RDBUPARSE_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Class definitions for TMS RDBU parsing.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdarg.h>
#include <time.h>
#include "Basics.hxx"
#include "tms/util/rdbu_tms/StringArray.hxx"


#define RETURN_WARN(x) return -x
#define RETURN_ERROR(x) return x
#define RETURN_PASS() return 0
#define PASS_PARSE(elem, field, value, file, line) \
	{ \
		int rv = elem.parse( field, value, file, line ); \
		if( rv ) return rv; \
	}

#define BOARD_FIELDS			"BOARD,BUS,ADDRESS,REVISION,REGCOUNT,INHERIT,PERTPA," \
								"GRAPHICS,BUSTYPE,NOTES,NOINC,NODISP,DEFINE,BITCLEAR," \
								"HISTORY,REG,MEM"
#define REGISTER_FIELDS			"REG,ALIAS,NAME,ADDRESS,FFON,FFOFF,DPON,DPOFF,NOTES," \
								"HISTORY,BUS,EXCEPTION,BDID,VCON,DATA"
#define MEMORY_FIELDS			"MEM,ALIAS,NAME,ADDRESS,NOTES,HISTORY,BUS,EXCEPTION"
#define DATA_FIELDS				"DATA,LSB,CONTROL,SIM,TWOSCOMP,RANGE,SECURE,RESETREG,CATCH"
#define DATA_PARAM_FIELDS		"DATA,CONTROL"
#define REG_ADDR_TYPE_FIELDS	"ADDRESS,NUMINSTANCES,TOTINSTANCES,SHIFT,ADDRCALC"
#define MEM_ADDR_TYPE_FIELDS    "POINTERPORT,POINTERADDRESS,AUTOINCREMENT,SIZE"

#define ALL_FIELDS      BOARD_FIELDS "," REGISTER_FIELDS "," MEMORY_FIELDS "," \
						DATA_FIELDS "," DATA_PARAM_FIELDS "," REG_ADDR_TYPE_FIELDS "," \
						MEM_ADDR_TYPE_FIELDS ",EOF"

#define EXCEPTIONS		"A,C,P,D,T,F,HR,HW,SR,SW,HB,SB"


enum ReadWrite { RW_UNKNOWN = -1, RW_NONE = 0, RW_READ = 1, RW_WRITE = 2, RW_BOTH = 3 };

enum DataBehavior { DB_UNKNOWN = -1, DB_NONE = 0, DB_READ = 1, DB_WRITE = 2, DB_BOTH = 3,
	DB_PROTECT = 4, DB_POWERUP_CLEAR = 8, DB_SYS_RESET_CLEAR = 16, DB_INIT_CLEAR = 32,
	DB_BUSY_CLEAR = 64 };

enum OutputMode { OM_UNKNOWN = -1, OM_CODE = 0 };

enum old_bool { FALSE = 0, TRUE = 1 };

ReadWrite str_to_ReadWrite(const char *type);
const char *ReadWrite_to_str(ReadWrite type);
DataBehavior str_to_DataBehavior(const char *type);

class Board;
class BoardRegAlias;
class Register;
class Memory;
class Date;
class History;
class Data;
class DataParam;
class LSBElem;
class ControlElem;
class Exception;
class RangeElem;
class RegisterAlias;
class BaseAddress;

class RDBUElem : public ArrayElem {
private:
	String *file_name;
	String  section;
	int     line_num;
public:

	RDBUElem() : ArrayElem(), file_name( NULL ), section(), line_num( 0 ) { }
	RDBUElem(const char *sect) : ArrayElem(), file_name( NULL ), section(sect),
           line_num( 0 ) { }
 	~RDBUElem() { }

	int parse(String &/* field */, String & /* value */, String &file, int line) {
		file_name = &file;
		line_num = line;
		RETURN_PASS();
	}

	void error(const char *msg, ...) {
		va_list args;

		va_start(args, msg);
		fprintf(stderr, "Error in %s definition (File: \"%s\" line: %d):\n  ", (const char*) section,
				(const char*) *file_name, line_num);
		vfprintf(stderr, msg, args);
		fprintf(stderr, "\n");
		va_end(args);
	}

	void warning(const char *msg, ...) {
		va_list args;

		va_start(args, msg);
		fprintf(stderr, "Warning in %s definition (File: \"%s\" line: %d):\n  ", (const char*) section,
				(const char*) *file_name, line_num);
		vfprintf(stderr, msg, args);
		fprintf(stderr, "\n");
		va_end(args);
	}
};

class NamedRDBUElem : public RDBUElem {
private:
	String  name;
public:
	NamedRDBUElem() : RDBUElem(), name() { }
	NamedRDBUElem(const char *sect) : RDBUElem(sect), name() { }
	~NamedRDBUElem() { }

	String& Name(void) { return name; }

	int operator ==(const NamedRDBUElem &elem) const {
		return ( name == elem.name );
	}
};



class RegAddrType : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	int            def_instances;
	int            def_tot_instances;
	int            def_shift;
	int            def_addr_calc_func;
	int            instances;
	int            tot_instances;
	int            shift;
	String         addr_calc_func;

	static StringArray fields;

	void CompositeWith(RegAddrType &main);
public:
	enum RegAddrField { RAF_UNKNOWN = -1, RAF_ADDRESS = 0, RAF_NUMINSTANCES,
		RAF_TOTINSTANCES, RAF_SHIFT, RAF_ADDRCALC };
		
	int parse(String&, String&, String&, int);

	RegAddrType() : RDBUElem("Address"), def_instances(0),
           def_tot_instances(0), def_shift(0), def_addr_calc_func(0),
           instances(1), tot_instances(0), shift(0), addr_calc_func()
            {}
	~RegAddrType() { }

	RegAddrField FieldToEnum(String &str) { return (RegAddrField) fields.member(str); }
};

class MemAddrType : public RegAddrType {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
        int            def_pointer_address;
        int            def_pointer_port_address;
        int            def_auto_increment_address;
        int            def_size;
	unsigned int  pointer_address;
	unsigned int  pointer_port_address;
	unsigned int  auto_increment_address;
	unsigned int  size;

	static StringArray fields;

	void CompositeWith(RegAddrType &main);
public:
	enum MemAddrField { MAF_UNKNOWN = -1, MAF_POINTERPORT = 0, MAF_POINTERADDRESS,
		MAF_AUTOINCREMENT, MAF_SIZE };
		
	int parse(String&, String&, String&, int);

      MemAddrType();
	~MemAddrType() { }
	MemAddrField FieldToEnum(String &str) { return (MemAddrField) fields.member(str); }
};

class Date : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	time_t unix_time;
public:
	int parse(String&, String&, String&, int);

	Date() : RDBUElem("Date"), unix_time(-1) { };
	~Date() { };

	String DateString(void);
};

class BaseAddress : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
public:
	enum HardSoft { HS_UNKNOWN = -1, HS_HARDWARE = 0, HS_SOFTWARE };
protected:
	unsigned int   relative_address;
	HardSoft       hs_mode;
	ReadWrite      read_write;

	static StringArray format_codes;
public:	
	int parse(String&, String&, String&, int);

	BaseAddress() : RDBUElem("BaseAddress"), read_write(RW_NONE), hs_mode(HS_UNKNOWN),
		relative_address(0) { };
	~BaseAddress() { };
};

class Board : public NamedRDBUElem {
protected:
	old_bool OutputCode(void);
protected:
	StringArray          board_aliases;
	int                  bus_addr_size;
	int                  bus_data_size;
	int                  revision;
	unsigned int         base_address;
	RegAddrType          address_type;
	int                  reg_count;
	String               inherit_board;
	int                  boards_per_tpa;
	String               per_tpa_name;
	String               graphics_file;
	String               notes;
	old_bool             no_include;
	old_bool             no_display;
	old_bool             bit_clear;
	Array<Register>      registers;
	Array<Memory>        memories;
	int                  board_id_reg_num;
	unsigned int         board_id;
	Array<BoardRegAlias> reg_aliases;
	Array<History>       history;
	Date                 last_mod;

	enum IntState { IS_UNKNOWN = -1, IS_BOARD = 0, IS_REGISTER, IS_MEMORY, IS_ADDRESS };
	IntState            internal_state;

	static StringArray fields;

public:
	// RF_REG is part of the board description to flag the seperate registers
	enum BoardField { BF_UNKNOWN = -1, BF_BOARD = 0, BF_BUS, BF_ADDRESS, BF_REVISION,
		BF_REGCOUNT, BF_INHERIT, BF_PERTPA, BF_GRAPHICS, BF_BUSTYPE, BF_NOTES,
		BF_NOINC, BF_NODISP, BF_DEFINE, BF_BITCLEAR, BF_HISTORY, BF_REG, BF_MEM };
		
	int parse(String&, String&, String&, int);
	
      Board();
      ~Board();

	old_bool Output(OutputMode);
	BoardField FieldToEnum(String &str) { return (BoardField) fields.member(str); };
};

class BoardRegAlias : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	String         base_name;
	String         board_name;
public:
	int parse(String&, String&, String&, int);
    
      BoardRegAlias()
         : NamedRDBUElem("Board (Register Alias)"),
           base_name(),
           board_name() { };
	~BoardRegAlias() { };
};

class Exception : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	unsigned int exceptions;

	static StringArray ex_fields;
public:
	enum ExceptionType { ET_UNKNOWN = -1, ET_ALL = 0, ET_CALIBRATION, ET_PARAMCHECK,
		ET_DYNAMICCFG, ET_TCCALLBACK, ET_TCCALLBACKD, ET_READ_HW, ET_WRITE_HW,
		ET_READ_SIM, ET_WRITE_SIM,
		// These two are actually multiple exceptions therefore they should always
		//   be last on the list
		ET_BOTH_HW, ET_BOTH_SIM };

	int parse(String&, String&, String&, int);
		
	Exception() : RDBUElem("Data (Exception)"), exceptions(0) { };
	~Exception() { };

	int is_exception(ExceptionType etype) {
		return ( ( 1 << etype ) & exceptions ) != 0;
	}

	ExceptionType ExceptionToEnum(String &str) { return (ExceptionType) ex_fields.member(str); };
	const char* EnumToException(ExceptionType val) {
		return val<0 ? "UNKNOWN" : (const char*) ex_fields[val];
	};
};

class Register : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	BaseAddress          base_address;
	Array<RegisterAlias> aliases;
	String               title;
	RegAddrType          address_type;
	String               notes;
	Array<History>       history;
	Date                 last_mod;
	int                  bus_addr_size;
	int                  bus_data_size;
	Array<Data>          data;
	Exception            exception;
	old_bool             bdid_flag;

	enum IntState { IS_UNKNOWN = -1, IS_REGISTER = 0, IS_DATA, IS_ADDRESS };
	IntState       internal_state;
	
	static StringArray fields;

public:
	// DF_DATA is part of the board description to flag the seperate datas
	enum RegisterField { RF_UNKNOWN = -1, RF_REG = 0, RF_ALIAS, RF_NAME, RF_ADDRESS,
		RF_FFON, RF_FFOFF, RF_DPON, RF_DPOFF, RF_NOTES, RF_HISTORY, RF_BUS,
		RF_EXCEPTION, RF_BDID, RF_VCON, RF_DATA};
		
	int parse(String&, String&, String&, int);

      Register()
         : NamedRDBUElem("Register"), aliases(), title(), address_type(),
           notes(), history(), last_mod(), bus_addr_size(-1), bus_data_size(-1),
           data(), exception(), bdid_flag(FALSE), internal_state(IS_REGISTER) { }
	~Register();
	RegisterField FieldToEnum(String &str) { return (RegisterField) fields.member(str); }
	
	Register & operator =( const Register &other);
};

class Memory : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	BaseAddress          base_address;
	Array<RegisterAlias> aliases;
	String               title;
	MemAddrType          address_type;
	String               notes;
	Array<History>       history;
	Date                 last_mod;
	Exception            exception;
	int                  bus_addr_size;
	int                  bus_data_size;

	enum IntState { IS_UNKNOWN = -1, IS_MEMORY = 0, IS_ADDRESS };
	IntState       internal_state;
	
	static StringArray fields;

public:
	enum MemoryField { MF_UNKNOWN = -1, MF_MEM = 0, MF_ALIAS, MF_NAME, MF_ADDRESS,
		MF_NOTES, MF_HISTORY, MF_BUS, MF_EXCEPTION };

	int parse(String&, String&, String&, int);

      Memory()
         : NamedRDBUElem("Memory"), base_address(), aliases(), title(),
           address_type(), notes(), history(), last_mod(), exception(),
           bus_addr_size(-1), bus_data_size(-1), internal_state(IS_MEMORY) { }
	~Memory();
	MemoryField FieldToEnum(String &str) { return (MemoryField) fields.member(str); }
	
	Memory &operator =(const Memory &);
};

class Data : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
	friend class ControlElem;
protected:
	String             title;
	Array<DataParam>   data_params;
	String             lsb_field_name;
	int                lsb_start;
	int                lsb_stop;
	Array<LSBElem>     lsb_elems;
	ReadWrite          sim_rw;
	old_bool           twoscomp;
	Array<RangeElem>   range_elems;
	old_bool           secure;
	String             rr_enum_name;
	String             rr_elem_name;
	old_bool           catch_flag;
	int                catch_multiplier;

	static StringArray fields;
	
public:
	enum DataField { DF_UNKNOWN = -1, DF_DATA = 0, DF_LSB, DF_CONTROL, DF_SIM, DF_TWOSCOMP,
		DF_RANGE, DF_SECURE, DF_RESETREG, DF_CATCH };

	int parse(String&, String&, String&, int);
		
	Data() : RDBUElem("Data"), title(), data_params(), lsb_field_name(),
           lsb_start(0), lsb_stop(0), lsb_elems(), twoscomp(FALSE),
           range_elems(), secure(FALSE), rr_enum_name(), rr_elem_name(),
           catch_multiplier(0), sim_rw(RW_NONE) { };
	~Data() { };
	DataField FieldToEnum(String &str) { return (DataField) fields.member(str); };
	Data & operator =(const Data&);
};

class DataParam : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	DataBehavior        data_behavior;
	int                 low_bit;
	int                 high_bit;
	int                 protect_bit;
	String              param_title;
	Array<ControlElem>  control_elems;

	static StringArray fields;

public:
	enum DataParamField { DPF_UNKNOWN = -1, DPF_DATA = 0, DPF_CONTROL };

	int parse(String&, String&, String&, int);
		
	DataParam() : NamedRDBUElem("Data"), low_bit(-1), high_bit(-1), protect_bit(-1),
           param_title(), control_elems(), data_behavior(DB_NONE) { };
	~DataParam() { };
	DataParamField FieldToEnum(String &str) { return (DataParamField) fields.member(str); };

	unsigned int mask(void) {
		return make_mask(high_bit, low_bit);
	}

	int shift(void) {
		return (( high_bit < 0 || low_bit < 0 )? 0 : low_bit);
	}
	DataParam & operator =(const DataParam&);
};

class LSBElem : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:	
	double         lsb;
	String         lsb_unit;
public:
	int parse(String&, String&, String&, int);
    
	LSBElem() : RDBUElem("Data (LSB)"), lsb(0.0), lsb_unit() { };
	~LSBElem() { };
};

class ControlElem : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	DataParam      *data_param;
	int             bit_setting;
	String          sel_name;
	String          description;
public:
	int parse(String&, String&, String&, int);

	ControlElem() : RDBUElem("Data (Control)"), data_param(NULL),
		bit_setting(0), sel_name(), description() { };
	~ControlElem() { };
};

class RangeElem : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	int            high_bit;
	int            low_bit;
	double         lsb;
	double         base_offset;
	double         lower_limit;
	double         upper_limit;
	String         unit_name;
	String         parameter_name;
	String         exception_function;
public:
	int parse(String&, String&, String&, int);
    
      RangeElem()
         : NamedRDBUElem("Data (Range)"), high_bit( 0 ), low_bit( 0 ),
           lsb( 0.0 ), base_offset( 0.0 ), lower_limit( 0.0 ),
           upper_limit( 0.0 ), unit_name(), parameter_name(),
            exception_function() { }
	~RangeElem() { };
	RangeElem & operator =(const RangeElem &other);
};

class History : public RDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	Date           date;
	String         author;
	String         entry;
public:
	int parse(String&, String&, String&, int);
    
	History() : RDBUElem("History"), date(), author(), entry() { };
	~History() { };
	History & operator =(const History&);
};

class RegisterAlias : public NamedRDBUElem {
	// This is done to allow for easy reads, do not write data to this from class Board
	friend class Board;
protected:
	BaseAddress    base_address;
	String         board_name;
public:
	int parse(String&, String&, String&, int);
    
      RegisterAlias() : NamedRDBUElem("Register (Alias)"), base_address(),
            board_name() { };
	~RegisterAlias() { };
	RegisterAlias &operator =(const RegisterAlias&);
};

#endif /* RDUBPARSE_HXX */
