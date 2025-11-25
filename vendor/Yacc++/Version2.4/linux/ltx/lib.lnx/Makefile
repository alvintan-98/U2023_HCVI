SKIP_GCOV := 1

include /vobs/lc-comp/cosmos/environment/make/base.mk

AR_TARGET := yxx

CXXSOURCES := \
	yy_asrt.cxx \
	yy_ast.cxx \
	yy_bktrk.cxx \
	yy_buf.cxx \
	yy_cmd.cxx \
	yy_err.cxx \
	yy_errst.cxx \
	yy_help.cxx \
	yy_inp.cxx \
	yy_inpfi.cxx \
	yy_inpge.cxx \
	yy_inpst.cxx \
	yy_lex.cxx \
	yy_lexfa.cxx \
	yy_lexle.cxx \
	yy_lexrd.cxx \
	yy_lexsm.cxx \
	yy_loc.cxx \
	yy_memen.cxx \
	yy_prof.cxx \
	yy_psr.cxx \
	yy_psrfa.cxx \
	yy_psrmm.cxx \
	yy_psrrd.cxx \
	yy_psrsk.cxx \
	yy_psrsm.cxx \
	yy_rdcsk.cxx \
	yy_ref.cxx \
	yy_reffc.cxx \
	yy_signc.cxx \
	yy_sym.cxx

CPPINCS := -Iinc.lnx -I../inc.lnx -I/vobs/src/include -I/vobs/ltx_mtp

CXXFLAGS := -fPIC -DBUILD_FOR_ENVISION

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-deprecated -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
