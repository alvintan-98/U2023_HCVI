//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rf_gen_class.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
/*
 *
 *   2003-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *   2000-01-05    dlr    Added modulation ltx_only support.
 *
 */
#ifdef CLASS_DOC
NAME
    RF_GENERATOR

BASE CLASS
    RFP_BASE_OBJECT

DESCRIPTION
    This class serves as the interface to an RF generator object.  It has the
    following capabilities:
        * Ability to set a generator to a specific setting
        * Ability to prepare the next state of the generator
        * Ability to store/restore 'n' states per head, as specified in the constructor
        * Ability to mux between different stored states tables for each head
        * Ability to print out class members

METHODS
    CONSTRUCTOR RF_GENERATOR ( VOID ) : RFP_BASE_OBJECT ()
        Basic constructor

    ~RF_GENERATOR ( VOID )
        Basic destructor

    VOID wipe_all ( VOID )
        Wipes out all the memory/information on all heads for this generator
         
    VOID wipe ( WORD hd )
        Wipes out all the memory/information on the specified head for this
        generator

    VOID init  ( TEXT *name, LWORD ss, INT gpib_addr,
        GPIB_BUS *gpib_bus, LWORD ss_direct_per_hd )
        Initializes the software constructs which compose the generator object.

    LWORD store_state   ( LWORD ss )
        Stores the current state of the generator as state ss on the current head

    LWORD store_state_hd ( LWORD ss, WORD hd_index )
        Stores the current state of the generator as state ss on the specified head

    LWORD restore_state ( LWORD ss )
        Restores current head state ss of the generator

    LWORD restore_state_hd ( LWORD ss, WORD hd_index )
        Restores specified head state ss of the generator

    // Access functions
    RFP_RANGE_MODE       get_range_mode ( VOID )
    DOUBLE               get_frequency  ( VOID )
    FLOAT                get_level      ( VOID ) 
    DOUBLE               get_af_freq    ( VOID ) 
    FLOAT                get_depth      ( VOID )      
    RFP_MODULATION_TYPES get_mod_type   ( VOID )
    RFP_MODULATION_POWER_INPUTS get_mod_power ( VOID )        
    RFP_PA_MODES                get_pa_mode   ( VOID )
    CLK_GEN_TYPE                get_clk_gen   ( VOID )

    RFP_RANGE_MODE       get_next_range_mode ( VOID )
    DOUBLE               get_next_frequency  ( VOID )
    FLOAT                get_next_level      ( VOID )
    DOUBLE               get_next_af_freq    ( VOID ) 
    FLOAT                get_next_depth      ( VOID )     
    RFP_MODULATION_TYPES get_next_mod_type   ( VOID )   
    RFP_MODULATION_POWER_INPUTS get_next_mod_power ( VOID )    
    RFP_PA_MODES                get_next_pa_mode   ( VOID )

    VOID set_next  ( RFP_RANGE_MODE range_mode, 
                     DOUBLE frequency , FLOAT level , BOOL is_in_use )
       Sets all the parameters for the next state to be set

    VOID set_next__mode ( RFP_RANGE_MODE mode, FLOAT dbmval, DOUBLE frequency  )
       Sets the next state to the fast mode defaults

    LWORD set_next_frequency ( DOUBLE freq )
       Sets the next generator frequency as specified in Hz

    VOID set_next_level ( FLOAT level )  
       Sets the next generator output dBm as specified

    LWORD set_gen_to_next_mode ( VOID ) 
       Sets the generator mode to the "next" state

    LWORD set_gen_to_next_freq_level ( VOID ) 
       Sets the generator level and frequency to the "next" state

    LWORD set_gen_to_next_modulation_mode ( VOID ) 
       Sets the generator modulation mode to the "next" state

    LWORD set_gen_to_next_modulation_power ( VOID ) 
       Sets the generator modulation power input to the "next" state
       
    LWORD set_gen_to_next_pa_mode ( VOID ) 
       Sets the generator PA mode to the "next" state

    LWORD set_gen_to_next ( VOID )
       Sets all generator parameters to the "next" state

    LWORD set_current_head ( WORD hd )
       Saves the current state on the outgoing head, and restores the
       old current state on the incoming head.

    LWORD dump ( VOID )
       Prints the fields of importance.

     VOID init_hw ( VOID )
        Initializes the generator hardware        
        
     VOID activate      ( VOID )    
        Activates the generator

     VOID deactivate    ( VOID )    
        Parks the generator at a 'safe' known setting

     BOOL is_present_on_gpib ( VOID )              = 0; 
       This command gets the id string for a given generator and compares it to
       what it should be to identify itself.


REVISION HISTORY

    98-10-17   gjr     Created
     

#endif // CLASS_DOC


#ifndef RF_GENERATOR_HXX
#define RF_GENERATOR_HXX


#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/rfp_sts.blt.h"
#include "rfp_base_object.hxx"
#include "gpib_class.hxx"
#include "rfp_util.hxx"
       
const FLOAT RFP_GEN_SECONDS_TO_BLANK                 = 0.0020;
const FLOAT RFP_GEN_SECONDS_TO_SETTLE                = 0.0200;  // standard mode 
const FLOAT RFP_GEN_SECONDS_TO_PHASE_SETTLE          = 0.0175;  // no idea
const FLOAT RFP_GEN_SECONDS_TO_STD_LVL_FREQ_SETTLE   = 0.0200;  // standard level & freq
const FLOAT RFP_GEN_SECONDS_TO_STD_LVL_SETTLE        = 0.0200;  // standard level-only
const FLOAT RFP_GEN_SECONDS_TO_STD_FREQ_SETTLE       = 0.0035;  // standard freq
const FLOAT RFP_GEN_SECONDS_TO_FAST_LVL_FREQ_SETTLE  = 0.0035;  // fast level & freq
const FLOAT RFP_GEN_SECONDS_TO_FAST_LVL_SETTLE       = 0.0035;  // fast level-only
const FLOAT RFP_GEN_SECONDS_TO_FAST_FREQ_SETTLE      = 0.0035;  // fast freq
const FLOAT RFP_GEN_SECONDS_TO_MOD_MODE_SETTLE       = 0.0200;  // modulation
const FLOAT RFP_GEN_SECONDS_TO_MOD_PWR_SETTLE        = 0.0200;  // modulation 
const FLOAT RFP_GEN_SECONDS_TO_PA_MODE_SETTLE        = 0.0250;  // PA mode

class RF_GENERATOR_STATE
    {
private:
    DOUBLE                 m_frequency ;   // The generator frequency
    FLOAT                  m_level     ;   // The output level in volts
    FLOAT                  m_phase_rad ;   // The generator phase offset from reference
    RFP_RANGE_MODE         m_range_mode;   // Generator range mode 
    DOUBLE                 m_af_freq   ;   // Modulation af_freq 
    FLOAT                  m_depth     ;   // Modulation depth percentage
    AM_EXT_MODULATION_TYPE m_am_coup   ;   // AM external am coupling
    RFP_MODULATION_TYPES   m_mod_type ;    // Modulation type (off,am_int ... )
    RFP_MODULATION_POWER_INPUTS m_mod_power;
    RFP_MOD_STATE          m_mod_state ;
    RFP_MODULATION_INPUTS  m_mod_input ;  // Modulation inputs (no_mod_in,mod_in_iq_chan_1 ....)    
    RFP_PA_MODES           m_pa_mode   ;   // PA mode (on/standby)
    CLK_GEN_TYPE           m_clk_gen   ;   // clk gen (needed for PA mode)    
        
public:
    // Inlines
    CONSTRUCTOR RF_GENERATOR_STATE ( VOID )   {  clear ();   }
    RFP_RANGE_MODE          get_range_mode( VOID )   { return m_range_mode; }
    DOUBLE                  get_frequency ( VOID )   { return m_frequency ; }
    FLOAT                   get_level     ( VOID )   { return m_level     ; }
    FLOAT                   get_phase_rad ( VOID )   { return m_phase_rad; }
    DOUBLE                  get_af_freq   ( VOID )   { return m_af_freq    ; }     
    FLOAT                   get_depth     ( VOID )   { return m_depth      ; }
    AM_EXT_MODULATION_TYPE  get_am_coup   ( VOID )   { return m_am_coup    ; }
    RFP_MODULATION_TYPES    get_mod_type  ( VOID )   { return m_mod_type ; }
    RFP_MODULATION_POWER_INPUTS get_mod_power(VOID)  { return m_mod_power ; }
    RFP_MOD_STATE           get_state     ( VOID )   { return m_mod_state ; }
    RFP_MODULATION_INPUTS   get_mod_input ( VOID )   { return m_mod_input; }
    RFP_PA_MODES                get_pa_mode   ( VOID ) { return m_pa_mode; }
    CLK_GEN_TYPE                get_clk_gen   ( VOID ) { return m_clk_gen; }

    // Prototypes    
    VOID clear  ( VOID );

    VOID   set_phase_rad ( FLOAT phase_rad );
    VOID   set_level_freq ( FLOAT dbmval, DOUBLE frequency );
    VOID   set_mode ( RFP_RANGE_MODE mode );
    VOID   set_frequency ( DOUBLE frequency );
    VOID   set_level ( FLOAT level );
    VOID   copy ( RF_GENERATOR_STATE &st );
    VOID   dump ( VOID );
    VOID   set_modulation_mode ( RFP_MODULATION_TYPES mod_type,
                                 FLOAT depth, DOUBLE af_freq, AM_EXT_MODULATION_TYPE am_coup);
    VOID   set_modulation_power (RFP_MODULATION_POWER_INPUTS power_input,RFP_MOD_STATE state); 
    VOID   set_modulation_input (RFP_MODULATION_INPUTS mod_input ) { m_mod_input = mod_input; }
    VOID set_pa_mode          ( RFP_PA_MODES pa_mode, CLK_GEN_TYPE clk_gen );
    };

class RF_GENERATOR : public RFP_BASE_OBJECT
    {
private:
    RF_GENERATOR_STATE   m_cur_state;   // The current state
    RF_GENERATOR_STATE   m_next_state;  // The next state
    RF_GENERATOR_STATE   m_save_state[MAX_HEAD_NUM];

    // The stored states data tables per head
    RF_GENERATOR_STATE *m_state_data[MAX_HEAD_NUM]; 

    RF_GEN_MODEL  m_gen_model       ; // What model?  ( smhu, sme, ... )
    LWORD         m_serial_no       ; // What serial number
    RF_GEN_CLASS  m_gen_class       ; // generator class (clock, src/meas)
    INT           m_gen_type        ; // generator type ( aux, lo ... )
    GPIB_BUS      *m_gpib           ; // The gpib bus this generator is on
    INT           m_gpib_addr       ; // GPIB device ID on this channel

    LWORD get_generator_model( RF_GEN_MODEL *model, LWORD *snum);
public:
    CONSTRUCTOR RF_GENERATOR ( VOID ) : RFP_BASE_OBJECT ()
        {
        for ( WORD i = 0; i < MAX_HEAD_NUM; i++ )
            {
            m_state_data[i]    = NULL;
            }
        m_gpib            = NULL;
        }

    ~RF_GENERATOR ( VOID )          { wipe_all(); }

    RF_GEN_MODEL  get_gen_model ( VOID ) { return m_gen_model  ; } 
    LWORD         get_serial_no ( VOID ) { return m_serial_no  ; } 
    RF_GEN_CLASS  get_gen_class ( VOID ) { return m_gen_class  ; } 
    INT           get_gen_type  ( VOID ) { return m_gen_type   ; } 
    GPIB_BUS      *get_gpib     ( VOID ) { return m_gpib       ; } 
    INT           get_gpib_addr ( VOID ) { return m_gpib_addr  ; }
       
    LWORD reinit(WORD hd){WORD h; h=hd; return STS_OK;}

    VOID wipe_all ( VOID );

    VOID wipe ( WORD hd );

    LWORD init ( TEXT *name, LWORD ss, RF_GEN_CLASS gen_class, INT gen_type, INT gpib_addr, 
                 GPIB_BUS *gpib_bus );

    LWORD store_state   ( LWORD ss );

    LWORD store_state_hd ( LWORD ss, WORD hd_index );

    LWORD restore_state   ( FLOAT *out_settle, LWORD ss );

    LWORD restore_state_hd ( FLOAT *out_settle, LWORD ss, WORD hd_index );
    
    RFP_MODULATION_INPUTS get_mod_input ( VOID ) { return ( m_cur_state.get_mod_input()  ); }
    RFP_RANGE_MODE       get_range_mode ( VOID ) { return ( m_cur_state.get_range_mode() ); }
    DOUBLE               get_frequency  ( VOID ) { return ( m_cur_state.get_frequency () ); }
    FLOAT                get_level      ( VOID ) { return ( m_cur_state.get_level     () ); }
    FLOAT                get_phase_rad  ( VOID ) { return ( m_cur_state.get_phase_rad() ); }

    DOUBLE               get_af_freq    ( VOID ) { return ( m_cur_state.get_af_freq () ); }
    FLOAT                get_depth      ( VOID ) { return ( m_cur_state.get_depth     () ); }      
    AM_EXT_MODULATION_TYPE get_am_coup  ( VOID ) { return ( m_cur_state.get_am_coup() ); }      
    RFP_MODULATION_TYPES  get_mod_type  ( VOID )   {return m_cur_state.get_mod_type (); }
    RFP_MODULATION_POWER_INPUTS get_mod_power (VOID) { return m_cur_state.get_mod_power (); }
    RFP_MOD_STATE       get_state (VOID) { return m_cur_state.get_state (); }    
    RFP_PA_MODES        get_pa_mode     ( VOID ) { return ( m_cur_state.get_pa_mode () ); }
     
    RFP_RANGE_MODE       get_next_range_mode ( VOID )  { return ( m_next_state.get_range_mode() ); }
    DOUBLE               get_next_frequency  ( VOID )  { return ( m_next_state.get_frequency () ); }
    FLOAT                get_next_level      ( VOID )  { return ( m_next_state.get_level     () ); }

    DOUBLE               get_next_af_freq  ( VOID ) { return ( m_next_state.get_af_freq() ); }
    FLOAT                get_next_depth      ( VOID ) { return ( m_next_state.get_depth() ); }      
    RFP_MODULATION_TYPES  get_next_mod_type  ( VOID )   {return(m_next_state.get_mod_type () ); }
    RFP_MODULATION_POWER_INPUTS get_next_mod_power (VOID) { return(m_next_state.get_mod_power () ); }
    RFP_MOD_STATE get_next_state (VOID) { return(m_next_state.get_state () ); }
    RFP_MODULATION_INPUTS get_next_modulation_input (VOID) { return(m_next_state.get_mod_input() ); }
    RFP_PA_MODES          get_next_pa_mode ( VOID )   { return ( m_next_state.get_pa_mode () ); }

        
    DOUBLE               sts_pg_get_frequency  ( BOOL *is_valid );
    FLOAT                sts_pg_get_level      ( BOOL *is_valid );
        
    LWORD set_next_modulation_input (RFP_MODULATION_INPUTS mod_input );
    VOID set_next_level_freq ( FLOAT dbmval, DOUBLE frequency );
    VOID set_next_to_mode ( RFP_RANGE_MODE mode );
    LWORD set_next_phase_rad(FLOAT phase_rad, BOOL fault_on_err = TRUE)     ;

    VOID set_next_frequency ( DOUBLE frequency ) { m_next_state.set_frequency ( frequency ); }
    VOID set_next_level ( FLOAT level )          { m_next_state.set_level ( level ); }
 
    LWORD set_next_modulation_mode ( RFP_MODULATION_TYPES mod_type, FLOAT depth = 0,
                                     DOUBLE af_freq = 0,
                                     AM_EXT_MODULATION_TYPE am_coup = RFP_AM_EXT_AC );
        
    VOID set_next_modulation_power ( RFP_MODULATION_POWER_INPUTS power_input, RFP_MOD_STATE state)
        { m_next_state.set_modulation_power ( power_input, state); }
    VOID set_next_pa_mode ( RFP_PA_MODES pa_mode, CLK_GEN_TYPE clk_gen );
   
    // Setting "force_gen_set" to FALSE is an optimization that
    // causes the generator to not be set if the driver thinks it
    // is already there.  It has the potential to cause some nasty bugs
    LWORD set_gen_to_next_phase_offset ( FLOAT *out_settle, BOOL force_gen_set = TRUE ) ;
    LWORD set_gen_to_next_mode ( FLOAT *out_settle, BOOL force_gen_set = TRUE );
    LWORD set_gen_to_next_freq_level ( FLOAT *out_settle, BOOL force_gen_set = TRUE ) ;
    LWORD set_gen_to_next_modulation_mode ( FLOAT *out_settle, BOOL force_gen_set = TRUE );
    LWORD set_gen_to_next_modulation_power ( FLOAT *out_settle, BOOL force_gen_set = TRUE );    
    LWORD set_gen_to_next_pa_mode ( FLOAT *out_settle, BOOL force_gen_set = TRUE );
    LWORD set_gen_to_next ( FLOAT *out_settle, BOOL force_gen_set = TRUE ) ;
        
    FLOAT get_max_dbmlevel ( VOID );
    FLOAT get_min_dbmlevel ( VOID );

    DOUBLE get_max_freq ( VOID );
    DOUBLE get_min_freq ( VOID );
    LWORD dump ( VOID );
    LWORD rf_gen_gpib_talk ( TEXT *cmd, WORD eoi );
    LWORD set_to_internal_10mhz_ref ( VOID );
    LWORD set_to_external_10mhz_ref ( VOID );
    LWORD check_for_gen_error ( TEXT *fname, LWORD line, TEXT *previous_cmd );
        
    LWORD init_hw       ( VOID );
    LWORD activate      ( FLOAT *out_settle, WORD head );
    LWORD deactivate    ( WORD head );
    LWORD check_limits ( RF_GENERATOR_STATE &st );


};
#endif // RF_GENERATOR_HXX








