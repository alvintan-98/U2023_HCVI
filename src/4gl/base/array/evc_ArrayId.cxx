//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: evc_ArrayId.cxx
// Created: Nov 17, 1997
// Description:
//

#include <evc_ArrayId.hxx>
#include <expr.hxx>

//
// D. Snitily, 11/97, Implementation Note
//
// I could have declared evc_ArrayId to contain a simple private variable
// which was a pointer to an ev_ArrayId. However this implies that every
// contruction of an evc_ArrayId allocates an ev_ArrayId and every destruction
// of an evc_ArrayId frees an ev_ArrayId. Since these array ids tend to 
// get passed and returned by value (e.g. lots of temporary creation)
// I thought it better to use this reference count approach.
//
struct evc_ArrayId::IdRef {
    ev_ArrayId *id;
    int count;

    ~IdRef() { delete id; };

    IdRef(boolean makeData, boolean enableMS)
      : count(1), id(new ev_ArrayId(makeData, enableMS)) { };

    IdRef(const ev_ArrayId &aid)
      : count(1), id(new ev_ArrayId(aid)) { };

    static void decrement(IdRef *&ref)
    {
        if (ref) {
            ref->count--;
            if (ref->count == 0) {
                delete ref;
                ref = NULL;
            }
        }
    };

    static void assign(IdRef *&ref1, IdRef *&ref2);
};

void evc_ArrayId::IdRef::assign(IdRef *&ref1, IdRef *&ref2)
{
        if (ref1 != NULL)
            decrement(ref1);
        ref1 = ref2;
        if (ref1 != NULL)
            ref1->count++;
}


////////////////////////////////////////////////////////////////////////////////
//
//            Destructor  and  Constructors
//
////////////////////////////////////////////////////////////////////////////////
evc_ArrayId::~evc_ArrayId()
{
    IdRef::decrement(idRef);
}

evc_ArrayId::evc_ArrayId(boolean makeData, boolean enableMultiSite)
  : idRef(NULL), accessCoord()
{
    if (makeData)
        idRef = new IdRef(makeData, enableMultiSite);
}
    
evc_ArrayId::evc_ArrayId(const evc_ArrayId &aid) : idRef(NULL), accessCoord()
{
    *this = aid;
}

evc_ArrayId::evc_ArrayId(const ev_ArrayId &aid) : idRef(NULL), accessCoord()
{
    *this = aid;
}
    
evc_ArrayId::evc_ArrayId(const evc_ArrayId &aid, const ev_ArrayCoordinate &coord)
  : idRef(NULL), accessCoord()
{
    *this = aid;

    // operator= sets this to aid's coord so we need to reassign it here.
    if (coord.IsValid()  &&  coord.GetNumDimensions() == (aid.GetNumDimensions() - 1))
      accessCoord = coord;
}

evc_ArrayId::evc_ArrayId(const ev_ArrayId &aid, const ev_ArrayCoordinate &coord)
  : idRef(NULL), accessCoord()
{
    *this = aid;

    if (coord.IsValid()  &&  coord.GetNumDimensions() == (aid.GetNumDimensions() - 1))
      accessCoord = coord;
}

evc_ArrayId& evc_ArrayId::operator=(const evc_ArrayId &aid)
{
    IdRef::assign(idRef, (IdRef *&)aid.idRef);
    accessCoord = aid.accessCoord;
    return *this;
}

evc_ArrayId& evc_ArrayId::operator=(const ev_ArrayId &aid)
{
    IdRef::decrement(idRef);
    idRef = new IdRef(aid);
    return *this;
}



////////////////////////////////////////////////////////////////////////////////
//
//            Private member functions
//
////////////////////////////////////////////////////////////////////////////////

//
// This function is so Expr::Jam(const evc_ArrayId&, ...) can call
// Expr::Jam(const ev_ArrayId&, ...) without having to construct any temps
//

ev_ArrayId* evc_ArrayId::GetArrayId()
{
    if (idRef)
        return idRef->id;
    else
        return NULL;
}

const ev_ArrayId* evc_ArrayId::GetArrayId() const
{
    if (idRef)
        return idRef->id;
    else
        return NULL;
}


////////////////////////////////////////////////////////////////////////////////
//
//            Public member functions
//
////////////////////////////////////////////////////////////////////////////////
evc_ArrayId evc_ArrayId::ConvertData(ArrayValueConversionFn fn) const
{
    evc_ArrayId newId;

    if (idRef)
        newId = idRef->id->ConvertData(fn);

    return newId;
}

boolean evc_ArrayId::operator==(const evc_ArrayId &aid) const
{
    if (idRef  &&  aid.idRef)
        return *(idRef->id) == *(aid.idRef->id);
    else
        return FALSE;
}

boolean evc_ArrayId::operator==(const ev_ArrayId &aid) const
{
    if (idRef)
        return *(idRef->id) == aid;
    else
        return FALSE;
}


int evc_ArrayId::GetNumDimensions() const
{
    if (idRef)
        return idRef->id->GetNumDimensions();
    else 
        return 0;
}
const ExprType& evc_ArrayId::GetDataType() const
{
    if (idRef)
        return idRef->id->GetDataType();
    else
        return ExprType::NIL;
}

const ExprType& evc_ArrayId::GetIndexType() const
{
    if (idRef)
        return idRef->id->GetIndexType();
    else
        return ExprType::NIL;
}

boolean evc_ArrayId::IsValid() const
{
    if (idRef)
        return idRef->id->IsValid();
    else
        return FALSE;
}


void evc_ArrayId::Allocate(boolean enableMultiSite)
{
    // The policy is that if you call Allocate when we are already allocated,
    // then you asking to reallocate. This is consistent with ev_ArrayId.
    // So first call our Deallocate, then make a new id. Deallocate decrements
    // the idRef, which handles it's own memory management. 
    Deallocate();
    idRef = new IdRef(TRUE, enableMultiSite);

    // invalidate the multi-dim access coordinate - it can't possibly make sense now
    if (accessCoord.IsValid())
      accessCoord = ev_ArrayCoordinate();
}

void evc_ArrayId::Deallocate()
{
  if (idRef) {
      // This was deallocating the ev_ArrayId in idRef - but that is wrong.
      // Instead we need to adjust our own reference counter, which is in idRef,
      // not the reference counter for the ev_ArrayId that we are wrapped around.
      IdRef::decrement(idRef);
      idRef = NULL;

      // invalidate the multi-dim access coordinate
      if (accessCoord.IsValid())
	accessCoord = ev_ArrayCoordinate();
  }
}

void evc_ArrayId::DebugDump(FILE *fp, int indent) const
{
    if (idRef)
        idRef->id->DebugDump(fp, indent);
    else
        fprintf(fp, "%sevc_ArrayId is not allocated.\n",
                EV_NS(BaseSharedObject::Indent(indent)));

}



