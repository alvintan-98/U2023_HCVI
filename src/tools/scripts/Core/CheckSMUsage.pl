#!/usr/bin/perl -w
#______________________________________________________________________________
#
#			     P E R L   S C R I P T
# Original Author: Diana Snitily
# Author:          Eric von Bayer
#                  Shirley Techasaratoole
# Module:          CheckSMUsage.pl
# Created:         Apr 16, 2004
#
# Description:  This script checks for compliance with the CoreCleanup
#               encapsulation of the Envision shared memory with templates.
#               Specifically, it ensures that no new direct users of shmptr
#               or the shmptr array classes are added to the code base.
#
#               You must run this in the view you want to check.
#
#               If the code in that view is in compliance, this script prints:
#                    Compliance test PASSED!!
#               Otherwise, it prints:
#                    Compliance test FAILED!!
#                followed by a list of files and numbers, e.g.
#                  2   0   /vobs/src/4gl/base/expr/Expr.cxx
#               would mean that the file Expr.cxx has 2 occurrences of shmptr
#               and 0 of ev_ShmAddr. This script only allows there to be
#               1 in this case so the mismatch triggers the error to be
#               reported. To find out how many are expected for a given file,
#               you have to look for it in the file containing the lists.
#
#               It is possible that changes in these numbers will be permitted,
#               but that has to be determined on a case by case basis by
#               someone in the Core Group (probably Diana).
#
# exit status
#    0 = successful run and no new shmptrs
#    1 = compliance check failed - there are new shmptrs
#    2 = error(s) in input files
#    3 = bad argument on command line
#
# History:
#    Apr 16, 04 --- I modifyed from /bin/sh into perl so I can run this on a
#                   single file or multple file without doing the whole search
#    Apr 19, 04 EvB I reworked most of the functionality to better scan files
#                   (exclusion of strings, only certain #ifs, more accurate
#                   matching), made the configuration simpler, cleaned up the
#                   naming conventions, etc.
#    Feb 10, 05 JT  Put in exception for an entire directory shmptr and 
#                   newShmptr.  Exclude shmptr related header files.
#                   Also add to ignore list the RemoveSharedMemory,
#                   initialize and stats.
#    Sep 21, 06 RT  Add more exception directory for moving of Diag methods.
#______________________________________________________________________________

# Force strict enforcement of variable checking
use strict;

###############################################################################
#
#                            Configuration portion
#
###############################################################################

# Directories to be scanned by default
my @SCAN_DIRS = (
          "/vobs/src"
          );

# List of functions to deprecate from searches, I.e. things that are "ok" to
# be in the code. (regexp strings)
my @CODE_IGNORE_LIST = (
          "shmptr::largest_size",
          "shmptr::mallocable"
          );

# List of file extensions to scan
my @FILE_EXT_LIST = ( "cxx", "hxx", "yxx", "as_tool", "as_ghost", "c", "h" );

# List of file exclusions as regexps
my @FILE_EXCLUSIONS = (
#           "test_methods/(?:DiagCal.*?|Microflow|External|TM|Tm)/.*\\.hxx\$",
#           "fx_digital/test_methods/.*\\.hxx\$",
#           "stdprogram/.*\\.hxx\$",
           "/shmptr/",
           "/shmPrimitives/",
           "include/.*[Ss]hm.*\\.hxx\$"
           );

# File that holds the currently known numbers of shmptr and ev_ShmAddr counts
my $SHMEM_ALLOW_FILE = "ShmemAllow.txt";

# Groups to match and the tokens that are part of those groups (regexp strings)
my %SHMEM_GROUP_TOKENS = (
          "shmptr" => [
                "shmptr",
                "ShmptrArray",
                "Shmptr1dArray",
                "Shmptr2dArray"
                ]
        );

# Group names in the order in which they're in the ALLOW data file
my @SHMEM_GROUPS = ( "shmptr" );

###############################################################################
#
#                           Initialization Section
#
###############################################################################

# Details about the program
my( $PROGNAME, $argc, $PWD ) = ( $0, $#ARGV + 1, $ENV{ 'PWD' } );
$PROGNAME =~ s/.*\///;

# Exit codes for the program
my( $COMPLIANCE, $FAILURE, $BAD_INPUT_FILES, $WRONG_ARGV ) = ( 0, 1, 2, 3 );

# Array of allowed files
my %ALLOW = ( );

# Array of failures
my @FAILS = ( );
my @LOCAL_FAILS = ( );

# Counter for total scanned files
my $TOTAL_SCANNED_FILES = 0;

# Array of occurances
my %OCCUR = ( );

# Array of occurance lines
my %OCCUR_LINES = ( );

# Strings initialized later by Initialize()
my $CODE_IGNORE_STRING = 0;
my $FILE_EXT_STR = 0;
my $FILE_EXCLUSION_STR = 0;
my $SHMEM_TOKEN_REG = 0;
my %SHMEM_GROUP_REGS = ( );

# Switches
my $SW_SHOW = 0;
my $SW_VERBOSE = 0;
my $SW_ERROR_DETAIL = 0;
my $SW_SCAN_DEFAULT = 0;
my $SW_NO_LINE_DETAIL = 0;
my $SW_LOCAL_ERROR = 0;

##******************************************************************************

MAIN:
{
  # Initialize the program
  Initialize();

  # Setup the signal handler
  $SIG{ INT } = \&InterruptHandler;

  # Make all the output unbeffered
  select(STDERR); $| = 1;
  select(STDOUT); $| = 1;

  # Parse the arguments/switches, get the list of files to process
  my( @files ) = ParseArguments();

  # If we got back nothing, process the default ones
  if( $#files == -1 ) {
    @files = @SCAN_DIRS;
    $SW_SCAN_DEFAULT = 1;
  }

  # Default the result to compliance
  my $rst = $COMPLIANCE;

  # Load in the allowances
  LoadAllowFileToArray();

  # Print a breaking line
  PrintLine();

  # If we're only supposed to show the allow file, do it and exit
  if( $SW_SHOW ) {
    DisplayAllowedValues( @files );
    exit $COMPLIANCE;
  }

  # Check the specified files for compliance
  $rst = CheckFilesForCompliance( @files );

  # Display the results for the checks we performed
  $rst += DisplayResults();

  # Print a breaking line
  PrintLine();

  # Return pass or fail to the UNIX environment
  exit $rst;
}

#===============================================================================
# DisplayUsage: Display the flags/usage

sub DisplayUsage
{
  my( $exit_no ) = @_;

  # Printout the usage
  printf( "\n" .
          "Usage: $PROGNAME [-s] [-v] [-d] [-e] [-l] [files/dirs]\n" .
          "\n" .
          "  This script checks for compliance with the CoreCleanup encapsulation\n" .
          "of the enVision shared memory with templates.  Specifically, it ensures\n" .
          "that no new direct user of the shmptr or the shmptr array classes are\n" .
          "added to the code base.\n" .
          "\n" .
          "  -s    -- optional, show the filenames and number of expected\n" .
          "  -v    -- optional, verbose mode, show details for each file\n" .
          "  -d    -- optional, don't show line detail in -e or -v\n" .
          "  -e    -- optional, same as verbose mode but only when it is failed\n" .
          "  -l    -- optional, local files failing will be errors and not warnings\n" .
          "  files -- optional, check the given file or directory.  DEFAULT: @SCAN_DIRS\n" .
          "\n" );

  # Bail out with the supplied exit status
  exit( $exit_no ? $exit_no : 0 );
}

#-------------------------------------------------------------------------------
# ArgumentError: Display an argument error

sub ArgumentError {
  my( $str ) = @_;

  # Print the error and display the accepted usage
  printf( "Error: $str\n" );
  DisplayUsage( $WRONG_ARGV );
}

#-------------------------------------------------------------------------------
# InterruptHandler: Display some text if someone presses ctrl-c

sub InterruptHandler {

  printf( "\n   Interrupted by you!!!\n\n" );
  exit;
}

#-------------------------------------------------------------------------------
# PrintLine: Print a breaking line to stdout.

sub PrintLine {

  printf( "\n------------------------------------------------------------" .
          "--------------------\n\n" );
}

#-------------------------------------------------------------------------------
# ParseArguments: Parse out the switches etc and return only the files

sub ParseArguments {

  my( $path, @files ) = ( "", () );

  for( my $ii = 0; $ii < $argc; $ii++ )
  {
    my $argv = $ARGV[$ii];
    if( $argv =~ /^[-]+(h)/i )     { DisplayUsage(); }
    elsif( $argv =~ /^-s/i )       { $SW_SHOW           = 1; }
    elsif( $argv =~ /^-v/i )       { $SW_VERBOSE        = 1; }
    elsif( $argv =~ /^-e/i )       { $SW_ERROR_DETAIL   = 1; }
    elsif( $argv =~ /^-d/i )       { $SW_NO_LINE_DETAIL = 1; }
    elsif( $argv =~ /^-l/i )       { $SW_LOCAL_ERROR    = 1; }
    elsif( $argv =~ /^-/ ) {

      ArgumentError( "Unknown argument: $argv" );

    } else {

      if( $argv !~ /^\// ) {
        push( @files, "$PWD/$argv" );
      } else {
        push( @files, $argv );
      }
    }
  }

  return( @files );
}

#-------------------------------------------------------------------------------
# DisplayResults: Display all the results for the failures

sub DisplayResults {

  # If we have the default set of files, also check for files in the allow table
  # that don't exist.  Otherwise assume that nothing is missing.
  my @missing_files = ( );
  if( $SW_SCAN_DEFAULT ) {
    my @files = sort( keys( %ALLOW ) );

    for my $file ( @files ) {
      push( @missing_files, $file ) if( !-f $file || !-r $file );
    }
  }

  # Failure is based on global fails and missing files (if we're scanning the
  # default directories)
  my $failure = ( $#FAILS > -1 || $#missing_files > -1 ) ? $FAILURE : $COMPLIANCE;

  # Print the test status
  printf( "Compliance test %s!!\n\n", ( $failure ? "FAILED" : "PASSED" ) );

  # Get the failed files and sort them
  my @failed_files = sort( @FAILS );

  # If we had a failure, print out the proper details
  if( $failure ) {

    # If we had failed files, print them out
    if( $#failed_files > -1 ) {

      # Print out the header
      printf( "  The following files have unexpected occurences of shmptr:\n" );
      foreach my $item( @SHMEM_GROUPS ) { printf( "%-10.10s", "#" . uc( $item )); }
      printf( "   FILENAME\n" );

      # Print out the failed files
      foreach my $file ( @failed_files ) {

          my @shm_rst = GetShmemResultValues( $file );
          my $str = "";

          for( my $ii = 0; $ii <= $#SHMEM_GROUPS; $ii++ )
            { $str .= sprintf( "%5d     ", $shm_rst[$ii] ); }

          printf( "    $str   $file\n" );
       }
    }

    # If we had failed files, print them out
    if( $#missing_files > -1 ) {
      print "\n  The following files cannot be found:\n    ";
      foreach my $item( @SHMEM_GROUPS ) { printf( "%-10.10s", "#" . uc( $item )); }
      printf( "   FILENAME\n" );

      # Print out the failed files
      for my $file ( @missing_files ) {
        my $str = "";
        for( my $ii = 0; $ii <= $#SHMEM_GROUPS; $ii++ )
          { $str .= sprintf( "%7s   ", "(n/a)" ); }

        printf( "    $str   $file\n" );
      }
    }

    printf( "\n" );
  }

  # Print out the footer
  printf( "   Total files checked: $TOTAL_SCANNED_FILES" );
  printf( "     Failure: %d", $#failed_files + $#missing_files + 2 ) if( $failure );
  printf( "\n" );

  return $failure;
}

#-------------------------------------------------------------------------------
# Initialize: Setup all the global variables that are build programaticly

sub Initialize {
  my $key;

  # Make a string out of the array
  $CODE_IGNORE_STRING = "(?:" . join( "|", @CODE_IGNORE_LIST ) . ")";

  # Build an array of all tokens
  my @tokens = ( );
  for $key ( @SHMEM_GROUPS ) {
    push( @tokens, @{ $SHMEM_GROUP_TOKENS{$key} } );
  }

  # Build a regexp string of the tokens
  $SHMEM_TOKEN_REG = "(?:" . join( "|", @tokens ) . ")";

  #Build the individual strings
  for $key ( @SHMEM_GROUPS ) {
    $SHMEM_GROUP_REGS{$key} = "(?:" . join( "|", @{ $SHMEM_GROUP_TOKENS{$key} } ) . ")";
  }

  # Build the file exclusion string
  $FILE_EXCLUSION_STR = "(?:" . join( "|", @FILE_EXCLUSIONS ) . ")";

  # Build the file extension matching string
  $FILE_EXT_STR = "\\.(?:" . join( "|", @FILE_EXT_LIST ) . ")\$";
}

#-------------------------------------------------------------------------------
# Traverse: Call a function on all files, while recursively traversing sub
# directories.

sub Traverse {
   my($dir, $func) = @_;

   if( -d "$dir" ) {
      my @dirs = GetFiles( $dir );
      $dir =~ s/\/$//;

      foreach( @dirs ) {
         if( -d "$dir/$_" && !-l "$dir/$_" ) {
            Traverse( "$dir/$_", $func );
         } else {
            &$func( "$dir/$_" );
         }
      }
   } else {
      &$func( "$dir" );
   }
}

#-------------------------------------------------------------------------------
# GetFiles: Lookup all the files/dirs in a given directory

sub GetFiles {
   my($dir) = @_;
   my @dirs = ( );

   if( opendir( DIRS, $dir ) ) {
      @dirs = readdir( DIRS );
      closedir( DIRS );
   }

   @dirs = grep( !/^(\.|\.\.)$/, @dirs );

   return @dirs;
}

#-------------------------------------------------------------------------------
# DisplayAllowedValues: Show all the allowed files (or a subset if any files are
# specified.

sub DisplayAllowedValues
{
  my( @files ) = @_;

  # If we don't have files, show everything
  if( $#files == -1 ) {
    @files = keys %ALLOW;
  }

  # Walk the list of items
  foreach my $item ( @files ) {

    # Make sure we really have data for the file
    if( AreAllowFileValuesDefined( $item ) ) {

      # Print each item
      printf( "%-50.50s  %s\n", $item,
        BuildShmemString( GetAllowFileValues( $item ) ) );

    } else {

      # Print each item (not found)
      printf( "%-50.50s  %s\n", $item, "(No Data Found)" );
    }

  }
}

#-------------------------------------------------------------------------------
# LoadAllowFileToArray: Load the allow file into an array that we can use quickly

sub LoadAllowFileToArray
{
  # Make sure we can load the allow file, if not error out
  if( ! -f "$SHMEM_ALLOW_FILE" ) {
    print STDERR "Warning: Couldn't load shmptr allow file \"$SHMEM_ALLOW_FILE\".\n";
    return;
  }

  # Build the allow file format regext
  my $ALLOW_FILE_REG = "^";
  for my $key ( @SHMEM_GROUPS ) {
    $ALLOW_FILE_REG .= "([0-9]+)[ \\t]+";
  }
  $ALLOW_FILE_REG .= "(?>[ \\t]+)(?![0-9]+ )(.*?)\$";

  # Open the file for reading
  open( SHMEM_ALLOW, "<$SHMEM_ALLOW_FILE" );

  # Load the file into the array
  my $line_num = 0;
  while( <SHMEM_ALLOW> ) {

    # Kill all comments
    s/#.*$//;

    # Increase the line number
    $line_num++;

    # Skip all blank lines
    next if( /^[ \t]*$/ );

    # Kill all leading an trailingspace
    s/^[ \t]+//;
    s/[ \t\r\n]+$//;

    # Read in the line
    if( /$ALLOW_FILE_REG/ ) {

      # Split out the parts into an array, the format's already guarenteed
      # to be right.
      my @parts = split( /[ \t]+/, $_, $#SHMEM_GROUPS + 2 );
      my $file = pop( @parts );

      # Debug output
      #print "ALLOW: $file (@parts)\n";

      # Check for redefinitions
      if( defined( $ALLOW{$file} ) ) {
        print STDERR "Warning: Redefinition of $file on line $line_num.\n";
      }

      # The parts are in order, so just load them in
      $ALLOW{$file} = [ @parts ];

    } else {

      # Format error, explain the expected format
      print STDERR "Error: Bad Format in file on line $line_num.  Expected:\n    ";
      for my $key ( @SHMEM_GROUPS ) {
        print STDERR "<# of ${key}s> ";
      }
      print STDERR "<file name>\n\n";

      exit $BAD_INPUT_FILES;
    } # End of format check/load

  } # End of file processing loop

  # Close the file
  close( SHMEM_ALLOW )
}

#-------------------------------------------------------------------------------
# GetAllowFileValues: Get the allowed values from the allow array/file.

sub GetAllowFileValues {
  my( $file ) = @_;

  # If we don't have this, return a set of 0s
  if( !defined( $ALLOW{$file} ) ) {

    # Setup counts of 0
    my @counts = ( );
    for( my $iter = 0; $iter <= $#SHMEM_GROUPS; $iter++ ) {
      push( @counts, 0 );
    }

    # Return the array
    return @counts;
  }

  # Return the results we found
  return @{ $ALLOW{$file} };
}

#-------------------------------------------------------------------------------
# AreAllowFileValuesDefined: Return true if the allow file had an entry for the
# given file

sub AreAllowFileValuesDefined {
  my( $file ) = @_;

  # Return wether or not we're defined
  return defined( $ALLOW{$file} );
}

#-------------------------------------------------------------------------------
# ShmemValuesLessOrEqual: Check if the first set of values are equal to the
# second set

sub ShmemValuesEqual {
  my @vals1 = @_;
  my @vals2 = splice( @vals1, $#SHMEM_GROUPS + 1 );

  # If the lengths don't match, then we're not equal
  return 0 if( $#vals1 != $#vals2 );

  # Check each value for equality
  for( my $iter = 0; $iter <= $#SHMEM_GROUPS; $iter++ ) {
    return( 0 ) if( $vals1[$iter] != $vals2[$iter] );
  }

  # Return equivalence
  return 1;
}

#-------------------------------------------------------------------------------
# ShmemValuesLessOrEqual: Check if the first set of values are less than or
# equal to the second set

sub ShmemValuesLessOrEqual {
  my @vals1 = @_;
  my @vals2 = splice( @vals1, $#SHMEM_GROUPS + 1 );

  # If the lengths don't match, then we're not equal
  return 0 if( $#vals1 != $#vals2 );

  # Check each value for equality
  for( my $iter = 0; $iter <= $#SHMEM_GROUPS; $iter++ ) {
    return( 0 ) if( $vals1[$iter] <= $vals2[$iter] );
  }

  # Return equivalence
  return 1;
}

#-------------------------------------------------------------------------------
# ShmemValuesDiff: Show the difference of the two (set1 - set2)

sub ShmemValuesDiff {
  my @vals1 = @_;
  my @vals2 = splice( @vals1, $#SHMEM_GROUPS + 1 );
  my @vals3;

  # If the lengths don't match, then we're not equal
  return 0 if( $#vals1 != $#vals2 );

  # Check each value for equality
  for( my $iter = 0; $iter <= $#SHMEM_GROUPS; $iter++ ) {
    $vals3[$iter] = $vals1[$iter] - $vals2[$iter];
  }

  # Return equivalence
  return @vals3;
}

#-------------------------------------------------------------------------------
#  Find all the files in the array of directories, and check for shared memory
#  usage.

sub CheckFilesForCompliance
{
  my( @files ) = @_;

  foreach my $file ( @files ) {
    if( -d $file ) {
      Traverse( $file, \&CheckFileForComplianceFiltered );
    } else {
      CheckFileForCompliance( $file, 1 );
    }
  }

  return( $#FAILS == -1 ? $COMPLIANCE : $FAILURE );
}

#-------------------------------------------------------------------------------
# CheckFileForComplianceFiltered: Do the compliance check only if this is a file
# we should be really checking.

sub CheckFileForComplianceFiltered {
  my( $file ) = @_;

  # If we're not an excluded file, Check it for compliance
  if( $file =~ /$FILE_EXT_STR/ && $file !~ /$FILE_EXCLUSION_STR/ ) {
    CheckFileForCompliance($file);
  }
}

#-------------------------------------------------------------------------------
# CheckFileForCompliance: Check a file for compliance.  If the counts don't
# match, give an error message, mark it into an array, and return the status

sub CheckFileForCompliance {
  my( $file, $show_error_detail ) = @_;

  # If the file doesn't exist, it certainly doesn't have any shmptrs.
  # If it is header file, and has corresponding .mid, then ignore.
  return $COMPLIANCE if( !( -f $file ));
  if( $file =~ /\.hxx$/ ) {
    ( my $mid = $file ) =~ s/.hxx$/.mid/;
    return $COMPLIANCE if( -f $mid );
  }

  # Get all the information for the file
  my @found_shmem_values = ScanFileForShmem( $file );
  my @found_shmem_lines = GetShmemResultLines( $file );
  my @expect_shmem_values = GetAllowFileValues( $file );

  # Find out if we got what we expected
  my $status = ShmemValuesEqual( @expect_shmem_values, @found_shmem_values ); 

  # Variable for holding if we're a local file (don't do the check
  # unless we have to, default to non-local)
  my $local_file = 0;
  if( !$status && !$SW_LOCAL_ERROR ) {

    # Use cleartool ls to tell us if it's local
    my $out = `cleartool ls -long $file 2>/dev/null`;
    $local_file = ( $out =~ /^view private object/ );
  }


  # If we're verbose, always show any files with matches.  Otherwise
  # only show detail it it's asked for and the counts don't match
  if( ( ( $show_error_detail || $SW_ERROR_DETAIL ) && !$status ) ||
      ( $SW_VERBOSE && ( $#found_shmem_lines >= 0 ) ) ) {

    # Print out the header
    printf( "Checking file %s:\n", $file );
    printf( "  Found:    %s\n", BuildShmemString( @found_shmem_values ) );


    # Print out the expected only if we failed
    if( !$status ) {

      if( AreAllowFileValuesDefined( $file ) ) {
        printf( "  Expected: %s\n", BuildShmemString( @expect_shmem_values ) );
      } else {

        # If we're a local file, denote that in the expected line
        if( $local_file ) {
          printf( "  Expected: %s\n", "(No entry for file, but file is local, " .
            "so not counted as failure)" );
        } else {
          printf( "  Expected: %s\n", "(No entry for file)" );
        }
      }
    }

    # If we're verbose, show the matched lines 
    if( ( $SW_VERBOSE|| $SW_ERROR_DETAIL || $show_error_detail ) &&
        !$SW_NO_LINE_DETAIL ) {

      print "\n";

      for ( @found_shmem_lines ) {
        /^([0-9]+) (.*)$/;
        printf( "%4d: %s\n", $1, $2 );
      }
    }

    # Print a break line
    PrintLine();

  # If we failed as a local file but we weren't supposed to have verbose output,
  # print a warning
  } elsif( !$status && $local_file ) {
    printf( "Warning: \"%s\" contains references, but wasn't counted because " .
      "it was local.\n", $file );
  }


  # Mark a failure if we had one
  if( !$status ) {
    if( $local_file ) {
      push( @LOCAL_FAILS, $file );
    } else {
      push( @FAILS, $file );
    }
  }

  # Return our status
  return( ( !$status && !$local_file ) ? $FAILURE : $COMPLIANCE );
}

#-------------------------------------------------------------------------------
# ScanFileForShmem: Scan a file for shmptr occurrances.  The results will be
# saved into an array.  The counts for each class of shmptr are returned.

sub ScanFileForShmem {
  my( $file ) = @_;
  my $key;

  # If we've scanned the file, just return the results
  return @{ $OCCUR{$file} } if( defined( $OCCUR{$file} ) );

  # Increment the counter
  $TOTAL_SCANNED_FILES++;

  # Open the file
  open( READ_SOURCE, "<$file" );

  # Initialize the shmptr counters
  my $shmptr = 0;
  my $shmaddr = 0;
  my @results = ( );

  # Clear out the counts
  my @counts = ( );
  for( my $iter = 0; $iter <= $#SHMEM_GROUPS; $iter++ ) {
    push( @counts, 0 );
  }

  # Initialize the counters/status
  my $line_num = 0;
  my $in_comment = 0;
  my $if_level = 0;
  my $line;

  # Walk the whole file
  while( <READ_SOURCE> ) {

    # Knock off the LF
    chop;

    # Increase the line number
    $line_num++;
    $line = $_;

    # Debug Output
    #printf( "%4d(%2d,%d):%s\n", $line_num, $if_level, $in_comment, $_ );

    # If we're in a comment, and we have the end, clear the flag (and
    # delete the text using the search/replace) 
    if( $in_comment ) {

      # Match on the first ending c comment
      if( s/^.*?\*\/// ) {
        $in_comment = 0;

      # We didn't end out the comment, skip the whole line
      } else {
        next;
      }
    }

    # Kill all C comments that don't span lines, C++ style comments,
    #  and all strings (These have to be done together to prevent
    # confusion of nested starts/ends)
    s/(?>(?>\/\/.*$)|(?>\/\*.*?\*\/)|"(?>(?>[^\\"]*)(?>\\.)*)*")//g;

    # Nuke C++ style comments
    #s/\/\/.*$//;

    # Beginning of multi-line comment, kill the comment portion and
    # continue processing (this must stay after killing the strings
    # because some strings contain comments
    if( s/\/\*.*$// ) {
      $in_comment = 1;
    }

    #printf( "%4d(%2d,%d):%s\n", $line_num, $if_level, $in_comment, $_ );

    # Skip lines that are blank
    next if( /^[ \t]*$/ );

    # See if we have a preprocessor directive
    if( /^[ \t]*#[ \t]*/ ) {

      # Skip any includes
      next if( /^[ \t]*#[ \t]*include/ );

      # Find any ifdefed out code:
      # #if 0
      # #if NEVER
      # #ifdef NEVER
      # #if defined(NEVER)
      if( /^[ \t]*#[ \t]*if[ \t]+(?:0|[nN][eE][vV][eE][rR])/ ) {

        # Debug output
        #printf( "%4d(NEVER:%2d): %s\n", $line_num, $if_level, $_ );

        # Hold the level of recursion so we don't bail prematurely
        my $recurse_level = 0;

        # Mark that we're in an if
        $if_level++;

        # Search for else/endif, swallowing code as we go
        while( <READ_SOURCE> ) {

          # Increase the line number
          $line_num++;

          # Debug output
          #printf( "%4d(*****:%2d): %s", $line_num, $recurse_level, $_ );


          # Skip any lines without preprocessor directives
          next if( !s/^[ \t]*#[ \t]*(.*)/$1/ );

          # If there's an if, recurse in
          if( /^(?:if|ifdef|ifndef)[ \t]/ ) {
            $recurse_level++;

          # If there's a
          } elsif( /^(?:else|elif)/ ) {

            # Bail out if we aren't recursed
            if( $recurse_level == 0 ) {

              # We're still in the if (just in the else portion)
              last;
            }
          } elsif( /^endif/ ) {

            # Bail out if we aren't recursed
            if( $recurse_level == 0 ) {

              # We're no longer in the never, so drop back one level
              $if_level--;
              last;
            }

            # Knock it back a level
            $recurse_level--;
          }
        }

        # We swallowed everything upto the else, endif, or EOF, process the next line
        next;
      }

      # Find any other ifdefed code
      if( /^[ \t]*#[ \t]*(?:if|ifdef|ifndef)[ \t]/ ) {
        $if_level++;
        next;
      }

      # Find any endifs
      if( /^[ \t]*#[ \t]*endif/ ) {
        $if_level--;
        next;
      }

      # Find any other types we want to ignore
      if( /^[ \t]*#[ \t]*(?:else|pragma)/ ) {
        next;
      }

    } # End of preprocessor checks

    # Nuke any ignored shmptr references
    s/$CODE_IGNORE_STRING//g;

    # See if we have a match, if so find out how many
    if( /(?:^|[^a-zA-Z_])$SHMEM_TOKEN_REG(?:[^a-zA-Z_]|$)/ ) {

      # Debug output vars
      my $loc_shmptr = 0;
      my $loc_shmaddr = 0;

      # Countup the hits
      my $num = 0;
      for $key ( @SHMEM_GROUPS ) {
        s/(?:^|[^a-zA-Z_])$SHMEM_GROUP_REGS{$key}(?:[^a-zA-Z_]|$)/$counts[$num]++/eg;
        $num++;
      }

      # Push the line on the results
      push( @results, "$line_num $line" );

      # Debug output
      #printf( "%4d(%s):%s: %s\n", $line_num, join( ",", @counts ), $file, $line );
    }

  } # End of file processing loop

  # Close the file
  close( READ_SOURCE );

  # Toss out a warning if we still think we're in a preprocessor grouping
  if( $if_level != 0 ) {
    print STDERR "Warning: Unterminated #if clause in \"$file\".\n";
  }

  # Assign the occurance lines and counts for this file
  $OCCUR_LINES{$file} = [ @results ];
  $OCCUR{$file} = [ @counts ];

  # Return the results
  return @counts;
}

#-------------------------------------------------------------------------------
# GetShmemResultValues: Return the count values from a file already scanned

sub GetShmemResultValues {
  my( $file ) = @_;

  return @{ $OCCUR{$file} };
}

#-------------------------------------------------------------------------------
# GetShmemResultLines: Return the lines of the shmem matches, format is:
# "<line number> <line text>"

sub GetShmemResultLines {
  my( $file ) = @_;

  return @{ $OCCUR_LINES{$file} };
}

#-------------------------------------------------------------------------------
# BuildShmemString: Assemble a string that tells how many were in each grouping

sub BuildShmemString {
  my( @vals ) = @_;
  my @elems = ( );

  # Build up the string
  for( my $off = 0; $off <= $#SHMEM_GROUPS; $off++ ) {
    push( @elems, sprintf( "%s(%2d)", $SHMEM_GROUPS[$off], $vals[$off] ) );
  }

  return join( ", ", @elems );
}

