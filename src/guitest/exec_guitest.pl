#!/usr/bin/perl -w


#----------------------------------------------------------------------#
# exec_guitest.pl - this script is intended to setup the automatic test
# environment
#----------------------------------------------------------------------#

## Pragmas/Directives/Diagnostics ##
use strict;


$|=1;
use IO::File();
use Cwd;
use File::Basename;
use Carp qw(cluck verbose confess);
$SIG{__DIE__} = sub { confess @_ };
$SIG{__WARN__} = sub { cluck @_ };
$SIG{TERM} = sub { confess @_ };

use Test::Harness qw/
	runtests 
	$verbose
/; 

## --------------------------------------------------------------------------------


## --------------------------------------------------------------------------------
## Program global variables and Magic numbers

my $UCB_PS="";
my $ECHO="";
my $RM="";
my $TOUCH="";
my $CAT="";
my $GREP="";
my $TAR="";
my $CHMOD="";
my $arch="";
my $PERL="";

#
# Linux - linux has different paths and arguments for some of these
#
if ( -d "/etc/rc.d" )
{
      $UCB_PS="/bin/ps -auxwww";
      $ECHO="echo -n";
      $RM="/bin/rm";
      $TOUCH="/bin/touch";
      $CAT="/bin/cat";
      $GREP="/bin/grep";
      $TAR="/bin/tar";
      $CHMOD="/bin/chmod";
      $PERL="/user/tools/LINUX/guitest/perl-5.8.6/bin/"; ## GUITEST_PERL overrides
}
else
{
#
# Solaris
#
      $UCB_PS="/usr/ucb/ps -auxwww";
      $ECHO="/usr/ucb/echo -n";
      $RM="/usr/bin/rm";
      $TOUCH="/usr/bin/touch";
      $CAT="/usr/bin/cat";
      $GREP="/usr/bin/grep";
      $TAR="/usr/bin/tar";
      $CHMOD="/usr/bin/chmod";
      $PERL="/user/tools/SUN/guitest/perl-5.8.6/bin/";## GUITEST_PERL overrides
}

#arguments to exec_guitest.pl are:
# "-target" $BUILD 
# "-tester" $THE_TESTER 
# "-log" $THE_LOGFILE 
# "-results" $THE_RESULTS 
# "-suite" $THE_SUITE_DIR 

my ($target) = "";
my ($tester) = "";
my ($log) = "";
my ($results_dir) = "";
my ($suite_dir) = "";
my ($suite) = "";
my ($purify_flag) = "";
my (@runlist) = ();
my ($sqa_evx_path) = "";


## override GUITEST_PERL for times when you want to use a differnent PERL than the network
## one... this is specifically for testing GART.pm changes.
if (defined($ENV{'GUITEST_PERL'}))
{
	$PERL = $ENV{'GUITEST_PERL'};
}

print "Using $PERL \n";

my $TMP_DIR="/tmp/tmp_guitest_$$"; 
my $build_purify = "";
my $valgrind_logs = "";
my @valgrind_cache = ();

## --------------------------------------------------------------------------------
## Local Subroutines 

## --------------------------------------------------------------------------------
## Function:   set_compare
## Purpose:    compares the two sets of unit modes
## Return:     returns 0 if one item in the set matches an item in the other set.
## --------------------------------------------------------------------------------
sub set_compare {
	my $a = shift || "";
	my $b = shift || "";
	
	 my @a_set = split(/:/,$a); 
	 my @b_set = split(/:/,$b); 
	 foreach my $a_element (@a_set) {
	 	if (defined($a_element) && ($a_element ne ""))	
	 	{
	 		foreach my $b_element (@b_set)
	 		{
	 			if (defined($b_element) && ($b_element eq $a_element))
	 			{
	 				return 0;
	 			}
	 		}
	 	}
	 }

	return 1;
}

## --------------------------------------------------------------------------------
## Function:   read_run_list
## Purpose:    splits the provided run_list data into an array of hashes where each
##             has represents the arguments for the script
## Return:     returns an array.
## --------------------------------------------------------------------------------
sub read_run_list {

   my (@list_array) = ();
   ## provide the list's full path name
   my $the_list = shift || die "no $suite_dir run list. all processing stopped in exec_guitest.pl\n";

   my $count = 0;
   my $script = "";
   my $program = "";
   my $pure_tools = "";
   my $pure_loop = "";
   my $test_on = "";
   my $timeout = "";
   my $pass_through = "";
   my $unit = "";
   
   ## read the file and save the output to $list_of_lines
   my $list_of_lines =  `$CAT $the_list`;   
   
   # print $list_of_lines . "\n";

   ## break the list of lines data into separate lines. - delimited by newlines
   ## the lines are stored in an array of lines
   my @array_of_lines = split(/\n/,$list_of_lines); 

   # split the array reading the script and program from each line
   # store this as a hash into another array which we will return
   foreach my $line (@array_of_lines) {

      ## clear out the previous contents of our temp buffers
      $script = "";
      $program = "";
      $pure_tools = "";
      $pure_loop = "";
      $test_on = "";
      $timeout = "";
	  $pass_through = "";
	  $unit = "";
	  
      ## don't do this line if we've commented it out. This occurs
      ## when # is the first character on the line
      if (!($line =~ /^#/ ) )
      {           
           # split on the white space
           my @array_of_params = split(/\s/,$line); 
           
           # make a copy of the array
	   	   foreach my $argument (@array_of_params) {
              my ($parameter, $value) = split(/=/,$argument);

              if ($parameter eq "-script") {
                 $script = $value;
              }
              elsif ($parameter eq "-new") { ## special case of the new eva
                 $program = "-new";
              }
              elsif ($parameter eq "-eva") {
                 $program = "-program ". $value;
              }
              elsif ($parameter eq "-purify") {
                 $pure_tools = $value;
              }
              elsif ($parameter eq "-pure_loop") {
                 $pure_loop = $value;
              }
              elsif ($parameter eq "-test_on") {
                  $test_on = $value;
              }
              elsif ($parameter eq "-timeout") {
                 $timeout = $value;
              }
              elsif ($parameter eq "-unit") {
                 $unit = $value;
              }
              else
              {
              	## pass the unknown parameters on to run_prog
              	## you get what you get
              	$pass_through .= " $parameter $value";              	
              }                
         }
         ## add the defaults
         if ($pure_loop eq "") {
            $pure_loop = "yes";
         }
         if ($test_on eq "") {
            # default tester is all
            $test_on = "DNT:VX500:VX4:VX6:VX250:FX1:FX2";
         }
         if ($unit eq "") {
            # default sqa only
            $unit = "sqa";
         }
         ## create a parameter hash out of what we found
         $count = push @list_array, {'SCRIPT'=>$script, 
                                    'PROGRAM'=>$program, 
                                    'TEST_ON'=>$test_on,
                                    'PURIFY_TOOLS'=>$pure_tools,
                                    'PURE_LOOP'=>$pure_loop,
                                    'TIME_OUT'=>$timeout,
                                    'PASS_THROUGH'=>$pass_through,
                                    'UNIT'=>$unit};
     }
     else
     {
     	print "skipping $line\n";
     }
   }
   
   return @list_array;
}

## --------------------------------------------------------------------------------
## Function:   parse_params
## Purpose:    splits the input arguments to determine the enVision environment
## Return:     no return, it just fills in the environment variables
## --------------------------------------------------------------------------------
sub parse_params {
   my @copy_of_args = @ARGV;
   die "No arguments to exec_guitest.pl were found.\n" unless defined(@ARGV);

   foreach my $parameter (@ARGV) {
      if ($parameter eq "-target") {
         shift @copy_of_args;
         $target = shift @copy_of_args;
      }
      elsif ($parameter eq "-tester") {
         shift @copy_of_args;
         $tester = shift @copy_of_args;
      }
      elsif ($parameter eq "-log") {
         shift @copy_of_args;
         $log = shift @copy_of_args;
      }
      elsif ($parameter eq "-results") {
         shift @copy_of_args;
         $results_dir = shift @copy_of_args;
      }
      elsif ($parameter eq "-suite") {
         shift @copy_of_args;
         $suite_dir = shift @copy_of_args;
         $suite = basename($suite_dir);
      }
      elsif ($parameter eq "-purify") {
         shift @copy_of_args;
         $purify_flag = "-purify";
      }
     elsif ($parameter eq "-valgrind") {
         shift @copy_of_args;
         $purify_flag = "-valgrind";
      }
   }
   if ($target eq "" || $tester eq "" || $log eq "" || $results_dir eq "" || $suite_dir eq "") {
      die "usage: exec_guitest.pl -target <build> -tester <tester> -log <path> -results <path> -suite <path>\n";
   }
}

## --------------------------------------------------------------------------------
## Function:   check_record
## Purpose:    verifies the values in the script record are ok to use
## Return:     returns 1 if everything is ok, returns 0 if record isn't runable
## --------------------------------------------------------------------------------
sub check_record {
   my $script_record = shift;

   my $result = 1;
   if (!defined( $script_record->{'SCRIPT'}) || $script_record->{'SCRIPT'} eq "")
   {
      $result = 0;
      print "SCRIPT is not defined for $suite \n";
   }
   elsif (!defined($script_record->{'PROGRAM'}) || $script_record->{'PROGRAM'} eq "")
   {
      $result = 0;
      print "PROGRAM is not defined for $suite \n";
   }
   elsif (!defined($script_record->{'TEST_ON'}) || $script_record->{'TEST_ON'} eq ""){
      $result = 0;
      print "TEST_ON is not defined for $suite \n";
   }
     elsif (!defined($script_record->{'UNIT'}) || $script_record->{'UNIT'} eq ""){
      $result = 0;
      print "UNIT is not defined for $suite \n";
   }
   else {
   
      my $script = "$suite_dir/$script_record->{'SCRIPT'}";

      unless( -e $script ) {
        print "$script does not exist\n";
        $result = 0;
      }
      unless( -r $script ) {
         print "$script is not readable\n";
         $result = 0;
      }

      if ($tester eq "") {
      	 print "No tester selected\n";
         $result = 0;
      }
		
	  my $unit = "sqa";
	  if (defined($ENV{'GUITEST_UNIT'}))
	  {
	  	$unit = $ENV{'GUITEST_UNIT'};
	  }
	  
      if (set_compare($script_record->{'UNIT'}, $unit) != 0)
      {
      	 print "Skip $script_record->{'SCRIPT'} does not run in $unit mode\n";
         $result = 0;
      }
      	  
      if (!($script_record->{'TEST_ON'} =~ m/$tester/))
      {
      	print "$script_record->{'TEST_ON'} did not match $tester\n";
         $result = 0;
      }
   }
   return $result;
}

## --------------------------------------------------------------------------------
## Function:   timestamp
## Purpose:    returns the time string in format suitable for use as file name
## Return:     returns time strim
## --------------------------------------------------------------------------------
sub timestamp {
   my $nowtime = localtime;
   ## substitute this    $1    $2   $3   $4   $5   $6    $7
   $nowtime =~ s/(...) (...) (..) (..):(..):(..) (....)/$2_$3_$4_$5_$6_$7/;
   #print "nowtime before string $nowtime \n";
   $nowtime =~  s/(.*)(\s)(.*)/$1$3/;
   #print "nowtime after string $nowtime \n";
   return $nowtime;
}

## --------------------------------------------------------------------------------
## Function:   set_up_logging
## Purpose:    makes sure logging files and directories exist. archives previous runs
## Return:     returns the script log dir path
## --------------------------------------------------------------------------------
sub set_up_logging {
   my $results_dir = shift;
   my $script_record = shift;

   my $DO_ARCHIVE = 1; ## archive old runs
   my $script_log_dir = "$results_dir/$script_record->{'SCRIPT'}";
   
   if (-d $script_log_dir) {
   	
	print "Previous log data exists in $script_log_dir\n";
	
      if ($DO_ARCHIVE > 0) {

         ## probably could just timestamp it and it'd be a bit faster
         my $log_tar_file = $script_log_dir . "." . timestamp();
         print "archive file $log_tar_file\n";
         print "Archiving previous run.\n";
         my $working_dir = getcwd;
         `mv $script_log_dir $log_tar_file; cd $working_dir`;
         #`cd $script_log_dir/..; $TAR -chf $log_tar_file $script_record->{'SCRIPT'}; cd $working_dir`;
      }
      #`$RM -rf $script_log_dir`;
   }
   # make sure the log path exists so the rest of this doesn't fail
   # on account nothin's thar
   mkdir($script_log_dir, 0777) unless (-d $script_log_dir);
   `$CHMOD 777 $script_log_dir`;

   my $script_log = "$script_log_dir/$script_record->{'SCRIPT'}.log";
   `$TOUCH $script_log` unless (-e $script_log);
   `$CHMOD 777 $script_log`;

   return $script_log_dir;
}

## --------------------------------------------------------------------------------
## Function:   detect_sim  0 means non allowed, 1 means there must be at least 1
## Purpose:    checks for a running evxio which indicates that some one else is running
## Return:     returns the detected evxio entry
## --------------------------------------------------------------------------------
sub detect_sim {
   my $allowed = shift || 0;

   ## check if we're already running a sim... 
   my $evxio_grep = `$UCB_PS | $GREP evxio | $GREP -v grep`;
   if ($evxio_grep ne "" && $allowed == 0) {
         die "GUITest detected another running simulater(s): \n" . $evxio_grep . "\n"."Test cannot begin.\n";
   }
   elsif ($evxio_grep eq "" && $allowed == 1) {
         die "Unable to start auto_sqa. Test cannot begin.\n";
   }
   return $evxio_grep;
}

## --------------------------------------------------------------------------------
## Function:   reset_purify_tools
## Purpose:    sets the PURIFY_TOOLS environment variable to just the first tool
##             in the list
## Return:     returns the number remaining in the list
## --------------------------------------------------------------------------------
sub reset_purify_tools {
   my $script_record = shift;
   my $remaining = 0;

   if (defined($script_record->{'PURIFY_TOOLS'}) && $script_record->{'PURIFY_TOOLS'} ne "") {
    
      my @array_of_tools = split(/:/,$script_record->{'PURIFY_TOOLS'}); 
      ## pop the first one.
      my $pure_tools = shift @array_of_tools; 
   
      ## restuff the record
      foreach my $tool (@array_of_tools) {
         if ($tool ne "") {
            $script_record->{'PURIFY_TOOLS'} .=  $tool . ":";
            $remaining++;
         }
      }
      ## set the environment
      $ENV{'PURIFY_TOOLS'} = $pure_tools;

   }
   ## return the number left in the record
   return $remaining;
}


## --------------------------------------------------------------------------------
## Function:   cache_valgrind
## Purpose:    cache a list of the current existing valgrind logs
## Return:     returns nothing
## --------------------------------------------------------------------------------
sub cache_valgrind {
   opendir(VAL_LINK, "$valgrind_logs/$tester");
   @valgrind_cache = grep(!/^\.\.?$/,readdir(VAL_LINK));
   closedir(VAL_LINK);
}
 
      
## --------------------------------------------------------------------------------
## Function:   set_up_valgrind
## Purpose:    sets up the valgrind environment
## Return:     returns nothing
## --------------------------------------------------------------------------------
sub set_up_valgrind {
   my $script_record = shift;
   my $pure_tools = "";
   
   @valgrind_cache = ();
   if ($purify_flag eq "-valgrind") {
      if (defined($script_record->{'PURIFY_TOOLS'})) {
         $pure_tools = $script_record->{'PURIFY_TOOLS'};
      }
      
      ## valgrind takes a little more up front time than
      ## running w/out it. So, add a little cal factor to
      ## it so we don't time out prematurely
      # if already defined, then we won't over write it
      if (!defined($ENV{'PURIFIED_GUITEST_FACTOR'}))
      {
         $ENV{'PURIFIED_GUITEST_FACTOR'} = "1";
      }
      ## change the purify factor to a factor if not previously defined
      if ($ENV{'PURIFIED_GUITEST_FACTOR'} eq "1") {
         $ENV{'PURIFIED_GUITEST_FACTOR'} = "5";
      }
      cache_valgrind();
   }
   $ENV{'VALGRIND_TOOLS'} = $pure_tools;  
}   
   
## --------------------------------------------------------------------------------
## Function:   set_up_purify
## Purpose:    sets up the purify files and environment
## Return:     returns nothing
## --------------------------------------------------------------------------------
sub set_up_purify {
   my $script_log_dir = shift;
   my $script_record = shift;

   if ($purify_flag eq "-purify") {
      mkdir($script_log_dir . "/purify", 0777) unless (-d ($script_log_dir . "/purify") );
      mkdir($script_log_dir . "/purify/views", 0777) unless (-d ($script_log_dir . "/purify/views")) ;
      mkdir($script_log_dir . "/purify/logs", 0777) unless (-d ($script_log_dir . "/purify/logs")) ;
      mkdir($script_log_dir . "/purify/errors", 0777) unless (-d ($script_log_dir . "/purify/errors")) ;
      
      ## change the PURIFY_TOOLS environment variable for the
      ## child processes.
      my $pure_tools = "";
      
      # if already defined, then we won't over write it
      if (!defined($ENV{'PURIFIED_GUITEST_FACTOR'}))
      {
         $ENV{'PURIFIED_GUITEST_FACTOR'} = "1";
      }
      ## change the purify factor to a factor if not previously defined
      if ($ENV{'PURIFIED_GUITEST_FACTOR'} eq "1") {
         $ENV{'PURIFIED_GUITEST_FACTOR'} = "5";
      }

      if (defined($script_record->{'PURIFY_TOOLS'})) {
         $pure_tools = $script_record->{'PURIFY_TOOLS'};
      }

      my $PURIFY_TMP="$TMP_DIR/$script_record->{SCRIPT}_" . timestamp() . "/purify_$$";
      `mkdir -p 777 $PURIFY_TMP` unless (-d $PURIFY_TMP);
      
      $ENV{'PURIFY_TOOLS'} = $pure_tools;
      $ENV{'PURIFY_ARGS'} ="-best-effort -map-dummy-page-green -windows=no -messages=first -chain-length=20 -show-directory=yes -check-debug-timestamps=no";
      $ENV{'PURIFY_CACHE'} = "-always-use-cache-dir -cache-dir=$build_purify/cache";
      $ENV{'PURIFY_VIEW'} = "-view-file=$build_purify/$tester/views/%v.%p.pv";
      $ENV{'PURIFY_LOG'} = "-log-file=$build_purify/$tester/logs/%v.%p.log";
      $ENV{'PURIFY_RUN '} = "-run-at-exit=\"if %z ; then echo \'%v.%p: %e errors, %l+%L bytes leaked.\' | tee $PURIFY_TMP/%v.%p $build_purify/$tester/errors/%v.%p.errors; fi\"";
      
      ## >> $build_purify/errors/%v.%p; fi\"";

      $ENV{'PURIFYOPTIONS'} = $ENV{'PURIFY_CACHE'} .  " " . $ENV{'PURIFY_ARGS'} .  " " . $ENV{'PURIFY_VIEW'} .  " " . $ENV{'PURIFY_LOG'} .  " " . $ENV{'PURIFY_RUN '};
      ## print "PURIFYOPTIONS = " . $ENV{'PURIFYOPTIONS'} . "\n";
      return $PURIFY_TMP;
   }
   return "";
}

## --------------------------------------------------------------------------------
## Function:   do_suite_summary
## Purpose:    counts the not ok's and DIED in the script's log file and makes the
##             appropriate notation in the suite's log file
## Return:     returns nothing
## --------------------------------------------------------------------------------
sub  do_suite_summary{
   my $suite_log = shift;
   my $script_log = shift;
   my $script_record = shift;

   my $num_fail = `$GREP -ch \"not ok\" $script_log`;
   chop $num_fail; ## remove the newline
   my $num_died = `$GREP -chi DIED $script_log`;
   chop $num_died; ## remove the newline

   if ($num_fail ne "0" || $num_died ne "0") {
      `echo \"$script_record->{'SCRIPT'}:FAILED $num_fail DIED $num_died\" >> $suite_log`;
   }
   else
   {
      `echo \"$script_record->{'SCRIPT'}:PASSED\" >> $suite_log`;
   }
}
## --------------------------------------------------------------------------------
## Function:   kill_pids
## Purpose:    given the app's name, looks for all instances and kill -9's it.
## Return:     returns nothing
## --------------------------------------------------------------------------------
sub kill_pids {
   my $app_name = shift;

   my $app_pids=`$UCB_PS | $GREP $app_name | $GREP -v grep`;

   if ($app_pids ne "")
   {
       my (@pids )= split(/\n/,$app_pids); 
       foreach  my $pid_line (@pids)
       {
            my ($user, $pid, $junk) = split( " ",$pid_line); 
            `kill -9 $pid` unless !defined($pid) || $pid eq "";
       }
   }
}

## --------------------------------------------------------------------------------
## Function:   kill_sim
## Purpose:    restart_tester -k's the given simulator and for good measure, kills
##             the optool and dataviewer. Hopefully this will be replaced with a 
##             call to run_prog that will do the killn' for me
## Return:     none
## --------------------------------------------------------------------------------
sub kill_sim {
   my $simulator = shift;

   my $is_started = `$sqa_evx_path/auto_sqa/scripts/run_prog -kill $simulator`;

   $is_started = `/ltx/com/restart_tester -k $simulator`;
   `sleep 60`; # give restart_tester a chance to kill things off

   kill_pids("optool");
   kill_pids("dataviewer");
}

## --------------------------------------------------------------------------------
## Function:   copy_sim_files
## Purpose:    copies errlog.txt and tester_log_detail from the sim. timestamps them
## Return:     none
## --------------------------------------------------------------------------------
sub  copy_sim_files {
   my $sim_dir = shift;
   my $script_log_dir = shift;

   if (-d $sim_dir) {
      my $elogfile = $sim_dir . "/log/errlog.txt";
      my $cp_to_file = $script_log_dir . "/errlog.txt_" . timestamp();

      if (-e $elogfile && -s $elogfile) {
         `cp $elogfile $cp_to_file`;
         `$CHMOD 777 $cp_to_file`;
      }

      $elogfile = $sim_dir . "/user_data/tester_log_detail.h1.xml";
      $cp_to_file = $script_log_dir . "/tester_log_detail.h1.xml_" . timestamp();

      if (-e $elogfile && -s $elogfile) {
         `cp $elogfile $cp_to_file`;
          `$CHMOD 777 $cp_to_file`;
      }
   }
}

## --------------------------------------------------------------------------------
## Function:   link_to_valgrind
## Purpose:    link to the valgrind files as required
## Return:     none
## --------------------------------------------------------------------------------
sub  link_to_valgrind {
   my $script_log_dir = shift;

   if ( -d $script_log_dir ) {
   	  ## read the valgrind directory and find out what's new
      opendir(VAL_LINK, "$valgrind_logs/$tester");
      my @array_of_files = grep(!/^\.\.?$/,readdir(VAL_LINK));
      closedir(VAL_LINK);
      
	  my $found_match = 0;	  
      my $valgrind_errors = 0;   
      foreach my $valgrind_file (@array_of_files) {

         `mkdir -p $script_log_dir/valgrind`;
         `$CHMOD 777 $script_log_dir/valgrind`;
   
         #
         # Link in the valgrind log file
         #
         my $valgrind_name=`basename $valgrind_file`;

         ## stupid basename puts a new line at the end! so strip it
         $valgrind_name =~ s/\s//;
   
   		## check if this file is in the cache
   		$found_match = 0;
   		if (scalar(@valgrind_cache)>0) {
	   		foreach my $cache_element (@valgrind_cache) {
		      	if (defined($cache_element) && $cache_element =~ m/$valgrind_file/)
		      	{
		      		$found_match = 1;
					last;
		        }
	   		}
   		} 
   		if (!$found_match)
        {
	         #
	         # Link in the valgrind log file
	         #
	         if ( -e "$valgrind_logs/$tester/$valgrind_file" )
	         {
	         		my $link_src = "$valgrind_logs/$tester/$valgrind_file";
	               `ln -s $link_src $script_log_dir/valgrind/$valgrind_file`;
	               `$CHMOD 777 $script_log_dir/valgrind/$valgrind_file`;
	                $valgrind_errors=1;
	         }   	
        }	
      }
      if ( $valgrind_errors == 1 ) {
         print "      Found valgrind errors. Saved in $script_log_dir/valgrind\n";
      }
      else
      {
         print "      No valgrind errors\n";
      }
   }
}

## --------------------------------------------------------------------------------
## Function:   link_to_purify
## Purpose:    link to the purify files as required
## Return:     none
## --------------------------------------------------------------------------------
sub  link_to_purify {
   my $purify_link_data = shift;
   my $script_log_dir = shift;

   if ($purify_link_data ne "" && -d $purify_link_data) {
      
      print "Purify data exists at $purify_link_data\n";
      
      opendir(PURIFY_LINK, $purify_link_data);
      my @array_of_files = grep(!/^\.\.?$/,readdir(PURIFY_LINK));
      closedir(PURIFY_LINK);

      my $purify_errors = 0;   
      foreach my $pure_file (@array_of_files) {

         $purify_errors=1;
	 
	 print "makeing dir $script_log_dir/purify\n";
         `mkdir -p $script_log_dir/purify`;
	 
   	 `$CHMOD 777 $script_log_dir/purify`;
   		 
         #
         # Link in the purify pv file
         #
         my $purify_name=`basename $pure_file`;

         ## stupid basename puts a new line at the end! so strip it
         $purify_name =~ s/\s//;
	
	print "current basename = $purify_name\n";
	
         if ( -f "$build_purify/$tester/views/$purify_name.pv" )
         {
	     print "linking $build_purify/$tester/views/$purify_name.pv $script_log_dir/purify/$purify_name.pv \n";
             `ln -s $build_purify/$tester/views/$purify_name.pv $script_log_dir/purify/$purify_name.pv`;
             `$CHMOD 777 $script_log_dir/purify/$purify_name.pv`;
         }
   
         #
         # Link in the purify log file
         #
         if ( -f "$build_purify/$tester/logs/$purify_name.log"  )
         {
	     print "linking $build_purify/$tester/logs/$purify_name.log $script_log_dir/purify/$purify_name.log \n";
             `ln -s $build_purify/$tester/logs/$purify_name.log $script_log_dir/purify/$purify_name.log`;
             `$CHMOD 777 $script_log_dir/purify/$purify_name.log`;
         }
   
         #
         # Link in the purify error file
         #
         if ( -f "$build_purify/$tester/errors/$purify_name.errors" )
         {
	 	print "linking $build_purify/$tester/errors/$purify_name.errors to  $script_log_dir/purify/$purify_name.errors \n";
               `ln -s $build_purify/$tester/errors/$purify_name.errors $script_log_dir/purify/$purify_name.errors`;
               `$CHMOD 777 $script_log_dir/purify/$purify_name.errors`;
         }

      }
      if ( $purify_errors == 1 ) {
         print "      Found purify errors. Saved in $script_log_dir/purify\n";
      }
      else
      {
         print "      No purify errors";
      }
   }
}

## --------------------------------------------------------------------------------
## Function:   do_test
## Purpose:    does the actual starting of run_prog and runs the specified script
## Return:     none
## --------------------------------------------------------------------------------
sub do_test {
   my $script_record = shift;
   my $suite_dir = shift;
   my $program = shift;
   my $suite_log = shift;
   my $script_log = shift;

   ## runtests script
   my $script = "$suite_dir/$script_record->{'SCRIPT'}";

   my $timeout = $script_record->{'TIME_OUT'};
   my $pass_through = $script_record->{'PASS_THROUGH'};

   ## autosqa here
   ## auto sqa isn't supposed to return until all is setup. We use the -debug argument so that
   ## auto sqa just loads and doesn't run after the load
   print "Starting auto_sqa $sqa_evx_path/auto_sqa/scripts/run_prog -target $target -tester $tester $program $pass_through -debug\n";
   my $is_started = `$sqa_evx_path/auto_sqa/scripts/run_prog -target $target -tester $tester $program $pass_through -debug`;
   print "run_prog is started  $is_started \n";
   
   ## do we have a sim? doesn't return unless we do
   print "Looking for the simulator\n";
   my $evxio_grep = detect_sim(1);
   my ($junk, $simulator) = split(/-t /,$evxio_grep); 
   if ($simulator) {
      $simulator =~ s/\n$//;
   }
   print "  Simulator: $simulator\n";
   print "  Script:    $script\n";
   print "  Log:       $script_log\n";
   print "  TimeOut:   $timeout\n";

   $ENV{'GUITEST_TIME_OUT'} = $timeout;
   ## run the test script here doesn't return unless it's done or crashes
   print "Starting the script:\n";
   
   $is_started = system("$PERL/prove  -v $script 2>& 1 | tee $script_log");

   ## add script summary (Pass, Fail) to the suite log
   print "Updating the Suite summary log\n";
   do_suite_summary($suite_log, $script_log, $script_record);
   
   ## clean up autosqa here
   my $synchro_sim = "$ENV{HOME}/synchro_sim/$simulator";

   ## copy the error files out of the sim
   copy_sim_files($synchro_sim, "$results_dir/$script_record->{'SCRIPT'}");
   
   ## kill off the simulator
   print "Making sure $synchro_sim is gone\n";
   kill_sim($simulator);

   print "Removing $synchro_sim\n";
   if (-d $synchro_sim) {
      $is_started = `$RM -rf $synchro_sim`;
   }
} ## end of purify loop

## --------------------------------------------------------------------------------

## --------------------------------------------------------------------------------
## Main Execution Script 


## --------------------------------------------------------------------------------
## ----------------      Start by parsing the incoming parameters
## --------------------------------------------------------------------------------

## parse the arguments here:
parse_params();

## --------------------------------------------------------------------------------
## ----------------      setup the suite's logging and results directories
## --------------------------------------------------------------------------------
if( -d "/opt/ltx/releases/$target/working" )
{
  $arch = "sun4_solaris"; 
  $arch = "i686_linux" if( -d "/etc/rc.d" );
  $build_purify = "/opt/ltx/releases/$target/working/$arch/pure/purify";
  $sqa_evx_path = "/opt/ltx/releases/$target/working/sqa/$arch/sqa_evx";
  $valgrind_logs = "/opt/ltx/releases/$target/$arch/customer/valgrind/logs";
}
else
{
  $arch = "sun4";  
  $arch = "i686" if( -d "/etc/rc.d" );
  $build_purify = "/opt/ltx/releases/$target/$arch/pure/purify";
  $sqa_evx_path = "/opt/ltx/releases/$target/sqa_evx";
  $valgrind_logs = "/opt/ltx/releases/$target/customer/valgrind/logs";
}

## this is the suite's log file as opposed to the $tester/guitest.log or the script's
## log file
my $suite_log = "$results_dir/suite.log";

## where are we going to be putting the results? Make sure it exists
mkdir($results_dir, 0777) unless ( -d $results_dir);
`$CHMOD 777 $results_dir`;

## wipe out any previous suite logs
if (-e $suite_log)
{
   `$RM -f $suite_log`;
}
## make sure we have a blank suite log
`$TOUCH $suite_log`;
`$CHMOD 777 $suite_log`;

## set the environment variable for Test::Harness
$ENV{HARNESS_IGNORE_EXITCODE} = 1;

## read the suite run list here
@runlist = read_run_list("$suite_dir/runlist");

## --------------------------------------------------------------------------------
## ----------------      begin running the suite list
## ----------------      for each script listed in the stuite list do what it says to do:
## --------------------------------------------------------------------------------

foreach my $script_record (@runlist) {

   ## look for other running sims... die if we find any
   ## check if we have a useable script record
   if (detect_sim(0) eq "" && check_record($script_record)) {      

      ## make sure that the tserver is running.
      my $tserver = `$UCB_PS | $GREP tserver | $GREP -v grep`;
      if ($tserver eq "") {
         print "Starting tserver\n";
         my $is_started = system("$sqa_evx_path/guitest/bin/tserver &");
         sleep 3; ## give it a moment to start up;
         $tserver = `$UCB_PS | $GREP tserver | $GREP -v grep`;
         if ($tserver eq "") {
            die "Unable to start the tserver. Test cannot begin.\n";
         }
      }
      ## -program eva or -new
      my $program =  $script_record->{'PROGRAM'};


      ## make sure the log directory and file exits so we can write to it
      ## this is the script log directory to contain all runs of the script
      ## and all the associated files.
      print "Setting up the logging\n";
      my $script_log_dir = set_up_logging($results_dir, $script_record);
      my $script_log = "$script_log_dir/$script_record->{'SCRIPT'}.log";

      ## add the purify files if necessary. we will copy the files into here... ?
      print "Setting up purify/valgrind files\n";
      my $purify_link_data = set_up_purify($script_log_dir, $script_record);
	  if ($purify_flag eq "-valgrind")
	  {
	  	set_up_valgrind($script_record);
	  }
	  
      ## stupid way of doing a do while loop. But, we want to run the do_test
      ## at least once. 
      my $loop = 1;
      while ( $loop > 0 )
      {
         $loop = 0; ## no more looping

         ## if we're in purify mode and we're supposed to loop through the
         ## PURIFY_TOOLS, then do it here
         if ($purify_flag eq "-purify" && $script_record->{'PURE_LOOP'} eq "yes") {
            ## reset the purify_tools environment variable
            $loop = reset_purify_tools($script_record);
         }  
         
	 ## exec tools can't run under purify for now. If you try, then they don't spawn and we
	 ## wait at the error tool. We'll create an environment variable to tell our scripts
         ## that this is purified
	 if ($purify_flag eq "-purify")
	 {
	 	$ENV{'GUITEST_PURIFIED'} = 1;
	 }
         ## start auto sqa and run the script
         do_test($script_record, $suite_dir, $program, $suite_log, $script_log);
      }
      
      ## if we're purifing then create our links
      link_to_purify($purify_link_data, $script_log_dir) if $purify_link_data ne "";
      ## if we're valgrinding then create our links
      link_to_valgrind($script_log_dir) if $purify_flag eq "-valgrind";
   }
}

## should only need to kill the tserver after we're done
print "Killing the TServer\n";
kill_pids("tserver");

print "Updating the Guitest.log file with the Suite's results\n";
## all scripts for this suite and test have completed
## so update guitest.log appropriately
`$TOUCH $log` unless (-e $log);
`$CHMOD 777 $log`;

## b/c we print FAILED: when we print the DIED, we'll catch that
## either happened w/ this grep
my $test_result = `$GREP -chi FAILED $suite_log`;
chop $test_result; ## remove the newline

if ($test_result ne "0") {
   `echo \"$suite: Failed\" >> $log`;
}
else
{
   `echo \"$suite: Passed\" >> $log`;
}


1;



