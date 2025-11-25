//
// File:   CSCHDVICSVSupport.h
// Author: niek
//
// Created on October 12, 2007, 9:55 PM
//
// Revision: $Rev: 855 $

#ifndef _CSCHDVICSVSupport_H
#define	_CSCHDVICSVSupport_H

#include <map>
#include <string>

struct CSV_MIR
{
	// Master Information Record (MIR)
	unsigned int		m_setup_t;		//UNIX time stamp of job setup time
	unsigned int		m_start_t;		//UNIX time stamp of job start time
	char				m_stat_num;		//tester station number
	char				m_mode_cod;		//single character, mode code
	char				m_rtst_cod;		//single character, lot retest code
	char				m_prot_cod;		//single character, data protection code
	unsigned int		m_burn_tim;		//short integer, burn in time in minutes, 65535 if omitted
	char				m_cmod_cod;		//single character, command mode code
	std::string			m_lot_id;		//Lot id, max 256 char. string
	std::string			m_part_typ;		//Part type, max 256 char. string
	std::string			m_node_nam;		//Node name, max 256 char. string
	std::string			m_tstr_typ;		//Tester type, max 256 char. string
	std::string			m_job_nam;		//Job name, max 256 char. string
	std::string			m_job_rev;		//Job revision, max 256 char. string
	std::string			m_sblot_id;		//Sublot id, max 256 char. string
	std::string			m_oper_nam;		//Operator name, max 256 char. string
	std::string			m_exec_typ;		//Tester executive software, max 256 char. string
	std::string			m_exec_ver;		//Tester executive software revision, max 256 char. string
	std::string			m_test_cod;		//Test phase or step code, max 256 char. string
	std::string			m_tst_temp;		//Test temperature, max 256 char. string
	std::string			m_user_txt;		//User text, max 256 char. string
	std::string			m_aux_file;		//Aux. data file, max 256 char. string
	std::string			m_pkg_typ;		//Package type, max 256 char. string
	std::string			m_famly_id;		//Family ID, max 256 char. string
	std::string			m_date_cod;		//Date code, max 256 char. string
	std::string			m_facil_id;		//Test Facility ID, max 256 char. string
	std::string			m_floor_id;		//Test Floor ID, max 256 char. string
	std::string			m_proc_id;		//Fabrication process ID, max 256 char. string
	std::string			m_oper_frq;		//Operation freq. or step, max 256 char. string
	std::string			m_spec_nam;		//Specification name, max 256 char. string
	std::string			m_spec_ver;		//Specification version, max 256 char. string
	std::string			m_flow_id;		//Test flow ID, max 256 char. string
	std::string			m_setup_id;		//Test setup ID, max 256 char. string
	std::string			m_dsgn_rev;		//Design revision, max 256 char. string
	std::string			m_eng_id;		//Engineering lot ID, max 256 char. string
	std::string			m_rom_cod;		//ROM code, max 256 char. string
	std::string			m_serl_num;		//Serial number, max 256 char. string
	std::string			m_supr_nam;		//Supervisor name, max 256 char. string

	CSV_MIR()
	{
		m_setup_t	= 0;
		m_start_t	= 0;
		m_stat_num	= 0x20;
		m_mode_cod	= 0x20;
		m_prot_cod	= 0x20;
		m_burn_tim	= 65535;
		m_cmod_cod	= 0x20;
		m_lot_id	= "";
		m_part_typ	= "";
		m_node_nam	= "";
		m_tstr_typ	= "";
		m_job_nam	= "";
		m_job_rev	= "";
		m_sblot_id	= "";
		m_oper_nam	= "";
		m_exec_typ	= "";
		m_exec_ver	= "";
		m_test_cod	= "";
		m_tst_temp	= "";
		m_user_txt	= "";
		m_aux_file	= "";
		m_pkg_typ	= "";
		m_famly_id	= "";
		m_date_cod	= "";
		m_facil_id	= "";
		m_floor_id	= "";
		m_proc_id	= "";
		m_oper_frq	= "";
		m_spec_nam	= "";
		m_spec_ver	= "";
		m_flow_id	= "";
		m_setup_id	= "";
		m_dsgn_rev	= "";
		m_eng_id	= "";
		m_rom_cod	= "";
		m_serl_num	= "";
		m_supr_nam	= "";
	};
};

struct CSV_PARTINFO
{
	enum PartFlagBits
	{
		nPartPass			= 0,  // initial value, all bits 0 => part is PASS
		nPartRetestPartId	= 1,  // mutually exclusive with nPartRetestCoord!
		nPartRetestCoord	= 2,  // mutually exclusive with nPartRetestPartId!
		nPartAbnormal		= 4,
		nPartFail			= 8,
		nPartPFInvalid		= 16
	};

	signed int	m_nPartId;
	char	m_nPartFlag;
	int		m_nSiteNum;
	int		m_nSwBin;
	int		m_nHwBin;
	int		m_nX;
	int		m_nY;

	CSV_PARTINFO(signed int nPartId)
	{
		m_nPartFlag		= nPartPass;
		m_nSwBin		= -1;			// invalid
		m_nHwBin		= -1;			// invalid
		m_nPartId		= nPartId;		// invalid
		m_nSiteNum		= -1;			// invalid
		m_nX			= -32768;		// invalid X coordinate
		m_nY			= -32768;		// invalid Y coordinate
	};
};

//#==========================================================================
//# TEST_FLG bits
//# bit 0 (  1) = Alarm detected
//# bit 1 (  2) = Result is not valid check bits 6 and 7 to determine P/F
//# bit 2 (  4) = Test result is unreliable
//# bit 3 (  8) = Timeout occured
//# bit 4 ( 16) = Test not executed
//# bit 5 ( 32) = Test aborted
//# bit 6 ( 64) = Test completed without P/F indication
//# bit 7 (128) = Test failed
//#==========================================================================

enum TestFlagBits
{
	nTestFlagPassed			= 0,
	nTestFlagAlarm			= 1,
	nTestFlagInvalid		= 2,
	nTestFlagUnreliable		= 4,
	nTestFlagTimeOut		= 8,
	nTestFlagNotExecuted	= 16,
	nTestFlagAborted		= 32,
	nTestFlagNoPF			= 64,
	nTestFlagFailed			= 128
};

//SCALE Prefix Meaning Magnitude
// 15    f     femto   1E-15
// 12    p     pico    1E-12
//  9    n     nano    1E-9
//  6    u     micro   1E-6
//  3    m     milli   1E-3
//  2    %     percent 1E-2
//  0                  1E0
// -3    K     Kilo    1E3
// -6    M     Mega    1E6
// -9    G     Giga    1E9
//-12    T     Tera    1E12
enum ScaleFactors
{
	sf_femto	= 15,
	sf_pico		= 12,
	sf_nano		= 9,
	sf_micro	= 6,
	sf_milli	= 3,
	sf_Percent	= 2,
	sf_None		= 0,
	sf_kilo		= -3,
	sf_mega		= -6,
	sf_Giga		= -9,
	sf_Tera		= -12
};

struct CSV_SUBTESTINFO
{
	double				m_dblLoLimit;
	double				m_dblHiLimit;
	std::string			m_szUnit;
	std::string			m_szTestName;
	signed int				m_nScaleFactor;

	double * m_dblResults;
	unsigned char * m_nFlags;
	CSV_SUBTESTINFO(signed int nMaxPartCount)
	{
		m_szUnit			= "";
		m_szTestName		= "";
		m_nScaleFactor		= sf_None;
		m_dblResults 		= new double[nMaxPartCount];
		m_nFlags 			= new unsigned char[nMaxPartCount];
	}

	~CSV_SUBTESTINFO()
	{
		delete m_dblResults;
		delete m_nFlags;
	}
};

struct CSV_TESTINFO
{
	signed int	m_nTestNumber;

	// results per subtest
	std::map<signed int, CSV_SUBTESTINFO* >* m_pSubTestInfo;

	CSV_TESTINFO(signed int nTestNumber)
	{
		m_nTestNumber	= nTestNumber;
		m_pSubTestInfo	= new std::map<signed int, CSV_SUBTESTINFO* >;
	};

	~CSV_TESTINFO()
	{
		std::map<signed int, CSV_SUBTESTINFO*>::iterator iterST;
		for(iterST = m_pSubTestInfo->begin();
			iterST != m_pSubTestInfo->end();
			++iterST)
		{
			delete (iterST->second);
		}
		delete m_pSubTestInfo;
	}
};

class CSVDataSet
{
public:
	//## Documentation
	//##  nMaxPartCount is the maximum number of parts allowed for this dataset
	CSVDataSet(signed int nMaxPartCount);
	~CSVDataSet();

	//## Documentation
	//##  Returns a pointer to the MIR record
	CSV_MIR* MasterInformationRecord() { return m_pMir; };


private:
	std::map<signed int, CSV_PARTINFO*>*  m_pPartInfo;
	std::map<signed int, CSV_TESTINFO*>*  m_pTestInfo;
	CSV_MIR*                        m_pMir;

	signed int m_nMaxPartCount;


	#define m_isWaver false //(for obvious resons.... ;))

	std::string getBuildDate();
	std::string getBuildTime();
	unsigned int getVersion();
};

#endif	/* _CSCHDVICSVSupport_H */

