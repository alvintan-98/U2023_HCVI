#pragma once
// ****************************** Unison ***************************************
// BaseObjSupport.h
// Internal object access class.
// ****************************** Unison ***************************************
#include <primitives.h>
#undef TC
#undef A
#undef V
#undef data_t
#ifndef NDEBUG
#define NDEBUG
#endif

#include <UTLErrorHandler.hxx>
#include <UnisonVars.h>
#include <utl_ObjHdr.h>
#include <utl_ObjectAccessor.h>
#include "cosmlib/thread_support/AtomicCounter.h" // Use Cosmlib version so all unison is using same proven method.
#include <list>
#include <bitset>
#include <VarSites.h>
#include "user/UnisonVars.h"
#include <stdint.h>

// *****************************************************************************
// The utl_BasicObj is the base class used for all the internal structured variable.
// It facilitates storage and service of the common parameters of the variables.

class utl_BasicObj
{
    public:
        utl_BasicObj(UTL::OBJECT_TYPE type) : Type(type), NumRefs(1) {}
        utl_BasicObj(const utl_BasicObj &ot) : Type(ot.Type), NumRefs(1) {}
        virtual ~utl_BasicObj()     {}
        utl_BasicObj &operator = (const utl_BasicObj &ot);
    
        UTL::OBJECT_TYPE GetType() const { return Type;}
        virtual const UTL::StringS GetText() const = 0;
        virtual void Print() const  = 0;
        virtual void CopyContent(const utl_BasicObj &ot) = 0;
        virtual void Reclaim() = 0;        // puts variable in save stack
        virtual bool Valid() const { return true; }

        // for utl_ObjectBackDoor::GetBaseSymbol()
        virtual bool        BaseSymbolDefined() const                   { return false; }
        virtual BaseSymbol *GetBaseSymbol(bool /*activeOnly*/ = true) const { return 0; }
        virtual const char *GetVMName() const				{ return ""; }
        virtual bool        VMEqual(const utl_BasicObj &) const		{ return false; }
    
        int GetNumRefs() const      { return NumRefs.get();}
        void IncRefs()              { NumRefs.inc(); }
        bool DecRefs()              { return NumRefs.dec(); } 
        void InitRefs()             { NumRefs = 1;}
    
        UTL::hdr_handle GetHandle(UTL::OBJECT_TYPE type) const{ utl_ObjHdr hd(type, this); return hd.HD;}
    
        static utl_BasicObj *FindObj(const char *name);			// only works with IsLocal objects
    private:
        UTL::OBJECT_TYPE Type;
        LTXC::Cosmos::AtomicCounter NumRefs; // number of user variables pointing to me
    
        utl_BasicObj();                // disable default constructor
    protected:
        static void UpdateObjLookup(const char *name, utl_BasicObj *ptr);
};

// ***************************************************************************** 

class utl_ObjectBackDoor : public UTL::Object {
    public:
	utl_ObjectBackDoor(const Object &ot) : Object(UTL::OBJ_NO_TYPE, 0)
	{
	    HD = ((utl_ObjectBackDoor &)ot).HD;
	}
	~utl_ObjectBackDoor()
	{
	    HD = UTL::UTL_HDVOID;
	}
	BaseSymbol *GetBaseSymbol() const
	{
	    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
	    if (hd.LO.IsLocal && hd.LO.Ptr && hd.LO.Ptr->BaseSymbolDefined())
	        return hd.LO.Ptr->GetBaseSymbol();
	    return UTL::utl_ObjectAccessor::instance().FindSymbol(hd);
	}
	static BaseSymbol *GetBaseSymbol(const Object &ot)
	{
	    utl_ObjectBackDoor bd(ot);
	    return bd.GetBaseSymbol();
	}
};


// ***************************************************************************** 
// utl_Sites class. This is the internal Unison class representing sites. It is
// possible that in the future we will replace this with the ev_SiteInfo class
// that is in enVision. But that the initial implementation of Unison, it was
// cleaner to keep them separate so Unison could support greater than 16 sites
// right away.

const int utlSiteNumWords = ((UTL::MAX_SUPPORTED_SITES - UTL::SITE_1) + 63) / 64;
enum UTL_SITES_MAGIC_NUMBERS {
    UTL_ACTIVE_MAGIC_NUM     = 203423,            // arbitrary magic number
    UTL_ENABLED_MAGIC_NUM    = 294193,            // arbitrary magic number
    UTL_SELECTED_MAGIC_NUM   = 333573,            // arbitrary magic number
    UTL_LOADED_MAGIC_NUM     = 432613,            // arbitrary magic number
    UTL_SUSPENDED_MAGIC_NUM  = 863451             // arbitrary magic number
};

enum UTL_SITES_GLOBAL_NUMS {
    UTL_GLOBAL_ACTIVE_NUM     = 1,
    UTL_GLOBAL_ENABLED_NUM    = 2,
    UTL_GLOBAL_SELECTED_NUM   = 3,
    UTL_GLOBAL_LOADED_NUM     = 4,
    UTL_GLOBAL_SUSPENDED_NUM  = 5
};

class utl_Sites : public utl_BasicObj
{
    typedef utl_Sites INT;
    public:
        enum TRANSACTION_TYPE
        {
            LOADED_TRANSACTION,SELECTED_TRANSACTION,ENABLED_TRANSACTION,ACTIVE_TRANSACTION,SUSPENDED_TRANSACTION,UNKNOWN_TRANSACTION
        };

        typedef std::pair<TRANSACTION_TYPE,size_t> transaction_type;

        utl_Sites(UTL::SITE site = UTL::NO_SITES) : utl_BasicObj(UTL::OBJ_SITES), MaxSite(0), Global(0), EqualTo(0), MaxTransactionType(UNKNOWN_TRANSACTION), TransactionType(UNKNOWN_TRANSACTION)
        { 
            if ((int)site == UTL_ACTIVE_MAGIC_NUM)
            {
                Global = UTL_GLOBAL_ACTIVE_NUM;
                ActiveSites = this;
                SetSite(UTL::SITE_1);
                TransactionType = ACTIVE_TRANSACTION;
                EqualTo.set(TransactionType, true);
            }
            else if ((int)site == UTL_ENABLED_MAGIC_NUM)
            {
                Global = UTL_GLOBAL_ENABLED_NUM;
                EnabledSites = this;
                SetSite(UTL::SITE_1);
                TransactionType = ENABLED_TRANSACTION;
                EqualTo.set(TransactionType, true);
            }
            else if ((int)site == UTL_SELECTED_MAGIC_NUM)
            {
                Global = UTL_GLOBAL_SELECTED_NUM;
                SelectedSites = this;
                SetSite(UTL::SITE_1);
                TransactionType = SELECTED_TRANSACTION;
                EqualTo.set(TransactionType, true);
            }
            else if ((int)site == UTL_LOADED_MAGIC_NUM)
            {
                Global = UTL_GLOBAL_LOADED_NUM;
                LoadedSites = this;
                SetSite(UTL::SITE_1);
                TransactionType = LOADED_TRANSACTION;
                EqualTo.set(TransactionType, true);
            }
            else if ((int)site == UTL_SUSPENDED_MAGIC_NUM)
            {
                Global = UTL_GLOBAL_SUSPENDED_NUM;
                SuspendedSites = this;
                SetSite(UTL::SITE_1);
                TransactionType = SUSPENDED_TRANSACTION;
            }
            else
                SetSite(site); 
        }
        utl_Sites(const utl_Sites &ot) : utl_BasicObj(UTL::OBJ_SITES), Global(0), EqualTo(0), MaxTransactionType(ACTIVE_TRANSACTION), TransactionType(ACTIVE_TRANSACTION)
        {
            *this = ot;
        }
        virtual ~utl_Sites();
    
        virtual const UTL::StringS GetText() const;
        virtual void Print() const;
        virtual void CopyContent(const utl_BasicObj &ot)
        {
            if (ot.GetType() == UTL::OBJ_SITES)
            {
                utl_Sites *ptr = ((utl_Sites *)&ot);
                *this = *ptr;
            }
        }
        utl_Sites &operator = (const utl_Sites &ot)
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] = ot.SiteArr[ii];
            MaxSite = ot.MaxSite;
            CheckGlobals();
            return *this;
        }
        utl_Sites &operator &= (const utl_Sites &ot)
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= ot.SiteArr[ii];
            if ((MaxSite > UTL::NO_SITES) && (SiteActive((UTL::SITE)MaxSite) == false))
            {
                int start = MaxSite - 2;
                MaxSite = UTL::NO_SITES;
                for (int ii = start; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
            CheckGlobals();
            return *this;
        }
        utl_Sites &operator |= (const utl_Sites &ot)
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] |= ot.SiteArr[ii];
            if (ot.MaxSite > MaxSite)
                MaxSite = ot.MaxSite;
            CheckGlobals();
            return *this;
        }
    
        bool operator == (UTL::SITE site) const
        {
            switch(site)
            {
            case UTL::ACTIVE_SITES: return IsActiveSites();
            case UTL::LOADED_SITES: return IsLoadedSites();
            case UTL::NO_SITES: return GetNumSites() == 0;
            case UTL::MAX_SUPPORTED_SITES:
                UTL_ReportError(UTL_ERR_INVALID_SITE,"Can not compare against MAX_SUPPORTED_SITES");
                return false;
            default: break;
            }

            if (MaxSite == site)
            {
                int wd = (site - UTL::SITE_1) >> 6;
                for (int ii = 0; ii < utlSiteNumWords; ii++)
                {
                    if (ii == wd)
                    {
                        if ((SiteArr[ii] == 0) || (SiteArr[ii] & ~((int64_t)1 << ((site - UTL::SITE_1) & 0x3F))))
                            return false;
                    }
                    else if (SiteArr[ii] != 0)
                        return false;
                }
                return true;
            }
            return false;
        }
        bool operator == (const utl_Sites &ot) const
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                if (SiteArr[ii] != ot.SiteArr[ii])
                    return false;
            return true;
        }
        bool operator < (UTL::SITE site) const
        { 
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return operator<(*ActiveSites);
                case UTL::LOADED_SITES:
                    return operator<(*LoadedSites);
                default: ;
            }
            return(MaxSite == UTL::NO_SITES) ? true : false;
        }
        bool operator < (const utl_Sites &ot) const
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                if (SiteArr[ii] & ~ot.SiteArr[ii])
                    return false;
            return(operator == (ot)) ? false : true;
        }
        bool operator <= (UTL::SITE site) const
        { 
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return operator<=(*ActiveSites);
                case UTL::LOADED_SITES:
                    return operator<=(*LoadedSites);
                default: ;
            }

            if (MaxSite != UTL::NO_SITES)
                return operator == (site);
            return true;
        }
        bool operator <= (const utl_Sites &ot) const
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                if (SiteArr[ii] & ~ot.SiteArr[ii])
                    return false;
            return true;
        }
        bool operator > (UTL::SITE site) const
        {
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return operator>(*ActiveSites);
                case UTL::LOADED_SITES:
                    return operator>(*LoadedSites);
                default: ;
            }
            if (SiteActive(site) && (operator == (site) == false))
                return true;
            return false;
        }
        bool operator > (const utl_Sites &ot) const
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                if (~SiteArr[ii] & ot.SiteArr[ii])
                    return false;
            return(operator == (ot)) ? false : true;
        }
        bool operator >= (UTL::SITE site) const
        {
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return operator>=(*ActiveSites);
                case UTL::LOADED_SITES:
                    return operator>=(*LoadedSites);
                default: ;
            }
            return SiteActive(site);
        }
        bool operator >= (const utl_Sites &ot) const
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                if (~SiteArr[ii] & ot.SiteArr[ii])
                    return false;
            return true;
        }
    
        void ZapSites()
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] = 0;
            MaxSite = 0;
        }
        static bool ValidSite(UTL::SITE site)        
        { 
            return((site > UTL::NO_SITES) && (site < UTL::MAX_SUPPORTED_SITES)) ? true : false; 
        }
        void SetSite(UTL::SITE site)
        {
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return SetSite(*ActiveSites);
                case UTL::LOADED_SITES:
                    return SetSite(*LoadedSites);
                default: ;
            }
            ZapSites();
            if (ValidSite(site))
            {
                AddSite(site);
            }
        }
        void SetSite(const utl_Sites &ot)        { *this = ot;}
        void SetSite(UTL::SITE *arr, int num, bool force = false)
        {
            ZapSites();
            if (arr != NULL)
            {
                for (int ii = num - 1; ii >= 0; ii--)
                {
                    SiteArr[(arr[ii] - UTL::SITE_1) >> 6] |= ((int64_t)1 << ((arr[ii] - UTL::SITE_1) & 0x3F));
                    if (arr[ii] > MaxSite)
                        MaxSite = arr[ii];
                }
                CheckGlobals(force);
            }
        }
    
        void AddSite(UTL::SITE site)
        {
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return AddSite(*ActiveSites);
                case UTL::LOADED_SITES:
                    return AddSite(*LoadedSites);
                default: ;
            }
            if (ValidSite(site))
            {
                SiteArr[(site - UTL::SITE_1) >> 6] |= ((int64_t)1 << ((site - UTL::SITE_1) & 0x3F));
                if (site > MaxSite)
                    MaxSite = site;
                CheckGlobals();
            }
        }
        void AddSite(const utl_Sites &ot)
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] |= ot.SiteArr[ii];
            if (ot.MaxSite > MaxSite)
                MaxSite = ot.MaxSite;
            CheckGlobals();
        }
    
        void RemoveSite(UTL::SITE site)
        {
            switch(site)
            {
                case UTL::ACTIVE_SITES:
                    return RemoveSite(*ActiveSites);
                case UTL::LOADED_SITES:
                    return RemoveSite(*LoadedSites);
                default: ;
            }
            if (ValidSite(site))
            {
                SiteArr[(site - UTL::SITE_1) >> 6] &= ~((int64_t)1 << ((site - UTL::SITE_1) & 0x3F));
                if (site == MaxSite)
                {
                    for (int ii = site - 2; ii >= 0; ii--)
                    {
                        if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                        {
                            MaxSite = ii + 1;
                            break;
                        }
                    }
                }
                CheckGlobals();
            }
        }
        void RemoveSite(const utl_Sites &ot)
        {
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= ~(ot.SiteArr[ii]);
            if ((MaxSite > UTL::NO_SITES) && (ot.SiteArr[(MaxSite - UTL::SITE_1) >> 6] & ((int64_t)1 << ((MaxSite - UTL::SITE_1) & 0x3F))))
            {
                int save_max = MaxSite;
                MaxSite = UTL::NO_SITES;
                for (int ii = save_max - 2; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
            CheckGlobals();
        }
    
        UTL::SITE GetMaxSite() const                { return(UTL::SITE) MaxSite;}
        int GetNumSites() const;
        bool SiteActive(UTL::SITE site) const
        {
            if (ValidSite(site))
                return(SiteArr[(site - UTL::SITE_1) >> 6] & ((int64_t)1 << ((site - UTL::SITE_1) & 0x3F))) ? true : false;
            return false;
        }
    
        static utl_Sites *ObtainObj(UTL::SITE site)
        {
            INT * ret = new utl_Sites(site);
            return ret;
        }
        virtual void Reclaim()
        {
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_Sites *&ptr) {
            ptr = ObtainObj(UTL::NO_SITES);
            *ptr = *this;
            DecRefs();
            return ptr -> GetHandle(UTL::OBJ_SITES);
        }

        static void SetSites(utl_Sites & sites, UTL::SITE *arr, int nsites, bool force = false)
        {
            if (nsites <= sites.GetNumSites())
            {
                for(int it = 0; it < nsites; ++it)
                {
                    if (sites.SiteActive(arr[it]) == false)
                    {
                        IncTransactionId(sites.TransactionType);
                        break;
                    }
                }
            }
            else
                IncTransactionId(sites.TransactionType);

            sites.SetSite(arr,nsites, force);
            sites.CheckEqualToSites();
        }

        // ActiveSites

        bool IsActiveSites() const        { return(Global == UTL_GLOBAL_ACTIVE_NUM) ? true : false;}
        static const UTL::SITE *GetActiveSites(int &nsites)
        { 
            nsites = UTL_SiteInfo::NumActiveSites;
            return UTL_SiteInfo::ActiveArr;
        }
        static utl_Sites * GetActiveSites()
        {
            return ActiveSites;
        }
	static UTL::SITE GetFirstActiveSite()  { return UTL_SiteInfo::ActiveArr[0]; }
        static bool ValidActiveSite(UTL::SITE site)
        {
            return(ActiveSites != NULL) ? ActiveSites -> SiteActive(site) : false;
        }
        static void SetActiveSites(UTL::SITE *arr, int nsites, bool force = false)
        {
            if (ActiveSites)
                SetSites(*ActiveSites,arr,nsites, force);
        }

        // EnabledSites

        bool IsEnabledSites() const        { return(Global == UTL_GLOBAL_ENABLED_NUM) ? true : false;}
        static const UTL::SITE *GetEnabledSites(int &nsites)
        { 
            nsites = UTL_SiteInfo::NumEnabledSites;
            return UTL_SiteInfo::EnabledArr;
        }
        static utl_Sites * GetEnabledSites()
        {
            return EnabledSites;
        }
	static UTL::SITE GetFirstEnabledSite()  { return UTL_SiteInfo::EnabledArr[0]; }
        static bool ValidEnabledSite(UTL::SITE site)
        {
            return(EnabledSites != NULL) ? EnabledSites -> SiteActive(site) : false;
        }

        static void SetEnabledSites(UTL::SITE *arr, int nsites)
        {
            if (EnabledSites)
                SetSites(*EnabledSites,arr,nsites);
        }

        // SelectedSites

        bool IsSelectedSites() const        { return(Global == UTL_GLOBAL_SELECTED_NUM) ? true : false;}
        static const UTL::SITE *GetSelectedSites(int &nsites)
        { 
            nsites = UTL_SiteInfo::NumSelectedSites;
            return UTL_SiteInfo::SelectedArr;
        }
	static UTL::SITE GetFirstSelectedSite()  { return UTL_SiteInfo::SelectedArr[0]; }
        static bool ValidSelectedSite(UTL::SITE site)
        {
            return(SelectedSites != NULL) ? SelectedSites -> SiteActive(site) : false;
        }
        static void SetSelectedSites(UTL::SITE *arr, int nsites)
        {
            if (SelectedSites)
                SetSites(*SelectedSites,arr,nsites);
        }

        // LoadedSites

        bool IsLoadedSites() const        { return(Global == UTL_GLOBAL_LOADED_NUM) ? true : false;}
        static const UTL::SITE *GetLoadedSites(int &nsites)
        { 
            nsites = UTL_SiteInfo::NumLoadedSites;
            return UTL_SiteInfo::LoadedArr;
        }
        static utl_Sites * GetLoadedSites()
        {
            return LoadedSites;
        }
	static UTL::SITE GetFirstLoadedSite()  { return UTL_SiteInfo::LoadedArr[0]; }
        static bool ValidLoadedSite(UTL::SITE site)
        {
            return(LoadedSites != NULL) ? LoadedSites -> SiteActive(site) : false;
        }
        static void SetLoadedSites(UTL::SITE *arr, int nsites)
        {
            if (LoadedSites)
                SetSites(*LoadedSites,arr,nsites);
        }

        // SuspendedSites

        bool IsSuspendedSites() const        { return(Global == UTL_GLOBAL_ENABLED_NUM) ? true : false;}
        static const UTL::SITE *GetSuspendedSites(int &nsites)
        { 
            nsites = NumSuspendedSites;
            return SuspendedArr;
        }
	static UTL::SITE GetFirstSuspendedSite()  { return SuspendedArr[0]; }
        static bool ValidSuspendedSite(UTL::SITE site)
        {
            return(SuspendedSites != NULL) ? SuspendedSites -> SiteActive(site) : false;
        }
        static void SetSuspendedSites(UTL::SITE *arr, int nsites)
        {
            if (SuspendedSites != NULL)
            {
                SuspendedSites -> SetSite(arr, nsites);
            }
        }


        friend class utl_SiteIterator;

        bool IsReadOnly() const
        {
            return (Global >= UTL_GLOBAL_ACTIVE_NUM) ? true : false;
        }

        // Transaction Code

        bool IsEqualToLoadedSites() const
        {
            return EqualTo.test(LOADED_TRANSACTION);
        }

        bool IsEqualToSelectedSites() const
        {
            return EqualTo.test(SELECTED_TRANSACTION);
        }

        bool IsEqualToEnabledSites() const
        {
            return EqualTo.test(ENABLED_TRANSACTION);
        }

        struct TransactionIdDataStruct
        {
            size_t _data[4];
            TransactionIdDataStruct()
            {
                std::fill(&_data[0],&_data[0] + 4,2);
            }

            size_t Inc(TRANSACTION_TYPE TYPE)
            {
                if (TYPE > ACTIVE_TRANSACTION)
                    return 0;

                size_t & _id = _data[TYPE];
                _id += 1;
                if (_id == 0)
                    _id = 2;
                return _id;
            }

            size_t Id(TRANSACTION_TYPE TYPE) const
            {
                if (TYPE > ACTIVE_TRANSACTION)
                    return 0;

                return _data[TYPE];
            }
        };

        inline static TransactionIdDataStruct & TransactionData()
        {
            static TransactionIdDataStruct _data;
            return _data;
        }

        inline static transaction_type TransactionId()
        {
            TRANSACTION_TYPE TYPE = ACTIVE_TRANSACTION;
            if (ActiveSites)
                TYPE = ActiveSites->MaxTransactionType;

            return transaction_type(TYPE,TransactionData().Id(TYPE));
        }

        inline static transaction_type TransactionId(TRANSACTION_TYPE TYPE)
        {
            return transaction_type(TYPE,TransactionData().Id(TYPE));
        }

        inline static size_t IncTransactionId(TRANSACTION_TYPE TYPE)
        {
            return TransactionData().Inc(TYPE);
        }

        inline static bool CheckTransaction(const transaction_type & _data)
        {
            if (_data.first > ACTIVE_TRANSACTION || _data.second == 0)
                return false;

            return TransactionData().Id(_data.first) == _data.second;
        }
    
    private:
        int64_t SiteArr[utlSiteNumWords];
        int MaxSite;
        int Global;             // Id which identifies if this instance is either

        std::bitset<4> EqualTo;
        TRANSACTION_TYPE MaxTransactionType, TransactionType;


        void CheckEqualToSites()
        {
            MaxTransactionType = UNKNOWN_TRANSACTION;
            EqualTo.reset();
            if (ActiveSites   && ((this == ActiveSites)   || ((*this) == (*ActiveSites))))
            {
                MaxTransactionType = ACTIVE_TRANSACTION;
                EqualTo.set(ACTIVE_TRANSACTION,   true);
            }
            if (EnabledSites  && ((this == EnabledSites)  || ((*this) == (*EnabledSites))))
            {
                MaxTransactionType = ENABLED_TRANSACTION;
                EqualTo.set(ENABLED_TRANSACTION,  true);
            }
            if (SelectedSites && ((this == SelectedSites) || ((*this) == (*SelectedSites))))
            {
                MaxTransactionType = SELECTED_TRANSACTION;
                EqualTo.set(SELECTED_TRANSACTION, true);
            }
            if (LoadedSites   && ((this == LoadedSites)   || ((*this) == (*LoadedSites))))
            {
                MaxTransactionType = LOADED_TRANSACTION;
                EqualTo.set(LOADED_TRANSACTION,   true);
            }
        }

        // active sites or loaded sites.
    
        static utl_Sites *ActiveSites;
        static utl_Sites *EnabledSites;
        static utl_Sites *SelectedSites;
        static utl_Sites *LoadedSites;
        static utl_Sites *SuspendedSites;
        static int NumSuspendedSites;
        static UTL::SITE SuspendedArr[UTL::MAX_SUPPORTED_SITES];

    
        void CheckGlobals(bool force = false)
        {
            if (Global > 0)
            {
                ProcessGlobals(force);
                // Loaded does this inside ProcessGlobals before UpdateSites
                // is called on the M variables
                if (Global != UTL_GLOBAL_LOADED_NUM)
                {
                    if (EnabledSites)
                        EnabledSites->CheckEqualToSites();
                    if (ActiveSites)
                        ActiveSites->CheckEqualToSites();
                    if (LoadedSites)
                        LoadedSites->CheckEqualToSites();
                    if (SelectedSites)
                        SelectedSites->CheckEqualToSites();
                }
            }
        }
        void ProcessGlobals(bool force = false);
};

class utl_SiteIterator
{
    public:
        utl_SiteIterator() : Sites(), site(UTL::NO_SITES)                    {}
        utl_SiteIterator(const utl_Sites &ot, bool rev = false) : Sites(ot), site(UTL::NO_SITES)
        {
            if (rev)
                RBegin();
            else
                Begin();
        }
        utl_SiteIterator(const utl_SiteIterator &ot) : Sites(ot.Sites), site(ot.site)     {}
        ~utl_SiteIterator()                                {}
        utl_SiteIterator &operator ++ ()                        { Next(); return *this; }
        utl_SiteIterator &operator ++ (int)                        { Next(); return *this; }
        utl_SiteIterator &operator -- ()                        { Prev(); return *this; }
        utl_SiteIterator &operator -- (int)                        { Prev(); return *this; }
        operator const UTL::SITE * () const
        {
            if (site == UTL::NO_SITES && Sites.GetNumSites() == 0)
                UTL_ReportError(UTL_ERR_INVALID_OBJECT,"Invalid SiteIter");

            return &site;
        }
        utl_SiteIterator &operator = (const utl_Sites &ot)
        {
            Sites = ot;
            Begin();
            return *this;
        }
        utl_SiteIterator &operator = (const utl_SiteIterator &ot)
        {
            Sites = ot.Sites;
            site = ot.site;
            return *this;
        }
        void Begin()
        {
            for (int ii = 0; ii < Sites.MaxSite; ii++)
            {
                if (Sites.SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                {
                    site = UTL::SITE(UTL::SITE_1 + ii);
                    return;
                }
            }
            site = UTL::NO_SITES;
        }
        void RBegin()
        {
            for (int ii = Sites.MaxSite - UTL::SITE_1; ii >= 0; ii--)
            {
                if (Sites.SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                {
                    site = UTL::SITE(UTL::SITE_1 + ii);
                    return;
                }
            }
            site = UTL::NO_SITES;
        }
        bool End() const
        {
            return(site == UTL::NO_SITES) ? true : false;
        }
    private:
        utl_Sites Sites;
        UTL::SITE site;
    
        void Next()
        {
            if (site != UTL::NO_SITES)
            {
                for (int ii = site; ii < Sites.MaxSite; ii++)
                {
                    if (Sites.SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        site = UTL::SITE(UTL::SITE_1 + ii);
                        return;
                    }
                }
            }
            site = UTL::NO_SITES;
        }
        void Prev()
        {
            if (site != UTL::NO_SITES)
            {
                for (int ii = site - 2; ii >= 0; ii--)
                {
                    if (Sites.SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        site = UTL::SITE(UTL::SITE_1 + ii);
                        return;
                    }
                }
            }
            site = UTL::NO_SITES;
        }
};

// ***************************************************************************** 
// Assigns an Expr string into a BasicVar. This type checks var with the Expr.
// Code defined in BasicVar.cpp
void AssignExprStrToBasicVar(UTL::BasicVar & var, const UTL::StringS & expr_str);


// Var Site Support:
bool & UseActiveSites();

inline const UTL::SITE * CurrentSites( int & nsites )
{
    if ( UseActiveSites() )
        return utl_Sites::GetActiveSites(nsites);

    return utl_Sites::GetLoadedSites(nsites);
}

inline utl_Sites * CurrentSitesPtr()
{
    if (UseActiveSites())
        return utl_Sites::GetActiveSites();
    else
        return utl_Sites::GetLoadedSites();
}
