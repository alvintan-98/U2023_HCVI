/////////////////////////////////////////////////////////////////////////////
// Name:        rts_stdf_file.h
// Purpose:     STDF class
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef STDF_FILE_H_
#define STDF_FILE_H_


#include "rts_test_program.h"
#if SHOW_PROGRESS_BAR
#include <wx/event.h>
#endif
#include <map>

using namespace std;

//#define MPR_PHYSICAL		1		//LTXC
//#define MPR_LOGICAL			2		//Teradyne
//#define MPR_CHANNEL			3		//Verigy

#define PIN_INFO_TO_USE  	MPR_PHYSICAL   	//CHAN

// Forward declarations
class MainFrame;
class RTSPrefs;


#define DEFAULT_SORT_SITE_IDX 	GetNumSites()-1 //0 //Defines the index of the site that will get sorted by default after reading in a file

enum RECORD_TYPES {FAR, ATR, MIR, MRR, PCR, HBR, SBR, PMR, PGR, PLR, RDR, SDR, WIR, WRR, WCR, PIR, PRR, TSR, PTR, MPR, FTR, BPS, EPS, GDR, DTR, UNKNOWN_TYPE};

class xDefaultData
{
public:

    xDefaultData();
    ~xDefaultData();

    bool 			dataset;
    unsigned int	tnum;
    char			common_scale;
    float	    	llim;
    float	    	hlim;
    string  		units;			/* Units */
    string			tname;
    unsigned char 	llimFlag;		/* TRUE if lower limit not present */
    unsigned char 	hlimFlag;		/* TRUE if upper limit not present */
    bool            decibel_flag;
    bool            milli_decibel_flag;
};


typedef struct _TestRecord ParametricTestRecord;
struct _TestRecord {
    unsigned int 	test_num;
    unsigned char 	head_num;
    unsigned int 	site_num;	/// Unsigned int to account for sites > 256  SPR168304
    unsigned char 	test_flag;
    unsigned char 	parm_flag;
    float 	      	test_result;
    char 			test_text	[MAX_STRING_SZ];
    char 			alarm_id	[MAX_STRING_SZ];
    char 			unitz   	[MAX_STRING_SZ];
    char 			lfmt   		[MAX_STRING_SZ];
    char 			ufmt   		[MAX_STRING_SZ];
    char 			rfmt   		[MAX_STRING_SZ];
    unsigned char 	opt_flag;
    char 			results_scale;
    char 			llim_scale;
    char 			ulim_scale;
    float	      	llim;
    float	      	ulim;
    float	      	lspec;
    float	      	hspec;
};

typedef struct _MultiTestRecord MultiParametricTestRecord;
struct _MultiTestRecord {

    bool opt_flag_exists;

    unsigned int 	test_num;
    unsigned char 	head_num;
    unsigned int  	site_num;
    unsigned char 	test_flag;
    unsigned char 	parm_flag;

    unsigned short 	rtn_icnt;
    unsigned short 	rslt_cnt;

    vector <char> 	rtn_stat;
    vector <float> 	rtn_rslt;

    char 			test_text	[MAX_STRING_SZ];
    char 			alarm_id	[MAX_STRING_SZ];

    unsigned char 	opt_flag;
    char 			results_scale;
    char 			llim_scale;
    char 			ulim_scale;

    float	      	llim;
    float	      	ulim;

    float			start_in;
    float			incr_in;

    vector <unsigned short> rtn_indx;

    char 			unitz   	[MAX_STRING_SZ];
    char 			unitz_in   	[MAX_STRING_SZ];

    char 			lfmt   		[MAX_STRING_SZ];
    char 			ufmt   		[MAX_STRING_SZ];
    char 			rfmt   		[MAX_STRING_SZ];

    float	      	lspec;
    float	      	hspec;
};


typedef struct _PinInfo PinInfo;
struct _PinInfo {
    string physical_name;
    string channel_name;
    string logical_name;
};


class xStdfFile: public xTestProgram
{
public:
    xStdfFile(const string &filename = "");
    xStdfFile(FILE *stdf_file_handle);
#if SHOW_PROGRESS_BAR
    xStdfFile(MainFrame &frame, RTSPrefs *prefs);
#else
    xStdfFile();
#endif
    ~xStdfFile();

    virtual int ReadFullFile(string filename);	//Override xStdfFile's implementation

    virtual signed int ReadPartialFile(string filename); //Open a file, read as much as is available and return. Leave the file open
    virtual signed int ReadPartialFile(); //Read as much as is available from a previously opened file and return.
    virtual int ClosePartialFile();//close the file

    virtual void Cleanup();	//Does what is says

    // Wafer information
    virtual std::string   GetWaferID()              const {return m_wrrWaferID;};
    virtual float         GetWaferDiameter()        const {return m_wcrWaferSize;};
    virtual float         GetWaferDieHeight()       const {return m_wcrWaferDieHeight;};
    virtual float         GetWaferDieWidth()        const {return m_wcrWaferDieWidth;};
    virtual unsigned char GetWaferUnits()           const {return m_wcrWaferUnits;};
    virtual unsigned char GetWaferFlatOrientation() const {return m_wcrWaferFlatOrientation;};
    virtual short         GetWaferCenterX()         const {return m_wcrWaferCenterX;};
    virtual short         GetWaferCenterY()         const {return m_wcrWaferCenterY;};
    virtual unsigned char GetWaferPosXDir()         const {return m_wcrWaferPositiveXDir;};
    virtual unsigned char GetWaferPosYDir()         const {return m_wcrWaferPositiveYDir;};

private:
#if SHOW_PROGRESS_BAR
    wxEvtHandler   *m_owner;
    MainFrame	   *m_frame;
#endif
    RTSPrefs       *m_prefs;
    FILE		   *stdf_file;
    char 			byteswap; //endianess
    unsigned short	rec_len;
    unsigned short	rec_type;
    unsigned short	rec_sub;
    char			got_header_data;
    char			far_found;
    long			m_current_file_size;
    long  		m_current_position;
    bool			use_progress_bar;
    char 			cpu_type, stdf_ver;
    char 			endian_workstation, endian_file;
    unsigned int    m_pirSiteNum;
    unsigned char   m_pirHeadNum;           /// Keep track of head number which is used to decode extended sites
    bool            m_found_first_site;
    unsigned int    m_stdf_record_count;    // Used to temporarily accumulate the record count until it's saved at the PRR stage
    bool            m_extendedSites;        /// True when more than 256 sites are used

    // PRR record types
    unsigned int    m_prrSiteNum;
    unsigned short  m_prrHWBin;
    unsigned short  m_prrSWBin;
    unsigned int   m_prrTestTime;
    short           m_prrWaferX;
    short           m_prrWaferY;
    std::string     m_prrPartID;

    // WRR record types
    std::string     m_wrrWaferID;
    std::string     m_wrrFabWaferID;

    // WCR record types                     Missing/Invalid Data
    float           m_wcrWaferSize;             // 0  
    float           m_wcrWaferDieHeight;        // 0
    float           m_wcrWaferDieWidth;         // 0
    unsigned char   m_wcrWaferUnits;            // 0
    unsigned char   m_wcrWaferFlatOrientation;  // " "
    short           m_wcrWaferCenterX;          // -32768
    short           m_wcrWaferCenterY;          // -32768
    unsigned char   m_wcrWaferPositiveXDir;     // " "
    unsigned char   m_wcrWaferPositiveYDir;     // " "
    
    /// This will adjust the site number in the case of an Extended Site Configuration
    /// where more than 256 sites are used
    unsigned int calculateSite(unsigned char headNum, unsigned char site);
    
    xDefaultData* GetGlobalDefaultData(const unsigned int &tnum);

    map<unsigned int, unsigned int> global_tnum_index_map;
    vector<xDefaultData> GlobalDefaultData;	//Default test data for each indexS .. Size should be num_test (inherited). Took this out of TestProgram as its really just a stdf thing
    //This is going to contain whatever data existed on the first instance of a particular test
    //If a test shows up after this, with the same tnum/tname combo, and is missing default data
    //then this data will be used..... or something like that

    int 			parse_stdf(bool progress_bar);
    int 			stdf_record_type (const unsigned short record_type, const unsigned short record_sub);
    float  			byteSwapperFloat (float          data);
    unsigned int  	byteSwapperUlong (unsigned int  data);
    unsigned short  byteSwapperUshort(unsigned short data);

    // STDF record types
    int  readPir(unsigned short record_length);
    int  readPrr(unsigned short record_length);
    int  readWcr(unsigned short record_length);
    int  readWrr(unsigned short record_length);
    int  readFar();
    int  readMir(const unsigned short record_length);
    int  readPtr(ParametricTestRecord *data,      unsigned short record_length);
    signed int readMpr(MultiParametricTestRecord *data, unsigned short record_length);
    int  readPmr(unsigned short record_length, unsigned short &pinmap_idx, PinInfo *info);
    int  readDtr(unsigned short record_length);
    
    int  processPtr (unsigned short record_length);
    signed int processMpr (unsigned short record_length);
    int insertPtr(ParametricTestRecord ptr_data);
    int optional_data_check(ParametricTestRecord *ScratchTestRecord, xTest *test_data, xDefaultData *global_data);
    float scale_test_result(const float &result, const char &scale);
    void prepend_unit_prefix(string *unit, const char &scale);


     map<unsigned short, string> pinmap_idx_to_name; //Maps a PMR index to pin name
     map<unsigned int, vector<unsigned short> > global_tnum_pmr_index_map;
     
     //HACK HACK HACK Oct 18, 2011
     //This is for the Unison MPR implementation. It doesnt seem to follow the spec. I want to remove this if possible
     //This is here to store the tname before I add the pin info
	 map<unsigned int, string> global_mpr_tnum_tname_map;
};


#endif /*STDF_FILE_H_*/
