//-------------- simple string class ----------------
//-------------- BB 11/96----------------------------
// 04/04/01 RST Reimplement to use strdup instead of new because the
//              methodTool's widget is using free
//---------------------------------------------------
#include <string.h>
#include <stdlib.h>
#include "strBase.hxx"


strBase::strBase( const char *str )
   : ptr( 0 ), len( str ? strlen( str ) : 0 )
{
   if( str ) ptr = strdup( str );
}

strBase::strBase()
   :ptr(0), len(0)
{}

strBase::~strBase()
{
   if( ptr ) free( ptr );
}

strBase::strBase( strBase& obj )
   : ptr(0), len( obj.len )
{
   if( obj.ptr ) ptr = strdup( obj.ptr );
}

void
strBase::operator =( strBase& obj )
{
   if(this == &obj)
	return;
   if( ptr ) { free( ptr );  ptr = 0; }

   len = obj.len;
   if( len ) ptr = strdup( obj.ptr );
}

// 3/99 -BB make it safe to assign to itself
void
strBase::operator =( const char *str )
{
   // using Val's fix in 98281   
   // 97853 01/27/2006 MEM fix the stupid FlowTool from crashing on CCP
   
   if (str) // is there anything to copy?
   {
   	len = strlen( str );  					// collect str length
	char * temp = new char[len +1]; 	    // make a temp
	strcpy(temp, str);           			      // copy the offending string
	if (ptr) free(ptr);		                          // free original storage
	ptr = NULL;                                            // null it.
	if ( len ) ptr = strdup(temp);                    // it its not empty, dup a copy
	if (temp) delete [] temp;                          // clean up temp
	temp = NULL;                                        // and null it
   }
   else // we are clearing it, apparently
   {
   	if (ptr) free(ptr); // free original storage
	ptr = NULL; 	 // null it.
	len = 0;   // make sure that len is in agreement w/ ptr MEM
   }
}

strBase&
strBase::operator + ( char* s )
{	
   int l = ( s ? strlen(s) : 0 );
   char* p = new char[l + len + 1];
   memset( p, 0, l + len + 1 );
   if( s ) strcpy(p,s);
   if(ptr) strcat(p,ptr);
   char* z = ptr;
   ptr = strdup( p );
   if( z ) free( z );
   if( p ) delete[] p;
   len += l;

   return *this;
}

void
strBase::prepend( const char* s )
{
   int l = ( s ? strlen(s) : 0 );
   char* p = new char[l + len + 1];
   memset( p, 0, l + len + 1 );
   if( s ) strcpy(p,s);
   if(ptr) strcat(p,ptr);
   char* z = ptr;
   ptr = strdup( p );
   if( z ) free( z );
   if( p ) delete[] p;
   len += l;
}
