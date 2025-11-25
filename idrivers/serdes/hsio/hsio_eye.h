#ifndef HSIO_EYE_H
#define HSIO_EYE_H

#include <UnisonDriver.h>

// ---------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// I.  Structure Properties
//
// HSIO_PR_EYE_MEASURE_SETUP()
class HSIO_PR_EYE_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_EYE_MEASURE_SETUP ();
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
private:
};
//-------------------------------------------------------------------------------
// HSIO_PR_EYE_MEASURE_READ_RESULT() 
class HSIO_PR_EYE_MEASURE_READ_RESULT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_EYE_MEASURE_READ_RESULT();
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
private:
};


//-------------------------------------------------------------------------------
// II. Individual Properties
//
// HSIO_PR_EYE_MEASURE_TIME()
class HSIO_PR_EYE_MEASURE_TIME: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    HSIO_PR_EYE_MEASURE_TIME ();
    void GetConstraints (double& min, double& max) const;
    void GetConstraints (int hwtype, double& min, double& max) const;
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    void SetCache(const utl_IPinML& pins, const FloatM1D& value);
    FloatS1D  GetCache(const int rsrc);
    void InitializeCache ();
private:
    int maxResource;
    FloatS2D cacheDouble;
    IntS1D   cacheSize;
    FloatS1D cacheReturn;
};

//-------------------------------------------------------------------------------
// HSIO_PR_EYE_MEASURE_LEVEL()
class HSIO_PR_EYE_MEASURE_LEVEL: public UTL_PROPERTY_FLOAT_PM2D {
public:
    HSIO_PR_EYE_MEASURE_LEVEL();
    void GetConstraints (double& min, double& max) const;
    void GetConstraints (int hwtype, double& min, double& max) const;
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    void SetCache(const utl_IPinML& pins, const FloatM1D& value);
    FloatS1D  GetCache(const int rsrc);
    void InitializeCache();
private:
    int maxResource;
    FloatS2D cacheDouble;
    IntS1D   cacheSize;
    FloatS1D cacheReturn;
};

//-------------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_EYE_H
