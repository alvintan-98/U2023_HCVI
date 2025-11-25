//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2011.  All rights reserved.
//
// File: HsioTiming.cxx
//
// Created:  Niraj Rangwala,  June, 2011
//
// Purpose: Support for HSIO timing tasks.
//
// History: Based on /vobs/src/rtts/oint/FX1/Serdes_ev_timing_oint.cxx
//
//------------------------------------------------------------------------------

#include <HsioIterator.h>
#include <HsioSupport.h>
#include "hsio_reg_bit_values.h"
#include "hsio_timing.h"
#include "serdes/hsio/hsio_consts.h"
#include "hsio_misc.h"

#include <tr_hsio_error_codes.h>
#include <reg_arrays.h>
#include <primitives.h>

//-------------------------------------------------------------------------------------------------
// Static pointers to manager/property instances
//-------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Initialization of static members of HsioTiming class
HsioTiming *HsioTiming::MyInstancePtr = NULL;

// ---------------------------------------------------------------------------
// Static method to return singleton instance of HsioTiming object
// ---------------------------------------------------------------------------
HsioTiming *HsioTiming::
getInstance ()
{
    if (HsioTiming::MyInstancePtr == NULL) {
        HsioTiming::MyInstancePtr = new HsioTiming ();
    } // if (HsioTiming::MyInstancePtr == NULL)
    return (HsioTiming::MyInstancePtr);
} // HsioTiming::getInstance ()

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
HsioTiming::
HsioTiming () :
    ErrorFlag (0),
    HsioRefClkChanged (),
    HsioRatioChanged (),
    HsioLapisUsageArray (),
    HsioResourceList (),
    HsioLapisLaunchNeeded (),
    HsioPrevResourceList (),
    WFCompilerMclHandles ()
{
    MaxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    MaxLapisPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_LAPIS_PER_SYSTEM");
    MaxResourcePerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM");

    Hsio_M_N_SubRates.resize( MaxLapisPerSystem, 0 );
    ErrorFlags.resize( MaxLapisPerSystem, 0 );
    HsioRefClkPeriods.resize( MaxPhysicalInstrumentsPerSystem, 0 );
    HsioHsUiPeriods.resize( MaxLapisPerSystem, 0 );

    HsioRefClkChanged.reserve( MaxPhysicalInstrumentsPerSystem );
    HsioRefClkChanged = 0;

    HsioRatioChanged.reserve( MaxLapisPerSystem );
    HsioRatioChanged = 0;

    HsioLapisUsageArray.reserve( MaxLapisPerSystem );
    HsioLapisUsageArray = 0;

    HsioLapisLaunchNeeded.reserve( MaxLapisPerSystem );
    HsioLapisLaunchNeeded = 0;

    HsioResourceList.reserve( MaxResourcePerSystem );
    HsioResourceList = 0;

    HsioPrevResourceList.reserve( MaxResourcePerSystem );
    HsioPrevResourceList = 0;

    CheckLapisLaunchNeeded = true;
    // Intentionally left blank
} // HsioTiming::HsioTiming ()

// ---------------------------------------------------------------------------
// Program the clock and moon period, prepares Lapis (for given hsio resource) for clock start.
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
ProgramLapisClock (const int resource, const double userPeriod, const int N_Count, const int M_Count, const int subDiv)
{
    // Before any of the period change take place, reset the SD so it stops sending the valid signal to Lapis
    // At present we need to only reset the TX side. There is no requirement to reset the RX side.
    // Note: There is no wait or polling needed when these SRESET bits are set.
    evReg.Write (SRESET, resource, 0x1);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SRESET, %d, 0x%08x)", resource, 0x1);

    double hsUi = userPeriod / (double)(1 << subDiv);           // Get the prime rate (HsUi)

    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    SetHsioHsUiPeriod (lapisIndex, hsUi); // Cache the HsUi setting.

    // Stop the DDS refclk from reaching Lapis
    evReg.Write (BDDSCSR, resource, EVr_BIBB_RC_REFCLK_DIS);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (BDDSCSR, %d, 0x%08x)", resource, EVr_BIBB_RC_REFCLK_DIS);

    // Place Lapis into reset, set sysclk divider to 2.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_REFCLK_RST_ON |
                                    EVr_LAPIS_QCLK_RST_ON |
                                    EVr_LAPIS_SOFTRST_ON |
                                    EVr_LAPIS_SYSCLK_DIV2);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, (EVr_LAPIS_REFCLK_RST_ON | EVr_LAPIS_QCLK_RST_ON | EVr_LAPIS_SOFTRST_ON | EVr_LAPIS_SYSCLK_DIV2));

    // turn off hs clock enable in case it was left on
    evReg.Write (SYNTHCTRL, resource, EVr_LAPIS_HS_CLK_DIS);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SYNTHCTRL, %d, 0x%08x)", resource, EVr_LAPIS_HS_CLK_DIS);

    // Toggle the refclk and qclk resets to make sure both parts
    // of the potomac core see a falling edge.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_REFCLK_RST_OFF |
                                    EVr_LAPIS_QCLK_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, (EVr_LAPIS_REFCLK_RST_OFF | EVr_LAPIS_QCLK_RST_OFF));

    // Disarm the receive fifos before resetting the potomac core
    ResetFifos (resource);

    // Put the potomac core to bed.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_REFCLK_RST_ON |
                                    EVr_LAPIS_QCLK_RST_ON);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, (EVr_LAPIS_REFCLK_RST_ON | EVr_LAPIS_QCLK_RST_ON));

    // Put all the Lapis calibration state machines in reset mode.
    evReg.Write (SDRCAL,    resource, EVr_SERDES_RCAL_RST_ON | EVr_SERDES_RCAL_TEST_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SDRCAL, %d, 0x%08x)", resource, (EVr_SERDES_RCAL_RST_ON | EVr_SERDES_RCAL_TEST_EN));
    evReg.Write (LVDS1RCAL, resource, EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (LVDS1RCAL, %d, 0x%08x)", resource, (EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN));
    evReg.Write (LVDS2RCAL, resource, EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (LVDS2RCAL, %d, 0x%08x)", resource, (EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN));
    evReg.Write (SDVCAL,    resource, EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SDVCAL, %d, 0x%08x)", resource, (EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_EN));

    LapisCdrSetup (resource, subDiv);

    //Write the lapis subrate (aka octave)
    evReg.Write (SYNTHCTRL, resource, LapisSubDivRegVal (subDiv));
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SYNTHCTRL, %d, 0x%08x)", resource, LapisSubDivRegVal (subDiv));
    //Write the SD subrate (aka octave)
    evReg.Write (SSUBRT, resource, subDiv);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SSUBRT, %d, 0x%08x)", resource, subDiv);

    // Write pihi & vco, indiv & fbdiv values once per Lapis.
    // Write this data once per lapis.
    int range_val = EVr_LAPIS_PI_RANGE_LO | EVr_LAPIS_VCO_RANGE_LO;
    if (IsVcoHiRange (hsUi)) range_val = EVr_LAPIS_PI_RANGE_HI | EVr_LAPIS_VCO_RANGE_HI;

    const int inDiv_val = ((N_Count << EVr_LAPIS_PLL_INDIV_SHIFT) &
                                       EVr_LAPIS_PLL_INDIV_MASK) | EVr_LAPIS_PLL_INDIV_WE;

    const int fbDiv_val = (M_Count & EVr_LAPIS_PLL_FBDIV_MASK) | EVr_LAPIS_PLL_FBDIV_WE;
    evReg.Write (SYNTHFREQ, resource, range_val | inDiv_val | fbDiv_val);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SYNTHFREQ, %d, 0x%08x)", resource, (range_val | inDiv_val | fbDiv_val));

    // Write the synth moon offset.
    evReg.Write (SYNTHOS, resource, EVr_LAPIS_SYNTH_OFF_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SYNTHOS, %d, 0x%08x)", resource, EVr_LAPIS_SYNTH_OFF_SETTING);

    // Write all the moon settings
    LapisMoonSettings moons;
    CalcMoonParams (userPeriod, N_Count, M_Count, subDiv, moons);
    SetMoonRegisters (resource, moons);

    // Now release the Lapis digital soft reset.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_SOFTRST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, EVr_LAPIS_SOFTRST_OFF);

    // The simulation calls for a 100ns delay between releasing the
    // Lapis soft reset and releasing the refclk reset. A reg read
    // will suffice.
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Error: bibb is busy for hsio resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, ...))

    // It's now safe to release the refclk reset.  We leave Qclk reset
    // until refclk is turned on.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_REFCLK_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, EVr_LAPIS_REFCLK_RST_OFF);

    // Now we strobe the syclk status detector resets, so they are
    // ready to detect sysclk running. We will check for sysclk
    // running when we start lapis.
    evReg.Write (SCLOCKCSR, resource, EVr_SERDES_SYSCLK_DET_RST_OFF |
                                      EVr_SERDES_SYSCLK_DCM_RST_OFF |
                                      EVr_SERDES_RXCLK_DCM_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SCLOCKCSR, %d, 0x%08x)", resource, (EVr_SERDES_SYSCLK_DET_RST_OFF | EVr_SERDES_SYSCLK_DCM_RST_OFF | EVr_SERDES_RXCLK_DCM_RST_OFF));

    evReg.Write (SCLOCKCSR, resource, EVr_SERDES_SYSCLK_DET_RST_ON |
                                      EVr_SERDES_SYSCLK_DCM_RST_ON |
                                      EVr_SERDES_RXCLK_DCM_RST_ON);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Write (SCLOCKCSR, %d, 0x%08x)", resource, (EVr_SERDES_SYSCLK_DET_RST_ON | EVr_SERDES_SYSCLK_DCM_RST_ON | EVr_SERDES_RXCLK_DCM_RST_ON));

    // poll BIBB to see if the cpu fifo is clear before
    // passing control to others
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ProgramLapisClock () - Error: bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, ...))
} // HsioTiming::ProgramLapisClock ()

// ---------------------------------------------------------------------------
// StartLapisClock Starts the Lapis (for given hsio resource) refclk.
// This function programs all the used lapis channels identified by UpdateHsioResourceListUsage () call earlier.
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
StartLapisClock (const int resource)
{

    // Start the DDS refclk
    evReg.Write (BDDSCSR, resource, EVr_BIBB_RC_REFCLK_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (BDDSCSR, %d, 0x%08x)", resource, EVr_BIBB_RC_REFCLK_EN);

    // We will get called with one chan per lapis, setup all the lapis pins with
    // the bibb group write enable.
    // if (HSIOSupport::IsFirstSdResource (resource)) evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS1_ALL_P_CHNL_SEL);
    // else                                           evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS2_ALL_P_CHNL_SEL);
    // Enable instrument pinlist
    // evReg.Write (BCHCTL, resource, EVr_BIBB_ENABLE_REG_PINLIST);

    // Set pimode to Freeze mode to fix the Lapis fifo training error.
    // NOTE: Although LNPICTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
    // evReg.Write (LNPICTRL1, resource, (EVr_LAPIS_MODE_FREEZE | EVr_LAPIS_PI_BYPASS_OFF));

    // Disable instrument pinlist
    // evReg.Write (BCHCTL, resource, EVr_BIBB_DISABLE_REG_PINLIST);

    // Run on-chip resistor cal.
    evReg.Write (SDRCAL,    resource, EVr_SERDES_RCAL_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SDRCAL, %d, 0x%08x)", resource, EVr_SERDES_RCAL_RST_OFF);
    evReg.Write (LVDS1RCAL, resource, EVr_LAPIS_LVDS_RCAL_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (LVDS1RCAL, %d, 0x%08x)", resource, EVr_LAPIS_LVDS_RCAL_RST_OFF);
    evReg.Write (LVDS2RCAL, resource, EVr_LAPIS_LVDS_RCAL_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (LVDS2RCAL, %d, 0x%08x)", resource, EVr_LAPIS_LVDS_RCAL_RST_OFF);

    // Start the VCO calibration machine.
    evReg.Write (SDVCAL, resource, EVr_SERDES_VCAL_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SDVCAL, %d, 0x%08x)", resource, EVr_SERDES_VCAL_RST_OFF);

    // Wait for the Lapis PLL lock. If the lock completes within the
    // timeout then all of the Lapii are happy and we can continue
    // on our way. If not, try the VcoCalWorkaround to see if Lapis is
    // stuck on band 0.
    if (WaitForLapisPllLock (resource)) {
        // We didn't get lock.  See if we can fix the problem.
        VcoCalWorkaround (resource);
    }

    // Clear the loss of lock bit so we can check for loss of lock at
    // a later time.
    evReg.Write (SCLOCKCSR, resource, 0x0100);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SCLOCKCSR, %d, 0x%08x)", resource, 0x0100);

    // The Lapis PLL is good and happy.  Take clk400 and clk320 out of reset.
    evReg.Write (CMNCTL0, resource, EVr_LAPIS_QCLK_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (CMNCTL0, %d, 0x%08x)", resource, EVr_LAPIS_QCLK_RST_OFF);

    // Turn on hsclken.(question of proper sync to moon here)
    evReg.Write (SYNTHCTRL, resource, EVr_LAPIS_HS_CLK_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SYNTHCTRL, %d, 0x%08x)", resource, EVr_LAPIS_HS_CLK_EN);

    // Take sysclk detector in SD out of reset
    evReg.Write (SCLOCKCSR, resource, EVr_SERDES_SYSCLK_DET_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SCLOCKCSR, %d, 0x%08x)", resource, EVr_SERDES_SYSCLK_DET_RST_OFF);

    // Wait for hsclken status
    WaitForLapisSysClkLock (resource);

    // Check to see if sys clk is present
    if (PollForState (SCLOCKCSR, resource, EVr_SERDES_SYSCLK_DET_RB, EVr_SERDES_SYSCLK_DET_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: sys clock not present for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_SYSCLKS_FAIL);
    } // if (PollForState (SCLOCKCSR, ...))

    // Sysclk is running in SD, take DCMs out of reset
    evReg.Write (SCLOCKCSR, resource, EVr_SERDES_RXCLK_DCM_RST_OFF |
                                      EVr_SERDES_SYSCLK_DCM_RST_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SCLOCKCSR, %d, 0x%08x)", resource, (EVr_SERDES_RXCLK_DCM_RST_OFF | EVr_SERDES_SYSCLK_DCM_RST_OFF));

    // Check to see if SD DCMs are happy
    evReg.Write (SDCMST, resource, EVr_SERDES_DCM_STATUS_RESET);     // Clear the status bits.
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SDCMST, %d, 0x%08x)", resource, EVr_SERDES_DCM_STATUS_RESET);
    if (PollForState (SDCMST, resource, EVr_SERDES_DCM_STATUS_GOOD, EVr_SERDES_DCM_STATUS_GOOD)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: SD DCM lock error for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_SD_DCM_ERROR);
    } // if (PollForState (SDCMST, ...))

    // Check to see if Lapis is still happy
    if (PollForState (SCLOCKCSR, resource, EVr_SERDES_LAPIS_LOST_LOCK, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: Lapis lost lock for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_LAPIS_LOST_LOCK);
    } // if (PollForState (SCLOCKCSR, ...)

    // Clocks should be spilling out of Lapis at this point.

    // We can now compute and set the LVDS phase cal value.
    static const double calPeriod = 0.15625;    // 6.4GHz cal period in ns.
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    double hsUi          = GetHsioHsUiPeriod (lapisIndex);

    // Get the cal values.
    int iCalVal = 0, oCalVal = 0, centerDCM = 60;
    if (!UTL_PROPERTY_MANAGER::GetSimulation ()) {
        HSIOSupport::GetStandardHsioCalValues (resource, iCalVal, oCalVal, centerDCM);
    } // if (!UTL_PROPERTY_MANAGER::GetSimulation ())

    // Adjust for the current HsUi
    int calVal = static_cast<int> (centerDCM + ((iCalVal - centerDCM) * calPeriod / (hsUi * 1.0e9)) +0.5);
    iCalVal = (512 + calVal) % 256;

    calVal = static_cast<int> (centerDCM + ((oCalVal - centerDCM) * calPeriod / (hsUi * 1.0e9)) +0.5);
    oCalVal = (512 + calVal) % 256;


    // Before programming LVDS, poll BIBB to see if the cpu fifo is clear
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, ...))

    unsigned int regVal = (iCalVal & 0x1FF) | 0x200;
    regVal |= ((oCalVal & 0x1FF) << 12) | 0x200000;
    evReg.Write (SDCMCSR, resource, regVal);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Write (SDCMCSR, %d, 0x%08x)", resource, regVal);

    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Set LVDS_i to %d : LVDS_o to %d : lapis %d", iCalVal, oCalVal, lapisIndex);

    int LapisChannelUsage = GetLapisChannelUsage (lapisIndex);
    // If lapis contains any RX channels, poll for RX DCM phase valid (SD_RX_DCM_PHASE_VALID)
    if (LapisChannelUsage & 0xAA) {
        if (PollForState (SDCMCSR, resource, 0x400000, 0x400000)) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: RX lvds phase setting error for resource: %d", resource);
            SetFirstError (resource, EVe_HSIO_LVDS_PHASE_ERROR);
        } // if (PollForState (SDCMCSR, ...))
    } // if (LapisChannelUsage & 0xAA)
    // If lapis contains any TX channels, poll for TX DCM phase valid (SD_TX_DCM_PHASE_VALID)
    if (LapisChannelUsage & 0x55) {
        if (PollForState (SDCMCSR, resource, 0x400, 0x400)) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::StartLapisClock () - Error: TX lvds phase setting error for resource: %d", resource);
            SetFirstError (resource, EVe_HSIO_LVDS_PHASE_ERROR);
        } // if (PollForState (SDCMCSR, ...)
    } // if (LapisChannelUsage & 0x55)
} // HsioTiming::StartLapisClock ()

// ---------------------------------------------------------------------------
// LaunchLapisHKA launches the SD/Lapis fpga resource into home keep alive (HKA)
// This function launches all the used lapis channels to HKA, identified by UpdateHsioResourceListUsage () call earlier.
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
LaunchLapisHKA (const int resource)
{
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    bool IsLapis1 = (lapisIndex & 0x1) ? false : true;
    int lapisFirstResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex);
    int lapisFirstNormalizedResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex, true);
    int LapisChannelUsage = GetLapisChannelUsage (lapisIndex);

    // Step 1: Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (PollForState (BPEST, lapisFirstResource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: SD is busy 1 for lapisFirstResource: %d", lapisFirstResource);
        SetFirstError (lapisFirstResource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, lapisFirstResource, EVr_BIBB_SD_BUSY, 0))

    // Step 2: If lapis contains any RX channels, setup the moon clocked write
    if (LapisChannelUsage & 0xAA) {
        // Setup all the lapis RX pins with the bibb group write enable.
        // For RXMOON0_ARM_ON, we will also need to set up the moon clocked write,
        // to assure that all the fifo channels are started within one moon cycle.
        evReg.Write (BCHSEL, lapisFirstResource, (IsLapis1 == true) ? EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL : EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (BCHSEL, %d, 0x%08x)", lapisFirstResource, ((IsLapis1 == true) ? EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL : EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL));
        // Enable instrument pinlist
        evReg.Write (BCHCTL, lapisFirstResource, EVr_BIBB_ENABLE_REG_PINLIST);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (BCHCTL, %d, 0x%08x)", lapisFirstResource, EVr_BIBB_ENABLE_REG_PINLIST);
        // bypass auto-unrolling, arm the fifos, remove the bypass.
        evReg.Write (SCPUCSR, lapisFirstResource, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SCPUCSR, %d, 0x%08x)", lapisFirstResource, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);
        // set LAPIS to write to all RX lanes
        evReg.Write (LNSEL, lapisFirstResource, EVr_LAPIS_CH_ALL_RX);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (LNSEL, %d, 0x%08x)", lapisFirstResource, EVr_LAPIS_CH_ALL_RX);
        // Setup the moon clocked write.
        evReg.Write (SCPUCSR, lapisFirstResource, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_EN);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SCPUCSR, %d, 0x%08x)", lapisFirstResource, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_EN);
        // sets up receive direction fifos
        // NOTE: Although LNCTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
        evReg.Write (LNCTRL1, lapisFirstResource, EVr_LAPIS_RXMOON0_ARM_ON);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (LNCTRL1, %d, 0x%08x)", lapisFirstResource, EVr_LAPIS_RXMOON0_ARM_ON);
        // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
        if (PollForState (BPEST, lapisFirstResource, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: SD is busy 2 for lapisFirstResource: %d", lapisFirstResource);
            SetFirstError (lapisFirstResource, EVe_HSIO_BIBB_IS_BUSY);
        } // if (PollForState (BPEST, lapisFirstResource, EVr_BIBB_SD_BUSY, 0))
        // Disable the moon clocked write.
        evReg.Write (SCPUCSR, lapisFirstResource, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_DIS);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SCPUCSR, %d, 0x%08x)", lapisFirstResource, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_DIS);
        // back to  auto-unrolling
        evReg.Write (SCPUCSR, lapisFirstResource, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SCPUCSR, %d, 0x%08x)", lapisFirstResource, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);
        // Disable instrument pinlist
        evReg.Write (BCHCTL, lapisFirstResource, EVr_BIBB_DISABLE_REG_PINLIST);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (BCHCTL, %d, 0x%08x)", lapisFirstResource, EVr_BIBB_DISABLE_REG_PINLIST);
    } // if (LapisChannelUsage & 0xAA)

    // Step 3: Select the channels to launch.
    int SLNCHCTL_CH_LE = CovertLapisChannelsForSLNCHCTL (LapisChannelUsage);
    // Select the channels to prime.
    evReg.Write (SLNCHCTL, lapisFirstResource, SLNCHCTL_CH_LE | EVr_SERDES_SLNCHCTL_ALL_CHNL_SELECT_WE);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SLNCHCTL, %d, 0x%08x)", lapisFirstResource, (SLNCHCTL_CH_LE | EVr_SERDES_SLNCHCTL_ALL_CHNL_SELECT_WE));
    // Prime the channels, aka launch into HKA state
    evReg.Write (SLNCHCTL, lapisFirstResource, EVr_SERDES_SLNCHCTL_TX_HKA | EVr_SERDES_SLNCHCTL_RX_HKA);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SLNCHCTL, %d, 0x%08x)", lapisFirstResource, (EVr_SERDES_SLNCHCTL_TX_HKA | EVr_SERDES_SLNCHCTL_RX_HKA));

    // Step 4: Poll for TX launch ready...
    if (LapisChannelUsage & 0x55) {
        if (PollForState (STXLNCHST, lapisFirstResource, EVr_SERDES_TX_READY_FOR_LAUNCH, EVr_SERDES_TX_READY_FOR_LAUNCH)) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: Tx failed to launch HKA for lapisFirstResource: %d", lapisFirstResource);
            SetFirstError (lapisFirstResource, EVe_HSIO_TX_LAUNCH_ERROR);
        } // if (PollForState (STXLNCHST, lapisFirstResource, EVr_SERDES_TX_READY_FOR_LAUNCH, EVr_TX_SERDES_READY_FOR_LAUNCH))
        for (int ii = 0; ii < 8; ii += 2) {     // Even pins are TX pins...
            if (!(LapisChannelUsage & (0x1 << ii))) {
                continue;       // Skip channels not in the list.
            }
            // first 2 error bits are from fpga to SD, 3rd bit is from SD to serdes
            if (PollForState(LNCTRL1, lapisFirstResource + (ii << 1), EVr_LAPIS_LN_TX_FIFO_UNDER_RB | EVr_LAPIS_LN_TX_FIFO_OVER_RB | EVr_LAPIS_LN_FIFO_ERR_RB, 0)) {
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: Tx channel %d failed due to fifo overflow/underflow for lapisFirstResource: %d", ii, lapisFirstResource);
                SetFirstError(lapisFirstResource + (ii << 1), EVe_HSIO_TX_LAUNCH_ERROR);
            }
        }
    } // if (LapisChannelUsage & 0x55)

    // Step 5: Poll for RX launch ready (fmt04, must poll each channel)...
    if (LapisChannelUsage & 0xAA) {
        for (int ii = 1; ii < 8; ii += 2) {     // Odd pins are RX pins...
            if (!(LapisChannelUsage & (0x1 << ii))) {
                continue;       // Skip channels not in the list.
            } // if (!(LapisChannelUsage & (1 << ii)))
            if (PollForState (SRXLNCHST, lapisFirstResource + (ii * 2), EVr_SERDES_RX_READY_FOR_LAUNCH, EVr_SERDES_RX_READY_FOR_LAUNCH)) {
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: Rx channel %d failed to launch HKA for lapisFirstResource: %d", ii, lapisFirstResource);
                SetFirstError (lapisFirstResource + (ii * 2), EVe_HSIO_RX_LAUNCH_ERROR);
            } // if (PollForState (SRXLNCHST, lapisFirstResource + (ii * 2), EVr_SERDES_RX_READY_FOR_LAUNCH, EVr_SERDES_RX_READY_FOR_LAUNCH))
            // first 2 error bits are from fpga to SD, 3rd bit is from SD to serdes
            if (PollForState(LNCTRL1, lapisFirstResource + (ii << 1), EVr_LAPIS_LN_RX_FIFO_UNDER_RB | EVr_LAPIS_LN_RX_FIFO_OVER_RB | EVr_LAPIS_LN_FIFO_ERR_RB, 0)) {
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Error: Rx channel %d failed due to fifo overflow/underflow for lapisFirstResource: %d", ii, lapisFirstResource);
                SetFirstError(lapisFirstResource + (ii << 1), EVe_HSIO_RX_LAUNCH_ERROR);
            }
        } // for (int ii = 1; ...)
    } // if (LapisChannelUsage & 0xAA)

    // Start the freq. counter for debug
    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_31, 0)) {
        evReg.Write (SSCCNTCSR, lapisFirstResource, 0x4000 | (1000 << 1));  // 1000 counts of 33.33MHz clk
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SSCCNTCSR, %d, 0x%08x)", lapisFirstResource, (0x4000 | (1000 << 1)));
        evReg.Write (SSCCNTCSR, lapisFirstResource, (0x01));                // Tell the counter to go
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LaunchLapisHKA () - Write (SSCCNTCSR, %d, 0x%08x)", lapisFirstResource, 0x01);
        double timeout = .10;   // .1 second time out value.
        double endtime = ev_GetTime () + timeout;
        while (ev_GetTime () < endtime) { sched_yield (); }
        int sysclkCount = evReg.Read (SSCCNTCSR, lapisFirstResource);       // Read back

        sysclkCount >>= 15;
        double sysPer = (double)(1000 * 30) / (double)sysclkCount;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_31, 0, "HsioTiming::LaunchLapisHKA () - SYS CLK Freq (MHz) = %sS  period (ns) = %sS", feng (1000 / sysPer), feng (sysPer));
    } // if (TR_DEBUG (EV_HSIO_DEBUG, BIT_31, 0))
} // HsioTiming::LaunchLapisHKA ()


// ---------------------------------------------------------------------------
// ResetFifos () disarms the receive fifos
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
ResetFifos (const int resource)
{
    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Error: 1 - bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))
    // We will get called with one chan per lapis, setup all
    // the lapis pins with the bibb group write enable. This
    // should work fine for RXMOON0_ARM_OFF.
    if (HSIOSupport::IsFirstSdResource (resource)) {
        evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (BCHSEL, %d, 0x%08x)", resource, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
    }
    else {
        evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (BCHSEL, %d, 0x%08x)", resource, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
    }
    // Enable instrument pinlist
    evReg.Write (BCHCTL, resource, EVr_BIBB_ENABLE_REG_PINLIST);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (BCHCTL, %d, 0x%08x)", resource, EVr_BIBB_ENABLE_REG_PINLIST);
    // bypass auto-unrolling, do the disarm write, remove the bypass.
    evReg.Write (SCPUCSR, resource, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (SCPUCSR, %d, 0x%08x)", resource, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);
    // set LAPIS to write to all 9 lanes
    evReg.Write (LNSEL, resource, EVr_LAPIS_CH_ALL);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (LNSEL, %d, 0x%08x)", resource, EVr_LAPIS_CH_ALL);
    // sets up receive direction fifos
    // NOTE: Although LNCTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
    evReg.Write (LNCTRL1, resource, EVr_LAPIS_RXMOON0_ARM_OFF);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (LNCTRL1, %d, 0x%08x)", resource, EVr_LAPIS_RXMOON0_ARM_OFF);
    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Error: 2 - bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))
    // back to  auto-unrolling
    evReg.Write (SCPUCSR, resource, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (SCPUCSR, %d, 0x%08x)", resource, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);
    // Disable instrument pinlist
    evReg.Write (BCHCTL, resource, EVr_BIBB_DISABLE_REG_PINLIST);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::ResetFifos () - Write (BCHCTL, %d, 0x%08x)", resource, EVr_BIBB_DISABLE_REG_PINLIST);
} // HsioTiming::ResetFifos ()

// ---------------------------------------------------------------------------
// WaitForLapisPllLock waits until timeout for the Pll to lock.
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
bool HsioTiming::
WaitForLapisPllLock (const int resource)
{
    // Before reading Lapis, must poll that it is ready
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisPllLock () - Error: PllLock - bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

    if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
        // No error msg, let VcoCalWorkaround try to get pll lock.
        return true;
    } // if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB))

    // The following polls should just fall through if the pll is locked. We didn't
    // perform these polls in sapphire DPI, we just relied on the pll_lock poll.
    if (PollForState (SDRCAL, resource, EVr_SERDES_RCAL_DONE_RB, EVr_SERDES_RCAL_DONE_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisPllLock () - Error: HSIO Lapis serdes rcal failure - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_SERDES_RCAL_FAIL);
    } // if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB))
    if (PollForState (SDVCAL, resource, EVr_SERDES_VCAL_DONE_RB, EVr_SERDES_VCAL_DONE_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisPllLock () - HSIO Lapis serdes vcal failure - resource %d", resource);
        // No error msg, let VcoCalWorkaround try to get pll lock.
        return true;
    } // if (PollForState (SDVCAL, resource, EVr_SERDES_VCAL_DONE_RB, EVr_SERDES_VCAL_DONE_RB))

    if (PollForState (LVDS1RCAL, resource, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisPllLock () - Error: HSIO Lapis serdes lvds1 rcal failure - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_LVDS1_RCAL_FAIL);
    } // if (PollForState (LVDS1RCAL, resource, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB))
    if (PollForState (LVDS2RCAL, resource, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisPllLock () - Error: HSIO Lapis serdes lvds2 rcal failure - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_LVDS2_RCAL_FAIL);
    } // if (PollForState (LVDS2RCAL, resource, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB))
    return false;
} // HsioTiming::WaitForLapisPllLock ()

// ---------------------------------------------------------------------------
// WaitForLapisSysClkLock waits until timeout for the HS clk to lock.
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
WaitForLapisSysClkLock (const int resource)
{
    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisSysClkLock () - Error: bibb is busy for resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY);
    } // if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))
    // Poll for the HS clock.
    if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_HS_CLK_RB, EVr_LAPIS_HS_CLK_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisSysClkLock () - Error: HSIO Lapis HS clk is not running - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_HSCLK_NOT_RUNNING);
    } // if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_HS_CLK_RB, EVr_LAPIS_HS_CLK_RB))
    // Poll for the HS clock.
    if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::WaitForLapisSysClkLock () - Error: HSIO Lapis PLL is not running - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_HSCLK_NOT_RUNNING);
    } // if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB))
} // HsioTiming::WaitForLapisSysClkLock ()

// ---------------------------------------------------------------------------
// Poll the register until the state is achieved or timeout occurs.
// ---------------------------------------------------------------------------
bool HsioTiming::
PollForState (const int reg_id, const int resource, const int mask, const int state)
{
    reg_names reg = (reg_names)reg_id;
    // Poll the register until the state is achieved or timeout occurs.
    // The actual times vary for DCMs (about 1-2 us) and PLLs (1-30 ms).
    // Let's give it plenty of slack to avoid spurious errors.

    static const double timeout = 0.4;  // 400ms time out value.
    double endtime = ev_GetTime () + timeout;
    bool timed_out = true;

    // no polling under simulator, simply return
    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
        return (false);
    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    while (timed_out && (ev_GetTime () < endtime)) {
        if ((evReg.Read (reg, resource) & mask) == state) timed_out = false;
    }

    // If a thread swap occured during the system time call, the
    // timeout may be set incorrectly. Try once more for thread safety.
    if ((evReg.Read (reg, resource) & mask) == state) timed_out = false;

    return timed_out;
} // HsioTiming::PollForState ()

// return the lapis subdivider reg setting
int HsioTiming::
LapisSubDivRegVal (const int subDivVal)
{
    int regVal[]= { EVr_LAPIS_REP_MODE_1, EVr_LAPIS_REP_MODE_2, EVr_LAPIS_REP_MODE_4,
                    EVr_LAPIS_REP_MODE_8, EVr_LAPIS_REP_MODE_16, EVr_LAPIS_REP_MODE_32 };
    return regVal[subDivVal];
} // HsioTiming::LapisSubDivRegVal ()

// Pick the proper lapis vco range for the current hsUi.
// We switch to Vco0 at the vco band point just slower than
// the nominal trip point (4.6Ghz).
// There can only be one value per Lapis.
bool HsioTiming::
IsVcoHiRange (const double hsUi)
{
    static const double HsVcoLowerLimit = 217.4e-12;

    if (hsUi < HsVcoLowerLimit) return true;

    return false;
} // HsioTiming::IsVcoHiRange ()

// ---------------------------------------------------------------------------
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
bool HsioTiming::
VcoCalWorkaround (const int resource)
{
    bool status = true;
    // This routine is called if the Lapis PLL failed to lock.
    // There's a known bug in the VCO calibration machine where it
    // fails to find band one (it uses band zero instead).
    //
    // The work around is to jam set the vco band to one, start the
    // vco cal machine again, and then check for lock.

    // See if our Lapis stuck on band zero.
    int vcalDone = EVr_SERDES_VCAL_DONE_RB & (evReg.Read (SDVCAL, resource));
    if (!vcalDone) {
        // This Lapis couldn't find lock.  Force the 1 band.
        evReg.Write (SDVCAL, resource, EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_DIS |
                     (EVr_SERDES_VCAL_TEST_WE | 0x01));
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::VcoCalWorkaround () - Write (SDVCAL, %d, 0x%08x)", resource, (EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_DIS | (EVr_SERDES_VCAL_TEST_WE | 0x01)));

        // Tell this Lapis to start its VCO cal.
        evReg.Write (SDVCAL, resource, EVr_SERDES_VCAL_RST_OFF);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::VcoCalWorkaround () - Write (SDVCAL, %d, 0x%08x)", resource, EVr_SERDES_VCAL_RST_OFF);
    }

    if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
        status = false;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::VcoCalWorkaround () - Error: HSIO Lapis failed to lock - resource %d", resource);
        SetFirstError (resource, EVe_HSIO_LAPIS_LOCK_FAILED);
    } // if (PollForState (SYNTHCTRL, resource, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB))
    return (status);
} // HsioTiming::VcoCalWorkaround ()

// Setup the Lapis CDR hardware
void HsioTiming::
LapisCdrSetup (const int resource, const int subDiv)
{
    // Setup a group write to the correct lapis
    if (HSIOSupport::IsFirstSdResource (resource)) {
        evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (BCHSEL, %d, 0x%08x)", resource, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
    }
    else {
        evReg.Write (BCHSEL, resource, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (BCHSEL, %d, 0x%08x)", resource, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
    }
    // Enable instrument pinlist
    evReg.Write (BCHCTL, resource, EVr_BIBB_ENABLE_REG_PINLIST);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (BCHCTL, %d, 0x%08x)", resource, EVr_BIBB_ENABLE_REG_PINLIST);
    // BDS - Set up CDR based on subDiv
    // Since Lapis spec was created, a BUMP_EN bit was added to this register
    // So these settings don't make sense with respect to the spec, but are validated
    // in simulation work done by Bill Check and Brian Small
    // bits [2:0] differ in recommendation between sim, potomac spec, and Lapis spec
    // 9 bit value shown in comment is from sim. Also shown is value from latest
    // potomac spec, which is the value used.
    if (subDiv == 0) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV0);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV0));
        // binary 1_1110_1010 lsbs from pot spec 1.0: 001
    } else if (subDiv == 1) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV1);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV1));
        // binary 1_1110_1010 lsbs from pot spec 1.0: 001
    } else if (subDiv == 2) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV2);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV2));
        // binary 1_1110_1010 lsbs from pot spec 1.0: 011
    } else if (subDiv == 3) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV3);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV3));
        // binary 1_1110_1111 lsbs from pot spec 1.0: 111
    } else if (subDiv == 4) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV4);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV4));
        // binary 1_1111_0111 lsbs from pot spec 1.0: 111
    } else if (subDiv == 5) {
        // NOTE: Although LNRXCTL1 is FMT002, only single resource is written due to BCHSEL, BCHCTL
        evReg.Write (LNRXCTL1, resource, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV5);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (LNRXCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV5));
        // binary 1_1111_1111 lsbs from pot spec 1.0: 111
    } // else if (subDiv == 5)
    // Enable instrument pinlist
    evReg.Write (BCHCTL, resource, EVr_BIBB_DISABLE_REG_PINLIST);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::LapisCdrSetup () - Write (BCHCTL, %d, 0x%08x)", resource, EVr_BIBB_DISABLE_REG_PINLIST);
} // HsioTiming::LapisCdrSetup ()

// ---------------------------------------------------------------------------
// Set the HSIO base (DDS) period. The expectation is that the init code
// has the reference DDS already running, with it's period set to 2^30 hz.
// This function just sets the main DDS for given hsio_resource.
// Note: Operates on HSIO board (32 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
SetBasePeriod (const int resource, const double period, const bool wait_to_lock)
{
    static const double hiFreqLimit = 550e6;            // 550Mhz
    static const double loFreqLimit = 250e6;            // 250Mhz
    static const double ftw_550     = 3.60448e13;       // Freq tuning word for 550mhz

    double freq = (1.0 / period);

    // Limit check
    if ((hiFreqLimit < freq) || (loFreqLimit > freq)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetBasePeriod () - Error: illegal DDS setting for HSIO board with resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_ILLEGAL_DDS_SETTING, true);
    } // if ((hiFreqLimit < freq) || ...)

    unsigned64 ftw = static_cast <unsigned64> (ftw_550 * (freq / hiFreqLimit));

    // Before talking to the bibb, poll for ready
    if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetBasePeriod () - Error: bibb is busy for HSIO board with resource: %d", resource);
        SetFirstError (resource, EVe_HSIO_BIBB_IS_BUSY, true);
    } // if (PollForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

    // load the lower 32 bits
    evReg.Write (BDDSDAT0, resource, static_cast<unsigned int> (ftw));
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetBasePeriod () - Write (BDDSDAT0, %d, 0x%08x)", resource, static_cast<unsigned int> (ftw));
    // load the upper 32 bits
    evReg.Write (BDDSDAT1, resource, static_cast<unsigned int> (ftw >> 32));
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetBasePeriod () - Write (BDDSDAT1, %d, 0x%08x)", resource, static_cast<unsigned int> (ftw >> 32));
    // Tell bibb to write the 64 bit ftw
    evReg.Write (BDDSINST, resource, EVr_BIBB_DDS_SEL_MAIN | EVr_BIBB_DDS_INSTR_WE | EVr_BIBB_DDS_FTW_INSTR);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetBasePeriod () - Write (BDDSINST, %d, 0x%08x)", resource, (EVr_BIBB_DDS_SEL_MAIN | EVr_BIBB_DDS_INSTR_WE | EVr_BIBB_DDS_FTW_INSTR));

    // no polling under simulator, simply return
    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
        return;
    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    if (wait_to_lock) {
        double endtime = ev_GetTime () + 0.01; // Wait the PLL relock time (10ms)
        while (ev_GetTime () < endtime) { /* Intentionally left blank */; }
    } // if (wait_to_lock)
} // HsioTiming::SetBasePeriod ()

// ---------------------------------------------------------------------------
// HsioMoonSetting utilities
// ---------------------------------------------------------------------------

// Calculate the moon40 txp phase.
unsigned int HsioTiming::
Moon40TxpPhase (const int subrate)
{
    double moon40_txp_phase = (MOON16_TX_PHASE * 16 * subrate + // Starting point in Lapis' TXFIFO
                               16 * 20 * subrate +              // keep the TXFIFO half full
                               1 * 40 * subrate +                               // tx40 moon cntr latency
                               1 * 40 * subrate +               // tx_pat_seq latency
                               6 * 40 * subrate +               // tx_pattern_data
                               3 * 40 * subrate +               // tx disparity engine
                               5 * 40 * subrate +               // tx replicator
                               4 * 40 * subrate +               // tx_bit_shift
                               1.0 * 40 +                       // 1 sysclk pipe in tx_lapis_if
                               1.0 * 20 +                       // 1 sysclk/2 clock in tx_lapis_if
                               1.0 * 10 +                       // 90 degress phase shift sysclk/2 clock in tx_lapis_if
                               1.0 * 10 +                       // 90 degress phase shift in Lapis
                               4.0 * 20                         // 4 sysclk/2 clocks in Lapis
                               -1.0 * 16 * subrate +            // 1 "major" clk400 clock in moon_ant.v in Lapis
                               -2.0 * 16                        // 2 clk400 clocks in tx_ctl.v in Lapis
        ) / (40.0 * subrate);             // excluding "rounding" term by choice,
    // Lapis TXFIFO is 0-relative

    return static_cast<unsigned int>(static_cast<int>(moon40_txp_phase));
} // HsioTiming::Moon40TxpPhase ()

// Calculate the moon16 RX phase.
unsigned int HsioTiming::
Moon16RxPhase (const int subrate, const double moon16_period)
{
    double moon16_rx_phase  = (moon16_period * 16 * subrate -        // Reference from moon @ DUT
                               (8 * 3 +                              // 8-bit clocks in Potomac
                                11.5  +                              // high speed clocks in Potomac
                                5 * 16 +                             // write side latency from moon16 cntr
                                1 * 16 * subrate +                   // write side latency from moon16 cntr
                                8 * subrate                          // rounding
                                   )) / (16.0 * subrate);

    return static_cast<unsigned int>(static_cast<int>(moon16_rx_phase));
} // HsioTiming::Moon16RxPhase ()

// Calculate the moon20 RX phase.
unsigned int HsioTiming::
Moon20RxPhase (const int subrate, const double moon20_period, const double moon16_period)
{
    double moon16_rx_phase = Moon16RxPhase (subrate, moon16_period);

    double moon20_rx_phase = (moon20_period * 20 * subrate -       // Reference from moon @ DUT
                              ((moon16_period * 16 * subrate -
                                moon16_rx_phase * 16 * subrate) +  // distance from moon to moon16_rx_phase
                               5 * 16 +                            // need to make rx20 later by delay from moon16 MA to wr_en
                               1 * 16 * subrate +                  // need to make rx20 later by delay from moon16 MA to wr_en
                               -1.0 * 20 * subrate +               // read side latency from moon20 cntr
                               16.0 * 20 * subrate +               // keep the RXFIFO 1/2 full
                               10 * subrate                        // rounding
                                  )) / (20.0 * subrate);

    return static_cast<unsigned int>(static_cast<int>(moon20_rx_phase));
} // HsioTiming::Moon20RxPhase ()

// Calculate the tx latency in effective ui.
double HsioTiming::
TxLatencyEui (const int subrate)
{
    double tx_latency_eui;
    double moon40_txp_phase = Moon40TxpPhase (subrate);

    tx_latency_eui = ((moon40_txp_phase*40*subrate -
                       MOON16_TX_PHASE *16*subrate) +      // latency between Moon cntr in SD
                      -1.0 * 40 * subrate +                // Launch doesn't go through Moon cntr as Prime does, so take off 40 eui
                      4 * 40 * subrate +                   // 4 extra pipes for launch vs. prime
                      16*(10 - HSIO_TXFIFO_WRCNT) +        // 16-bit clocks
                      8*(HSIO_TXFIFO_RDCNT+6) +            // 8-bit clocks
                      4.0)                                 // hs clocks
        / (1.0*subrate);

    return tx_latency_eui;
} // HsioTiming::TxLatencyEui ()

// Calculate the rx latency in effective ui.
double HsioTiming::
RxLatencyEui (const int subrate, const double moon20_period, const double moon16_period)
{
    double rx_latency_eui;
    double moon16_rx_phase = Moon16RxPhase (subrate, moon16_period);
    double moon20_rx_phase = Moon20RxPhase (subrate, moon20_period, moon16_period);

    int rx_lapis_if_ui;
    if (subrate == 1)       rx_lapis_if_ui = 2 * 20 +  3 * 40;
    else if (subrate == 2)  rx_lapis_if_ui = 2 * 20 +  3 * 40;
    else if (subrate == 4)  rx_lapis_if_ui = 2 * 20 +  4 * 40;
    else if (subrate == 8)  rx_lapis_if_ui = 2 * 20 +  5 * 40;
    else if (subrate == 16) rx_lapis_if_ui = 2 * 20 + 10 * 40;
    else if (subrate == 32) rx_lapis_if_ui = 2 * 20 + 18 * 40;


    rx_latency_eui = ( 8 * 3 +                                // 8-bit clocks in Potomac
                       11.5  +                                // high speed clocks in Potomac
                       5 * 16 +                               // write side latency from moon16 cntr
                       1 * 16 * subrate +                     // write side latency from moon16 cntr
                       (moon16_rx_phase*16*subrate -
                        moon20_rx_phase*20*subrate) +         // latency through RXFIFO in Lapis
                       4 * 20 + 10 +                          // latency after RXFIFO in Lapis
                       rx_lapis_if_ui +
                       4 * 40 * subrate +                     // 4 pre-pipes in static shifter
                       4 * 40 * subrate +                     // 4 pre-pipes in decimator
                       4 * 40 * subrate +                     // 4 pre-pipes to translate disparity, etc. in match detector
                       -5.0 * 40 * subrate)                   // latency in SD from launch to first segment boundary
        / (1.0*subrate);

    return rx_latency_eui;
} // HsioTiming::RxLatencyEui ()

// Calculate the oob latency in high speed ui.
double HsioTiming::
OobLatencyHsui (const int subrate)
{
    // OOB circuit delay
    double oob_adly_hsui = 0;

    double oob_latency_hsui = (oob_adly_hsui +          // analog delay
                               7.0 * 40 +               // inherent delay in OOB circuit
                               5.0 * 40 * subrate +     // 5 effective pipes in launch path
                               -40 * subrate);          // oob/track edges to occur after seg boundary

    return oob_latency_hsui;
} // HsioTiming::OobLatencyHsui ()

// Calculate the track latency in 40 effective ui
double HsioTiming::
TrackLatency40Eui (const double period_in_ps, const int subrate)
{
    // Track circuit delay
    double track_adly_hsui = 0;

    double track_latency_hsui;
    track_latency_hsui = (track_adly_hsui               +                       // analog delay
                          9 * 16                        +                       // sync + mode pipes in mlb_channel in Lapis
                          1.0 * 40                      +                       // inherent delay in track mode circuit sysclk domain
                          17 * 10 * 1000 / period_in_ps);                       // 17 10ns pipes expressed in ui in lapis_ifc and track_ctrl

    double track_latency_40eui = (track_latency_hsui / (40 * subrate)) + 0.5;
    return track_latency_40eui;
} // HsioTiming::TrackLatency40Eui ()

// ---------------------------------------------------------------------------
//
// HsioMoonSettings
//
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// CalcMoonParams ()
// Calculate the MOON periods, offsets, and phases for a Lapis (one time domain)
//
// The clock domains are:
//      REFCLK:         1 ui
//      SYSCLK:         40 ui
//      RXCLK:          40 ui
//      RX20 (Lapis)    20 ui
//      TX16 (Lapis)    16 ui
//      RX16 (Lapis)    16 ui
//
// Fundamentally, moon values are UI count equivalent values. The various values
// keep the fifos centered and provide for starting various tasks at the proper
// phase of moon.
//
// ---------------------------------------------------------------------------

void HsioTiming::
CalcMoonParams (const double user_per, const int N_Count, const int M_Count, const int subrate, LapisMoonSettings &lms)
{
    // Note: lapis_indiv (the pll input divider) = the "N" count.
    //       lapis_fbdiv (the pll feedback divider) = the "M" count.

    int moonScaleFactor = 10;   // A convenient way to increase the moon period.

    double period_in_ps = user_per * 1e12;              // in ps

    // Moon calcs need the value of the subrate (1, 2, 4, 8, 16, 32), not the exponent or range.
    int subDivValue = (0x01 << subrate);

    //    std::vector<unsigned int> ratioNumerators;

    // Generate the lcm of all the moon factors...
    //     ratioNumerators.push_back(16);
    //     ratioNumerators.push_back(20);
    //     ratioNumerators.push_back(40);

    // The calculated lcm of 40, 20, and 16
    //    lms.moonRefPeriod = NumericUtil::leastCommonMultiple (ratioNumerators);
    lms.moonRefPeriod = 80;

    // scale by subDivValue and denominator
    // moonRefPeriod must be bigger than (tx_latency_hsui + rx_latency_hsui)
    lms.moonRefPeriod *= (N_Count * subDivValue * moonScaleFactor);

    lms.moon40_period      = (((lms.moonRefPeriod * 2 * M_Count) / 40) / subDivValue) / N_Count;
    lms.moon16_period      = (((lms.moonRefPeriod * 2 * M_Count) / 16) / subDivValue) / N_Count;
    lms.moon20_period      = (((lms.moonRefPeriod * 2 * M_Count) / 20) / subDivValue) / N_Count;
    lms.moon40_sync_period =  ((lms.moonRefPeriod * 2 * M_Count) / 40) / N_Count;

    lms.moon16_rx_offset = lms.moon16_period*subDivValue-1;     // align to true moon
    lms.moon16_tx_offset = lms.moon16_period*subDivValue-1;    // align to true moon
    lms.moon20_rx_offset = lms.moon20_period*subDivValue-1;    // align to true moon
    lms.moon40_sync_offset = (lms.moon40_sync_period*HSIO_SYSCLK_DIV2) - 1;   // align rising edge sysclk to true moon

    // ---------------------------------------------------------------------------
    // Calculate the TX moon phases:
    //     1.  moon16_tx_phase is set to a simple starting point.
    //
    //     2.  moon40_txp_phase (The PRIME phase) is programmed such that the
    //         tx_fifo in Lapis is kept at half full.
    // ---------------------------------------------------------------------------

    // This is the PRIME phase, responsible for keeping the TXFIFO in Lapis 1/2 full.
    // The launch phase is calculated later.
    lms.moon40_txp_phase = Moon40TxpPhase (subDivValue);
    if (lms.moon40_txp_phase > (lms.moon40_period - 1)) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::CalcMoonParams () - Error: moon40_txp_phase is too large (%d, %d)", lms.moon40_txp_phase, lms.moon40_period);
        SetFirstError (EVe_HSIO_MOON40_TXP_PHASE_ERROR);
    }

    // ---------------------------------------------------------------------------
    // Calculate the RX moon phases:
    //     1.  moon16_rx_phase (in Lapis) is programmed to represent the pipeline latency from
    //         the DUT @ moon to input of the RXFIFO in Lapis.
    //     2.  moon20_rx_phase (in Lapis) is programmed such that the rx_fifo in Lapis
    //         is kept at half full.
    // ---------------------------------------------------------------------------
    lms.moon16_rx_phase = Moon16RxPhase (subDivValue,  lms.moon16_period);
    if (lms.moon16_rx_phase >= lms.moon16_period) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::CalcMoonParams () - Error: moon16_rx_phase is too large (%d, %d)", lms.moon16_rx_phase, lms.moon16_period);
        SetFirstError (EVe_HSIO_MOON16_RX_PHASE_ERROR);
    }

    lms.moon20_rx_phase = Moon20RxPhase (subDivValue, lms.moon20_period, lms.moon16_period);
    if (lms.moon20_rx_phase >= lms.moon20_period) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::CalcMoonParams () - Error: moon20_rx_phase is too large (%d, %d)", lms.moon20_rx_phase, lms.moon20_period);
        SetFirstError (EVe_HSIO_MOON20_RX_PHASE_ERROR);
    }

    // ---------------------------------------------------------------------------
    // Now program the Moon launch phases based on the TX and RX Latencies
    // We don't have an AC cal engine.  The best we can do is to calculate
    // the latencies and "get close" because we don't have the proper shifters
    // in the SD and no AC cal engine to manipulate the PIs in Lapis.
    // ---------------------------------------------------------------------------

    // TX Latency:
    double tx_latency_eui  = TxLatencyEui (subDivValue);
    double tx_latency_hsui = tx_latency_eui * subDivValue;
    double tx_latency_ps   = tx_latency_hsui * period_in_ps;

    lms.moon40_tx_latency = static_cast<unsigned int> (static_cast<int>(tx_latency_eui / 40.0 + 0.5));                // round up

    // RX Latency:
    double rx_latency_eui  = RxLatencyEui (subDivValue, lms.moon20_period, lms.moon16_period);
    double rx_latency_hsui = rx_latency_eui * subDivValue;
    double rx_latency_ps   = rx_latency_hsui * period_in_ps;

    // Round down so as not to miss match key
    lms.moon40_rx_latency = static_cast<unsigned int> (static_cast<int>(rx_latency_eui / 40.0));

    // ---------------------------------------------------------------------------
    // TRACKING and Out of Band (OOB) latency
    // ---------------------------------------------------------------------------
    // OOB needs to line up with the data at the DCL, so we need to program
    // the OOB analog delay, expressed in high speed ui.

    // OOB circuit delay
    double oob_latency_hsui = OobLatencyHsui (subDivValue);
    // For the OOB delay, program the difference between the TX latency and the oob latency
    double oob_corr_hsui = tx_latency_hsui - oob_latency_hsui;

    lms.oob_sysclks = static_cast<unsigned int> (static_cast<int>((oob_corr_hsui / 40.0) + 0.5));
    if (lms.oob_sysclks >= 4096) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::CalcMoonParams () - Error: oob_sysclks count is too large (%d, %d)", lms.oob_sysclks, 4096);
        SetFirstError (EVe_HSIO_OOB_SYSCLKS_ERROR);
    }

    // Track circuit delay
    double track_latency_40eui = TrackLatency40Eui (period_in_ps, subDivValue);

    lms.track_40eui = static_cast<unsigned int> (static_cast<int>(track_latency_40eui));

//     if (track_latency_hsui > tx_latency_hsui) {
//      TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::CalcMoonParams () - Error: track latency is too large (%d, %d)", track_latency_hsui, tx_latency_hsui);
//      SetFirstError (EVe_HSIO_TRACK_LAT_ERROR);
//     }

    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_31, 0)) {
        std::cerr << " Moon Cal Results" << std::endl;
        std::cerr << " ---------------------------------" << std::endl;
        std::cerr << " tx_latency_eui     = " << tx_latency_eui << " eff_ui" << std::endl;
        std::cerr << " rx_latency_eui     = " << rx_latency_eui << " eff_ui" << std::endl;
        std::cerr << " moon40_tx_latency  = " << lms.moon40_tx_latency << std::endl;
        std::cerr << " moon40_rx_latency  = " << lms.moon40_rx_latency << std::endl;
        std::cerr << " oob_latency_hsui   = " << oob_latency_hsui  << std::endl;
        std::cerr << " track_latency_40eui= " << track_latency_40eui << std::endl;
        std::cerr << " oob_hsui           = " << oob_corr_hsui << std::endl;
        std::cerr << " oob_sysclks        = " << lms.oob_sysclks << std::endl;

        std::cerr << " ---------------------------------" << std::endl;
        std::cerr << " User Period in Ps  = " << period_in_ps << std::endl;
        std::cerr << " M pll multiplier   = " << M_Count << std::endl;
        std::cerr << " N pll divider      = " << N_Count << std::endl;
        std::cerr << " Subrate factor     = " << subDivValue << std::endl;
        std::cerr << " moonREF_period     = " << lms.moonRefPeriod << std::endl;
        std::cerr << " moon40_period      = " << lms.moon40_period << std::endl;
        std::cerr << " moon40_sync_period = " << lms.moon40_sync_period << std::endl;
        std::cerr << " moon40_sync_offset = " << lms.moon40_sync_offset << std::endl;
        std::cerr << " moon40_tx_latency  = " << lms.moon40_tx_latency << std::endl;
        std::cerr << " moon40_rx_latency  = " << lms.moon40_rx_latency << std::endl;
        std::cerr << " moon40_txp_phase   = " << lms.moon40_txp_phase << std::endl;
        std::cerr << " moon16_period      = " << lms.moon16_period << std::endl;
        std::cerr << " moon16_tx_phase    = " << lms.moon16_tx_phase << std::endl;
        std::cerr << " moon16_rx_phase    = " << lms.moon16_rx_phase << std::endl;
        std::cerr << " moon20_period      = " << lms.moon20_period << std::endl;
        std::cerr << " moon20_rx_phase    = " << lms.moon20_rx_phase << std::endl;
    }
} // HsioTiming::CalcMoonParams ()

// ---------------------------------------------------------------------------
// SET_MOON_REGISTERS ()  Write periods, offsets, and phases to moon counters
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
SetMoonRegisters (const int resource, const LapisMoonSettings &moons)
{
    // SETUP_COMMON_MOONS --  program these along with TX MOONs

    // Lapis Moon Phase Synchronizer (40 bit domain)
    // Phases all programmed as AFTER moon

    const unsigned int moonsync_period_hi =
        (moons.moon40_sync_period >> 16) & EVr_LAPIS_MOON_SYNC_PER_HI_MASK;
    const unsigned int moonsync_period_lo =
        moons.moon40_sync_period & EVr_LAPIS_MOON_SYNC_PER_LO_MASK;
    const unsigned int moonsync_offset_hi =
        (moons.moon40_sync_offset >> 16) & EVr_LAPIS_MOON_SYNC_OFF_HI_MASK;
    const unsigned int moonsync_offset_lo =
        moons.moon40_sync_offset & EVr_LAPIS_MOON_SYNC_OFF_LO_MASK;

    evReg.Write (MNSNCPERHI, resource, moonsync_period_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCPERHI, %d, 0x%08x)", resource, moonsync_period_hi);
    evReg.Write (MNSNCPERLO, resource, moonsync_period_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCPERLO, %d, 0x%08x)", resource, moonsync_period_lo);
    evReg.Write (MNSNCOSHI,  resource, moonsync_offset_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCOSHI, %d, 0x%08x)", resource, moonsync_offset_hi);
    evReg.Write (MNSNCOSLO,  resource, moonsync_offset_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCOSLO, %d, 0x%08x)", resource, moonsync_offset_lo);
    evReg.Write (MNSNCONPHI, resource, EVr_LAPIS_MOON_SYNC_ON_PH_HI_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCONPHI, %d, 0x%08x)", resource, EVr_LAPIS_MOON_SYNC_ON_PH_HI_SETTING);
    evReg.Write (MNSNCONPLO, resource, EVr_LAPIS_MOON_SYNC_ON_PH_LO_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCONPLO, %d, 0x%08x)", resource, EVr_LAPIS_MOON_SYNC_ON_PH_LO_SETTING);
    evReg.Write (MNSNCPHOHI, resource, EVr_LAPIS_MOON_SYNC_PH_OFF_HI_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCPHOHI, %d, 0x%08x)", resource, EVr_LAPIS_MOON_SYNC_PH_OFF_HI_SETTING);
    evReg.Write (MNSNCPHOLO, resource, EVr_LAPIS_MOON_SYNC_PH_OFF_LO_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (MNSNCPHOLO, %d, 0x%08x)", resource, EVr_LAPIS_MOON_SYNC_PH_OFF_LO_SETTING);

    // SERDES Ref Moon Setup
    // Phases programmed as BEFORE MOON
    //write synth moon count
    const unsigned int moon_hi =
        static_cast<unsigned int>((moons.moonRefPeriod >> 16) & EVr_LAPIS_SYNTH_MOON_HI_COUNT_MASK);
    const unsigned int moon_lo =
        static_cast<unsigned int>(moons.moonRefPeriod & EVr_LAPIS_SYNTH_MOON_LO_COUNT_MASK);
    evReg.Write (SYNTHMNHI, resource, moon_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SYNTHMNHI, %d, 0x%08x)", resource, moon_hi);
    evReg.Write (SYNTHMNLO, resource, moon_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SYNTHMNLO, %d, 0x%08x)", resource, moon_lo);
    // Write the synth moon offset.
    evReg.Write (SYNTHOS, resource, EVr_LAPIS_SYNTH_OFF_SETTING);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SYNTHOS, %d, 0x%08x)", resource, EVr_LAPIS_SYNTH_OFF_SETTING);

    // SD PFGA TX MOON (this is global)
    evReg.Write (STX40MPER, resource, moons.moon40_period);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (STX40MPER, %d, 0x%08x)", resource, moons.moon40_period);
    evReg.Write (STX40PPH,  resource, moons.moon40_txp_phase);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (STX40PPH, %d, 0x%08x)", resource, moons.moon40_txp_phase);
    evReg.Write (STX40LAT,  resource, moons.moon40_tx_latency);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (STX40LAT, %d, 0x%08x)", resource, moons.moon40_tx_latency);

    // SETUP_TX_MOONS
    // Transmit Channel Moon Anticipator (16 bit domain)
    // Phases programmed as BEFORE MOON
    //TXMOON (txmoon16)
    const unsigned int txmoon16_period_lo = moons.moon16_period & EVr_LAPIS_TXMOON_PER_LO_MASK;
    const unsigned int txmoon16_period_hi = (moons.moon16_period >> 16) & EVr_LAPIS_TXMOON_PER_HI_MASK;
    const unsigned int txmoon16_offset_lo = moons.moon16_tx_offset & EVr_LAPIS_TXMOON_OFF_LO_MASK;
    const unsigned int txmoon16_offset_hi = (moons.moon16_tx_offset >> 16) & EVr_LAPIS_TXMOON_OFF_HI_MASK;
    const unsigned int txmoon16_phase_lo = MOON16_TX_PHASE & EVr_LAPIS_TXMOON_PH_LO_MASK;
    const unsigned int txmoon16_phase_hi = (MOON16_TX_PHASE >> 16) & EVr_LAPIS_TXMOON_PH_HI_MASK;

    evReg.Write (TXMNPERHI, resource, txmoon16_period_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNPERHI, %d, 0x%08x)", resource, txmoon16_period_hi);
    evReg.Write (TXMNPERLO, resource, txmoon16_period_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNPERLO, %d, 0x%08x)", resource, txmoon16_period_lo);
    evReg.Write (TXMNOSHI,  resource, txmoon16_offset_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNOSHI, %d, 0x%08x)", resource, txmoon16_offset_hi);
    evReg.Write (TXMNOSLO,  resource, txmoon16_offset_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNOSLO, %d, 0x%08x)", resource, txmoon16_offset_lo);
    evReg.Write (TXMNPHHI,  resource, txmoon16_phase_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNPHHI, %d, 0x%08x)", resource, txmoon16_phase_hi);
    evReg.Write (TXMNPHLO,  resource, txmoon16_phase_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (TXMNPHLO, %d, 0x%08x)", resource, txmoon16_phase_lo);

    // set fifo read counter (transmit direction) to start at mid-value,
    // fifo write counter to 0 write enables included with decimal
    // values at correct bit positions
    // set default potomac tx fifo counter offsets
    // wrcnt is on 16 bit clk, rdcnt is on 8 bit clk
    // fifo is 4 deep on wr side, 8 deep on rd side
    // Lapis Potomac TXFIFO setup
    // This can be static initialization.
    evReg.Write (CMNCTL1, resource, (EVr_LAPIS_FIFO_RCNT_WE |
                                     EVr_LAPIS_FIFO_RCNT_INIT |
                                     EVr_LAPIS_FIFO_WCNT_WE |
                                     EVr_LAPIS_FIFO_WCNT_INIT));
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (CMNCTL1, %d, 0x%08x)", resource, (EVr_LAPIS_FIFO_RCNT_WE |
                                                                                                                     EVr_LAPIS_FIFO_RCNT_INIT |
                                                                                                                     EVr_LAPIS_FIFO_WCNT_WE |
                                                                                                                     EVr_LAPIS_FIFO_WCNT_INIT));

    // SETUP_RX_MOONS

    // Receive Channel Moon Anticipator (16 bit domain)
    // Phases programmed as BEFORE MOON
    // RXMOON (rxmoon16)
    const unsigned int rxmoon16_period_lo = moons.moon16_period & EVr_LAPIS_RXMOON0_PER_LO_MASK;
    const unsigned int rxmoon16_period_hi = (moons.moon16_period >> 16) & EVr_LAPIS_RXMOON0_PER_HI_MASK;
    const unsigned int rxmoon16_offset_lo = moons.moon16_rx_offset & EVr_LAPIS_RXMOON0_OFF_LO_MASK;
    const unsigned int rxmoon16_offset_hi = (moons.moon16_rx_offset >> 16) & EVr_LAPIS_RXMOON0_OFF_HI_MASK;
    const unsigned int rxmoon16_phase_lo  = moons.moon16_rx_phase & EVr_LAPIS_RXMOON0_PH_LO_MASK;
    const unsigned int rxmoon16_phase_hi  = (moons.moon16_rx_phase >> 16) & EVr_LAPIS_RXMOON0_PH_HI_MASK;

    evReg.Write (RXMN0PERHI, resource, rxmoon16_period_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0PERHI, %d, 0x%08x)", resource, rxmoon16_period_hi);
    evReg.Write (RXMN0PERLO, resource, rxmoon16_period_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0PERLO, %d, 0x%08x)", resource, rxmoon16_period_lo);
    evReg.Write (RXMN0OSHI,  resource, rxmoon16_offset_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0OSHI, %d, 0x%08x)", resource, rxmoon16_offset_hi);
    evReg.Write (RXMN0OSLO,  resource, rxmoon16_offset_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0OSLO, %d, 0x%08x)", resource, rxmoon16_offset_lo);
    evReg.Write (RXMN0PHHI,  resource, rxmoon16_phase_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0PHHI, %d, 0x%08x)", resource, rxmoon16_phase_hi);
    evReg.Write (RXMN0PHLO,  resource, rxmoon16_phase_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN0PHLO, %d, 0x%08x)", resource, rxmoon16_phase_lo);

    // Receive Channel Moon Anticipator (20 bit domain)
    // Phases programmed as BEFORE MOON
    // RXMOON1  (rxmoon20)
    const unsigned int rxmoon20_period_lo = moons.moon20_period & EVr_LAPIS_RXMOON1_PER_LO_MASK;
    const unsigned int rxmoon20_period_hi = (moons.moon20_period >> 16) & EVr_LAPIS_RXMOON1_PER_HI_MASK;
    const unsigned int rxmoon20_offset_lo = moons.moon20_rx_offset & EVr_LAPIS_RXMOON1_OFF_LO_MASK;
    const unsigned int rxmoon20_offset_hi = (moons.moon20_rx_offset >> 16) & EVr_LAPIS_RXMOON1_OFF_HI_MASK;
    const unsigned int rxmoon20_phase_lo  = moons.moon20_rx_phase & EVr_LAPIS_RXMOON1_PH_LO_MASK;
    const unsigned int rxmoon20_phase_hi  = (moons.moon20_rx_phase >> 16) & EVr_LAPIS_RXMOON1_PH_HI_MASK;

    evReg.Write (RXMN1PERHI, resource, rxmoon20_period_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1PERHI, %d, 0x%08x)", resource, rxmoon20_period_hi);
    evReg.Write (RXMN1PERLO, resource, rxmoon20_period_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1PERLO, %d, 0x%08x)", resource, rxmoon20_period_lo);
    evReg.Write (RXMN1OSHI,  resource, rxmoon20_offset_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1OSHI, %d, 0x%08x)", resource, rxmoon20_offset_hi);
    evReg.Write (RXMN1OSLO,  resource, rxmoon20_offset_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1OSLO, %d, 0x%08x)", resource, rxmoon20_offset_lo);
    evReg.Write (RXMN1PHHI,  resource, rxmoon20_phase_hi);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1PHHI, %d, 0x%08x)", resource, rxmoon20_phase_hi);
    evReg.Write (RXMN1PHLO,  resource, rxmoon20_phase_lo);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (RXMN1PHLO, %d, 0x%08x)", resource, rxmoon20_phase_lo);

    evReg.Write (SRX40LAT, resource, moons.moon40_rx_latency);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SRX40LAT, %d, 0x%08x)", resource, moons.moon40_rx_latency);

    // oob latency correction
    evReg.Write (SOOBDLY, resource, moons.oob_sysclks);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SOOBDLY, %d, 0x%08x)", resource, moons.oob_sysclks);

    // track latency correction
    evReg.Write (STRACKCTL, resource, EVr_SERDES_TRACKING_SEL_SELF |
                                      EVr_SERDES_TRACKING_LAT_WE |
                                      (EVr_SERDES_TRACKING_LAT_MASK & moons.track_40eui));
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (STRACKCTL, %d, 0x%08x)", resource, (EVr_SERDES_TRACKING_SEL_SELF |
                                                                                                                       EVr_SERDES_TRACKING_LAT_WE |
                                                                                                                       (EVr_SERDES_TRACKING_LAT_MASK & moons.track_40eui)));

    // Program the train timer in the Lapis (this could be set at init)
    evReg.Write (CMNCTL2, resource, EVr_LAPIS_TRAIN_TIMER_WINDOW);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (CMNCTL2, %d, 0x%08x)", resource, EVr_LAPIS_TRAIN_TIMER_WINDOW);

    // SD MOON PHASE FOR LAPIS MOON-GATED WRITES
    // The SP_TD_LAPIS_PHASE needs to be programmed by time domain
    // to match up with the phase used by LAPIS's RXMOON0 moon anticipator
    // This is so that (given hold time guaranteed by processing the write
    // in SD) there is ample setup time to the RXMOON0 phase when this
    // this feature is used to write the RXMOON0_VALID bit to start
    // the Lapis RX fifos.
    const unsigned int sd_lapis_phase = ((moons.moon16_rx_phase * 16) / 40);
    evReg.Write (SLAPPHASE, resource, sd_lapis_phase);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetMoonRegisters () - Write (SLAPPHASE, %d, 0x%08x)", resource, sd_lapis_phase);
} // HsioTiming::SetMoonRegisters ()

// ---------------------------------------------------------------------------
// Method to get the last programmed RefClkPeriod value for given hsio resource
// Note: Operates on HSIO board (32 resource) modularity
// ---------------------------------------------------------------------------
double HsioTiming::
GetHsioRefClkPeriod (const int resource) const
{
    double return_value = TR_NO_FLOAT;
    const int boardIndex = HSIOSupport::ConvertResourceToBoardIndex (resource);
    if ((boardIndex >= 0) && (boardIndex < MaxPhysicalInstrumentsPerSystem)) {
        return_value = HsioRefClkPeriods[boardIndex];
    } // if ((boardIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::GetHsioRefClkPeriod ()

// ---------------------------------------------------------------------------
// Method to cache the newly programmed RefClkPeriod value for given hsio resource
// Note: Operates on HSIO board (32 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
SetHsioRefClkPeriod (const int resource, const double refClockPeriod)
{
    const int boardIndex = HSIOSupport::ConvertResourceToBoardIndex (resource);
    if ((boardIndex >= 0) && (boardIndex < MaxPhysicalInstrumentsPerSystem)) {
        if (HsioRefClkPeriods[boardIndex] != refClockPeriod) {
            HsioRefClkChanged += boardIndex; // set to true
            HsioRefClkPeriods[boardIndex] = refClockPeriod;
            TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetHsioRefClkPeriod (%d (boardIndex = %d), %g)", resource, boardIndex, refClockPeriod);
        } // if (HsioRefClkPeriods[boardIndex] != refClockPeriod)
    } // if ((boardIndex >= 0) && ...)
} // HsioTiming::SetHsioRefClkPeriod ()

// ---------------------------------------------------------------------------
// Method to get the last programmed HsUiPeriod value for given Sd/Lapis
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
double HsioTiming::
GetHsioHsUiPeriod (const int lapisIndex)
{
    double return_value = TR_NO_FLOAT;
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        return_value = HsioHsUiPeriods[lapisIndex];
    } // if ((lapisIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::GetHsioHsUiPeriod ()

// ---------------------------------------------------------------------------
// Method to cache the newly programmed HsUiPeriod value
// ---------------------------------------------------------------------------
void HsioTiming::
SetHsioHsUiPeriod (const int lapisIndex, const double hsio_hsui_period)
{
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        HsioHsUiPeriods[lapisIndex] = hsio_hsui_period;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetHsioHsUiPeriod (%d, %g)", lapisIndex, hsio_hsui_period);
    } // if ((lapisIndex >= 0) && ...)
} // HsioTiming::SetHsioHsUiPeriod ()

// ---------------------------------------------------------------------------
// Method to get the last M/N/SubRate value for given hsio resource
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
int HsioTiming::
GetHsioMNSubRateValue (const int resource) const
{
    int return_value = 0;
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        return_value = Hsio_M_N_SubRates[lapisIndex];
    } // if ((lapisIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::GetHsioMNSubRateValue ()

// ---------------------------------------------------------------------------
// Method to set the last M/N/SubRate value for given hsio resource
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
SetHsioMNSubRateValue (const int resource, const int hsio_lapis_mnsubrate_value)
{
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        HsioLapisUsageArray += lapisIndex; // Update the LapisUsageArray to indicate Lapis programmed
        if (Hsio_M_N_SubRates[lapisIndex] != hsio_lapis_mnsubrate_value) {
            HsioRatioChanged += lapisIndex; // set to true
            Hsio_M_N_SubRates[lapisIndex] = hsio_lapis_mnsubrate_value;
            TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioTiming::SetHsioMNSubRateValue (%d (lapisIndex = %d), 0x%08x)", resource, lapisIndex, hsio_lapis_mnsubrate_value);
        } // if (Hsio_M_N_SubRates[lapisIndex] != hsio_lapis_mnsubrate_value)
    } // if ((boardIndex >= 0) && ...)
} // HsioTiming::SetHsioMNSubRateValue ()

// ---------------------------------------------------------------------------
// Method to get the Hsio RefClk change flag for given hsio resource
// Note: Operates on HSIO board (32 resource) modularity
// ---------------------------------------------------------------------------
bool HsioTiming::
HasHsioRefClkChanged (const int resource) const
{
    bool return_value = false;
    const int boardIndex = HSIOSupport::ConvertResourceToBoardIndex (resource);
    if ((boardIndex >= 0) && (boardIndex < MaxPhysicalInstrumentsPerSystem)) {
        return_value = HsioRefClkChanged[boardIndex];
    } // if ((boardIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::HasHsioRefClkChanged ()

// ---------------------------------------------------------------------------
// Method to get the Lapis M/N/SubRate ratio change flag for given hsio resource
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
bool HsioTiming::
HasHsioRatioChanged (const int resource) const
{
    bool return_value = false;
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        return_value = HsioRatioChanged[lapisIndex];
    } // if ((boardIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::HasHsioRatioChanged ()

// ---------------------------------------------------------------------------
// Method to check and see if channels in this Lapis need to be launched into HKA.
// If a test resource within this Lapis was not previously programmed, this
// flag would be set.
// ---------------------------------------------------------------------------
bool HsioTiming::
IsHsioLapisLaunchNeeded (const int lapisIndex)
{
    if (CheckLapisLaunchNeeded) {
        CheckLapisLaunchNeeded = false;
        int first = HsioPrevResourceList.first();
        if (HsioResourceList.first() < first)
            first = HsioResourceList.first();

        int last =  HsioPrevResourceList.last();
        if (HsioResourceList.last() > last)
            last = HsioResourceList.last();

        for (int resInstance = first; resInstance <= last; resInstance++) {
            if (HsioResourceList[resInstance] != HsioPrevResourceList[resInstance]) {
                int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resInstance, true);
                HsioLapisLaunchNeeded += lapisIndex;
            }
        }
    }

    bool return_value = false;
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        return_value = HsioLapisLaunchNeeded[lapisIndex];
    } // if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem))
    return (return_value);
} // HsioTiming::IsHsioLapisLaunchNeeded ()

// ---------------------------------------------------------------------------
// Method to get the Lapis usage flag for given hsio resource
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
bool HsioTiming::
HasHsioLapisUsed (const int resource) const
{
    bool return_value = false;
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if ((lapisIndex >= 0) && (lapisIndex < MaxLapisPerSystem)) {
        return_value = HsioLapisUsageArray[lapisIndex];
    } // if ((boardIndex >= 0) && ...)
    return (return_value);
} // HsioTiming::HasHsioLapisUsed ()

// ---------------------------------------------------------------------------
// Method to reset the Lapis usage flag
// Used at the end of clock programming to clear all board dirty usage bits
// Also called at the end-of-test-program reset to clear the cache
// ---------------------------------------------------------------------------
void HsioTiming::
ResetLapisUsageArray (const bool endOfTestReset)
{
    HsioPrevResourceList = 0;
    HsioPrevResourceList |= HsioResourceList;

    if (endOfTestReset == true) {
        for (int ii = 0; ii < MaxPhysicalInstrumentsPerSystem; ii++) {
            HsioRefClkPeriods[ii] = TR_NO_FLOAT;
        } // for (int ii = 0; ...)
        for (int ii = 0; ii < MaxLapisPerSystem; ii++) {
            HsioHsUiPeriods[ii] = TR_NO_FLOAT;
            Hsio_M_N_SubRates[ii] = 0;
        } // for (int ii = 0; ...)
        HsioPrevResourceList = 0;
    } // if (endOfTestReset == true)

    CheckLapisLaunchNeeded = true;
    HsioLapisLaunchNeeded = 0;
    HsioRefClkChanged = 0;
    HsioRatioChanged = 0;
    HsioLapisUsageArray = 0;
    HsioResourceList = 0;
} // HsioTiming::ResetLapisUsageArray ()

// ---------------------------------------------------------------------------
// Method to get a copy of the Lapis usage array HsioResourceList
// Used by external program to access usage status of resources
// ---------------------------------------------------------------------------
void HsioTiming::
CopyLapisUsageArray (LTXC::Cosmos::BitMask &dest)
{
    dest.clear();
    dest |= HsioResourceList;
} // HsioTiming::CopyLapisUsageArray ()

// ---------------------------------------------------------------------------
// Method to update the HSIO tester resource usage (HsioResourceList) for the given Pgid
// Used for identifying the resources to launch to HomeKeepAlive after the clock programming
// ---------------------------------------------------------------------------
void HsioTiming::
UpdateHsioResourceListUsage (const utl_IPinML &iPins)
{
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop (iPins, HsioIterator::hsio_resource_grp_2);  // fmt002, one bit per P/N usage
    while ((resource = Loop.Next ()) != NO_MORE_RESOURCES) {
        HsioResourceList += Loop.GetInstance (); // set to 1
    } // while ((resource = Loop.Next ()) != NO_MORE_RESOURCES)

    CheckLapisLaunchNeeded = true;
} // HsioTiming::UpdateHsioResourceListUsage ()

// ---------------------------------------------------------------------------
// Method to return the tester resource (FMT002) usage for lapisIndex
//
// '1' indicates valid usage
// '0' indicates no    usage
//
// +-----------------------+
// | R  T  R  T  R  T  R  T|
// | X  X  X  X  X  X  X  X|
// | 3  3  2  2  1  1  0  0|
// +-----------+-----------+
//   7  6  5  4  3  2  1  0
//
// ---------------------------------------------------------------------------
int HsioTiming::
GetLapisChannelUsage (const int lapisIndex)
{
    int lapisChannelUsage = 0;
    int normalized_starting_lapis_resource = lapisIndex * HSIO_NUM_RESOURCES_PER_SD;
    for (int ii = 0; ii < HSIO_NUM_RESOURCES_PER_LAPIS; ii++) {
        int normalized_lapis_tch = normalized_starting_lapis_resource + ii;
        if (HsioResourceList[normalized_lapis_tch]) {
            // Merge (P+N) together as single bit
            lapisChannelUsage |= (0x1 << (ii >> 1));
        } // if (HsioResourceList[normalized_lapis_tch])
    } // for (int ii = 0; ...)
    return (lapisChannelUsage);
} // HsioTiming::GetLapisChannelUsage ()

// ---------------------------------------------------------------------------
// Method to convert the LapisChannelUsage for SLNCHCTL programming
// Note: Input lapis_channel_usage expected in the following format
//
// '1' indicates valid usage
// '0' indicates no    usage
//
// +-----------------------+
// | R  T  R  T  R  T  R  T|
// | X  X  X  X  X  X  X  X|
// | 3  3  2  2  1  1  0  0|
// +-----------+-----------+
//   7  6  5  4  3  2  1  0
//
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int HsioTiming::
CovertLapisChannelsForSLNCHCTL (const int lapisChannelUsage, const bool add_wp)
{
    int return_SLNCHCTL_channel_value = 0;
    // Convert the TX channels to corresponding SLNCHCTL enable
    if (lapisChannelUsage & 0x1) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX0_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x4) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX1_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x10) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX2_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x40) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX3_LAUNCH_ENABLE;
    }
    // Convert the RX channels to corresponding SLNCHCTL enable
    if (lapisChannelUsage & 0x2) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX0_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x8) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX1_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x20) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX2_LAUNCH_ENABLE;
    }
    if (lapisChannelUsage & 0x80) {
        return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX3_LAUNCH_ENABLE;
    }
    return (return_SLNCHCTL_channel_value);
} // HsioTiming::CovertLapisChannelsForSLNCHCTL ()

// ---------------------------------------------------------------------------
// Dump of last used SD/Lapis clock registers for debug purpose
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
LapisDumpRegisters () const
{
    // std::cout << "HsioPrevResourceList: " << HsioPrevResourceList << std::endl;
    int MaxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    for (int boardIndex = 0; boardIndex < MaxPhysicalInstrumentsPerSystem; boardIndex++) {
        int boardFirstResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex);
        for (int boardLapisIndex = 0; boardLapisIndex < HSIO_NUM_LAPIS_PER_INSTRUMENT; boardLapisIndex++) {
            int lapisIndex = (boardIndex * HSIO_NUM_LAPIS_PER_INSTRUMENT) + boardLapisIndex;
            int lapisFirstResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex);
            int lapisFirstNormalizedResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex, true);
            int lapisLastNormalizedResource = lapisFirstNormalizedResource + HSIO_NUM_RESOURCES_PER_LAPIS;
            // std::cout << "lapisFirstResource = " << lapisFirstResource << ", lapisFirstNormalizedResource = " << lapisFirstNormalizedResource << std::endl;
            for (int res = lapisFirstNormalizedResource; res < lapisLastNormalizedResource; ++res) {
                if (HsioPrevResourceList[res]) {
                    double boardRefClkPeriod = GetHsioRefClkPeriod (boardFirstResource);
                    LapisDumpRegisters (lapisFirstResource, boardRefClkPeriod);
                    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_30, 0, "\nError status = %d for lapis %d", GetFirstError (lapisFirstResource), lapisIndex);
                    break; // out of for (int res = lapisFirstResource; ...) loop
                } // if (HsioPrevResourceList[res])
            } // if (HasHsioLapisUsed (lapisFirstResource))
        } // for (int boardLapisIndex = 0; ...)
    } //  for (int boardIndex = 0; ...)
} // HsioTiming::LapisDumpRegisters ()

// ---------------------------------------------------------------------------
// Dump of SD/Lapis clock registers for debug purpose
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
void HsioTiming::
LapisDumpRegisters (const int lapisFirstResource, const double ddsPer) const
{
    std::cerr << "\nLapis first error code: " << GetFirstError (lapisFirstResource) << std::endl;
    // dump lapii registers.
    std::cerr << std::dec;
    std::cerr << "\nLapis FMT016 Register settings - lapisFirstResource " << lapisFirstResource << std::endl;
    std::cerr << "-------------------------------------------------------------" << std::endl;
    std::cerr << std::hex;
    std::cerr << "SDCMCSR                   (SDCMCSR)       = " << evReg.Read (SDCMCSR,    lapisFirstResource) << std::endl;
    std::cerr << "ID_LO                     (IDLO)          = " << evReg.Read (IDLO,       lapisFirstResource) << std::endl;
    std::cerr << "ID_HI                     (IDHI)          = " << evReg.Read (IDHI,       lapisFirstResource) << std::endl;
    std::cerr << "PROTOCOL_LO               (PROTOCLLO)     = " << evReg.Read (PROTOCLLO,  lapisFirstResource) << std::endl;
    std::cerr << "PROTOCOL_HI               (PROTOCLHI)     = " << evReg.Read (PROTOCLHI,  lapisFirstResource) << std::endl;
    std::cerr << "MODE_LO                   (MDLO)          = " << evReg.Read (MDLO,       lapisFirstResource) << std::endl;
    std::cerr << "MODE_HI                   (MDHI)          = " << evReg.Read (MDHI,       lapisFirstResource) << std::endl;
    std::cerr << "DIAGNOSTIC_LO             (DIAGLO)        = " << evReg.Read (DIAGLO,     lapisFirstResource) << std::endl;
    std::cerr << "DIAGNOSTIC_HI             (DIAGHI)        = " << evReg.Read (DIAGHI,     lapisFirstResource) << std::endl;
    std::cerr << "COMMON_CTRL0              (CMNCTL0)       = " << evReg.Read (CMNCTL0,    lapisFirstResource) << std::endl;
    std::cerr << "COMMON_CTRL1              (CMNCTL1)       = " << evReg.Read (CMNCTL1,    lapisFirstResource) << std::endl;
    std::cerr << "COMMON_CTRL2              (CMNCTL2)       = " << evReg.Read (CMNCTL2,    lapisFirstResource) << std::endl;
    std::cerr << "SIGDET_MASK               (SIGDETMSK)     = " << evReg.Read (SIGDETMSK,  lapisFirstResource) << std::endl;
    std::cerr << "CDRLOCK_MASK              (CDRLOCKMSK)    = " << evReg.Read (CDRLOCKMSK, lapisFirstResource) << std::endl;
    std::cerr << "COMMON_PICTRL             (CMNPICTL)      = " << evReg.Read (CMNPICTL,   lapisFirstResource) << std::endl;
    std::cerr << "POWER_MGMT                (POWERMGMT)     = " << evReg.Read (POWERMGMT,  lapisFirstResource) << std::endl;
    std::cerr << "SERDES_VCAL               (SDVCAL)        = " << evReg.Read (SDVCAL,     lapisFirstResource) << std::endl;
    std::cerr << "SERDES_RCAL               (SDRCAL)        = " << evReg.Read (SDRCAL,     lapisFirstResource) << std::endl;
    std::cerr << "LVDS1_RCAL                (LVDS1RCAL)     = " << evReg.Read (LVDS1RCAL,  lapisFirstResource) << std::endl;
    std::cerr << "LVDS2_RCAL                (LVDS2RCAL)     = " << evReg.Read (LVDS2RCAL,  lapisFirstResource) << std::endl;
    std::cerr << "LANE_SELECT               (LNSEL)         = " << evReg.Read (LNSEL,      lapisFirstResource) << std::endl;
    std::cerr << "MASTER_SELECT             (MASTERSEL)     = " << evReg.Read (MASTERSEL,  lapisFirstResource) << std::endl;
    std::cerr << "SYNTH_CONTROL             (SYNTHCTRL)     = " << evReg.Read (SYNTHCTRL,  lapisFirstResource) << std::endl;
    std::cerr << "SYNTH_FREQ                (SYNTHFREQ)     = " << evReg.Read (SYNTHFREQ,  lapisFirstResource) << std::endl;
    std::cerr << "SYNTH_OFFSET              (SYNTHOS)       = " << evReg.Read (SYNTHOS,    lapisFirstResource) << std::endl;
    std::cerr << "SYNTH_MOON_LO             (SYNTHMNLO)     = " << evReg.Read (SYNTHMNLO,  lapisFirstResource) << std::endl;
    std::cerr << "SYNTH_MOON_HI             (SYNTHMNHI)     = " << evReg.Read (SYNTHMNHI,  lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_PER_LO           (MNSNCPERLO)    = " << evReg.Read (MNSNCPERLO, lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_PER_HI           (MNSNCPERHI)    = " << evReg.Read (MNSNCPERHI, lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_OFFSET_LO        (MNSNCOSLO)     = " << evReg.Read (MNSNCOSLO,  lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_OFFSET_HI        (MNSNCOSHI)     = " << evReg.Read (MNSNCOSHI,  lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_ONPHASE_LO       (MNSNCONPLO)    = " << evReg.Read (MNSNCONPLO, lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_ONPHASE_HI       (MNSNCONPHI)    = " << evReg.Read (MNSNCONPHI, lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_PHASEOFF_LO      (MNSNCPHOLO)    = " << evReg.Read (MNSNCPHOLO, lapisFirstResource) << std::endl;
    std::cerr << "MOONSYNC_PHASEOFF_HI      (MNSNCPHOHI)    = " << evReg.Read (MNSNCPHOHI, lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_PER_LO             (TXMNPERLO)     = " << evReg.Read (TXMNPERLO,  lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_PER_HI             (TXMNPERHI)     = " << evReg.Read (TXMNPERHI,  lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_OFFSET_LO          (TXMNOSLO)      = " << evReg.Read (TXMNOSLO,   lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_OFFSET_HI          (TXMNOSHI)      = " << evReg.Read (TXMNOSHI,   lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_PHASE_LO           (TXMNPHLO)      = " << evReg.Read (TXMNPHLO,   lapisFirstResource) << std::endl;
    std::cerr << "TXMOON_PHASE_HI           (TXMNPHHI)      = " << evReg.Read (TXMNPHHI,   lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_PER_LO            (RXMN0PERLO)    = " << evReg.Read (RXMN0PERLO, lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_PER_HI            (RXMN0PERHI)    = " << evReg.Read (RXMN0PERHI, lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_OFFSET_LO         (RXMN0OSLO)     = " << evReg.Read (RXMN0OSLO,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_OFFSET_HI         (RXMN0OSHI)     = " << evReg.Read (RXMN0OSHI,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_PHASE_LO          (RXMN0PHLO)     = " << evReg.Read (RXMN0PHLO,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON0_PHASE_HI          (RXMN0PHHI)     = " << evReg.Read (RXMN0PHHI,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_PER_LO            (RXMN1PERLO)    = " << evReg.Read (RXMN1PERLO, lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_PER_HI            (RXMN1PERHI)    = " << evReg.Read (RXMN1PERHI, lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_OFFSET_LO         (RXMN1OSLO)     = " << evReg.Read (RXMN1OSLO,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_OFFSET_HI         (RXMN1OSHI)     = " << evReg.Read (RXMN1OSHI,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_PHASE_LO          (RXMN1PHLO)     = " << evReg.Read (RXMN1PHLO,  lapisFirstResource) << std::endl;
    std::cerr << "RXMOON1_PHASE_HI          (RXMN1PHHI)     = " << evReg.Read (RXMN1PHHI,  lapisFirstResource) << std::endl;
    std::cerr << "\nDDS Freq (MHz) = "                          << (1.0 / (ddsPer * 1e6))
              << "  period in ps = "                            << (ddsPer * 1e12) << std::endl;

    // Start the freq. counter for debug
    evReg.Write (SSCCNTCSR, lapisFirstResource, 0x4000 | (1000 << 1));     // 1000 counts of 33.33MHz clk
    evReg.Write (SSCCNTCSR, lapisFirstResource, (0x01));                   // Tell the counter to go
    double timeout = .10;   // .1 second time out value.
    double endtime = ev_GetTime () + timeout;
    while (ev_GetTime () < endtime) { sched_yield (); }
    int sysclkCount = evReg.Read (SSCCNTCSR, lapisFirstResource);  // Read back

    sysclkCount >>= 15;
    double sysPer = (double)(1000 * 30) / (double)sysclkCount;
    std::cerr << "\nSYS CLK Freq (MHz) = " << (1000 / sysPer) << "  period (ns) =  " << sysPer << std::endl;

    for (int lapisResourceOffset = 0; lapisResourceOffset < HSIO_NUM_RESOURCES_PER_LAPIS; lapisResourceOffset += 2) {
        int lapisResource = lapisFirstResource + lapisResourceOffset;
        std::cerr << std::dec;
        std::cerr << "\nLapis FMT002 Register settings - resource " << lapisResource << std::endl;
        std::cerr << "-------------------------------------------------------------" << std::endl;
        std::cerr << std::hex;
        std::cerr << "LANE_CTRL0                (LNCTRL0)       = " << evReg.Read (LNCTRL0,   lapisResource) << std::endl;
        std::cerr << "LANE_CTRL1                (LNCTRL1)       = " << evReg.Read (LNCTRL1,   lapisResource) << std::endl;
        std::cerr << "LANE_PWR_MGMT             (LNPWRMGMT)     = " << evReg.Read (LNPWRMGMT, lapisResource) << std::endl;
        std::cerr << "LANE_LOOP                 (LANELOOP)      = " << evReg.Read (LANELOOP,  lapisResource) << std::endl;
        std::cerr << "LANE_SERDES_BIST          (LNSDBIST)      = " << evReg.Read (LNSDBIST,  lapisResource) << std::endl;
        std::cerr << "LANE_CDM_BIST             (LNCDMBIST)     = " << evReg.Read (LNCDMBIST, lapisResource) << std::endl;
        std::cerr << "LANE_PICTRL0              (LNPICTRL0)     = " << evReg.Read (LNPICTRL0, lapisResource) << std::endl;
        std::cerr << "LANE_PICTRL1              (LNPICTRL1)     = " << evReg.Read (LNPICTRL1, lapisResource) << std::endl;
        std::cerr << "LANE_PICTRL2              (LNPICTRL2)     = " << evReg.Read (LNPICTRL2, lapisResource) << std::endl;
        std::cerr << "LANE_PICTRL3              (LNPICTRL3)     = " << evReg.Read (LNPICTRL3, lapisResource) << std::endl;
        std::cerr << "LANE_TXCTRL0              (LNTXCTL0)      = " << evReg.Read (LNTXCTL0,  lapisResource) << std::endl;
        std::cerr << "LANE_RXCTRL0              (LNRXCTL0)      = " << evReg.Read (LNRXCTL0,  lapisResource) << std::endl;
        std::cerr << "LANE_RXCTRL1              (LNRXCTL1)      = " << evReg.Read (LNRXCTL1,  lapisResource) << std::endl;
    } // for (int lapisResourceOffset = 0; ...)
    std::cerr << std::dec << std::endl;
} // HsioTiming::LapisDumpRegisters ()

// ---------------------------------------------------------------------------
// Sets the first error for given Sd/Lapis resource clock programming, if not set
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// ---------------------------------------------------------------------------
int HsioTiming::
SetFirstError (const int resource, const int err, const bool boardLevel)
{
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if (lapisIndex != -1) {
        if (ErrorFlags[lapisIndex] == 0) {
            ErrorFlags[lapisIndex] = err;
        } // if (ErrorFlags[lapisIndex] == 0)
        if (boardLevel) {
            // Update the error flag for lapisIndex + 1 as well
            if (ErrorFlags[lapisIndex + 1] == 0) {
                ErrorFlags[lapisIndex + 1] = err;
            } // if (ErrorFlags[lapisIndex + 1] == 0)
        } // if (boardLevel)
    } // if (lapisIndex != -1)
    // Update the global first error flag as well
    return (SetFirstError (err));
} // HsioTiming::SetFirstError ()

// ---------------------------------------------------------------------------
// Returns the first error detected on Sd/Lapis clock programming for given resource
// Note: Operates on HSIO SD/Lapis (16 resource) modularity
// When boardLevel == true, it returns first error status for the entier board
// ---------------------------------------------------------------------------
int HsioTiming::
GetFirstError (const int resource, const bool boardLevel) const
{
    int error = 0;
    const int lapisIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
    if (lapisIndex != -1) {
        error = ErrorFlags[lapisIndex];
        if ((boardLevel) && (error == 0)) {
            // Update the error flag for lapisIndex + 1 as well
            error = ErrorFlags[lapisIndex + 1];
        } // if ((boardLevel) && ...)
    } // if (lapisIndex != -1)
    return (error);
} // HsioTiming::GetFirstError ()

// ---------------------------------------------------------------------------
// Method to clear the error flags for timing setup which needs reprogramming
// ---------------------------------------------------------------------------
void HsioTiming::
ClearFirstError ()
{
    // Clear the global first error flag as well
    ErrorFlag = 0;
    // Clear the error flag for each Lapis which is marked dirty for update
    for (int boardIndex = 0; boardIndex < MaxPhysicalInstrumentsPerSystem; boardIndex++) {
        bool boardRefClockChanged = HsioRefClkChanged[boardIndex];
        for (int boardLapisIndex = 0; boardLapisIndex < HSIO_NUM_LAPIS_PER_INSTRUMENT; boardLapisIndex++) {
            int lapisIndex = (boardIndex * HSIO_NUM_LAPIS_PER_INSTRUMENT) + boardLapisIndex;
            bool hsioLapisUsed = HsioLapisUsageArray[lapisIndex];
            if (hsioLapisUsed) {
                bool lapisRatioChanged = HsioRatioChanged[lapisIndex];
                if ((boardRefClockChanged) || (lapisRatioChanged)) {
                    ErrorFlags[lapisIndex] = 0;
                } // if ((boardRefClockChanged) || ...)
            } // if (hsioLapisUsed)
        } // for (int boardLapisIndex = 0; ...)
    } // for (int boardIndex = 0; ...)
} // HsioTiming::ClearFirstError ()

// ---------------------------------------------------------------------------

int HsioTiming::
GetMclHandle (const int wfcId) const
{
    typedef std::map<int, int>::const_iterator WFCompilerMclHandlesIter;
    WFCompilerMclHandlesIter it = WFCompilerMclHandles.find (wfcId);
    if (it != WFCompilerMclHandles.end()) {
        return (it->second);
    }
    return (-1);
} // HsioTiming::GetMclHandle ()

// ---------------------------------------------------------------------------

void HsioTiming::
SetMclHandle (const int wfcId, int mclHandle)
{
    WFCompilerMclHandles.insert(std::make_pair(wfcId, mclHandle));
} // HsioTiming::SetMclHandle ()

// ---------------------------------------------------------------------------
