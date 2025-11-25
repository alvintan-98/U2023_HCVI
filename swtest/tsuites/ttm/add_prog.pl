#! /user/tools/sun/perl

#Version 1.0
#2004-07-17 Created. Contains minimal error checking. Do not abuse

use strict;
use DBI();
use Cwd;



my $Version = "1.0";
print "\n\nYou are running add_prog.pl Version $Version \n";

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
  print "No database available, try again later\n\n";
  exit 0;
}


###################################################
#Prompt for Data
###################################################

print "Enter Device Name or NickName:\n";
my $name = <STDIN>;
chomp ($name);

print "\nEnter the highest number of sites the loadboard will support: \n";
my $max_sites = <STDIN>;
chomp( $max_sites );

print "\nEnter the number of sites that are active in bin tool when the program loads. \n";
print "If the number is more than 3, enter 3: \n";
my $sqa_sites = <STDIN>;
chomp( $sqa_sites );
if ($sqa_sites > 3) {$sqa_sites = 3;}

print "\nEnter the location where this app will primarily be run. \n";
print "The choices are (WW, SJ, DA): \n";
my $loc = <STDIN>;
chomp( $loc );

print "\nEnter the customer for this app. If you don't know, enter LTX: \n";
my $cust = <STDIN>;
chomp( $cust );

print "\nSelect the number of iterations. The choices are (150, 75) \n";
print "75 should only be used if the running time for the program is 20 seconds or more: \n";
my $iter =  <STDIN>;
chomp($iter);


###################################################
#Display Entered Data for Review
###################################################

print "\n";
print "********************************\n";

print "Device Name ? ";
print $name;
print "\n";

print "Max Sites ? ";
print $max_sites;
print "\n";

print "Active bin tool sites, or 3 if >3 are active ? ";
print $sqa_sites;
print "\n";

print "Location ? ";
print $loc;
print "\n";

print "Customer ? ";
print $cust;
print "\n";

print "Iterations ? ";
print $iter;
print "\n";

print "********************************\n";
print "Is This Information Correct (y/n)?\n";
my $quit = <STDIN>;
chomp $quit;
$quit =~ s/N/n/;
if ( $quit eq "n" )
  {
    print "Please Re-Run This Program And Correct Errors\n";
    $dbh->disconnect();
    exit 0;
  }


###################################################
#Insert Dataset Information
###################################################
#While loop enters multi site and single site
while ($sqa_sites > 0){
  my $sql_string = "INSERT INTO DUT (DUT_Name, sqa_n_sites, LTX_loc, customer, " . 
                                 "max_n_sites, obsolete, iterations, min_pass) ". 
	   	        "VALUES (\"$name\", $sqa_sites, \"$loc\", ". 
		                "\"$cust\", $max_sites, \"N\", $iter, ". 
			        "47)";
  #print $sql_string . "\n";
  $dbh->do($sql_string);
  
  if($sqa_sites > 1){
    $sqa_sites = 1;
  }
  else {
    $sqa_sites = 0;
  }
}

print "Device added.\n\n";

  ###################################################
  # Disconnect From Database
  ###################################################

$dbh->disconnect();

