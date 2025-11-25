#ifndef BASE_SHARED_PRIMITIVES_HXX
#define BASE_SHARED_PRIMITIVES_HXX

#include <sm_chrptr.hxx>
#include <BaseSharedObject.hxx>


//*************************************************************************
//                      class BaseSharedString
//*************************************************************************
//
// This class is a BaseSharedObject wrapper for strings. 
// This allows us to replace shmptr's that were pointing to char* with BaseSharedObjectPtr.
// This is a part of the project that replaced shmptr with templates.
// The class has similiar API as sm_chrptr. The APIs can be used for BaseSharedObject objects 
// to handle strings.

class BaseSharedString : public BaseSharedObject {
    public:
        BaseSharedString(const char* arg);
        ~BaseSharedString()		{ data.free(); }

        const char* GetString() const;
        void SetString(const char* arg) { data.strcpy(arg, BASE_SHMINFO); }

        char *operator()() const;
        operator char*() const;

        const char* GetStringSafe() const { return data.GetStringSafe(); }

        void strcpy(const char *p, const ev_ShmDebugInfo &debugInfo) 
		             { data.strcpy(p, debugInfo); }
        void strncpy(const char *p, int len, const ev_ShmDebugInfo &debugInfo)
                     { data.strncpy(p, len, debugInfo); }

        void operator=(const sm_chrptr &p)      { data.operator=(p); }

   private:
      sm_chrptr data; 

};

#endif
