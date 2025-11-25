#------------------------------------------------------------------------------
# Include this makefile in diags only, to support LTXC_DIAG_PATH. SPR 139858
#------------------------------------------------------------------------------

ifeq ($(origin LTXC_DIAG_PATH), environment)

# This "if" statement is for debugging diags with LTXC_DIAG_PATH. See SPR 139858
	CPPINCS := \
		$(CPPINCS) \
		-I/ltx/include
	LIBPATHS := \
		$(LIBPATHS) \
		-L/ltx/lib \
		-Wl,-rpath=/ltx/lib \
		-L/ltx/idrivers/digital/xs_digital \
		-Wl,-rpath=/ltx/idrivers/digital/xs_digital

diag_compile_Message:
	@echo Build Error: Environment variable LTXC_DIAG_PATH must not be set during a nightly build. It is '"'$(LTXC_DIAG_PATH)'"'

prebuild diags install_diags compile library $(LOCAL_DEST)/%.o :: diag_compile_Message

endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk
