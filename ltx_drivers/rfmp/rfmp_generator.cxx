//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rf_gen_class.cxx  --  
//  
//  REVISION HISTORY
// 
//    03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
//    01-03-11    pssm    SPR LTXun14139 - included VxWorks files 'vxWorks.h' and 'sysLib.h'
//    00-10-13    dlr     Changed rfp_standard_mode ALC to AUTO    
//    00-08-07    dlr     Created from rfp_generator.cxx
//    00-08-15    dlr     Added 5'th RF gen
//
//////////////////////////////////////////////////////////////////////
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include <ctype.h>
#include "rfmp_std_lib_includes.h"
#include "rfmp_generator.hxx"
#include "rfmp_tm_object.hxx"

extern WORD generators_to_inventory;

PRIVATE BOOL if_is_gen_get_serial ( TEXT *resp_string, TEXT *gen_str, LWORD *snum );

////////////////////////////////////////////////////////////////////////////
//          SECTION: RF_GENERATOR_STATE
////////////////////////////////////////////////////////////////////////////

// Clears the state.  Note that
// the gen must always be in a settable range
VOID RF_GENERATOR_STATE::clear ( VOID )
    {
    m_range_mode = RFMP_STANDARD_MODE;  // default
    m_phase_rad  = 0.0      ; 
    m_frequency  = 3.0e+9   ;                   
    m_level      = -99.0    ;                  
    m_mod_type   = MOD_OFF    ;
    m_depth      = (RFMP_MOD_DEPTH_MIN + RFMP_MOD_DEPTH_MAX)/2          ;
    m_af_freq    = (RFMP_MOD_FREQ_MIN  + RFMP_MOD_FREQ_MAX)/2           ;
    m_am_coup    = RFMP_AM_EXT_AC  ;
    m_mod_power  = POWER_OFF ;
    m_mod_state  = OFF_STATE ;
    m_mod_input  = NO_MOD_INPUT;
    m_pa_mode    = PA_STANDBY;
    }


VOID RF_GENERATOR_STATE::set_phase_rad ( FLOAT phase_rad )
    {
    m_phase_rad               = phase_rad;                  
    }

VOID  RF_GENERATOR_STATE::set_level_freq ( FLOAT dbmval, DOUBLE frequency )    
    { 
    m_level      = dbmval;
    m_frequency  = frequency  ;
    }

VOID RF_GENERATOR_STATE::set_mode ( RFMP_RANGE_MODE mode )
    {
    m_range_mode = mode;
    }

VOID RF_GENERATOR_STATE::set_frequency ( DOUBLE frequency )
    {
    m_frequency               = frequency;                   
    }

VOID RF_GENERATOR_STATE::set_level ( FLOAT level )
    {
    m_level                   = level;                  
    }


// Copies the state passed in
VOID RF_GENERATOR_STATE::copy ( RF_GENERATOR_STATE &st )
    {
    m_range_mode = st.get_range_mode()      ;
    m_phase_rad  = st.get_phase_rad()       ;
    m_frequency  = st.get_frequency()       ;
    m_level      = st.get_level()           ;
    m_mod_type   = st.get_mod_type()        ;
    m_depth      = st.get_depth()           ;
    m_af_freq    = st.get_af_freq()         ;
    m_mod_power  = st.get_mod_power()       ;
    m_mod_state  = st.get_state()           ;
    m_am_coup    = st.get_am_coup()         ;
    m_mod_input  = st.get_mod_input()       ;
    m_pa_mode    = st.get_pa_mode()         ;
    }

VOID RF_GENERATOR_STATE::dump ( VOID )
    {
    fprintf ( global_ostream, "  Frequency is %f \n", m_frequency );
    fprintf ( global_ostream, "  Level is %f dB\n", m_level );
    fprintf ( global_ostream, "  Mode is %d\n", m_range_mode);
    }

VOID RF_GENERATOR_STATE::set_modulation_mode ( RFMP_MODULATION_TYPES mod_type,
                                               FLOAT depth, DOUBLE af_freq,
                                               RFMP_AM_EXT_MODULATION_TYPE am_coup ) 
    {   
    m_mod_type = mod_type ;

    // only use these values if AM is set
    if (AM_INTERNAL & mod_type) 
        {
        m_af_freq  = af_freq  ;
        m_depth    = depth    ;
        }
    if (AM_EXTERNAL & mod_type)
        {
        m_depth    = depth    ;
        m_am_coup  = am_coup  ;
        }
    }

VOID RF_GENERATOR_STATE::set_modulation_power (RFMP_MODULATION_POWER_INPUTS power_input,RFMP_MOD_STATE state) 
    { 
    m_mod_power = power_input;
    m_mod_state = state;
    }

VOID RF_GENERATOR_STATE::set_pa_mode ( RFMP_PA_MODES pa_mode, RFMP_CLK_GEN_TYPE clk_gen ) 
    {   
    m_pa_mode = pa_mode;
    m_clk_gen = clk_gen;
    }


const LWORD RFMP_SS_NOT_USED = (LWORD) ~0;

////////////////////////////////////////////////////////////////////////////
//          SECTION: RF_GENERATOR
////////////////////////////////////////////////////////////////////////////
VOID RF_GENERATOR::wipe_all ( VOID )
    {
    for ( WORD i = 0; i < MAX_HEAD_NUM; i++ )    wipe ( i );    
    }

VOID RF_GENERATOR::wipe ( WORD hd )
    {
    assert ( hd < MAX_HEAD_NUM );
    if ( m_state_data[hd]    != NULL ) delete[] m_state_data[hd];
    m_state_data[hd]    = NULL;
    m_gpib              = NULL;
    }

LWORD RF_GENERATOR::init ( TEXT *name, LWORD ss, RF_GEN_CLASS gen_class, INT gen_type,
                           INT gpib_addr, GPIB_BUS *gpib_bus )
    {
    LWORD              sts = STS_OK;
    
    RFMP_BASE_OBJECT::init ( name, ss );
    m_gen_class    = gen_class;
    m_gen_type     = gen_type;
    m_gpib_addr    = gpib_addr;
    m_gpib         = gpib_bus;

    // Query the generator to figure out what type it is
    m_gen_model = RF_GEN_ABSENT;
    m_serial_no = 0;
    if ((generators_to_inventory == 0x0000) || 
        (generators_to_inventory & ((gen_class == CLASS_SRC_MSR_GEN ? 0x0001 : 0x0100) << gen_type)))
    {
      sts = get_generator_model( &m_gen_model, &m_serial_no );
      if ( STS_OK != sts ) return sts;
    }

    // Allocate based upon 2 heads.  
    for ( WORD i = 0; i < MAX_HEAD_NUM; i++ )
        {
        m_state_data[i]    = new RF_GENERATOR_STATE [ss];
        assert ( NULL != m_state_data[i] );

        // Initialize the save states and set as the current and next state
        m_save_state[i].clear();
        m_cur_state.copy  ( m_save_state[ i ] );
        m_next_state.copy ( m_save_state[ i ] );
        }
    return sts;
    }
            
LWORD RF_GENERATOR::store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    sts = store_state_hd ( ss, get_current_head() );
    return sts;
    }

LWORD RF_GENERATOR::store_state_hd ( LWORD ss, WORD hd_index )
    {
    LWORD sts = STS_OK;
    
    hd_index--;   // turn 1 or 2 into 0 or 1 for array indices
    m_state_data[ hd_index ][ss].copy( m_cur_state );
    return sts;
    }
    
LWORD RF_GENERATOR::restore_state   ( FLOAT *out_settle, LWORD ss )
    {
    LWORD sts = STS_OK;
    sts = restore_state_hd ( out_settle, ss, get_current_head() );
    return sts;
    }

LWORD RF_GENERATOR::restore_state_hd ( FLOAT *out_settle, LWORD ss, WORD hd_index )
    {
    LWORD sts = STS_OK;

    *out_settle = 0;
    if (m_gen_model != RF_GEN_ABSENT)
        {
        hd_index--;
        m_next_state.copy ( m_state_data[hd_index][ss] );
        if ( STS_OK == sts )   sts = set_gen_to_next (out_settle, FALSE);
        }

    return sts;
    }

VOID RF_GENERATOR::set_next_to_mode ( RFMP_RANGE_MODE mode )
    {
    m_next_state.set_mode ( mode );
    }

/*-h- LWORD RF_GENERATOR::set_next_modulation_mode ( RFMP_MODULATION_TYPES mod_type, FLOAT depth, DOUBLE af_freq) 
 * 
 *       mod_type - The modulation type to append
 *       depth    - The AM depth in percent
 *       af_freq  - The AM internal af_freq
 *       coup     - The AM external ac/dc coupling
 *
 *  If the modulation type is not set to off, then append the modulation mode.
 */
LWORD RF_GENERATOR::set_next_modulation_mode ( RFMP_MODULATION_TYPES mod_type,
                                               FLOAT depth, DOUBLE af_freq,
                                               RFMP_AM_EXT_MODULATION_TYPE coup)
    {
    LWORD sts = STS_OK;
    RFMP_MODULATION_TYPES next_type = MOD_OFF;

    if ( MOD_OFF == mod_type )
        {
        m_next_state.set_modulation_mode ( mod_type, depth, af_freq, coup);
        }
    else
        {
        next_type = (RFMP_MODULATION_TYPES)(m_next_state.get_mod_type() | mod_type);
        
        if ( (AM_INTERNAL & next_type) && (AM_EXTERNAL & next_type) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_UNSUPPORTED_CONNECTION );
            }
        else m_next_state.set_modulation_mode ( next_type, depth, af_freq, coup);
        }
    return sts;
    }

VOID  RF_GENERATOR::set_next_level_freq ( FLOAT dbmval, DOUBLE frequency )  
    {
    m_next_state.set_level_freq ( dbmval, frequency );
    }

LWORD RF_GENERATOR::set_gen_to_next_phase_offset ( FLOAT *out_settle, BOOL force_gen_set ) 
    { 
    LWORD sts = STS_OK; 
    BOOL  eoi = TRUE;
    TEXT  gpibCmdBuf[TM_MAX_GPIB_CMD_LENGTH];
    BOOL  set_phase;

    if (FALSE == global_rf_gen_tab[m_gen_model].get_phase_settable()) return sts;

    set_phase  = ( m_next_state.get_phase_rad ()  != m_cur_state.get_phase_rad () );
    if ( force_gen_set || set_phase )
        {
        *out_settle = RFMP_GEN_SECONDS_TO_PHASE_SETTLE;
        sprintf ( gpibCmdBuf, ":SOUR:PHAS %.2f RAD", m_next_state.get_phase_rad() );

        // Send it
        sts = m_gpib->talk ( m_gpib_addr, gpibCmdBuf, eoi );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, gpibCmdBuf) );
        }
    return sts;
    }

VOID  RF_GENERATOR::set_next_pa_mode ( RFMP_PA_MODES pa_mode, RFMP_CLK_GEN_TYPE clk_gen )  
    {
    m_next_state.set_pa_mode ( pa_mode, clk_gen );
    }

LWORD RF_GENERATOR::set_gen_to_next_mode ( FLOAT *out_settle, BOOL force_gen_set ) 
    { 
    LWORD sts = STS_OK; 
    FLOAT level_offset = 0.0;
    TEXT  *mode_cmd = NULL;
    BOOL  eoi = TRUE;
    TEXT  gpibCmdBuf[TM_MAX_GPIB_CMD_LENGTH];
    BOOL  send_mode_cmd = FALSE;
    FLOAT level_to_set;

    // The 'out_settle' argument is always set at 0 because the modes settle
    // before the instrument comes back from the gpib command.
    *out_settle = 0.0;
    gpibCmdBuf[0] = '\0';

    // Figure out if we are going to do anything in this routine, or not
    if ( (m_cur_state.get_range_mode() != m_next_state.get_range_mode()) ||
         (TRUE == force_gen_set) )
        {
        send_mode_cmd = TRUE;
        }

    // If we are going to do something, do it here
    if ( send_mode_cmd )
        {
        switch ( m_next_state.get_range_mode() )
            {
            case RFMP_STANDARD_MODE:
                level_offset = 0.0; // dB
                mode_cmd = ";:SOUR:POW:ALC AUTO";
                break;
                   
            case RFMP_FAST_CW_ALC_ON :
                level_offset = 3.0; // dB
                mode_cmd = ";:SOUR:POW:ALC ON;:OUTP:AMOD FIX";
                break;

            case RFMP_FAST_CW_ALC_OFF :
                level_offset = 3.0; // dB
                mode_cmd = ";:SOUR:POW:ALC OFF;:OUTP:AMOD FIX";
                break;

            case RFMP_FAST_CW_IQ_ATT :
                level_offset = 3.0; // dB
                mode_cmd = ";:SOUR:POW:ALC OFF;:OUTP:AMOD ELEC";
                break;

            case RFMP_FAST_IQ_MOD :
                level_offset = 6.0; // dB
                mode_cmd = ";:SOUR:POW:ALC AUTO;:SOUR:DM:STAT ON;:OUTP:AMOD ELEC";  //?
                break;

            case RFMP_FAST_WB_AM :
                level_offset = 3.0; // dB
                mode_cmd = ";:SOUR:POW:ALC AUTO;:SOUR:AM:BBAN:STAT ON;:OUTP:AMOD ELEC";  //?
                break;

            default:
                sts = STS_BAD_STS;
                break;
            }
            

        // Send it!
        //     * turn off any previous modulation
        //     * set it to auto mode
        //     * set the new level
        //     * send the mode command
        //     * Send it off
        INT len = strlen ( gpibCmdBuf );
        // skip modulation for now

        // Add the auto mode string
        len = strlen ( gpibCmdBuf );
        sprintf(&gpibCmdBuf[ len ], ":OUTP:AMOD AUTO" );

        // Add the level string.  Protect from gen overrange.
        len = strlen ( gpibCmdBuf );
        level_to_set = m_next_state.get_level() - level_offset;
        if ( level_to_set > get_max_dbmlevel() ) level_to_set = get_max_dbmlevel(); 
        sprintf(&gpibCmdBuf[ len ], ";:SOUR:POW %.2f", level_to_set );

        // Add the mode command
        len = strlen ( gpibCmdBuf );
        sprintf(&gpibCmdBuf[ len ], "%s", mode_cmd );

        // Send it
        if ( STS_OK == sts )
            {
            sts = m_gpib->talk ( m_gpib_addr, gpibCmdBuf, eoi );
            DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, gpibCmdBuf) );
            }
        }
    return sts;
    }

LWORD RF_GENERATOR::set_gen_to_next_freq_level ( FLOAT *out_settle, BOOL force_gen_set ) 
    { 
    LWORD sts = STS_OK; 
    BOOL  eoi = TRUE;
    TEXT  gpibCmdBuf[TM_MAX_GPIB_CMD_LENGTH];
    BOOL  set_freq, set_level;

    *out_settle = 0.0;
    gpibCmdBuf[0] = '\0';

    set_freq  = ( m_next_state.get_frequency () != m_cur_state.get_frequency () );
    set_level = ( m_next_state.get_level ()     != m_cur_state.get_level ()     );
    
    if ( force_gen_set || ( set_freq && set_level ) )
        {
        if ( RFMP_STANDARD_MODE == m_cur_state.get_range_mode() )
            {
            *out_settle = RFMP_GEN_SECONDS_TO_STD_LVL_FREQ_SETTLE;
            }
        else *out_settle = RFMP_GEN_SECONDS_TO_FAST_LVL_FREQ_SETTLE;

        sprintf ( gpibCmdBuf, "SOUR:FREQ %.1f;:SOUR:POW %.2f",
                  m_next_state.get_frequency (),
                  m_next_state.get_level () );

        // Send it
        sts = m_gpib->talk ( m_gpib_addr, gpibCmdBuf, eoi );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, gpibCmdBuf) );
        }
    else if ( set_freq )
        {
        if ( RFMP_STANDARD_MODE == m_cur_state.get_range_mode() )
            {
            *out_settle = RFMP_GEN_SECONDS_TO_STD_FREQ_SETTLE;
            }
        else *out_settle = RFMP_GEN_SECONDS_TO_FAST_FREQ_SETTLE;

        sprintf ( gpibCmdBuf, "SOUR:FREQ %.1f", m_next_state.get_frequency () );

        // Send it
        sts = m_gpib->talk ( m_gpib_addr, gpibCmdBuf, eoi );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, gpibCmdBuf) );
        }
    else if  ( set_level )
        {
        if ( RFMP_STANDARD_MODE == m_cur_state.get_range_mode() )
            {
            *out_settle = RFMP_GEN_SECONDS_TO_STD_LVL_SETTLE;
            }
        else *out_settle = RFMP_GEN_SECONDS_TO_FAST_LVL_SETTLE;

        sprintf ( gpibCmdBuf, "SOUR:POW %.2f", m_next_state.get_level () );

        // Send it
        sts = m_gpib->talk ( m_gpib_addr, gpibCmdBuf, eoi );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, gpibCmdBuf) );
        }
    else
        {
        eoi = TRUE;  // shut up compiler
        }
    
    return sts; 
    }

LWORD RF_GENERATOR::set_gen_to_next_modulation_mode (FLOAT *out_settle, BOOL force_gen_set)
    {
    LWORD sts= STS_OK;
    BOOL  end = TRUE;
    TEXT str[TM_MAX_GPIB_CMD_LENGTH];
    RFMP_MODULATION_TYPES next_type;
    TEXT *am_coup_str;
    
    *out_settle = 0.0;
    
    // If nothing changes, do not bother
    if ( (m_next_state.get_mod_type() == m_cur_state.get_mod_type()) &&
         (m_next_state.get_af_freq()  == m_cur_state.get_af_freq())  &&
         (m_next_state.get_depth()    == m_cur_state.get_depth())    &&
         (m_next_state.get_am_coup()  == m_cur_state.get_am_coup())    )
         {
         if ( FALSE == force_gen_set ) return sts;
         }

    *out_settle = RFMP_GEN_SECONDS_TO_MOD_MODE_SETTLE;
    next_type = m_next_state.get_mod_type() ;
    
    if ( MOD_OFF == next_type )
        {
        sprintf (str,":SOUR:AM:STAT OFF;:SOUR:DM:IQ:STAT OFF;:SOUR:PULM:STAT OFF");
        sts = m_gpib->talk(m_gpib_addr, str, end);
        }
    else if ( (AM_INTERNAL & next_type) && (AM_EXTERNAL & next_type) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_UNSUPPORTED_CONNECTION );
        }
    else
        {
        if ( AM_INTERNAL & next_type )
            {
            //Check depth and af_freq against limits
            if ( (m_next_state.get_depth() < RFMP_MOD_DEPTH_MIN) ||
                 (m_next_state.get_depth() > RFMP_MOD_DEPTH_MAX) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_DEPTH_OUT_OF_RANGE  );  
                return sts;
                }
            else if  ( (m_next_state.get_af_freq() < RFMP_MOD_FREQ_MIN) ||
                       (m_next_state.get_af_freq() > RFMP_MOD_FREQ_MAX) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_FREQ_OUT_OF_RANGE );
                return sts;
                }
            else
                {
                sprintf (str,
                        ":SOUR:AM:STAT ON;:SOUR:AM:SOUR INT;:SOUR:AM %.1f;:SOUR:AM:INT:FREQ %.2f",
                        m_next_state.get_depth(), m_next_state.get_af_freq() );
                sts = m_gpib->talk(m_gpib_addr, str, end);
                if ( STS_OK != sts ) return sts;
                }
            }
        if (AM_EXTERNAL  & next_type )
            {
            if ( (m_next_state.get_depth() < RFMP_MOD_DEPTH_MIN) ||
                 (m_next_state.get_depth() > RFMP_MOD_DEPTH_MAX) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_DEPTH_OUT_OF_RANGE );
                return sts;
                }
            else
                {
                if ( RFMP_AM_EXT_AC == m_next_state.get_am_coup() )  am_coup_str = "AC";
                else                                                am_coup_str = "DC";
                    
                sprintf (str,":SOUR:AM:STAT ON;:SOUR:AM:SOUR EXT;:SOUR:AM:DEPT %.1fPCT;:SOUR:AM:EXT:COUP %s",
                        m_next_state.get_depth(), am_coup_str );
                sts = m_gpib->talk(m_gpib_addr, str, end);
                if ( STS_OK != sts ) return sts;
                }
            }
        if ( IQ_MOD  & next_type )
            {
            sprintf (str,":SOUR:DM:IQ:STAT ON;:SOUR:POW:ALC:SEAR OFF");
            sts = m_gpib->talk(m_gpib_addr, str, end);
            if ( STS_OK != sts ) return sts;
            }
        if ( PULSE_MOD & next_type )
            {
            sprintf (str,":SOUR:PULM:STAT ON");
            sts = m_gpib->talk(m_gpib_addr, str, end);
            if ( STS_OK != sts ) return sts;
            }
        }
    return sts; 
    }

LWORD RF_GENERATOR::set_next_phase_rad(WORD port, FLOAT phase_rad, BOOL fault_on_err)
    {
    LWORD sts = STS_OK;
    LWORD err_type;
    SHORT_GEN_TYPE   lcl_gen_type;
    
    if (TRUE == global_rf_gen_tab[m_gen_model].get_phase_settable())
        {
        m_next_state.set_phase_rad ( phase_rad );
        }
    else if (TRUE == fault_on_err)
        {
        gen_type_to_short_type((RFMP_GEN_TYPE)m_gen_type, port, &lcl_gen_type);
        if (TYPE_RF_GEN == lcl_gen_type)  err_type = RFMP_RF_GEN_CANT_CONTROL_PHASE;
        else                              err_type = RFMP_AUX_GEN_CANT_CONTROL_PHASE;
        sts_fail ( &sts, __FILE__, __LINE__,  err_type );
        }
    return sts;
    }

LWORD RF_GENERATOR::set_next_modulation_input ( RFMP_MODULATION_INPUTS mod_input )
    {
    LWORD sts=STS_OK;
    //Status dislay info only.
    m_next_state.set_modulation_input(mod_input);
    
    return sts;
    }

LWORD RF_GENERATOR::set_gen_to_next_modulation_power ( FLOAT *out_settle, BOOL force_gen_set )
    {
    LWORD sts=STS_OK;
    BOOL  end = TRUE;
    TEXT str[TM_MAX_GPIB_CMD_LENGTH];

    *out_settle = 0.0;
    
    // If nothing changes, do not bother
    if ( ( m_next_state.get_state()     == m_cur_state.get_state()     ) &&
         ( m_next_state.get_mod_power() == m_cur_state.get_mod_power() ) )
         {
         if ( FALSE == force_gen_set ) return sts;
         }
        
    *out_settle = RFMP_GEN_SECONDS_TO_MOD_PWR_SETTLE;
    switch (m_next_state.get_state() )     
        {
        case OFF_STATE:
            sprintf (str,":SOUR:DM:IQ:PRAM OFF");
            sts = m_gpib->talk(m_gpib_addr, str, end);
            break;
        case ON_STATE:
            sprintf (str,":SOUR:DM:IQ:PRAM AEXT");
            sts = m_gpib->talk(m_gpib_addr, str, end);
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, STS_BAD_STS  );
        }
    
    return sts;
    }

LWORD RF_GENERATOR::set_gen_to_next_pa_mode (FLOAT *out_settle, BOOL force_gen_set)
    {
    LWORD             sts = STS_OK;
    RFMP_PA_MODES     next_mode;
    RFMP_CLK_GEN_TYPE clk_gen;
    
    *out_settle = 0.0;
    
    // If nothing changes, do not bother
    if ( (get_next_pa_mode() == get_pa_mode()) )
         {
         if ( FALSE == force_gen_set ) return sts;
         }

    *out_settle = RFMP_GEN_SECONDS_TO_PA_MODE_SETTLE;
    next_mode = get_next_pa_mode() ;
    clk_gen = m_next_state.get_clk_gen();
    
    if ( (PA_ON == next_mode) || (PA_STANDBY == next_mode) )
        {
        rfmp_tm->ltx_only_reg_write( RFMP_PM_CLK_REGS, 0x4C, next_mode == PA_ON ? PA_ENABLE(clk_gen) : 0x0000,
                                     PA_ENABLE(clk_gen));
        }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PA_UNSUPPORTED_MODE );
        }
    
    return sts; 
    }


#define MAX_GEN_SET_RTNS  6
/*-h- LWORD RF_GENERATOR::set_gen_to_next ( FLOAT *out_settle, BOOL force_gen_set ) 
 * 
 *       *out_settle   - The largest settle time possible
 *       force_gen_set - If the generator should set the level if it is already there
 *
 *  This routine sets the generator to the next state and returns
 *  the time to settle in a pointer.  The settle time is defined as
 *  the time you have to wait after the mode is set in order to have
 *  a stable environment.  This is determined through trials and errors.
 *  Different mode settings are assumed to be independent of each other.
 */
LWORD RF_GENERATOR::set_gen_to_next ( FLOAT *out_settle, BOOL force_gen_set ) 
    { 
    LWORD sts = STS_OK;
    FLOAT settle_time[MAX_GEN_SET_RTNS] ;
    RFMP_TIME_TYPE this_time[MAX_GEN_SET_RTNS];
    FLOAT effective_settle;
    FLOAT junk;
    WORD  i;

    for ( i=0; i<MAX_GEN_SET_RTNS; i++ ) settle_time[i] = 0.0;
    
    // Make sure the next state is within the limits.
    sts = check_limits ( m_next_state );
    if (STS_OK != sts)
        {
        m_next_state.copy ( m_cur_state );
        return sts;
        }
    
    // Start setting the hardware
    sts = set_gen_to_next_mode ( &settle_time[0], force_gen_set );
    this_time[0] = rfmp_get_current_time();
    
    if ( STS_OK == sts ) sts = set_gen_to_next_freq_level ( &settle_time[1], force_gen_set );
    this_time[1] = rfmp_get_current_time();

    if ( STS_OK == sts ) sts = set_gen_to_next_phase_offset ( &settle_time[2], force_gen_set );
    this_time[2] = rfmp_get_current_time();

    if ( STS_OK == sts ) sts = set_gen_to_next_modulation_mode (&settle_time[3], force_gen_set);
    this_time[3] = rfmp_get_current_time();

    if ( STS_OK == sts ) sts = set_gen_to_next_modulation_power (&settle_time[4], force_gen_set);
    this_time[4] = rfmp_get_current_time();

    if ( STS_OK == sts ) sts = set_gen_to_next_pa_mode (&settle_time[5], force_gen_set);
    this_time[5] = rfmp_get_current_time();

    // Shadow the settings to the current state
    if (STS_OK == sts)
        {
        m_cur_state.copy ( m_next_state );

        // Subtract the time elapsed from the settle time stated, and
        // see which one is the highest.
        *out_settle = 0.0;
        for ( i=0; i<MAX_GEN_SET_RTNS; i++ )
            {
            effective_settle = settle_time[i] - rfmp_get_time_elapsed ( this_time[i] );
            if ( effective_settle > *out_settle ) *out_settle = effective_settle;
            }
        }
    else  // restore the previous state
        {
        m_next_state.copy ( m_cur_state );
        set_gen_to_next_mode ( &junk, YES );
        set_gen_to_next_phase_offset( &junk, YES );
        set_gen_to_next_freq_level ( &junk, YES );
        set_gen_to_next_modulation_mode ( &junk, YES );
        set_gen_to_next_modulation_power( &junk, YES );
        set_gen_to_next_pa_mode ( &junk, YES );
       }

    return sts;
    }


/*-h- DOUBLE RF_GENERATOR::sts_pg_get_frequency ( BOOL *is_valid )
 * A special function that checks both the shadow and the hardware for
 * the current status.  If they disagree, then set is_valid to FALSE
 *
 * Setting Type      Command String       Query string to try  Value Set      Response
 * ------------      --------------       -------------------  ---------      --------
 * Frequency         :SOUR:FREQ           :SOUR:FREQ?          0.1 + 200MHz   200000000.1
 */
DOUBLE RF_GENERATOR::sts_pg_get_frequency  ( BOOL *is_valid )
    {
    LWORD sts = STS_OK;
    TEXT  *cmd_str = ":SOUR:FREQ?";
    TEXT  buf[TM_MAX_GPIB_CMD_LENGTH+1];
    WORD  eoi = 1;
    WORD  tryit;
    WORD  num_tries = 10;
    DOUBLE shadow_freq;
    DOUBLE actual_freq;
    DOUBLE margin = 0.1;

    // Set up is_valid so that it can be set to true if the gen and shadow agree
    if (*is_valid == FALSE) return 0;
    else *is_valid = FALSE;

    shadow_freq = get_frequency();
    
    buf[0] = '\0';
    for ( tryit = 0; tryit < num_tries; tryit++ )
        {
        // Get the id string.  We put in the waits because we can read back
        // too fast to get the results.
        if ( STS_OK == sts ) sts = m_gpib->talk ( m_gpib_addr, cmd_str, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

        if ( STS_OK == sts ) sts = m_gpib->ltx_only_listen ( m_gpib_addr, buf,
                                                             TM_MAX_GPIB_CMD_LENGTH, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd_str) );
        if (STS_OK != sts) break;

        buf[TM_MAX_GPIB_CMD_LENGTH] = '\0';
#ifdef SIM
        sprintf(buf,"%f",shadow_freq);
#endif // SIM
        sscanf(buf,"%lf",&actual_freq);

        if (RFMP_IS_WITHIN_MARGIN(actual_freq, shadow_freq, margin))
            {
            *is_valid = TRUE;
            break;
            }
        }

    return shadow_freq;
    }

/*-h- FLOAT RF_GENERATOR::sts_pg_get_level ( BOOL *is_valid )
 * A special function that checks both the shadow and the hardware for
 * the current status.  If they disagree, then set is_valid to FALSE
 *
 * Setting Type      Command String       Query string to try  Value Set      Response
 * ------------      --------------       -------------------  ---------      --------
 * Level(dBm)        :SOUR:POW            :SOUR:POW?           -20.1          -20.10
 */
FLOAT  RF_GENERATOR::sts_pg_get_level      ( BOOL *is_valid )
    {
    LWORD sts = STS_OK;
    TEXT  *cmd_str = ":SOUR:POW?";
    TEXT  buf[TM_MAX_GPIB_CMD_LENGTH+1];
    WORD  eoi = 1;
    WORD  tryit;
    WORD  num_tries = 10;
    float shadow_lvl;
    float actual_lvl;
    float margin = 0.1;

    // Set up is_valid so that it can be set to true if the gen and shadow agree
    if (*is_valid == FALSE) return 0;
    else *is_valid = FALSE;

    shadow_lvl = get_level();

    buf[0] = '\0';
    for ( tryit = 0; tryit < num_tries; tryit++ )
        {
        // Get the id string.  We put in the waits because we can read back
        // too fast to get the results.
        if ( STS_OK == sts ) sts = m_gpib->talk ( m_gpib_addr, cmd_str, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

        if ( STS_OK == sts ) sts = m_gpib->ltx_only_listen ( m_gpib_addr, buf,
                                                             TM_MAX_GPIB_CMD_LENGTH, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd_str) );
        if (STS_OK != sts) break;

        buf[TM_MAX_GPIB_CMD_LENGTH] = '\0';
#ifdef SIM
        sprintf(buf,"%f",shadow_lvl);
#endif // SIM
        sscanf(buf,"%f",&actual_lvl);
        
        if (RFMP_IS_WITHIN_MARGIN(actual_lvl, shadow_lvl, margin))
            {
            *is_valid = TRUE;
            break;
            }
        
        }
    
    return shadow_lvl;
    }
 

FLOAT RF_GENERATOR::get_max_dbmlevel ( VOID )
    {
    return ( global_rf_gen_tab[m_gen_model].get_max_gen_level() );
    }

FLOAT RF_GENERATOR::get_min_dbmlevel ( VOID )
    {
    return ( global_rf_gen_tab[m_gen_model].get_min_gen_level() );
    }

DOUBLE RF_GENERATOR::get_max_freq ( VOID )
    {
    return ( global_rf_gen_tab[m_gen_model].get_max_freq() );
    }
    
DOUBLE RF_GENERATOR::get_min_freq ( VOID )
    {
    return ( global_rf_gen_tab[m_gen_model].get_min_freq() );
    }
    
LWORD RF_GENERATOR::dump ( VOID )
    {
    LWORD sts = STS_OK ;
    WORD hd_idx;
    
    RFMP_BASE_OBJECT::dump();
    fprintf ( global_ostream, "The Current state is:\n" )     ; m_cur_state.dump();
    fprintf ( global_ostream, "The Next state is:\n" )        ; m_next_state.dump();

    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        fprintf ( global_ostream, "The Head %d saved state is:\n", hd_idx+1 );
        m_save_state[hd_idx].dump();
        }
    
    fprintf ( global_ostream, "The gpib bus pointer is: %lx\n", (LWORD)m_gpib );
    fprintf ( global_ostream, "This device is on gpib address %d\n", m_gpib_addr );
    return sts;
    }

// Generic talk to gen.  We can not check this statement since
// it might be followed by a generic listen.
LWORD RF_GENERATOR::rf_gen_gpib_talk ( TEXT *cmd, WORD eoi )
    {
    LWORD sts = STS_OK ;
    sts = m_gpib->talk ( m_gpib_addr, cmd, eoi );
    return sts;
    }

LWORD RF_GENERATOR::set_to_internal_10mhz_ref ( VOID )
    {
    LWORD sts = STS_OK ;
    TEXT *cmd = "SOUR:ROSC:SOUR INT";
    WORD eoi = 1;

    sts = m_gpib->talk ( m_gpib_addr, cmd, eoi );
    rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_BLANK );
    DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd) );
    
    return sts;
    }

LWORD RF_GENERATOR::set_to_external_10mhz_ref ( VOID )
    {
    LWORD sts = STS_OK ;
    TEXT *cmd = "SOUR:ROSC:SOUR EXT";
    WORD eoi = 1;

    sts = m_gpib->talk ( m_gpib_addr, cmd, eoi );
    rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_BLANK );
    DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd) );

    return sts;
    }

LWORD RF_GENERATOR::check_for_gen_error (  TEXT *fname, LWORD line, TEXT *previous_cmd )
    {
    LWORD sts = STS_OK ;
    TEXT  buf[TM_MAX_GPIB_CMD_LENGTH+1];
    TEXT  *cmd = "SYST:SERR?";  // Query for system errors
    WORD  eoi  = 1;
    TEXT  *no_err = "No error";

    // Wait to make sure the coast is clear
    rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

    // Get the error string.  We put in the waits because we can read back
    // too fast to get the results.
    if ( STS_OK == sts ) sts = m_gpib->talk ( m_gpib_addr, cmd, eoi );
    rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

    if ( STS_OK == sts ) sts = m_gpib->ltx_only_listen ( m_gpib_addr, buf,
                                                         TM_MAX_GPIB_CMD_LENGTH, eoi );
    rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

#ifdef SIM
    // Copy the no error string into the buffer
    strcpy ( buf, no_err );
#endif // SIM
    
    buf[TM_MAX_GPIB_CMD_LENGTH] = '\0';

    // If the no-error string is not in the buffer, then print the error
    if ( NULL == strstr( buf, no_err ) )
        {
        // Not sure if printf can handle the quotes in the string
        printf ( "Generator Failure, gen class %d type %d, on command %s\n Gen status is: ",
                 m_gen_class, m_gen_type, previous_cmd );
        for ( WORD i=0; i<strlen(buf); i++ ) putchar ( buf[i] );
        putchar('\n');
        sts_fail ( &sts, fname, line, RFMP_GENERATOR_STATUS_ERROR );
        }
    
    return sts;
    }

LWORD RF_GENERATOR::init_hw       ( VOID )
    {
    LWORD sts  = STS_OK ;
    TEXT *cmd  = "SYST:PRES";    // Reset.
    TEXT *cmd2 = ":SOUR:POW:ALC:SEAR OFF";  // Set ALC OFF mode to table
    WORD eoi   = 1;
    FLOAT junk;

    if (m_gen_model != RF_GEN_ABSENT)
        {
        /* send the generator a reset command and wait to clear */
        sts = m_gpib->talk ( m_gpib_addr, cmd, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_BLANK );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd) );
        
        /* Put the alc off mode to table */
        sts = m_gpib->talk ( m_gpib_addr, cmd2, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_BLANK );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, cmd) );
        
        // Put in a known state.  Offset each gen by one more than the next for id
        m_next_state.clear();
        m_next_state.set_frequency(m_next_state.get_frequency() - (DOUBLE)m_gen_type); //Negative offset for debug purpose Using sme03 (dlr)
        if ( STS_OK == sts )   sts = set_gen_to_next ( &junk, TRUE );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_BLANK );
        }
    return sts;
    }

LWORD RF_GENERATOR::activate      ( FLOAT *out_settle, WORD head )
    {
    LWORD sts = STS_OK ;

    *out_settle  = 0.0;
    if (m_gen_model != RF_GEN_ABSENT)
        {
        m_next_state.copy ( m_save_state[head-1] );
        sts = set_gen_to_next (out_settle, FALSE);
        }
    return sts;
    }

LWORD RF_GENERATOR::deactivate    ( WORD head )
    {
    LWORD sts = STS_OK ;
    m_save_state[head-1].copy ( m_cur_state );
    return sts;
    }

LWORD RF_GENERATOR::check_limits ( RF_GENERATOR_STATE &st )
    {
    LWORD sts;
    DOUBLE freq_margin = 0.01;  // In Hz
    FLOAT  lev_margin  = 0.01;  // In dB

    if ( st.get_frequency() <
         (global_rf_gen_tab[m_gen_model].get_min_freq() - freq_margin) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_FREQ_TOO_LOW_FOR_GEN  );
        }
    else if ( st.get_frequency() >
              (global_rf_gen_tab[m_gen_model].get_max_freq() + freq_margin) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_FREQ_TOO_HIGH_FOR_GEN  );
        }
    else if ( st.get_level() <
              (global_rf_gen_tab[m_gen_model].get_min_gen_level() - lev_margin) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LEVEL_TOO_LOW_FOR_GEN  );
        }
    else if ( st.get_level() >
              (global_rf_gen_tab[m_gen_model].get_max_gen_level() + lev_margin) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LEVEL_TOO_HIGH_FOR_GEN  );
        }
    else sts = STS_OK;

    return sts;
    }



/*-h- LWORD RF_GENERATOR::get_generator_model( RF_GEN_MODEL *model, LWORD *snum ) 
 * 
 *       *model - The model type of gen
 *       *snum  - The serial number of the gen
 * Gets the model type and the serial number using the ID string of the gen.
 */
LWORD RF_GENERATOR::get_generator_model( RF_GEN_MODEL *model, LWORD *snum )
    {
    LWORD sts = STS_OK;
    TEXT  *id_str    = "*IDN?";
    TEXT  buf[TM_MAX_GPIB_CMD_LENGTH+1];
    WORD  eoi = 1;
    buf[0] = '\0';
    WORD   tryit;
    WORD   num_tries = 10;
    static WORD incr = 0;

    // This fails sometimes, probably due to a VX interrupt at the wrong time.
    // Loop over it until it works.
    *model = RF_GEN_ABSENT;
    *snum = 0;
    for ( tryit = 0; tryit < num_tries; tryit++ )
        {
        // Get the id string.  We put in the waits because we can read back
        // too fast to get the results.
        if ( STS_OK == sts ) sts = m_gpib->talk ( m_gpib_addr, id_str, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );

        if ( STS_OK == sts ) sts = m_gpib->ltx_only_listen ( m_gpib_addr, buf,
                                                             TM_MAX_GPIB_CMD_LENGTH, eoi );
        rfmp_internal_wait ( RFMP_GEN_SECONDS_TO_SETTLE );
        DEBUG_NF( if ( STS_OK != sts ) sts = check_for_gen_error(__FILE__, __LINE__, id_str) );

#ifdef SIM
        // Make sure we can do a variety of strings including a bad one
        if      ( 0 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SMIQ06,89907/056,3.50HXH" )   ;
        else if ( 1 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SMI06B,830619/0046,3.91 HX" ); // bad clk 2
        else if ( 2 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SMIQ06,899057,3.50HXH" )      ;
        else if ( 3 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SME06B,830619,3.91 HX" )     ;
        else if ( 4 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SMIQ06,822057,3.60HXH" )      ;
        else if ( 5 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SME06B,780619,3.92 HX" )     ;
        else if ( 6 == incr%7 ) strcpy ( buf, "Rohde&Schwarz,SMIQ06B,856439/0126,3.31 HX" );
        else return RFMP_SW_FAULT;
#endif // SIM

        if      ( TRUE == if_is_gen_get_serial ( buf, "SME03" , snum ) ) *model = RF_GEN_SME03;
        else if ( TRUE == if_is_gen_get_serial ( buf, "SME06" , snum ) ) *model = RF_GEN_SME06;
        else if ( TRUE == if_is_gen_get_serial ( buf, "SMIQ03", snum ) ) *model = RF_GEN_SMIQ;
        else if ( TRUE == if_is_gen_get_serial ( buf, "SMIQ06", snum ) ) *model = RF_GEN_SMIQ06;
        else if ( TRUE == if_is_gen_get_serial ( buf, "SMHU"  , snum ) ) *model = RF_GEN_SMHU;
        else
            {
            printf ( "No gen %d found on try %d.  String returned is :%s\n",
                     m_gen_type, (tryit+1), buf );
            }
        
        if ( *model != RF_GEN_ABSENT ) break;
        }

    incr++;
    return sts;
    }


/*-h- PRIVATE BOOL if_is_gen_get_serial ( TEXT *resp_string, TEXT *gen_str, LWORD *snum ) 
 * 
 *       *resp_string - The ID string collected from the gpib 
 *       *gen_str     - The string to match for identifying the generator
 *       *snum        - The serial number to return.
 *
 *  This function returns TRUE if the generator string is found.  If TRUE is
 *  returned, the serial number will be written into "snum".
 */
PRIVATE BOOL if_is_gen_get_serial ( TEXT *resp_string, TEXT *gen_str, LWORD *snum )
    {
    BOOL is_gen = FALSE;
    TEXT new_string[TM_MAX_GPIB_CMD_LENGTH];
    TEXT *snum_ptr     = NULL;
    
    *snum = 0;
    
    // Copy the response string into the new string.  Omit
    // any slashes.
    strncpy ( new_string, resp_string, TM_MAX_GPIB_CMD_LENGTH - 1 );
    new_string[TM_MAX_GPIB_CMD_LENGTH - 1] = '\0';
    
    // First figure out if this is the gen we want
    if ( strstr( resp_string, gen_str) )
        {
        is_gen = TRUE;
        DEBUG_(printf ( "Gen %s found\n", gen_str ) );
        
        char* l;
        // Now suck the serial number out of the gen string
        if ( strtok_r ( new_string, ",", &l ) )   // "Rohde&Schwarz,"
            {
            if ( strtok_r ( NULL, ",", &l ) )  // Gen id string
                {
                snum_ptr = strtok_r ( NULL, ",", &l ); // Serial number
                if ( snum_ptr ) *snum = (LWORD) strtoul ( snum_ptr, NULL, 10 );
                }
            }
        }
    return is_gen;
    }

