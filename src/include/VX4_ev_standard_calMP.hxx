#ifndef VX4_EV_STANDARD_CALMP_HXX
#define VX4_EV_STANDARD_CALMP_HXX

/* ***************************************************************************** */
#if defined(TPA)
#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif
class EV_StandardLevelsMP : public EV_StandardCal  /*  from standard_cal .h */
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
   	EV_StandardLevelsMP(evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   	~EV_StandardLevelsMP();

   	void Resync();				/* update no calibration values */
   	void LoadCell(reg_names reg, int32 pin, struct ev_cal_table_m *values, int32 range);
	void LoadLevels (int32 pin, evS_LevelCalTypes type, struct ev_cal_table_m &values);
	void LoadPPmu (int32 pin, int type, struct ev_cal_table_m &values);
	void LoadPPmuCommonMode (int32 pin, int type, tr_float_t &value);
	void LoadPPmuForce (int32 pin, int type, struct ev_cal_table_m &values);

   	struct ev_cal_table_m *GetLevelsCal (int32 pin, evS_LevelCalTypes type) const;
	struct ev_cal_table_m *GetPPmuCal (int32 pin, int type) const;
	tr_float_t GetPPmuCommonMode (int32 pin, int ctype) const;
	struct ev_cal_table_m *GetPPmuForce (int32 pin, int type) const;
   	struct ev_cal_table_m *GetVil(int32 pin) { return GetLevelsCal (pin, DVL); };
   	struct ev_cal_table_m *GetVih(int32 pin) { return GetLevelsCal (pin, DVH); };
   	struct ev_cal_table_m *GetIolLo(int32 pin) { return GetLevelsCal (pin, ISRC_5mA); };
   	struct ev_cal_table_m *GetIolHi(int32 pin) { return GetLevelsCal (pin, ISRC_50mA); };
   	struct ev_cal_table_m *GetIohLo(int32 pin) { return GetLevelsCal (pin, ISNK_5mA); };
   	struct ev_cal_table_m *GetIohHi(int32 pin) { return GetLevelsCal (pin, ISNK_50mA); };
   	struct ev_cal_table_m *GetVref(int32 pin) { return GetLevelsCal (pin, VREF); };
   	struct ev_cal_table_m *GetTch(int32 pin) { return GetLevelsCal (pin, TCH); };
   	struct ev_cal_table_m *GetTcl(int32 pin) { return GetLevelsCal (pin, TCL); };
   	struct ev_cal_table_m *GetVtt(int32 pin) { return GetLevelsCal (pin, VTT); };
   	struct ev_cal_table_m *GetPpcl(int32 pin) { return GetLevelsCal (pin, PPCL); };
   	struct ev_cal_table_m *GetPpch(int32 pin) { return GetLevelsCal (pin, PPCH); }; 
   	struct ev_cal_table_m *GetLVL(int32 pin)   { return GetLevelsCal (pin, LVL); };
   	struct ev_cal_table_m *GetLVSL(int32 pin)  { return GetLevelsCal (pin, LVSL); };
   	struct ev_cal_table_m *GetLVH(int32 pin)   { return GetLevelsCal (pin, LVH); };
   	struct ev_cal_table_m *GetLVSH(int32 pin)  { return GetLevelsCal (pin, LVSH); };
   	struct ev_cal_table_m *GetLVV(int32 pin)   { return GetLevelsCal (pin, LVV); };
   	struct ev_cal_table_m *GetLVSV(int32 pin)  { return GetLevelsCal (pin, LVSV); }; 
   	struct ev_cal_table_m *GetLVS(int32 pin)   { return GetLevelsCal (pin, LVS); }; 

    private:
	struct ev_cal_table_m Levels[EndLevelsDef][PINS_PER_TPA];
	struct ev_cal_table_m PPmuForce[evR_PEPPMU_MAX_INDEX][PINS_PER_TPA];
	struct ev_cal_table_m PPmuMeasure[evR_PE_MAX_INDEX][PINS_PER_TPA];	/* found in reg_arrays.h which is build generated */
	tr_float_t PPmuCMode[evR_PE_MAX_INDEX][PINS_PER_TPA];	
};

/* ***************************************************************************** */
#endif

#endif // for VX4_EV_STANDARD_CALMP_HXX
