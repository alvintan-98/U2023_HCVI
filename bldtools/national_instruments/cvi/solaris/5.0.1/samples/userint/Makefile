CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/toolbox

all: 2yaxis autostrp build callback canvas canvsbmk chart cursors drawpad events getusrev graphs intgraph io keyfiltr listbox listdelx menus moustate panels picture piedemo popups textbox timeaxis timerctl

2yaxis: 2yaxis.c 2yaxis.h
	$(CC) $(CFLAGS) 2yaxis.c -o $@ $(LDFLAGS)

autostrp: autostrp.c autostrp.h
	$(CC) $(CFLAGS) -o $@ autostrp.c $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

build: build.c
	$(CC) $(CFLAGS) build.c -o $@ $(LDFLAGS)

callback: callback.c callback.h
	$(CC) $(CFLAGS) callback.c -o $@ $(LDFLAGS)

canvas: canvas.c canvas.h
	$(CC) $(CFLAGS) canvas.c -o $@ $(LDFLAGS)

canvsbmk: canvsbmk.c canvsbmk.h
	$(CC) $(CFLAGS) canvsbmk.c -o $@ $(LDFLAGS)

chart: chart.c chart.h
	$(CC) $(CFLAGS) chart.c -o $@ $(LDFLAGS)

cursors: cursors.c cursors.h
	$(CC) $(CFLAGS) cursors.c -o $@ $(LDFLAGS)

drawpad: drawpad.c drawpad.h
	$(CC) $(CFLAGS) drawpad.c -o $@ $(LDFLAGS)

events: events.c events.h
	$(CC) $(CFLAGS) events.c -o $@ $(LDFLAGS)

getusrev: getusrev.c getusrev.h
	$(CC) $(CFLAGS) getusrev.c -o $@ $(LDFLAGS)

graphs: graphs.c graphs.h
	$(CC) $(CFLAGS) graphs.c -o $@ $(LDFLAGS)

intgraph: intgraph.c intgraph.h
	$(CC) $(CFLAGS) -o $@ intgraph.c $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

io: io.c
	$(CC) $(CFLAGS) io.c -o $@ $(LDFLAGS)

keyfiltr: keyfiltr.c keyfiltr.h
	$(CC) $(CFLAGS) keyfiltr.c -o $@ $(LDFLAGS)

listbox: listbox.c listbox.h
	$(CC) $(CFLAGS) listbox.c -o $@ $(LDFLAGS)

listdelx: listdelx.c listdelx.h
	$(CC) $(CFLAGS) listdelx.c -o $@ $(LDFLAGS)

menus: menus.c menus.h
	$(CC) $(CFLAGS) menus.c -o $@ $(LDFLAGS)

moustate: moustate.c moustate.h
	$(CC) $(CFLAGS) moustate.c -o $@ $(LDFLAGS)

panels: panels.c panels.h
	$(CC) $(CFLAGS) panels.c -o $@ $(LDFLAGS)

picture: picture.c picture.h
	$(CC) $(CFLAGS) picture.c -o $@ $(LDFLAGS)

piedemo: piedemo.c piedemo.h piechart.c piechart.h
	$(CC) $(CFLAGS) -o $@ piedemo.c piechart.c $(LDFLAGS)

popups: popups.c popups.h
	$(CC) $(CFLAGS) popups.c -o $@ $(LDFLAGS)

textbox: textbox.c textbox.h
	$(CC) $(CFLAGS) textbox.c -o $@ $(LDFLAGS)

timeaxis: timeaxis.c timeaxis.h
	$(CC) $(CFLAGS) timeaxis.c -o $@ $(LDFLAGS)

timerctl: timerctl.c timerctl.h
	$(CC) $(CFLAGS) timerctl.c -o $@ $(LDFLAGS)
