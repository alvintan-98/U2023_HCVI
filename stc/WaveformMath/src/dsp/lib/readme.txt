================================================================================
            The step to transfer the package from UNIX to Windows NT
================================================================================

	1) Set a view, view tag toolbox3.2_15155;
	2) Create a directory that can be accessed from other system;
	3) Goto directory /vobs/tbsw/ltsource/dsp/winnt;
	4) Transfer all the necessary files to the template directory created in 
	   2), use the command:
		~>ntmake <the absulate directory name created in step2)>;
	5) Go to the template directory, make following modifications:
	   awg_lex.c
                 1645    fileno(...)     change to "_fileno("
	   wav_lex.c
                 1651    fileno(...)     change to "_fileno(";
	6) Go to Windows NT system, create a target directory which will be used 
	   to build dll file later;
	7) Use FTP or other tools to transfer all the files in the template 
	   directory(created in step2) to the target directory in NT;
	8) Go to the target directory in NT, lunch a Visual C++ session, and then
	   hook up the workspace file "dsp.dsw" in target directory;
	9) Run build dll.

================================================================================
                          CMS DYNAMIC LINK LIBRARY : dsp
================================================================================
The files was transfered from DSP Library of UNIX system on 12/01/00 by using
view: toolbox3.2_15155.
This package include all the files used by CMS' DSP DLL build package. The filelist in ICE DLL build package is the baseline to do the DLL build. The following work was done before doing DLL build:

adif_to_.c      
        326     recode("YREAL") force to int
        305     error           commented
        304     Dataptr         commented
        484     j               commented
        486     error           commented
awg_lex.c
        1645    fileno(...)     change to "_fileno("
awg_parse.c
        251     tok     commented
        739     count   commented
c30_fft_interface.c
        194     ffft_rl                 undefined, but c30_fft_interface.c is
                                        not included in the project;
        221     fft_halfsize            force to int
        292     c30_sine_table_fft_size force to unsigned long
        369     malloc(fft_size*0.5)    malloc((int)(fft_size*0.5))
chebyshev.c
        231     xn,i,j  commented
        235     xj      commented
        235     tpf     commented
compcheck.c
        231     j       commented
cp_wf.c
        222     error   commented
cross.c
        99      error   commented
cubic
        303     done    commented 303-306
        836     unscale force to int
                unscale force to int
dig_corr.c
        191     offset/wave_scale(inWf) + 0.5   force to int
        152     type                            commented
dnl_sine_meas.c
        536     missingCodeThreshold    force to int
        378     va                      commented
        401     b                       commented
        388     vLast                   commented
        402     amp                     commented
        400     m                       commented
        399     n                       commented
errors.c
        343     msg     commented
functs.c
        1072    i       commented
        1123    i       commented
group_delay.c
        264     bw_limit        force to int
        264     wave_scale(out_wf)      force to int
histogram.c
        372     returnValue     commented
        375     nbrSamples      commented
inl_dnl_ramp_meas.c
        137,175,197,203,
        235             j,nbr_segs              force to int
        484             i,nbr_segs              force to int
        496/2,507,521   wave_size(),size        force to int
        552             i,nbr_codes             force to int
        570,588,643     i,nbr_segs              force to int
        934,944         i,nbr_segs              force to int
        938             i,nbr_segs,remain       force to int
        986             i,idx                   force to int
        1170,1197,1198,1216,1234,1252,1266,1325,1331,1337,
        1343            i,nbr_segs              force to int
        1259            i,count force to        int
int.c
        620     lim     commented
mag_meas.c
        184     polar_scale     commented
marker.c
        2179    mkr     commented
        2178    status  commented
        2180    myType  commented
        2232    status  commented
        2234    myType  commented
median_meas.c
        89      cmpr    directly"return 1;"
mnprime.c
        193     j       commented
        317     retBool commented
muxdemux_cp.c
        220     log10(...)              force to int
        233     cp_capture_enable       undefined,but muxdemux_cp.c is not 
                                        included in the project;
parser.c
        1174    sumCheck                                force to int
        1792    psp->scanState.number.value.real        force to int
        1919    setValuesSize/sizeof(Encoded)           force to int
pls_calc.c
        292,295,301,304 r,f     force to int
ratios.c
        1072    (window * one_over_wavescale + 0.5)     force to int
        1076    (cur_start * one_over_wavescale + 0.5)  force to int
reorder.c
        288,291,297,300,311,306,317,322,432,441,456,465,482,491,508
        ,517    num_samples     force to int
        290     wf_val  force to int
        422     best_fract_index        force to int
rfft.c
        224     xarr    commented
        238     tempo   commented
ser_par.c
        889     frame_mask = (1 << frame - 1)   frame_mask = (1 << (frame - 1))
step_pad_wf.c
        195     (window * one_over_wave_scale + 0.5)    force to int
        222     (cur_start * one_over_wave_scale + 0.5) force to int
        230     average force to int
te_meas_cp.c
        236     cp_capture_enable       undefined, but te_meas_cp.c is not
                                        included in the project;
te_meas_wf.c
        256     (offset / wave_scale(wf))       force to int
wav_parse.c
        303     mkrText commented
wc_arith.c
        126,239,352     rconst          force to int
        890             (rconst / inVi) force to int
wf_abs.c
        152     val     force to int
wf_awg.c
        164     min_packet_size                         force to int
        289     max_packet_size                         force to int
        296     (max_packet_size + min_packet_size)     force to int
        335     (anint(data * scale + offset)           force to int
        356     max_packet_size                         force to int
        362     (max_packet_size + min_packet_size)     force to int
        752,752 q,r,string                              commented
wf_capture.c
        161             add "return NOERROR;" to the end
wf_codes.c
        481                     dVal2   commented
        723                     dVal2   commented
        958                     pow(10.0, (double) i)   force to unsigned int
        1235,1496,1563,2033     result  force to int
wf_concat.c
        41,42   j,i     commented
wf_norm.c
        140     type    commented
wf_swav.c
        592     last parameter of wf_encode(...)        change to 0
        436     max                                     commented
        957     strlen                                  force to int
spd.h
        24      MINSHORT        add"#ifndef MINSHORT"
        25      MINLONG         add"#ifndef MINLONG"
dsp_defs.h
        306     ERROR   add"#undef ERROR"
wf_to_ad.c
        159     *clock  commented
        155     tv      commented
        546     i       commented
        763     strlen  force to int
        830     len,i,j force to int
wf_wav.c
        223     strlen  force to int
        154     *clock  commented
        166     tv      commented

The following files are copied directly from the filelist of ICE version:
awg_lex.c
dsp.cpp
dsp.def
StdAfx.h
StdAfx.cpp
wav_lex.c

dsp.h combine the content both in CMS' package and in ICE package but to deal
with both UNIX and NT cases, a "#ifdef" is added to switch between the 2 system

dsp.dsp
    This file (the project file) contains information at the project level and
    is used to build a single project or subproject. Other users can share the
    project (.dsp) file, but they should export the makefiles locally.

dsp.cpp
    This is the main DLL source file.

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named dsp.pch and a precompiled types file named StdAfx.obj.

////////////////////////////////////////////////////////////////////////////////
Note:
Both ICE and CMS has the same header file--dsp.h
    This file contains the DLL exports in ICE package but doesn't include the 
same information in CMS package. The file in ICE and CMS is different even 
they have same name.
////////////////////////////////////////////////////////////////////////////////

The following files doesn't include in ICE's DSP project but included in CMS 
project, but they are actually not used in CMS' DSP project:
c30_fft_interface.c
muxdemux_cp.c
te_meas_cp.c
wf_awg.c
