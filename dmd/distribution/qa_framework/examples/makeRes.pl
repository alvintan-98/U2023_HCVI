#!/usr/bin/perl

#An Doan
#resource file maker
#5/30/2008
use IO::File;


if( $#ARGV < 0 ){             # not enough arguments, needs atleast 1
   print "Err: Wrong Number of Arguments (".($#ARGV+1).")\n";
   print "USAGE: makeRes <resource.rin> #\n";
   print "<resource.rin>\t: resource input file\n";
   print "#\t\t: optional bucket selection\n";
   print "example		: \n";
   exit;
 }
#disable prints
open FH, ">reslog.txt" ;
select (FH) ;  # send STDOUT to FH

#get the syscon file

$syscon = "/usr/dmd/cmi/bin/syscon";
if (! -e $syscon) {
    $syscon = "syscon";
}
chomp($syscon);
$sysconCmd = $syscon." -x syscon.xml";
print "Running: " . $sysconCmd ."\n";
system($sysconCmd);
#open files and create the new .res
open SYSCON, "< syscon.xml" or die "can't open syscon.xml: $!";
open RIN, "< $ARGV[0]" or die "can't open $ARGV[0]: $!";
$newResFile = $ARGV[0];
$newResFile =~ s/\.\w\w\w//;
$newResFile = $newResFile . ".res";
open RES, "> $newResFile" or die "can't open $newResFile: $!";

if ($ARGV[1] > 0) {
	$selectedBucket = $ARGV[1];
}
else {
	$selectedBucket = 0;
}
#parse availible resources
$currentBucket = 0;
$currentDD1096_16 = 0;
$currentDD1096_32 = 0;
$currentDPS16 = 0;
$currentVIS16 = 0;
$currentDMSDIG = 0;
$currentDMSAWG = 0;
$currentMW = 0;
$currentHDVI = 0;
for ($b = 0;$b <= 3 ;$b++) {
	for ($s = 0; $s <= 9 ; $s++) {
	@bucket[$b] = -1;
	$DD1096_16[$b][$s] = -1;
	$DD1096_32[$b][$s] = -1;
	$DDPIN96[$b][$s] = -1;
	$DPS16[$b][$s] = -1;
	$VIS16[$b][$s] = -1;
	$DMSDIG[$b][$s] = -1;
	$DMSAWG[$b][$s] = -1;
	$MW[$b][$s] = -1;
	$HDVI[$b][$s] = -1;
	}
}

print "\nListing Availible Resources\n\tBucket\tSlot\tName\n";
while (<SYSCON>) {
	if ($_ =~ m/MODULE=\"(\d*)\" NAME=\"(.*)\" PART=\"(.*)\" SERIAL=\"(.*)\" SLOT=\"(\d*)\">/) {
		$module = $1;
		$name = $2;
		$part = $3;
		$serial = $4;
		$slot = $5;
		print "\t$module\t$slot\t$name \n";
		if (@bucket[$currentBucket] != $module) {
			$currentBucket++;
			$currentDD1096_16 = 0;
			$currentDD1096_32 = 0;
			$currentDPIN96 = 0;
			$currentDPS16 = 0;
			$currentVIS16 = 0;
			$currentDMSDIG = 0;
			$currentDMSAWG = 0;
			$currentMW = 0;
			$currentHDVI = 0;
			@bucket[$currentBucket] = $module;
		}
		if ($name =~ m/DD1096-16/) {
			$DD1096_16[$module][$currentDD1096_16++] = $slot;
			$DPIN96[$module][$currentDPIN96++] = $slot;
		}
		if ($name =~ m/DD1096-32/) {
			$DD1096_32[$module][$currentDD1096_32++] = $slot;
			$DPIN96[$module][$currentDPIN96++] = $slot;
		}
		if ($name =~ m/DPS16/) {
			$DPS16[$module][$currentDPS16++] = $slot;
		}
		if ($name =~ m/VIS16/) {
			$VIS16[$module][$currentVIS16++] = $slot;
		}
		if ($name =~ m/DMSDIG/) {
			$DMSDIG[$module][$currentDMSDIG++] = $slot;
		}
		if ($name =~ m/DMSAWG/) {
			$DMSAWG[$module][$currentDMSAWG++] = $slot;
		}
		if ($name =~ m/MULTI_WAVE/) {
			$MW[$module][$currentMW++] = $slot;
		}
		if ($name =~ m/HDVI/) {
			$HDVI[$module][$currentHDVI++] = $slot;
		}
		if ($name =~ m/DIBU/) {
		}
	}
}
print "\n";

while (<RIN>) {
	
	if ($_ =~ m/\$BUCKET_X/) {
		$_ =~ s/\$BUCKET_X/$selectedBucket/;
		$currentBucket = $selectedBucket;
		print "Mapped chassis \$BUCKET_X to $selectedBucket\n";
	}
	if ($_ =~ m/\$BUCKET_(\d)/) {
		$_ =~ s/\$BUCKET_(\d)/$1/;
		$currentBucket = $1;
		print "Mapped chassis \$BUCKET_$1 to $currentBucket\n";
	}

	if ($_ =~ s/\$DD1096\-16_(\d+)/$DD1096_16[$currentBucket][$1]/) {
		if ($DD1096_16[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DD1096-16_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n";
		}
		print "Mapped slot \$DD1096-16_$1 to $DD1096_16[$currentBucket][$1]\n";
	}
	if ($_ =~ s/\$DD1096\-32_(\d+)/$DD1096_32[$currentBucket][$1]/) {
		if ($DD1096_32[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DD1096-32_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n";
		}
		print "Mapped slot \$DD1096-32_$1 to $DD1096_32[$currentBucket][$1]\n";
	}
	if ($_ =~ s/\$DPIN96_(\d+)/$DPIN96[$currentBucket][$1]/) {
		if ($DPIN96[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DPIN96_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n";
		}
		print "Mapped slot \$DPIN96_$1 to $DPIN96[$currentBucket][$1]\n";
	}
	
	if ($_ =~ s/\$DPS16_(\d+)/$DPS16[$currentBucket][$1]/) {
		if ($DPS16[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DPS16__$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$DPS16_$1 to $DPS16[$currentBucket][$1]\n";
	}
		
	if ($_ =~ s/\$VIS16_(\d+)/$VIS16[$currentBucket][$1]/) {
		if ($VIS16[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$VIS16_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$VIS16_$1 to $VIS16[$currentBucket][$1]\n";
	}
		
	if ($_ =~ s/\$DMSDIG_(\d+)/$DMSDIG[$currentBucket][$1]/) {
		if ($DMSDIG[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DMSDIG_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$DMSDIG_$1 to $DMSDIG[$currentBucket][$1]\n";
	}		
	if ($_ =~ s/\$DMSAWG_(\d+)/$DMSAWG[$currentBucket][$1]/) {
		if ($DMSAWG[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$DMSAWG_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$DMSAWG_$1 to $DMSAWG[$currentBucket][$1]\n";
	}
		
	if ($_ =~ s/\$MULTI_WAVE_(\d+)/$MW[$currentBucket][$1]/) {
		if ($MW[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$MULTI_WAVE_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$MULTI_WAVE_$1 to $MW[$currentBucket][$1]\n";
	}
		
	if ($_ =~ s/\$HDVI_(\d+)/$HDVI[$currentBucket][$1]/) {
		if ($HDVI[$currentBucket][$1] == -1) {
		print STDOUT "Warning Resource \$HDVI_$1, cannot be mapped to bucket $currentBucket, insuffucient hardware.\n"
		}
		print "Mapped slot \$HDVI_$1 to $HDVI[$currentBucket][$1]\n";
	}
	
	print RES $_;
}
close SYSCON;
close RIN;
close RES;
system("/bin/rm -rf ./syscon.xml");
exit 0;
