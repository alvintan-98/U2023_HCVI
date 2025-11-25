//////////////////////////////////////////////////////////////////
//    tm_reg_classes.hxx    Register classes for TM registers
//
//////////////////////////////////////////////////////////////////

#ifdef CLASS_DOC

NAME
    LTX_<TYPE>_REGISTER - classes which manipulate BYTE, WORD, and LWORD registers.

VIRTUAL BASE CLASS
    LTX_REGISTER

DESCRIPTION
    The Register classes permit the manipulation of registers at a relatively
    high level.  In addition to the usual read and write operations, these classes
    permit the following capabilities:
        * Shadowing of all writes and reads
        * Ability to prepare the next register state before seting it.  This
          permits other objects to set individual bits in the next state without
          having to set the register each time.
        * On board stored states if desired.  This permits one to store any
          number of register states and restore them as desired.
        * Register name storage.
        * Actions on read or on write.  This permits some amount of extra
          processing for sim or debug operation without changing the code in the
          class.
        * Printouts to stdout of the register fields.

DATA TYPES
    RW_TYPE       - Mask defining the type of register ( Read, Write, Volatile, etc )
    REG_DATA_TYPE - Defines the length (TYPE) of the register ( LWORD/WORD/BYTE )

LTX_REGISTER METHODS
    LTX_REGISTER( VOID )   { m_reg_name = NULL; }

    LTX_REGISTER ( RW_TYPE type, TEXT *name, LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )

        These constructors are called from the derived class constructors

    virtual ~LTX_REGISTER ( VOID ) { if ( NULL != m_reg_name )  delete [] m_reg_name;}

        Virtual destructor called by C++

    VOID init_class ( RW_TYPE type, TEXT *name, LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )

        Allows post-instantiation initialization.  This is called from the
        init_class() method of the derived classes.
            
    virtual LWORD    get_shadow_lword ( VOID )      = 0;
    virtual LWORD    get_next_val_lword ( VOID )    = 0;
    virtual VOID     prepare_lword ( LWORD val )    = 0;
    virtual LWORD    get_reg_size ( VOID )          = 0;
    virtual VOID     wr_init_val ( VOID )           = 0;
    virtual VOID     wr_next_val ( VOID )           = 0;
    virtual LWORD    read_lword ( VOID )            = 0;
    virtual VOID     write_lword( LWORD val )       = 0;
    virtual LWORD    cur_reg_value_lword ( VOID )   = 0;
    virtual BOOL     store_state ( LWORD st )       = 0;
    virtual BOOL     restore_state ( LWORD st )     = 0;

        Virtuals which are described in the derived classes

    LWORD   get_num_st_states ( VOID )  { return m_st_states ; }
    RW_TYPE get_rw_type( VOID )         { return m_rw_type ; }
    TEXT    *get_reg_name( VOID )       { return m_reg_name; }
    VOID    *get_rd_dbg_rtn( VOID )     { return (VOID *)m_rd_dbg_rtn; }
    VOID    *get_wr_dbg_rtn( VOID )     { return (VOID *)m_wr_dbg_rtn; }
    VOID    *get_rd_sim_rtn( VOID )     { return (VOID *)m_rd_sim_rtn; }
    VOID    *get_wr_sim_rtn( VOID )     { return (VOID *)m_wr_sim_rtn; }
    VOID    dump_short ( VOID )
    VOID    dump( VOID )

        Base class access methods

    BOOL     is_this_register ( const TEXT *name )

        Checks to see if the name passed in matches this register name.

        
LTX_<TYPE>_REGISTER METHODS
    LTX_<TYPE>_REGISTER( VOID )

        This constructor allows a declaration of the type without any
        initialization.

    LTX_<TYPE>_REGISTER( RW_TYPE type, TEXT *name, LWORD ss = 0,
                      <TYPE> init_val, <TYPE> *addr,
                      VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
        
        This permits the type to be initialized at the declaration.

    ~LTX_<TYPE>_REGISTER ( VOID )

        Destructor

    VOID init_class ( RW_TYPE type, TEXT *name,
                      CL_TYPE init_val, CL_TYPE *addr, LWORD ss = 0,
                      VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
                      VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
 
        Allows the register to be initialized in a body of code.  If this call
        is used on an already initialized register, that info will be blown away.

    LWORD   get_num_st_states ( VOID )  

        Returns the number of stored states the register is initialized to store.

    RW_TYPE get_rw_type( VOID )         

        Returns the mask defining the type of register ( Read, Write, Volatile, etc )

    TEXT    *get_reg_name( VOID )       

        Returns the pointer to the register name

    VOID    *get_rd_action_rtn( VOID )

        Returns the pointer to the action routine which is called on a read.
  
    VOID    *get_wr_action_rtn( VOID )  

        Returns the pointer to the action routine which is called on a write
  
    BOOL    is_this_register ( const TEXT *name )

        Compares the name one is looking for with the name of the register.

    LWORD    get_reg_size ( VOID )

        Returns the register size in bytes

    <TYPE>   get_shadow ( VOID )

        Returns the value of the shadow register.

    LWORD   get_shadow_lword ( VOID )

        Same as get_shadow(), only it returns an LWORD

    VOID     wr_init_val ( VOID )

        Writes the register initialization value into the register.  If this is
        a DEBUG driver, the write action routine is called.  If this is a real
        tester, the address is written to.  In both the sim and tester, the
        shadow is updated.

    VOID     prepare ( <TYPE> val )

        Writes the specified value into the next value field.  This next value
        can be written to the register with the wr_next_val method.

    VOID     prepare_lword ( LWORD val )

        Same as prepare, only it downcasts to <TYPE> before calling prepare()

    <TYPE>   get_next_val ( VOID )

        Returns the next value to be written to the register

    LWORD   get_next_val_lword ( VOID )

        Same as get_next_val(), only returns an LWORD

    VOID     wr_next_val ( VOID )

        Writes the prepared next value into the register.  If this is a DEBUG
        driver, the write action routine is called.   If this is a real
        tester, the address is written to.  In both the sim and tester, the
        shadow is updated.

    BOOL     store_state ( LWORD st )

        Stores the current state as state st
        
    BOOL     restore_state ( LWORD st )

        Restores state st

    VOID     write( <TYPE> val )

        Writes the value directly to the register.   If this is a DEBUG
        driver, the write action routine is called.   If this is a real
        tester, the address is written to.  In both the sim and tester, the
        shadow is updated.


    VOID     write_lword( LWORD val )

        Same as write() only downcasts val to <TYPE> before calling write()

    <TYPE>   read ( VOID )

        Reads from the register.  If this is a DEBUG driver, the read action
        routine is called.  If this is a real tester, the real address is read
        from.  In the sim, if the read action routine is NULL, the shadow value
        will be returned.  If the read action routine is not NULL, the value the
        action routine returns will be returned.  Reads are shadowed.

    LWORD   read_lword ( VOID )

        Same as read(), only it returns an LWORD

    <TYPE> cur_reg_value ( VOID )

        If it is a volatile register, do a real read.  Else, return the shadow.

    LWORD cur_reg_value_lword ( VOID )

        Same as cur_reg_value(), only it returns an LWORD

    VOID     dump ( VOID )

        Prints the fields of importance in the register.  Does NOT perform a
        register write or read.

EXAMPLES
    The following code fragment is a routine that invokes many of the above
    methods.

    // This routine may be invoked upon register writes
    VOID wr_rtn(LTX_REGISTER *reg_ptr, REG_DATA_TYPE type)
        {
        reg_ptr->dump();
        }

    // This sample routine does the following
    //     * Initializes the registers in 2 different ways
    //     * prints them
    //     * Initializes them
    //     * stores the initial state 
    //     * prepares the next state twice with progressive masking
    //     * writes the prepared next value
    //     * stores this state
    //     * restores the initial state.
    VOID reg_stuff ( VOID )
        {
        LTX_LWORD_REGISTER reg1;
        LTX_LWORD_REGISTER reg2 ( WR_ACTIVE_STATIC, "Relay2", 0xFFEF0000,
                                  (LWORD *)0x00FF8000, 1000, NULL, wr_rtn );

        LWORD    num_states = 2000;
        RW_TYPE reg_type    = WR_ACTIVE_STATIC;
        TEXT    *reg_name   = (TEXT *)"RELAY2";
        LWORD   init_val    = 0x85858585;
        LWORD   *addr       = (LWORD *) 0x00FF4000;
          
        reg1.init_class ( reg_type, reg_name, init_val, 
                          addr, num_states, NULL, wr_rtn );
        reg1.dump();
        reg2.dump();

        reg1.wr_init_val();
        reg2.wr_init_val();

        reg1.store_state ( 1 );
        reg2.store_state ( 1 );

        reg1.prepare ( reg1.get_shadow() | 0x000000ab );
        reg2.prepare ( reg1.read() | 0x000000cd );

        reg1.prepare ( reg1.get_next_val() | 0x00110000 );
        reg2.prepare ( reg1.get_next_val() | 0x00110000 );

        reg1.wr_next_val();
        reg2.wr_next_val();

        reg1.store_state ( 2 );
        reg2.store_state ( 2 );

        reg1.restore_state ( 1 );
        reg2.restore_state ( 1 );
        }


REVISION HISTORY

    98-10-17   gjr     Created

#endif // CLASS_DOC

//////////////////////////////////////////////////////////////////
// The INCLUDE_TEMPLATE ifndef allows this file to include itself
// several times.  This allows us to fake templates by changing
// the defines each time this file is included.
//////////////////////////////////////////////////////////////////

#ifndef INCLUDE_TEMPLATE

// This part of the file is only included once.
#ifndef TM_REG_CLASSES_HXX
#define TM_REG_CLASSES_HXX


/*RJN#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
*/
#include "include/ltx_std.h"

// The following define the possible register type parameters.
// These can be masked together for read/write registers, but will
// require a cast of (RW_TYPE) if masking is used:
// RD      = Read register
// WR      = Write register
// ACTIVE  = The read or write causes a hardware action
// PASSIVE = The read or write does not cause a hardware action
// STATIC  = Not volatile
// VOL     = Volatile
enum RW_TYPE
    {
    RD_ACTIVE_STATIC    =   0x0001 ,
    WR_ACTIVE_STATIC    =   0x0002 ,
    RD_PASSIVE_STATIC   =   0x0004 ,
    WR_PASSIVE_STATIC   =   0x0008 ,
    RD_ACTIVE_VOL       =   0x0010 ,
    WR_ACTIVE_VOL       =   0x0020 ,
    RD_PASSIVE_VOL      =   0x0040 ,
    WR_PASSIVE_VOL      =   0x0080
    };

// These are the supported types of registers which can be 'mapped'
enum REG_DATA_TYPE
    {
    TYP_LWORD_REG,
    TYP_WORD_REG,
    TYP_BYTE_REG
    } ;

// This is a useful function for determining the value of the
// register write.
inline LWORD tm_get_lword_value ( VOID *data, REG_DATA_TYPE type )
    {
    LWORD val = 0;
    assert (  NULL != data );
    switch ( type )
        {
        case TYP_LWORD_REG:
            val = ( *(LWORD *)data );
            break;
        case TYP_WORD_REG:
            val = ( (LWORD)(*(WORD *)data) );
            break;
        case TYP_BYTE_REG:
            val = ( (LWORD)(*(BYTE *)data) );
            break;
        default:
            assert ( 1 != 1 );  // fail always!
            break;
        }
    return val;
    }

// The classes below contain a standard interface
// for each different size of register.
//
// These classes are intended to be used as low-level classes that
// compose higher-level objects.  The functionality built-in
// includes:
//     * Shadowing on all writes
//     * Local storage of register initialization settings
//     * Ability to set up and store the next value to set the register to
//     * Ability to dispatch to a function on a read or a write.
//     * Ability to return identity data on the register.
//

// This class is inherited by all the specific register types below.
class LTX_REGISTER
    {
private:
    LWORD   m_st_states;   // Number of stored states per head
    RW_TYPE m_rw_type;     // Read/write type
    // function pointer for read debug routine
    VOID    (*m_rd_dbg_rtn)(LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);
    // function pointer for write debug routine
    VOID    (*m_wr_dbg_rtn)(LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);
   // function pointer for read simulator routine
    VOID    (*m_rd_sim_rtn)(VOID *, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);
    // function pointer for write simulator routine
    VOID    (*m_wr_sim_rtn)(VOID *, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);
    // The text name of the register
    TEXT    *m_reg_name;

    // The copy constructor and equals sign are illegal.
    // We dont want multiple copies of registers running around
    // operating off the same register address, unless they are 
    // explicitly constructed to do so.
    LTX_REGISTER( const LTX_REGISTER &);
    LTX_REGISTER &operator=(const LTX_REGISTER &);

public:
    // Null constructor
    LTX_REGISTER( VOID )
        {
        m_reg_name = NULL;
        m_rd_dbg_rtn = NULL;
        m_wr_dbg_rtn = NULL;
        m_rd_sim_rtn = NULL;
        m_wr_sim_rtn = NULL;
        }

    LTX_REGISTER ( RW_TYPE type, TEXT *name,  LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
        {
        m_reg_name = NULL;
        init_class ( type, name, ss,
                     rd_dbg_rtn, wr_dbg_rtn, rd_sim_rtn, wr_sim_rtn );
        }

    virtual ~LTX_REGISTER ( VOID ) { wipe_class (); }

    VOID wipe_class ( VOID )
        {
        if ( NULL != m_reg_name )  delete [] m_reg_name;
        m_reg_name   = NULL;
        m_rd_dbg_rtn = NULL;
        m_wr_dbg_rtn = NULL;
        m_rd_sim_rtn = NULL;
        m_wr_sim_rtn = NULL;
        }

    VOID init_class ( RW_TYPE type, TEXT *name,  LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
        {
        if ( NULL != m_reg_name )  delete [] m_reg_name;
        if ( NULL != name )
            {
            LWORD str_len = strlen ( name );
            m_reg_name = (TEXT *) new TEXT [str_len + 1];
            assert ( NULL != m_reg_name );
            strcpy( m_reg_name, name );
            }
        else
            {
            m_reg_name = (TEXT *) new TEXT [1];
            assert ( NULL != m_reg_name );
            m_reg_name[0] = '\0';
            }
            
        m_st_states = ss;
        m_rw_type   = type;
        m_rd_dbg_rtn = rd_dbg_rtn;
        m_wr_dbg_rtn = wr_dbg_rtn;
        m_rd_sim_rtn = rd_sim_rtn;
        m_wr_sim_rtn = wr_sim_rtn;
        }

    virtual VOID     *get_reg_addr( VOID )          = 0;
    virtual LWORD    get_shadow_lword ( VOID )      = 0;
    virtual LWORD    get_next_val_lword ( VOID )    = 0;
    virtual VOID     prepare_lword ( LWORD val )    = 0;
    virtual LWORD    get_reg_size ( VOID )          = 0;
    virtual VOID     wr_init_val ( VOID )           = 0;
    virtual VOID     wr_next_val ( VOID )           = 0;
    virtual LWORD    read_lword ( VOID )            = 0;
    virtual VOID     write_lword( LWORD val )       = 0;
    virtual LWORD    cur_reg_value_lword ( VOID )   = 0;
    virtual BOOL     store_state ( LWORD st )       = 0;
    virtual BOOL     restore_state ( LWORD st )     = 0;
    virtual VOID     dump_short ( VOID )            = 0;
        
    LWORD   get_num_st_states ( VOID )  { return m_st_states ; }
    RW_TYPE get_rw_type( VOID )         { return m_rw_type ; }
    TEXT    *get_reg_name( VOID )       { return m_reg_name; }
    VOID    *get_rd_dbg_rtn( VOID )     { return (VOID *)m_rd_dbg_rtn; }
    VOID    *get_wr_dbg_rtn( VOID )     { return (VOID *)m_wr_dbg_rtn; }
    VOID    *get_rd_sim_rtn( VOID )     { return (VOID *)m_rd_sim_rtn; }
    VOID    *get_wr_sim_rtn( VOID )     { return (VOID *)m_wr_sim_rtn; }
    VOID    dump( VOID )
                {
                printf ( "\nREGISTER:\n" );
                printf ( "Register name is %s\n", m_reg_name );
                printf ( "Number of stored states is %ld\n", m_st_states );
                printf ( "Debug Read routine is at %lx\n",
                         (LWORD) m_rd_dbg_rtn );
                printf ( "Debug Write routine is at %lx\n",
                         (LWORD) m_wr_dbg_rtn);
                printf ( "Simulator Read routine is at %lx\n",
                         (LWORD) m_rd_sim_rtn );
                printf ( "Simulator Write routine is at %lx\n",
                         (LWORD) m_wr_sim_rtn);
                }

    BOOL     is_this_register ( const TEXT *name )
        {
        return  ( 0 == strcmp ( name, get_reg_name() ) );
        }
    };

/////////////////////////  KLUDGE ZONE !!!! //////////////////////
// Hey, since we are mired in apollo-land and dont have templates,
// we will fake them.
//
// The file below is included for each register type.  The defines
// change each time, so each time, a different class is included.
// This incurs a compile-time penalty, but is otherwise transparent.
/////////////////////////  KLUDGE ZONE !!!! //////////////////////

#define INCLUDE_TEMPLATE
#define CLASS_FILE_NAME  __FILE__
// Define each Macro for each new type:
//  CLASS_NAME        The name of the class ( ex: LTX_LWORD_REGISTER)
//  CL_TYPE           The data type of the register (ex: LWORD)
//  TYP_CL_TYPE_REG   The constant which identifies the register type
//                    (ex: TYP_LWORD_REG)
#define CLASS_NAME        LTX_LWORD_REGISTER
#define CL_TYPE           LWORD
#define TYP_CL_TYPE_REG   TYP_LWORD_REG
#include CLASS_FILE_NAME
#undef CLASS_NAME
#undef CL_TYPE
#undef TYP_CL_TYPE_REG

#define CLASS_NAME        LTX_WORD_REGISTER
#define CL_TYPE           WORD
#define TYP_CL_TYPE_REG   TYP_WORD_REG
#include CLASS_FILE_NAME
#undef CLASS_NAME
#undef CL_TYPE
#undef TYP_CL_TYPE_REG

#define CLASS_NAME        LTX_BYTE_REGISTER
#define CL_TYPE           BYTE
#define TYP_CL_TYPE_REG   TYP_BYTE_REG
#include CLASS_FILE_NAME
#undef CLASS_NAME
#undef CL_TYPE
#undef TYP_CL_TYPE_REG

// This ensures that the stuff below is included only once.
#undef INCLUDE_TEMPLATE

#endif // TM_REG_CLASSES_HXX

#else // INCLUDE_TEMPLATE

//////////////////////////////////////////////////////////////////////
// THIS PART OF THE FILE NEEDS TO BE INCLUDED MULTIPLE TIMES WITH
// DIFFERENT #defines for CLASS_NAME, CL_TYPE, and TYP_CL_TYPE_REG.
//////////////////////////////////////////////////////////////////////


//////////////////// WHY???? /////////////////////////////////
// What we are attempting to do here is fake having templates without
// having the real thing.
//////////////////////////////////////////////////////////////////////
class CLASS_NAME : public LTX_REGISTER
    {
private:
    CL_TYPE  *m_address;   // Address of the register
    CL_TYPE  m_init_val;   // Initial/Reset value of the register
    CL_TYPE  m_shadow;     // The shadow memory of the register
    CL_TYPE  m_next_val;   // The next value to set the register to
    CL_TYPE  *m_ss_table;  // The stored states table


    // This is called from various constructors/destructors
    VOID wipe_register ( CLASS_NAME *reg )
        {
        if ( (reg != NULL) && (reg->m_ss_table != NULL) )
            {
            delete [] m_ss_table;
            m_ss_table = NULL;
            LTX_REGISTER::wipe_class ();
            }
        }

    // This is called from various constructors/destructors
    VOID copy_register ( const CLASS_NAME &reg )
        {
        wipe_register ( this );
        memcpy ( this, &reg, sizeof ( CLASS_NAME ) );

        LWORD cp_bytes = sizeof (CL_TYPE) * get_num_st_states();
        LWORD rw;           // The read-write type
        rw = get_rw_type();
        if ( ( rw & WR_ACTIVE_STATIC )  ||
             ( rw & WR_PASSIVE_STATIC ) ||
             ( rw & WR_ACTIVE_VOL  )    ||
             ( rw & WR_PASSIVE_VOL ) )
            {
            if ( 0 != cp_bytes )
                {
                m_ss_table = new CL_TYPE [ get_num_st_states() ];
                assert ( NULL != m_ss_table );
                memcpy ( m_ss_table, reg.m_ss_table, cp_bytes );
                }
            }
        }

    // The copy constructor and equals sign are illegal.
    // We dont want multiple copies of registers running around
    // operating off the same register address, unless they are 
    // explicitly constructed to do so.
    CLASS_NAME( const CLASS_NAME &);
    CLASS_NAME &operator=(const CLASS_NAME &);

public:
    // NULL constructor
    CLASS_NAME( VOID ) :  LTX_REGISTER ( )
        {
        m_ss_table = NULL;
        };

    // For registers that are in the global register map
    CLASS_NAME( RW_TYPE type, TEXT *name,
        CL_TYPE init_val, CL_TYPE *addr,  LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
        : LTX_REGISTER ( type, name, ss,
                         rd_dbg_rtn, wr_dbg_rtn, rd_sim_rtn, wr_sim_rtn )
        {
        m_ss_table = NULL;
        init_class ( type, name, init_val, addr, ss,
                     rd_dbg_rtn, wr_dbg_rtn, rd_sim_rtn, wr_sim_rtn );
        }

    ~CLASS_NAME ( VOID )
        {
        wipe_register ( this );
        }

    // This is called from various constructors
    VOID init_class ( RW_TYPE type, TEXT *name,
        CL_TYPE init_val, CL_TYPE *addr,  LWORD ss = 0,
        VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*rd_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL,
        VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE) = NULL  )
        {
        wipe_register ( this );  // blow away any previous contents
        LTX_REGISTER::init_class ( type, name, ss,
                         rd_dbg_rtn, wr_dbg_rtn, rd_sim_rtn, wr_sim_rtn );
        m_init_val    = init_val;
        m_shadow      = init_val;
        m_next_val    = init_val;
        m_address     = addr;
        assert ( NULL != m_address );

        // Only allocate stored states for registers that can be written to
        if ( ( type & WR_ACTIVE_STATIC )  ||
             ( type & WR_PASSIVE_STATIC ) ||
             ( type & WR_ACTIVE_VOL  )    ||
             ( type & WR_PASSIVE_VOL ) )
            {
            if ( 0 != ss )
                {
                m_ss_table = new CL_TYPE [ ss ];
                assert ( NULL != m_ss_table );
                for ( LWORD n = 0; n < ss; n++ )
                    {
                    m_ss_table[n] = m_init_val;
                    }
                }
            }
        else m_ss_table = NULL;
        }

    // Non-virtuals
    CL_TYPE  get_shadow ( VOID )          { return m_shadow           ; }
    CL_TYPE  get_next_val ( VOID )        { return m_next_val         ; }
    VOID     prepare ( CL_TYPE val )      { m_next_val = val          ; }

    // Virtuals to fulfill
    VOID     *get_reg_addr( VOID )        { return (VOID *)m_address  ; }
    LWORD    get_shadow_lword ( VOID )    { return (LWORD) m_shadow   ; }
    LWORD    get_next_val_lword ( VOID )  { return (LWORD) m_next_val ; }
    VOID     prepare_lword ( LWORD val )  { m_next_val = (CL_TYPE)val ; }
    LWORD    get_reg_size ( VOID )        { return sizeof ( CL_TYPE ) ; }
    VOID     wr_init_val ( VOID )         { write ( m_init_val )      ; }
    VOID     wr_next_val ( VOID )         { write ( m_next_val )      ; }
    LWORD    read_lword ( VOID )          { return ( (LWORD)read() )  ; }
    VOID     write_lword( LWORD val )     { write( (CL_TYPE)val )     ; }
    LWORD    cur_reg_value_lword ( VOID ) { return ( (LWORD)cur_reg_value() ) ; }


    // Return TRUE if succeeds, and FALSE if failed
    BOOL   store_state ( LWORD st )
        {
        LWORD rw;           // The read-write type
        BOOL  status = FALSE;

        if ( ( st <= get_num_st_states() ) && ( 0 != st ) )
            {
            status = TRUE;
            rw = get_rw_type();

            if ( NULL != m_ss_table )
                {
                // We cant read from an active register lest we change something
                if ( ( rw & RD_PASSIVE_STATIC )  ||
                     ( rw & RD_PASSIVE_VOL  ) )
                    {
                    m_ss_table[ st - 1 ] = read();
                    }
                // We cant read from the register, so use the shadow
                else   m_ss_table[ st - 1 ] = get_shadow() ;
                }
            }
        return status;
        }

    // Return TRUE if succeeds, and FALSE if failed
    BOOL   restore_state ( LWORD st )
        {
        BOOL  status = FALSE;
        if ( ( st <= get_num_st_states() ) && ( 0 != st ) )
            {
            status = TRUE;
            if ( NULL != m_ss_table )  write ( m_ss_table[ st - 1 ] ) ;
            }
        return status;
        }

    VOID   write( CL_TYPE val )
        {
        // This allows us to either simulate a write or do a real write
#       ifdef SIM
            VOID (*wr_sim_rtn)(VOID *, LTX_REGISTER *, REG_DATA_TYPE);
            wr_sim_rtn = (VOID (*)(VOID *, LTX_REGISTER *, REG_DATA_TYPE))get_wr_sim_rtn ();
            if ( NULL != wr_sim_rtn )  (*wr_sim_rtn)(&val, this, TYP_CL_TYPE_REG );
#       else
            *m_address = val;
#       endif  // SIM

        // Update the shadow
        m_shadow = val;

        // Lets us know what action occurred and the result
#       ifdef DEBUG
            VOID (*wr_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE);
            wr_dbg_rtn = (VOID (*)(LTX_REGISTER *, REG_DATA_TYPE))get_wr_dbg_rtn ();
            if ( NULL != wr_dbg_rtn )  (*wr_dbg_rtn)(this, TYP_CL_TYPE_REG );
#       endif  // DEBUG
        }

    CL_TYPE  read ( VOID )
        {
        CL_TYPE rd_data = m_shadow;

        // This allows us to either simulate a read or do a real read
#       ifdef SIM
            VOID (*rd_sim_rtn) (VOID *, LTX_REGISTER *, REG_DATA_TYPE);
            rd_sim_rtn = (VOID (*)(VOID *, LTX_REGISTER *, REG_DATA_TYPE))get_rd_sim_rtn ();
            if ( NULL != rd_sim_rtn ) (*rd_sim_rtn)(&rd_data, this, TYP_CL_TYPE_REG );
#       else
            rd_data = *m_address;  // Overwrite with the real read
#       endif

        // Update the shadow
        m_shadow = rd_data;

        // Lets us know what action occurred and the result
#       ifdef DEBUG
            VOID (*rd_dbg_rtn)(LTX_REGISTER *, REG_DATA_TYPE);
            rd_dbg_rtn = (VOID (*)(LTX_REGISTER *, REG_DATA_TYPE))get_rd_dbg_rtn ();
            if ( NULL != rd_dbg_rtn ) (*rd_dbg_rtn)(this, TYP_CL_TYPE_REG );
#       endif // DEBUG

        return rd_data;
        }

    CL_TYPE cur_reg_value ( VOID )
        {
        // If its volatile, do a real read.  Else, return the shadow
        if (  get_rw_type() & RD_PASSIVE_VOL ) return ( read()   );
        else                                   return ( m_shadow );
        }

    VOID dump_short ( VOID )
        {
        printf ( "register: %20s : 0x%lx = %ld\n",
                 get_reg_name(), (LWORD) m_shadow, (LWORD) m_shadow );
        }
        
    VOID dump ( VOID )
        {
        LTX_REGISTER::dump();
        printf ( "Register size is %ld bytes\n", get_reg_size() );
        printf ( "Address is %lx\n", (LWORD) m_address );
        printf ( "Initial value is %lx\n", (LWORD) m_init_val );
        printf ( "Shadow  value is %lx\n", (LWORD) m_shadow );
        printf ( "Next    value is %lx\n", (LWORD) m_next_val );
        printf ( "Stored states are at %lx\n", (LWORD) m_ss_table );
        printf ( "\n" );
        }
    };


#endif // INCLUDE_TEMPLATE
