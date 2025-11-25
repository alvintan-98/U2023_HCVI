/* Modified to build under C++  09/16/93 -Neela */


#include <stdio.h>
#include "tr_typedefs.h"

/*-------------------------------------------
	chk_tr_typedefs()
  -------------------------------------------*/
/* A short routine to verify the integrity of the tr_typedefs.h defines. */

int chk_tr_typedefs(boolean)
{
  int failures = 0;
  float float_value;
  double double_value;
  int int_value;
  short short_value;
  long long_value;

  float_value = TR_NO_FLOAT;
  double_value = TR_NO_FLOAT;
  if (float_value != TR_NO_FLOAT)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): float different from TR_NO_FLOAT!\n",(TR_NO_FLOAT-float_value));
      failures++;
    }         
  if (double_value != TR_NO_FLOAT)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): double different from TR_NO_FLOAT!\n",(TR_NO_FLOAT-double_value));
      failures++;
    }         

  float_value = BAD_FLOAT_NUMBER;
  double_value = BAD_FLOAT_NUMBER;
  if (float_value != BAD_FLOAT_NUMBER)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): float different from BAD_FLOAT_NUMBER!\n",(BAD_FLOAT_NUMBER-float_value));
      failures++;
    }         
  if (double_value != BAD_FLOAT_NUMBER)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): double different from BAD_FLOAT_NUMBER!\n",(BAD_FLOAT_NUMBER-double_value));
      failures++;
    }         

  float_value = TR_AUTO_RANGE;
  double_value = TR_AUTO_RANGE;
  if (float_value != TR_AUTO_RANGE)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): float different from TR_AUTO_RANGE!\n",(TR_AUTO_RANGE-float_value));
      failures++;
    }         
  if (double_value != TR_AUTO_RANGE)
    {
      fprintf (stderr,"(%e) Error in chk_tr_typedefs(): double different from TR_AUTO_RANGE!\n",(TR_AUTO_RANGE-double_value));
      failures++;
    }         

  int_value = TR_NO_INT;
  if (int_value != TR_NO_INT)
    {
      fprintf (stderr,"(0x%08x) Error in chk_tr_typedefs(): integer different from TR_NO_INT!\n",(TR_NO_INT-int_value));
      failures++;
    }         

  long_value = TR_NO_LONG;
  if (long_value != TR_NO_LONG)
    {
      fprintf (stderr,"(0x%0*lx) Error in chk_tr_typedefs(): long different from TR_NO_LONG!\n",int(sizeof(long)<<1), (TR_NO_LONG-long_value));
      failures++;
    }         

  short_value = TR_NO_SHORT;
  if (short_value != TR_NO_SHORT)
    {
      fprintf (stderr,"(0x%04x) Error in chk_tr_typedefs(): short different from TR_NO_SHORT!\n",(TR_NO_SHORT-short_value));
      failures++;
    }         

  return failures;
}
	

#ifdef TEST
/*************************************************
		Self Tests
 *************************************************/
#include <sys/types.h>

/*-------------------------------------------
	Global Data
  -------------------------------------------*/
#define PASS "pass"
#define FAIL "FAIL"

/*-------------------------------------------
	main()
  -------------------------------------------*/
/* Controls the testing, prints summary message. */
main (argc, argv)
    int argc;
    char *argv[];

{
    char hostname[80];
    time_t clock;
    int fail_count;

    /* Generate a header message, identifying everything that should be logged. */
    gethostname (hostname, sizeof (hostname));
    if (hostname == NULL)
	strcpy (hostname, "NULL");

    char tb[32];
    clock = time ((time_t *) 0);
    fprintf (stderr,
	     "\nProgram: %s, Source: %s, Host: %s, Run-time: %s\n", 
	     EV_NS(argv[0]), EV_NS(__FILE__), EV_NS(hostname), EV_NS(ctime_r (&clock, tb)));

    fail_count = chk_tr_typedefs();

    /* Print out summary (to standard output) */
    if (fail_count)
	printf ("FAILED: %s %s: Failed %d tests.\n", 
		EV_NS(argv[0]), EV_NS(__FILE__), fail_count);
    else
	printf ("\t %s %s: Passed all tests.\n", 
		EV_NS(argv[0]), EV_NS(__FILE__));

    return (fail_count);
}				       /* main */

#endif				       /* TEST */
