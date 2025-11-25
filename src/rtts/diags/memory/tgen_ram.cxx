#include <stdio.h>
#include <memory_test_types.h>
#include "tpa.h"


extern void InsertDiagDatalog( int32 resource , int32 expect , int32 actual );

#ifndef SIMULATION
#define MAX_ADDRESS 65536
//#define MAX_ADDRESS 512
#endif
#ifdef SIMULATION
#define MAX_ADDRESS 16
#endif


// Function: tgen_zeros_ones fills and verifies the tgen ram with 0's
//           or 1's.

static int32 tgen_zeros_ones( int32 data , int32 instance )
{
   int32 r_flag = 0;
   int32 start_address = 0;
   data &= 0xf;
   //int32 read_error_flag;
   int32 read_data = 0;
    
   for ( ; start_address < MAX_ADDRESS ; start_address++ )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
   }

   for ( start_address = 0; start_address < MAX_ADDRESS; start_address++ )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
      int32 error_data = 0;
      if ( error_data = read_data ^ data )
      {
	 r_flag = 1;
	 InsertDiagDatalog( start_address , data , read_data );
      }
   }
   //instance = instance;
   //read_error_flag = read_error_flag;
   return r_flag;
}    


//  Function: tgen_checker, fills the tpat1 tgen ram with a checker or
//            inv_checker pattern and verifies it.

static int32 tgen_checker( int32 data , int32  )
{
   //int32 read_error_flag;
   int32 r_flag = 0;
   int32 start_address = 0;
   data &= 0xf;
   int32 inv_data = ~data;    
   inv_data &= 0xf;
   int32 read_data = 0;
   int32 count = 0;
     
   for (  count = 0; count < MAX_ADDRESS; count += 2 )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
   }
    
   start_address = 0;
    
   for ( count = 0; count < MAX_ADDRESS; count += 2 )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
      int32 error_data = 0;

      if ( error_data = read_data ^ data )
      {
	 r_flag = 1;
	 InsertDiagDatalog( start_address , data , read_data );
      }
      error_data = 0;

      if ( error_data = read_data ^ inv_data )
      {
	 r_flag = 1;
	 InsertDiagDatalog( start_address , inv_data , read_data );
      }

   }
   //read_error_flag = read_error_flag;
   return r_flag;
}    


// Function: tgen_primes fills and verifies the tgen ram with
//           the repeating prime pattern.

static int32 tgen_primes(  int32 instance )
{
   //int32 read_error_flag;
   int32 r_flag = 0;
   int32 start_address = 0;
   int32 data = 0;
   int32 read_data = 0;
        
   for ( ; start_address < MAX_ADDRESS ; start_address++ )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
      if ( data == 13 )
	 data = 0;
   }

   data = 0;
   for ( start_address = 0; start_address < MAX_ADDRESS ; start_address++ )
   {
      if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
      int32 error_data = 0;
      if ( error_data = read_data ^ data )
      {
	 r_flag = 1;
	 InsertDiagDatalog( start_address , data , read_data );
      }
      data++;	
      if ( data == 13 )
	 data = 0;
   }
   //instance = instance;
   //read_error_flag = read_error_flag;
   return r_flag;
}    


// Function: tgen_ram_diagnostic, is the entry point to the tpat1 tgen ram
//           diagnostic functions.
// 
// Usage: All of these functions are structured so that they will function as
//        TC code for debug purposes and as TPA Code for performance purposes.

int32 tgen_ram_diagnostic( int32 test_type, int32 instance )
{
   int32 r_value;
    
   switch( test_type ) {
      case ZEROS      : return tgen_zeros_ones( 0x0, instance );
      
      case ONES       : return tgen_zeros_ones( 0xffffffff, instance );

      case R_PRIMES   : return tgen_primes(  instance );

      case CHECKER    : return tgen_checker( 0xAAAAAAAA , instance );

      case INV_CHECKER: return tgen_checker( 0x55555555 , instance );

      // This is the all ONES TEST
      case ALL        : r_value = 0;

      for ( int32  t_num = ZEROS; t_num < ALL; t_num++ )
      {
	 if (ev_tpa_pause_flag != EVs_RUN_MODE) return 0;
                        
	 r_value |= tgen_ram_diagnostic( t_num, instance );
      }
                      
      return r_value;
   }
   return 0;  
}

