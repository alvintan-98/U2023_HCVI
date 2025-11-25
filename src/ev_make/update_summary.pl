#!/et/sw/bin/perl -w
use strict;
################################################################################
use File::Basename;
use Getopt::Long;
use Cwd;
use POSIX 'strftime';
################################################################################
sub show_help($);
sub update_summary($);
sub validate_build($);
sub backup_xml_summary();
sub get_timestamp();
sub get_args_from_xml();
sub validate_view();
sub get_log_path($);
sub get_dir_suffix();
sub get_cmd_output($);
sub get_os;
sub get_arch();
sub get_rel();
sub get_user();
################################################################################
my $PROGNAME = basename($0);
my $PROGVER = "0.1";
################################################################################
my $XMLFILE = 'BuildSummary.xml';
my $XMLFILE_BKP = my $new_file = 'BuildSummary_' . get_timestamp() . '.xml';
################################################################################
my $HELP = 0;
################################################################################
Getopt::Long::Configure('no_passthrough');
Getopt::Long::GetOptions(
    'help|info|usage|version' => \$HELP
) || show_help(2);

show_help(0) if ($HELP);

exit update_summary($ARGV[0]);
################################################################################
sub show_help($)
{
    my $status = shift;

print qq!    

NAME
  $PROGNAME - LTXC - update $XMLFILE for UOX build
  
SYNOPSYS
  $PROGNAME --<help|info|usage|version>
  $PROGNAME [target]

DESCRIPTION
  Recreates $XMLFILE, backs up the previous version if needed

OPTIONS
   
   target            Build name, if not given, TARGET_NAME is used from
                     environment (set by target <build> operation)

  --help
  --info
  --usage

  --version          Print this help screen and exit
  
    
RESTRICTIONS
  Tested on Linux. Requires Perl 5.8 or higher.
  
REQUIREMENTS
  UOX view must be set before running this script

AUTHOR
  Ruben Ghafadaryan (ruben_ghafadaryan\@ltxc.com)

REVISION HISTORY
   05-05-11 - rghafada - created (rev. 0.1)
    
    !;
    exit $status;
    
} # show_help()
################################################################################
sub update_summary($)
{
    my $build_name = shift;

    # Verifying build name
    $build_name = validate_build($build_name);
    
    # Making sure view is set and it's a UOX view
    my $view_name = validate_view();
    
    # Getting build directory
    my $log_dir = get_log_path($build_name);
    
    chdir($log_dir) || die "$PROGNAME: Error: chdir(): $log_dir: $!.\n";
    
    my @args = ();
    if (-e $XMLFILE)
    {
        @args = get_args_from_xml();
        backup_xml_summary();
    }

    

    if ( ! scalar @args)
    {
        push @args, $build_name;
        push @args, '/u/' . get_user() . '/builds';
    }

    my $cmd = '/vobs/src/ev_make/DoPrivateBuild ' . join(' ', @args);
    $ENV{DPB_XML_ONLY} = 1;
    my $status = system($cmd);

    
    return $status;
    
} # update_summary();
################################################################################
sub validate_build($)
{
    my $build_name = shift;
    
    return $build_name if (defined $build_name);
    
    $build_name = $ENV{TARGET_NAME};
    
    return $build_name if (defined $build_name);
    
    die "$PROGNAME: Error: build name is not defined neither as command line argument nore set as target. Exiting\n";
    
    
} # validate_build()
################################################################################
sub backup_xml_summary()
{    

    rename($XMLFILE, $XMLFILE_BKP)
            || warn "$0: Warning: rename(): $XMLFILE -> $XMLFILE_BKP: $!\n";
    
} # backup_xml_summary();
################################################################################
sub get_timestamp()
{
    return POSIX::strftime("%Y-%m-%d_%H.%M.%S", localtime(time));    
} # get_timestamp();
################################################################################
sub get_args_from_xml()
{    

    # If no backup file - just return empty listref
    
    if (! open(FIN, "<$XMLFILE"))
    {
        warn "$PROGNAME: Warning: open: $XMLFILE: $!.\n";
        warn "$PROGNAME: Warning: command line section in XML may be incomplete\n";
        return [];
    }
    
    my @args = ('', '');
    my @start_time = ();
    my $args_processed = 0;
    
    while(<FIN>)
    {
        if (/^\s*<CommandLine>/)
        {
            while(<FIN>)
            {
                if (/^\s*<\/CommandLine>/)
                {
                    ++$args_processed;
                    last;
                }

                if (/^\s*<BuildName>\s*(\S+)\s*<\/BuildName>/)
                {
                    $args[0] = $1;
                    next;
                }
                elsif (/^\s*<BuildLocation>\s*(\S+)\s*<\/BuildLocation>/)
                {
                    $args[1] = $1;
                    next;
                }
                elsif (/^\s*<Argument>\s*(.*)\s*<\/Argument>/)
                {
                    push @args, $1;                    
                }
            }
        }

    }
    
    close(FIN) || warn "$PROGNAME: Warning: close(): $XMLFILE: $!.\n";
    
    return (wantarray)?@args:\@args;

} # get_args_from_xml()
################################################################################
sub validate_view()
{
    my @view_data = get_cmd_output('/usr/atria/bin/cleartool pwv');
    my $line = pop @view_data;
    
    if (! defined $line)
    {
        die "$PROGNAME: Error: unable to determine current view. Exiting.";

    }
    
    chomp $line;
    
    if ($line eq 'Set view: ** NONE **')
    {
        die "$PROGNAME: Error: view is not set. Exiting.";
    }
    
    if ($line =~ /^Set view:\s+(\S+)/)
    {
        my $view_name = $1;
        #if ($view_name !~ /_UOX_/)
        #{
        #    die "$PROGNAME: Error: XML summary update is supported for UOX only. Exiting.";
	#
	#}
        
        return $view_name;
    }
    else
    {
        die "$PROGNAME: Error: unable to determine current view. Exiting.";
        
    }
    
    
} # validate_view()
################################################################################
sub get_log_path($)
{
    my $build_name = shift;
    return "/opt/ltx/releases/$build_name/working/" . get_dir_suffix();
        
} # get_log_path()
################################################################################
sub get_dir_suffix()
{   
    my $os   = get_os();
    my $rel  = get_rel();
    my $arch = get_arch();
    
    $os  =~ tr/[A-Z]/[a-z]/;
    $rel =~ s/-.*//;
    
    return $arch."_".$os."_".$rel;
    
} # get_dir_suffix()
################################################################################
sub get_cmd_output($)
{
    my $cmd = shift;
    
    my @out = `$cmd`;
    warn "$0: Warning: '$cmd' has returned non-success status.\n'" if ($?);
    
    return (wantarray)?@out:join('', @out);
    
} # get_cmd_output()
################################################################################
sub get_os()
{
  
    my $os = get_cmd_output('uname');
    if (defined $os)
    {
        chomp $os;
    }
    else
    {
        $os = '';
    }
    
    return $os;
    
} # get_os()
################################################################################
sub get_arch()
{
   
    my $arch = get_cmd_output('arch');
    if (defined $arch)
    {
        chomp $arch;
    }
    else
    {
        $arch = '';
    }
    
    return $arch;
    
} # get_arch()
################################################################################
sub get_rel()
{
   
    my $rel = get_cmd_output('uname -r');
    if (defined $rel)
    {
        chomp $rel;
    }
    else
    {
        $rel = '';
    }
    
    return $rel;
    
} # get_rel()
################################################################################
sub get_user()
{
    
    return getpwuid($<);
    
} # get_user()
################################################################################

