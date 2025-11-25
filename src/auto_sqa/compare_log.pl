#! /opt/GNUperl5/bin/perl -w
#______________________________________________________________________________
#
#			     P E R L   S C R I P T
# Author:      Julie Techasaratoole
# Module:      compare_log.pl
# Created:     Apr 22, 2004
#
# Description: Given 2 builds, a tester and a field name, this will print out a
#              table contained only the field spicified.
#              Note: This only supports the auto_sqa log file format that is
#                    created by run_prog.  The log file name is in this format,
#                    "auto_sqa_tst.log" where tst is the tester type.
#______________________________________________________________________________

my( $PROGNAME, $argc ) = ( $0, $#ARGV + 1 );
$PROGNAME =~ s/.*\///;

$bd_dir     = '/opt/ltx/releases/';
$sqa_dir    = '/sqa_evx/auto_sqa/log/auto_sqa_';
$ext        = '.log';

MAIN:
{ # print usage if there's no argument
  usage() if( ( $argc < 1 ) ||
              (( $argc > 0 ) && (( $ARGV[0] eq "help" ) ||
                                 ( $ARGV[0] =~ /^-h/ ))));

  my @bd_names   = ();    # build names
  my $tester     = 'DNT'; # tester name, same name for both builds
  my @cmp_fields = ();    # field to compare


  if( $#ARGV >= 1 ) # get 2 build names to compare
    {
      ( $bd_names[0], $bd_names[1], @cmp_fields ) = @ARGV;
    }

  if( $#ARGV >= 2 ) # get tester to compare, default DNT
    {
      if( $ARGV[2] =~ /VX4|VX500|VX6|DNT/ )
        {
          ( $tester, @cmp_fields ) = @cmp_fields;
        }
    }

  # loop thru each field (1 table per field)
  for( my $ii = 0; $ii <= $#cmp_fields; $ii++ )
    { # print table header
      &print_field( "Build:", $bd_names[0], $bd_names[1], 0 );
      &print_field( "Tester:", $tester, $tester, 0 );

      # open log files and read into an array
      @log1 = &open_n_read_log_file( $bd_names[0], $tester );
      @log2 = &open_n_read_log_file( $bd_names[1], $tester );

      # print the table
      &print_comparing_table( $cmp_fields[$ii] );
      if( $ii + 1 <= $#cmp_fields )
        {
          print "------------------------------------------------------";
          print "--------------------------\n";
        }
    }
}

sub usage
{ # print usage
  my $space = "";
  for( my $ii = 0; $ii < length( $PROGNAME ); $ii++ ) { $space .= " "; }

  printf( "\n" .
          "Usage: $PROGNAME <tgt1> <tgt2> [tst] <field>\n" .
          "  To create a table from 2 auto_sqa log files containing only\n" .
          "  the field specified.\n" .
          "    tgt1  -- name of the first build wanted to compare\n" .
          "    tgt2  -- name of the second build wanted to compare\n" .
          "    tst   -- optional, tester name, DEFAULT: DNT\n" .
          "    field -- field to compare between 2 builds : Passed, Load,\n" .
          "             Unload, Run, Bin, Shmem, PgidPins or PgidGroups\n" .
          "\n" );
}

sub open_n_read_log_file
{ # open and read log file into array.  Return the array.
  my( $bd_name, $tester ) = @_;
  my $file = $bd_dir.$bd_name.$sqa_dir.$tester.$ext;
  my @lines = ();

  open( FILE, $file ) || die "Can't read " . $file;
  @lines = <FILE>;
  close( FILE );
  return @lines;
}

sub print_comparing_table
{ # parsing the array and print the table
  my ( $field ) = @_;
  for( my $ii = 0; $ii <= $#log1; $ii++ )
    {
      if( $log1[$ii] !~ /:/ ) # application name always has ":"
        {
          if( $log1[$ii] eq $log2[$ii] )
            {
              print "\n".$log1[$ii];  # print application name
            }
        }
      else # print the specified field
        { # split line using ")" as delimiter
          @line1 = split( /\)/, $log1[$ii] );
          @line2 = split( /\)/, $log2[$ii] );

          # first element become "ApplicationName: Passed Load(xx.xxxxs"
          # so this need to be splited again
          @head1 = split( /[ \t]+/, $line1[0] );
          @head2 = split( /[ \t]+/, $line2[0] );
          if( $head1[1] eq $head2[1] ) # if same application, print the row
            { # assign "Load(xx.xxxxs" back to the array
              $line1[0] = $head1[3];
              $line2[0] = $head2[3];
              &print_comparing_row( $head1[1], $head1[2], $head2[2], $field );
            }
          else # not the same application, start looking thru the 2nd log file
            {  # trying to find the application with the same name.
              my $jj = $ii + 1;
              @line2 = split( /\)/, $log2[$jj] );
              @head2 = split( / +/, $line2[0] );
              while(( $head1[1] ne $head2[1]) && ( $jj < $#log2 ))
                {
                  ++$jj;
                  @line2 = split( /\)/, $log2[$jj] );
                  @head2 = split( /[ \t]+/, $line2[0] );
                }
              if( $head1[1] eq $head2[1] )
                {
                  $line1[0] = $head1[3];
                  $line2[0] = $head2[3];
                  &print_comparing_row( $head1[1], $head1[2], $head2[2], $field );
                }
            }
        } # individual application
    } # for each line
}

sub print_comparing_row
{ # print name and values of the specified field in 1 row
  my ( $app_name, $pass1, $pass2, $field ) = @_;
  if( $field eq 'Passed' )
    {
      &print_field( $app_name, $pass1, $pass2, 0 );
    }
  else
    {
      for( my $jj = 0; $jj < $#line1; $jj++ )
        {
          if( $line1[$jj] =~ $field )
            {
              &print_field( $app_name, $line1[$jj], $line2[$jj], 1 );
            }
        }
    }
}
sub print_field
{ # print the given name and fields nicely in aligned column
  my ( $app_name, $field1, $field2, $paren ) = @_;
  $tab_head = &how_many_tab( $app_name, 0 );
  $tab_field = &how_many_tab( $field1, 1 );

  if( $paren != 0 )
    {
      print $app_name.$tab_head.$field1."\)".$tab_field.$field2."\)\n";
    }
  else
    {
      print $app_name.$tab_head." ".$field1.$tab_field." ".$field2."\n";
    }
}

sub how_many_tab
{ # figure out how many space is needed, so the table is nice and align
  my ( $name, $is_field ) = @_;
  $len = length( $name );
  $tab = ' ';
  if( $is_field == 0 )
    {
      $total_space = 25 - $len;
    }
  else
    {
      $total_space = 30 - $len;
    }
  for( my $ii = 0; $ii < $total_space; $ii++ )
    {
      $tab .= ' ';
    }
  return $tab;
}
