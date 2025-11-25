#pragma once
// ****************************** Unison ***************************************
// VarM2DSupport.h
// Internal "M2D" structured variable definitions
// ****************************** Unison ***************************************

#include "VarSupport.h"
#include "BaseObjSupport.h"
#include "VarInternals.h"
#include "templates/VarCommonM1D.h"

// ***************************************************************************** 
// utl_BasicM2D class. ST is scalar type, VT is variable type (UTL::SV_TYPE), MV is
// multisite version of next lower variable level (M), and SV is siteless variable 
// type (S2D).

template<UTL::SV_TYPE VT> 
class utl_BasicM2D : public utl_BasicVar, public utl_BasicVarM<utl_BasicM2D<VT>> {
    private:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_M2D;
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_M>::external_type  BMV;
        typedef typename sv_traits::types<TYPE,UTL::SV_ARRAY_M1D>::external_type MV;
        typedef typename sv_traits::types<TYPE,UTL::SV_ARRAY_S2D>::external_type SV;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef CommonM1D<VT> COMMON;
		typedef UseSitesCleanup<UTL::SV_ARRAY_M2D> SITES_CLEANUP;

        typedef utl_BasicM2D INT;
    public:
        explicit utl_BasicM2D(int dim2 = 0, int dim1 = 0) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(dim2), DefDim1(dim1), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            if (dim2 && dim1)
                SetSingleValueST(0);
            GenVars(GenNewDefaultVar());
        }
        explicit utl_BasicM2D(int dim2, int dim1, const ST &val) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(val), DefDim2(dim2), DefDim1(dim1), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            if (dim2 && dim1)
                SetSingleValueST(val);
            GenVars(GenNewDefaultVar());
        }
        explicit utl_BasicM2D(int dim2, int dim1, const BMV &val) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(dim2), DefDim1(dim1), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            GenVarsNoInit();
            if (dim1 > 0 && dim2 > 0)
                *this = val;
        }
        explicit utl_BasicM2D(const utl_BasicM2D &ot) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(0), DefDim1(0), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            GenVarsNoInit();
            *this = ot;
        }
        explicit utl_BasicM2D(const SV & ot) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(0), DefDim1(0), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            GenVarsNoInit();
            *this = ot;
        }
        explicit utl_BasicM2D(const MV & ot) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(0), DefDim1(0), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            GenVarsNoInit();
            *this = ot;
        }
        template<class T>
        explicit utl_BasicM2D(size_t dim2, size_t dim1, const T * arr) : utl_BasicVar(VT, UTL::SV_ARRAY_M2D), Def(ST()), DefDim2(dim2), DefDim1(dim1), Vars(NULL), Parent(NULL), IsRef(false), SingleValue(false), DataConfig(UTL::SV_ARRAY_M2D), TransactionId()
        {
            GenVarsNoInit();
            Resize(dim2, dim1, arr);
        }
        virtual ~utl_BasicM2D()
        { 
            SetParent(NULL);
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                delete Vars[sites[ii]];
            }
            delete [] Vars;
        }
        inline virtual const UTL::StringS GetText() const
        {
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        inline virtual void Print(std::ostream & st = std::cout) const
        { 
            iPrint(st);
        }
        inline virtual void CopyContent(const utl_BasicVar &ot)                        
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_ARRAY_M2D))
                *this = *((utl_BasicM2D *)&ot);
        }
        inline virtual bool Compare(const utl_BasicVar &ot) const
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_ARRAY_M2D))
                return (*this == *((utl_BasicM2D *)&ot));
            return false;
        }
        inline virtual bool AddRef(utl_BasicRef &ref) const
        {
            return false;
        }
        inline virtual bool DelRef(utl_BasicRef &ref) const
        {
            return false;
        }
        inline virtual int GetDimension(int dim) const // dim 0 is number of dimensions, dim 1 - 3 are dimension sizes
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);

	    if (nsites == 0)
		return 0;

            return (dim == 0) ? 2 : Vars[sites[0]]->GetSize(dim - 1);
        }
        inline virtual const utl_SVHdr *GetSiteHdr(UTL::SITE site) const
        {
            if (utl_Sites::ValidLoadedSite(site))
                return utl_BackDoor::GetHeader(*(Vars[site]));
            return NULL;
        }
        inline virtual utl_SVHdr *GetSiteHdr(UTL::SITE site)
        {
            UnsetSingleValue();
            if (utl_Sites::ValidLoadedSite(site))
                return utl_BackDoor::GetHeader(*(Vars[site]));
            return NULL;
        }
        inline void SetValue(int index, const MV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                (*(Vars[sites[ii]]))[index] = val[sites[ii]];
        }
        inline void SetValue(int index1, int index2, const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                (*(Vars[sites[ii]]))[index1][index2] = val[sites[ii]];
        }
                                                // Special operators
        inline SV &operator [] (UTL::SITE site)
        {
            UnsetSingleValue();
            if (utl_Sites::ValidLoadedSite(site))
            {
                SV & ret = *(Vars[site]);
                utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(ret);
                if (rhd.RD.GetPtr() == NULL)
                {
                    utl_BasicS2D<VT> * ptr = utl_BasicS2D<VT>::ObtainObj(DefDim2,DefDim1,Def);
                    ptr->SetExt(GetExt());
                    ptr->SetVoid(true);
                    rhd.RD.GetPtr() = ptr;
                }
                else
                {
                    utl_BasicS2D<VT> * ptr = Common<VT,UTL::SV_ARRAY_S2D>::GetPtr(ret);
                    Common<VT,UTL::SV_ARRAY_S2D>::SmartCopyCheck(&ret,ptr);
                }
                return ret;
            }
            utl_SVReportError(UTL_ERR_INVALID_SITE, site, "Invalid site");
            static SV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
        inline const SV operator [] (UTL::SITE site) const
        {
            if (utl_Sites::ValidLoadedSite(site))
                return *(Vars[site]);
            utl_SVReportError(UTL_ERR_INVALID_SITE, site, "Invalid site");
            return UTL::UTL_VOID;
        }
        inline const MV operator [] (int index) const
        {
            if (DefDim2*DefDim1 == 0)
            {
                utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index into array of size 0");
                return UTL::UTL_VOID;
            }
            if (index >= DefDim2)
            {
                utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
                return UTL::UTL_VOID;
            }
            MV temp;
            utl_BasicM1D<VT> *ptr = dynamic_cast<utl_BasicM1D<VT> *>(utl_BackDoor(temp).GetRawPtr());
            // Copy Ext
            if (ptr)
                ptr->SetExt(Ext);
            else
                utl_SVReportError(UTL_ERR_INTERNAL, "Invalid M2D");

            ptr->Resize(DefDim1,UTL::SV_CONTENT_LOSE);

            if (IsVoid())
                ptr->SetVoid(true);
            else if (SingleValue)
                temp = SingleValueData;
            else if (DefDim1)
            {
                int nsites;
                const UTL::SITE *sites = CurrentSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BasicS2D<VT> *sptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*(Vars[sites[ii]])).GetRawPtr());
                    utl_BasicS1D<VT> *tsptr = dynamic_cast<utl_BasicS1D<VT> *>(utl_BackDoor(temp[sites[ii]]).GetRawPtr());
                    if (!sptr || sptr->IsVoid())
                        tsptr->SetVoid(true);
                    else if (sptr->IsSingleValue())
                        (*tsptr) = sptr->GetSingleValue();
                    else
                        sptr -> CopySubArray(tsptr -> GetArray(), index);
                }
            }
            return temp;
        }
                                                        // Unary operators
        inline utl_BasicM2D &operator ++ (int)
        {
            if (SingleValue)
                ++SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                (*(Vars[sites[ii]]))++;
            return *this;
        }
        inline utl_BasicM2D &operator ++ ()
        {
            if (SingleValue)
                ++SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                ++(*(Vars[sites[ii]]));
            return *this;
        }
        inline utl_BasicM2D &operator -- (int)
        {
            if (SingleValue)
                --SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                (*(Vars[sites[ii]]))--;
            return *this;
        }
        inline utl_BasicM2D &operator -- ()
        {
            if (SingleValue)
                --SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                --(*(Vars[sites[ii]]));
            return *this;
        }
        inline void operator ~ ()
        {
            if (SingleValue)
                SingleValueData = ~SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) = ~(*(Vars[sites[ii]]));
        }
        inline void operator - ()
        {
            if (SingleValue)
                SingleValueData = -SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) = -(*(Vars[sites[ii]]));
        }
        inline void operator + ()
        {
            if (SingleValue)
                SingleValueData = +SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) = +(*(Vars[sites[ii]]));
        }
        inline void operator ! ()
        {
            if (SingleValue)
                SingleValueData = !SingleValueData;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) = !(*(Vars[sites[ii]]));
        }
                                                // Conditional operators
        inline bool operator == (const ST &val) const
        {
            if (SingleValue)
                return SingleValueData == val;

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == val) == false)
                    return false;
            return true;
        }
        inline bool operator == (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == ot) == false)
                    return false;
            return true;
        }
        inline bool operator == (const BMV &ot) const
        {
            const utl_BasicM<VT> *optr = dynamic_cast<const utl_BasicM<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                return SingleValueData == optr->GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator == (const utl_BasicM<VT> &ot) const
        {
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData == ot.GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) == ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator == (const utl_BasicM2D &ot) const
        {
            if (this == &ot)
                return true;
            if (ot.GetSize(1) == GetSize(1) && ot.GetSize(2) == GetSize(2))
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
            return false;
        }
        inline bool operator < (const ST &val) const
        {
            if (SingleValue)
                return SingleValueData < val;

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < val) == false)
                    return false;
            return true;
        }
        inline bool operator < (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < ot) == false)
                    return false;
            return true;
        }
        inline bool operator < (const BMV &ot) const
        {
            const utl_BasicM<VT> *optr = dynamic_cast<const utl_BasicM<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                return SingleValueData < optr->GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator < (const utl_BasicM<VT> &ot) const
        {
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData < ot.GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) < ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator < (const utl_BasicM2D &ot) const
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
        inline bool operator <= (const ST &val) const
        {
            if (SingleValue)
                return SingleValueData <= val;

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= val) == false)
                    return false;
            return true;
        }
        inline bool operator <= (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= ot) == false)
                    return false;
            return true;
        }
        inline bool operator <= (const BMV &ot) const
        {
            const utl_BasicM<VT> *optr = dynamic_cast<const utl_BasicM<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                return SingleValueData <= optr->GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator <= (const utl_BasicM<VT> &ot) const
        {
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData <= ot.GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) <= ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator <= (const utl_BasicM2D &ot) const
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
        inline bool operator > (const ST &val) const
        {
            if (IsSingleValue())
                return SingleValueData > val;

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > val) == false)
                    return false;
            return true;
        }
        inline bool operator > (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > ot) == false)
                    return false;
            return true;
        }
        inline bool operator > (const BMV &ot) const
        {
            const utl_BasicM<VT> *optr = dynamic_cast<const utl_BasicM<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                return SingleValueData > optr->GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator > (const utl_BasicM<VT> &ot) const
        {
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData > ot.GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) > ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator > (const utl_BasicM2D &ot) const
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
        inline bool operator >= (const ST &val) const
        {
            if (IsSingleValue())
                return SingleValueData >= val;

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= val) == false)
                    return false;
            return true;
        }
        inline bool operator >= (const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= ot) == false)
                    return false;
            return true;
        }
        inline bool operator >= (const BMV &ot) const
        {
            const utl_BasicM<VT> *optr = dynamic_cast<const utl_BasicM<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (optr && IsSingleValue() && optr->IsSingleValue() == UTL::SV_SCALAR_S)
                return SingleValueData >= optr->GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator >= (const utl_BasicM<VT> &ot) const
        {
            if (IsSingleValue() && ot.IsSingleValue())
                return SingleValueData >= ot.GetSingleValue();

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if ((*(Vars[sites[ii]]) >= ot[sites[ii]]) == false)
                    return false;
            return true;
        }
        inline bool operator >= (const utl_BasicM2D &ot) const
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
                                                // Assignment operators
        inline utl_BasicM2D &operator = (const ST &val)
        {
            if (DefDim2*DefDim1 == 0)
            {
                if (!InSmartCopyContext::InSmartCopy())
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
                return *this;
            }

            SetSingleValueST(val);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            if (nsites)
            {
                SV var = *(Vars[sites[0]]);
                var = val;
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    *(Vars[sites[ii]]) = var;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            return *this;
        }
        inline utl_BasicM2D &operator = (const BMV &val)
        {
            if (DefDim2*DefDim1 == 0)
            {
                if (!InSmartCopyContext::InSmartCopy())
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
                return *this;
            }

            SetSingleValueBMV(val);
            if (IsSingleValue())
                *this = GetSingleValue();
            else
            {
                int nsites;
                const UTL::SITE *sites = CurrentSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    *(Vars[sites[ii]]) = val[sites[ii]];
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            return *this;
        }
        inline utl_BasicM2D &operator = (const SV &ot)
        {
            const utl_BasicS2D<VT> *ptr = (const utl_BasicS2D<VT> *)utl_BackDoor(ot).GetRawPtr();
            // Only resize if ot has a different size
            if (ptr && (ptr->GetSize(2) != DefDim2 || ptr->GetSize(1) != DefDim1))
                Resize(ptr->GetSize(2),ptr->GetSize(1),Def,UseActiveSites() ? UTL::SV_CONTENT_KEEP : UTL::SV_CONTENT_LOSE);

            if (DefDim2*DefDim1 == 0)
            {
                if (!InSmartCopyContext::InSmartCopy())
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
                return *this;
            }

            if (ptr)
                SetExt(ptr->GetExt());
            else
            {
                Ext.Clear();
                SetExt(Ext);
            }

            SetSingleValueSV(ot);
            if (IsSingleValue())
                *this = GetSingleValue();
            else
            {
                int nsites;
                const UTL::SITE *sites = CurrentSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    *(Vars[sites[ii]]) = ot;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            DefDim1 = ot.GetSize(1);
            DefDim2 = ot.GetSize(2);
            return *this;
        }
        inline utl_BasicM2D &operator = (const MV &ot)
        {
            utl_BackDoor obd(ot);
            utl_BasicM1D<VT> *optr = (utl_BasicM1D<VT> *) obd.GetPtr(VT, UTL::SV_ARRAY_M1D);
            if (optr != NULL && optr->IsSingleValue())
            {
                Resize(1,ot.GetSize(),optr->GetSingleValue(),UTL::SV_CONTENT_LOSE);
                return *this;
            }
            Resize(1,ot.GetSize(),UTL::SV_CONTENT_LOSE);
            UnsetSingleValue();

            if (DefDim2*DefDim1 == 0)
            {
                if (!InSmartCopyContext::InSmartCopy())
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to assign to array with no size");
                return *this;
            }

            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                if (ot[sites[ii]].GetDataConfig() == UTL::SV_SCALAR_S)
                    (*(Vars[sites[ii]])) = ot[sites[ii]].GetScalarValue();
                else
                    (*(Vars[sites[ii]]))[0] = ot[sites[ii]];
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            return *this;
        }
        inline utl_BasicM2D &operator = (const utl_BasicM2D &ot)
        {
            SetVoid(ot.IsVoid());
            SetExt(ot.Ext);
            if (ot.DefDim2 != DefDim2 || ot.DefDim1 != DefDim1)
                Resize(ot.DefDim2,ot.DefDim1,ot.Def,UseActiveSites() ? UTL::SV_CONTENT_KEEP : UTL::SV_CONTENT_LOSE);

            SetSingleValueOT(ot);
            if (DefDim2*DefDim1 == 0)
                return *this;

            if (IsSingleValue())
                *this = GetSingleValue();
            else
            {
                int nsites;
                const UTL::SITE *sites = CurrentSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    *(Vars[sites[ii]]) = ot[sites[ii]];
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            return *this;
        }
        inline utl_BasicM2D &operator += (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData += val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += val;
            return *this;
        }
        inline utl_BasicM2D &operator += (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += ot;
            return *this;
        }
        inline utl_BasicM2D &operator += (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) += val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator += (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator -= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData -= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= val;
            return *this;
        }
        inline utl_BasicM2D &operator -= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= ot;
            return *this;
        }
        inline utl_BasicM2D &operator -= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) -= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator -= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator *= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData *= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) *= val;
            return *this;
        }
        inline utl_BasicM2D &operator *= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) *= ot;
            return *this;
        }
        inline utl_BasicM2D &operator *= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) *= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator *= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator /= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData /= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) /= val;
            return *this;
        }
        inline utl_BasicM2D &operator /= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) /= ot;
            return *this;
        }
        inline utl_BasicM2D &operator /= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) /= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator /= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator %= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData %= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) %= val;
            return *this;
        }
        inline utl_BasicM2D &operator %= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) %= ot;
            return *this;
        }
        inline utl_BasicM2D &operator %= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) %= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator %= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator <<= (unsigned val)
        {
            if (IsSingleValue() == true)
                SingleValueData <<= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) <<= val;
            return *this;
        }
        inline utl_BasicM2D &operator <<= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) <<= ot;
            return *this;
        }
        inline utl_BasicM2D &operator <<= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) <<= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator <<= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator >>= (unsigned val)
        {
            if (IsSingleValue() == true)
                SingleValueData >>= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) >>= val;
            return *this;
        }
        inline utl_BasicM2D &operator >>= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) >>= ot;
            return *this;
        }
        inline utl_BasicM2D &operator >>= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) >>= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator >>= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator &= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData &= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) &= val;
            return *this;
        }
        inline utl_BasicM2D &operator &= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) &= ot;
            return *this;
        }
        inline utl_BasicM2D &operator &= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) &= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator &= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator |= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData |= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) |= val;
            return *this;
        }
        inline utl_BasicM2D &operator |= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) |= ot;
            return *this;
        }
        inline utl_BasicM2D &operator |= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) |= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator |= (const utl_BasicM2D &ot)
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
        inline utl_BasicM2D &operator ^= (const ST &val)
        {
            if (IsSingleValue() == true)
                SingleValueData ^= val;
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) ^= val;
            return *this;
        }
        inline utl_BasicM2D &operator ^= (const SV &ot)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) ^= ot;
            return *this;
        }
        inline utl_BasicM2D &operator ^= (const BMV &val)
        {
            UnsetSingleValue();
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                *(Vars[sites[ii]]) ^= val[sites[ii]];
            return *this;
        }
        inline utl_BasicM2D &operator ^= (const utl_BasicM2D &ot)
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
                                                // Services
        inline void Slice(utl_BasicM2D &res, int start, int end)
        {
            UnsetSingleValue();
            res.UnsetSingleValue();
            res.SetParent(this,true);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                UTL::SITE site = sites[ii];
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[site]).GetRawPtr());
                utl_BasicS2D<VT> * rsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*(res.Vars[site])).GetRawPtr());
                
                Common<VT,UTL::SV_ARRAY_S2D>::SmartCopyCheck(Vars[site],vsptr);
                Common<VT,UTL::SV_ARRAY_S2D>::SmartCopyCheck(res.Vars[site],rsptr);
                vsptr->UnsetSingleValue();

                rsptr->GetSlice(*vsptr, start, end);
                utl_BackDoor::SetRefBit(*(res.Vars[site]), true);
                rsptr->IncRefs();
                rsptr->DecCopys();
            }
            if (nsites > 0)
            {
                res.DefDim1 = DefDim1;
                res.DefDim2 = (end - start) + 1;
            }
        }
        inline void Slice(utl_BasicM2D &res, int start, int end) const
        {
            res.SetSingleValueOT(*this);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                UTL::SITE site = sites[ii];
                utl_BackDoor::SetSlaveBit(*Vars[site], false);
                utl_BackDoor::SetSlaveBit(res[site], false);
                res[site] = Vars[site] -> Slice(start, end);
                utl_BackDoor::SetSlaveBit(*Vars[site], true);
                utl_BackDoor::SetSlaveBit(res[site], true);
            }
            if (nsites > 0)
            {
                res.DefDim1 = DefDim1;
                res.DefDim2 = (end - start) + 1;
            }
        }
        inline bool Slice(utl_BasicM2D &res, const utl_BasicM<UTL::SV_INT> & start, const utl_BasicM<UTL::SV_INT> & end)
        {
            int size = utl_BasicM<UTL::SV_INT>::SliceLength(start,end);
            if (size < 0)
                return false;

            UnsetSingleValue();
            res.Resize(DefDim1,size+1,UTL::SV_CONTENT_LOSE);
            res.UnsetSingleValue();
            res.SetParent(this,true);
            {
                int nsites;
                const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    UTL::SITE site = sites[ii];
                    utl_BasicS2D<VT> * rsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*(res.Vars[site])).GetRawPtr());
                    Common<VT,UTL::SV_ARRAY_S2D>::SmartCopyCheck(res.Vars[site],rsptr);
                    if (rsptr)
                        rsptr->SetVoid(true);
                }
            }
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                UTL::SITE site = sites[ii];
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[site]).GetRawPtr());
                utl_BasicS2D<VT> * rsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*(res.Vars[site])).GetRawPtr());

                Common<VT,UTL::SV_ARRAY_S2D>::SmartCopyCheck(Vars[site],vsptr);
                vsptr->UnsetSingleValue();

                rsptr->SetVoid(false);
                rsptr->GetSlice(*vsptr, start[site], end[site]);
                utl_BackDoor::SetRefBit(*(res.Vars[site]), true);
                rsptr->IncRefs();
                rsptr->DecCopys();
            }
            if (nsites > 0)
            {
                res.DefDim1 = DefDim1;
                res.DefDim2 = size + 1;
            }
            return true;
        }
        inline bool Slice(utl_BasicM2D &res, const utl_BasicM<UTL::SV_INT> & start, const utl_BasicM<UTL::SV_INT> & end) const
        {
            int size = utl_BasicM<UTL::SV_INT>::SliceLength(start,end);
            if (size < 0)
                return false;

            res.Resize(DefDim1,size+1,UTL::SV_CONTENT_LOSE);
            res.SetSingleValueOT(*this);
            {
                int nsites;
                const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
                for (int ii = 0; ii < nsites; ii++)
                {
                    UTL::SITE site = sites[ii];
                    res[site] = UTL::UTL_VOID;
                }
            }
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                UTL::SITE site = sites[ii];
                utl_BackDoor::SetSlaveBit(*Vars[site], false);
                utl_BackDoor::SetSlaveBit(res[site], false);
                res[site] = Vars[site] -> Slice((int)(start[site]), (int)(end[site]));
                utl_BackDoor::SetSlaveBit(*Vars[site], true);
                utl_BackDoor::SetSlaveBit(res[site], true);
            }
            if (nsites > 0)
            {
                res.DefDim1 = DefDim1;
                res.DefDim2 = size + 1;
            }
            return true;
        }
        inline int GetSize(int dim) const
        {
            switch(dim) {
                case 0:         return (DefDim2 * DefDim1);
                case 1:         return DefDim1;
                case 2:         return DefDim2;
                default:
                    break;
            }
            return 0;
        }
        inline void Resize(int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            ST init = ST();
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE)
                SetSingleValueST(init);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            SetVoid(false);
            for (int ii = 0; ii < nsites; ii++) {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
            }
            if (nsites && IsSingleValue())
            {
                SV defVar = (*Vars[sites[0]]);
                utl_BackDoor::SetSlaveBit(defVar, false);
                defVar.Resize(dim2,dim1,init,content);
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    (*Vars[sites[ii]]) = defVar;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            else
            {
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    Vars[sites[ii]] -> Resize(dim2, dim1, init, content);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
        }
        inline void Resize(int dim2, int dim1, const BMV &init, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE)
                SetSingleValueBMV(init);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            SetVoid(false);
            if (nsites)
            {
                Def = init[sites[0]];
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                    if (vsptr && vsptr->GetIsRef())
                    {
                        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                        break;
                    }
                }

                if (IsSingleValue())
                {
                    SV defVar = (*Vars[sites[0]]);
                    utl_BackDoor::SetSlaveBit(defVar, false);
                    defVar.Resize(dim2,dim1,GetSingleValue(),content);

                    for (int ii = 0; ii < nsites; ii++) {
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                        (*Vars[sites[ii]]) = defVar;
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
                }
                else
                {
                    for (int ii = 0; ii < nsites; ii++) {
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                        Vars[sites[ii]] -> Resize(dim2, dim1, init[sites[ii]], content);
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
        }
        inline void Resize(int dim2, int dim1, const ST &init, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE) {
                if (dim1 && dim2)
                    SetSingleValueST(init);
                else
                    UnsetSingleValue();         // needed on single value Resize to not trip off operator equal for an empty array
            }
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            SetVoid(false);
            for (int ii = 0; ii < nsites; ii++) {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
            }
            if (IsSingleValue())
            {
                SV defVar = (*Vars[sites[0]]);
                utl_BackDoor::SetSlaveBit(defVar, false);
                defVar.Resize(dim2,dim1,GetSingleValue(),content);

                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    (*Vars[sites[ii]]) = defVar;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            else
            {
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    Vars[sites[ii]] -> Resize(dim2, dim1, init, content);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
            Def = init;
        }
        template<class T>
        inline void Resize(size_t dim2, size_t dim1, const T * arr)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (nsites)
            {
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                    if (vsptr && vsptr->GetIsRef())
                    {
                        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                        break;
                    }
                }
                DefDim1 = dim1;
                DefDim2 = dim2;
                SV defVar = *Vars[sites[0]];
                BOOST_AUTO(ptr,COMMON::GetPtr(defVar));
                if (ptr)
                    ptr->Resize(dim2, dim1, arr);

                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    (*Vars[sites[ii]]) = defVar;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
        }
        // Specialized for enums:
        void Resize(const std::type_info &type, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            ST init = ST();
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE)
                SetSingleValueST(init);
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
            {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
            }
            if (IsSingleValue())
            {
                SV defVar = (*Vars[sites[0]]);
                utl_BackDoor::SetSlaveBit(defVar, false);
                defVar.Resize(type,dim2,dim1,init,content);

                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    (*Vars[sites[ii]]) = defVar;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            else
            {
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    Vars[sites[ii]] -> Resize(type, dim2, dim1, init, content);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
        }
        void Resize(const std::type_info &type, int dim2, int dim1, const ST &init, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE) {
                if (dim1 && dim2)
                    SetSingleValueST(init);
                else
                    UnsetSingleValue();         // needed on single value Resize to not trip off operator equal for an empty array
            }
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
            {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
            }
            if (IsSingleValue())
            {
                SV defVar = (*Vars[sites[0]]);
                utl_BackDoor::SetSlaveBit(defVar, false);
                defVar.Resize(type,dim2,dim1,GetSingleValue(),content);

                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    (*Vars[sites[ii]]) = defVar;
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            else
            {
                for (int ii = 0; ii < nsites; ii++) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    Vars[sites[ii]] -> Resize(type, dim2, dim1, init, content);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
            Def = init;
        }
        void Resize(const std::type_info &type, int dim2, int dim1, const BMV &init, UTL::SV_CONTENT content)
        {
            if (dim2 * dim1 == 0)
                dim2 = dim1 = 0;
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE)
                SetSingleValueBMV(init);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }
    
            SetVoid(false);
            if (nsites)
            {
                Def = init[sites[0]];
                for (int ii = 0; ii < nsites; ii++)
                {
                    utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                    if (vsptr && vsptr->GetIsRef())
                    {
                        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                        break;
                    }
                }
    
                if (IsSingleValue())
                {
                    SV defVar = (*Vars[sites[0]]);
                    utl_BackDoor::SetSlaveBit(defVar, false);
                    defVar.Resize(type,dim2,dim1,GetSingleValue(),content);
    
                    for (int ii = 0; ii < nsites; ii++) {
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                        (*Vars[sites[ii]]) = defVar;
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
                }
                else
                {
                    for (int ii = 0; ii < nsites; ii++) {
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                        Vars[sites[ii]] -> Resize(type, dim2, dim1, init[sites[ii]], content);
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
                }
            }
            DefDim1 = dim1;
            DefDim2 = dim2;
        }
        // End specialization
        inline bool UseArrayFrom(utl_BasicM1D<VT> *ot)
        {
            if ((ot == NULL) || (ot -> GetSize() == 0))
                return false;
            bool good = true;
            UnsetSingleValue();
            SetVoid(false);
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                utl_BackDoor::ForceSmartCopy(*(ot -> Vars[sites[ii]]));
                utl_BackDoor::ForceSmartCopy(*Vars[sites[ii]]);
            }
            for (int ii = 0; ii < nsites; ii++) {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                utl_BasicS1D<VT> * ovsptr = dynamic_cast<utl_BasicS1D<VT> *>(utl_BackDoor(*(ot -> Vars[sites[ii]])).GetRawPtr());
                if (vsptr && ovsptr) {
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                    vsptr -> UseArrayFrom(*ovsptr);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
                else
                    good = false;
            }
            DefDim1 = ot -> GetSize();
            DefDim2 = 1;
            return good;
        }
        inline void ResizeDim(int dim, int size, UTL::SV_CONTENT content)
        {
            ST init = ST();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE)
                SetSingleValueST(init);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            for (int ii = 0; ii < nsites; ii++) {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                Vars[sites[ii]] -> ResizeDimension(dim, size, content);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            switch(dim) {
                case 1:
                    DefDim1 = size;
                    break;
                case 2:
                    DefDim2 = size;
                    break;
                default:
                    break;
            }
        }
        inline void ResizeDim(int dim, int size, const ST &init, UTL::SV_CONTENT content)
        {
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (init != GetSingleValue())
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE) {
                if (dim && size)
                    SetSingleValueST(init);
                else
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
            {
                // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
                // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
                UnsetSingleValue();
                for (int i1 = 0; i1 < nsites; i1++)
                    utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
            }

            for (int ii = 0; ii < nsites; ii++) {
                utl_BasicS2D<VT> * vsptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (vsptr && vsptr->GetIsRef())
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                    break;
                }
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                Vars[sites[ii]] -> ResizeDimension(dim, size, init, content);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
            switch(dim) {
                case 1:
                    DefDim1 = size;
                    break;
                case 2:
                    DefDim2 = size;
                    break;
                default:
                    break;
            }
        }
        inline bool AnyEqual(const ST &val) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyEqual(val))
                    return true;
            return false;
        }
        inline bool AnyEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyEqual(ot))
                    return true;
            return false;
        }
        inline bool AnyEqual(const BMV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyEqual(const utl_BasicM<VT> &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyEqual(const utl_BasicM2D &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyEqual(*(ot.Vars[sites[ii]])))
                    return true;
            return false;
        }
        inline bool AnyLess(const ST &val) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLess(val))
                    return true;
            return false;
        }
        inline bool AnyLess(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLess(ot))
                    return true;
            return false;
        }
        inline bool AnyLess(const BMV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLess(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyLess(const utl_BasicM<VT> &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLess(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyLess(const utl_BasicM2D &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLess(*(ot.Vars[sites[ii]])))
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const ST &val) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLessOrEqual(val))
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLessOrEqual(ot))
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const BMV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLessOrEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const utl_BasicM<VT> &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLessOrEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const utl_BasicM2D &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyLessOrEqual(*(ot.Vars[sites[ii]])))
                    return true;
            return false;
        }
        inline bool AnyGreater(const ST &val) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreater(val))
                    return true;
            return false;
        }
        inline bool AnyGreater(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreater(ot))
                    return true;
            return false;
        }
        inline bool AnyGreater(const BMV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreater(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyGreater(const utl_BasicM<VT> &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreater(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyGreater(const utl_BasicM2D &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreater(*(ot.Vars[sites[ii]])))
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const ST &val) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreaterOrEqual(val))
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const SV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreaterOrEqual(ot))
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const BMV &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreaterOrEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const utl_BasicM<VT> &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreaterOrEqual(ot[sites[ii]]))
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const utl_BasicM2D &ot) const
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                if (Vars[sites[ii]] -> AnyGreaterOrEqual(*(ot.Vars[sites[ii]])))
                    return true;
            return false;
        }
        inline const UTL::BoolM2D Equal(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Equal(val);
            return temp;
        }
        inline const UTL::BoolM2D Equal(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Equal(ot);
            return temp;
        }
        inline const UTL::BoolM2D Equal(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Equal(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Equal(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Equal(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Equal(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Equal(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline const UTL::BoolM2D NotEqual(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> NotEqual(val);
            return temp;
        }
        inline const UTL::BoolM2D NotEqual(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> NotEqual(ot);
            return temp;
        }
        inline const UTL::BoolM2D NotEqual(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> NotEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D NotEqual(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> NotEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D NotEqual(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> NotEqual(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline const UTL::BoolM2D Less(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Less(val);
            return temp;
        }
        inline const UTL::BoolM2D Less(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Less(ot);
            return temp;
        }
        inline const UTL::BoolM2D Less(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Less(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Less(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Less(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Less(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Less(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline const UTL::BoolM2D LessOrEqual(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> LessOrEqual(val);
            return temp;
        }
        inline const UTL::BoolM2D LessOrEqual(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> LessOrEqual(ot);
            return temp;
        }
        inline const UTL::BoolM2D LessOrEqual(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> LessOrEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D LessOrEqual(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> LessOrEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D LessOrEqual(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> LessOrEqual(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline const UTL::BoolM2D Greater(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Greater(val);
            return temp;
        }
        inline const UTL::BoolM2D Greater(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Greater(ot);
            return temp;
        }
        inline const UTL::BoolM2D Greater(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Greater(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Greater(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Greater(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D Greater(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> Greater(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline const UTL::BoolM2D GreaterOrEqual(const ST &val) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GreaterOrEqual(val);
            return temp;
        }
        inline const UTL::BoolM2D GreaterOrEqual(const SV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GreaterOrEqual(ot);
            return temp;
        }
        inline const UTL::BoolM2D GreaterOrEqual(const BMV &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GreaterOrEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D GreaterOrEqual(const utl_BasicM<VT> &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GreaterOrEqual(ot[sites[ii]]);
            return temp;
        }
        inline const UTL::BoolM2D GreaterOrEqual(const utl_BasicM2D &ot) const
        {
            UTL::BoolM2D temp(DefDim2,DefDim1);
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
                temp[sites[ii]] = Vars[sites[ii]] -> GreaterOrEqual(*(ot.Vars[sites[ii]]));
            return temp;
        }
        inline void LoadedSitesAssign(const utl_BasicM2D &ot)
        {
			SITES_CLEANUP _cleanup;
			*this = ot;
        }
        inline static utl_BasicM2D *ObtainObj(int dim2 = 0, int dim1 = 0)
        {
            INT * ret = new utl_BasicM2D(dim2, dim1);
            return ret;
        }
        inline static utl_BasicM2D *ObtainObj(int dim2, int dim1, const ST &v1)
        {
            INT * ret = new utl_BasicM2D(dim2, dim1, v1);
            return ret;
        }
        inline static utl_BasicM2D *ObtainObj(int dim2, int dim1, const BMV &v1)
        {
            if (!v1.Valid())
                return NULL;

            INT * ret = new utl_BasicM2D(dim2, dim1, v1);
            return ret;
        }
        template<class T>
        inline static utl_BasicM2D *ObtainObj(size_t dim2, size_t dim1, const T * arr)
        {
            INT * ret = new utl_BasicM2D(dim2, dim1, arr);
            return ret;
        }
        inline static utl_BasicM2D *ObtainObj(const utl_BasicM2D &ot)
        {
            INT * ret = new utl_BasicM2D(ot);
            return ret;
        }
        inline static utl_BasicM2D *ObtainObjSV(const SV &ot)
        {
            if (!ot.Valid())
                return NULL;

            INT * ret = new utl_BasicM2D(ot);
            return ret;
        }
        inline static utl_BasicM2D *ObtainObj(const SV &ot)
        {
            return ObtainObjSV(ot);
        }
        inline static utl_BasicM2D *ObtainObj(const MV &ot)
        {
            if (!ot.Valid())
                return NULL;

            INT * ret = new utl_BasicM2D(ot);
            return ret;
        }
        inline virtual void Cleanup()
        {
            UnsetSingleValue();
            Ext.Clear();
            Def = ST();
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                BASIC_CONSTRUCT::Destruct<false>(Vars[sites[ii]]);
                utl_BackDoor::SetRefBit(*(Vars[sites[ii]]), false);
            }
        }
        inline virtual void Reclaim()                                                  
        { 
            delete this;
        }
        inline UTL::hdr_handle SmartCopy(utl_BasicM2D *&ptr) {
            InSmartCopyContext smartCopyContext;
            SITES_CLEANUP _cleanup;
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,UTL::SV_ARRAY_M2D);
        }
        inline virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
        {
            UnsetSingleValue();
            return Vars[site];
        }
        inline virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
        {
            return Vars[site];
        }
        inline virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_BasicM2D *&)ptr);
        }

        bool SafeCopy(const utl_BasicM2D & ot)
        {
            *this = ot;
            return true;
        }

        // String Interface
        const UTL::IntM2D Length() const
        {
            UTL::IntM2D temp(GetSize(2),GetSize(1),0);
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                temp[*site] = (*this)[*site].Length();
            return temp;
        }

        void Insert(const UTL::IntM &position, const UTL::StringM &ot)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Insert(position[*site], ot[*site]);
        }

        void Erase(const UTL::IntM1D &position, const UTL::IntM1D &length)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Erase(position[*site], length[*site]);
        }

        void Erase()
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
        	(*this)[*site].Erase();
        }

        void Replace(const UTL::IntM &position, const UTL::IntM & length, const UTL::StringM &ot)
        {
            for (UTL::SiteIter site = UTL::ActiveSites.Begin(); !site.End(); ++site)
                (*this)[*site].Replace(position[*site], length[*site], ot[*site]);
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
        inline EXTTYPE &GetExt() { return Ext; }
        inline const EXTTYPE &GetExt() const { return Ext; }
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
                utl_BasicS2D<VT> * ptr = dynamic_cast<utl_BasicS2D<VT> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
                if (ptr)
                    ptr->SetExt(Ext);
            }
        }

        inline void SetParent(const utl_BasicVar * ptr, bool ref = true)
        {
            if (Parent != NULL)
            {
                if (IsRef)
                    Parent -> DecRefs();
                else
                    Parent -> DecCopys();

                if ( Parent -> GetNumCopys() == 0 )
                    Parent -> Reclaim();
            }
            Parent = const_cast<utl_BasicVar*>(ptr);
            IsRef = ptr ? ref : false;
            if (Parent)
            {
                if (ref)
                    Parent -> IncRefs();
                else
                    Parent -> IncCopys();
            }
        }

        // Single Value interface
        bool NeedsEvaluation() const { return (SingleValue && !utl_Sites::CheckTransaction(TransactionId)); }
        inline bool IsSingleValue() const { return (SingleValue && utl_Sites::CheckTransaction(TransactionId)); }
        UTL::SV_CONFIG GetDataConfig() const { return IsSingleValue() ? DataConfig : UTL::SV_ARRAY_M2D; }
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
        size_t DefDim1;
        size_t DefDim2;
        ST Def;
        utl_BasicVar * Parent;                  // SV being referenced by this M2D so that Reclaim can decrement the refcount
        bool IsRef;

        // Single Value variables
        UTL::SV_CONFIG DataConfig;
        // BasicM can only be M or S, no need to store any other type
        ST SingleValueData;
        bool SingleValue;
        utl_Sites::transaction_type TransactionId;

        inline void SetSingleValueST(ST Sval)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                if (!Parent)
                {
                    SingleValueData = Sval;
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                    TransactionId = utl_Sites::TransactionId();
                }
                else
                    Parent->ClearScalarValue();
            }
        }
        inline void SetSingleValueSV(const SV & ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                utl_BackDoor obd(ot);
                const utl_BasicS2D<VT> *optr = (const utl_BasicS2D<VT> *) obd.GetPtr(VT, UTL::SV_ARRAY_S2D);
                if (!Parent && optr != NULL && optr->IsSingleValue())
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
                const utl_BasicM1D<VT> *optr = (const utl_BasicM1D<VT> *) obd.GetPtr(VT, UTL::SV_ARRAY_M1D);
                if (!Parent && optr != NULL && optr->IsSingleValue())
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
        inline void SetSingleValueBMV(const BMV & ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                utl_BackDoor obd(ot);
                const utl_BasicM<VT> *optr = (const utl_BasicM<VT> *) obd.GetPtr(VT, UTL::SV_SCALAR_M);
                if (!Parent && optr != NULL && optr->IsSingleValue())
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
        inline void SetSingleValueOT(const utl_BasicM2D &ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                if (!Parent && ot.IsSingleValue() == true)
                {
                    SingleValueData = ot.SingleValueData;
                    DataConfig = ot.DataConfig;
                    SingleValue = true;
                    TransactionId = utl_Sites::TransactionId();
                }
                else
                    UnsetSingleValue();
            }
        }
        inline void UnsetSingleValue()
        {
            if (!SingleValue)
                return;
            // Currently no need to expand single value across Vars
            SingleValue = false;
            DataConfig = UTL::SV_ARRAY_M2D;
            TransactionId.second = 0;
            if (Parent)
                Parent->ClearScalarValue();
        }

        inline SV GenNewDefaultVarNoInit() const;

        inline SV GenNewDefaultVar() const;

        inline void GenVarsNoInit()
        {
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (nsites > 0) {
                int sz = sites[nsites - 1] + 1;
                Vars = new SV *[sz];
                memset(Vars, char(NULL), sz * sizeof(SV *));
                SV defVar = GenNewDefaultVarNoInit();
                for (int ii = 0; ii < nsites; ii++) {
                    Vars[sites[ii]] = new SV(defVar);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
        }

        inline void GenVars(SV defVar)
        {
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            if (nsites > 0) {
                int sz = sites[nsites - 1] + 1;
                Vars = new SV *[sz];
                memset(Vars, char(NULL), sz * sizeof(SV *));
                for (int ii = 0; ii < nsites; ii++) {
                    Vars[sites[ii]] = new SV(defVar);
                    utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                }
            }
        }
                                                        // called upon change of loaded sites
        inline void RegenVars(int old_max_site)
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
                SV defVar = GenNewDefaultVar();
                for (ii = 0; ii < nsites; ii++) {
                    if (Vars[sites[ii]] == NULL) {
                        Vars[sites[ii]] = new SV(defVar);
                        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
                    }
                }
            }
        }

        inline void iPrint(std::ostream & st) const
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
        friend class UnitTestHelper;
};

typedef utl_BasicM2D<UTL::SV_INT> utl_IntM2D;
typedef utl_BasicM2D<UTL::SV_UINT> utl_UnsignedM2D;
typedef utl_BasicM2D<UTL::SV_FLOAT> utl_FloatM2D;
typedef utl_BasicM2D<UTL::SV_BOOL> utl_BoolM2D;
typedef utl_BasicM2D<UTL::SV_OBJECT> utl_ObjectM2D;
typedef utl_BasicM2D<UTL::SV_STRING> utl_StringM2D;
typedef utl_BasicM2D<UTL::SV_ENUM> utl_EnumM2D;

// ***************************************************************************** 
// Specializations for utl_EnumM2D


template<> inline const std::type_info *utl_EnumM2D::GetEnumType() const { return Ext.GetType(); }

template<> inline void utl_EnumM2D::SetEnumType(const std::type_info *type) { Ext.SetType(type); SetExt(Ext); }
template<> inline void utl_EnumM2D::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); SetExt(Ext); }

template<> inline UTL::StringS utl_EnumM2D::GetEnumName() const { return Ext.GetName().c_str(); }

template<> inline
UTL::BasicEnumS2D utl_EnumM2D::
GenNewDefaultVarNoInit() const {
    UTL::BasicEnumS2D new_var;
    utl_EnumS2D * optr = dynamic_cast<utl_EnumS2D*>(utl_BackDoor(new_var).GetRawPtr());
    optr->GetExt() = Ext;
    (*optr).Resize(DefDim2, DefDim1, UTL::SV_CONTENT_LOSE);
    utl_BackDoor::SetSlaveBit(new_var, true);
    return new_var;
}

template<> inline
UTL::BasicEnumS2D utl_EnumM2D::
GenNewDefaultVar() const {
    UTL::BasicEnumS2D new_var;
    utl_EnumS2D * optr = dynamic_cast<utl_EnumS2D*>(utl_BackDoor(new_var).GetRawPtr());
    optr->GetExt() = Ext;
    (*optr).Resize(DefDim2, DefDim1, static_cast<int>(Def), UTL::SV_CONTENT_LOSE);
    utl_BackDoor::SetSlaveBit(new_var, true);
    return new_var;
}

template<> inline
void utl_EnumM2D::
SetValue(int index, const UTL::BasicEnumM1D &val)
{
    UnsetSingleValue();
    int nsites;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        (*(Vars[sites[ii]]))[index] = val[sites[ii]];
}

template<> inline
void utl_EnumM2D::
SetValue(int index1, int index2, const UTL::BasicEnumM &val)
{
    UnsetSingleValue();
    int nsites;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
        (*(Vars[sites[ii]]))[index1][index2] = val[sites[ii]].GetIntVal();
}

template<> inline
void utl_EnumM2D::
Resize(int dim2, int dim1, const UTL::BasicEnumM &init, UTL::SV_CONTENT content)
{
    int nsites;
    const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
    if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
    {
        if (init != GetSingleValue())
            UnsetSingleValue();
    }
    else if (content == UTL::SV_CONTENT_LOSE)
        SetSingleValueBMV(init);
    else if (content == UTL::SV_CONTENT_LOSE)
    {
        // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
        // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
        UnsetSingleValue();
        for (int i1 = 0; i1 < nsites; i1++)
            utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
    }

    SetVoid(false);
    if (nsites)
    {
        Def = init[sites[0]].GetIntVal();
        for (int ii = 0; ii < nsites; ii++) {
            utl_BasicS2D<UTL::SV_ENUM> * vsptr = dynamic_cast<utl_BasicS2D<UTL::SV_ENUM> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
            if (vsptr && vsptr->GetIsRef())
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                break;
            }
        }

        if (IsSingleValue())
        {
            SV defVar = (*Vars[sites[0]]);
            utl_BackDoor::SetSlaveBit(defVar, false);
            defVar.Resize(dim2,dim1,GetSingleValue(),content);

            for (int ii = 0; ii < nsites; ii++) {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                (*Vars[sites[ii]]) = defVar;
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
        else
        {
            for (int ii = 0; ii < nsites; ii++) {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                Vars[sites[ii]] -> Resize(dim2, dim1, init[sites[ii]].GetIntVal(), content);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
    }

    DefDim1 = dim1;
    DefDim2 = dim2;
}

template<> inline
void utl_EnumM2D::
Resize(const std::type_info &, int dim2, int dim1, const UTL::BasicEnumM &init, UTL::SV_CONTENT content)
{
    int nsites;
    const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
    if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
    {
        if (init != GetSingleValue())
            UnsetSingleValue();
    }
    else if (content == UTL::SV_CONTENT_LOSE)
        SetSingleValueBMV(init);
    else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
    {
        // If they are allocating arrays with SV_CONTENT_LOSE, they are to be stuffed by the usage . Make sure to clear the smart copy before allocating
        // because when the smart copy is undone, the intent of the SV_CONTENT_LOSE is lost by the DeepCopy of the array (performance issue).
        UnsetSingleValue();
        for (int i1 = 0; i1 < nsites; i1++)
            utl_BackDoor::ForceSmartCopy(*Vars[sites[i1]]);
    }

    SetVoid(false);
    if (nsites)
    {
        Def = init[sites[0]].GetIntVal();
        for (int ii = 0; ii < nsites; ii++) {
            utl_BasicS2D<UTL::SV_ENUM> * vsptr = dynamic_cast<utl_BasicS2D<UTL::SV_ENUM> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
            if (vsptr && vsptr->GetIsRef())
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                break;
            }
        }

        if (IsSingleValue())
        {
            SV defVar = (*Vars[sites[0]]);
            utl_BackDoor::SetSlaveBit(defVar, false);
            defVar.Resize(dim2,dim1,GetSingleValue(),content);

            for (int ii = 0; ii < nsites; ii++) {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                (*Vars[sites[ii]]) = defVar;
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
        else
        {
            for (int ii = 0; ii < nsites; ii++) {
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
                Vars[sites[ii]] -> Resize(dim2, dim1, init[sites[ii]].GetIntVal(), content);
                utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
            }
        }
    }
    DefDim1 = dim1;
    DefDim2 = dim2;
}

template<> template<> inline
void utl_EnumM2D::
Resize(size_t dim2, size_t dim1, const int * arr)
{
    UnsetSingleValue();
    int nsites;
    const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
    if (DefDim1 != dim1 && DefDim2 != dim2)
    {
        for (int ii = 0; ii < nsites; ii++) {
            utl_BasicS1D<UTL::SV_ENUM> * vsptr = dynamic_cast<utl_BasicS1D<UTL::SV_ENUM> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
            if (vsptr && vsptr->GetIsRef())
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
                break;
            }
            utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
            Vars[sites[ii]] -> Resize(*Ext.GetType(), dim2, dim1);
            utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
        }
        DefDim1 = dim1;
        DefDim2 = dim2;
    }
    for (int ii = 0; ii < nsites; ii++) {
        utl_BasicS1D<UTL::SV_ENUM> * vsptr = dynamic_cast<utl_BasicS1D<UTL::SV_ENUM> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
        if (vsptr && vsptr->GetIsRef())
        {
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize a slaved reference variable.");
            break;
        }
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
        utl_BasicS2D<UTL::SV_ENUM> * ptr = dynamic_cast<utl_BasicS2D<UTL::SV_ENUM> *>(utl_BackDoor(*Vars[sites[ii]]).GetRawPtr());
        if (ptr)
            ptr->Resize(dim2,dim1,arr);
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
    }
}



template<>
inline utl_StringM2D &utl_StringM2D::operator = (const UTL::StringM1D &ot)
{
    Resize(1,ot.GetSize(),UTL::SV_CONTENT_LOSE);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
    {
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
        (*(Vars[sites[ii]]))[0] = ot[sites[ii]];
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
    }
    return *this;
}

template<>
inline utl_ObjectM2D &utl_ObjectM2D::operator = (const UTL::ObjectM1D &ot)
{
    Resize(1,ot.GetSize(),UTL::SV_CONTENT_LOSE);
    int nsites;
    const UTL::SITE *sites = CurrentSites(nsites);
    for (int ii = 0; ii < nsites; ii++)
    {
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], false);
        (*(Vars[sites[ii]]))[0] = ot[sites[ii]];
        utl_BackDoor::SetSlaveBit(*Vars[sites[ii]], true);
    }
    return *this;
}

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicM2D<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicM2D<VT>::GetEnumName() const { return UTL::UTL_VOID; }

// This outline must be after the specializations above to compile under 3.2.3
// GCC 3.4.6 does not have this problem
template<UTL::SV_TYPE VT>
inline typename utl_BasicM2D<VT>::SV utl_BasicM2D<VT>::GenNewDefaultVarNoInit() const {
    return SV(DefDim2, DefDim1);
}

template<UTL::SV_TYPE VT>
inline typename utl_BasicM2D<VT>::SV utl_BasicM2D<VT>::GenNewDefaultVar() const {
    return SV(DefDim2, DefDim1, Def);
}

template<> inline bool utl_BasicM2D<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicM2D<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicM2D<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

