// *****************************************************************************
// at1xAllocator.cpp
// AT1x sequence command allocator
// *****************************************************************************
#include "at1xAllocator.h"
#include "at1xHelper.h"
#include "config/phx_at1x/at1xGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SiteHelper.h"

// ------------------------------------------------------------------------
using namespace AT1x_HELPER;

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
}

// ---------------------------------------------------------------------------

AT1xAllocator::
AT1xAllocator() : UTLMTDPatAllocator(), 
    m_freePidStack(),
    m_nextFreePid(0),
    m_UsedSegIds()
{
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    std::vector<unsigned int> segIds;
    std::vector<unsigned int> phySizePerSegment;
    LoadAT1xSegmentIds(segIds, phySizePerSegment);
    ConfigureLicensing(isSim, segIds, segIds, phySizePerSegment, LTXC::PHX_AT1x::NUM_SEGMENTS);
}

// ---------------------------------------------------------------------------

AT1xAllocator::~AT1xAllocator()
{
    // Intentionally left blank
}


// ---------------------------------------------------------------------------

AT1xAllocator *AT1xAllocator::Instance()
{
    static AT1xAllocator *MyInstance = new AT1xAllocator();
    return MyInstance;
}

// ---------------------------------------------------------------------------

// Static API
// convert between the number of user sequence command in the sequence and the number of memory words required to store the pattern in AT1x BDMS Sequence Command memory
int AT1xAllocator::convertCommandsToMemoryLocations (int numCommands)
{
    // 1 user command requires 4 32-bits words in hw
    int memoryLocations = numCommands * BDMS_NUM_WORDS_PER_COMMAND_IN_HW;
    return memoryLocations;
}

// ---------------------------------------------------------------------------

// Static API
// convert between the number of memory words required to store the pattern in AT1x BDMS Sequence Command memory and the number of user sequence command in the sequence
int AT1xAllocator::convertMemoryLocationsToCommands(int memoryLocations)
{
    // 4 words equal 1 command
    int commands = (memoryLocations + (BDMS_NUM_WORDS_PER_COMMAND_IN_HW - 1)) / BDMS_NUM_WORDS_PER_COMMAND_IN_HW;
    return commands;
}

// ---------------------------------------------------------------------------

void AT1xAllocator::LoadAT1xSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment)
{
    segIds.clear();
    phySizePerSegment.clear();

    LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    // Add all AT1x
    {
        LTXC::Core::Resource allAT1x(LTXC::PHX_AT1x::UTL_PHX_BOARD_NAME_AT1x);
        for (LTXC::Core::SegmentRsrcIter segItr(allAT1x); !segItr.atEnd(); ++segItr) {
            int id =segItr.getRegisterBus().getUid();
            segIds.push_back(id);
            phySizePerSegment.push_back(BDMS_COMMAND_MEMORY_SIZE);
        }
    }
}

// ---------------------------------------------------------------------------

void AT1xAllocator::GetSegmentIds(const utl_IPinML& iPins, std::vector<unsigned int>& segmentIds) const
{
    segmentIds.clear();
    // Iterate through all active sites segments for iPins
    for (LTXC::Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        unsigned int segmentId = segIter.getRegisterBus().getUid();
        segmentIds.push_back(segmentId);
    }
}

// ---------------------------------------------------------------------------

bool AT1xAllocator::AllocCommand(const utl_IPinML& pins, int pid, unsigned int numCommands)
{
    GetSegmentIds(pins, m_UsedSegIds);
    return AllocPattern(m_UsedSegIds, AT1xAllocator::convertCommandsToMemoryLocations(numCommands), pid, 1, false, 0);
}

// ---------------------------------------------------------------------------

// Get location and length for a specified pattern id (pid).  Also returns the pins supplied
// when the pattern region was allocated.
bool AT1xAllocator::GetCommandInfo(int pid, unsigned int &locationWords, unsigned int &lengthWords)
{
    std::vector<unsigned int> segmentIds;       // unused
    bool status = GetPatternInfo(pid, locationWords, lengthWords, segmentIds);
    return (status);
}

// ---------------------------------------------------------------------------

// Find a command id for a given physical location on a given segment.
// Also returns the address offset into the pattern region containing the given location.
// In an MTD application, the same location address may be contained within more than one memory
// region.  The tester channel (pin) is required to distinguish between memory regions.
// int AT1xAllocator::FindPid(const utl_PinSRec& pin,  unsigned int location, unsigned int &offset) const
// {
//     unsigned int segId = pin.GetTesterBusResourceItem().getRegisterBus().getUid();
//     return FindPid(segId, location, offset);
// }

// ---------------------------------------------------------------------------

// get largest total number of free vectors across segments
unsigned int AT1xAllocator::GetLargestFreeSize(const utl_IPinML& pins) const
{
    std::vector<unsigned int> segmentIds;
    GetSegmentIds(pins, segmentIds);
    unsigned int freeSize = 0;
    for (std::vector<unsigned int>::const_iterator itr = segmentIds.begin(); itr != segmentIds.end(); ++itr) {
        unsigned int segFreeSize = GetLargestFreeSize(*itr);
        if (freeSize < segFreeSize) {
            freeSize = segFreeSize;
        }
    }
    return (freeSize);
}

// ---------------------------------------------------------------------------

// allocate a new pid; guaranteed to be unique for this type driver
int AT1xAllocator::AllocPid()
{
    int pid;
    if (! m_freePidStack.empty() ) {
        pid = m_freePidStack.back();
        m_freePidStack.pop_back();
    } else {
        pid = m_nextFreePid++;
    }
    return pid;
}

// ---------------------------------------------------------------------------

// free a pid for reuse
void AT1xAllocator::FreePid(int pid)
{
    m_freePidStack.push_back(pid);
}

// ---------------------------------------------------------------------------

void AT1xAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of AT1xAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_freePidStack.size() = %zd\n", Indent(indent+1), m_freePidStack.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<int>::const_iterator citer = m_freePidStack.begin(); citer != m_freePidStack.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%sm_nextFreePid = %d\n", Indent(indent+1), m_nextFreePid);
    fprintf(fp, "%sm_UsedSegIds.size() = %zd\n", Indent(indent+1), m_UsedSegIds.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<unsigned int>::const_iterator citer = m_UsedSegIds.begin(); citer != m_UsedSegIds.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    UTLMTDPatAllocator::DebugDump(fp, indent+1);
    fprintf(fp, "%sEnd of AT1xAllocator::DebugDump()\n", Indent(indent));
}

// ---------------------------------------------------------------------------
