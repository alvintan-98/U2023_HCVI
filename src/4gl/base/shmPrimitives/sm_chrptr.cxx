/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: sm_strcpy.cxx

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <sm_chrptr.hxx>
#include <BaseSharedObject.hxx>
#include "4gl/base/shmptr/ShmSegmentManager.hxx"

sm_chrptr::
sm_chrptr(const sm_chrptr& other, const ev_ShmDebugInfo &debugInfo) : shmptr()
{
   if (other.dref() != NULL)
      strcpy(other.dref(), debugInfo);
}

sm_chrptr::
sm_chrptr(int sz, const ev_ShmDebugInfo &debugInfo) : shmptr(sz, debugInfo) 
{
  // Create a pointer to a shared
  // memory buffer of the needed size.
  if ( sz ) *(dref()) = '\0';
}
 
void sm_chrptr::strcpy(const char *p, const ev_ShmDebugInfo &debugInfo)
{
  strncpy(p, p ? strlen(p) : 0, debugInfo);
}

bool sm_chrptr::isPointingToNullChrptr( void )
{
   // I need this check due to dref() can be NULL
   return( tr_sp ? dref() == get_null_chrptr() : false );
}

char* sm_chrptr::get_null_chrptr()
{
   return( tr_sp ? ( char* )tr_sp->my_null_chrptr.dref() : NULL );
}

void sm_chrptr::free( void )
{
   if (IsNull()) return;

   if( isPointingToNullChrptr() )
      SetNull();
   else
      shmptr::free();
}

void sm_chrptr::strncpy(const char *p, int len, const ev_ShmDebugInfo &debugInfo)
{
   if(( p == NULL ) || ( p[0] == '\0' ))
   {
      // No buffer yet, but need to make sure there is empty string as the
      // original implementation
      if( get_size() < 1 ) ( *this ) = sm_chrptr( tr_sp->my_null_chrptr );
      // Dont do it twice if it is already pointing to null_chrptr
      else if( !isPointingToNullChrptr() )
      {
         free();
         ( *this ) = sm_chrptr( tr_sp->my_null_chrptr );
         
      }
	} else {
           // If the size is too small, need new buffer or
           // If pointing to null_chrptr, dont want to modify that address, so
           // need new buffer.
           if(( get_size() <= len ) || isPointingToNullChrptr() ) {
              free(); // Know whether to setnull, or really freeing.
		malloc(len + 1, debugInfo);
		}
		char *str = dref();
                if(str)
                  {
                    memmove( str, p, len );
                    str[len] = '\0';
                  }
	}
}
 
char* sm_chrptr::
operator()()
const
{
	return dref();
}

sm_chrptr::
operator char*()
const
{
	return dref();
}

const char* sm_chrptr::
GetString()
const
{
	return dref();
}

const char* sm_chrptr::
GetStringSafe()
const
{
	const char* ptr = dref();
	return ptr ? ptr : "";
}

sm_chrptr::
sm_chrptr(const char *p, const ev_ShmDebugInfo &debugInfo)
  : shmptr()
{
   strncpy( p, p ? strlen( p ) : 0, debugInfo );
}

sm_chrptr::~sm_chrptr( void )
{
   if(!IsNull() && (!BaseSegmentManager::IsValid() || isPointingToNullChrptr()))
       SetNull();
}


unsigned sm_chrptr::ComputeHashValue() const
{
  if (IsNull()) return 0;

  unsigned hashVal = 0;
  
  const char *str = GetString();
  int len = strlen(str);
  for (int i = 0; i < len; i++)
    hashVal += str[i];
  
  return hashVal;
}


bool sm_chrptr::MatchesHashKey(const sm_chrptr& key) const
{
  // For now anyway, I do not want to consider two nulls a match.
  // So if either is null, return false.
  if (IsNull() || key.IsNull()) return false;

  const char *myStr = GetString();
  const char *otherStr  = key.GetString();
  
  if (strcmp(myStr, otherStr) == 0) return true;
  
  return false;
}


void sm_chrptr::CopyHashKey(const sm_chrptr& key, const ev_ShmDebugInfo &debugInfo)
{
  strcpy(key, debugInfo);
}


void sm_chrptr::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "%s%s", BaseSharedObject::Indent(indent),
          IsNull() ? "NULL" : GetString());
}
