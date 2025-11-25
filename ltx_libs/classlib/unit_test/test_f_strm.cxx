//
//    test_f_strm.cxx -- test f_strm class
//
//    The following tests are performed:
//
//     o test every type of STRM read and write
//     o test preview(), test printf()
//     o test read() and write () if file is not opened
//
//  Revision History
//
//  12-Jul-96   jtao    Fixed compiler warnings
//  20-Nov-92   sherryl added test for lock/unlock
//  11-Mar-92   sherryl added test for open_with_bak
//  17_Jun-91   sherryl added test for is_open
//
//

#include <util/ltx_trans_path.h>
#include <sys/types.h>
#include <sys/file.h>
#include <sys/param.h>
#include <sys/wait.h>


#include "include/test_strm.hxx"
#include "include/test.hxx"

// forward declarations
extern INT        test_lock ();

/*-h-   VOID main (INT argc, TEXT *argv[])
 *
 *      main sets up various tests for f_strm class.
 */

int main(INT argc, TEXT *argv[])
{
    F_STRM          tfile;
    TVAL_LL         tval_ll;
    TVAL            *val;
    LCOUNT          i;
    COUNT           j;
    WORD            w;
    LWORD           lw;
    FLOAT           f;
    DOUBLE          d;
    BOOL            b = YES;
    STS             sts(STS_MSG);
    TEXT            buff[100];
    TEXT            msg[18];

    if ( tfile.is_open() )
            error ("File open before call to tfile.open.\n");

    if (argc <= 1)
            tfile.open ("/tmp/numfile", "w+");

    else
            tfile.open (argv[1], "w+");

    if ( !tfile.is_open() )
            error ("File isn't open after call to tfile.open.\n");

    //test preview
    //build a 1000 element list of words
    for (w = 1; w <= 1000; w++)
        tval_ll.append (new WORD_TVAL(w));


    //write to the file list of words
    tval_write (tfile, tval_ll);
    tfile.close (sts);

   //read it back with preview
   //open file for reading
    if (argc <= 1)
            tfile.open ("/tmp/numfile", "r");

    else
            tfile.open (argv[1], "r");

     for (i = 0, val = tval_ll.iterate(); val; val = tval_ll.next(), i++)
        {
         if (!tfile.preview (w))
            error ("Error:test_preview-word not previewed\n");
         if (w != (WORD)(i+1)  )
            error ("Error:test_preview-expected %d,found %d preview\n",i,w );
         if (!val->read (tfile,sts))
            error ("Error: test_preview-ran out of input in tval_cmp after reading %d items\n", i);
         if (val->cmp (buff))
            error ("ERROR: test_preview-reading back list %s\n", buff);
        }
     tfile.close (sts);


   //build a 1000 element list of lcounts
    for (i = -2000; i <= -1001; i++)
        tval_ll.append (new LCOUNT_TVAL(i));

  //build a 100 element list  of counts
    for (j = -99; j <= 0; j++)
        tval_ll.append (new COUNT_TVAL(j));

  //build a 1000 element list of lwords
    for (lw = 2000; lw <= 2999; lw++)
        tval_ll.append (new LWORD_TVAL(lw));

  //build a 100 element list of floats
    for (f = 300.0; f <= 399.0; f++)
        tval_ll.append (new FLOAT_TVAL(f));

  //build a 100 element list of doubles
    for (d = -500.0; d <= -401.0; d++)
        tval_ll.append (new DOUBLE_TVAL(d));


  //build a 100 element list of booleans
    for (i = 0; i <= 99; i++)
        tval_ll.append (new BOOL_TVAL(b));

  //add some length strings to the end
    tval_ll.append (new LSTR_TVAL (""));
    tval_ll.append (new LSTR_TVAL ("h"));
    tval_ll.append (new LSTR_TVAL ("hh"));
    tval_ll.append (new LSTR_TVAL ("this is a more interesting string"));

    if (argc <= 1)
            tfile.open ("/tmp/numfile", "w+");

    else
            tfile.open (argv[1], "w+");

   //write to the file lists of different data types
    tval_write (tfile, tval_ll);
    tfile.close (sts);

  //open file for reading
    if (argc <= 1)
            tfile.open ("/tmp/numfile", "r");

    else
            tfile.open (argv[1], "r");


    tval_cmp (tfile, tval_ll);
    tfile.close (sts);

  //test printf to the file
    if (argc <= 1)
            tfile.open ("/tmp/numfile", "w+");

    else
            tfile.open (argv[1], "w+");

    tfile.printf ("%s","This is a message");
    tfile.close (sts);

   //open file for reading
    if (argc <= 1)
            tfile.open ("/tmp/numfile", "r");

    else
            tfile.open (argv[1], "r");
    tfile.read (&msg,17);
    msg[17] = EOS;
    if (strcmp (msg, "This is a message"))
      printf ("ERROR: expected This is a message, found  %s \n",msg);
    tfile.close(sts);


   // write bool to unopened file
    tfile.write (b,sts);

    check_sts (sts, STS_BAD_STS, "File not open in F_STRM::write");

    // read bool from unopened file
    tfile.read(b,sts);

    check_sts (sts, STS_BAD_STS, "File not open in F_STRM::read");

  // Test the open_with_bak method

    F_STRM newfile;
    TEXT file_name[MAXPATHLEN];
    strcpy (file_name, "/tmp/test_f_strm_open_with_bak");
    newfile.open (file_name,"w");
    newfile.close();

    newfile.open_with_bak (file_name,"w");
    newfile.close();

    strcat ( file_name,".bak");
    if ( access ( file_name, F_OK ) )
        error ( ".bak file not created by open_with_bak()\n");

    if ( test_lock() )
        error ( "Error testing lock/unlock\n");

  // Print out the error count
    printf ("%d errors encountered in test_f_strm\n", errcnt);

}
/*-h-  VOID child_code ( char *file_name )
 *
 *      char *file_name - name of file to open
 *
 *  Tries to open and lock the given file.  If it succeeds exits with 0
 *  and if fails exits with 1.
 */
VOID child_code ( char *file_name )
{
    STS sts;
  // Loop waiting for the file to exist
    while ( access ( file_name, F_OK ) )
        {
        sleep ( 1 );
        }

  // Now that the file exists try to open and lock it, we should fail
    F_STRM child_tfile;
    child_tfile.open ( file_name, "w", sts);
    child_tfile.lock ( sts);
    if ( sts.ok () )
        {
        child_tfile.close ( sts);
        exit ( 0 );
        }
    else
        {
        child_tfile.close ( sts);
        exit ( 1 );
        }
}

/*-h-  INT test_lock ()
 *
 *  Test the lock/unlock calls.  Return the number of errors.
 */
INT test_lock ()
{

    TEXT *file_name = "test_f_strm.lock_file";
    F_STRM  test_file;
    INT     fval;
    STS sts;

  // Make sure the file doesn't exist because existence is the child's way of knowing
  // that it is ok to proceed.
    unlink ( file_name );

    fval = fork();

    if (fval == -1)
        crash (UNIX_STS, "Can't Fork");

  // Child code
    if ( fval == 0 )
        {
        child_code ( file_name );
        }

  // Parent code
  // Open and lock the file.
    test_file.open (file_name, "w");
    test_file.lock ( sts );

    INT pid;
#ifdef apollo
    wait wait_stat;
#else
    int wait_stat;
#endif
  // Wait for the child to return.
      pid = wait( &wait_stat );
    if ( pid == -1 )
        error ("No child to wait for\n");

  // The High Byte of wait_stat.w_status contains the childs exit status.
  // In this case the parent has locked the file and the child should exit with 1.

    //    if ( ( wait_stat.w_S >> 8 ) != 1 )


    if (WIFEXITED(wait_stat)&&(WEXITSTATUS(wait_stat)!=1))
        error ( "Error testing lock/unlock: Child could lock file while parent had it locked\n");


  // Unlock the file now.
    test_file.unlock ( sts );

  // Fork again now that file is unlocked.  We expect to get a 0 status from the child.
    fval = fork();

    if (fval == -1)
        crash (UNIX_STS, "Can't Fork");

  // Child code
    if ( fval == 0 )
        {
        child_code ( file_name );
        }

  // Wait for the child to return.
    pid = wait( &wait_stat );
    if ( pid == -1 )
        error ("No child to wait for\n");

  // The High Byte of wait_stat.w_status contains the childs exit status.
  // In this case the parent has locked the file and the child should exit with 0.
    //if ( ( wait_stat.w_S >> 8 ) != 0 )

    if (WIFEXITED(wait_stat)&&(WEXITSTATUS(wait_stat)!=0))
        error ( "Error testing lock/unlock: Child couldn't lock file\n");

    test_file.close ();

    return ( 0) ;
}



