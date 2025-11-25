#ifndef HSIO_JITTER_H
#define HSIO_JITTER_H

#include <UnisonDriver.h>

// ---------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// I.  Structure Properties
//
//-------------------------------------------------------------------------------
// II. Individual Properties
//
// HSIO_PR_JITTER_AMPLITUDE()
class HSIO_PR_JITTER_AMPLITUDE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PR_JITTER_AMPLITUDE (int maxResourcesPerModule);
    bool Validate (const utl_IPinML& pins, const FloatM1D& Amplitude) const;
    void GetConstraints (double& min, double& max) const;
    void GetConstraints (int hwtype, double& min, double& max) const;
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    void Write (const utl_IPinML& pins, const FloatM1D& Amplitude);
private:
    int m_MaxSdPerSystem;
};

//-------------------------------------------------------------------------------
// HSIO_PR_JITTER_FREQUENCY()
class HSIO_PR_JITTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D {
public:
    HSIO_PR_JITTER_FREQUENCY (int maxResourcesPerModule);
    bool Validate (const utl_IPinML& pins, const FloatM1D& Frequency) const;
    void GetConstraints (double& min, double& max) const;
    void GetConstraints (int hwtype, double& min, double& max) const;
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    void Write (const utl_IPinML& pins, const FloatM1D& Frequency);
private:
    int m_MaxSdPerSystem;
};

//-------------------------------------------------------------------------------
// HSIO_PR_JITTER_WAVEFORM()
class HSIO_PR_JITTER_WAVEFORM: public UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_WF_TYPE> {
public:
    HSIO_PR_JITTER_WAVEFORM (int maxResourcesPerModule);
    bool Validate (const utl_IPinML& pins, const SerdesJitterWFTypeM1D& wfType) const;
    void Write (const utl_IPinML& pins, const SerdesJitterWFTypeM1D& wfType);
private:
    int m_MaxSdPerSystem;
};

//-------------------------------------------------------------------------------
// ---------------------------------------------------------------------------


#endif // #ifndef HSIO_JITTER_H
