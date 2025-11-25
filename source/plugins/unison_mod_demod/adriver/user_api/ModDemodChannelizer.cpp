///////////////////////////////////////////////////////////////////
// Name:          ModDemodChannelizer.cpp
// Purpose:       RF Channelization
// Author:        James Kondel
// Copyright:     (c) LTXC 2015
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 3, 2015   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodChannelizer.h"
#include "FftwImpl.h"
#include "Unison.h"
#include "channelizer.h"
#include "stdio.h"


namespace UTL {
    namespace APPS {

typedef struct
{
    RfChannelizer *channelizer;
    double *       timeDomain;
    int            numSamples;
} channelizationCalcDataStruct;

void *do_channelization(void *the_data)
{
    channelizationCalcDataStruct *data = (channelizationCalcDataStruct *)the_data;
    data->channelizer->Channelize(data->timeDomain, data->numSamples);
    return (NULL);
}

Channelizer::Channelizer(const FloatS &sampleRate, const BoolS &isComplex, const FloatS &startFreq,
                         const IntS &samplingRatio)
    : m_pluginAccess(false)
{
    m_carrierId = 0;

    m_SampleRate          = sampleRate;
    m_isComplex           = isComplex;
    m_StartFreq           = startFreq;
    m_SamplingRatio       = samplingRatio;
    m_effectiveSampleRate = m_SampleRate;
}
Channelizer::Channelizer(const Channelizer &that)
{
    // printf("Channelizer::Channelizer(const Channelizer& that)\n");
    *this = that;
}
Channelizer &Channelizer::operator=(const Channelizer &that)
{
    // printf("Channelizer& Channelizer::operator=(const Channelizer& that)\n");
    Cleanup();

    m_channelMap          = that.m_channelMap;
    m_channelIdMap        = that.m_channelIdMap;
    m_sites               = that.m_sites;
    m_carrierId           = that.m_carrierId;
    m_SampleRate          = that.m_SampleRate;
    m_StartFreq           = that.m_StartFreq;
    m_SamplingRatio       = that.m_SamplingRatio;
    m_isComplex           = that.m_isComplex;
    m_effectiveSampleRate = that.m_effectiveSampleRate;

    m_channelizers.reserve(that.m_channelizers.size());
    for (int i = 0; i < that.m_channelizers.size(); i++)
    {
        // printf("New channelizer\n");
        // printf("  old spectrum size = %i\n",
        // that.m_channelizers[i]->GetTotalSpectrumSize());
        m_channelizers.push_back(new RfChannelizer((*that.m_channelizers[i])));

        // printf("  New spectrum size = %i\n",m_channelizers[i] ->
        // GetTotalSpectrumSize());
    }

    return *this;
}
Channelizer::~Channelizer() { Cleanup(); }
void Channelizer::Cleanup()
{

    CleanupChannelizers();
    m_channelMap.clear();
    m_carrierId = 0;

    m_channelIdMap.clear();
}
void Channelizer::CleanupChannelizers()
{
    for (int i = 0; i < m_channelizers.size(); i++)
    {
        delete m_channelizers[i];
    }
    m_channelizers.clear();
}
IntS Channelizer::AddChannel(const FloatS &centerFrequency, const FloatS &channelBandwidth, const FloatS &sampleRate)
{

    ChannelParameters params;
    params.centerFrequency  = centerFrequency;
    params.channelBandwidth = channelBandwidth;
    params.sampleRate       = sampleRate;

    m_channelMap.insert(std::pair<IntS, ChannelParameters>(m_carrierId, params));
    ++m_carrierId;
    return (m_carrierId - 1);
}
void Channelizer::RemoveChannel(const IntS &ChannelID)
{

    if (!m_channelMap.count(ChannelID))
    {
        fprintf(stderr, "Channelizer::RemoveChannel-> Invalid channel ID!\n");
        return;
    }

    std::map<IntS, ChannelParameters>::iterator iter = m_channelMap.find(ChannelID);
    m_channelMap.erase(iter);
}
void Channelizer::PrintChannels()
{
    printf("\nChannelizer::PrintChannels()\n");
    for (std::map<IntS, ChannelParameters>::iterator it = m_channelMap.begin(); it != m_channelMap.end(); ++it)
    {
        printf("------------------------\n");
        printf("Channel ID: ");
        it->first.Print();
        printf("------------------------\n");
        printf("Center Frequency: ");
        it->second.centerFrequency.Print();
        printf("Channel Bandwidth: ");
        it->second.channelBandwidth.Print();
        printf("Sample Rate: ");
        it->second.sampleRate.Print();
    }
}
void Channelizer::EnableErrorChecking(const BoolS &enable) {}
void Channelizer::Channelize(FloatM1D &timeDomain)
{

    int NumSites = ActiveSites.GetNumSites();

    //  std::vector<RfChannelizer> channelizers;
    //  channelizers.reserve(NumSites);

    CleanupChannelizers();
    m_channelizers.reserve(NumSites);

    SiteIter                                    siterator;
    int                                         sitecount;
    std::map<IntS, ChannelParameters>::iterator it;
    double *                                    timeDomainPointer, *not_needed;
    int                                         sizearray = 0;
    int                                         numSamples;
    m_channelIdMap.clear();
    m_sites.clear();

    std::vector<pthread_t>                    demod_thread(NumSites);
    std::vector<pthread_attr_t>               demod_thread_attrib(NumSites);
    std::vector<channelizationCalcDataStruct> calcdata(NumSites);

    std::vector<wFft> leFfts;
    leFfts.reserve(NumSites);

    for (int i = 0; i < NumSites; i++)
    {
        wFft xFft;
        leFfts.push_back(xFft);
    }

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        m_sites.insert(siterator.GetValue());
        // channelizers.push_back(RfChannelizer(m_SampleRate,
        // m_isComplex,m_StartFreq, m_SamplingRatio	));
        m_channelizers.push_back(
            new RfChannelizer(m_SampleRate, m_isComplex, m_StartFreq, &leFfts[sitecount], m_SamplingRatio));
        int id = 0;
        for (it = m_channelMap.begin(); it != m_channelMap.end(); ++it)
        {

            //  printf("Channel FS = %f\n", it->second.sampleRate.GetScalarValue());
            int chid = m_channelizers[sitecount]->AddComponentCarrier(
                it->second.centerFrequency, it->second.channelBandwidth, it->second.sampleRate);

            m_channelIdMap[id] = chid;
            id++;
        }

        sizearray = timeDomain[*siterator].GetSize();
        if (sizearray)
        {
            timeDomain[*siterator].GetPointers(timeDomainPointer, not_needed);
        }
        numSamples = sizearray;
        if (m_isComplex)
            numSamples /= 2;

        int return_codez;

        calcdata[sitecount].channelizer = m_channelizers[sitecount];
        calcdata[sitecount].timeDomain  = timeDomainPointer;
        calcdata[sitecount].numSamples  = numSamples;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_channelization,
                                          &calcdata[sitecount]);
        }
        else
        {
            m_channelizers[sitecount]->Channelize(timeDomainPointer, numSamples);
        }
    }

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        m_effectiveSampleRate =
            m_channelizers[sitecount]->GetEffectiveSampleRate(); // going to be the same for all sites
    }
}

void Channelizer::RetrieveTotalSpectrum(FloatM1D &spectrum)
{

    SiteIter siterator;
    int      sitecount;
    int      maxSize = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (m_sites.count(siterator.GetValue()) != 0)
        {

            // printf("IN HERE\n");
            if (m_channelizers[sitecount]->GetTotalSpectrumSize() > maxSize)
                maxSize = m_channelizers[sitecount]->GetTotalSpectrumSize();
        }
        else
        {
            fprintf(stderr,
                    "Channelizer::RetrieveTotalSpectrum->Warning Site %i was "
                    "not in the set of sites enabled when Channelize was "
                    "executed\n",
                    (int)siterator.GetValue());
            fprintf(stderr, "   This usually means that additional sites have been "
                            "enabled after execution of Channelizer::Channelize.\n");
        }
    }
    // printf("RetrieveTotalSpectrum size = %i\n", maxSize);
    spectrum.Resize(maxSize);
    double *data, *nc;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        spectrum[*siterator].GetPointers(data, nc);
        int     size;
        double *specData = m_channelizers[sitecount]->GetTotalSpectrumPtr(size);
        for (int i = 0; i < size; ++i)
        {
            data[i] = specData[i];
        }
    }
}
void Channelizer::RetrieveTotalSpectrum(RfPowerSpectrum &spec)
{

    FloatM1D totalSpec;

    RetrieveTotalSpectrum(totalSpec);

    FloatM1D powerSpec(totalSpec.GetSize() / 2);

    // printf("total spec size = %i\n", totalSpec.GetSize());

    VP.Mgsq(totalSpec, 1, powerSpec, 0, powerSpec.GetSize());

    spec.CreateFromCplxPowerSpectrum(powerSpec, m_effectiveSampleRate / powerSpec.GetSize(), m_StartFreq);
}
RfPowerSpectrum Channelizer::GetTotalPowerSpectrum()
{
    RfPowerSpectrum spec;
    FloatM1D        totalSpec;

    RetrieveTotalSpectrum(totalSpec);

    FloatM1D powerSpec(totalSpec.GetSize() / 2);

    // printf("total spec size = %i\n", totalSpec.GetSize());

    VP.Mgsq(totalSpec, 1, powerSpec, 0, powerSpec.GetSize());

    spec.CreateFromCplxPowerSpectrum(powerSpec, m_effectiveSampleRate / powerSpec.GetSize(), m_StartFreq);

    return (spec);
}

void Channelizer::RetrieveTimeDomain(const IntS &ChannelID, FloatM1D &timeDomain)
{
    // TIME.StartTimer();
    if (!m_channelIdMap.count(ChannelID))
    {
        fprintf(stderr, "Channelizer::RetrieveTimeDomain-> Invalid ChannelID: ");
        ChannelID.Print();
        return;
    }

    SiteIter siterator;
    double * data;

    double *svData, *nc;
    int     numSamples = 0;
    int     sitecount;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (m_sites.count(siterator.GetValue()) != 0)
        {
            data = m_channelizers[sitecount]->GetChannelTimeDomainPtr(m_channelIdMap[ChannelID], numSamples);
            if (timeDomain.GetSize() < numSamples * 2)
                timeDomain.Resize(numSamples * 2);

            timeDomain[*siterator].GetPointers(svData, nc);
            // std::copy(data, data+numSamples*2, svData);
            for (int i = 0; i < numSamples * 2; i++)
            {
                svData[i] = data[i];
            }
        }
        else
        {
            fprintf(stderr,
                    "Channelizer::RetrieveTimeDomain->Warning Site %i was "
                    "not in the set of sites enabled when Channelize was "
                    "executed\n",
                    (int)siterator.GetValue());
            fprintf(stderr, "   This usually means that additional sites have been "
                            "enabled after execution of Channelizer::Channelize.\n");
        }
    }
    //  TIME.StopTimer().Print();printf("Copy tuyme\n");
}

    }; // namespace APPS
};     // namespace UTL         
