/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* AT1x VI Physical driver                                                *
\*************************************************************************/

#include "at1xSequenceSupport.h"
#include "at1xAllocator.h"
#include "at1xProperty.h"
#include <math.h>        // floor function
#include <algorithm>     // std::max
#include "testerbus/resource/SlotRsrcIter.h"                // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"          // for Instrument
#include "cosmlib/numeric/EngValue.h"                       // for SecondValue
using namespace LTXC;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CPIN; // For EVMAP register
using namespace LTXC::PHX_AT1x::SEG1::CHEZ; // For all AT1x registers
using namespace AT1x_HELPER;
// ------------------------------------------------------------------------------------------------

namespace {
    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        int spaces(indent < 0 ? 0 : indent*4);
        static char buffer[257];
        if (spaces > 256) spaces = 256;
        memset(buffer, ' ', spaces);
        buffer[spaces] = '\0';
        return buffer;
    }
    // first 32 bit word
    const unsigned int FORCEV_MASK               = 0x0000FFFF;
    const unsigned int SAMPINT_MASK              = 0x00000FFF;
    const unsigned int SAMPINT_SHIFT             = 16;
    const unsigned int DPOL_ENABLE               = 0x1 << 28;
    // second 32-bit word
    const unsigned int HOLDOFF_MASK              = 0x00001FFF;
    const unsigned int SAMPSIZE_MASK             = 0x000003FF;
    const unsigned int SAMPSIZE_SHIFT            = 13;
    const unsigned int SAMPSIZE_ENABLE           = 0x1 << 23;
    // third 32-bit word
    const unsigned int ILIMIT_MASK               = 0x0001FFFF;
    const unsigned int OVERCURRENT_ENABLE        = 0x1 << 17;
    const unsigned int PEAKCURRENT_DETECT_ENABLE = 0x1 << 18;
    
}

// ------------------------------------------------------------------------------------------------
//                                      struct SingleSequenceCommand
// Single Sequence Command struct definition.  Containing class can access member data directly.
// ------------------------------------------------------------------------------------------------

// Default constructor (for use by vector)
SingleSequenceCommand::SingleSequenceCommand() :
    _fv(0), _sint(0), _ssize(0), _hoff(0), _iLimit(0), _oi_en(false), _pd_en(false), _dpol(false)
{
    // Intentionally kept blank
}

// Constructor with all member initialization
SingleSequenceCommand::SingleSequenceCommand(unsigned int fv, unsigned int sint, unsigned int ssize, unsigned int hoff, unsigned int iLimit, bool oien, bool pden, bool dpol) :
    _fv(fv), _sint(sint), _ssize(ssize), _hoff(hoff), _iLimit(iLimit), _oi_en(oien), _pd_en(pden), _dpol(dpol)
{
    // Intentionally kept blank
}

// Method to dump the object
void SingleSequenceCommand::debugDump(FILE *fp, int /* indent */) const
{
    fprintf(fp, " 0x%08x", _fv);
    fprintf(fp, " %10u", _sint);
    fprintf(fp, " %10s", _dpol ? "true" : "false");        
    fprintf(fp, " %10u", _hoff);
    fprintf(fp, " %10u", _ssize);
    fprintf(fp, " 0x%08x", _iLimit);
    fprintf(fp, " %10s", _oi_en ? "true" : "false");
    fprintf(fp, " %10s", _pd_en ? "true" : "false");
  
}

// ------------------------------------------------------------------------------------------------
//                                      Class AT1xSLMSSequence (Done)
// ------------------------------------------------------------------------------------------------

AT1xSLMSSequence::AT1xSLMSSequence(const StringS &sequenceName) :
    _sequenceName((const char *)sequenceName),
    _sequenceCommandMemId(-1),
    _sequenceCommandStartLoadAddr(0),
    _sequenceCommandStopLoadAddr(0),
    _firstWaveletRail(VI_RAILS_POSITIVE),
    _needValidateRail(true),
    _sequenceCommandloadedSites(),
    _measureSamplesCount(0),
    _lastForceV(0.0)
{
    // Intentionally left blank
}

AT1xSLMSSequence::~AT1xSLMSSequence()
{
    if (_sequenceCommandMemId != -1) {
        // Deallocate pattern memory for table.
        AT1xAllocator *AT1xAlloc = AT1xAllocator::Instance();
        if (AT1xAlloc) {
            AT1xAlloc->DeallocPattern(_sequenceCommandMemId);
            AT1xAlloc->FreePid(_sequenceCommandMemId);
        }
        _sequenceCommandMemId = -1;
    }
}

// ----------------------------  Access functions ----------------------------------------------------

void AT1xSLMSSequence::initialize(int numCommands)
{
    _sequenceCommands.resize(numCommands, SingleSequenceCommand());
    _measureSamplesCount = 0;
    _firstWaveletRail = VI_RAILS_POSITIVE;
    _needValidateRail = true;
    if (_sequenceCommandMemId != -1) {
        // Deallocate pattern memory for table.
        AT1xAllocator *AT1xAlloc = AT1xAllocator::Instance();
        if (AT1xAlloc) {
            AT1xAlloc->DeallocPattern(_sequenceCommandMemId);
            AT1xAlloc->FreePid(_sequenceCommandMemId);
        }
        _sequenceCommandMemId = -1;
    }
    _sequenceCommandStartLoadAddr = 0;
    _sequenceCommandStopLoadAddr = 0;
    _lastForceV = 0.0;
    _sequenceCommandloadedSites.clear();
}

void AT1xSLMSSequence::addCommand(int index, unsigned int fv, unsigned int sint, unsigned int ssize, unsigned int hoff, unsigned int ilimit, bool oien, bool pden, bool dpol)
{
    _sequenceCommands[index] = SingleSequenceCommand(fv, sint, ssize, hoff, ilimit, oien, pden, dpol);
}

const char *AT1xSLMSSequence::getSequenceName() const
{
    return _sequenceName.c_str();
}

void AT1xSLMSSequence::setMeasureSamplesCount(unsigned int numSamples)
{
    _measureSamplesCount = numSamples;
}

unsigned int AT1xSLMSSequence::getMeasureSamplesCount() const
{
    return _measureSamplesCount;
}

void AT1xSLMSSequence::setLastForceV(double forceValue)
{
    _lastForceV = forceValue;
}

double AT1xSLMSSequence::getLastForceV() const
{
    return _lastForceV;
}

int AT1xSLMSSequence::getNumberOfCommands() const
{
    return _sequenceCommands.size();
}

unsigned int AT1xSLMSSequence::getStartAddr() const
{
    return  _sequenceCommandStartLoadAddr;
}

unsigned int AT1xSLMSSequence::getStopAddr() const
{
    return  _sequenceCommandStopLoadAddr;
}

void AT1xSLMSSequence::setFirstWaveletRail(const VI_RAILS_MODE rail)
{
    _firstWaveletRail = rail;
}

VI_RAILS_MODE AT1xSLMSSequence::getFirstWaveletRail() const
{
    return  _firstWaveletRail;
}

void AT1xSLMSSequence::setValidateRailCheck(bool validateNeed)
{
    _needValidateRail = validateNeed;
}

bool AT1xSLMSSequence::getValidateRailCheck() const
{
    return _needValidateRail;
}

const LTXC::Cosmos::BitMask& AT1xSLMSSequence::getSequenceLoadedSites() const
{
    return _sequenceCommandloadedSites;
}

// ---------------------------------------------------------------------------

class AT1xCommandLoaderBee : public LTXC::Cosmos::FutureData
{
public:
    Core::Resource _rsrc;
    unsigned int _addr;
    unsigned int *_buffer;
    unsigned int _numWords;
    static bool _cmdLoaderSkipDma;
public:
    AT1xCommandLoaderBee(Core::Resource rsrc, unsigned int startAdr, unsigned int *buffer, unsigned int numWords) :
        _rsrc(rsrc),
        _addr(startAdr),
        _buffer(buffer),
        _numWords(numWords)
    {
        // Intentionally left blank
//        std::cout << "AT1xCommandLoaderBee _rsrc = " << _rsrc;
//        for (Core::SegmentRsrcIter segIter(_rsrc); !segIter.atEnd(); ++segIter) 
//            std::cout << " firstRsc = " << segIter.getFirstResourceItem() << std::endl;
        
    }
    virtual void UserCode()
    {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool useDma = (AT1xCommandLoaderBee::_cmdLoaderSkipDma == true) ? false : (_numWords > 30);
        // write to hw
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segIter(_rsrc); !segIter.atEnd(); ++segIter) {
            if (useDma) {
                Cosmos::ConstArrayOfInt data((int*)_buffer, _numWords, false);

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(segIter.getFirstResourceItem());
                        reg.write(BD_CMD_MEM_P, (_addr & BD_CMD_MEM_P_ADR));
                        reg.dmaWrite(BD_CMD_MEM, data);
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }
            }
            else {
                reg.setResource(segIter.getFirstResourceItem());
                reg.write(BD_CMD_MEM_P, (_addr & BD_CMD_MEM_P_ADR));
                const unsigned int *dataPtr = _buffer;
                for (int i = 0; i < _numWords; i++) {
                    reg.write(BD_CMD_MEM, *dataPtr++);  // auto increment
                }
            }
        }
    }
    void CheckForErrors() {
        if (hasException()) {
            if (getBaseException() != NULL)
                UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
            else if (!getStdExceptionString().empty())
                UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
            else
                UTL_ReportError(UTL_ERR_INTERNAL, "AT1xCommandLoaderBee::CheckForErrors() : Encountered an unknown exception in loadCommandsToHardware().");
        }
    }
protected:
    virtual ~AT1xCommandLoaderBee() {}    // Can be deleted only  by dispose method.
};

// ---------------------------------------------------------------------------

bool AT1xCommandLoaderBee::_cmdLoaderSkipDma = false;

// ---------------------------------------------------------------------------

// load table into pattern DRAM memory (build memory image and load)
bool AT1xSLMSSequence::loadCommandsToHardware(const utl_IPinML& iPins)
{
    bool status = true;
    int numCmds = getNumberOfCommands();
    if (numCmds == 0) return status;

    // Allocate pattern memory for table.
    AT1xAllocator* AT1xAlloc = AT1xAllocator::Instance();
    _sequenceCommandMemId = AT1xAlloc->AllocPid();
    unsigned int hwStartLoadAddr(0);
    if (AT1xAlloc->AllocCommand(iPins, _sequenceCommandMemId, numCmds) == false) {
        std::stringstream msg;
        msg << UTL_PHX_HWTYPE_AT1x << " Failed to allocate sequencer command memory for leakage sequence \"" << getSequenceName() << "\". "
            << "Needed to allocate sequence command of size " << numCmds << ". "
            << "Largest remaining contiguous command size is " << AT1xAllocator::convertMemoryLocationsToCommands(AT1xAlloc->GetLargestFreeSize(iPins)) << ".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }  else {
        unsigned int neededSize = numCmds * BDMS_NUM_WORDS_PER_COMMAND_IN_HW;
        if (AT1xAlloc->GetCommandInfo(_sequenceCommandMemId, hwStartLoadAddr, neededSize) == false) {
            std::stringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << " Internal error: Unable to retrieve sequencer command memory information for leakage sequence \"" << getSequenceName() << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
    }
    // Build the buffer that will load to hardware
    unsigned int numBufWrds = numCmds * BDMS_NUM_WORDS_PER_COMMAND;
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    for (int i = 0; i < numCmds; ++i) {
        SingleSequenceCommand &cmd = _sequenceCommands[i];
        // encode segment attributes
        unsigned enable = 0;
        unsigned dpolEnable = 0;
        if (cmd._oi_en)
            enable = OVERCURRENT_ENABLE;
        if (cmd._pd_en)
            enable |= PEAKCURRENT_DETECT_ENABLE;
        if (cmd._dpol)
            dpolEnable = DPOL_ENABLE;
        // 1st 32-bit word
        *buf++ = ( (cmd._fv & FORCEV_MASK) | ((cmd._sint & SAMPINT_MASK) << SAMPINT_SHIFT) | dpolEnable );
        // 2nd 32-bit word
        if (cmd._ssize) {
            if (cmd._ssize == MAX_MEASURE_SAMPLES)
                *buf++ = ( (cmd._hoff & HOLDOFF_MASK) | SAMPSIZE_ENABLE);
            else
                *buf++ = ( (cmd._hoff & HOLDOFF_MASK) | ((cmd._ssize & SAMPSIZE_MASK) << SAMPSIZE_SHIFT) | SAMPSIZE_ENABLE);
        } else {
            *buf++ = (cmd._hoff & HOLDOFF_MASK);
        }
        // 3rd 32-bit word
        *buf++ = ( (cmd._iLimit & ILIMIT_MASK) | enable );
    }

    _sequenceCommandStartLoadAddr = hwStartLoadAddr;
    _sequenceCommandStopLoadAddr = _sequenceCommandStartLoadAddr + ((numCmds - 1) * BDMS_NUM_WORDS_PER_COMMAND_IN_HW);

    // constrain pins to AT1x
    const Core::Resource &AT1xRsrcs(iPins.GetFilteredTesterBusResource());
    if (AT1xRsrcs.empty()) return true;

    LTXC::Cosmos::MicroSecDelay timeOut(500000);
    LTXC::Cosmos::ManagedObjectVector<AT1xCommandLoaderBee> hive;
    AT1xCommandLoaderBee* bee;

//    for (Core::SegmentRsrcIter segIter(AT1xRsrcs); !segIter.atEnd(); ++segIter) {
//        hive.push_back(new AT1xCommandLoaderBee(*segIter, _sequenceCommandStartLoadAddr, buffer, numBufWrds));
//    }
    for (Core::SlotRsrcIter slotIter(AT1xRsrcs); !slotIter.atEnd(); ++slotIter) {
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        // Iterate through all 4 segments of the board to program seq command
        for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx)
        {
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            hive.push_back(new AT1xCommandLoaderBee(regBus.getRsrcId(), _sequenceCommandStartLoadAddr, buffer, numBufWrds));
        }
    } 
    if (AT1xSLMSSequenceMgr::getSingleThreadSequenceCmdLoad()) {   // serial
        // std::cout << ">>>>>>>>> run one by one <<<<<<<<<<<<" << std::endl;
        for (LTXC::Cosmos::ManagedObjectVector<AT1xCommandLoaderBee>::const_iterator it = hive.begin(); it != hive.end(); ++it) {
            bee = *it;
            bee->UserCode();
        }
    }
    else {
        // std::cout << ">>>>>>>>> run in parallel <<<<<<<<<<<" << std::endl;
        LTXC::Cosmos::FutureData::ThreadPool::Reserve(hive.size());
        for (LTXC::Cosmos::ManagedObjectVector<AT1xCommandLoaderBee>::const_iterator it = hive.begin(); it != hive.end(); ++it) {
            bee = *it;
            bee->triggerExecution();
        }
        for (LTXC::Cosmos::ManagedObjectVector<AT1xCommandLoaderBee>::const_iterator it = hive.begin(); it != hive.end(); ++it) {
            bee = *it;
            bee->waitForDone(timeOut);
            bee->CheckForErrors();
        }
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    _sequenceCommandloadedSites = hwc.getSites();

    return (status);
}

// dump member data
void AT1xSLMSSequence::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%s_sequenceName                 = %s\n", Indent(indent+1), _sequenceName.c_str());
    fprintf(fp, "%s_sequenceCommandMemId         = %u\n", Indent(indent+1), _sequenceCommandMemId);
    fprintf(fp, "%s_sequenceCommandStartLoadAddr = %u\n", Indent(indent+1), _sequenceCommandStartLoadAddr);
    fprintf(fp, "%s_sequenceCommandStopLoadAddr  = %u\n", Indent(indent+1), _sequenceCommandStopLoadAddr);
    std::ostringstream ostr;
    ostr << _sequenceCommandloadedSites;
    fprintf(fp, "%s_sequenceCommandloadedSites   = %s\n", Indent(indent+1), ostr.str().c_str());
    fprintf(fp, "%s_measureSamplesCount          = %u\n", Indent(indent+1), _measureSamplesCount);
    fprintf(fp, "%s_firstWaveletRail             = %s\n", Indent(indent+1), (_firstWaveletRail == VI_RAILS_POSITIVE) ? "Positive" : "Negative");
    fprintf(fp, "%s_needValidateRail             = %s\n", Indent(indent+1), _needValidateRail ? "true" : "false");
    
    fprintf(fp, "%s_lastForceV                   = %f\n", Indent(indent+1), _lastForceV);
    int size = _sequenceCommands.size();
    fprintf(fp, "%s_sequenceCommands.size()      = %d\n", Indent(indent+1), size);
    fprintf(fp, "%s        %10s %10s %10s %10s %10s %10s %10s %10s\n", Indent(indent+1),        "_fv",      "_sint",      "_dpol",      "_hoff",     "_ssize",    "_iLimit",     "_oi_en",     "_pd_en");
    fprintf(fp, "%s        %10s %10s %10s %10s %10s %10s %10s %10s\n", Indent(indent+1), "----------", "----------", "----------", "----------", "----------", "----------", "----------", "----------");
    for (int i = 0; i < size; ++i) {
        fprintf(fp, "%s[%4d]:", Indent(indent+1), i);
        _sequenceCommands[i].debugDump(fp, indent+3);
        fprintf(fp, "\n");
    }
    fprintf(fp, "%s        %10s %10s %10s %10s %10s %10s %10s %10s\n", Indent(indent+1), "----------", "----------", "----------", "----------", "----------", "----------", "----------", "----------");
}




// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

AT1xSLMSSequenceMgr *AT1xSLMSSequenceMgr::_instance = NULL;    // static singleton pointer
bool AT1xSLMSSequenceMgr::_singleThreadSequenceCmdLoad = false;   // Enable multi-threding loading by default

// ---------------------------------------------------------------------------

AT1xSLMSSequenceMgr::AT1xSLMSSequenceMgr () :
    _sequences ()
{
    // Intentionally kept blank
    AT1xSLMSSequenceMgr::setSingleThreadSequenceCmdLoad(getenv("AT1x_CMD_LOADER_USING_SINGLETHREAD") != NULL);
    AT1xCommandLoaderBee::_cmdLoaderSkipDma = (getenv("AT1x_CMD_LOADER_SKIP_DMA") != NULL);
}

// ---------------------------------------------------------------------------

AT1xSLMSSequenceMgr::~AT1xSLMSSequenceMgr ()
{
//    removeAllSequences ();
}

// ---------------------------------------------------------------------------
// returns singleton instance

AT1xSLMSSequenceMgr *AT1xSLMSSequenceMgr::getInstance ()
{
    if (AT1xSLMSSequenceMgr::_instance == NULL) {
        AT1xSLMSSequenceMgr::_instance = new AT1xSLMSSequenceMgr ();
    }
    return (AT1xSLMSSequenceMgr::_instance);
}

// ---------------------------------------------------------------------------
// returns flag indicating whether to load sequence commands single-thread or multi-thread
bool AT1xSLMSSequenceMgr::getSingleThreadSequenceCmdLoad()
{
    return AT1xSLMSSequenceMgr::_singleThreadSequenceCmdLoad;
}

void AT1xSLMSSequenceMgr::setSingleThreadSequenceCmdLoad(bool singleThread)
{
    AT1xSLMSSequenceMgr::_singleThreadSequenceCmdLoad = singleThread;
}

//----------------------------------------------------------------------------
// DebugDump
void AT1xSLMSSequenceMgr::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sStart of AT1xSLMSSequenceMgr\n", Indent(indent));
    fprintf(fp, "%s_singleThreadSequenceCmdLoad = %s\n", Indent(indent+1), _singleThreadSequenceCmdLoad ? "true" : "false");
    fprintf(fp, "%sNumber of AT1xSLMSSequences  = %zd\n", Indent(indent+1), _sequences.size());
    int count = 0;
    for (AT1xSLMSSequenceMap::const_iterator itr = _sequences.begin (); itr != _sequences.end (); ++itr, ++count) {
        if (itr != _sequences.end ()) {
            AT1xSLMSSequence *seq = itr -> second;
            fprintf(fp, "%sStart of AT1xSLMSSequence[%d]\n", Indent(indent+1), count);
            seq->debugDump(fp, indent+2);
            fprintf(fp, "%sEnd of AT1xSLMSSequence[%d]\n", Indent(indent+1), count);
        }
    }
    fprintf(fp, "%sEnd of AT1xSLMSSequenceMgr\n", Indent(indent));
}

// ---------------------------------------------------------------------------

bool AT1xSLMSSequenceMgr::endSequence (const UTL_VI_SLMS_SEQUENCE *slmsSeq, const utl_IPinML& iPins)
{
    bool status = false; // assuming something is wrong
    if (slmsSeq != NULL)  {
        std::stringstream msg;
        int numWavelets = slmsSeq->GetWaveletCount();
        // verify number of sequence command are within limit
        if ((numWavelets == 0) || (numWavelets > MAX_SEQUENCE_COMMAND)) {
            if (numWavelets == 0)
                msg << UTL_PHX_HWTYPE_AT1x << " Leakage sequence \'" << slmsSeq->GetName() << "\' has no wavelet defined.";
            else
                msg << UTL_PHX_HWTYPE_AT1x << " Leakage sequence \'" << slmsSeq->GetName() << "\' has exceed maximum " << MAX_SEQUENCE_COMMAND << " wavelets.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Num Wavelets", (IntS)numWavelets, __FILE__, __LINE__);
            return status;
        }

        // create an image of the sequence
        AT1xSLMSSequence *sequence = findSequence(slmsSeq->GetName());
        if (!sequence) {
            // create new sequence
            sequence = new AT1xSLMSSequence(slmsSeq->GetName());
            if (!sequence) {
                msg << UTL_PHX_HWTYPE_AT1x << " Failed to create AT1xSLMSSequence object for leakage sequence \'" << slmsSeq->GetName() << "\'.";
                UTL_ReportError (UTL_ERR_OBJECT_NOT_FOUND, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return status;
            }
        }
        sequence->initialize(numWavelets);

        // Collect all constrains
        const PinML &pinsML = UTL_GetPinMLFromPgid(iPins.GetPgid());
        // Get the pin's constrain for force voltage
        double fmin, fmax;
        FloatM floatMFmin, floatMFmax;
        pinsML.GetConstraints(PINTYPE_VOLTAGE, floatMFmin, floatMFmax);
        if ( (floatMFmin.GetDataConfig() == UTL::SV_SCALAR_S) &&
             (floatMFmax.GetDataConfig() == UTL::SV_SCALAR_S) )
        {
            fmin = double(floatMFmin.GetScalarValue());
            fmax = double(floatMFmax.GetScalarValue());
        } else {
            fmin = -DBL_MAX;
            fmax = DBL_MAX;
            for (UTL::SiteIter site_iter = UTL::ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
                if (floatMFmin[*site_iter] > (double)fmin)
                    fmin = floatMFmin[*site_iter];
                if (floatMFmax[*site_iter] < (double)fmax)
                    fmax = floatMFmax[*site_iter];
            }
        }
        // then compare the AT1x's constraints
        double min, max;
        prVForce->GetConstraints(min, max);
        fmin = std::max(fmin, min);
        fmax = std::min(fmax, max);

        unsigned int minNumSamples, maxNumSamples;
        double imin, imax, delaymin, delaymax, wfStepTimeMax(MAX_WF_INTERVAL_DVAL);
        prMeasureIRange->GetConstraints(imin, imax);
        prMeasureDelay->GetConstraints(delaymin, delaymax);
        prMeasureSample->GetConstraints(minNumSamples, maxNumSamples);

        RailState prevRailState = RAIL_UNKNOWN;
        RailState railState = RAIL_UNKNOWN;
        double timeCredit = 0.0;   // in term of fraction mindelay unit
        unsigned int accNumSamples = 0;
        double accSequenceTime = 0.0;
        double setup_forceV = 0.0;
        double totalZeroForceVStepTime = 0.0;
        bool firstZeroForceVWavelet = true;
        int firstNonZeroForceVIndex = -1;
        bool isZeroWaveletAtIndexZero = false;
        int nextIndex = 0;
        bool isRailChange = false;
        bool validateRailCheckNeed = true;
        for ( int index = 0; index < numWavelets; index++ ) {
            UTL_WAVELET* wavelet = slmsSeq->GetWavelet(index);
            if (wavelet) {
                UTL_VI_SLMS_WAVELET* slmsWavelet = dynamic_cast<UTL_VI_SLMS_WAVELET*>(wavelet);
                const VILeakageWavelet &Setup = slmsWavelet->GetSettings();
                setup_forceV = Setup.ForceV;
                double setup_iLimit = Setup.ILimit;
                double setup_stepTime = Setup.StepTime;
                unsigned int setup_numSamples = Setup.NumSamples;
                double numCyclesFloat = round((setup_stepTime / delaymin) * 1.0e8) * 1.0e-8;
                double numCycles = std::max(floor(numCyclesFloat + timeCredit), (double)setup_numSamples);
                timeCredit += (numCyclesFloat - numCycles);
                unsigned int cyclesPerSample(0), holdOffCycles(0);  // hardware SampleInteval sint, holdoff period holdoff

                // 1. Validate forceV
                if ( (Setup.ForceV == UTL_VOID) || (setup_forceV < fmin) || (setup_forceV > fmax) ) {
                    delete sequence;
                    if (Setup.ForceV == UTL_VOID)
                        msg << UTL_PHX_HWTYPE_AT1x << " Invalid ForceV = " << Setup.ForceV << " for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    else if (Setup.ForceV == UTL_VOID_VALUE)
                        msg << UTL_PHX_HWTYPE_AT1x << " ForceV = " << setup_forceV << "V is out of range (" << Cosmos::VoltageValue((double)fmin) << ", " << Cosmos::VoltageValue((double)fmax) << ") for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    else
                        msg << UTL_PHX_HWTYPE_AT1x << " ForceV = " << Cosmos::VoltageValue((double)setup_forceV) << " is out of range (" << Cosmos::VoltageValue((double)fmin) << ", " << Cosmos::VoltageValue((double)fmax) << ") for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                } 
                // 2.  Determine if a wavelet is +ve or -ve 
                //     if forceV > 0, then +ve, if forceV < 0, then -ve, else it follow previous state
                //     if the 1st wavelet is 0.0V, and next nonzero wavelet is +ve then make it +ve
                //     if the 1st wavelet is 0.0V, and next nonzero wavelet is -ve then make it -ve
                if (setup_forceV > at1xEpsilon) {
                    railState = RAIL_POS;
                }
                else if (setup_forceV < -at1xEpsilon) {
                    railState = RAIL_NEG;
                } 
                else 
                {
                    if (index == 0) isZeroWaveletAtIndexZero = true;
                    //std::cout << __LINE__ << " index = " << index << " railState = " << railState << " prevRailState = " << prevRailState << std::endl;
                    if (firstNonZeroForceVIndex <= index)
                    {
                        bool railFound = false;                        
                        for (int nextIndex = index+1; nextIndex < numWavelets && !railFound; ++nextIndex )
                        {
                            UTL_WAVELET* WL = slmsSeq->GetWavelet(nextIndex);
                            if (WL) {
                                UTL_VI_SLMS_WAVELET* slmsWL = dynamic_cast<UTL_VI_SLMS_WAVELET*>(WL);
                                const VILeakageWavelet &slmsSetup = slmsWL->GetSettings();
                                if (slmsSetup.ForceV != UTL_VOID) 
                                {
                                    if (slmsSetup.ForceV > at1xEpsilon) {
                                        railState = RAIL_POS;
                                        railFound = true;
                                        firstNonZeroForceVIndex = nextIndex;
                                    }
                                    else if (slmsSetup.ForceV < -at1xEpsilon) {
                                        railState = RAIL_NEG;
                                        railFound = true;
                                        firstNonZeroForceVIndex = nextIndex;
                                    }
                                }
                            }
                        }
                        if (railFound) {
                            if (railState != prevRailState) {
                                isRailChange = true;
                                if (index) isZeroWaveletAtIndexZero = false;
                            }
                            prevRailState = railState;
                        }
                        else { // all remaining wavelet are zeros, set it rail equal to previous one
                            railState = ((prevRailState == RAIL_UNKNOWN) ? RAIL_POS : prevRailState); 
                            firstNonZeroForceVIndex = numWavelets;
                        }
                        //std::cout << __LINE__ << " index = " << nextIndex << " railState = " << railState << " prevRailState = " << prevRailState << std::endl;                        
                    }
                    // else then consecutive zero forceV wavelet, the railState will be the same as previous one                                       
                } 
                // 3. Check if rail switching not going through forceV 0.0
                if (index && (railState != prevRailState)) {
                    delete sequence;
                    std::string railRange((prevRailState == RAIL_POS) ? "(0V, 100V)" : "-100V, 0V)");
                    msg << UTL_PHX_HWTYPE_AT1x << " Invalid forceV  = " << Setup.ForceV << "V for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'."
                        << " Force voltage is out of current rail range (" << railRange << ".";                    
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;                
                }
                // 4. Validata ILimit
                bool overCurrentEnable = false;
                if (Setup.ILimit != UTL_VOID) {
                    if ( (setup_iLimit < imin) || (setup_iLimit > imax) ) {
                        delete sequence;
                        msg << UTL_PHX_HWTYPE_AT1x << " ILimit = " << Cosmos::AmperageValue((double)setup_iLimit) << " is out of range (" << Cosmos::AmperageValue((double)imin) << ", " << Cosmos::AmperageValue((double)imax) << ") for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return status;
                    }
                    overCurrentEnable = true;
                } else {
                    setup_iLimit = 0.0; // ILimit is disabled
                }
                // 5. Validate number of measure samples
                if ((Setup.NumSamples == UTL_VOID) || (setup_numSamples < 0) || (setup_numSamples > maxNumSamples)) {
                    delete sequence;
                    if (Setup.NumSamples == UTL_VOID)
                        msg << UTL_PHX_HWTYPE_AT1x << " Invalid NumSamples= " << Setup.NumSamples << " for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    else
                        msg << UTL_PHX_HWTYPE_AT1x << " NumSamples = " << Setup.NumSamples  << " is out of range (" << 0 << ", " << maxNumSamples << ") for wavelet index = " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                }
                accNumSamples += setup_numSamples;
                if ( accNumSamples > maxNumSamples ) {
                    delete sequence;
                    msg << UTL_PHX_HWTYPE_AT1x << " Total NumSamples = " << accNumSamples << " have exceeded the maximum limit of " << maxNumSamples << " samples for leakage sequence \'" << slmsSeq->GetName() << "\' by wavelet index = " << index << ".";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                }
                // 6. Validate step time
                if ((Setup.StepTime == UTL_VOID) || (setup_stepTime < (delaymin - at1xEpsilon)) || (setup_stepTime > (wfStepTimeMax + at1xEpsilon))) {
                    delete sequence;
                    if (Setup.StepTime == UTL_VOID)
                        msg << UTL_PHX_HWTYPE_AT1x << " Invalid StepTime = " << Setup.StepTime << " for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    else if (setup_stepTime == UTL_VOID_VALUE)
                        msg << UTL_PHX_HWTYPE_AT1x << " StepTime = " << setup_stepTime << "s is out of range (" << Cosmos::SecondsValue((double)delaymin) << ", " << Cosmos::SecondsValue((double)wfStepTimeMax) << ") for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    else
                        msg << UTL_PHX_HWTYPE_AT1x << " StepTime = " << Cosmos::SecondsValue((double)setup_stepTime) << " is out of range (" << Cosmos::SecondsValue((double)delaymin) << ", " << Cosmos::SecondsValue((double)wfStepTimeMax) << ") for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";     
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                } 
                // 6a. Validate zero forceV stepTime total to be at least 5mS for rail change to happen                
                if (fabs(Setup.ForceV) < at1xEpsilon)
                {                 
                    // Accumulate steptime for all consecutive zero forceV value
                    if (firstZeroForceVWavelet && isRailChange) {
                        firstZeroForceVWavelet = false;
                        totalZeroForceVStepTime = 0.0;
                    }
                    totalZeroForceVStepTime += setup_stepTime;
                } 
                else 
                {
                    if (!firstZeroForceVWavelet && isRailChange)
                    {
                        if (totalZeroForceVStepTime < maxZeroForceVSetupTime)
                        {
                            if (!isZeroWaveletAtIndexZero) {
                                delete sequence;
                                msg << UTL_PHX_HWTYPE_AT1x << " Accumulate stepTime for zero force voltage = " << Cosmos::SecondsValue((double)totalZeroForceVStepTime) << " is smaller than requirement " << Cosmos::SecondsValue((double)maxZeroForceVSetupTime) << " for wavelet index " << index - 1 << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                                UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                return status;
                            }
                        } else {
                            if (isZeroWaveletAtIndexZero) 
                                validateRailCheckNeed = false;
                        }                      
                        firstZeroForceVWavelet = true;
                        isRailChange = false;
                        isZeroWaveletAtIndexZero = false;
                    }
                }
                // 7. Calculate cyclesPerSample and holdOffCycles
                if (setup_numSamples > 0) {
                    if ( (setup_numSamples * delaymin) > (setup_stepTime + at1xEpsilon) ) {
                        delete sequence;
                        msg << UTL_PHX_HWTYPE_AT1x << " StepTime = " <<  Cosmos::SecondsValue((double)setup_stepTime) << " is not enough to collect " <<  setup_numSamples << " samples for leakage sequence \'" << slmsSeq->GetName() << "\'.";
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return status;
                    } else {
                        // 7. Calculate cyclesPerSample and holdOffCycles
                        cyclesPerSample = (numCycles / setup_numSamples);
                        holdOffCycles = numCycles - (cyclesPerSample * setup_numSamples);
                    }
                }
                else {
                    holdOffCycles = numCycles;
                }
                // 8. check Accumulative time of sequence is within the 8k HISTORY size
                // accumulate time
                accSequenceTime += setup_stepTime;
                // std::cout << "index = " << index << " accTime = " << accSequenceTime << std::endl;
                if (accSequenceTime > (wfStepTimeMax + at1xEpsilon)) {
                    delete sequence;
                    msg << UTL_PHX_HWTYPE_AT1x << " Total wavelet StepTime = " <<  Cosmos::SecondsValue((double)accSequenceTime) << " is over the max limit " << wfStepTimeMax << "s for leakage sequence \'" << slmsSeq->GetName() << "\' by wavelet index = " << index << ".";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                }
                // 9. Validate PeakCurrent Detect
                if (Setup.PeakDetect == UTL_VOID) {
                    delete sequence;
                    msg << UTL_PHX_HWTYPE_AT1x << " Invalid PeakDetect = " << Setup.PeakDetect << " for wavelet index " << index << " found in the leakage sequence \'" << slmsSeq->GetName() << "\'.";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return status;
                }
                // 10. Insert the sequence command to the sequence
                // From file: PHX_AT1x.h, const double BD_CMD_MEM_VAL_LSB_arr[] = {20e-6, 3.13e-3, 39.1e-9};
                sequence->addCommand(index, encodeDAC(setup_forceV, BD_CMD_MEM_VAL_LSB_arr[1] /* index 1 is for FV value, 3.13e-3 */),                                     
                                     cyclesPerSample, setup_numSamples, holdOffCycles,
                                     encodeDAC(fabs(setup_iLimit), BD_CMD_MEM_VAL_LSB_arr[2] /* index 2 is for iLimit value, 39.1e-9 */),
                                     overCurrentEnable, (bool)(Setup.PeakDetect),
                                     (railState == RAIL_NEG) ? true : false);
                prevRailState = railState;
                if (index == 0)
                    sequence->setFirstWaveletRail((railState == RAIL_NEG) ? VI_RAILS_NEGATIVE : VI_RAILS_POSITIVE);
            }
        }
        // Update the measureSamples
        sequence->setMeasureSamplesCount(accNumSamples);
        // Store last wavelet setup forceV
        sequence->setLastForceV(setup_forceV);
        sequence->setValidateRailCheck(validateRailCheckNeed);
        // load the all sequence commands for this sequence to hardware BD_CMEM memory
        status = sequence->loadCommandsToHardware(iPins);
        if (status == false) {
            delete sequence;
            msg << UTL_PHX_HWTYPE_AT1x << " Error detected during loading of leakage sequence \'" << slmsSeq->GetName() << "\' to hardware.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return status;
        }
        // If no error in sequence validation, add it to lookup
        _sequences[slmsSeq->GetName()]= sequence;
        return true;  // everything is good
    }
    return status;
}

// ---------------------------------------------------------------------------

// find the AT1xSLMSSequence with this name, if any
AT1xSLMSSequence *AT1xSLMSSequenceMgr::findSequence (const StringS &sequenceName) const
{
    AT1xSLMSSequenceMap::const_iterator itr = _sequences.find ((const char *)sequenceName);
    if (itr != _sequences.end ()) {
        return (itr -> second);
    }
    return (NULL);
}
// ---------------------------------------------------------------------------
// remove the sequence with this name.
void AT1xSLMSSequenceMgr::deleteSequence (const StringS &sequenceName)
{
    AT1xSLMSSequenceMap::iterator itr = _sequences.find ((const char *)sequenceName);
    if (itr != _sequences.end ()) {
        AT1xSLMSSequence *seq = itr -> second;
        // remove the sequence itself
        delete (seq);
        seq = NULL;
        _sequences.erase (itr);
    }
}

// ---------------------------------------------------------------------------
// stop the sequence execution of these pins
void AT1xSLMSSequenceMgr::stopSequence (const utl_IPinML& iPins)
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    bool doPolling = false;
    // constrain pins to AT1x
    for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::ItemPtr isSequenceRunning(reg.getStatusItem("BDMS_BUSY"));
        if (isSequenceRunning->isSet()) {
            reg.write(BD_CSR, BD_CSR_ABORT);

            // accumulate timeout
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            if (!isSim)
                tag->append(Core::HwStatus::Event(isSequenceRunning, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);
            hwc.usDelay() |= tag.get();
            doPolling = true;
            break;   // per Ben's note 12/18/17, #6, anybody in the instrument can abort the sequencer
        }
    }
    if (doPolling)
    {
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())
            hwc.usDelay().wait();
        else
        {
            UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prRailMode->GetIndexer());
            for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML slotPins(iPins);
                slotPins.FilterToTesterBusRsrc(*slotIter);
                int instanceBoard = indexerBoard.GetPinInstance(*(slotPins.Begin()));
                const Core::ResourceItem &rscItem = slotIter.getFirstResourceItem();
                reg.setResource(rscItem);
                VI_RAILS_MODE railMode = (reg.read(BD_CSR) & BD_CSR_DPOL) ? VI_RAILS_NEGATIVE : VI_RAILS_POSITIVE;                
                prRailMax->SetCache(instanceBoard, (railMode == VI_RAILS_POSITIVE) ? MAX_VFORCE_RANGE : 0.0);
                prRailMin->SetCache(instanceBoard, (railMode == VI_RAILS_NEGATIVE) ? MIN_VFORCE_RANGE : 0.0);
                prRailMode->SetCache(instanceBoard, railMode);
                // QUESTION: should we do the same thing for vforce
                unsigned int dacRefInt = reg.read((BD_DAC_REF) & BD_DAC_REF_VAL) >> BD_DAC_REF_VAL_OFFSET;
                double vforce = AT1x_HELPER::decodeADC(dacRefInt, (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
                prVForce->SetCache(instanceBoard, vforce);
            }
        }
    }
}


// ---------------------------------------------------------------------------

// start the sequence
bool AT1xSLMSSequenceMgr::startSequence (const UTL_VI_SLMS_SEQUENCE *slmsSeq, const utl_IPinML& iPins)
{
    // 1. Validate if rail is the same before runnning the sequence
    // 2. Validate trigger line
    const Core::Resource &AT1xRsrcs(iPins.GetFilteredTesterBusResource());
    if (AT1xRsrcs.empty()) return true;
    AT1xSLMSSequence *slmsSeqPtr = findSequence (slmsSeq->GetName());
    if (slmsSeqPtr != NULL) {
        UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prRailMode->GetIndexer());    
        const LTXC::Cosmos::BitMask& actSites = Core::TesterBus::TesterItf::getSites();
        const LTXC::Cosmos::BitMask& seqLoadedSites = slmsSeqPtr->getSequenceLoadedSites();
        // 1. Validate sites
        if (seqLoadedSites.isInclusive(actSites) == false) {
            std::ostringstream ostrLoadedSites, ostrActiveSites;
            ostrLoadedSites << seqLoadedSites;
            ostrActiveSites << actSites;
            std::ostringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << " Failed to start sequence \'" << slmsSeq->GetName() << "\' for currrent ActiveSites." << std::endl
                << "Sequence can only be executed on sites which were active when it got defined/loaded as part of VI.EndSequence() API usage." << std::endl
                << "Detected one or more sites of current ActiveSites which were not loaded during initial sequence definition." << std::endl;
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, msg.str().c_str(), UTL_VOID, NO_SITES, "Sequence defined/loaded sites", StringS(ostrLoadedSites.str().c_str()), "Current active sites", StringS(ostrActiveSites.str().c_str()), __FILE__, __LINE__);
            return false;
        }

        const VI_RAILS_MODE railMode = slmsSeqPtr->getFirstWaveletRail();
        const bool needRailValidate = slmsSeqPtr->getValidateRailCheck();
        unsigned int saveTriggerLine = -2;
        StringS saveTriggerSyncRef;
        StringS saveTriggerPinName;
        double measTrigDelay = 0.0;

        // retrieve the total sample count the sequence need to collect, and then save it to cache for later use in ReadxxxAPI
        unsigned int sampleCnt(slmsSeqPtr->getMeasureSamplesCount());
        for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) 
        {
            utl_IPinML slotPins(iPins);
            slotPins.FilterToTesterBusRsrc(*slotIter);
            utl_IPinMLIter pinItr = slotPins.Begin();   
            int instanceBoard = indexerBoard.GetPinInstance(*pinItr);
            // Validate rail: must be the same as current rail
            if (needRailValidate && (prRailMode->GetCache(instanceBoard) != railMode))
            {
                std::ostringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << " Failed to start sequence \'" << slmsSeq->GetName() << "\'."  << std::endl 
                    << " Detected conflicting rails for Pin: " << (*pinItr).GetPinName() << "\'."
                    << " All participating pins for the first wavelet in start sequence must have same current rail setting.";
                UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }            
            for (pinItr = slotPins.Begin(); !pinItr.End(); pinItr++) {
                int instance = pinItr->GetInstance();
                unsigned int measTrigSyncLineStart = prMeasTrigSyncLineStart->GetCache(instance);
                if (saveTriggerLine == -2) {
                    saveTriggerLine = measTrigSyncLineStart;
                    saveTriggerPinName = (*pinItr).GetPinName();
                    saveTriggerSyncRef = (measTrigSyncLineStart != -1) ? prMeasTrigSyncRefStart->GetCache(instance) : "CPU";
                    measTrigDelay = prMeasTriggerDelay->GetCache(instance);
                }
                // Validation to ensure that all participate pins for the instrument have the same trigger line value
                if ((measTrigSyncLineStart != -2) && (measTrigSyncLineStart != saveTriggerLine)) {
                    StringS pinSyncRef = (measTrigSyncLineStart != -1) ? prMeasTrigSyncRefStart->GetCache(instance) : "CPU";
                    std::ostringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << " Failed to start sequence \'" << slmsSeq->GetName() << "\' due to mismatch in trigger setup detected on slot " << (*slotIter).getFirstResourceItem().getRegisterBus().getName() << "."
                        << " Pin \'" << saveTriggerPinName << "\' is setup to start using \'" << saveTriggerSyncRef << "\', whereas Pin \'" << (*pinItr).GetPinName() << "\' is setup to start using \'" << pinSyncRef << "\'."
                        << " All participating pins of start sequence must have single trigger setup.";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                if (prMeasTriggerDelay->GetCache(instance) != measTrigDelay)
                {
                    std::ostringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << ": Failed to start sequence \'" << slmsSeq->GetName() << "\' due to mismatch in measure trigger delay detected on slot " << (*slotIter).getFirstResourceItem().getRegisterBus().getName() << "."
                        << " Pin \'" << saveTriggerPinName << "\' is setup to define measure trigger delay = " << Cosmos::SecondsValue(measTrigDelay) << ", whereas Pin \'" << (*pinItr).GetPinName() << "\' is setup to define measure trigger delay = " << Cosmos::SecondsValue((double)(prMeasTriggerDelay->GetCache(instance))) << "."
                        << " All participating pins of start sequence must have the same measure trigger delay setup.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                // Update AT1x_PR_MEASURE_SAMPLES cache
                prMeasureSample->SetCache(instance, sampleCnt);
            }            
        }
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        static std::string statusBusy("BDMS_BUSY");
        unsigned int bd_csr_cmd = ((BD_CSR_BDMS_MODE_WE | 0 ) |       // SLMS sequence mode
                                   (BD_CSR_ARM_WE       | (1 << BD_CSR_ARM_OFFSET)));  // ARM the resources with BD_PINS.ENABLE set
        unsigned int itrgCsrPRegValue = (ITRG_CSR_P_NUM_WE | ((0 << ITRG_CSR_P_NUM_OFFSET) & ITRG_CSR_P_NUM));  // 0 for BDMS event number
        unsigned int itrigDelayValue = encodeDAC(((saveTriggerLine != -1) ? measTrigDelay : 0.0), ITRG_CSR_DELAY_LSB);
        unsigned int itrgCsrRegValue = ((ITRG_CSR_ERRB) |     // Clear  ERRB bit as part of DLY value programming
                                        (ITRG_CSR_ERRA) |     // Clear  ERRA bit as part of DLY value programming
                                        (ITRG_CSR_DLYIP) |    // Clear DLYIP bit as part of DLY value programming
                                        (ITRG_CSR_CTR_WE | ((1 << ITRG_CSR_CTRM_OFFSET) & ITRG_CSR_CTRM)) |    // CTR mode = count events received when ARMED
                                        (ITRG_CSR_DLY_WE | ((itrigDelayValue << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY)));

        unsigned int evmap_cmd = (EVMAP_PTR_WE | (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |   // 0 for input event to the segment
                                                  ((0 << EVMAP_PTR_OFFSET) & EVMAP_PTR)));  // 0 for BDMS event number
        evmap_cmd |= (EVMAP_EV_WE | ((((saveTriggerLine != -1) ? saveTriggerLine : 7) << EVMAP_EV_OFFSET) & EVMAP_EV));  // Backplane trigger line or No trigger usage (7)

        // Program Start/Stop and prime for all segments of each participating instruments
        for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) 
        {
            LTXC::Core::Instrument &instr(slotIter.getInstrument());

            // Iterate through all 4 segments of the board to program the start/stop of sequence cmd
            for (int segmentIdx = NUM_SEGMENTS; segmentIdx >= 1; --segmentIdx)
            {
                LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
                reg.setRegisterBus(regBus);

                // 2.0 Initialize start stop of the sequence and arming slms ::Note Command load already done as part of endSequence()
                reg.write(BD_CMD_STRT_ADR, (BD_CMD_STRT_ADR_ADR_WE | (slmsSeqPtr->getStartAddr() & BD_CMD_STRT_ADR_ADR)));
                reg.write(BD_CMD_STOP_ADR, (BD_CMD_STOP_ADR_ADR_WE | (slmsSeqPtr->getStopAddr()  & BD_CMD_STOP_ADR_ADR)));

                // 2.1  Program measure trigger delay
                reg.write(ITRG_CSR_P, itrgCsrPRegValue);
                reg.write(ITRG_CSR, itrgCsrRegValue);

                // 3.0 Arm the sequence and enable BDMS
                reg.write(EVMAP, evmap_cmd);
                reg.write(BD_CSR, bd_csr_cmd);

                // 4.0 GetTag to make sure that all segments are done with priming prior to trigger
                Core::HwStatus::TagPtr tag(reg.getTag(0)); 
                hwc.usDelay() |= tag.get();
            }
            hwc.usDelay().wait();

            // 5.0 Start sequencer execution of the SLMS command sequence: either backplane trigger or sw trigger
            if (saveTriggerLine == -1) {
                reg.write(BD_CSR, BD_CSR_SWTRIG);       // CPU start
            }
            // clear the resource timeout information
            AT1xSegResourceTimeout -= slotIter.getRsrcId();
        }
    }

    return true;  // everything is ok
}


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
