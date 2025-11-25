include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: bif_help_strip

bif_help_strip:	bif_help_strip.c
	$(CC) $^ -o $@

