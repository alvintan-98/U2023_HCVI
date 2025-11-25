// ***************************************************************************** 
// XS_DSPCapt.cpp
// ***************************************************************************** 

#include <algorithm>


#include <msd/etic/EVm_Capture.h>  

#include "dev/UTLDigitalSupport.h"
#include "dev/UTLPatternSupport.h"
#include "XS_DSPCapt.h"

extern void XS_VerifyPinGroup(const int &pgid);          // declared in /vobs/idrivers/support_lib/include/xs/XS_Utilities.h

// Convert MSD_STATUS to XS_MSD_STATUS, used for generating error messages
enum XS_MSD_STATUS
{
    XS_MSD_OK= 0,                // MSD_OK
    XS_MSD_ERROR,                // MSD_ERROR
    XS_MSD_UNKNOWN_TIMESET,      // MSD_UNKNOWN_TIMESET
    XS_MSD_BAD_TIMESET,          // MSD_BAD_TIMESET
    XS_MSD_BAD_ARRAY_SIZE,       // MSD_BAD_ARRAY_SIZE    
    XS_MSD_BAD_PARAM,            // MSD_BAD_PARAM
    XS_MSD_UNKNOWN_WAVEFORM,     // MSD_UNKNOWN_WAVEFORM
    XS_MSD_INVALID_LABEL,        // MSD_INVALID_LABEL
    XS_MSD_ALREADY_DEFINED,      // MSD_ALREADY_DEFINED
    XS_MSD_NOT_READY,            // MSD_NOT_READY
    XS_MSD_ALLOCATION_FAILED,    // MSD_ALLOCATION_FAILED
    XS_MSD_UNSUPPORTED_HW,       // MSD_UNSUPPORTED_HW
    XS_MSD_TIMEOUT,              // MSD_TIMEOUT
    XS_MSD_SITE_CONFLICT,        // MSD_REDEFINE_OK
    XS_MSD_REDEFINE_OK,          // Not an actual error, but required to take care of memory leakage
    NUM_XS_MSD_ERRORS
}; 


// Convert MSD_STATUS to XS_MSD_STATUS, adopted from Etic/VX driver's error message
static const char *MSD_ErrorMsg[] =
{
    "No error",                  // MSD_OK
    "previous error(s)",         // MSD_ERROR
    "unknown timeset",           // MSD_UNKNOWN_TIMESET
    "bad timeset",               // MSD_BAD_TIMESET
    "bad array size",            // MSD_BAD_ARRAY_SIZE
    "bad parameters",            // MSD_BAD_PARAM
    "unknown waveform",          // MSD_UNKNOWN_WAVEFORM
    "invalid pattern label",     // MSD_INVALID_LABEL
    "reference name defined",    // MSD_ALREADY_DEFINED
    "set up not ready",          // MSD_NOT_READY
    "memory allocation failed",  // MSD_ALLOCATION_FAILED
    "hardware unsupported",      // MSD_UNSUPPORTED_HW
    "hardware timeout",          // MSD_TIMEOUT
    "site resource conflict",    // MSD_REDEFINE_OK
    "redefine o.k.",             // Not an actual error, but required to take care of memory leakage
    "unknown MSD error"
}; // by index of XS_MSD_STATUS; 

static XS_MSD_STATUS decodeMSD_Status(const MSD_STATUS &msdStatus)
{

    XS_MSD_STATUS retCode; 
    switch (msdStatus)
    {
        case MSD_OK:                 retCode = XS_MSD_OK; break;
        case MSD_ERROR:              retCode = XS_MSD_ERROR; break;
        case MSD_UNKNOWN_TIMESET:    retCode = XS_MSD_UNKNOWN_TIMESET; break;
        case MSD_BAD_TIMESET:        retCode = XS_MSD_BAD_TIMESET; break;
        case MSD_BAD_ARRAY_SIZE:     retCode = XS_MSD_BAD_ARRAY_SIZE; break;
        case MSD_BAD_PARAM:          retCode = XS_MSD_BAD_PARAM; break;
        case MSD_UNKNOWN_WAVEFORM:   retCode = XS_MSD_UNKNOWN_WAVEFORM; break;
        case MSD_INVALID_LABEL:      retCode = XS_MSD_INVALID_LABEL; break;
        case MSD_ALREADY_DEFINED:    retCode = XS_MSD_ALREADY_DEFINED; break;
        case MSD_NOT_READY:          retCode = XS_MSD_NOT_READY; break;
        case MSD_ALLOCATION_FAILED:  retCode = XS_MSD_ALLOCATION_FAILED; break;
        case MSD_UNSUPPORTED_HW:     retCode = XS_MSD_UNSUPPORTED_HW; break;
        case MSD_TIMEOUT:            retCode = XS_MSD_TIMEOUT; break;
        case MSD_SITE_CONFLICT:      retCode = XS_MSD_REDEFINE_OK; break;
        case MSD_REDEFINE_OK:
        case NUM_XS_MSD_ERRORS:
        default:
            retCode = NUM_XS_MSD_ERRORS; break;
    }
    return retCode;
}

//                                                                         
// Supports for DSP Send and Capture
// Error messages can be shared
enum DS_ERROR_TYPE
{
    DS_Error_Scope = 0,
    DS_Error_Context,
    DS_Error_Param,
    DS_Error_Unsupported,
    DS_Error_Improper_Setup,
    DS_Error_Map_Error,
    DS_Error_Etic_Error,
    DS_Error_MSD_Error,
    DS_Error_Data_Size,
    DS_Error_Mixed_Ref,
    DS_Error_Invalid,
    DC_Error_Invalid
};


// one to one error message with enum DS_ERROR_TYPE
static const char *DSP_ErrorFormat[] = {
    "Attempt made to perform \"%s\" when no proper pattern setup object has set up.",        // DS_Error_Scope
    "Attempt made to perform \"%s\" when no %s pattern setup object is in scope.",           // DS_Error_Context
    "Attempt made to perform \"%s\" with invalid parameter \"%s\" setting.",                 // DS_Error_Param
    "Attempt made to perform \"%s\" which is not ready for this time.",                      // DS_Error_Unsupported
    "Attempt made to perform \"%s\" while no proper parameter(s) set correctly.",            // DS_Error_Improper_Setup
    "Attempt made to perform \"%s\" while Map return error.",                                // DS_Error_Map_Error
    "Attempt made to perform \"%s\" while Etic return error status %d.",                     // DS_Error_Etic_Error
    "Failed to \"%s\" due to %s.",                                                           // DS_Error_MSD_Error
    "%s : Data size\'%d\' is more than it can be loaded into specified allowed\'%d\'",       // DS_rror_Data_Size
    "Attempt made to perform \"%s\" with mixed %s Send \"%s\" and %s Send \"%s\" setting.",  // DS_Error_Mixed_Ref
    "Illegal calls(valid are DefineParallelSend, DefineSerialSend, LoadSend,GetDSPNames,GetSendInfo, ClearSend, ClearAllSends, StartSend)",// DS_Error_Invalid
    "Illegal calls(valid are DefineParallelCapture, DefineSerialCapture, LoadCapture,GetCaptureNames,GetCaptureInfo, ClearCapture, ClearAllCaptures, StartCapture, WaitForCapture, ReadCapture, ReadCaptureWordCount)"  // DC_Error_Invalid
};

static void reportMSDError(const MSD_STATUS &msdStatus, const char *functName)
{
    char errMsg[400];
    sprintf(errMsg, DSP_ErrorFormat[DS_Error_MSD_Error], functName, MSD_ErrorMsg[decodeMSD_Status(msdStatus)]);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//==============================================================================
// DSP Capture Supports 
//==============================================================================

enum DSP_DC_FUNCTION_NAME_TYPE
{
    DSP_DC_PCAPT_1 = 0,        // DIGITAL_PR_DC_PCAPT
    DSP_DC_PCAPT_2,            // DIGITAL_PR_DC_PCAPT
    DSP_DC_PCAPT_3,            // DIGITAL_PR_DC_PCAPT
    DSP_DC_PCAPT_4,            // DIGITAL_PR_DC_PCAPT
    DSP_DC_SCAPT_1,            // DIGITAL_PR_DC_SCAPT,
    DSP_DC_SCAPT_2,            // DIGITAL_PR_DC_SCAPT,
    DSP_DC_SNAMES,             // DIGITAL_PR_DC_SNAMES, (this property no longer exists)
    DSP_DC_NAME,               // DIGITAL_PR_DC_NAME,   (this property no longer exists)
    DSP_DC_CINFO,              // DIGITAL_PR_DC_CINFO,  (this property no longer exists)
    DSP_DC_WAIT,               // DIGITAL_PR_DC_WAIT, 
    DSP_DC_READ_1,             // DIGITAL_PR_DC_READ_1, (this property no longer exists)
    DSP_DC_READ_2,             // DIGITAL_PR_DC_READ_2, (this property no longer exists)
    DSP_DC_RCAPT_1,            // DIGITAL_PR_DC_RCAPT, 
    DSP_DC_RCAPT_2,            // DIGITAL_PR_DC_RCAPT, 
    DSP_DC_START_1,            // DIGITAL_PR_DC_START
    DSP_DC_START_2,            // DIGITAL_PR_DC_START
    DSP_DC_WORDC,              // DIGITAL_PR_DC_WORDC
    DSP_DC_INVALID_FUNCTION
};

const char *DSP_DC_FunctionName[] = {
    "DefineParallelCapture ",                       // index DSP_DC_PCAPT_1 = 0,
    "DefineParallelCapture using CaptureRef ",      // index DSP_DC_PCAPT_2
    "ClearCapture ",                                // index DSP_DC_PCAPT_3
    "ClearAllCaptures ",                            // index DSP_DC_PCAPT_4
    "DefineSerialCapture ",                         // index DSP_DC_SCAPT_1     
    "DefineSerialCapture using CaptureRef ",        // index DSP_DC_SCAPT_2
    "GetCaptureNames ",                             // index DSP_DC_SNAMES      
    "Set Capture Name ",                            // index DSP_DC_NAME
    "GetCaptureInfo ",                              // index DSP_DC_CINFO   
    "WaitForCapture ",                              // index DSP_DC_WAIT,
    "ReadCapture setting",                          // index DSP_DC_READ_1,
    "ReadCapture setting with Offset",              // index DSP_DC_READ_2,
    "ReadCapture ",                                 // index DSP_DC_RCAPT_1,
    "ReadCapture using Offset ",                    // index DSP_DC_RCAPT_2,
    "StartCapture ",                                // index DSP_DC_START_1, 
    "StartCapture using Offset ",                   // index DSP_DC_START_2, 
    "ReadCaptureWordCount ",                        // index DSP_DC_WORDC,   
    "Unsupported Function"                          //  DSP_DC_INVALID_FUNCTION
 };

// ***************************************************************************************
//     XS_DSPCaptMgr class
// ***************************************************************************************

XS_DSPCaptMgr * XS_DSPCaptMgr::_instance = 0;    // static singleton pointer

// get pointer to singleton
XS_DSPCaptMgr * XS_DSPCaptMgr::getInstance()
{
    if (_instance == NULL)
    {
        _instance = new XS_DSPCaptMgr();
    }
    return _instance;
}

XS_DSPCaptMgr::XS_DSPCaptMgr()
{
}

XS_DSPCaptMgr::~XS_DSPCaptMgr()
{
    clearDSPCaptureMap(UTL_VOID);
}

bool XS_DSPCaptMgr::debugDump(FILE *fp) const
{
    fprintf(fp, "Start of XS_DSPCaptMgr::debugDump ()\n");

    for (XS_DSPCaptMap::const_iterator itr = _dspCapts.begin(); itr != _dspCapts.end(); ++itr)
    {
        (itr->second)->debugDump(fp);
    }

    fprintf(fp, "End of XS_DSPCaptMgr::debugDump ()\n");

    return true;
}

XS_DSPCapt * XS_DSPCaptMgr::findDSPCapt(const StringS & name)
{
    XS_DSPCapt *dspCapt = NULL;
    XS_DSPCaptMap::iterator itr = _dspCapts.find(name);
    if (itr != _dspCapts.end())
    {
        dspCapt = itr->second;
    }
    return dspCapt;
}

// add DSP Capture parallel and serial
XS_DSPCapt * XS_DSPCaptMgr::addDSPCapt(DigitalCaptureTypeS type,
                                       const PinML &pins,
                                       const StringS& name,
                                       const StringS &captureRef,
                                       const UnsignedS &maxWords,
                                       const UnsignedS &wordSize,
                                       const WordOrientationS &orient)
{
    XS_DSPCapt *dspCapt = NULL;
    XS_DSPCaptMap::iterator itr = _dspCapts.find(name);

    if (itr != _dspCapts.end())
    {  // just sanity check, the logic of generic diver prevents this to happen.
        dspCapt = itr->second;
        delete dspCapt;
    }

    dspCapt = new XS_DSPCapt(type, pins, name, maxWords, wordSize, orient, captureRef);

    if (dspCapt != NULL)
    {
        _dspCapts[name] = dspCapt;
    }

    return dspCapt;
}

void XS_DSPCaptMgr::clearDSPCaptureMap(const StringS& name)
{
    //std::cout << "---------------------Begin Capture Map Dump----------------" << endl;
    //debugDump(stdout);
    //std::cout << "---------------------  End Capture Map Dump-----------------" << endl;

    MSD_STATUS msdStatus;

    if ((name == UTL_VOID) || !(name.Valid()) || (name.Length() == 0))
    {
        // clear all
        for (XS_DSPCaptMap::iterator itr = _dspCapts.begin(); itr != _dspCapts.end(); ++itr)
        {
            delete itr->second;  // clear the XS_DSPCapt data
        }
        _dspCapts.clear();

        // clear all DSP capture definitions from enVision
        msdStatus = EVm_CaptureClearAll();

        if (msdStatus != MSD_OK)
        {
            reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_PCAPT_4]);
            return;
        }
    }
    else
    {
        // clear one DSP capture
        XS_DSPCaptMap::iterator itr = _dspCapts.find(name);
        if (itr != _dspCapts.end())
        {
            delete itr->second;
            _dspCapts.erase(itr);
        }
    }
}

void XS_DSPCaptMgr::startDSPCapture(const StringS1D &names, const UnsignedS1D &offset, const UnsignedS1D &length)
{
    for (int idx = 0; idx < names.GetSize(); idx++)
    {
        XS_DSPCapt *dspCapt = findDSPCapt(names[idx]);

        UnsignedS off, len;

        if (offset == UTL_VOID) off = 0;
        else off = offset[idx];

        if (length == UTL_VOID) len = dspCapt->getMaxWordCount();
        else len = length[idx];

        MSD_STATUS msdStatus = EVm_CaptureEnable(dspCapt->getName(), off, len);

        if (msdStatus != MSD_OK)
        {
            reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_START_2]);
            return;
        }
    }
}

// ***************************************************************************************
//     XS_DSPCapt class
// ***************************************************************************************

XS_DSPCapt::XS_DSPCapt(DigitalCaptureTypeS type,
                       const PinML &pins,
                       const StringS &name,
                       const UnsignedS &maxWords,
                       const UnsignedS &wordSize,
                       const WordOrientationS &orient,
                       const StringS &captureRef) :
        _type(type),
        _pins(pins),
        _name(name),
        _captureRef(captureRef),
        _maxWordCount(maxWords),
        _wordSize(wordSize),
        _orient(orient)
{
    MSD_STATUS msdStatus;
    EV_Pgid pgid = UTL_GetPgidFromPinML(_pins);

    // get muxMode
    PinML user_pins;
    bool invalid_pins = FALSE;
    UTL_MuxModeType mux_mode = UTL_noMux;

    if (UTLPatternSupport::ValidatePinReferenceInfo(_captureRef, user_pins, invalid_pins, mux_mode) == UTL_PAT_REF_Invalid || mux_mode == UTL_MuxInvalid)
    {
        std::stringstream msg;
        msg << "Unable to define capture waveform.  Please check to make sure that the capture reference name, \"";
        msg << _captureRef;
        msg << "\" and pins \"" << pins << "\" match with what is in the pattern.";

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    int muxMode = (mux_mode == UTL_QuadMux)? 4 : ((mux_mode == UTL_DualMux)? 2: 1);


    if (_type == DIGITAL_CAPTURE_PARALLEL || ((_type == DIGITAL_CAPTURE_SERIAL) && (wordSize == 1)))  // serial capture word size 1 doesn't work, use parallel)
    {
        msdStatus = EVm_CaptureDefineParallel(pgid,
                                              (const char *) _name,
                                              _maxWordCount,
                                              muxMode);
        if (msdStatus != MSD_OK)
        {
            reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_PCAPT_1]);
            return;
        }
    }
    else
    {
        boolean msbFirst = (_orient == WORD_MSB_FIRST) ? true : false;

        msdStatus = EVm_CaptureDefineSerial(pgid,
                                            (const char *) _name,
                                            _maxWordCount,
                                            _wordSize,
                                            msbFirst,
                                            muxMode);
        if (msdStatus != MSD_OK)
        {
            reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_SCAPT_1]);
            return;
        }
    }

    // make pgid known to TPA side, spr135698
    EV_Pgid pgid1;
    unsigned int address, vectors = TR_NO_INT;
    unsigned short mode, width;
    msdStatus = EVm_CaptureGetWaveform(_name, mode, pgid1, vectors, width, address);

    if (msdStatus != MSD_OK)
    {
        reportMSDError(msdStatus, (_type == DIGITAL_CAPTURE_PARALLEL) ? DSP_DC_FunctionName[DSP_DC_PCAPT_1] : DSP_DC_FunctionName[DSP_DC_SCAPT_1]);
        return;
    }
    XS_VerifyPinGroup(pgid1);  // make the pgid known to TPA
}

XS_DSPCapt::~XS_DSPCapt()
{
    if (_captureRef == NULL || strlen(_captureRef) == 0) return;

    MSD_STATUS msdStatus = EVm_CaptureClear(_name);

    if (msdStatus != MSD_OK)
    {
        reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_PCAPT_3]);
    }
}

bool XS_DSPCapt::debugDump(FILE *fp) const
                           {
    fprintf(fp, "Start of XS_DSPCapt::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this);	// 32_to_64_porting
    fprintf(fp, "	Type = %s\n", (_type == DIGITAL_CAPTURE_SERIAL) ? "DIGITAL_CAPTURE_SERIAL" : "DIGITAL_CAPTURE_PARALLEL");
    fprintf(fp, "	Name = %s\n", (const char *) _name);
    fprintf(fp, "	CaptureRef = %s\n", (const char *) _captureRef);
    fprintf(fp, "	WordCount = %d\n", _maxWordCount);
    fprintf(fp, "	WordSize = %d\n", _wordSize);
    fprintf(fp, "	Orientation = %s\n", (_orient == WORD_MSB_FIRST) ? "WORD_MSB_FIRST" : "WORD_LSB_FIRST");
    fprintf(fp, "End of XS_DSPCapt::debugDump ()\n");

    return true;
}

#define BITTOBYTE(a) (((a)-1)/16+1)           // DEFINED in $msetic/msd/FXSys/FXWaveMem.h
#define BITTOLWORD(a) (((a)-1)/32+1) 
void  XS_DSPCapt::readDSPCapture(UnsignedM1D &captureData, UnsignedS &offset, UnsignedS &length)
{
   // The legacy code in etic does not handle offset not modulo 4 use cases.  In those cases, 
   // 1) we set new offset to round-down to previous offset%4 (and new_length accordingly)
   // 2) read back capture data from etic
   // 3) when data is copied back to user array, we discard unwanted items
   UnsignedS new_offset(offset);
   UnsignedS new_length(length);

    if ((offset % 4) > 0) {
        new_offset = (((offset+3)/4) - 1)*4;
        new_length = length + (offset % 4);
    }


    // figure out how big is the data buffer going to be
    // memSize is the memory size for one site, totalBufferSize is the memory size for all sites
    // memSize is multiples of 4
    unsigned int memSize = 0, totalBufferSize = 0;

    MSD_STATUS msdStatus = EVm_CaptureReadDirectMemSize( (const char *)_name,
							 new_offset,
							 new_length,
							 &memSize, &totalBufferSize);


    if(msdStatus != MSD_OK)
    {
	reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_RCAPT_1]);
	return;
    }

    unsigned int maxMemSize = 0, maxBufferSize = 0;

    msdStatus = EVm_CaptureReadDirectMemSize( (const char *)_name,
                             0,
                             getMaxWordCount(),
                             &maxMemSize, &maxBufferSize);

    if(msdStatus != MSD_OK)
    {
    reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_RCAPT_1]);
    return;
    }

    maxBufferSize = std::max(maxBufferSize, totalBufferSize);

    // read capture data into the buffer
    unsigned32 * data = new unsigned32[maxBufferSize];
    memset (data, 0, maxBufferSize * sizeof(unsigned32));
            
    // firstWordOffset can be non zero because the data user wants to read may not happen to be at the boundary of 4
    unsigned int firstWordOffset = 0;
    // singleDiteDataSize is less or equal to memSize, it's how much data that user wants to read

    msdStatus = EVm_CaptureReadDirect( (const char *)_name,
				       new_offset,
				       new_length,
				       data, NULL, // dual data pointer
				       memSize, &firstWordOffset);

    if(msdStatus != MSD_OK)
    {
	if(data)
	{ 
		delete [] data;
		data = NULL;
	}
	reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_RCAPT_1]);
	return;
    }

    unsigned short /*vector_size_in_short_word,*/ vector_size_in_long_word;

    if (_type == DIGITAL_CAPTURE_PARALLEL)
    {
	// vector_size_in_long_word will always be 1 because wordSize wider than
	// 32 bit is not supported in the enVision DSP parallel capture driver code down below
	unsigned short num_pins = _pins.GetNumPins(); 
	//vector_size_in_short_word = BITTOBYTE(num_pins);
	vector_size_in_long_word = BITTOLWORD(num_pins);
	// until now, memSize and firstWordOffset are in number of short words, we need to convert them to number of long words
	// for accessing "data" array, which is an array of int32s
	// SPR138248 - We will pack the data for all sites back to back in EVm_CaptureReadDirect() So:
	// SPR138248 - comment out -  firstWordOffset = firstWordOffset*vector_size_in_long_word/vector_size_in_short_word;
	// SPR138248 - comment out - memSize = memSize*vector_size_in_long_word/vector_size_in_short_word; SPR138248
	memSize = new_length*vector_size_in_long_word;
    }
    else
    { // serial capture
	//vector_size_in_short_word = BITTOBYTE(_wordSize);
	vector_size_in_long_word = BITTOLWORD(_wordSize);
	// capture memory was 16 bit wide for single stream serial capture, 8 bit wide for dual stream serial capture. 
	// By now, capture data has already been packed into 32 bit wide words, with no paddings at begin or end
	// i.e. there is no gap between site data if there are multiple sites
	memSize = new_length*vector_size_in_long_word;
    }

    unsigned32* siteData = data;
    captureData.Resize(length*vector_size_in_long_word);

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        siteData += (offset%4)* vector_size_in_long_word;
	int memsz = 0;        
        unsigned int *dataPtrStart, *dataPtrEnd;
        captureData[*siteIter].GetPointers(dataPtrStart, dataPtrEnd);
        memsz = dataPtrEnd - dataPtrStart;
	memcpy(dataPtrStart,siteData, memsz*sizeof(unsigned));
	siteData += (memSize - ((offset%4)* vector_size_in_long_word)) ; // memSize could be bigger than memsz for parallel capture
    }
	delete []data;
}

void XS_DSPCapt::readDSPCaptureCount(UnsignedM &retWordCount)
{
    unsigned int startAddr = 0;
    MSD_STATUS msdStatus = EVm_CaptureReadDirectStartAddr((const char *) _name,
                                                          &startAddr);

    if (msdStatus != MSD_OK)
    {
        reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_WORDC]);
        return;
    }

    PinML refPins;
    bool isRefPinsInvalid = false;
    UTL_MuxModeType muxModeType = UTL_noMux;
    UTL_ReferenceType refType = UTL_ReferenceType(UTLPatternSupport::ValidatePinReferenceInfo(_captureRef, refPins, isRefPinsInvalid, muxModeType));

    if (refType == UTL_PAT_REF_Invalid || muxModeType == UTL_MuxInvalid)
    {
        reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_WORDC]);
        return;
    }

    int muxMode = (muxModeType == UTL_QuadMux) ? 4 : ((muxModeType == UTL_DualMux) ? 2 : 1);

    const utl_IPinML utl_Pins = UTL_GetInternalPinML(_pins);
    unsigned short pinsCnt = _pins.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        const utl_PinSRec pinSrec = utl_Pins.GetPinRec(*siteIter, 0);
        int ch = pinSrec.GetInstance();
        unsigned word_count = evReg.Read(CAPWRADDR, ch);
        unsigned lcv = (evReg.Read(CAPCNL, ch) & 0x00070000) >> 16;
        unsigned dualStream = (evReg.Read(CAPCNL, ch) & 0x00000040);

        if (_type == DIGITAL_CAPTURE_SERIAL)
        {
            if (dualStream)
            {
                //std::cout << "Serial Dual Stream" << " start_addr=" << startAddr << "word_count=" << word_count << " lcv=" << lcv << std::endl;
                word_count = word_count - startAddr + lcv;
                word_count = (word_count / ((_wordSize + 7) / 8));
            }
            else
            {
                //std::cout << "Serial Single Stream" << " start_addr=" << startAddr << " word_count=" << word_count << " lcv=" << lcv << std::endl;
                word_count = word_count - startAddr + lcv;
                word_count = (word_count / ((_wordSize + 15) / 16));
            }
        }
        else
        {
            //std::cout << "Parallel" << " start_addr=" << startAddr << " word_count=" << word_count << " lcv=" << lcv << std::endl;
            word_count = (word_count - startAddr + lcv) * muxMode;
        }

        retWordCount[*siteIter] = word_count;
    }
}

void XS_DSPCapt::waitForDSPCapture(const double &timeout, BoolM &timeoutStatus)
{
    ev_multi_boolean capt_completed;

    MSD_STATUS msdStatus = EVm_CaptureWait((const char *) _name, timeout, capt_completed);

    if (msdStatus != MSD_OK)
    {
        reportMSDError(msdStatus, DSP_DC_FunctionName[DSP_DC_WAIT]);
        return;
    }

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
        timeoutStatus[*siteIter] = !capt_completed[*siteIter];

}
