/*******************************************************************************
 *             Copyright 1996, LTX Corporation, Westwood, MA
 *
 * test_ltx_defaults.cxx  --  tests the ltx_defaults routines
 * 
 *******************************************************************************
 */

/* Revision History
 *
 *  96-07-19    sherryl created
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "include/ltx_defaults.hxx"  

// global error count
INT errcnt = 0;
// global debug switch
BOOL debug =0;

VOID test_default_success (TEXT *keyname, BOOL expected_value)
{
  STS sts;
  BOOL value;
  ltx_defaults_get_bool(keyname, value, expected_value, sts);
  if (!sts.ok() || (value != expected_value))
      {
      errcnt++;
      if (debug)
        {
        if (!sts.ok())
          fprintf(stderr, "in test_default_success: status message = %s\n",sts.msg());
        else
          fprintf(stderr,"in test_default_success: key = %s, expected %d found %d\n",
                keyname, expected_value, value);
        }
      }
  
  return;
}

VOID test_default_failure (TEXT *keyname, BOOL expected_value)
{
  STS sts;
  BOOL value;
  ltx_defaults_get_bool(keyname, value, expected_value, sts);
  if (sts.ok() && (value == expected_value))
      {
      errcnt++;
      if (debug)
        {
        if (!sts.ok())
          fprintf(stderr, "in test_default_failure: status message = %s\n",sts.msg());
        else
          fprintf(stderr,"in test_default_failure: key = %s, expected %d found %d\n",
                keyname, expected_value, value);
        }
      }
  
  return;
}

  
int main (INT argc, TEXT **argv)
{
    if (argc > 1)
      {
        if (!strcmp(argv[1],"-d"))
          debug = 1;
        else
          fprintf(stderr, "Unrecognized switch %s, ignoring...\n",argv[1]);
      }
    
    STS sts;
    TEXT file_name[MAX_PNAME];

    strcpy(file_name, "test_ltx_defaults_f1");

    // make sure the file does not exist
    ltx_unlink(file_name);
    
    ltx_defaults_set_alt_file(file_name);

    // this tests that when the file does not exist we get the default
    // we pass in
    ltx_defaults_init(sts);
    if (!sts.ok())
      errcnt++;
    else
      test_default_success("key1",YES);
    
    // this tests that if the file exists but is unreadable we get an
    // error - the init should fail
    FILE *dfile;
    dfile = ltxhome_fopen(file_name,"w");
    if (!dfile)
      {
        errcnt++;
      }
    else
      {
      if( ltx_chmod(file_name, 0))
        {
          errcnt++;
        }
      else
        {

          ltx_defaults_init(sts);
          if (sts.ok())
            errcnt++;
        }
      fclose(dfile);
      }
    ltx_unlink(file_name);

    // now test actually getting values from the file, we will now
    // write the file
    dfile = ltxhome_fopen(file_name,"w");
    if (!dfile)
      {
        errcnt++;
      }
    else
      {
        fprintf(dfile,"first YES\n");
        fprintf(dfile,"second NO\n");
        fprintf(dfile,"third true\n");
        fprintf(dfile,"fourth false\n");
        fprintf(dfile,"fifth f\n");
        fprintf(dfile,"sixth T\n");
        fprintf(dfile,"seventh bad\n");
        fprintf(dfile,"eighth\n");
        fprintf(dfile,"ninth FALSE\n");
        fclose(dfile);

          ltx_defaults_init(sts);
          if (!sts.ok())
            errcnt++;

      // test some successful reads
      test_default_success("nothere",NO); // line not in file, succeeds
      test_default_success("first",YES);
      test_default_success("second",NO );
      test_default_success("third",YES);
      test_default_success("fourth",NO);
      test_default_success("fifth", NO   );
      test_default_success("sixth",YES);

      // the next will test failing lines in the file
      test_default_failure("seventh",YES);
      test_default_failure("eighth",YES);
      test_default_failure("ninth",YES);
      }
    ltx_unlink(file_name);

    printf ("%d errors encountered in test_ltx_defaults\n", errcnt);      

}

