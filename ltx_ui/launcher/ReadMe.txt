
From:	Todor Petrov/WW/LTX@LTX
To:	Adel Sawaya/NA/LTXC@LTXC
Cc:	dcv_group, sw_arch, sw_department, sw_dept, sw_developers
Date:	10/28/2009 03:13 PM
Subject:	Re: user_config for x_series 


It means that the board info on the line needs to be passed to the OVI driver.
 That is not a mistake. The OVI driver does the board info processing for many boards.
 It serves the purpose of a system driver from that perspective.
 I guess this is done for boards that don't have their own Steptech drivers.
 See the default simulators if you believe you are dealing with an incorrect file.
Todor



From:	Adel Sawaya/NA/LTXC@LTXC
To:	sw_department, sw_dept, sw_developers, sw_arch
Cc:	dcv_group
Date:	10/28/2009 06:01 PM
Subject:	user_config for x_series 


Can someone tell me what does "-ovi" means in the /u/asawaya/synchro_sim/asawaya_HSIO_EX_FX1_sim/pwrup/user_config ?

Below is an example of a user_config file from the FX1:

CRATE  100 : CX_CRATE
    P214 : HP3458A 874-5193-00-?-? -opt -ovi -GPIB_24

CRATE  101 : EX_TESTHEAD_FX1
    P1 : STEPBUSII_ADAP_NEW 974-0026-01-06-? -ovi 
    P2 : OCTAL_VI         974-122-00-09-?  -ovi  --1..8
     P9 : DSP_AWG          974-121-00-AC-?  -opt  -dsp  --1..2 
   P10 : DSP_AWG          974-121-00-AC-?  -opt  -dsp  --3..4
   P11 : DSP_DIGITIZER    974-120-00-04-?  -opt  -dsp  --3..4 
   P113 : TH_TMBDFX_TMU              974-1011-00-AA-?  -opt -ovi  
  P46 : TH_PECFX         974-1008-00-AA-?  -opt -ovi  --192..207
   P47 : TH_PECFX         974-1008-00-AA-?  -opt -ovi  --160..175
   P48 : TH_PECFX         974-1008-00-AA-?  -opt -ovi  --128..143

Thanks
AdelS.

