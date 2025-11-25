#pragma once

#include "utl_PinML.h"
#include "RefSupport.h"
 
// ***************************************************************************** 
// utl_PinMLIter class. 

class utl_PinMLIter : public utl_BasicRef {
    typedef utl_PinMLIter INT;
    public:
        utl_PinMLIter(utl_PinML *obj = NULL) : utl_BasicRef(UTL::SV_PIN, SVREF_RWITER_PIN), Obj(obj), IterGood(false), Iter()  
        { 
            if (obj != NULL) {
                if (obj -> AddRef(*this))
                    Begin();
            }
        }
        utl_PinMLIter(const utl_PinMLIter &ot) : utl_BasicRef(UTL::SV_PIN, SVREF_RWITER_PIN), Obj(NULL)
        {
            *this = ot;
        }
        virtual ~utl_PinMLIter()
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
        utl_PinMLIter &operator ++ (int)        { Iter++; return *this; }
        utl_PinMLIter &operator ++ ()           { ++Iter; return *this; }
        utl_PinMLIter &operator += (int inc)    { Iter += inc; return *this; }
        utl_PinMLIter &operator -- (int)        { Iter--; return *this; }
        utl_PinMLIter &operator -- ()           { --Iter; return *this; }
        utl_PinMLIter &operator -= (int inc)    { Iter -= inc; return *this; }
                                                // Comparison operators
        bool operator == (const utl_PinMLIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter) && (Stop == ot.Stop))
                return true;
            return false;
        }
        bool operator != (const utl_PinMLIter &ot) const
        {
            if ((Obj == ot.Obj) && (Iter == ot.Iter) && (Stop == ot.Stop))
                return false;
            return true;
        }
                                                // Assignment operators
        utl_PinMLIter &operator = (const utl_PinMLIter &ot)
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
        utl_PinMLIter &operator = (const utl_PinML &ot)
        {
            Clear();
            Obj = (utl_PinML *)&ot;
            if (ot.AddRef(*this))
                Begin();
            return *this;
        }
        
                                                // Access operators
        const utl_PinMCast operator * () const
        { 
            if (IterGood) 
                return (*Iter);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static utl_PinMCast retval;
            retval = utl_PinMCast();
            return retval;
        }
        utl_PinMCast &operator *()
        { 
            if (IterGood)
                return (*Iter); 
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
            static utl_PinMCast retval;
            retval = utl_PinMCast();
            return retval;
        }
                                                // Services
        bool Valid() const                              { return IterGood; }

        void Begin()
        { 
            if (Obj != NULL) {
                utl_PinML::pin_vector_type & pins = Obj->GetPins();
                if (pins.size() > 0) {
                    Iter = pins.begin();
                    Stop = pins.end();
                    IterGood = true;
                }
            }
        }
        void RBegin()
        { 
            if (Obj != NULL)
            {
                utl_PinML::pin_vector_type & pins = Obj->GetPins();
                if (pins.size() > 0) {                          // needed to support single bidirectional iterator
                    Iter = pins.end();
                    Iter--;
                    Stop = pins.begin();
                    Stop--;
                    IterGood = true;
                }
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
        static utl_PinMLIter *ObtainObj()
        {
            INT * ret = new utl_PinMLIter();
            return ret;
        }
        static utl_PinMLIter *ObtainObj(const utl_PinMLIter &ot)
        {
            INT * ret = new utl_PinMLIter(ot);
            return ret;
        }
        virtual void Reclaim()                                                  
        { 
            Clear();
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_PinMLIter *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(UTL::SV_PIN,SVREF_RWITER_PIN);
        }
    private:
        utl_PinML *Obj;                                 // pointer to real data
        std::vector<utl_PinMCast>::iterator Iter;            // iterator instance
        std::vector<utl_PinMCast>::iterator Stop;            // stop iterator condition
        bool IterGood;                                  // valid flag
};
