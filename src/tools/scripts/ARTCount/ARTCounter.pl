#!/usr/bin/perl
my %ARTFiles = ( );
my %ART_Runs = ( );


MAIN:
{
  my $wk       = $ENV{ 'wk' };
  my $dt       = $ENV{ 'dt' };
  my $tester   = $ENV{ 'TESTER' };
  my $art_file = "auto_tests.output";
  my $art_path = "$dt/Stage3.TRIL.$tester/self_test";
  ARTCounter( $wk, ".test", "$art_path/$art_file", $tester );

  ( my $pure_art = $art_file ) =~ s/(\.output\Z)/.purify.output/;

  if( -f "$art_path/$pure_art" )
  {
    foreach my $item( sort keys %ARTFiles ) { delete $ARTFiles{$item}; }
    foreach my $item( sort keys %ART_Runs ) { delete $ART_Runs{$item}; }
    ARTCounter( $wk, ".test.purify", "$art_path/$pure_art", $tester );
  }

  ## So the art count is successfull
  ## Check the running result to be the same
  ( my $vmem_art = $art_file ) =~ s/(\.output\Z)/.vmemory.output/;
  exit 1
    if( ARTResultComparison( $art_path, $art_file, $vmem_art, "Virtual Memory" ));

  exit 1
    if( ARTResultComparison( $art_path, $art_file, $pure_art, "Purify" ));
}

sub ARTResultComparison
{
  my( $path, $artFile, $artXtra, $title ) = @_;
  return 0 if( !( -f "$path/$artXtra" ));

  print "\nChecking Art program running $title:\n" .
        "   $artFile vs $artXtra\n";

  my $tmpArtFile = $artFile.".$$";
  system( "cat $path/$artFile | grep -v ARTCount > $tmpArtFile" );

  my $tmpArtXtra = $artXtra.".$$";
  system( "cat $path/$artXtra | grep -v ARTCount > $tmpArtXtra" );

  my @rst = `diff -b $tmpArtFile $tmpArtXtra`;

  unlink $tmpArtFile;
  unlink $tmpArtXtra;

  return 0 if( $#rst < 0 );

  print "   Result of the outputs are not the same\n\n";
  foreach my $line( @rst )
    {

      if( $line =~ /ART_PASS|ART_FAIL/ )
        {
          ## Need to take out ART, due to status command when counting passes
          ( my $result = $line ) =~ s/([\w\W]+)(ART_)(PASS|FAIL)([\w\W]+)/$3/;
          $line =~ s/(ART_PASS|ART_FAIL)/$result/
        }
      print "     $line";
    }
  print "\n\n";
  return 1;
}

sub ARTCounter
{
  my( $wk, $ext, $art_file, $tester ) = @_;

  printf( "\nChecking ART test with extension '$ext':\n" );
#Count number of ART tests created
   open(FIND_TEST, "find $wk -name \"*$ext\"|");
   while (<FIND_TEST>) {
     chomp;
     GetTestName( 1, $wk, $ext, $tester, $_ );
   }
   close(FIND_TEST);

   $TotalTestFiles = scalar keys %ARTFiles;

#Counter number of ART tests ran
   open(auto_tests_output, "cat $art_file |");
   @TestRan = ();
   while (<auto_tests_output>) {
      chomp;
      @temp=split(' ');
      $ART_Runs{$temp[1]} = 1 if( $temp[1] =~ /^$tester/ );
   }
   close(auto_tests_output);

  #Lookup any manual test program
  if( $ENV{'STAGE_DIR'} )
    {
      my $selftest = "$ENV{'STAGE_DIR'}/self_test";
      if( open( FIND_TEST, "find $selftest -name \"*$ext\"|" ))
        {
          while( <FIND_TEST> )
            {
              chomp;
              my $art = GetTestName( 0, $wk, $ext, $tester, $_ );
              $ART_Runs{$art} = 1;
            }
          close( FIND_TEST );
        }
    }

#Remove duplicated tests
   $TotalTestRan = scalar keys %ART_Runs;

#In order to include this ART test (myself, ARTCount), TotalTestRan has to increment by 1
#We have to assume that this test will never crash.
   my $increment = 1;
   $increment    = 0 if( $ART_Runs{ "$tester/ARTCount" } );
   $TotalTestRan = $TotalTestRan + $increment;

   print "   Total ART tests created = $TotalTestFiles, Total ART tests ran = $TotalTestRan \n";

   $Diff = $TotalTestFiles - $TotalTestRan;
   print "   Number of ART tests not run : $Diff\n";
   if ($Diff > 0 ) {
        print "\nTest Missing = \n";
        foreach my $testFile( sort keys %ARTFiles )
          {
            print "\t$ARTFiles{$testFile}\n" if( !defined $ART_Runs{$testFile} );
          }
        exit 1;
      }
}

sub GetTestName {
  my( $addARTFiles, $wk, $ext, $tester, @Input ) = @_;
  @buff = split ("/", $Input[count]);
  $temp = $buff[$#buff];
  $temp =~ s/$ext\Z//;
  my $tst = $buff[$#buff-1];
  $temp = substr("$tester/$temp", 0, 19);

  ( $ARTFiles{$temp} = $Input[count] ) =~ s/$wk\/// if( addARTFiles && ( $tst eq $tester ));
  $temp;
}
