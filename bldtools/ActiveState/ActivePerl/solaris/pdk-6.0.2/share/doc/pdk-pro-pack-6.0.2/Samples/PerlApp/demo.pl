#!perl -w

#
# This script does not do anything useful.  It just tries to
# show off some PerlApp features.
#

use strict;

use Time::HiRes qw(time sleep);
use File::Basename qw(dirname);
use Digest::MD5;

$| = 1;
$SIG{TERM} = sub {
    print "Hey, who sent me the TERM signal?\n";
    $_ = 80;
};

my $name = PerlApp::get_bound_file("name") || "dude";

print "Hi, $name!\n\n";

print "This program runs in the $PerlApp::TOOL $PerlApp::VERSION.$PerlApp::BUILD environment,\n";

print "is found at \"", PerlApp::exe(), "\",\n";

{
    open(my $fh, "<", PerlApp::exe()) || die "Can't open myself: $!";
    binmode($fh);
    print "and have an md5 checksum of ", Digest::MD5->new->addfile($fh)->hexdigest, ".\n";
}

if (defined $PerlApp::RUNLIB) {
    print "Runlib is \"$PerlApp::RUNLIB\".\n";
}
else {
    print "There is no runlib for this application.\n";
}
if (defined $PerlApp::PERL5LIB) {
    print "Perl programs would pick up extra libraries from '$PerlApp::PERL5LIB'\n";
}

if (my $readme = PerlApp::extract_bound_file("README.txt")) {
    my $dir = dirname($readme);
    print "Files are extracted to the \"$dir\" directory:\n";
    if ($^O eq "MSWin32") {
	Win32::SetChildShowWindow(0) if defined &Win32::SetChildShowWindow;
	system("dir", $dir);
    }
    else {
	system("ls", "-l", $dir);
    }
}

if (@INC) {
    print "My \@INC is:\n";
    print "\t$_\n" for @INC;
}

print "\n";
do 'as.pl';

print "\nOk, let's start count to 100...\n";
sleep(0.5);

for ($_ = 1; $_ <= 100; $_++) {
    sleep(0.2);
    print "$_\n";
}
