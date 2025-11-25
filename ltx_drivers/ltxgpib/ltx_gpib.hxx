/*******************************************************************************
LTX GPIB API
------------

Copyright (C) LTX Corp. 2006-2008 ALL RIGHTS RESERVED
Portions (copied from ni488.h) Copyright 2001 National Instruments Corporation

Module : ltx_gpib.hxx

Purpose:

Cover functions, utilities and definitions for supporting GPIB hardware interface
via National Instruments or GNU driver libraries. This module should be used rather
than directly including the NI or GNU GPIB API header files (e.g. ugpib.h, ni488.h,
gpib32.h, ib.h).

NOTICE: DO NOT DIRECTLY INCLUDE ANY OF THESE: ugpib.h, ni488.h, gpib32.h, ib.h


Tabs: set at 4 places.

History:
	2006.11.01 - Michael Holman
		-Original.
	2008.03.11 - Michael Holman
		-Updated.


--------------------------------------------------------------------------
GPIB Information - Based on HPIB (GPIB) manual @ http://adn.tm.agilent.com
--------------------------------------------------------------------------

GPIB ADDRESSING
---------------

The Listen address bytes are defined by adding a decimal value of 32 (0x20) to
the address, while the Talk address bytes are defined by adding a decimal value
of 64 (0x40) to the address. GPIB address 5 gives the following address bytes:

   Listen address 5 = 32 + 5 = 37 decimal = 0x25 hex
   Talk address   5 = 64 + 5 = 69 decimal = 0x45 hex
 
The Talk and Listen address bytes are often referred to in documentation by the
mnemonics TAD (Talk ADdress) and LAD (Listen ADdress). The full range of Talk
addresses is therefore given by TAD0 through TAD30, and the full range of Listen
addresses is given by LAD0 through LAD30.

    LAD0 to LAD30 = 0x20 to 0x3E (note: 0x3F is unlisten command)
    TAD0 to TAD30 = 0x40 to 0x5E (note: 0x5F is untalk command)

The 488.1 spec allows the 31-address limit to be extended to 961 addresses with
a "secondary address" byte. This byte is sent after a LAD or TAD byte and
consists of the decimal value 96 (0x60) added to an address in the range of 0
through 30. This secondary address byte is referred by the mnemonic SC, giving
the secondary address bytes SC0 through SC31. Secondary addresses range from 96
through 126 (0x60 through 0x7E).

There is no secondary address 31, even though that byte is not otherwise used.
Apparently this convention was specified for consistency with the primary
Talk/Listen address bytes.

Secondary addresses are not normally used to allow addressing of more devices on
the HPIB. As noted, the HPIB cannot accommodate more than 15 instruments under
normal conditions, and the idea of a system having anywhere near 961 devices is
hard to take seriously. It is more often used to allow individual access to
different modules in a modular instrument system, such as a VXI mainframe or
data-acquisition box, which in either case consist of a chassis containing
multiple plug-in cards that perform separate functions.


GPIB COMMANDS
-------------

* The five universal multiline (byte) commands are, as noted, accepted by all
  devices on the HPIB. The commands consist of:

    * DCL (Device CLear): The universal DCL command causes all devices to
      return to a device-dependent initial state.

    * LLO (Local LockOut): The LLO command disables the return-to-local front
      panel key on the device; the user can no longer change the device settings
      from its front panel.

    * SPE (Serial Poll Enable): The SPE command tells the addressed Talker to
      return a single status byte. This status byte tells whether the device has
      asserted an SRQ (indicated by bit 6 set to 1).

    * SPD (Serial Poll Disable): The SPD command takes the device out of serial
      poll mode and returns it to normal Talker activity.

    * PPU (Parallel Poll Unconfigure): The PPU command resets all parallel poll
      devices to an idle state. As noted earlier, parallel poll is little used. 

* The four complementary uniline universal commands consist of the three general
  bus managements lines IFC, REN, and ATN executing their normal functions, plus
  the combination of EOI and ATN, which is used to conduct a parallel poll, as
  described earlier.

* The addressed command bytes are only accepted by addressed devices. Whether
  the devices are the Listeners or the Talkers depends on the command. The five
  commands are as follows:

    * GET (Group Execute Trigger): The GET command tells all the addressed
      Listeners to perform some device-dependent function, like take a
      measurement. GET allows for synchronizing a measurement function between
      multiple devices. This is only used in specialized cases.

    * SDC (Selected Device Clear): The SDC command resets the addressed
      Listeners to a device-dependent state. It performs the same function as
      DCL, but only resets the addressed Listeners, not all the devices.

    * GTL (Go To Local): The GTL command sets the addressed Listeners back to
      local mode.

    * PPC (Parallel Poll Configure): The PPC command causes the addressed
      Listeners to be configured by the Parallel Poll Enable secondary command
      byte that immediately follows this byte.

    * TCT (Take Control Talker): The TCT command tells the addressed Talker to
      become the active Controller. 

* The two secondary commands consist the PPE (Parallel Poll Enable) and PPD
  (Parallel Poll Disable). Both are sent to the addressed Listeners after they
  receive the PPC byte.

PPE actually consists of a set of commands that have the exact same values (96
plus 0 through 30) as the secondary address bytes. A PPE command byte is
distinguished from the matching secondary address byte by the fact that a PPE
byte follows a PPC command byte, while the secondary address byte follows a
Talk or Listen address.

PPE configures the addressed Listeners that receive it to respond to a parallel
poll by setting a given DIO line to a particular polarity (1 or 0). PPD tells
the addressed Listeners not to respond to a parallel poll.


Examples (note: MTA is my-talk-address, MLA is my-talk-address)

* Talk - Send "*IDN?" to address 22

   control         data
   --------------------
   REN ATN       : TAD30 (MTA)
   REN ATN       : UNL
   REN ATN       : LAD22
   REN           : "*"
   REN           : "I"
   REN           : "D"
   REN           : "N"
   REN           : "?"
   REN           : CR
   REN           : LF

The first three bytes are sent to set up the Controller as a Talker and the
remote device as a Listener, and then the ASCII string "*IDN?" (identification
query) is sent to the device. The string is "terminated" by the carriage-return
(CR) and line-feed (LF) control characters -- that is, when the device receives
the CR-LF, it assumes that the command is complete and acts upon it.

Note how ATN is active when sending the three GPIB command bytes, and how it is
inactive when sending the device command string.


* Listen - Get response "IT'S ME" from address 22

   control         data
   --------------------
   REN ATN       : UNL
   REN ATN       : LAD30 (MLA)
   REN ATN       : TAD22
   REN           : "I"
   REN           : "T"
   REN           : "'"
   REN           : "S"
   REN           : " "
   REN           : "M"
   REN           : "E"
   REN       EOI : LF

The Controller is the Listener and the device is the Talker. The device returns
query response string; the terminator at the end of the value is a line-feed
combined with assertion of the EOI line. This particular termination scheme is
defined in the 488.2 spec.


* Serial poll

   control         data
   --------------------
   REN ATN       : UNL
   REN ATN       : LAD30 (MLA)
   REN ATN       : TAD22
   REN ATN       : SPE
   REN           : 0
   REN ATN       : SPD
   REN ATN       : UNT
 
The Controller sets itself up as an addressed Listener and sets up the device
as an addressed Talker. The Controller then sends the SPE (Serial Poll Enable)
command byte to tell the device to respond to the poll. The device returns a
byte with the value of 0 (same as the NUL character) indicating it has nothing
to report. Note that ATN is released when the poll-response byte is returned, as
only the Controller can send bytes while it is asserted. ATN is then asserted
again, the Controller sends the SPD (Serial Poll Disable) command byte, and then
UNTalks the device.


  __________________________________________________________________________

  ASCII Table For GPIB                                                        
  __________________________________________________________________________

  ch ctl cmd   D  H  O ch cmd  D  H  O  ch cmd  D  H   O  ch cmd    D  H   O 
  ___________________  ________________ ________________  __________________ 

  NUL ^@      0  0  0  sp L0  32 20 40   @ T0  64 40 100   ' SC0   96 60 140 
  SOH ^A GTL  1  1  1   ! L1  33 21 41   A T1  65 41 101   a SC1   97 61 141 
  STX ^B      2  2  2   " L2  34 22 42   B T2  66 42 102   b SC2   98 62 142 
  ETX ^C      3  3  3   # L3  35 23 43   C T3  67 43 103   c SC3   99 63 143 
  EOT ^D SDC  4  4  4   $ L4  36 24 44   D T4  68 44 104   d SC4  100 64 144 
  ENQ ^E PPC  5  5  5   % L5  37 25 45   E T5  69 45 105   e SC5  101 65 145 
  ACK ^F      6  6  6   & L6  38 26 46   F T6  70 46 106   f SC6  102 66 146 
  BEL ^G      7  7  7   ` L7  39 27 47   G T7  71 47 107   g SC7  103 67 147 
  ___________________  _______________  ________________  __________________ 

  BS  ^H GET  8  8 10   ( L8  40 28 50   H T8  72 48 110   h SC8  104 68 150 
  HT  ^I TCT  9  9 11   ) L9  41 29 51   I T9  73 49 111   i SC9  105 69 151 
  LF  ^J     10  a 12   * L10 42 2a 52   J T10 74 4a 112   j SC10 106 6a 152 
  VT  ^K     11  b 13   + L11 43 2b 53   K T11 75 4b 113   k SC11 107 6b 153 
  FF  ^L     12  c 14   , L12 44 2c 54   L T12 76 4c 114   l SC12 108 6c 154 
  CR  ^M     13  d 15   - L13 45 2d 55   M T13 77 4d 115   m SC13 109 6d 155 
  SO  ^N     14  e 16   . L14 46 2e 56   N T14 78 4e 116   n SC14 110 6e 156 
  SI  ^O     15  f 17   / L15 47 2f 57   O T15 79 4f 117   o SC15 111 6f 157 
  ___________________  _______________  ________________  __________________ 

  DLE ^P     16 10 20   0 L16 48 30 60   P T16 80 50 120   p SC16 112 70 160 
  DC1 ^Q LLO 17 11 21   1 L17 49 31 61   Q T17 81 51 121   q SC17 113 71 161 
  DC2 ^R     18 12 22   2 L18 50 32 62   R T18 82 52 122   r SC18 114 72 162 
  DC3 ^S     19 13 23   3 L19 51 33 63   S T19 83 53 123   s SC19 115 73 163 
  DC4 ^T DCL 20 14 24   4 L20 52 34 64   T T20 84 54 124   t SC20 116 74 164 
  NAK ^U PPU 21 15 25   5 L21 53 35 65   U T21 85 55 125   u SC21 117 75 165 
  SYN ^V     22 16 26   6 L22 54 36 66   V T22 86 56 126   v SC22 118 76 166 
  ETB ^W     23 17 27   7 L23 55 37 67   W T23 87 57 127   w SC23 119 77 167 
  ___________________  _______________  ________________  __________________ 

  CAN ^X SPE 24 18 30   8 L24 56 38 70   X T24 88 58 130   x SC24 120 78 170 
  EM  ^Y SPD 25 19 31   9 L25 57 39 71   Y T25 89 59 131   y SC25 121 79 171 
  SUB ^Z     26 1a 32   : L26 58 3a 72   Z T26 90 5a 132   z SC26 122 7a 172 
  ESC ^[     27 1b 33   ; L27 59 3b 73   [ T27 91 5b 133   { SC27 123 7b 173 
  FS  ^\     28 1c 34   < L28 60 3c 74   \ T28 92 5c 134     SC28 124 7c 174 
  GS  ^]     29 1d 35   = L29 61 3d 75   ] T29 93 5d 135   } SC29 125 7d 175 
  RS   ^^    30 1e 36   > L30 62 3e 76   ^ T30 94 5e 136   ~ SC30 126 7e 176 
  US   ^_    31 1f 37   ? UNL 63 3f 77   _ UNT 95 5f 137 DEL SC31 127 7f 177 
  __________________________________________________________________________ 

  GTL   Go To Local.               PPU        Parallel Poll Unconfigure.      
  SDC   Selected Device Clear.     SPE        Serial Poll Enable.             
  PPC   Parallel Poll Configure.   SPD        Serial Poll Disable.            
  GET   Group Execute Trigger.     L0-L30     Listen addresses (32+ADDR).     
  TCT   Take Control.              UNL        Unlisten (= L31).               
  GTL   Go To Local.               T0-T30     Talk addresses (64+ADDR).       
  LLO   Local Lockout.             UNT        Untalk (= T31).                 
  DCL   Device Clear.              SC0-SC31   Secondary commands (96+ADDR).   
  __________________________________________________________________________ 


GPIB:
----
IEEE-488.2 Mandatory common commands and queries:
	*IDN?	   System Data  		   Identification query
	*RST	   Internal Operations     Reset
	*TST?	   Internal Operations     Self-test query
	*OPC	   Synchronization  	   Operation complete
	*OPC?	   Synchronization  	   Opearation complete query
	*WAI	   Synchronization  	   Wait to complete
	*CLS	   Status and Event 	   Clear status
	*ESE	   Status and Event 	   Event status enable
	*ESE?	   Status and Event 	   Event status enable query
	*ESR?	   Status and Event 	   Event status register query
	*SRE	   Status and Event 	   Service request enable
	*SRE?	   Status and Event 	   Service request enable query
	*STB?	   Status and Event 	   Read status byte query

IEEE-488.2 ESR (Event Status Register) bit definitions:
These can be masked by ESE (Event Status Enable register)
 	 0 (0x01) - Operation Complete
 	 1 (0x02) - Request Control
 	 2 (0x03) - Query Error
 	 3 (0x04) - Device Dependent Error
 	 4 (0x10) - Execution Error
 	 5 (0x20) - Command Error
 	 6 (0x40) - User request
 	 7 (0x80) - Power On

SRQ Bit definitions:
 	 0 (0x01) - Device defined.
 	 1 (0x02) - Device defined.
 	 2 (0x04) - Device defined.
 	 3 (0x08) - Device defined.
 	 4 (0x10) - MAV - Message Available (true if data is in the queue)
 	 5 (0x20) - ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
 	 6 (0x40) - RSV (SRQ) - Service request
 	 7 (0x80) - unused



--------------------------------------------------------------------------
From NI docs for ibnotify
--------------------------------------------------------------------------
If mask is non-zero, ibnotify monitors the events specified by mask, and when one or more
of the events is true, your Callback is invoked. The ibnotify mask bits are identical to the
ibsta bits, and are defined in Table 1-8. For a board-level ibnotify call, all mask bits are
valid except for ERR and RQS. For a device-level ibnotify call, the only valid mask bits
are CMPL, TIMO, END, and RQS.
If TIMO is set in the notify mask, ibnotify calls the callback function when the timeout
period has elapsed, if one or more of the other specified events have not already occurred.
If TIMO is not set in the notify mask, then the callback is not called until one or more of the
specified events occur.

The Callback function executes in a separate thread in your process. Therefore, it has access
to any process global data, but no access to thread local data. If the Callback needs to access
global data, you must protect that access using a synchronization primitive (for example,
semaphore) because the Callback is running in a different thread context. Alternatively, the
issue of data protection can be avoided entirely if the Callback simply posts a message to
your application using the Windows PostMessage() function. The Callback function can
call any of the NI-488 or NI-488.2 functions with the exception of ibnotify. When the
Callback is invoked, the values of the GPIB global variables (ibsta, iberr, ibcntl) are
undefined. The status variables passed to Callback should be examined, instead of the GPIB
globals, to determine why the Callback was invoked. Notice that it is possible that the
Callback may be invoked because of an error condition rather than because of the setting of
one or more of the requested mask bits.
The return value of the Callback is interpreted as a mask value, which is used to
automatically rearm the asynchronous event notification mechanism. If the return value is 0,
it is not rearmed. If the return value is non-zero, the asynchronous event notification
mechanism is rearmed with the return mask value. If the Callback rearm fails due to an
error, the Callback is invoked with ibsta set to ERR, iberr set to EDVR, and ibcntl set
to IBNOTIFY_REARM_FAILED, which is defined in decl-32.h.
Like ibwait, ibstop, and ibonl, the invocation of the ibnotify Callback can cause the
resynchronization of the handler after an asynchronous I/O operation has completed. In this
case, the global variables passed into the Callback after I/O has completed contain the status
of the I/O operation.

errors:
    EARG - A bit set in mask is invalid.
    ECAP - ibnotify has been invoked from within an ibnotify Callback function,
           or the handler cannot perform notification on one or more of the
           specified mask bits.
    EDVR - Either ud is invalid or the NI-488.2M driver is not installed. ibcntl
           contains a system-dependent error code.
    ENEB - The interface board is not installed or is not properly configured.

Both board-level and device-level ibnotify calls are supported by the
NI-488.2 driver. If you are using device-level calls, you can call ibnotify
with a device handle for ud and a mask of RQS, CMPL, END, or TIMO.
If you are using board-level calls, you can call ibnotify with a board
handle for ud and a mask of any values except RQS. The ibnotify mask
bits are identical to the ibwait mask bits.


--------------------------------------------------------------------------
GNU GPIB Library Disclaimers
--------------------------------------------------------------------------
Requirements:
Linux kernel version 2.4.x (use Linux-GPIB version 3.1.x) or 2.6.x (at least 2.6.8,
use Linux-GPIB version 3.2.x). Earlier kernel versions are not supported.

Status:
The package is under development and is neither functionally complete nor bug-free.
However, many popular boards from various manufacturers are known to work with at
least basic functionality. Development is currently occuring in the 3.2.x Linux-GPIB
series for 2.6.x kernels. The 3.1.x series for 2.4.x kernels is no longer actively
maintained. All boards currently supported by the 3.2.x release are listed here.
If you have an unsupported board, feel free to tell me, especially if you know
register-level documentation is available for it.

License:
GNU GPL 2.X or later.
---end GNU disclaimers---
*******************************************************************************/


#ifndef LTX_GPIB_HXX
#define LTX_GPIB_HXX

#include <stdint.h>
#include <sys/types.h> // for size_t
#include "gpib_wrapper.h"
/* In NI docs but not the ni488.h header (is in gpib32.h) */
/* if the ibnotify fails to [re]arm the callback EDVR is set and cntl is set to this */
#ifndef IBNOTIFY_REARM_FAILED
#define IBNOTIFY_REARM_FAILED    0xE00A003F
#endif


// SRQ byte
const char MAV_BIT = 0x10;
const char ESR_BIT = 0x20;
const char SRQ_BIT = 0x40;


/* inlines for GPIB addresses */

/* secondary address */
inline char SC(int sad)
{
	return sad + 0x60;
}


/*******************************************************************************
LTX API Utility Extensions
--------------------------
These are unique to the LTX library.
*******************************************************************************/
const float gpib_infinite_timeout = 86400; // 24 hours


/*******************************************************************************
Returns a string corresponding to the error code
*******************************************************************************/
extern const char* gpib_error_string(int err);


/*******************************************************************************
Returns the value in seconds of the timeout code or default_value if the code is
invalid
*******************************************************************************/
extern float gpib_timeout_code_to_sec(int timeout_code, float default_value = gpib_infinite_timeout);


/*******************************************************************************
Returns the timeout code equivalent to not less than the timeout in seconds.
A timeout of 0.0 returns TNONE, and a value greater than the max timeout returns
the argument exceed_value.
*******************************************************************************/
extern int gpib_sec_to_timeout_code(float timeout, int exceed_value = TNONE);


/*******************************************************************************
Returns a text representation of the error code (just the name of the code)
*******************************************************************************/
extern const char* gpib_error_code_name(int err, const char* default_val = "ERR?");


/*******************************************************************************
Builds a string of status code text based on status bits in buffer buf. Will not
write more than max_len characters including the terminating NUL. Returns buf.
*******************************************************************************/
extern const char* gpib_status_text(char* buf, size_t max_len, int code, const char* separator = " | ");


#endif // LTX_GPIB_HXX


