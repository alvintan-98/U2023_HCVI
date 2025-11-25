/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * File:   tmethod_bifs.h  
 * Author: Bob Gray
 * 
 *******************************************************************************
 */
#ifndef TMETHOD_BIFS_H 
#define TMETHOD_BIFS_H 


#ifdef _LTX_CXX
extern "C" 
{
#endif


extern   void alloc_ssid();    
extern   void alloc_system_ssid();    
extern   void dealloc_ssid();    
extern   void dealloc_system_ssid();    
extern   void set_ssids();

extern   void log_param_error();

#ifdef _LTX_CXX
    }
#endif

#endif

