#!/usr/local/bin/perl
# 
#/***********************************************************************
#                        SCCS    INFO                                 
# 
#        MODULE          : check_envision.pl                
#        VERSION NO.     : 1.2
#        FILE CREATED    : 09/23/11 11:19:32
#        PREVIOUS DELTA  : 05/01/04 05:47:35
#        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.check_envision.pl
#        copyright          Texas Instruments, Inc.
# 
# ***********************************************************************/
#
#/***********************************************************************/
#/***                    TI Standard Program Template                 ***/
#/***                                                                 ***/
#/***                    File Name:  check_envision.pl                ***/
#/***                                                                 ***/
#/***                                                                 ***/
#/***      Revision History:                                          ***/
#/***        1.1     03/20/04    First SCCS release of check_envision ***/
#/***        1.2     05/01/04    Updates from Holman in April         ***/
#/***                                                                 ***/
#/***********************************************************************/
################################################################################
#
#   check_envision.pl
#
#   Check enVision status (processes etc.).
#
#   Tab settings: 4 spaces
#
#   HISTORY:
#       $VERSION = "1.00 2004-02-17"; # Michael Holman LTX
#       - Original
#       $VERSION = "1.10 2004-03-05"; # Michael Holman LTX
#       - Add check for c++filt.
#       - Handle simulation.
#       - Add remote host capability.
#       - Remove unused tester type code.
#       - Return code restricted to 8 bits since this is all we can easily get.
#       - Add spawning of self via rbreed to get state of ltx processes.
#       - Many other enhancements.
#       $VERSION = "1.11 2004-03-11"; # Michael Holman LTX
#       - Return ENVISION_CONFIG_ERROR if tester doesn't exist.
#       - Tweak help and error messages.
#       - Changed CEX to use user_info -all instead of program_loaded to get
#         more info.
#       - Added start_epoch_time XML field to allow relating events in different
#         logs to the same program load.
#       - Add display of some cex-obtained data.
#       - Add verification that enVision is ok by its response to cex cmds. Now
#         returns ENVISION_ERROR if there is a problem detected this way.
#       - Changed -check option to -idle.
#       - Added output control options -file, -out.
#       $VERSION = "1.12 2004-03-18"; # Michael Holman LTX
#       - Added check for extraneous (rogue) processes.
#       - Improved output control.
#       - Added some help information.
#       $VERSION = "1.13 2004-03-19"; # Michael Holman LTX
#       - Changed default log file to not use tester_log_detail.
#       - Fixup rogue check for rbreed process (no particular expected user).
my      $VERSION = "1.14 2004-03-26"; # Michael Holman LTX
#       - Log file back-checking now working.
#       - Added the time that this program starts in the logs so that the various
#         stack dumps etc. can be corelated.
#       - Changed start_epoc_time tag to epoch_time and added subsections for
#         checker (the time this program starts), envision (start time),
#         errors_since (if specified via -during, check logs for errors since
#         this time; only appears if -during is specified).
#       - Added code to avoid cex error when $TESTER is not set to LTX liking.
#         cex should be modified to ignore this environment variable and use
#         $LTX_TESTER_TYPE instead.
#       - Now uses date/time of load log file if the start time is unavailable
#         (no progrma loaded or error obtaining info).
#       - Added pass-back of bad process list from spawned ltx copy.
# 
################################################################################

my ($MODULE_PATH, $MODULE_NAME) = $0 =~ /(.*\/)*(.*)/;
push(@INC, $MODULE_PATH);
if ($ENV{LTX_PERL_MOD_PATH}) { push(@INC, $ENV{LTX_PERL_MOD_PATH}); }

use strict;
use POSIX;

# return codes
my $FAIL_EXIT_STATUS        = 0xFF; # problem running the program
my $NO_PROGRAM_LOADED       = 0x80; # indicates that no program is loaded - duh!
my $PROCESS_MISSING_LTX     = 0x40; # indicates that one or more ltx processes are not running
my $PROCESS_MISSING_USER    = 0x20; # indicates that one or more user processes are not running
my $ENVISION_CONFIG_ERROR   = 0x10; # enVision is not correctly configured on this node
my $ENVISION_ERROR          = 0x08; # something is wrong with enVision besides what is seen in process states
my $PROCESS_BAD_LTX         = 0x04; # indicates that one or more ltx processes are in a bad state, or a rogue found with -extra
my $PROCESS_BAD_USER        = 0x02; # indicates that one or more user processes are in a bad state
my $PROCESS_BAD_OPT         = 0x01; # indicates that one or more optional processes are in a bad state
my $PROCESS_ROGUE           = $PROCESS_BAD_USER; # rogue process found
my $ENV_HAD_FATAL_ERRORS    = $ENVISION_ERROR; # fatal errors found for current load in errlog file
my $ENV_HAD_CRASH_ERRORS    = $ENVISION_ERROR; # crashes found for current load in tester_log_detail file

# Note that tags in <> are replaced by replaced_tags routine
# The process data obtainable limits the argument string to the first PRARGSZ characters
# which currently is only 80 characters (79 + nul probably).
# Processes marked as user ltx need not literally be ltx.
my %EV_PROCESS_TABLE =
(
    Ev_exec     =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => 'Ev_exec.*?\+H',
        cmd_sim     => 'Ev_exec.*?\+S',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'loaded',
    },
    EIM_Proc    =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'Ev_exec.*?-tester\s+<tester_name>.*?-foreman',
        cmd_sim     => '', # not normally used (but it is possible)
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    envif   =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => 'envif.*?-tname\s+<tester_name>',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'loaded',
    },
    evxio   =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'evxio-<tester_name>',
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    fileio  =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => 'fileio.*?-tester\s+<tester_name>',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'loaded',
    },
    nicif   =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'nicif-<tester_name>.*?-t\s+<tester_name>',
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    nicmond =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'nicmond-<tester_name>',
        idle_fn     => 'poll|wait',
        user        => 'ltx',
    },
    pifcomm =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'pifcomm-<tester_name>\s+-t\s+<tester_name>',
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    rbreed  =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => '.*?rbreed\s+<tester_name>',
        cmd_sim     => '', # seems to be not required in sim
        idle_fn     => 'poll|read', # !!! enVision seemed to be ok one time with this stuck in read!
        user        => '',
    },
    tc_sun  =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'tc_sun.*?-t\s+.*?<tester_name>',
        cmd_sim     => '', # not used in sim
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    tcif    =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'tcif-<tester_name>',
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    tpa_server  =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => '.*?tpa_server\w+',
        cmd_sim     => '.*?tpa_server',
        idle_fn     => 'poll|pause|read', # see pause in sim (perhaps it should be different for sim)
        user        => '<user>',
        usage       => 'loaded',
    },
    dlog    =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'dlog-<tester_name>\s+-t\s+<tester_name>',
        idle_fn     => 'poll',
        user        => 'ltx',
    },
    tad     =>
    {
        code        => { not_running => $PROCESS_MISSING_LTX, bad_state =>  $PROCESS_BAD_LTX },
        cmd         => 'tad-<tester_name>\s+-t\s+<tester_name>',
        cmd_sim     => '', # not used in sim
        idle_fn     => 'poll|sigsuspend',
        user        => 'ltx',
    },
    # selected 'core' tools
    errorTool   =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => 'errorTool.*?-tester\s+<tester_name>\s+-hd\s+<head>',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'loaded',
    },
    led     =>
    {
        code        => { not_running => $PROCESS_MISSING_USER, bad_state =>  $PROCESS_BAD_USER },
        cmd         => 'led.*?-tester\s+<tester_name>',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'loaded',
    },
    # selected 'optional' tools
    optool  =>
    {
        code        => { not_running => 0, bad_state =>  $PROCESS_BAD_OPT },
        cmd         => 'optool -head <head>',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'optional',
    },
    dataviewer  =>
    {
        code        => { not_running => 0, bad_state =>  $PROCESS_BAD_OPT },
        cmd         => 'dataviewer\s+.*?-tester', # typically due to PRARGSZ limit cannot see the tester string!
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'optional',
    },
    breakTool   =>
    {
        code        => { not_running => 0, bad_state =>  $PROCESS_BAD_OPT },
        cmd         => 'breakTool',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'optional',
    },
    binTool     =>
    {
        code        => { not_running => 0, bad_state =>  $PROCESS_BAD_OPT },
        cmd         => 'binTool',
        idle_fn     => 'poll',
        user        => '<user>',
        usage       => 'optional',
    },
    # others to consider: dpro_lite.sim flowTool C++TestTool specTool levelsTool MicroFlowTool PatternSequenceTool ObjectProcessor EV_ObjectManager
);


my $LTX_DIR         = '/opt/ltx';
my $LTXHOME         = "$LTX_DIR/ltx_os";
my $HOME            = $ENV{HOME};
my $TESTERS_PATH    = "$LTXHOME/testers";
my $PSTACK_CMD      = '/usr/proc/bin/pstack';
my $PS_CMD          = 'ps';
my $CEX_CMD         = "$LTXHOME/com/cex";
my $CPP_FILTER_CMD  = 'c++filt';
my $SUN_BIN_PATH    = '/opt/SUNWspro/bin';
my $GNU_BIN_PATH    = '/usr/bin';
my $RBREED_CMD      = "$LTXHOME/com/rbreed";
my $LOG_FILE_BASE_NAME     = 'check_envision_detail';
my $LTX_LOG_FILE_BASE_NAME = 'tester_log_detail';
my $LTX_ERR_LOG_FILE_NAME  = 'errlog.txt';
my $TAG_LOG_FILE_NAME      = "<testers_path>/<tester_name>/user_data/$LOG_FILE_BASE_NAME.h<head>.xml";
my $TAG_LTX_LOG_FILE_NAME  = "<testers_path>/<tester_name>/user_data/$LTX_LOG_FILE_BASE_NAME.h<head>.xml";
my $TAG_ERR_LOG_FILE_NAME  = "<testers_path>/<tester_name>/log/$LTX_ERR_LOG_FILE_NAME";
my $SECS_PER_DAY    = 86400; # actually closer to 86400.002 but who's counting
my $LTX_LOAD_LOG_FILE_NAME = 'ObjectProcessor_LOAD.log';
my $TAG_LTX_LOAD_LOG_FILE_NAME = "<testers_path>/<tester_name>/log/$LTX_LOAD_LOG_FILE_NAME";


my $EvRelease = $ENV{TARGET_NAME};
if (!defined($EvRelease))
{   my $evdir = `\ls -l $LTXHOME`;
    ($EvRelease) = $evdir =~ m|.*releases/(\w+)/|;
}


# try to find the C++ filter command to demangle function names in pstack output
my $CppFilterCmd    = '';
#if (`/usr/bin/which $CPP_FILTER_CMD 2>&1` !~ /^no/)
#{  $CppFilterCmd = $CPP_FILTER_CMD; # its in the user's path
#}
if (-e "$SUN_BIN_PATH/$CPP_FILTER_CMD")
{   $CppFilterCmd = "$SUN_BIN_PATH/$CPP_FILTER_CMD";
}
elsif (-e "$HOME/bin/$CPP_FILTER_CMD")
{   $CppFilterCmd = "$HOME/bin/$CPP_FILTER_CMD";
}
elsif (-e "./$CPP_FILTER_CMD")
{   $CppFilterCmd = "./$CPP_FILTER_CMD";
}

# allow super-user privilage on a restricted set of commands (in this case pstack)
my $SudoCmd = '';


# option default values
my $TesterName = '';
my $Simulator = 0;
my $Head = 1;
my $Verbose = 0;
my $Debug = 0;
my $Quiet = 0;
my $ExpectLoaded = 0;
my $SnapShot = 0;
my $OutputMode = 'fbcemrs';
my $IdleStateCheck = 0;
my $IdleStateCheckTimeout = 3; # timeout in seconds for trying to get an idle state stack dump
my $RemoteHostName = '';
my $CmdPrefix = '';
my $NoBreed = 0;
my $ImLTXUser = 0;
my $ActualUser = $ENV{USER} ;
if (!$ActualUser) { chomp($ActualUser = `/usr/ucb/whoami`); }
my $User = $ActualUser;
my $Host = `/bin/hostname`;
chomp $Host;
my $TesterLogFile = '';
my $ExtraneousProcCheck = 0;
my $LogFileSizeLimit = 1000000;
my $During = ''; # to change the epoch


#operational variables
my $ExitStatus          = 0;
my $ProcOkCount         = 0;
my $ProcAttemptExamCount= 0;
my $ProcRunningCount    = 0;
my $ProcTotalCount      = 0;
my $IdleStateCheckInterval = 0.005; # time in seconds between pstack attempt for -idle
my $Arguments           = '';
for (@ARGV) { $Arguments .= $_ . ' '; }
my $ProgramName         = '';
my $ProgramPath         = '';
my $ProgramUser         = '';
my %enVisionInfo        = ();
my $ProgramRunning      = 0;
my $LookForRogues       = 0;
my @BadProcList         = ();
my @MissingProcList     = ();
my @RogueProcList       = ();
my @FatalErrorList      = ();
my @ProcCrashList       = ();
my $Usage;
my $MyStartEpochTime    = time;
my $ChkSinceEpochTime   = 0;
my $TesterType          = $ENV{LTX_TESTER_TYPE};
if (!defined($TesterType))
{   $TesterType = $ENV{TESTER};
    if ($TesterType ne 'DNT' && index($TesterType, 'VX') < 0)
    {   $TesterType = '';
    }
}

#-------------------------------------------------------------------------------
# set_usage
sub set_usage
{
$Usage = <<EOU;
________________________________________________________________________________
Usage: $MODULE_NAME [<options>]

Version: $VERSION

This program checks to see if enVision is running normally. It returns an exit
status that indicates problems found. The exit code is 0 if no problems are
detected. Otherwise it is a bit field with each bit indicating a type of
problem. It can also report information to stdout.

Command line options:

    -help           - Help: print this message
    -during str     - Check log files going back the specified amount of time.
                      By default log files are checked for errors since the
                      time of the last enVision program load. Specifically, the
                      crash log file is checked for enVision process crashes and
                      the error log file is checked for fatal errors. The string
                      argument specifies any combination of weeks, days, hours,
                      minutes, and seconds using the format:
                      [<weeks>w][<days>d][<hours>h][<minutes>m][<seconds>s]
                      Examples: 1w, 2d12h, 30m
                      If the string contains 'n' then the logs are not checked.
    -e[xtra]        - Perform extraneous (rogue) process check to see if other
                      user's enVision processes are running on this node.
                      Only appropriate when it is certain the other users should
                      not have enVision processes running. If rogue processes
                      are found the exit status will indicate user process bad,
                      error messages are printed if not in quiet mode and the
                      enVision status log will report the number of rogues found.
    -f[ile] path    - Specify the log file path and file name. Defaults to:
                      $TAG_LOG_FILE_NAME
                      The path can contain certain tags that are replaced with
                      their associated values; these are:
                      <tester_name>  = tester name string
                      <testers_path> = absolute path to LTX testers directory
                      <tester_type>  = tester type string
                      <user>         = user name
                      <head>         = head number
                      <host>         = host name
    -head int       - Specify the tester head number. Default is $Head.
    -i[dle]         - Verify that running process are in an expected idle state.
                      This causes the program to repeatedly perform pstacks
                      until it finds one that shows the expected state. It will
                      keep trying until the timeout expires (see -timeout).
                      Unless otherwise specified (via -nobreed) this option
                      will cause a copy of this program to be invoked via the
                      rbreed command so that it can run under the 'ltx' user
                      account. This allows process checking on these processes
                      which is not otherwise possible due to permissions.
                      If any processes are not in an expected state their pstack
                      information is logged or if -snap is specified they are
                      logged even if in a good state. The log will indicate
                      if the process is in a normal or bad state. The output for
                      logging is affected via -out and -file.
    -l[oaded]       - Expect a program to be loaded; an error if not. By default
                      it is not required that a program be loaded to report a
                      good status for enVision. If this option is specified then
                      not only is a check made for a loaded program but certain
                      processes associated with a program being loaded must also
                      be running. This will also affect the processes examined
                      via the -idle option.
    -ltx time       - For internal use by this program when invoking a copy via
                      the rbreed command. Also sets the -nobreed option. The time
                      argument is used to convey the starting time of the
                      invoking program. DO NOT USE THIS OPTION!
    -limit num      - Set the log file size limit in bytes. Default: $LogFileSizeLimit
    -nobreed        - Do not invoke a copy of this program via the rbreed
                      command. If specified by a user from a normal account then
                      the ltx processes cannot be examined other than to see if
                      they are running. If the program is invoked from the ltx
                      account this option may be used to prevent duplication of
                      effort. However, on some systems even under the ltx account
                      the actual account names used for process may differ.
    -o[ut] mode     - Specify the output mode for process information from -snap,
                      -idle and other operations. The data is logged in XML
                      format. The mode string specifies what to do with the data
                      as well as options for additional data. By default only
                      process errors are logged. A status summary can also be
                      generated and several options control addition data for
                      status summary. The mode string can be a combination of
                      letters (e.g. forbms; default is $OutputMode):
                      b = add bad process/user names to status summary.
                      c = add crashes to status summary.
                      e = add fatal errors to status summary.
                      f = log to the enVision crash log file.
                      m = add missing process names to status summary.
                      n = no output (all other letters are ignored).
                      o = log to stdout.
                      r = add rogue process/user names to status summary.
                      s = log enVision status summary if error or -idle.
                      S = log enVision status summary always.
    -q[uiet]        - Do not print anything at all (except help). Supercedes
                      -verbose. The log file is still written if enabled.
    -r[emote] str   - Specify a remote host name.
    -s[nap]         - Make a snap-shot of all enVision process stacks. If used
                      with -idle then the snap-shot is taken after trying to
                      obtain a good process state. Without this option -idle
                      will only log stack traces for processes that do not
                      achieve the expected state.
    -t[ester] str   - Specify the tester name. Defaults to the host name, or if
                      that does not exist in the testers directory it defaults
                      to the default simulator name <user name>_sim. It is an
                      error if the tester link does not exist.
    -timeout secs   - Specify the process check timeout. Default is $IdleStateCheckTimeout.
                      Granularity is in whole seconds.
    -type str       - Specify the tester type.
    -u[ser] str     - Specify user name. If the user name differs from the
                      user invoking the program then the -idle and -snap
                      options will be unable to get stack information for the
                      user processes though the ltx process can be examined.
                      If the enVision user differs from the user invoking this
                      program and the -user option is omitted then there will be
                      errors reported indicating that the user enVision
                      processes are not running.
    -v[erbose]      - Print extra information.
________________________________________________________________________________

The output displays the number of processes running out of an expected total for
the given expected conditions. This count will vary depending on whether the
-loaded option is specified and also whether optional processes are running.
If the -idle option is specified the number of processes in the expected state
versus the total that can be checked is also reported. Otherwise it will report
0 out of 0 (0/0). These process runnin and checked counts are given separately
for the enVision user and the ltx account (which may be under a different name
than 'ltx'). If the invoking user is not the same as the enVision user then it
is not possible to obtain pstack information for the user processes though it is
still possible for the ltx processes.

The 'enVision Time' value is a number representing the time the last program
load was made by enVision. It can be used to correlate events in log files. The
time is the number of seconds in the current epoch (since 1 January 1970).
________________________________________________________________________________
EOU
;
}


sub usage
{   if (!$Quiet)
    {   print "$Usage\n\n";
        print "\n";
        print_table();
    }
}


$SIG{ 'INT' } = \&catch_interrupt;
sub catch_interrupt
{   print STDERR "\nNOTICE: Interrupted by user!\n";
    exit $FAIL_EXIT_STATUS;
}


&set_usage;



#-------------------------------------------------------------------------------
# Get command line options and file name argument
while (@ARGV)
{
    my $arg = shift @ARGV;
    if    ($arg =~ /^-help/)        { $Quiet = 0; &usage; exit $FAIL_EXIT_STATUS; }
    elsif ($arg =~ /^-debug/)       { $Debug++; $Verbose++; }
    elsif ($arg =~ /^-during/)      { $During = shift @ARGV; }
    elsif ($arg =~ /^-head/)        { $Head = shift @ARGV; }
    elsif ($arg =~ /^-limit/)       { $LogFileSizeLimit = shift @ARGV; }
    elsif ($arg =~ /^-ltx/)         { $MyStartEpochTime = shift @ARGV; $ImLTXUser++; $NoBreed++; }
    elsif ($arg =~ /^-nobreed/)     { $NoBreed++; }
    elsif ($arg =~ /^-timeout/)     { $IdleStateCheckTimeout = shift @ARGV; }
    elsif ($arg =~ /^-type/)        { $TesterType = shift @ARGV; }
    elsif ($arg =~ /^-e(xtra)?/)    { $ExtraneousProcCheck++; }
    elsif ($arg =~ /^-f(ile)?/)     { $TesterLogFile = shift @ARGV; }
    elsif ($arg =~ /^-i(dle)?/)     { $IdleStateCheck++; }
    elsif ($arg =~ /^-l(oaded)?/)   { $ExpectLoaded++; }
    elsif ($arg =~ /^-o(ut)?/)      { $OutputMode = shift @ARGV; }
    elsif ($arg =~ /^-q(uiet)?/)    { $Quiet++; }
    elsif ($arg =~ /^-r(emote)?/)   { $RemoteHostName = shift @ARGV; }
    elsif ($arg =~ /^-s(nap)?/)     { $SnapShot++; }
    elsif ($arg =~ /^-t(ester)?/)   { $TesterName = shift @ARGV; }
    elsif ($arg =~ /^-u(user)?/)    { $User = shift @ARGV; }
    elsif ($arg =~ /^-v(erbose)?/)  { $Verbose++; }
    else
    {   &usage;
        print STDERR "Unrecognized argument: $arg\n";
        exit $FAIL_EXIT_STATUS;
    }
}


select(STDERR); $| = 1;     # make unbuffered
select(STDOUT); $| = 1;     # make unbuffered

if ($Debug)
{   print STDERR "DEBUG: C++ filter command: '$CppFilterCmd'\n";
}

if (!$TesterName)
{
    if (-e "$TESTERS_PATH/$Host")
    {   # hardware tester
        $TesterName = $Host;
    }
    else
    {   # default simulator
        $TesterName = $User . '_sim';
    }
}
elsif (!-e "$TESTERS_PATH/$TesterName")
{   print STDERR "ERROR: Specified tester '$TesterName' does not exist!\n";
    exit $ENVISION_CONFIG_ERROR;
}
if (!$Quiet && !$ImLTXUser)
{   print "Tester Name: $TesterName\n";
}

# log file name
if (!$TesterLogFile)
{   $TesterLogFile = $TAG_LOG_FILE_NAME;
}
$TesterLogFile = replace_tags($TesterLogFile);
if (eval_path($TesterLogFile) eq eval_path(replace_tags($TAG_LTX_LOG_FILE_NAME)))
{   print STDERR "ERROR: Forbidden log file: $TesterLogFile\n";
    exit $FAIL_EXIT_STATUS;
}
# manage log file so that it can't grow forever
my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,$atime,$mtime,$ctime,$blksize,$blocks) = stat($TesterLogFile);
if ($size > $LogFileSizeLimit)
{
    my $savename = $TesterLogFile;
    $savename =~ s/\.xml$/.old.xml/;
    if (-e $savename)
    {   if (!unlink($savename))
        {   print STDERR "ERROR: Cannot remove old log file: $savename\n";
            disable_file_log();
            $savename = ''; # use as a flag so we don't get double error msgs
        }
    }
    if ($savename && -e $TesterLogFile && !rename($TesterLogFile, $savename))
    {   print STDERR "ERROR: Cannot rename log file: $TesterLogFile\n";
        disable_file_log();
    }
}
if ($Quiet)
{   $Verbose = 0; # quiet has priority
    $OutputMode =~ s/o//g; # allow only file logging
}
if ($OutputMode =~ /n/)
{   $OutputMode = 'n'; # turn off all logging
}
if ($RemoteHostName)
{   $CmdPrefix = "rsh $RemoteHostName ";
}
# kludge because cex uses $TESTER which may not be correct on some systems
if (!$TesterType)
{   $CmdPrefix .= "unset TESTER; export TESTER; ";
}
if ($TesterName =~ /_sim$/)
{   $Simulator++;
}
if (!$RemoteHostName && !-e "$LTXHOME/com" || !-e $TESTERS_PATH)
{   print STDERR "ERROR: enVision is not properly configured on node: \n";
    exit $ENVISION_CONFIG_ERROR;
}



# to access ltx-generated processes use the rbreed service
my $RBreedMeCmd = '';
if ($IdleStateCheck && !$NoBreed)
{   my $FullModulePath = absolute_real_dir_path($MODULE_PATH) . "/$MODULE_NAME";
    # strip out any remote node option
    $Arguments =~ s/-r(emote)?\s+\w+\s*//g;
    # strip out user option
    $Arguments =~ s/-u(ser)?\s+\w+\s*//g;
    # compress space
    $Arguments =~ s/\s+/ /g;
    $Arguments =~ s/\s$//g;
    $RBreedMeCmd = "$RBREED_CMD $Host $FullModulePath $MODULE_NAME-spawn $Arguments -ltx $MyStartEpochTime";
}



#-------------------------------------------------------------------------------
# main
my $FilePerms = 0666; # need that leading zero because its an octal bitmask
umask $FilePerms;

if (!$ImLTXUser)
{
    if ($During)
    {   my $epoch_offset = 0;
        if (index($During, 'n') >= 0) { $ChkSinceEpochTime = -1; } # don't check log files
        else
        {
            if ($During =~ /(\d+)w/) { $epoch_offset += $SECS_PER_DAY * 7 * $1; } # weeks
            if ($During =~ /(\d+)d/) { $epoch_offset += $SECS_PER_DAY * $1; } # days
            if ($During =~ /(\d+)h/) { $epoch_offset += 60 * 60 * $1; } # hours
            if ($During =~ /(\d+)m/) { $epoch_offset += 60 * $1; } # minutes
            if ($During =~ /(\d+)s/) { $epoch_offset += $1; } # seconds
            $ChkSinceEpochTime = $MyStartEpochTime - $epoch_offset;
            if ($Debug) { print STDERR "DEBUG: During: $epoch_offset; Since: $ChkSinceEpochTime\n"; }
        }
    }
    # Change log file permissions just in case since if not wide open the ltx
    # process won't be able to write it.
    if (-e $TesterLogFile) { chmod($FilePerms, $TesterLogFile); }
    if ($Verbose) { print "enVision Release: $EvRelease\n"; }
    if (!$Quiet && $User ne $ActualUser) { print "Invoked by User: $ActualUser\n"; }
    # get information on program
    for (split "\n", `$CmdPrefix$CEX_CMD -tester $TesterName -head $Head -command user_info -all`)
    {   if    (/Program Name\s*:\s*(\w+)/)      { $ProgramName = $1; }
        elsif (/Program Path\s*:\s*(.+)/)       { $ProgramPath = $1; }
        elsif (/Time Started\s*:\s*([0-9.]+)/)  { $enVisionInfo{StartTime} = $1; }
        elsif (/Username\s*:\s*(\w+)/)          { $ProgramUser = $1; }
        elsif (/Display\s*:\s*(\w+)/)           { $enVisionInfo{Display} = $1; }
    }
    $enVisionInfo{Running} = 0;
    for (split "\n", `$CmdPrefix$CEX_CMD -tester $TesterName -head $Head -command status -tc`)
    {   if    (/Power\s*:\s*(.+)/)          { $enVisionInfo{Power} = $1; }
        elsif (/OS\s*:\s*(.+)/)             { $enVisionInfo{OS} = $1; }
        elsif (/Running\s*:\s*(.+)/)        { $enVisionInfo{Running} = $1; if ($1 =~ /Yes/i) { $ProgramRunning++; } }
        elsif (/Debugging\s*:\s*(.+)/)      { $enVisionInfo{Debugging} = $1; }
        elsif (/Automode\s*:\s*(.+)/)       { $enVisionInfo{Automode} = $1; }
        elsif (/Locked\s*:\s*(.+)/)         { $enVisionInfo{Locked} = $1; }
        elsif (/Program\s*:\s*(.+)/)        { $enVisionInfo{Program} = $1; }
        elsif (/Status\s*:\s*(.+)/)         { $enVisionInfo{Status} = $1; }
    }
    if (!defined($enVisionInfo{StartTime} || !$enVisionInfo{StartTime}))
    {   # no program loaded or cannot get start time so get start time from most recent load
        my $load_log_file = replace_tags($TAG_LTX_LOAD_LOG_FILE_NAME);
        if (-e $load_log_file)
        {   my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,$atime,$mtime,$ctime,$blksize,$blocks) = stat($load_log_file);
            $enVisionInfo{StartTime} = $atime;
            if (!$Quiet)
            {   print "NOTICE: Getting start time from load log file.\n";
            }
        }
    }
    # make sure we are able to get info back from enVision
    if (!$ProgramUser || !defined($enVisionInfo{Status}))
    {   if ($ExpectLoaded)
        {   if (!$Quiet) { print STDERR "ERROR: Cannot read data from enVision\n"; }
            $ExitStatus |= $ENVISION_ERROR;
        }
    }
    else
    {
        if (defined($enVisionInfo{StartTime}) && $ChkSinceEpochTime == 0)
        {   $ChkSinceEpochTime = $enVisionInfo{StartTime};
        }
        if ($ProgramRunning && $IdleStateCheck)
        {   $IdleStateCheck = 0;
            $Arguments =~ s/-i(dle)?\s+\w+\s*//g; # instruct spawned copy not to do idle check also
            if (!$Quiet) { print STDERR "ERROR: Program is running; expecting idle state\n"; }
            $ExitStatus |= $ENVISION_ERROR;
        }
        if (!$Quiet)
        {   printf "Program Name: %s\n", $ProgramName ? $ProgramName : '-none-';
            print  "Program Path: $ProgramPath\n" .
                   "Program User: $ProgramUser\n" . # in case this script is invoked by a different user
                   "enVision Time: $enVisionInfo{StartTime}\n" .
                   "Status: $enVisionInfo{Status}\n" .
                   "Program Running: $enVisionInfo{Running}\n";
        }
        # check if a program is loaded (valid only if the above is ok)
        if ($ProgramName)
        {   # program is loaded so we can do some extra checking
            # Need to detect if the program is still in the process of loading. The Status
            # obtained above shows "Ready" before the program is fully loaded and may not
            # agree with the optool displayed string.
            if ($ExpectLoaded && !$ProgramRunning)
            {   # Can check for some critical active objects
                # Note that this will fail unless the program is fully loaded
                for (split "\n", `$CmdPrefix$CEX_CMD -tester $TesterName -head $Head -command list_active_objects`)
                {   if    (/Adapter Board\s*:\s*(\w+)/) { $enVisionInfo{Adapter} = $1; }
                    elsif (/Binmap\s*:\s*(.+)/)         { $enVisionInfo{Binmap} = $1; }
                    elsif (/Flow\s*:\s*(.+)/)           { $enVisionInfo{Flow} = $1; }
                }
                print  "Adapter   : $enVisionInfo{Adapter}\n" .
                       "Binmap    : $enVisionInfo{Binmap}\n" .
                       "Flow      : $enVisionInfo{Flow}\n";
                if (!defined($enVisionInfo{Adapter}) || !defined($enVisionInfo{Binmap}) || !defined($enVisionInfo{Flow}))
                {   if (!$Quiet) { print STDERR "ERROR: Cannot read program object data from enVision\n"; }
                    $ExitStatus |= $ENVISION_ERROR;
                }
            }
        }
        elsif ($ExpectLoaded)
        {   # its an error if not loaded when we expected a program to be loaded
            if (!$Quiet) { print STDERR "ERROR: Expected a program to be loaded\n"; }
            $ExitStatus |= $NO_PROGRAM_LOADED;
        }
    }
}
if (!$Quiet)
{   print "User: $User\n";
}
$ExitStatus |= check_processes();
if ($ExtraneousProcCheck)
{   $LookForRogues++;
    $ExitStatus |= check_processes();
}
if (!$ImLTXUser)
{
    $ExitStatus |= exam_tester_log_file();
    $ExitStatus |= exam_errlog_file();
}
if (!$Quiet)
{   printf "Processes running: $ProcRunningCount/$ProcTotalCount\n";
    printf "Processes checked: $ProcOkCount/$ProcAttemptExamCount\n";
    if ($#RogueProcList >= 0)
    {   printf "Rogue Processes: %d\n", $#RogueProcList+1;
    }
    if ($#ProcCrashList >= 0)
    {   printf "Crashes        : %d\n", $#ProcCrashList+1;
    }
    if ($#FatalErrorList >= 0)
    {   printf "Fatal errors   : %d\n", $#FatalErrorList+1;
    }
}
my $BadProcPassBackFile = "/tmp/$MODULE_NAME.$MyStartEpochTime";
if ($RBreedMeCmd)
{   
    if ($Debug) { print STDERR "DEBUG: Spawning: $RBreedMeCmd\n"; }
    $ExitStatus |= system($RBreedMeCmd);
    if (-e $BadProcPassBackFile)
    {   if (open(BAD_PROC_FILE, $BadProcPassBackFile))
        {   while (<BAD_PROC_FILE>) { push @BadProcList, $_; }
            close(BAD_PROC_FILE);
            unlink($BadProcPassBackFile);
        }
    }
}

if (!$ImLTXUser)
{
    my $ev_status_msg .= sprintf "enVision status: %sOk - code 0x%02.2X\n", ($ExitStatus != 0 ? "NOT " : ""), $ExitStatus;
    if (!$Quiet)
    {   print $ev_status_msg;
    }
    if ($OutputMode =~ /S/ || (($IdleStateCheck || $ExitStatus != 0) && $OutputMode =~ /s/))
    {
        my $dump_data =
        "    <envision_state>\n" .
        "        Program Name: $ProgramName\n" .
        "        Program Path: $ProgramPath\n" .
        "        Program User: $ProgramUser\n" . # this is logged in case this script is invoked by a different user
        "        Status: $enVisionInfo{Status}\n" .
        "        Running: $enVisionInfo{Running}\n" .
        "        $ev_status_msg";
        $dump_data .= "    </envision_state>\n";
        if ($#BadProcList >= 0 && $OutputMode =~ /b/)
        {   $dump_data .= "    <bad_processes>\n";
            for (@BadProcList) { $dump_data .= "        " . $_; }
            $dump_data .= "    </bad_processes>\n";
        }
        if ($#MissingProcList >= 0 && $OutputMode =~ /m/)
        {   $dump_data .= "    <missing_processes>\n";
            for (@MissingProcList) { $dump_data .= "        " . $_; }
            $dump_data .= "    </missing_processes>\n";
        }
        if ($#RogueProcList >= 0 && $OutputMode =~ /r/)
        {   $dump_data .= "    <rogue_processes>\n";
            for (@RogueProcList) { $dump_data .= "        " . $_; }
            $dump_data .= "    </rogue_processes>\n";
        }
        if ($#ProcCrashList >= 0 && $OutputMode =~ /c/)
        {   $dump_data .= "    <crashes>\n";
            for (@ProcCrashList) { $dump_data .= "        " . $_; }
            $dump_data .= "    </crashes>\n";
        }
        if ($#FatalErrorList >= 0 && $OutputMode =~ /e/)
        {   $dump_data .= "    <fatal_errors>\n";
            for (@FatalErrorList) { $dump_data .= "        " . $_; }
            $dump_data .= "    </fatal_errors>\n";
        }
        append_crash_log(frame_xml('', 'enVision state', $dump_data));
    }
}
else
{
    if ($#BadProcList >= 0 && $OutputMode =~ /b/)
    {   if (open(BAD_PROC_FILE, ">$BadProcPassBackFile"))
        {   for (@BadProcList) { print BAD_PROC_FILE $_; }
            close(BAD_PROC_FILE);
            if (-e $BadProcPassBackFile) { chmod($FilePerms, $BadProcPassBackFile); }
        }
    }
}
exit $ExitStatus;



#-------------------------------------------------------------------------------
# Returns the bit-field status indicating process with problems.
sub check_processes()
{
    my @ProcessStatusList = `$CmdPrefix$PS_CMD -A -o user= -o pid= -o ppid= -o args=`;
    # sample output
    # root     0     0 sched
    # root     1     0 /etc/init -

    my $proc_status = 0;
    my $tool_status = 0;
    my ($proc_name, $expected_cmd_re, $mode, $proc_line, $usage);
    my $do_proc_count = $ProcTotalCount ? 0: 1;

    PROC_NAME:
    foreach $proc_name (sort alphanumerically keys %EV_PROCESS_TABLE)
    {
        # Note: only check ltx processes if we have been invoked with -ltx
        my $expected_user = replace_tags($EV_PROCESS_TABLE{$proc_name}{user});
        next PROC_NAME if ($ImLTXUser && $expected_user ne 'ltx');
        if ($Debug) { print STDERR "DEBUG: Checking process name: $proc_name\n"; }

        my $cmd_id = 'cmd';
        if ($Simulator && defined($EV_PROCESS_TABLE{$proc_name}{cmd_sim})) { $cmd_id = 'cmd_sim'; }
        $expected_cmd_re = replace_tags($EV_PROCESS_TABLE{$proc_name}{$cmd_id});
        next if (!defined($expected_cmd_re) || !$expected_cmd_re);
        if ($do_proc_count) { $ProcTotalCount++; }

        my ($user, $pid, $ppid, $cmd);

        foreach $proc_line (@ProcessStatusList)
        {
            if (($user, $pid, $ppid, $cmd) = $proc_line =~ /\s*(\w+)\s+(\d+)\s+(\d+)\s+($expected_cmd_re)/)
            {   # process is running
                if (!$LookForRogues) { next if ($expected_user && $expected_user ne 'ltx' && $user ne $User); }
                else
                {   next if (!$expected_user || $expected_user eq 'ltx' || $user eq $User);
                    # this process of another user should not be running
                    print "PROCESS ERROR: $proc_name - rogue of user $user\n";
                    $proc_status |= $PROCESS_ROGUE;
                    push(@RogueProcList, "user=$user; proc=$proc_name\n");
                    next;
                }
                $ProcRunningCount++;
                if ($Verbose)
                {   printf "%-16s%7d%7d  %s\n", $user, $pid, $ppid, $cmd;
                }
                # we can only examine processes if we are the actual user (may differ due to -user option)
                if ($user eq $ActualUser)
                {
                    if (!exam_process_state($user, $pid, $proc_name))
                    {   $proc_status |= $EV_PROCESS_TABLE{$proc_name}{code}{bad_state};
                        if (!$Quiet)
                        {   print "PROCESS ERROR: $proc_name - unexpected state\n";
                        }
                        push(@BadProcList, "user=$user; proc=$proc_name\n");
                    }
                }
                next PROC_NAME;
            }
        } # for @ProcessStatusList

        # Process is not running. No error if not required or if invoked with -ltx since
        # this option is only used to check that process are an a good state, not if they
        # are running since that determination has already been made.
        next PROC_NAME if ($ImLTXUser || $LookForRogues);

        $usage = $EV_PROCESS_TABLE{$proc_name}{usage};
        if (!defined($usage)) { $usage = 'always'; }
        # Don't report errors for optional processes or for those that are only
        # running when a program is loaded when in fact no program is loaded.
        if ($usage =~ /optional/ || (!$ProgramName && $usage =~ /loaded/ && !$ExpectLoaded))
        {   $ProcTotalCount--;
            next PROC_NAME;
        }
        $proc_status |= $EV_PROCESS_TABLE{$proc_name}{code}{not_running};
        if (!$Quiet)
        {   print "PROCESS ERROR: $proc_name - not running\n";
        }
        push(@MissingProcList, "user=$expected_user; proc=$proc_name\n");
        append_crash_log(frame_xml($proc_name, 'not running'));

        if ($Debug) { print STDERR "DEBUG: Expected $proc_name: $expected_cmd_re - '$cmd'\n"; }
    } # foreach PROC_NAME
    return $proc_status;
}



#-------------------------------------------------------------------------------
# print out the process info table
sub print_table()
{
    my $separator = '_' x 80 . "\n";
    my ($proc_name, $expected_cmd_re, $mode);
    print "enVision Process Information Table\n\n";
    print "User ltx may in fact be a different account name than 'ltx'.\n\n" .
          "Usage 'loaded' indicates \processes present only when a program is loaded.\n" .
          "Usage 'optional' indicates processes that are not required for enVision to be\n" .
          "considered in a good state. If present, however, and process checking is\n" .
          "enabled then they must be in a good state.\n";
    print $separator;
    printf "%-16s%-8.8s   %-8s%s\n", 'process', 'usage', 'user', 'expected cmd regex';
    print $separator;
    foreach $proc_name (sort alphanumerically keys %EV_PROCESS_TABLE)
    {
        $expected_cmd_re = $EV_PROCESS_TABLE{$proc_name}{cmd};
        next if (!defined($expected_cmd_re) || !$expected_cmd_re);

        printf "%-16s%-08.8s   %-8s%s\n", $proc_name, $EV_PROCESS_TABLE{$proc_name}{usage}, $EV_PROCESS_TABLE{$proc_name}{user}, $expected_cmd_re;
        # the simulate command RE
        $expected_cmd_re = $EV_PROCESS_TABLE{$proc_name}{cmd_sim};
        next if (!defined($expected_cmd_re) || !$expected_cmd_re);
        printf "%-16s%-08.8s   %-8s%s\n", '', 'sim', '', $expected_cmd_re;
    }
    print "$separator\n\n";
    print "Exit statuses (multiples are or-ed together)\n";
    print $separator;
    printf "No program loaded          : 0x%-02.2X\n", $NO_PROGRAM_LOADED;
    printf "LTX Process not running    : 0x%-02.2X\n", $PROCESS_MISSING_LTX;
    printf "User Process not running   : 0x%-02.2X\n", $PROCESS_MISSING_USER;
    printf "enVision config error      : 0x%-02.2X\n", $ENVISION_CONFIG_ERROR;
    printf "enVision error             : 0x%-02.2X\n", $ENVISION_ERROR;
    printf "LTX Process bad state      : 0x%-02.2X\n", $PROCESS_BAD_LTX;
    printf "User Process bad state     : 0x%-02.2X\n", $PROCESS_BAD_USER;
    printf "Optional Process bad state : 0x%-02.2X\n", $PROCESS_BAD_OPT;
    print $separator;
}



#-------------------------------------------------------------------------------
# Get a stack dump of the specified process. If doing the process state check
# repeatedly check to see that it is in the expected state. If it does not
# achieve the expected state within the timeout period log the stack info.
# If doing snap-shots only then no check is made to see that the process is in
# the expected state. If doing both snap-shot and state checking then it will
# try to get the expected state and then log the stack info.
# Returns false only if the examination is permitted and it appears that the
# process is in an unexpected state.
sub exam_process_state
{
    my ($user, $pid, $proc_name) = @_;
    my $idle_function_re = $EV_PROCESS_TABLE{$proc_name}{idle_fn};
    my $stack_dump_cmd = get_stack_dump_cmd($user, $pid);
    if (!$stack_dump_cmd || ($IdleStateCheck && !$idle_function_re)) { return 1; }

    if ($Debug && $IdleStateCheck) { print STDERR "DEBUG: Checking state: $proc_name\n"; }
    $ProcAttemptExamCount++;
    my @stack_dump;
    my $status = 0;
    my $context = 'bad state';

    my $start_time = time;
    PSTACK:
    for (;;)
    {
        last if (time - $start_time > $IdleStateCheckTimeout);
        @stack_dump = `$stack_dump_cmd`;
        if (!$stack_dump[0] || $stack_dump[0] =~ /denied/) { return 1; } # quit if we don't have permission
        $EV_PROCESS_TABLE{$proc_name}{pstack} = 1; # record a sucessful pstack
        if (!$IdleStateCheck)
        {   $status = 1;
            $context = 'snap-shot';
            last;
        }
        # skip to the deepest function and check if its the idle function
        for (my $index = 0; $index < $#stack_dump; $index++)
        {   my $line_data = $stack_dump[$index];
            if ($line_data =~ /^\s*-/) { next; } # skip lwp separators
            if ($line_data =~ /^\s*\w+\s+$idle_function_re\s*\(/)
            {   if ($Verbose) { print "$proc_name $pid is idle in $idle_function_re\n"; }
                $ProcOkCount++;
                $status = 1;
                $context = 'normal';
                last PSTACK;
            }
        }
        select(undef, undef, undef, $IdleStateCheckInterval); # sleep
    }
    # dump the stack if process not in expected state or doing a snapshot
    if (!$status || $SnapShot) { output_pstack($proc_name, $context, @stack_dump); }
    return $status;
}



#-------------------------------------------------------------------------------
sub exam_tester_log_file
{
    return 0 if ($ChkSinceEpochTime <= 0);
    my $logfilepath = replace_tags($TAG_LTX_LOG_FILE_NAME);
    if ($Verbose) { print "Crash check: $logfilepath\n"; }

    if (-e $logfilepath)
    {   my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,$atime,$mtime,$ctime,$blksize,$blocks) = stat($logfilepath);
        if ($atime >= $ChkSinceEpochTime)
        {   # the log file has been updated since the program was loaded
            if ($Verbose) { print "enVision $LTX_LOG_FILE_BASE_NAME file has changed.\n"; }
            # search for any process crashes
            if (!open(LTX_LOG_FILE, $logfilepath))
            {   print STDERR "ERROR: User $ActualUser cannot open file: $logfilepath\n";
            }
            my ($time, $date, $process, $comment);
            while (<LTX_LOG_FILE>)
            {   chomp;
                next if (!/<log_detail>/);
                while (<LTX_LOG_FILE>)
                {   last if (m|</log_detail>|);
                    if (m|<date\s+time\s*=\s*"([0-9:]+)"\s*>\s+([-0-9]+)\s*</date>|)
                    {   $time = $1;
                        $date = $2;
                    }
                    if (m|<executable>\s*(\w+)\s*</executable>|) { $process = $1 }
                    if (m|<comment>\s*(.+?)\s*</comment>|) { $comment = $1 }
                }
                # check if it was during current program
                if (date_time_to_epoch($date, $time) >= $ChkSinceEpochTime)
                {   # this event occured after the most recent program load
                    # make sure its a crash
                    if ($comment =~ /Abnormal|signal|SIG|Exit/i)
                    {   push(@ProcCrashList, "$date $time $process -- $comment\n");
                    }
                }
            }
            close(LTX_LOG_FILE);
        }
    }
    return $#ProcCrashList >= 0 ? $ENV_HAD_CRASH_ERRORS : 0;
}



#-------------------------------------------------------------------------------
sub exam_errlog_file
{
    return 0 if ($ChkSinceEpochTime <= 0);
    my $logfilepath = replace_tags($TAG_ERR_LOG_FILE_NAME);
    if ($Verbose) { print "Error check: $logfilepath\n"; }

    if (-e $logfilepath)
    {   my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,$atime,$mtime,$ctime,$blksize,$blocks) = stat($logfilepath);
        if ($atime >= $ChkSinceEpochTime)
        {   # the log file has been updated since the program was loaded
            if ($Verbose) { print "enVision $LTX_ERR_LOG_FILE_NAME file has changed.\n"; }
            # search for any fatal errors
            if (!open(ERR_LOG_FILE, $logfilepath))
            {   print STDERR "ERROR: User $ActualUser cannot open file: $logfilepath\n";
            }
            while (<ERR_LOG_FILE>)
            {   chomp;
                # R11.0.2 tstvisionix     mlyskawa        ObjectProcessor Thu Mar 18 07:46:47 2004         FATAL: rtm: symtab.cxx, 595:
                if (/$TesterName\s+$User\s+(\w+)\s+(.*?)FATAL:\s*(.*)/)
                {   my $process = $1;
                    my $date    = $2;
                    my $errmsg  = $3;
                    my $epoch_time = long_date_to_epoch($date);
                    if ($epoch_time >= $ChkSinceEpochTime)
                    {   # this fatal error occured after the most recent program load or the interval of interest
                        push(@FatalErrorList, strftime('%Y-%m-%d %T', localtime($epoch_time)) . " $process -- $errmsg\n");
                    }
                }
            }
            close(ERR_LOG_FILE);
        }
    }
    return $#FatalErrorList >= 0 ? $ENV_HAD_FATAL_ERRORS : 0;
}



#-------------------------------------------------------------------------------
# convert date formatted YYYY-MM-DD or YY-MM-DD and time formatted HH:MM:SS to epoch time
sub date_time_to_epoch
{
    my ($date, $time) = @_;
    my ($sec, $min, $hour, $mday, $mon, $year);
    ($year, $mon, $mday) = $date =~ /(\d+)-(\d+)-(\d+)/;
    if ($year > 1900) { $year -= 1900; }
    $mon--; # month begins at 0
    return mktime($sec, $min, $hour, $mday, $mon, $year, 0, 0, -1);
}



#-------------------------------------------------------------------------------
# convert date/time formatted like "Thu Mar 18 07:46:47 2004" to epoch time
sub long_date_to_epoch
{
    my ($date) = @_;
    my ($sec, $min, $hour, $mday, $mon, $year, $mname);
    my %months = ( Jan=>0, Feb=>1, Mar=>2, Apr=>3, May=>4, Jun=>5, Jul=>6, Aug=>7, Sep=>8, Oct=>9, Nov=>10, Dec=>11 );
    ($mname, $mday, $hour, $min, $sec, $year) = $date =~ /\s*\w+\s+(\w+)\s+(\d+)\s+(\d+):(\d+):(\d+)\s+(\d+)/;
    $mon = $months{$mname};
    if (!defined($mday) || !defined($mon) || !defined($year))
    {   print STDERR "ERROR: Bad date format: $date\n";
        return -1;
    }
    if ($year > 1900) { $year -= 1900; }
    return mktime($sec, $min, $hour, $mday, $mon, $year, 0, 0, -1);
}



#-------------------------------------------------------------------------------
sub get_stack_dump_cmd
{
    my ($user, $pid) = @_;
    my $stack_dump_cmd = "$CmdPrefix$PSTACK_CMD $pid";
    if ($CppFilterCmd) { $stack_dump_cmd .= " | $CppFilterCmd"; }
    if ($user ne $ActualUser)
    {   if ($SudoCmd)
        {   # need a way to have permission get the pstack to work on other user's processes
            # normally the other process is ltx
            $stack_dump_cmd = $SudoCmd . $stack_dump_cmd;
        }
        else
        {   return '';
        }
    }
    return $stack_dump_cmd;
}



#-------------------------------------------------------------------------------
# output a stack dump passed in as an array of lines
sub output_pstack
{
    my $proc_name = shift @_;
    my $context = shift @_;
    my $xml;
    my $dump_data = "    <trace_back>\n";
    for (@_) { $dump_data .= "        $_"; }
    $dump_data .= "    </trace_back>\n";
    $xml = frame_xml($proc_name, $context, $dump_data);
    append_crash_log($xml);
}



#-------------------------------------------------------------------------------
# Frame an XML log message
sub frame_xml
{
    my ($proc_name, $context, $message_body) = @_;
    my ($sec, $min, $hour, $mday, $mon, $year, $wday, $yday, $isdst) = localtime(time); $year += 1900; ++$mon;
    if ($proc_name) { $proc_name .= ' '; }
    if ($context)   { $context .= ' '; }
    my $xml_data =
    "<log_detail>\n".
    "    <tester_name head=\"$Head\" revision=\"$EvRelease\"> $TesterName </tester_name>\n".
    sprintf "    <date time=\"%.2d:%.2d:%.2d\"> %.4d-%.2d-%.2d </date>\n", $hour, $min, $sec, $year, $mon, $mday;
    if (defined($proc_name) && $proc_name)
    {   $xml_data .= "    <executable> $proc_name </executable>\n";
    }
#   "    <usage> $usage_mode </usage>\n". #!!! how do we get this
    $xml_data .= "    <user_name location=\"$Host\"> $ActualUser </user_name>\n";
    if ($ActualUser ne $User) { $xml_data .= "    <user_proxy> $User </user_proxy>\n"; }

    $xml_data .= "    <epoch_time> checker=$MyStartEpochTime;";
    if (defined($enVisionInfo{StartTime}) && $enVisionInfo{StartTime})
    {   $xml_data .= " envision=$enVisionInfo{StartTime};";
    }
    if ($ChkSinceEpochTime > 0)
    {   $xml_data .= " errors_since=$ChkSinceEpochTime;";
    }
    $xml_data .= " </epoch_time>\n";

    if (defined($message_body) && $message_body) { $xml_data .= $message_body; }

    $xml_data .=
    "    <comment> $proc_name${context}-- $MODULE_NAME </comment>\n".
    "</log_detail>\n";
    return $xml_data;
}



#-------------------------------------------------------------------------------
sub append_crash_log
{
    my ($log_data) = @_;
    if ($OutputMode =~ /o/)
    {   print $log_data;
    }
    return if ($OutputMode !~ /f/);
    my $file_existed = 0;
    if (-e $TesterLogFile) { $file_existed = 1; }
    if (!open(LOG_FILE, ">>$TesterLogFile"))
    {   print STDERR "ERROR: User $ActualUser cannot open log file: $TesterLogFile\n";
        disable_file_log();
        return;
    }
    print LOG_FILE $log_data;
    close(LOG_FILE);
    # Curiously this is needed despite umask etc when creating a file. Otherwise
    # all but the first open will fail (using open mode > first doesn't help).
    if (!$file_existed) { chmod($FilePerms, $TesterLogFile); }
}



#-------------------------------------------------------------------------------
sub disable_file_log
{
    $OutputMode =~ s/f//g; # turn off log file
    print STDERR "NOTICE: File logging disabled.\n";
}



#-------------------------------------------------------------------------------
# replace tags (in angle brackets) with the appropriate string.
sub replace_tags
{
    my ($string) = @_;
    $string =~ s/<tester_name>/$TesterName/g;
    $string =~ s/<testers_path>/$TESTERS_PATH/g; # note that there are different forms of this so take care
    $string =~ s/<tester_type>/$TesterType/g;
    $string =~ s/<user>/$User/g;
    $string =~ s/<head>/$Head/g;
    $string =~ s/<host>/$Host/g;
    return $string;
}



#-------------------------------------------------------------------------------
sub alphanumerically
{
    my ($a, $b, $aa, $na, $ab, $nb);
    ($aa, $na) = $a =~ /(\w*?)(\d*)$/;
    ($ab, $nb) = $b =~ /(\w*?)(\d*)$/;
    if ($aa eq $ab) { return $na <=> $nb; }
    $a cmp $b;
}



#-------------------------------------------------------------------------------
# absolute real directory path
# Returns the absolute actual resolved path of the file path string supplied.
# The path can be either an absolute path or a relative path. If the path does
# not exist the default value is returned or if the default is not specified
# the input path is returned but expanded by eval_path.
sub absolute_real_dir_path
{
    my ($path, $default_path) = @_;
    if (!$path) { $path = $ENV{PWD}; }
    if (-d $path)
    {   $path = `chdir $path; pwd`;
        chomp $path;
    }
    elsif (defined($default_path))
    {   $path = $default_path;
    }
    else
    {   $path = eval_path($path);
    }
    return $path;
}



#-------------------------------------------------------------------------------
# Replaces any environment variables in path with their current values and
# returns the evaluated path.
sub eval_path
{
    my ($path) = @_;
    my ($env_nam, $env_val);
    while ($path =~ /\$(\w+)\b/)
    {
        $env_nam = $1;
        $env_val = $ENV{$env_nam};
        $path =~ s/\$$env_nam/$env_val/ge;
    }
    return $path;
}


