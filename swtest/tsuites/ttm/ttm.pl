#! /user/tools/sun/perl

#Version 3.1
#2004-02-27 Released version 2.0 with new database schema
#2004-03-01 Initial bugs fixed in Version 2.1 Autoprofiler works, fixed DUT_ID bug, cleaned up prompts and output
#2004-03-05 Added no database functionality in Version 2.2. Will only work after DUT table is populated to avoid prompting for program name
#           Also, data now posts at the end of the script except for the initial dataset information, this will be fixed later. 
#2004-03-09 Added 100% prompt free functionality for overnight ttm on checker programs in Version 2.3.
#2004-03-10 Version 2.3.1 now uses iterations field from database to decide how many times to run. 
#           Defaults to 150 when no database is present with the exception of checkers which default ot 5. 
#2004-03-10 Version 2.4 stores auto profiler data localy when a connection to the database cannot be established.
#           Also all data is now posted either to the database or to the file at the end of this script. Now the script
#           can be stopped at any point in its excecution without leaving bad partial datasets in the database.
#           Auto profiler now points to ~/sqa/profiler as opposed to /user/sqa/profiler to avoid network traffic
#2004-03-19 Version 2.5 Will assume program is already loaded and run ONLY once when used in prompt free mode. 
#           Because of this change the script will no longer run the program to count active sites in prompt free mode.
#           A 10 run stabilization period has been added back into the script before data collection begins.
#2004-03-26 Version 2.6 Removed counter reset code which seems to serve no purpose and was adversely affecting test times for Cobba
#           Also, autoprofiler will not run in no prompt mode in order to have enough time to run all overnight diags.
#           Version 2.6 also distinguishes between Blade2000 and Blade2500 without prompting.
#2004-04-27 fixed profiler to work with ~sqa.  this will ensure profiler info is gathered locally at both coasts.
#2004-05-03 Version 2.8 allows data to be entered correctly after PMOS changed all programs to .eva
#	    Also, it no longer assumes a VX250 if the cex command does not work in np mode, now it just terminates.
#2004-08-03 Version 3.0 Added -program flag to autoprofiler. Added explicit disconnect from database when eva file not found in np mode.
#           Added ap mode which is identical to -np mode except that it WILL run auto profiler
#           Fixed the tester type names the script enters into the database when the get_tester_type cex command is not in the OS 
#           Added back the counter reset code removed in 3/26/2004 and modified it to not run when testing Cobba.
#           This was done because a problem with repeatable periodic time spikes was seen in Dallas and this may be the cause.
#           It's possible that this code may need to be removed if it introduces other problems.

use strict;
use DBI();
use Time::Stopwatch;
use Cwd;

my $tester = $ARGV[0];
if ( $tester eq "" )
{
    print "Must Enter A Tester Or Simulator Name\n";
    exit 0;
}

my $Version = "3.1";
print "\n\nYou are running ttm.pl Version $Version \n";


my $np = 0;
my $ap = 0;
if ($ARGV[1] =~ /np/i){$np = 1;}
if ($ARGV[1] =~ /ap/i){$np = 1; $ap = 1;}
my $location = $ARGV[1];
$location =~ s/(ww)/\L$1/i;
$location =~ s/(sj)/\L$1/i;

if ($location eq "ww" || $location eq "sj")
{
  print "Running in $location\n";
}
else
{
  $location = "";
  print "No valid location entered, eva location update will not be requested\n";
}

tie my $timer, 'Time::Stopwatch';

my $promptAnswer; #holds value entered by user at latest prompt

sub prompt
  {

    my($lquestion, %llist) = @_;
    my $lanswer = "";
    while(  $llist{ $lanswer } eq "" )
      {
	my $key;
	my $value;
	my @keys = sort {$a <=> $b} keys %llist;
	my $num_keys = scalar keys %llist;
	my $li = 0;
	for ( $li = 0; $li < $num_keys; $li++ )
	  {
	    print "$keys[ $li ]\t = $llist{ $keys[ $li ] } \n";
	  }
	print $lquestion;
	print " -> ";
	$lanswer = <STDIN>;
	chomp( $lanswer );
	$lanswer =~ s/n/N/;
	$lanswer =~ s/y/Y/;
      }
    $promptAnswer = $lanswer;
    return $llist{ $lanswer  };
  }



###################################################
#Connect to Database 
###################################################

print "Connecting to the database ...\n\n";
my $nodb = 0;
my @nodbdata;
my $dbh = DBI->connect("DBI:mysql:database=testtime;host=penguin.ltx.com",
		       "taskuser", "taskuser") or $nodb = 1;
		       #{'RaiseError' => 1}) or $nodb = 1;
my $sth;
my $ref;
my @ary;

unless($nodb){
  print "The database is available ...\n\n";
}
else{
  print "No database available, saving results to file...\n\n";
}



###################################################
#Get User and Node Info
###################################################

my %yesno;
$yesno{ "Y" } = "Y";
$yesno{ "N" } = "N";

my $loginname = `/usr/ucb/whoami`;
chomp( $loginname );
my $solrev = `/bin/uname -r`;
chomp( $solrev );
my $hostname = `/bin/hostname`;
chomp( $hostname );
my $sun_tc  = "Y";
my $os_local = "N";
my $buildname;
my $os_host;

$buildname = `/user/tools/SUN/showpath -n /ltx`;
chomp ($buildname);

$os_host = `echo $buildname | awk -F: '{print \$1}'`;
chomp ($os_host);
if ($hostname eq $os_host)
  {
    $os_local = "Y";
  }

$buildname =~ s/.*\/(.*)\/.*/$1/;

###################################################
#Get Memory Size
###################################################
my $memsize = `/etc/prtconf |grep  Memory | awk '{print \$3}'`;
chomp ($memsize);

###################################################
#Get CPU Speed
###################################################
my $localcpu = (`/usr/sbin/psrinfo -v | grep MHz | awk \'{print \$6}\'`) [0];
chomp ($localcpu);
if($localcpu =~ s/296/AXMP-300/){}
elsif($localcpu =~ s/448/AXMP-450/){}
elsif($localcpu =~ s/650/BLADE-150/){}
elsif($localcpu =~ s/(1200)/BLADE2000-$1/){}
elsif($localcpu =~ s/1280/BLADE2500-1200/){}
#  unless($np){
#    my $is2500 = &prompt ("Is this a Blade2500 ?" , %yesno );
#    if($is2500 eq "Y"){
#      $localcpu =~ s/000/500/;
#    }
#  }
else{
  print "WRANING: CPU speed " . $localcpu . "MHz is not a valid TTM CPU. YOUR DATA WILL NOT POST!!! \n \n";
  $localcpu = "UNKNOWN";
}

###################################################
#Get Program Information
###################################################

my $progname;
my $dutid;
my $nsites;
my %sites;
my %sitederef;
my %IDs;
my $evaname;
my $eva_loc;
my $location_updated = 0;
my $activesites;
my $prog_host;
my $tplocal = "N";
  ##################################################
  #Find out what's loaded on the tester
  ##################################################

  $evaname = `cex -t $tester -c user_info | grep Path: | awk '{print \$3}'`;
  $evaname =~ s/(.*\/)(.*)/$2/;
  $eva_loc = $1;
  chomp($evaname);
  chomp($eva_loc);
  $prog_host = `/user/tools/SUN/showpath -n $eva_loc | awk -F: '{print \$1}'`;
  chomp ($prog_host);
  if ($hostname eq $prog_host)
    {
      $tplocal = "Y";
    }
  
  unless($np){
    print "Running Program to Determine Active Bins \n";
    `cex -tester $tester -hd 1 -command set_exp TestProgData.TotalPassAllSites 0`;
    `cex -tester $tester -hd 1 -command set_exp TestProgData.TotalFailAllSites 0`;
    `cex -tester $tester -hd 1 -command timeout 120`;
    `cex -tester $tester -hd 1 -command start`;
  }
  $activesites = `cex -tester $tester -hd 1 -command get_exp TestProgData.TotalPassAllSites value`;
  $activesites += `cex -tester $tester -hd 1 -command get_exp TestProgData.TotalFailAllSites value`;
  print $activesites . " Active sites detected \n";
  

  unless($nodb){
    ##################################################
    #Check Database for match
    ##################################################

    #We assume a 1 to 1 correspondance between DUT names and .eva file names 
    $sth = $dbh->prepare("select DUT_ID, DUT_Name, sqa_n_sites from DUT where eva_name = \"$evaname\" ");
    $sth->execute();
  
    my $n = 0;
    while($ref = $sth->fetchrow_hashref())
      {
        $n++;
        $progname = $ref->{'DUT_Name'};
        $sites{$n} = $ref->{'sqa_n_sites'};
        $sitederef{$ref->{'sqa_n_sites'}} = $n;
        $IDs{$n} = $ref->{'DUT_ID'};
      }
    ##############################################################
    #If there is exactly 1 match, we have all the information
    ##############################################################
    if( $n eq 1)
      {
        #$progname is already set
        $nsites = $sites{1};
        $dutid = $IDs{1};
        print "NOTE: TTM for this device only done for " . $nsites . " site(s)!!! \n";
        if( $activesites != $nsites )
          {
            print "WARNING: You have " . $activesites . " active. This is invalid for " .  
  	    "TTM collection on this device. YOUR DATA WILL NOT POST!!! \n";
  	}
      }
      
    ##############################################################
    #If there are multiple matches, we need to determine nsites
    ##############################################################
    elsif($n > 1)  
      {
        #$progname is already set
        my $sfind;
        for ($sfind = 1; $sfind <= $n; $sfind++)
          { 
	    if( $activesites eq $sites{$sfind} )
	      {
    	         $nsites = $activesites;
 	         $dutid = $IDs{$sfind};
	         $sfind = $n + 2;
                 print "TTM for this device will be done for " . $nsites . " site(s)!!! \n";
	      }
	  }
	 
         if($sfind eq ($n + 1)) #invalid number of active sites
           {
	      if ($np){
	        $dbh->disconnect();
	        die "Need user input but running in No Promt mode\n";
	      }
	      
	      print "\n \nWARNING: You have " . $activesites . " sites active. This is invalid for " .  
	            "TTM collection on this device. \n";
	      print "Please adjust the number of active sites in the Bin Tool to one of the valid settings listed for this device. \n";
	      print "Once you have done this, select the corresponding number of sites from the list to proceed. \n \n";
	      print "NOTE: Data will be collected for ALL active sites in the Bin Tool regardless of your selection from the list. \n";
	      print "      If the number of active sites is not one of the choices below, YOUR DATA WILL NOT POST!!! \n \n";
	      foreach my $site (values %sites){
	        print "$site\t = $site \n";
	      }
	      print "Number Of Sites ? -> ";
	      my $siteanswer = <STDIN>;
	      chomp( $siteanswer );
	      $nsites = $siteanswer;
	      $dutid = $IDs{$sitederef{$nsites}};
	   } 
      }
    
    ################################################################
    #If there are no matches, the .eva file was not in the database
    ################################################################ 
    else
      {  
        if ($np){
	  $dbh->disconnect();
	  die "Need user input but running in No Promt mode\n";
	}
	
        my $up_all;
        print "\nWARNING!!! THE PROGRAM CURRENTLY LOADED WAS NOT FOUND IN THE DATABASE!!! \n";
        print "THE PROGRAM MAY BE INCORRECT OR THE DATABASE MAY BE OUTDATED \n \n";
      
        my $update_db = &prompt( "Would you like to update the database with this new program?" , %yesno );
        if($update_db eq "Y")
          {
	    print "\nWould you like the update to affect both single site and multi site (if it exists)? \n";
	    print "Make sure to select Y if both single site and multi site use the same eva!!!\n";
	    print "Select N below if single site and multi site use different program files.\n";
	    $up_all = &prompt("Update single site and multi site ?" , %yesno); 
          }
      
        ######################################
        #Get all known Programs from database
        ###################################### 
	$sth = $dbh->prepare("Select DUT_ID, DUT_Name, sqa_n_sites From DUT Where obsolete = \"N\"");
	$sth->execute();

	my %programs;
	while( $ref = $sth->fetchrow_hashref() ) 
          {
             $programs{$ref->{'DUT_ID'}} = $ref->{'DUT_Name'} . ", " . $ref->{'sqa_n_sites'} . " sites";
          }
	$sth->finish();

	print "Please select a program from the list \n";
	$progname  = &prompt( "Test Program ?" , %programs );
	$dutid = $promptAnswer; #make sure this line is always immediately after the prompt
	$progname =~ s/(.*),\s(.*)\ssites/$1/;
	$nsites = $2;

	######################################
	#Update program data in database
	######################################
	if($update_db eq "Y")
          {
	     print "WARNING: The database will now be updated with the new program file!! \n";
	     my $cont = &prompt( "Proceed with update ?" , %yesno );
	     if($cont eq "N")
	       {
	          print "Aborting database update, continuing with TTM data collection. \n";
	       }
	     else
	       { 
		 ####################
		 #Updating eva name
		 ####################
		 my $up_string = "UPDATE DUT set eva_name = \"$evaname\" WHERE DUT_Name = \"$progname\"";
		 if($up_all eq "N")
	           {$up_string = $up_string . "AND sqa_n_sites = $nsites";}

		 print "Updating test program file name in Database. \n";
		 $dbh->do($up_string);

		 unless($location eq ""){
	           print "Would you like to also update the location of this file? \n";
	           print "The location will be entered into the database as " . $eva_loc . ".\n";
	           $cont = &prompt( "Update location?" , %yesno );
	           if($cont eq "N")
	             {
	        	print "Continuing with TTM Data Collection. \n";
	             }
	           else
	             {
		       #######################
	               #Updating eva location
	               #######################
		       $up_string = "UPDATE DUT set ${location}_eva_loc = \"$eva_loc\" WHERE DUT_Name = \"$progname\"";
		       if($up_all eq "N")
	        	 {$up_string = $up_string . "AND sqa_n_sites = $nsites";}
	               print "Updating test program file location in Database. \n";
	               $dbh->do($up_string);
		       $location_updated = 1;
		     }
		 }
		 print "\n Updates Completed, Continuing with TTM Data Collection.\n";
	       }#end updates
	   }#no updates
	if($activesites != $nsites)
          {
	    print "\nWARNING: You have chosen to run " . $nsites . " sites, however " . $activesites . " sites are currently actiive on the tester. \n";
	    print "         Please leave only " . $nsites . " sites active or YOUR DATA WILL NOT POST!!!\n\n";
	  }
      }#no matches
  }#DB available
  
  else{
    open NODB, ">>nodb";
    select NODB;
    $| = 1;
    select STDOUT;
    $progname = "nodbprogname";
    $nsites = "nodbnsites";
    $dutid = "nodbdutid";
    
    print NODB "*****Begin New Dataset*****\n";
    print NODB "eva = $evaname\n";
    print NODB "active sites = $activesites\n";
  }
  
  if(!$location_updated && !($location eq "")){
    print "\nYou have requested to update the program file location. \n";
    print "The location will be entered into the database as " . $eva_loc . ".\n";
    print "\nWould you like the update to affect both single site and multi site (if it exists)? \n";

    my $up_all = &prompt("Update single site and multi site ?" , %yesno);
    my $up_string = "UPDATE DUT set ${location}_eva_loc = \"$eva_loc\" WHERE DUT_Name = \"$progname\"";
    if($up_all eq "N")
    {$up_string = $up_string . "AND sqa_n_sites = $nsites";}
    print "Updating test program file location in Database. \n";
    unless ($nodb){
      $dbh->do($up_string);
    }
    else{
      print NODB $up_string;
    }
    $location_updated = 1;
  }

  
  
###################################################
#Get Digital Type
###################################################
#Use new CEX command to get tester type once SPR 81254 is complete

my $dig_type = `cex -t $tester -c get_tester_type | awk '{print \$4}'`;
$dig_type =~ s/.*\/.*\/(.*)\./$1/;
chomp($dig_type);
if($dig_type =~ s/(VX)(125)/$1-$2/){}
elsif($dig_type =~ s/(VX)(250)/$1-$2/){}
elsif($dig_type =~ s/(VX)(500)/$1-$2/){}
elsif($dig_type =~ s/(VX)(4)/$1-$2/){}
elsif($dig_type =~ s/(VX)(5)/$1-$2/){} 
elsif($dig_type =~ s/(VX)(6)/$1-$2/){}

#This code will obsolete itself once the CEX command get_tester_type enters all projects
else
  {
    if ($np){
      unless($nodb){$dbh->disconnect();}
      die "Need user input but running in No Promt mode\n";
    }
    else{
      print "WARNING: Could not detect tester type, This OS does not have the necessary CEX command get_tester_type \n";
      print "Please select a tester type from the list below\n";
      my %digtypes;
      $digtypes{ "1" } = "VX-250";
      $digtypes{ "2" } = "VX-500";
      $digtypes{ "3" } = "VX-4";
      $digtypes{ "4" } = "EX-4";
      $digtypes{ "5" } = "VX-5";
      $digtypes{ "6" } = "VX-6";
      $dig_type = &prompt( "Digital Type ?" , %digtypes );
    }
  }


###################################################
#Enter Build Information
###################################################

#my $buildname = "";
#my $curr = "";
#while ( $buildname eq "" )
#{
#    print "\nEnter OS Name -> ";
#    $buildname = <STDIN>;
#    $curr = $buildname;
#    chop ( $buildname );
#}

#print "\nPrev Rev for post analysis-> ";
#my $prev = <STDIN>;


###################################################
#Display Entered Data for Review
###################################################

print "\n";
print "********************************\n";

print "Local Build ? ";
print $os_local;
print "\n";

print "Sun TC ? ";
print $sun_tc;
print "\n";

print "Is Test Program Local ? ";
print $tplocal;
print "\n";

print   "Test Program ? ";
print $progname;
print "\n";

print "Memory Size ? ";
print $memsize;
print "\n";

print "CPU ? ";
print $localcpu;
print "\n";

print "Number Of Sites ? ";
print $nsites;
print "\n";

print "Release Name ? ";
print $buildname;
print "\n";

print "Digital Type ? ";
print $dig_type;
print "\n";

#print "Previous OS ? ";
#print $prev;
#print "\n";
print "********************************\n";
print "\n!!!!!IMPORTANT!!!!!CHECK SCRIPT OUTPUT!!!!!\n";
print "If you received any warnings while the script detected the current setting \n";
print "It is recomended that you select N below, adjust the settings, and re-run this script. \n";
print "If you received no warnings, verify the information above, and continue with the TTM data collection. \n \n";

unless ($np){
  my $quit = &prompt( "Is This Information Correct ?" , %yesno );
  if ( $quit eq "N" )
    {
      print "Please Re-Run This Program And Correct Errors\n";
      $dbh->disconnect() unless ($nodb);
      exit 0;
    }
}

###################################################
#Final Active Sites Check
###################################################
unless($np){
  print "Final check to determine true active sites. \n";
  `cex -tester $tester -hd 1 -command set_exp TestProgData.TotalPassAllSites 0`;
  `cex -tester $tester -hd 1 -command set_exp TestProgData.TotalFailAllSites 0`;
  `cex -tester $tester -hd 1 -command timeout 120`;
  `cex -tester $tester -hd 1 -command start`;
  $activesites = `cex -tester $tester -hd 1 -command get_exp TestProgData.TotalPassAllSites value`;
  $activesites += `cex -tester $tester -hd 1 -command get_exp TestProgData.TotalFailAllSites value`;
}

###################################################
#Begin Data Collection
###################################################

###########################
#Get number of Iterations
###########################
my $iterations = 150;
if ($evaname =~ /_ck/){$iterations = 5;}

unless($nodb){
  $sth = $dbh->prepare("select iterations from DUT where DUT_ID = $dutid" );
  $sth->execute();
  while($ref = $sth->fetchrow_hashref()){
    $iterations = $ref->{'iterations'};
  }
}

#################################
#Set Up tester and Stabilization
#################################
my $cex = "/opt/ltx/ltx_os/com/cex ";
my $cmd = $cex . "-tester " . $tester . " -hd 1 -command timeout 120";
system( $cmd );

$cmd = $cex . "-tester " . $tester . " -hd 1 -command start";

unless($np){
  print "\nStabilizing test time. Program will run 10 times. \n\n";
  for(my $stable = 0; $stable < 10; $stable++){
    system( $cmd );
  }
}

tie my $timer, 'Time::Stopwatch';

print "Begin Test Time Data Collection\n";
unless ($progname eq "TI Cobba"){
  my $cmd_reset_ctr = $cex . "-tester " . $tester . " -hd 1 -command set_exp TestProgData.CurSiteSerial 1";
  my $EVXAStatus = system( $cmd_reset_ctr );
  printf( "Reset FUSION counter returned with value %x.\n", $EVXAStatus);
}

my $i = 0;
my $cex_bin = $cex . "-tester " . $tester . " -hd 1 -command get_exp TestProgData.TotalPassAllSites value";
my $prev_total = `$cex_bin`;
my $setnumber = "placeholder";
my $goodttm = "N";
my $sql_string;
if($nodb){$goodttm = "nodbgoodttm"; print NODB "*****Begin Data*****\n";close NODB;}

###########################
#Run Program
###########################
print "\nRun\tEVXA\tTime\t\tBin\tExp\n";
for ( $i = 0; $i < $iterations; $i++ )
{
    my $start = $timer;
    my $EVXAStatus = system( $cmd );
    my $stop = $timer;
    my $et = ( $stop - $start );
    my $bin_cnt = `$cex_bin`;
    $bin_cnt = $bin_cnt - $prev_total;
    $prev_total = $prev_total + $bin_cnt;

    printf("%d\t%d\t%f\t%d\t%d\n",$i,$EVXAStatus, $et, $bin_cnt, $nsites );
    unless($nodb){
      if (($bin_cnt eq $nsites) && ($EVXAStatus eq 0))
    	  {$goodttm = "Y"; }
      else
          {$goodttm = "N"; }
    }  

    $sql_string = "INSERT INTO entry (entered_on, time, setid, EVXAStatus, bin_cnt, good_TTM) 
                     VALUES ( NOW\(\), \"$et\", \"$setnumber\", \"$EVXAStatus\", \"$bin_cnt\", \"$goodttm\" )";
    push (@nodbdata, $sql_string);
}


###################################################
#Insert Dataset Information
###################################################
$sql_string = "INSERT INTO dataset (entered_on, by_user, build_name, local_install, " . 
                               "suntc, solaris, memory, tester_name, tp_local, ". 
			       "cpu, dig_type, DUT_ID) ".
		      "VALUES (NOW\(\), \"$loginname\", \"$buildname\", \"$os_local\", ". 
		              "\"$sun_tc\", \"$solrev\", \"$memsize\", \"$tester\", ". 
			      "\"$tplocal\", \"$localcpu\", \"$dig_type\", \"$dutid\")";
unless($nodb){
  $dbh->do($sql_string);
}
else{
  print NODB "$sql_string \n";
}
###################################################
#Retrieve Newly Created setid
###################################################

unless($nodb){
  $sth = $dbh->prepare("SELECT max(setid) FROM dataset where by_user = \"$loginname\" ");
  $sth->execute();
  my $ref = $sth->fetchrow_hashref(); 
  $setnumber = $ref->{'max(setid)'};
  $sth->finish();
}
else{
  $setnumber = "nodbsetid";
}


###################################################
#Document Bad Data
###################################################

if ($nsites != $activesites and !$nodb)
  {
    $dbh->do("UPDATE dataset SET comment = \"Bad Data: $progname, $activesites sites\", v_delete = \"Y\" WHERE setid = $setnumber");
  }


###################################################
#Post Data to Database 
###################################################  
if($nodb){open NODB, ">>nodb";}
foreach my $sqlstr (@nodbdata){
  $sqlstr =~ s/placeholder/$setnumber/;
  unless($nodb){
    $dbh->do($sqlstr);
  }
  else{
    print NODB "$sqlstr \n";
  }
}
if($nodb){close NODB;}   


###################################################
#Aggregate Data Entry
###################################################
#Statistical analysis is done even if an invalid number of sites was used

unless($nodb){
  $sth = $dbh->prepare("SELECT max(time) as Maxim, min(time) as Minim, 
                                  avg(time) as Averg, count(*) as Runs, 
				  std(time) as Stdev, setid 
			   FROM entry 
			   WHERE EVXAStatus = 0 AND bin_cnt = $activesites AND setid = $setnumber   
			   GROUP BY setid");
  $sth->execute();


  my $var;
  my $range;
  my $range_ratio;
  while($ref = $sth->fetchrow_hashref())
    {
      $var = $ref->{'Stdev'};
      $var = $var * $var;
      $range =  $ref->{'Maxim'} - $ref->{'Minim'};
      $range_ratio = 0;
      $range_ratio = ( $range / $ref->{'Minim'} * 100) if ($ref->{'Minim'});

      $dbh->do("UPDATE dataset set good_runs = \"$ref->{'Runs'}\", 
    		  		   max_time = \"$ref->{'Maxim'}\", 
				   min_time = \"$ref->{'Minim'}\", 
				   avg_time = \"$ref->{'Averg'}\", 
				   std_dev = \"$ref->{'Stdev'}\",
				   range =  \"$range\",
				   range_ratio = \"$range_ratio\",
				   variance = \"$var\"
				   WHERE setid = \"$ref->{'setid'}\"");

   }

   #v_delete dataset if all runs failed ie: good_runs is null
   $dbh->do("UPDATE dataset set v_delete = \"Y\" where good_runs is null and setid = $setnumber");

   #if v_delete is still null at this pount, then the set is good.
   $dbh->do("UPDATE dataset set v_delete = \"N\" where v_delete is null and setid = $setnumber");

   $sth->finish();

}
  ###################################################
  #Auto Profiler
  ###################################################



   if ($progname =~ m/R3010 \(Reduced Patterns\)/){
          $progname=~s/\(Reduced Patterns\)//;

   }elsif ($progname =~ m/R3010 \(Full Patterns\)/){
          $progname=~s/\(Full Patterns\)//;

   }elsif ($progname =~ m/Sap Red/) {
          $progname =~s/Sap Red/Saphire_Red/;

   }elsif ($progname =~ m/TI Cobba/) {
          $progname =~ s/TI Cobba/Cobba/;

   }elsif ($progname =~ m/Philips VP40578 \(OneC\)/) {
          $progname =~ s/Philips VP40578 \(OneC\)/One_C/;

   }elsif ($progname =~ m/Houdini \(5410\)/) {
          $progname =~ s/\(5410\)//;

   }

   print"\n";
   print "Auto Profiler is now Running. This may take a little time.\n";
   my $profiler;
   my $acc = `ypmatch sqa passwd`;
   my @temp = split /:/, $acc;
   $acc = $temp[5];
   unless($nodb){
    $profiler = $cex .  " -tester " . $tester . " -command start_profiler $acc/profiler/". $progname . " -program -level -nowfc";
    
   }
   else{
     my $pwd = cwd;
     $profiler = $cex .  "-tester " . $tester . " -command start_profiler $pwd/nodbprofiler/" . $evaname . " -program -level -nowfc";
   }
   unless($np && !$ap){ 
     system( $profiler );
   }
   print"\n";
   print"All done. BYE.\n";



  ###################################################
  #Post Run Analysis 
  ###################################################

  #chop($prev);
  #chop($curr);
  #if( $prev && $curr ) {
  #  printf( "Calculating the delta between: %s and %s ....\n", $prev, $curr );
  #
  #  my $prev_cmd = "select avg_time from dataset where build_name = \"$prev\" and DUT_ID = \"$dutid\" and cpu = \"$localcpu\";";
  #
  #  my $curr_cmd = "select avg_time from dataset where build_name = \"$curr\" and DUT_ID = \"$dutid\" and cpu = \"$localcpu\";";
  #
  #  #printf ("prev_cmd = %s\n\n", $prev_cmd);
  #  #printf ("curr_cmd = %s\n\n", $curr_cmd);
  #
  #  $sth = $dbh->prepare($prev_cmd);
  #  $sth->execute();
  #  my $prev_avg;
  #  while($ref = $sth->fetchrow_arrayref())
  #    {
  #     $prev_avg = $ref->[0];
  #    }
  #  $sth->finish(); 
  #  
  #  $sth = $dbh->prepare($curr_cmd);
  #  $sth->execute();
  #  my $curr_avg;
  #  while($ref = $sth->fetchrow_arrayref())
  #    {
  #     $curr_avg = $ref->[0];
  #    }
  # $sth->finish();
  #
  #  printf("Current  average is  : %f\n", $curr_avg );
  #  printf("Previous average is  : %f\n", $prev_avg );
  #  printf("Ratio curr to prev is: %f\n", $curr_avg / $prev_avg );
  #}


  ###################################################
  # Disconnect From Database
  ###################################################

  unless($nodb){
    $dbh->disconnect();
  }

