////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation   2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter (preiter)
// Module:      DASyntaxMode.h
// Created:     Thu Jan 6, 2011
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              1/27/10         Initial implementation, preiter_UOX_132945
//______________________________________________________________________________
//
// These classes hold syntax mode data.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/include/DASyntaxMode.h
//
////////////////////////////////////////////////////////////////////////////////

#ifndef DASYNTAXMODE_H
#define DASYNTAXMODE_H

#include <UnisonGlobals.h>
#include <UnisonVars.h>
#include <VarSupport.h>
#include <map>
#include <sstream>
#include <stdexcept>
#include <cosmlib/thread_support/Mutex.h>

// Support a hdr_handle of any size (aligned by 4 bytes) for serialization
struct HDR_Holder
{
    HDR_Holder() : HD(UTL::UTL_HDVOID)
    {
    }

    HDR_Holder(const UTL::hdr_handle & ot) : HD(ot)
    {
    }

    HDR_Holder & operator=(const HDR_Holder & ot)
    {
        HD = ot.HD;
        return *this;
    }

    HDR_Holder & operator=(const UTL::hdr_handle & ot)
    {
        HD = ot;
        return *this;
    }

    operator UTL::hdr_handle () const
    {
        return HD;
    }

    operator bool () const
    {
        for(size_t it = 0; it < size; ++it)
            if (ARR[it] != 0)
                return true;
        return false;
        
    }

    static const size_t size = sizeof(UTL::hdr_handle)/4;
    union
    {
        UTL::hdr_handle HD;
        int ARR[size];
    };

    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        for(size_t it = 0; it < size; ++it)
            ar & ARR[it];
    }
};

inline std::ostream & operator<<(std::ostream & strm, const HDR_Holder & hd)
{
    strm << "HD(";
    for(size_t it = 0; it < HDR_Holder::size; ++it)
    {
        if (it > 0)
            strm << ",";
        strm << hd.ARR[it];
    }
    strm << ")";
    return strm;
}

#include <utl_DataPlotSerialize.h>
#include <utl_PlotWSSerialize.h>
//
// All accessors to these classes are contained within the header so that both
// utlrt and TestTool have access to them.

class SyntaxModeEntry
{
private:
    UTL::BasicVar value;
    HDR_Holder hd;
    std::string file;
    int line;
    
public:
    SyntaxModeEntry() : hd() {};
    SyntaxModeEntry (std::string file_arg, int line_arg) : 
        file(file_arg), line(line_arg), hd() {}
    void SetValue (UTL::BasicVar value_arg) { 
        value = value_arg;
        hd = GetHdr(); 
    }
    UTL::BasicVar GetValue() const { return value; }
    UTL::hdr_handle GetHdr() const {
        if (value.Valid())
            return reinterpret_cast<const UTL::hdr_handle&>(value);
        return hd;
    }
    //
    // this will be used to determine if the two entries are the same, other than the data
    bool operator== (SyntaxModeEntry &other) const { return (file == other.file && line == other.line); };
    bool operator!= (SyntaxModeEntry &other) const { return (!operator==(other)); };

    std::string GetKey() const
    {
        std::ostringstream keyStream;
        keyStream << file << "::" << line;
        return keyStream.str();
    }
    //
    // serialize the entry, we are purposely not sending the BasicVar contents,
    // only the header handle
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & hd;
        ar & file;
        ar & line;
    }
};

class SyntaxModeRegistry
{
private:
    LTXC::Cosmos::Mutex data_mutex;      // practice thread safety!
    version_type transactionCount;
    std::vector<utl_DataPlotSerializeData> plots;
    std::vector<utl_PlotWSSerializeData> workspaces;
    int workspaceTabHandle;
    version_type workspaceTabHandleVersion;
    version_type sumOfTransactions;
public:
    SyntaxModeRegistry() : transactionCount(0), sumOfTransactions(0), plots(), workspaces(),workspaceTabHandle(-1), workspaceTabHandleVersion(0) {}
    SyntaxModeRegistry(SyntaxModeRegistry &other) { operator=(other); }
    SyntaxModeRegistry &operator= (SyntaxModeRegistry &other)
    {
        LTXC::Cosmos::Mutex::Lock Lock(other.data_mutex);
        plots = other.plots;
        workspaces = other.workspaces;
        transactionCount = other.transactionCount;
        sumOfTransactions = other.sumOfTransactions;
        workspaceTabHandle = other.workspaceTabHandle;
        workspaceTabHandleVersion = other.workspaceTabHandleVersion;
        return *this;
    }

    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
        ar & transactionCount;
        ar & plots;
        ar & workspaces;
        ar & workspaceTabHandle;
        ar & workspaceTabHandleVersion;
    }

    int GetWorkspaceTabHandle() const
    {
         return workspaceTabHandle;
    }

    version_type GetWorkspaceTabHandleVersion() const
    {
         return workspaceTabHandleVersion;
    }

    version_type GetTransactionCount() const
    {
        return transactionCount;
    }

    std::vector<utl_DataPlotSerializeData> Plots() const
    {
        return plots;
    }

    std::vector<utl_PlotWSSerializeData> Workspaces() const
    {
        return workspaces;
    }

    bool HasWorkspace (int workspace_handle) const
    {
        for (std::vector<utl_PlotWSSerializeData>::const_iterator workspaceIter = workspaces.begin(); workspaceIter != workspaces.end(); workspaceIter++)
            if (workspaceIter->handle == workspace_handle)
                return true;
            return false;
    }

    bool HasPlot (int plot_handle) const
    {
        for (std::vector<utl_DataPlotSerializeData>::const_iterator plotIter = plots.begin(); plotIter != plots.end(); plotIter++)
            if (plotIter->handle == plot_handle)
                return true;
            return false;
    }

    void Update()
    {
        LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
        version_type sum_of_tc = 0;

        // Plots
        {
            plots.clear();
    
            utl_DataPlot::finder_map_type & mp = utl_DataPlot::FinderPlots();
            utl_DataPlot::finder_map_type::iterator it = mp.begin(), end = mp.end();
    
            plots.reserve(mp.size());
    
            for(size_t pos = 0; it != end; ++it, ++pos)
            {
                utl_StdHdr & hd = CommonGeneric::GetStdHdr(it->second);
                utl_DataPlot * ptr = static_cast<utl_DataPlot*>(hd.LO.Ptr);
                if (ptr && ptr->ShowInFinder())
                {
                    plots.push_back((*it).second);
                    sum_of_tc += plots[pos].version;
                }
            }
        }

        // Workspaces
        {
            workspaces.clear();
    
            utl_BasePlotHolder::finder_map_type & mp = utl_BasePlotHolder::FinderWorkspaces();
            utl_BasePlotHolder::finder_map_type::iterator it = mp.begin(), end = mp.end();
    
            workspaces.reserve(mp.size());
    
            for(size_t pos = 0; it != end; ++it, ++pos)
            {
                workspaces.push_back((*it).second);
                sum_of_tc += workspaces[pos].version;
            }
        }

        workspaceTabHandle = utl_BasePlotHolder::GetWorkspaceTabHandle();
        if ((sum_of_tc != sumOfTransactions) || (workspaceTabHandleVersion != utl_BasePlotHolder::GetWorkspaceTabHandleVersion()))
        {
            transactionCount++;
            sumOfTransactions = sum_of_tc;
        }
        workspaceTabHandleVersion = utl_BasePlotHolder::GetWorkspaceTabHandleVersion();
    }
};

extern SyntaxModeRegistry *DASyntaxModeRegistry; // global pointer to data structure defined in DASyntaxMode.cpp
#endif
