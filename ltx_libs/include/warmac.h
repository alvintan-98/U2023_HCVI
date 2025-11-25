/*  Macros for Sky Warrior Array Processor
 *
 *  This more or less replaces Sky's "WARMAC.IN"
 *
 *  14-Dec-89 MDC   Changed all references to defined constants from
                    warequ.h to be machine-><field_name>
 *  14-Feb-86 DB
 *  18-Apr-86 DB    take out debugging, update traps
 */

/*  TPRINT  --  Prints a tracing message
 *              if TRACE is defined
 */
#ifdef  TRACE
#define TPRINT( module, message )\
    putfmt( "%p: %p\n", module, message );
#else
#define TPRINT( module, message )
#endif

/*  ENTPT11 -- Checks for initialization and chain flag
 *             This one is for "INIT"
 *             This one is for "CHAIN"
 */
#define ENTPT11 \
    wardat.maxsiz = machine->VP_FULSZ;\
    if ( ! wardat.iniflg )\
        if ( ! wardat.chnmod )\
            vpi_err( VP_NO_INIT );

/*  ENTPT01 -- Checks for initialization and chain flag
 *             This one is for "NOINIT"
 *             This one is for "CHAIN"
 */
#define ENTPT01 \
    wardat.maxsiz = machine->VP_FULSZ;

/*  ENTPT10 -- Checks for initialization and chain flag
 *             This one is for "INIT"
 *             This one is for "NOCHAIN"
 */
#define ENTPT10 \
    wardat.maxsiz = machine->VP_FULSZ;\
    if ( wardat.chnmod )\
        vpi_err( VP_CANT_CHAIN );\
    if ( ! wardat.iniflg )\
        if ( ! wardat.chnmod )\
            vpi_err( VP_NO_INIT );

/*  ENTPT00 -- Checks for initialization and chain flag
 *             This one is for "NOINIT"
 *             This one is for "NOCHAIN"
 */
#define ENTPT00 \
    wardat.maxsiz = machine->VP_FULSZ;\
    if ( wardat.chnmod )\
        vpi_err( VP_CANT_CHAIN );

/*  CLRTPT -- Clears a template
 */
#define CLRTPT( cbk )\
    accno    = 0;\
\
    cbk.tplh.thead  = 0;\
    cbk.tplh.tsize  = 0;\
    cbk.tplh.ttotl  = 0;\
    cbk.tplh.tshf1  = 0;\
    cbk.tplh.tshf2  = 0;\
    cbk.tplh.tshf3  = 0;\
\
    cbk.cmdb.topcnt = 0;\
    cbk.cmdb.tadr1  = 0;\
    cbk.cmdb.tinc1  = 0;\
    cbk.cmdb.tadr2  = 0;\
    cbk.cmdb.tinc2  = 0;\
    cbk.cmdb.tadr3  = 0;\
    cbk.cmdb.tinc3  = 0;


/*  TSTQUE -- Tests the command queue for space
 *  by polling the status register
 */
#define TSTQUE \
        {\
        while( ((SKY_WAR *)wardat.basadr)->stsreg < 0 )\
            ;\
        }

/*  TSTCHN -- test for room in the command chain 
 *            sets 8th word to apadr.or.size
 *
 * PARAMETER:   cbksize = size of chained command block
 */
#define TSTCHN( cbksize )   ;

/* I had --
 *   if ( ( wardat.chnptr + 1 ) > wardat.chnmax )\
 *       {\
 *       vpi_err( VP_CHAIN_OVERFLOW );\
 *       return( 0 );\
 *       }\
 *   wardat.chnptr++;\
 *   *(LWORD *)(wardat.chnbgn + ( 64 * (wardat.chnptr - 1) ) + 28 )\
 *        = ( wardat.apadr | cbksize );
 */

/*  GETNTP -- GET # OF ELEMENTS, TYPE, AND PRECISION OF VECTOR
 *
 *  PARAMETERS: opcode -- Sky operation code
 *              cbfmt  -- command block format mnemonic
 */
#define GETNTP( opcode, cbfmt )\
    vpi_fixup(  opcode | cbfmt, len, type, prcis );

/*  GETRNP -- GET * OF ELEMENTS AND PRECISION OF VECTOR
 *            THE DEFAULT TYPE IS REAL ONLY FOR THIS ROUTINE.
 *  PARAMETERS: opcode -- Sky operation code
 *              cbfmt  -- command block format mnemonic
 */
#define GETRNP( opcode, cbfmt )\
    vpi_fixup(  opcode | cbfmt, len, machine->TYP_R, prcis );

/*  GETADR -- GET ADDRESS OF VECTOR; CHECK FOR ACCUMULATORS
 *
 *  PARAMETERS: addr -- address of vector, or accum address
 *              inc  -- increment
 *              save -- where to store it -- it better be one of the
 *                      LWORDS that make up a command block
 */
#define GETADR( addr, inc, save ) \
    {\
    if ( addr == wardat.accadr )\
        {\
        save  = 0;\
        accno = (LWORD) inc;\
        }\
    else\
        {\
        save  = (LWORD) addr;\
        accno = 0;\
        }\
    }

/*  GETINC -- GETS A USER INCREMENT; CONVERTS TO WARRIOR FORM
 *
 *  PARAMETERS: inc  -- increment
 *              save -- where to store it
 */
#define GETINC( inc, save )\
    {\
    save = ( (LWORD) ( inc - 1 ) ) << wardat.shfcnt;\
    }

/*  SCLINC -- GET INCREMENT FOR SCALAR 
 *          - MUST BE A NEGATIVE VALUE
 *
 *  PARAMETERS: inc  -- increment
 *              save -- where to store it
 */
#define SCLINC( save )\
    {\
    save = 0xffffffff << wardat.shfcnt;\
    }

/* ACCS1D -- SET ACCUMULATOR NUMBER TO CORRECT POSITION
 *           IN OPCODE WORD, SETS SOURCE1 AND 
 *           DESTINATION ACCUMULATOR POSITIONS
 *
 * PARAMETER:   dmode = TRUE iff call is for destination
 *
 */
#define ACCS1D( dmode )\
    {\
    if ( accno > 3 )\
        {\
        vpi_err( VP_ILL_ACCUM_USE );\
        return(0);\
        }\
    if ( accno )\
        {\
        cbk.cmdb.topcnt |= ( accno << ( dmode ? 28 : 30 ) );\
        cbk.tplh.thead  |= machine->VP_BITAU;\
        }\
    }

/* ACCS2  -- SET ACCUMULATOR NUMBER FOR SOURCE 2 VECTOR
 *
 * NO PARAMETERS
 *
 */
#define ACCS2 \
    {\
    if ( ( accno == 1 ) || ( accno > 3 ) )\
        {\
        vpi_err( VP_ACC1_AS_ARG_2 );\
        return(0);\
        }\
    if ( ( accno == 2 ) || ( accno == 3 ) )\
        {\
        cbk.cmdb.topcnt |= ( accno << 16 );\
        cbk.tplh.thead  |= machine->VP_BITAU;\
        }\
    }

