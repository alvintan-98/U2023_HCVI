#include "SlotsAndSegments.h"

#include "ascii_io/AsciiIO.h"
#include "program_data/ProgramData.h"
#include <memory>
#include <exception>
#include <set>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <boost/algorithm/string.hpp>

namespace {
    const std::map<std::string_view, std::map<std::string_view, int>>& BoardToChannelSegmentLookup();
}

namespace stgcore::InstancingUtilities {

    namespace {
        std::shared_ptr<stgcore::ProgramData::AdapterBoard const> getProgramAdapterBoard(std::string const& ProgramFile, std::string const& AdapterBoardName)
        {
            std::string                         getAdapterBoardName = AdapterBoardName;
            stgcore::AsciiIO::UnisonProgramData programData         = stgcore::AsciiIO::ParseUnisonSyntax(ProgramFile);
            if (!programData.successful)
            {
                std::ostringstream errMsg;
                errMsg << "GetSlotsAndSegmentsForAdapterBoard: program " << ProgramFile << " failed to parse successfully." << std::endl;
                for (auto err : programData.errors)
                    errMsg << err.location << " : " << err.message << std::endl;
                throw std::runtime_error(errMsg.str());
            }
            stgcore::ProgramData::Store programStore(programData.objects);
            // If we weren't given an adapterboard name, use the default
            if (AdapterBoardName.empty())
            {
                auto testProgObjects = programStore.GetObjectsByType(stgcore::ProgramData::UnisonType::TestProgram);
                if (!testProgObjects.empty())
                {
                    auto testProg = dynamic_pointer_cast<stgcore::ProgramData::TestProgram const>(testProgObjects.front());
                    if (testProg && testProg->activeAdapterBoard && testProg->activeAdapterBoard->name)
                        getAdapterBoardName = testProg->activeAdapterBoard->name.value();
                }
            }
            stgcore::ProgramData::Store::ObjectPtr objectPtr = programStore.GetObjectByName(getAdapterBoardName);
            if (!objectPtr)
                throw std::runtime_error("AdapterBoard: " + getAdapterBoardName + " was not found in program file: " + ProgramFile);
            if (!objectPtr->unisonType || objectPtr->unisonType.value() != stgcore::ProgramData::UnisonType::AdapterBoard)
                throw std::runtime_error("Object " + getAdapterBoardName + " in program file: " + ProgramFile + " is not an AdapterBoard object.");
            return dynamic_pointer_cast<stgcore::ProgramData::AdapterBoard const>(objectPtr);
        }

        std::pair<int, std::string> parseSlotChannelString(std::string const& slotChannel)
        {
            int         slotNumber(-1);
            std::string channel;

            size_t dotPos = slotChannel.find(".");
            if (dotPos != std::string::npos)
            {
                std::string slotString = slotChannel.substr(0, dotPos);
                channel                = slotChannel.substr(dotPos + 1);
                if (slotString.substr(0, 4) == "Slot")
                {
                    try
                    {
                        slotNumber = std::stoi(slotString.substr(4));
                    }
                    catch (std::exception& e)
                    {
                    }
                }
            }
            else
                channel = slotChannel;

            return make_pair(slotNumber, channel);
        }

        std::vector<int> parseSiteRange(std::string const& siteRange)
        {
            std::vector<int> rval;
            try
            {
                std::istringstream siteRangeStream(siteRange);
                std::string        siteString;
                while (getline(siteRangeStream, siteString, ','))
                {
                    size_t dotPos = siteString.find("..");
                    if (dotPos != std::string::npos)
                    {
                        int start = stoi(siteString.substr(0, dotPos));
                        int end   = stoi(siteString.substr(dotPos + 2));
                        if (start > end)
                            std::swap(start, end);
                        for (int index = start; index <= end; ++index)
                            rval.push_back(index);
                    }
                    else
                        rval.push_back(stoi(siteString));
                }
            }
            catch (std::exception& e)
            {
                throw std::runtime_error("Unable to parse site specifier: " + siteRange);
            }
            return rval;
        }

        SlotAndSegment getSlotAndSegmentFromSlotChannelString(std::string const& slotChannel, std::string const& instrumentString)
        {
            int slot(-1);
            int segment(-1);

            auto& boardToChannelSegmentLookup = BoardToChannelSegmentLookup();

            std::pair<int, std::string> slotAndChannelString = parseSlotChannelString(slotChannel);
            if (slotAndChannelString.first >= 0)
            {
                slot = slotAndChannelString.first;
                // instrument string could be a comma separated list, so parse it
                std::istringstream instrumentStream(instrumentString);
                std::string        instrument;
                while (std::getline(instrumentStream, instrument, ','))
                {
                    boost::trim(instrument); // trim whitespace
                    //
                    // if our instrument supports segments, it will be in the map
                    auto const& boardToChannelSegmentLookupIter = boardToChannelSegmentLookup.find(instrument);
                    if (boardToChannelSegmentLookupIter != boardToChannelSegmentLookup.end())
                    {
                        // we found our instrument in the lookup map, lookup the segment that matches our pin
                        auto const& channelSegmentLookup     = boardToChannelSegmentLookupIter->second;
                        auto        channelSegmentLookupIter = channelSegmentLookup.find(slotAndChannelString.second);
                        if (channelSegmentLookupIter != channelSegmentLookup.end())
                            segment = channelSegmentLookupIter->second;
                        break;
                    }
                }
            }
            return SlotAndSegment {.slot = slot, .segment = segment};
        }

        // Go through all of the pins of the adapterboard and fetch the resource strings for this site
        std::set<SlotAndSegment> getSlotsAndSegmentsForSite(std::shared_ptr<stgcore::ProgramData::AdapterBoard const> const& adapterBoard, int site)
        {
            std::set<SlotAndSegment> rval;
            if (!adapterBoard)
                return rval;

            for (auto pin : adapterBoard->pins)
            {
                if (pin)
                {
                    for (auto connection : pin->connections)
                    {
                        if (connection)
                        {
                            std::string instrument = connection->instrument.value_or("");
                            for (auto connectionSite : connection->sites)
                            {
                                if (connectionSite)
                                {
                                    if (connectionSite->site && *connectionSite->site == site) // if this is our site
                                    {
                                        if (connectionSite->slotChannel)
                                        {
                                            auto slotAndSegment = getSlotAndSegmentFromSlotChannelString(*connectionSite->slotChannel, instrument);
                                            if (slotAndSegment.slot >= 0) // only use this if slot is not -1
                                                rval.insert(slotAndSegment);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return rval;
        }

        std::vector<InstanceSlotsAndSegments> getSlotsAndSegmentsForInstances(std::shared_ptr<stgcore::ProgramData::AdapterBoard const> const& adapterBoard)
        {
            std::vector<InstanceSlotsAndSegments> rval;
            if (!adapterBoard->instanceMap.empty())
            {
                // iterate over instances
                size_t instanceIndex = 0;
                for (auto const& instanceMap : adapterBoard->instanceMap)
                {
                    if (instanceMap)
                    {
                        std::set<SlotAndSegment> instanceSitesAndSegmentsSet; // set of unique slot/segment combos for the instance

                        // iterate over the site ranges for this instance
                        for (auto instanceSiteRange : instanceMap->siteRanges)
                        {
                            if (instanceSiteRange)
                            {
                                std::vector<int> instanceSites;
                                instanceSites = parseSiteRange(instanceSiteRange.value());
                                // iterate over the sites
                                for (int instanceSite : instanceSites)
                                {
                                    // set the slot / segment list for this site
                                    auto siteSlotsAndSegments = getSlotsAndSegmentsForSite(adapterBoard, instanceSite);
                                    instanceSitesAndSegmentsSet.insert(siteSlotsAndSegments.begin(), siteSlotsAndSegments.end());
                                }
                            }
                        }
                        // convert the set to a vector
                        std::vector<SlotAndSegment> instanceSitesAndSegmentsVec(instanceSitesAndSegmentsSet.begin(), instanceSitesAndSegmentsSet.end());
                        InstanceSlotsAndSegments    instanceVal {.instanceIndex = instanceIndex++, .slotsAndSegments = std::move(instanceSitesAndSegmentsVec)};
                        rval.push_back(std::move(instanceVal));
                    }
                }
            }
            return rval;
        }
    }

    std::vector<InstanceSlotsAndSegments> GetSlotsAndSegmentsForAdapterBoard(std::string const& ProgramFile, std::string const& AdapterBoardName)
    {
        // Get AdapterBoard object from test program
        auto adapterBoard = getProgramAdapterBoard(ProgramFile, AdapterBoardName);
        return getSlotsAndSegmentsForInstances(adapterBoard);
    }

    InstanceAndSlotCounts GetInstanceAndSlotCounts(std::vector<InstanceSlotsAndSegments> const& instancesSlotsAndSegments)
    {
        std::set<int> uniqueSlots;

        for (auto const& slotsAndSegmentsForInstance : instancesSlotsAndSegments)
        {
            for (auto const& slotSegment : slotsAndSegmentsForInstance.slotsAndSegments)
            {
                uniqueSlots.insert(slotSegment.slot);
            }
        }
        size_t instanceCount = instancesSlotsAndSegments.size();
        size_t slotCount     = uniqueSlots.size();

        return {.instances = instanceCount, .uniqueSlots = slotCount};
    }

    PerInstanceActiveSharedSegmentData GetInstanceActiveSharedSegmentData(std::vector<InstanceSlotsAndSegments> const& instancesSlotsAndSegments, size_t instanceIndex)
    {
        auto& instanceSlotsAndSegments = instancesSlotsAndSegments.at(instanceIndex);

        PerInstanceActiveSharedSegmentData ret {};

        // For any slot seen more than once across the instances, assume it is shared as otherwise it would be illegal
        // This can certainly be done more efficiently with a bitset or similar, but shouldn't need to be
        std::map<int, std::set<size_t>> sharedSlotsData;
        for (auto& instanceSlotsAndSegments : instancesSlotsAndSegments)
        {
            for (auto& slotSegment : instanceSlotsAndSegments.slotsAndSegments)
            {
                if (slotSegment.segment == -1)
                    sharedSlotsData[slotSegment.slot].insert(instanceSlotsAndSegments.instanceIndex);
            }
        }

        for (auto& sharedSlotData : sharedSlotsData)
        {
            if (sharedSlotData.second.size() > 1)
                ret.sharedSlots.push_back(sharedSlotData.first);
        }

        for (auto& slotSegment : instanceSlotsAndSegments.slotsAndSegments)
        {
            // Skip shared slots
            if (sharedSlotsData[slotSegment.slot].size() > 1)
                continue;

            if (slotSegment.slot < 0)
                continue;

            // if segment is -1, the board does not support segmentation and goes in the
            // ACTIVE SLOTS, if segment is >= 0 it goes into ACTIVE SEGMENTS
            if (slotSegment.segment < 0)
                ret.activeSlots.push_back(slotSegment.slot);
            else
                ret.slotSegments.push_back({.slot = slotSegment.slot, .segment = slotSegment.segment});
        }

        return ret;
    }

    namespace {
        PerInstanceActiveSharedSegmentData & globalData()
        {
            static PerInstanceActiveSharedSegmentData instance {};
            return instance;
        }
    }

    void SetGlobalInstanceActiveSharedSegmentData(PerInstanceActiveSharedSegmentData && data)
    {
        globalData() = std::move(data);
    }

    PerInstanceActiveSharedSegmentData const& GetGlobalInstanceActiveSharedSegmentData()
    {
        return globalData();
    }
}

namespace {
    const std::map<std::string_view, std::map<std::string_view, int>>& BoardToChannelSegmentLookup()
    {
        static std::map<std::string_view, std::map<std::string_view, int>> data {
            {{"GX1", {
                         {"DP_0", 1},  // GX1 1 segment
                         {"DP_1", 1},  // GX1 1 segment
                         {"DP_2", 1},  // GX1 1 segment
                         {"DP_3", 1},  // GX1 1 segment
                         {"DP_4", 1},  // GX1 1 segment
                         {"DP_5", 1},  // GX1 1 segment
                         {"DP_6", 1},  // GX1 1 segment
                         {"DP_7", 1},  // GX1 1 segment
                         {"DP_8", 1},  // GX1 1 segment
                         {"DP_9", 1},  // GX1 1 segment
                         {"DP_10", 1}, // GX1 1 segment
                         {"DP_11", 1}, // GX1 1 segment
                         {"DP_12", 1}, // GX1 1 segment
                         {"DP_13", 1}, // GX1 1 segment
                         {"DP_14", 1}, // GX1 1 segment
                         {"DP_15", 1}, // GX1 1 segment
                         {"DP_16", 1}, // GX1 1 segment
                         {"DP_17", 1}, // GX1 1 segment
                         {"DP_18", 1}, // GX1 1 segment
                         {"DP_19", 1}, // GX1 1 segment
                         {"DP_20", 1}, // GX1 1 segment
                         {"DP_21", 1}, // GX1 1 segment
                         {"DP_22", 1}, // GX1 1 segment
                         {"DP_23", 1}, // GX1 1 segment
                         {"DP_24", 1}, // GX1 1 segment
                         {"DP_25", 1}, // GX1 1 segment
                         {"DP_26", 1}, // GX1 1 segment
                         {"DP_27", 1}, // GX1 1 segment
                         {"DP_28", 1}, // GX1 1 segment
                         {"DP_29", 1}, // GX1 1 segment
                         {"DP_30", 1}, // GX1 1 segment
                         {"DP_31", 1}, // GX1 1 segment
                         {"DP_32", 1}, // GX1 1 segment
                         {"DP_33", 1}, // GX1 1 segment
                         {"DP_34", 1}, // GX1 1 segment
                         {"DP_35", 1}, // GX1 1 segment
                         {"DP_36", 1}, // GX1 1 segment
                         {"DP_37", 1}, // GX1 1 segment
                         {"DP_38", 1}, // GX1 1 segment
                         {"DP_39", 1}, // GX1 1 segment
                         {"DP_40", 1}, // GX1 1 segment
                         {"DP_41", 1}, // GX1 1 segment
                         {"DP_42", 1}, // GX1 1 segment
                         {"DP_43", 1}, // GX1 1 segment
                         {"DP_44", 1}, // GX1 1 segment
                         {"DP_45", 1}, // GX1 1 segment
                         {"DP_46", 1}, // GX1 1 segment
                         {"DP_47", 1}, // GX1 1 segment
                         {"DP_48", 1}, // GX1 1 segment
                         {"DP_49", 1}, // GX1 1 segment
                         {"DP_50", 1}, // GX1 1 segment
                         {"DP_51", 1}, // GX1 1 segment
                         {"DP_52", 1}, // GX1 1 segment
                         {"DP_53", 1}, // GX1 1 segment
                         {"DP_54", 1}, // GX1 1 segment
                         {"DP_55", 1}, // GX1 1 segment
                         {"DP_56", 1}, // GX1 1 segment
                         {"DP_57", 1}, // GX1 1 segment
                         {"DP_58", 1}, // GX1 1 segment
                         {"DP_59", 1}, // GX1 1 segment
                         {"DP_60", 1}, // GX1 1 segment
                         {"DP_61", 1}, // GX1 1 segment
                         {"DP_62", 1}, // GX1 1 segment
                         {"DP_63", 1}, // GX1 1 segment

                         {"DP_64", 2},  // GX1 2 segments
                         {"DP_65", 2},  // GX1 2 segments
                         {"DP_66", 2},  // GX1 2 segments
                         {"DP_67", 2},  // GX1 2 segments
                         {"DP_68", 2},  // GX1 2 segments
                         {"DP_69", 2},  // GX1 2 segments
                         {"DP_70", 2},  // GX1 2 segments
                         {"DP_71", 2},  // GX1 2 segments
                         {"DP_72", 2},  // GX1 2 segments
                         {"DP_73", 2},  // GX1 2 segments
                         {"DP_74", 2},  // GX1 2 segments
                         {"DP_75", 2},  // GX1 2 segments
                         {"DP_76", 2},  // GX1 2 segments
                         {"DP_77", 2},  // GX1 2 segments
                         {"DP_78", 2},  // GX1 2 segments
                         {"DP_79", 2},  // GX1 2 segments
                         {"DP_80", 2},  // GX1 2 segments
                         {"DP_81", 2},  // GX1 2 segments
                         {"DP_82", 2},  // GX1 2 segments
                         {"DP_83", 2},  // GX1 2 segments
                         {"DP_84", 2},  // GX1 2 segments
                         {"DP_85", 2},  // GX1 2 segments
                         {"DP_86", 2},  // GX1 2 segments
                         {"DP_87", 2},  // GX1 2 segments
                         {"DP_88", 2},  // GX1 2 segments
                         {"DP_89", 2},  // GX1 2 segments
                         {"DP_90", 2},  // GX1 2 segments
                         {"DP_91", 2},  // GX1 2 segments
                         {"DP_92", 2},  // GX1 2 segments
                         {"DP_93", 2},  // GX1 2 segments
                         {"DP_94", 2},  // GX1 2 segments
                         {"DP_95", 2},  // GX1 2 segments
                         {"DP_96", 2},  // GX1 2 segments
                         {"DP_97", 2},  // GX1 2 segments
                         {"DP_98", 2},  // GX1 2 segments
                         {"DP_99", 2},  // GX1 2 segments
                         {"DP_100", 2}, // GX1 2 segments
                         {"DP_101", 2}, // GX1 2 segments
                         {"DP_102", 2}, // GX1 2 segments
                         {"DP_103", 2}, // GX1 2 segments
                         {"DP_104", 2}, // GX1 2 segments
                         {"DP_105", 2}, // GX1 2 segments
                         {"DP_106", 2}, // GX1 2 segments
                         {"DP_107", 2}, // GX1 2 segments
                         {"DP_108", 2}, // GX1 2 segments
                         {"DP_109", 2}, // GX1 2 segments
                         {"DP_110", 2}, // GX1 2 segments
                         {"DP_111", 2}, // GX1 2 segments
                         {"DP_112", 2}, // GX1 2 segments
                         {"DP_113", 2}, // GX1 2 segments
                         {"DP_114", 2}, // GX1 2 segments
                         {"DP_115", 2}, // GX1 2 segments
                         {"DP_116", 2}, // GX1 2 segments
                         {"DP_117", 2}, // GX1 2 segments
                         {"DP_118", 2}, // GX1 2 segments
                         {"DP_119", 2}, // GX1 2 segments
                         {"DP_120", 2}, // GX1 2 segments
                         {"DP_121", 2}, // GX1 2 segments
                         {"DP_122", 2}, // GX1 2 segments
                         {"DP_123", 2}, // GX1 2 segments
                         {"DP_124", 2}, // GX1 2 segments
                         {"DP_125", 2}, // GX1 2 segments
                         {"DP_126", 2}, // GX1 2 segments
                         {"DP_127", 2}, // GX1 2 segments

                         {"DP_128", 3},
                         {"DP_129", 3}, // GX1 3 segments
                         {"DP_130", 3}, // GX1 3 segments
                         {"DP_131", 3}, // GX1 3 segments
                         {"DP_132", 3}, // GX1 3 segments
                         {"DP_133", 3}, // GX1 3 segments
                         {"DP_134", 3}, // GX1 3 segments
                         {"DP_135", 3}, // GX1 3 segments
                         {"DP_136", 3}, // GX1 3 segments
                         {"DP_137", 3}, // GX1 3 segments
                         {"DP_138", 3}, // GX1 3 segments
                         {"DP_139", 3}, // GX1 3 segments
                         {"DP_140", 3}, // GX1 3 segments
                         {"DP_141", 3}, // GX1 3 segments
                         {"DP_142", 3}, // GX1 3 segments
                         {"DP_143", 3}, // GX1 3 segments
                         {"DP_144", 3}, // GX1 3 segments
                         {"DP_145", 3}, // GX1 3 segments
                         {"DP_146", 3}, // GX1 3 segments
                         {"DP_147", 3}, // GX1 3 segments
                         {"DP_148", 3}, // GX1 3 segments
                         {"DP_149", 3}, // GX1 3 segments
                         {"DP_150", 3}, // GX1 3 segments
                         {"DP_151", 3}, // GX1 3 segments
                         {"DP_152", 3}, // GX1 3 segments
                         {"DP_153", 3}, // GX1 3 segments
                         {"DP_154", 3}, // GX1 3 segments
                         {"DP_155", 3}, // GX1 3 segments
                         {"DP_156", 3}, // GX1 3 segments
                         {"DP_157", 3}, // GX1 3 segments
                         {"DP_158", 3}, // GX1 3 segments
                         {"DP_159", 3}, // GX1 3 segments
                         {"DP_160", 3}, // GX1 3 segments
                         {"DP_161", 3}, // GX1 3 segments
                         {"DP_162", 3}, // GX1 3 segments
                         {"DP_163", 3}, // GX1 3 segments
                         {"DP_164", 3}, // GX1 3 segments
                         {"DP_165", 3}, // GX1 3 segments
                         {"DP_166", 3}, // GX1 3 segments
                         {"DP_167", 3}, // GX1 3 segments
                         {"DP_168", 3}, // GX1 3 segments
                         {"DP_169", 3}, // GX1 3 segments
                         {"DP_170", 3}, // GX1 3 segments
                         {"DP_171", 3}, // GX1 3 segments
                         {"DP_172", 3}, // GX1 3 segments
                         {"DP_173", 3}, // GX1 3 segments
                         {"DP_174", 3}, // GX1 3 segments
                         {"DP_175", 3}, // GX1 3 segments
                         {"DP_176", 3}, // GX1 3 segments
                         {"DP_177", 3}, // GX1 3 segments
                         {"DP_178", 3}, // GX1 3 segments
                         {"DP_179", 3}, // GX1 3 segments
                         {"DP_180", 3}, // GX1 3 segments
                         {"DP_181", 3}, // GX1 3 segments
                         {"DP_182", 3}, // GX1 3 segments
                         {"DP_183", 3}, // GX1 3 segments
                         {"DP_184", 3}, // GX1 3 segments
                         {"DP_185", 3}, // GX1 3 segments
                         {"DP_186", 3}, // GX1 3 segments
                         {"DP_187", 3}, // GX1 3 segments
                         {"DP_188", 3}, // GX1 3 segments
                         {"DP_189", 3}, // GX1 3 segments
                         {"DP_190", 3}, // GX1 3 segments
                         {"DP_191", 3}, // GX1 3 segments
                     }},
             {"PMVIx", {
                           {"VI_1", 1},  // PMVIx 1 segment
                           {"VI_2", 1},  // PMVIx 1 segment
                           {"VI_3", 1},  // PMVIx 1 segment
                           {"VI_4", 1},  // PMVIx 1 segment
                           {"VI_5", 1},  // PMVIx 1 segment
                           {"VI_6", 1},  // PMVIx 1 segment
                           {"VI_7", 1},  // PMVIx 1 segment
                           {"VI_8", 1},  // PMVIx 1 segment
                           {"VI_9", 1},  // PMVIx 1 segment
                           {"VI_10", 1}, // PMVIx 1 segment
                           {"VI_11", 1}, // PMVIx 1 segment
                           {"VI_12", 1}, // PMVIx 1 segment
                           {"VI_13", 1}, // PMVIx 1 segment
                           {"VI_14", 1}, // PMVIx 1 segment
                           {"VI_15", 1}, // PMVIx 1 segment
                           {"VI_16", 1}, // PMVIx 1 segment
                           {"VI_17", 1}, // PMVIx 1 segment
                           {"VI_18", 1}, // PMVIx 1 segment
                           {"VI_19", 1}, // PMVIx 1 segment
                           {"VI_20", 1}, // PMVIx 1 segment
                           {"VI_21", 1}, // PMVIx 1 segment
                           {"VI_22", 1}, // PMVIx 1 segment
                           {"VI_23", 1}, // PMVIx 1 segment
                           {"VI_24", 1}, // PMVIx 1 segment
                           {"VI_25", 1}, // PMVIx 1 segment
                           {"VI_26", 1}, // PMVIx 1 segment
                           {"VI_27", 1}, // PMVIx 1 segment
                           {"VI_28", 1}, // PMVIx 1 segment
                           {"VI_29", 1}, // PMVIx 1 segment
                           {"VI_30", 1}, // PMVIx 1 segment
                           {"VI_31", 1}, // PMVIx 1 segment
                           {"VI_32", 1}, // PMVIx 1 segment
                           {"VI_33", 1}, // PMVIx 1 segment
                           {"VI_34", 1}, // PMVIx 1 segment
                           {"VI_35", 1}, // PMVIx 1 segment
                           {"VI_36", 1}, // PMVIx 1 segment
                           {"VI_37", 2}, // PMVIx 2 segments
                           {"VI_38", 2}, // PMVIx 2 segments
                           {"VI_39", 2}, // PMVIx 2 segments
                           {"VI_40", 2}, // PMVIx 2 segments
                           {"VI_41", 2}, // PMVIx 2 segments
                           {"VI_42", 2}, // PMVIx 2 segments
                           {"VI_43", 2}, // PMVIx 2 segments
                           {"VI_44", 2}, // PMVIx 2 segments
                           {"VI_45", 2}, // PMVIx 2 segments
                           {"VI_46", 2}, // PMVIx 2 segments
                           {"VI_47", 2}, // PMVIx 2 segments
                           {"VI_48", 2}, // PMVIx 2 segments
                           {"VI_49", 2}, // PMVIx 2 segments
                           {"VI_50", 2}, // PMVIx 2 segments
                           {"VI_51", 2}, // PMVIx 2 segments
                           {"VI_52", 2}, // PMVIx 2 segments
                           {"VI_53", 2}, // PMVIx 2 segments
                           {"VI_54", 2}, // PMVIx 2 segments
                           {"VI_55", 2}, // PMVIx 2 segments
                           {"VI_56", 2}, // PMVIx 2 segments
                           {"VI_57", 2}, // PMVIx 2 segments
                           {"VI_58", 2}, // PMVIx 2 segments
                           {"VI_59", 2}, // PMVIx 2 segments
                           {"VI_60", 2}, // PMVIx 2 segments
                           {"VI_61", 2}, // PMVIx 2 segments
                           {"VI_62", 2}, // PMVIx 2 segments
                           {"VI_63", 2}, // PMVIx 2 segments
                           {"VI_64", 2}, // PMVIx 2 segments
                           {"VI_65", 2}, // PMVIx 2 segments
                           {"VI_66", 2}, // PMVIx 2 segments
                           {"VI_67", 2}, // PMVIx 2 segments
                           {"VI_68", 2}, // PMVIx 2 segments
                           {"VI_69", 2}, // PMVIx 2 segments
                           {"VI_70", 2}, // PMVIx 2 segments
                           {"VI_71", 2}, // PMVIx 2 segments
                           {"VI_72", 2}, // PMVIx 2 segments
                       }},
             {"PMVIxCBIT", {
                               {"CBIT_1", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_2", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_3", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_4", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_5", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_6", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_7", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_8", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_9", 1},  // PMVIxCBIT 1 segment
                               {"CBIT_10", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_11", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_12", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_13", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_14", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_15", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_16", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_17", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_18", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_19", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_20", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_21", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_22", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_23", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_24", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_25", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_26", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_27", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_28", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_29", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_30", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_31", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_32", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_33", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_34", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_35", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_36", 1}, // PMVIxCBIT 1 segment
                               {"CBIT_37", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_38", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_39", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_40", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_41", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_42", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_43", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_44", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_45", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_46", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_47", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_48", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_49", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_50", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_51", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_52", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_53", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_54", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_55", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_56", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_57", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_58", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_59", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_60", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_61", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_62", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_63", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_64", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_65", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_66", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_67", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_68", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_69", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_70", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_71", 2}, // PMVIxCBIT 2 segments
                               {"CBIT_72", 2}, // PMVIxCBIT 2 segments
                           }},
            {"VI100", {
                            {"VI_1_A", 1},  // VI100 1 segment
                            {"VI_1_B", 1},  // VI100 1 segment
                            {"VI_2_A", 1},  // VI100 1 segment
                            {"VI_2_B", 1},  // VI100 1 segment
                            {"VI_3_A", 1},  // VI100 1 segment
                            {"VI_3_B", 1},  // VI100 1 segment
                            {"VI_4_A", 1},  // VI100 1 segment
                            {"VI_4_B", 1},  // VI100 1 segment
                            {"VI_5_A", 1},  // VI100 1 segment
                            {"VI_5_B", 1},  // VI100 1 segment
                            {"VI_6_A", 1},  // VI100 1 segment
                            {"VI_6_B", 1},  // VI100 1 segment
                            {"VI_7_A", 1},  // VI100 1 segment
                            {"VI_7_B", 1},  // VI100 1 segment
                            {"VI_8_A", 1},  // VI100 1 segment
                            {"VI_8_B", 1},  // VI100 1 segment
                            {"VI_9_A", 1},  // VI100 1 segment
                            {"VI_9_B", 1},  // VI100 1 segment
                            {"VI_10_A", 1}, // VI100 1 segment
                            {"VI_10_B", 1}, // VI100 1 segment
                            {"VI_11_A", 1}, // VI100 1 segment
                            {"VI_11_B", 1}, // VI100 1 segment
                            {"VI_12_A", 1}, // VI100 1 segment
                            {"VI_12_B", 1}, // VI100 1 segment
                            {"VI_13_A", 1}, // VI100 1 segment
                            {"VI_13_B", 1}, // VI100 1 segment
                            {"VI_14_A", 1}, // VI100 1 segment
                            {"VI_14_B", 1}, // VI100 1 segment
                            {"VI_15_A", 1}, // VI100 1 segment
                            {"VI_15_B", 1}, // VI100 1 segment
                            {"VI_16_A", 1}, // VI100 1 segment
                            {"VI_16_B", 1}, // VI100 1 segment
    
                            {"VI_17_A", 2}, // VI100 2 segment
                            {"VI_17_B", 2}, // VI100 2 segment
                            {"VI_18_A", 2}, // VI100 2 segment
                            {"VI_18_B", 2}, // VI100 2 segment
                            {"VI_19_A", 2}, // VI100 2 segment
                            {"VI_19_B", 2}, // VI100 2 segment
                            {"VI_20_A", 2}, // VI100 2 segment
                            {"VI_20_B", 2}, // VI100 2 segment
                            {"VI_21_A", 2}, // VI100 2 segment
                            {"VI_21_B", 2}, // VI100 2 segment
                            {"VI_22_A", 2}, // VI100 2 segment
                            {"VI_22_B", 2}, // VI100 2 segment
                            {"VI_23_A", 2}, // VI100 2 segment
                            {"VI_23_B", 2}, // VI100 2 segment
                            {"VI_24_A", 2}, // VI100 2 segment
                            {"VI_24_B", 2}, // VI100 2 segment
                            {"VI_25_A", 2}, // VI100 2 segment
                            {"VI_25_B", 2}, // VI100 2 segment
                            {"VI_26_A", 2}, // VI100 2 segment
                            {"VI_26_B", 2}, // VI100 2 segment
                            {"VI_27_A", 2}, // VI100 2 segment
                            {"VI_27_B", 2}, // VI100 2 segment
                            {"VI_28_A", 2}, // VI100 2 segment
                            {"VI_28_B", 2}, // VI100 2 segment
                            {"VI_29_A", 2}, // VI100 2 segment
                            {"VI_29_B", 2}, // VI100 2 segment
                            {"VI_30_A", 2}, // VI100 2 segment
                            {"VI_30_B", 2}, // VI100 2 segment
                            {"VI_31_A", 2}, // VI100 2 segment
                            {"VI_31_B", 2}, // VI100 2 segment
                            {"VI_32_A", 2}, // VI100 2 segment
                            {"VI_32_B", 2}  // VI100 2 segment
            }}
        }};
        return data;
    }
}