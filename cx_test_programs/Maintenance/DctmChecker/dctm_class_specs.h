//-----------------------------------------------------------------------------
//
//  Module : dctm_class_specs.hxx
//  Purpose:  Header for DctmSpecs class
//
//-----------------------------------------------------------------------------
// Class to contain all of the dctm specifications
//


#ifndef _DCTM_SPECS_HXX_
#define _DCTM_SPECS_HXX_

//#include <IDrivers/IDrivers.h>

#include <diagDlogHelper.h>

//////////////////////////////////////////////////////////
// Specifiction Table Definitions
/////////////////////////////////////////////////////////

// DCTM Specification Enum
enum DctmDCCheckerSpecEnum
{
    // DC Meter Specs
    DCTM_SPEC_CK_DS,
    // DC Source Specs
    DCTM_SPEC_CK_DM,
    // DC Source&Meter Specs
    DCTM_SPEC_CK_DSM,
    DCTM_SPEC_CK_DNUM,
    DCTM_SPEC_CK_DUNKNOWN
};
enum DctmDCCalVfySpecEnum
{
    // DC Source Specs
    DCTM_SPEC_CV_DS_DLWC,   //	Calibratable,FS,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_DCS,    //	Stability,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_DCD,    //	Drift,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCR,    //	Rejection,ComMode,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCR,    //	Rejection,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCO,    //	Offset,ComMode,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCO,    //	Offset,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCOF,   //	CalFactor,Offset,ComMode,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCOF,   //	CalFactor,Offset,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCG,    //	Gain,ComMode,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCG,    //	Gain,ComMode,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCGF,   //	CalFactor,ComMode,Gain,DC,Src,Diff
    DCTM_SPEC_CV_DS_DCGF,   //	CalFactor,ComMode,Gain,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCL,    //	Multi-point Linearity,ComMode,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCL,    //	Multi-point Linearity,DC,ComMode,Src,Diff
    DCTM_SPEC_CV_DS_DOC,    //	Offset,CoarseDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_DO,     //	Offset,DC,Src,Diff
    DCTM_SPEC_CV_DS_DOF,    //	CalFactor,Offset,CoarseDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_DGC,    //	Gain,CoarseDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_DG,     //	Gain,DC,Src,Diff
    DCTM_SPEC_CV_DS_DGF,    //	CalFactor,Gain,CoarseDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_DM,     //	GainMatch,FineDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_DMF,    //	CalFactor,MatchGain,FineDAC,DC,Src,Diff
    DCTM_SPEC_CV_DS_POC,    //	Offset,CoarseDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PO,     //	Offset,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_POF,    //	CalFactor,Offset,CoarseDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PGC,    //	Gain,CoarseDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PG,     //	Gain,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PGF,    //	CalFactor,Gain,CoarseDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PM,     //	GainMatch,FineDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PMF,    //	CalFactor,MatchGain,FineDAC,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DL,     //	Multi-Pnt,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_DLW,    //	WorstCase,FS,DVM,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_PL,     //	FS,Multi-Pnt,Lin,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PLW,    //	WorstCase,FS,DVM,Lin,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DDL,    //	DNL2INL,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_DDLW,   //	WorstCase,FS,DNL2INL,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_PDL,    //	DNL2INL,Lin,DAC,Src
    DCTM_SPEC_CV_DS_DML,    //	MajCarry,Lin,DAC,Src
    DCTM_SPEC_CV_DS_DVL,    //	FS,DVM,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_DVLW,   //	WorstCase,FS,DVM,Lin,DC,Src,Diff
    DCTM_SPEC_CV_DS_PVL,    //	FS,DVM,Lin,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PVLW,   //	WorstCase,FS,DVM,Lin,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_PCOA,   //	Offset,ComMode,AfterLinCal,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCOA,   //	Offset,ComMode,AfterLinCal,DC,Src,Diff
    DCTM_SPEC_CV_DS_PCOAF,  //	CalFactor,Offset,ComMode,AfterLinCal,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_DCOAF,  //	CalFactor,Offset,ComMode,AfterLinCal,DC,Src,Diff
    DCTM_SPEC_CV_DS_DOA,    //	Offset,AfterLinCal,DC,Src,Diff
    DCTM_SPEC_CV_DS_DOAF,   //	CalFactor,Offset,AfterLinCal,DC,Src,Diff
    DCTM_SPEC_CV_DS_POA,    //	Offset,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_POAF,   //	CalFactor,Offset,AfterLinCal,DC,Src,PsDiff
    DCTM_SPEC_CV_DS_AL,     //	Lin,Compare2Ch,WorstCase
    DCTM_SPEC_CV_DS_AD1L,   //	DNL,WorstCase
    DCTM_SPEC_CV_DS_AD2L,   //	DNL,WorstCase
    // DC Meter Specs
    DCTM_SPEC_CV_DM_OHC,    //	CAL,Hi,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OHCF,   //	CAL Factor,Hi,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OLCF,   //	CAL Factor,Lo,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OHVS,   //	Verify,Hi,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OLVS,   //	Verify,Lo,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OHCS,   //	Char,Hi,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_OLCS,   //	Char,Lo,Offset,DC,Mtr
    DCTM_SPEC_CV_DM_CHCF,   //	CAL Factor,Hi,CM,DC,Mtr
    DCTM_SPEC_CV_DM_CLCF,   //	CAL Factor,Lo,CM,DC,Mtr
    DCTM_SPEC_CV_DM_CHVC,   //	Verify Spec,Hi,CM,DC,Mtr,SCM
    DCTM_SPEC_CV_DM_CLVC,   //	Verify Spec,Lo,CM,DC,Mtr,SCM
    DCTM_SPEC_CV_DM_CHVS,   //	Verify Spec,Hi,CM,DC,Mtr,SS
    DCTM_SPEC_CV_DM_CLVS,   //	Verify Spec,Lo,CM,DC,Mtr,SS
    DCTM_SPEC_CV_DM_CHVD,   //	Verify Spec,Hi,CM,DC,Mtr,SSFDIFF
    DCTM_SPEC_CV_DM_CLVD,   //	Verify Spec,Lo,CM,DC,Mtr,SSFDIFF
    DCTM_SPEC_CV_DM_CHVCM,  //	Verify Spec,Hi,CM,DC,Mtr,SSFDIFFCM
    DCTM_SPEC_CV_DM_CLVCM,  //	Verify Spec,Lo,CM,DC,Mtr,SSFDIFFCM
    DCTM_SPEC_CV_DM_GHCF,   //	CAL Factor,Hi,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GLCF,   //	CAL Factor,Lo,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GHVP,   //	Verify Spec,Hi,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GLVP,   //	Verify Spec,Lo,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GHVD,   //	Verify Spec,Hi,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GLVD,   //	Verify Spec,Lo,Gain,DC,Mtr
    DCTM_SPEC_CV_DM_GVCOM,  //	Verify Spec,Hi,Gain,DC,Mtr,Comb
    DCTM_SPEC_CV_DM_HL,     //	Lin,DC,High Mtr
    DCTM_SPEC_CV_DM_HLW,    //	Worst,Lin,DC,Hi Mtr
    DCTM_SPEC_CV_DM_LL,     //	Lin,DC,Low Mtr
    DCTM_SPEC_CV_DM_LLW,    //	Worst,Lin,DC,Lo Mtr
    // DC Source&Meter Specs
    DCTM_SPEC_CV_DSM_DL,    //	Lin,Diff,DC,MsrRng2,Src
    DCTM_SPEC_CV_DSM_DLW,   //	Worst,Lin,Diff,DC,MsrRng2,Src
    DCTM_SPEC_CV_DSM_PL,    //	Lin,Pseudo,DC,MsrRng2,Src
    DCTM_SPEC_CV_DSM_PLW,   //	Worst,Lin,Pseudo,DC,MsrRng2,Src
    DCTM_SPEC_CV_DSM_DO,    //	Offset,Diff,DCSrcMsr
    DCTM_SPEC_CV_DSM_PO,    //	Offset,Pseudo,DCSrcMsr
    DCTM_SPEC_CV_DSM_DG,    //	Gain,Diff,DCSrcMsr
    DCTM_SPEC_CV_DSM_PG,    //	Gain,Pseudo,DCSrcMsr
    DCTM_SPEC_CV_DSM_CMRD,  //	CMRR,Diff,DCSrcMsr
    DCTM_SPEC_CV_DSM_CMRP,  //	CMRR,Pseudo,DCSrcMsr

    DCTM_SPEC_CV_DNUM,
    DCTM_SPEC_CV_DUNKNOWN
};

enum DctmACCheckerSpecEnum
{
    // AC Meter Specs
    DCTM_SPEC_CK_AM_CLP,
    DCTM_SPEC_CK_AM_CLN,

    DCTM_SPEC_CK_AM_DCRNG,      // AC meter range check with DC
    DCTM_SPEC_CK_AM_DCOLH,
    DCTM_SPEC_CK_AM_DCOLL,
    DCTM_SPEC_CK_AM_ACRNG,      // AC meter range check with AC
    DCTM_SPEC_CK_AM_SB,         // AC Meter SyncLine check
    DCTM_SPEC_CK_AM_FL,         // AC Meter Filter Check
    DCTM_SPEC_CK_AM_NRMS,       // AC Meter Noise Check
    DCTM_SPEC_CK_AM_OFF,        // AC Meter Offset
    DCTM_SPEC_CK_AM_FFTN,       // FFT Noise calculation 40Hz..200Khz
    DCTM_SPEC_CK_AM_FFTNA,      // FFT Noise calculation 40Hz..20Khz
    DCTM_SPEC_CK_AM_NAWG,       // FFT Noise calculation 20Hz..20Khz Aweight
    DCTM_SPEC_CK_AM_SPA,        // AC Meter Spurs Amplitude Check
    DCTM_SPEC_CK_AM_SPF,        // AC Meter Spurs Freq Check
    DCTM_SPEC_CK_AM_SAPA,       // AC Meter Spurs Amplitude Check 40Hz..22Khz
    DCTM_SPEC_CK_AM_SAPF,       // AC Meter Spurs Freq Check 40Hz..22Khz
    DCTM_SPEC_CK_AM_SAWG,       // AC Meter Spurs Amp Check 40Hz..22Khz Aweight
    DCTM_SPEC_CK_AM_SFWG,       // AC Meter Spurs Freq Check 40Hz..22Khz Aweight

    DCTM_SPEC_CK_AM_THDN,

    DCTM_SPEC_CK_NMD_NRMS,      // AC Null Meter Noise Check Full diff
    DCTM_SPEC_CK_NMD_OFF,       // AC Null Meter Offset  Full diff
    DCTM_SPEC_CK_NMD_FFTN,      // Null FFT Noise calculation Full diff
    DCTM_SPEC_CK_NMD_SPA,       // Null AC Meter Spurs Amplitude Check Full diff
    DCTM_SPEC_CK_NMD_SPF,       // Null AC Meter Spurs Freq Check Full diff
    DCTM_SPEC_CK_NMD_THDN,

    DCTM_SPEC_CK_NMP_NRMS,      // AC Null Meter Noise Check Pseudo diff
    DCTM_SPEC_CK_NMP_OFF,       // AC Null Meter Offset  Pseudo diff
    DCTM_SPEC_CK_NMP_FFTN,      // Null FFT Noise calculation Pseudo diff
    DCTM_SPEC_CK_NMP_SPA,       // Null AC Meter Spurs Amplitude Check Pseudo diff
    DCTM_SPEC_CK_NMP_SPF,       // Null AC Meter Spurs Freq Check Pseudo diff

    DCTM_SPEC_CK_ANM_NAWG,      // null meter noise Awighted 10-22K
    DCTM_SPEC_CK_ANM_SAWG,      // null meter spurs Amp Awighted 10-22K
    DCTM_SPEC_CK_ANM_SFWG,      // null meter spurs Amp Awighted 10-22K  

    DCTM_SPEC_CK_NMP_THDN,

    DCTM_SPEC_CK_NMAD_NRMS,     // AC Null Meter Noise Check Full diff
    DCTM_SPEC_CK_NMAD_OFF,      // AC Null Meter Offset  Full diff
    DCTM_SPEC_CK_NMAD_FFTN,     // Null FFT Noise calculation Full diff
    DCTM_SPEC_CK_NMAD_SPA,      // Null AC Meter Spurs Amplitude Check Full diff
    DCTM_SPEC_CK_NMAD_SPF,      // Null AC Meter Spurs Freq Check Full diff
    DCTM_SPEC_CK_NMAD_THDN,

    DCTM_SPEC_CK_NMAP_NRMS,     // AC Null Meter Noise Check Pseudo diff
    DCTM_SPEC_CK_NMAP_OFF,      // AC Null Meter Offset  Pseudo diff
    DCTM_SPEC_CK_NMAP_FFTN,     // Null FFT Noise calculation Pseudo diff
    DCTM_SPEC_CK_NMAP_SPA,      // Null AC Meter Spurs Amplitude Check Pseudo diff
    DCTM_SPEC_CK_NMAP_SPF,      // Null AC Meter Spurs Freq Check Pseudo diff
    DCTM_SPEC_CK_NMAP_THDN,

    DCTM_SPEC_CK_AM_MODEAC,
    DCTM_SPEC_CK_AM_SAMPFREQ,
    DCTM_SPEC_CK_AM_FREQCLK,
    DCTM_SPEC_CK_AM_FREQCLK1,
    DCTM_SPEC_CK_AM_FREQCLK2,
    DCTM_SPEC_CK_AM_CMRR,
    DCTM_SPEC_CK_AM_IDP,        //AC Meter Input impedence DUT High
    DCTM_SPEC_CK_AM_IDN,        //AC Meter Input impedence DUT Low

    // AC Source Specs
    DCTM_SPEC_CK_AS_SG_DM,      // AC Source Sine DAC Gain/Range check with DC Meter
    DCTM_SPEC_CK_AS_SOP_AM,     // AC Source Sine DAC Positive Offset/Range check with AC Meter
    DCTM_SPEC_CK_AS_SON_AM,     // AC Source Sine DAC Negative Offset/Range check with AC Meter
    DCTM_SPEC_CK_AS_SOZ_AM,     // AC Source Sine DAC Zero Offset/Range check with AC Meter
    DCTM_SPEC_CK_AS_SG_AM,      // AC Source Sine DAC Gain/Range check with AC Meter
    DCTM_SPEC_CK_AS_CG,         // AC Source Corection DAC Gain/Range check
    DCTM_SPEC_CK_AS_CMG,        // AC Source Common Mode DAC Gain/Range check
    DCTM_SPEC_CK_AS_DCTP,       // AC Source Common Trim DAC Pos Range Diff check
    DCTM_SPEC_CK_AS_PCTP,       // AC Source Common Trim DAC Pos Range Pseudo check
    DCTM_SPEC_CK_AS_DCTN,       // AC Source Common Trim DAC Neg Range Diff check
    DCTM_SPEC_CK_AS_PCTN,       // AC Source Common Trim DAC Neg Range Pseudo check
    DCTM_SPEC_CK_AS_CRG,
    DCTM_SPEC_CK_AS_D1QB,       // ACSrc 1K Notch Fundamental Meas Vp, Bypass@Fc, Diff mode
    DCTM_SPEC_CK_AS_D1QD,       // ACSrc 1K Notch Fundamental Meas Vp, Depth@Fc, Diff mode
    DCTM_SPEC_CK_AS_D1QG,       // ACSrc 1K Notch Fundamental Gain, Fc, Diff mode
    DCTM_SPEC_CK_AS_D1QP,       // ACSrc 1K Notch Fundamental Phase, Fc, Diff mode
    DCTM_SPEC_CK_AS_D2QB,       // ACSrc 10K Notch Fundamental Meas Vp, Bypass@Fc, Diff mode
    DCTM_SPEC_CK_AS_D2QD,       // ACSrc 10K Notch Fundamental Meas Vp, Depth@Fc, Diff mode
    DCTM_SPEC_CK_AS_D2QG,       // ACSrc 10K Notch Fundamental Gain, Fc, Diff mode
    DCTM_SPEC_CK_AS_D2QP,       // ACSrc 10K Notch Fundamental Phase, Fc, Diff mode
    DCTM_SPEC_CK_AS_D1Q1D,      // ACSrc 1K Notch Fundamental Meas Vp, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D1Q1G,      // ACSrc 1K Notch Fundamental Gain, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D1Q1P,      // ACSrc 1K Notch Fundamental Phase, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D2Q1D,      // ACSrc 10K Notch Fundamental Meas Vp, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D2Q1G,      // ACSrc 10K Notch Fundamental Gain, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D2Q1P,      // ACSrc 10K Notch Fundamental Phase, Fc/2, Diff mode
    DCTM_SPEC_CK_AS_D1Q2D,      // ACSrc 1K Notch Fundamental Meas Vp, Fc*2, Diff mode
    DCTM_SPEC_CK_AS_D1Q2G,      // ACSrc 1K Notch Fundamental Gain, Fc*2, Diff mode
    DCTM_SPEC_CK_AS_D1Q2P,      // ACSrc 1K Notch Fundamental Phase, Fc*2 Diff mode
    DCTM_SPEC_CK_AS_D2Q2D,      // ACSrc 10K Notch Fundamental Meas Vp, Fc*2 Diff mode
    DCTM_SPEC_CK_AS_D2Q2G,      // ACSrc 10K Notch Fundamental Gain, Fc*2 Diff mode
    DCTM_SPEC_CK_AS_D2Q2P,      // ACSrc 10K Notch Fundamental Phase, Fc*2 Diff mode

    DCTM_SPEC_CK_AS_P1QB,       // ACSrc 1K Notch Fundamental Meas Vp, Bypass@Fc, Diff mode
    DCTM_SPEC_CK_AS_P1QD,       // ACSrc 1K Notch Fundamental Meas Vp, Depth@Fc, Diff mode
    DCTM_SPEC_CK_AS_P1QG,       // ACSrc 1K Notch Fundamental Gain, Fc, PsDiff mode
    DCTM_SPEC_CK_AS_P1QP,       // ACSrc 1K Notch Fundamental Phase, Fc, PsDiff mode
    DCTM_SPEC_CK_AS_P2QB,       // ACSrc 10K Notch Fundamental Meas Vp, Bypass@Fc, Diff mode
    DCTM_SPEC_CK_AS_P2QD,       // ACSrc 10K Notch Fundamental Meas Vp, Depth@Fc, Diff mode
    DCTM_SPEC_CK_AS_P2QG,       // ACSrc 10K Notch Fundamental Gain, Fc, PsDiff mode
    DCTM_SPEC_CK_AS_P2QP,       // ACSrc 10K Notch Fundamental Phase, Fc, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q1D,      // ACSrc 1K Notch Fundamental Meas Vp, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q1G,      // ACSrc 1K Notch Fundamental Gain, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q1P,      // ACSrc 1K Notch Fundamental Phase, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P2Q1D,      // ACSrc 10K Notch Fundamental Meas Vp, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P2Q1G,      // ACSrc 10K Notch Fundamental Gain, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P2Q1P,      // ACSrc 10K Notch Fundamental Phase, Fc/2, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q2D,      // ACSrc 1K Notch Fundamental Meas Vp, Fc*2, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q2G,      // ACSrc 1K Notch Fundamental Gain, Fc*2, PsDiff mode
    DCTM_SPEC_CK_AS_P1Q2P,      // ACSrc 1K Notch Fundamental Phase, Fc*2 PsDiff mode
    DCTM_SPEC_CK_AS_P2Q2D,      // ACSrc 10K Notch Fundamental Meas Vp, Fc*2 PsDiff mode
    DCTM_SPEC_CK_AS_P2Q2G,      // ACSrc 10K Notch Fundamental Gain, Fc*2 PsDiff mode
    DCTM_SPEC_CK_AS_P2Q2P,      // ACSrc 10K Notch Fundamental Phase, Fc*2 PsDiff mode

    DCTM_SPEC_CK_AS_DHGI,       // ACSrc Harmonic Correction Initial Gain, Full Diff mode
    DCTM_SPEC_CK_AS_DHPI,       // ACSrc Harmonic Correction Initial Phase, Full Diff mode
    DCTM_SPEC_CK_AS_PHGI,       // ACSrc Harmonic Correction Initial Gain, Pseudo Diff mode
    DCTM_SPEC_CK_AS_PHPI,       // ACSrc Harmonic Correction Initial Phase, Pseudo Diff mode
    DCTM_SPEC_CK_AS_DHGC,       // ACSrc Harmonic Correction Corrected Gain, Full Diff mode
    DCTM_SPEC_CK_AS_DHPC,       // ACSrc Harmonic Correction Corrected Phase, Full Diff mode
    DCTM_SPEC_CK_AS_PHGC,       // ACSrc Harmonic Correction Corrected Gain, Pseudo Diff mode
    DCTM_SPEC_CK_AS_PHPC,       // ACSrc Harmonic Correction Corrected Phase, Pseudo Diff mode

    DCTM_SPEC_CK_AS_FLM1,       // AC Source Filter LowPass  Meas1 
    DCTM_SPEC_CK_AS_FLM2,       // AC Source Filter LowPass  Meas2 
    DCTM_SPEC_CK_AS_FLM3,       // AC Source Filter LowPass  Meas3 
    DCTM_SPEC_CK_AS_FLG1,       // AC Source Filter LowPass  -3dB Gain 
    DCTM_SPEC_CK_AS_FLG2,       // AC Source Filter LowPass  -6dB Gain
    DCTM_SPEC_CK_AS_TR,         // AC Source Trigger SyncBus check
    DCTM_SPEC_CK_AS_OIH,        // AC Source Output Impedence High check
    DCTM_SPEC_CK_AS_OIL,        // AC Source Output Impedence Low check
    DCTM_SPEC_CK_AS_SC,         // AC Source Output Short Circuit Current check

    DCTM_SPEC_CK_ASM_DSGD,      // AC LoopBack Diff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_DSPD,      // AC LoopBack Diff Source Phase Direct Mode
    DCTM_SPEC_CK_ASM_DSGN,      // AC LoopBack Diff Source Gain Null Mode
    DCTM_SPEC_CK_ASM_DSPN,      // AC LoopBack Diff Source Phase Null Mode
    DCTM_SPEC_CK_ASM_PSGD,      // AC LoopBack PsDiff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_PSPD,      // AC LoopBack PsDiff Source Phase Direct Mode
    DCTM_SPEC_CK_ASM_PSGN,      // AC LoopBack PsDiff Source Gain Null Mode
    DCTM_SPEC_CK_ASM_PSPN,      // AC LoopBack PsDiff Source Phase Null Mode
    DCTM_SPEC_CK_ASM_NDNW,      // AC LoopBack Null Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_NPNW,      // AC LoopBack Null PsDiff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_NDNA,      // AC LoopBack Null Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_NPNA,      // AC LoopBack Null PsDiff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_NDND,      // AC LoopBack Null Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_NPND,      // AC LoopBack Null PsDiff Source Spectrum Noise

    DCTM_SPEC_CK_ASM_DDNW,      // AC LoopBack Direct Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DPNW,      // AC LoopBack Direct PsDiff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DDNA,      // AC LoopBack Direct Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DPNA,      // AC LoopBack Direct PsDiff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DDND,      // AC LoopBack Direct Diff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DPND,      // AC LoopBack Direct PsDiff Source Spectrum Noise
    DCTM_SPEC_CK_ASM_DSFDR1,    // AC LoopBack Null Diff SFDR 1Khz Harm2-Nyquist
    DCTM_SPEC_CK_ASM_DSFDR2,    // AC LoopBack Null Diff SFDR 10Khz Harm2-Nyquist
    DCTM_SPEC_CK_ASM_PSFDR1,    // AC LoopBack Null PsDiff SFDR 1Khz Harm2-Nyquist
    DCTM_SPEC_CK_ASM_PSFDR2,    // AC LoopBack Null PsDiff SFDR 10Khz Harm2-Nyquist
    DCTM_SPEC_CK_ASM_DSFDR1X,   // AC LoopBack Null Diff SFDR 1Khz NoHarms-Nyquist
    DCTM_SPEC_CK_ASM_DSFDR2X,   // AC LoopBack Null Diff SFDR 10Khz NoHarms-Nyquist
    DCTM_SPEC_CK_ASM_PSFDR1X,   // AC LoopBack Null PsDiff SFDR 1Khz NoHarms-Nyquist
    DCTM_SPEC_CK_ASM_PSFDR2X,   // AC LoopBack Null PsDiff SFDR 10Khz NoHarms-Nyquist
    DCTM_SPEC_CK_ASM_DSNR1,     // AC LoopBack Null Diff SNR 1Khz
    DCTM_SPEC_CK_ASM_DSNR2,     // AC LoopBack Null Diff SNR 10Khz
    DCTM_SPEC_CK_ASM_PSNR1,     // AC LoopBack Null PsDiff SNR 1Khz
    DCTM_SPEC_CK_ASM_PSNR2,     // AC LoopBack Null PsDiff SNR 10Khz

    DCTM_SPEC_CK_ASM_DTHD1,     // THD, Aweight, Full Diff Mode @ 1 Khz
    DCTM_SPEC_CK_ASM_DTHD2,     // THD, Aweight, Full Diff Mode @ 10 Khz
    DCTM_SPEC_CK_ASM_PTHD1,     // THD, Aweight, Pseudo Diff Mode @ 1 Khz
    DCTM_SPEC_CK_ASM_PTHD2,     // THD, Aweight, Pseudo Diff Mode  @ 10 Khz
    DCTM_SPEC_CK_ASM_DTHD1F,    // THD, Full Bandwith, Full Diff Mode @ 1 Khz
    DCTM_SPEC_CK_ASM_DTHD2F,    // THD, Full Bandwith, Full Diff Mode @ 10 Khz
    DCTM_SPEC_CK_ASM_PTHD1F,    // THD, Full Bandwith, Pseudo Diff Mode @ 1 Khz
    DCTM_SPEC_CK_ASM_PTHD2F,    // THD, Full Bandwith, Pseudo Diff Mode  @ 10 Khz
    DCTM_SPEC_CK_ASM_DSINAD1,   // Signal to Noise Ratio @ 1 Khz
    DCTM_SPEC_CK_ASM_DSINAD2,   // Signal to Noise Ratio @ 10 Khz
    DCTM_SPEC_CK_ASM_PSINAD1,   // Signal to Noise Ratio @ 1Khz
    DCTM_SPEC_CK_ASM_PSINAD2,   // Signal to Noise Ratio @ 10Khz
    DCTM_SPEC_CK_ASM_DTHDN,     // THD+N, Full Diff Mode
    DCTM_SPEC_CK_ASM_PTHDN,     // THD+N, Pseudo Diff Mode

    DCTM_SPEC_CK_ASM_CMVP,      // AC LoopBack Common Mode Positive Voltage
    DCTM_SPEC_CK_ASM_CMVN,      // AC LoopBack Common Mode Negative Voltage 
    DCTM_SPEC_CK_ASM_DCMG,      // AC LoopBack Common Mode Diff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_DCMP,      // AC LoopBack Common Mode Diff Source Phase Direct Mode
    DCTM_SPEC_CK_ASM_PCMG,      // AC LoopBack Common Mode PsDiff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_PCMP,      // AC LoopBack Common Mode PsDiff Source Phase Direct Mode

    DCTM_SPEC_CK_ASM_DSRG,      // AC LoopBack SampleRates Diff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_DSRP,      // AC LoopBack SampleRates Diff Source Phase Direct Mode
    DCTM_SPEC_CK_ASM_PSRG,      // AC LoopBack SampleRates PsDiff Source Gain Direct Mode
    DCTM_SPEC_CK_ASM_PSRP,      // AC LoopBack SampleRates PsDiff Source Phase Direct Mode

    DCTM_SPEC_CK_ANUM,
    DCTM_SPEC_CK_AUNKNOWN
};

enum DctmACCalVfySpecEnum
{
    /////////////////
    // AC Meter Specs
    /////////////////
    DCTM_SPEC_CV_AM_DG,         // ASMsr Direct Differential Gain  : Apply to Pseudo and Singele ended, Note if they need there own specs create them later.
    DCTM_SPEC_CV_AM_DGF,
    DCTM_SPEC_CV_AM_DO,         // ASMsr Direct Differential Offset
    DCTM_SPEC_CV_AM_DOF,
    DCTM_SPEC_CV_AM_DP,         // ASMsr Direct Differential Phase
    DCTM_SPEC_CV_AM_DPF,

    DCTM_SPEC_CV_AM_NG,         // ASMsr NULL Differential Gain : Apply to Pseudo and Singele ended, Note if they need there own specs create them later.
    DCTM_SPEC_CV_AM_NGF,
    DCTM_SPEC_CV_AM_NO,         // ASMsr NULL Differential Offset
    DCTM_SPEC_CV_AM_NOF,
    DCTM_SPEC_CV_AM_NP,         // ASMsr NULL Differential Phase
    DCTM_SPEC_CV_AM_NPF,

    DCTM_SPEC_CV_AM_BNW,        // ASMsr Direct Wide Band RMS Noise, With Filter ByPassed
    DCTM_SPEC_CV_AM_BNA,        // ASMsr Direct Audio Band RMS Noise
    DCTM_SPEC_CV_AM_BNL,        // ASMsr Direct Low Frequency RMS Noise
    DCTM_SPEC_CV_AM_FNW,        // ASMsr Direct Wide Band RMS Noise, With Filter Enabled
    DCTM_SPEC_CV_AM_FNA,        // ASMsr Direct Audio Band RMS Noise
    DCTM_SPEC_CV_AM_FNL,        // ASMsr Direct Low Frequency RMS Noise

    //////////////////
    // AC Source Specs
    //////////////////
    DCTM_SPEC_CV_AS_DCR,        // ACSrc Common Mode Correction, Full Diff mode
    DCTM_SPEC_CV_AS_DCRF, 
    DCTM_SPEC_CV_AS_DCO,        // ACSrc Common Mode Offset, Full Diff mode
    DCTM_SPEC_CV_AS_DCOF, 
    DCTM_SPEC_CV_AS_DCG,        // ACSrc Common Mode Gain, Full Diff mode
    DCTM_SPEC_CV_AS_DCGF,

    DCTM_SPEC_CV_AS_PCR,        // ACSrc Common Mode Correction, Pseudo Diff mode : Apply Pseudo specs to Single ended, Note if it needs it's own specs created them later
    DCTM_SPEC_CV_AS_PCRF, 
    DCTM_SPEC_CV_AS_PCO,        // ACSrc Common Mode Offset, Pseudo Diff mode
    DCTM_SPEC_CV_AS_PCOF, 
    DCTM_SPEC_CV_AS_PCG,        // ACSrc Common Mode Gain, Pseudo Diff mode
    DCTM_SPEC_CV_AS_PCGF, 

    DCTM_SPEC_CV_AS_DMG,        // ACSrc Main DAC Gain, Full Diff mode 
    DCTM_SPEC_CV_AS_DMGF,
    DCTM_SPEC_CV_AS_PMG,        // ACSrc Main DAC Gain, Psuedo Diff mode 
    DCTM_SPEC_CV_AS_PMGF,
    DCTM_SPEC_CV_AS_DMP,        // ACSrc Main DAC Gain, Full Diff mode
    DCTM_SPEC_CV_AS_DMPF,
    DCTM_SPEC_CV_AS_PMP,        // ACSrc Main DAC Gain, Psuedo Diff mode 
    DCTM_SPEC_CV_AS_PMPF,

    DCTM_SPEC_CV_AS_DHG,        // ACSrc Harmonic DAC Gain, Full Diff mode
    DCTM_SPEC_CV_AS_DHGF,
    DCTM_SPEC_CV_AS_PHG,        // ACSrc Harmonic DAC Gain, Pseudo Diff mode 
    DCTM_SPEC_CV_AS_PHGF,
    DCTM_SPEC_CV_AS_DHP,        // ACSrc Harmonic DAC Gain, Full Diff mode 
    DCTM_SPEC_CV_AS_DHPF,
    DCTM_SPEC_CV_AS_PHP,        // ACSrc Harmonic DAC Gain, Pseudo Diff mode 
    DCTM_SPEC_CV_AS_PHPF,

    DCTM_SPEC_CV_AS_DQC,        // ACSrc Notch Center Freq Multiplier, Full Diff mode
    DCTM_SPEC_CV_AS_DQHG,       // ACSrc Notch Harmonic Gain, Full Diff mode
    DCTM_SPEC_CV_AS_DQHP,       // ACSrc Notch Harmonic Phase, Full Diff mode
    DCTM_SPEC_CV_AS_PQC,        // ACSrc Notch Center Freq Multiplier, Pseudo Diff mode
    DCTM_SPEC_CV_AS_PQHG,       // ACSrc Notch Harmonic Gain, Pseudo Diff mode
    DCTM_SPEC_CV_AS_PQHP,       // ACSrc Notch Harmonic Phase, Pseudo Diff mode

    DCTM_SPEC_CV_AS_DDO,        // Differential Offset , Full Diff mode
    DCTM_SPEC_CV_AS_DDOF,        
    DCTM_SPEC_CV_AS_PDO,        // Differential Offset , Pseudo Diff mode
    DCTM_SPEC_CV_AS_PDOF,        

    DCTM_SPEC_CV_AS_DHCG,       // Harmonics Correction Gains, Full Diff Mode 
    DCTM_SPEC_CV_AS_DHCGF, 
    DCTM_SPEC_CV_AS_DHCP,       // Harmonics Correction Phases, Full Diff Mode 
    DCTM_SPEC_CV_AS_DHCPF, 

    DCTM_SPEC_CV_AS_PHCG,       // Harmonics Correction Gains, Pseudo Diff Mode 
    DCTM_SPEC_CV_AS_PHCGF, 
    DCTM_SPEC_CV_AS_PHCP,       // Harmonics Correction Phases, Pseudo Diff Mode 
    DCTM_SPEC_CV_AS_PHCPF, 

    DCTM_SPEC_CV_AS_DGI1,       // Amplitude Gain Imbalance, Full Diff Mode @ 1 kHz
    DCTM_SPEC_CV_AS_DGI,        // Amplitude Gain Imbalance, Full Diff Mode @ all other than 1 kHz
    DCTM_SPEC_CV_AS_PGI,        // Amplitude Gain Imbalance, Pseudo Diff Mode

    DCTM_SPEC_CV_AS_DNW,        // Wide Band RMS Noise, Full Diff Mode
    DCTM_SPEC_CV_AS_DNA,        // Audio Band RMS Noise
    DCTM_SPEC_CV_AS_DNAD,       // Audio Band RMS Noise Density RMS/roothz, Full Diff Mode                                
    DCTM_SPEC_CV_AS_DNL,        // Low Frequency RMS Noise
    DCTM_SPEC_CV_AS_PNW,        // Wide Band RMS Noise, Pseudo Diff Mode
    DCTM_SPEC_CV_AS_PNA,        // Audio Band RMS Noise
    DCTM_SPEC_CV_AS_PNAD,       // Audio Band RMS Noise Density RMS/roothz, Pseudo Diff Mode                                
    DCTM_SPEC_CV_AS_PNL,        // Low Frequency RMS Noise

    DCTM_SPEC_CV_AS_DTHD1,      // THD, Full Diff Mode, Full Diff Mode @ 1 Khz
    DCTM_SPEC_CV_AS_DTHD2,      // THD, Full Diff Mode, Full Diff Mode @ 10 Khz
    DCTM_SPEC_CV_AS_DNF,        // Noise RMS BW=Fs/2, Full Diff Mode
    DCTM_SPEC_CV_AS_DTHDN,      // THD+N, Full Diff Mode
    DCTM_SPEC_CV_AS_DSNR1,      // Signal to Noise Ratio @ 1 Khz Audio Band
    DCTM_SPEC_CV_AS_DSNR1F,     // Signal to Noise Ratio @ 1 Khz Full Band
    DCTM_SPEC_CV_AS_DSNR2,      // Signal to Noise Ratio @ 10 Khz Audio Band
    DCTM_SPEC_CV_AS_DSNR2F,     // Signal to Noise Ratio @ 10 Khz Full Band
    DCTM_SPEC_CV_AS_DSINAD1,    // Signal to Noise Ratio @ 1 Khz Audio Band
    DCTM_SPEC_CV_AS_DSINAD1F,   // Signal to Noise Ratio @ 1 Khz Full Band
    DCTM_SPEC_CV_AS_DSINAD2,    // Signal to Noise Ratio @ 10 Khz Audio Band
    DCTM_SPEC_CV_AS_DSINAD2F,   // Signal to Noise Ratio @ 10 Khz Full Band
    DCTM_SPEC_CV_AS_DSFDR1,     // Signal Free Dynamic Range @ 1 Khz Audio Band
    DCTM_SPEC_CV_AS_DSFDR2,     // Signal Free Dynamic Range @ 10Khz Full Band

    DCTM_SPEC_CV_AS_PTHD1,      // THD, Full Diff Mode, Pseudo Diff Mode @ 1 Khz
    DCTM_SPEC_CV_AS_PTHD2,      // THD, Full Diff Mode, Pseudo Diff Mode  @ 10 Khz
    DCTM_SPEC_CV_AS_PNF,        // Noise RMS BW=Fs/2, Full Diff Mode
    DCTM_SPEC_CV_AS_PTHDN,      // THD+N, Full Diff Mode
    DCTM_SPEC_CV_AS_PSNR1,      // Signal to Noise Ratio @ 1Khz Audio Band
    DCTM_SPEC_CV_AS_PSNR1F,     // Signal to Noise Ratio @ 1Khz Full Band
    DCTM_SPEC_CV_AS_PSNR2,      // Signal to Noise Ratio @ 10Khz Audio Band
    DCTM_SPEC_CV_AS_PSNR2F,     // Signal to Noise Ratio @ 10Khz Full Band
    DCTM_SPEC_CV_AS_PSINAD1,    // Signal to Noise Ratio @ 1Khz Audio Band
    DCTM_SPEC_CV_AS_PSINAD1F,   // Signal to Noise Ratio @ 1Khz Full Band
    DCTM_SPEC_CV_AS_PSINAD2,    // Signal to Noise Ratio @ 10Khz Audio Band
    DCTM_SPEC_CV_AS_PSINAD2F,   // Signal to Noise Ratio @ 10Khz Full Band
    DCTM_SPEC_CV_AS_PSFDR1,     // Signal Free Dynamic Range @ 1Khz
    DCTM_SPEC_CV_AS_PSFDR2,     // Signal Free Dynamic Range @ 10Khz

    ////////////////////////
    // AC Source&Meter Specs
    ////////////////////////
    DCTM_SPEC_CV_ASM,

    DCTM_SPEC_CV_ANUM,
    DCTM_SPEC_CV_AUNKNOWN
};

const int DCTM_SPEC_MAX_NAME_LEN = 128;
const int DCTM_SPEC_MAX_UNITS_LEN = 24;
const int DCTM_SPEC_MAX_DESCRIPTION_LEN = 256;
const int DCTM_SPEC_MAX_SIGNAL_NAME_LEN = 64;

struct DiagParameterStruct
{
    //DctmACCheckerSpecEnum specEnum;
    int specEnum;
    char name[DCTM_SPEC_MAX_NAME_LEN];
    char units[DCTM_SPEC_MAX_UNITS_LEN];
    EnumParameterCompare compareEnum;
    char description[DCTM_SPEC_MAX_DESCRIPTION_LEN];
    char signalName[DCTM_SPEC_MAX_SIGNAL_NAME_LEN];
};

struct DiagLimitsStruct
{
    int rangeNum;
    double target;
    double min;
    double max;
};

enum DctmSpecCalVfyInstancesEnum
{
    DCTM_SPEC_CV_INSTANCE_ALPHA,       // 0
    DCTM_SPEC_CV_INSTANCE_BETA,
    DCTM_SPEC_CV_INSTANCE_RELEASE,
    DCTM_SPEC_CV_INSTANCE_RELEASE_30DAY,
    DCTM_SPEC_CV_INSTANCE_RELEASE_24HR,
    DCTM_SPEC_CV_INSTANCE_BACKPLANE,
    DCTM_SPEC_CV_INSTANCE_ABUS,        // 5
    DCTM_SPEC_CV_INSTANCE_NUM,
    DCTM_SPEC_CV_INSTANCE_UNKNOWN
};

enum DctmSpecCheckerInstancesEnum
{
    DCTM_SPEC_CK_INSTANCE_ALPHA,       // 0
    DCTM_SPEC_CK_INSTANCE_BETA,
    DCTM_SPEC_CK_INSTANCE_RELEASE,     // 3
    DCTM_SPEC_CK_INSTANCE_NUM,
    DCTM_SPEC_CK_INSTANCE_UNKNOWN
};

const char DctmSpecCheckerInstanceNames[DCTM_SPEC_CK_INSTANCE_NUM][DCTM_SPEC_MAX_NAME_LEN] =
{
    "Alpha Spec",
    "Beta Spec",
    "Release Spec"
};
const char DctmSpecCalVfyInstanceNames[DCTM_SPEC_CV_INSTANCE_NUM][DCTM_SPEC_MAX_NAME_LEN] =
{
    "Alpha Spec",
    "Beta Spec",
    "Release Spec",
    "Release 30 Day Spec",
    "Release 24 Hour Spec",
    "Backplane IO Characterization Spec",
    "ABus Characterization Spec"
};
 
const int DCTM_MAX_RANGE_NUM = 4;

struct DctmDCCheckerSpecTableElementStruct
{
    DiagParameterStruct parameter;
    DiagLimitsStruct limits[DCTM_SPEC_CK_INSTANCE_NUM][DCTM_MAX_RANGE_NUM];
};
struct DctmDCCalVfySpecTableElementStruct
{
    DiagParameterStruct parameter;
    DiagLimitsStruct limits[DCTM_SPEC_CV_INSTANCE_NUM][DCTM_MAX_RANGE_NUM];
};
struct DctmACCheckerSpecTableElementStruct
{
    DiagParameterStruct parameter;
    DiagLimitsStruct limits[DCTM_SPEC_CK_INSTANCE_NUM][DCTM_MAX_RANGE_NUM];
};
struct DctmACCalVfySpecTableElementStruct
{
    DiagParameterStruct parameter;
    DiagLimitsStruct limits[DCTM_SPEC_CV_INSTANCE_NUM][DCTM_MAX_RANGE_NUM];
};



enum DctmSpecTypeEnum
{
    DCTM_SPEC_TYPE_DC_CHECKER,
    DCTM_SPEC_TYPE_DC_CALVFY,
    DCTM_SPEC_TYPE_AC_CHECKER,
    DCTM_SPEC_TYPE_AC_CALVFY,
    DCTM_SPEC_TYPE_NUM,
    DCTM_SPEC_TYPE_UNKNOWN
};

//const int DCTM_SPEC_MAX_NUM = (const int)MAX(MAX((int)DCTM_SPEC_CK_DNUM,(int)DCTM_SPEC_CK_ANUM),MAX((int)DCTM_SPEC_CV_DNUM,(int)DCTM_SPEC_CV_ANUM));
const int DCTM_SPEC_MAX_NUM = 500;  //TODO: "MAX" and "max" doesn't work

//////////////////////////////////////////////////////////
// Class  Definitions
/////////////////////////////////////////////////////////

class DctmSpecs
{
private:
    DCV::DiagCriteriaFlt  _DlogF;        // Singleton
    diagDlogHelper*  _pDlog;
    DctmSpecTypeEnum    _SpecType;
    int             _SpecInst;

public:
    // Properties
    char    Name[DCTM_SPEC_MAX_NUM][DCTM_SPEC_MAX_NAME_LEN];
    int     RangeNum[DCTM_SPEC_MAX_NUM][DCTM_MAX_RANGE_NUM];
    double  TargetVal[DCTM_SPEC_MAX_NUM][DCTM_MAX_RANGE_NUM];
    char    Units[DCTM_SPEC_MAX_NUM][DCTM_SPEC_MAX_UNITS_LEN];
    EnumParameterCompare CompareEnum[DCTM_SPEC_MAX_NUM];
    char    Description[DCTM_SPEC_MAX_NUM][DCTM_SPEC_MAX_DESCRIPTION_LEN];
    char    SignalName[DCTM_SPEC_MAX_NUM][DCTM_SPEC_MAX_SIGNAL_NAME_LEN];
    double  MinVal[DCTM_SPEC_MAX_NUM][DCTM_MAX_RANGE_NUM];
    double  MaxVal[DCTM_SPEC_MAX_NUM][DCTM_MAX_RANGE_NUM];
    int     NumSpecEnums;

    // Methods
    DctmSpecs( DctmSpecTypeEnum specType, int specInst );  // Populates Specs based on specType selected
    ~DctmSpecs( );
    bool ReportSpecs( const char* pReportFileName );
    bool DefineParameter( diagDlogHelper* pDlog, int specEnum, int rangeNum, int pointNum ); 
    bool DefineParameter( diagDlogHelper* pDlog, int specEnum, int rangeNum, const char* paramSufix, const char* descriptPrefixSuffix, bool selectDescriptSuffix=false );
    bool DefineParameter( diagDlogHelper* pDlog, int specEnum, int rangeNum, const char* paramSufix, const char* descriptPrefixSuffix, bool useLimitMuliplier, double limitMultiplier, bool selectDescriptSuffix=false );
};



#endif // _DCTM_SPECS_HXX_

