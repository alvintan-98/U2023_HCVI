/*
 *  test_mem_strm.cxx - test the MEM_STRM class
 *
 *  Revision History
 *      16-jul-96   jtao    Added delete[]buf for memory leakage and fixed compiler warnings.
 *      08-jul-93   sherryl created
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "include/ltx_std.hxx"
#include "include/mem_strm.hxx"
#include "include/test.hxx"

int main ( int argc, char **argv)
{
    BOOL do_debug = NO;
    if ( argc > 1 && ! strcmp (argv[1], "-d"))
        do_debug = YES;

    STS status;
    MEM_STRM *m1;
    BOOL    boolval     = YES;
    COUNT   countval    = 1;
    LCOUNT  lcountval   = 2;
    WORD    wordval     = 3;
    LWORD   lwordval    = 4;
    DOUBLE  doubleval   = 5.6;
    FLOAT   floatval    = 7.8;
    TEXT    *textval    = "this is a nice text string to write to the mem_strm";
    char    *buf        = new char[2048];
    memset ( buf, 'a', 2048 );

  // create object
    m1 = new MEM_STRM ( status, do_debug );
  // Write different types of data
    m1->write ( boolval );
    m1->write ( countval );
    m1->write ( lcountval );
    m1->write ( wordval );
    m1->write ( lwordval );
    m1->write ( doubleval );
    m1->write ( floatval );
    m1->write ( textval, strlen (textval) );
    m1->write ( buf, 2048 );   

  // go back to the beginning of the stream
    m1->seek ( 0, SEEK_SET );

    BOOL    new_boolval;
    COUNT   new_countval;
    LCOUNT  new_lcountval;
    WORD    new_wordval;
    LWORD   new_lwordval;
    DOUBLE  new_doubleval;
    FLOAT   new_floatval;
    TEXT    new_textval[1024];
    char    new_buf[2048];

  // Read the values and compare them
    m1->read ( new_boolval );
    if (  boolval != new_boolval )
        error ( "new_boolval not equal to boolval: should be %d but is %d\n",boolval,new_boolval);

    m1->read ( new_countval );
    if (  countval != new_countval )
        error ( "new_countval not equal to countval: should be %d but is %d\n",countval,new_countval);

    m1->read ( new_lcountval );
    if (  lcountval != new_lcountval )
        error ( "new_lcountval not equal to lcountval: should be %d but is %d\n",lcountval,new_lcountval);

    m1->read ( new_wordval );
    if (  wordval != new_wordval )
        error ( "new_wordval not equal to wordval: should be %d but is %d\n",wordval,new_wordval);

    m1->read ( new_lwordval );
    if (  lwordval != new_lwordval )
        error ( "new_lwordval not equal to lwordval: should be %d but is %d\n",lwordval,new_lwordval);

    m1->read ( new_doubleval );
    if (  doubleval != new_doubleval )
        error ( "new_doubleval not equal to doubleval: should be %d but is %d\n",doubleval,new_doubleval);

    m1->read ( new_floatval );
    if (  floatval != new_floatval )
        error ( "new_floatval not equal to floatval: should be %d but is %d\n",floatval,new_floatval);

    m1->read ( new_textval, strlen (textval) );
  // since we are writing and reading the exact length of the textval we must null
  // terminate it ourselves.
    new_textval[strlen(textval)] = '\0';
    if (  strcmp (textval, new_textval) )
        error ( "new_textval not equal to textval: should be\n'%s'\nbut is\n'%s'\n",textval,new_textval);

    m1->read ( new_buf, 2048 );   
    LCOUNT diff = 0;
    int i;
    for (  i = 0; i < 2048; i++ )
        if ( buf[i] != new_buf[i] )
            diff++;
    if ( diff )
        error ( "new_buf not equal to buf: %d bytes differ\n",diff);   

    
  // Allocate and delete a large stream
    MEM_STRM *bigm1 = new MEM_STRM ( 1024*16, status, do_debug );
    if ( !status.ok() )
        error ("Can't allocate 16k bytes for stream\n");
    delete bigm1;

  // create a smaller stream to play around with
    MEM_STRM m2 ( 100, status, do_debug );
    if ( !status.ok() )
        error ("Can't allocate m2 stream\n");

  // Purposely do erroneous things and make sure we get errors from the class
    m2.seek ( 101, SEEK_SET,  status );
    if ( status.ok() )
        error ("Seeked (SEEK_CUR) beyond end of stream.\n");

    m2.seek ( -5, SEEK_END, status );
    if ( status.ok() )
        error ("Could seek relative to end of empty stream\n");

  // write a bit of data so this will be more interesting
    m2.write ( textval, strlen(textval));
    m2.seek ( 0, SEEK_SET, status );
    if ( !status.ok() )
        error ("Couldn't seek back to beginning of stream\n");

    m2.seek ( -1, SEEK_SET,  status );
    if ( status.ok() )
        error ("Seeked before beginning of stream.\n");

    m2.seek ( 1, SEEK_END,  status );
    if ( status.ok() )
        error ("Seeked (SEEK_END) beyond end of stream.\n");

  // Back up one character from the end of the written data
    m2.seek ( -1, SEEK_END,  status );
    if ( !status.ok() )
        error ("Couldn't seek to 1 byte before end.\n");

    TEXT c;
    m2.read ( c, status );
    if ( ! status.ok () )
        error ("Couldn't read remaining byte in stream\n");
  // The character should be the last one in textval
    if ( c != textval[strlen(textval)-1] )
        error ("Expected character '%c' but read '%c'\n", textval[strlen(textval)-1], c);

    m2.seek ( strlen(textval), SEEK_SET, status );
    if ( !status.ok() )
        error ("Couldn't seek to end of stream\n");

  // make sure that seeking doesn't change the length of available data
    LCOUNT m2len1 = m2.length();
    m2.seek ( -5, SEEK_CUR, status );
    if ( !status.ok() )
        error ("Couldn't seek back 5 more of stream\n");
    //LCOUNT m2len2 = m2.length();
    if ( m2len1 != m2len1 )
        error ("Seeking changed length of data\n");

    m2.seek ( 0, 3, status );
    if ( status.ok() )
        error ("Passed seek whence value of 3\n");

    m2.seek ( 0, SEEK_END, status );
    if ( !status.ok() )
        error ("Couldn't seek to end of stream\n");

  // See if after all these seeks we're still in control
  // seek to the beginning - the current data will be overwritten
    m2.seek  ( 0, SEEK_END );
    m2.write ( lcountval );
    m2.seek  ( 0, SEEK_SET );
    m2.read ( new_textval, strlen (textval) );
    if (  strcmp (textval, new_textval) )
        error ( "new_textval not equal to textval: should be\n'%s'\nbut is\n'%s'\n",textval,new_textval);
    m2.read ( new_lcountval );
    if (  lcountval != new_lcountval )
        error ( "new_lcountval not equal to lcountval: should be %d but is %d\n",lcountval,new_lcountval);

  // Write a word value, backup to right before it, preview it and make sure it's right
    m2.write ( wordval );
    m2.seek  ( -2, SEEK_END );
    m2.preview ( new_wordval, status );
    if (  wordval != new_wordval )
        error ( "new_wordval not equal to wordval: should be %d but is %d\n",wordval,new_wordval);

  // read the value just previewed
    m2.read ( wordval );
    if (  wordval != new_wordval )
        error ( "new_wordval not equal to wordval: should be %d but is %d\n",wordval,new_wordval);

  // read another word beyond end with eof_is_err set to the default of NO
    if ( m2.read ( wordval, status ) )
        error ("Was able to read beyond end of data.\n");
        
  // read another word beyond end with eof_is_err set to YES
    BOOL ok = m2.read ( wordval, status, YES);
    if ( status.ok() || ok )
        error ("Was able to read beyond end of data.\n");
        
  // preview another word beyond end
    m2.preview ( wordval, status );
    if ( status.ok() )
        error ("Was able to preview beyond end of data.\n");

  // Allocate only a few bytes and watch it grow
    MEM_STRM m3((LCOUNT)10, status, do_debug);
    if ( !status.ok () )
        error ("Couldn't new m3 stream\n");
    m3.write ( textval, strlen(textval));
  // see if length method works
    if ( m3.length() != (LCOUNT)strlen(textval) )
        error ("Length is wrong\n");

    m3.set_debug (NO);
    m3.set_debug (YES);
    m3.set_debug (do_debug);
    m3.seek  ( 0, SEEK_SET, status);        
    if ( !status.ok () )
        error ("Couldn't seek beginning of really small stream\n");
    m3.read ( new_textval, strlen (textval) );
    if (  strcmp (textval, new_textval) )
        error ( "really small stream: new_textval not equal to textval: should be\n'%s'\nbut is\n'%s'\n",textval,new_textval);

    m3.write ( wordval );
    m3.write ( lwordval );
    m3.write ( countval );
    m3.write ( lcountval );

    m3.seek  ( -4, SEEK_CUR);        
    m3.read ( new_lcountval );
    if (  lcountval != new_lcountval )
        error ( "really small stream: new_lcountval not equal to lcountval: should be %d but is %d\n",lcountval,new_lcountval);
        
    m3.seek  ( 0, SEEK_SET, status);        
    if ( !status.ok () )
        error ("Couldn't seek beginning of really small stream\n");
    LCOUNT offset = strlen (textval) + sizeof (wordval) + sizeof (lwordval);
    m3.seek  ( offset, SEEK_SET, status);        
    if ( !status.ok () )
        error ("Couldn't seek to countval of really small stream\n");

  // should be looking now at countval
    m3.read ( new_countval );
    if (  countval != new_countval )
        error ( "really small stream: new_countval not equal to countval: should be %d but is %d\n",countval,new_countval);

  // Write over what ever is there with more of the same text just to see buffer grow
    m3.write ( textval, strlen(textval));
    m3.set_increment ( 15);
    m3.write ( textval, strlen(textval));
    m3.set_increment ( 2048 );
    m3.write ( buf, 2048);
    m3.write ( textval, strlen(textval));
    m3.write ( textval, strlen(textval));

  // seek and read the offset
    m3.seek ( 100, SEEK_SET);
    if ( m3.offset() != 100 )
        error ("Seek did not put a correct offset\n");

  // Create a file to read in from
    FILE *file = fopen ("/tmp/test_mem_strm.file","w+");
    if ( !file )
        error ("Couldn't open /tmp/test_mem_strm.file\n");

  // put new contents in buf, write them to the file
   memset ( buf, 'b', 2048 );
   if ( !fwrite ( buf, 2048, 1, file ) )
        error ("Couldn't write to file\n");

  // go back to the beginning of the file
    if ( fseek ( file, 0, SEEK_SET ) )
        {
        perror ("");
        error ("Cannot seek on input file\n");
        }

  // write directly from the file to the buffer    
    m3.data_from_file ( file, 2048, status );

  // close the file and reopen as read only
    fclose ( file );
    file = fopen ("/tmp/test_mem_strm.file","r");
    if ( !file )
        error ("Couldn't open /tmp/test_mem_strm.file second time\n");

  // go back in the memory strm to the beginning of where we wrote "buf" above
    m3.seek ( -2048, SEEK_CUR);
  // read into new_buf and compare the two
    m3.read ( new_buf, 2048 );   
    diff = 0;
    for ( i = 0; i < 2048; i++ )
        if ( buf[i] != new_buf[i] )
            diff++;
    if ( diff )
        error ( "new_buf not equal to buf: %d bytes differ\n",diff);   

  // Check memory allocation when seeking backwards
    MEM_STRM m4( 2, status, do_debug);
    if ( !status.ok () )
        error ("Couldn't allocate m4 stream\n");
    m4.write ( lcountval );
    m4.write ( lwordval );
    LCOUNT m4len1 = m4.length();
    m4.seek  ( -4, SEEK_END);
  // Should be able to write 2 bytes with no allocation, the lwordval is written over
    m4.write ( wordval );
    LCOUNT m4len2 = m4.length();
    if ( m4len1 == m4len2 )
        error ("Truncated stream m4 but length is the same.\n");
    m4.write ( lwordval );
    m4.seek ( 0, SEEK_SET);
    m4.read ( new_lcountval );
    if (  lcountval != new_lcountval )
        error ( "new_lcountval not equal to lcountval: should be %d but is %d\n",lcountval,new_lcountval);

    m4.read ( new_wordval );
    if (  wordval != new_wordval )
        error ( "new_wordval not equal to wordval: should be %d but is %d\n",wordval,new_wordval);

    m4.read ( new_lwordval );
    if (  lwordval != new_lwordval )
        error ( "new_lwordval not equal to lwordval: should be %d but is %d\n",lwordval,new_lwordval);

  // Print out the error count
    printf ("%d errors encountered in test_mem_strm\n", errcnt);      

   delete []buf;

}
