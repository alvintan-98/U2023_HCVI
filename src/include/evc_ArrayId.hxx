//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ArrayId.hxx
// Created: Sep 08, 1997
// Description:
//

#ifndef EVC_ARRAYID_HXX
#define EVC_ARRAYID_HXX

#include <tr_typedefs.h>
#include <Multisite.hxx>

// This has the typedefs for ev_ArrayFloat and ev_ArrayInt
#include <ArrayTypes.hxx>

class Expr;
class ExprValueType;
class ExprType;

class ev_ArrayId;

class evc_ArrayId {

  public:
    ~evc_ArrayId();

    evc_ArrayId(boolean makeData = TRUE, boolean enableMultiSite = FALSE);
    
    evc_ArrayId(const evc_ArrayId &);
    evc_ArrayId(const ev_ArrayId &);

    // The coordinate argument here is the multi-dim access coordinate and is only
    // relevant if the array id argument is a multi-dimensional array. When set, this
    // evc_ArrayId wrapper would behave like a 1 dimensional array whenever the
    // accessors without the coord argument are called.
    evc_ArrayId(const evc_ArrayId &, const ev_ArrayCoordinate&);
    evc_ArrayId(const ev_ArrayId &, const ev_ArrayCoordinate&);
  
    evc_ArrayId& operator=(const evc_ArrayId&);
    evc_ArrayId& operator=(const ev_ArrayId&);

    //
    // THIS FUNCTION IS NOT INTENDED FOR USE BY THE GENERAL USER.
    //
    // This version of "new" does not allocate any memory - instead it is passed a
    // pointer to memory already allocated (e.g. perhaps in shared memory) but not
    // initialized. By calling this function the constructor will be called to properly
    // initialize the evc_ArrayId. This function is intended for use by the
    // EV_ArrayIdArray class which is used by test methods for multi-column
    // evc_ArrayId arguments. The allocation of these arrays is handled
    // internally by the Mid load functions.
    void* operator new(size_t, void *my_pointer) { return my_pointer; }
  
    // This standard version of operator new had to be added after the overloaded
    // version above was added because overloading any version will hide all the rest.
    void* operator new(size_t size) { return ::operator new(size); }
  
    void operator delete (void*) {};

    // These functions call the conversion function provided to convert each data
    // value in the array. The first uses its internal data for both the input
    // to the conversion function as well as to hold the converted output.
    // The second version also uses its internal data for the input to the
    // conversion function but creates a new array to hold the output - the id of
    // the output array is returned.
    evc_ArrayId ConvertData(ArrayValueConversionFn) const;

    boolean operator==(const evc_ArrayId&) const;
    boolean operator==(const ev_ArrayId&) const;

    boolean operator!=(const evc_ArrayId &id) const
    {
        if (*this == id)
            return FALSE;
        else
            return TRUE;
    };

    boolean operator!=(const ev_ArrayId &id) const
    {
        if (*this == id)
            return FALSE;
        else
            return TRUE;
    };

    int GetNumDimensions() const;

    const ExprType &GetDataType() const;
    const ExprType &GetIndexType() const;
    
    // Note: These functions convert the arg to int/float respectively to
    // match actual data. SetFloatValue will also do inverse IntForFloat conversion.

    boolean IsValid() const;

    // Does initial allocation if we're in the invalid state.
    // If we already have data allocated, then deallocates first and
    // allocates a new data array for this id.
    void Allocate(boolean enableMultiSite = FALSE);

    // Decrements usage and sets id to the invalid state
    void Deallocate();

    void DebugDump(FILE *fp = stdout, int indent = 0) const;

  private:
    friend class ev_ArrayId;

    struct IdRef;
    IdRef *idRef;

    // If the ArrayId we are wrapped around is multi-dimensional, then the user can
    // access one of its data arrays as 1-dim array by setting this coordinate. If
    // this is set, it will be passed to the ArrayId as the coord in all appropriate
    // accessors called without the coord. 
    // This provides a low overhead mechanism for translating from a multi-dimensional
    // array to a 1-dim array.
    ev_ArrayCoordinate accessCoord;
  
    friend class Expr;
    ev_ArrayId* GetArrayId();
    const ev_ArrayId* GetArrayId() const;
};


// We do not really need a separate type for MultiSite arrays
// because the evc_ArrayId class itself handles that.
// But this class makes the multi-site code generation for
// test methods more consistent.
class ev_multi_evc_ArrayId : public evc_ArrayId
{
  public:
    ev_multi_evc_ArrayId(boolean DoAlloc = TRUE) : evc_ArrayId(DoAlloc, TRUE) { };
    ev_multi_evc_ArrayId(const ev_multi_evc_ArrayId &id) : evc_ArrayId(id) { };

    ~ev_multi_evc_ArrayId() {};

    ev_multi_evc_ArrayId& operator=(const evc_ArrayId &id)
    {
        evc_ArrayId::operator=(id);
        return *this;
    };
    ev_multi_evc_ArrayId& operator=(const ev_multi_evc_ArrayId &id)
    {
        evc_ArrayId::operator=(id);
        return *this;
    };

    void Allocate() {
        evc_ArrayId::Allocate(TRUE);
    };

  
    //
    // THIS FUNCTION IS NOT INTENDED FOR USE BY THE GENERAL USER.
    //
    // This version of "new" does not allocate any memory - instead it is passed a
    // pointer to memory already allocated (e.g. perhaps in shared memory) but not
    // initialized. By calling this function the constructor will be called to properly
    // initialize the ev_multi_evc_ArrayId. This function is intended for use by the
    // EV_ArrayIdArray class which is used by test methods for multi-column
    // ev_multi_evc_ArrayId arguments. The allocation of these arrays is handled
    // internally by the Mid load functions.
    void* operator new(size_t, void *my_pointer) { return my_pointer; }
  
    // This standard version of operator new had to be added after the overloaded
    // version above was added because overloading any version will hide all the rest.
    void* operator new(size_t size) { return ::operator new(size); }

    void operator delete (void*) {};
};


#endif

