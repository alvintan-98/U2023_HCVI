/* *****************************************************************************

    File: HsioCtrl.cpp

    Created: cjones

    Purpose: support routines for hsio.

    History:

   ***************************************************************************** */
#include <HsioCtrl.h>

CHsioCtrl *CHsioCtrl::Instance = NULL;

CHsioCtrl *CHsioCtrl::
GetInstance()
{
    if (Instance == NULL) {
        Instance = new CHsioCtrl();
        Instance->Initialize();
    }
    return Instance;
}

// ---------------------------------------------------------------------------

CHsioCtrl::CHsioCtrl () :
    StateMachine (),
    JitterState (),
    serdesPinMode (),
    serdesCurrentPpmu (),
    serdesConnect (),
    serdesVoltagePpmu (),
    serdesLevels (),
    DelayMgr (NULL)
{
} // CHsioCtrl::CHsioCtrl ()

void CHsioCtrl::Initialize ()
{
    serdesLevels.Initialize ();
    serdesConnect.Initialize ();
    StateMachine.Initialize ();
    serdesPinMode.Initialize ();
    JitterState.Initialize ();
    serdesCurrentPpmu.Initialize();
    serdesVoltagePpmu.Initialize();
    DelayMgr = UTL_DELAY_MANAGER::GetDelayManager();
}

// ---------------------------------------------------------------------------

int CHsioCtrl::
PpmuMakeMeasurement(const utl_IPinML& iPins, int pinIndex, int iAverage, bool bParallel, double del_val, bool isVoltMeas)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "PpmuMakeMeasurement pinIndex=%d", pinIndex);

    int HSIO_PMU_CFG_SETUP = 0x0;
    int HSIO_MON_DFT_SETUP = 0x0;
    int HSIO_MON_MEA_SETUP = 0x0;
    int HSIO_MUX_LOW = 0x0;
    int HSIO_MEAS_SETLE = HSIO_VOLT_MEA_SET;

    if (isVoltMeas) {
        HSIO_PMU_CFG_SETUP = HSIO_VOLT_MEA_CFG; // Sense enable, MV
        HSIO_MON_DFT_SETUP = HSIO_VOLT_DFT_GND;
        HSIO_MON_MEA_SETUP = HSIO_VOLT_MEA_GND;
        HSIO_MUX_LOW = 0x2; // DZ setup
        HSIO_MEAS_SETLE = HSIO_VOLT_MEA_SET;

    }
    else {
        HSIO_PMU_CFG_SETUP = HSIO_CURR_MEA_CFG; // Sense enable, MI
        HSIO_MON_DFT_SETUP = HSIO_CURR_DFT_GND;
        HSIO_MON_MEA_SETUP = HSIO_CURR_MEA_GND;
        HSIO_MUX_LOW = 0x4; // NEG_CAL_HIS
        HSIO_MEAS_SETLE = HSIO_CURR_MEA_SET;
    }

    evReg.Write(CBALL, 0x0, 0x3);
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w CBALL.0 0x%08x", 0x3);
    evReg.Write(BPMUMON, 0x0, HSIO_MON_DFT_SETUP);
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUMON.0 0x%08x", HSIO_MON_DFT_SETUP);
    evReg.Write(BADCMUXHI, 0x0, 0x4); // PMU_MON set
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w BADCMUXHI.0 0x%08x", 0x4);
    evReg.Write(BADCMUXLO, 0x0, HSIO_MUX_LOW);
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w BADCMUXLO.0 0x%08x", HSIO_MUX_LOW);
    evReg.Write(BADCMST, 0x0, HSIO_MEAS_SETLE);
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w BADCMST.0 0x%08x", HSIO_MEAS_SETLE);
    evReg.Write(CBALL, 0x0, 0x2);
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_24, 0, "w CBALL.0 0x%08x", 0x2);

    HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PMU_CFG_SETUP, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        if (StateMachine.HSIOVComActState(HsioChanIter.GetInstance())) {
            // Internal Vsense
            evReg.Write(BPMUCFG, tChan, HSIO_PPMUCFG_SENSE_LOCAL);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_PPMUCFG_SENSE_LOCAL);
            evReg.Write(BPMUCHDIAG, tChan, HSIO_CHDIAG_SENSE_LOCAL);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCHDIAG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_CHDIAG_SENSE_LOCAL);
        }
    }

    if ((iAverage == TR_NO_INT) || (iAverage == 0))
        iAverage = 1;

    iAverage--; // 0 base register

    if (iAverage > HSIO_MAX_MEASURE_SAMPLE)
        iAverage = HSIO_MAX_MEASURE_SAMPLE;

    if (bParallel) {
// TODO -- address this iterator issue.
// SerdesADCIterator will need to be modified or reviewed
        SerdesADCIterator adcIter(iPins);

        for (adcIter.Start(); !adcIter.Done(); adcIter.Next()) {
            int hsio_tChan(adcIter.GetCurTCh());
            PPmuNotBusy(hsio_tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DAC_BUSY); // check all the busy bit
        }

        // Select test channels and enable channel selection by hardware control
        for (adcIter.Start(); !adcIter.Done(); adcIter.Next()) {
            int hsio_tChan(adcIter.GetCurTCh());
            evReg.Write(BCHSEL, hsio_tChan, adcIter.GetCurBuf());
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BCHSEL.%d 0x%08x", hsio_tChan, adcIter.GetCurBuf());
            evReg.Write(BCHCTL, hsio_tChan, 0x3);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BCHCTL.%d 0x%08x", hsio_tChan, 0x3);
        }

        // trigger ADC measurements. iAverage contains # of converstions to average. zero specifies single converstion
        // meas data will be readback by calling routine.
        for (adcIter.Start(); !adcIter.Done(); adcIter.Next()) {
            int hsio_tChan(adcIter.GetCurTCh());
            evReg.Write(BPMUADC, hsio_tChan, iAverage);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUADC.%d 0x%08x", hsio_tChan, iAverage);
       }

        // de-select hardware control of the test channels
        for (adcIter.Start(); !adcIter.Done(); adcIter.Next()) {
            int hsio_tChan(adcIter.GetCurTCh());
            PPmuNotBusy(hsio_tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_ADC_BUSY);
            evReg.Write(BCHCTL, hsio_tChan, 0x2);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BCHCTL.%d 0x%08x", hsio_tChan, 0x2);
       }

    }
    else {
        int tChan = NO_MORE_RESOURCES;
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            PPmuNotBusy(tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DAC_BUSY); // check all the busy bit
        }

        HsioIterator HsioChanIter2(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        while ((tChan = HsioChanIter2.Next()) != NO_MORE_RESOURCES) {
            int tOffset = HsioChanIter2.GetInstance() % HSIO_NUM_RESOURCE_PER_INSTRUMENT;
            int buf = 0x1 << tOffset;

            evReg.Write(BPMUMON, tChan, HSIO_MON_MEA_SETUP);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUMON.%d 0x%08x", HsioChanIter2.GetInstance(), HSIO_MON_MEA_SETUP);
            evReg.Write(BCHSEL, tChan, buf);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BCHSEL.%d 0x%08x", HsioChanIter2.GetInstance(), buf);

            PPmuNotBusy(tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ADC_BUSY | HSIO_ANY_BUSY);

            evReg.Write(BPMUADC, tChan, iAverage);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUADC.%d 0x%08x", HsioChanIter2.GetInstance(), iAverage);
            PPmuNotBusy(tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ADC_BUSY | HSIO_ANY_BUSY);

            evReg.Write(BPMUMON, tChan, HSIO_MON_DFT_SETUP); // disconnect EXT_SENSE
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUMON.%d 0x%08x", HsioChanIter2.GetInstance(), HSIO_MON_DFT_SETUP);
        }

    }

    return 0;
}


void
CHsioCtrl::RestoreFromVoltMeterMode(const utl_IPinML& iPins, int pinIndex)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "RestoreFromVoltMeterMode pinIndex=%d", pinIndex);

    // restore back from volmeter mode
    PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY);
    int reg_val = 0x0;

    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        reg_val = evReg.Read(BPMUCFG, tChan);
        if (!(reg_val & 0x40)) {
            evReg.Write(BPMUCFG, tChan, 0xC0);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", HsioChanIter.GetInstance(), 0xC0);
        }
    }

    StateMachine.SetHSIOHiZState(iPins, pinIndex, false);

}


int
CHsioCtrl::GetBFaultRegStatus(const utl_IPinML& iPins, int pinIndex)
{
    PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY);
    return (HsioRead(BFAULT, iPins, pinIndex, HsioIterator::hsio_resource_grp_32));
}


// Help: Needs to be looked at CJ
bool CHsioCtrl::
PPmuNotBusy(int tChan, int busyMask)
{
    for (int zz = 0; zz < 60000; zz++) { //max 11 sec for max 32K averages
        bool Done = true;
        int tempVal = evReg.Read(BPEST, tChan);
        TR_DEBUG2(EV_HSIO_DEBUG, BIT_0, 0, "BPEST = %x, busyMask= %x ", tempVal, busyMask);

        if (tempVal & busyMask) {
            Done = false;
        }
        if (Done)
            return true;
        sched_yield();
    }
    return false;
}

// Help: Needs to be looked at CJ
bool
CHsioCtrl::PPmuNotBusy(const utl_IPinML& iPins, int pinIndex, int busyMask)
{
    for (int zz = 0; zz < 60000; zz++) { //max 11 sec for max 32K averages
        bool Done = true;

        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_32, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while( (tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES ) {
            int tempVal = evReg.Read(BPEST, tChan);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_0, 0, "BPEST = %x, busyMask= %x ", tempVal, busyMask);
            if (tempVal & busyMask) {
                Done = false;
            }
        }

        if (Done)
            return true;
    }
    return false;
}

ev_hsio_vcom_mode
CHsioCtrl::GetVcomMode(const utl_IPinML& iPins, int pinIndex)
{
    ev_hsio_vcom_mode rtn_vcom = EV_VCOM_MODE_LAST;
    ev_hsio_vcom_mode curr_mode;
    int ii = 0;

    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        curr_mode = StateMachine.GetHSIOVComMode(HsioChanIter.GetInstance());
        if (ii == 0)
            rtn_vcom = curr_mode;
        else {
            if (curr_mode != rtn_vcom) {
                rtn_vcom = EV_VCOM_MODE_LAST;
                break;
            }
        }
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "GetVcomMode pinIndex=%d rtn_vcom=%d", pinIndex, rtn_vcom);

    return rtn_vcom;
}

void
CHsioCtrl::HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, unsigned int value,
                        HsioIterator::hsio_iterator_filter hsioFilter, const char * traceStr)
{
    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        evReg.Write(reg_name, tChan, value);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, traceStr, HsioChanIter.GetInstance(), value);
    }
}

void
CHsioCtrl::HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, IntM1D& multiValue, HsioIterator::hsio_iterator_filter hsioFilter, const char * traceStr)
{
    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        int iValue = multiValue[siteIndex][pinSRec->GetPinIndex()];
        evReg.Write( reg_name, tChan, iValue);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, traceStr, HsioChanIter.GetInstance(), iValue);
     }

}

void
CHsioCtrl::HsioWrite(reg_names reg_name, int tChan, unsigned int value, const char * traceStr)
{
    evReg.Write (reg_name, tChan, value);
    TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, traceStr, tChan, value);
}

void
CHsioCtrl::HsioWrite(reg_names reg_name, int tChan, double fValue, const char * traceStr)
{
    int intValue = reg_info[reg_name].write_cal(reg_name, tChan, fValue, 0);
    evReg.Write (reg_name, tChan, intValue);
    TR_DEBUG3(EV_HSIO_DEBUG ,BIT_24, 0, traceStr, tChan, fValue, intValue);
}

void
CHsioCtrl::HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, double fValue,
                        HsioIterator::hsio_iterator_filter hsioFilter, const char * traceStr)
{
    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        HsioWrite(reg_name, tChan, fValue, "#   ...... (resource)%d float(%f)ToInt0x(%8x)");
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, traceStr, HsioChanIter.GetInstance(), fValue);
    }
}

void
CHsioCtrl::HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue,
          HsioIterator::hsio_iterator_filter hsioFilter, const char * traceStr)
{
    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);
    double fValue;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        fValue = multiValue[HsioChanIter.GetSite()][pinSRec->GetPinIndex()];
        HsioWrite(reg_name, tChan, fValue, " ");
        TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, traceStr, HsioChanIter.GetInstance(), fValue);
    }
}

void
CHsioCtrl::HsioRead(reg_names reg_name, const PinML &pins, IntM1D &retVal)
{
    const utl_IPinML iPins = UTL_GetInternalPinML(pins);
    HsioRead(reg_name, iPins, -1, retVal);
}

void
CHsioCtrl::HsioRead(reg_names reg_name, const PinML &pins, FloatM1D &retVal)
{
    const utl_IPinML iPins = UTL_GetInternalPinML(pins);
    HsioRead(reg_name, iPins, -1, retVal);
}

void
CHsioCtrl::HsioRead(reg_names reg_name, int tChan, double &retVal)
{
    int binaryValue = evReg.Read ( reg_name, tChan) & ~reg_info[reg_name].extend_bits;
    if (binaryValue & reg_info[reg_name].sign_bit) {
        binaryValue |= reg_info[reg_name].extend_bits;
    }
    retVal = reg_info[reg_name].read_cal(reg_name, tChan, binaryValue, 0);
}

// read back expected common value between all pin resources.
void
CHsioCtrl::HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, HsioIterator::hsio_iterator_filter hsioFilter)
{
    int tChan = NO_MORE_RESOURCES;
    int binaryValue = 0;
     HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        binaryValue = evReg.Read ( reg_name, tChan) & ~reg_info[reg_name].extend_bits;
        if (binaryValue & reg_info[reg_name].sign_bit) {
            binaryValue |= reg_info[reg_name].extend_bits;
        }
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        multiValue[siteIndex][pinSRec->GetPinIndex()] = reg_info[reg_name].read_cal(reg_name, tChan, binaryValue, 0);
     }

}

void
CHsioCtrl::HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, IntM1D& multiValue, HsioIterator::hsio_iterator_filter hsioFilter)
{
    int tChan = NO_MORE_RESOURCES;
    int binaryValue = 0;
     HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        binaryValue = evReg.Read ( reg_name, tChan);
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        multiValue[siteIndex][pinSRec->GetPinIndex()] = binaryValue;
     }

}

void
CHsioCtrl::HsioRead(reg_names reg_name, int tChan, unsigned int &retVal)
{
        retVal = evReg.Read ( reg_name, tChan);
}

int
CHsioCtrl::HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, HsioIterator::hsio_iterator_filter hsioFilter)
{
    int tChan = NO_MORE_RESOURCES;
    int value = TR_NO_INT;
    int firstVal = TR_NO_INT;
    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);

    int ii = 0;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        value = evReg.Read(reg_name, tChan);
        if (ii == 0)
            firstVal = value;
        else {
            if (firstVal != value) {
                value = TR_MULTI_INT;
                return value;
            }
        }
        ii++;
    }
    return value;
}


void
CHsioCtrl::HsioReadWithRange(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, int range,
                                HsioIterator::hsio_iterator_filter hsioFilter)
{
    int binaryValue = 0;
    int tChan = NO_MORE_RESOURCES;

    HsioIterator HsioChanIter(iPins, hsioFilter, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        binaryValue = evReg.Read(reg_name, tChan) & ~reg_info[reg_name].extend_bits;
        if (binaryValue & reg_info[reg_name].sign_bit) {
            binaryValue |= reg_info[reg_name].extend_bits;
        }
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        multiValue[siteIndex][pinSRec->GetPinIndex()] = reg_info[reg_name].read_cal(reg_name, tChan, binaryValue, range);
        RTTS_TRACE2(TR_READ_F,"     evRead [double]  channel = %d value = %g", tChan, multiValue[siteIndex][pinSRec->GetPinIndex()]);
    }
}


SerdesADCBuff::SerdesADCBuff() :
    buff(0), cnt(0)
{

}

SerdesADCBuff::SerdesADCBuff(int iBuff, int iCnt) :
    buff(iBuff), cnt(iCnt)
{

}

SerdesADCBuff::SerdesADCBuff(const SerdesADCBuff &src)
{
    buff = src.buff;
    cnt = src.cnt;
}

SerdesADCIterator::SerdesADCIterator(const utl_IPinML& iPins)
{
    m_CurPosition = 0;
    m_MaxPosition = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    m_ADCBuff = new SerdesADCBuff[ m_MaxPosition ];
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int tIdx = HsioChanIter.GetInstance() / HSIO_NUM_RESOURCE_PER_INSTRUMENT;
        int tOffset = HsioChanIter.GetInstance() % HSIO_NUM_RESOURCE_PER_INSTRUMENT;
        m_ADCBuff[tIdx].buff |= BIT0 << tOffset;
        m_ADCBuff[tIdx].cnt++;
    }

    int ii = 0;
    for (ii = m_MaxPosition - 1; ii >= 0; ii--) {
        if (m_ADCBuff[ii].cnt != 0) {
            m_MaxPosition = ii + 1;
            break;
        }
    }
}

SerdesADCIterator::~SerdesADCIterator()
{
    if( m_ADCBuff != NULL ) {
        delete []m_ADCBuff;
        m_ADCBuff = NULL;
    }
}

void
SerdesADCIterator::Start()
{
    int ii = 0;
    for (ii = 0; ii < m_MaxPosition; ii++) {
        if (m_ADCBuff[ii].cnt != 0) {
            m_CurPosition = ii;
            break;
        }
    }
}

void
SerdesADCIterator::Next()
{
    int ii = 0;
    m_CurPosition++;
    for (ii = m_CurPosition; ii < m_MaxPosition; ii++) {
        if (m_ADCBuff[ii].cnt != 0) {
            break;
        }
    }
    m_CurPosition = ii;
}

bool
SerdesADCIterator::Done()
{
    return ((bool) (m_CurPosition >= m_MaxPosition));
}

int
SerdesADCIterator::GetCurTCh() {
//old code: need correction:    return (HSIOSupport::ConvertResourceToBoardIndex(m_CurPosition,true));
    return (m_CurPosition * HSIO_NUM_RESOURCE_PER_INSTRUMENT);
}

