

//----- ----------------------------------------------
//----- 
//-----   Basic steps to run the program
//----- 
//----- ----------------------------------------------


Step .5:  Load one of the evas in the PGM directory (33_pts1000.eva or 
          33_pts310.eva) depending on which PTS you have. Also, the
          tester must have a PM_COMBO_CIF board.

Step 1:   At the Operator Tool, press Start to execute the test one time. 
          An error message appears ("Fixed-value violation!..."). At the 
          Error Tool, click continue to dissmiss the error. The test passes 
          and bins to "PassAll".

Step 2:   At the Operator Tool, set the break mode to "Trigger". Press "Start" 
          again and the Breakpoint Tool appears, stoped at the first test.

Step 3:   Using the Breakpoint Tool buttons, launch the Hardware Tool and 
          the Capture Tool.

Step 4:   At the Hardware Tool, stop the currently running thread by clicking 
          on the "Halt" button in the "Execute Setup" view pane.
         
Step 5:   At the Capture Tool, define the following capture elements:
              Simulate Pins: AllPins
              Capture Pins:  AllPins
              Display:       Simulate, Capture
              Start:          1
              Stop:          20

Step 6:   Press "Execute" to run the capture.  Check that the clock waveform 
          is visable on the "P2_aclock" pin. The waveform will appear in white 
          which is the default for captured waveforms.

Step 7:   At the Breakpoint Tool, press the "Next Breakpoint" button once to 
          advance to the second test.

Step 8:   Repeat steps 4, 5, and 6.

Step 9:   At the Breakpoint Tool, press the "Next Breakpoint" button again to
          complete the test. The use case is finished.





//----- ----------------------------------------------
//----- 
//-----   Email from Randy describing the project
//----- 
//----- ----------------------------------------------

From - Thu Apr 27 10:43:53 2000
Return-Path: <randy_joch@ltx.com>
Received: from ltx.com ([153.33.24.9]) by mail2.ltx.com
          (Netscape Messaging Server 3.6)  with ESMTP id AAA26AC
          for <ellen_murray@ltx.com>; Fri, 31 Mar 2000 14:47:44 -0500
Sender: joch
Message-ID: <38E501E4.84C09248@ltx.com>
Date: Fri, 31 Mar 2000 11:52:04 -0800
X-Mozilla-Status: 0201
From: Randy Joch <randy_joch@ltx.com>
Organization: LTX Corporation
X-Mailer: Mozilla 4.5 [en] (X11; I; SunOS 5.5.1 sun4u)
X-Accept-Language: en
MIME-Version: 1.0
To: Ellen Murray <ellen_murray@ltx.com>
Subject: analog high speed clock description
Content-Type: multipart/mixed;
 boundary="------------460798FDC0B8643842716AB7"

This is a multi-part message in MIME format.
--------------460798FDC0B8643842716AB7
Content-Type: text/plain; charset=us-ascii
Content-Transfer-Encoding: 7bit

The purpose of this project is to provide a low jitter analog clock via some digital pins. The
PM_COMBO provides 2 master clocks. The PH_COMBO_CIF will
be modified to provide 4 copies of each clock to the digital. These will be cabled to each of the
farm boards in the first 128 pins. The farm sends the signal to the
12th pin on each card. This connection is hardwired and cannot be changed. 4 copies of each signal
are required to support multi-site applications.

   The maximum frequency is gated by the capability of the pin card. This is probably around 800
Mhz. Note that the PTS-1000 must be included to
   reach this frequency.

   The minimum frequency is 100 Khz.

   Electrical Characteristics:
    Output characteristics: Single ended or differential
    Output voltage: single ended: 0-3 V up to 200
    MHz
         differential: 1V into 100ohm line to line at
         common mode voltages from ECL to PECL
    Other modes: I'd like to be able to use the LV
    mode
    Duty cycle: I get what I get, but I'd like 50% /-5%
    Duty cycle adjust: Not required
    Pattern synchronization: Phase alignment not
    required, On/Off control is desireable
    Frequency programming: Via cadence using
    master clock syntax
    cal: None required if duty cycle is OK.


   The PEC is programmed via the levels object and pin control etics.

   The mode is controlled via the waveform tool in the same manner as the sync clock. The clock can
be enabled/disabled in the pattern. If there are
   difficulties enabling the mode in waveform tool, then explicit ETICs should be provided to
enable/disable the mode.

   A diagnostic will be added to the digital checker to insure that all 8 lines are present and
working. This can be implemented by setting the clocks to a
   frequency and then measuring that frequency via the comparators on the digital pins. The
diagnostic should only run on systems that have analog PTSs
   and whose rev includes the cables. Cadence inventory information will probably be required to do
this.

   4 copies of master clock 1 connected to pins 12, 44, 76, and 108 and 4 copies of master clock 2
connected to pins 28, 60, 92, and 124.

   The 8 cables required need to be added to the tester. Currently the PM Combo can support one copy
of each master clock. This should probably be
   released first to support ongoing applications. The project team needs to work with product
mangement to determine what class ECO is required (ie,
   what level of retrofit we need to do).

   An applications example of how to deskew the relationship between the clock and the pattern
itself. The suggested mechanism for this is to use the
   period adjust to move the pattern around until it lines up (roughly) with the clock. This should
be done by someone in Steve Cannon's applications
   group. Ken Lanier/Neil Kelly to identify the resource.

 SPR LTXun05640 submitted by Tom Currie makes some explicit requests in terms of ETIC programming to
support this mode. The SPR also contains a lot of
 background information that should make implementation easier (Tom has already accomplished much of
this in the applications realm).