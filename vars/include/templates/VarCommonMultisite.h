#pragma once

#include "UnisonGlobals.h"
#include "ArrSupport.h"
#include "include/user/UnisonGlobals.h"
#include "include/user/ObjectBase.h"
#include "include/templates/Utils.h"
#include "templates/VarCommon.h"

template<UTL::SV_TYPE TYPE,UTL::SV_CONFIG CFG>
struct CommonMultisite : public Common<TYPE,CFG>
{
    typedef Common<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    // External site type: ie for IntM it is IntS
    typedef typename sv_traits::decay<TYPE,CFG,true>::type SITE_EXT;

    typedef typename sv_traits::cfg_traits::can_decay<CFG>::multi can_decay_multi;

    typedef typename COMMON::Construct CONSTRUCT;
    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    typedef typename sv_traits::types<UTL::SV_BOOL,CFG>::external_type BOOL_TYPE;
    typedef typename sv_traits::types<UTL::SV_INT,UTL::SV_SCALAR_M>::external_type INTM_EXT;
    typedef typename sv_traits::types<UTL::SV_INT,UTL::SV_SCALAR_M>::internal_type INTM_INT;

    struct Construct : public CONSTRUCT
    {
        static void Site(EXT * this_ptr, const SITE_EXT & ot)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT * ptr = NULL;
            if (COMMON::Valid(ot))
                ptr = INT::ObtainObjSV(ot);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }
    };

    struct Operators : public OPERATORS
    {
        struct Assign : public OPERATORS::Assign
        {
            template<class T>
            static EXT & Copy(EXT * this_ptr, const T & ot)
            {
                return OPERATORS::Assign::Copy(this_ptr,ot);
            }

            // Multisite must be smarter when ActiveSites != SelectedSites
            static EXT & Copy(EXT * this_ptr, const EXT & ot)
            {
                COMMON::CheckForUtlVoid(this_ptr);

                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                INT *ptr = UTILS::GetPtr(this_ptr);
                const INT *optr = UTILS::GetPtr(ot);
                if (ptr != optr)
                {
                    if (COMMON::ValidPtr(optr))
                    {
                        if (ptr)
                            ptr->SetVoid(false);
                        utl_Sites * activeSites = utl_Sites::GetActiveSites();
                        bool isSelectedSites = (activeSites && activeSites->IsEqualToSelectedSites());
                        if (ptr && (ptr->IsOptForLoadedSites() || optr->IsOptForLoadedSites()))
                        {
                            UTILS::SmartCopyCheck(this_ptr,ptr);
                            if (ptr -> SafeCopy(*optr) == false)
                                utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
                        }
                        // If this variable has other copies but active sites is a subset, smart copy then safe copy
                        else if (ptr && !isSelectedSites && ptr->GetNumCopys() > 1 && ptr->GetNumRefs() == 0)
                        {
                            UTILS::SmartCopyCheck(this_ptr,ptr);
                            if (ptr -> SafeCopy(*optr) == false)
                                utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
                        }
                        // if the IsRef flag is set, we're looking into another object
                        // or a slave (part of an M) who has references to it
                        else if ( hd.RD.IsRef || ( ptr && ( !isSelectedSites || ptr->GetNumRefs() > 0 ) ) )
                        {
                            if (ptr && ptr -> SafeCopy(*optr) == false)
                                utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
                        }
                        else if (optr -> GetNumRefs() > 0) {
                            if (ptr == NULL) {
                                if (hd.RD.Type == TYPE) {
                                    ptr = INT::ObtainObj(*optr);
                                    hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                                }
                            }
                            else
                            {
                                if (!hd.RD.IsRef)
                                    UTILS::SmartCopyCheck(this_ptr,ptr,optr);
                                else
                                    (*ptr) = (*optr);
                            }
                        }
                        else {
                            // the following is the behavior of the smart copy. When one valid
                            // variable is assigned to another, the changing variable simply
                            // becomes a reference to the other. But when one changes, they
                            // are separated again. This is necessary to not incur performance
                            // hits when passing variables by value.
                            if (hd.RD.GetPtr() != NULL)
                                this_ptr->Clear();
                            hd.RD.GetPtr() = (utl_BasicVar *)optr;
                            hd.RD.GetPtr() -> IncCopys();
                            hd.LO.Guard = ohd.LO.Guard;
                        }
                    }
                    else if (hd.RD.GetPtr() != NULL)
                        this_ptr->Clear();
                }

                return *this_ptr;
            }
        };

        struct Index : public OPERATORS::Index
        {
            static SITE_EXT & BySite(EXT * this_ptr, UTL::SITE site)
            {
                INT *ptr = UTILS::GetPtr(this_ptr);
                if ( ptr != NULL ) { // Special case - if the internal pointer is not null, even if it is void, it can be modified
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    return ptr -> operator[](site);
                }
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, site, "Attempt to index into UTL_VOID");
                static SITE_EXT retval;
                retval = UTL::UTL_VOID;
                return retval;
            }
            static const SITE_EXT BySite(const EXT * this_ptr, UTL::SITE site)
            {
                const INT *ptr = UTILS::GetPtr(this_ptr);
                SITE_EXT retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr))
                    retVal = ptr -> operator[](site);
                else
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, site, "Attempt to index into UTL_VOID");
                return retVal;
            }
            

            // Enable only if T is the decay M type of EXT (ie IntM for IntM1D)
            template<class T> static
            typename boost::enable_if_c<
                boost::is_same<T,EXT>::value && CFG != UTL::SV_SCALAR_M,
                typename sv_traits::decay<sv_traits::external_types<T>::TYPE,CFG,false>::type
            >::type ByIndex(const T * this_ptr, int index)
            {
                typedef typename sv_traits::decay<TYPE,CFG,false>::type RET;
                const INT *ptr = UTILS::GetPtr(this_ptr);
                RET retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr))
                    retVal = (*ptr)[index];
                else
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                return retVal;
            }
        };
    };

    struct Methods : public METHODS
    {
        static void LoadedSitesAssign(EXT * this_ptr, const EXT &ot)
        {
            COMMON::CheckForUtlVoid(this_ptr);

            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if (COMMON::ValidPtr(ptr) && COMMON::ValidPtr(optr))
        	ptr -> LoadedSitesAssign(*optr);
        }

        static EXT Slice(const EXT * this_ptr, int start, int end)
        {
            EXT retVal;
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                INT *ptr2 = UTILS::GetPtr(retVal);
                if (ptr2 != NULL) {
                    ptr -> Slice(*ptr2, start, end);
                    ptr2->GetExt() = ptr->GetExt();
                    return retVal;
                }
            }
            retVal = UTL::UTL_VOID;
            return retVal;
        }

        static EXT Slice(const EXT * this_ptr, const INTM_EXT & start, const INTM_EXT & end)
        {
            EXT retVal;
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INTM_INT  *sptr = UTILS::GetPtr(start);
            const INTM_INT  *eptr = UTILS::GetPtr(end);
            if (COMMON::ValidPtr(ptr) && COMMON::ValidPtr(sptr) && COMMON::ValidPtr(eptr))
            {
                INT *ptr2 = UTILS::GetPtr(retVal);
                if (ptr2 != NULL && ptr -> Slice(*ptr2, *sptr, *eptr))
                {
                    ptr2->GetExt() = ptr->GetExt();
                    return retVal;
                }
                else
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Length of slice not constant across all sites");
            }
            retVal = UTL::UTL_VOID;
            return retVal;
        }

        template<class T>
        static void Slice(EXT * this_ptr, int start, int end, T & retVal)
        {
            utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(retVal);
            rhd = utl_StdHdr(TYPE, CFG, (utl_BasicVar*)NULL);
            rhd.SetRef();
            rhd.RD.IsSlave = true;

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
            {
                INT *ptr2 = INT::ObtainObj();
                if (ptr2 != NULL) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    ptr -> Slice(*ptr2, start, end);
                    rhd.RD.GetPtr() = ptr2;
                    ptr2->GetExt() = ptr->GetExt();
                    ptr2 -> IncRefs();
                    ptr2 -> DecCopys();
                }
            }
        }

        template<class T>
        static void Slice(EXT * this_ptr, const INTM_EXT & start, const INTM_EXT & end, T & retVal)
        {
            utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(retVal);
            rhd = utl_StdHdr(TYPE, CFG, (utl_BasicVar*)NULL);
            rhd.SetRef();
            rhd.RD.IsSlave = true;

            INT *ptr = UTILS::GetPtr(this_ptr);
            const INTM_INT  *sptr = UTILS::GetPtr(start);
            const INTM_INT  *eptr = UTILS::GetPtr(end);
            if ( COMMON::ValidPtr(ptr) )
            {
                INT *ptr2 = INT::ObtainObj();
                if (ptr2 != NULL)
                {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    if (ptr -> Slice(*ptr2, *sptr, *eptr))
                    {
                        rhd.RD.GetPtr() = ptr2;
                        ptr2->GetExt() = ptr->GetExt();
                        ptr2 -> IncRefs();
                        ptr2 -> DecCopys();
                    }
                    else
                    {
                        ptr2->DecCopys();
                        ptr2->Reclaim();
                        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Length of slice not constant across all sites");
                    }
                }
            }
        }

        // 1/2D

        template<class T>
        static void SetValue(EXT * this_ptr, int index, const T & ot)
        {
            COMMON::CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(this_ptr,ptr);
        	ptr -> SetValue(index, ot);
            }
        }

        // 2D

        template<class T>
        static void SetValue(EXT * this_ptr, int index1, int index2, const T & ot)
        {
            COMMON::CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(this_ptr,ptr);
        	ptr -> SetValue(index1, index2, ot);
            }
        }

        // 3D

        template<class T>
        static void SetValue(EXT * this_ptr, int index1, int index2, int index3, const T & ot)
        {
            COMMON::CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(this_ptr,ptr);
        	ptr -> SetValue(index1, index2, index3, ot);
            }
        }
    };
};

