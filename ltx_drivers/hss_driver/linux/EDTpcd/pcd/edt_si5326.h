
#ifndef EDT_SI5326_REGS_H
#define EDT_SI5326_REGS_H

#define EDT_SI5326_NREGS 48

#include "lib_two_wire.h"

typedef struct _si5326_regs {
    int spim;
    int bypass_reg;
    int fxdly;
    int ck_prior2;
    int ck_prior1;
    int bwsel_reg;
    int cksel_reg;
    int dhold;
    int sq_ical;
    int autosel_reg;
    int hist_del;
    int icmos;
    int sleep;
    int sfout2_reg;
    int sfout1_reg;
    int fosrefsel;
    int hlog_2;
    int hlog_1;
    int hist_avg;
    int dsbl2_reg;
    int dsbl1_reg;
    int pd_ck2;
    int pd_ck1;
    int clat;
    int flat_valid;
    int flat;
    int fos_en;
    int fos_thr;
    int valtime;
    int lockt;
    int ck2_bad_pin;
    int ck1_bad_pin;
    int lol_pin;
    int int_pin;
    int incdec_pin;
    int ck1_actv_pin;
    int cksel_pin;
    int ck_actv_pol;
    int ck_bad_pol;
    int lol_pol;
    int int_pol;
    int los2_msk;
    int los1_msk;
    int losx_msk;
    int fos2_msk;
    int fos1_msk;
    int lol_msk;
    int n1_hs;
    int nc1_ls;
    int nc2_ls;
    int n2_hs;
    int n2_ls;
    int n31;
    int n32;
    int clkin2rate;
    int clkin1rate;
    int ck2_actv_reg;
    int ck1_actv_reg;
    int los2_int;
    int los1_int;
    int losx_int;
    int clatprogress;
    int digholdvalid;
    int fos2_int;
    int fos1_int;
    int lol_int;
    int los2_flg;
    int los1_flg;
    int losx_flg;
    int fos2_flg;
    int fos1_flg;
    int lol_flg;
    int nvm_rev;
    int partnum_ro;
    int revid_ro;
    int rst_reg;
    int ical;
    int grade_ro;
    int independentskew1;
    int independentskew2;  
} EdtSI5326regs;



/* timing specific values */

typedef struct si_info {
    int n1_hs;
    int n1_ls;
    int n2_ls;
    int n2_hs;
    int n3;
    int bwsel;
    double output; /* output frequency */

} EdtSI53xx;





/* description of all register values */


extern EdtRegisterDescriptor si5326regs_map[];


EDTAPI void 
edt_vco_si5326_print(EdtSI53xx *sip);

EDTAPI double edt_vco_si5326_compute(double xtal, double target, EdtSI53xx *sip);

#endif
