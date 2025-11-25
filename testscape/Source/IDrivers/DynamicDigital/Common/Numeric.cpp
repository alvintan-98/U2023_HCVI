#include "StdAfx.h"
#include "string.h"
#include "Numeric.h"
#include "stdio.h"

int _errflag;
int _novalue;

/*-------------------------------------------------------------------
 *  STATIC:  strtof
 *  
 *  ABSTRACT:
 *  
 *     This function would convert string to double.
 *
 *  ARGUMENTS:
 *             char * source  - a string to convert
 *             int    power   - one of the following:
 *                              DOUBLE_POWER_NONE
 *                              DOUBLE_POWER_UNIT
 *                              DOUBLE_POWER_FLOAT
 *                              DOUBLE_POWER_ANY
 *             char * units   - units to be used for translation ("V", "Hz", etc.)
 *
 *  RETURNS
 *             (double) - converted value.
 *             _errflag - if there was an error converting a value
 *             _novalue - no errors were detected, but no value to convert.
 *
 *-----------------------------------------------------------------*/
/*

  Al: As long as noone use it, comented out
double strtof ( char * source, int power, char * units )
{
  static char   pname[]  = { 'G', 'M', 'k',  'm',  'u',  'n', '\0' };
  static double pvalue[] = { 1e9, 1e6, 1e3, 1e-3, 1e-6, 1e-9,    0 };
  static char   checker[126];

  int i, j, u;

  double value = 0;
  double pexp  = 1;

  int flag = 0;

  _errflag = 0;
  _novalue = 1;

  j = 0;

  for ( i = 0; source[i] != '\0'; i++ )
  {
    // Parsing string //

    if ( ( source[i] >= '0' && source[i] <= '9')
	 || source[i] == '-' || source[i] == '.' ) {
      checker[j] = source[i];
      j++;
    } else if ( source[i] == 'e' || source[i] == 'E' ) {
      if ( (power & DOUBLE_POWER_FLOAT) && (flag == 0) ) {
	checker[j] = source[i];
	j++;
	flag = 1;
      } else {
	_errflag = 1;
	return ( 0.0 );
      }
    } else {
      for ( u = 0; pname[u] != '\0'; u++ ) {
	if ( source[i] == pname[u] ) {
	  if ( (power & DOUBLE_POWER_UNIT) && (flag == 0) ) {
	    pexp = pvalue[u];
	    flag = 2;
	    i++;
	    break;
	  } else {
	    _errflag = 1;
	    return ( 0.0 );
	  }
	}
      }
      
      break;
    }
  }

  checker[j] = '\0';

  for (u=0; units[u] != '\0'; i++) {
    if (source[i] == '\0') {
      break;
    }

    if (source[i] == ' ' || source[i] == '\0x9') {
      continue;
    }

    if (units[u] == source[i]) {
      u++;
      continue;
    }

    _errflag = 1;
    return ( 0.0 );
  }

  if ( checker[0] == '\0' ) {
    return ( 0.0 );
  }

  sscanf (checker, "%lf", &value);

  value *= pexp;

  _novalue = 0;
  return (value);
}
	    
*/
/*-------------------------------------------------------------------
 *  STATIC:  ftostr
 *  
 *  ABSTRACT:
 *  
 *     This function would convert double to the string.
 *
 *  ARGUMENTS:
 *             double value   - a floating pointer value to convert
 *             int    power   - one of the following:
 *                              DOUBLE_POWER_NONE
 *                              DOUBLE_POWER_UNIT
 *                              DOUBLE_POWER_FLOAT
 *                              DOUBLE_POWER_ANY
 *             int    length  - a length of the string.
 *             char * units   - units to be added ("V", "Hz", etc.)
 *
 *  RETURNS
 *             (char *) - converted value.
 *
 *-----------------------------------------------------------------*/

char * ftostr ( double value, int power, int length, char * units )
{
  static char result[256];
  static char buffer[126];
  double dvalue;
  int sign = 1;
  char pchar[2] = { '\0', '\0' };

  if (value < 0) {
    sign = -1;
    value *= -1;
  }
 
  if ( power & DOUBLE_POWER_UNIT ) {
    if ( value == 0 ) {
      sprintf (result, "0 %s", units);
      return result;
    } else if ( value >= 1e8 ) {
      pchar[0] = 'G';
      dvalue = value / 1e9;
    } else if ( value >= 1e5 ) {
      pchar[0] = 'M';
      dvalue = value / 1e6;
    } else if ( value >= 1e2 ) {
      pchar[0] = 'k';
      dvalue = value / 1e3;
    } else if ( value >= 1e-1 ) {
      dvalue = value;
      pchar[0] = '\0';
    } else if ( value >= 1e-4 ) {
      dvalue = value * 1e3;
      pchar[0] = 'm';
    } else if ( value >= 1e-7 ) {
      dvalue = value * 1e6;
      pchar[0] = 'u';
    } else {
      dvalue = value * 1e9;
      pchar[0] = 'n';
    }

    sprintf (buffer, "%%-%dlf%s%s", (pchar[0] == '\0') ? length : length - 1, pchar, units );
    sprintf (result, buffer, dvalue*sign );

    return result;
  } else {
    sprintf (buffer, "%%-%dlg%s", length, units );
    sprintf (result, buffer, value*sign );

    return result;
  }

}
      
/*-------------------------------------------------------------------
 *  STATIC:  strbtol
 *  
 *  ABSTRACT:
 *  
 *     This function would convert string to the unsigned long, assuming binary format.
 *
 *  ARGUMENTS:
 *             char * source - a string to be converted.
 *
 *  RETURNS
 *             (unsigned long) - converted value.
 *             _errflag - if there was an error converting a value
 *             _novalue - no errors were detected, but no value to convert.
 *
 *-----------------------------------------------------------------*/

unsigned long strbtol ( char * source )
{
  int i;
  unsigned long result;

  _errflag = 0;
  _novalue = 1;
  result = 0;

  for (i=0; source[i] != '\0'; i++)
  {
    if (source[i] == ' ')
      continue;

    result <<= 1;

    if (source[i] == '1')
      result += 1;
    else
    if (source[i] != '0')
    {
      _errflag = 1;
      return 0;
    }

    _novalue = 0;
  }

  return result;
}
    
/*-------------------------------------------------------------------
 *  STATIC:  strdtol
 *  
 *  ABSTRACT:
 *  
 *     This function would convert string to the unsigned long, assuming decimal format.
 *
 *  ARGUMENTS:
 *             char * source - a string to be converted.
 *
 *  RETURNS
 *             (unsigned long) - converted value.
 *             _errflag - if there was an error converting a value
 *             _novalue - no errors were detected, but no value to convert.
 *
 *-----------------------------------------------------------------*/

unsigned long strdtol ( char * source )
{
  int i;
  unsigned long result;

  _errflag = 0;
  _novalue = 1;
  result = 0;

  for (i=0; source[i] != '\0'; i++)
  {
    if (source[i] == ' ' || source[i] == '.')                     /* You could use format "1.000" as well as "1 000" for "1000" */
      continue;
    
    result *= 10;
    
    if (_IN_('0',source[i],'9'))
      result += (source[i] - '0');
    else
    {
      _errflag = 1;
      return 0;
    }

    _novalue = 0;
  }

  return result;
}

/*-------------------------------------------------------------------
 *  STATIC:  strhtol
 *  
 *  ABSTRACT:
 *  
 *     This function would convert string to the unsigned long, assuming hex format.
 *
 *  ARGUMENTS:
 *             char * source - a string to be converted.
 *
 *  RETURNS
 *             (unsigned long) - converted value.
 *             _errflag - if there was an error converting a value
 *             _novalue - no errors were detected, but no value to convert.
 *
 *  BUGS:
 *        See function's comments.
 *
 *-----------------------------------------------------------------*/

unsigned long strhtol ( char * source )
{
  int i;
  unsigned long result;

  _errflag = 0;
  _novalue = 1;
  result = 0;

  for (i=0; source[i] != '\0'; i++)
  {

    if ((source[i] == 'x' || source[i] == 'X') && result == 0)    /* This would support format "0xff" or "0Xff", but actually */
      continue;                                                   /* it's leave a hole for "xxxf" or "000xxxf" that I see no  */
                                                                  /* sence to abuse.                                          */

    if (source[i] == ' ' || source[i] == '.')                     /* You could write "1234 5678" as well as "1234.5678"       */
	continue;
	
    if ( _errflag )
      return 0;

    if (source[i] == 'H' || source[i] == 'h')                     /* This would handle format "ffffh" used by several systems */
    {                                                             /* Note that symbol "h" or "H" should be last symbol in the */
      if ( _errflag )                                             /* line.                                                    */
	return 0;

      _errflag = 1;

      continue;
    }

    result <<= 4;

    if (_IN_('0',source[i],'9'))
        result += (source[i] - '0');
    else
    if (_IN_('A',source[i],'F'))
        result += (source[i] - 'A' + 10);
    else
    if (_IN_('a',source[i],'f'))
        result += (source[i] - 'a' + 10);
    else
    {
      _errflag = 1;
      return 0;
    }

    _novalue = 0;
  }

  if ( _errflag )
    _errflag = 0;

  return result;
}

/*-------------------------------------------------------------------
 *  STATIC:  ltostrb
 *  
 *  ABSTRACT:
 *  
 *     This function would convert unsigned long in to string, assuming binary format.
 *
 *  ARGUMENTS:
 *             unsigned long data - a value to be converted.
 *             int           base - amount of significant bits. BASE should be power of 2 only.
 *
 *  RETURNS
 *             (char *) - converted value.
 *
 *-----------------------------------------------------------------*/

char * ltostrb ( unsigned long data, int base )
{                                                                  /* This function would return a number in format           */
  static char source[64];                                          /*             "1010 1010 1010 1010  1010 1010 1010 1010", */
                                                                   /* "1010 1010 1010 1010" or "1010 1010" depending on base. */
  int i,j;

  j = 0;

  for (i=0; i < base; i++)
  {
    source[j++] = (data & (1<<(base-1-i))) ? '1' : '0';

    if ( ( i % 4 ) == 3 )
      source[j++] = ' ';

    if ( ( i % 16 ) == 15 )             
      source[j++] = ' ';
  }

  source[j] = '\0';

  return source;
}

/*-------------------------------------------------------------------
 *  STATIC:  ltostrd
 *  
 *  ABSTRACT:
 *  
 *     This function would convert unsigned long in to string, assuming decimal format.
 *
 *  ARGUMENTS:
 *             unsigned long data - a value to be converted.
 *             int           base - amount of significant bits. BASE should be power of 2 only.
 *
 *  RETURNS
 *             (char *) - converted value.
 *
 *-----------------------------------------------------------------*/

char * ltostrd ( unsigned long data, int base )
{                                                            /* This function would return a number in format "4 294 967 295" */
  static char source[64];
  char buffer[10];

  unsigned long i,j,d,f;

  d = data;

  source[0] = '\0';

  f = 0;

  for (i = 1000000000; i > 0; i /= 1000)
  {
    j = d / i;

    if (j || f)
    {
      if (f)
	sprintf (buffer, "%03d", j);
      else
	sprintf (buffer, "%d", j);

      strcat (source, buffer);

      if ( i > 1 ) {
	strcat (source, " ");
      }

      f = 1;
    }

    d %= i;
  }

  if (source[0] == '\0')
    sprintf (source, "0");

  return source;
}

/*-------------------------------------------------------------------
 *  STATIC:  ltostrh
 *  
 *  ABSTRACT:
 *  
 *     This function would convert unsigned long in to string, assuming hex format.
 *
 *  ARGUMENTS:
 *             unsigned long data - a value to be converted.
 *             int           base - amount of significant bits. BASE should be power of 2 only.
 *
 *  RETURNS
 *             (char *) - converted value.
 *
 *-----------------------------------------------------------------*/

char * ltostrh ( unsigned long data, int base )
{                                                                /* This function would return a number in format "FFFF FFFF" */
  static char source[64];
  unsigned long i,j,d,p;

  d = data;
  p = 0;

  for (i = 1<<(base-4); i > 0; i /= 0x10)
  {
    j = d / i;

    source[p++] = (j<10) ? (char)('0'+j) : (char)('A'+j-10);

    if (i == 0x10000)
      source[p++] = ' ';

    d %= i;
  }

  source[p] = '\0';

  return source;
}

/*-------------------------------------------------------------------
 *  STATIC:  ltostr
 *  
 *  ABSTRACT:
 *  
 *     This function would convert unsigned long in to string.
 *
 *  ARGUMENTS:
 *             unsigned long data - a value to be converted.
 *             int           format - 0 for hex;
 *                                    1 for decimal;
 *                                    2 for binary;
 *                                    NOTE: correct format could be returned by mapest_get_format and
 *                                          mapest_get_addr_format functions.
 *             int           base - amount of significant bits. BASE should be power of 2 only.
 *
 *  RETURNS
 *             (char *) - converted value.
 *
 *-----------------------------------------------------------------*/

char * ltostr ( unsigned long data, int format, int base )
{
  static char nullstring[] = "";

  if ( format == 0 )
    return ltostrh ( data, base );
  
  if ( format == 1 )
    return ltostrd ( data, base );

  if ( format == 2 )
    return ltostrb ( data, base );

  return nullstring;
}

/*-------------------------------------------------------------------
 *  STATIC:  strtol
 *  
 *  ABSTRACT:
 *  
 *     This function would convert string in to unsigned long.
 *
 *  ARGUMENTS:
 *             char * value  - a string to be converted.
 *             int    format - 0 for hex;
 *                             1 for decimal;
 *                             2 for binary;
 *                             NOTE: correct format could be returned by mapest_get_format and mapest_get_addr_format functions.
 *
 *  RETURNS
 *             (unsigned long) - converted value.
 *             _errflag        - if there was an error converting a value
 *             _novalue        - no errors were detected, but no value to convert.
 *
 *-----------------------------------------------------------------*/

unsigned long _strtol ( char * value, int format )
{
  if ( value == NULL )
  {
    _errflag = 1;
    return 0;
  }

  if ( format == 0 )
    return strhtol ( value );

  if ( format == 1 )
    return strdtol ( value );

  if ( format == 2 )
    return strbtol ( value );

  _errflag = 1;

  return 0;
}

