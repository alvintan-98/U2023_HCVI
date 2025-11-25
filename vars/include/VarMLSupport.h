#pragma once
// ****************************** Unison ***************************************
// VarMLSupport.h
// Internal "ML" structured variable definitions
// ****************************** Unison ***************************************

#include "VarSupport.h"
#include "BaseObjSupport.h"
#include "templates/Traits.h"
#include "VarSerializeSupport.h"

// ***************************************************************************** 
// utl_BasicML class

template<UTL::SV_TYPE VT> 
class utl_BasicML : public utl_BasicVar, public utl_BasicVarM<utl_BasicML<VT>> {
    private:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_LIST_M;
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename sv_traits::types<TYPE,UTL::SV_LIST_S>::external_type  SV;
        typedef typename sv_traits::types<TYPE,UTL::SV_LIST_M>::external_type  MSV;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S>::external_type  SCV;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_M>::external_type  MV;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef UseSitesCleanup<UTL::SV_LIST_M> SITES_CLEANUP;

        typedef utl_BasicML INT;
    public:
        utl_BasicML(int size, const ST &val) : utl_BasicVar(VT, UTL::SV_LIST_M), Vars(NULL), DefSize(size), Def(val), SingleValue(false), TransactionId()
        {
            SetSingleValueST(val);
            GenVars();
        }
        utl_BasicML(int size, const MV &ot) : utl_BasicVar(VT, UTL::SV_LIST_M), Vars(NULL), DefSize(size), Def(ST()), SingleValue(false), TransactionId()
        {
            GenVars();
            *this = ot;
        }
        utl_BasicML(const SV &ot) : utl_BasicVar(VT, UTL::SV_LIST_M), Vars(NULL), DefSize(0), Def(ST()), SingleValue(false), TransactionId()
        {
            GenVars();
            *this = ot;
        }
        utl_BasicML(const utl_BasicML &ot) : utl_BasicVar(VT, UTL::SV_LIST_M), Vars(NULL), DefSize(ot.DefSize), Def(ot.Def), SingleValue(false), TransactionId()
        {
            SetSingleValueOT(ot);
            GenVars();
            *this = ot;
        }
        virtual ~utl_BasicML()
        {
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                delete Vars[sites[ii]];
            }
            delete [] Vars;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print(std::ostream & st = std::cout) const
        { 
            iPrint(st);
        }
        virtual void CopyContent(const utl_BasicVar &ot)                        
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_LIST_M))
                *this = *((utl_BasicML *)&ot);
        }
        virtual bool Compare(const utl_BasicVar &ot) const
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_LIST_M))
                return (*this == *((utl_BasicML *)&ot));
            return false;
        }
        virtual bool AddRef(utl_BasicRef &ref) const            { return false; }
        virtual bool DelRef(utl_BasicRef &ref) const            { return false; }
        virtual const utl_SVHdr *GetSiteHdr(UTL::SITE site) const
        {
            if (utl_Sites::ValidLoadedSite(site))
                return utl_BackDoor::GetHeader(*(Vars[site]));
            return NULL;
        }
        virtual utl_SVHdr *GetSiteHdr(UTL::SITE site)
        {
            if (utl_Sites::ValidLoadedSite(site))
                return utl_BackDoor::GetHeader(*(Vars[site]));
            return NULL;
        }

        SV &operator [] (UTL::SITE site)
        {
            UnsetSingleValue();
            if (utl_Sites::ValidLoadedSite(site))
            {
                SV & ret = *(Vars[site]);
                utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(ret);
                if (rhd.RD.GetPtr() == NULL)
                {
                    utl_BasicSL<VT> * ptr = utl_BasicSL<VT>::ObtainObj(DefSize,Def);
                    ptr->SetExt(GetExt());
                    ptr->SetVoid(true);
                    rhd.RD.GetPtr() = ptr;
                }
                else
                {
                    utl_BasicSL<VT> * ptr = Common<VT,UTL::SV_LIST_S>::GetPtr(ret);
                    Common<VT,UTL::SV_LIST_S>::SmartCopyCheck(&ret,ptr);
                }
                return ret;
            }
            utl_SVReportError(UTL_ERR_INVALID_SITE, site, "Invalid site");
            static SV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
        const SV operator [] (UTL::SITE site) const
        {
            if (utl_Sites::ValidLoadedSite(site))
                return *(Vars[site]);
            utl_SVReportError(UTL_ERR_INVALID_SITE, site, "Invalid site");
            return UTL::UTL_VOID;
        }
        const MV operator [] (int index) const
        {
            MV temp;
            utl_BasicM<VT> *ptr = dynamic_cast<utl_BasicM<VT> *>(utl_BackDoor(temp).GetRawPtr());
            // Copy Ext
            if (ptr)
                ptr->SetExt(Ext);
            else
                utl_SVReportError(UTL_ERR_INTERNAL, "Invalid ML");

            if (SingleValue)
            {
                temp = SingleValueData;
                return temp;
            }
            if (index >= 0) {
                int nsites;
                const UTL::SITE *sites = CurrentSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                    if (index < (Vars[sites[ii]]) -> GetSize())
                        temp[sites[ii]] = (*(const SV *)(Vars[sites[ii]]))[index];
            }
            return temp;
        }
                                                // Conditional operators
        bool operator == (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == ot) == false)
                    return false;
            return true;
        }
        bool operator == (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == ot) == false)
                    return false;
            return true;
        }
        bool operator == (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
        bool operator != (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) != ot) == false)
                    return false;
            return true;
        }
        bool operator != (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) != ot) == false)
                    return false;
            return true;
        }
        bool operator != (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) != *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
        bool operator < (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < ot) == false)
                    return false;
            return true;
        }
        bool operator < (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < ot) == false)
                    return false;
            return true;
        }
        bool operator < (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
        bool operator <= (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= ot) == false)
                    return false;
            return true;
        }
        bool operator <= (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= ot) == false)
                    return false;
            return true;
        }
        bool operator <= (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
        bool operator > (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > ot) == false)
                    return false;
            return true;
        }
        bool operator > (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > ot) == false)
                    return false;
            return true;
        }
        bool operator > (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
        bool operator >= (const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= ot) == false)
                    return false;
            return true;
        }
        bool operator >= (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= ot) == false)
                    return false;
            return true;
        }
        bool operator >= (const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]])) == false)
                    return false;
            return true;
        }
                                                // Assignment operators
        utl_BasicML &operator = (const ST &ot)
        {
            SetSingleValueST(ot);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = ot;
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            return *this;
        }
        utl_BasicML &operator = (const MV &ot)
        {
            SetSingleValueMV(ot);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = ot[sites[ii]];
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            return *this;
        }
        utl_BasicML &operator = (const SV &ot)
        {
            SetSingleValueSV(ot);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = ot;
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            return *this;
        }
        utl_BasicML &operator = (const utl_BasicML &ot)
        {
            SetSingleValueOT(ot);
            SetVoid(ot.IsVoid());
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = *(ot.Vars[sites[ii]]);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            SetExt(ot.Ext);
            return *this;
        }
        utl_BasicML &operator += (const ST &ot)
        {
            if (IsSingleValue() && SingleValueData != ot)
                UnsetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot;
            return *this;
        }
        utl_BasicML &operator += (const MV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot[sites[ii]];
            return *this;
        }
        utl_BasicML &operator += (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot;
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator += (const utl_BasicSL<OTYPE> &ot)
        {
            if (IsSingleValue() && (!ot.IsSingleValue() || SingleValueData != ot.GetSingleValue()))
                UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                for(int it = 0; it < ot.GetSize(); ++it)
                    *(Vars[sites[ii]]) += ot[it];
            }
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator += (const utl_BasicML<OTYPE> &ot)
        {
            if (IsSingleValue() && (!ot.IsSingleValue() || SingleValueData != ot.GetSingleValue()))
                UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot[sites[ii]];
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator += (const utl_BasicM<OTYPE> &ot)
        {
            if (IsSingleValue() && (!ot.IsSingleValue() || SingleValueData != ot.GetSingleValue()))
                UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot[sites[ii]];
            return *this;
        }
        utl_BasicML &operator -= (const ST &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot;
            return *this;
        }
        utl_BasicML &operator -= (const MV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot[sites[ii]];
            return *this;
        }
        utl_BasicML &operator -= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot;
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator -= (const utl_BasicSL<OTYPE> &ot)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                for(int it = 0; it < ot.GetSize(); ++it)
                    *(Vars[sites[ii]]) -= ot[it];
            }
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator -= (const utl_BasicML<OTYPE> &ot)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot[sites[ii]];
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicML &operator -= (const utl_BasicM<OTYPE> &ot)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot[sites[ii]];
            return *this;
        }
                                                // Services
        const UTL::BoolM Empty() const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::BoolM temp(true);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]] -> Empty()) == false)
                    temp[sites[ii]] = false;
            return temp;
        }
        const UTL::IntM GetSize() const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(0);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GetSize();
            return temp;
        }
        const UTL::IntM Find(const MV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Find(ot[sites[ii]]);
            return temp;
        }
        const UTL::IntM Find(const MV &ot, const UTL::IntM &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Find(ot[sites[ii]], position[sites[ii]]);
            return temp;
        }
        const UTL::IntM Find(const UTL::BasicEnumS &ot, const UTL::IntM &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Find(ot, position[sites[ii]]);
            return temp;
        }
        const UTL::IntM RFind(const MV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> RFind(ot[sites[ii]]);
            return temp;
        }
        const UTL::IntM RFind(const MV &ot, const UTL::IntM &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(0);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> RFind(ot[sites[ii]], position[sites[ii]]);
            return temp;
        }
        const UTL::IntM RFind(const UTL::BasicEnumS &ot, const UTL::IntM &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> RFind(ot, position[sites[ii]]);
            return temp;
        }
        const UTL::IntM Count(const MV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(0);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Count(ot[sites[ii]]);
            return temp;
        }
        const UTL::IntM Find(const SCV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Find(ot);
            return temp;
        }
        const UTL::IntM Find(const SCV &ot, const UTL::IntS &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Find(ot, position);
            return temp;
        }
        const UTL::IntM RFind(const SCV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(-1);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> RFind(ot);
            return temp;
        }
        const UTL::IntM RFind(const SCV &ot, const UTL::IntS &position) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(0);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> RFind(ot, position);
            return temp;
        }
        const UTL::IntM Count(const SCV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            UTL::IntM temp(0);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Count(ot);
            return temp;
        }
        void PushFront(const ST &ot)
        {
            if (IsSingleValue() && SingleValueData != ot)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushFront(ot);
        }
        void PushFront(const MV &ot)
        {
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushFront(ot[sites[ii]]);
        }
        void PushFront(const SV &ot)
        {
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushFront(ot);
        }
        void PushFront(const MSV &ot)
        {
            const utl_BasicML<VT> *optr = dynamic_cast<const utl_BasicML<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushFront(ot[sites[ii]]);
        }
        void PushFront(const utl_BasicML &ot)
        {
            if (IsSingleValue() && ot.IsSingleValue() && SingleValueData != ot.SingleValueData)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushFront(ot[sites[ii]]);
        }
        MV PopFront()
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            MV temp(Def);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> PopFront();
            return temp;
        }
        MV Front() const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            MV temp(Def);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Front();
            return temp;
        }
        void PushBack(const ST &ot)
        {
            if (IsSingleValue() && SingleValueData != ot)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushBack(ot);
        }
        void PushBack(const MV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushBack(ot[sites[ii]]);
        }
        void PushBack(const SV &ot)
        {
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushBack(ot);
        }
        void PushBack(const MSV &ot)
        {
            const utl_BasicML<VT> *optr = dynamic_cast<const utl_BasicML<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushBack(ot[sites[ii]]);
        }
        void PushBack(const utl_BasicML &ot)
        {
            if (IsSingleValue() && ot.IsSingleValue() && SingleValueData != ot.SingleValueData)
                UnsetSingleValue();

            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> PushBack(ot[sites[ii]]);
        }
        MV PopBack()
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            MV temp(Def);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> PopBack();
            return temp;
        }
        MV Back() const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            MV temp(Def);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Back();
            return temp;
        }
        void AscendingSort(bool remove_redundants)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> AscendingSort(remove_redundants);
        }
        void DescendingSort(bool remove_redundants)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> DescendingSort(remove_redundants);
        }
        void Erase()
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> Erase();
        }
        void Resize(int size, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        {
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> Resize(size, content);
        }
        void Resize(int size, const ST &ot, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (ot != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE || size <= 1)
                SetSingleValueST(ot);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            SetVoid(false);
            bool _SingleValue = true;
            for (int ii = 0; ii < nsites; ii++)
            {
                Vars[sites[ii]] -> Resize(size, ot, content);
                if (_SingleValue && Vars[sites[ii]] -> GetDataConfig() != UTL::SV_SCALAR_S)
                    _SingleValue = false;
            }

            if (_SingleValue)
                SetSingleValueST(ot);
        }
        void Resize(int size, const MV &ot, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (ot != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE || size <= 1)
                SetSingleValueMV(ot);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            SetVoid(false);
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] -> Resize(size, ot[sites[ii]], content);
        }
        bool AnyEqual(const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]])->AnyEqual(ot))
                    return true;
            return false;
        }
        bool AnyLess(const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]])->AnyLess(ot))
                    return true;
            return false;
        }
        bool AnyLessOrEqual(const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]])->AnyLessOrEqual(ot))
                    return true;
            return false;
        }
        bool AnyGreater(const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]])->AnyGreater(ot))
                    return true;
            return false;
        }
        bool AnyGreaterOrEqual(const ST &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((Vars[sites[ii]])->AnyGreaterOrEqual(ot))
                    return true;
            return false;
        }
        bool AnyEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) == ot)
                    return true;
            return false;
        }
        bool AnyLess(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) < ot)
                    return true;
            return false;
        }
        bool AnyLessOrEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) <= ot)
                    return true;
            return false;
        }
        bool AnyGreater(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) > ot)
                    return true;
            return false;
        }
        bool AnyGreaterOrEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) >= ot)
                    return true;
            return false;
        }
        bool AnyEqual(const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]]))
                    return true;
            return false;
        }
        bool AnyLess(const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]]))
                    return true;
            return false;
        }
        bool AnyLessOrEqual(const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]]))
                    return true;
            return false;
        }
        bool AnyGreater(const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]]))
                    return true;
            return false;
        }
        bool AnyGreaterOrEqual(const utl_BasicML &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]]))
                    return true;
            return false;
        }
        const UTL::BoolM Equal(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) == ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM Equal(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM NotEqual(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) != ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM NotEqual(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) != *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM Less(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) < ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM Less(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM LessOrEqual(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) <= ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM LessOrEqual(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM Greater(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) > ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM Greater(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM GreaterOrEqual(const SV &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) >= ot)
                    temp[sites[ii]] = true;
            return temp;
        }
        const UTL::BoolM GreaterOrEqual(const utl_BasicML &ot) const
        {
            UTL::BoolM temp(false);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]]))
                    temp[sites[ii]] = true;
            return temp;
        }
        void LoadedSitesAssign(const utl_BasicML &ot)
        {
            SITES_CLEANUP _cleanup;
            *this = ot;
        }

        inline static utl_BasicML *ObtainObjSV(const SV &ot)
        {
            if (!ot.Valid())
                return NULL;

            INT * ret = new utl_BasicML(ot);
            return ret;
        }
        static utl_BasicML *ObtainObj()
        {
            return ObtainObj(0);
        }
        static utl_BasicML *ObtainObj(int size, const ST &v1 = ST())
        {
            INT * ret = new utl_BasicML(size, v1);
            return ret;
        }
        static utl_BasicML *ObtainObj(int size, const MV &v1)
        {
            INT * ret = new utl_BasicML(size, v1);
            return ret;
        }
        static utl_BasicML *ObtainObj(const utl_BasicML &ot)
        {
            INT * ret = new utl_BasicML(ot);
            return ret;
        }
        virtual void Cleanup()
        {
            UnsetSingleValue();
            Ext.Clear();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                BASIC_CONSTRUCT::Destruct<false>(Vars[sites[ii]]);
        }
        }
        virtual void Reclaim()                                                  
        { 
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_BasicML *&ptr) {
            SITES_CLEANUP _cleanup;
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,UTL::SV_LIST_M);
        }
        virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
        {
            UnsetSingleValue();
            return Vars[site];
        }
        virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
        {
            return Vars[site];
        }
        virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_BasicML *&)ptr);
        }

        bool SafeCopy(const utl_BasicML & ot)
        {
            *this = ot;
            return true;
        }

        // Enum Interface
        const std::type_info *GetEnumType() const;
        UTL::StringS GetEnumName() const;
        void SetEnumType(const std::type_info *);
        void SetEnumData(LTXC::SVEnumMap::data_ptr_type const &);

        // Float Interface
        void SetUnitsIfUndefined(const UTL::StringS &);
        void SetUnits(const UTL::StringS &);
        const UTL::StringS GetUnits() const;
        void SetUnitRange(double);
        double GetUnitRange() const;
        char GetRangeChar() const;
        void SetPrecision(int);
        int GetPrecision() const;
        void SetUnits(const std::string & str)
        {
            Ext.SetUnits(str);
        }

        // General interface (Should be used only in other utl_Basic templates, any functionality
        // used elsewhere should make a specific API above.)
        EXTTYPE &GetExt() { return Ext; }
        const EXTTYPE &GetExt() const { return Ext; }
        inline void SetExt(const EXTTYPE &ot)
        {
            if (!EXTTYPE::HasExt)
                return;

            Ext = ot;
            UpdateSitesExt();
        }
        inline void UpdateSitesExt()
        {
            if (!EXTTYPE::HasExt)
                return;

            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BasicSL<VT> * ptr = dynamic_cast<utl_BasicSL<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (ptr)
                    ptr->SetExt(Ext);
            }
        }

        // Single Value interface
        bool NeedsEvaluation() const { return (SingleValue && !utl_Sites::CheckTransaction(TransactionId)); }
        inline bool IsSingleValue() const { return (SingleValue && utl_Sites::CheckTransaction(TransactionId)); }
        UTL::SV_CONFIG GetDataConfig() const { return IsSingleValue() ? DataConfig : UTL::SV_LIST_M; }
        ST & GetSingleValue() { return SingleValueData; }
        inline ST GetSingleValue() const { return SingleValueData; }

        bool IsVoidValue() const
        {
            return false;
        }

        void ClearScalarValue()
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                UTL_SV_Helpers::ClearScalarValue(*Vars[sites[ii]]);
        }
    private:
        SV **Vars;
        ST Def;
        int DefSize;


        // Single Value variables
        UTL::SV_CONFIG DataConfig;
        // BasicM can only be M or S, no need to store any other type
        ST SingleValueData;
        bool SingleValue;
        utl_Sites::transaction_type TransactionId;

        inline void SetSingleValueST(const ST & Sval)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                SingleValueData = Sval;
                DataConfig = UTL::SV_SCALAR_S;
                SingleValue = true;

                TransactionId = utl_Sites::TransactionId();
            }
        }
        inline void SetSingleValueSV(const SV & ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                utl_BackDoor obd(ot);
                utl_BasicSL<VT> *optr = (utl_BasicSL<VT> *) obd.GetPtr(VT, UTL::SV_LIST_S);
                if (optr != NULL && optr->IsSingleValue())
                {
                    SingleValueData = Def = optr->GetSingleValue();
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                    TransactionId = utl_Sites::TransactionId();
                }
                else
                    UnsetSingleValue();
            }
        }
        inline void SetSingleValueMV(const MV & ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                utl_BackDoor obd(ot);
                utl_BasicM<VT> *optr = (utl_BasicM<VT> *) obd.GetPtr(VT, UTL::SV_SCALAR_M);
                if (optr != NULL && optr->IsSingleValue())
                {
                    SingleValueData = Def = optr->GetSingleValue();
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                    TransactionId = utl_Sites::TransactionId();
                }
                else
                    UnsetSingleValue();
            }
        }
        inline void SetSingleValueOT(const utl_BasicML &ot)
        {
            if (ot.IsSingleValue() == true)
            {
                SingleValueData = ot.SingleValueData;
                DataConfig = ot.DataConfig;
                SingleValue = true;
                TransactionId = utl_Sites::TransactionId();
            }
            else
                UnsetSingleValue();
        }
        inline void UnsetSingleValue()
        {
            if (!SingleValue)
                return;
            // Currently no need to expand single value across Vars
            SingleValue = false;
            DataConfig = UTL::SV_LIST_M;
            TransactionId.second = 0;
        }


        SV *GenNewDefaultVar() const;

        void GenVars()
        {
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (nsites > 0) {
                int sz = sites[nsites - 1] + 1;
                Vars = new SV *[sz];
                memset(Vars, char(NULL), sz * sizeof(SV *));
                for (int ii = 0; ii < nsites; ii++)
                {
                    Vars[sites[ii]] = GenNewDefaultVar();
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
        }
                                                        // called upon change of loaded sites
        void RegenVars(int old_max_site)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (nsites > 0) {
                int sz = sites[nsites - 1] + 1;
                SV **temp = Vars;
                Vars = new SV *[sz];
                int ii = 0;
                memset(Vars, char(NULL), sz * sizeof(SV *));
                if (temp != NULL) {
                    int num = (sz > old_max_site) ? old_max_site + 1 : sz;
                    for (ii = 0; ii < nsites; ii++) {
                        if ((sites[ii] < num) && (temp[sites[ii]] != NULL)) {
                            Vars[sites[ii]] = temp[sites[ii]];
                            temp[sites[ii]] = NULL;
                        }
                    }
                    for (ii = 0; ii <= old_max_site; ii++) {
                        if (temp[ii] != NULL) {
                            delete temp[ii];
                            temp[ii] = NULL;
                        }
                    }
                    delete[] temp;
                }
                for (ii = 0; ii < nsites; ii++)
                    if (Vars[sites[ii]] == NULL)
                    {
                        Vars[sites[ii]] = GenNewDefaultVar();
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
            }
        }

        void iPrint(std::ostream & st) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                if (ii > 0)
                    st << ", ";
                st << *(Vars[sites[ii]]);
            }
        }

    private:
        // Ext changes size and must be at the end of the class to prevent problems when
        // casting between other types (such as utl_ArrayOfBasicVar)
        EXTTYPE Ext;
};

typedef utl_BasicML<UTL::SV_INT> utl_IntML;
typedef utl_BasicML<UTL::SV_UINT> utl_UnsignedML;
typedef utl_BasicML<UTL::SV_FLOAT> utl_FloatML;
typedef utl_BasicML<UTL::SV_STRING> utl_StringML;
typedef utl_BasicML<UTL::SV_OBJECT> utl_ObjectML;
typedef utl_BasicML<UTL::SV_ENUM> utl_EnumML;

// Specializations for utl_EnumSL

template<> UTL::BasicEnumM utl_EnumML::PopFront();
template<> UTL::BasicEnumM utl_EnumML::Front() const;
template<> UTL::BasicEnumM utl_EnumML::PopBack();
template<> UTL::BasicEnumM utl_EnumML::Back() const;
template<> utl_EnumML & utl_EnumML::operator=( const UTL::BasicEnumM & );
template<> utl_EnumML & utl_EnumML::operator+=( const UTL::BasicEnumM & );
template<> utl_EnumML & utl_EnumML::operator-=( const UTL::BasicEnumM & );
template<> void utl_EnumML::Resize(int, UTL::SV_CONTENT);
template<> void utl_EnumML::Resize(int, const int &, UTL::SV_CONTENT);
template<> void utl_EnumML::Resize(int, const UTL::BasicEnumM &, UTL::SV_CONTENT);
template<> UTL::BasicEnumSL *utl_EnumML::GenNewDefaultVar() const;

// Enum specializations
template<> inline const std::type_info *utl_EnumML::GetEnumType() const { return Ext.GetType(); }
template<> inline void utl_EnumML::SetEnumType(const std::type_info *type) { Ext.SetType(type); SetExt(Ext); }
template<> inline void utl_EnumML::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); SetExt(Ext); }
template<> inline UTL::StringS utl_EnumML::GetEnumName() const { return Ext.GetName().c_str(); }

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicML<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicML<VT>::GetEnumName() const { return UTL::UTL_VOID; }

template<> inline void utl_EnumML::
PushFront(const int &ot)
{
    if (IsSingleValue() && SingleValueData != ot)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushFront(*GetEnumType(), ot);
}
template<> inline void utl_EnumML::
PushFront(const UTL::BasicEnumM &ot)
{
    UnsetSingleValue();
    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushFront(*GetEnumType(), ot[sites[ii]].GetIntVal());
}
template<> inline void utl_EnumML::
PushFront(const UTL::BasicEnumSL &ot)
{
    UnsetSingleValue();
    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushFront(*GetEnumType(), ot);
}
template<> inline void utl_EnumML::
PushFront(const UTL::BasicEnumML &ot)
{
    const utl_EnumML *optr = dynamic_cast<const utl_EnumML *>(utl_BackDoor(ot).GetRawPtr());
    if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushFront(*GetEnumType(), ot[sites[ii]]);
}
template<> inline void utl_EnumML::
PushFront(const utl_BasicML &ot)
{
    if (IsSingleValue() && ot.IsSingleValue() && SingleValueData != ot.SingleValueData)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushFront(*GetEnumType(), ot[sites[ii]]);
}
template<> inline void utl_EnumML::
PushBack(const int &ot)
{
    if (IsSingleValue() && SingleValueData != ot)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushBack(*GetEnumType(), ot);
}
template<> inline void utl_EnumML::
PushBack(const UTL::BasicEnumM &ot)
{
    UnsetSingleValue();
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushBack(*GetEnumType(), ot[sites[ii]].GetIntVal());
}
template<> inline void utl_EnumML::
PushBack(const UTL::BasicEnumSL &ot)
{
    UnsetSingleValue();
    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushBack(*GetEnumType(), ot);
}
template<> inline void utl_EnumML::
PushBack(const UTL::BasicEnumML &ot)
{
    const utl_EnumML *optr = dynamic_cast<const utl_EnumML *>(utl_BackDoor(ot).GetRawPtr());
    if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushBack(*GetEnumType(), ot[sites[ii]]);
}
template<> inline void utl_EnumML::
PushBack(const utl_BasicML &ot)
{
    if (IsSingleValue() && ot.IsSingleValue() && SingleValueData != ot.SingleValueData)
        UnsetSingleValue();

    SetVoid(false);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        Vars[sites[ii]] -> PushBack(*GetEnumType(), ot[sites[ii]]);
}

// This outline must be after the specializations above to compile under 3.2.3
// GCC 3.4.6 does not have this problem
template<UTL::SV_TYPE VT>
inline typename utl_BasicML<VT>::SV * utl_BasicML<VT>::GenNewDefaultVar() const {
    return new SV(DefSize, Def);
}

template<> inline bool utl_BasicML<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicML<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicML<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

