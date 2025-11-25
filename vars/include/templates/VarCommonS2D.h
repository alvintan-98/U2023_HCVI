#pragma once
#include <IntRefVars.h>
#include <FloatRefVars.h>
#include <ObjectRefVars.h>
#include <StringRefVars.h>
#include <BoolRefVars.h>
#include <UnsignedRefVars.h>
#include <BasicEnumRefVars.h>
#include "templates/VarCommonSinglesite.h"

template<UTL::SV_TYPE TYPE>
struct CommonS2D : public CommonSinglesite<TYPE,UTL::SV_ARRAY_S2D>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S2D;
    typedef CommonSinglesite<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    // External site type: ie for IntS2D it is IntS1D
    typedef typename sv_traits::decay<TYPE,CFG,true>::type INDEX_EXT;
    typedef typename sv_traits::external_types<INDEX_EXT>::types::internal_type INDEX_INT;

    struct Operators : public OPERATORS
    {
        struct Unary : public OPERATORS::Unary
        {
            template<class T>
            static T Convert(const EXT * this_ptr)
            {
                typedef typename sv_traits::external_types<T> T_EXT_TD;
                typedef typename T_EXT_TD::types::data_type T_DT;

                const INT *ptr = UTILS::GetPtr(this_ptr);
                T retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr)) {
                    int dim1 = ptr -> GetSize(2), dim2 = ptr -> GetSize(1);
                    if (dim1 > 0 && dim2 > 0)
                    {
                        if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                            retVal.Resize(dim1, dim2, (T_DT)ptr->GetSingleValue());
                        else
                        {
                            retVal.Resize(dim1, dim2);
                            typedef typename T_EXT_TD::types::rw_external_iter T_RWIT;
        
                            typedef typename sv_traits::decay<T_EXT_TD::TYPE,T_EXT_TD::CFG,true>::type T_S1D_EXT;
        
                            typedef typename sv_traits::external_types<EXT>::types::r_external_iter EXT_RIT;
                            T_RWIT rwit = retVal.Begin();
                            for (EXT_RIT rit = this_ptr->Begin(); !rit.End(); ++rit, ++rwit)
                                (*rwit) = (const T_S1D_EXT)(*rit);
                        }
                    }
                    else
                        retVal = T();
                }
                return retVal;
            }
        };

        struct Index : public OPERATORS::Index
        {
            // Enable only if T is the decay S type of EXT (ie IntS1D for IntS2D)
            static typename sv_traits::decay<TYPE,CFG,true>::type
            ByIndex(const EXT * this_ptr, int index)
            {
                typedef typename sv_traits::decay<TYPE,CFG,true>::type RET;
                typedef typename sv_traits::external_types<RET>::types::internal_type RET_INT;
                const INT *ptr = UTILS::GetPtr(this_ptr);
                RET retVal;
                if ( COMMON::ValidPtr(ptr) )
                {
                    RET_INT *ptr2 = UTILS::GetPtr(retVal);
                    if ( ptr2 != NULL )
                    {
                        ptr2->GetExt() = ptr->GetExt();
                        if ( ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0 )
                        {
                            if ( ptr -> CopySubArray(ptr2 -> GetArray(), index) )
                                return retVal;
                        }
                        else
                        {
                            if ( ptr -> SetArrayIndex(ptr2 -> GetArray(), index) )
                            {
                                ptr2 -> SetParent( ptr, false );
                                return retVal;
                            }
                        }
                    }
                }
                retVal = UTL::UTL_VOID;
                return retVal;
            }

            template<class T>
            static void ByIndex(EXT * this_ptr, int index, T & retVal)
            {
                //utl_StdHdr & hd = UTILS::GetHdr(this_ptr);
                utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(retVal);
                rhd = utl_StdHdr(TYPE, CFG, (utl_BasicVar*)NULL);
                rhd.SetRef();
                rhd.RD.IsSlave = true;

                INT *ptr = UTILS::GetPtr(this_ptr);
                if ( COMMON::ValidPtr(ptr) )
                {
                    INDEX_INT *ptr2 = INDEX_INT::ObtainObj(0);
                    if ( ptr2 != NULL )
                    {
                        ptr2->GetExt() = ptr->GetExt();
                        UTILS::SmartCopyCheck(this_ptr,ptr);
                        if ( ptr -> SetArrayIndex(ptr2 -> GetArray(), index) )
                        {
                            rhd.RD.GetPtr() = ptr2;
                            ptr2 -> SetParent( ptr );
                            ptr2 -> IncRefs();
                            ptr2 -> DecCopys();
                        }
                        else
                        {
                            ptr2->DecCopys();
                            ptr2->Reclaim();
                            utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
                        }
                    }
                }
            }
        };
    };
};


