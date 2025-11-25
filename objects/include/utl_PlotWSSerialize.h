#pragma once
#include "utl_PlotWS.h"
#include "utl_DataPlotSerialize.h"

class utl_PlotWSSerializeData
{
public:
    utl_PlotWSSerializeData() :
        handle(-1), version(0),
        tabName(),locked(true),lockedPlots(),unlockedPlots()
    {
    }

    utl_PlotWSSerializeData(const utl_BasePlotHolder & ot) :
        handle(-1),version(0),
        tabName(),locked(true),lockedPlots(),unlockedPlots()
    {
        operator=(ot);
    }

    utl_PlotWSSerializeData(const UTL::PlotWS & ot) :
        handle(-1), version(0),
        tabName(),locked(true),lockedPlots(),unlockedPlots()
    {
        const utl_StdHdr & hd = CommonGeneric::GetStdHdr(ot);
        const utl_BasePlotHolder * ptr = CommonGeneric::GetLOPtr<const utl_BasePlotHolder>(ot);
        if (hd.LO.Type == UTL::OBJ_PLOTWS && ptr)
            operator=(*ptr);
    }

    utl_PlotWSSerializeData & operator=(const utl_BasePlotHolder & ot)
    {
        handle = ot.handle;
        version = ot._version;
        locked = ot.Locked();
        tabName = ot.tabName;
        if (locked)
        {
            const utl_LockedPlotWS * ptr = ot.locked_data();
            if (ptr)
            {
                const utl_LockedPlotWS::vec_type & plots = ptr->data;
                lockedPlots.resize(plots.size());
                std::copy(plots.begin(),plots.end(),lockedPlots.begin());
            }
        }
        else
        {
            const utl_UnlockedPlotWS * ptr = ot.unlocked_data();
            if (ptr)
            {
                std::bitset<utl_BasePlotWS::CAPACITY> valid = ptr->valid;
                const utl_UnlockedPlotWS::vec_type & plots = ptr->data;
                unlockedPlots.resize(plots.size());
                std::copy(plots.begin(),plots.end(),unlockedPlots.begin());

                std::vector<UnlockedDataPlotStruct>::iterator it = unlockedPlots.begin(), end = unlockedPlots.end();
                for(size_t pos = 0; it != end; ++it, ++pos)
                    (*it).valid = valid.test(pos);
            }
        }
        return *this;
    }

    template<class Archive>
    void serialize(Archive & ar, const unsigned int)
    {
        ar & handle;
        ar & version;
        ar & tabName;
        ar & locked;
        if (locked)
            ar & lockedPlots;
        else
            ar & unlockedPlots;
    }

    // Data

    struct LockedDataPlotStruct
    {
        LockedDataPlotStruct() : plot(), rect() {}
        LockedDataPlotStruct(const utl_LockedPlotWS::GridData & ot) :
            plot(ot.plot), rect(ot.rect)
        {
        }

        utl_DataPlotSerializeData plot;
        utl_LockedPlotWS::Rectangle rect;

        template<class Archive>
        void serialize(Archive & ar, const unsigned int)
        {
            ar & plot;
            ar & rect;
        }
    };

    struct UnlockedDataPlotStruct
    {
        UnlockedDataPlotStruct() : plot(), valid(false) {}
        UnlockedDataPlotStruct(const UTL::DataPlot & ot) : plot(ot), valid(false) {}

        utl_DataPlotSerializeData plot;
        bool valid;

        template<class Archive>
        void serialize(Archive & ar, const unsigned int)
        {
            ar & valid;
            if (valid)
                ar & plot;
        }
    };
    bool HasPlot (int plot_handle) const
    {
        if (locked)
        {
            for (std::vector<LockedDataPlotStruct>::const_iterator lockedPlotsIter = lockedPlots.begin(); lockedPlotsIter != lockedPlots.end(); lockedPlotsIter++)
                if (plot_handle == lockedPlotsIter->plot.handle)
                    return true;
        }
        else
        {
            for (std::vector<UnlockedDataPlotStruct>::const_iterator unlockedPlotsIter = unlockedPlots.begin(); unlockedPlotsIter != unlockedPlots.end(); unlockedPlotsIter++)
                if (unlockedPlotsIter->valid)
                    if (plot_handle == unlockedPlotsIter->plot.handle)
                        return true;
        }
        return false;
    }

    version_type version;
    int handle;
    std::string tabName;
    std::vector<LockedDataPlotStruct> lockedPlots;
    std::vector<UnlockedDataPlotStruct> unlockedPlots;
    bool locked;
};

