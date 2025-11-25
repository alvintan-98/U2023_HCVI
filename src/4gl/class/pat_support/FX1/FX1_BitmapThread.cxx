
#if !TPA
#if defined (PHASE_EXEC_LIB)
#include <etic/EVe_BitMap.hxx>
#include <alloca.h>
#include <ev_datalog.hxx>
#include <RunTimeData.hxx>
#include <MemoryBitMap.hxx>
#include <hw_driver.hxx>
#include <TestProg_TRIL.hxx>
#include <FX1_BitmapThread.hxx>
#include <tr_error_handler.h>

#define PRINTF 0

// If we decide that we should always report errors when illegal bytes are received
// then remove this Singleton error reporting control class.
//
class Singleton
{
private:
    static bool instanceFlag;
    static Singleton *single;
    bool reportErrors;
    Singleton() : reportErrors(false) {}
public:
    static Singleton* getInstance();
    void SetupErrorReporting(bool report) { reportErrors = report; }
    bool ReportErrors() { return reportErrors; }
    ~Singleton() { instanceFlag = false; }
};

bool Singleton::instanceFlag = false;
Singleton* Singleton::single = NULL;

Singleton* Singleton::getInstance()
{
    if(! instanceFlag)
    {
        single = new Singleton();
        instanceFlag = true;
    }
    return single;
}

// RegCap buffer decompression functions
extern "C" {
    static int RcDecompress_1bit (unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count);
    static int RcDecompress_8bit (unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count);
    static int RcDecompress_16bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count);
    static int RcDecompress_24bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count);
    static int RcDecompress_32bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count);

    static int (*SmPtr[])(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count) = {
	RcDecompress_1bit,
	RcDecompress_8bit,
	RcDecompress_16bit,
	RcDecompress_24bit,
	RcDecompress_32bit,
    };
}

// There is one entry here for each entry in SmPtr
static unsigned32 RegCapWidth[] = { 1, 8, 16, 24, 32 };

// Regcap  constants
static const int MIN_RPT_COUNT = 1;
static const int MAX_RPT_COUNT = 111;
static const int MAX_RPT_SIZE  = MAX_RPT_COUNT + 1;

static const int MIN_FLD_COUNT = 120;
static const int MAX_FLD_COUNT = 126;

// Error Codes: RW-EN-<var_args>
// RW = RegCapWidth = 01,08,16,24,32
// EN = Error number
//
static const unsigned int WRONG_SCA_COUNT = 1; // Expected 1 to 4 bytes of strobe count data. Found more than 4
static const unsigned int UNEXPECTED_CMD  = 2; // Expected 1 to 4 bytes of strobe count data. Got a CMD byte <cmd_byte> instead
static const unsigned int WRONG_CMD       = 3; // Expected CMD byte 0x80. Got <cmd_byte>
static const unsigned int WRONG_FLD_COUNT = 4; // Expected FLD count between <MIN_FLD_COUNT> and <MAX_FLD_COUNT>. Got <fld_count>
static const unsigned int WRONG_RPT_COUNT = 5; // Expected RPT count between <MIN_RPT_COUNT> and <MAX_RPT_COUNT>. Got <rpt_count>
static const unsigned int WRONG_MEMALGID  = 6; // Expected MemAlgID > 0. Got 0.
static const unsigned int WRONG_SCA_VALUE = 7; // Expected SCA > 0. Got 0.

static int ProcessMemAlg(unsigned32 MemAlg,  evM_LookupData ** AddrLookup);
static int ProcessDataTable(
			    EVe_BitMap           * BmPtr,
			    ev_VMBitMap          & BM,
			    EV_DTable            * dtable,
			    unsigned32             num_entries,
			    unsigned32             regcap_width,
			    evM_LookupData       * AddrLookup,
			    EV_RegCapToPECLookup * Rc2PecLookup,
			    EV_PECLookups        * PecLookup
			    );

extern "C" int _RegCapBitMapThread(void * _cfg, bool reportErrors)
{
    boolean      done_processing       = FALSE;   // True when the regcap cache has been exhausted
    int32        fail_count            = 0;       // # of regcap entries in the table
    EV_DTable    dtable[MAX_RPT_SIZE];
    unsigned32   MemAlg;
    int       (* GetRegCapRecord)(unsigned32 *, EV_DTable *, unsigned32 &, unsigned32, int &);
    EVe_BitMap * BmPtr;                           // Pointer to the BitMap object
    int          record_status;
    int          process_status;
    evM_LookupData * AddrLookup = NULL;

    // Provide a typed config pointer
    EV_BitMapProcessInfo * cfg = (EV_BitMapProcessInfo *)_cfg;

    // Check parameters, NULL pointers
    if((NULL == cfg->BmPtr) || (NULL == cfg->RegCapCache) || (NULL == cfg->Rc2PecLookup) || (NULL == cfg->PecLookup)) {
	return status_param_err;
    }

    // Check parameter, decompress function select
    if(cfg->RcDcmpSel >= (sizeof(SmPtr) / sizeof(SmPtr[0]))) {
	return status_param_err;
    }

    // Get a pointer to the dwidth specific state machine
    GetRegCapRecord = SmPtr[cfg->RcDcmpSel];
    BmPtr           = cfg->BmPtr;
    ev_VMBitMap &BM = cfg->BM;

#if PRINTF > 0
    printf("_RegCapBitMapThread RegCapWidth[cfg->RcDcmpSel] = %d\n", RegCapWidth[cfg->RcDcmpSel]);
#endif

    // Initialize the Singleton error reporting control object
    Singleton::getInstance()->SetupErrorReporting(reportErrors);

    // Call the StateMachine to set initial values and retrieve the initial RegCap entry
    record_status = GetRegCapRecord(cfg->RegCapCache, dtable, MemAlg, cfg->BufSz, fail_count);

    // Was there an error?
    if(record_status != status_ok) {
	return record_status;
    }

    // Was the regcap cache empty?
    if(fail_count < 0) {
	return status_ok;
    }

    while(!done_processing) {
	
	// Did we get a MemAlg?
	if(fail_count == 0) {
	    process_status = ProcessMemAlg(MemAlg, &AddrLookup);
	    if(process_status != status_ok) {
		return process_status;
	    }
	}

	// Did we get a dtable entry?
	if(fail_count > 0) {
	    // Make sure we got a MemAlg that would have set AddrLookup
	    if(NULL == AddrLookup) {
		return status_param_err;
	    }
	    process_status = ProcessDataTable(BmPtr, BM, dtable, fail_count, RegCapWidth[cfg->RcDcmpSel], AddrLookup, cfg->Rc2PecLookup, cfg->PecLookup);
	    if(process_status != status_ok) {
		return process_status;
	    }
	}

	// Continue calling the state machine until all regcap entries have been exhausted
	record_status = GetRegCapRecord(NULL, dtable, MemAlg, 0, fail_count);
	
	if(record_status != status_ok) {
	    return record_status;
	}

	if(fail_count < 0) {
	    // Regcap entries exhausted
	    done_processing = TRUE;
	}
    }
 
#if PRINTF > 0
    printf("_RegCapBitMapThread done\n\n");
#endif
    return status_ok;
}
 
// RegCap buffer decompression functions

/**************************************************************************
 *** State Machines for  _RegCapBitMapThread().  One machine
 *** will be selected depending on FLMY data width.
 *************************************************************************/
extern "C" {

    static unsigned int sca_shift[] = { 0, 6, 12, 18 };
    static unsigned int sca_mask    =  0x0000003f;
    
    static unsigned int mem_shift[] = { 0, 8, 16, 24 };
    static unsigned int mem_mask[]  = { 0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000 };

    inline unsigned char _GET_BYTE(unsigned32 & bcount, unsigned32 *  mem, unsigned32 & memidx) 
    {
	const unsigned int bcount_mask = 0x3;
	unsigned char rbyte;
	int bmaskidx = 0;
  
	if((bcount & bcount_mask) == 0) {
	    // No shifting needed
	    rbyte = mem[memidx] & mem_mask[0];
	}
	else {
	    bmaskidx = bcount & bcount_mask;
	    rbyte = ((mem[memidx] &  mem_mask[bmaskidx]) >> mem_shift[bmaskidx]);
	}
#if PRINTF > 1
	printf("_GET_BYTE memidx %05d bcount %05d rbyte 0x%02X\n", 
	                  memidx,     bcount,     rbyte);
#endif
	if(bmaskidx == 0x3) {
	    memidx++;
	}
	bcount++;
	return rbyte;
    }

    inline unsigned char _BYTE_FROM_RCMEM(unsigned32 * mem, unsigned32 padidx)
    {
	unsigned32 widx     = padidx / 4;
	unsigned32 bidx     = padidx % 4;
	unsigned char mbyte = ((mem[widx] &  mem_mask[bidx]) >> mem_shift[bidx]);

#if PRINTF > 1
	printf("_BYTE_FROM_RCMEM padidx %05d mbyte 0x%02X\n", 
	                         padidx,     mbyte);
#endif
	return mbyte;
    }

    // RcDecompress_16bit
    //
    // Args:
    //    RegCapMem * mem    - regcap memory, packed into an unsigned int array
    //                         only used on first call
    //    EV_DTable * dtable - a returned data table consisting of index/data pairs.
    //                         fail_count gives the size of the table.
    //                         Only valid if fail_count > 0
    //    int & memalgID     - a unique 24-bit memalgID. 
    //                         only valid if fail_count == 0
    //    unsigned32 rcMemSz - regcap memory size.
    //                         only used on first call
    //    int & fail_count   - if -1 then done. if 0 then setting memalgID. if > 0 then setting dtable
    // 
    // Ret:
    //    status_ok          - all is well
    //    status_mem_corrupt - regcap memory is corrupt
    //
    int RcDecompress_16bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count)
    {
	// The static variables are initialized only when we start a new RegCapMem table
	static unsigned32   sca;
	static unsigned32   memidx;    // Index into mem
	static unsigned32   bcount;    // Even/odd byte counter
	static unsigned32   memsz;
	static unsigned32 * lmem = NULL;
	static const char * RegCapWidthStr = "16"; // for error messages
  
	// Non-static variables are initialized as needed
	unsigned short fail_data;
	fail_count = 0;

	// A non-NULL ptr means we are just starting and need to initialize everything
	if(mem != NULL) {
	    sca    = 0;
	    memidx = 0;
	    bcount = 0;
	    memsz = rcMemSz;
	    lmem = mem;
	}

	// First, check to see if RegCap memory has been exhausted
	if(bcount >= memsz) {
	    fail_count = -1;
	    return status_ok;
	}

	// The byte count reported by regcap will include pad bytes at the end so the total size
	// of regcap memory (a 16-bit wide memory)  will be a mod 4 == 0 number.  Pad bytes are 
	// always 0.  If we have exhausted the non-pad portion of regcap memory, we are done and 
	// need to report that.
	if((memsz - bcount) < 8) {
	    boolean doneflag = TRUE;
	    for( unsigned int padidx = bcount; padidx < memsz; ++padidx) {
		unsigned char padbyte = _BYTE_FROM_RCMEM(lmem, padidx);
		doneflag &= (0 == padbyte);   // Any non-zero sets doneflag FALSE
	    }
	    if(TRUE == doneflag) {
		fail_count = -1;
		return status_ok;
	    }
	}

	// We always start with fail_data, get the low byte first,
	fail_data = _GET_BYTE(bcount, lmem, memidx);

	// Then the high byte
	fail_data |= _GET_BYTE(bcount, lmem, memidx) << 8;

	// The "State Machine" starts here

	// If fail_data == 0 then we are processing a MemAlg
	if(fail_data == 0) {
	    // MemAlg consists of the memalg command byte and 3 memalg data bytes
	    unsigned char cmd_byte = _GET_BYTE(bcount, lmem, memidx);

	    // Make sure it is a valid command byte.
	    if((cmd_byte != 0x80) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_CMD, cmd_byte);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    memalgID  = _GET_BYTE(bcount, lmem, memidx);
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 8;
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 16;
	    
	    // Because we are using CAPMCNL.LoopCount = 1, the reported memalg is 1 greater than
	    // the memalg recorded in CPM memory.  Corrected here
	    // Make sure it is valid before the subtraction.
	    if((memalgID == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_MEMALGID);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    memalgID -= 1;
	    fail_count = 0;
	    return status_ok;
	}

	// It's not a MemAlg, so we need an SCA.  SCA change data can be from 1 to 4 bytes
	// plus an optional command byte for FLD
	// Note: RPT is not supported in 16 pin mode.
	unsigned int   sca_bytes = 0;
	unsigned short sca_bits;
	bool           sca_continue;
	bool           sca_cmd;
	
	do {
	    sca_bits = _GET_BYTE(bcount, lmem, memidx);
	    sca_cmd = (0x80 & sca_bits) != 0;

	    if((sca_bytes == 0) && (sca_cmd) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, UNEXPECTED_CMD, sca_bits);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // If sca_cmd == TRUE then sca_bits contains a command rather than further SCA data.
	    // In this case we want to break out of the loop to prevent the command from being
	    // interpreted as SCA.
	    if(sca_cmd) break;
    
	    if((sca_bytes > 3) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_COUNT);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // Replace existing bits with those just read
	    sca &= ~(sca_mask << sca_shift[sca_bytes]);
	    sca |= (sca_bits & sca_mask) << sca_shift[sca_bytes];
	    sca_continue = (0x40 & sca_bits) != 0;
	    sca_bytes++;
	} while(sca_continue);

	// If sca_cmd is true then we can expect an FLD command,
	// but if not set then fail_data can be added to the table alone.
	if(!sca_cmd) {
	    // The table will contain 1 fail
	    fail_count = 1;

	    dtable[0].sca_num = sca;
	    dtable[0].fail_data = fail_data;

	    // Make sure it is valid sca number
	    if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    
	    return status_ok;
	}

	// If we got here then we are processing an FLD command.
	// (Only supported for 16 and 32 pin modes)
	// An FLD N command means that this cycle and the following N-1 cycles (2*N-2bytes) 
	// contain only fail_data with the SCA incremented by 1 for each one for 16 pin mode. 
	// No SCA or CMD bytes follow the fail_data. 
	// Valid values of N = 10 .. 16 (CMD[6:0] = 120 .. 126).
	
	unsigned int cmd_count = sca_bits & 0x7f;

	// Verify that the command count is valid for 16 pin mode
	if(((cmd_count < MIN_FLD_COUNT) || (cmd_count > MAX_FLD_COUNT)) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d-%d-%d-%d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_FLD_COUNT, MIN_FLD_COUNT, MAX_FLD_COUNT, cmd_count);

	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}

	// Extract the number of fld cycles
	unsigned int num_fld_cycles = cmd_count - 110;

	dtable[0].sca_num = sca++;
	dtable[0].fail_data = fail_data;

	// Make sure it is valid sca number
	if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);
	    
	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}
	    
	fail_count++;

	for(unsigned int fidx = 1; fidx < num_fld_cycles; fidx++) {
	    if (fidx >= MAX_RPT_SIZE)
		break;
	    fail_data  = _GET_BYTE(bcount, lmem, memidx);
	    fail_data |= _GET_BYTE(bcount, lmem, memidx) << 8;

	    dtable[fidx].sca_num = sca++;
	    dtable[fidx].fail_data = fail_data;
	    fail_count++;
	}

	return status_ok;
    }

    // RcDecompress_1bit
    //
    // Args:
    //    RegCapMem * mem    - regcap memory, packed into an unsigned int array
    //                         only used on first call
    //    EV_DTable * dtable - a returned data table consisting of index/data pairs.
    //                         fail_count gives the size of the table.
    //                         Only valid if fail_count > 0
    //    int & memalgID     - a unique 24-bit memalgID. 
    //                         only valid if fail_count == 0
    //    unsigned32 rcMemSz - regcap memory size.
    //                         only used on first call
    //    int & fail_count   - if -1 then done. if 0 then setting memalgID. if > 0 then setting dtable
    // 
    // Ret:
    //    status_ok          - all is well
    //    status_mem_corrupt - regcap memory is corrupt
    //
    int RcDecompress_1bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count)
    {
	// The static variables are initialized only when we start a new RegCapMem table
	static unsigned32   sca;
	static unsigned32   memidx;    // Index into mem
	static unsigned32   bcount;    // Even/odd byte counter
	static unsigned32   memsz;
	static unsigned32 * lmem = NULL;
	static const char * RegCapWidthStr = "01"; // for error messages
	
	// Non-static variables are initialized as needed
	unsigned short cmd_byte;
	fail_count = 0;

	// A non-NULL ptr means we are just starting and need to initialize everything
	if(mem != NULL) {
	    sca    = 0;
	    memidx = 0;
	    bcount = 0;
	    memsz = rcMemSz;
	    lmem = mem;
	}

	// First, check to see if RegCap memory has been exhausted
	if(bcount >= memsz) {
	    fail_count = -1;
	    return status_ok;
	}

	// The byte count reported by regcap will include pad bytes at the end so the total size
	// of regcap memory (a 16-bit wide memory)  will be a mod 4 == 0 number.  Pad bytes are 
	// always 0.  If we have exhausted the non-pad portion of regcap memory, we are done and 
	// need to report that.
	if((memsz - bcount) < 8) {
	    boolean doneflag = TRUE;
	    for( unsigned int padidx = bcount; padidx < memsz; ++padidx) {
		unsigned char padbyte = _BYTE_FROM_RCMEM(lmem, padidx);
		doneflag &= (0 == padbyte);   // Any non-zero sets doneflag FALSE
	    }
	    if(TRUE == doneflag) {
		fail_count = -1;
		return status_ok;
	    }
	}
	
	// In the 1-bit state machine there is no fail data, the first byte read
	// could be a MEM_ALG cmd byte, a repeat cmd byte, or all or part of an sca
	cmd_byte = _GET_BYTE(bcount, lmem, memidx);
	
	// The "State Machine" starts here
	
	// If cmd_byte == 0x80 then we are processing a MemAlg
	if(cmd_byte == 0x80) {
	    memalgID  = _GET_BYTE(bcount, lmem, memidx);
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 8;
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 16;

	    // Because we are using CAPMCNL.LoopCount = 1, the reported memalg is 1 greater than
	    // the memalg recorded in CPM memory.  Corrected here
	    // Make sure it is valid before the subtraction.
	    if((memalgID == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_MEMALGID);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    memalgID -= 1;
	    fail_count = 0;
	    return status_ok;
	}

	// It's not a MemAlg, so we need an SCA.  SCA change data can be from 1 to 4 bytes
	// plus an optional command byte for repeat or FLD
	unsigned int   sca_bytes = 0;
	unsigned short sca_bits;
	bool           sca_continue;
	bool           sca_cmd;
	bool           processing_cmd_byte = TRUE;
	
	do {
	    if(TRUE == processing_cmd_byte) {
		sca_bits = cmd_byte;
		processing_cmd_byte = FALSE;
	    }
	    else {
		sca_bits = _GET_BYTE(bcount, lmem, memidx);
	    }
	    sca_cmd = (0x80 & sca_bits) != 0;

	    if((sca_bytes == 0) && (sca_cmd) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, UNEXPECTED_CMD, sca_bits);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // If sca_cmd == TRUE then sca_bits contains a command rather than further SCA data.
	    // In this case we want to break out of the loop to prevent the command from being
	    // interpreted as SCA.
	    if(sca_cmd) break;
	    
	    if((sca_bytes > 3) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_COUNT);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // Replace existing bits with those just read
	    sca &= ~(sca_mask << sca_shift[sca_bytes]);
	    sca |= (sca_bits & sca_mask) << sca_shift[sca_bytes];	    
	    sca_continue = (0x40 & sca_bits) != 0;
	    sca_bytes++;
	} while(sca_continue);

	// If sca_cmd is true then we can expect a RPT command,
	// but if not set then fail_data can be added to the table alone.
	if(!sca_cmd) {
	    // The table will contain 1 fail
	    fail_count = 1;

	    dtable[0].sca_num = sca;
	    dtable[0].fail_data = 0x1; // Fail data must always be 1 for 1 pin mode

	    // Make sure it is valid sca number
	    if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    
	    return status_ok;
	}

	// If we got here then we are processing an RPT command.
	// (Only supported for 1 pin and 8 pin modes)
	// An RPT N command means that the current fail_data value occurred for N vectors 
	// up to and including this vector indicated by the current SCA in the preceding 1-4 bytes. 
	// Valid values of N = 2 .. 112 (CMD[6:0] = 1 .. 111)

	unsigned int cmd_count = sca_bits & 0x7f;

	// Verify that the command count is valid for 1 pin mode
	if(((cmd_count < MIN_RPT_COUNT) || (cmd_count > MAX_RPT_COUNT)) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d-%d-%d-%d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_RPT_COUNT, MIN_RPT_COUNT, MAX_RPT_COUNT, cmd_count);

	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}

	cmd_count++;
	sca -= cmd_count; // For RPT the sca is for the last entry
	    
	for(unsigned int ridx = 0; ridx < cmd_count; ++ridx) {
	    if (ridx >= MAX_RPT_SIZE)
		break;
	    dtable[ridx].sca_num = ++sca;
	    dtable[ridx].fail_data = 0x1;
	    fail_count++;
	}
	
	return status_ok;
    }

    // RcDecompress_8bit
    //
    // Args:
    //    RegCapMem * mem    - regcap memory, packed into an unsigned int array
    //                         only used on first call
    //    EV_DTable * dtable - a returned data table consisting of index/data pairs.
    //                         fail_count gives the size of the table.
    //                         Only valid if fail_count > 0
    //    int & memalgID     - a unique 24-bit memalgID. 
    //                         only valid if fail_count == 0
    //    unsigned32 rcMemSz - regcap memory size.
    //                         only used on first call
    //    int & fail_count   - if -1 then done. if 0 then setting memalgID. if > 0 then setting dtable
    // 
    // Ret:
    //    status_ok          - all is well
    //    status_mem_corrupt - regcap memory is corrupt
    //
    int RcDecompress_8bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count)
    {
	// The static variables are initialized only when we start a new RegCapMem table
	static unsigned32   sca;
	static unsigned32   memidx;    // Index into mem
	static unsigned32   bcount;    // Even/odd byte counter
	static unsigned32   memsz;
	static unsigned32 * lmem = NULL;
	static const char * RegCapWidthStr = "08"; // for error messages
	
	// Non-static variables are initialized as needed
	unsigned short fail_data;
	fail_count = 0;
	
	// A non-NULL ptr means we are just starting and need to initialize everything
	if(mem != NULL) {
	    sca    = 0;
	    memidx = 0;
	    bcount = 0;
	    memsz = rcMemSz;
	    lmem = mem;
	}
	
	// First, check to see if RegCap memory has been exhausted
	if(bcount >= memsz) {
	    fail_count = -1;
	    return status_ok;
	}

	// The byte count reported by regcap will include pad bytes at the end so the total size
	// of regcap memory (a 16-bit wide memory)  will be a mod 4 == 0 number.  Pad bytes are 
	// always 0.  If we have exhausted the non-pad portion of regcap memory, we are done and 
	// need to report that.
	if((memsz - bcount) < 8) {
	    boolean doneflag = TRUE;
	    for( unsigned int padidx = bcount; padidx < memsz; ++padidx) {
		unsigned char padbyte = _BYTE_FROM_RCMEM(lmem, padidx);
		doneflag &= (0 == padbyte);   // Any non-zero sets doneflag FALSE
	    }
	    if(TRUE == doneflag) {
		fail_count = -1;
		return status_ok;
	    }
	}

	// We always start with fail_data, get that first,
	fail_data = _GET_BYTE(bcount, lmem, memidx);

	// The "State Machine" starts here

	// If fail_data == 0 then we are processing a MemAlg
	if(fail_data == 0) {
	    // MemAlg consists of the memalg command byte and 3 memalg data bytes
	    unsigned char cmd_byte = _GET_BYTE(bcount, lmem, memidx);
	    
	    // Make sure it is a valid command byte.
	    if((cmd_byte != 0x80) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_CMD, cmd_byte);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
 
	    memalgID  = _GET_BYTE(bcount, lmem, memidx);
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 8;
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 16;

	    // Because we are using CAPMCNL.LoopCount = 1, the reported memalg is 1 greater than
	    // the memalg recorded in CPM memory.  Corrected here
	    // Make sure it is valid before the subtraction.
	    if((memalgID == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_MEMALGID);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    memalgID -= 1;
	    fail_count = 0;
	    return status_ok;
	}

	// It's not a MemAlg, so we need an SCA.  SCA change data can be from 1 to 4 bytes
	// plus an optional command byte for RPT.
	// Note: FLD is not supported in 8 pin mode.
	unsigned int   sca_bytes = 0;
	unsigned short sca_bits;
	bool           sca_continue;
	bool           sca_cmd;
	
	do {
	    sca_bits = _GET_BYTE(bcount, lmem, memidx);
	    sca_cmd = (0x80 & sca_bits) != 0;

	    if((sca_bytes == 0) && (sca_cmd) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, UNEXPECTED_CMD, sca_bits);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // If sca_cmd == TRUE then sca_bits contains a command rather than further SCA data.
	    // In this case we want to break out of the loop to prevent the command from being
	    // interpreted as SCA.
	    if(sca_cmd) break;
    
	    if((sca_bytes > 3) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_COUNT);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // Replace existing bits with those just read
	    sca &= ~(sca_mask << sca_shift[sca_bytes]);
	    sca |= (sca_bits & sca_mask) << sca_shift[sca_bytes];
	    sca_continue = (0x40 & sca_bits) != 0;
	    sca_bytes++;
	} while(sca_continue);

	// If sca_cmd is true then we can expect a RPT command,
	// but if not set then fail_data can be added to the table alone.
	if(!sca_cmd) {
	    // The table will contain 1 fail
	    fail_count = 1;

	    dtable[0].sca_num = sca;
	    dtable[0].fail_data = fail_data;

	    // Make sure it is valid sca number
	    if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    
	    return status_ok;
	}
	
	// If we got here then we are processing an RPT command.
	// (Only supported for 1 pin and 8 pin modes)
	// An RPT N command means that the current fail_data value occurred for N vectors 
	// up to and including this vector indicated by the current SCA in the preceding 1-4 bytes. 
	// Valid values of N = 2 .. 112 (CMD[6:0] = 1 .. 111)

	unsigned int cmd_count = sca_bits & 0x7f;

	// Verify that the command count is valid for 8 pin mode
	if(((cmd_count < MIN_RPT_COUNT) || (cmd_count > MAX_RPT_COUNT)) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d-%d-%d-%d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_RPT_COUNT, MIN_RPT_COUNT, MAX_RPT_COUNT, cmd_count);

	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}

	cmd_count++;
	sca -= cmd_count; // For RPT the sca is for the last entry
        
	for(unsigned int ridx = 0; ridx < cmd_count; ++ridx) {
	    if (ridx >= MAX_RPT_SIZE) 
		break;
	    dtable[ridx].sca_num = ++sca;
	    dtable[ridx].fail_data = fail_data;
	    fail_count++;
	}
    
	return status_ok;
    }

    // RcDecompress_24bit
    //
    // Args:
    //    RegCapMem * mem    - regcap memory, packed into an unsigned int array
    //                         only used on first call
    //    EV_DTable * dtable - a returned data table consisting of index/data pairs.
    //                         fail_count gives the size of the table.
    //                         Only valid if fail_count > 0
    //    int & memalgID     - a unique 24-bit memalgID. 
    //                         only valid if fail_count == 0
    //    unsigned32 rcMemSz - regcap memory size.
    //                         only used on first call
    //    int & fail_count   - if -1 then done. if 0 then setting memalgID. if > 0 then setting dtable
    // 
    // Ret:
    //    status_ok          - all is well
    //    status_mem_corrupt - regcap memory is corrupt
    //
    int RcDecompress_24bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count)
    {
	// avoid compiler warnings until implemented
	mem; dtable; memalgID; rcMemSz; fail_count;
	return status_param_err;
    }

    // RcDecompress_32bit
    //
    // Args:
    //    RegCapMem * mem    - regcap memory, packed into an unsigned int array
    //                         only used on first call
    //    EV_DTable * dtable - a returned data table consisting of index/data pairs.
    //                         fail_count gives the size of the table.
    //                         Only valid if fail_count > 0
    //    int & memalgID     - a unique 24-bit memalgID. 
    //                         only valid if fail_count == 0
    //    unsigned32 rcMemSz - regcap memory size.
    //                         only used on first call
    //    int & fail_count   - if -1 then done. if 0 then setting memalgID. if > 0 then setting dtable
    // 
    // Ret:
    //    status_ok          - all is well
    //    status_mem_corrupt - regcap memory is corrupt
    //
    int RcDecompress_32bit(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz, int & fail_count)
    {
	// The static variables are initialized only when we start a new RegCapMem table
	static unsigned32   sca;
	static unsigned32   memidx;    // Index into mem
	static unsigned32   bcount;    // Even/odd byte counter
	static unsigned32   memsz;
	static unsigned32 * lmem = NULL;
  	static const char * RegCapWidthStr = "32"; // for error messages

	// Non-static variables are initialized as needed
	unsigned short fail_data;
	fail_count = 0;

	// A non-NULL ptr means we are just starting and need to initialize everything
	if(mem != NULL) {
	    sca    = 0;
	    memidx = 0;
	    bcount = 0;
	    memsz = rcMemSz;
	    lmem = mem;
	}

	// First, check to see if RegCap memory has been exhausted
	if(bcount >= memsz) {
	    fail_count = -1;
	    return status_ok;
	}

	// The byte count reported by regcap will include pad bytes at the end so the total size
	// of regcap memory (a 16-bit wide memory)  will be a mod 4 == 0 number.  Pad bytes are 
	// always 0.  If we have exhausted the non-pad portion of regcap memory, we are done and 
	// need to report that.
	if((memsz - bcount) < 8) {
	    boolean doneflag = TRUE;
	    for( unsigned int padidx = bcount; padidx < memsz; ++padidx) {
		unsigned char padbyte = _BYTE_FROM_RCMEM(lmem, padidx);
		doneflag &= (0 == padbyte);   // Any non-zero sets doneflag FALSE
	    }
	    if(TRUE == doneflag) {
		fail_count = -1;
		return status_ok;
	    }
	}

	// We always start with fail_data, get the low byte first,
	fail_data = _GET_BYTE(bcount, lmem, memidx);

	// Then the high byte
	fail_data |= _GET_BYTE(bcount, lmem, memidx) << 8;

	// The "State Machine" starts here

	// If fail_data == 0 then we are processing a MemAlg
	if(fail_data == 0) {
	    // MemAlg consists of the memalg command byte and 3 memalg data bytes
	    unsigned char cmd_byte = _GET_BYTE(bcount, lmem, memidx);

	    // Make sure it is a valid command byte.
	    if((cmd_byte != 0x80) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_CMD, cmd_byte);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    memalgID  = _GET_BYTE(bcount, lmem, memidx);
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 8;
	    memalgID |= _GET_BYTE(bcount, lmem, memidx) << 16;
	    
	    // Because we are using CAPMCNL.LoopCount = 1, the reported memalg is 1 greater than
	    // the memalg recorded in CPM memory.  Corrected here
	    // Make sure it is valid before the subtraction.
	    if((memalgID == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_MEMALGID);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    memalgID -= 1;
	    fail_count = 0;
	    return status_ok;
	}

	// It's not a MemAlg, so we need an SCA.  SCA change data can be from 1 to 4 bytes
	// plus an optional command byte for FLD
	// Note: RPT is not supported in 32 pin mode.
	unsigned int   sca_bytes = 0;
	unsigned short sca_bits;
	bool           sca_continue;
	bool           sca_cmd;
	
	do {
	    sca_bits = _GET_BYTE(bcount, lmem, memidx);
	    sca_cmd = (0x80 & sca_bits) != 0;

	    if((sca_bytes == 0) && (sca_cmd) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d-0x%02X",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, UNEXPECTED_CMD, sca_bits);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // If sca_cmd == TRUE then sca_bits contains a command rather than further SCA data.
	    // In this case we want to break out of the loop to prevent the command from being
	    // interpreted as SCA.
	    if(sca_cmd) break;
    
	    if((sca_bytes > 3) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_COUNT);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }

	    // Replace existing bits with those just read
	    sca &= ~(sca_mask << sca_shift[sca_bytes]);
	    sca |= (sca_bits & sca_mask) << sca_shift[sca_bytes];
	    sca_continue = (0x40 & sca_bits) != 0;
	    sca_bytes++;
	} while(sca_continue);

	// If sca_cmd is true then we can expect an FLD command,
	// but if not set then fail_data can be added to the table alone.
	if(!sca_cmd) {
	    // The table will contain 1 fail
	    fail_count = 1;

	    // In 32 pin mode the lsb of SCA now indicates the source of the 2 bytes of fail data stored in the ram. 
	    // SCA[0] = 1 indicates the low order bits [15:0]
	    // SCA[0] = 0 indicates the high order bits [31:16]
	    //
	    bool lowOrderBits = sca & 0x1;
	    dtable[0].sca_num   = lowOrderBits ? ((sca >> 1) + 1) : (sca >> 1);
	    dtable[0].fail_data = lowOrderBits ? fail_data : fail_data << 16;

	    // Make sure it is valid sca number
	    if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
		EV_String buff1;
		//buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
		//	       "The MTO data obtained from the hardware is invalid. "
		//	       "Internal error code %s-%02d",
		//	       ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);

		tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
		return status_mem_corrupt;
	    }
	    
	    return status_ok;
	}

	// If we got here then we are processing an FLD command.
	// (Only supported for 16 and 32 pin modes)
	// An FLD N command means that this cycle and the following N-1 cycles (2*N-2bytes) 
	// contain only fail_data with the SCA incremented by 1 for each fail_data pair in 32 bit mode.
	// No SCA or CMD bytes follow the fail_data. 
	// Valid values of N = 10 .. 16 (CMD[6:0] = 120 .. 126).
	
	unsigned int cmd_count = sca_bits & 0x7f;

	// Verify that the command count is valid for 32 pin mode
	if(((cmd_count < MIN_FLD_COUNT) || (cmd_count > MAX_FLD_COUNT)) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d-%d-%d-%d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_FLD_COUNT, MIN_FLD_COUNT, MAX_FLD_COUNT, cmd_count);

	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}

	// Extract the number of fld cycles
	unsigned int num_fld_cycles = cmd_count - 110;

	// In 32 pin mode the lsb of SCA now indicates the source of the 2 bytes of fail data stored in the ram. 
	// SCA[0] = 1 indicates the low  order bits [15:0]
	// SCA[0] = 0 indicates the high order bits [31:16]
	//
        bool lowOrderBits = sca & 0x1;
	if(lowOrderBits) {
	    dtable[0].sca_num = (sca >> 1) + 1;
	    dtable[0].fail_data = fail_data;
	}
	else {
	    dtable[0].sca_num = (sca >> 1);
	    dtable[0].fail_data = fail_data << 16;
	}
	
	// Make sure it is valid sca number
	if((dtable[0].sca_num == 0) && (Singleton::getInstance()->ReportErrors())) {
	    EV_String buff1;
	    //buff1.sprintf ("Unable to complete the MTO operation for thread \"%s\". "
	    //    	   "The MTO data obtained from the hardware is invalid. "
	    //    	   "Internal error code %s-%02d",
	    //    	   ev_RunTime.GetThreadName(), RegCapWidthStr, WRONG_SCA_VALUE);
	    
	    tr_error_handler (ERR_EVERROR, TEST_PATTERNS, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1.getString());
	    return status_mem_corrupt;
	}
	    
	sca += 0x2; // Increment SCA[1]	
	fail_count = 1;

	for(unsigned int fidx = 1; fidx < num_fld_cycles; fidx++) {
	    if (fidx >= MAX_RPT_SIZE)
		break;
	    fail_data  = _GET_BYTE(bcount, lmem, memidx);
	    fail_data |= _GET_BYTE(bcount, lmem, memidx) << 8;

	    // If the last fail_data was for the lowOrderBits then the next one 
	    // is for the highOrderBits and vise-versa.
	    lowOrderBits = !lowOrderBits;

	    if(lowOrderBits) {
		dtable[fail_count].sca_num = (sca >> 1) + 1;
		dtable[fail_count++].fail_data = fail_data;
		sca += 0x2; // Increment SCA[1]
	    }
	    else {
		dtable[fail_count-1].fail_data |= fail_data << 16;
	    }
	}

	return status_ok;
    }

} // end extern "C"

// ProcessMemAlg
//
static int ProcessMemAlg(unsigned32 MemAlg, evM_LookupData ** AddrLookup)
{
    return status_param_err;

#if PRINTF > 0   
    printf("ProcessMemAlg MemAlg = %d Idx.Id.FLMId = %d Idx.Id.LId = %d\n",
	                  MemAlg,     Idx.Id.FLMId,     Idx.Id.LId);
#endif
    
}

// ProcessDataTable
//
static int ProcessDataTable(
			    EVe_BitMap           * BmPtr, 
			    ev_VMBitMap          & BM,
			    EV_DTable            * dtable, 
			    unsigned32             num_entries,  
			    unsigned32             regcap_width,
			    evM_LookupData       * AddrLookup, 
			    EV_RegCapToPECLookup * Rc2PecLookup, 
			    EV_PECLookups        * PecLookup
			    )
{
    unsigned32 tidx;  // Table index
    unsigned32 bidx;  // Bit index
    unsigned32 flog;  // Flog
    unsigned32 fdat;  // Fail data
    unsigned32 bit;   // A regcap bit
    unsigned32 pch;   // PEC channel (from regcap pin)
    unsigned32 site;  // Site (from PEC channel
    unsigned32 pin;   // Pin (from PEC channel)
    int        Xloc, Yloc, Zloc;
    
#if PRINTF > 0
    printf("ProcessDataTable num_entries = %d \n",
	                     num_entries);
#endif

    for(tidx = 0; tidx < num_entries; ++tidx) {
	if (tidx >= MAX_RPT_SIZE)
	    break;
	flog = dtable[tidx].sca_num;                    // Get FLOG
	fdat = dtable[tidx].fail_data;                  // Get Fail Data
	if (0 == fdat) continue;         
	
	// Flogs start at 1, lookup array starts at 0, so use flog - 1 as index
	AddrLookup->Lookup((flog - 1), Xloc, Yloc, Zloc);     // Get X,Y,Z based on FLOG
	
#if PRINTF > 1
	printf(" tidx %02d sca_num 0x%08X fdat 0x%08X Xloc %04d Yloc %04d Zloc %04d\n",
	         tidx,     flog,          fdat,       Xloc,     Yloc,     Zloc);
#endif

	bit = 0x1;
	for(bidx = 0; bidx < regcap_width; ++bidx) {
	    if(0 != (bit & fdat)) {
		
		pch  = Rc2PecLookup->Lookup[bidx];
		site = PecLookup->PecSite[pch];
		pin  = PecLookup->PecPin[pch];
#if PRINTF > 2		
		printf("    bit 0x%08X pch %04d pin %04d\n",
		            bit,       pch,     pin);
#endif
		if (BmPtr->ES_IsSiteSet (site) && (BM.AddFail (site - 1, pin, Xloc, Yloc, Zloc) > BmPtr->GetMaxFailToLog())) {
		    BM.SetTermStatus (site - 1, EVMD_TerminateByFails);
		    BmPtr -> ES_RemoveSite (site);
		    if (BmPtr->ES_NumberOfSites () < 1) {
			return status_no_active_sites;
		    }
		}
	    }
	    
	    bit <<= 1;
	}
    }
    
    return status_ok;
}

#endif  // #if defined (PHASE_EXEC_LIB)
#endif  // #if !TPA

