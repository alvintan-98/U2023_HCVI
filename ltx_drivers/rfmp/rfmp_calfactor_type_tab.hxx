#ifdef CLASS_DOC
//////////////////////////////////////////////////////////////////
//    calfactor_type_tab.hxx  
//
//   00-08-15    dlr     Added 5'th RF gen
//
//////////////////////////////////////////////////////////////////
NAME
    CALFACTOR_TYPE_TAB

BASE CLASS
    NONE

DESCRIPTION
    This is a static table of all the calfactor types
    Care has been taken to make this table:
        1) Independent of the order of the calfactor types
        2) Importable by all subsystems which may use it.  This is
           done by keeping everything in a .hxx/inline

DATA TYPES

NOTE
    Create a single static/global instance of this class to prevent it from
    being recreated every time it is instantiated.

REVISION HISTORY

    00-08-04   dlr     Created from rfp_calfactor_type.hxx

#endif // CLASS_DOC

#ifndef CALFACTOR_TYPE_TAB_HXX
#define CALFACTOR_TYPE_TAB_HXX

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "rfmp_local.hxx"
#include "rfmp_util.hxx"
        
////////////////////////////////////////////////////////////////////////////
//          SECTION: Global Calfactor Info Tab data structs
////////////////////////////////////////////////////////////////////////////
class CAL_LOOKUP_PARAMS
    {
public:        
    WORD  path1        ;   // Path 1  
    WORD  path2        ;   // Path 2
    BYTE  port1        ;   // Port 1
    BYTE  port2        ;   // Port 2 
    BYTE  err_term     ;   // The error term
    BYTE  src_path_type;   // The type of source path
    BYTE  real_imag    ;   // Real or imaginary
    LWORD pad          ;   // Gives this a pad to truncate if needed.

    CAL_LOOKUP_PARAMS ( VOID )
        {
        path1 = 0;
        path2 = 0;
        port1 = 0;
        port2 = 0;
        err_term = 0;
        src_path_type = 0;
        real_imag     = 0;
        }

    // This hash function uses shifts to come up with a not
    // necessarily unique number before the mod operation.
    LWORD get_hash_bin ( LWORD num_hash_bins )
        {
        LWORD sum = 0;
        sum += ((LWORD)path1           << 0  );
        sum += ((LWORD)path2           << 4  );
        sum += ((LWORD)port1           << 8  );
        sum += ((LWORD)port2           << 12 );
        sum += ((LWORD)err_term        << 16 );
        sum += ((LWORD)src_path_type   << 20 );
        sum += ((LWORD)real_imag       << 24 ); 

        return ( sum % num_hash_bins);
        }
        
    BOOL is_match ( CAL_LOOKUP_PARAMS *param )
        {
        assert ( NULL != param );
        return ( ( port1            == param->port1            ) &&
                 ( path1            == param->path1            ) &&
                 ( port2            == param->port2            ) &&
                 ( path2            == param->path2            ) &&
                 ( err_term         == param->err_term         ) &&
                 ( src_path_type    == param->src_path_type    ) &&
                 ( real_imag        == param->real_imag        ) ) ;                                 
        }                                                      

    // Used to determine which params are out of range
    LWORD ck_max_params ( CAL_LOOKUP_PARAMS *param )
        {
        LWORD sts = STS_OK;
        assert ( NULL != param );

        // Ports are decremented since they range from 1 to 16
        if ( ((port1-1) <= param->port1) || ((port2-1) <= param->port2) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_PORT_DATA);
            }
        else if ( (path1 <= param->path1) || (path2 <= param->path2) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_ATTEN_PATH_SPECIFIED);
            }
        else if ( err_term <= param->err_term )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_ERROR_INDEX);
            }
        else if ( src_path_type <= param->src_path_type )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_SRC_PATH_TYPE);
            }
        else if ( real_imag <= param->real_imag )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REAL_IMAG_TYPE);
            }
        return sts;
        }

    VOID  set ( CAL_LOOKUP_PARAMS *param )
        {
        port1            = param->port1            ;
        path1            = param->path1            ;
        port2            = param->port2            ;
        path2            = param->path2            ;
        err_term         = param->err_term         ;
        src_path_type    = param->src_path_type    ;
        real_imag        = param->real_imag        ;
        }                                          
                                                   
    VOID  set ( BYTE in_port1 = 1, WORD in_path1 = 0,
                BYTE in_port2 = 1, WORD in_path2 = 0,
                BYTE in_err = 0  , BYTE in_src_typ = 0, BYTE in_re_im = 0)
        {
        port1         = in_port1    ;
        path1         = in_path1    ;
        port2         = in_port2    ;
        path2         = in_path2    ;
        err_term      = in_err      ;
        src_path_type = in_src_typ  ;
        real_imag     = in_re_im    ;
        }                           
                                    
    VOID dump ( VOID )
        {
        printf ( "port 1 = %d, path 1 = %d, port 2 = %d, path 2 = %d, err = %d, src_typ = %d, re_im = %d\n",
                  port1, path1, port2, path2, err_term, src_path_type, real_imag );
        }
    };

class CAL_INFO_ENTRY
    {
public:
    BOOL              m_is_optional ;   // Is this an optional calfactor?
    BOOL              m_use_flash   ;   // Does the cal type use flash memory?
    BOOL              m_use_nominals;   // Does the cal type use nominal data?
    BOOL              m_interp_ok   ;   // Is it okay to interpolate on this cal type?
    CAL_LOOKUP_PARAMS m_max         ;   // Max values for the lookup parameters

    // Default to the max number if not specified.  1 is the trivial entry
    VOID set ( BOOL optional, BOOL use_flash, BOOL use_nominals, BOOL interp_ok,
               BYTE ports, WORD paths = 1, BYTE ports_2 = 1, WORD paths_2 = 1,
               BYTE err_term = 1, BYTE src_path_type = 1, BYTE real_imag = 1)
        {
        m_is_optional  = optional    ;
        m_use_flash    = use_flash   ;
        m_use_nominals = use_nominals;
        m_interp_ok    = interp_ok   ;
        m_max.set( ports , paths , ports_2 , paths_2 , err_term, src_path_type, real_imag );
        }
    };

class CAL_INFO_TAB
    {
private:
    CAL_INFO_ENTRY m_caltab[NUM_RFMP_CALFACTOR_TABS];
public:
    BOOL  get_is_optional    ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_is_optional  ;}
    BOOL  get_use_flash      ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_use_flash    ;}
    BOOL  get_use_nominals   ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_use_nominals ;}
    BOOL  get_interp_ok      ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_interp_ok    ;}
    BYTE  get_port1          ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.port1    ;}
    WORD  get_path1          ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.path1    ;}
    BYTE  get_port2          ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.port2    ;}
    WORD  get_path2          ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.path2    ;}
    BYTE  get_err_term       ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.err_term ;}
    BYTE  get_src_path_type  ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.src_path_type ;}
    BYTE  get_real_imag      ( RFMP_CALFACTOR_TAB tab ) { return m_caltab[tab].m_max.real_imag     ;}
    CAL_LOOKUP_PARAMS *get_max_lparam ( RFMP_CALFACTOR_TAB tab )
        {
        return &m_caltab[tab].m_max ;
        }

    VOID init ( VOID )
        {
        ///////////////////////////                        
        // Scalar calfactors                               
        ///////////////////////////                        
        //                                      optional, flash, nom, interp,   max port1,      max spath , 
        //                                      ========  =====  ===  ======    ==============  ==========  
        m_caltab[RFMP_SRC_ONETONE          ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_RFP_SRC_PATHS         );
        m_caltab[RFMP_SRC_TWOTONE          ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_RFP_SRC_TWOTONE_PATHS );
        m_caltab[RFMP_MEAS_SUB             ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_MEAS_GAIN_SUBPATHS    );
        m_caltab[RFMP_IF_SUB               ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_IF_GAIN_SUBPATHS      );
        m_caltab[RFMP_NOISE_FIGURE_CAL     ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_RFP_MEASURE_PATHS     );
        m_caltab[RFMP_GAIN_BANDWIDTH       ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS,  NUM_RFP_MEASURE_PATHS     );

        // This calfactor is a little different in that it overloads a couple of fields with different
        // information.  The calfactor is still a power level delta, but instead of:
        //        calfactor = f(port, path, freq), this calfactor = f(gen, mode, output-level).
        // Thus, it is a delta on the output level since the output-level commanded is not always
        // what you get in all generator modes.  It is also frequency independent.
        m_caltab[RFMP_GEN_LEVEL_CAL        ].set (     NO,   YES, YES,    YES,   NUM_RFMP_GEN   ,  RFMP_NUM_RANGE_MODES       );

        //                                       optional, flash, nom, interp,   max port1,           max spath , 
        //                                       ========  =====  ===  ======    ==============       ==========  
        m_caltab[RFMP_QUAD_PORT_SRC_CAL    ].set (     NO,   YES, YES,    YES,   RFMP_MAX_QUAD_PORTS, NUM_RFMP_QUAD_DAC_VOLTS);
        m_caltab[RFMP_SCALAR_SPARE_1       ].set (     NO,   YES,  NO,    YES,                  ~0  ,     ~0    );
        m_caltab[RFMP_SCALAR_SPARE_2       ].set (     NO,   YES,  NO,    YES,                  ~0  ,     ~0    );
                                                           
        ///////////////////////////
        // Vector calfactors                               
        ///////////////////////////                 
        //                               opt, flash, nom, interp,  max port1,      max spath ,         max mports  ,   max meas rfpath        err  src_path_type        real/imag
        //                               ===  =====  ===  ======   ==============  ==========          ============    ==================     ===  =============        =========
        m_caltab[RFMP_ONEPORT_CAL   ].set( NO,  YES,  NO,     NO,  RFMP_MAX_PORTS,  RFP_MAX_SRC_PATHS,              1,  NUM_MEAS_GAIN_SUBPATHS, 3 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_TWOPORT_08_CAL].set( NO,  YES,  NO,     NO,  RFMP_MAX_PORTS,  RFP_MAX_SRC_PATHS,  RFMP_MAX_PORTS,  NUM_MEAS_GAIN_SUBPATHS, 8 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_TWOPORT_12_CAL].set( NO,  YES,  NO,     NO,  RFMP_MAX_PORTS,  RFP_MAX_SRC_PATHS,  RFMP_MAX_PORTS,  NUM_MEAS_GAIN_SUBPATHS, 12, NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_TWOPORT_16_CAL].set( NO,  YES,  NO,     NO,  RFMP_MAX_PORTS,  RFP_MAX_SRC_PATHS,  RFMP_MAX_PORTS,  NUM_MEAS_GAIN_SUBPATHS, 16, NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
                                               
        /////////////////////////////////////////
        // User Calfactors
        /////////////////////////////////////////
        //                                opt, flash, nom, interp, max port1,      max spath ,         max mports  ,   max meas rfpaths       err  src_path_type        real/imag
        //                                ===  =====  ===  ======  ==============  ==========          ============    ==================     ===  =============        =========
        m_caltab[RFMP_SRC_TO_DUT         ].set(YES, NO, NO, YES,   RFMP_MAX_PORTS, RFMP_SRC_TO_DUT_TWOTONE_INCR + NUM_RFMP_SRC_TWOTONE_PATHS );
        m_caltab[RFMP_DUT_TO_MEAS        ].set(YES, NO, NO, YES,   RFMP_MAX_PORTS, NUM_MEAS_GAIN_SUBPATHS                                  );
        m_caltab[RFMP_USER_ONEPORT       ].set(YES, NO, NO,  NO,   RFMP_MAX_PORTS, RFMP_MAX_SRC_PATHS,              1, NUM_MEAS_GAIN_SUBPATHS, 4 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_USER_TWOPORT_TO_DUT].set(YES, NO, NO,  NO,   RFMP_MAX_PORTS, RFMP_MAX_SRC_PATHS, RFMP_MAX_PORTS, NUM_MEAS_GAIN_SUBPATHS, 4 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_USER_TWOPORT_FR_DUT].set(YES, NO, NO,  NO,   RFMP_MAX_PORTS, RFMP_MAX_SRC_PATHS, RFMP_MAX_PORTS, NUM_MEAS_GAIN_SUBPATHS, 4 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);
        m_caltab[RFMP_USER_TWOPORT_THRU  ].set(YES, NO, NO,  NO,   RFMP_MAX_PORTS, RFMP_MAX_SRC_PATHS, RFMP_MAX_PORTS, NUM_MEAS_GAIN_SUBPATHS, 4 , NUM_RFMP_TONE_TYPES , NUM_RFMP_COMPLEX_NUM);

        /////////////////////////////////////////
        // Spares
        /////////////////////////////////////////
        //                                opt, flash, nom, interp,  max port1,      max spath ,         max mports  ,   max meas rfpaths       err  src_path_type        real/imag
        //                                ===  =====  ===  ======   ==============  ==========          ============    ==================     ===  =============        =========
        m_caltab[RFMP_VECTOR_SPARE_1     ].set(NO,YES, NO,  NO,            ~0,              ~0,                   ~0,                ~0,        ~0,          ~0,           ~0   );
        m_caltab[RFMP_VECTOR_SPARE_2     ].set(NO,YES, NO,  NO,            ~0,              ~0,                   ~0,                ~0,        ~0,          ~0,           ~0   );
    }
    
    LWORD check_params ( RFMP_CALFACTOR_TAB tab, CAL_LOOKUP_PARAMS *lparam )
        {
        LWORD sts = STS_OK;
        CAL_LOOKUP_PARAMS *max_lp;
        
        if ( NULL == lparam ) sts = RFMP_SW_FAULT;
        else
            {
            if ( tab >= NUM_RFMP_CALFACTOR_TABS ) sts = RFMP_SW_FAULT;
            else
                {
                max_lp = get_max_lparam ( tab );
                if ( NULL == max_lp )  sts = RFMP_SW_FAULT;
                else sts = max_lp->ck_max_params ( lparam );
                }
            }
        return sts;
        }

    };

// Create this static/global tab and were all set.
extern CAL_INFO_TAB global_cal_infotab;

#endif // CALFACTOR_TYPE_TAB_HXX








