// ****************************** Unison ***************************************
// PinML.cpp
// Source for PinML external structured variables.
// ****************************** Unison ***************************************


#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include "TestProg.hxx"

#include <VarInternals.h>
#include <PinIterSupport.h>

using namespace UTL; // namespace

static const SV_TYPE TYPE = SV_PIN;
static const SV_CONFIG CFG = SV_LIST_M;


#include <set>


// ***************************************************************************** 

typedef std::set<UTL::PINTYPE_TYPE> pinTypesSet;

// ***************************************************************************** 
// PinML class

PinML::
PinML() : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = utl_PinML::ObtainObj();
    HD = ptr -> GetHandle(TYPE,CFG);
}

PinML::
PinML(const char *str) : BasicVar(TYPE,CFG,0)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = utl_PinML::Parse(str);
    if (ptr != NULL) {
        ptr -> IncCopys();
        HD = ptr -> GetHandle(TYPE,CFG);
    }
    else
        HD = UTL_HDVOID;                        // make it equal to UTL_VOID
}

PinML::
PinML(const StringS &ot) : BasicVar(TYPE,CFG,0)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = utl_PinML::Parse((const char *)ot);
    if (ptr != NULL) {
        ptr -> IncCopys();
        HD = ptr -> GetHandle(TYPE,CFG);
    }
    else
        HD = UTL_HDVOID;                        // make it equal to UTL_VOID
}

PinML::
PinML(const MagicVar &ot) : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
    hd.RD.Type = SV_PIN;
    hd.RD.Cfg = SV_LIST_M;
    hd.RD.MType = ohd.RD.MType;
    hd.SetGuard();
}

PinML::
PinML(const PinM &ot) : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    if (ot.Valid())
    {
        utl_PinML *ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
        (*ptr) = ot;
    }
    else
    {
        utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
        const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
        hd.RD.Type = SV_PIN;
        hd.RD.Cfg = SV_LIST_M;
        hd.RD.MType = ohd.RD.MType;
        hd.SetGuard();
    }
}

PinML::
PinML(const GlobalPinM &ot) : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    if (ot.Value().Valid())
    {
        utl_PinML *ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
        (*ptr) = ot.Value();
    }
    else
    {
        utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
        const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
        hd.RD.Type = SV_PIN;
        hd.RD.Cfg = SV_LIST_M;
        hd.RD.MType = ohd.RD.MType;
        hd.SetGuard();
    }
}

PinML::
PinML(const PinML &ot) : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if (ohd.RD.GetPtr() != NULL) {
        if (ohd.RD.GetPtr() -> GetNumRefs() < 1) {
                // the following is the behavior of the smart copy. When one valid
                // variable is assigned to another, the changing variable simply
                // becomes a reference to the other. But when one changes, they
                // are separated again. This is necessary to not incur performance
                // hits when passing variables by value.
            HD = ot.HD;                         // need all the attributes
            hd.RD.GetPtr() -> IncCopys();
        }
        else {                                  // got to make a real copy
            const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
            utl_PinML *ptr = utl_PinML::ObtainObj(*optr);
            HD = ptr -> GetHandle(TYPE,CFG);
        }
    }
    else {
        hd.RD.Type = SV_PIN;
        hd.RD.Cfg = SV_LIST_M;
        hd.SetGuard();
    }
}

PinML::
PinML(const ArrayOfPinML & ot) : BasicVar(TYPE,CFG,0)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = utl_PinML::ObtainObj();
    HD = ptr -> GetHandle(TYPE,CFG);
    
    const utl_ArrayOfPinML *optr = (const utl_ArrayOfPinML *)utl_BackDoor(ot).GetRawPtr();
    if (optr != NULL)
    {
        const PinML * iptr = NULL, * last = NULL;
        if (optr->GetInternalData(iptr,last))
        {
            for(; iptr != last; ++iptr)
            {
                const utl_PinML * tempPtr = (const utl_PinML *)(utl_SVHdr::GetHdr(iptr->HD).RD.GetPtr());
                if (tempPtr)
                    (*ptr) += *tempPtr;
                else
                {
                    Clear();
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ArrayOfPinML");
                    return;
                }
            }
        }
    }
}

PinML::
~PinML()
{
    UTL_SV_BACKTRACE_METHOD();
}

PinM & PinML::
operator [] (int which)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        return ptr -> operator[](which);
    }
    static PinM retval;
    retval = UTL_VOID;
    return retval;
}

const PinM PinML::
operator [] (int which) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> operator[](which);
    return UTL_VOID;
}

const PinML PinML::
operator + (const PinM &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) += ot;
        }
        return temp;
    }
    return ot;
}

const PinML PinML::
operator + (const GlobalPinM &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) += ot.Value();
        }
        return temp;
    }
    return ot.Value();
}

const PinML PinML::
operator + (const PinML &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) += (*optr);
        }
        return temp;
    }
    return ptr ? *this : ot;
}

const PinML PinML::
operator + (const GlobalPinML &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.Value().HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) += (*optr);
        }
        return temp;
    }
    return ptr ? *this : ot.Value();
}

const PinML PinML::
operator - (const PinM &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) -= ot;
        }
        return temp;
    }
    return *this;
}

const PinML PinML::
operator - (const GlobalPinM &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) -= ot.Value();
        }
        return temp;
    }
    return *this;
}

const PinML PinML::
operator - (const PinML &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) -= (*optr);
        }
        return temp;
    }
    return *this;
}

const PinML PinML::
operator - (const GlobalPinML &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.Value().HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) -= (*optr);
        }
        return temp;
    }
    return *this;
}

const PinML PinML::
operator * (const PinM &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) *= ot;
        }
        return temp;
    }
    return UTL_VOID;
}

const PinML PinML::
operator * (const PinML &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        PinML temp;
        utl_PinML *ptr2 = (utl_PinML *)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
        if (ptr2 != NULL) {
            (*ptr2) = (*ptr);
            (*ptr2).UnsetReadOnly();
            (*ptr2) *= (*optr);
        }
        return temp;
    }
    return UTL_VOID;
}

bool PinML::
operator == (const MagicVar &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
    return ((hd.RD.GetPtr() != NULL) || (hd.RD.MType != ohd.RD.MType)) ? false : true;
}
    
bool PinML::
operator != (const MagicVar &ot) const
{
    UTL_SV_BACKTRACE_METHOD();
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
    return ((hd.RD.GetPtr() != NULL) || (hd.RD.MType != ohd.RD.MType)) ? true : false;
}

bool PinML::
operator == (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) == utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator == (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) == (*optr);
    return (ptr == optr) ? true : false;                // they will only be equal if both are NULL
}

bool PinML::
operator != (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) != utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator != (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) != (*optr);
    return false;
}

bool PinML::
operator < (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) < utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator < (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) < (*optr);
    return false;
}

bool PinML::
operator <= (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) <= utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator <= (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) <= (*optr);
    return false;
}

bool PinML::
operator > (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) > utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator > (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) > (*optr);
    return false;
}

bool PinML::
operator >= (const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return (*ptr) >= utl_PinM::GetPinM(ot.HD);
    return false;
}

bool PinML::
operator >= (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) >= (*optr);
    return false;
}

bool PinML::
HasIntersection (const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return ptr->HasIntersection(*optr);
    return false;
}

PinML &PinML::
operator = (const MagicVar &ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinML *)&ot) -> HD);
    if (hd.RD.GetPtr() != NULL)
        Clear();
    hd.RD.MType = ohd.RD.MType;
    return *this;
}

PinML &PinML::
operator = (const PinM &ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
    }
    else // ptr == NULL
    {
        ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
    }
    (*ptr) = ot;
    return *this;
}

PinML &PinML::
operator = (const PinML &ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if (hd.RD.GetPtr() == optr)        // protect against myself
        return *this;
    if (optr != NULL) {
        if (optr -> GetNumRefs() > 0) {
            utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
            if (ptr == NULL) {
                if (hd.RD.Type == SV_PIN) {
                    ptr = utl_PinML::ObtainObj(*optr);
                    HD = ptr -> GetHandle(TYPE,CFG);
		    return *this;
                }
            }
            if (ptr -> IsReadOnlyGroup() == false) {		// can't change content of ReadOnly group
                (*ptr) = (*optr);
		return *this;
	    }
        }
                // the following is the behavior of the smart copy. When one valid
                // variable is assigned to another, the changing variable simply
                // becomes a reference to the other. But when one changes, they
                // are separated again. This is necessary to not incur performance
                // hits when passing variables by value.
            if (hd.RD.GetPtr() != NULL)
                Clear();
            hd.RD.GetPtr() = (utl_BasicVar *)optr;
            hd.RD.GetPtr() -> IncCopys();
            hd.LO.Guard = utl_SVHdr::GetHdr(ot.HD).LO.Guard;
        }
    else if (hd.RD.GetPtr() != NULL)
        Clear();
    return *this;
}

PinML &PinML::
operator = (const char *name)
{
    UTL_SV_BACKTRACE_METHOD();
    Clear();
    utl_PinML *ptr2 = utl_PinML::Parse(name);
    if (ptr2 != NULL) {
                                        // If we get a valid pointer, the class has been cached
                                        // so now we simply smart copy it.
        utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
        hd.RD.GetPtr() = ptr2;
        ptr2 -> IncCopys();
    }
    return *this;
}

PinML &PinML::
operator = (const StringS &name)
{
    UTL_SV_BACKTRACE_METHOD();
    Clear();
    utl_PinML *ptr2 = utl_PinML::Parse((const char *)name);
    if (ptr2 != NULL) {
                                        // If we get a valid pointer, the class has been cached
                                        // so now we simply smart copy it.
        utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
        hd.RD.GetPtr() = ptr2;
        ptr2 -> IncCopys();
    }
    return *this;
}

PinML &PinML::
operator = (const ArrayOfPinML & ot)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        ptr->Erase();
    
        const utl_ArrayOfPinML *optr = (const utl_ArrayOfPinML *)utl_BackDoor(ot).GetRawPtr();
        if (optr != NULL)
        {
            const PinML * iptr = NULL, * last = NULL;
            if (optr->GetInternalData(iptr,last))
            {
                for(; iptr != last; ++iptr)
                {
                    const utl_PinML * tempPtr = (const utl_PinML *)(utl_SVHdr::GetHdr(iptr->HD).RD.GetPtr());
                    if (tempPtr)
                        (*ptr) += *tempPtr;
                    else
                    {
                        Clear();
                        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ArrayOfPinML");
                        return *this;
                    }
                }
            }
        }
    }
    return *this;
}

PinML &PinML::
operator += (const PinM &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr == NULL)
    {
        ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
    }

    if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
        HD = ptr -> SmartCopy(ptr);
    if (ptr -> IsReadOnlyGroup())
        ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
    (*ptr) += ot;

    return *this;
}

PinML &PinML::
operator += (const PinML &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if (ptr == NULL && optr != NULL)
    {
        ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
    }

    if ((ptr != NULL) && (optr != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) += (*optr);
    }
    return *this;
}

PinML &PinML::
operator += (const char *name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr == NULL && name != NULL)
    {
        ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
    }

    if ((ptr != NULL) && (name != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) += name;
    }
    return *this;
}

PinML &PinML::
operator += (const StringS &name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr == NULL)
    {
        ptr = utl_PinML::ObtainObj();
        HD = ptr -> GetHandle(TYPE,CFG);
    }

    if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
        HD = ptr -> SmartCopy(ptr);
    if (ptr -> IsReadOnlyGroup())
        ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
    (*ptr) += (const char *)name;
    return *this;
}

PinML &PinML::
operator -= (const PinM &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) -= ot;
    }
    return *this;
}

PinML &PinML::
operator -= (const PinML &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) -= (*optr);
    }
    return *this;
}

PinML &PinML::
operator -= (const char *name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if ((ptr != NULL) && (name != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) -= name;
    }
    return *this;
}

PinML &PinML::
operator -= (const StringS &name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) -= (const char *)name;
    }
    return *this;
}

PinML &PinML::
operator *= (const PinM &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) *= ot;
    }
    return *this;
}

PinML &PinML::
operator *= (const PinML &ot)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) *= (*optr);
    }
    return *this;
}

PinML &PinML::
operator *= (const char *name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if ((ptr != NULL) && (name != NULL)) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) *= name;
    }
    return *this;
}

PinML &PinML::
operator *= (const StringS &name)
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        (*ptr) *= (const char *)name;
    }
    return *this;
}

int PinML::
GetNumPins() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> GetNumPins();
    return 0;
}

// Helper function for GetBasicTypes and VerifyBasicTypes
// Returns true if pinType is available (the PinGroup was verified)
// and fills out retval with a unique set of PINTYPE_TYPE's
// from the Pin/PinGroup
bool utl_GetBasicPinTypes(const utl_PinML * ptr, pinTypesSet & pinTypes)
{
    // Get the cache from the internal pinml
    const utl_IPinML & ipins = const_cast<utl_PinML*>(ptr)->GetInternalPinML();
    const utl_PinDriverCache * cache = ipins.GetCache();
    if (cache)
    {
        // Get the set of PinType ObjectIDs from the cache
        const std::set<int> & types = cache->PinTypeObjectIDSet();
        std::set<int>::const_iterator it = types.begin(), end = types.end();
        for (; it != end; ++it)
        {
            // Get the basesymbol for that object ID
            const BaseSymbol * ptr = EV_CURTP->GetObject(*it);
            if (ptr)
            {
                // Cast it to the EVO_PinType class
                const EVO_PinType * obj = static_cast<const EVO_PinType*>(ptr);
                // Get the pin type and convert it to the unison enum
                pinTypes.insert(UTL_GetPintypeType(obj->GetType()));
            }
            else if (*it == utl_PinSRec::MaxPinTypeID)
            {
                pinTypes.insert(PINTYPE_NULL_PIN);
            }
        }
        return true;
    }
    return false;
}

PintypeTypeS1D PinML::
GetBasicTypes() const
{
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        pinTypesSet pinTypes;
        if (utl_GetBasicPinTypes(ptr,pinTypes))
        {
            PintypeTypeS1D retval(pinTypes.size());
    
            pinTypesSet::const_iterator it = pinTypes.begin(), end = pinTypes.end();
            for(size_t pos = 0; it != end; ++it,++pos)
                retval[pos] = *it;
    
            return retval;
        }
    }
    return UTL_VOID;
}

bool PinML::
VerifyBasicTypes(const PintypeTypeS &type) const
{
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        pinTypesSet pinTypes;
        if (utl_GetBasicPinTypes(ptr,pinTypes))
            if (pinTypes.size() == 1 && *(pinTypes.begin()) == type)
                return true;
    }
    return false;
}

bool PinML::
VerifyBasicTypes(const PintypeTypeS1D &types) const
{
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        pinTypesSet myTypes;
        if (utl_GetBasicPinTypes(ptr,myTypes))
        {
            pinTypesSet otTypes;
            size_t size = types.GetSize();
            // Input is not guaranteed to already be a unique set, so make it one
            for(size_t it = 0; it < size; ++it)
                otTypes.insert(types[it]);

            return std::includes(otTypes.begin(), otTypes.end(), myTypes.begin(), myTypes.end());
        }
    }

    return false;
}

extern int utl_PinGetInternalConstraintType(const PintypeConstraintTypeS &type);

bool PinML::
GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const
{
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
    {
        int pgid = ptr->GetPgid();
        // VerifyPinGroup will return false when inside an ART or SUT
        if (VerifyPinGroup(pgid) || EV_CURTP->GetCSIndex(pgid) != 0)
        {
            EVO_PTConstraint * ptcs = EV_CURTP->GetConstraint(pgid);
            int index = utl_PinGetInternalConstraintType(type);
            if ((ptcs != NULL) && (index >= 0))
            {
                Min = ptcs -> GetMinValue(index);
                Max = ptcs -> GetMaxValue(index);
                return true;
            }
        }

    }
    return false;
}

bool PinML::
ValidGroup() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> Valid();
    return false;
}

const StringS PinML::
GetName() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> GetName();
    return "";
}

bool PinML::
HasSameOrderAndPins(const PinML &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinML *optr = (const utl_PinML *)(utl_SVHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return ptr -> HasSameOrderAndPins(*optr);
    return (ptr == optr) ? true : false;                // they will only be equal if both are NULL
}

int PinML::
Find(const PinM &ot) const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> Find(ot);
    return -1;
}

void PinML::
Erase(int index)
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        ptr -> Erase(index);
    }
}

void PinML::
Erase()
{
    UTL_SV_BACKTRACE_METHOD();
    utl_PinML *ptr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if ((ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0) || (ptr -> IsReadOnlyGroup()))	// someone else is pointing to me or I'm pointing to a ReadOnly group
            HD = ptr -> SmartCopy(ptr);
	if (ptr -> IsReadOnlyGroup())
	    ptr -> UnsetReadOnly();			// promote me to a RW group so user's change can be realized
        ptr -> Erase();
    }
}

const PinMLIter PinML::
Begin() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    PinMLIter temp;
    utl_PinMLIter * ptr = (utl_PinMLIter*)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
    utl_PinML *optr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr && optr)
    (*ptr) = (*optr);
    return temp;
}

const PinMLIter PinML::
RBegin() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    PinMLIter temp;
    utl_PinMLIter * ptr = (utl_PinMLIter*)(utl_SVHdr::GetHdr(temp.HD).RD.GetPtr());
    utl_PinML *optr = (utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr && optr)
    {
    (*ptr) = (*optr);
    temp.RBegin();
    }
    return temp;
}

FloatM1D PinML::GetPathResistance() const
{
// no errors processed by this method    UTL_SV_BACKTRACE_METHOD();
    const utl_PinML *ptr = (const utl_PinML *)(utl_SVHdr::GetHdr(HD).RD.GetPtr());
    if (ptr)
        return ptr->GetPathResistance();
    return UTL_VOID;
}

// ***************************************************************************** 
// PinMLIter class

// vector<utl_PinMLIter *> utl_PinMLIter::FreeVars(0);

PinMLIter::
PinMLIter() : HD(UTL_HDVOID)
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = utl_PinMLIter::ObtainObj();
    HD = ptr -> GetHandle(TYPE,SVREF_RWITER_L);
}

PinMLIter::
PinMLIter(const PinMLIter &ot) : HD(UTL_HDVOID)
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    utl_SVRHdr &hd = utl_SVRHdr::GetHdr(HD);
    const utl_SVRHdr &ohd = utl_SVRHdr::GetHdr(ot.HD);
    HD = ot.HD;                         // need all the attributes
    if (ohd.RD.GetPtr() != NULL) {
                // the following is the behavior of the smart copy. When one valid
                // variable is assigned to another, the changing variable simply
                // becomes a reference to the other. But when one changes, they
                // are separated again. This is necessary to not incur performance
                // hits when passing variables by value.
            hd.RD.GetPtr() -> IncCopys();
    }
}

PinMLIter::
~PinMLIter()
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    utl_SVRHdr &hd = utl_SVRHdr::GetHdr(HD);
    if (hd.RD.GetPtr())
        hd.RD.GetPtr() -> DecCopys();
}

PinMLIter &PinMLIter::
operator ++ ()
{
    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if (ptr -> GetNumRCopys() != 1)
            HD = ptr -> SmartCopy(ptr);
        ++(*ptr);
    }
    return *this;
}

PinMLIter &PinMLIter::
operator += (int val)
{
    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if (ptr -> GetNumRCopys() != 1)
            HD = ptr -> SmartCopy(ptr);
        (*ptr) += val;
    }
    return *this;
}

PinMLIter &PinMLIter::
operator -- ()
{
    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if (ptr -> GetNumRCopys() != 1)
            HD = ptr -> SmartCopy(ptr);
        --(*ptr);
    }
    return *this;
}

PinMLIter &PinMLIter::
operator -= (int val)
{
    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) {
        if (ptr -> GetNumRCopys() != 1)
            HD = ptr -> SmartCopy(ptr);
        (*ptr) -= val;
    }
    return *this;
}

const PinMLIter PinMLIter::
operator + (int inc) const
{
    UTL_BACKTRACE_METHOD();
    PinMLIter temp(*this); 
    temp += inc;
    return temp;
}

const PinMLIter PinMLIter::
operator - (int inc) const
{
    UTL_BACKTRACE_METHOD();
    PinMLIter temp(*this);
    temp -= inc;
    return temp;
}

bool PinMLIter::
operator == (const PinMLIter &ot) const
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    const utl_PinMLIter *ptr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinMLIter *optr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) == (*optr);
    return false;
}

bool PinMLIter::
operator != (const PinMLIter &ot) const
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    const utl_PinMLIter *ptr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    const utl_PinMLIter *optr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(ot.HD).RD.GetPtr());
    if ((ptr != NULL) && (optr != NULL))
        return (*ptr) != (*optr);
    return false;
}

PinMLIter &PinMLIter::
operator = (const PinMLIter &ot)
{
    UTL_BACKTRACE_METHOD();
    utl_SVRHdr &hd = utl_SVRHdr::GetHdr(HD);
    const utl_PinMLIter *optr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(ot.HD).RD.GetPtr());
    if (hd.RD.GetPtr() == optr)        // protect against myself
        return *this;
    if (optr != NULL) {
                // the following is the behavior of the smart copy. When one valid
                // variable is assigned to another, the changing variable simply
                // becomes a reference to the other. But when one changes, they
                // are separated again. This is necessary to not incur performance
                // hits when passing variables by value.
        if (hd.RD.GetPtr() != NULL)
        {
            ((utl_PinMLIter *)hd.RD.GetPtr()) -> Clear();
            hd.RD.GetPtr() -> DecCopys();
        }
        hd.RD.GetPtr() = (utl_BasicRef *)optr;
        hd.RD.GetPtr() -> IncCopys();
    }
    return *this;
}

const PinM PinMLIter::
operator * () const
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    const utl_PinMLIter *ptr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL) 
        return ptr -> operator *();
    return PinM();
}

void PinMLIter::
Begin()
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        ptr -> Begin();
}

bool PinMLIter::
End() const
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    const utl_PinMLIter *ptr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> End();
    return true;
}

void PinMLIter::
RBegin()
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    utl_PinMLIter *ptr = (utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        ptr -> RBegin();
}

bool PinMLIter::
REnd() const
{
// no errors processed by this method    UTL_BACKTRACE_METHOD();
    const utl_PinMLIter *ptr = (const utl_PinMLIter *)(utl_SVRHdr::GetHdr(HD).RD.GetPtr());
    if (ptr != NULL)
        return ptr -> REnd();
    return true;
}

