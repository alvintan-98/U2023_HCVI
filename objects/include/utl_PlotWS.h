#pragma once
#include "utl_DataPlot.h"
#include "include/user/UnisonVars.h"

class utl_BasePlotWS
{
public:
    typedef utl_DataPlot::Rectangle Rectangle;

    static const size_t CAPACITY = 9;
    const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_PLOTWS;

    utl_BasePlotWS(int Handle) : handle(Handle) {}

    virtual ~utl_BasePlotWS()
    {
    }

    virtual utl_BasePlotWS &operator = (const utl_BasePlotWS &ot) = 0;

    // Virtual Methods

    virtual int GetNumPlots() const = 0;
    virtual void GetPlot(UTL::DataPlot & ret, int index) const = 0;
    virtual UTL::DataPlot & GetPlotRef(int index) = 0;
    virtual Rectangle GetPlotRect(int index) const
    {
        return Rectangle();
    }
    virtual void SetPlotRect(int index, const Rectangle & rect) {}

    virtual void ClearWorkspace() = 0;

    virtual int AddPlot(const UTL::DataPlot &)
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace is not unlocked.");
        return 0;
    }

    virtual int AddPlot(const UTL::DataPlot &, int)
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace is not unlocked.");
        return 0;
    }

    virtual int SetPlot(const UTL::DataPlot &, int, int, int, int)
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace is not locked.");
        return 0;
    }

    virtual int GetPlotIndex(int,int) const
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace is not locked.");
        return 0;
    }

    virtual void GetPlotAtLocation(int, int &, int &, int &, int &) const
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace is not locked.");
    }

    virtual version_type GetPlotVersion(int index) const = 0;

    virtual bool ValidPlot(int index) const
    {
        return true;
    }

    virtual void SetPlotValid(int index, bool valid)
    {
    }

    virtual void RemovePlot(int handle)
    {
    }
protected:
    int handle;
};

class utl_PlotWSSerializeData;

class utl_LockedPlotWS : public utl_BasePlotWS
{
private:
    friend class utl_PlotWSSerializeData;

public:
    typedef utl_DataPlot::Rectangle Rectangle;
    typedef utl_DataPlot::Point Point;

    struct GridData
    {
        UTL::DataPlot plot;
        Rectangle rect;
    };
    typedef std::vector<GridData> vec_type;

public:
    const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_PLOTWS;
    utl_LockedPlotWS(int Handle) : utl_BasePlotWS(Handle), data()
    {
        data.reserve(CAPACITY);
    }
    virtual ~utl_LockedPlotWS()
    {
        ChangePlotReferences(true);
    }
    virtual utl_BasePlotWS &operator = (const utl_BasePlotWS &ot)
    {
        const utl_LockedPlotWS * optr = dynamic_cast<const utl_LockedPlotWS *>(&ot);
        if (optr && this != optr)
            return *this = *optr;
        return *this;
    }
    utl_LockedPlotWS &operator = (const utl_LockedPlotWS &ot)
    {
        ChangePlotReferences(true);
        data.clear();
        data = ot.data;
        ChangePlotReferences(false);
        return *this;
    }

    void ChangePlotReferences(bool remove)
    {
        vec_type::iterator it = data.begin(), end = data.end();
        for(; it != end; ++it)
        {
            GridData & data = *it;
            utl_ObjHdr &hd = CommonGeneric::GetStdHdr(data.plot);
            utl_DataPlot * ptr = dynamic_cast<utl_DataPlot*>(hd.LO.Ptr);
            if (ptr)
            {
                if (remove)
                    ptr->DelWorkspaceRef(handle);
                else
                    ptr->AddWorkspaceRef(handle);
            }
        }
    }

    // Methods

    virtual int SetPlot(const UTL::DataPlot & plot, int x, int y, int width, int height)
    {
        Rectangle rect = { x, y, x + width, y + height };

        vec_type::iterator it = data.begin(), end = data.end();

        bool valid = true;
        for(; it != end; ++it)
        {
            if ((*it).rect.intersects(rect))
            {
                valid = false;
                break;
            }
        }

        if (!valid)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DataPlots must not intersect except at the borders");
            return -1;
        }

        GridData gdata = {plot, rect};
        data.push_back(gdata);

        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(gdata.plot);
        utl_DataPlot * ptr = dynamic_cast<utl_DataPlot*>(hd.LO.Ptr);

        if (ptr)
            ptr->AddWorkspaceRef(handle);

        return data.size() - 1;
    }

    virtual int GetPlotIndex(int x, int y)
    {
        Point pt = { x, y };

        vec_type::reverse_iterator it = data.rbegin(), end = data.rend();

        //bool valid = true;
        for(int pos = data.size() - 1; it != end; ++it, --pos)
        {
            if ((*it).rect.intersects(pt))
                return pos;
        }

        return -1;
    }

    virtual int GetNumPlots() const
    {
        return data.size();
    }

    virtual void GetPlot(UTL::DataPlot & ret, int index) const
    {
        if (index >= 0 && index < data.size())
            ret = data[index].plot;
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
    }

    virtual UTL::DataPlot & GetPlotRef(int index)
    {
        if (index >= 0 && index < data.size())
            return data[index].plot;

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
        static UTL::DataPlot invalidPlot((const UTL::DataPlot&)UTL::UTL_VOID);
        invalidPlot = UTL::UTL_VOID;
        return invalidPlot;
    }

    virtual Rectangle GetPlotRect(int index) const
    {
        if (index >= 0 && index < data.size())
            return data[index].rect;
        else
            throw std::exception();
    }

    virtual void SetPlotRect(int index, const Rectangle & rect)
    {
        if (index >= 0 && index < data.size())
            data[index].rect = rect;
    }

    virtual void ClearWorkspace()
    {
        ChangePlotReferences(true);
        data.clear();
    }

    virtual void GetPlotAtLocation(int index, int & x, int & y, int & w, int & h) const
    {
        if (index >= 0 && index < data.size())
        {
            const Rectangle & rec = data[index].rect;
            x = rec.p1.x;
            y = rec.p1.y;
            w = rec.p2.x - rec.p1.x;
            h = rec.p2.y - rec.p1.y;
        }
    }

    virtual version_type GetPlotVersion(int index) const
    {
        if (index >= 0 && index < data.size())
        {
            const utl_DataPlot * ptr = CommonGeneric::GetLOPtr<const utl_DataPlot>(data[index].plot);
            if (ptr)
                return ptr->version();
        }
        return 0;
    }

    virtual void RemovePlot(int handle)
    {
        vec_type new_data;

        vec_type::iterator it = data.begin(), end = data.end();
        for(; it != end; ++it)
        {
            GridData & data = *it;
            if (data.plot.GetPlotHandle() != handle)
                new_data.push_back(data);
        }
        data.swap(new_data);
    }

private:
    vec_type data;
};

class utl_UnlockedPlotWS : public utl_BasePlotWS
{
private:
    friend class utl_PlotWSSerializeData;
    typedef std::vector<UTL::DataPlot> vec_type;

public:
    const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_PLOTWS;
    utl_UnlockedPlotWS(int Handle) : utl_BasePlotWS(Handle), valid(0), data(CAPACITY, static_cast<UTL::DataPlot&>(UTL::UTL_VOID))
    {
    }
    virtual ~utl_UnlockedPlotWS()
    {
        ChangePlotReferences(true);
    }

    virtual utl_BasePlotWS &operator = (const utl_BasePlotWS &ot)
    {
        const utl_UnlockedPlotWS * optr = dynamic_cast<const utl_UnlockedPlotWS *>(&ot);
        if (optr)
            return *this = *optr;
        return *this;
    }
    utl_UnlockedPlotWS &operator = (const utl_UnlockedPlotWS &ot)
    {
        ChangePlotReferences(true);
        valid = ot.valid;
        data = ot.data;
        ChangePlotReferences(false);
        return *this;
    }

    void ChangePlotReferences(bool remove)
    {
        vec_type::iterator it = data.begin(), end = data.end();
        for(; it != end; ++it)
        {
            UTL::DataPlot & data = *it;
            utl_ObjHdr &hd = CommonGeneric::GetStdHdr(data);
            utl_DataPlot * ptr = dynamic_cast<utl_DataPlot*>(hd.LO.Ptr);
            if (ptr)
            {
                if (remove)
                    ptr->DelWorkspaceRef(handle);
                else
                    ptr->AddWorkspaceRef(handle);
            }
        }
    }

    // Methods
    virtual int AddPlot(const UTL::DataPlot & plot)
    {
        int it = nextIndex();
        if (it < 0)
        {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Unlocked workspace already at max capacity");
            return -1;
        }

        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(data[it]);
        utl_ObjHdr &ohd = CommonGeneric::GetStdHdr(const_cast<UTL::DataPlot&>(plot));
        if (hd.LO.Ptr)
            hd.LO.Ptr->DecRefs();

        utl_DataPlot * ptr = dynamic_cast<utl_DataPlot*>(ohd.LO.Ptr);
        hd.LO.Ptr = ptr;

        if (ptr)
        {
            ptr->IncRefs();
            ptr->AddWorkspaceRef(handle);
            valid.set(it);
        }
        else
            valid.reset(it);

        return it;
    }

    virtual int AddPlot(const UTL::DataPlot & plot, int it)
    {
        if (it >= CAPACITY || it < 0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
            return -1;
        }

        utl_ObjHdr &hd = CommonGeneric::GetStdHdr(data[it]);
        utl_ObjHdr &ohd = CommonGeneric::GetStdHdr(const_cast<UTL::DataPlot&>(plot));
        if (hd.LO.Ptr)
            hd.LO.Ptr->DecRefs();

        utl_DataPlot * ptr = dynamic_cast<utl_DataPlot*>(ohd.LO.Ptr);
        hd.LO.Ptr = ptr;

        if (ptr)
        {
            ptr->IncRefs();
            ptr->AddWorkspaceRef(handle);
            valid.set(it);
        }
        else
            valid.reset(it);

        return it;
    }

    virtual int GetNumPlots() const
    {
        for(int it = valid.size(); it > 0; --it)
            if (valid.test(it-1))
                return it;

        return 0;
    }

    virtual void GetPlot(UTL::DataPlot & ret, int index) const
    {
        if (index >= 0 && index < CAPACITY && valid.test(index))
            ret = data[index];
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
    }

    virtual UTL::DataPlot & GetPlotRef(int index)
    {
        if (index >= 0 && index < CAPACITY)
            return data[index];

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid index parameter");
        static UTL::DataPlot invalidPlot((const UTL::DataPlot&)UTL::UTL_VOID);
        invalidPlot = UTL::UTL_VOID;
        return invalidPlot;
    }

    virtual void ClearWorkspace()
    {
        ChangePlotReferences(true);
        valid.reset();
        data.clear();
        data.resize(CAPACITY, static_cast<UTL::DataPlot&>(UTL::UTL_VOID));
    }

    virtual version_type GetPlotVersion(int index) const
    {
        if (index >= 0 && index < data.size())
        {
            const utl_DataPlot * ptr = CommonGeneric::GetLOPtr<const utl_DataPlot>(data[index]);
            if (ptr)
                return ptr->version();
        }
        return 0;
    }

    virtual bool ValidPlot(int index) const
    {
        return valid.test(index);
    }

    virtual void SetPlotValid(int index, bool val)
    {
        valid.set(index,val);
    }

    virtual void RemovePlot(int handle)
    {
        vec_type::iterator it = data.begin(), end = data.end();
        for(size_t jt = 0; it != end; ++it,++jt)
        {
            UTL::DataPlot & dp = *it;
            if (dp.GetPlotHandle() == handle)
            {
                dp.Clear();
                valid.reset(jt);
            }
        }
    }

private:
    int nextIndex() const
    {
        for(int it = 0; it < CAPACITY; ++it)
            if (!valid.test(it))
                return it;
        return -1;
    }
    std::bitset<CAPACITY> valid;
    vec_type data;
};

class utl_BasePlotHolder : public utl_BasicObj
{
protected:
    friend class utl_PlotWSSerializeData;
    typedef std::map<int,utl_BasePlotHolder*> all_map_type;
    typedef std::map<int,UTL::PlotWS> instance_map_type;
    typedef utl_DataPlot::Rectangle Rectangle;
public:
    const static UTL::OBJECT_TYPE TYPE = UTL::OBJ_PLOTWS;

    utl_BasePlotHolder(bool Locked, int Handle) : 
        utl_BasicObj(TYPE), handle(Handle), _version(0), tabName(), data(), locked(Locked),showInFinder(false)
    {
        AllWorkspaces().insert(all_map_type::value_type(handle,this));
        AllocatePointer();
    }

    ~utl_BasePlotHolder()
    {
        if (handle >= 0)
        {
            ActiveHandles().erase(handle);
            AllWorkspaces().erase(handle);
        }
        handle = -1;
    }

    const UTL::StringS GetText() const
    {
        return "";
    }

    void Print() const
    {
    }

    void CopyContent(const utl_BasicObj &ot)
    {
    }

    utl_BasePlotHolder &operator = (const utl_BasePlotHolder &ot)
    {
        *data = *ot.data;
        _version = ++CurrentPlotVersion();
        return *this;
    }

    static utl_BasePlotHolder *ObtainObj(bool locked = false, int handle = NextHandle())
    {
        return new utl_BasePlotHolder(locked,handle);
    }

    void Reclaim()
    {
        delete this;
    }

    UTL::hdr_handle SmartCopy(utl_BasePlotHolder *&ptr)
    {
        return UTL::UTL_HDVOID;
    }

    // Methods

    int GetWorkspaceHandle() const
    {
        return handle;
    }

    bool Empty() const
    {
        return !showInFinder;
    }

    bool Locked() const
    {
        return locked;
    }

    void SelectWorkspaceTab()
    {
        if (!showInFinder)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Workspace must be set as a tab before configuration.");
        else
        {
            workspace_tab_handle = handle;
            workspace_tab_handle_version = ++CurrentPlotVersion();  
        }
    }

    void ResetWorkspace(bool Lock)
    {
        bool temp = locked;
        int nplots = data->GetNumPlots();
        for (int pi = nplots - 1; pi >= 0; pi--)
        {
            UTL::DataPlot plot = GetPlotRef(pi);
            if (plot.Valid())
                plot.ResetPlot();
        }
        data->ClearWorkspace();
        locked = Lock;
        if (Lock != temp)
            AllocatePointer();
        SetShowInFinder(false);
    }

    // Virtual Methods

    int GetNumPlots() const
    {
        return data->GetNumPlots();
    }

    void GetPlot(UTL::DataPlot & ret, int i) const
    {
        data->GetPlot(ret, i);
    }

    UTL::DataPlot & GetPlotRef(int index)
    {
        return data->GetPlotRef(index);
    }

    Rectangle GetPlotRect(int index) const
    {
        return data->GetPlotRect(index);
    }

    void SetPlotRect(int index, const Rectangle & rect)
    {
        return data->SetPlotRect(index, rect);
    }

    void ClearWorkspace()
    {
        data->ClearWorkspace();
        _version = ++CurrentPlotVersion();
    }

    int AddPlot(const UTL::DataPlot & p)
    {
        if (!TestIsFinderPlot(p))
            return -1;
        int retVal = data->AddPlot(p);
        _version = ++CurrentPlotVersion();
        return retVal;
    }

    int AddPlot(const UTL::DataPlot & p, int i)
    {
        if (!TestIsFinderPlot(p))
            return -1;
        int retVal = data->AddPlot(p,i);
        _version = ++CurrentPlotVersion();
        return retVal;
    }

    int SetPlot(const UTL::DataPlot & p, int x, int y, int w, int h)
    {
        if (!TestIsFinderPlot(p))
            return -1;
        int retVal = data->SetPlot(p,x,y,w,h);
        _version = ++CurrentPlotVersion();
        return retVal;
    }

    int GetPlotIndex(int x,int y) const
    {
        return data->GetPlotIndex(x,y);
    }

    void GetPlotAtLocation(int i, int & x, int & y, int & w, int & h) const
    {
        return data->GetPlotAtLocation(i,x,y,w,h);
    }

    version_type GetPlotVersion(int index) const
    {
        return data->GetPlotVersion(index);
    }

    bool ValidPlot(int index) const
    {
        return data->ValidPlot(index);
    }

    void SetPlotValid(int index, bool valid)
    {
        return data->SetPlotValid(index,valid);
    }

    void SetAsTab(const UTL::StringS & TabName)
    {
        tabName = TabName;
        SetShowInFinder(true);
    }

    bool IsShownAsTab() const
    {
        return showInFinder;
    }

    static UTL::PlotWS Find(int Handle)
    {
        UTL::PlotWS ret(static_cast<UTL::PlotWS&>(UTL::UTL_VOID));
        {
            all_map_type & mp = AllWorkspaces();
            all_map_type::iterator lb = mp.lower_bound(Handle);

            utl_BasePlotHolder * ptr = NULL;

            // Does not exist in map
            if (lb == mp.end() || mp.key_comp()(Handle, lb->first))
            {
                if (ActiveHandles().count(Handle) < 1)
                    ptr = utl_BasePlotHolder::ObtainObj(false,Handle);
                else
                    ptr = utl_BasePlotHolder::ObtainObj(false);

                Handle = ptr->GetWorkspaceHandle();
                ActiveHandles().insert(Handle);
            }
            // Return the copy from the map
            else
            {
                ptr = lb->second;
                ptr->IncRefs();
            }
            utl_StdHdr & hd = CommonGeneric::GetStdHdr(ret);
            hd.LO.Ptr = ptr;
        }
        return ret;
    }

    static void ResetAllWorkspaces()
    {
        all_map_type & mp = AllWorkspaces();
        for (all_map_type::iterator lb = mp.begin(), next_it = lb; lb != mp.end(); lb = next_it)
        {
            ++next_it;

            utl_BasePlotHolder * ptr = lb->second;
            if (ptr)
            {
                bool current_lock = ptr -> Locked();
                ptr->ResetWorkspace(current_lock);
            }
        }
    }

    static utl_BasePlotHolder * GetWorkspacePtr(int Handle)
    {
        all_map_type & mp = AllWorkspaces();
        all_map_type::iterator lb = mp.find(Handle);

        // Does not exist in map
        if (lb != mp.end())
            return lb->second;
        return NULL;
    }

    // PlotWS was created without using Find() and then added to the finder
    // So we need to keep it alive
    static UTL::PlotWS Find(utl_BasePlotHolder * ptr)
    {
        UTL::PlotWS ret(static_cast<UTL::PlotWS&>(UTL::UTL_VOID));
        if (!ptr)
            return ret;

        ret = UTL::PlotWS(ptr->handle);
        return ret;
    }

    version_type version() const
    {
        return _version;
    }

    typedef std::map<int, UTL::PlotWS> finder_map_type;

    void SetShowInFinder(bool Show)
    {
        showInFinder = Show;

        finder_map_type & mp = FinderWorkspaces();
        finder_map_type::iterator lb = mp.lower_bound(handle);
    
        if (lb != mp.end() && !mp.key_comp()(handle, lb->first))
        {
            if (Show)
                return;
            else
                mp.erase(lb);
        }
        else if (Show)
            mp.insert(lb, finder_map_type::value_type(handle,Find(this)));
    }

    bool ShowInFinder() const
    {
        return showInFinder;
    }

    void RemovePlot(int handle)
    {
        data->RemovePlot(handle);
    }

    static finder_map_type & FinderWorkspaces();
    static int GetWorkspaceTabHandle()
    {
        return workspace_tab_handle;
    }
    static version_type GetWorkspaceTabHandleVersion()
    {
        return workspace_tab_handle_version;
    }
private:
    int handle;
    version_type _version;
    std::string tabName;
    std::unique_ptr<utl_BasePlotWS> data;
    bool locked, showInFinder;

    const utl_LockedPlotWS * locked_data() const
    {
        if (locked)
            return static_cast<const utl_LockedPlotWS *>(data.get());
        else
            return NULL;
    }

    const utl_UnlockedPlotWS * unlocked_data() const
    {
        if (!locked)
            return static_cast<const utl_UnlockedPlotWS *>(data.get());
        else
            return NULL;
    }

    void AllocatePointer()
    {
        if (locked)
            data.reset(new utl_LockedPlotWS(handle));
        else
            data.reset(new utl_UnlockedPlotWS(handle));

        _version = ++CurrentPlotVersion();
    }


    static int workspace_tab_handle;
    static version_type workspace_tab_handle_version;

    static all_map_type & AllWorkspaces();
    static unsigned int & StaticHandleInt();
    
    static std::set<int> & ActiveHandles();
    
    static int NextHandle()
    {
        static unsigned int PLOT_HANDLE_MASK = 0xfff;   // 4K handles at any time
        std::set<int> & idset = ActiveHandles();
        for (int ii = 0; ii <= PLOT_HANDLE_MASK; ++ii)
        {
            int next_handle = (StaticHandleInt()++ + ii) & PLOT_HANDLE_MASK;
            if (idset.find(next_handle) == idset.end()) 
            {
                idset.insert(next_handle);
                return next_handle;
            }
        }
        // if we get here, there is either a leak or someone created a very large amount of plots
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Too many Plot Workspace handles in use.");
        return StaticHandleInt();
    }

    bool TestIsFinderPlot(const UTL::DataPlot & plot) const
    {
        const utl_StdHdr & hd = CommonGeneric::GetStdHdr(plot);
        const utl_DataPlot * ptr = dynamic_cast<const utl_DataPlot*>(hd.LO.Ptr);
        if (ptr && ptr->ShowInFinder())
            return true;

        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Plot must be added to the finder before adding it to a workspace.");
        return false;
    }
};

