#include <Unison.h>
extern TMResultM UC_capt_verify_FBFA2( StringS mythrd, IntS s_tart, IntS stb2chk, IntS passcyc,
                    StringS formats, PinML mypins, FloatS STROBE,
						  IntS testnum, TMResultM pretest, IntS ArrayInd);
extern BoolM UC_ReadAndCompare (StringS mythrd, IntS s_tart, IntS stb2chk, PinML mypins, StringS formats, IntS testnum, UnsignedM2D generic_array, StringS DriveSTR, FloatS STROBE,int ArrayInd);
//extern BoolM UC_search_digital (IntS testnum, StringS searchthrd, IntS edgenum, PinML searchpinsstr, FloatS realval, FloatS offset_good, FloatS offset_bad, IntS nsteps, IntS numfunctest);
extern TMResultM UC_assign_array1();
extern void clear_FailLogPin ();
extern void UC_print_FailLogPin (PinML mypins, TMResultM& FailSite);
extern TMResultM UC_loop_control (IntS NumPerSteps, IntS NumT0Steps, BoolS &DONE);
