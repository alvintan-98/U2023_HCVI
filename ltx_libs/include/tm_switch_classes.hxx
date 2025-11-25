//////////////////////////////////////////////////////////////////
//    ltx_switch_classes.hxx  -  Switch classes for TM-based switches
//  
//////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC

NAME
    N_POS_SWITCH, TWO_POLE_SWITCH, ON_OFF_SWITCH - Switch classes for ltx hardware

BASE CLASS
    N_POS_SWITCH    is the base class for TWO_POLE_SWITCH
    TWO_POLE_SWITCH is the base class for ON_OFF_SWITCH

DESCRIPTION
    N_POS_SWITCH     - A switch with N different positions
    TWO_POLE_SWITCH  - A switch with 2 different positions
    ON_OFF_SWITCH    - A switch with 2 different positions, one of which
                       corresponds to "on" and the other to "off"
    
    These classes define some basic switches for LTX TMs.  Switches are
    constructs which aid in manipulating registers and add clarity to the code
    which uses them.  These switch classes are built on top of the LWORD, WORD,
    and BYTE register classes.  Switches have the following capabilities:
        * Ability to store arbitrary configurations of bits to specify switch
          positions.
        * Ability to set the current position of the switch by setting the
          appropriate bits and writing to the register
        * Ability to set the next position of the switch by setting the
          appropriate bits and storing in the next position of the register.
        * Ability to query for the current or next positions of a switch.

     The TWO_POLE_SWITCH and ON_OFF_SWITCH classes are special cases of the
     N_POS_SWITCH.  They are simpler to use and manipulate.

METHODS
    N_POS_SWITCH
    ============
    N_POS_SWITCH ( VOID ) {}

        This constructor allows a declaration of the type without any
        initialization.
                
    N_POS_SWITCH ( BYTE ms_bit, BYTE ls_bit, LWORD map_elem,
                               LWORD *in_map, LTX_REGISTER *reg )

        Bits are assumed, for an N-bit register, to go from (N-1)
        to 0.  'ms_bit' and 'ls_bit' define the range of bits in the register
        which control the switch.


    ~N_POS_SWITCH ( VOID )

        Destructor

    LWORD         get_map_elem  ( VOID )   
    BYTE          get_shift_loc ( VOID )   
    BYTE          get_bits      ( VOID )       
    LWORD         get_reg_mask  ( VOID )   
    REG_DATA_TYPE get_type      ( VOID ) 

        Class access functions
    
    VOID switch_init ( BYTE ms_bit, BYTE ls_bit, LWORD map_elem,
                       LWORD *in_map, LTX_REGISTER *reg )

        Allows the LWORD, WORD, or BYTE register-based switch to be initialized
        in a body of code.  If this call is used on an already initialized
        switch, that info will be blown away.  Bits are assumed, for an N-bit
        register, to go from (N-1) to 0.  'ms_bit' and 'ls_bit' define the range
        of bits in the register which control the switch.

    BYTE get_current_position ( VOID )

        Returns the numerical pole number of the current position of the switch.
        The shadow value of the switch is used to maintain speed if the switch
        is not volatile.

    BYTE get_next_position    ( VOID )

        Returns the numerical pole number of the next position of the switch.

    VOID set_position         ( BYTE position )

        Sets the switch position in the hardware to the specified position.

    VOID set_next_position    ( BYTE position )

        Sets the next switch position to the specified position.

    VOID dump ( VOID )

        Prints out relevant fields in the switch.

    TWO_POLE_SWITCH
    ===============
    TWO_POLE_SWITCH ( VOID )

        This constructor allows a declaration of the type without any
        initialization.
                
    TWO_POLE_SWITCH ( BYTE shift, BOOL pole1_bit, LTX_REGISTER *reg )

        LWORD, WORD, or BYTE constructor which is initialized at the declaration.

    VOID switch_init ( BYTE shift, BOOL pole1_bit, LTX_REGISTER *reg )

        Allows the LWORD, WORD, or BYTE register-based switch to be initialized
        in a body of code.  If this call is used on an already initialized
        switch, that info will be blown away.

    VOID set_pole1 ( VOID )
    VOID set_pole2 ( VOID )

        These functions set the current position of the switch

    BOOL is_pole1 ( VOID )
    BOOL is_pole2 ( VOID )

        These functions check the current position of the switch

    VOID set_next_pole1 ( VOID )
    VOID set_next_pole2 ( VOID )

        These functions set the next position of the switch

    BOOL next_is_pole1 ( VOID )
    BOOL next_is_pole2 ( VOID )

        These functions check the next position of the switch

    VOID dump (VOID )

        Prints out the pertinent fields of the switch.

    ON_OFF_SWITCH
    =============
    ON_OFF_SWITCH ( VOID )

        This constructor allows a declaration of the type without any
        initialization.
                
    ON_OFF_SWITCH ( BYTE shift, BOOL on_bit, LTX_REGISTER *reg )
        
        LWORD, WORD, and BYTE constructors which are initialized at the declaration.

    VOID switch_init ( BYTE shift, BOOL on_bit, LTX_REGISTER *reg )

        Allows the LWORD, WORD, or BYTE register-based switch to be initialized
        in a body of code.  If this call is used on an already initialized
        switch, that info will be blown away.

    VOID on  ( VOID )    
    VOID off ( VOID )    

        Sets the current position to on or off

    BOOL is_on ( VOID )  
    BOOL is_off ( VOID ) 

        Checks the current position.

    VOID set_next_on ( VOID ) 
    VOID set_next_off ( VOID )

        Sets the next position to on or off

    BOOL next_is_on ( VOID )  
    BOOL next_is_off( VOID )  

        Checks the next position.

    VOID dump ( VOID )

        Prints out relevant fields in the switch.


EXAMPLES
    The following code fragment is a routine that invokes many of the above
    methods.

    VOID switch_tests ( VOID )
       { 
       LTX_LWORD_REGISTER reg ( WR_ACTIVE_STATIC, "Several Switches",
                                0x00000000, (LWORD *)0x00FF8000, 1000, NULL, wr_rtn );
    
       ON_OFF_SWITCH on_off1 ( 4, 1, &reg );
       ON_OFF_SWITCH on_off2;
       TWO_POLE_SWITCH twopole ( 6, 0, &reg );
       TWO_POLE_SWITCH twopole2;
     
       // This takes 4 bits (bits 11-8) to represent the largest number '0x9'
       // switch position        1    2    3    4    5    6    7    8
       LWORD switch_map [] =  { 0x0, 0x1, 0x2, 0x4, 0x8, 0x9, 0x6, 0x7 }; 
       N_POS_SWITCH n_pos ( 11, 8, 8, switch_map, &reg ); 
       N_POS_SWITCH n_pos2; 
    
       on_off2.switch_init ( 5, 1, &reg );
       twopole2.switch_init ( 7,  0, &reg );
       n_pos2.switch_init ( 15, 12, 8, switch_map, &reg );
       
       // Print the initial values of the switches
       printf ( "Register and Switch Dump - Before\n" );
       reg.wr_init_val();
       reg.dump();
       on_off1.dump();
       on_off2.dump();
       twopole.dump();
       twopole2.dump();
       n_pos.dump();
       n_pos2.dump();
       printf ( "End Dump\n" );
    
       // Mess with them
       on_off1.on();
       on_off2.off();
       twopole.set_next_position  ( 1 );
       twopole2.set_next_position ( 2 );
       n_pos.set_position ( 3 );
       n_pos2.set_position ( n_pos.get_current_position() + 2 );
    
       // Print the final values of the switches
       printf ( "Register and Switch Dump - After\n" );
       reg.dump();
       on_off1.dump();
       on_off2.dump();
       twopole.dump();
       twopole2.dump();
       n_pos.dump();
       n_pos2.dump();
       printf ( "End Dump\n" );
       }
       

REVISION HISTORY

    98-10-17   gjr     Created

#endif // CLASS_DOC

#ifndef LTX_SWITCH_CLASSES_HXX
#define LTX_SWITCH_CLASSES_HXX


#include <assert.h>
#include <string.h>
#include "ltx_std.h"
#include "include/values.h"
#include "include/tm_reg_classes.hxx"

// This class controls a switch with 1 input and N outputs, or vice versa.
//
// It relies on the following assumptions:
//     1) The switch position can only take on 1 value at
//        a time.
//     2) This position will be encoded by a contiguous set of
//        bits.  This map of positions to bits will be in the
//        form of an array which is of the form:
//            map[position-1] = bits
//     3) All positions of the switch are encoded in a single register.
//     4) Positions start at 1.
//
class N_POS_SWITCH
    {
    LWORD *m_map ;       // The map of bits to positions
    LWORD m_map_elem ;   // The number of map elements
    BYTE  m_shift_loc;   // The amount to left shift in the register to line up
                         //     the mask of bits to set.
    BYTE  m_bits;        // The number of bits in the mask
    LWORD m_reg_mask;    // The mask of bits which goes from m_shift_loc for
                         //     m_bits bits.  
                         //     Ex. m_bits = 4, m_shift_loc = 2, m_reg_mask = 111100 
    REG_DATA_TYPE m_type;// The type of the register (lword, word, byte)
    LTX_REGISTER  *m_reg;

    // Checks to make sure the position asked for is legal
    BOOL position_ok ( BYTE position )
        {
        BOOL status = FALSE;
        if ( ( position <= m_map_elem ) || ( position == 0 ) ) status = TRUE;
        return status;
        }

    // Gets the mask of bits which control the switch        
    LWORD get_switch_mask ( BYTE position )  
        {
        assert ( position_ok (position) );
        return ( m_map[position-1] << m_shift_loc );
        }

    // Returns the new register value after setting the new switch position
    LWORD get_new_reg_setting ( BYTE position, LWORD cur )  
        {
        return ( (cur & ~m_reg_mask) | get_switch_mask ( position ) );
        }

    // used by various constructors
    VOID construct_common ( BYTE ms_bit, BYTE ls_bit, LWORD elem, LWORD *in_map )
        {
        wipe_switch ( this );
        m_shift_loc = ls_bit;
        m_map_elem  = elem;
        m_bits      = 1 + (ms_bit - ls_bit);
        m_reg_mask  = ( 0xFFFFFFFF >> ( BITS (LWORD) - m_bits ) ) << m_shift_loc;
        m_map = (LWORD *) new LWORD [elem];
        assert ( NULL != m_map );
        memcpy ( m_map, in_map, elem * sizeof (LWORD) );
        }

    // used by various constructors/destructors
    VOID wipe_switch ( N_POS_SWITCH *sw )
        {
        assert ( NULL != sw );
        if ( NULL != sw->m_map ) delete [] sw->m_map;
        sw->m_map_elem = 0;
        sw->m_shift_loc = 0;
        sw->m_bits = 0;
        sw->m_reg_mask = 0;
        }
        
    // used by various constructors/destructors
    VOID copy_switch ( const N_POS_SWITCH &sw )
        {
        wipe_switch ( this );

        // Copies everything including the map table pointer, which is unwanted
        *this = sw;  

        // Allocate memory to 'this' map table and copy the passed-in table      
        if ( 0 != sw.m_map_elem )
            {
            m_map = (LWORD *) new LWORD [sw.m_map_elem];
            assert ( NULL != m_map );
            memcpy ( m_map, sw.m_map, sw.m_map_elem * sizeof (LWORD) );
            }
        }

    // The copy constructor and equals sign are illegal.
    // We don't want multiple copies of switches running around
    // operating off the same register address, unless they are 
    // explicitly constructed to do so.
    N_POS_SWITCH( const N_POS_SWITCH &);
    N_POS_SWITCH &operator= ( const N_POS_SWITCH &);

public:
    N_POS_SWITCH ( VOID ) { m_map = NULL; }

    // constructor        
    N_POS_SWITCH ( BYTE ms_bit, BYTE ls_bit, LWORD map_elem,
                               LWORD *in_map, LTX_REGISTER *reg )
        {
        m_map = NULL;
        switch_init ( ms_bit, ls_bit, map_elem, in_map, reg );
        }
        
    ~N_POS_SWITCH ( VOID )
        {
        wipe_switch ( this );
        }

    // Class access functions
    LWORD         get_map_elem  ( VOID ) { return m_map_elem;  }  
    BYTE          get_shift_loc ( VOID ) { return m_shift_loc; }  
    BYTE          get_bits      ( VOID ) { return m_bits     ; }      
    LWORD         get_reg_mask  ( VOID ) { return m_reg_mask ; }  
    REG_DATA_TYPE get_type      ( VOID ) { return m_type     ; }

    VOID switch_init ( BYTE ms_bit, BYTE ls_bit, LWORD map_elem,
                       LWORD *in_map, LTX_REGISTER *reg )
        {
        construct_common ( ms_bit, ls_bit, map_elem, in_map );
        m_reg = reg;
        LWORD size = reg->get_reg_size();
        switch ( size )
            {
            case sizeof ( LWORD ):
                m_type = TYP_LWORD_REG;
                assert ( BITS(LWORD) >= ( m_shift_loc + m_bits ) );
                break;

            case sizeof ( WORD ):
                m_type = TYP_WORD_REG;
                assert ( BITS(WORD) >= ( m_shift_loc + m_bits ) );
                break;

            case sizeof ( BYTE ):
                m_type = TYP_BYTE_REG;
                assert ( BITS(BYTE) >= ( m_shift_loc + m_bits ) );
                break;

            default:
                assert ( FALSE );
            }
        }

    BYTE get_current_position ( VOID )
        {
        LWORD cur_state_mask;
        LWORD mask;

        cur_state_mask = (LWORD) m_reg->cur_reg_value_lword() & m_reg_mask;

        // Look for the current state in the map of possible states
        for ( BYTE i = 1; i <= m_map_elem; i++ )
            {
            mask = get_switch_mask ( i );
            if ( cur_state_mask == mask ) return i;
            }

        // Can't find current position in map
        return 0;
        }
           
    BYTE get_next_position    ( VOID )
        {
        LWORD mask;
        for ( BYTE i = 1; i <= m_map_elem; i++ )
            {
            mask = get_switch_mask ( i );
            if ( ( m_reg->get_next_val_lword() & m_reg_mask ) == mask )  return i;
            }
        return 0;
        }

    VOID set_position         ( BYTE position )
        {
        assert ( position_ok (position) );

        m_reg->write_lword ( (LWORD) get_new_reg_setting (
                    position, m_reg->cur_reg_value_lword() ) );
        return;
        }  


    VOID set_next_position    ( BYTE position )
        {
        assert ( position_ok (position) );
        m_reg->prepare_lword ( (LWORD) get_new_reg_setting (
                    position, m_reg->get_next_val_lword() ) );
        return;
        }
        
    VOID dump ( VOID )
        {
        printf ( "\n%ld Pole Switch:\n", m_map_elem );
        printf ( "  The switch is currently set to pole %d\n",
                 get_current_position() );
        printf ( "  The switch next position is set to pole %d\n",
                 get_next_position() );
        printf ( "  Map Table is at address: %lx\n", (LWORD) m_map );
        printf ( "  Each entry controls %d bits in ", m_bits );
        printf ( "register %s ", m_reg->get_reg_name() );
        printf ( "shifted << by %d places\n", m_shift_loc );
        }
    };
      

// This class assumes that the switch is controlled by a single bit
// in a register.  There are 2 positions possible, position 1, or 
// position 2.  Position 1 is set to a 0 or 1 in the constructor.
// Position 2 is assumed to take on a bit value of 1 or 0 depending
// upon the bit denoting position 1.

const BYTE POLE1_POS = 1;  // defines the pole1 position of the switch
const BYTE POLE2_POS = 2;  // defines the pole2 position of the switch
class TWO_POLE_SWITCH : public N_POS_SWITCH
    {
private: 
    // The copy constructor and equals sign are illegal.
    // We don't want multiple copies of switches running around
    // operating off the same register address, unless they are 
    // explicitly constructed to do so.
    TWO_POLE_SWITCH ( const TWO_POLE_SWITCH &);
    TWO_POLE_SWITCH &operator= ( const TWO_POLE_SWITCH &);
public:
    TWO_POLE_SWITCH ( VOID ) :  N_POS_SWITCH () { };

    TWO_POLE_SWITCH ( BYTE shift, BOOL pole1_bit, LTX_REGISTER *reg )
        : N_POS_SWITCH ()
        {
        switch_init ( shift, pole1_bit, reg );
        }

    VOID switch_init ( BYTE shift, BOOL pole1_bit, LTX_REGISTER *reg )
        {
        LWORD logic_map [2];  
        BYTE  ls_bit = shift;
        BYTE  ms_bit = ls_bit;
        LWORD map_elem = 2;
        logic_map [0] = (LWORD)pole1_bit;
        logic_map [1] = (LWORD)(1-pole1_bit);

        assert ( ( pole1_bit == 0 ) || ( pole1_bit == 1 ) );

        N_POS_SWITCH::switch_init ( ms_bit, ls_bit, map_elem, logic_map, reg );
        }

    VOID set_pole1 ( VOID )      { set_position ( POLE1_POS ); }
    VOID set_pole2 ( VOID )      { set_position ( POLE2_POS ); }

    BOOL is_pole1 ( VOID )   { return ( POLE1_POS == get_current_position() ); }
    BOOL is_pole2 ( VOID )   { return ( POLE2_POS == get_current_position() ); }

    VOID set_next_pole1 ( VOID ) { set_next_position ( POLE1_POS ); }
    VOID set_next_pole2 ( VOID ) { set_next_position ( POLE2_POS ); }

    BOOL next_is_pole1 ( VOID )   { return ( POLE1_POS == get_next_position() ); }
    BOOL next_is_pole2 ( VOID )   { return ( POLE2_POS == get_next_position() ); }

    VOID dump (VOID )
        {
        N_POS_SWITCH::dump();
        }
    };


// This class is just a specialized 2-pole switch.  One may declare the bit 
// which determines the 'on' state to be 0 or 1 in the constructor.
class ON_OFF_SWITCH : public TWO_POLE_SWITCH
    {
private:
    // The copy constructor and equals sign are illegal.
    // We don't want multiple copies of switches running around
    // operating off the same register address, unless they are 
    // explicitly constructed to do so.
    ON_OFF_SWITCH ( const ON_OFF_SWITCH & );
    ON_OFF_SWITCH &operator=  ( const ON_OFF_SWITCH & );
public:
    ON_OFF_SWITCH ( VOID ) : TWO_POLE_SWITCH () {};

    ON_OFF_SWITCH ( BYTE shift, BOOL on_bit, LTX_REGISTER *reg )
        : TWO_POLE_SWITCH () 
        {
        switch_init (  shift, on_bit, reg );
        }
        
    VOID switch_init ( BYTE shift, BOOL on_bit, LTX_REGISTER *reg )
        {
        TWO_POLE_SWITCH::switch_init ( shift, on_bit, reg );
        }

    VOID on  ( VOID )      { set_pole1(); }
    VOID off ( VOID )      { set_pole2(); }
    BOOL is_on ( VOID )    { return is_pole1(); }
    BOOL is_off ( VOID )   { return is_pole2();  }

    VOID set_next_on ( VOID )  { set_next_pole1(); }
    VOID set_next_off ( VOID ) { set_next_pole2(); }
    BOOL next_is_on ( VOID )   { return next_is_pole1(); }
    BOOL next_is_off( VOID )   { return next_is_pole2(); }

    VOID dump ( VOID )
        {
        TWO_POLE_SWITCH::dump();
        printf ( "  This position corresponds to: %s\n", (is_on() ? "ON" :
                                                          "OFF") );
        }
    };
    
#endif // LTX_SWITCH_CLASSES_HXX



