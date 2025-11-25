
Here's how to rebuild the help screens and register bitfield decoders for the
PD3 python dumper.  This should be done whenever the PD3 functional spec is
updated (/vobs/idrivers/XDB/Phoenix/FuncSpec/PD3x.docx).

cd /vobs/idrivers/vi/pd3x/inhouse/libs/cp
cleartool co -nc decoders.py reghelp.py
tools/mkhelp.py >! reghelp.py
tools/mkdecoders.py >! decoders.py

Future enhancement (TODO):
This procedure should be added to the Makefile.  The reghelp.py and
decoders.py files should be derived objects, not checked-in elements.

