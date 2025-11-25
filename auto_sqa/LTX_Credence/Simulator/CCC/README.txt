
This test is to be run on both CentOS4/5 and especially on CentOS6.2
======================================================================
set_os <R15.8 or later OS to be tested>
cd CCC_starter_kit/Cfiles
make linux_r14_3
cd ..
./create_REL_DIR
cd REL_DIR/
launcher -f
use a EX simulatore
Load verify.eva
Press Start
Dataviewer should display:
    Bus Semaphore enabled using tcid 30
    Ramp max:  6.28 Ramp min:  0.00
    Sine max:  1.00 Sine min:  -1.00
    FFTW max:  84.46e-9 FFTW min:  -1.00
    Dual max:  1.49 Dual min:  -1.49
    The following should have been written to your Log file: /tmp/MyLog.txt
     >>> From MyQuickFoxNew: maxlen=255, original len=20, new len=45 text=The quick brown fox jumped over the lazy dog.
If so, test passes.

