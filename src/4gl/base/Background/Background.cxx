
#include "Background.hxx"
#include <EV_Buf.hxx>

const char* LEADING_QUOTE = "\\\"";
const char  DOUBLE_QUOTE  = '"';

Background::
Background() : 
	BaseSharedObject(), XYBuf(BASE_SHARED_SHMINFO), String()
{
}

Background::
Background(const Background &bg) :
	BaseSharedObject(), BGOType(bg.BGOType),
	String(bg.String, BASE_SHARED_SHMINFO),
	XYBuf(bg.XYBuf, BASE_SHARED_SHMINFO)
{
}

Background::
~Background()
{
	if (!String.IsNull())
		String.free();
}

void Background::
PutInt(int where, int val)
{
        tr_assert(where >= 0);

        XYBuf[where] = val;
}

void Background::
PutString( const char* str )
{
        tr_assert(str != NULL);
        String.strcpy(str, BASE_SHARED_SHMINFO);
}

int Background::
GetInt(int which)
{
        tr_assert(which >= 0);
        return XYBuf[which];
}

const char *Background::
GetString()
{
	return (char *)String;
}

//------------------------------------------------------------------------------
const char* Background::GetPrintString( void ) const
{
   const char* str = ( const char* )String;
   if( str == 0 ) return 0;

   const char* quote = strchr( str, DOUBLE_QUOTE );  // search for first quote
   if( quote == NULL ) return str;

   char buffer[ 2048 ] = "";
   const char* prev  = str;
   int         index = 0;

   while( quote )
   {
      while( prev != quote )  // fill the buffer upto the double quote
      {
         buffer[index] = *prev;
         prev++;
         index++;
      }

      strcat( buffer, LEADING_QUOTE );  // fill the extra \\ before double quote
      index = index + 2;
      prev = quote + 1;
      quote = strchr( prev, DOUBLE_QUOTE );
   }

   strcat( buffer, prev );
   return EV_Buffer::Submit( buffer );
} // Background::GetPrintString */

