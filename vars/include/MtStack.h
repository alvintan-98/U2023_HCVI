#pragma once
#include "ExternalVarSupport.h"
#include "VarSupport.h"
#include <boost/function.hpp>
#include <queue>

// ***************************************************************************** 
// The UTL_MT_Callback function must conform to this prototype of a single
// parameter of reference to a variable of type UTL_MT_StackS.

class UTL_MT_StackS;                            // forward reference

// boost::function allows for function objects as well as function pointers
typedef boost::function<void (UTL_MT_StackS &stack)> UTL_MT_Callback;

// ***************************************************************************** 

struct UTL_StackParams {
    UTL::SV_TYPE Type;
    UTL::SV_CONFIG Config;
    UTL::BasicVar *Var;
    bool IsConst;

    inline bool Compare(UTL::SV_TYPE type, bool is_const)
    {
        return ((Type == type) && (IsConst == is_const)) ? true : false;
    }
    inline bool Compare(UTL::SV_TYPE type, UTL::SV_CONFIG config, bool is_const)
    {
        return ((Type == type) && (Config == config) && (IsConst == is_const)) ? true : false;
    }
};


class UTL_MT_StackS;
struct ThreadInfo
{
    ThreadInfo(UTL_MT_Callback callback,
               std::shared_ptr<UTL_MT_StackS> args,
               int &jobsNotYetDone);

    UTL_MT_Callback callback;
    std::shared_ptr<UTL_MT_StackS> args;
    int &jobsNotYetDone;    // Counts down to zero
};


// ***************************************************************************** 
// The UTL_MT_Stack class is used to push structured variables into a stack which
// works as a parameter std::list for the BIF multi-threaded solution. The user will
// push either "M" or "S" variables onto the stack, call the multi-threaded engine 
// using the UTL_MT_Execute function passing a pointer to a callback function
// and a pointer to the UTL_MT_Stack class. 
// The multi-threaded engine will decide upon a serial 
// execution or a multi-threaded solution, break out the "M" variable to their
// site specified "S" versions, handle the smart copy when the variable is
// is entered as a non-const variable, and fire the user defined callback function
// in one of the background threads. The Execute method will return control to the
// caller once the work is complete.
// All 1D, 2D, and 3D array sizing must be done before calling the Execute method. 
// The design of the structured variables makes it a fault to resize any "S" variable
// within a parent "M" variable for these types. But the SL variables can be resized
// in the callback routine as long as the variable is passed in as non-const.

class UTL_MT_Stack
{
public:
    UTL_MT_Stack();
    UTL_MT_Stack(const UTL_MT_Stack &rhs);
    ~UTL_MT_Stack();

    UTL_MT_Stack &operator=(const UTL_MT_Stack &rhs);

    void Push(UTL::BasicVar &var, bool is_const = false);        // non-const may cause copy to happen
    void Push(const UTL::BasicVar &var);                         // assumes variable is const

	void SetSerialOnly();

	void Execute(UTL_MT_Callback func,
                 bool loaded_sites = false);
	void Start(UTL_MT_Callback func,
               bool loaded_sites = false);
	void WaitForCompletion();
	bool IsCompleted();

private:
    void completed();
    int GetMaxArraySize();
    bool IsSerialOptimal(UTL_MT_Callback callback, int size, int nsites);
    void ProcessParams(std::queue<ThreadInfo> &queue, UTL_MT_Callback callback, const UTL::SITE *sites, int nsites);
    void Resize(int size);

    unsigned NumParams;                     // number of parameters pushed onto stack
    std::vector<UTL_StackParams> Arr;       // array of parameter information
    bool SerialOnly;                        // if data is shared across sites it must execute serially
    bool MeasureTime;                       // is the execution time of the algorithm to be measured
    int jobsNotYetDone;
};


// ***************************************************************************** 
// UTL_MT_Execute functions. Main execution of the multi-threaded solutions.

inline void UTL_MT_Execute(UTL_MT_Callback func,                   // callback function to be executed
			   UTL_MT_Stack &params,                   // input stack parameters
			   bool do_loaded_sites = false)           // act upon Active or Loaded sites
{
    params.Execute(func, do_loaded_sites);
}


// ***************************************************************************** 
// The UTL_MT_StackS class is passed back into the user supplied execution function
// by the multi-threaded engine. The the UTL_MT_StackS class will contain nothing but
// "S" versions of the structured variables. If the original variable was an "M"
// variable, this stack will contain the "S" varable representing the appropriate site.

class UTL_MT_StackS {
    public:
        UTL_MT_StackS(UTL::SITE site = UTL::NO_SITES);
        ~UTL_MT_StackS();

        UTL::SITE GetSite() const;
        UTL::SV_TYPE GetType() const;
        UTL::SV_CONFIG GetConfig() const;
        bool GetConst() const;
        void Reset();

                                        // access must match the type and const status of the
                                        // next variable or the access method will fault. The
                                        // assumption is that you put it in so you should know
                                        // what to pull back out.

        inline UTL::PinM &PopPinM()                 // Pin variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_PIN, UTL::SV_SCALAR_M, false))
                return *((UTL::PinM *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::PinM for non UTL::PinM");
            static UTL::PinM retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::PinM &PopConstPinM()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_PIN, UTL::SV_SCALAR_M, true))
                return *((const UTL::PinM *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::PinM for non UTL::PinM");
            static UTL::PinM retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::PinML &PopPinML()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_PIN, UTL::SV_LIST_M, false))
                return *((UTL::PinML *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::PinML for non UTL::PinML");
            static UTL::PinML retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::PinML &PopConstPinML()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_PIN, UTL::SV_LIST_M, true))
                return *((const UTL::PinML *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::PinML for non UTL::PinML");
            static UTL::PinML retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::IntS &PopIntS()                 // Int variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_SCALAR_S, false))
                return *((UTL::IntS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS for non UTL::IntS");
            static UTL::IntS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::IntS &PopConstIntS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_SCALAR_S, true))
                return *((const UTL::IntS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS for non UTL::IntS");
            static UTL::IntS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::IntS1D &PopIntS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_ARRAY_S1D, false))
                return *((UTL::IntS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS1D for non UTL::IntS1D");
            static UTL::IntS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::IntS1D &PopConstIntS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::IntS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS1D for non UTL::IntS1D");
            static UTL::IntS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::IntS2D &PopIntS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_ARRAY_S2D, false))
                return *((UTL::IntS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS2D for non UTL::IntS2D");
            static UTL::IntS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::IntS2D &PopConstIntS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::IntS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntS2D for non UTL::IntS2D");
            static UTL::IntS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::IntSL &PopIntSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_LIST_S, false))
                return *((UTL::IntSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntSL for non UTL::IntSL");
            static UTL::IntSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::IntSL &PopConstIntSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, UTL::SV_LIST_S, true))
                return *((const UTL::IntSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::IntSL for non UTL::IntSL");
            static UTL::IntSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline bool PopInt(int *&start, int *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, false))
                return UTL_SV_Helpers::GetPointers(*(Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of int for non int");
            return false;
        }

        inline bool PopConstInt(const int *&start, const int *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_INT, true))
                return UTL_SV_Helpers::GetPointers(*((const UTL::BasicVar *)Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of int for non int");
            return false;
        }

        inline UTL::UnsignedS &PopUnsignedS()               // Unsigned variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_SCALAR_S, false))
                return *((UTL::UnsignedS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedS for non UTL::UnsignedS");
            static UTL::UnsignedS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::UnsignedS &PopConstUnsignedS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_SCALAR_S, true))
                return *((const UTL::UnsignedS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedS for non UTL::UnsignedS");
            static UTL::UnsignedS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::UnsignedS1D &PopUnsignedS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_ARRAY_S1D, false))
                return *((UTL::UnsignedS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedS1D for non UTL::UnsignedS1D");
            static UTL::UnsignedS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::UnsignedS1D &PopConstUnsignedS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::UnsignedS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedS1D for non UTL::UnsignedS1D");
            static UTL::UnsignedS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::UnsignedS2D &PopUnsignedS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_ARRAY_S2D, false))
                return *((UTL::UnsignedS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of Unsigned2D for non Unsigned2D");
            static UTL::UnsignedS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::UnsignedS2D &PopConstUnsignedS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::UnsignedS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of Unsigned2D for non Unsigned2D");
            static UTL::UnsignedS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::UnsignedSL &PopUnsignedSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_LIST_S, false))
                return *((UTL::UnsignedSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedSL for non UTL::UnsignedSL");
            static UTL::UnsignedSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::UnsignedSL &PopConstUnsignedSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, UTL::SV_LIST_S, true))
                return *((const UTL::UnsignedSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::UnsignedSL for non UTL::UnsignedSL");
            static UTL::UnsignedSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline bool PopUnsigned(unsigned *&start, unsigned *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, false))
                return UTL_SV_Helpers::GetPointers(*(Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of unsigned for non unsigned");
            return false;
        }

        inline bool PopConstUnsigned(const unsigned *&start, const unsigned *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_UINT, true))
                return UTL_SV_Helpers::GetPointers(*((const UTL::BasicVar *)Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of unsigned for non unsigned");
            return false;
        }

        inline UTL::FloatS &PopFloatS()             // Float variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_SCALAR_S, false))
                return *((UTL::FloatS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS for non UTL::FloatS");
            static UTL::FloatS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::FloatS &PopConstFloatS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_SCALAR_S, true))
                return *((const UTL::FloatS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS for non UTL::FloatS");
            static UTL::FloatS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::FloatS1D &PopFloatS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_ARRAY_S1D, false))
                return *((UTL::FloatS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS1D for non UTL::FloatS1D");
            static UTL::FloatS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::FloatS1D &PopConstFloatS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::FloatS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS1D for non UTL::FloatS1D");
            static UTL::FloatS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::FloatS2D &PopFloatS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_ARRAY_S2D, false))
                return *((UTL::FloatS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS2D for non UTL::FloatS2D");
            static UTL::FloatS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::FloatS2D &PopConstFloatS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::FloatS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatS2D for non UTL::FloatS2D");
            static UTL::FloatS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::FloatSL &PopFloatSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_LIST_S, false))
                return *((UTL::FloatSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatSL for non UTL::FloatSL");
            static UTL::FloatSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::FloatSL &PopConstFloatSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, UTL::SV_LIST_S, true))
                return *((const UTL::FloatSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::FloatSL for non UTL::FloatSL");
            static UTL::FloatSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline bool PopFloat(double *&start, double *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, false))
                return UTL_SV_Helpers::GetPointers(*(Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of double for non double");
            return false;
        }

        inline bool PopConstFloat(const double *&start, const double *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_FLOAT, true))
                return UTL_SV_Helpers::GetPointers(*((const UTL::BasicVar *)Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of double for non double");
            return false;
        }

        inline UTL::BoolS &PopBoolS()                       // Bool variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_SCALAR_S, false))
                return *((UTL::BoolS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS for non UTL::BoolS");
            static UTL::BoolS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::BoolS &PopConstBoolS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_SCALAR_S, true))
                return *((const UTL::BoolS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS for non UTL::BoolS");
            static UTL::BoolS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::BoolS1D &PopBoolS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_ARRAY_S1D, false))
                return *((UTL::BoolS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS1D for non UTL::BoolS1D");
            static UTL::BoolS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::BoolS1D &PopConstBoolS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::BoolS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS1D for non UTL::BoolS1D");
            static UTL::BoolS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::BoolS2D &PopBoolS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_ARRAY_S2D, false))
                return *((UTL::BoolS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS2D for non UTL::BoolS2D");
            static UTL::BoolS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::BoolS2D &PopConstBoolS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::BoolS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::BoolS2D for non UTL::BoolS2D");
            static UTL::BoolS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline bool PopBool(bool *&start, bool *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, false))
                return UTL_SV_Helpers::GetPointers(*(Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of bool for non bool");
            return false;
        }

        inline bool PopConstBool(const bool *&start, const bool *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_BOOL, true))
                return UTL_SV_Helpers::GetPointers(*((const UTL::BasicVar *)Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of bool for non bool");
            return false;
        }

        inline UTL::StringS &PopStringS()           // String variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_SCALAR_S, false))
                return *((UTL::StringS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS for non UTL::StringS");
            static UTL::StringS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::StringS &PopConstStringS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_SCALAR_S, true))
                return *((const UTL::StringS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS for non UTL::StringS");
            static UTL::StringS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::StringS1D &PopStringS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_ARRAY_S1D, false))
                return *((UTL::StringS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS1D for non UTL::StringS1D");
            static UTL::StringS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::StringS1D &PopConstStringS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::StringS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS1D for non UTL::StringS1D");
            static UTL::StringS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::StringS2D &PopStringS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_ARRAY_S2D, false))
                return *((UTL::StringS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS2D for non UTL::StringS2D");
            static UTL::StringS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::StringS2D &PopConstStringS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::StringS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringS2D for non UTL::StringS2D");
            static UTL::StringS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::StringSL &PopStringSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_LIST_S, false))
                return *((UTL::StringSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringSL for non UTL::StringSL");
            static UTL::StringSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::StringSL &PopConstStringSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_STRING, UTL::SV_LIST_S, true))
                return *((const UTL::StringSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::StringSL for non UTL::StringSL");
            static UTL::StringSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::ObjectS &PopObjectS()               // Object variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_SCALAR_S, false))
                return *((UTL::ObjectS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectS for non UTL::ObjectS");
            static UTL::ObjectS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::ObjectS &PopConstObjectS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_SCALAR_S, true))
                return *((const UTL::ObjectS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectS for non UTL::ObjectS");
            static UTL::ObjectS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::ObjectS1D &PopObjectS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_ARRAY_S1D, false))
                return *((UTL::ObjectS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectS1D for non UTL::ObjectS1D");
            static UTL::ObjectS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::ObjectS1D &PopConstObjectS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::ObjectS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectS1D for non UTL::ObjectS1D");
            static UTL::ObjectS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        /*inline UTL::ObjectS2D &PopObjectS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_ARRAY_S2D, false))
                return *((UTL::ObjectS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of Object2D for non Object2D");
            static UTL::ObjectS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::ObjectS2D &PopConstObjectS2D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_ARRAY_S2D, true))
                return *((const UTL::ObjectS2D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of Object2D for non Object2D");
            static UTL::ObjectS2D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }*/

        inline UTL::ObjectSL &PopObjectSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_LIST_S, false))
                return *((UTL::ObjectSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectSL for non UTL::ObjectSL");
            static UTL::ObjectSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::ObjectSL &PopConstObjectSL()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, UTL::SV_LIST_S, true))
                return *((const UTL::ObjectSL *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::ObjectSL for non UTL::ObjectSL");
            static UTL::ObjectSL retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline bool PopObject(UTL::Object *&start, UTL::Object *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, false))
                return UTL_SV_Helpers::GetPointers(*(Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::Object for non UTL::Object");
            return false;
        }

        inline bool PopConstObject(const UTL::Object *&start, const UTL::Object *&stop)
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_OBJECT, true))
                return UTL_SV_Helpers::GetPointers(*((const UTL::BasicVar *)Arr[Next - 1].Var), start, stop);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of UTL::Object for non UTL::Object");
            return false;
        }

        inline UTL::BasicEnumS &PopEnumS()  // Enum variables
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_ENUM, UTL::SV_SCALAR_S, false))
                return *((UTL::BasicEnumS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of EnumS for non EnumS");
            static UTL::BasicEnumS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::BasicEnumS &PopConstEnumS()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_ENUM, UTL::SV_SCALAR_S, true))
                return *((const UTL::BasicEnumS *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of EnumS for non EnumS");
            static UTL::BasicEnumS retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline UTL::BasicEnumS1D &PopEnumS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_ENUM, UTL::SV_ARRAY_S1D, false))
                return *((UTL::BasicEnumS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of EnumS1D for non EnumS1D");
            static UTL::BasicEnumS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        inline const UTL::BasicEnumS1D &PopConstEnumS1D()
        {
            if ((Next < NumParams) && Arr[Next++].Compare(UTL::SV_ENUM, UTL::SV_ARRAY_S1D, true))
                return *((const UTL::BasicEnumS1D *)Arr[Next - 1].Var);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "MT Stack: pop of EnumS1D for non EnumS1D");
            static UTL::BasicEnumS1D retval;
            retval = UTL::UTL_VOID;
            return retval;
        }

        friend class UTL_MT_Stack;

    private:
        UTL::SITE Site;                              // site for this instance
        unsigned Next;                          // effective stack pointer
        unsigned NumParams;                     // number of parameters pushed onto stack
        std::vector<UTL_StackParams> Arr;       // array of parameter information

        UTL_MT_StackS(const UTL_MT_StackS &);                   // disabled
        UTL_MT_StackS &operator = (const UTL_MT_StackS &);      // disabled

        void Resize(int size);
};
