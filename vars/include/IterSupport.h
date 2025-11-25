#ifndef ITER_SUPPORT_H
#define ITER_SUPPORT_H
// ****************************** Unison ***************************************
// IterSupport.h
// Internal structured variable definitions
// ****************************** Unison ***************************************

#include "VarInternals.h"

#include <list>
#include <string>
#include <sstream>

// ***************************************************************************** 
// utl_BasicLIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<UTL::SV_TYPE VT> class utl_BasicLIter : public utl_BasicRef {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_LIST_S;
        // Typedefs
        typedef UTL_SV_DATA_TYPE<VT,CFG> DATATYPE;

        typedef typename DATATYPE::data_type    ST;

        typedef utl_BasicLIter INT;
    public:
        utl_BasicLIter(utl_BasicSL<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RWITER_L), Obj(obj), IterGood(false), Iter()     
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_BasicLIter(const utl_BasicLIter &ot) : utl_BasicRef(VT, SVREF_RWITER_L), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_BasicLIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
                IterGood = false;
            }
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << *Iter;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << (*Iter); 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_BasicLIter &operator ++ (int)                       { Iter++; return *this; }
        utl_BasicLIter &operator ++ ()                          { ++Iter; return *this; }
        utl_BasicLIter &operator += (int inc)                   { Iter += inc; return *this; }
        utl_BasicLIter &operator -- (int)                       { Iter--; return *this; }
        utl_BasicLIter &operator -- ()                          { --Iter; return *this; }
        utl_BasicLIter &operator -= (int inc)                   { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_BasicLIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter) && (Stop == ot.Stop))
                return true;
            return false;
        }
        bool operator != (const utl_BasicLIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter) && (Stop == ot.Stop))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_BasicLIter &operator = (const utl_BasicLIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                Stop = ot.Stop;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_BasicLIter &operator = (const utl_BasicSL<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicSL<VT> *)&ot;
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const ST &operator * () const
        { 
            if (IterGood)
                return (*Iter);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }
        ST &operator *()
        { 
            if (IterGood)
                return (*Iter); 
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Iter = Obj -> List.begin();
                Stop = Obj -> List.end();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Iter = Obj -> List.end();
                Iter--;
                Stop = Obj -> List.begin();
                Stop--;
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return (Iter < Stop) ? false : true;
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return (Iter > Stop) ? false : true;
            return true;
        }
        static utl_BasicLIter *ObtainObj()
        {
            INT * ret = new utl_BasicLIter();
            return ret;
        }
        static utl_BasicLIter *ObtainObj(const utl_BasicLIter &ot)
        {
            INT * ret = new utl_BasicLIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_BasicLIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RWITER_L);
        }
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }

        utl_BasicSL<VT> *Obj;                 // pointer to real data
        typename std::vector<ST>::iterator Iter;             // iterator instance
        typename std::vector<ST>::iterator Stop;             // stop iterator condition
        bool IterGood;                                  // valid flag

};

// ***************************************************************************** 

typedef utl_BasicLIter<UTL::SV_INT> utl_IntSLIter;
typedef utl_BasicLIter<UTL::SV_UINT> utl_UnsignedSLIter;
typedef utl_BasicLIter<UTL::SV_FLOAT> utl_FloatSLIter;
typedef utl_BasicLIter<UTL::SV_STRING> utl_StringSLIter;
typedef utl_BasicLIter<UTL::SV_ENUM> utl_EnumSLIter;
typedef utl_BasicLIter<UTL::SV_OBJECT> utl_ObjectSLIter;
 
// ***************************************************************************** 
// utl_PinMLIter class defined in utl_PinML.h to remove dependency on dev/PinSupport.h

// ***************************************************************************** 
// utl_BasicArrayOfRIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> 
class utl_BasicArrayOfRWIter;                           // forward reference
 
template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> 
class utl_BasicArrayOfRIter : public utl_BasicRef {
    typedef utl_BasicArrayOfRIter INT;

    public:
        utl_BasicArrayOfRIter(utl_BasicArrayOf<ST,VT,CF> *obj = NULL) : utl_BasicRef(VT, SVREF_RITER_AO), Obj(obj), IterGood(false), Iter()        
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_BasicArrayOfRIter(const utl_BasicArrayOfRIter &ot) : utl_BasicRef(VT, SVREF_RITER_AO), Obj(NULL)
        {
            *this = ot;
        }
        utl_BasicArrayOfRIter(const utl_BasicArrayOfRWIter<ST,VT,CF> &ot) : utl_BasicRef(VT, SVREF_RITER_AO), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_BasicArrayOfRIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << *Iter;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << (*Iter); 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_BasicArrayOfRIter &operator ++ (int)                { Iter++; return *this; }
        utl_BasicArrayOfRIter &operator ++ ()                   { ++Iter; return *this; }
        utl_BasicArrayOfRIter &operator += (int inc)            { Iter += inc; return *this; }
        utl_BasicArrayOfRIter &operator -- (int)                { Iter--; return *this; }
        utl_BasicArrayOfRIter &operator -- ()                   { --Iter; return *this; }
        utl_BasicArrayOfRIter &operator -= (int inc)            { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_BasicArrayOfRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_BasicArrayOfRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_BasicArrayOfRIter &operator = (const utl_BasicArrayOfRIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_BasicArrayOfRIter &operator = (const utl_BasicArrayOfRWIter<ST,VT,CF> &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_BasicArrayOfRIter &operator = (const utl_BasicArrayOf<ST,VT,CF> &ot)
        {
            Clear();
            Obj = (utl_BasicArrayOf<ST,VT,CF> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const ST &operator * () const
        { 
            if (IterGood) 
                return (*Iter);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_BasicArrayOfRIter *ObtainObj()
        {
            INT * ret = new utl_BasicArrayOfRIter();
            return ret;
        }
        static utl_BasicArrayOfRIter *ObtainObj(const utl_BasicArrayOfRIter &ot)
        {
            INT * ret = new utl_BasicArrayOfRIter(ot);
            return ret;
        }
        UTL::hdr_handle GetHandle()
        {
            return utl_BasicRef::GetHandle(VT, SVREF_RITER_AO);
        }
        UTL::hdr_handle SmartCopy(utl_BasicArrayOfRIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle();
        }
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }

        utl_BasicArrayOf<ST,VT,CF> *Obj;                    // pointer to real data
        utl_BasicRIter<ST,VT> Iter;                     // iterator class
        bool IterGood;                                  // valid flag

};

typedef utl_BasicArrayOfRIter<UTL::BasicVar,UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> utl_RArrayOfBasicVarIter;

typedef utl_BasicArrayOfRIter<UTL::IntS,UTL::SV_INT,UTL::SV_SCALAR_S> utl_RArrayOfIntSIter;
typedef utl_BasicArrayOfRIter<UTL::IntM,UTL::SV_INT,UTL::SV_SCALAR_M> utl_RArrayOfIntMIter;
typedef utl_BasicArrayOfRIter<UTL::IntS1D,UTL::SV_INT,UTL::SV_ARRAY_S1D> utl_RArrayOfIntS1DIter;
typedef utl_BasicArrayOfRIter<UTL::IntM1D,UTL::SV_INT,UTL::SV_ARRAY_M1D> utl_RArrayOfIntM1DIter;
typedef utl_BasicArrayOfRIter<UTL::IntS2D,UTL::SV_INT,UTL::SV_ARRAY_S2D> utl_RArrayOfIntS2DIter;
typedef utl_BasicArrayOfRIter<UTL::IntM2D,UTL::SV_INT,UTL::SV_ARRAY_M2D> utl_RArrayOfIntM2DIter;
typedef utl_BasicArrayOfRIter<UTL::IntS3D,UTL::SV_INT,UTL::SV_ARRAY_S3D> utl_RArrayOfIntS3DIter;
typedef utl_BasicArrayOfRIter<UTL::IntM3D,UTL::SV_INT,UTL::SV_ARRAY_M3D> utl_RArrayOfIntM3DIter;
typedef utl_BasicArrayOfRIter<UTL::IntSL,UTL::SV_INT,UTL::SV_LIST_S> utl_RArrayOfIntSLIter;
typedef utl_BasicArrayOfRIter<UTL::IntML,UTL::SV_INT,UTL::SV_LIST_M> utl_RArrayOfIntMLIter;

typedef utl_BasicArrayOfRIter<UTL::UnsignedS,UTL::SV_UINT,UTL::SV_SCALAR_S> utl_RArrayOfUnsignedSIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedM,UTL::SV_UINT,UTL::SV_SCALAR_M> utl_RArrayOfUnsignedMIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedS1D,UTL::SV_UINT,UTL::SV_ARRAY_S1D> utl_RArrayOfUnsignedS1DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedM1D,UTL::SV_UINT,UTL::SV_ARRAY_M1D> utl_RArrayOfUnsignedM1DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedS2D,UTL::SV_UINT,UTL::SV_ARRAY_S2D> utl_RArrayOfUnsignedS2DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedM2D,UTL::SV_UINT,UTL::SV_ARRAY_M2D> utl_RArrayOfUnsignedM2DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedS3D,UTL::SV_UINT,UTL::SV_ARRAY_S3D> utl_RArrayOfUnsignedS3DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedM3D,UTL::SV_UINT,UTL::SV_ARRAY_M3D> utl_RArrayOfUnsignedM3DIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedSL,UTL::SV_UINT,UTL::SV_LIST_S> utl_RArrayOfUnsignedSLIter;
typedef utl_BasicArrayOfRIter<UTL::UnsignedML,UTL::SV_UINT,UTL::SV_LIST_M> utl_RArrayOfUnsignedMLIter;

typedef utl_BasicArrayOfRIter<UTL::FloatS,UTL::SV_FLOAT,UTL::SV_SCALAR_S> utl_RArrayOfFloatSIter;
typedef utl_BasicArrayOfRIter<UTL::FloatM,UTL::SV_FLOAT,UTL::SV_SCALAR_M> utl_RArrayOfFloatMIter;
typedef utl_BasicArrayOfRIter<UTL::FloatS1D,UTL::SV_FLOAT,UTL::SV_ARRAY_S1D> utl_RArrayOfFloatS1DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatM1D,UTL::SV_FLOAT,UTL::SV_ARRAY_M1D> utl_RArrayOfFloatM1DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatS2D,UTL::SV_FLOAT,UTL::SV_ARRAY_S2D> utl_RArrayOfFloatS2DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatM2D,UTL::SV_FLOAT,UTL::SV_ARRAY_M2D> utl_RArrayOfFloatM2DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatS3D,UTL::SV_FLOAT,UTL::SV_ARRAY_S3D> utl_RArrayOfFloatS3DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatM3D,UTL::SV_FLOAT,UTL::SV_ARRAY_M3D> utl_RArrayOfFloatM3DIter;
typedef utl_BasicArrayOfRIter<UTL::FloatSL,UTL::SV_FLOAT,UTL::SV_LIST_S> utl_RArrayOfFloatSLIter;
typedef utl_BasicArrayOfRIter<UTL::FloatML,UTL::SV_FLOAT,UTL::SV_LIST_M> utl_RArrayOfFloatMLIter;

typedef utl_BasicArrayOfRIter<UTL::BoolS,UTL::SV_BOOL,UTL::SV_SCALAR_S> utl_RArrayOfBoolSIter;
typedef utl_BasicArrayOfRIter<UTL::BoolM,UTL::SV_BOOL,UTL::SV_SCALAR_M> utl_RArrayOfBoolMIter;
typedef utl_BasicArrayOfRIter<UTL::BoolS1D,UTL::SV_BOOL,UTL::SV_ARRAY_S1D> utl_RArrayOfBoolS1DIter;
typedef utl_BasicArrayOfRIter<UTL::BoolM1D,UTL::SV_BOOL,UTL::SV_ARRAY_M1D> utl_RArrayOfBoolM1DIter;
typedef utl_BasicArrayOfRIter<UTL::BoolS2D,UTL::SV_BOOL,UTL::SV_ARRAY_S2D> utl_RArrayOfBoolS2DIter;
typedef utl_BasicArrayOfRIter<UTL::BoolM2D,UTL::SV_BOOL,UTL::SV_ARRAY_M2D> utl_RArrayOfBoolM2DIter;
typedef utl_BasicArrayOfRIter<UTL::BoolS3D,UTL::SV_BOOL,UTL::SV_ARRAY_S3D> utl_RArrayOfBoolS3DIter;
typedef utl_BasicArrayOfRIter<UTL::BoolM3D,UTL::SV_BOOL,UTL::SV_ARRAY_M3D> utl_RArrayOfBoolM3DIter;

typedef utl_BasicArrayOfRIter<UTL::StringS,UTL::SV_STRING,UTL::SV_SCALAR_S> utl_RArrayOfStringSIter;
typedef utl_BasicArrayOfRIter<UTL::StringM,UTL::SV_STRING,UTL::SV_SCALAR_M> utl_RArrayOfStringMIter;
typedef utl_BasicArrayOfRIter<UTL::StringS1D,UTL::SV_STRING,UTL::SV_ARRAY_S1D> utl_RArrayOfStringS1DIter;
typedef utl_BasicArrayOfRIter<UTL::StringM1D,UTL::SV_STRING,UTL::SV_ARRAY_M1D> utl_RArrayOfStringM1DIter;
typedef utl_BasicArrayOfRIter<UTL::StringS2D,UTL::SV_STRING,UTL::SV_ARRAY_S2D> utl_RArrayOfStringS2DIter;
typedef utl_BasicArrayOfRIter<UTL::StringM2D,UTL::SV_STRING,UTL::SV_ARRAY_M2D> utl_RArrayOfStringM2DIter;
typedef utl_BasicArrayOfRIter<UTL::StringS3D,UTL::SV_STRING,UTL::SV_ARRAY_S3D> utl_RArrayOfStringS3DIter;
typedef utl_BasicArrayOfRIter<UTL::StringM3D,UTL::SV_STRING,UTL::SV_ARRAY_M3D> utl_RArrayOfStringM3DIter;
typedef utl_BasicArrayOfRIter<UTL::StringSL,UTL::SV_STRING,UTL::SV_LIST_S> utl_RArrayOfStringSLIter;
typedef utl_BasicArrayOfRIter<UTL::StringML,UTL::SV_STRING,UTL::SV_LIST_M> utl_RArrayOfStringMLIter;

typedef utl_BasicArrayOfRIter<UTL::ObjectS,UTL::SV_OBJECT,UTL::SV_SCALAR_S> utl_RArrayOfObjectSIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectM,UTL::SV_OBJECT,UTL::SV_SCALAR_M> utl_RArrayOfObjectMIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectS1D,UTL::SV_OBJECT,UTL::SV_ARRAY_S1D> utl_RArrayOfObjectS1DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectM1D,UTL::SV_OBJECT,UTL::SV_ARRAY_M1D> utl_RArrayOfObjectM1DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectS2D,UTL::SV_OBJECT,UTL::SV_ARRAY_S2D> utl_RArrayOfObjectS2DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectM2D,UTL::SV_OBJECT,UTL::SV_ARRAY_M2D> utl_RArrayOfObjectM2DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectS3D,UTL::SV_OBJECT,UTL::SV_ARRAY_S3D> utl_RArrayOfObjectS3DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectM3D,UTL::SV_OBJECT,UTL::SV_ARRAY_M3D> utl_RArrayOfObjectM3DIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectSL,UTL::SV_OBJECT,UTL::SV_LIST_S> utl_RArrayOfObjectSLIter;
typedef utl_BasicArrayOfRIter<UTL::ObjectML,UTL::SV_OBJECT,UTL::SV_LIST_M> utl_RArrayOfObjectMLIter;

typedef utl_BasicArrayOfRIter<UTL::BasicEnumS,UTL::SV_ENUM,UTL::SV_SCALAR_S> utl_RArrayOfEnumSIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumM,UTL::SV_ENUM,UTL::SV_SCALAR_M> utl_RArrayOfEnumMIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumS1D,UTL::SV_ENUM,UTL::SV_ARRAY_S1D> utl_RArrayOfEnumS1DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumM1D,UTL::SV_ENUM,UTL::SV_ARRAY_M1D> utl_RArrayOfEnumM1DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumS2D,UTL::SV_ENUM,UTL::SV_ARRAY_S2D> utl_RArrayOfEnumS2DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumM2D,UTL::SV_ENUM,UTL::SV_ARRAY_M2D> utl_RArrayOfEnumM2DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumS3D,UTL::SV_ENUM,UTL::SV_ARRAY_S3D> utl_RArrayOfEnumS3DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumM3D,UTL::SV_ENUM,UTL::SV_ARRAY_M3D> utl_RArrayOfEnumM3DIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumSL,UTL::SV_ENUM,UTL::SV_LIST_S> utl_RArrayOfEnumSLIter;
typedef utl_BasicArrayOfRIter<UTL::BasicEnumML,UTL::SV_ENUM,UTL::SV_LIST_M> utl_RArrayOfEnumMLIter;

typedef utl_BasicArrayOfRIter<UTL::PinM,UTL::SV_PIN,UTL::SV_SCALAR_M> utl_RArrayOfPinMIter;
typedef utl_BasicArrayOfRIter<UTL::PinML,UTL::SV_PIN,UTL::SV_LIST_M> utl_RArrayOfPinMLIter;

// ***************************************************************************** 
// utl_BasicArrayOfRWIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT, UTL::SV_CONFIG CF> 
class utl_BasicArrayOfRWIter : public utl_BasicRef {
    typedef utl_BasicArrayOfRWIter INT;
    public:
        utl_BasicArrayOfRWIter(utl_BasicArrayOf<ST,VT,CF> *obj = NULL) : utl_BasicRef(VT, SVREF_RWITER_AO), Obj(obj), IterGood(false), Iter()       
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_BasicArrayOfRWIter(const utl_BasicArrayOfRWIter &ot) : utl_BasicRef(VT, SVREF_RWITER_AO), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_BasicArrayOfRWIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << *Iter;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << (*Iter); 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_BasicArrayOfRWIter &operator ++ (int)         { Iter++; return *this; }
        utl_BasicArrayOfRWIter &operator ++ ()            { ++Iter; return *this; }
        utl_BasicArrayOfRWIter &operator += (int inc)     { Iter += inc; return *this; }
        utl_BasicArrayOfRWIter &operator -- (int)         { Iter--; return *this; }
        utl_BasicArrayOfRWIter &operator -- ()            { --Iter; return *this; }
        utl_BasicArrayOfRWIter &operator -= (int inc)     { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_BasicArrayOfRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_BasicArrayOfRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_BasicArrayOfRWIter &operator = (const utl_BasicArrayOfRWIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_BasicArrayOfRWIter &operator = (const utl_BasicArrayOf<ST,VT,CF> &ot)
        {
            Clear();
            Obj = (utl_BasicArrayOf<ST,VT,CF> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const ST operator * () const
        {
            ST retVal;
            if (IterGood) 
            {
                retVal = (*Iter);
                return retVal;
            }
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            retVal = UTL::UTL_VOID;
            return retVal;

        }
        ST &operator *()
        { 
            if (IterGood)
                return (*Iter); 
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retVal;
            retVal = UTL::UTL_VOID;
            return retVal;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_BasicArrayOfRWIter *ObtainObj()
        {
            INT * ret = new utl_BasicArrayOfRWIter();
            return ret;
        }
        static utl_BasicArrayOfRWIter *ObtainObj(const utl_BasicArrayOfRWIter &ot)
        {
            INT * ret = new utl_BasicArrayOfRWIter(ot);
            return ret;
        }
        UTL::hdr_handle GetHandle()
        {
            return utl_BasicRef::GetHandle(VT, SVREF_RWITER_AO);
        }
        UTL::hdr_handle SmartCopy(utl_BasicArrayOfRWIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle();
        }
        friend class utl_BasicArrayOfRIter<ST,VT,CF>;
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicArrayOf<ST,VT,CF> *Obj;                    // pointer to real data
        utl_BasicRWIter<ST,VT> Iter;                    // iterator class
        bool IterGood;                                  // valid flag

};

typedef utl_BasicArrayOfRWIter<UTL::BasicVar,UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> utl_RWArrayOfBasicVarIter;

typedef utl_BasicArrayOfRWIter<UTL::IntS,UTL::SV_INT,UTL::SV_SCALAR_S> utl_RWArrayOfIntSIter;
typedef utl_BasicArrayOfRWIter<UTL::IntM,UTL::SV_INT,UTL::SV_SCALAR_M> utl_RWArrayOfIntMIter;
typedef utl_BasicArrayOfRWIter<UTL::IntS1D,UTL::SV_INT,UTL::SV_ARRAY_S1D> utl_RWArrayOfIntS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::IntM1D,UTL::SV_INT,UTL::SV_ARRAY_M1D> utl_RWArrayOfIntM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::IntS2D,UTL::SV_INT,UTL::SV_ARRAY_S2D> utl_RWArrayOfIntS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::IntM2D,UTL::SV_INT,UTL::SV_ARRAY_M2D> utl_RWArrayOfIntM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::IntSL,UTL::SV_INT,UTL::SV_LIST_S> utl_RWArrayOfIntSLIter;
typedef utl_BasicArrayOfRWIter<UTL::IntML,UTL::SV_INT,UTL::SV_LIST_M> utl_RWArrayOfIntMLIter;

typedef utl_BasicArrayOfRWIter<UTL::UnsignedS,UTL::SV_UINT,UTL::SV_SCALAR_S> utl_RWArrayOfUnsignedSIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedM,UTL::SV_UINT,UTL::SV_SCALAR_M> utl_RWArrayOfUnsignedMIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedS1D,UTL::SV_UINT,UTL::SV_ARRAY_S1D> utl_RWArrayOfUnsignedS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedM1D,UTL::SV_UINT,UTL::SV_ARRAY_M1D> utl_RWArrayOfUnsignedM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedS2D,UTL::SV_UINT,UTL::SV_ARRAY_S2D> utl_RWArrayOfUnsignedS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedM2D,UTL::SV_UINT,UTL::SV_ARRAY_M2D> utl_RWArrayOfUnsignedM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedSL,UTL::SV_UINT,UTL::SV_LIST_S> utl_RWArrayOfUnsignedSLIter;
typedef utl_BasicArrayOfRWIter<UTL::UnsignedML,UTL::SV_UINT,UTL::SV_LIST_M> utl_RWArrayOfUnsignedMLIter;

typedef utl_BasicArrayOfRWIter<UTL::FloatS,UTL::SV_FLOAT,UTL::SV_SCALAR_S> utl_RWArrayOfFloatSIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatM,UTL::SV_FLOAT,UTL::SV_SCALAR_M> utl_RWArrayOfFloatMIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatS1D,UTL::SV_FLOAT,UTL::SV_ARRAY_S1D> utl_RWArrayOfFloatS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatM1D,UTL::SV_FLOAT,UTL::SV_ARRAY_M1D> utl_RWArrayOfFloatM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatS2D,UTL::SV_FLOAT,UTL::SV_ARRAY_S2D> utl_RWArrayOfFloatS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatM2D,UTL::SV_FLOAT,UTL::SV_ARRAY_M2D> utl_RWArrayOfFloatM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatSL,UTL::SV_FLOAT,UTL::SV_LIST_S> utl_RWArrayOfFloatSLIter;
typedef utl_BasicArrayOfRWIter<UTL::FloatML,UTL::SV_FLOAT,UTL::SV_LIST_M> utl_RWArrayOfFloatMLIter;

typedef utl_BasicArrayOfRWIter<UTL::BoolS,UTL::SV_BOOL,UTL::SV_SCALAR_S> utl_RWArrayOfBoolSIter;
typedef utl_BasicArrayOfRWIter<UTL::BoolM,UTL::SV_BOOL,UTL::SV_SCALAR_M> utl_RWArrayOfBoolMIter;
typedef utl_BasicArrayOfRWIter<UTL::BoolS1D,UTL::SV_BOOL,UTL::SV_ARRAY_S1D> utl_RWArrayOfBoolS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::BoolM1D,UTL::SV_BOOL,UTL::SV_ARRAY_M1D> utl_RWArrayOfBoolM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::BoolS2D,UTL::SV_BOOL,UTL::SV_ARRAY_S2D> utl_RWArrayOfBoolS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::BoolM2D,UTL::SV_BOOL,UTL::SV_ARRAY_M2D> utl_RWArrayOfBoolM2DIter;

typedef utl_BasicArrayOfRWIter<UTL::StringS,UTL::SV_STRING,UTL::SV_SCALAR_S> utl_RWArrayOfStringSIter;
typedef utl_BasicArrayOfRWIter<UTL::StringM,UTL::SV_STRING,UTL::SV_SCALAR_M> utl_RWArrayOfStringMIter;
typedef utl_BasicArrayOfRWIter<UTL::StringS1D,UTL::SV_STRING,UTL::SV_ARRAY_S1D> utl_RWArrayOfStringS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::StringM1D,UTL::SV_STRING,UTL::SV_ARRAY_M1D> utl_RWArrayOfStringM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::StringS2D,UTL::SV_STRING,UTL::SV_ARRAY_S2D> utl_RWArrayOfStringS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::StringM2D,UTL::SV_STRING,UTL::SV_ARRAY_M2D> utl_RWArrayOfStringM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::StringSL,UTL::SV_STRING,UTL::SV_LIST_S> utl_RWArrayOfStringSLIter;
typedef utl_BasicArrayOfRWIter<UTL::StringML,UTL::SV_STRING,UTL::SV_LIST_M> utl_RWArrayOfStringMLIter;

typedef utl_BasicArrayOfRWIter<UTL::ObjectS,UTL::SV_OBJECT,UTL::SV_SCALAR_S> utl_RWArrayOfObjectSIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectM,UTL::SV_OBJECT,UTL::SV_SCALAR_M> utl_RWArrayOfObjectMIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectS1D,UTL::SV_OBJECT,UTL::SV_ARRAY_S1D> utl_RWArrayOfObjectS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectM1D,UTL::SV_OBJECT,UTL::SV_ARRAY_M1D> utl_RWArrayOfObjectM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectS2D,UTL::SV_OBJECT,UTL::SV_ARRAY_S2D> utl_RWArrayOfObjectS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectM2D,UTL::SV_OBJECT,UTL::SV_ARRAY_M2D> utl_RWArrayOfObjectM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectSL,UTL::SV_OBJECT,UTL::SV_LIST_S> utl_RWArrayOfObjectSLIter;
typedef utl_BasicArrayOfRWIter<UTL::ObjectML,UTL::SV_OBJECT,UTL::SV_LIST_M> utl_RWArrayOfObjectMLIter;

typedef utl_BasicArrayOfRWIter<UTL::BasicEnumS,UTL::SV_ENUM,UTL::SV_SCALAR_S> utl_RWArrayOfEnumSIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumM,UTL::SV_ENUM,UTL::SV_SCALAR_M> utl_RWArrayOfEnumMIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumS1D,UTL::SV_ENUM,UTL::SV_ARRAY_S1D> utl_RWArrayOfEnumS1DIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumM1D,UTL::SV_ENUM,UTL::SV_ARRAY_M1D> utl_RWArrayOfEnumM1DIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumS2D,UTL::SV_ENUM,UTL::SV_ARRAY_S2D> utl_RWArrayOfEnumS2DIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumM2D,UTL::SV_ENUM,UTL::SV_ARRAY_M2D> utl_RWArrayOfEnumM2DIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumSL,UTL::SV_ENUM,UTL::SV_LIST_S> utl_RWArrayOfEnumSLIter;
typedef utl_BasicArrayOfRWIter<UTL::BasicEnumML,UTL::SV_ENUM,UTL::SV_LIST_M> utl_RWArrayOfEnumMLIter;

typedef utl_BasicArrayOfRWIter<UTL::PinM,UTL::SV_PIN,UTL::SV_SCALAR_M> utl_RWArrayOfPinMIter;
typedef utl_BasicArrayOfRWIter<UTL::PinML,UTL::SV_PIN,UTL::SV_LIST_M> utl_RWArrayOfPinMLIter;

// ***************************************************************************** 
// utl_Basic1DRIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic1DRWIter;                                // forward reference
 
template<class ST, UTL::SV_TYPE VT> 
class utl_Basic1DRIter : public utl_BasicRef {
    typedef utl_Basic1DRIter INT;
    public:
        utl_Basic1DRIter(utl_BasicS1D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RITER_1D), Obj(obj), IterGood(false), Iter()         
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic1DRIter(const utl_Basic1DRIter &ot) : utl_BasicRef(VT, SVREF_RITER_1D), Obj(NULL)
        {
            *this = ot;
        }
        utl_Basic1DRIter(const utl_Basic1DRWIter<ST,VT> &ot) : utl_BasicRef(VT, SVREF_RITER_1D), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_Basic1DRIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << *Iter;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << (*Iter); 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic1DRIter &operator ++ (int)               { Iter++; return *this; }
        utl_Basic1DRIter &operator ++ ()          { ++Iter; return *this; }
        utl_Basic1DRIter &operator += (int inc)   { Iter += inc; return *this; }
        utl_Basic1DRIter &operator -- (int)               { Iter--; return *this; }
        utl_Basic1DRIter &operator -- ()          { --Iter; return *this; }
        utl_Basic1DRIter &operator -= (int inc)   { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic1DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic1DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic1DRIter &operator = (const utl_Basic1DRIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic1DRIter &operator = (const utl_Basic1DRWIter<ST,VT> &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic1DRIter &operator = (const utl_BasicS1D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS1D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const ST &operator * () const
        { 
            if (IterGood) 
                return (*Iter);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic1DRIter *ObtainObj()
        {
            INT * ret = new utl_Basic1DRIter();
            return ret;
        }
        static utl_Basic1DRIter *ObtainObj(const utl_Basic1DRIter &ot)
        {
            INT * ret = new utl_Basic1DRIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic1DRIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RITER_1D);
        }
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS1D<VT> *Obj;                        // pointer to real data
        utl_BasicRIter<ST,VT> Iter;                     // iterator class
        bool IterGood;                                  // valid flag

};

typedef utl_Basic1DRIter<int,UTL::SV_INT> utl_RIntS1DIter;
typedef utl_Basic1DRIter<unsigned,UTL::SV_UINT> utl_RUnsignedS1DIter;
typedef utl_Basic1DRIter<double,UTL::SV_FLOAT> utl_RFloatS1DIter;
typedef utl_Basic1DRIter<bool,UTL::SV_BOOL> utl_RBoolS1DIter;
typedef utl_Basic1DRIter<UTL::Object,UTL::SV_OBJECT> utl_RObjectS1DIter;
typedef utl_Basic1DRIter<UTL::StringS,UTL::SV_STRING> utl_RStringS1DIter;
typedef utl_Basic1DRIter<int,UTL::SV_ENUM> utl_REnumS1DIter;

// ***************************************************************************** 
// utl_Basic1DRWIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic1DRWIter : public utl_BasicRef {
    typedef utl_Basic1DRWIter INT;
    public:
        utl_Basic1DRWIter(utl_BasicS1D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RWITER_1D), Obj(obj), IterGood(false), Iter()        
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic1DRWIter(const utl_Basic1DRWIter &ot) : utl_BasicRef(VT, SVREF_RWITER_1D), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_Basic1DRWIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << *Iter;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << (*Iter); 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic1DRWIter &operator ++ (int)              { Iter++; return *this; }
        utl_Basic1DRWIter &operator ++ ()         { ++Iter; return *this; }
        utl_Basic1DRWIter &operator += (int inc)  { Iter += inc; return *this; }
        utl_Basic1DRWIter &operator -- (int)              { Iter--; return *this; }
        utl_Basic1DRWIter &operator -- ()         { --Iter; return *this; }
        utl_Basic1DRWIter &operator -= (int inc)  { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic1DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic1DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic1DRWIter &operator = (const utl_Basic1DRWIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic1DRWIter &operator = (const utl_BasicS1D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS1D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const ST &operator * () const
        { 
            if (IterGood) 
                return (*Iter);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }

        ST &operator *()
        { 
            if (IterGood)
                return (*Iter); 
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static ST retval;
            retval = ST();
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic1DRWIter *ObtainObj()
        {
            INT * ret = new utl_Basic1DRWIter();
            return ret;
        }
        static utl_Basic1DRWIter *ObtainObj(const utl_Basic1DRWIter &ot)
        {
            INT * ret = new utl_Basic1DRWIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic1DRWIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RWITER_1D);
        }
        friend class utl_Basic1DRIter<ST,VT>;
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS1D<VT> *Obj;                        // pointer to real data
        utl_BasicRWIter<ST,VT> Iter;                    // iterator class
        bool IterGood;                                  // valid flag

};

typedef utl_Basic1DRWIter<int,UTL::SV_INT> utl_RWIntS1DIter;
typedef utl_Basic1DRWIter<unsigned,UTL::SV_UINT> utl_RWUnsignedS1DIter;
typedef utl_Basic1DRWIter<double,UTL::SV_FLOAT> utl_RWFloatS1DIter;
typedef utl_Basic1DRWIter<bool,UTL::SV_BOOL> utl_RWBoolS1DIter;
typedef utl_Basic1DRWIter<UTL::Object,UTL::SV_OBJECT> utl_RWObjectS1DIter;
typedef utl_Basic1DRWIter<UTL::StringS,UTL::SV_STRING> utl_RWStringS1DIter;
typedef utl_Basic1DRWIter<int,UTL::SV_ENUM> utl_RWEnumS1DIter;

// ***************************************************************************** 
// utl_Basic2DRIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic2DRWIter;                                // forward reference 

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic2DRIter : public utl_BasicRef {
    typedef utl_Basic2DRIter INT;
    private:
        // Typedefs
        typedef UTL_SV_VAR_TYPES<VT> VARTYPE;
        typedef UTL_SV_DATA_TYPE<VT> DATATYPE;

        typedef typename VARTYPE::sv_ext_type_S1D LV;
        typedef typename VARTYPE::sv_int_type_S1D LIT;
    public:
        utl_Basic2DRIter(utl_BasicS2D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RITER_2D), Obj(obj), IterGood(false), Iter(), Local()
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic2DRIter(const utl_Basic2DRIter &ot) : utl_BasicRef(VT, SVREF_RITER_2D), Obj(NULL), Local()
        {
            *this = ot;
        }
        utl_Basic2DRIter(const utl_Basic2DRWIter<ST,VT> &ot) : utl_BasicRef(VT, SVREF_RITER_2D), Obj(NULL), Local()
        {
            *this = ot;
        }
        virtual ~utl_Basic2DRIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
            UpdateLocal();
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << Local;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << Local; 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic2DRIter &operator ++ (int)            { Iter++; UpdateLocal(); return *this; }
        utl_Basic2DRIter &operator ++ ()               { ++Iter; UpdateLocal(); return *this; }
        utl_Basic2DRIter &operator += (int inc)        { Iter += inc; UpdateLocal(); return *this; }
        utl_Basic2DRIter &operator -- (int)            { Iter--; UpdateLocal(); return *this; }
        utl_Basic2DRIter &operator -- ()               { --Iter; UpdateLocal(); return *this; }
        utl_Basic2DRIter &operator -= (int inc)        { Iter -= inc; UpdateLocal(); return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic2DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic2DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic2DRIter &operator = (const utl_Basic2DRIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                UpdateLocal();
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic2DRIter &operator = (const utl_Basic2DRWIter<ST,VT> &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                UpdateLocal();
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic2DRIter &operator = (const utl_BasicS2D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS2D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const LV &operator * () const
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                UpdateLocal();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                UpdateLocal();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic2DRIter *ObtainObj()
        {
            INT * ret = new utl_Basic2DRIter();
            return ret;
        }
        static utl_Basic2DRIter *ObtainObj(const utl_Basic2DRIter &ot)
        {
            INT * ret = new utl_Basic2DRIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic2DRIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RITER_2D);
        }
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS2D<VT> *Obj;                        // pointer to real data
        utl_BasicDimRIter<ST,VT> Iter;                  // iterator class
        LV Local;                                       // local copy of the data
        bool IterGood;                                  // valid flag

        void UpdateLocal()
        {
            utl_BackDoor bd(Local);
            LIT *ptr = (LIT *)bd.GetPtr(VT, UTL::SV_ARRAY_S1D);
            if ( ptr != NULL )
            {
                if ( Iter.End() == false )
                    ptr -> GetArray() = *Iter;
                else
                    ptr -> GetArray().Disconnect();
            }
        }
};

typedef utl_Basic2DRIter<int,UTL::SV_INT> utl_RIntS2DIter;
typedef utl_Basic2DRIter<unsigned,UTL::SV_UINT> utl_RUnsignedS2DIter;
typedef utl_Basic2DRIter<double,UTL::SV_FLOAT> utl_RFloatS2DIter;
typedef utl_Basic2DRIter<bool,UTL::SV_BOOL> utl_RBoolS2DIter;
typedef utl_Basic2DRIter<UTL::Object,UTL::SV_OBJECT> utl_RObjectS2DIter;
typedef utl_Basic2DRIter<UTL::StringS,UTL::SV_STRING> utl_RStringS2DIter;
typedef utl_Basic2DRIter<int,UTL::SV_ENUM> utl_REnumS2DIter;

// ***************************************************************************** 
// utl_Basic2DRWIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic2DRWIter : public utl_BasicRef {
    typedef utl_Basic2DRWIter INT;
    private:
        // Typedefs
        typedef UTL_SV_VAR_TYPES<VT> VARTYPE;
        typedef UTL_SV_DATA_TYPE<VT> DATATYPE;

        typedef typename VARTYPE::sv_ext_type_S1D LV;
        typedef typename VARTYPE::sv_int_type_S1D LIT;
    public:
        utl_Basic2DRWIter(utl_BasicS2D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RWITER_2D), Obj(obj), IterGood(false), Iter(), Local()
        {
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic2DRWIter(const utl_Basic2DRWIter &ot) : utl_BasicRef(VT, SVREF_RWITER_2D), Obj(NULL), Local()
        {
            *this = ot;
        }
        virtual ~utl_Basic2DRWIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
            UpdateLocal();
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << Local;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << Local;
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic2DRWIter &operator ++ (int)           { Iter++; UpdateLocal(); return *this; }
        utl_Basic2DRWIter &operator ++ ()              { ++Iter; UpdateLocal(); return *this; }
        utl_Basic2DRWIter &operator += (int inc)       { Iter += inc; UpdateLocal(); return *this; }
        utl_Basic2DRWIter &operator -- (int)           { Iter--; UpdateLocal(); return *this; }
        utl_Basic2DRWIter &operator -- ()              { --Iter; UpdateLocal(); return *this; }
        utl_Basic2DRWIter &operator -= (int inc)       { Iter -= inc; UpdateLocal(); return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic2DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic2DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic2DRWIter &operator = (const utl_Basic2DRWIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
                UpdateLocal();
            }
            return *this;
        }
        utl_Basic2DRWIter &operator = (const utl_BasicS2D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS2D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const LV &operator * () const
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
        LV &operator *()
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                UpdateLocal();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                UpdateLocal();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic2DRWIter *ObtainObj()
        {
            INT * ret = new utl_Basic2DRWIter();
            return ret;
        }
        static utl_Basic2DRWIter *ObtainObj(const utl_Basic2DRWIter &ot)
        {
            INT * ret = new utl_Basic2DRWIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic2DRWIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RWITER_2D);
        }
        friend class utl_Basic2DRIter<ST,VT>;
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS2D<VT> *Obj;                        // pointer to real data
        utl_BasicDimRWIter<ST,VT> Iter;                 // iterator class
        LV Local;                                       // local copy of the data
        bool IterGood;                                  // valid flag

        void UpdateLocal()
        {
            utl_BackDoor bd(Local);
            utl_StdHdr & hd = *(utl_BackDoor::GetHeader(Local));
            LIT *ptr = dynamic_cast<LIT*>(hd.RD.GetPtr());
            if ( ptr != NULL )
            {
                if ( Iter.End() == false )
                {
                    ptr -> GetArray() = *Iter;
                    if (!hd.RD.IsRef)
                    {
                        utl_BackDoor::SetRefBit(Local, true);
                        ptr->IncRefs();
                        ptr->DecCopys();
                    }
                }
                else
                {
                    ptr -> GetArray().Disconnect();
                    if (hd.RD.IsRef)
                    {
                        utl_BackDoor::SetRefBit(Local, false);
                        ptr->IncCopys();
                        ptr->DecRefs();
                    }
                }
            }
        }

};

typedef utl_Basic2DRWIter<int,UTL::SV_INT> utl_RWIntS2DIter;
typedef utl_Basic2DRWIter<unsigned,UTL::SV_UINT> utl_RWUnsignedS2DIter;
typedef utl_Basic2DRWIter<double,UTL::SV_FLOAT> utl_RWFloatS2DIter;
typedef utl_Basic2DRWIter<bool,UTL::SV_BOOL> utl_RWBoolS2DIter;
typedef utl_Basic2DRWIter<UTL::Object,UTL::SV_OBJECT> utl_RWObjectS2DIter;
typedef utl_Basic2DRWIter<UTL::StringS,UTL::SV_STRING> utl_RWStringS2DIter;
typedef utl_Basic2DRWIter<int,UTL::SV_ENUM> utl_RWEnumS2DIter;





// ***************************************************************************** 
// utl_Basic3DRIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic3DRWIter;                                // forward reference 

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic3DRIter : public utl_BasicRef {
    typedef utl_Basic3DRIter INT;
    private:
        // Typedefs
        typedef UTL_SV_VAR_TYPES<VT> VARTYPE;
        typedef UTL_SV_DATA_TYPE<VT> DATATYPE;

        typedef typename VARTYPE::sv_ext_type_S2D LV;
        typedef typename VARTYPE::sv_int_type_S2D LIT;
    public:
        utl_Basic3DRIter(utl_BasicS3D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RITER_3D), Obj(obj), IterGood(false), Iter(), Local()
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic3DRIter(const utl_Basic3DRIter &ot) : utl_BasicRef(VT, SVREF_RITER_3D), Obj(NULL), Local()
        {
            *this = ot;
        }
        utl_Basic3DRIter(const utl_Basic3DRWIter<ST,VT> &ot) : utl_BasicRef(VT, SVREF_RITER_3D), Obj(NULL), Local()
        {
            *this = ot;
        }
        virtual ~utl_Basic3DRIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
            UpdateLocal();
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << Local;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << Local; 
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic3DRIter &operator ++ (int)            { Iter++; UpdateLocal(); return *this; }
        utl_Basic3DRIter &operator ++ ()               { ++Iter; UpdateLocal(); return *this; }
        utl_Basic3DRIter &operator += (int inc)        { Iter += inc; UpdateLocal(); return *this; }
        utl_Basic3DRIter &operator -- (int)            { Iter--; UpdateLocal(); return *this; }
        utl_Basic3DRIter &operator -- ()               { --Iter; UpdateLocal(); return *this; }
        utl_Basic3DRIter &operator -= (int inc)        { Iter -= inc; UpdateLocal(); return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic3DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic3DRIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic3DRIter &operator = (const utl_Basic3DRIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                UpdateLocal();
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic3DRIter &operator = (const utl_Basic3DRWIter<ST,VT> &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                UpdateLocal();
                IterGood = ot.IterGood;
            }
            return *this;
        }
        utl_Basic3DRIter &operator = (const utl_BasicS3D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS3D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const LV &operator * () const
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                UpdateLocal();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                UpdateLocal();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic3DRIter *ObtainObj()
        {
            INT * ret = new utl_Basic3DRIter();
            return ret;
        }
        static utl_Basic3DRIter *ObtainObj(const utl_Basic3DRIter &ot)
        {
            INT * ret = new utl_Basic3DRIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic3DRIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RITER_3D);
        }
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS3D<VT> *Obj;                        // pointer to real data
        utl_BasicDimRIter<ST,VT> Iter;                  // iterator class
        LV Local;                                       // local copy of the data
        bool IterGood;                                  // valid flag

        void UpdateLocal()
        {
            utl_BackDoor bd(Local);
            LIT *ptr = (LIT *)bd.GetPtr(VT, UTL::SV_ARRAY_S2D);
            if ( ptr != NULL )
            {
                if ( Iter.End() == false )
                    ptr -> GetArray() = *Iter;
                else
                    ptr -> GetArray().Disconnect();
            }
        }

};

typedef utl_Basic3DRIter<int,UTL::SV_INT> utl_RIntS3DIter;
typedef utl_Basic3DRIter<unsigned,UTL::SV_UINT> utl_RUnsignedS3DIter;
typedef utl_Basic3DRIter<double,UTL::SV_FLOAT> utl_RFloatS3DIter;
typedef utl_Basic3DRIter<bool,UTL::SV_BOOL> utl_RBoolS3DIter;
typedef utl_Basic3DRIter<UTL::Object,UTL::SV_OBJECT> utl_RObjectS3DIter;
typedef utl_Basic3DRIter<UTL::StringS,UTL::SV_STRING> utl_RStringS3DIter;
typedef utl_Basic3DRIter<int,UTL::SV_ENUM> utl_REnumS3DIter;

// ***************************************************************************** 
// utl_Basic3DRWIter class. Template for most scalar versions of the structured variables.
// ST is the scalar type, VT is the variable type, and SV is the representative 
// "S" external variable.

template<class ST, UTL::SV_TYPE VT> 
class utl_Basic3DRWIter : public utl_BasicRef {
    typedef utl_Basic3DRWIter INT;
    private:
        // Typedefs
        typedef UTL_SV_VAR_TYPES<VT> VARTYPE;
        typedef UTL_SV_DATA_TYPE<VT> DATATYPE;

        typedef typename VARTYPE::sv_ext_type_S2D LV;
        typedef typename VARTYPE::sv_int_type_S2D LIT;
    public:
        utl_Basic3DRWIter(utl_BasicS3D<VT> *obj = NULL) : utl_BasicRef(VT, SVREF_RWITER_3D), Obj(obj), IterGood(false), Iter(), Local()
        {
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_Basic3DRWIter(const utl_Basic3DRWIter &ot) : utl_BasicRef(VT, SVREF_RWITER_3D), Obj(NULL), Local()
        {
            *this = ot;
        }
        virtual ~utl_Basic3DRWIter()
        { 
            Clear();
        }
        void Clear()
        {
            if (Obj != NULL) {
                Obj -> DelRef(*this);
                if ( Obj -> GetNumCopys() == 0 )
                    Obj -> Reclaim();
                Obj = NULL;
            }
            Iter.NotifyDelete();
            IterGood = false;
            UpdateLocal();
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (IterGood)
                strm << Local;
            else
                strm << "Empty Iter";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print() const
        { 
            if (IterGood)
                std::cout << Local;
        }
        virtual void ParentChange()                             { IterGood = false; }
        virtual void ParentDelete()                             { Clear(); }
                                                // Unary operators
        utl_Basic3DRWIter &operator ++ (int)           { Iter++; UpdateLocal(); return *this; }
        utl_Basic3DRWIter &operator ++ ()              { ++Iter; UpdateLocal(); return *this; }
        utl_Basic3DRWIter &operator += (int inc)       { Iter += inc; UpdateLocal(); return *this; }
        utl_Basic3DRWIter &operator -- (int)           { Iter--; UpdateLocal(); return *this; }
        utl_Basic3DRWIter &operator -- ()              { --Iter; UpdateLocal(); return *this; }
        utl_Basic3DRWIter &operator -= (int inc)       { Iter -= inc; UpdateLocal(); return *this; }
                                                // Comparison operators
        bool operator == (const utl_Basic3DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return true;
            return false;
        }
        bool operator != (const utl_Basic3DRWIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_Basic3DRWIter &operator = (const utl_Basic3DRWIter &ot)
        {
            Clear();
            if (ot.Obj != NULL) {
                Obj = ot.Obj;
                Obj->AddRef(*this);
                Iter = ot.Iter;
                IterGood = ot.IterGood;
                UpdateLocal();
            }
            return *this;
        }
        utl_Basic3DRWIter &operator = (const utl_BasicS3D<VT> &ot)
        {
            Clear();
            Obj = (utl_BasicS3D<VT> *)&ot;
            ot.SetupIter(Iter);
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const LV &operator * () const
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
        LV &operator *()
        { 
            if (IterGood)
                return Local;
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static LV retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                Obj -> GetArray().SetupIter(Iter);
                Iter.Begin();
                UpdateLocal();
                IterGood = true;
            }
        }
        void RBegin()
        { 
            if (Obj != NULL) {                          // needed to support single bidirectional iterator
                Obj -> GetArray().SetupIter(Iter);
                Iter.RBegin();
                UpdateLocal();
                IterGood = true;
            }
        }
        bool End() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        bool REnd() const
        {
            if (IterGood)
                return Iter.End();
            return true;
        }
        static utl_Basic3DRWIter *ObtainObj()
        {
            INT * ret = new utl_Basic3DRWIter();
            return ret;
        }
        static utl_Basic3DRWIter *ObtainObj(const utl_Basic3DRWIter &ot)
        {
            INT * ret = new utl_Basic3DRWIter(ot);
            return ret;
        }
        UTL::hdr_handle SmartCopy(utl_Basic3DRWIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(VT,SVREF_RWITER_3D);
        }
        friend class utl_Basic3DRIter<ST,VT>;
    private:
        virtual void Reclaim()                                                  
        {
            if (NCopys == 0)
            {
                Clear();
                InitRefs();
                delete this;
            }
        }


        utl_BasicS3D<VT> *Obj;                        // pointer to real data
        utl_BasicDimRWIter<ST,VT> Iter;                 // iterator class
        LV Local;                                       // local copy of the data
        bool IterGood;                                  // valid flag

        void UpdateLocal()
        {
            utl_BackDoor bd(Local);
            utl_StdHdr & hd = *(utl_BackDoor::GetHeader(Local));
            LIT *ptr = dynamic_cast<LIT*>(hd.RD.GetPtr());
            if ( ptr != NULL )
            {
                if ( Iter.End() == false )
                {
                    ptr -> GetArray() = *Iter;
                    if (!hd.RD.IsRef)
                    {
                        utl_BackDoor::SetRefBit(Local, true);
                        ptr->IncRefs();
                        ptr->DecCopys();
                    }
                }
                else
                {
                    ptr -> GetArray().Disconnect();
                    if (hd.RD.IsRef)
                    {
                        utl_BackDoor::SetRefBit(Local, false);
                        ptr->IncCopys();
                        ptr->DecRefs();
                    }
                }
            }
        }

};

typedef utl_Basic3DRWIter<int,UTL::SV_INT> utl_RWIntS3DIter;
typedef utl_Basic3DRWIter<unsigned,UTL::SV_UINT> utl_RWUnsignedS3DIter;
typedef utl_Basic3DRWIter<double,UTL::SV_FLOAT> utl_RWFloatS3DIter;
typedef utl_Basic3DRWIter<bool,UTL::SV_BOOL> utl_RWBoolS3DIter;
typedef utl_Basic3DRWIter<UTL::Object,UTL::SV_OBJECT> utl_RWObjectS3DIter;
typedef utl_Basic3DRWIter<UTL::StringS,UTL::SV_STRING> utl_RWStringS3DIter;
typedef utl_Basic3DRWIter<int,UTL::SV_ENUM> utl_RWEnumS3DIter;

#endif          /* #ifndef ITER_SUPPORT_H */
