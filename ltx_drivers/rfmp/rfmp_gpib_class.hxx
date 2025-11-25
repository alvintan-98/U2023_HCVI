//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC

NAME
    RFMP_GPIB_MANAGER - Manager for the GPIB interfaces for the RFMP

BASE CLASS
    RFMP_TM_OBJECT

DESCRIPTION
    This class serves as the interface to all rfmp GPIB transfers.
    It figures out which bus to send commands to/from.

METHODS
    LWORD ltx_only_init ( RFMP_GPIB_CHAN chan )

        Initializes the GPIB bus specified

    LWORD ltx_only_listen ( RFMP_GPIB_CHAN chan, WORD addr, BOOL until_end, TEXT *out_string,
                  TEXT *until_char = NULL, WORD max_bytes = TM_MAX_GPIB_CMD_LENGTH)

        Listens on the GPIB bus specified
    
    LWORD ltx_only_dev_clr ( RFMP_GPIB_CHAN chan, WORD adr = ALL_GPIB_ADDRS )

        Clears the specified address on the GPIB bus specified
        
    LWORD ltx_only_trigger ( RFMP_GPIB_CHAN chan, WORD adr )

        Sets the gpib to trigger on the specified address and the GPIB bus specified
        
    LWORD ltx_only_untalk_unlisten ( RFMP_GPIB_CHAN chan )

        Sets the GPIB bus specified to untalk-unlisten mode
        
    LWORD ltx_only_remote_enable ( RFMP_GPIB_CHAN chan, BOOL enable )

        Sets the remote enable to on or off on the GPIB bus specified
        
    LWORD ltx_only_timeout ( RFMP_GPIB_CHAN chan, FLOAT timeout )

        Sets the timeout on the GPIB bus specified
    
    LWORD ltx_only_talk ( RFMP_GPIB_CHAN chan, WORD addr, TEXT *str, BOOL end )

        Sets the GPIB bus specified to talk the specified string to the specfied device.
    
REVISION HISTORY

    00-08-07    dlr     Created from rfp_gpib_class.hxx

==================================================================    
NAME
    GPIB_BUS - GPIB object which manages a GPIB interface    

BASE CLASS
    NONE

DESCRIPTION
    This class serves as the interface to a GPIB object.

METHODS
    VOID initialize ( VOID )
        Initializes the GPIB by sending an interface clear command (IFC).

    LWORD listen_to_adr ( WORD adr, TEXT *dest, WORD nchar = 256, 
                         BOOL eoi = TRUE, TEXT *end_ch = NULL )
        Reads a string back from the specified address.  Up to nchar are read
        until either an end-of-identity (eoi) status flag is seen, or the end_ch
        character is seen.  If eoi is FALSE, then the status will not be
        checked.  If end_ch is not specified, then no character will be checked.

        The maximum number of bytes in a data string cannot exceed 256. Data
        strings longer than 256 bytes must be broken up into strings equal to
        or less than 256 bytes and employ a separate listen instruction.


    LWORD send_glbl_device_clear ( VOID )
        Sends a device clear to all devices on the bus.  Each instrument is
        addressed to listen, and a universal device clear (DCL) command is
        sent. 

    LWORD send_device_clear_to_adr ( WORD adr )
        The send gpib device clear instruction clears the instrument specified
        by 'adr', with an address value from 0 to 30. The instrument is
        addressed to listen, and the select device clear (SDCL) command is
        sent. 

    LWORD send_trigger_to_adr ( WORD adr )
        The send gpib trigger to adr instruction addresses the specified
        instrument of adr <wexpr> (with an address value from 0 to 30) to
        listen, and sends a group execute trigger (GET) command.  The trigger
        can be used to synchronize instruments on the GPIB or to initiate action
        within an instrument.

    LWORD send_untalk_unlisten ( VOID )
        The send gpib untalk unlisten statement disables the capability to send
        or receive in- structions for all instruments on the GPIB currently
        designated as talkers or listeners by sending universal UNTALK (UNT) and
        UNLISTEN (UNL) commands.  This is an efficient means by which all
        instruments designated as either talkers or listen- ers can be disabled.
        
    LWORD set_remote_enable_on  ( VOID )
    LWORD set_remote_enable_off ( VOID )
        The set gpib remote enable instruction controls the state of the GPIB
        remote enable line (REN). When on, all instruments on the designated
        GPIB with programmable re- mote/local capabilities may be
        programmed. The default state for this instruction is off.

    LWORD set_timeout ( float timeout )
        The set gpib timeout to instruction sets the maximum time to wait for
        the completion of any single handshake, in seconds. The default wait is
        one (1) second. The maximum is 300 seconds (5 minutes).

        The following situations can cause a GPIB timeout:
            1. No talker addressed when "listen" is executed.
            2. No listener addressed when "talk" is executed.
            3. Talker is addressed as talker and listener.
            4. Talker addressed, but has no reason to talk.
            5. Timeout is set to period shorter than instrument response time.
            6. Instrument malfunction.
            7. Talker fails to send proper "end of string" character.

    LWORD talk_to_adr ( WORD adr, TEXT *data, BOOL eoi = TRUE )
        The talk to gpib adr instruction addresses the specified instrument
        which is to listen, and sends the string data over the bus.  The target
        instrument address is specified by 'adr', with an address value from 0
        to 30. The with 'data' portion of the instruction is the information
        that is sent to the instrument addressed.  If the eoi option is
        specified as TRUE, the end-of-identity handshake line (EOI) is asserted
        with the last character of the string.

REVISION HISTORY

    98-10-17   gjr     Created

#endif // CLASS_DOC

#ifndef GPIB_CLASS_HXX
#define GPIB_CLASS_HXX

#include "include/ltx_std.h"
#include "include/tm_gpib.h"
#include "include/rfmp.h"
#include "include/rfmp_sts.blt.h"
#include "rfmp_base_object.hxx"
#include "rfmp_util.hxx"
#include "include/tm_macros.h"
#ifdef DEBUG
#include "include/tm_dbx_lib.ph" /*pr()*/
#endif


class GPIB_BUS : public RFMP_BASE_OBJECT
    {
private:
    TM_GPIB_DEVICE myDevice;    
    TM_GPIB_DEVICE *dev;

#ifdef SIM
    TM_GPIB_WR_REGS sim_wr;
    TM_GPIB_RD_REGS sim_rd;
#endif /*SIM*/

        
       
public:
    VOID dump ( BOOL newline )
        {
        printf ( "GPIB chan %d, Read addr = %lx, Write addr = %lx",
                 dev->myChan, (LWORD)dev->myHdr.rd_gpib, (LWORD)dev->myHdr.wr_gpib );
        if ( newline ) printf ("\n");
        }
        
    VOID init ( TEXT *name, LWORD ss , WORD chan)
        {
        DBX_BEGIN("GPIB_BUS.init");
            
        RFMP_BASE_OBJECT::init (name, ss);
        if(chan==0 || chan ==1)
            {
            dev = &myDevice;
#ifdef SIM
            dev->myHdr.wr_gpib =(TM_GPIB_WR_REGS *) &sim_wr; 
            dev->myHdr.rd_gpib =(TM_GPIB_RD_REGS *) &sim_rd;
#else
            if(chan == 0)
                {
                dev->myHdr.wr_gpib = (TM_GPIB_WR_REGS *) RFMP_GPIB_CHAN0_BASE; 
                dev->myHdr.rd_gpib = (TM_GPIB_RD_REGS *) RFMP_GPIB_CHAN0_BASE;
                dev->myChan        =0; 
                }
            else
                {
                dev->myHdr.wr_gpib =(TM_GPIB_WR_REGS *) RFMP_GPIB_CHAN1_BASE; 
                dev->myHdr.rd_gpib =(TM_GPIB_RD_REGS *) RFMP_GPIB_CHAN1_BASE;
                dev->myChan        =1; 
                }
#ifdef VXWORKS	    
            dev->myWd = wdCreate();
            tmGpibList->ticksPerSecond = sysClkRateGet();
	    tmGpibList->timeOut = tmGpibList->ticksPerSecond;	/* default timeout: 1.0 seconds */
#endif	/* VXWORKS */
            
            dev->myTimerExpired = NO;

#endif /* SIM */
            }
        else
            dev = (TM_GPIB_DEVICE *)NULL;

        DBX_END();
        }
        
    LWORD  store_state   ( LWORD ss )
        {
        LWORD temp;
        temp =ss;
        return STS_OK;
        }
    LWORD  restore_state ( LWORD ss )
        {
        LWORD temp;
        temp =ss;
        return STS_OK;
        }
        
    LWORD  activate      ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  deactivate    ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  reinit        (WORD head){WORD h; h=head;return STS_OK;}

    LWORD  init_hw       ( VOID )
        {
        LWORD sts =STS_OK; 
        INT   gpib_sts;
        
        DBX_BEGIN("GPIB_BUS.init_hw");
        gpib_sts = tmGpibInit(dev);

        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
             {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return STS_OK;
        }

    LWORD talk(WORD address, TEXT *buf,  WORD eoi)
        {
        LWORD sts =STS_OK; 
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.talk");
        gpib_sts =  tmGpibWrite(dev, address,buf, strlen(buf), eoi);

        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_listen (WORD addr, TEXT *buf, WORD max_bytes, WORD eoi)
        {
        LWORD sts =STS_OK; 
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_listen");
        gpib_sts = tmGpibRead (dev, addr, buf, max_bytes, eoi );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }

    LWORD ltx_only_dev_clr ( WORD addr )
        {
        LWORD sts = STS_OK;
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_dev_clr");
        gpib_sts = tmGpibSdcl ( dev, addr );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_glbl_dev_clr(VOID)
        {
        LWORD sts = STS_OK;
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_glbl_dev_clr");
        gpib_sts = tmGpibGlblDcl (dev );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_untalk_unlisten(VOID)
        {
        LWORD sts = STS_OK;
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_untalk_unlisten");
        gpib_sts = tmGpibUntUnl( dev );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_remote_enable(BOOL enable)
        {
        LWORD sts = STS_OK;
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_remote_enable");

        if ( enable ) gpib_sts = tmGpibRemEnable ( dev );
        else          gpib_sts = tmGpibRemDisable( dev );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_timeout(FLOAT timeout)
        {
        LWORD sts = STS_OK;
        INT   gpib_sts;
        DBX_BEGIN("GPIB_BUS.ltx_only_timeout");
        gpib_sts = tmGpibTimeout ( dev, timeout );
        
        // Convert the generic gpib status to an rfmp-specific one.
        if ( GPIB_ERR == gpib_sts )
            {
            dump(YES);
            sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INTERNAL_GPIB_FAILURE);
            }
        DBX_END();
        return(sts);
        }
        
    LWORD ltx_only_init (VOID){return STS_OK;}
    LWORD ltx_only_trigger(WORD adr){WORD a; a=adr; return STS_OK;}
    // Every object
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg )         {
        LWORD sts = STS_OK;
        LWORD i;
        i = id;
        BOOL *h;
        h = has_reg;
        return sts;
        }
    LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask )
        {
        LWORD sts = STS_OK;
        LWORD i;
        i = id;
        LWORD d;
        d = data;
        LWORD m;
        m = mask;
        return sts;
        }
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val ) 
        {
        LWORD sts = STS_OK;
        LWORD i;
        i= id;
        LWORD *v;
        v = val;
        return sts;
        }
        
    };


class RFMP_GPIB_MANAGER : public RFMP_BASE_OBJECT
    {
private:
 
public:
    CONSTRUCTOR RFMP_GPIB_MANAGER ( VOID ) 
        {
        }

        
 
    };

#endif  // GPIB_CLASS_HXX
