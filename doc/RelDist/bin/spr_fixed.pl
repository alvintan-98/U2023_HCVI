#!/usr/bin/perl -w
#

sub Usage {
print $where_out "\n $error_msg\n
Usage:
$0 -h[elp] <rel> [-eng <login>] [-se] [-cust <customer-code>]
                       [-info <info>] [-disp <disp>]
                       [ -MIF | -text ]
                       [-bugbox <buglist file>]
                       [-verbose] [-showeng] [-sorteng] [-noskip] [-pub_as_known]
                       [-rel <rel>] [-ignore_rel <rel>]
                       [-proj <project>] [-ignore_proj <project>]
                       [-fileout <file>]

    <rel>       - release whose fixed sprs are desired
    -rel        - specify additional releases to look at.  Any number of -rel
                  switches can be specified
    -ignore_rel - specify additional releases to look ignore.  Any number of -ignore_rel
                  switches can be specified
    -proj       - specify only SPRs from this project - project name can be 
                  partial name.
    -ignore_proj - specify projects to ignore - project name can be partial name.
                  Any number of projects may be ignored.
    -disp       - SPR actions to look for, use 'all' for all dispositions,
                  use 'notfixed' for all non-fixed dispositions.  Default was
                  'fixed'. Now that we have the release-note field, the default
                  is 'all'.
    -eng        - print the specified engineer's sprs
    -se         - print software engineering sprs.
    -cust       - print only sprs submitted by the specified customer.  If
                  customer is 'notltx', then all customer sprs are selected
    -verbose    - print out customer, engineer, disposition and headline
                  in addition to the spr number, tester os and fixinfo.
    -showeng    - include fix engineers name in the printout and sort the
                  printout by engineer rather than spr number
    -sorteng    - sort the printout by engineer rather than spr number
    -noskip     - entries marked 'no_pub-rman' will be omitted from the
                  printout, by default. -noskip causes all entries to print.
    -MIF        - include for each SPR ascii prefixes for use as part of
                  a Framemaker MIF file.
                  In the ClearCase version for the enVision++ OS releases,
                  -MIF defaults to true. It also defaults to writing to
                  the file bug_fixes.mif. The -MIF switch also sets -sorteng
    -text       - Output is plain unformatted text, to the screen.
    -pub_as_known - only print SPR's marked to be published as known bugs.
                  Setting -pub_as_known will switch the default action to 'notfixed'
                  and set state to unresolved.
    -bugbox <file> - this switch causes this script to ignore the other
                  means for finding SPRs, and instead get the list of SPRs
                  from a bugbox. A bugbox is a list of SPR identifiers, one per
                  line. Any line beginning with a 5- or 6-digit number is
                  taken as a bug id. Text or other following numbers on the 
                  line are ignored, as long as there is a space between the 
                  leading number and any following text.
    -fileout <file> - If set, the spr info is written to the specified file.
                  
    spr_fixed searches the database for sprs that are fixed (in the closed,
    or complete states) in the specified release.  The tester os the sprs
    were reported against must be different than the specified release
    (ie, ignore sprs that were found and fixed in the same release.  All
    other specifications are 'anded' in.  The spr number, tester os, and
    fixinfo are then printed for each spr.
";
}

$num_args = @ARGV;
if ($num_args == 0)
    {
    $error_msg = "Error! This script requires input arguments";
    &Bail_out;
    }
    
# parse the arguments
chomp( $tool_dir = `dirname $0`);
if ( $tool_dir eq "." ) {
    chomp ( $tool_dir = `pwd`);}
$release = "";
$group = "";
$eng = "";
$MIF = 1;
$disp = "all";
$pub_as_known = 0;
$bugbox = 0;
$filter_eq = "";
$sorteng = 1;
$showeng = 0;
$state = "";
$customer = "";
$debug =  0;
$where_out = "STDOUT";
$debug_out = "STDERR";
$debugfile = "";
$fileout = "";
$verbose = 0;

# parse the arguments
while (@ARGV)
    {
    $arg = shift(@ARGV);
    # if it's a request for help then print it
    if ($arg =~ /^(-h(elp)?)|(-\?)$/ )
        {
        $error_msg = "";
        $where_out = "STDOUT";
        &Usage;
        exit 0;
        }
        
    elsif ( $arg =~ /^-debug$/ ) {
        $debug = 1;}
    elsif ( $arg =~ /^-debug_out$/ ) {
        $debugfile = shift (@ARGV);
        }
    elsif ( $arg =~ /^-MIF$/ ) {
        $sorteng = 1;
        $MIF = 1;
        }
    elsif ( $arg =~ /^-text$/ ) {
        $MIF = 0;
        }
    elsif ( $arg =~ /^-v(erbose)?/ ) {
        $verbose = 1;
        }
    elsif ( $arg =~ /^-bugbox/ ) {
        $bugbox = 1;
        $bugfile = shift (@ARGV);
        }
    elsif ( $arg =~ /^-rel/ ) {
        push @additional_rel, shift (@ARGV);
        }
    elsif ( $arg =~ /^-ignore_rel/ ) {
        push @ign_rel, shift (@ARGV);
        }
    elsif ( $arg =~ /^-showeng/ ) {
        $showeng = 1;
        $sorteng = 1;
        }
    elsif ( $arg =~ /^-sorteng/ ) {
        $sorteng = 1;
        }
    elsif ( $arg =~ /^-noskip/ ) {
        $noskip = 1;
        }
    elsif ( $arg =~ /^-info/ ) {
        $spr_info = shift (@ARGV);
        }  
    elsif ( $arg =~ /^-disp/ ) {
        $disp = shift (@ARGV);
        }
    elsif ( $arg =~ /^-se/ ) {
        $group = "sw/";
        }
    elsif ( $arg =~ /^-eng/ ) {
        $eng = shift (@ARGV);
        }
    elsif ( $arg =~ /^-fileout/ ) {
        $fileout = shift (@ARGV);
        }
    elsif ( $arg =~ /^-proj/ ) {
        $proj = shift (@ARGV);
        }
    elsif ( $arg =~ /^-ignore_proj/ ) {
        push @ign_proj, shift (@ARGV);
        }
    elsif ( $arg =~ /^-cust(omer)?/ ) {
        $customer = shift (@ARGV);
        }
    elsif ( $arg =~ /^-pub_as_known/ ) {
        $pub_as_known = 1;
        if ("$state" eq "") {
            $disp = "notfixed";
            $state = "( TASK.STATUS != \"Closed\" and TASK.STATUS != \"Complete\" )";
            }
        }
    elsif ( $arg =~ /^-/ ) {
        $error_msg = "unknown argument $arg";
        &Bail_out;
        } 
    else {
        $release = $arg;
        }
    }

if ($MIF && ($fileout eq "")) {
    $fileout = "bug_fixes.mif"
    }

if ($fileout) {
    open ( FILEOUT, ">$fileout") or die "Unable to open $fileout\n";
    $where_out = FILEOUT;
    }

if ($debug) {
    if ($debugfile) {
        open ( DEBUGOUT, ">$debugfile") or die "Unable to open $debugfile\n";
        $debug_out = DEBUGOUT;
        print DEBUGOUT "\n";
        }
    print $debug_out "got the arguments\n";
    print $debug_out "release is $release\n";
    if ($fileout) {
        print $debug_out "printing to file $tool_dir/$fileout\n";}
    else {
        print $debug_out "printing to stdout\n";}
    }


########################################################################

# sorting fields
$sort_field = "TASK.IDNUM";
if ($showeng || $sorteng) {
    #$sort_field = "Engineer Problem_with Priority ".$sort_field;
    $sort_field = "TASK.assigned_to, spr.problem_with, TASK.priority Desc, ".$sort_field;
    }

# fields to print
#$print_fields = "Identifier Status Duplicate-of Customer      Engineer          Disposition Project      Tester-OS      Fix-revision Headline";
$print_fields = "TASK.IDNUM, TASK.status,        spr.customer, TASK.assigned_to, spr.action, spr.project, spr.tester_os, spr.target_revision";
#NB: tester-os must remain the 7th field, or duplicate section be adjusted

if ($bugbox) {
    if (! -e $bugfile) {
        $error_msg = "bugbox file: $bugfile not found";
        &Bail_out;
        }
    # read the file and filter for 1st value on lines which lead with a number
    $spr_find_cmd = "cat $bugfile | egrep -e '^[ \t]*[0-9][0-9][0-9][0-9][0-9][0-9]?' | awk '{print \$1}'";
    }
else {
    #make sure a release was specified
    if ( !($pub_as_known) && ( "$release" eq "") ) {
        $error_msg = "no release specified";
        &Bail_out;}

    # create the state switch
    if ("$state" ne "") {
        $state = "TASK.STATUS =  $state";}
    else {
        $state = "( TASK.STATUS = \"Closed\" or TASK.STATUS = \"Complete\" )";
        }
 
    # filter equation
    #NB: As of April, 2001, the release-note field was introduced into the DDTs
    # system. The releases open at that time were R10.7.2, R10.8.0, & 
    # R10.9.0. After those releases are done, all SPRs going to the QA state 
    # should include a non-empty release-note field. After that time,
    # the filter equations here can be revised to use the release-note
    # field exclusively, and the tester-os field can be ignored.
    if ($pub_as_known) {
        $filter_eq = "(TASK.IDNUM = spr.IDNUM) and spr.publish_bug = \"Y\"";
        $state = "( TASK.STATUS != \"Closed\" and TASK.STATUS != \"Complete\" )";}
    else {
        $filter_eq = "(TASK.IDNUM = spr.IDNUM) and spr.target_revision like \"%$release%\" and spr.release_note = \"Y\"";
        }
  
    foreach $rel (@additional_rel) {
        $filter_eq = "( ( $filter_eq ) || ( (TASK.IDNUM = spr.IDNUM) and spr.target_revision like \"%$rel%\" && spr.release_note = \"Y\" ) )";
        }
    foreach $rel (@ign_rel) {
        $filter_eq = "( ( $filter_eq ) && spr.target_revision != \"$rel\" )";
        }

    if ("$disp" ne "all") {
        if ("$disp" eq "notfixed") {
            $filter_eq = $filter_eq ." && spr.action != \"fix\"";}
        else {
            if ("$disp" eq "fixed") {
                $filter_eq = $filter_eq ." && spr.action = \"fix\"";}
            else {
                $filter_eq = $filter_eq ." && spr.action = \"$disp\"";
                }
            }
        }
 
    if ("$group" ne "") {
        $filter_eq = $filter_eq ." && TASK.group_name like \"%$group%\"";
        $print_fields = $print_fields . ", TASK.group_name ";
        }

    if ("$eng" ne "") {
        $filter_eq = $filter_eq ." && TASK.assigned_to = \"$eng\"";
        }

    if ($proj) {
        $filter_eq = $filter_eq ." && spr.project like \"%$proj%\"";
        }
    
    foreach $ignored_proj (@ign_proj) {
        $filter_eq = $filter_eq ." && Project != \"$ignored_proj\"";
        }    
 
    if ("$customer" ne "") {
        if ("$customer" eq "notltx") {
            $filter_eq = $filter_eq ." && spr.customer != \"ltx\"";}
        else {
            $filter_eq = $filter_eq ." && spr.customer = \"$customer\"";
            }
      }
    $filter_eq = $filter_eq ." and ".$state;
    $spr_find_cmd = "mysql -u taskuser -N -B -ptaskuser -h mysqlsrv -e 'select TASK.IDNUM from TASK,spr where $filter_eq ORDER BY $sort_field' TASK";

    }



if ($debug) {
    print $debug_out "sorteng = $sorteng\n";
    print $debug_out "showeng = $showeng\n";
    print $debug_out "filter_eq = '$filter_eq'\n";
    print $debug_out "sf = '$sort_field'\n";
    print $debug_out "print_fields = '$print_fields'\n";
    print $debug_out "state = '$state'\n";
    print $debug_out "spr_find_cmd = '$spr_find_cmd'\n";
    }

if ($MIF) {
    &cat_file ("mif_spr_doc_header");
    print $where_out "<String \`Bug Fixes in enVision Software Release $release\'\>\n";
    &cat_file ("mif_spr_para_end");
    }


########################################################################
#########
# find the bugs and get the bug data

# put mysql in shell path
$ENV{PATH}=$ENV{PATH}.":/user/tools/SUN";

my %spr_data;
my @temp;
foreach $bugid (`$spr_find_cmd`)
    {
    chomp($bugid);
    @temp = get_spr_data ($bugid, $print_fields);
    push @spr_list, $bugid;
    $spr_data{$bugid} = [ @temp ];
    }
if ($debug) {
    print $debug_out "SPR list is @spr_list \n"; }
    
    
    
########################################################################
# Now we process the duplicates:
# If the duplicated SPR is not in the list, add it.
# If the tester-os of the duplicate is earlier than that of the
# duplicated bug, set the tester-os to the earlier report.
# Add the duplicate to the reporting string.
# Remove the duplicate from the lists.
my %dupe_list;
my %all_dupes_list;
my %spr_has_dupes;

# get all duplicates in the system, then we'll see if any are in our list
$all_dupe_info = `mysql -u taskuser -N -B -ptaskuser -h mysqlsrv -e 'select distinct duplicates.idnum,duplicates.dup_of from duplicates,TASK where duplicates.idnum = TASK.IDNUM order by duplicates.dup_of' TASK`;
@all_dupe_pairs = split /\n/, $all_dupe_info;

for ($i = 0; $i < @all_dupe_pairs; $i++) {
    @temp = split /\s/, $all_dupe_pairs[$i];
    $all_dupes_list{$temp[0]} = $temp[1];
    if ($spr_has_dupes{$temp[1]}) {
        $spr_has_dupes{$temp[1]} = $temp[0]." ".$spr_has_dupes{$temp[1]};}
    else {
        $spr_has_dupes{$temp[1]} = $temp[0];}
    
    #if ($debug) {
    #    print $debug_out " dupe pair $temp[0] $all_dupes_list{$temp[0]}\n";}    
    }
    
# Re-write the SPR list with the new ones inserted and duplicates removed:
for ($i = 0; $i < @spr_list; $i++) {
    $spr_id = $spr_list[$i];
    if ($spr_has_dupes{$spr_id}) {
        # this SPR has other SPRs which are duplicates of it,
        # report them all
        if (!((join ":",@temp_spr_list) =~ /$spr_id/)) {
            # if not already in the list then add it
            if ($debug) {
                print $debug_out " adding duped spr $spr_id to spr list\n";}
            push @temp_spr_list, $spr_id;
            }
        if ($debug) {
            print $debug_out " found $spr_id has duplicates: $spr_has_dupes{$spr_id}\n";}    
        foreach $dupe_spr (split /\s/, $spr_has_dupes{$spr_id}) {
            #go get the bug data from database:
            @temp = get_spr_data($dupe_spr, $print_fields);

            # figure out the earliest release reported against
            $spr_data{$spr_id}[6] = get_earliest_os ($temp[6], $spr_data{$spr_id}[6]);

            # add the dupe spr to the dupe string
            $dupe_list{$spr_id} = add_spr_to_dupe_string($dupe_spr,$dupe_list{$spr_id});
            }
        }
    elsif ($all_dupes_list{$spr_id}) {
        # this spr is a dupe of another
        $dupe_of = $all_dupes_list{$spr_id};
        if ($debug) {
            print $debug_out " found $spr_id is a dupe of $dupe_of\n";}    
        if (! $spr_data{$dupe_of} ) {
            # This SPR is not already in the list, need to add it.
            # First add the ID into the spr_list
            push @temp_spr_list, $dupe_of;

            #go get the bug data from database:
            @temp = get_spr_data($dupe_of, $print_fields);
            $spr_data{$dupe_of} = [ @temp ];
            }

        # figure out the earliest release reported against
        $spr_data{$spr_id}[6] = get_earliest_os ($spr_data{$dupe_of}[6], $spr_data{$spr_id}[6]);

        # add the dupe spr to the dupe string
        $dupe_list{$dupe_of} = add_spr_to_dupe_string($spr_id,$dupe_list{$dupe_of});
        }
    else {
        # SPR is unique, has no dupes, is not a dupe of another
        $dupe_list{ $spr_id} = "";
        if (!((join ":",@temp_spr_list) =~ /$spr_id/)) {
            # if not already in the list then add it
            if ($debug) {
                print $debug_out " adding $spr_id to spr list\n";}    
            push @temp_spr_list, $spr_id;
            }
        }
    }

if ($debug) {
    print $debug_out "SPR list with dupes removed is @temp_spr_list \n";}



########################################################################
# print out the results for each SPR:
foreach $spr (@temp_spr_list) {
    if ($debug) {
        print $debug_out "SPR is $spr, data is @{ $spr_data{$spr}}\n";
        print $debug_out "SPR dupe string is $dupe_list{ $spr}\n";
        }
    Print_SPR_fix_info ($spr_data{$spr})
    }

if ($MIF) {
    &cat_file ("mif_spr_doc_end");}

if ($fileout) {
    close ( FILEOUT ) or die "Unable to close $fileout\n"; }
    
if (($debug) && ( $debug_out ne STDERR )){
    print $debug_out "closing file, bye\n";
    close ( $debug_out ) or die "Unable to close $debugfile\n"; }
    
#Done!
#
########################################################################
# Subroutines

#########
sub Bail_out{
$where_out = "STDERR";
&Usage;
exit 1;
}


#########
sub Print_SPR_fix_info {



#$status      = $_[1];         
$cust        = $spr_data{$spr}[2];
$engineer    = $spr_data{$spr}[3];
$disp        = $spr_data{$spr}[4];
$project     = $spr_data{$spr}[5];
$tester_os   = $spr_data{$spr}[6];
$fix_rel     = $spr_data{$spr}[7];

@fixinfo_lines = "";

#get the fixinfo information into an array
@fixinfo = get_spr_data($spr,"spr.FixInfoCUSTOMER");

$cnt = @fixinfo;
# remove escaped tabs and newlines inserted by sql:
for ($i = 0; $i < $cnt; $i++){
    if ($debug) {
        print $debug_out "got fix info[$i]\n $fixinfo[$i]\n";}
    $fixinfo[$i] =~ s/\\n/\n/g;
    $fixinfo[$i] =~ s/\\t/\t/g;
    $fixinfo[$i] =~ s///g;
    if ($debug) {
        print $debug_out "got fix info[$i]\n $fixinfo[$i]\n";}
    push @fixinfo_lines, split /\n/, $fixinfo[$i];
    }
$line_count = @fixinfo_lines;

#if ($debug) {
#    print $debug_out "GOT fix info @fixinfo\ncount=$cnt\n";}

if ($debug) {
    print $debug_out "GOT fix info lines:\n@fixinfo_lines\ncount=$line_count\n";}

$rman_skip = 0;
if (! $noskip)
    {
    ## look for "no_pub-rman" anywhere in the fix info
    for ($i = 0; $i < $cnt; $i++)
        {
        chomp ($fixinfo[$i]);
        # also allow for people to get the underscores and dashes mixed up
        if ( $fixinfo[$i] =~ /no[_-]pub[-_]rman/ )
            {
            $rman_skip = 1;
            last;
            }
        # while we're at it, let's also check the enclosure for correct entries
        elsif (( $fixinfo[$i] =~ /^[ \t]*[Rr][Ee][Ss][Tt][Aa][Tt][Ee][ Dd].?[Pp][Rr][Oo][Bb]/ ) && ( $fixinfo[$i] !~ /^[ \t]*RESTATED PROBLEM/) && ( $fixinfo[$i] !~ /^[ \t]*Restated Problem/))
            {
            # found one incorrectly typed in:
            print $debug_out "spr $spr Restated Problem: may be mistyped as \n\'$fixinfo[$i]\'\n";
            }      
        elsif (( $fixinfo[$i] =~ /^[ \t]*[Ww][Oo][Rr][Kk].?[Aa][Rr][Oo][Uu][Nn][Dd]/ ) && ( $fixinfo[$i] !~ /^[ \t]*WORK AROUND/) && ( $fixinfo[$i] !~ /^[ \t]*Workaround/))
            {
            # found one incorrectly typed in:
            print $debug_out "spr $spr Workaround: may be mistyped as\n\'$fixinfo[$i]\'\n";
            }      
        elsif (( $fixinfo[$i] =~ /^[ \t]*[Ff][Ii][Xx]/ ) && ( $fixinfo[$i] !~ /^[ \t]*FIX/) && ( $fixinfo[$i] !~ /^[ \t]*Fix/))
            {
            # found one incorrectly typed in:
            print $debug_out "spr $spr Fix: may be mistyped as\n\'$fixinfo[$i]\'\n";
            }      
       }
    }

if (( $rman_skip ) && (! $noskip))
    {
    chomp($fixinfo[$i+1]);
    print $debug_out "spr $spr being skipped, per rman\n\'$fixinfo[$i+1]\'\n";
    }
else
    {

    #print per-bug ascii prefix
    $spr_info = sprintf ("SPR %s%s, reported against %s", $spr, $dupe_list{$spr}, $tester_os);
    if ($MIF)
        {
        $first_para = 0;
        $new_para = 0;
        &cat_file ("mif_spr_header");
        $spr_info = text_to_MIF($spr_info);
        }
    elsif ($showeng) {
        $spr_info = $spr_info . sprintf (" <%s>", $engineer);
        }
    print $where_out "$spr_info\n";

    $no_problem_statement = 1;
    $print_wk_around = 0;
    $print_fix = 0;
    $print_count = 0;
    for ($which_line = 0; $which_line < $line_count; $which_line++)
        {
        $fixinfo_line = $fixinfo_lines[$which_line];
        chomp ($fixinfo_line);
        if ( $fixinfo_line =~ /FixInfoCUSTOMER/ ) {
            if ($debug) {
                print $debug_out "found the FixInfoCUSTOMER enclosure header\n$fixinfo_line\n";}
            next; }
        if ($MIF)
            {
            # Break down the fix info into problem, work-around, and fix
            # paragraphs.
                
            if (( $fixinfo_line =~ /^RESTATED PROBLEM/ ) || ( $fixinfo_line =~ /^[\s]*Restated Problem/ ))
                {
                $new_para = 0;
                $first_para = 1;
                &cat_file ("mif_spr_para_end_begin");
                &cat_file ("mif_spr_restated");
                    
                $no_problem_statement = 0;
                $fixinfo_line =~ s/RESTATED PROBLEM//;
                $fixinfo_line =~ s/Restated Problem://;
                $fixinfo_line =~ s/Restated Problem//;
                if ($fixinfo_line =~ /^[\s]*$/) {
                    # rest of restated problem line is empty
                    # check rest of fixinfo for a problem statement, if none found, use
                    # spr headline
                    if ($debug) {
                        print $debug_out "found apparently empty PROBLEM line ...\n";}
                    $fixinfo_lines[$which_line] = $fixinfo_line;
                    for ($j=$which_line+1; $j <= $line_count; $j++)
                        {
                        if ($fixinfo_lines[$j] =~ /^[\s]*$/) {
                            next;}
                        else
                            {
                            # non-empty line, is it problem text?
                            if ($debug) {
                                print $debug_out "found something after the PROBLEM line: \n$fixinfo_lines[$j]\n";}
                            if (( $fixinfo_lines[$j] =~ /^WORK AROUND/ ) || ( $fixinfo_lines[$j] =~ /^[\s]*Workaround/ )
                                || ( $fixinfo_lines[$j] =~ /^FIX/ ) || ( $fixinfo_lines[$j] =~ /^[\s]*Fix/ ))
                                {
                                if ($debug) {
                                    print $debug_out "fix/workaround after the PROBLEM line, no problem text\n";}
                                $no_problem_statement = 1;
                                last; }
                            else {
                                # OK, found problem text
                                if ($debug) {
                                    print $debug_out "found useful PROBLEM info: \n$fixinfo_lines[$j]\n";}
                                $no_problem_statement = 0;
                                last;
                                }
                            }
                        }
                    if ($no_problem_statement)
                        { # get the SPR headline and print that instead
                        if ($debug) {
                            print $debug_out "found no useful PROBLEM info, print headline instead\n";}
                        # get SPR headline:
                        $fixinfo_line = get_spr_headline($spr);
                        if ($debug) {
                            print $debug_out "headline: $fixinfo_line\n";}
                        $no_problem_statement = 0;
                        }
                    else {
                        #false alarm, there is problem text, just not on this line
                        $no_problem_statement = 0;
                        next;
                        }
                    }
                }
            elsif (( $fixinfo_line =~ /^WORK AROUND/ ) || ( $fixinfo_line =~ /^[\s]*Workaround/ ))
                {
                $fixinfo_line =~ s/WORK AROUND//;
                $fixinfo_line =~ s/Workaround://;
                $fixinfo_line =~ s/Workaround//;
                # Now try to figure out if the work-around info should be discarded
                if ($debug) {
                    print $debug_out "found the work around field\n";}
                $print_wk_around = 0;
                $fixinfo_lines[$which_line] = $fixinfo_line;
                for ($j=$which_line; $j < $line_count; $j++)
                    {
                    if ($debug) {
                        print $debug_out "$which_line $j $line_count $fixinfo_lines[$j]\n";}
                    if (( $fixinfo_lines[$j] =~ /^FIX/ ) || ( $fixinfo_lines[$j] =~ /^[\s]*Fix/ ))
                        {
                        if ( $print_wk_around == 0 )
                            # done looking, never found anything to print
                            {
                            $which_line=$j-1;
                            $print_wk_around = 2;
                            if ($debug) {
                                print $debug_out "have reached FIX with no work around info\n";}
                            last;
                            }
                        }
                    else
                        {
                        if ( $fixinfo_lines[$j] =~ /^[\s]*(([Nn][Oo][Nn][Ee])|([Nn][\/]?[Aa]))[.]?[\s]*$/ )
                            {
                            if ($debug) {
                                print $debug_out "found match to NONE or n/a\n";}
                            next;
                            }
                        if ($fixinfo_lines[$j] =~ /^[\s]*$/) 
                            {
                            if ($debug) {
                                print $debug_out "found apparently empty line\n";}
                            next;
                            }
                        else
                            {
                            # found something to print:
                            if ($debug) {
                                print $debug_out "have found some work around info:\n$fixinfo_lines[$j]\n";}
                            $print_wk_around = 1;
                            last;
                            }
                        }
                    }
                # here we know whether there was anything in the work around
                if ($print_wk_around == 1)
                    {
                    if ($debug) {
                         print $debug_out "found some stuff worth printing in the work-around, let's print those lines\n";}
                    
                    $new_para = 0;
                    $first_para = 1;
                    #&cat_file ("mif_spr_para_end_begin");
                    &cat_file ("mif_spr_work_around");
                     
                    if ($fixinfo_line =~ /^[\s]*$/) {
                        if ($debug) {
                            print $debug_out "found apparently empty line ....\n";}
                        next; }
                    }
                elsif ( $print_wk_around == 2 )
                    {
                    if ($debug) {
                        print $debug_out "nothing found worth printing in the work-around, skip those lines\n";}
                    $print_wk_around = 0;
                    next;
                    }
                elsif ($print_wk_around == 0)
                    {
                    if ($debug) {
                        print $debug_out "didn't find any more useful text, not even FIX\n";}
                    $which_line=$line_count;
                    last ;                    
                    }
                }
            elsif (( $fixinfo_line =~ /^FIX/ ) || ( $fixinfo_line =~ /^[\s]*Fix/ ))
                {
                # try to figure out if the FIX field is empty, and not print it if it is
                $fixinfo_line =~ s/FIX//;
                $fixinfo_line =~ s/Fix://;
                $fixinfo_line =~ s/Fix//;
                if ($fixinfo_line !~ /^[\s]*$/)
                    {
                    if ($debug) {
                        print $debug_out "found something on the FIX line  $fixinfo_line $print_fix\n";}
                    $print_fix = 1;
                    }
                else
                    {
                    $fixinfo_lines[$which_line] = $fixinfo_line;
                    for ($j=$which_line+1; $j < $line_count; $j++)
                        {
                        if ($fixinfo_lines[$j] =~ /^[\s]*$/) {
                            next;}
                        else
                            {
                            if ($debug) {
                                print $debug_out "found something after the FIX line $fixinfo_lines[$j] $print_fix\n";}
                            $print_fix = 1;
                            last;
                            }
                        }
                    }
                if ($print_fix == 1) 
                    {
                    if ($debug) {
                    	print $debug_out "found some fix info somewhere $print_fix \n";}
                    $new_para = 0;
                    $first_para = 1;
                    #&cat_file ("mif_spr_para_end_begin");
                    &cat_file ("mif_spr_fix");

                    if ($fixinfo_line =~ /^[\s]*$/) {
                        next;}
                    }
                 else
                    {
                    if ($debug) {
                     	print $debug_out "found no useful info after FIX\n";}
                    last;
                    }
                }
            elsif (($fixinfo_line =~ /^[\s]*$/) && (! $first_para))
                {
                #The blank line is not printed, but might be a paragraph break
                $new_para = 1;
                next;
                }

            if (($new_para) && (! $first_para))
                {
                &cat_file ("mif_spr_para_end_begin");
                $new_para = 0;
                }

            $fixinfo_line = text_to_MIF ($fixinfo_line);
            $first_para = 0;
        } # end of if MIF                
        print $where_out "$fixinfo_line";
        $print_count++;

        if ($debug) {
            print $debug_out "\n which_line is $which_line, line_count is $line_count\n";}
        if ($which_line < $line_count-1)
            {
            print $where_out "\n";
            if ($MIF)
                {
                &cat_file ("mif_spr_para_end_begin");
                }
            }

        } #end of loop through fixinfo array

    if (! $print_count) {
        #Apparently found nothing useful at all to print, print the headline
        if ($debug) {
            print $debug_out "Found nothing useful at all to print, printing the headline\n";}
        $fixinfo_line = get_spr_headline($spr);
        if ($debug) {
            print $debug_out "headline: $fixinfo_line\n";}
        if ($MIF) {
            &cat_file ("mif_spr_para_end_begin");
            $fixinfo_line = text_to_MIF ($fixinfo_line);}
        print $where_out "$fixinfo_line";
        print $where_out "\n";
        }
    
    if ($MIF) {
        &cat_file ("mif_spr_para_end"); }

    print $where_out "\n\n";

    if ($verbose)
        {
        # get SPR headline:
        $headline = get_spr_headline($spr);
        
        if ($MIF) 
            { $where_verbose = STDERR;}
        else 
            { $where_verbose = $where_out;}
        

        print $where_verbose "    '".$headline."'\n";
        print $where_verbose "      cust $cust, proj $project, engineer $engineer, disposition $disp, rel $fix_rel\n";
        print $where_verbose "\n";
        }
    if (! $MIF) {
        print $where_out "\n\n";}

    } # end of all SPR info to print

}

sub get_spr_headline () {
    # get SPR headline:
    @headline = get_spr_data ($_[0], "TASK.SUBMITTER_COMMENT");
    chomp($headline[0]);
    $headline[0] =~ s/\n//;
    return $headline[0];
}


sub cat_file () {
    # print the file supplied as input
    open (HEADER, "$tool_dir/$_[0]" ) or die "Unable to open $tool_dir/$_[0]\n";
    while (<HEADER>) {
        print $where_out $_; }
    close(HEADER);
}

sub get_earliest_os () {
    # of two tester-os versions passed in, find the earlier
    if ( (!($_[0] =~ /^R.*/) && ($_[1] =~ /^R.*/)) || ( $_[0] gt $_[1] ) ){
        return $_[1] ; }

    return $_[0] ;
}

sub get_spr_data () {
# get spr (spr_id is $_[0]) data (what to get is $_[1]), return as array
    #go get the bug data from database:
    $local_bugdata = `mysql -u taskuser -ptaskuser -N -B -h mysqlsrv -e 'select $_[1] from TASK,spr where (TASK.IDNUM = spr.IDNUM) and TASK.IDNUM = $_[0]' TASK`;

    chomp($local_bugdata);
    if ($debug) {
        print $debug_out "local_bugdata is $local_bugdata \n";}
    return split /\t/, $local_bugdata;
}

sub text_to_MIF () {
    #MIF needs to have apostrophes, backslashes, and right hoinks escaped
    $_[0] =~ s/'/\xd5/g;
    $_[0] =~ s/\\/BackSlash/g;
    $_[0] =~ s/BackSlash/\\\\/g;
    $_[0] =~ s/>/RightHoink/g;
    $_[0] =~ s/RightHoink/\\>/g;

    $_[0] = "   <String \`".$_[0].'\'>'."\n";
    return $_[0] ;
}

sub add_spr_to_dupe_string() {
    #$_[0] - spr_id
    #$_[1] - dupe string
    $dupe_string = $_[1];
    $dupe_spr = $_[0];

    # add the dupe spr to the dupe string
    if ( $dupe_string ){
        if (!($dupe_string =~ /$dupe_spr/)) {
            $dupe_string = ", $dupe_spr".$dupe_string;}
        }
    else {
        $dupe_string = " & $dupe_spr";
        }

    return $dupe_string;
}
