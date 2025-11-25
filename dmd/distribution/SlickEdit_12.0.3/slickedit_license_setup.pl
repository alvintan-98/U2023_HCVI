#!/usr/bin/perl

print "Checking for existing SlickEdit license...\n";

if (-e "/usr/dmd/3rd_party/SlickEdit_12.0.3/bin/license.dat") {
   print "Checking for existing SlickEdit_12.0.3 license...found.\n";
   exit;
}

print "Checking for existing SlickEdit_12.0.3 license...not found.\n";
print "Installing SlickEdit_12.0.3 license...\n";

$key_found = 0;

# get local host hwaddr
$ifconfig = `/sbin/ifconfig | grep "^eth"`;
chomp $ifconfig;
$hwaddr = (split(' ',$ifconfig))[4];
$hwaddr =~ s/://g;

# match hwaddr to license key
$license_file = "slickedit_license.dat";
unless ( -e $license_file ) {
   die "Unable to locate $license_file\n";
}

@lines = `cat $license_file`;

foreach (@lines) {
   if ( /^INCREMENT progdev/ ) {
	$line1 = $_; 
   } elsif ( /HOSTID/ ) {
	$line2 = $_;
        ($part1,$part2) = split(' ',$line2);
	$hostid = (split('=',$part1))[1];
	$hostid =~ tr/[a-z]/[A-Z]/;

	if ( $hwaddr eq $hostid ) {
	   $key_found = 1;
	   $key = $line1 . $line2;
	   &create_license_file($key);
	   exit;
	}
   }
   
}

if ( $key_found eq 0 ) {
   print "\nInstalling SlickEdit_12.0.3 license...failed\n";
   print "There is no SlickEdit license key assigned to this host.\n";
}

#######################################################################

sub create_license_file {
   local ($key) = shift;

   $file = "bin/license.dat";
   if ( -e $file ) {
	`mv $file $file.orig`;
   }

   open (FILE, ">$file");
   print FILE "$key";
   close (FILE);

   print "Installing SlickEdit license...completed.\n";
}

