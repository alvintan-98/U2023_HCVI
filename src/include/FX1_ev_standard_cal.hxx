#ifndef FX1_EV_STANDARD_CAL_HXX
#define FX1_EV_STANDARD_CAL_HXX
/* ***************************************************************************** */
#if defined(TPA)

#include <standard_cal.h>
class EV_StandardLevels : public EV_StandardCal
{
    public:
	enum evS_LevelCalTypes {
	    DVL,
	    DVH,
	    CVL,
	    CVL_HV,
	    CVH,
	    CVH_HV,
	    VREF,
            IOL,
	    IOH,
	    TCL,
	    TCH,
	    VTT,
            VTRM,
	    HVTRM,
            PPMUFV,
            PPCL,
            PPCH,
	    R1M,
	    R100K,
	    R10K,
	    R1K,
	    R80,
	    EndLevelsDef
	};

	enum evS_GainOffsetTypes {
            PPMUGA,
	    PPMUOA,
            PPMUGB,
	    PPMUOB,
            PPMUGC,
	    PPMUOC,
            PPMUGD,
	    PPMUOD,
            PPMUGE,
	    PPMUOE,
            PPMUFVGN,
	    PPMUFVOF,
	    DVHGN,
	    DVHOF,
	    DVLGN,
	    DVLOF,
	    CVHGN,
	    CVHOF,
	    CVLGN,
	    CVLOF,
	    VTRMGN,
	    VTRMOF,
            VREFGN,
	    VREFOF,
	    TCHGN,
	    TCHOF,
	    TCLGN,
	    TCLOF,
	    PPCHGN,
	    PPCHOF,
	    PPCLGN,
	    PPCLOF,
	    ISNKGN,
	    ISNKOF,
	    ISRCGN,
	    ISRCOF,
	    EndGainOffsetDef
	};
   	EV_StandardLevels(evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   	~EV_StandardLevels();

   	void Resync();				/* update no calibration values */
   	void LoadCell(reg_names reg, int32 pin, struct ev_cal_table_t *values, int32 range);

	void LoadLevels (int32 pin, evS_LevelCalTypes type, struct ev_cal_table_t &values);
        void LoadLevels (int32 pin, evS_LevelCalTypes type, struct EVk_offset_t &values);
	void LoadPPmuCommonMode (int32 pin, int type, tr_float_t &value);
	void LoadPPmuFI (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadPPmuMeas (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadPmuMax (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadPmuMin (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadGain (int32 pin, evS_GainOffsetTypes type, struct ev_cal_table_t &values);
	void LoadOff (int32 pin, evS_GainOffsetTypes type, struct ev_cal_table_t &values);
        struct ev_cal_table_t *GetLevelsCal (int32 pin, evS_LevelCalTypes type) const;
        struct ev_cal_table_t *GetLevelsGainCal (int32 pin, evS_GainOffsetTypes type) const;
        struct ev_cal_table_t *GetLevelsOffsetCal (int32 pin, evS_GainOffsetTypes type) const;
        struct ev_cal_table_t *GetPmuGainCal (int32 pin, evS_GainOffsetTypes type) const;
  	struct ev_cal_table_t *GetPmuoffsetCal (int32 pin, evS_GainOffsetTypes type) const;
	struct ev_cal_table_t *GetPPmuMeasCal (int32 pin, int type) const;
	struct ev_cal_table_t *GetPmuMaxCal (int32 pin, int type) const;
	struct ev_cal_table_t *GetPmuMinCal (int32 pin, int type) const;
	tr_float_t GetPPmuCommonMode (int32 pin, int ctype) const;
	struct ev_cal_table_t *GetPPmuFI (int32 pin, int type) const;
   	struct ev_cal_table_t *GetVilHi(int32 pin) { return GetLevelsCal (pin, DVL); };
   	struct ev_cal_table_t *GetVihHi(int32 pin) { return GetLevelsCal (pin, DVH); };
   	struct ev_cal_table_t *GetIol(int32 pin) { return GetLevelsCal (pin, IOL); };
   	struct ev_cal_table_t *GetIoh(int32 pin) { return GetLevelsCal (pin, IOH); };
   	struct ev_cal_table_t *GetVrefHi(int32 pin) { return GetLevelsCal (pin, VREF); };
        struct ev_cal_table_t *GetVtrmHi(int32 pin) { return GetLevelsCal (pin, VTRM); };
        struct ev_cal_table_t *GetVtrmhHi(int32 pin) { return GetLevelsCal (pin, HVTRM); };
        struct ev_cal_table_t *GetTchHi(int32 pin) { return GetLevelsCal (pin, TCH); };
   	struct ev_cal_table_t *GetTclHi(int32 pin) { return GetLevelsCal (pin, TCL); };
   	struct ev_cal_table_t *GetVtt(int32 pin) { return GetLevelsCal (pin, VTT); };
   	struct ev_cal_table_t *GetPPmuFV(int32 pin) { return GetLevelsCal (pin, PPMUFV); };
   	struct ev_cal_table_t *GetPpcl(int32 pin) { return GetLevelsCal (pin, PPCL); };
   	struct ev_cal_table_t *GetPpch(int32 pin) { return GetLevelsCal (pin, PPCH); };
        struct ev_cal_table_t *GetPPmuGA(int32 pin) { return GetPmuGainCal (pin, PPMUGA); };
        struct ev_cal_table_t *GetPPmuOA(int32 pin) { return GetPmuoffsetCal (pin, PPMUOA); };
        struct ev_cal_table_t *GetPPmuGB(int32 pin) { return GetPmuGainCal (pin, PPMUGB); };
        struct ev_cal_table_t *GetPPmuOB(int32 pin) { return GetPmuoffsetCal (pin, PPMUOB); };
        struct ev_cal_table_t *GetPPmuGC(int32 pin) { return GetPmuGainCal (pin, PPMUGC); };
        struct ev_cal_table_t *GetPPmuOC(int32 pin) { return GetPmuoffsetCal (pin, PPMUOC); };
        struct ev_cal_table_t *GetPPmuGD(int32 pin) { return GetPmuGainCal (pin, PPMUGD); };
        struct ev_cal_table_t *GetPPmuOD(int32 pin) { return GetPmuoffsetCal (pin, PPMUOD); };
        struct ev_cal_table_t *GetPPmuGE(int32 pin) { return GetPmuGainCal (pin, PPMUGE); };
        struct ev_cal_table_t *GetPPmuOE(int32 pin) { return GetPmuoffsetCal (pin, PPMUOE); };
        struct ev_cal_table_t *GetPPmuFVGN(int32 pin) { return GetPmuGainCal (pin, PPMUFVGN); };
        struct ev_cal_table_t *GetPPmuFVOF(int32 pin) { return GetPmuoffsetCal (pin, PPMUFVOF); };
   	struct ev_cal_table_t *GetVilGN(int32 pin) { return GetLevelsGainCal(pin, DVLGN); };
   	struct ev_cal_table_t *GetVilOF(int32 pin) { return GetLevelsOffsetCal(pin, DVLOF); };
   	struct ev_cal_table_t *GetVihGN(int32 pin) { return GetLevelsGainCal (pin, DVHGN); };
   	struct ev_cal_table_t *GetVihOF(int32 pin) { return GetLevelsOffsetCal (pin, DVHOF); };
   	struct ev_cal_table_t *GetCvhGN(int32 pin) { return GetLevelsGainCal (pin, CVHGN); };
   	struct ev_cal_table_t *GetCvhOF(int32 pin) { return GetLevelsOffsetCal (pin, CVHOF); };
   	struct ev_cal_table_t *GetCvlGN(int32 pin) { return GetLevelsGainCal (pin, CVLGN); };
   	struct ev_cal_table_t *GetCvlOF(int32 pin) { return GetLevelsOffsetCal (pin, CVLOF); };
        struct ev_cal_table_t *GetVtrmGN(int32 pin) { return GetLevelsGainCal (pin, VTRMGN); };
        struct ev_cal_table_t *GetVtrmOF(int32 pin) { return GetLevelsOffsetCal (pin, VTRMOF); };
   	struct ev_cal_table_t *GetVrefGN(int32 pin) { return GetLevelsGainCal (pin, VREFGN); };
   	struct ev_cal_table_t *GetVrefOF(int32 pin) { return GetLevelsOffsetCal (pin, VREFOF); };
        struct ev_cal_table_t *GetTchGN(int32 pin) { return GetLevelsGainCal (pin, TCHGN); };
        struct ev_cal_table_t *GetTchOF(int32 pin) { return GetLevelsOffsetCal (pin, TCHOF); };
   	struct ev_cal_table_t *GetTclGN(int32 pin) { return GetLevelsGainCal (pin, TCLGN); };
   	struct ev_cal_table_t *GetTclOF(int32 pin) { return GetLevelsOffsetCal (pin, TCLOF); };
   	struct ev_cal_table_t *GetPpclGN(int32 pin) { return GetLevelsGainCal (pin, PPCLGN); };
   	struct ev_cal_table_t *GetPpclOF(int32 pin) { return GetLevelsOffsetCal (pin, PPCLOF); };
   	struct ev_cal_table_t *GetPpchGN(int32 pin) { return GetLevelsGainCal (pin, PPCHGN); };
   	struct ev_cal_table_t *GetPpchOF(int32 pin) { return GetLevelsOffsetCal (pin, PPCHOF); };
  	struct ev_cal_table_t *GetIsnkGN(int32 pin) { return GetLevelsGainCal (pin, ISNKGN); };
   	struct ev_cal_table_t *GetIsnkOF(int32 pin) { return GetLevelsOffsetCal (pin, ISNKOF); };
  	struct ev_cal_table_t *GetIsrcGN(int32 pin) { return GetLevelsGainCal (pin, ISRCGN); };
   	struct ev_cal_table_t *GetIsrcOF(int32 pin) { return GetLevelsOffsetCal (pin, ISRCOF); };

    private:
	struct ev_cal_table_t Levels[EndLevelsDef][PINS_PER_TPA];
	struct ev_cal_table_t PPmuFI[evR_PEPPMUFI_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_t PPmuMeasure[evR_PEPMEM_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_t GainReg[EndGainOffsetDef][PINS_PER_TPA];
	struct ev_cal_table_t OffsetReg[EndGainOffsetDef][PINS_PER_TPA];
	tr_float_t PPmuCMode[evR_PEPPMUFI_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_t PmuMax[evR_PEPMEM_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_t PmuMin[evR_PEPMEM_MAX_INDEX][PINS_PER_TPA];
};

extern tr_float_t read_cal_value(reg_names reges, int pins);

class EV_StandardHsio : public EV_StandardCal
{
    enum formatType { FMT01,
		      FMT02,
		      FMT04,
		      FMT08,
		      FMT16,
		      FMT32
    };

    EVk_hsio_cal_t dat[MAX_HSIO_SYS_BOARD_QTY];
    static EVk_hsio_lvdsCal_t lvdsDat[EV_HSIO_MAX_SD_NUM];
    static int index (int tch, formatType fType=FMT32); // by default it is one per instrument.
public:
    EV_StandardHsio (evS_calibration_type def_type, int32 head);
    ~EV_StandardHsio (void);
    void Resync(void);
    void store (int tch, EVk_hsio_cal_t *cal_dat);
    void setLvdsData (int tch, EVk_hsio_lvdsCal_t *lvdsData);
    tr_float_t adjust (int tch, tr_float_t raw);

    static int getLvds_i (int tch);
    static int getLvds_o (int tch);

    static const int CENTER_DCM = 60;
};
#endif
/* ***************************************************************************** */

#endif //  for FX1_EV_STANDARD_CAL_HXX
