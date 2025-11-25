#ifndef DNT_EV_STANDARD_CAL_HXX
#define DNT_EV_STANDARD_CAL_HXX

/* ***************************************************************************** */
#if defined (TPA)
#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif
class EV_StandardLevels : public EV_StandardCal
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
            VTERM,			  /* Ando */
	    EndLevelsDef
	};
   	EV_StandardLevels(evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   	~EV_StandardLevels();

   	void Resync();				/* update no calibration values */
   	void LoadCell(reg_names reg, int32 pin, struct ev_cal_table_t *values, int32 range);

	void LoadLevels (int32 pin, evS_LevelCalTypes type, struct ev_cal_table_t &values);
//	void LoadLVSwng (int32 pin, tr_float_t &values);

	void LoadPPmu (int32 pin, int type, struct ev_cal_table_t &values);
	void LoadPPmu (int32 pin, struct ev_cal_table_t &values);

//	void LoadPPmu (int32 pin, struct ev_cal_table_t &values);
//	void LoadPPmu (int32 pin, struct ev_cal_table_t &values);

   	struct ev_cal_table_t *GetLevelsCal (int32 pin, evS_LevelCalTypes type) const;

   	struct ev_cal_table_t *GetPPmuCal (int32 pin, int type) const;
   	struct ev_cal_table_t *GetPPmuCal (int32 pin) const;
   	struct ev_cal_table_t *GetVilHi(int32 pin) { return GetLevelsCal (pin, DVL); };
   	struct ev_cal_table_t *GetVihHi(int32 pin) { return GetLevelsCal (pin, DVH); };
   	struct ev_cal_table_t *GetIolLo(int32 pin) { return GetLevelsCal (pin, ISRC_5mA); };
   	struct ev_cal_table_t *GetIolHi(int32 pin) { return GetLevelsCal (pin, ISRC_50mA); };
   	struct ev_cal_table_t *GetIohLo(int32 pin) { return GetLevelsCal (pin, ISNK_5mA); };
   	struct ev_cal_table_t *GetIohHi(int32 pin) { return GetLevelsCal (pin, ISNK_50mA); };
   	struct ev_cal_table_t *GetVrefHi(int32 pin) { return GetLevelsCal (pin, VREF); };
   	struct ev_cal_table_t *GetTchHi(int32 pin) { return GetLevelsCal (pin, TCH); };
   	struct ev_cal_table_t *GetTclHi(int32 pin) { return GetLevelsCal (pin, TCL); };
//   	tr_float_t GetLVSwng(int32 pin) const;
        struct ev_cal_table_t *GetVtermHi(int32 pin) { return GetLevelsCal (pin, VTERM); }; /* Ando */
    private:
	struct ev_cal_table_t Levels[EndLevelsDef][PINS_PER_TPA];
	struct ev_cal_table_t PPmuForce[PINS_PER_TPA];
	struct ev_cal_table_t PPmuMeasure[evR_PE_MAX_INDEX][PINS_PER_TPA];	/* found in reg_arrays.h which is build generated */
};

#endif

/* ***************************************************************************** */

#endif // for DNT_EV_STANDARD_CAL_HXX
