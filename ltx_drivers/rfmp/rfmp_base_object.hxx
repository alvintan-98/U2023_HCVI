/*
//////////////////////////////////////////////////////////////////
//    rfmp_base_object.hxx    Base Object class for TM registers
//
//////////////////////////////////////////////////////////////////
*/
#ifdef CLASS_DOC

NAME
    RFMP_BASE_OBJECT

BASE CLASS
    NONE

DESCRIPTION
    The RFMP base object acts as both a template for other classes, and as a
    virtual base class which handles certain trivial cases for all classes.

DATA TYPES
    NONE

METHODS
    CONSTRUCTOR RFMP_BASE_OBJECT ( VOID )
        Basic constructor

    virtual ~RFMP_BASE_OBJECT ( VOID )
        Virtual destructor called by C++

    virtual LWORD store_state   ( LWORD ss )      = 0;
        Stores the state ss on the object
        
    virtual LWORD restore_state ( LWORD ss )      = 0;
        Restores/loads the state ss on the object

    virtual LWORD activate ( WORD head )          = 0;
        Activates the object
    
    virtual LWORD deactivate ( WORD head )          = 0;
        Deactivates the object and leaves it in a safe state
    
    virtual LWORD init_hw ( VOID )          = 0;
       Initializes the hardware object
    
    virtual LWORD reinit ( WORD head )          = 0;
       Initializes the hardware/sw when test prog unloaded
    
    VOID init ( TEXT *name, LWORD ss, FILE *strm_ptr )
       Initializes the class with a name, stored state number, and an
       output stream pointer.
           
    TEXT *get_name ( VOID )
        Returns a pointer to the name of the object.

    LWORD get_num_st_states ( VOID )  { return m_num_st_states; }
        Returns the number of stored states.

    BOOL state_is_okay ( LWORD ss )

    VOID dump ( VOID )
        Prints pertinent data to stdout

REVISION HISTORY

    00-08-04    dlr      Created from rfp_base_object.hxx

#endif /* CLASS_DOC*/

#ifndef RFMP_BASE_OBJECT_HXX
#define RFMP_BASE_OBJECT_HXX


/*RJN#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
*/
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/rfmp.h"
#include "rfmp_local.hxx"

/*
// This class contains basic functionality and name serving
// capabilites.
*/
        
class RFMP_BASE_OBJECT
    {
private:
    TEXT        *m_obj_name;     /* Object name*/
    LWORD       m_num_st_states; /* Number of stored states*/

public:
    CONSTRUCTOR RFMP_BASE_OBJECT ( VOID )
        {
        m_obj_name = NULL;
        m_num_st_states = 0;
        }

    ~RFMP_BASE_OBJECT ( VOID ) 
        {
        m_num_st_states = 0; 
        if ( NULL != m_obj_name )  delete [] m_obj_name;
        }
        
#ifdef SOMEDAY_VIRTUAL_FUNCTIONS_WILL_NOT_SCREW_UP
    virtual LWORD store_state   ( LWORD ss )      = 0;
    virtual LWORD restore_state ( LWORD ss )      = 0;
    virtual LWORD activate      ( WORD head )          = 0;
    virtual LWORD deactivate    ( WORD head )          = 0;
    virtual LWORD init_hw       ( VOID )          = 0;
    virtual LWORD reinit        ( WORD head )          = 0;
#endif //SOMEDAY_VIRTUAL_FUNCTIONS_WILL_NOT_SCREW_UP
        
        /* Object initialization*/
    VOID init ( TEXT *name, LWORD ss )
        {
        LWORD str_len = strlen ( name );

        assert ( NULL != name );

        m_num_st_states = ss;

        m_obj_name = (TEXT *) new TEXT [str_len + 1];
        assert ( NULL != m_obj_name );
        strcpy( m_obj_name, name );
        }

        /* Access functions*/
    TEXT    *get_name( VOID )           { return m_obj_name; }
    LWORD   get_num_st_states ( VOID )  { return m_num_st_states; }

        /* Utilities*/
    VOID  dump( VOID )
        {
        fprintf ( global_ostream,  "\nOBJECT:\n" );
        fprintf ( global_ostream,  "Object name is %s\n", m_obj_name );
        fprintf ( global_ostream,  "Object has %ld stored states\n", m_num_st_states );
        }

    };


#endif /* RFMP_BASE_OBJECT_HXX*/



