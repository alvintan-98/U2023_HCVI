#
HOSTTYPE=unix
OSTYPE=$(shell uname)

LIB_DDP_CORE_DIR=/ltx/lib

LIBDIR:=/ltx/extm/ovi/lib
DDAS:=/ltx/com/DDas -target fx1
DDLD:=/ltx/com/DDld -target fx1

DDAS_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDAS)
DDLD_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDLD)

%.do: %.ds FxMixedFlow.eva
	$(DDAS_CMD) -o $@ $<

%.epf:%.evo FxMixedFlow.eva
	epc -t FX1 -f -c FxMixedFlow.eva

CSRC:= 	

MSD_PSRC:=MSD_Pattern1.ds \
	MSD_Pattern2.ds \
	CPM_nop_1k_fail1of4.ds \
	CPM_nop_2803_F1.ds \
	CPM_nop_2k_fail1of8.ds \
	CPM_nop_3k_pass10.ds \
	CPM_nop_763_F1.ds

MSD_POBJ:=$(MSD_PSRC:%.ds=%.do)

VLSI_POBJ:=VLSI_Pattern1.epf VLSI_Pattern2.epf

POBJ:=$(MSD_POBJ) $(VLSI_POBJ)

all:    $(POBJ)

msd : $(MSD_POBJ)

clean:	
	rm -f $(POBJ) $(GENERATED_PSRC) $(LONG_PSRC)


# DO NOT DELETE

