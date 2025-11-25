#ifndef ARR_SUPPORT_H
#define ARR_SUPPORT_H
// ****************************** Unison ***************************************
// ArrSupport.h
// Internal array support for structured variables.
// ****************************** Unison ***************************************

#include "user/PinVars.h"

#include <UTLErrorHandlerEnum.hxx>
#include <list>
#include <utl_ObjHdr.h>


#include <cstring>
#include <mutex>
#include <vector>

// ***************************************************************************** 
namespace UTL { class PinML; }

UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const UTL::PinML &pins, const char *str = NULL);
UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, UTL::SITE site, const char *str = NULL);
UTL_ERR_DIALOG_ANSWER utl_SVReportError(UTL_ERR_CODE code, const UTL::PinML &pins, UTL::SITE site, const char *str = NULL);

// ***************************************************************************** 
// utl_BasicIter class. Base class of data iterators used for common communication.

template <class ST, UTL::SV_TYPE VT>
class utl_BasicStorage;				// forward reference
template <class ST, UTL::SV_TYPE VT>
class utl_BasicArr;				// forward reference
namespace UTL
{
    class StringS;                                                     // forward reference
    class BasicVar;                                                    // forward reference
    class IntS;                                                        // forward reference
    class IntM;                                                        // forward reference
    class IntS1D;                                                      // forward reference
    class IntM1D;                                                      // forward reference
    class IntSL;                                                       // forward reference
    class IntML;                                                       // forward reference
    class UnsignedS;                                                   // forward reference
    class UnsignedM;                                                   // forward reference
    class UnsignedS1D;                                                 // forward reference
    class UnsignedM1D;                                                 // forward reference
    class UnsignedSL;                                                  // forward reference
    class UnsignedML;                                                  // forward reference
    class FloatS;                                                      // forward reference
    class FloatM;                                                      // forward reference
    class FloatS1D;                                                    // forward reference
    class FloatM1D;                                                    // forward reference
    class FloatSL;                                                     // forward reference
    class FloatML;                                                     // forward reference
    class BoolS;                                                       // forward reference
    class BoolM;                                                       // forward reference
    class BoolS1D;                                                     // forward reference
    class BoolM1D;                                                     // forward reference
    class StringS;                                                     // forward reference
    class StringM;                                                     // forward reference
    class StringS1D;                                                   // forward reference
    class StringM1D;                                                   // forward reference
    class StringSL;                                                    // forward reference
    class ObjectS;                                                     // forward reference
    class ObjectM;                                                     // forward reference
    class ObjectS1D;                                                   // forward reference
    class ObjectM1D;                                                   // forward reference
    class ObjectSL;                                                    // forward reference
    class ObjectML;                                                    // forward reference
    class StringML;                                                    // forward reference
    class PinM;                                                        // forward reference
    class PinML;                                                       // forward reference
}

template <class ST, UTL::SV_TYPE VT>
class utl_BasicIter {
    public:
	utl_BasicIter(int dim = -1, const utl_BasicStorage<ST,VT> *parent = NULL) : Dim(dim),
								Parent(NULL)
	{
	    if (parent != NULL)
		SetParent(parent);
	}
	utl_BasicIter(const utl_BasicIter &ot) : Dim(ot.Dim), Parent(NULL)
	{
	    if (ot.Parent != NULL)
		SetParent(ot.Parent);
	}
	virtual ~utl_BasicIter()
	{
	    RemoveParent();
	}

	utl_BasicIter &operator = (const utl_BasicIter &);
	int GetDim() const
	{
	    return Dim;
	}
	const utl_BasicStorage<ST,VT> *GetParent() const
	{
	    return Parent;
	}
	void SetParent(const utl_BasicStorage<ST,VT> *parent);
	void RemoveParent(bool removeParent = true);

	virtual void NotifyChange() = 0;
	virtual void Set(const utl_BasicStorage<ST,VT> &, int, const ST *, const ST *) = 0;
	virtual void Set(const utl_BasicArr<ST,VT> &, int, int, int) = 0;
	void NotifyDelete()
	{
	    RemoveParent();
	    NotifyChange();
	}
    protected:
	int Dim;
	const utl_BasicStorage<ST,VT> *Parent;
};

// ***************************************************************************** 
// utl_BasicRIter class - base read only data iterator class. This class is 
// a template that supports all the UTL::SV_TYPE classes. 

template <class ST, UTL::SV_TYPE VT>
class utl_BasicRWIter;					// forward reference

template <class ST, UTL::SV_TYPE VT>
class utl_BasicRIter : public utl_BasicIter<ST,VT> {
    public:
	utl_BasicRIter() : utl_BasicIter<ST,VT>(), Start(NULL), Ptr(NULL), Last(NULL)
	{
	}
	utl_BasicRIter(const utl_BasicRIter &ot) : utl_BasicIter<ST,VT>(ot), Start(ot.Start), Ptr(ot.Ptr), Last(ot.Last)
	{
	}
	utl_BasicRIter(const utl_BasicRWIter<ST,VT> &ot) : utl_BasicIter<ST,VT>(ot), Start(ot.Start), Ptr(ot.Ptr), Last(ot.Last)
	{
	}
	virtual ~utl_BasicRIter()
	{
	    Ptr = NULL;
	}

	inline utl_BasicRIter &operator ++()
	{
	    if (Ptr == Last)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr++;
	    return *this;
	}
	inline utl_BasicRIter &operator ++(int)
	{
	    if (Ptr == Last)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr++;
	    return *this;
	}
	utl_BasicRIter &operator += (int inc)
	{
	    if (Ptr >= Last)
		Ptr = NULL;
	    else if (Ptr != NULL) {
		Ptr += inc;
		if (Ptr > Last)
		    Ptr = NULL;
	    }
	    return *this;
	}
	inline utl_BasicRIter &operator --()
	{
	    if (Ptr == Start)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr--;
	    return *this;
	}
	inline utl_BasicRIter &operator --(int)
	{
	    if (Ptr == Start)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr--;
	    return *this;
	}
	utl_BasicRIter &operator -= (int inc)
	{
	    if (Ptr <= Start)
		Ptr = NULL;
	    else if (Ptr != NULL) {
		Ptr -= inc;
		if (Ptr < Start)
		    Ptr = NULL;
	    }
	    return *this;
	}
	bool operator == (const utl_BasicRIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last)) ? true : false;
	}
	bool operator != (const utl_BasicRIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last)) ? false : true;
	}
	inline const ST &operator *() const
	{
            if (Ptr)
                return *Ptr;
            return StaticValue<ST>::val();
	}
	utl_BasicRIter &operator = (const utl_BasicRIter &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Start = ot.Start;
	    Ptr = ot.Ptr;
	    Last = ot.Last;
	    return *this;
	}
	utl_BasicRIter &operator = (const utl_BasicRWIter<ST,VT> &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Start = ot.Start;
	    Ptr = ot.Ptr;
	    Last = ot.Last;
	    return *this;
	}
	virtual void Set(const utl_BasicStorage<ST,VT> &parent, int dim, const ST *start, const ST *last)
	{
	    this->SetParent(&parent);
	    this->Dim = dim;
	    Start = start;
	    Last = last;
	}
	virtual void Set(const utl_BasicArr<ST,VT> &parent, int dim, int start, int last)
	{
			// not used on this variation of iterator
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: improper usage of variable arrays");
	}
	void Begin()
	{
	    Ptr = Start;
	}
	void RBegin()
	{
	    Ptr = Last;
	}
	inline bool End() const
	{
	    return (Ptr == NULL) ? true : false;
	}
	virtual void NotifyChange()
	{
	    Ptr = Start = Last = NULL;
	}
    private:
	const ST *Start;
	const ST *Ptr;
	const ST *Last;
};

// RIter
typedef utl_BasicRIter<int,UTL::SV_INT> utl_IntRIter;
typedef utl_BasicRIter<unsigned,UTL::SV_UINT> utl_UnsignedRIter;
typedef utl_BasicRIter<double,UTL::SV_FLOAT> utl_FloatRIter;
typedef utl_BasicRIter<bool,UTL::SV_BOOL> utl_BoolRIter;
typedef utl_BasicRIter<UTL::Object,UTL::SV_OBJECT> utl_ObjectRIter;
typedef utl_BasicRIter<UTL::StringS,UTL::SV_STRING> utl_StringRIter;
typedef utl_BasicRIter<int,UTL::SV_ENUM> utl_EnumRIter;
// ArrayOfRIter
typedef utl_BasicRIter<UTL::BasicVar,UTL::SV_TYPE_NONE> utl_ArrayOfBasicVarRIter;

typedef utl_BasicRIter<UTL::IntS,UTL::SV_INT> utl_ArrayOfIntSRIter;
typedef utl_BasicRIter<UTL::IntM,UTL::SV_INT> utl_ArrayOfIntMRIter;
typedef utl_BasicRIter<UTL::IntS1D,UTL::SV_INT> utl_ArrayOfIntS1DRIter;
typedef utl_BasicRIter<UTL::IntM1D,UTL::SV_INT> utl_ArrayOfIntM1DRIter;
typedef utl_BasicRIter<UTL::IntS2D,UTL::SV_INT> utl_ArrayOfIntS2DRIter;
typedef utl_BasicRIter<UTL::IntM2D,UTL::SV_INT> utl_ArrayOfIntM2DRIter;
typedef utl_BasicRIter<UTL::IntSL,UTL::SV_INT> utl_ArrayOfIntSLRIter;
typedef utl_BasicRIter<UTL::IntML,UTL::SV_INT> utl_ArrayOfIntMLRIter;

typedef utl_BasicRIter<UTL::UnsignedS,UTL::SV_UINT> utl_ArrayOfUnsignedSRIter;
typedef utl_BasicRIter<UTL::UnsignedM,UTL::SV_UINT> utl_ArrayOfUnsignedMRIter;
typedef utl_BasicRIter<UTL::UnsignedS1D,UTL::SV_UINT> utl_ArrayOfUnsignedS1DRIter;
typedef utl_BasicRIter<UTL::UnsignedM1D,UTL::SV_UINT> utl_ArrayOfUnsignedM1DRIter;
typedef utl_BasicRIter<UTL::UnsignedS2D,UTL::SV_UINT> utl_ArrayOfUnsignedS2DRIter;
typedef utl_BasicRIter<UTL::UnsignedM2D,UTL::SV_UINT> utl_ArrayOfUnsignedM2DRIter;
typedef utl_BasicRIter<UTL::UnsignedSL,UTL::SV_UINT> utl_ArrayOfUnsignedSLRIter;
typedef utl_BasicRIter<UTL::UnsignedML,UTL::SV_UINT> utl_ArrayOfUnsignedMLRIter;

typedef utl_BasicRIter<UTL::FloatS,UTL::SV_FLOAT> utl_ArrayOfFloatSRIter;
typedef utl_BasicRIter<UTL::FloatM,UTL::SV_FLOAT> utl_ArrayOfFloatMRIter;
typedef utl_BasicRIter<UTL::FloatS1D,UTL::SV_FLOAT> utl_ArrayOfFloatS1DRIter;
typedef utl_BasicRIter<UTL::FloatM1D,UTL::SV_FLOAT> utl_ArrayOfFloatM1DRIter;
typedef utl_BasicRIter<UTL::FloatS2D,UTL::SV_FLOAT> utl_ArrayOfFloatS2DRIter;
typedef utl_BasicRIter<UTL::FloatM2D,UTL::SV_FLOAT> utl_ArrayOfFloatM2DRIter;
typedef utl_BasicRIter<UTL::FloatSL,UTL::SV_FLOAT> utl_ArrayOfFloatSLRIter;
typedef utl_BasicRIter<UTL::FloatML,UTL::SV_FLOAT> utl_ArrayOfFloatMLRIter;

typedef utl_BasicRIter<UTL::BoolS,UTL::SV_BOOL> utl_ArrayOfBoolSRIter;
typedef utl_BasicRIter<UTL::BoolM,UTL::SV_BOOL> utl_ArrayOfBoolMRIter;
typedef utl_BasicRIter<UTL::BoolS1D,UTL::SV_BOOL> utl_ArrayOfBoolS1DRIter;
typedef utl_BasicRIter<UTL::BoolM1D,UTL::SV_BOOL> utl_ArrayOfBoolM1DRIter;
typedef utl_BasicRIter<UTL::BoolS2D,UTL::SV_BOOL> utl_ArrayOfBoolS2DRIter;
typedef utl_BasicRIter<UTL::BoolM2D,UTL::SV_BOOL> utl_ArrayOfBoolM2DRIter;

typedef utl_BasicRIter<UTL::StringS,UTL::SV_STRING> utl_ArrayOfStringSRIter;
typedef utl_BasicRIter<UTL::StringM,UTL::SV_STRING> utl_ArrayOfStringMRIter;
typedef utl_BasicRIter<UTL::StringS1D,UTL::SV_STRING> utl_ArrayOfStringS1DRIter;
typedef utl_BasicRIter<UTL::StringM1D,UTL::SV_STRING> utl_ArrayOfStringM1DRIter;
typedef utl_BasicRIter<UTL::StringS2D,UTL::SV_STRING> utl_ArrayOfStringS2DRIter;
typedef utl_BasicRIter<UTL::StringM2D,UTL::SV_STRING> utl_ArrayOfStringM2DRIter;
typedef utl_BasicRIter<UTL::StringSL,UTL::SV_STRING> utl_ArrayOfStringSLRIter;
typedef utl_BasicRIter<UTL::StringML,UTL::SV_STRING> utl_ArrayOfStringMLRIter;

typedef utl_BasicRIter<UTL::ObjectS,UTL::SV_OBJECT> utl_ArrayOfObjectSRIter;
typedef utl_BasicRIter<UTL::ObjectM,UTL::SV_OBJECT> utl_ArrayOfObjectMRIter;
typedef utl_BasicRIter<UTL::ObjectS1D,UTL::SV_OBJECT> utl_ArrayOfObjectS1DRIter;
typedef utl_BasicRIter<UTL::ObjectM1D,UTL::SV_OBJECT> utl_ArrayOfObjectM1DRIter;
typedef utl_BasicRIter<UTL::ObjectS2D,UTL::SV_OBJECT> utl_ArrayOfObjectS2DRIter;
typedef utl_BasicRIter<UTL::ObjectM2D,UTL::SV_OBJECT> utl_ArrayOfObjectM2DRIter;
typedef utl_BasicRIter<UTL::ObjectSL,UTL::SV_OBJECT> utl_ArrayOfObjectSLRIter;
typedef utl_BasicRIter<UTL::ObjectML,UTL::SV_OBJECT> utl_ArrayOfObjectMLRIter;

typedef utl_BasicRIter<UTL::BasicEnumS,UTL::SV_ENUM> utl_ArrayOfEnumSRIter;
typedef utl_BasicRIter<UTL::BasicEnumM,UTL::SV_ENUM> utl_ArrayOfEnumMRIter;
typedef utl_BasicRIter<UTL::BasicEnumS1D,UTL::SV_ENUM> utl_ArrayOfEnumS1DRIter;
typedef utl_BasicRIter<UTL::BasicEnumM1D,UTL::SV_ENUM> utl_ArrayOfEnumM1DRIter;
typedef utl_BasicRIter<UTL::BasicEnumS2D,UTL::SV_ENUM> utl_ArrayOfEnumS2DRIter;
typedef utl_BasicRIter<UTL::BasicEnumM2D,UTL::SV_ENUM> utl_ArrayOfEnumM2DRIter;
typedef utl_BasicRIter<UTL::BasicEnumSL,UTL::SV_ENUM> utl_ArrayOfEnumSLRIter;
typedef utl_BasicRIter<UTL::BasicEnumML,UTL::SV_ENUM> utl_ArrayOfEnumMLRIter;

typedef utl_BasicRIter<UTL::PinM,UTL::SV_PIN> utl_ArrayOfPinMRIter;
typedef utl_BasicRIter<UTL::PinML,UTL::SV_PIN> utl_ArrayOfPinMLRIter;

// ***************************************************************************** 
// utl_BasicRWIter class - base read / write data iterator class. This class is 
// a template that supports all the UTL::SV_TYPE classes. 

template <class ST, UTL::SV_TYPE VT>
class utl_BasicRWIter : public utl_BasicIter<ST,VT> {
    public:
	utl_BasicRWIter() : utl_BasicIter<ST,VT>(), Start(NULL), Ptr(NULL), Last(NULL)
	{
	}
	utl_BasicRWIter(const utl_BasicRWIter &ot) : utl_BasicIter<ST,VT>(ot), Start(ot.Start), Ptr(ot.Ptr), Last(ot.Last)
	{
	}
	virtual ~utl_BasicRWIter()
	{
	    Ptr = NULL;
	}

	inline utl_BasicRWIter &operator ++()
	{
	    if (Ptr >= Last)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr++;
	    return *this;
	}
	inline utl_BasicRWIter &operator ++(int)
	{
	    if (Ptr >= Last)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr++;
	    return *this;
	}
	utl_BasicRWIter &operator += (int inc)
	{
	    if (Ptr >= Last)
		Ptr = NULL;
	    else if (Ptr != NULL) {
		Ptr += inc;
		if (Ptr > Last)
		    Ptr = NULL;
	    }
	    return *this;
	}
	inline utl_BasicRWIter &operator --()
	{
	    if (Ptr <= Start)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr--;
	    return *this;
	}
	inline utl_BasicRWIter &operator --(int)
	{
	    if (Ptr <= Start)
		Ptr = NULL;
	    else if (Ptr != NULL)
		Ptr--;
	    return *this;
	}
	utl_BasicRWIter &operator -= (int inc)
	{
	    if (Ptr <= Start)
		Ptr = NULL;
	    else if (Ptr != NULL) {
		Ptr -= inc;
		if (Ptr < Start)
		    Ptr = NULL;
	    }
	    return *this;
	}
	bool operator == (const utl_BasicRWIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last)) ? true : false;
	}
	bool operator != (const utl_BasicRWIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last)) ? false : true;
	}
	inline ST &operator *()
	{
	    if (Ptr != NULL)
                return *Ptr;
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
	    return StaticValue<ST>::val();
	}
	inline const ST &operator *() const
	{
            if (Ptr)
                return *Ptr;
	    return StaticValue<ST>::val();
	}
	utl_BasicRWIter &operator = (const utl_BasicRWIter &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Start = ot.Start;
	    Ptr = ot.Ptr;
	    Last = ot.Last;
	    return *this;
	}
	virtual void Set(const utl_BasicStorage<ST,VT> &parent, int dim, const ST *start, const ST *last)
	{
	    this->SetParent(&parent);
	    this->Dim = dim;
	    Start = (ST *)start;
	    Last = (ST *)last;
	}
	virtual void Set(const utl_BasicArr<ST,VT> &parent, int dim, int start, int last)
	{
			// not used on this variation of iterator
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: improper usage of variable arrays");
	}
	void Begin()
	{
	    Ptr = Start;
	}
	void RBegin()
	{
	    Ptr = Last;
	}
	inline bool End() const
	{
	    return (Ptr == NULL) ? true : false;
	}
	virtual void NotifyChange()
	{
	    Ptr = Start = Last = NULL;
	}

	friend class utl_BasicRIter<ST,VT>;
    private:
	ST *Start;
	ST *Ptr;
	ST *Last;
};

// RWIter
typedef utl_BasicRWIter<int,UTL::SV_INT> utl_IntRWIter;
typedef utl_BasicRWIter<unsigned,UTL::SV_UINT> utl_UnsignedRWIter;
typedef utl_BasicRWIter<double,UTL::SV_FLOAT> utl_FloatRWIter;
typedef utl_BasicRWIter<bool,UTL::SV_BOOL> utl_BoolRWIter;
typedef utl_BasicRWIter<UTL::Object,UTL::SV_OBJECT> utl_ObjectRWIter;
typedef utl_BasicRWIter<UTL::StringS,UTL::SV_STRING> utl_StringRWIter;
typedef utl_BasicRWIter<int,UTL::SV_ENUM> utl_EnumRWIter;
// ArrayOfRWIter
typedef utl_BasicRWIter<UTL::BasicVar,UTL::SV_TYPE_NONE> utl_ArrayOfBasicVarRWIter;

typedef utl_BasicRWIter<UTL::IntS,UTL::SV_INT> utl_ArrayOfIntSRWIter;
typedef utl_BasicRWIter<UTL::IntM,UTL::SV_INT> utl_ArrayOfIntMRWIter;
typedef utl_BasicRWIter<UTL::IntS1D,UTL::SV_INT> utl_ArrayOfIntS1DRWIter;
typedef utl_BasicRWIter<UTL::IntM1D,UTL::SV_INT> utl_ArrayOfIntM1DRWIter;
typedef utl_BasicRWIter<UTL::IntS2D,UTL::SV_INT> utl_ArrayOfIntS2DRWIter;
typedef utl_BasicRWIter<UTL::IntM2D,UTL::SV_INT> utl_ArrayOfIntM2DRWIter;
typedef utl_BasicRWIter<UTL::IntSL,UTL::SV_INT> utl_ArrayOfIntSLRWIter;
typedef utl_BasicRWIter<UTL::IntML,UTL::SV_INT> utl_ArrayOfIntMLRWIter;

typedef utl_BasicRWIter<UTL::UnsignedS,UTL::SV_UINT> utl_ArrayOfUnsignedSRWIter;
typedef utl_BasicRWIter<UTL::UnsignedM,UTL::SV_UINT> utl_ArrayOfUnsignedMRWIter;
typedef utl_BasicRWIter<UTL::UnsignedS1D,UTL::SV_UINT> utl_ArrayOfUnsignedS1DRWIter;
typedef utl_BasicRWIter<UTL::UnsignedM1D,UTL::SV_UINT> utl_ArrayOfUnsignedM1DRWIter;
typedef utl_BasicRWIter<UTL::UnsignedS2D,UTL::SV_UINT> utl_ArrayOfUnsignedS2DRWIter;
typedef utl_BasicRWIter<UTL::UnsignedM2D,UTL::SV_UINT> utl_ArrayOfUnsignedM2DRWIter;
typedef utl_BasicRWIter<UTL::UnsignedSL,UTL::SV_UINT> utl_ArrayOfUnsignedSLRWIter;
typedef utl_BasicRWIter<UTL::UnsignedML,UTL::SV_UINT> utl_ArrayOfUnsignedMLRWIter;

typedef utl_BasicRWIter<UTL::FloatS,UTL::SV_FLOAT> utl_ArrayOfFloatSRWIter;
typedef utl_BasicRWIter<UTL::FloatM,UTL::SV_FLOAT> utl_ArrayOfFloatMRWIter;
typedef utl_BasicRWIter<UTL::FloatS1D,UTL::SV_FLOAT> utl_ArrayOfFloatS1DRWIter;
typedef utl_BasicRWIter<UTL::FloatM1D,UTL::SV_FLOAT> utl_ArrayOfFloatM1DRWIter;
typedef utl_BasicRWIter<UTL::FloatS2D,UTL::SV_FLOAT> utl_ArrayOfFloatS2DRWIter;
typedef utl_BasicRWIter<UTL::FloatM2D,UTL::SV_FLOAT> utl_ArrayOfFloatM2DRWIter;
typedef utl_BasicRWIter<UTL::FloatSL,UTL::SV_FLOAT> utl_ArrayOfFloatSLRWIter;
typedef utl_BasicRWIter<UTL::FloatML,UTL::SV_FLOAT> utl_ArrayOfFloatMLRWIter;

typedef utl_BasicRWIter<UTL::BoolS,UTL::SV_BOOL> utl_ArrayOfBoolSRWIter;
typedef utl_BasicRWIter<UTL::BoolM,UTL::SV_BOOL> utl_ArrayOfBoolMRWIter;
typedef utl_BasicRWIter<UTL::BoolS1D,UTL::SV_BOOL> utl_ArrayOfBoolS1DRWIter;
typedef utl_BasicRWIter<UTL::BoolM1D,UTL::SV_BOOL> utl_ArrayOfBoolM1DRWIter;
typedef utl_BasicRWIter<UTL::BoolS2D,UTL::SV_BOOL> utl_ArrayOfBoolS2DRWIter;
typedef utl_BasicRWIter<UTL::BoolM2D,UTL::SV_BOOL> utl_ArrayOfBoolM2DRWIter;

typedef utl_BasicRWIter<UTL::StringS,UTL::SV_STRING> utl_ArrayOfStringSRWIter;
typedef utl_BasicRWIter<UTL::StringM,UTL::SV_STRING> utl_ArrayOfStringMRWIter;
typedef utl_BasicRWIter<UTL::StringS1D,UTL::SV_STRING> utl_ArrayOfStringS1DRWIter;
typedef utl_BasicRWIter<UTL::StringM1D,UTL::SV_STRING> utl_ArrayOfStringM1DRWIter;
typedef utl_BasicRWIter<UTL::StringS2D,UTL::SV_STRING> utl_ArrayOfStringS2DRWIter;
typedef utl_BasicRWIter<UTL::StringM2D,UTL::SV_STRING> utl_ArrayOfStringM2DRWIter;
typedef utl_BasicRWIter<UTL::StringSL,UTL::SV_STRING> utl_ArrayOfStringSLRWIter;
typedef utl_BasicRWIter<UTL::StringML,UTL::SV_STRING> utl_ArrayOfStringMLRWIter;

typedef utl_BasicRWIter<UTL::ObjectS,UTL::SV_OBJECT> utl_ArrayOfObjectSRWIter;
typedef utl_BasicRWIter<UTL::ObjectM,UTL::SV_OBJECT> utl_ArrayOfObjectMRWIter;
typedef utl_BasicRWIter<UTL::ObjectS1D,UTL::SV_OBJECT> utl_ArrayOfObjectS1DRWIter;
typedef utl_BasicRWIter<UTL::ObjectM1D,UTL::SV_OBJECT> utl_ArrayOfObjectM1DRWIter;
typedef utl_BasicRWIter<UTL::ObjectS2D,UTL::SV_OBJECT> utl_ArrayOfObjectS2DRWIter;
typedef utl_BasicRWIter<UTL::ObjectM2D,UTL::SV_OBJECT> utl_ArrayOfObjectM2DRWIter;
typedef utl_BasicRWIter<UTL::ObjectSL,UTL::SV_OBJECT> utl_ArrayOfObjectSLRWIter;
typedef utl_BasicRWIter<UTL::ObjectML,UTL::SV_OBJECT> utl_ArrayOfObjectMLRWIter;

typedef utl_BasicRWIter<UTL::BasicEnumS,UTL::SV_ENUM> utl_ArrayOfEnumSRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumM,UTL::SV_ENUM> utl_ArrayOfEnumMRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumS1D,UTL::SV_ENUM> utl_ArrayOfEnumS1DRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumM1D,UTL::SV_ENUM> utl_ArrayOfEnumM1DRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumS2D,UTL::SV_ENUM> utl_ArrayOfEnumS2DRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumM2D,UTL::SV_ENUM> utl_ArrayOfEnumM2DRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumSL,UTL::SV_ENUM> utl_ArrayOfEnumSLRWIter;
typedef utl_BasicRWIter<UTL::BasicEnumML,UTL::SV_ENUM> utl_ArrayOfEnumMLRWIter;

typedef utl_BasicRWIter<UTL::PinM,UTL::SV_PIN> utl_ArrayOfPinMRWIter;
typedef utl_BasicRWIter<UTL::PinML,UTL::SV_PIN> utl_ArrayOfPinMLRWIter;

// ***************************************************************************** 
// utl_BasicStorage class - array data storage class. This class contains the raw
// storage for arrays. In this design, all dimensions (1D, 2D, 3D) are stored as
// a large block with a record defining it's layout. Keep in mind that only the S
// (versus M) versions of the structured variables support access to this data.

enum UTL_DIM_TYPE {
    UTL_DIM_TYPE_1D,
    UTL_DIM_TYPE_2D,
    UTL_DIM_TYPE_3D,
    UTL_DIM_TYPE_MAX
};

template <class ST, UTL::SV_TYPE VT>
class utl_BasicStorage {
    public:
	utl_BasicStorage(unsigned d1 = 0, unsigned d2 = 0, unsigned d3 = 0) : MaxDim(0), 
						Dims(), DStrides(), DataSize(0), Data(NULL), Refs(), iterMtx(), refMtx()
	{
	    unsigned dim1 = (d3 > 0) ? d3 : (d2 > 0) ? d2 : d1;
	    unsigned dim2 = (d3 > 0) ? d2 : (d2 > 0) ? d1 : 0;
	    unsigned dim3 = (d3 > 0) ? d1 : 0;
	    MaxDim = (dim3 > 0) ? UTL_DIM_TYPE_3D : (dim2 > 0) ? UTL_DIM_TYPE_2D : UTL_DIM_TYPE_1D;
	    Dims[UTL_DIM_TYPE_1D] = dim1;
	    DStrides[UTL_DIM_TYPE_1D] = 1;
	    Dims[UTL_DIM_TYPE_2D] = dim2;
	    DStrides[UTL_DIM_TYPE_2D] = DStrides[UTL_DIM_TYPE_1D] * dim1;
	    Dims[UTL_DIM_TYPE_3D] = dim3;
	    DStrides[UTL_DIM_TYPE_3D] = DStrides[UTL_DIM_TYPE_2D] * dim2;
	    size_t dsize = dim1 * ((dim2 > 0) ? dim2 : 1) * ((dim3 > 0) ? dim3 : 1);
	    iResize(dsize);
	}
	utl_BasicStorage(const utl_BasicStorage &ot) : MaxDim(ot.MaxDim), Dims(), DStrides(), Data(NULL), DataSize(0), Refs(), iterMtx(), refMtx()
	{
            memcpy(Dims,ot.Dims,sizeof(Dims));
            memcpy(DStrides,ot.DStrides,sizeof(DStrides));
	    iResize(ot.DataSize);
	    CopyData(ot.Data, ot.DataSize);
	}
        template<class T>
        utl_BasicStorage(const T * arr, size_t d1, size_t d2, size_t d3) : MaxDim(0), Dims(), DStrides(), Data(NULL), DataSize(0), Refs(), iterMtx(), refMtx()
        {
	    unsigned dim1 = (d3 > 0) ? d3 : (d2 > 0) ? d2 : d1;
	    unsigned dim2 = (d3 > 0) ? d2 : (d2 > 0) ? d1 : 0;
	    unsigned dim3 = (d3 > 0) ? d1 : 0;
	    MaxDim = (dim3 > 0) ? UTL_DIM_TYPE_3D : (dim2 > 0) ? UTL_DIM_TYPE_2D : UTL_DIM_TYPE_1D;
	    Dims[UTL_DIM_TYPE_1D] = dim1;
	    DStrides[UTL_DIM_TYPE_1D] = 1;
	    Dims[UTL_DIM_TYPE_2D] = dim2;
	    DStrides[UTL_DIM_TYPE_2D] = DStrides[UTL_DIM_TYPE_1D] * dim1;
	    Dims[UTL_DIM_TYPE_3D] = dim3;
	    DStrides[UTL_DIM_TYPE_3D] = DStrides[UTL_DIM_TYPE_2D] * dim2;
	    size_t dsize = dim1 * ((dim2 > 0) ? dim2 : 1) * ((dim3 > 0) ? dim3 : 1);

            iResize(dsize);
            CopyData(arr, dsize);
        }
	~utl_BasicStorage()
	{
	    NotifyIterDelete();
	    if (Data != NULL) {
		delete[] Data;
		Data = NULL;
		DataSize = 0;
	    }
	}

	utl_BasicStorage &operator = (const utl_BasicStorage &ot)
	{
	    MaxDim = ot.MaxDim;
            memcpy(Dims,ot.Dims,sizeof(Dims));
            memcpy(DStrides,ot.DStrides,sizeof(DStrides));
	    iResize(ot.DataSize);
	    CopyData(ot.Data, ot.DataSize);
	    return *this;
	}

        template <class T>
	void CopyData(const T *data, size_t dsize)
	{
	    if (dsize == DataSize) {
		for (size_t ii = 0; ii < dsize; ii++)
		    Data[ii] = data[ii];
		return;
	    }
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
	}

	int GetMaxDim() const
	{
	    return MaxDim;
	}
	const unsigned *GetDims() const
	{
	    return Dims;
	}
	const unsigned *GetStrides() const
	{
	    return DStrides;
	}
	size_t GetDataSize() const
	{
	    return DataSize;
	}
	ST *GetDataPtr()
	{
	    return Data;
	}
	const ST *GetDataPtr() const
	{
	    return Data;
	}
	UTL::SV_TYPE GetType() const
	{
	    return VT;
	}
	ST *GetElementPtr(const unsigned *indices)
	{
	    ST *ret = Data;
	    for (int ii = MaxDim; ii >= 0; ii--)
                //if (indices[ii] != 0)
                    ret += (DStrides[ii] * indices[ii]);
	    return ret;
	}
	const ST *GetElementPtr(const unsigned *indices) const
	{
	    const ST *ret = Data;
	    for (int ii = MaxDim; ii >= 0; ii--)
                if (indices[ii] != 0)
                    ret += (DStrides[ii] * indices[ii]);
	    return ret;
	}
	void AddRef(const utl_BasicArr<ST,VT> &ref)
	{
	    std::lock_guard<std::mutex> lock(refMtx);
	    Refs.push_back(&ref);
	}
	void RemoveRef(const utl_BasicArr<ST,VT> &ref)
	{
	    std::unique_lock<std::mutex> lock(refMtx);
	    Refs.remove(&ref);
	    if (Refs.size() < 1)
	    {
		lock.unlock();
		lock.release();
		delete this;
	    }
	}
	void AddIter(utl_BasicIter<ST,VT> &ref) const
	{
	    std::lock_guard<std::mutex> lock(iterMtx);
	    Iters.push_back(&ref);		// doesn't change by intent
	}
	void RemoveIter(utl_BasicIter<ST,VT> &ref) const
	{
	    std::lock_guard<std::mutex> lock(iterMtx);
	    Iters.remove(&ref);		// doesn't change by intent
	}
	bool GetRangePointers(const ST *&from, const ST *&to, int dim, const unsigned *indices, unsigned start, unsigned stop) const
	{
	    if ( Data && (dim >= 0) && (dim <= MaxDim)) {
		int lower = 1;
		int ii;
		for (ii = dim - 1; ii >= 0; ii--)
		    lower *= Dims[ii];
		const ST *ptr = Data;
		for (ii = MaxDim; ii > dim; ii--)
		    ptr += (DStrides[ii] * indices[ii]);
		from = ptr + (start * lower);
		to = ptr + (((stop + 1) * lower) - 1) + 1;
		return true;
	    }
	    return false;
	}
	bool GetRangePointers(ST *&from, ST *&to, int dim, const unsigned *indices, unsigned start, unsigned stop)
	{
	    if ( Data && (dim >= 0) && (dim <= MaxDim)) {
		int lower = 1;
		int ii;
		for (ii = dim - 1; ii >= 0; ii--)
		    lower *= Dims[ii];
		ST *ptr = Data;
		for (ii = MaxDim; ii > dim; ii--)
		    ptr += (DStrides[ii] * indices[ii]);
		from = ptr + (start * lower);
		to = ptr + (((stop + 1) * lower) - 1) + 1;
		return true;
	    }
	    return false;
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, int dim, const unsigned *indices, unsigned start, unsigned stop) const
	{
	    unsigned stride = DStrides[dim];
	    ST *data = Data;
	    for (int ii = MaxDim; ii > dim; ii--)
		data += (DStrides[ii] * indices[ii]);
	    iter.Set(*this, dim, data + (stride * start), data + (stride * stop));
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, const utl_BasicIter<ST,VT> &prev, unsigned start, unsigned stop) const
	{
	    int dim = prev.GetDim() - 1;
	    unsigned stride = DStrides[dim];
	    ST *data = *prev;
	    iter.Set(*this, dim, data + (stride * start), data + (stride * stop));
	}
        template<class T>
	void Initialize(const T &init)
	{
	    for (size_t ii = 0; ii < DataSize; ii++)
		Data[ii] = init;
	}
        template<class T>
	size_t Resize(UTL::SV_CONTENT content, int dim1, int dim2, int dim3, const T &val)
	{
	    if ((Dims[UTL_DIM_TYPE_1D] != dim1) || (Dims[UTL_DIM_TYPE_2D] != dim2) || (Dims[UTL_DIM_TYPE_3D] != dim3)) {
                unsigned OldDims[UTL_DIM_TYPE_MAX];
                std::copy(Dims,Dims+UTL_DIM_TYPE_MAX,OldDims);
                unsigned MinDims[UTL_DIM_TYPE_MAX];

	    	Dims[UTL_DIM_TYPE_1D] = dim1;
	    	DStrides[UTL_DIM_TYPE_1D] = 1;
	    	Dims[UTL_DIM_TYPE_2D] = dim2;
	    	DStrides[UTL_DIM_TYPE_2D] = DStrides[UTL_DIM_TYPE_1D] * dim1;
	    	Dims[UTL_DIM_TYPE_3D] = dim3;
	    	DStrides[UTL_DIM_TYPE_3D] = DStrides[UTL_DIM_TYPE_2D] * dim2;
	    	MaxDim = (dim3 > 0) ? UTL_DIM_TYPE_3D : (dim2 > 0) ? UTL_DIM_TYPE_2D : UTL_DIM_TYPE_1D;

                for(int it = 0; it < UTL_DIM_TYPE_MAX; ++it)
                    MinDims[it] = Dims[it] ? std::min(Dims[it],OldDims[it]) : 1;

                size_t dsize = dim1 * ((dim2 > 0) ? dim2 : 1) * ((dim3 > 0) ? dim3 : 1);
	    	int extra = iResize(dsize, OldDims, MinDims, val, content);
		if (dsize > 0)
		    return extra;
	    }
	    else {
		size_t dsize = dim1 * ((dim2 > 0) ? dim2 : 1) * ((dim3 > 0) ? dim3 : 1);
		if (dsize > 0) {
                    if (content == UTL::SV_CONTENT_LOSE)
                        std::fill_n(Data,DataSize,val);
		    return dsize;
		}
	    }
	    return 0;
	}
	size_t Resize(UTL::SV_CONTENT content, int dim1, int dim2 = 0, int dim3 = 0)
	{
	    if ((Dims[UTL_DIM_TYPE_1D] != dim1) || (Dims[UTL_DIM_TYPE_2D] != dim2) || (Dims[UTL_DIM_TYPE_3D] != dim3)) {
                unsigned OldDims[UTL_DIM_TYPE_MAX];
                std::copy(Dims,Dims+UTL_DIM_TYPE_MAX,OldDims);
                unsigned MinDims[UTL_DIM_TYPE_MAX];

	    	Dims[UTL_DIM_TYPE_1D] = dim1;
	    	DStrides[UTL_DIM_TYPE_1D] = 1;
	    	Dims[UTL_DIM_TYPE_2D] = dim2;
	    	DStrides[UTL_DIM_TYPE_2D] = DStrides[UTL_DIM_TYPE_1D] * dim1;
	    	Dims[UTL_DIM_TYPE_3D] = dim3;
	    	DStrides[UTL_DIM_TYPE_3D] = DStrides[UTL_DIM_TYPE_2D] * dim2;
	    	MaxDim = (dim3 > 0) ? UTL_DIM_TYPE_3D : (dim2 > 0) ? UTL_DIM_TYPE_2D : UTL_DIM_TYPE_1D;

                for(int it = 0; it < UTL_DIM_TYPE_MAX; ++it)
                    MinDims[it] = Dims[it] ? std::min(Dims[it],OldDims[it]) : 1;

                size_t dsize = dim1 * ((dim2 > 0) ? dim2 : 1) * ((dim3 > 0) ? dim3 : 1);
	    	return iResize(dsize, OldDims, MinDims, ST(), content);
	    }
            else if (content == UTL::SV_CONTENT_LOSE)
                std::fill_n(Data,DataSize,ST());
	    return 0;
	}
    private:
	int MaxDim;					// highest dimension configured
	unsigned Dims[UTL_DIM_TYPE_MAX];		// size of each dimension
	unsigned DStrides[UTL_DIM_TYPE_MAX];		// data stride of each dimension
	size_t DataSize;				// overall number of data elements
	ST *Data;					// storage
	std::list<const utl_BasicArr<ST,VT> *> Refs;		// std::list of objects that care about me
	mutable std::list< utl_BasicIter<ST,VT> * > Iters;		// std::list of iterators that care about me

	mutable std::mutex iterMtx,refMtx;

	size_t iResize(size_t dsize, unsigned OldDims[UTL_DIM_TYPE_MAX], unsigned MinDims[UTL_DIM_TYPE_MAX], const ST & val = ST(), UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
	{
	    if (dsize != DataSize) {
		size_t ret = (dsize > DataSize) ? dsize - DataSize : 0;
		ST *old_data = Data;
		//int old_dsize = DataSize;
		DataSize = dsize;
		if (DataSize > 0) {
            try
            {
                Data = new ST[DataSize];
                if ((old_data != NULL) && (content == UTL::SV_CONTENT_KEEP)) {
                            for(int it = 0; it < MinDims[2]; ++it)
                            {
                                int ival = it*Dims[0]*Dims[1];
                                int ioval = it*OldDims[0]*OldDims[1];
                                for(int jt = 0; jt < MinDims[1]; ++jt)
                                {
                                    int jval = ival + jt*Dims[0];
                                    int joval = ioval + jt*OldDims[0];
                                    for(int kt = 0; kt < MinDims[0]; ++kt)
                                    {
                                        Data[jval+kt] = old_data[joval+kt];
                                    }
                                    for(int kt = MinDims[0]; kt < Dims[0]; ++kt)
                                    {
                                        Data[jval+kt] = val;
                                    }
                                }
                                for(int jt = MinDims[1]; jt < Dims[1]; ++jt)
                                {
                                    int jval = ival + jt*Dims[0];
                                    for(int kt = 0; kt < Dims[0]; ++kt)
                                        Data[jval+kt] = val;

                                }
                            }
                            for(int it = MinDims[2]; it < Dims[2]; ++it)
                            {
                                int ival = it*Dims[0]*Dims[1];
                                for(int jt = 0; jt < Dims[1]; ++jt)
                                {
                                    int jval = ival + jt*Dims[0];
                                    for(int kt = 0; kt < Dims[0]; ++kt)
                                        Data[jval+kt] = val;

                                }
                            }
                }
                        else
                            std::fill_n(Data,DataSize,val);
            }
            // If we failed to allocate data, cleanup and rethrow
            catch (const std::bad_alloc &)
            {
                Data = NULL;
        		NotifyIterChange();
        		if (old_data != NULL)
        		    delete[] old_data;
                throw;
            }
		}
		else
		    Data = NULL;

		NotifyIterChange();
		if (old_data != NULL)
		    delete[] old_data;
		return ret;
	    }
	    return 0;
	}
        // Resize, no data copy
	size_t iResize(size_t dsize)
	{
	    if (dsize != DataSize) {
		size_t ret = (dsize > DataSize) ? dsize - DataSize : 0;
		ST *old_data = Data;
		//int old_dsize = DataSize;
		DataSize = dsize;
		if (DataSize > 0) {
            try
            {
                Data = new ST[DataSize]();
            }
            catch (const std::bad_alloc&)
            {
                Data = NULL;
        		NotifyIterChange();
        		if (old_data != NULL)
        		    delete[] old_data;
                throw;
            }
		}
		else
		    Data = NULL;
		NotifyIterChange();
		if (old_data != NULL)
		    delete[] old_data;
		return ret;
	    }
	    return 0;
	}
	void NotifyIterChange()
	{
	    std::unique_lock<std::mutex> lock(iterMtx);
	    typename std::list<utl_BasicIter<ST,VT> *>::iterator iter;
	    for (iter = Iters.begin(); iter != Iters.end(); iter++)
	    {
	        if (*iter != NULL)
	            (*iter) -> NotifyChange();
	    }
	    lock.unlock();
	    NotifyParentsOfChange();
	}
	void NotifyIterDelete()
	{
	    std::unique_lock<std::mutex> lock(iterMtx);
	    typename std::list<utl_BasicIter<ST,VT> *>::iterator iter;
	    for (iter = Iters.begin(); iter != Iters.end(); iter++)
	    {
	        if (*iter != NULL)
	        {
	            (*iter) -> RemoveParent(false);
	            (*iter) -> NotifyDelete();
	        }
	    }
	    Iters.clear();
	    lock.unlock();
	    NotifyParentsOfChange();
	}

        void NotifyParentsOfChange()
        {
            std::lock_guard<std::mutex> lock(refMtx);
            typename std::list<const utl_BasicArr<ST,VT> *>::const_iterator it = Refs.begin(), end = Refs.end();
            for(; it != end; ++it)
            {
                if (*it)
                    const_cast<utl_BasicArr<ST,VT>*>(*it)->NotifyOfStorageChange();
            }
        }
};

typedef utl_BasicStorage<int,UTL::SV_INT> utl_IntStorage;
typedef utl_BasicStorage<unsigned,UTL::SV_UINT> utl_UnsignedStorage;
typedef utl_BasicStorage<double,UTL::SV_FLOAT> utl_FloatStorage;
typedef utl_BasicStorage<bool,UTL::SV_BOOL> utl_BoolStorage;
typedef utl_BasicStorage<UTL::Object,UTL::SV_OBJECT> utl_ObjectStorage;
typedef utl_BasicStorage<UTL::StringS,UTL::SV_STRING> utl_StringStorage;
typedef utl_BasicStorage<int,UTL::SV_ENUM> utl_EnumStorage;

// ***************************************************************************** 
// continuation of utl_BasicIter class due to dependancy on utl_BasicStorage.

template <class ST, UTL::SV_TYPE VT>
void utl_BasicIter<ST,VT>::
SetParent(const utl_BasicStorage<ST,VT> *parent)
{
    if (parent != Parent) {
        if (Parent != NULL)
            Parent -> RemoveIter(*this);
        Parent = parent;
        if (Parent != NULL)
            Parent -> AddIter(*this);
    }
}

template <class ST, UTL::SV_TYPE VT>
void utl_BasicIter<ST,VT>::
RemoveParent(bool removeIter)
{
    if (Parent != NULL && removeIter)
        Parent -> RemoveIter(*this);
    Parent = NULL;
}

// ***************************************************************************** 
// utl_BasicArr class - This class is the interface between the internal SV classes 
// and the utl_BasicStorage class. There can be multiple of these classes for each
// storage class: the owner, data slices, and iterators.

class utl_BasicArrBase
{
public:
    utl_BasicArrBase(utl_BasicVar * ptr = NULL) : Parent(ptr) {}
    void NotifyOfStorageChange();
private:
    utl_BasicVar * Parent;
};

template <class ST, UTL::SV_TYPE VT>
class utl_BasicArr : public utl_BasicArrBase {
    public:
							// Generic reference and default constructor
	utl_BasicArr(utl_BasicStorage<ST,VT> *storage = NULL) : Storage(NULL), MaxDim(-1), Owner(false)
	{
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    if (storage != NULL) {
		Storage = storage;
	    	Owner = false;
		Storage -> AddRef(*this);
		MaxDim = Storage -> GetMaxDim();
		memcpy(DimMax, Storage -> GetDims(), (MaxDim + 1) * sizeof(unsigned));
		for (int ii = 0; ii <= MaxDim; ii++)
		    if (DimMax[ii] > 0)
		    	DimMax[ii]--;
	    }
	}

        utl_BasicArr(utl_BasicVar * ot) : utl_BasicArrBase(ot), Storage(NULL), MaxDim(-1), Owner(false)
	{
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	}
							// 1D array creation
	utl_BasicArr(unsigned d1) : Storage(NULL), MaxDim(UTL_DIM_TYPE_1D), Owner(false)
	{
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    Storage = new utl_BasicStorage<ST,VT>(d1);
	    Storage -> AddRef(*this);
	    Owner = true;
	    DimMax[UTL_DIM_TYPE_1D] = (d1 > 0) ? d1 - 1 : 0;
	}
							// 2D array creation
	utl_BasicArr(unsigned d2, unsigned d1) : Storage(NULL), MaxDim(UTL_DIM_TYPE_2D), Owner(false)
	{
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    Storage = new utl_BasicStorage<ST,VT>(d2, d1);
	    Owner = true;
	    Storage -> AddRef(*this);
	    DimMax[UTL_DIM_TYPE_1D] = (d1 > 0) ? d1 - 1 : 0;
	    DimMax[UTL_DIM_TYPE_2D] = (d2 > 0) ? d2 - 1 : 0;
	}
							// 3D array creation
	utl_BasicArr(unsigned d3, unsigned d2, unsigned d1) : Storage(NULL), MaxDim(UTL_DIM_TYPE_3D), Owner(false)
	{
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    Storage = new utl_BasicStorage<ST,VT>(d3, d2, d1);
	    Owner = true;
	    Storage -> AddRef(*this);
	    DimMax[UTL_DIM_TYPE_1D] = (d1 > 0) ? d1 - 1 : 0;
	    DimMax[UTL_DIM_TYPE_2D] = (d2 > 0) ? d2 - 1 : 0;
	    DimMax[UTL_DIM_TYPE_3D] = (d3 > 0) ? d3 - 1 : 0;
	}
							// deep copy of object and storage
	utl_BasicArr(const utl_BasicArr &ot) : Storage(NULL),  Owner(false)
	{
	    DeepCopy(ot);
	}
	~utl_BasicArr()
	{
	    Disconnect();
	}
	void Disconnect()
	{
	    if (Storage != NULL) {
		Storage -> RemoveRef(*this);
		Storage = NULL;
		Owner = true;
	    }
	}
	const utl_BasicStorage<ST,VT> *GetStorage() const
	{
	    return Storage;
	}

	utl_BasicArr &operator = (const utl_BasicArr &ot)
	{
	    if (Storage != ot.Storage) {
		if (Storage != NULL)
		    Storage -> RemoveRef(*this);
		Storage = ot.Storage;
		Owner = false;
		if (Storage != NULL)
	    	    Storage -> AddRef(*this);
	    }
	    memcpy(DimMin, ot.DimMin, sizeof(DimMin));
	    memcpy(DimMax, ot.DimMax, sizeof(DimMax));
	    memcpy(DimOff, ot.DimOff, sizeof(DimOff));
	    MaxDim = ot.MaxDim;
            return *this;
	}
	bool operator == (const utl_BasicArr &ot) const
	{
	    if ((MaxDim == ot.MaxDim) && (Storage == ot.Storage) && (MaxDim >= 0)) {
		if ((DimMin[MaxDim] == ot.DimMin[MaxDim]) && (DimMax[MaxDim] == ot.DimMax[MaxDim]))
		    return true;
	    }
	    return false;
	}
	bool operator != (const utl_BasicArr &ot) const
	{
	    if ((MaxDim == ot.MaxDim) && (Storage == ot.Storage) && (MaxDim >= 0)) {
		if ((DimMin[MaxDim] == ot.DimMin[MaxDim]) && (DimMax[MaxDim] == ot.DimMax[MaxDim]))
		    return false;
	    }
	    return true;
	}
	void ShallowCopy(const utl_BasicArr &ot)
	{
	    if (Storage != ot.Storage) {
		if (Storage != NULL)
		    Storage -> RemoveRef(*this);
		Storage = ot.Storage;
		if (Storage != NULL)
		    Storage -> AddRef(*this);
		Owner = false;
	    }
	    memcpy(DimMin, ot.DimMin, sizeof(DimMin));
	    memcpy(DimMax, ot.DimMax, sizeof(DimMax));
	    memcpy(DimOff, ot.DimOff, sizeof(DimOff));
	    MaxDim = ot.MaxDim;
	}
        // Copies the array completely, including DimOff, etc
        void FullCopy(const utl_BasicArr &ot)
        {
            memcpy(DimMin, ot.DimMin, sizeof(DimMin));
            memcpy(DimMax, ot.DimMax, sizeof(DimMax));
            memcpy(DimOff, ot.DimOff, sizeof(DimOff));
            MaxDim = ot.MaxDim;
            if ( ot.Storage != NULL )
            {
                if (Storage)
                    *Storage = *ot.Storage;
                else
                {
                    Owner = true;
                    Storage = new utl_BasicStorage<ST,VT>(*(ot.Storage));
                    Storage -> AddRef(*this);
                }
            }
        }
        template<class T>
        void FullCopy(const T * arr, size_t d1, size_t d2 = 0, size_t d3 = 0)
        {
            int tmpMaxDim = d3 > 0 ? UTL_DIM_TYPE_3D : (d2 > 0 ? UTL_DIM_TYPE_2D : UTL_DIM_TYPE_1D);
            if (Storage != NULL && Owner && MaxDim == tmpMaxDim && 
                DimMax[UTL_DIM_TYPE_1D] == d1-1 &&
                (d2 == 0 || DimMax[UTL_DIM_TYPE_2D] == d2-1) &&
                (d3 == 0 || DimMax[UTL_DIM_TYPE_3D] == d3-1))
            {
                Storage->CopyData(arr,d1 * ((d2 > 0) ? d2 : 1) * ((d3 > 0) ? d3 : 1));
            }
            else
            {
                if (Storage != NULL)
                    Storage -> RemoveRef(*this);
                Storage = NULL;
                Owner = true;
                memset(DimMin, 0, sizeof(DimMin));
                memset(DimMax, 0, sizeof(DimMax));
                memset(DimOff, 0, sizeof(DimOff));
                
                MaxDim = tmpMaxDim;
                if (d1 > 0) {
                    DimMax[UTL_DIM_TYPE_1D] = (d1 > 0) ? d1 - 1 : 0;
                    DimMax[UTL_DIM_TYPE_2D] = (d2 > 0) ? d2 - 1 : 0;
                    DimMax[UTL_DIM_TYPE_3D] = (d3 > 0) ? d3 - 1 : 0;
                    
                    int xd1 = (d3 > 0) ? d3 : (d2 > 0) ? d2 : d1;
                    int xd2 = (d3 > 0) ? d2 : (d2 > 0) ? d1 : 0;
                    int xd3 = (d3 > 0) ? d1 : 0;
                    
                    Storage = new utl_BasicStorage<ST,VT>(arr,xd1,xd2,xd3);
                    Storage -> AddRef(*this);
                }
            }
        }
        // DeepCopy takes into account DimOff values and doesn't make a pure copy
	void DeepCopy(const utl_BasicArr &ot)
	{
	    if (Storage != NULL)
		Storage -> RemoveRef(*this);
	    Storage = NULL;
	    Owner = true;
	    unsigned dims[UTL_DIM_TYPE_MAX];
	    memset(dims, 0, sizeof(dims));
	    memset(DimMin, 0, sizeof(DimMin));
	    memcpy(DimMax, ot.DimMax, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    MaxDim = ot.MaxDim;
	    for (int dim = ot.MaxDim; dim >= 0; dim--) {
	    	DimMax[dim] = ot.DimMax[dim] - ot.DimMin[dim];
		dims[dim] = DimMax[dim] + 1;
	    }
	    if (ot.Storage != NULL) {
		int xd1 = (dims[2] > 0) ? dims[2] : (dims[1] > 0) ? dims[1] : dims[0];
		int xd2 = (dims[2] > 0) ? dims[1] : (dims[1] > 0) ? dims[0] : 0;
		int xd3 = (dims[2] > 0) ? dims[0] : 0;
		Storage = new utl_BasicStorage<ST,VT>(xd1, xd2, xd3);
	    	Storage -> AddRef(*this);
	    	ST *md = Storage -> GetDataPtr();
		if (md != NULL) {
		    unsigned indices[UTL_DIM_TYPE_MAX];
		    memcpy(indices, ot.DimOff, sizeof(indices));
		    xd2 = (dims[1] > 0) ? dims[1] : 1;
		    xd3 = (dims[2] > 0) ? dims[2] : 1;
		    for (int d3 = 0; d3 < xd3; d3++) {
			indices[UTL_DIM_TYPE_3D] = ot.DimOff[UTL_DIM_TYPE_3D] + d3;
			for (int d2 = 0; d2 < xd2; d2++) {
			    indices[UTL_DIM_TYPE_2D] = ot.DimOff[UTL_DIM_TYPE_2D] + d2;
			    const ST *od = ot.Storage -> GetElementPtr(indices);
			    for (int d1 = 0; d1 < dims[0]; d1++)
				*md++ = *od++;
			}
		    }
		}
	    }
	}
	utl_BasicArr operator [] (int index)
	{
	    utl_BasicArr temp(*this);
	    if (MaxDim >= 0) {
		if ((index >= DimMin[MaxDim]) && (index <= DimMax[MaxDim]))
                {
                    temp.DimOff[MaxDim] += index - DimMin[MaxDim];
                    temp.MaxDim--;
                }
                else
		    utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
	    }
	    return temp;
	}
	bool SetArrayIndex(utl_BasicArr &arr1, int index) const
	{
	    if ((MaxDim > 0) && (index >= DimMin[MaxDim]) && (index <= DimMax[MaxDim])) {
		arr1 = *this;
		arr1.DimOff[MaxDim] += index - DimMin[MaxDim];
		arr1.MaxDim--;
		return true;
	    }
	    return false;
	}
	bool SameSize(const utl_BasicArr &ot) const
	{
	    if (MaxDim != ot.MaxDim)
		return false;
	    for (int dim = 0; dim <= MaxDim; dim++)
		if ((DimMax[dim] - DimMin[dim]) != (ot.DimMax[dim] - ot.DimMin[dim]))
		    return false;
	    return true;
	}
	int GetSize() const
	{
		if ((MaxDim >= 0) && (Storage != NULL && Storage->GetDataPtr() != NULL))
		{
			int ret = 1;
			for (int dim = 0; dim <= MaxDim; dim++)
				ret *= (DimMax[dim] - DimMin[dim] + 1);
			return ret;
		}
		return 0;
	}
	int GetSize(int dim) const
	{
	    if ((Storage != NULL) && (dim >= 0) && (dim <= MaxDim))
		return (DimMax[dim] - DimMin[dim] + 1);
	    return 0;
	}
	utl_BasicArr GetSlice(int start_index, int stop_index) const
	{
	    utl_BasicArr temp;
	    temp.ShallowCopy(*this);
	    if (MaxDim >= 0) {
		if ((start_index <= stop_index) && (start_index >= DimMin[MaxDim]) && (stop_index <= DimMax[MaxDim]))
                {
                    temp.DimOff[MaxDim] += start_index - DimMin[MaxDim];
	    	    temp.DimMin[MaxDim] = 0;
	    	    temp.DimMax[MaxDim] = stop_index - start_index;
                }
                else
		    utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to get Slice beyond array");
	    }
	    return temp;
	}
	bool GetDimInfo(int dim, int &start, int &last, int &offset)
	{
	    if ((MaxDim >= dim) && (Storage != NULL)) {
		start = DimMin[dim];
		last = DimMax[dim];
		offset = DimOff[dim];
		return true;
	    }
	    return false;
	}
	bool SetDimValue(int dim, int value)
	{
	    if ((dim > 0) && (Storage != NULL) && (value >= 0)) {
		DimMin[dim] = 0;
		DimMax[dim] = 0;
		DimOff[dim] = value;
		return true;
	    }
            return false;
	}
	bool DecrementDim(int dim)
	{
	    if ((dim <= MaxDim) && (dim > 0)) {
		MaxDim = dim - 1;
		return true;
	    }
	    return false;
	}
	int IncDimValue(int dim, int inc = 1)
	{
	    if (dim > 0) {
		DimOff[dim] += inc;
		return DimOff[dim];
	    }
	    return -1;
	}
	int DecDimValue(int dim, int dec = 1)
	{
	    if (dim > 0) {
		DimOff[dim] -= dec;
		return DimOff[dim];
	    }
	    return -1;
	}
        void SetDimOff(int dim, int val)
        {
            if (dim >= 0 && dim <= MaxDim)
            {
                DimOff[dim] = val;
            }
        }
        int GetDimOff(int dim) const
        {
            if (dim >= 0 && dim <= MaxDim)
            {
                return DimOff[dim];
            }
            return 0;
        }
	ST *GetValue(int d1)
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    return Storage -> GetElementPtr(indices);
		}
	    }
	    return NULL;
	}
	const ST *GetValue(int d1) const
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    return Storage -> GetElementPtr(indices);
		}
	    }
	    return NULL;
	}
	ST *GetValue(int d2, int d1)
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    if ((d2 >= DimMin[UTL_DIM_TYPE_2D]) && (d2 <= DimMax[UTL_DIM_TYPE_2D])) {
		    	indices[UTL_DIM_TYPE_2D] += d2;
			return Storage -> GetElementPtr(indices);
		    }
		}
	    }
	    return NULL;
	}
	const ST *GetValue(int d2, int d1) const
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    if ((d2 >= DimMin[UTL_DIM_TYPE_2D]) && (d2 <= DimMax[UTL_DIM_TYPE_2D])) {
		    	indices[UTL_DIM_TYPE_2D] += d2;
			return Storage -> GetElementPtr(indices);
		    }
		}
	    }
	    return NULL;
	}
	ST *GetValue(int d3, int d2, int d1)
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    if ((d2 >= DimMin[UTL_DIM_TYPE_2D]) && (d2 <= DimMax[UTL_DIM_TYPE_2D])) {
		    	indices[UTL_DIM_TYPE_2D] += d2;
		    	if ((d3 >= DimMin[UTL_DIM_TYPE_3D]) && (d3 <= DimMax[UTL_DIM_TYPE_3D])) {
		    	    indices[UTL_DIM_TYPE_3D] += d3;
			    return Storage -> GetElementPtr(indices);
		        }
		    }
		}
	    }
	    return NULL;
	}
	const ST *GetValue(int d3, int d2, int d1) const
	{
	    if (Storage != NULL) {
		unsigned indices[UTL_DIM_TYPE_MAX];
		memcpy(indices, DimOff, sizeof(indices));
		if ((d1 >= DimMin[UTL_DIM_TYPE_1D]) && (d1 <= DimMax[UTL_DIM_TYPE_1D])) {
		    indices[UTL_DIM_TYPE_1D] += d1;
		    if ((d2 >= DimMin[UTL_DIM_TYPE_2D]) && (d2 <= DimMax[UTL_DIM_TYPE_2D])) {
		    	indices[UTL_DIM_TYPE_2D] += d2;
		    	if ((d3 >= DimMin[UTL_DIM_TYPE_3D]) && (d3 <= DimMax[UTL_DIM_TYPE_3D])) {
		    	    indices[UTL_DIM_TYPE_3D] += d3;
			    return Storage -> GetElementPtr(indices);
		        }
		    }
		}
	    }
	    return NULL;
	}

	bool GetRangePointers(const ST *&from, const ST *&to, int start = 0, int stop = -1) const
	{
	    if ((Storage != NULL) && (MaxDim >= 0)) {
                int real_max_dim = ((MaxDim > 0) && (DimMax[MaxDim] == 0)) ? MaxDim - 1 : MaxDim;    // This is to support sharing of lower aggregate memory when top dimension is set to 1 (single pin)
		unsigned st = start;
		unsigned sp = (stop < 0) ? DimMax[real_max_dim] : stop;
		if ((st <= sp) && (st >= DimMin[real_max_dim]) && (sp <= DimMax[real_max_dim])) {
		    int offset = DimMin[real_max_dim] - DimOff[real_max_dim];
                    unsigned indices[UTL_DIM_TYPE_MAX];
                    memcpy(indices, DimOff, sizeof(indices));
		    return Storage -> GetRangePointers(from , to, real_max_dim, indices, st - offset, sp - offset);
		}
	    }
	    from = to = NULL;
	    return false;
	}
	bool GetRangePointers(ST *&from, ST *&to, int start = 0, int stop = -1)
	{
	    if ((Storage != NULL) && (MaxDim >= 0)) {
                int real_max_dim = ((MaxDim > 0) && (DimMax[MaxDim] == 0)) ? MaxDim - 1 : MaxDim;    // This is to support sharing of lower aggregate memory when top dimension is set to 1 (single pin)
		unsigned st = start;
		unsigned sp = (stop < 0) ? DimMax[real_max_dim] : stop;
		if ((st <= sp) && (st >= DimMin[real_max_dim]) && (sp <= DimMax[real_max_dim])) {
		    int offset = DimMin[real_max_dim] - DimOff[real_max_dim];
                    unsigned indices[UTL_DIM_TYPE_MAX];
                    memcpy(indices, DimOff, sizeof(indices));
		    return Storage -> GetRangePointers(from , to, real_max_dim, indices, st - offset, sp - offset);
		}
	    }
	    from = to = NULL;
	    return false;
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, unsigned start, unsigned stop) const
	{
	    if ((Storage != NULL) && (MaxDim >= 0) && (start <= stop) && (start >= DimMin[MaxDim]) && (stop <= DimMax[MaxDim])) {
		int offset = DimMin[MaxDim] - DimOff[MaxDim];
		if (MaxDim > 0)				// cascading iterator
		    iter.Set(*this, MaxDim, start - offset, stop - offset);
		else					// 1D iterator
		    Storage -> SetupIter(iter, MaxDim, DimOff, start - offset, stop - offset);
		return;
	    }
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: iterator initialization on empty array");
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter) const
	{
	    if ((Storage != NULL) && (MaxDim >= 0))
		SetupIter(iter, DimMin[MaxDim], DimMax[MaxDim]);
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, int dim, unsigned start, unsigned stop) const
	{
	    if ((Storage != NULL) && (MaxDim >= dim) && (start <= stop) && (start >= DimMin[dim]) && (stop <= DimMax[dim])) {
		int offset = DimMin[dim] - DimOff[dim];
		if (dim > 0) 			// cascading iterator
		    iter.Set(this, dim, start - offset, stop - offset);
		else					// 1D iterator
		    Storage -> SetupIter(iter, dim, DimOff, start - offset, stop - offset);
		return;
	    }
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: iterator initialization on empty array");
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, int dim) const
	{
	    if ((Storage != NULL) && (MaxDim >= dim))
		SetupIter(iter, dim, DimMin[dim], DimMax[dim]);
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, const utl_BasicIter<ST,VT> &prev, int start, int stop) const
	{
	    int dim = this->prev_iter.GetDim() - 1;
	    if ((Storage != NULL) && (dim >= 0) && (start <= stop) && (start >= DimMin[dim]) && (stop <= DimMax[dim])) {
		int offset = DimMin[MaxDim] - DimOff[MaxDim];
		Storage -> SetupIter(iter, prev, start - offset, stop - offset);
	    }
	}
	void SetupIter(utl_BasicIter<ST,VT> &iter, const utl_BasicIter<ST,VT> &prev) const
	{
	    int dim = this->prev_iter.GetDim() - 1;
	    SetupIter(iter, prev, DimMin[dim], DimMax[dim]);
	}

        void UpdateDims(int d1, int d2, int d3)
        {
            MaxDim = -1;
	    memset(DimMin, 0, sizeof(DimMin));
	    memset(DimMax, 0, sizeof(DimMax));
	    memset(DimOff, 0, sizeof(DimOff));
	    if (d1 > 0) {
		MaxDim = UTL_DIM_TYPE_1D;
		DimMax[UTL_DIM_TYPE_1D] = d1 - 1;
	    }
	    if (d2 > 0) {
		MaxDim = UTL_DIM_TYPE_2D;
		DimMax[UTL_DIM_TYPE_2D] = d2 - 1;
	    }
	    if (d3 > 0) {
		MaxDim = UTL_DIM_TYPE_3D;
		DimMax[UTL_DIM_TYPE_3D] = d3 - 1;
	    }
        }

        template<class T>
	void Resize(UTL::SV_CONTENT content, int dim1, int dim2, int dim3, const T &val)
	{
	    int d1 = (dim1 < 0) ? GetSize(UTL_DIM_TYPE_1D) : dim1;
	    int d2 = (dim2 < 0) ? GetSize(UTL_DIM_TYPE_2D) : dim2;
	    int d3 = (dim3 < 0) ? GetSize(UTL_DIM_TYPE_3D) : dim3;

	    if (Storage == NULL) {
                UpdateDims(d1,d2,d3);
		int xd1 = (d3 > 0) ? d3 : (d2 > 0) ? d2 : d1;
		int xd2 = (d3 > 0) ? d2 : (d2 > 0) ? d1 : 0;
		int xd3 = (d3 > 0) ? d1 : 0;
		Storage = new utl_BasicStorage<ST,VT>(xd1, xd2, xd3);
		Storage -> AddRef(*this);
		Storage -> Initialize(val);
		Owner = true;
	    }
	    else if ((d1 == 0) && (d2 == 0) && (d3 == 0))
            {
                UpdateDims(d1,d2,d3);
		Disconnect();
            }
	    else if (Owner)
            {
                UpdateDims(d1,d2,d3);
                Storage -> Resize(content, d1, d2, d3, val);
            }
            else if (!Owner)
            {
                if (content == UTL::SV_CONTENT_LOSE)
                {
                    Disconnect();
                    Resize(content,dim1,dim2,dim3,val);
                    return;
                }
                else
                {
                    UpdateDims(d1,d2,d3);
                    utl_BasicStorage<ST,VT> * newStorage = new utl_BasicStorage<ST,VT>(*Storage);
                    Disconnect();
                    Storage = newStorage;
                    Storage -> AddRef(*this);
                    Owner = true;
                }
            }
	    else
            {
		utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to resize void or incomplete array");
                return;
            }
	}
	void Resize(UTL::SV_CONTENT content, int dim1, int dim2 = 0, int dim3 = 0)
	{
	    int d1 = (dim1 < 0) ? GetSize(UTL_DIM_TYPE_1D) : dim1;
	    int d2 = (dim2 < 0) ? GetSize(UTL_DIM_TYPE_2D) : dim2;
	    int d3 = (dim3 < 0) ? GetSize(UTL_DIM_TYPE_3D) : dim3;
	    if (Storage == NULL) {
                UpdateDims(d1,d2,d3);
		int xd1 = (d3 > 0) ? d3 : (d2 > 0) ? d2 : d1;
		int xd2 = (d3 > 0) ? d2 : (d2 > 0) ? d1 : 0;
		int xd3 = (d3 > 0) ? d1 : 0;
		Storage = new utl_BasicStorage<ST,VT>(xd1, xd2, xd3);
		Storage -> AddRef(*this);
		Owner = true;
	    }
	    else if ((d1 == 0) && (d2 == 0) && (d3 == 0))
            {
                UpdateDims(d1,d2,d3);
		Disconnect();
            }
	    else if (Owner)
            {
                UpdateDims(d1,d2,d3);
		Storage -> Resize(content, d1, d2, d3);
            }
	    else
            {
		utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to resize void or incomplete array");
                return;
            }
	}

    std::vector<ST> getVectorCopy() const
    {
        std::vector<ST> ret;
        
        ST const * begin, * end;
        if (!GetRangePointers(begin, end))
            return ret;

        ret.assign(begin, end);

        return ret;
    }
    void UseLowerAggregate(const utl_BasicArr &ot)
    {
	if (Storage != ot.Storage) {
            ShallowCopy(ot);
            UpdateDims(GetSize(UTL_DIM_TYPE_1D),1, 0);
        }
    }

    private:
	utl_BasicStorage<ST,VT> *Storage;		// shared data storage class
	unsigned DimMin[UTL_DIM_TYPE_MAX];		// minimum index per dimension
	unsigned DimMax[UTL_DIM_TYPE_MAX];		// maximum index per dimension
	unsigned DimOff[UTL_DIM_TYPE_MAX];		// fixed offset per dimension
	int MaxDim;					// maximum defined dimension
	bool Owner;
};

typedef utl_BasicArr<int,UTL::SV_INT> utl_IntArr;
typedef utl_BasicArr<unsigned,UTL::SV_UINT> utl_UnsignedArr;
typedef utl_BasicArr<double,UTL::SV_FLOAT> utl_FloatArr;
typedef utl_BasicArr<bool,UTL::SV_BOOL> utl_BoolArr;
typedef utl_BasicArr<UTL::StringS,UTL::SV_STRING> utl_StringArr;
typedef utl_BasicArr<int,UTL::SV_ENUM> utl_EnumArr;
typedef utl_BasicArr<UTL::Object,UTL::SV_OBJECT> utl_ObjectArr;

// ***************************************************************************** 
// utl_BasicDimRIter class - dimensional read data iterator class. This 
// class is a template that supports all the UTL::SV_TYPE classes. 

template <class ST, UTL::SV_TYPE VT>
class utl_BasicDimRWIter;				// forward reference

template <class ST, UTL::SV_TYPE VT>
class utl_BasicDimRIter : public utl_BasicIter<ST,VT> {
    public:
	utl_BasicDimRIter(int dim = -1) : utl_BasicIter<ST,VT>(dim), Arr(), Start(-1), Last(-1), Current(-1)
	{
	}
	utl_BasicDimRIter(const utl_BasicDimRIter &ot) : utl_BasicIter<ST,VT>(ot), Arr(ot.Arr), Start(ot.Start), Last(ot.Last), Current(ot.Current)
	{
	}
	utl_BasicDimRIter(const utl_BasicDimRWIter<ST,VT> &ot) : utl_BasicIter<ST,VT>(ot), Arr(ot.Arr), Start(ot.Start), Last(ot.Last), Current(ot.Current)
	{
	}
	virtual ~utl_BasicDimRIter()
	{
	    Start = Last = -1;
	    Arr.Disconnect();
	}

	utl_BasicDimRIter &operator ++()
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.IncDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRIter &operator ++(int)
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.IncDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRIter &operator += (int inc)
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0) {
		Current = Arr.IncDimValue(this->Dim, inc);
		if (Current > Last)
		    Current = -1;
	    }
	    return *this;
	}
	utl_BasicDimRIter &operator --()
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.DecDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRIter &operator --(int)
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.DecDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRIter &operator -= (int inc)
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0) {
		Current = Arr.DecDimValue(this->Dim, inc);
		if (Current < Start)
		    Current = -1;
	    }
	    return *this;
	}
	bool operator == (const utl_BasicDimRIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last) && (Arr == ot.Arr)) ? true : false;
	}
	bool operator != (const utl_BasicDimRIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last) && (Arr == ot.Arr)) ? false : true;
	}
	utl_BasicArr<ST,VT> &operator *()
	{
	    if (Current < 0)
		utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
	    return Arr;
	}
	const utl_BasicArr<ST,VT> &operator *() const
	{
	    if (Current < 0)
		return StaticValue<utl_BasicArr<ST,VT> >::val();
	    return Arr;
	}
	utl_BasicDimRIter &operator = (const utl_BasicDimRIter &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Arr = ot.Arr;
	    Start = ot.Start;
	    Current = ot.Current;
	    Last = ot.Last;
	    return *this;
	}
	utl_BasicDimRIter &operator = (const utl_BasicDimRWIter<ST,VT> &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Arr = ot.Arr;
	    Start = ot.Start;
	    Current = ot.Current;
	    Last = ot.Last;
	    return *this;
	}
	virtual void Set(const utl_BasicStorage<ST,VT> &parent, int dim, const ST *start, const ST *last)
	{
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: improper usage of variable arrays");
	}
	virtual void Set(const utl_BasicArr<ST,VT> &arr, int dim, int start, int last)
	{
	    this->SetParent(arr.GetStorage());
	    this->Dim = dim;
	    Arr = arr;
	    int tstart, tlast, toff;
	    if (Arr.GetDimInfo(this->Dim, tstart, tlast, toff)) {
		Arr.DecrementDim(this->Dim);
		Start = (start >= tstart) ? start : tstart;
		Last = (last <= tlast) ? last : tlast;
		Current = -1;
	    }
	    else
		Start = Last = Current = -1;
	}
	void Begin()
	{
	   if (Arr.SetDimValue(this->Dim, Start))
		Current = Start;
	    else
		Current = -1;
	}
	void RBegin()
	{
	    if (Arr.SetDimValue(this->Dim, Last))
	    	Current = Last;
	    else
		Current = -1;
	}
	bool End() const
	{
	    return (Current < 0) ? true : false;
	}
	virtual void NotifyChange()
	{
	    Arr.Disconnect();
	    Current = Start = Last = -1;
	}
    private:
	utl_BasicArr<ST,VT> Arr;	// reference into real array
	int Start;			// starting index on MaxDim offset
	int Current;			// current index on MaxDim offset
	int Last;			// last index on MaxDim offset

	void UpdateCurrent();
};

typedef utl_BasicDimRIter<int,UTL::SV_INT> utl_IntDimRIter;
typedef utl_BasicDimRIter<unsigned,UTL::SV_UINT> utl_UnsignedDimRIter;
typedef utl_BasicDimRIter<double,UTL::SV_FLOAT> utl_FloatDimRIter;
typedef utl_BasicDimRIter<bool,UTL::SV_BOOL> utl_BoolDimRIter;
typedef utl_BasicDimRIter<UTL::StringS,UTL::SV_STRING> utl_StringDimRIter;
typedef utl_BasicDimRIter<int,UTL::SV_ENUM> utl_EnumDimRIter;
typedef utl_BasicDimRIter<UTL::Object,UTL::SV_OBJECT> utl_ObjectDimRIter;

// ***************************************************************************** 
// utl_BasicDimRWIter class - dimensional read / write data iterator class. This 
// class is a template that supports all the UTL::SV_TYPE classes. 

template <class ST, UTL::SV_TYPE VT>
class utl_BasicDimRWIter : public utl_BasicIter<ST,VT> {
    public:
	utl_BasicDimRWIter(int dim = -1) : utl_BasicIter<ST,VT>(dim), Arr(), Start(-1), Last(-1), Current(-1)
	{
	}
	utl_BasicDimRWIter(const utl_BasicDimRWIter &ot) : utl_BasicIter<ST,VT>(ot), Arr(ot.Arr), Start(ot.Start), Last(ot.Last), Current(ot.Current)
	{
	}
	virtual ~utl_BasicDimRWIter()
	{
	    Start = Last = -1;
	    Arr.Disconnect();
	}

	utl_BasicDimRWIter &operator ++()
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.IncDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRWIter &operator ++(int)
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.IncDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRWIter &operator += (int inc)
	{
	    if (Current >= Last)
		Current = -1;
	    else if (Current >= 0) {
		Current = Arr.IncDimValue(this->Dim, inc);
		if (Current > Last)
		    Current = -1;
	    }
	    return *this;
	}
	utl_BasicDimRWIter &operator --()
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.DecDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRWIter &operator --(int)
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0)
		Current = Arr.DecDimValue(this->Dim);
	    return *this;
	}
	utl_BasicDimRWIter &operator -= (int inc)
	{
	    if (Current <= Start)
		Current = -1;
	    else if (Current >= 0) {
		Current = Arr.DecDimValue(this->Dim, inc);
		if (Current < Start)
		    Current = -1;
	    }
	    return *this;
	}
	bool operator == (const utl_BasicDimRWIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last) && (Arr == ot.Arr)) ? true : false;
	}
	bool operator != (const utl_BasicDimRWIter &ot) const
	{
	    return ((Start == ot.Start) && (Last == ot.Last) && (Arr == ot.Arr)) ? false : true;
	}
	utl_BasicArr<ST,VT> &operator *()
	{
	    if (Current < 0)
		utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
	    return Arr;
	}
	const utl_BasicArr<ST,VT> &operator *() const
	{
	    if (Current < 0)
		return StaticValue<utl_BasicArr<ST,VT> >::val();
	    return Arr;
	}
	utl_BasicDimRWIter &operator = (const utl_BasicDimRWIter &ot)
	{
	    this->SetParent(ot.Parent);
	    this->Dim = ot.Dim;
	    Arr = ot.Arr;
	    Start = ot.Start;
	    Current = ot.Current;
	    Last = ot.Last;
	    return *this;
	}
	virtual void Set(const utl_BasicStorage<ST,VT> &parent, int dim, const ST *start, const ST *last)
	{
			// not used on this variation of iterator
	    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Internal: improper usage of variable arrays");
	}
	virtual void Set(const utl_BasicArr<ST,VT> &arr, int dim, int start, int last)
	{
	    this->SetParent(arr.GetStorage());
	    this->Dim = dim;
	    Arr = arr;
	    int tstart, tlast, toff;
	    if (Arr.GetDimInfo(this->Dim, tstart, tlast, toff)) {
		Arr.DecrementDim(this->Dim);
		Start = (start >= tstart) ? start : tstart;
		Last = (last <= tlast) ? last : tlast;
		Current = -1;
	    }
	    else
		Start = Last = Current = -1;
	}
	void Begin()
	{
	   if (Arr.SetDimValue(this->Dim, Start))
		Current = Start;
	    else
		Current = -1;
	}
	void RBegin()
	{
	    if (Arr.SetDimValue(this->Dim, Last))
	    	Current = Last;
	    else
		Current = -1;
	}
	bool End() const
	{
	    return (Current < 0) ? true : false;
	}
	virtual void NotifyChange()
	{
            Arr.Disconnect();
	    Current = Start = Last = -1;
	}
	friend class utl_BasicDimRIter<ST,VT>;
    private:
	utl_BasicArr<ST,VT> Arr;	// reference into real array
	int Start;			// starting index on MaxDim offset
	int Current;			// current index on MaxDim offset
	int Last;			// last index on MaxDim offset

	void UpdateCurrent();
};

typedef utl_BasicDimRWIter<int,UTL::SV_INT> utl_IntDimRWIter;
typedef utl_BasicDimRWIter<unsigned,UTL::SV_UINT> utl_UnsignedDimRWIter;
typedef utl_BasicDimRWIter<double,UTL::SV_FLOAT> utl_FloatDimRWIter;
typedef utl_BasicDimRWIter<bool,UTL::SV_BOOL> utl_BoolDimRWIter;
typedef utl_BasicDimRWIter<UTL::Object,UTL::SV_OBJECT> utl_ObjectDimRWIter;
typedef utl_BasicDimRWIter<UTL::StringS,UTL::SV_STRING> utl_StringDimRWIter;
typedef utl_BasicDimRWIter<int,UTL::SV_ENUM> utl_EnumDimRWIter;

// ***************************************************************************** 

#endif		// #ifndef ARR_SUPPORT_H
