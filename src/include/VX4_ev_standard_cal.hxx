#ifndef VX4_EV_STANDARD_CAL_HXX
#define VX4_EV_STANDARD_CAL_HXX

/* ***************************************************************************** */
#if defined(TPA)
#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif
class EV_StandardLevels : public EV_StandardCal  /*  from standard_cal .h */
{
    public:
	enum evS_LevelCalTypes {
	    DVL,
	    DVH,
	    CVL,
	    CVH,
	    VREF,
	    ISRC_5mA,
	    ISNK_5mA,
	    ISRC_50mA,
	    ISNK_50mA,
	    TCL,
	    TCH,
	    SLEW_DVL,
	    SLEW_DVH, 
	    DIFF_LO,
	    DIFF_HI,
            VTT,
            PPCL,
            PPCH,
	    LVL,
	    LVSL,
	    LVH,
	    LVSH,
	    LVV,
	    LVSV, 
	    LVS, 
	    EndLevelsDef
	};
   	EV_StandardLevels(evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   	~EV_StandardLevels();

   	void Resync();				/* update no calibration values */
   	void ResyncMP();				/* update no calibration values */
   	void LoadCell(reg_names reg, int32 pin, struct ev_cal_table_t *values, int32 range);
   	void LoadCellMP(reg_names reg, int32 pin, struct ev_cal_table_m *values, int32 range);

	void LoadLevels (int32 pin, evS_LevelCalTypes type, struct ev_cal_table_t &values);
	void LoadLevelsMP (int32 pin, evS_LevelCalTypes type, struct ev_cal_table_m &values);

	void LoadPPmu (int32 pin, int type, struct ev_cal_table_t &values);
//	void LoadPPmuMP (int32 pin, int type, struct ev_cal_table_m &values);
	void LoadPPmuCommonMode (int32 pin, int type, tr_float_t &value);
	void LoadPPmuForce (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadPPmuForceMP (int32 pin, int type, struct ev_cal_table_m &values);

//	void LoadPPmu (int32 pin, struct ev_cal_table_t &values);
//	void LoadPPmu (int32 pin, struct ev_cal_table_t &values);

   	struct ev_cal_table_t *GetLevelsCal (int32 pin, evS_LevelCalTypes type) const;
   	struct ev_cal_table_m *GetLevelsCalMP (int32 pin, evS_LevelCalTypes type) const;
	struct ev_cal_table_t *GetPPmuCal (int32 pin, int type) const;
//	struct ev_cal_table_t *GetPPmuCal (int32 pin, int type) const;
	tr_float_t GetPPmuCommonMode (int32 pin, int ctype) const;
	struct ev_cal_table_t *GetPPmuForce (int32 pin, int type) const;
	struct ev_cal_table_m *GetPPmuForceMP (int32 pin, int type) const;
   	struct ev_cal_table_t *GetVilHi(int32 pin) { return GetLevelsCal (pin, DVL); };
   	struct ev_cal_table_m *GetVilHiMP(int32 pin) { return GetLevelsCalMP (pin, DVL); };
   	struct ev_cal_table_t *GetVihHi(int32 pin) { return GetLevelsCal (pin, DVH); };
   	struct ev_cal_table_m *GetVihHiMP(int32 pin) { return GetLevelsCalMP (pin, DVH); };
   	struct ev_cal_table_t *GetIolLo(int32 pin) { return GetLevelsCal (pin, ISRC_5mA); };
   	struct ev_cal_table_m *GetIolLoMP(int32 pin) { return GetLevelsCalMP (pin, ISRC_5mA); };
   	struct ev_cal_table_t *GetIolHi(int32 pin) { return GetLevelsCal (pin, ISRC_50mA); };
   	struct ev_cal_table_m *GetIolHiMP(int32 pin) { return GetLevelsCalMP (pin, ISRC_50mA); };
   	struct ev_cal_table_t *GetIohLo(int32 pin) { return GetLevelsCal (pin, ISNK_5mA); };
   	struct ev_cal_table_m *GetIohLoMP(int32 pin) { return GetLevelsCalMP (pin, ISNK_5mA); };
   	struct ev_cal_table_t *GetIohHi(int32 pin) { return GetLevelsCal (pin, ISNK_50mA); };
   	struct ev_cal_table_m *GetIohHiMP(int32 pin) { return GetLevelsCalMP (pin, ISNK_50mA); };
   	struct ev_cal_table_t *GetVrefHi(int32 pin) { return GetLevelsCal (pin, VREF); };
   	struct ev_cal_table_m *GetVrefHiMP(int32 pin) { return GetLevelsCalMP (pin, VREF); };
   	struct ev_cal_table_t *GetTchHi(int32 pin) { return GetLevelsCal (pin, TCH); };
   	struct ev_cal_table_m *GetTchHiMP(int32 pin) { return GetLevelsCalMP (pin, TCH); };
   	struct ev_cal_table_t *GetTclHi(int32 pin) { return GetLevelsCal (pin, TCL); };
   	struct ev_cal_table_m *GetTclHiMP(int32 pin) { return GetLevelsCalMP (pin, TCL); };
   	struct ev_cal_table_t *GetVtt(int32 pin) { return GetLevelsCal (pin, VTT); };
   	struct ev_cal_table_m *GetVttMP(int32 pin) { return GetLevelsCalMP (pin, VTT); };
   	struct ev_cal_table_t *GetPpcl(int32 pin) { return GetLevelsCal (pin, PPCL); };
   	struct ev_cal_table_m *GetPpclMP(int32 pin) { return GetLevelsCalMP (pin, PPCL); };
   	struct ev_cal_table_t *GetPpch(int32 pin) { return GetLevelsCal (pin, PPCH); }; 
   	struct ev_cal_table_m *GetPpchMP(int32 pin) { return GetLevelsCalMP (pin, PPCH); }; 

        struct ev_cal_table_t *GetLVL(int32 pin)   { return GetLevelsCal (pin, LVL); };
   	struct ev_cal_table_t *GetLVSL(int32 pin)  { return GetLevelsCal (pin, LVSL); };
   	struct ev_cal_table_t *GetLVH(int32 pin)   { return GetLevelsCal (pin, LVH); };
   	struct ev_cal_table_t *GetLVSH(int32 pin)  { return GetLevelsCal (pin, LVSH); };
   	struct ev_cal_table_t *GetLVV(int32 pin)   { return GetLevelsCal (pin, LVV); };
   	struct ev_cal_table_t *GetLVSV(int32 pin)  { return GetLevelsCal (pin, LVSV); }; 
   	struct ev_cal_table_t *GetLVS(int32 pin)   { return GetLevelsCal (pin, LVS); }; 
   	struct ev_cal_table_m *GetLVSMP(int32 pin)   { return GetLevelsCalMP (pin, LVS); }; 

  //   	tr_float_t GetLVSwng(int32 pin) const;
    private:
	struct ev_cal_table_t Levels[EndLevelsDef][PINS_PER_TPA];
	struct ev_cal_table_m LevelsMP[EndLevelsDef][PINS_PER_TPA];
	struct ev_cal_table_t PPmuForce[evR_PEPPMU_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_m PPmuForceMP[evR_PEPPMU_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_t PPmuMeasure[evR_PE_MAX_INDEX][PINS_PER_TPA];	/* found in reg_arrays.h which is build generated */
	tr_float_t PPmuCMode[evR_PE_MAX_INDEX][PINS_PER_TPA];	
};


/* ***************************************************************************** */
#endif

#endif // for VX4_EV_STANDARD_CAL_HXX
