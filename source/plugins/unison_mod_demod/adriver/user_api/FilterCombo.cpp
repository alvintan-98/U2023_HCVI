#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {
    
class MeasureFilterCombo::MeasureFilterComboImpl
{
    public:
    FloatS m_digFilterFreq;
    FloatS m_ifFilterFreq;
    FloatS m_rfDiplexerFreq;
    
    DSPFilterTypeS m_digFilterType;
    RFFilterTypeS m_rfFilterType;
    
    
    MeasureFilterComboImpl(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq)
    : m_digFilterFreq(DigFilterFreq), 
        m_ifFilterFreq(IfFilterFreq), 
        m_rfDiplexerFreq(DiplexerFreq), 
        m_digFilterType(DSP_FILTER_LOW_PASS), 
        m_rfFilterType(RF_FILTER_LOW_PASS)
    {};
    
    MeasureFilterComboImpl(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq, const DSPFilterTypeS &digitizerFilterType, const RFFilterTypeS &rfFilterType)
    : m_digFilterFreq(DigFilterFreq), 
        m_ifFilterFreq(IfFilterFreq), 
        m_rfDiplexerFreq(DiplexerFreq), 
        m_digFilterType(digitizerFilterType), 
        m_rfFilterType(rfFilterType)
    {};
    
};

MeasureFilterCombo::~MeasureFilterCombo()
{
}


MeasureFilterCombo::MeasureFilterCombo(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq)
: m_filterCombo(new MeasureFilterComboImpl(DigFilterFreq, IfFilterFreq, DiplexerFreq))
{
}

MeasureFilterCombo::MeasureFilterCombo(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq, const DSPFilterTypeS &digitizerFilterType, const RFFilterTypeS &rfFilterType)
: m_filterCombo(new MeasureFilterComboImpl(DigFilterFreq, IfFilterFreq, DiplexerFreq, digitizerFilterType, rfFilterType))
{
}

FloatS MeasureFilterCombo::DigFilterFreq() const
{
    return m_filterCombo->m_digFilterFreq;
}

FloatS MeasureFilterCombo::IfFilterFreq() const
{
    return m_filterCombo->m_ifFilterFreq;
}

FloatS MeasureFilterCombo::DiplexerFreq() const
{
    return m_filterCombo->m_rfDiplexerFreq;
}

DSPFilterTypeS MeasureFilterCombo::DigFilterType() const
{
    return m_filterCombo->m_digFilterType;
}

RFFilterTypeS MeasureFilterCombo::RfFilterType() const
{
    return m_filterCombo->m_rfFilterType;
}


    }
}