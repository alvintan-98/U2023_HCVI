
//
// HsioLevelInteraction.cxx
// Kurt R. Bunce
// July 12, 2010
// 
// Code to verify combinatins of different values for Vih and Vswing
// in the Hsio Levels System
// 
#include "HsioLevelInteraction.hxx"
#include <etic/EVe_SerdesLevels.hxx>

#define VIH_LOW     100e-3
#define VIH_HIGH    1.5
#define V_STEP      ((VIH_HIGH - VIH_LOW) / 5)
#define VIL_LOW     0

DcvStatus HsioLevelInteraction::Test(void)
{
    tr_float_t vih, vil, buf[MAX_HSIO_SYS_LANE_QTY];
    DlogIdCounter idc (10, 10);

    for (vih = VIH_LOW; vih < VIH_HIGH; vih += V_STEP)
        for (vil = VIL_LOW; vil < vih; vil += V_STEP)
        {
            std::ostringstream os;

            os.precision(2);
            os << "Vih = " << vih << " Vil = " << vil;
            idc.StepTitle(os.str().c_str());
            serdes_levels
                (	
                m_pgid.DlogGroup(), // pin_def,
                vil,                // vil,
                vih,                // vih,
                TR_NO_FLOAT,        // vob           ,
                TR_NO_FLOAT,        // vcom,
                TR_NO_FLOAT,        // emphasis,
                TR_NO_FLOAT,        // vod,
                TR_NO_FLOAT,        // vref,
                TR_NO_FLOAT         // equalization,
                );           
            SetTxMode (txOobDis);
            tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x3 << 18, 0);
            DlogPpmuVoltage("Txp high voltage", wireTxp, buf, idc.Inc(), vih, LimVswWrHi);
            DlogPpmuVoltage("Txn low voltage",  wireTxn, buf, idc.Inc(), vil, vih - vil, LimVswWrLo);

            tr_write_int(STXDPCTL, m_pgid.DlogGroup(), 0x2 << 18, 0);
            DlogPpmuVoltage("Txp low voltage",  wireTxp, buf, idc.Inc(), vil, vih - vil, LimVswWrLo);
            DlogPpmuVoltage("Txn high voltage", wireTxn, buf, idc.Inc(), vih, LimVswWrHi);
        } 
    return DcvResultConverter().result();
}
HsioLevelInteraction::HsioLevelInteraction (dcvTaskSetup &set)
: HsioLevelUtility (set, "Level Interaction")
{
}
HsioLevelInteraction::~HsioLevelInteraction (void)
{
}
void HsioLevelInteraction::setup (void)
{
    UtilitySetup(900e-3);
    DriveSetup ();
}
