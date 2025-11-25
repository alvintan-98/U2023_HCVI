include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: bld_ftab

bld_ftab:	bld_ftab.c
	$(CC) -DLINUX_TARGET -I/vobs/ltx_mtp -I/vobs/ltx_drivers -I/vobs/ltx_sys -I/vobs/ltx_libs -I/vobs/ltx_ui -I/vobs/ltx_libs $^ -o $@

bif_help_strip:	bif_help_strip.c
	$(CC) $^ -o $@

