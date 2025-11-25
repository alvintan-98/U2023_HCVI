//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ExprTypeConverter.hxx
// Created: Feb 09, 1998
// Description:
//

#ifndef EXPRTYPECONVERTER_HXX
#define EXPRTYPECONVERTER_HXX

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

#include <expr.hxx>


////////////////////////////////////////////////////////////////////////////////
//
// Abstract base class for individual type converters
//
////////////////////////////////////////////////////////////////////////////////
class ExprTypeConverter;
class UnitTypeConverter : public BaseSharedObject
{
  public:

    //
    // This enumeration describes the type of the derived class.
    // It's purpose is in supporting the virtual function interface that 
    // is used throughout enVision for objects that live in shared memory.
    // It is also part of the static table that provides a mapping from
    // unit name to converter type.
    //
    enum ConverterType { RatioConverter = 0,
                         PercentConverter,
                         PpmConverter,
                         PercentFsConverter,
                         ExpRatioConverter,
                         OctaveConverter,
                         DecadeConverter,
                         DbValueConverter,
                         VoltsConverter,
                         DbvConverter,
                         DbmvConverter,
                         DbuvConverter,
                         WattsConverter,
                         DbmConverter,
                         DbConverter,
                         DbUnknownRefConverter,
                         Dbm0Converter,
                         Dbm0cConverter,
                         Dbm0pConverter,
                         Dbrnc0Converter,
                         DbcConverter,
                         DbCConverter,
                         AngularConverter,
                         DegreeConverter,
                         RadianConverter,
                         MaxUnitConverter };

    void destruct(); // use this instead of delete so the v-table gets setup

    int operator==(const UnitTypeConverter&) const;
    int operator!=(const UnitTypeConverter &u) const { return !operator==(u); };

    ConverterType getConverterType() const { return convType; };
    int getExponent() const { return exponent; };

    void convertTypeToInternal(ExprType&, boolean) const;

    const char* printUnit(signed char unit_exp[MAX_NO_OF_EXPONENTS], boolean) const;

    const char* GetMethodInputValueConvFnName() const;
    ExprValueConversionFn GetMethodInputValueConvFn() const;
    const char* GetMethodOutputValueConvFnName() const;
    ExprValueConversionFn GetMethodOutputValueConvFn() const;
  
    // virtual function wrappers
    boolean derivesFrom(ConverterType) const;
    ConverterType derivesFrom() const;
    UnitTypeConverter* makeCopy(int exp = 0) const;
    double convertValueToInternal(double) const;
    double convertValueToExternal(double) const;
    boolean needsTypeConversion(boolean) const;
    boolean needsUnitConversion(boolean) const;

    static void Initialize();
    static ConverterType GetExponentConverter(int column);
    static int GetConverterColumn(ConverterType);
    
    static UnitTypeConverter*
               MakeMatchingConverter(ConverterType,
                                     const signed char unit_exp[MAX_NO_OF_EXPONENTS],
                                     const ExprTypeConverter *c1,
                                     const ExprTypeConverter *c2);
    
    // 8/99 Added method argument conversion function info to this table
    // so it would be more readily available for ANY_REAL conversions.
    struct UnitInfo {
        const char *name;
        UnitTypeConverter::ConverterType type;
        int unitRowIndex;
        int unitColumnIndex;
        const char *methodInputValueConvFnName;
        ExprValueConversionFn methodInputValueConvFn;
        const char *methodOutputValueConvFnName;
        ExprValueConversionFn methodOutputValueConvFn;
    };
    
  protected:
    virtual ~UnitTypeConverter() {};
    UnitTypeConverter(ConverterType, ExprFundementalType, int, int);


    ConverterType convType;

    ExprFundementalType fundType;       // fundemental type to convert to
    
    int internalUnitRow;

    int exponent;

    // A mapping of the columns of an ExprType's unit_exponents array to
    // the corresponding ConverterType.
    static ConverterType UnitColumnToConverter[MAX_NO_OF_EXPONENTS];

    static UnitInfo UnitTypeInfo[MaxUnitConverter];

    
    void SetVPtr() const;
    static void SetVPtr(const UnitTypeConverter *, ConverterType);
    // sets the value of __vptr depending on the VarianceType. The
    // implementation of this call is in a separate file (VirtualAxis.cxx). Note
    // that this should *NEVER* be overloaded by the derived classes. All of the
    // virtual functions names will begin with v_. Note that these should never
    // be called directly, but rather throught the wrapper (above). Although
    // this is a const member function, it does modify some internal data
    // (i.e. the vtable pointer). But this does not affect the state of the
    // object, so it is considered const.

    // START VIRTUAL DECLARATIONS: Note that all of the virtual declarations
    // must be in the base class at all times (i.e., not ifdef'd out in
    // different PHASES) because the virtual table would be out of sync
    // otherwise.
    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;
    virtual UnitTypeConverter* v_makeCopy(int) const = 0;
    virtual double v_convertValueToInternal(double) const = 0;
    virtual double v_convertValueToExternal(double) const = 0;

    virtual boolean v_needsTypeConversion(boolean) const = 0;
    virtual boolean v_needsUnitConversion(boolean) const = 0;

};



////////////////////////////////////////////////////////////////////////////////
//
// Ratio Converters
//
////////////////////////////////////////////////////////////////////////////////
class RatioTypeConverter : public UnitTypeConverter
{
  public:

    // This one is like the other MakeConverter - it makes a converter of the 
    // specified ratio type as appropriate.
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);

    // This one should only be called to convert a primitive n_ratio to
    // and EXPR_RATIO and the ratio type it is given will be derived
    // from one of the two original converters provided.
    static UnitTypeConverter*  MakeConverter(const ExprTypeConverter*,
                                             const ExprTypeConverter*, int);
    
  protected:
    virtual ~RatioTypeConverter();
    RatioTypeConverter(ConverterType, int, int);

    int ratioFactor;
    
    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;

    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};

class PercentTypeConverter : public RatioTypeConverter
{
  public:
    PercentTypeConverter(int);
    
  protected:
    virtual ~PercentTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;
};

class PpmTypeConverter : public RatioTypeConverter
{
  public:
    PpmTypeConverter(int);
    
  protected:
    virtual ~PpmTypeConverter();     // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;
};



////////////////////////////////////////////////////////////////////////////////
//
// Percent FS Ratio Converter
//
////////////////////////////////////////////////////////////////////////////////

class PercentFsTypeConverter : public UnitTypeConverter
{
  public:
    PercentFsTypeConverter(int);
    
    // This one is like the other MakeConverter - it makes a converter of the 
    // specified ratio type as appropriate.
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);

    // This one should only be called to convert a primitive n_ratio to
    // and EXPR_RATIO and the ratio type it is given will be derived
    // from one of the two original converters provided.
    static UnitTypeConverter*  MakeConverter(const ExprTypeConverter*,
                                             const ExprTypeConverter*, int);
    
  protected:
    virtual ~PercentFsTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;
    
    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;

    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;
};


////////////////////////////////////////////////////////////////////////////////
//
// Exponential Ratio Converters
//
////////////////////////////////////////////////////////////////////////////////
class ExpRatioTypeConverter : public UnitTypeConverter
{
  public:
    
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);
    
  protected:
    virtual ~ExpRatioTypeConverter();
    ExpRatioTypeConverter(ConverterType, int, int);

    int ratioFactor;
    
    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;

    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};

class OctaveTypeConverter : public ExpRatioTypeConverter
{
  public:
    OctaveTypeConverter(int);
    
  protected:
    virtual ~OctaveTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};

class DecadeTypeConverter : public ExpRatioTypeConverter
{
  public:
    DecadeTypeConverter(int);
    
  protected:
    virtual ~DecadeTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


////////////////////////////////////////////////////////////////////////////////
//
// Common base class for Watts and Volts Converters so they can share
// the value conversion functions.
//
////////////////////////////////////////////////////////////////////////////////
class DbValueTypeConverter : public UnitTypeConverter
{
  public:
    
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);
    
  protected:
    virtual ~DbValueTypeConverter();
    DbValueTypeConverter(ConverterType, int, int, int, int);

    int denominator;
    int modifier;
    
    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};


////////////////////////////////////////////////////////////////////////////////
//
// Volts Converters
//
////////////////////////////////////////////////////////////////////////////////
class VoltsTypeConverter : public DbValueTypeConverter
{
  public:
    
  protected:
    virtual ~VoltsTypeConverter();
    VoltsTypeConverter(ConverterType, int, int);

    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;
};

class DbvTypeConverter : public VoltsTypeConverter
{
  public:
    DbvTypeConverter(int);
    
  protected:
    virtual ~DbvTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class DbmvTypeConverter : public VoltsTypeConverter
{
  public:
    DbmvTypeConverter(int);
    
  protected:
    virtual ~DbmvTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class DbuvTypeConverter : public VoltsTypeConverter
{
  public:
    DbuvTypeConverter(int);
    
  protected:
    virtual ~DbuvTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};
  

////////////////////////////////////////////////////////////////////////////////
//
// Watts Converters
//
////////////////////////////////////////////////////////////////////////////////
class WattsTypeConverter : public DbValueTypeConverter
{
  public:
    
  protected:
    virtual ~WattsTypeConverter();
    WattsTypeConverter(ConverterType, int, int);

    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;
};

class DbmTypeConverter : public WattsTypeConverter
{
  public:
    DbmTypeConverter(int);
    
  protected:
    virtual ~DbmTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


////////////////////////////////////////////////////////////////////////////////
//
// dB Converters
//
////////////////////////////////////////////////////////////////////////////////
class DbTypeConverter : public UnitTypeConverter
{
  public:
    
    DbTypeConverter(int);

    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);
    
  protected:
    virtual ~DbTypeConverter();

    virtual UnitTypeConverter* v_makeCopy(int) const;
    
    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};


class DbUnknownRefTypeConverter : public UnitTypeConverter
{
  public:
    
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);
    
  protected:
    virtual ~DbUnknownRefTypeConverter();
    DbUnknownRefTypeConverter(ConverterType, int);

    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;

    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};


class Dbm0TypeConverter : public DbUnknownRefTypeConverter
{
  public:
    Dbm0TypeConverter(int);
    
  protected:
    virtual ~Dbm0TypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class Dbm0cTypeConverter : public DbUnknownRefTypeConverter
{
  public:
    Dbm0cTypeConverter(int);
    
  protected:
    virtual ~Dbm0cTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class Dbm0pTypeConverter : public DbUnknownRefTypeConverter
{
  public:
    Dbm0pTypeConverter(int);
    
  protected:
    virtual ~Dbm0pTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class Dbrnc0TypeConverter : public DbUnknownRefTypeConverter
{
  public:
    Dbrnc0TypeConverter(int);
    
  protected:
    virtual ~Dbrnc0TypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};

class DbcTypeConverter : public DbUnknownRefTypeConverter
{
  public:
    DbcTypeConverter(int);
    
  protected:
    virtual ~DbcTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};


class DbCTypeConverter : public DbUnknownRefTypeConverter
{
  public:
    DbCTypeConverter(int);
    
  protected:
    virtual ~DbCTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;

};




////////////////////////////////////////////////////////////////////////////////
//
// Angular Converters
//
////////////////////////////////////////////////////////////////////////////////
class AngleTypeConverter : public UnitTypeConverter
{
  public:
    static UnitTypeConverter*  MakeConverter(ConverterType, int, boolean);
    
  protected:
    virtual ~AngleTypeConverter();
    AngleTypeConverter(ConverterType, int, double);

    double convFactor;
    
    virtual boolean v_derivesFrom(ConverterType) const;
    virtual ConverterType v_derivesFrom() const;

    virtual double v_convertValueToInternal(double) const;
    virtual double v_convertValueToExternal(double) const;

    virtual boolean v_needsTypeConversion(boolean) const;
    virtual boolean v_needsUnitConversion(boolean) const;

};

class DegreeTypeConverter : public AngleTypeConverter
{
  public:
    DegreeTypeConverter(int);
    
  protected:
    virtual ~DegreeTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;
};

class RadianTypeConverter : public AngleTypeConverter
{
  public:
    RadianTypeConverter(int);
    
  protected:
    virtual ~RadianTypeConverter();   // see UnitTypeConverter::destruct

    virtual UnitTypeConverter* v_makeCopy(int) const;
};



//
// An ExprTypeConverter is an shared memory array of UnitTypeConverters
//
class ExprTypeConverter : public UnitTypeConverterArray {
  public:
    ~ExprTypeConverter();
    
    ExprTypeConverter();
    
    ExprTypeConverter(const ExprTypeConverter &array);


    int operator==(const ExprTypeConverter&) const;
    int operator!=(const ExprTypeConverter &e) const { return !operator==(e); };

    int getNumConverters() const {return numConverters; }
    
    boolean isPrimitive() const { return primitive; }
    
    double convertValueToInternal(double) const;
    double convertValueToExternal(double) const;

    void convertTypeToInternal(ExprType&) const;

    const char* GetMethodInputValueConvFnName() const;
    ExprValueConversionFn GetMethodInputValueConvFn() const;
    const char* GetMethodOutputValueConvFnName() const;
    ExprValueConversionFn GetMethodOutputValueConvFn() const;

    const char* printUnit(signed char unit_exp[MAX_NO_OF_EXPONENTS]) const;

    static void Initialize();
    static boolean IsPrimitive(const signed char unit_exp[MAX_NO_OF_EXPONENTS]);
    static ExprTypeConverter*
              MakeConverter(const signed char unit_exp[MAX_NO_OF_EXPONENTS]);
    static ExprTypeConverter* CombineAndConvert(ExprType&, const ExprTypeConverter*,
                                                const ExprTypeConverter*);

  private:
    // Shm1D array has only its total allocated length so just to be sure
    // store the actual number of converters that we make.
    int numConverters;

    boolean primitive;

    // The given unit converter is added to the ExprTypeConverter's list.
    // Note that this function will make an ExprTypeConverter if the arg is null.
    static void Append(ExprTypeConverter *&, UnitTypeConverter*);
};


#endif

