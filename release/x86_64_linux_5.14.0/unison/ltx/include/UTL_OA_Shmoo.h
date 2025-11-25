////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  UTL_OA_Shmoo.h
// Created: April 29, 2014
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include <UnisonVars.h>
#include <GlobalEnums.h>
#include <memory>

// UTL namespace
namespace UTL
{




// CLASS DECLARATION *******************************************************

enum SHMOO_EXEC_TYPE
{
    SHMOO_TESTGROUP, // TestGroup point executive
    SHMOO_CALLBACK   // Test Method callback point executive
};
typedef EnumS<SHMOO_EXEC_TYPE> ShmooExecTypeS;

class ShmooData;

class Shmoo : public Object
{
public:

    Shmoo();

    Shmoo(const Object &);
    Shmoo(const Shmoo &);
    explicit Shmoo(const MagicVar &);
    Shmoo(const StringS &);
    Shmoo(const char *);
    ~Shmoo();

    Shmoo & operator=(const Object &);
    Shmoo & operator=(const Shmoo &);
    OA_INHERIT_ASSIGN(Object);


    void SetTitle (const StringS & Title);


    StringS GetTitle () const;


    void SetComment (const StringS & Comment);


    StringS GetComment () const;


    void SetAxis (unsigned Index, const Axis &AxisObj);


    Axis GetAxis (unsigned Index) const;


    unsigned GetNumberOfAxes () const;


    void SetExecType (const ShmooExecTypeS &Mode);


    ShmooExecTypeS GetExecType () const;


    void SetTestGroup (const StringS &GroupName);


    StringS GetTestGroup () const;


    void SetShmooByPin (bool ByPin);


    bool GetShmooByPin () const;


    void SetAlgorithm (const StringS & Algorithm);


    StringS GetAlgorithm () const;


    static StringS1D GetAvailableAlgorithms ();


    void SetFormatter (const StringS &Formatter);


    StringS GetFormatter () const;


    static StringS1D GetAvailableFormatters ();


    bool Execute ();


    void Execute (unsigned Xcoordinate,
                  unsigned Ycoordinate = 0,
                  unsigned Zcoordinate = 0);


    void Restore ();


    const ShmooData & GetData () const;


    FloatM GetTransitionValue (unsigned Transition = 0,
                               unsigned VarIndex = 0,
                               unsigned Ycoordinate = 0,
                               unsigned Zcoordinate = 0) const;


    UnsignedM GetTransitionCoordinate (unsigned Transition = 0,
                                       unsigned Ycoordinate = 0,
                                       unsigned Zcoordinate = 0) const;


    UnsignedM GetNumberOfTransitions (unsigned Ycoordinate = 0,
                                      unsigned Zcoordinate = 0) const;


    void Cleanup ();


    static Shmoo Create(const StringS &);
    static Shmoo Create(const char *);


    static Shmoo Find(const StringS &);
    static Shmoo Find(const char *);
};



class ShmooData
{
public:

    enum VALUE_TYPE
    {
        VALUE_TMResultM,
        VALUE_TMResultM1D,
        VALUE_IntM,
        VALUE_IntM1D,
        VALUE_UnsignedM,
        VALUE_UnsignedM1D,
        VALUE_FloatM,
        VALUE_FloatM1D,
        VALUE_INVALID
    };


    ShmooData ();

    ShmooData (const ShmooData & Other);
    // Destructor.
    ~ShmooData ();

    ShmooData & operator = (const ShmooData & Other);


    unsigned AddResult (const char * Name, VALUE_TYPE Type);


    unsigned GetResultCount () const;


    const char* GetResultName (unsigned ResultIndex) const;


    VALUE_TYPE GetResultType (unsigned ResultIndex) const;


    unsigned GetResultIndex (const char * Name) const;


    void SetResultUnits (unsigned ResultIndex, const char* Units);


    const char* GetResultUnits (unsigned ResultIndex) const;


    void Setup (const Shmoo & shmoo);


    void Cleanup ();


    UTL::Sites GetSitesList () const;

    

    void SetPinIndex (int PinIndex);


    int GetPinIndex () const;


    int GetMaxPinIndex () const;


    unsigned GetNumberOfAxes() const;


    void SetAxisCoordinate (unsigned AxisIndex, const UnsignedM & Coordinate);


    UnsignedM GetAxisCoordinate (unsigned AxisIndex) const;


    unsigned GetMaxAxisCoordinate (unsigned AxisIndex) const;


    void SetValue (unsigned ResultIndex, const BasicVar & Value);


    void SetPins (unsigned ResultIndex, const PinML& Pins);


    bool IsValueValid (unsigned ResultIndex,
                       unsigned X,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;
    bool IsValueValid (unsigned ResultIndex, SITE Site,
                       unsigned X,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;


    BasicVar GetValue (unsigned ResultIndex,
                       unsigned X = 0,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;

    TM_RESULT GetTestResultValue (unsigned ResultIndex, SITE Site,
                                  unsigned X,
                                  unsigned Y = 0,
                                  unsigned Z = 0,
                                  int PinIndex = -1) const;

    void GetTestResultArrayValue (const TM_RESULT*& Start, const TM_RESULT*& Stop,
                                  unsigned ResultIndex, SITE Site,
                                  unsigned X,
                                  unsigned Y = 0,
                                  unsigned Z = 0,
                                  int PinIndex = -1) const;

    int GetIntValue (unsigned ResultIndex, SITE Site,
                     unsigned X,
                     unsigned Y = 0,
                     unsigned Z = 0,
                     int PinIndex = -1) const;

    void GetIntArrayValue (const int*& Start, const int*& Stop,
                           unsigned ResultIndex, SITE Site,
                           unsigned X,
                           unsigned Y = 0,
                           unsigned Z = 0,
                           int PinIndex = -1) const;

    unsigned GetUnsignedValue (unsigned ResultIndex, SITE Site,
                               unsigned X,
                               unsigned Y = 0,
                               unsigned Z = 0,
                               int PinIndex = -1) const;

    void GetUnsignedArrayValue (const unsigned*& Start,
                                const unsigned*& Stop,
                                unsigned ResultIndex,
                                SITE Site,
                                unsigned X,
                                unsigned Y = 0,
                                unsigned Z = 0,
                                int PinIndex = -1) const;

    double GetFloatValue (unsigned ResultIndex, SITE Site,
                          unsigned X,
                          unsigned Y = 0,
                          unsigned Z = 0,
                          int PinIndex = -1) const;

    void GetFloatArrayValue (const double*& Start, const double*& Stop,
                             unsigned ResultIndex,
                             SITE Site,
                             unsigned X,
                             unsigned Y = 0,
                             unsigned Z = 0,
                             int PinIndex = -1) const;


    PinML GetPins (unsigned ResultIndex) const;


    void AddTransition (SITE Site, unsigned X,
                        unsigned Y = 0,
                        unsigned Z = 0,
                        int PinIndex = -1) const;


    unsigned GetTransitionCoordinate (unsigned Transition,
                                      UTL::SITE Site,
                                      unsigned Y = 0,
                                      unsigned Z = 0,
                                      int PinIndex = -1) const;


    unsigned GetNumberOfTransitions (UTL::SITE Site,
                                     unsigned Y = 0,
                                     unsigned Z = 0,
                                     int PinIndex = -1) const;


    void SetErrorMessage (const char * Message);


    const char* GetErrorMessage (UTL::SITE Site,
                                 unsigned X,
                                 unsigned Y = 0,
                                 unsigned Z = 0,
                                 int PinIndex = -1) const;
public:
    class ShmooDataImpl;
private:
    std::shared_ptr<ShmooDataImpl> impl;
    friend class ShmooDataImpl;
};



class ShmooAlgorithm
{
    // Algorthm name:
    StringS Name;

public:

    ShmooAlgorithm (const StringS& name);
    // Destructor - unregisters the algorithm with the manager.
    virtual ~ShmooAlgorithm ();


    StringS GetName () const;
    

    virtual unsigned GetMaxSearchTransition() const;


    virtual unsigned GetNumberOfSupportedAxes() const = 0;


    virtual void Setup (const Shmoo& shmoo, ShmooData& shmooData) = 0;


    virtual void Begin () = 0;


    virtual void Next () = 0;


    virtual UnsignedM GetCoordinate (unsigned AxisIndex) const = 0;


    virtual BoolM End () const = 0;


    virtual void Cleanup ();
};


class ShmooFormatter
{
    // Formatter name
    StringS Name;

    // Output path
    static StringS OutputPath;

public:

    ShmooFormatter (const StringS& Name);
    // Destructor - unregisters the formatter with the manager.
    virtual ~ShmooFormatter();


    StringS GetName () const;


    static void SetOutputPath (const StringS& Path);


    static StringS GetOutputPath ();


    virtual void Execute (const Shmoo& shmoo) = 0;
};


class SetupContext
{
public:
    SetupContext();
    ~SetupContext();
private:
    bool changed;
};



} // namespace

