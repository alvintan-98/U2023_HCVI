/*---------------------------------------------------------------------------------------
File:		DATALOG.H
History:	
11/02/04	jnr		Cleaned up dead code
06/02/06 vsinenko FREmn11077 - STDF Set function missing for TSR.TST_TYP
09/20/06    jnr		FREmn11176: added new supplement struct to test_header
09/20/06    jnr     Organized API's into categories (internal,external,obsolete). Changed
					return types of several API's. Added try/catch blocks for memory allocations
					and max sites validation.
03/16/09	sboyajya	BEAam21872: Allow access to change the subtest name for generation of a trasform file
 ---------------------------------------------------------------------------------------*/

#ifndef INC_DATALOG
#define INC_DATALOG

#ifndef TEST_EXE
#include "control.h" 
#include "sharedef.h" 
#endif
#include "misc.h"

// Type of writes to the datalog file
#ifdef UTILITIES_DLL
#define UTILITIES_API		__declspec(dllexport)
#define UTILITIES_DATA	extern __declspec(dllexport)
#define UTILITIES_CLASS	__declspec(dllexport)
#else
#define UTILITIES_API		__declspec(dllimport)
#define UTILITIES_DATA	extern __declspec(dllimport)
#define UTILITIES_CLASS	__declspec(dllimport)
#endif

//Exceptions that may occur during program load
class ExceededMaxSitesException{public:ExceededMaxSitesException(){};};
class AllocateMemoryForDlogStructException{public:AllocateMemoryForDlogStructException(){};};
class AllocateMemoryForLimitsException{public:AllocateMemoryForLimitsException(){};};

enum	
{
	WRITE_DLOG_DATA,
	NO_DLOG_ENTRY			// No actual results filed for the above device
};
#ifdef TEST_EXE
struct datalog_selections // From SUPERVSE.H
{
	char			passed_devices;		// TRUE if this option available
	char			failed_devices;		// TRUE if this option available
	char			cont_on_fail;		// TRUE if this option available
};
#endif

// *************************************************************************
// From DATALOG.H
#define UNKNOWN_RESULT	0xFE	// Put into <passed_failed> before result known
#define FAILED_TEST		0xFF	// Put into <passed_failed> upon failure

#define MAX_SITES_FOR_DATALOG 128

enum // Define values that can be passed to display results to calculate power
{
	POWER_TERRA,
    POWER_GIGA,
	POWER_MEGA,
	POWER_KILO,
	POWER_UNIT,
	POWER_MILLI,
	POWER_MICRO,
	POWER_NANO,
	POWER_PICO,
	POWER_FEMTO,
	POWER_HEX			// Special Case for Datalogging Hex Values 18th July 1994
};

// These are going to be added into all Log and Datalog Files IF the
// <operator_config_def.flags.user_strings_included> bit is set. (This will
// be the normal case from now on, this bit will be false in all old files).
// It is intended that these strings are for general purpose, ie filling in
// blank fields in STDF files.
// 16th Sept 1995
typedef char str_arr[30];

// Bin translation table - translates S/W bin number to actual hardware bin
#ifndef HANDLER_EXPORTS
struct standard_file
{
	unsigned char	translation[MAX_SW_BINS];
};

struct user_strings
{
	str_arr				string[10];
	str_arr				desc[10];		// Description of above strings
	char				handler_name[30];
	standard_file		trans;
};
#endif

struct TestHeaderSupplement 
{	
	//this new struct will allow useful data to be transfered from test.exe (user code) to asl.exe

	//IMPORTANT:--------------------------------------------------------------------------------------------- 
	//the size of this struct can NEVER exceed 134 BYTES [sizeof(version) + sizeof(test_time) + sizeof(padding)] 
	//otherwise memory corruption will occur when reading/writing to the binary database. 
	//Use the "padding" space to add new data in the future. If for some reason we need 
	//more than 134 BYTES, activate m_status_bit4 and create and allocate the space accordingly
	//-------------------------------------------------------------------------------------------------------
	
	short version; 	  //version of the TestHeaderSupplement 
	float test_time;  //total test time in mS per device (as reported in the datalog)
	char chDataLogType;//this is used for datalog type (0 - old, 1 - new(Herakles), 2 - last result of 1 run)
	//add new items here...
	char padding[127];//extra space for future needs
	//remember to subtract the size of the new data (added to this struct) from the padding
};

struct dos_test_header			// Put out to file for each test performed
{
	unsigned char			write_type;
	time_t					now;
	unsigned char			hundreths;
	unsigned short			device_num;
	short					ret_val;
	unsigned char			bin_num;
	unsigned short			serial_num;
};

struct test_header			// Put out to file for each test performed
{
	unsigned char			write_type;
	time_t					now;
	unsigned char			hundreths;
	long					device_num;
	short					ret_val;
	unsigned char			bin_num;
	long					serial_num;
	short                   x_coordinate;
	short					y_coordinate;
	TestHeaderSupplement    test_header_supplement;
};

#ifndef TEST_EXE
#ifndef HANDLER_MGR_EXE
class TestHeader : public StoredObject 
{
public:
	TestHeader (void)
	{
		MemSet (&m_nt_test_header,0,sizeof(m_nt_test_header));
		m_status_bit4 = 1; //test_name is added to dlog_entry struct
		m_status_bit5 = 1; //added supplement struct to test_header 
		m_status_bit6 = 1; //added XY coords in test_header
		m_status_bit7 = 1; //NT test_header
	};

	~TestHeader (void){	};

	long GetStorageSizeBytes (void)
	{
		if (m_status_bit7) 
		{
			if (m_status_bit6)
			{
				if(m_status_bit5)
					return sizeof (m_nt_test_header);
				else
					return sizeof(m_nt_test_header) - sizeof(TestHeaderSupplement);
			}
			else				
				return (sizeof (m_nt_test_header) - (sizeof (x_coordinate) + sizeof (y_coordinate)) - sizeof(TestHeaderSupplement));
		}
		else
		{
			return sizeof (m_dos_test_header);
		}
	};

	long SaveToBuffer (void *buffer)
	{
		if (m_status_bit7)
		{
			if (m_status_bit6)
			{
				if(m_status_bit5)
				{					
					MemMove (buffer,&m_nt_test_header,sizeof(m_nt_test_header));					
					return sizeof (m_nt_test_header);
				}
				else
				{
					long temp = sizeof (m_nt_test_header) - sizeof(TestHeaderSupplement);
					MemMove (buffer,&m_nt_test_header,temp);
					return temp;
				}
			}
			else
			{
				long temp = sizeof (m_nt_test_header) - sizeof (x_coordinate) - sizeof (y_coordinate) - sizeof(TestHeaderSupplement);
				MemMove (buffer,&m_nt_test_header,temp);
				return temp;
			}
		}
		else
		{
			MemMove (buffer,&m_dos_test_header,sizeof(m_dos_test_header));
			return sizeof (m_dos_test_header);
		}
	};

	long LoadFromBuffer (const void *buffer)
	{
			MemMove (&m_status,buffer,1);

		if (m_status_bit7)
		{
			if (m_status_bit6)
			{
				if(m_status_bit5)
				{				
					MemMove (&m_nt_test_header,buffer,sizeof (m_nt_test_header));
					return sizeof(m_nt_test_header);	
					
				}
				else
				{
					long temp = sizeof (m_nt_test_header) - sizeof(TestHeaderSupplement);
					MemMove (&m_nt_test_header,buffer, temp);
					return temp;
				}
			}
			else
			{
				long temp = sizeof (m_nt_test_header) - sizeof (x_coordinate) - sizeof (y_coordinate) - sizeof(TestHeaderSupplement);
				MemMove (&m_nt_test_header,buffer, temp);
				return temp;
			}
		}
		else
		{
			// Convert
			struct dos_test_header tmp_dos_test_header;
			MemMove (&tmp_dos_test_header,buffer,sizeof(m_dos_test_header));
			
			// convert utility
			m_nt_test_header.write_type = tmp_dos_test_header.write_type;
			m_nt_test_header.now		= tmp_dos_test_header.now;
			m_nt_test_header.hundreths  = tmp_dos_test_header.hundreths;
			m_nt_test_header.device_num = tmp_dos_test_header.device_num;
			m_nt_test_header.ret_val    = tmp_dos_test_header.ret_val;
			m_nt_test_header.bin_num    = tmp_dos_test_header.bin_num;
			m_nt_test_header.serial_num = tmp_dos_test_header.serial_num;
			return sizeof (m_dos_test_header);
		}
	};

	void Get_test_header (test_header &th)
	{
		MemMove (&th,&m_nt_test_header,sizeof(m_nt_test_header));
	};

public:
	union 
	{
		struct
		{
			union
			{
				BYTE m_status;
				struct
				{
					BYTE m_status_bit0 : 1;
					BYTE m_status_bit1 : 1;
					BYTE m_status_bit2 : 1;
					BYTE m_status_bit3 : 1;
					BYTE m_status_bit4 : 1;
					BYTE m_status_bit5 : 1;
					BYTE m_status_bit6 : 1;
					BYTE m_status_bit7 : 1;
				};
			};
		};

		struct dos_test_header m_dos_test_header;
		union 
		{
			struct test_header m_nt_test_header;
			struct 
			{
				unsigned char			write_type;
				time_t					now;
				unsigned char			hundreths;
				long					device_num;
				short					ret_val;
				unsigned char			bin_num;
				long					serial_num;
				short                   x_coordinate;
				short					y_coordinate;
				TestHeaderSupplement    test_header_supplement;
			};
		};
	};
};
#endif //HANDLER_MGR_EXE
#endif //TEST_EXE

struct dlog_entry			// After the test_header this is written for each test.
{							
	char					valid_value;
	char					passed_fail;
	float					measured_value;
	char					power;
	unsigned char			prescript_length;
	unsigned char			postscript_length;
	char					test_name[16];
};

#ifndef TEST_EXE
#ifndef HANDLER_MGR_EXE
class DlogEntry 
{
public:
	long GetStorageSizeBytes (BYTE status_bit4)
	{
		if (status_bit4) 
			return sizeof (dlog_entry);
		else
			return sizeof(dlog_entry) - 16;
	};
};
#endif //HANDLER_MGR_EXE
#endif //TEST_EXE

struct datalog_struct
{
	char 					part_number[17];
	char 					date_tested[9];
	char 					time_tested[9];
	char 					batch_number[17];
	unsigned short			start_serial;
	unsigned short			total_devices;
	unsigned short			current_device;
	char					operator_name[21];
	char					operator_id[17];
};

///////////////////////////////////////////////////////////////////
// WARNING - Do not modify this structure (dlog_test) unless you
//           also update the below function:
//				DOS_dlog_test_translate ()
struct dlog_test
{
	char					test_name[16];
	char                    user_test_number[16];
	union 	{
		float				f_measured_value;
		unsigned short		u_measured_value;
			};
	unsigned char			passed_fail;
	char					max_limit_active;
	char					min_limit_active;
	union	{
		float				f_max_limit_val[MAX_PASS_BINS];
		//unsigned short	u_max_limit_val[MAX_PASS_BINS];
			};
	union	{
		float				f_min_limit_val[MAX_PASS_BINS];
		//unsigned short	u_min_limit_val[MAX_PASS_BINS];
			};
	char			units[7];
	char			note[13];
	void			(*actual_test)();
	short			bin;
	short			sub_test_no;
	char			display_results;
	char			results_valid;
	char			power;
	// The following string has to be the last in the structure since when
	// loading a limits file it must not copied, and it is simpler if I can
	// take the size of the structure and subtract the length of
	// pretest_comment.
	char			pretest_comment[80];
};
struct DOS_dlog_test
{
	char					test_name[10];
	union 	{
		float				f_measured_value;
		unsigned short		u_measured_value;
			};
	unsigned char			passed_fail;
	char					max_limit_active;
	char					min_limit_active;
	union	{
		float				f_max_limit_val[MAX_PASS_BINS];
		//unsigned short	u_max_limit_val[MAX_PASS_BINS];
			};
	union	{
		float				f_min_limit_val[MAX_PASS_BINS];
		//unsigned short	u_min_limit_val[MAX_PASS_BINS];
			};
	char			units[7];
	char			note[13];
	void			(*actual_test)();
	short			bin;
	short			sub_test_no;
	char			display_results;
	char			results_valid;
	char			power;
	// The following string has to be the last in the structure since when
	// loading a limits file it must not copied, and it is simpler if I can
	// take the size of the structure and subtract the length of
	// pretest_comment.
	char			pretest_comment[80];
};

inline void DOS_dlog_test_translate(const DOS_dlog_test* s, dlog_test* d)
{
	BYTE* dest = (BYTE*)d; //pointer math is wrong unless we do this.
	BYTE* source = (BYTE*)s;

	MemMove (dest, source,10);	// char test_name[] 16 in NT, 10 in DOS
	int offset_dest = 16;

	MemSet (dest + offset_dest,0,16); // user_test_number[16]

	int offset_source = 10;
	offset_dest += 16;

	//From this point on (dest + 32 bytes, source + 32 bytes) the two structures are the same
	MemMove (dest + offset_dest, source + offset_source, sizeof(DOS_dlog_test)-offset_source);
}
#ifdef TEST_EXE
class UTILITIES_CLASS Datalog
{
private:
	//these "private" members are either OBSOLETE or for INTERNAL use only and
	//should not be used in customer programs.
	unsigned short	result_count,device_fail,no_of_tests;
	FILE			*out;

public:
	//INTERNAL Members - these members are not intended to be accessed by the user (even though they
	//                   are declared public).
	unsigned short  test_offset;
	unsigned short  highest_site;
	unsigned short  current_site;
	unsigned char   no_of_sites;
	unsigned short	current_test;
	dlog_test 		*tests;
    dlog_test       **sites;
	char			**dynamic_strings;
	BOOL            user_has_changed_max_min;
    BOOL            *m_user_has_overridden_limits;
	unsigned char   *active_sites; // addr of array in virtual handler

	//these members are now considered deprecated and should not be accessed directly.
	char            power;	       // power scale for the subtest. Accessing this member directly
							       // is not recommended (as no user input validation takes place).
							       // Use the [get/set]_test_power() API to access the power of a subtest.		
	
	char            *test_types;   // array of STDF TSR.TST_TYP chars. Accessing this member directly
							       // is not recommended (as no user input validation takes place).
							       // Use the [get/set]_test_type() API to access the test_type of a subtest.  

	//OBSOLETE Members 
	char            datalog_on;
	char			doing_debug;
	datalog_struct	log;
	   
	//------------------------------------------------------------------------
	//INTERNAL Methods: These functions are intended for Internal use only.
	Datalog(unsigned short max_sites=1);
	~Datalog();

	void			setup(unsigned short max_sites);
	void			teardown(void);	
	BOOL 			check_valid_test_no(unsigned short test_no);
    BOOL            check_valid_site_no(unsigned short site_no);
	BOOL			check_valid_limit_array_index(int entry);
	BOOL			check_valid_power(char power);
	BOOL 			set_no_tests(unsigned short number);		
	void 			max_limit(float val);
	void 			min_limit(float val);
	void 			max_limit(unsigned int val);
	void 			min_limit(unsigned int val);
	void 			max_limit(int entry, float val);
	void 			min_limit(int entry, float val);
	void 			max_limit(int entry, unsigned int val);
	void 			min_limit(int entry, unsigned int val);
	void			initialize_dynamic_strings(void);		
	void			get_test_result(unsigned short subtest_no, unsigned char &previous_comment_len, dlog_entry *dl_entry);	
	
	//------------------------------------------------------------------------
	//EXTERNAL Methods: These functions are intended for External use (user programs)
	void			set_min_active(void);
	void			set_min_inactive(void);
	void			set_max_active(void);
	void			set_max_inactive(void);
	BOOL 			test_val(float val);
	BOOL 			test_val(unsigned int val);
	inline BOOL		test_val(unsigned short val){return test_val((unsigned int)val);}
	void			set_unit(char *unit);
	void 			datalog_notes(char *notes);	
	void    		set_bin(int bin);
	BOOL 			set_test_no(unsigned short subtest_no, unsigned short site_no = 1);		
	void			set_pretest_comment(const char *comment);
	unsigned short	number_of_tests(void) { return(no_of_tests); };
	void 			set_test_name(char *name);
	void			set_test_power(char power);
	void			get_test_power(unsigned short subtest_no, char &power);
	void            set_test_type(char type);
	void            get_test_type(unsigned short subtest_no, char &type);	
	BOOL            get_max_limit_value (float *limit, int entry = 0);
	BOOL		    get_max_limit_value (unsigned int *limit, int entry = 0);
	BOOL            set_max_limit_value (float limit);
	BOOL            set_max_limit_value (int entry, float limit);
	BOOL            set_max_limit_value (unsigned int limit);
	BOOL            set_max_limit_value (int entry, unsigned int limit);
	BOOL            get_min_limit_value (float *limit, int entry = 0);
	BOOL		    get_min_limit_value (unsigned int *limit, int entry = 0);
	BOOL            set_min_limit_value (float limit);
	BOOL            set_min_limit_value (int entry, float limit);
	BOOL            set_min_limit_value (unsigned int limit);
	BOOL            set_min_limit_value (int entry, unsigned int limit);
	STRING			get_test_name();

	//------------------------------------------------------------------------
	//OBSOLETE Methods: These functions are obsolete and should not be used
	void			display_results(void);
	void 			set_serial_no(unsigned int no) { log.start_serial = no; };
	int				run_test(unsigned int no);
	void			set_test(void (*func)());
	void 			set_datalog_inactive(void);
	void			file_test_result(int test_no, dlog_entry *dl_entry, FILE *fil);
	void			file_result(int test_no, unsigned char &previous_comment_len, FILE *fil);
	void			test_comment(char *comment);
	void			set_sub_test_number(int no); //use set_test_no() instead.
};
#endif //TEST_EXE

#ifndef TEST_EXE
inline char GetPowerUnitsChar (char power)
{
    switch (power)
    {
    case POWER_FEMTO:   return 'f';
    case POWER_PICO:    return 'p';
    case POWER_NANO:    return 'n';
    case POWER_MICRO:   return 'u';
    case POWER_MILLI:   return 'm';
    case POWER_UNIT:    return ' ';
    case POWER_KILO:    return 'K';
    case POWER_MEGA:    return 'M';
    case POWER_GIGA:    return 'G';
	case POWER_TERRA:	return 'T';
	case POWER_HEX:		return 'x';
    }
	
	return ' ';
}

inline BOOL IsUnknownResult (const dlog_entry &de)
{
	if (de.passed_fail == UNKNOWN_RESULT) return TRUE;
	return FALSE;
}

inline BOOL IsEqual (const dlog_entry &de0, const dlog_entry &de1)
{
	const BYTE *b0 = (BYTE *) &de0;
	const BYTE *b1 = (BYTE *) &de1;

	for (short i=0; i<sizeof(dlog_entry); i++)
	{
		if (b0[i]  != b1[i]) return FALSE;
	}

	return TRUE;
}

#endif //#ifndef TEST_EXE
#endif INC_DATALOG