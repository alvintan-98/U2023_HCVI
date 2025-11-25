#
LIB_DDP_CORE_DIR=/ltx/lib

LIBDIR:=/ltx/extm/ovi/lib
DDAS:=/ltx/com/DDas -target fx1
DDLD:=/ltx/com/DDld -target fx1

DDAS_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDAS)
DDLD_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDLD)

%.do: %.ds FxWireDiagTest.eva
	$(DDAS_CMD) -o $@ $<

CSRC:= 	

NORMAL_PSRC:=  SerialSend8bitRepeats.ds


LONG_PSRC := 


GENERATED_PSRC := 


SHORT_LINKED := 

SHORT_PSRC:= $(NORMAL_PSRC) $(GENERATED_PSRC)
PSRC:=$(SHORT_PSRC) $(LONG_PSRC)

SHORT_POBJ:=$(SHORT_PSRC:%.ds=%.do) $(SHORT_LINKED)

POBJ:=$(PSRC:%.ds=%.do) $(SHORT_LINKED)

ERROR_POBJ:=

all:    $(POBJ)

short: $(SHORT_POBJ)

errors: $(ERROR_POBJ)


clean:	
	rm -f $(POBJ) $(GENERATED_PSRC) $(LONG_PSRC)
