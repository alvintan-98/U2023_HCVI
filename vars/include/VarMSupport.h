#pragma once
// ****************************** Unison ***************************************
// VarMSupport.h
// Internal "M" structured variable definitions
// ****************************** Unison ***************************************

#include "VarSupport.h"
#include "BaseObjSupport.h"
#include <boost/typeof/typeof.hpp>
#include "templates/VarCommonM.h"
#include "VarDataSupport.h"
#include "Backdoor.h"

// ***************************************************************************** 
// utl_BasicM class

template<UTL::SV_TYPE VT> 
class utl_BasicM : public utl_BasicVar, public utl_BasicVarM<utl_BasicM<VT>> {
    private:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_M;
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S>::external_type  SV;
        typedef utl_SVDataContainer<VT,CFG>     DT;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef CommonM<VT> COMMON;
		typedef UseSitesCleanup<UTL::SV_SCALAR_M> SITES_CLEANUP;

        typedef utl_BasicM INT;
    private:
    utl_BasicM() : utl_BasicVar(VT, UTL::SV_SCALAR_M), Vars(NULL), SingleValue(false), DataConfig(UTL::SV_SCALAR_M), TransactionId()
    { 
        GenVars(GenNewDefaultVar());
    }
    explicit utl_BasicM(const DT & val) : utl_BasicVar(VT, UTL::SV_SCALAR_M), Vars(NULL), Def(val.Data()), SingleValue(false), DataConfig(UTL::SV_SCALAR_M), TransactionId()
    { 
        SetSingleValueST(val.Data());
        GenVars(GenNewDefaultVar());
    }
    explicit utl_BasicM(const SV &ot) : utl_BasicVar(VT, UTL::SV_SCALAR_M), Vars(NULL), Def(), SingleValue(false), DataConfig(UTL::SV_SCALAR_M), TransactionId()
    {
        SetSingleValueSV(ot);
        BOOST_AUTO(ptr,COMMON::GetPtr(ot));
        if (ptr != NULL)
        {
            Def = ptr->GetValue();
            GenVars(ot);
            SetExt(ptr->GetExt());
        }
        else
            GenVars(ot);
    }
    utl_BasicM(const utl_BasicM &ot) : utl_BasicVar(VT, UTL::SV_SCALAR_M), Vars(NULL), Def(ot.Def), SingleValue(false), DataConfig(UTL::SV_SCALAR_M), TransactionId()
    {
        SetSingleValueOT(ot);
        if (IsSingleValue())
        {
            SV defVar = GenNewDefaultVar();
            defVar = GetSingleValue();
            GenVars(defVar);
            SetExt(ot.GetExt());
        }
        else
        {
            GenVars(GenNewDefaultVar());
            *this = ot;
        }
    }
    public:
        virtual ~utl_BasicM()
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
	    if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_SCALAR_M))
		*this = *((utl_BasicM *)&ot);
	}
	virtual bool Compare(const utl_BasicVar &ot) const
	{ 
	    if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_SCALAR_M))
		return (*this == *((utl_BasicM *)&ot));
	    return false;
	}
	virtual bool AddRef(utl_BasicRef &) const 				{ return false; }
	virtual bool DelRef(utl_BasicRef &) const				{ return false; }
        virtual const utl_SVHdr *GetSiteHdr(UTL::SITE site) const
	{
	    if (utl_Sites::ValidLoadedSite(site))
		return utl_BackDoor::GetHeader(*(Vars[site]));
	    return NULL;
	}
        virtual utl_SVHdr *GetSiteHdr(UTL::SITE site)
	{
            UnsetSingleValue();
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
                BOOST_AUTO(ptr,COMMON::GetPtr(ret));
                if (ptr == NULL)
                {
                    utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(ret);
                    utl_BasicS<VT> * ptr = utl_BasicS<VT>::ObtainObj();
                    ptr->SetExt(GetExt());
                    *ptr = typename utl_BasicS<VT>::ST(Def);
                    ptr->SetVoid(true);
                    rhd.RD.GetPtr() = ptr;
                }
                else
                    Common<VT,UTL::SV_SCALAR_S>::SmartCopyCheck(&ret,ptr);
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
	    return UTL::UTL_VOID;
	}
	utl_BasicM &operator ++ (int)
	{
            if (SingleValue)
                ++SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		(*(Vars[sites[ii]]))++;
	    return *this;
	}
	utl_BasicM &operator ++ ()
	{
            if (SingleValue)
                ++SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		++(*(Vars[sites[ii]]));
	    return *this;
	}
	utl_BasicM &operator -- (int)
	{
            if (SingleValue)
                --SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		(*(Vars[sites[ii]]))--;
	    return *this;
	}
	utl_BasicM &operator -- ()
	{
            if (SingleValue)
                --SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		--(*(Vars[sites[ii]]));
	    return *this;
	}
	void operator ~ ()
	{
            if (SingleValue)
                SingleValueData = ~SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = ~(*Vars[sites[ii]]);
	}
	void operator ! ()
	{
            if (SingleValue)
                SingleValueData = !SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = !(*Vars[sites[ii]]);
	}
	void operator - ()
	{
            if (SingleValue)
                SingleValueData = -SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = -(*Vars[sites[ii]]);
	}
	void operator + ()
	{
            if (SingleValue)
                SingleValueData = +SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = +(*Vars[sites[ii]]);
	}
	bool operator == (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData == val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) == val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator == (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData == ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
	bool operator != (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData != val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) != val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator != (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData != ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) != *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
	bool operator < (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData < val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) < val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator < (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData < ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
	bool operator <= (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData <= val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) <= val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator <= (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData <= ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
	bool operator > (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData > val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) > val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator > (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData > ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
	bool operator >= (const DT & val) const
	{
            if (SingleValue)
                return SingleValueData >= val;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) >= val.Data()) == false)
		    return false;
	    return true;
	}
	bool operator >= (const utl_BasicM &ot) const
	{
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData >= ot.SingleValueData;

	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if ((*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]])) == false)
		    return false;
	    return true;
	}
    utl_BasicM &operator = (const DT & val)
    {
        SetSingleValueST(val);
        int nsites;
        const UTL::SITE *sites = CurrentSites(nsites);
        if (nsites)
        {
            SV defVar = *(Vars[sites[0]]);
            defVar = val;
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = defVar;
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
        return *this;
    }
    utl_BasicM &operator = (const utl_BasicM &ot)
    {
        SetExt(ot.Ext);
        SetSingleValueOT(ot);
        SetVoid(ot.IsVoid());
        if (ot.IsSingleValue())
            *this = GetSingleValue();
        else
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                *(Vars[sites[ii]]) = *(ot.Vars[sites[ii]]);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
        return *this;
    }
	utl_BasicM &operator += (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData += val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) += val;
	    return *this;
	}
	utl_BasicM &operator += (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData += ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) += *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator -= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData -= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) -= val;
	    return *this;
	}
	utl_BasicM &operator -= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData -= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) -= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator *= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData *= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) *= val;
	    return *this;
	}
	utl_BasicM &operator *= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData *= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) *= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator /= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData /= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) /= val;
	    return *this;
	}
	utl_BasicM &operator /= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData /= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) /= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator %= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData %= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) %= val;
	    return *this;
	}
	utl_BasicM &operator %= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData %= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) %= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator <<= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData <<= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) <<= val;
	    return *this;
	}
	utl_BasicM &operator <<= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData <<= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) <<= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator >>= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData >>= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) >>= val;
	    return *this;
	}
	utl_BasicM &operator >>= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData >>= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) >>= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator &= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData &= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) &= val;
	    return *this;
	}
	utl_BasicM &operator &= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData &= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) &= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator |= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData |= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) |= val;
	    return *this;
	}
	utl_BasicM &operator |= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData |= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) |= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	utl_BasicM &operator ^= (const DT & val)
	{
            if (IsSingleValue() == true)
                SingleValueData ^= val;
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) ^= val;
	    return *this;
	}
	utl_BasicM &operator ^= (const utl_BasicM &ot)
	{
            if (IsSingleValue() == true)
            {
                if (ot.IsSingleValue() == false)
                    UnsetSingleValue();
                else
                    SingleValueData ^= ot.SingleValueData;
            }
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) ^= *(ot.Vars[sites[ii]]);
	    return *this;
	}
	void RotateLeft(int bits, unsigned wordsize)
	{
            UnsetSingleValue();
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = Vars[sites[ii]] -> RotateLeft(bits, wordsize);
	}
	void RotateRight(int bits, unsigned wordsize)
	{
            UnsetSingleValue();
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		*(Vars[sites[ii]]) = Vars[sites[ii]] -> RotateRight(bits, wordsize);
	}
	bool AnyEqual(const utl_BasicM &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]]))
		    return true;
	    return false;
	}
	bool AnyLess(const utl_BasicM &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]]))
		    return true;
	    return false;
	}
	bool AnyLessOrEqual(const utl_BasicM &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]]))
		    return true;
	    return false;
	}
	bool AnyGreater(const utl_BasicM &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]]))
		    return true;
	    return false;
	}
	bool AnyGreaterOrEqual(const utl_BasicM &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]]))
		    return true;
	    return false;
	}
	const UTL::BoolM Equal(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) == *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM NotEqual(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) != *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM Less(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) < *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM LessOrEqual(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) <= *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM Greater(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) > *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM GreaterOrEqual(const utl_BasicM &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) >= *(ot.Vars[sites[ii]]))
		    temp[sites[ii]] = true;
	    return temp;
	}
	bool AnyEqual(const utl_BasicS<VT> &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) == ot.GetValue())
		    return true;
	    return false;
	}
	bool AnyLess(const utl_BasicS<VT> &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) < ot.GetValue())
		    return true;
	    return false;
	}
	bool AnyLessOrEqual(const utl_BasicS<VT> &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) <= ot.GetValue())
		    return true;
	    return false;
	}
	bool AnyGreater(const utl_BasicS<VT> &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) > ot.GetValue())
		    return true;
	    return false;
	}
	bool AnyGreaterOrEqual(const utl_BasicS<VT> &ot) const
	{
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) >= ot.GetValue())
		    return true;
	    return false;
	}
	const UTL::BoolM Equal(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) == ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM NotEqual(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) != ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM Less(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) < ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM LessOrEqual(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) <= ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM Greater(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) > ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	const UTL::BoolM GreaterOrEqual(const utl_BasicS<VT> &ot) const
	{
	    UTL::BoolM temp(false);
	    int nsites;
	    const UTL::SITE *sites = CurrentSites(nsites);
	    for (int ii = 0; ii < nsites; ii++)
		if (*(Vars[sites[ii]]) >= ot.GetValue())
		    temp[sites[ii]] = true;
	    return temp;
	}
	void LoadedSitesAssign(const utl_BasicM &ot)
	{
		SITES_CLEANUP _cleanup;
		*this = ot;
	}
        static utl_BasicM *ObtainObj()
        {
            INT * ret = new utl_BasicM();
            return ret;
        }
	static utl_BasicM *ObtainObj(const DT & v1)
	{
            INT * ret = new utl_BasicM(v1);
	    return ret;
	}
	static utl_BasicM *ObtainObjSV(const SV &ot)
	{
            INT * ret = new utl_BasicM(ot);
	    return ret;
	}
	static utl_BasicM *ObtainObjBasicM(const utl_BasicM &ot)
	{
            INT * ret = new utl_BasicM(ot);
	    return ret;
	}
	static utl_BasicM *ObtainObj(const utl_BasicM &ot)
        {
            return ObtainObjBasicM(ot);
        }
        virtual void Cleanup()
        {
            Ext.Clear();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                //BASIC_CONSTRUCT::Destruct<false>(Vars[sites[ii]]);
                Common<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>::Construct::Destruct<false>(Vars[sites[ii]]);
        }
        }
	virtual void Reclaim()							
	{ 
        delete this;
	}
	UTL::hdr_handle SmartCopy(utl_BasicM *&ptr) {
		SITES_CLEANUP _cleanup;
	    ptr = ObtainObjBasicM(*this);
	    DecCopys();
	    return ptr -> GetHandle(VT,UTL::SV_SCALAR_M);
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
            return SmartCopy((utl_BasicM *&)ptr);
        }

        // Slice helper - returns -1 if lengths are not the same for all sites
        static int SliceLength(const utl_BasicM & start, const utl_BasicM & end)
        {
            if (start.IsSingleValue() && end.IsSingleValue())
                return end.SingleValueData - start.SingleValueData;

	    int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            int length = *(end.Vars[sites[0]]) - *(start.Vars[sites[0]]);
            if (length < 0) return -1;
	    for (int ii = 1; ii < nsites; ii++)
            {
                if (*(end.Vars[sites[ii]]) - *(start.Vars[sites[ii]]) != length)
                    return -1;
            }
            return length;
        }

        bool SafeCopy(const utl_BasicM & ot)
        {
            *this = ot;
            return true;
        }

        // String Interface
        const UTL::IntM Length() const
        {
            UTL::IntM temp(0);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                temp[*site] = (*this)[*site].Length();
            return temp;
        }

        void Insert(const UTL::IntM &position, const UTL::StringM &ot)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Insert(position[*site], ot[*site]);
        }

        void Erase(const UTL::IntM &position, const UTL::IntM &length)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Erase(position[*site], length[*site]);
        }

        void Erase()
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
        	(*this)[*site].Erase();
        }

        void Replace(const UTL::IntM &position, const UTL::IntM& length, const UTL::StringM &ot)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Replace(position[*site], length[*site], ot[*site]);
        }

        const UTL::IntM Find(const UTL::StringM &ot) const
        {
            UTL::IntM temp(-1);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                temp[*site] = (*this)[*site].Find(ot[*site], 0);
            return temp;
        }

        const UTL::IntM Find(const UTL::StringM &ot, const UTL::IntM &position) const
        {
            UTL::IntM temp(-1);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                temp[*site] = (*this)[*site].Find(ot[*site], position[*site]);
            return temp;
        }

        const UTL::IntM RFind(const UTL::StringM &ot, const UTL::IntM &position) const
        {
            UTL::IntM temp(-1);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                temp[*site] = (*this)[*site].RFind(ot[*site], position[*site]);
            return temp;
        }

        const UTL::IntM RFind(const UTL::StringM &ot) const
        {
            UTL::IntM temp(-1);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
        	temp[*site] = (*this)[*site].RFind(ot[*site], UTL::StringEnd);
            return temp;
        }

        const UTL::StringM Substring(const UTL::IntM &position, const UTL::IntM &length) const
        {
            UTL::StringM temp("");
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
        	temp[*site] = (*this)[*site].Substring(position[*site], length[*site]);
            return temp;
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

        // String Interface
        void Reserve(size_t);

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
                BOOST_AUTO(ptr,COMMON::GetPtr(*Vars[sites[ii]]));
                if (ptr)
                    ptr->SetExt(Ext);
            }
        }

        // Single Value interface
        bool NeedsEvaluation() const { return (SingleValue && !utl_Sites::CheckTransaction(TransactionId)); }
        inline bool IsSingleValue() const { return (SingleValue && utl_Sites::CheckTransaction(TransactionId)); }
        UTL::SV_CONFIG GetDataConfig() const { return IsSingleValue() ? DataConfig : UTL::SV_SCALAR_M; }
        ST & GetSingleValue() { return SingleValueData; }
        ST GetSingleValue() const { return SingleValueData; }

        bool IsVoidValue() const
        {
            return false;
        }

        void ClearScalarValue()
        {
            UnsetSingleValue();
        }
   private:
	SV **Vars;
	ST Def;

        // Single Value variables
        UTL::SV_CONFIG DataConfig;
        // BasicM can only be M or S, no need to store any other type
        DT SingleValueData;
        bool SingleValue;
        utl_Sites::transaction_type TransactionId;

        inline void SetSingleValueST(ST Sval)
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
                BOOST_AUTO(optr,COMMON::GetPtr(ot));
                if (optr != NULL)
                {
                    SingleValueData = Def = (*optr).GetValue();
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                    TransactionId = utl_Sites::TransactionId();
                }
                else
                    UnsetSingleValue();
            }
        }
        inline void SetSingleValueOT(const utl_BasicM &ot)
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
            DataConfig = UTL::SV_SCALAR_M;
            TransactionId.second = 0;
        }

        SV GenNewDefaultVar() const;

    void GenVars(SV defVar)
    {
        int nsites;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        if (nsites > 0)
        {
            int sz = sites[nsites - 1] + 1;
            Vars = new SV *[sz];
            memset(Vars, char(NULL), sz * sizeof(SV *));
            for (int ii = 0; ii < nsites; ii++)
                Vars[sites[ii]] = new SV(defVar);
        }
    }
    // called upon change of loaded sites
    void RegenVars(int old_max_site)
    {
        UnsetSingleValue();
        int nsites;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        if (nsites > 0)
        {
            int sz = sites[nsites - 1] + 1;
            SV **temp = Vars;
            Vars = new SV *[sz];
            int ii = 0;
            memset(Vars, char(NULL), sz * sizeof(SV *));
            if (temp != NULL)
            {
                int num = (sz > old_max_site) ? old_max_site + 1 : sz;
                for (ii = 0; ii < nsites; ii++)
                {
                    if ((sites[ii] < num) && (temp[sites[ii]] != NULL))
                    {
                        Vars[sites[ii]] = temp[sites[ii]];
                        temp[sites[ii]] = NULL;
                    }
                }
                for (ii = 0; ii <= old_max_site; ii++)
                {
                    if (temp[ii] != NULL)
                    {
                        delete temp[ii];
                        temp[ii] = NULL;
                    }
                }
                delete[] temp;
            }
            SV newVar = GenNewDefaultVar();

            for (ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] == NULL)
                    Vars[sites[ii]] = new SV(newVar);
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

typedef utl_BasicM<UTL::SV_INT> utl_IntM;
typedef utl_BasicM<UTL::SV_UINT> utl_UnsignedM;
typedef utl_BasicM<UTL::SV_FLOAT> utl_FloatM;
typedef utl_BasicM<UTL::SV_BOOL> utl_BoolM;
typedef utl_BasicM<UTL::SV_STRING> utl_StringM;
typedef utl_BasicM<UTL::SV_ENUM> utl_EnumM;
typedef utl_BasicM<UTL::SV_OBJECT> utl_ObjectM;

// ***************************************************************************** 
// Specializations for utl_EnumM

template<> UTL::BasicEnumS utl_EnumM::GenNewDefaultVar() const;


// This outline must be after the specializations above to compile under 3.2.3
// GCC 3.4.6 does not have this problem
template<UTL::SV_TYPE VT> 
inline typename utl_BasicM<VT>::SV utl_BasicM<VT>::GenNewDefaultVar() const {
    SV new_var(Def);
    utl_BackDoor::SetSlaveBit(new_var, true);
    return new_var;
}

// Enum specializations
template<> inline const std::type_info *utl_EnumM::GetEnumType() const { return Ext.GetType(); }
template<> inline void utl_EnumM::SetEnumType(const std::type_info *type) { Ext.SetType(type); SetExt(Ext); }
template<> inline void utl_EnumM::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); SetExt(Ext); }
template<> inline UTL::StringS utl_EnumM::GetEnumName() const { return Ext.GetName().c_str(); }

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicM<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicM<VT>::GetEnumName() const { return UTL::UTL_VOID; }

// ***************************************************************************** 
// Specializations for utl_StringM

template<>
inline utl_StringM & utl_StringM::
operator += (const utl_SVDataContainer<UTL::SV_STRING,UTL::SV_SCALAR_M> & val)
{
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        *(Vars[sites[ii]]) += val;
    return *this;
}

template<>
inline utl_StringM & utl_StringM::
operator += (const utl_StringM &ot)
{
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        *(Vars[sites[ii]]) += *(ot.Vars[sites[ii]]);
    return *this;
}

template<> inline bool utl_BasicM<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicM<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicM<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

