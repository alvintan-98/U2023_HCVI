#ifndef EV_TIMING_VALIDATE_HXX
#define EV_TIMING_VALIDATE_HXX

#include <shmptr_template.hxx>
#ifndef OBJECTARRAY_HXX
#include <ObjectArray.hxx>
#endif
#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif
#ifndef WFCOMPILER_HXX
#include <WFCompiler.hxx>
#endif

/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EV_TimingValidate
  Created:      04/22/2008
  Source:       /vobs/src/4gl/TimingResolver/EV_TimingValidate.cxx

*/
enum EVw_TimingValidateType {
   EVw_TimingValidateType_VLSI,
   EVw_TimingValidateType_MSDI,
   EVw_TimingValidateType_Max
};

inline const char *TGStr(int tg, char *buf) { // convert a tg number from 0-7 into a string like "TGD1"
    if (tg >= 0 && tg < 8) {
        sprintf (buf, "TG%c%d", ((tg < 4) ? 'D' : 'R'), ((tg + 1) % 4));
    }
    return buf;
}


enum EVe_TimingSpec {
    TimingSpec_DRIVE_RETRIGGER,
    TimingSpec_SE_DRIVE_RETRIGGER,
    TimingSpec_DRIVE_PW,
    TimingSpec_IO_PW,
    TimingSpec_COMPARE_RETRIGGER,
    TimingSpec_SE_COMPARE_RETRIGGER,
    TimingSpec_COMPARE_PW,
    TimingSpec_COMPARE_WIN_PW,
    TimingSpec_MIN_EMR,
    TimingSpec_MIN_SVM_PERIOD,
    TimingSpec_MIN_DVM_PERIOD,
    TimingSpec_MIN_C0_PERIOD,
    TimingSpec_MIN_A0_PERIOD,
    TimingSpec_Max
};

enum EVe_TimingSpecType {
    TimingSpecType_None = -1,
    TimingSpecType_FX1 = 0, // FX1/FXHV
    TimingSpecType_FX2 = 1, // FX2/FXHS
    TimingSpecType_Max = 2
};

enum TimingSpecTypeMask {
    TimingSpecMask_None = 0,
    TimingSpecMask_FX1 = 0x1,
    TimingSpecMask_FX2 = 0x2,
    TimingSpecMask_All = 0x3
};

// This class contains information about a timing violation
class TimingViolation {
public:
    EVw_TimingValidateType timingType;
    enum DrvCmpEnum {
        DrvCmp_Drive,
        DrvCmp_Compare,
        DrvCmp_Unknown,
        DrvCmp_Max
    };

    VIntArray pin;
    int RefPin;
    PatternLV *pat;
    EVe_TimingSpec violationType;
    EVP_GCellID gcell1;
    bool gcell1Valid;
    EVP_GCellID gcell2;
    bool gcell2Valid;
    int ltsa1;
    bool ltsa1Valid;
    int ltsa2;
    bool ltsa2Valid;
    int vidgroup1;
    bool vidgroup1Valid;
    int vidgroup2;
    bool vidgroup2Valid;
    int marker1;
    int marker2;
    bool mux_mode;
    double Spec;
    EVe_TimingSpecType SpecType;
    double Value;
    DrvCmpEnum DrvCmp;
    evTestChAttr Attr; // channel attributes
    char timesetName[EV_SYMBOL_NAME_LEN];
    // the == operator is to satisfy the requirements of the ObjectArray template class, it's used to determing
    // whether an array element is in the default state
    bool operator== (const TimingViolation &other) const;
    //
    // isSimilar tests to see whether two violations are the same except for the alias. We use it to prevent
    // the display of the same failure on multiple aliases (e.g. '0' and '1' or 'H' and 'L').
    bool IsSimilar (const TimingViolation &other) const;
   TimingViolation() : violationType((EVe_TimingSpec)-1), marker1(TR_NO_INT), marker2(TR_NO_INT), mux_mode(false), 
                        Spec(TR_NO_FLOAT), Value(TR_NO_FLOAT), gcell1Valid(false), gcell2Valid(false),
		       vidgroup1Valid(false), vidgroup2Valid(false), ltsa1Valid(false), ltsa2Valid(false),
                        DrvCmp(DrvCmp_Unknown), RefPin(-1), pat(NULL) {
        pin.Zap();
        gcell1 = 0;
        gcell2 = 0;
        timesetName[0] = '\0';
    };
    void PrintMSDI (FILE *file, bool &header, int indent = 0) const;
    void PrintVLSI (FILE *file, const EVW_BaseWFCompiler* wfcompiler, bool &header_pins, bool &header, int indent) const;
    void AddPin (VIntArray new_pins);  // Add a pin to the current TimingViolation
};

typedef ObjectArray<TimingViolation> TimingViolationArray;
extern const double EVt_TVAL_DRIVE_RETRIGGER_SPEC;
extern const double EVt_TVAL_COMPARE_RETRIGGER_SPEC_FX1;
extern const double EVt_TVAL_COMPARE_RETRIGGER_SPEC_FX2;
extern const double EVt_TVAL_DRIVE_PW_SPEC;
extern const double EVt_TVAL_SE_DRIVE_RETRIGGER_SPEC;  // Same Event Drive Retrigger Spec 
extern const double EVt_TVAL_SE_COMPARE_RETRIGGER_SPEC_FX1;
extern const double EVt_TVAL_SE_COMPARE_RETRIGGER_SPEC_FX2;  // Same Event Compare Retrigger spec (FX2)
extern const double EVt_TVAL_COMPARE_PW_SPEC;
extern const double EVt_TVAL_COMPARE_WIN_PW_SPEC;
extern const double EVt_TVAL_MIN_EMR_SPEC;
extern const double MIN_C0_PERIOD;
extern const double MIN_A0_PERIOD;

class EVe_TimingSpecs {
    const char *specTypeName[TimingSpecType_Max];
    const char *specName[EVw_TimingValidateType_Max][TimingSpec_Max];
    double specs[TimingSpecType_Max][TimingSpec_Max];

public:
    EVe_TimingSpecs(double base_per = MIN_BASE_PERIOD);
    TimingSpecTypeMask getSpecMask(evTestChAttr attr)
    {
        int mask = (int)TimingSpecMask_None;
        evTestChAttr fx1 (evAttr_PECFX, evAttr_PECHV);
        evTestChAttr fx2 (evAttr_PECHS, evAttr_PECHD);
        if (attr.IsAnyAttrFlagSet(fx1))
            mask |= TimingSpecMask_FX1;
        if (attr.IsAnyAttrFlagSet(fx2))
            mask |= TimingSpecMask_FX2;
        return (TimingSpecTypeMask)mask;
    }
   const char* GetTypeName(EVe_TimingSpecType type, evTestChAttr attr) { 
      bool fx1 = attr.IsAttrFlagSet(evAttr_PECFX), fxhv = attr.IsAttrFlagSet(evAttr_PECHV);
      bool fx2 = attr.IsAttrFlagSet(evAttr_PECHD), fxhs = attr.IsAttrFlagSet(evAttr_PECHS);
      switch (type) {
	 case TimingSpecType_FX1:
	    if (fx1 && fxhv) return ("FX1/FXHV ");
	    else if (fx1) return ("FX1 ");
	    else if (fxhv) return ("FXHV ");
	    else return "";
	 case TimingSpecType_FX2:
	    if (fx2 && fxhs) return ("FX2/FXHS ");
	    else if (fx2) return ("FX2 ");
	    else if (fxhs) return ("FXHS ");
	    else return "";
	 default:
	    return "";
      }
   };
    const char* GetSpecName(EVw_TimingValidateType validateType, EVe_TimingSpec spec) { return specName[validateType][spec];};
    double GetSpec (EVe_TimingSpecType type, EVe_TimingSpec spec)
    {
        return specs[type][spec];
    }
    bool AllSameSpec (EVe_TimingSpec spec) {
        double prev_spec = TR_NO_FLOAT;
        for (int ii = 0; ii < TimingSpecType_Max; ii++)
        {
            if (prev_spec == TR_NO_FLOAT)
                prev_spec = specs[ii][spec];
            else if (prev_spec != specs[ii][spec])
                return false;
        }
        return true;
    }
};

// This class contains services which test timing
class EVe_TimingValidate {
   EVw_TimingValidateType timingType;
    double base_per;
    EVe_TimingSpecs specs;

public:
    EVe_TimingValidate(EVw_TimingValidateType type_arg = EVw_TimingValidateType_MSDI, double base_per_arg = MIN_BASE_PERIOD);
    ~EVe_TimingValidate() { };
    // Check pulse widths within a timeset
    bool ValidatePulseWidth (const evTestChAttr attr, const EVw_TimingData *timeset, int marker_count, 
                             EVP_GCellID gcellId, VIntArray &pins, TimingViolationArray &violation);
    // Check pulse widths between two timesets
    bool ValidatePulseWidth (const evTestChAttr attr,const EVw_TimingData *from_timeset, const EVw_TimingData *to_timeset, 
                             int marker_count, double fromPer, EVP_GCellID from_gcellId, EVP_GCellID to_gcellId, 
                             VIntArray &pins, PatternLV *pat, int RefPin, TimingViolationArray &violation, bool mux_mode = false);
    bool ValidateVidGroupPulseWidth (const evTestChAttr attr, int vid_group, EVw_TValTiming &vid_group_timeset, int marker_count, VIntArray &gcellId, VIntArray &pins, TimingViolationArray &violation);
    bool ValidateVidGroupPulseWidth (const evTestChAttr attr, int vid_group1, int vid_group2,
                                     EVw_TValTiming &from_vid_group_timeset, EVw_TValTiming &to_vid_group_timeset, 
                            int marker_count, double fromPer, VIntArray &from_gcellId, VIntArray &to_gcellId, 
                            VIntArray &pins, PatternLV *pat, int RefPin, TimingViolationArray &violation, bool mux_mode);
    bool ValidateRetrigger (const evTestChAttr attr,const EVw_TimingData *from_timeset, const EVw_TimingData *to_timeset, 
                            int marker_count, double fromPer, EVP_GCellID from_gcellId, EVP_GCellID to_gcellId, 
                            VIntArray &pins, PatternLV *pat, int RefPin, TimingViolationArray &violation);
    bool ValidateVidGroupRetrigger (const evTestChAttr attr, int vid_group1, int vid_group2,
                                    EVw_TValTiming &from_vid_group_timeset, EVw_TValTiming &to_vid_group_timeset, 
                                    int marker_count, double fromPer, VIntArray &from_gcellId, VIntArray &to_gcellId, 
                                    VIntArray &pins, PatternLV *pat, int RefPin, TimingViolationArray &violation);
    // Check EMR
    bool ValidateEMR (const evTestChAttr attr,bool isEMR, const EVw_TimingData *timeset, int marker_count, double Period, EVP_GCellID gcellId, 
                      VIntArray &pins, TimingViolationArray &violation);
    // Check Period
    bool ValidatePeriod (const evTestChAttr attr, double T0Period, double C0Period, double A0Period, const char *timesetName, bool isDvm, TimingViolationArray &violation);
    bool ValidateVidGroupPeriod (const evTestChAttr attr, int ltsa, double T0Period, TimingViolationArray &violation);
    void PrintSpecs (FILE *file, int indent, const evTestChAttr attr);
};

//
// print the failures in the TimingViolationArray.
void PrintTransitionViolation (FILE *file, TimingViolationArray &violation, bool &header, int indent, VIntArray &failing_pins, bool is_unique = false);
void PrintTransitionViolationVLSI (FILE *file, TimingViolationArray &violation, const EVW_BaseWFCompiler* wfcompiler, bool &header_pins, int indent, VIntArray &failing_pins, bool is_unique);
void PrintTimesets (FILE *file, EVw_TValTiming timesets, int indent);

#endif
