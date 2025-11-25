// ***************************************************************************** 
// UTL_ModelSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 

#include <UTL_ModelInterface.h>
#include <dev/UTL_ModelSupport.h>
#include <UnisonDriver.h>
#include <utl_PinML.h>
#include <dev/UTLSystem.h>
#include <utl_Expression.h>
#include <UTL_UTest.h>
#include <RunTimeData.hxx>
#include <contextStack.hxx>

#include "stgcore/licensing/client/Licensing.h"

using namespace std;

#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"      

static int utl_compute_compatibility()
{
    static int rfslots[] = { 228, 20, 52, 229, 21, 53 };
    using namespace LTXC;
    using namespace Core;
    TesterBusIf testerBusIf;
    testerBusIf.busDetect();
    std::string const &systemType (testerBusIf.getSystemConfiguratorName());
    TesterBus::InstrumentTable &instTable (TesterBus::InstrumentTable::getInstrumentTable());
    TesterBus::UserSystemTranslator const &thTranslator (testerBusIf.getUserSystemTranslator(systemType));
    TesterBus::InstrumentTable::InstrBaseList const &instruments( instTable.getInstruments());
    for (TesterBus::InstrumentTable::InstrBaseList::const_iterator slItr(instruments.begin()), iEnd(instruments.end()); slItr != iEnd; ++slItr) {
        InstrumentBase const *const instBase(*slItr);
        int slotTB(instBase->getSlotId());
        short slotUTL(thTranslator.system2userSlot(slotTB));
        for (int ii = 0; ii < sizeof(rfslots) / sizeof(rfslots[0]); ++ii) {
            if (slotUTL == rfslots[ii]) {
                InstrumentId const &instID((instTable.getInstrument(slotTB)) -> getId());
                std::string PartName = instID.partName();
                if (PartName == "RED_DRAGON" || PartName == "RED_DRAGON_6G")
                    return 2;
            }
        }
    }
    return 1;           // Default compatibility level
}

bool
UTL_ModelPinGroupDirty(int Pgid, int IFID)
{
    EV_Pgid pgid = Pgid;
    if (pgid.IsGroup()) {
        EV_PinGroupData *data = pgid.GetData();
        if ((data != NULL) && (data -> GetStatus(IFID) == FALSE)) { 
            data -> SetStatus(TRUE, IFID); 
            return true;
        }
    }
    return false;
}

unsigned int
UTL_GetInfrastructureID(const std::string &systemName)
{
    unsigned int id = 0;
    // first bit is for legacy status.
    if ( systemName == SYSTEM_DMD_NAME ) {
        id |= 0x00000002;
    }
    else if ( systemName == SYSTEM_X_NAME ) {
        id |= 0x00000004;
    }
    else if ( systemName == SYSTEM_PHX_NAME ) {
        id |= 0x00000008;
    }
    return id;
}

static UTL_ERR_CODE GetErrorCode(UTLBaseWrapper::ErrorType type)
{
    switch(type) {
	case UTLBaseWrapper::Advisory:	return UTL_ERR_GENERIC_ADVISORY;
	case UTLBaseWrapper::Warning:		return UTL_ERR_GENERIC_WARNING;
	case UTLBaseWrapper::Critical:	return UTL_ERR_GENERIC_CRITICAL;
	case UTLBaseWrapper::YesNo:		return UTL_ERR_GENERIC_YES_NO_DIALOG;
	default:
	    break;
    }
    return UTL_ERR_GENERIC_ADVISORY;
}



bool UTLBaseWrapper::
DisplayError(int hw_type, ErrorType err_type, const StringS &message)
{
    UTL_ERR_CODE code = GetErrorCode(err_type);
    const char *str = (const char *)message;
    UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(code, str, hw_type, UTL_ErrorValueList(), __FILE__, __LINE__);
    return (ans == UTL_ERR_DIALOG_ANSWER_YES) ? true : false;
}

bool UTLBaseWrapper::
DisplayError(int hw_type, ErrorType err_type, const StringS &message, const PinML &pins)
{
    UTL_ERR_CODE code = GetErrorCode(err_type);
    StringS mess2 = "Pins ";
    mess2 += pins.GetText();
    mess2 += " : ";
    mess2 += message;
    const char *str = (const char *)mess2;
    UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(code, str, hw_type, UTL_ErrorValueList(), __FILE__, __LINE__);
    return (ans == UTL_ERR_DIALOG_ANSWER_YES) ? true : false;
}

// get the generic driver name given the physical hardware type
// which selects which instance to match (there can be more than one)
// returns true if found
bool UTL_GetGenericDriverName (int hwtype_id, std::string &generic_name, int which)
{
    bool found = false;
    int index = 0;
    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager(); 

    int dm_hwtypes_num = pDM->GetHardwareTypeNum();
    for (int dm_hwtype_idx = 0; dm_hwtype_idx < dm_hwtypes_num; dm_hwtype_idx++)
    {
        UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *dm_hwtype = pDM->GetHardwareType( dm_hwtype_idx );
        if (dm_hwtype && dm_hwtype->hardware_type_id == hwtype_id)
        {
            UTL_DRIVER *hw_driver = dm_hwtype->driver;
            if (hw_driver)
            {
                if (which == index++)
                {
                    generic_name = hw_driver->GetGenericName();
                    found = true;
                    break;
                }
            }
        }
    }
    return found;
}

// ***************************************************************************** 

static unsigned int CachedCalibrationID = 0xFFFFFFFF;
static EVO_Calibration *CachedCalibrationPtr = NULL;

static EVO_Calibration *GetCalibrationPtr(unsigned int id)
{
    if (id != CachedCalibrationID) {
        BaseSymbol *sym = EV_CURTP -> GetObject(id);
        if ((sym != NULL) && (sym->CheckType(EV_CALIBRATION))) {
            CachedCalibrationPtr = (EVO_Calibration *)sym;
            CachedCalibrationID = id;
        }
        else {
            CachedCalibrationID = 0xFFFFFFFF;
            CachedCalibrationPtr = NULL;
        }
    }
    return CachedCalibrationPtr;
}


////////////////////////////// Begin MemoryBISTData support


/******************************************************************************/
class MemBistData
{
public: 

    MemBistData(const DigitalBISTDataStruct& Data, 
		BitMap& Map, 
		const CollectModeS& CollectMode, 
		const StringS& FrameDescriptor, 
		const UnsignedS& MemoryNumber,
		DigitalMemoryResultM& Result);
    ~MemBistData() {};

    void Execute();

private: 

    const DigitalBISTDataStruct& BistData;
    BitMap& BistBitMap;
    bool AccumRslt;
    const StringS& FrameDescriptor;
    const UnsignedS& DataFilterMemNum;
    DigitalMemoryResultM& Result;
};

/******************************************************************************/
class MemBistDataSingleton
{
public: 
    static MemBistDataSingleton *GetInstance();

    void
    GetResult(const DigitalBISTDataStruct& Data, 
	      BitMap& Map, 
	      const CollectModeS& CollectMode, 
	      const StringS& FrameDescriptor, 
	      const UnsignedS& MemoryNumber,
	      DigitalMemoryResultM& Result);

private: 

    MemBistDataSingleton();
    ~MemBistDataSingleton();

    static MemBistDataSingleton *Instance;
};

/******************************************************************************/
class BistDataConverter
{
public:
    BistDataConverter(const IntS1D& BistDataS);
    ~BistDataConverter();
    unsigned32 *GetArray();
private:
    unsigned32 *array;
};

/******************************************************************************/
class MBistUnpack {
public:
    MBistUnpack ();
    ~MBistUnpack ();

    bool SetFormat (const char *str, bool do_print);
    bool Ready (BitMap &bit_map, bool Accum ) const;
    bool Process (BitMap &bit_map, const SITE &site, const UnsignedS1D& BistDataS, int MemNum, bool Print) const;

private:
    static const unsigned32 Mask = 0xFFFFFFFF;

    char Format[8192];
    VIntArray Cmds;
    VIntArray MemCmds;
    short NBits;
    short NMod32Bits;
    short NWords;
    short NCmds;
    short NMemCmds;
    short NumData;
    char NumQ;
    char IsValid;
    
    MBistUnpack (const MBistUnpack &);		/* So they can't be used */
    MBistUnpack &operator = (const MBistUnpack &);
};

/* ***************************************************************************** */
/* MemBistData class implementation*/
/* ***************************************************************************** */

//------------------------------------------------------------------------------
MemBistData::
MemBistData(const DigitalBISTDataStruct& data, 
	    BitMap& bitMap, 
	    const CollectModeS& collectMode, 
	    const StringS& frameDescriptor, 
	    const UnsignedS& memoryNumber,
	    DigitalMemoryResultM& result) :
    BistData(data),
    BistBitMap(bitMap),
    AccumRslt(collectMode == COLLECT_ACCUMULATE),
    FrameDescriptor(frameDescriptor),
    DataFilterMemNum(memoryNumber),
    Result(result)
{}

//------------------------------------------------------------------------------
void MemBistData::
Execute() 
{
    bool DebugBist = false;
    if (TestProg.GetDatalogEnable() != DATALOG_FILTER_OFF)
	DebugBist = true;

    MBistUnpack MBist; 
    if (MBist.SetFormat (FrameDescriptor, DebugBist) == false) {
	Result = DIGITAL_MEM_FAIL;
	return;
    }

    if (MBist.Ready (BistBitMap, AccumRslt) == false) {
	Result = DIGITAL_MEM_FAIL;
	return;
    }

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
	// Skip Process if there is no data
	if (BistData.Stat[*siter] == DIGITAL_BIST_NONE) {
	    continue;
	}
	// Update BitMap even if the capture timed out
	if (MBist.Process (BistBitMap, *siter, BistData.Data[*siter], DataFilterMemNum, DebugBist) == false) {
	    Result[*siter] = DIGITAL_MEM_FAIL;
	}
	// Update Result if the capture timed out
	if (BistData.Stat[*siter] == DIGITAL_BIST_TIMEOUT) {
	    Result[*siter] = DIGITAL_MEM_TIMEOUT;
	}
    }
} 

/* ***************************************************************************** */
/* MemBistDataSingleton class implementation*/
/* ***************************************************************************** */

MemBistDataSingleton *MemBistDataSingleton::Instance = NULL;

//------------------------------------------------------------------------------
MemBistDataSingleton::MemBistDataSingleton() 
{}

//------------------------------------------------------------------------------
MemBistDataSingleton::~MemBistDataSingleton()
{
    if (Instance != NULL)
	delete Instance;
}

//------------------------------------------------------------------------------
MemBistDataSingleton *MemBistDataSingleton::
GetInstance()
{
    if (Instance == NULL)
	Instance = new MemBistDataSingleton();
    return Instance;
}

//------------------------------------------------------------------------------
void MemBistDataSingleton::
GetResult(const DigitalBISTDataStruct& Data, 
	  BitMap& Map, 
	  const CollectModeS& CollectMode, 
	  const StringS& FrameDescriptor, 
	  const UnsignedS& MemoryNumber,
	  DigitalMemoryResultM& Result)
{
    // FIX ME. After execution-time analysis, decide if we want to cache objects
    // instead of creating them on the stack.
    MemBistData data(Data, Map, CollectMode, FrameDescriptor, MemoryNumber, Result);
    data.Execute();
}

/* ***************************************************************************** */
/* BistDataConverter class implementation*/
/* ***************************************************************************** */

//------------------------------------------------------------------------------
BistDataConverter::BistDataConverter(const IntS1D& BistDataS) 
{ 
    array = new unsigned32 [BistDataS.GetSize()]; 
    for (int i=0; i < BistDataS.GetSize(); i++)
	array[i] = BistDataS[i];
}

//------------------------------------------------------------------------------
BistDataConverter::~BistDataConverter() 
{ 
    if (array) 
	delete []array; 
}

//------------------------------------------------------------------------------
unsigned32 * BistDataConverter::
GetArray() 
{ 
    return array; 
}

/* ***************************************************************************** */
/* MBistUnpack class implementation */
/* ***************************************************************************** */

//------------------------------------------------------------------------------
MBistUnpack::
MBistUnpack () : 
    NBits(0),
    NMod32Bits(0),
    NWords(0),
    NCmds(0),
    NMemCmds(0),
    NumData(0),
    NumQ(0),
    IsValid(false)
{
    memset (Format, char (0), sizeof (Format));
}

//------------------------------------------------------------------------------
MBistUnpack::
~MBistUnpack ()
{}

#define FTokens  " |'`\n\r\t/:,"
#define FMaxRegs	(1 + 1 + 1 + 16)
#define MSLOT		-1
#define XSLOT		0
#define YSLOT		1
#define DSLOT		2
#define QSLOT		3

static struct {
    char Upper;
    char Lower;
    int BitOffset;
    int BitSize;
    int WordNum;
    int NumWords;
} ev_BitInfo[] = {
    {	'X',	'x',	XSLOT*16,	16,	XSLOT,	1	},
    {	'Y',	'y',	YSLOT*16,	16,	YSLOT,	1	},
    {	'D',	'd',	DSLOT*16,	8,	DSLOT,	1	},
    {	'Q',	'q',	QSLOT*16,	256,    QSLOT,	1	},
    {	'N',	'n',	QSLOT*16-1,	1,	-1,	16	},
    {	'M',	'm',	MSLOT*16,	32,	MSLOT,	1	}
};

struct ev_CmdInfo {
    int16 InWNum;	/* Input Word Number */
    int16 InShift;	/* Right shift  */
    int16 OutShift;	/* Left shift  */
    unsigned32 Mask;	/* ANDing mask */
    int16 OutWNum;	/* Output Word Number */
};

#define EV_CMD_INFO_SIZE (sizeof (ev_CmdInfo) / sizeof (int))

//------------------------------------------------------------------------------
bool MBistUnpack::
SetFormat (const char *str, bool do_print)
{
    bool status = true;
    int ii;
    if (str != NULL) {
	strcpy (Format, str);
	int NA_index = 0;
	for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++)
            if (ev_BitInfo[ii].Upper == 'N')
		NA_index = ii;
	/* Parse the string */
	int BitNums[1024];
	int OutWords[1024];
	int BitCounts[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	int BitHighest[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	int NMems = 0;
	char buff[sizeof (Format)];
	strcpy (buff, str);
        char* l;
	char *tok = strtok_r (buff, FTokens, &l); //Split the FormatString into n Elements

	while (tok != NULL) {  //for all the elements
	    bool Found = false;
	    for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++) {  //for each supported element type, X, Y, Q etc.
		if ((tok[0] == ev_BitInfo[ii].Upper) || (tok[0] == ev_BitInfo[ii].Lower)) { //If element is of a type supported.
		    if (ev_BitInfo[ii].BitSize > 1) { //If element is not NA. 
			int bnum = atoi (&tok[1]); //get bitnumber of element
			if ((bnum >= 0) && (bnum < ev_BitInfo[ii].BitSize)) { //each bus can only be so wide. 
			    OutWords[NBits] = ev_BitInfo[ii].WordNum + (bnum >> 5); //store the WordNum for this element. Remember, only Q has bnum > 32
			    BitNums[NBits++] = bnum & 0xFF; //store the BitNum for this element. NBits counts valid elments. Q goes up to 0xFF
			    BitCounts[ii]++;  //tracks number of valid elemets of each type
			    if (ev_BitInfo[ii].WordNum < 0)
				NMems++;      //tracks number of valid MemNum elements
			    else if (bnum > BitHighest[ii])
				BitHighest[ii] = bnum; //tracks the highest valued element for each element type
                            Found = true;
			}
			else {
			    char buff[8192];
			    sprintf(buff, "Invalid token in FrameDescriptor: %s should be between %c%d and %c%d.",
				    EV_NS(tok), tok[0], 0, tok[0], ev_BitInfo[ii].BitSize - 1);
			    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
			    status = false;
			    OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			    BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			    BitCounts[NA_index]++;      //Log another NA type element
			    Found = true;
			}
		    }
		    else { //if element is NA
			OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			BitCounts[ii]++;      //Log another NA type element
			Found = true;
		    }
		}
	    }
            if (Found == false) {	/* non recognized bit, put out error and make it a NA */
		char buff[8192];
		sprintf(buff, "Invalid token in FrameDescriptor: %s.", EV_NS(tok));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
		status = false;
                OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
                BitNums[NBits++] = 0; //BitNum = 0 for NA type.
                BitCounts[NA_index]++;      //Log another NA type element
            }
	    tok = strtok_r (NULL, FTokens, &l); //Get the next element
	} //process all elements in Format String
	
	int InBitsPer = 0;
	int RealBits[32];
	for (ii = 31; ii >= 0; ii--)
	    if (Mask & (1 << ii))   //InBitsPer = number of valid bits per word of data
		RealBits[InBitsPer++] = ii;
	
	if ((NBits > 0) && (InBitsPer > 0)) { //Configure the MBistUnpack object 
	    int InNBits = ((32 - InBitsPer) * ((NBits + InBitsPer - 1) / InBitsPer)) + NBits; //Number of total bits per frame 
	    NMod32Bits = (InNBits + 31) & 0xFFFe0; //round up to even number of bits (IE divisible by 32)
	    NWords = NMod32Bits >> 5; //Number of words
	    NumQ = (BitHighest[QSLOT] >> 5) + 1; //Number of Q words
	    NumData = (BitCounts[QSLOT] > 0) ? BitCounts[QSLOT] : (1 << BitCounts[DSLOT]);
	    /* Work through the bits and build the functions */
	    Cmds.PreSize (NMod32Bits * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	    MemCmds.PreSize (NMems * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	    for (ii = 0; ii < NBits; ii++) {
		if (OutWords[ii] >= 0) {			/* NAs will be -2, MemNums will be -1 */
		    int real_bit = RealBits[ii % InBitsPer];
		    cmds[NCmds].InWNum = (ii / InBitsPer);
		    cmds[NCmds].InShift = real_bit & 0x1F;
		    cmds[NCmds].Mask = 1 << (BitNums[ii] & 0x1F);
		    cmds[NCmds].OutWNum = OutWords[ii];
		    cmds[NCmds].OutShift = BitNums[ii] & 0x1F;
		    bool NoComp = true;
		    int PN = NCmds;
		    if (NCmds > 0) {
			int to = NCmds - 1; //Try to compress the newly added cmd to the previous one.
			int from = NCmds;
			if ((cmds[to].InWNum == cmds[from].InWNum) &&
			    (cmds[to].OutWNum == cmds[from].OutWNum) &&
			    ((cmds[to].InShift - cmds[from].InShift) == 1) &&
			    ((cmds[to].OutShift - cmds[from].OutShift) == 1)) {
			    cmds[to].InShift--;
			    cmds[to].OutShift--;
			    cmds[to].Mask |= cmds[from].Mask;
			    NoComp = false;
			    PN = to;
			}
		    }
		    if (NoComp) 
		    	NCmds++; //If we couldn't compress it, move onto next command
		    if (do_print)
			fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, OutWord %2d, InShift %2d, OutShift %d\n", 
				 PN, cmds[PN].InWNum, cmds[PN].Mask, cmds[PN].OutWNum, 
				 cmds[PN].InShift, cmds[PN].OutShift);
		}
		else if (OutWords[ii] == MSLOT) { 
		    int real_bit = RealBits[ii % InBitsPer];
		    mem_cmds[NMemCmds].InWNum = (ii / InBitsPer); 
		    mem_cmds[NMemCmds].InShift = real_bit & 0x1F;
		    mem_cmds[NMemCmds].Mask = 1 << BitNums[ii];
		    mem_cmds[NMemCmds].OutWNum = OutWords[ii];
		    mem_cmds[NMemCmds].OutShift = BitNums[ii];
		    if (do_print)
			fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, Memory Num, InShift %2d, OutShift %d\n", 
				 NMemCmds, mem_cmds[NMemCmds].InWNum, mem_cmds[NMemCmds].Mask,
				 mem_cmds[NMemCmds].InShift, mem_cmds[NMemCmds].OutShift);
		    NMemCmds++;
		}
	    }
	    if (NCmds > 0)
	    	IsValid = true;
	}
	
	if (IsValid == char (false)) {
	    char buff[8192];
	    sprintf(buff, "Invalid Format. Unable to execute FrameDescriptor \"%s\".", EV_NS (str));
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
	    status = false;
	}
    }
    return status;
}

//------------------------------------------------------------------------------
bool MBistUnpack::
Process (BitMap &bit_map, const SITE &site, const UnsignedS1D& BistDataS, int MemNum, bool Print) const
{
    bool status = true;
    int zz;   
    int Len = BistDataS.GetSize();
    if ((Len != 0) && (NWords > 0)) {
	BistDataConverter cvtr(BistDataS);
	unsigned32 *SArr = cvtr.GetArray();
	int SLen = ((Len / NWords) * NWords); //Guarantee 'SArr[ii+zz]' below will always be valid
	int ii = 0;
	ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	for (; ii < SLen;) {
	    bool GoodData = false;
	    for (zz = 0; zz < NWords; zz++) {
		if (SArr[ii + zz] != 0)  {
		    GoodData = true;
		    break;
		}
	    }
	    if (GoodData && (NMemCmds > 0)) {		/* Unpack memory ids and test them against mem num */
		unsigned32 *In = &SArr[ii];
		unsigned32 MemData = 0;
		for (zz = 0; zz < NMemCmds; zz++)
		    MemData |= (((In[mem_cmds[zz].InWNum] >> mem_cmds[zz].InShift) << mem_cmds[zz].OutShift) & mem_cmds[zz].Mask);
		if (MemData != MemNum)
		    GoodData = false;
	    }
	    if (GoodData) {
		unsigned32 *In = &SArr[ii];
		unsigned32 Regs[FMaxRegs];
		memset (Regs, char (0), (QSLOT + NumQ) * sizeof (unsigned32));
		for (zz = 0; zz < NCmds; zz++) {
		    Regs[cmds[zz].OutWNum] |= (((In[cmds[zz].InWNum] >> cmds[zz].InShift) << cmds[zz].OutShift) & cmds[zz].Mask);
		}
		if (NumQ > 0) {
		    for (zz = 0; zz < NumQ; zz++) {
			if (Regs[QSLOT + zz] != 0) {
			    for (int bit = 0; bit < 32; bit++) {
				if (Regs[QSLOT + zz] & (1 << bit)) {
				    int db = (zz << 5) | (bit & 0x1F);
				    bit_map.AddFail (site, Regs[XSLOT], Regs[YSLOT], 0, db);
				    if (Print) {
					fprintf (stdout, "Adding fail to %s: site %2d : X%-4d, Y%-4d, Z=0, Q%d for MemNum %#010X for BistData %#010X\n",
						 (const char *)bit_map.GetName (), site, Regs[XSLOT], Regs[YSLOT], db, MemNum, *In);
				    }
				    status = false;
				}
			    }
			}
		    }
		}
		else {
		    bit_map.AddFail (site, Regs[XSLOT], Regs[YSLOT], 0, 0);
		    if (Print) {
			fprintf (stdout, "Adding fail to %s: site %2d : X%-4d, Y%-4d, Z=0, Q=0 for MemNum %#010X for BistData %#010X\n",
				 (const char *)bit_map.GetName (), site, Regs[XSLOT], Regs[YSLOT], MemNum, *In);
		    }
		    status = false;
		}
	    }
	    ii += NWords;
	}
    }
    return status;
}

//------------------------------------------------------------------------------
bool MBistUnpack::
Ready (BitMap &bit_map, bool Accum ) const
{
    if (!bit_map.Valid()) {
	char buff[1024];
	sprintf(buff, "Invalid BitMap");
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
	return false;
    }

    MemoryDescriptor mem_descr = bit_map.GetMemoryDescriptor();
	// UOD: We used to try and infer the MemoryDescriptor from the Pattern objects but we did not carry that
	// feature forward into UDIG (as of yet). So I removed the code to do the inference. The user of the
	// ProcessMemoryBISTData as a stand alone will have to attach the MemoryDescriptor to the BitMap object
	// before calling the driver. That is done with the BitMap object access method: BitMap::SetMemoryDescriptor().
    if (!mem_descr.Valid()) {
	char buff[1024];
	sprintf(buff, "No MemoryDescriptor found");
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
	return false;
    }

    MemoryBusInfo busInfo_X = mem_descr.GetBusInfo('X');
    MemoryBusInfo busInfo_Y = mem_descr.GetBusInfo('Y');
    MemoryBusInfo busInfo_Z = mem_descr.GetBusInfo('Z');

    int NumXPins = busInfo_X.NumberOfPins;
    int NumYPins = busInfo_Y.NumberOfPins;
    int NumZPins = busInfo_Z.NumberOfPins;

    MemoryBusInfo busInfo_D = mem_descr.GetBusInfo('D');
    int NumDBits = busInfo_D.NumberOfValues; 
    int NumQ = 1 << NumDBits;
    if (NumData > NumQ) 
	NumQ = NumData; 

    int NumQBits = 0; 
    for ( ; NumQBits < 16; NumQBits++)
	if ((1 << NumQBits) >= NumQ)
	    break;

    bit_map.SetConfiguration(NumXPins, NumYPins, NumZPins, NumQBits);
    if (!bit_map.GetConfiguration().Mem.Valid()) {
	char buff[1024];
	sprintf(buff, "BitMap MemoryDescriptor config is not valid");
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
	return false;
    }

    if (!Accum)
	bit_map.Reset();
    return true;
}

//------------------------------------------------------------------------------
void
UTL_ProcessMemoryBISTData(const DigitalBISTDataStruct& Data, 
			  BitMap& Map, 
			  const CollectModeS& CollectMode, 
			  const StringS& FrameDescriptor, 
			  const UnsignedS& MemoryNumber,
			  DigitalMemoryResultM& Result)
{
    if(UTLRuntimeSupport::TestAndCheckoutLicense("MTO")) {
        MemBistDataSingleton &inst = *(MemBistDataSingleton::GetInstance());
        inst.GetResult(Data, Map, CollectMode, FrameDescriptor, MemoryNumber, Result);
    }
    else {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "ProcessMemoryBISTData(): MTO license error");
    }
}

////////////////////////////// End MemoryBISTData support

UTLCalibration::
UTLCalibration() : UTLBaseWrapper(UTLBaseWrapper::CALIBRATION)
{
}

UTLCalibration::
UTLCalibration(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::CALIBRATION, id)
{
}

UTLCalibration::
UTLCalibration(const UTLCalibration &ot) : UTLBaseWrapper(ot)
{   
}   

UTLCalibration::
~UTLCalibration()
{
}

UTLCalibration &UTLCalibration::
operator = (const UTLCalibration &ot)
{
    SetID(ot.GetID());
    return *this;
}

const StringS UTLCalibration::
GetObjectName() const
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL) {
	const char *filen = ptr -> GetName();
	if (filen != NULL)
	    return filen;
    }
    return "";
}

int UTLCalibration::
SetToFocusCal()
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL) {
	ptr -> SetCalObjStatus(true);
	return ptr -> AllocLocalCalIDMaybe();
    }
    return 0;
}

void UTLCalibration::
SetToStandardCal()
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL) {
	ptr -> SetLocalCalID(0);
	ptr -> SetCalObjStatus(true);
    }
}

bool UTLCalibration::
IsStandardCal() const
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL) {
	return (ptr -> GetCalID() == 0) ? true : false;
    }
    return true;
}

unsigned int UTLCalibration::
GetLocalCalID() const
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL)
    	return ptr -> GetLocalCalID();
    return 0;
}

unsigned int UTLCalibration::
GetReservedCalID() const
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL)
    	return ptr -> GetReservedID();
    return 0;
}

StringS UTLCalibration::
GetFileName() const
{
    EVO_Calibration *ptr = GetCalibrationPtr(GetID());
    if (ptr != NULL) {
	const char *filen = ptr -> GetFileName();
	if (filen != NULL)
	    return filen;
    }
    return "";
}

StringS UTLCalibration::
GetCalFilePath()
{
    const char *cal_path = getenv("CALFILES");
    if (cal_path != NULL) {
	StringS path = cal_path;
	path += "/";
	return path;
    }
    return "./";
}

double UTLCalibration::
GetVref2Vih(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VrefVih, resource);
}

double UTLCalibration::
GetVref2Vil(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VrefVil, resource);
}

double UTLCalibration::
GetVih2Vref(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VihVref, resource);
}

double UTLCalibration::
GetVil2Vref(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VilVref, resource);
}

double UTLCalibration::
GetVih2Vil(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VihVil, resource);
}

double UTLCalibration::
GetVil2Vih(int resource) const
{
    return UTL_GetDigitalCalLevel(UTL_DigitalCalID_VilVih, resource);
}

UTLCalibration UTLCalibration::
GetCalibration(const StringS &CalObjName)
{
    EVO_Calibration *cal_obj = (EVO_Calibration  *)TR_FindSymbol((const char *)CalObjName, EV_CALIBRATION);
    // calibration object was not found, create it
    if (cal_obj == NULL && CalObjName.Length() > 0)
        cal_obj = new(BASE_SHMINFO) EVO_Calibration ((const char *)CalObjName);
    if (cal_obj != NULL)
	return UTLCalibration(cal_obj -> GetLookupID());
    return UTLCalibration();
}

bool UTLCalibration::
NotifyToRemoveDUT()
{
  UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please remove DUT (device under test) from the socket for calibration");
  if (ans == UTL_ERR_DIALOG_ANSWER_YES){
    EV_CURTP->SetChangeFlags(EVG_LB_QUESTION); // Set this flag so that the user gets prompted to remount the Dut to the socket after the fixture Cal is done..
    return true;
  }
  return false;
}

// ***************************************************************************** 

static unsigned int CachedFlowNodeID = 0xFFFFFFFF;
static EVO_FlowNode *CachedFlowNodePtr = NULL;

static EVO_FlowNode *GetFlowNodePtr(unsigned int id)
{
    if (id != CachedFlowNodeID) {
        EVO_FlowNode *fn = (EVO_FlowNode *)EV_CURTP -> GetFlowNode(id);
        if (fn != NULL) {
            CachedFlowNodePtr = fn;
            CachedFlowNodeID = id;
        }
        else {
            CachedFlowNodeID = 0xFFFFFFFF;
            CachedFlowNodePtr = NULL;
        }
    }
    return CachedFlowNodePtr;
}

static unsigned int CachedFNCalID = 0;
static unsigned int CachedCalibrationFlowNodeID = 0xFFFFFFFF;

static unsigned int GetCachedFNCalId(unsigned int id)
{
    if (id == CachedCalibrationFlowNodeID)
	return CachedFNCalID;
    EVO_FlowNode *fn = GetFlowNodePtr(id);
    if (fn != NULL) {
	EVO_Calibration *CalObj = fn -> GetCalObj();
	if (fn == NULL) 		// Standard Cal
	    CachedFNCalID = 0;
	else {
	    Expr *ee = CalObj -> GetCalIDExpr();
	    CachedFNCalID = (ee != NULL) ? ee -> GetIntValue() : 0;
	}
	CachedCalibrationFlowNodeID = id;
	return CachedFNCalID;
    }
    CachedCalibrationFlowNodeID = 0xFFFFFFFF;
    CachedFNCalID = 0;
    return CachedFNCalID;
}


UTLFlowNode::
UTLFlowNode() : UTLBaseWrapper(UTLBaseWrapper::FLOW_NODE)
{
}

UTLFlowNode::
UTLFlowNode(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::FLOW_NODE, id)
{
}

UTLFlowNode::
UTLFlowNode(const UTLFlowNode &ot) : UTLBaseWrapper(ot)
{
}

UTLFlowNode::
~UTLFlowNode()
{
}

UTLFlowNode &UTLFlowNode::
operator = (const UTLFlowNode &ot)
{
    SetID(ot.GetID());
    return *this;
}

UTLCalibration UTLFlowNode::
GetCalibrationObject() const
{
    EVO_FlowNode *fn = GetFlowNodePtr(GetID());
    if (fn != NULL) {
	EVO_Calibration *CalObj = fn -> GetCalObj();
	if (CalObj != NULL)
	    return UTLCalibration(CalObj->GetLookupID());
    }
    return UTLCalibration();
}

int UTLFlowNode::
GetValueContext() const
{
    EVO_FlowNode *fn = GetFlowNodePtr(GetID());
    if (fn != NULL) {
	BaseSymbol *exec = fn -> GetExecuteObj();
	if ((exec != NULL) && (exec -> GetType() == EV_UTEST)) {
	    int cid = ((UTL_UTest *)exec) -> GetSpecCxt(GetCachedFNCalId(GetID()));
	    return cid;
	}
    }
    return -1;
}

unsigned int UTLFlowNode::
GetActiveFlowNodeID()
{
    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
    if (fn != NULL)
	return UTLFlowNode(fn -> GetFlowNodeID());
    return UTLFlowNode();
}

unsigned int UTLFlowNode::
GetActiveCalibrationID()
{
    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
    if (fn != NULL)
	return GetCachedFNCalId(fn -> GetFlowNodeID());
    return 0;				// Standard Cal
}

// ***************************************************************************** 

static map<int, Expr *> ExprMap;
static int NextExprHandle = 0;

int UTLExpressionSupport::AllocateExpression()
{
    int ret = NextExprHandle++;
    char buff[1024];
    sprintf(buff, "Internal%d", ret);
    Expr *ee = EV_CURTP -> CreateRunTimeExpr(BASE_SHMINFO, buff);
    if (ee != NULL) {
	ExprMap[ret] = ee;
	return ret;
    }
    return -1;
}

bool UTLExpressionSupport::DeleteExpression(int  handle)
{
    if (ExprMap.find(handle) != ExprMap.end()) {
	Expr *ee = ExprMap[handle];
	if (ee != NULL)
	    delete ee;
	ExprMap.erase(handle);
	return true;
    }
    return false;
}

bool UTLExpressionSupport::ChangeExpression(int handle, const char *str)
{
    if ((str != NULL) && (ExprMap.find(handle) != ExprMap.end())) {
	Expr *ee = ExprMap[handle];
	if (ee != NULL)
	    return (ee -> Change(str)) ? true : false;
    }
    return false;
}

const UTL::Expression UTLExpressionSupport::GetExpression(int handle)
{
    if (ExprMap.find(handle) != ExprMap.end()) {
	Expr *ee = ExprMap[handle];
	if (ee != NULL)
	    return ObtainUTLExpression(ee);
    }
    return UTL_VOID;
}

const char *UTLExpressionSupport::GetExpressionName(const UTL::Expression &expression)
{
    const utl_ObjHdr *hdVal = reinterpret_cast<const utl_ObjHdr*>(&expression);
    const Expr *ee = (hdVal != NULL) ? utl_Expression::GetExprPtr(*hdVal) : NULL;
    if (ee != NULL)
        return ee -> GetName();
    return NULL;
}

static std::map<int, std::pair<int, UTLExpressionSupport::driver_expr_func_ptr> > DriverFuncTable;

int UTLExpressionSupport::AllocateCallbackFunction(int hardware_type, driver_expr_func_ptr func_ptr)
{
    if ((hardware_type >= 0) && (func_ptr != NULL)) {
        for (std::map<int, std::pair<int, driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.begin(); it1 != DriverFuncTable.end(); ++it1)
            if ((it1 -> second.first == hardware_type) && (it1 -> second.second == func_ptr))
                return it1 -> first;
        int handle = DriverFuncTable.size();
        DriverFuncTable[handle] = std::make_pair(hardware_type, func_ptr);
        return handle;
    }
    return -1;
}

bool UTLExpressionSupport::ChangeExpression(int expr_handle, int function_handle, const char *str)
{
    std::map<int, std::pair<int, driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.find(function_handle);
    if ((it1 != DriverFuncTable.end()) && (str != NULL)) {
        if (ExprMap.find(expr_handle) != ExprMap.end()) {
	    Expr *ee = ExprMap[expr_handle];
	    if (ee != NULL) {
                char buff[4096];
                sprintf(buff, "DriverBasedExpr(%d, %d, %s)", it1 -> second.first, function_handle, str);
                if (ee -> Change(buff))
                    return true;
            }
        }
    }
    return false;
}

double utl_ExecDriverBasedExpr(int hwtype, int func_handle, int site, const std::vector<double> &values)
{
    std::map<int, std::pair<int, UTLExpressionSupport::driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.find(func_handle);
    if (it1 != DriverFuncTable.end())
        return it1 -> second.second((site == ev_AllSites) ? NO_SITES : SITE(site), values);
    return BAD_FLOAT_NUMBER;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class : UTLTestProgSupport
// ---------------------------------------------------------------------------

void UTLTestProgSupport::SetMasterClock(long double max_frequency, long double min_frequency, long double resolution)
{
    EV_CURTP -> SetMasterClock(max_frequency, min_frequency, resolution);
}

void UTLTestProgSupport::SetPeriodResolution(int hwtype, unsigned int span_ticks, unsigned int real_ticks, unsigned int fastest_period_ticks, long double error, int hwtype2, int hwtype3, int hwtype4)
{
    EV_CURTP -> SetPeriodResolution(hwtype, span_ticks, real_ticks, fastest_period_ticks, error, hwtype2, hwtype3, hwtype4);
}

void UTLTestProgSupport:: SetPeriodUsage(int hwtype, UTL_MasterClockUsage usage)
{
    EV_CURTP -> SetClockUsage(hwtype, usage);
}

bool UTLTestProgSupport::IsVariableMasterClockUsed()
{
    return EV_CURTP -> GetMasterClock().IsVariableClockUsed();
}

long double UTLTestProgSupport::GetActiveMasterClock()
{
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int64 ticks = int64(MC.ActiveMasterClock + 0.1);
    return MC.GetMasterClock(ticks);
}

long double UTLTestProgSupport::GetActivePeriodRatio()
{
    return EV_CURTP -> GetMasterClock().GetActiveClockPeriodRatio();
}

long double UTLTestProgSupport::GetActiveFrequencyRatio()
{
    return EV_CURTP -> GetMasterClock().GetActiveClockFrequencyRatio();
}

int
UTLTestProgSupport::GetFLMYResource ()
{
    int BitMapPin = (int) EV_CURTP -> GetFLMYResource ();
    return (BitMapPin);
}
//
// support for datalogging of pattern load
//

int UTLTestProgSupport::
GetPatternsLoaded( void )
{
   return EV_CURTP->GetPatternsLoaded();
}

int UTLTestProgSupport::
GetTotalPatterns( void )
{
   return EV_CURTP->GetTotalPatterns();
}

int UTLTestProgSupport::
GetTotalPatternSize( void )
{
   return EV_CURTP->GetTotalPatternSize();
}

void UTLTestProgSupport::
IncrPatternsLoaded( void )
{
   EV_CURTP->IncrPatternsLoaded();
}

void UTLTestProgSupport::
IncrPatternLoadedSize( int amt_loaded )
{
  EV_CURTP->IncrPatternLoadedSize( amt_loaded );
  EV_CURTP->RecalcPercentage();
}

double UTLTestProgSupport::
GetPatternsPercentLoaded( void )
{
  double num1 = EV_CURTP->GetPatternLoadedSize();
  double num2 = EV_CURTP->GetTotalPatternSize();
  double percalc = 0.;
  if ( num2 != 0.) {
     percalc = 100. * (num1 / num2);
  }
  return percalc;
}

bool UTLTestProgSupport::
isFirstExec( void )
{
  return EV_CURTP->TestChangeFlags( EVG_FLOW_FIRST_EXEC );
}

unsigned int UTLTestProgSupport::GetActiveDigitalID()
{
    // TestProg support should always return the DigitalId from its member
    // And should not rely on RunTime system. Its the responsibility of the
    // RunTime system to update TestProg DigitalId when new one is registered
    // or upon section change (under concurrent test context).
    // The following is commented out since LoadPattern() when called directly
    // from the TestGroup object, will have its DigitalSetup registered, but the
    // various FlowWalk it could initiate would need their contextual DigitalSetup.
    // Note: LoadPattern() does set/restore the TestProg DigitalSetup.
//     EVO_PSeq *Seq = ev_RunTime.GetPSeq(0);
//     if (Seq != NULL)
//      return (unsigned int) Seq -> GetDigitalId();
//     EVO_PatSetup *Setup = ev_RunTime.GetPatSetup(0);
//     if (Setup != NULL)
//      return (unsigned int) Setup -> GetDigitalId();
    EV_DigitalBase *DB = EV_CURTP -> GetActiveDigital();
    if (DB != NULL)
        return DB -> GetDigitalId();
    return UTLBaseWrapper::InvalidID;
}

unsigned int  UTLTestProgSupport::
GetActiveNamespaceID()
{
    int namespaceid = UTLBaseWrapper::InvalidID;
    EVO_PatSetup* active_ps =  EV_CURTP -> GetActivePatSetup();
    if (active_ps != NULL) {
	namespaceid = (int)active_ps->GetCpgid();
    }
    return namespaceid;
}


ObjectSL UTLTestProgSupport::
GetProgramContext()
{
   UTL_ProgramContext ProgramContextList;
   ContextStackIterator iter;

   for( BaseSymbol* node = iter.startLoop(); node; node = iter.nextEntry() )
       ProgramContextList.AppendSymbol( node );
   return ProgramContextList.GetObjectSL();
}

void UTLTestProgSupport::
SetLoopCounterStyle (UTL_PatternGeneratorLoopCounterStyle loopCounterStyle)
{
    switch (loopCounterStyle)
    {    
    case UTL_PatternGeneratorLoopCounterStyle_A:
        EV_SegmentLookup::SetLoopCounterType(EV_SegmentLookup::LoopCounterType_A); 
        break;
    case UTL_PatternGeneratorLoopCounterStyle_B:
        EV_SegmentLookup::SetLoopCounterType(EV_SegmentLookup::LoopCounterType_B); 
        break;
    }
}

bool UTLTestProgSupport::
GetDisableAllCompression()
{
    return EV_CURTP -> GetDisableAllCompression();
}

// ---------------------------------------------------------------------------

void
UTLTestProgSupport::UpdateSystemSupportsConcurrentExec (bool flag)
{
    EV_CURTP -> SetSystemSupportsConcurrentExec (flag);
}

// ---------------------------------------------------------------------------

bool
UTLTestProgSupport::hasUserControlEnabled ( const std::string &user_control )
{
    int num_user_controls = EV_CURTP -> GetNumberUserControls();
    // search all user controls
    for (int cIdx = 0; cIdx < num_user_controls; ++cIdx) {
        if (user_control == EV_CURTP -> GetUserControlName(cIdx)) { // user_control matched
            return EV_CURTP -> GetUserControlValue(cIdx);
        } // matched
    } // all user controls
    // user control not found
    return false;
}

bool
UTLTestProgSupport::GetFuncDlogPinsEnable()
{
    return EV_CURTP->GetFuncDlogPinsEnable();
}

bool
UTLTestProgSupport::GetScanDlogEnable()
{
    return EV_CURTP->GetScanDlogEnable();
}

bool
UTLTestProgSupport::GetEnhancedCharEnable()
{
    return EV_CURTP->GetEnableEnhancedChars();
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class : UTLRuntimeSupport
// ---------------------------------------------------------------------------
void
UTLRuntimeSupport::EnableMeasureWaitTime(bool val)
{
    ev_RunTime.EnableMeasureWaitTime(val);
}

bool
UTLRuntimeSupport::IsMeasureWaitTimeEnabled()
{
    return ev_RunTime.IsMeasureWaitTimeEnabled();
}

void
UTLRuntimeSupport::AddWaitTime(double time)
{
    ev_RunTime.AddWaitTime(time);
}

double
UTLRuntimeSupport::GetWaitTime()
{
    return ev_RunTime.GetWaitTime();
}

void
UTLRuntimeSupport::ResetWaitTime()
{
    ev_RunTime.ResetWaitTime();
}

void 
UTLRuntimeSupport::SetConnectedSyncRefLoaderId(int id)
{
    ev_RunTime.SetConnectedSyncRefLoaderId(id);
}

int
UTLRuntimeSupport::GetConnectedSyncRefLoaderId()
{
    return ev_RunTime.GetConnectedSyncRefLoaderId();
}

int
UTLRuntimeSupport::GetActiveSection()
{
    int activeSection = ev_RunTime.GetActiveSection();
    return activeSection; // returns -1 when not in concurrent test context
}

// Licensing APIs:
bool UTLRuntimeSupport::TestAndCheckoutLicense(const std::string & feature, uint32_t NumLicense)
{
    return stgcore::Licensing::TestAndCheckoutHW(feature, NumLicense);
}

int UTLRuntimeSupport::GetCompatibilityLevel()
{
    static int CompatibilityLevel = 0;
    if (CompatibilityLevel < 1)
       CompatibilityLevel = utl_compute_compatibility();
    return CompatibilityLevel; 
}

// ---------------------------------------------------------------------------
// Definition for class : UTLInstrumentModes
// ---------------------------------------------------------------------------

void UTLInstrumentModes::AddInstrumentMode(const std::string              &instrumentName,
                                           const std::set<int>            &hwTypes,
                                           const std::string              &fieldName,
                                           int                             fieldId,
                                           const std::string              &fieldTooltip,
                                           const std::string              &defaultValue,
                                           const std::vector<std::string> &values,
                                           const std::vector<std::string> &valueTooltips)
{
    EV_CURTP->AddInstrumentMode(instrumentName, hwTypes,
                                fieldName, fieldId, fieldTooltip,
                                defaultValue, values, valueTooltips);
}

bool UTLInstrumentModes::ParseString(const StringS &str,
                                     std::set<int> &hwTypes, int &field, int &value)
{
    return EV_CURTP->FindInstrumentMode((const char *)str, hwTypes, field, value);
}

StringS UTLInstrumentModes::BuildString(int hwType, int field, int value)
{
    std::string str = EV_CURTP->GetInstrumentModeFullStr(hwType, field, value);
    if (!str.empty())
        return str.c_str();

    return UTL_VOID;
}

// ---------------------------------------------------------------------------
