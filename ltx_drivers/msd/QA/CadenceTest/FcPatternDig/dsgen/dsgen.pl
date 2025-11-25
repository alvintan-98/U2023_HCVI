# This script generates FX1 pattern files using canned templates
# and common assumptions
#
# Parameters:
# "cpm" "dpmo" "auto": memory type
# <body template file name>
# number of vectors to generate

# Name the parameters
my $memType = shift;
my $templateFile = shift;
my $numVectors = shift;

# print "Parameters:\n";
# print "\tMemory type: $memType\n";
# print "\tTemplate: \"$templateFile\"\n";
# print "\tNumber of vectors: $numVectors\n";
# print "-----------------------------------------------------\n";

&print_header($memType);

open BODY, "<$templateFile" or die "Can not open \"$templateFile\"\n";

my @body;
my @footer;
my $foundFooter = 0;
$bodyVectors = 0;
while (<BODY>) {
    if (/footer/) {
	$foundFooter = 1;
    }
    else { 
	if ($foundFooter) {
	    push(@footer, $_);
	}
	else {
	    push(@body, $_);
	    if (/T=/) {
	        $bodyVectors++;
	    }
	}
    }   
}

&print_body(\@body, $numVectors);
&print_footer(@footer);

sub print_header {
    my $memType = $_[0];
    my %sectType = (
		    "cpm" => ".sect cpm\n", 
		    "dpmo"=> ".sect dpm only\n");

    print ".eva FcPatternDig.eva\n";
    print "\n";
    print ".tset Drive\n";
    print ".tset Comp\n";
    print ".tset Idle\n";

    print ".pattern TestPattern\n";
    print "\t\tallSelectedPins\n";

    print "$sectType{$memType}\n";    
}

sub print_body {
    my ($bodyLines, $totalLines) = @_;
    my $linesPrinted = 0;
    while ($linesPrinted < $totalLines) {
	print @$bodyLines;
	print "\n";
	$linesPrinted += $bodyVectors;
    }
}

sub print_footer {
    print @_;
}
