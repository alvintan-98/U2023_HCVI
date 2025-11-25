/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Waveform properties)              *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"
//lint -esym(1712, VIS72_VI_WAVEFORM_LOAD)
//lint -esym(1712, VIS72_VI_WAVEFORM_PREPARE)
//lint -esym(1712, VIS72_VI_WAVEFORM_START)
//lint -esym(1712, VIS72_VI_WAVEFORM_DELETE)
//lint -esym(1712, VIS72_VI_WAVEFORM_SETUP_READ)
//lint -esym(1712, VIS72_VI_WAVEFORM_SAMPLES)
//lint -esym(1712, VIS72_VI_WAVEFORM_RANGE)
//lint -esym(1712, VIS72_VI_WAVEFORM_SAMPLE_RATE)
//lint -esym(1712, VIS72_VI_WAVEFORM_LOOP_COUNT)
//lint -esym(1712, VIS72_VI_WAVEFORM_STOP)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// forward declaration
class VIS72_VI_ADMIN;
class VIS72_VI_PR_NUM_SLAVES;
class VIS72_VI_FORCE_TYPE;
class VIS72_VI_MEASURE_TYPE;
class VIS72_VI_VFORCE_RANGE;
class VIS72_VI_IFORCE_RANGE;
class VIS72_VI_HS_CONNECT_MODE;
class VIS72_VI_VFORCE;
class VIS72_VI_WAVEFORM_SAMPLE_RATE;
class VIS72_VI_WAVEFORM_START_POS;

// Waveform Structured properties
class VIS72_VI_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool checkWaveformDataAgainstRange(const utl_IPinML& pins, UTL_VI_WAVEFORM_LOAD_STRUCT const & st, FloatM& rangeMax, FloatM& rangeMin, IntM1D numSlaves) const;
    bool checkMinMax(const utl_IPinML& pins, VI_FORCE_TYPE forceType, double value1, double value2, unsigned int gangMultiplier=1) const;
    void getWaveformSamples( UTL_VI_WAVEFORM_LOAD_STRUCT const & st, UnsignedM & samplesM) const;
    void setLoadWaveform(
        const utl_IPinML& pins,
        std::string const & waveformName,
        double const actualForceRange,
        double const waveformRange,
        std::vector<double> const & sampleData,
        VI_FORCE_TYPE forceType,
        unsigned int gangMultiplier);
    void setLoadWaveform(
        const  utl_PinSRec& pin,
        std::string const & waveformName,
        double const actualForceRange,
        double const waveformRange,
        std::vector<double> const & sampleData,
        VI_FORCE_TYPE forceType,
        unsigned int gangMultiplier);
    void setPropertiesAndCriteria(UTL_PROPERTY*           prForceMode, 
                                  VIS72_VI_PR_NUM_SLAVES* prNumSlaves, 
                                  VIS72_VI_FORCE_TYPE*    prForceType, 
                                  VIS72_VI_MEASURE_TYPE*  prMeasureType,
                                  VIS72_VI_VFORCE_RANGE*  prVForceRange,
                                  VIS72_VI_IFORCE_RANGE*  prIForceRange);
    UTL_SERIALIZE_CRITERIA m_CriteriaAddress;   //Criteria object
    UTL_SERIALIZE_CRITERIA m_CriteriaData;      //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    // Criteria IDs in the scope of the diag interface class:
    enum CRITERIA_ID_ADDRESS
    {
        CRITERIA_ID_ADDRESS_ALLWAYS
    };
    enum CRITERIA_ID_DATA
    {
        CRITERIA_ID_DATA_FORCE_MODE
    };
private:
    UTL_PROPERTY* PrForceMode;
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
    VIS72_VI_FORCE_TYPE*    PrForceType;
    VIS72_VI_MEASURE_TYPE*  PrMeasureType;
    VIS72_VI_VFORCE_RANGE*  PrVForceRange;
    VIS72_VI_IFORCE_RANGE*  PrIForceRange;

    void initCriteria();
};

class VIS72_VI_WAVEFORM_PREPARE : public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate(utl_IPinML const &pins, int const &value) const;
    virtual void Write(utl_IPinML const &pins, int const &value);
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    void setProperties(VIS72_VI_FORCE_TYPE*             prForceType,
                       VIS72_VI_VFORCE_RANGE*           prVForceRange,
                       VIS72_VI_IFORCE_RANGE*           prIForceRange,
                       VIS72_VI_PR_NUM_SLAVES*          prNumSlaves,
                       VIS72_VI_HS_CONNECT_MODE*        prHSConnectMode,
                       VIS72_VI_WAVEFORM_SAMPLE_RATE*   prWaveformSampleRate,
                       VIS72_VI_WAVEFORM_START_POS*     prWaveformStartPos);
    
private:    
    VIS72_VI_FORCE_TYPE*            PrForceType;
    VIS72_VI_VFORCE_RANGE*          PrVForceRange;
    VIS72_VI_IFORCE_RANGE*          PrIForceRange;
    VIS72_VI_PR_NUM_SLAVES*         PrNumSlaves;
    VIS72_VI_HS_CONNECT_MODE*       PrHSConnectMode;
    VIS72_VI_WAVEFORM_SAMPLE_RATE*  PrWaveformSampleRate;
    VIS72_VI_WAVEFORM_START_POS*    PrWaveformStartPos;

    void setPrepareWaveform(
        const utl_IPinML& pins,
        double const sampleRate,
        unsigned int loopCount,
        unsigned int startAddress,
        unsigned int stopAddress);
    
};

class VIS72_VI_WAVEFORM_START : public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate(utl_IPinML const &pins, int const &value) const;
    virtual void Write (const utl_IPinML& pins, const int& value);
    void setProperties(UTL_PROPERTY* prSourceTrigStatusStart, 
                       UTL_PROPERTY* prSourceTrigStatusStep, 
                       UTL_PROPERTY* prWaveformSampleRate, 
                       UTL_PROPERTY* prWaveformStartPos);
private:
    UTL_SERIALIZE_CRITERIA m_CriteriaWaveformStart; //Criteria object start waveform
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    UTL_PROPERTY*        PrSourceTrigStatusStart;
    UTL_PROPERTY*        PrSourceTrigStatusStep;
    UTL_PROPERTY*        PrWaveformSampleRate;
    UTL_PROPERTY*        PrWaveformStartPos;

    enum CRITERIA_ID_WAVEFORM_START
    {
        CRITERIA_ID_WAVEFORM_START_STATUS_START,    // Status start
        CRITERIA_ID_WAVEFORM_START_STATUS_STEP,     // Status step
        CRITERIA_ID_WAVEFORM_START_SAMPLE_RATE,     // Sample rate
        CRITERIA_ID_WAVEFORM_START_START_POS        // Start position
    };

    void initCriteria();
};

class VIS72_VI_WAVEFORM_DELETE : public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
};

class VIS72_VI_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Waveform Individual properties

class VIS72_VI_WAVEFORM_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_WAVEFORM_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(unsigned int& min, unsigned int& max) const;
};

class VIS72_VI_WAVEFORM_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(FloatM1D& min, FloatM1D& max) const;
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D & min, FloatM1D & max) const;
    void setProperties(VIS72_VI_FORCE_TYPE* prForceType, 
                       VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_FORCE_TYPE*    PrForceType;
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
};

class VIS72_VI_WAVEFORM_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_WAVEFORM_SAMPLE_RATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(double & min, double & max) const;
};

class VIS72_VI_WAVEFORM_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_WAVEFORM_LOOP_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(unsigned int& min, unsigned int& max) const;
};

class VIS72_VI_WAVEFORM_STOP : public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const int& value);
    void setProperties(VIS72_VI_VFORCE* prVForce);
private:
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    VIS72_VI_VFORCE*       PrVForce;
};

class VIS72_VI_WAVEFORM_START_POS: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_WAVEFORM_START_POS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

