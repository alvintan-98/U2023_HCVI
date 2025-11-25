

my $abName;
my @chanList;

# Generate single-slot adapter boards for cage 0 (channels 0..127)
foreach (0..7) {
	$abName = "FxBoard" . ($_ + 1);
	@chanList = (16 * $_ .. (16*$_ + 15));
	&print_adapter($abName, \@chanList);
}

# Generate up to 8-site boards for cage 0
foreach (2..8) {
	$abName = "FxBoard1Sites" . ($_);
	@chanList = (0 .. (16*$_ - 1));
	&print_adapter($abName, \@chanList);
}

# Generate up to 8-site boards for cage 0 backwards
foreach (2..8) {
	$abName = "FxBoard8Sites" . ($_);
	@chanList = ((128 - 16*$_) .. 127);
	&print_adapter($abName, \@chanList);
}

@chanList = (0..15, 128..128+15);
&print_adapter("MultiCage2", \@chanList);

@chanList = (0..15, 128..128+15, 256..256+15);
&print_adapter("MultiCage3", \@chanList);

@chanList = (0..15, 128..(128+15), 256..(256+15), 384..(384+15));
&print_adapter("MultiCage4", \@chanList);

@chanList = (0..31, 128..(128+15), 256..(256+15), 384..(384+15));
&print_adapter("MultiCage5", \@chanList);

@chanList = (0..31, 128..(128+31), 256..(256+15), 384..(384+15));
&print_adapter("MultiCage6", \@chanList);

@chanList = (0..31, 128..(128+31), 256..(256+31), 384..(384+15));
&print_adapter("MultiCage7", \@chanList);

@chanList = (0..31, 128..(128+31), 256..(256+31), 384..(384+31));
&print_adapter("MultiCage8", \@chanList);


@chanList = (0..15, 128..128+15);
&print_adapter("DualCage2", \@chanList);

@chanList = (0..15, 128..128+15, 16..31);
&print_adapter("DualCage3", \@chanList);

@chanList = (0..15, 128..128+15, 16..31, (128+16)..(128+31));
&print_adapter("DualCage4", \@chanList);

@chanList = (0..15, 128..128+15, 16..31, (128+16)..(128+31), 32..47);
&print_adapter("DualCage5", \@chanList);

@chanList = (0..15, 128..128+15, 16..31, (128+16)..(128+31), 32..47, (128+32)..(128+47));
&print_adapter("DualCage6", \@chanList);

@chanList = (0..15, 128..128+15, 16..31, (128+16)..(128+31), 32..47, (128+32)..(128+47), 48..63);
&print_adapter("DualCage7", \@chanList);

@chanList = (0..15, 128..128+15, 16..31, (128+16)..(128+31), 32..47, (128+32)..(128+47), 48..63, (128+48)..(128+63));
&print_adapter("DualCage8", \@chanList);


sub print_adapter {
	my ($name, $chanList) = @_;
	print "AdapterBoard $name {\n";
	my @chanList = @$chanList;
	my $numSites = @chanList / 16;
	my $chanIndex = 0;
	foreach my $pin (0..15) {
		my $pinName = "p$pin";
		my $coord = 1 + $pin * 120;
		print "\tPin { Name = $pinName; Ppid = \"$pin\"; XCoord =  (1, $coord); Shape = 16; PinType = ddpin;\n";
		print "\t\tConnection[0] {";
		for (my $site = 1; $site <= $numSites; $site++) {
			print " TesterCh[$site] = $chanList[$pin + 16*($site - 1)];";		
		}
		print " }\n\t}\n";
	}
	if ($numSites > 1) {
		print "\tMaxSite = $numSites;\n";
	}
	print "}\n";
}
