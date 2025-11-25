// File:		DATALOG.H
// Revision:	NT 3.01a

#ifndef INC_DATALOG
#define INC_DATALOG

#ifndef TEST_EXE
#include "control.h" // \asl_nt\system\include
#include "sharedef.h" // \asl_nt\system\include
#endif
#include "misc.h"
// From CONTROL.H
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


enum	
{
	WRITE_DLOG_DATA,
	NO_DLOG_ENTRY			// No actual results filed for the above device
};
#ifdef TEST_EXE
// From SUPERVSE.H
struct datalog_selections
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
// Define values that can be passed to display results to calculate power
enum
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
//	unsigned char	translation_qa_retest[MAX_SW_BINS];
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
	//add new items here...
	char padding[128];//extra space for future needs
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
#endif
#endif

struct dlog_entry			// After the test_header this is written for
{							// each test.
	char					valid_value;
	char					passed_fail;
	float					measured_value;
	char					power;
	unsigned char			prescript_length;
	unsigned char			postscript_length;
};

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
		unsigned short		u_max_limit_val[MAX_PASS_BINS];
			};
	union	{
		float				f_min_limit_val[MAX_PASS_BINS];
		unsigned short		u_min_limit_val[MAX_PASS_BINS];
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
		unsigned short		u_max_limit_val[MAX_PASS_BINS];
			};
	union	{
		float				f_min_limit_val[MAX_PASS_BINS];
		unsigned short		u_min_limit_val[MAX_PASS_BINS];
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
	unsigned short	result_count,device_fail,no_of_tests;
	FILE			*out;

public:
	datalog_struct	log;
	unsigned short	current_test;
    unsigned short  test_offset;
    unsigned short  current_site;
    unsigned short  highest_site;
	dlog_test 		*tests;
    dlog_test       **sites;
	char			doing_debug,datalog_on,power;
	char			**dynamic_strings;
    unsigned char   no_of_sites;        // max sites
    unsigned char   *active_sites;      // addr of array in virtual handler

					Datalog(unsigned short max_sites=1);
					~Datalog();
	void			setup(unsigned short max_sites);
	void			teardown(void);
//	void 			datalog_part_no(char *);
//	void 			datalog_batch_no(char *);
	unsigned short	number_of_tests(void) { return(no_of_tests); };
	int 			check_valid_test_no(unsigned int);
    int             check_valid_site_no(unsigned char);
	void 			set_serial_no(unsigned int no) { log.start_serial = no; };
	void 			set_no_tests(unsigned int no);
	int 			set_test_no(unsigned int,unsigned char site = 1);
	void 			set_test_name(char *);
	void 			max_limit(float);
	void 			min_limit(float);
	void 			max_limit(unsigned int);
	void 			min_limit(unsigned int);
	void 			max_limit(int,float);
	void 			min_limit(int,float);
	void 			max_limit(int,unsigned int);
	void 			min_limit(int,unsigned int);
	void			set_min_active(void);
	void			set_min_inactive(void);
	void			set_max_active(void);
	void			set_max_inactive(void);
	int 			test_val(float);
	int 			test_val(unsigned int);
	inline int		test_val(unsigned short s){return test_val((unsigned int)s);}
	void			set_unit(char *);
	void 			datalog_notes(char *);
	void 			set_datalog_inactive(void);
//	void			set_part_no(char *str) { strcpy(log.part_number,str); };
//	void			set_batch_no(char *str) { strcpy(log.batch_number,str); };
//	void			set_serial_start(unsigned int no) { log.start_serial = no; };
//	void			set_total_devices(unsigned int no) { log.total_devices = no; };
//	void			set_name(char *str) { strcpy(log.operator_name,str); };
//	void			set_id(char *str) { strcpy(log.operator_id,str); };
//	void			set_time_date(void);
	void			set_test_power(char power);
	void			set_test(void (*func)());
	int				run_test(unsigned int no);
	void    		set_bin(int bin);
	void			set_sub_test_number(int no);
//	unsigned short 	devices(void) { return(log.total_devices); };
//	void			display_device_count(void);
	void			display_results(void);			// Display to screen
//	void			display_hex(char *buffer,char delimeter);
	//void			display_results(char *,char delimeter = SINGLE_VERTICAL);		// Write to a string
//	void			seperators(int);				// Draw Result Seperators
//	char			end_run(void);					// End of one run of tests
//	void			clear_results(void);			// Clear results half of screen
//	void			display_header(void);			// Display to screen
	void			file_result(int test_no,unsigned char &previous_comment_len,FILE *fil);
	void			initialize_dynamic_strings(void);
	void			test_comment(char *comment);
	void			set_pretest_comment(const char *comment);
// NT specific (psg)
	void			get_test_result(int test_no, unsigned char &previous_comment_len, dlog_entry *dl_entry);
	void			file_test_result(int test_no, dlog_entry *dl_entry, FILE *fil);

// User code changes max/min values
	BOOL            user_has_changed_max_min;
    BOOL            *m_user_has_overridden_limits;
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
};

#endif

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

#endif

#endif INC_DATALOG