CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: convolve correlat interp mode nonlnfit peak_est phasedif pulse windowng

convolve: convolve.c convolve.h
	$(CC) $(CFLAGS) convolve.c -o $@ $(LDFLAGS)

correlat: correlat.c correlat.h
	$(CC) $(CFLAGS) correlat.c -o $@ $(LDFLAGS)

interp: interp.c interp.h
	$(CC) $(CFLAGS) interp.c -o $@ $(LDFLAGS)

mode: mode.c mode.h
	$(CC) $(CFLAGS) mode.c -o $@ $(LDFLAGS)

nonlnfit: nonlnfit.c nonlnfit.h
	$(CC) $(CFLAGS) nonlnfit.c -o $@ $(LDFLAGS)

peak_est: peak_est.c peak_est.h
	$(CC) $(CFLAGS) peak_est.c -o $@ $(LDFLAGS)

phasedif: phasedif.c phasedif.h
	$(CC) $(CFLAGS) phasedif.c -o $@ $(LDFLAGS)

pulse: pulse.c pulse.h
	$(CC) $(CFLAGS) pulse.c -o $@ $(LDFLAGS)

windowng: windowng.c windowng.h
	$(CC) $(CFLAGS) windowng.c -o $@ $(LDFLAGS)
