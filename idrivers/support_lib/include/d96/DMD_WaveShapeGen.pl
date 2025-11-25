#!/usr/bin/perl

$versionNum = 0.5;
$RuleCheck = 1; # Enforce the rules.
$PrintAll = 0;  # Print all the waveshapes including the ones that are ruled out.
$ShapeType = "Drive";

foreach $opt (@ARGV) {
  #print ("args[$arg_counter] = $opt, $ARGV[$arg_counter]\n");
  if ($opt eq "-h") {
    print " \n  DMD_WaveShapeGen.pl - version: $versionNum\n";
    print "      Generate either Drive or Compare waveshapes for DMD to be used in the Translation Table.\n";
    print "        The outputs go to the terminal.\n\n";
    print "    usage:  DMD_WaveShapeGen.pl {-c, -d, -v, -r, -h}\n";
    print "       Default:  Generate Drive waveshapes\n";
    print "                 Suppress output of ruled out waveshapes\n";
    print "    options:\n";
    print "       -d: Generate Drive waveshapes (Default)\n";
    print "       -c: Generate Compare waveshapes\n";
    print "       -v: Output all the waveshapes including the ones that are ruled out.\n";
    print "       -r: List all the rules for eliminating waveshapes.\n";
    print "       -h: Help\n\n";
    print "    Example:  DMD_WaveShapeGen.pl\n";
    print "                Generates Drive waveshapes\n";
    print "    Example:  DMD_WaveShapeGen.pl -c > cWaveshapes.h\n";
    print "                Generates Compare waveshapes and the output is sent to file 'cWaveshapes.h'\n";
    print "    Example:  DMD_WaveShapeGen.pl -c -r -v\n";
    print "                Generates Compare waveshapes with the rules at the top and include all waveshapes ruled out.\n";
    die "\n";
  }

  if ($opt eq "-d") {
    $ShapeType = "Drive";
  }

  if ($opt eq "-c") {
    $ShapeType = "Compare";
  }

  if ($opt eq "-v") {
    $PrintAll = 1;
  }

  if ($opt eq "-r") {
    if ($ShapeType eq "Drive") {
      print "\n    // ----------------------------------------------------------\n";
      print "    // Rules for eliminating combinations of events:\n";
      print "    //   Rule 1:  DriveData bit 1 or 1NOT must be used first.\n";
      print "    //   Rule 2:  DriveData bits must be used sequentially.\n";
      print "    //   Rule 3:  Drive edge must not precede a DriveOn (DrivePrev).\n";
      print "    //   Rule 4:  DriveOff must not precede a Drive edge.\n";
      print "    //   Rule 5:  Can not have all DriveOff.\n";
      print "    // ----------------------------------------------------------\n";
    }
    if ($ShapeType eq "Compare") {
      print "\n    // ----------------------------------------------------------\n";
      print "    // Rules for eliminating combinations of events:\n";
      print "    //   Rule 1:  CompareData bit 1 or 1NOT must be used first.\n";
      print "    //   Rule 2:  CompareData bits must be used sequentially.\n";
      print "    //   Rule 3:  Only two data bits supported.\n";
      print "    //   Rule 4:  Window Compare open must be followed by close.\n";
      print "    //   Rule 5:  Can not have all DriveOff.\n";
      print "    //   Rule 6:  DriveOff can only be used first.\n";
      print "    // ----------------------------------------------------------\n";
    }
  }
}

if ($ShapeType eq "Drive") {
  doDrvShapes();
}
if ($ShapeType eq "Compare") {
  doCmpShapes();
}
exit;


sub doDrvShapes {

  $DR_P_event = "EVW_DR_P";
  $DR_H_event = "EVW_DR_H";
  $DR_L_event = "EVW_DR_L";
  $D1_event = "EVW_DR_D";
  $D2_event = "EVW_DR_D2";
  $D3_event = "EVW_DR_D3";
  $D1NOT_event = "EVW_DR_DNOT";
  $D2NOT_event = "EVW_DR_D2_NOT";
  $D3NOT_event = "EVW_DR_D3_NOT";
  $DR_OFF_event = "EVW_DR_OFF";
  $XCARE_event = "EVW_XCARE";
  $firstState = "EVW_FIRST_STATE";

  @state_elements = ($DR_P_event,
		     $DR_H_event,
		     $DR_L_event,
		     $D1_event,
		     $D2_event,
		     $D3_event,
		     $D1NOT_event,
		     $D2NOT_event,
		     $D3NOT_event,
		     $DR_OFF_event);

  $numStateElements = 10;

  # Put out the first dummy waveshape to get things going...
  print "\n    // Unknown Previous\n";
  print "{ $firstState },\n";

  for ($events = 1; $events <= 4; $events++) {
    print "\n    // $events event per sequence\n";

    if ($events == 1) {
      ###
      # One event per sequence
      ###

      # First put out the don't care waveshape.
      print "    { $XCARE_event, $firstState },\n";

      for ($state = 0; $state < 10; $state++) {
	$illegalWaveshape = 0;

	if ($RuleCheck == 1) {
	  @this_waveshape = ($state_elements[$state], $firstState);

	  ###
	  # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	  ###
	  if ( ($this_waveshape[0] eq $D2_event) ||
	       ($this_waveshape[0] eq $D2NOT_event) ||
	       ($this_waveshape[0] eq $D3_event) ||
	       ($this_waveshape[0] eq $D3NOT_event) ) {
	    $illegalWaveshape = 1;
	    if ($PrintAll == 1) {
	      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	    }
	  } else {
	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  }
	}

      }

    } elsif ($events == 2) {
      ###
      # Two events per sequence
      ###
      for ($state1 = 0; $state1 < $numStateElements; $state1++) {
	for ($state2 = 0; $state2 < $numStateElements; $state2++) {
	  $illegalWaveshape = 0;

	  if ($RuleCheck == 1) {
	    @this_waveshape = ($state_elements[$state1], $state_elements[$state2], $firstState);

	    ###
	    # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	    ###
	    if ( ($this_waveshape[0] eq $D2_event) ||
		 ($this_waveshape[0] eq $D2NOT_event) ||
		 ($this_waveshape[0] eq $D3_event) ||
		 ($this_waveshape[0] eq $D3NOT_event) ) {
	      $illegalWaveshape = 1;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 2 Checks - DriveData bits must be used sequentially
	    ###
	    if (($this_waveshape[1] eq $D3_event) ||
		($this_waveshape[1] eq $D3NOT_event)) {
	      ## Bit 3 can't be used in a sequence with 2 events
	      $illegalWaveshape = 2;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
	      if ( ($this_waveshape[0] ne $D1_event) && ($this_waveshape[0] ne $D1NOT_event) ) {
		# Bit 2 (D2 or DNOT2) has to follow Bit 1 (D or DNOT)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 3 Checks - DriveOn must not be preceded by a Drive edge
	    ###
	    if ($this_waveshape[1] eq $DR_P_event) {
	      if ( ($this_waveshape[0] ne $DR_P_event) &&
		   ($this_waveshape[0] ne $DR_OFF_event) ) {
		$illegalWaveshape = 3;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 4 Checks - DriveOff must not precede a Drive edge
	    ###
	    if ($this_waveshape[0] eq $DR_OFF_event) {
	      if ( ($this_waveshape[1] ne $DR_P_event) &&
		   ($this_waveshape[1] ne $DR_OFF_event) ) {
		$illegalWaveshape = 4;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 5 Checks - All DriveOff
	    ###
	    if ( ($this_waveshape[0] eq $DR_OFF_event) && ($this_waveshape[1] eq $DR_OFF_event) ) {
	      $illegalWaveshape = 5;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	  } # if ($RuleCheck == 1)

	  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	}
      }

    } elsif ($events == 3) {
      ###
      # Three events per sequence
      ###
      for ($state1 = 0; $state1 < $numStateElements; $state1++) {
	for ($state2 = 0; $state2 < $numStateElements; $state2++) {
	  for ($state3 = 0; $state3 < $numStateElements; $state3++) {
	    $illegalWaveshape = 0;

	    if ($RuleCheck == 1) {
	      @this_waveshape = ($state_elements[$state1], $state_elements[$state2], $state_elements[$state3], $firstState);

	      ###
	      # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	      ###
	      if ( ($this_waveshape[0] eq $D2_event) ||
		   ($this_waveshape[0] eq $D3_event) ||
		   ($this_waveshape[0] eq $D2NOT_event) ||
		   ($this_waveshape[0] eq $D3NOT_event) ) {
		$illegalWaveshape = 1;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 2 Checks - DriveData bits must be used sequentially
	      ###
	      if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
		if ( ($this_waveshape[0] ne $D1_event) &&
		     ($this_waveshape[0] ne $D1NOT_event) ) {
		  # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		} elsif ( ($this_waveshape[2] eq $D1_event) ||
			  ($this_waveshape[2] eq $D1NOT_event) ) {
		  # Bit 1 can not follow Bit 2
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[1] eq $D3_event) || ($this_waveshape[1] eq $D3NOT_event) ) {
		## Bit 3 can only come after Bit 1 followed by Bit 2.
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D2_event) || ($this_waveshape[2] eq $D2NOT_event) ) {
		if ( !( ($this_waveshape[0] eq $D1_event) ||
			($this_waveshape[0] eq $D1NOT_event) ||
			($this_waveshape[1] eq $D1_event) ||
			($this_waveshape[1] eq $D1NOT_event) ) ) {
		  ## Bit 2 can only come after Bit 1.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D3_event) || ($this_waveshape[2] eq $D3NOT_event) ) {
		if (!( (($this_waveshape[1] eq $D2_event) ||
		        ($this_waveshape[1] eq $D2NOT_event)) &&
		       (($this_waveshape[0] eq $D1_event) ||
		        ($this_waveshape[0] eq $D1NOT_event)) )) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 3 Checks - DriveOn must not be preceded by a Drive edge
	      ###
	      if ($this_waveshape[1] eq $DR_P_event) {
		if ( ($this_waveshape[0] ne $DR_P_event) &&
		     ($this_waveshape[0] ne $DR_OFF_event) ) {
		  # DR On can not be preceeded with a drive edge event
		  $illegalWaveshape = 3;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ($this_waveshape[2] eq $DR_P_event) {
		if ( ($this_waveshape[1] ne $DR_P_event) &&
		     ($this_waveshape[1] ne $DR_OFF_event) ) {
		  # DR On can not be preceeded with a drive edge event
		  $illegalWaveshape = 3;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 4 Checks - DriveOff must not precede a Drive edge
	      ###
	      if ($this_waveshape[0] eq $DR_OFF_event) {
		if ( ($this_waveshape[1] ne $DR_P_event) &&
		     ($this_waveshape[1] ne $DR_OFF_event) ) {
		  # DR Off can not proceed a drive edge event
		  $illegalWaveshape = 4;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ($this_waveshape[1] eq $DR_OFF_event) {
		if ( ($this_waveshape[2] ne $DR_P_event) &&
		     ($this_waveshape[2] ne $DR_OFF_event) ) {
		  # DR Off can not proceed a drive edge event
		  $illegalWaveshape = 4;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 5 Checks - All DriveOff
	      ###
	      if ( ($this_waveshape[0] eq $DR_OFF_event) &&
		   ($this_waveshape[1] eq $DR_OFF_event) &&
		   ($this_waveshape[2] eq $DR_OFF_event) ) {

		$illegalWaveshape = 5;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	    } # if ($RuleCheck == 1)

	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  }
	}
      }

    } elsif ($events == 4) {
      ###
      # Four events per sequence
      ###
      for ($state1 = 0; $state1 < $numStateElements; $state1++) {
	for ($state2 = 0; $state2 < $numStateElements; $state2++) {
	  for ($state3 = 0; $state3 < $numStateElements; $state3++) {
	    for ($state4 = 0; $state4 < $numStateElements; $state4++) {
	      $illegalWaveshape = 0;

	      ###
	      # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	      ###
	      if ($RuleCheck == 1) {
		@this_waveshape = ($state_elements[$state1], $state_elements[$state2], $state_elements[$state3], $state_elements[$state4], $firstState);
		if ( ($this_waveshape[0] eq $D2_event) ||
		     ($this_waveshape[0] eq $D3_event) ||
		     ($this_waveshape[0] eq $D2NOT_event) ||
		     ($this_waveshape[0] eq $D3NOT_event) ) {
		  $illegalWaveshape = 1;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
		next if $illegalWaveshape > 0;

		###
		# Rule 2 Checks - DriveData bits must be used sequentially
		###
		if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
		  if ( ($this_waveshape[0] ne $D1_event) &&
		       ($this_waveshape[0] ne $D1NOT_event) ) {
		    # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT) (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[2] eq $D1_event) ||
			    ($this_waveshape[2] eq $D1NOT_event) ||
			    ($this_waveshape[3] eq $D1_event) ||
			    ($this_waveshape[3] eq $D1NOT_event) ) {
		    # Bit 1 can not follow Bit 2 (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[1] eq $D3_event) || ($this_waveshape[1] eq $D3NOT_event) ) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2. (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[2] eq $D2_event) || ($this_waveshape[2] eq $D2NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[3] eq $D1_event) ||
			    ($this_waveshape[3] eq $D1NOT_event) ) {
		    # Bit 1 can not follow Bit 2 (2)
		    $illegalWaveshape = 2.5;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[2] eq $D3_event) || ($this_waveshape[2] eq $D3NOT_event) ) {
		  if (!( (($this_waveshape[1] eq $D2_event) ||
			  ($this_waveshape[1] eq $D2NOT_event)) &&
			 (($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event)) )) {
		    ## Bit 3 can only come after Bit 1 followed by Bit 2.
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[3] eq $D1_event)    ||
			    ($this_waveshape[3] eq $D1NOT_event) ||
			    ($this_waveshape[3] eq $D2_event)    ||
			    ($this_waveshape[3] eq $D2NOT_event)     ) {
		    # Bit 1 can not follow Bit 3 (2)
		    # Bit 2 can not follow Bit 3
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[3] eq $D2_event) || ($this_waveshape[3] eq $D2NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ||
			  ($this_waveshape[2] eq $D1_event) ||
			  ($this_waveshape[2] eq $D1NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[3] eq $D3_event) || ($this_waveshape[3] eq $D3NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ) ) {
		    ## Bit 3 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( !( ($this_waveshape[2] eq $D2_event) ||
			       ($this_waveshape[2] eq $D2NOT_event) ||
			       ($this_waveshape[1] eq $D2_event) ||
			       ($this_waveshape[1] eq $D2NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		###
		# Rule 3 Checks - DriveOn must not be preceded by a Drive edge
		###
		if ($this_waveshape[1] eq $DR_P_event) {
		  if ( ($this_waveshape[0] ne $DR_P_event) &&
		       ($this_waveshape[0] ne $DR_OFF_event) ) {
		    # DR On can not be preceeded with a drive edge event
		    $illegalWaveshape = 3;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ($this_waveshape[2] eq $DR_P_event) {
		  if ( ($this_waveshape[1] ne $DR_P_event) &&
		       ($this_waveshape[1] ne $DR_OFF_event) ) {
		    # DR On can not be preceeded with a drive edge event
		    $illegalWaveshape = 3;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ($this_waveshape[3] eq $DR_P_event) {
		  if ( ($this_waveshape[2] ne $DR_P_event) &&
		       ($this_waveshape[2] ne $DR_OFF_event) ) {
		    # DR On can not be preceeded with a drive edge event
		    $illegalWaveshape = 3;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		###
		# Rule 4 Checks - DriveOff must not precede a Drive edge
		###
		if ($this_waveshape[0] eq $DR_OFF_event) {
		  if ( ($this_waveshape[1] ne $DR_P_event) &&
		       ($this_waveshape[1] ne $DR_OFF_event) ) {
		    # DR Off can not proceed a drive edge event
		    $illegalWaveshape = 4;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ($this_waveshape[1] eq $DR_OFF_event) {
		  if ( ($this_waveshape[2] ne $DR_P_event) &&
		       ($this_waveshape[2] ne $DR_OFF_event) ) {
		    # DR Off can not proceed a drive edge event
		    $illegalWaveshape = 4;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ($this_waveshape[2] eq $DR_OFF_event) {
		  if ( ($this_waveshape[3] ne $DR_P_event) &&
		       ($this_waveshape[3] ne $DR_OFF_event) ) {
		    # DR Off can not proceed a drive edge event
		    $illegalWaveshape = 4;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		###
		# Rule 5 Checks - All DriveOff
		###
		if ( ($this_waveshape[0] eq $DR_OFF_event) &&
		     ($this_waveshape[1] eq $DR_OFF_event) &&
		     ($this_waveshape[2] eq $DR_OFF_event) &&
		     ($this_waveshape[3] eq $DR_OFF_event) ) {

		  $illegalWaveshape = 5;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
		next if $illegalWaveshape > 0;

	      }	# if ($RuleCheck == 1)

	      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	    }
	  }
	}
      }
    }
  }
}


sub doCmpShapes {
  doCmpEvents();
  doCmpWindows();
}

sub doCmpEvents {

  $CP_F_event = "EVW_CP_F";
  $CP_H_event = "EVW_CP_H";
  $CP_L_event = "EVW_CP_L";
  $D1_event = "EVW_CP_D";
  $D2_event = "EVW_CP_D2";
  $D1NOT_event = "EVW_CP_DNOT";
  $D2NOT_event = "EVW_CP_D2_NOT";
  $CP_FNOT_event = "EVW_CP_FNOT";
  $D3_event = "EVW_CP_D3";
  $D3NOT_event = "EVW_CP_D3_NOT";
  $DR_OFF_event = "EVW_DR_OFF";
  $firstState = "EVW_FIRST_STATE";

  @state_elements = ($DR_OFF_event,
		     $CP_H_event,
		     $CP_L_event,
		     $CP_F_event,
		     $D1_event,
		     $D2_event,
		     $D1NOT_event,
		     $D2NOT_event,
		     $CP_FNOT_event,
		     $D3_event,      #D3 is not supported but leave in just in case we change our minds
		     $D3NOT_event,   #D3NOT is not supported but leave in just in case we change our minds
		    );

  $numStrobeElements = 9;   # Only 9 elements to not include D3 and D3NOT


  for ($events = 1; $events <= 4; $events++) {
    print "\n    // $events event per sequence\n";

    if ($events == 1) {
      ###
      # One event per sequence
      ###

      # First put out the single waveshapes.
      print "    { $firstState },\n";

      for ($state = 0; $state < $numStrobeElements; $state++) {
	$illegalWaveshape = 0;

	if ($RuleCheck == 1) {
	  @this_waveshape = ($state_elements[$state], $firstState);

	  ###
	  # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	  ###
	  if ( ($this_waveshape[0] eq $D2_event) ||
	       ($this_waveshape[0] eq $D2NOT_event) ||
	       ($this_waveshape[0] eq $D3_event) ||
	       ($this_waveshape[0] eq $D3NOT_event) ) {
	    $illegalWaveshape = 1;
	    if ($PrintAll == 1) {
	      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	    }
	  } else {
	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  }
	}

      }

    } elsif ($events == 2) {
      ###
      # Two events per sequence
      ###

      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) { # Skip DriveOff
	  $illegalWaveshape = 0;

	  if ($RuleCheck == 1) {
	    @this_waveshape = ($state_elements[$state1], $state_elements[$state2], $firstState);

	    ###
	    # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	    ###
	    if ( ($this_waveshape[0] eq $D2_event) ||
		 ($this_waveshape[0] eq $D2NOT_event) ||
		 ($this_waveshape[0] eq $D3_event) ||
		 ($this_waveshape[0] eq $D3NOT_event) ) {
	      $illegalWaveshape = 1;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 2 Checks - DriveData bits must be used sequentially
	    ###
	    if (($this_waveshape[1] eq $D3_event) ||
		($this_waveshape[1] eq $D3NOT_event)) {
	      ## Bit 3 can't be used in a sequence with 2 events
	      $illegalWaveshape = 2;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
	      if ( ($this_waveshape[0] ne $D1_event) && ($this_waveshape[0] ne $D1NOT_event) ) {
		# Bit 2 (D2 or DNOT2) has to follow Bit 1 (D or DNOT)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	  } # if ($RuleCheck == 1)

	  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	}
      }

    } elsif ($events == 3) {
      ###
      # Three events per sequence
      ###

      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) { # Skip DriveOff
	  for ($state3 = 1; $state3 < $numStrobeElements; $state3++) { # Skip DriveOff
	    $illegalWaveshape = 0;

	    if ($RuleCheck == 1) {
	      @this_waveshape = ($state_elements[$state1], $state_elements[$state2], $state_elements[$state3], $firstState);

	      ###
	      # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	      ###
	      if ( ($this_waveshape[0] eq $D2_event) ||
		   ($this_waveshape[0] eq $D3_event) ||
		   ($this_waveshape[0] eq $D2NOT_event) ||
		   ($this_waveshape[0] eq $D3NOT_event) ) {
		$illegalWaveshape = 1;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 2 Checks - DriveData bits must be used sequentially
	      ###
	      if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
		if ( ($this_waveshape[0] ne $D1_event) &&
		     ($this_waveshape[0] ne $D1NOT_event) ) {
		  # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		} elsif ( ($this_waveshape[2] eq $D1_event) ||
			  ($this_waveshape[2] eq $D1NOT_event) ) {
		  # Bit 1 can not follow Bit 2
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[1] eq $D3_event) || ($this_waveshape[1] eq $D3NOT_event) ) {
		## Bit 3 can only come after Bit 1 followed by Bit 2.
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D2_event) || ($this_waveshape[2] eq $D2NOT_event) ) {
		if ( !( ($this_waveshape[0] eq $D1_event) ||
			($this_waveshape[0] eq $D1NOT_event) ||
			($this_waveshape[1] eq $D1_event) ||
			($this_waveshape[1] eq $D1NOT_event) ) ) {
		  ## Bit 2 can only come after Bit 1.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D3_event) || ($this_waveshape[2] eq $D3NOT_event) ) {
		if (!( (($this_waveshape[1] eq $D2_event) ||
		        ($this_waveshape[1] eq $D2NOT_event)) &&
		       (($this_waveshape[0] eq $D1_event) ||
		        ($this_waveshape[0] eq $D1NOT_event)) )) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	    } # if ($RuleCheck == 1)

	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  }
	}
      }

    } elsif ($events == 4) {
      ###
      # Four events per sequence
      ###

      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) { # Skip DriveOff
	  for ($state3 = 1; $state3 < $numStrobeElements; $state3++) { # Skip DriveOff
	    for ($state4 = 1; $state4 < $numStrobeElements; $state4++) { # Skip DriveOff
	      $illegalWaveshape = 0;

	      ###
	      # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	      ###
	      if ($RuleCheck == 1) {
		@this_waveshape = ($state_elements[$state1], $state_elements[$state2], $state_elements[$state3], $state_elements[$state4], $firstState);
		if ( ($this_waveshape[0] eq $D2_event) ||
		     ($this_waveshape[0] eq $D3_event) ||
		     ($this_waveshape[0] eq $D2NOT_event) ||
		     ($this_waveshape[0] eq $D3NOT_event) ) {
		  $illegalWaveshape = 1;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
		next if $illegalWaveshape > 0;

		###
		# Rule 2 Checks - DriveData bits must be used sequentially
		###
		if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
		  if ( ($this_waveshape[0] ne $D1_event) &&
		       ($this_waveshape[0] ne $D1NOT_event) ) {
		    # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT) (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[2] eq $D1_event) ||
			    ($this_waveshape[2] eq $D1NOT_event) ||
			    ($this_waveshape[3] eq $D1_event) ||
			    ($this_waveshape[3] eq $D1NOT_event) ) {
		    # Bit 1 can not follow Bit 2 (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[1] eq $D3_event) || ($this_waveshape[1] eq $D3NOT_event) ) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2. (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[2] eq $D2_event) || ($this_waveshape[2] eq $D2NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[3] eq $D1_event) ||
			    ($this_waveshape[3] eq $D1NOT_event) ) {
		    # Bit 1 can not follow Bit 2 (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D3_event) || ($this_waveshape[2] eq $D3NOT_event) ) {
		if (!( (($this_waveshape[1] eq $D2_event) ||
		        ($this_waveshape[1] eq $D2NOT_event)) &&
		       (($this_waveshape[0] eq $D1_event) ||
		        ($this_waveshape[0] eq $D1NOT_event)) )) {
		    ## Bit 3 can only come after Bit 1 followed by Bit 2.
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( ($this_waveshape[3] eq $D1_event)    ||
			    ($this_waveshape[3] eq $D1NOT_event) ||
			    ($this_waveshape[3] eq $D2_event)    ||
			    ($this_waveshape[3] eq $D2NOT_event)     ) {
		    # Bit 1 can not follow Bit 3 (2)
		    # Bit 2 can not follow Bit 3
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[3] eq $D2_event) || ($this_waveshape[3] eq $D2NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ||
			  ($this_waveshape[2] eq $D1_event) ||
			  ($this_waveshape[2] eq $D1NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

		if ( ($this_waveshape[3] eq $D3_event) || ($this_waveshape[3] eq $D3NOT_event) ) {
		  if ( !( ($this_waveshape[0] eq $D1_event) ||
			  ($this_waveshape[0] eq $D1NOT_event) ||
			  ($this_waveshape[1] eq $D1_event) ||
			  ($this_waveshape[1] eq $D1NOT_event) ) ) {
		    ## Bit 3 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  } elsif ( !( ($this_waveshape[2] eq $D2_event) ||
			       ($this_waveshape[2] eq $D2NOT_event) ||
			       ($this_waveshape[1] eq $D2_event) ||
			       ($this_waveshape[1] eq $D2NOT_event) ) ) {
		    ## Bit 2 can only come after Bit 1. (2)
		    $illegalWaveshape = 2;
		    if ($PrintAll == 1) {
		      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		    }
		  }
		}
		next if $illegalWaveshape > 0;

	      }	# if ($RuleCheck == 1)

	      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	    }
	  }
	}
      }
    }
  }
}


sub doCmpWindows {

  $CP_F_event = "EVW_CP_F";
  $CP_H_event = "EVW_CP_H";
  $CP_L_event = "EVW_CP_L";
  $D1_event = "EVW_CP_D";
  $D2_event = "EVW_CP_D2";
  $D3_event = "EVW_CP_D3";
  $D1NOT_event = "EVW_CP_DNOT";
  $D2NOT_event = "EVW_CP_D2_NOT";
  $D3NOT_event = "EVW_CP_D3_NOT";
  $CP_FNOT_event = "EVW_CP_FNOT";
  $OPEN_F_event = "EVW_CP_OPEN_F";
  $OPEN_H_event = "EVW_CP_OPEN_H";
  $OPEN_L_event = "EVW_CP_OPEN_L";
  $OPEN_D1_event = "EVW_CP_OPEN_D";
  $OPEN_D2_event = "EVW_CP_OPEN_D2";
  $OPEN_D1NOT_event = "EVW_CP_OPEN_DNOT";
  $OPEN_D2NOT_event = "EVW_CP_OPEN_D2NOT";
  $OPEN_FNOT_event = "EVW_CP_OPEN_FNOT";
  $CLOSE_event = "EVW_CP_CLOSE_D";
  $DR_OFF_event = "EVW_DR_OFF";
  $firstState = "EVW_FIRST_STATE";

  @state_elements = ($DR_OFF_event,
		     $CP_H_event,
		     $CP_L_event,
		     $CP_F_event,
		     $D1_event,
		     $D2_event,
		     $D1NOT_event,
		     $D2NOT_event,
		     $CP_FNOT_event,
		     $D3_event,      #D3 is not supported but leave in just in case we change our minds
		     $D3NOT_event,   #D3NOT is not supported but leave in just in case we change our minds
		    );

  $numStrobeElements = 9;   # Only 9 elements to not include D3 and D3NOT

  @window_elements = ($OPEN_H_event,
		      $OPEN_L_event,
		      $OPEN_F_event,
		      $OPEN_D1_event,
		      $OPEN_D2_event,
		      $OPEN_FNOT_event,
		      $OPEN_D1NOT_event,  #D1NOT not supported be leave in just in case we change our minds
		      $OPEN_D2NOT_event,  #D2NOT not supported be leave in just in case we change our minds
		     );

  $numWindowElements = 6;   # Only 6 elements to not include D1NOT and D2NOT

  print "\n    // Compare Windows\n";
  for ($events = 2; $events <= 4; $events++) {
    if ($events == 2) {

      ###
      # Two events per sequence -- 1 window (open, close)
      ###
      print "    //   1 window (Two events per sequence)\n";
      for ($state1 = 0; $state1 < $numWindowElements; $state1++) {  # Window elements
	$illegalWaveshape = 0;

	if ($RuleCheck == 1) {
	  @this_waveshape = ($window_elements[$state1], $CLOSE_event, $firstState);

	  ###
	  # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	  ###
	  if ( ($this_waveshape[0] eq $OPEN_D2_event) ||
	       ($this_waveshape[0] eq $OPEN_D2NOT_event) ) {
	    $illegalWaveshape = 1;
	    if ($PrintAll == 1) {
	      printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	    }
	  }
	  next if $illegalWaveshape > 0;

	} # if ($RuleCheck == 1)

	printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
      }

    } elsif ($events == 3) {

      ###
      # Three events per sequence
      ###
      print "\n    //   1 window followed by 1 strobe (Three events per sequence)\n";
      for ($state1 = 0; $state1 < $numWindowElements; $state1++) {  # Window elements
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) {  # Strobe elements - skip DriveOff
	  $illegalWaveshape = 0;

	  if ($RuleCheck == 1) {
	    @this_waveshape = ($window_elements[$state1], $CLOSE_event, $state_elements[$state2], $firstState);

	    ###
	    # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	    ###
	    if ( ($this_waveshape[0] eq $OPEN_D2_event) ||
		 ($this_waveshape[0] eq $OPEN_D2NOT_event) ) {
	      $illegalWaveshape = 1;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 2 Checks - DriveData bits must be used sequentially
	    ###
	    if ( ($this_waveshape[2] eq $D2_event) ||
		 ($this_waveshape[2] eq $D2NOT_event) ) {
	      if ( ($this_waveshape[0] ne $OPEN_D1_event) &&
		   ($this_waveshape[0] ne $OPEN_D1NOT_event) ) {
		# Bit 2 (D2 or DNOT2) can only come after Bit 1 window (D or DNOT)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	    if ( ($this_waveshape[2] eq $D3_event) ||
		 ($this_waveshape[2] eq $D3NOT_event) ) {
	      # Bit 2 (D2 or DNOT2) can only come after Bit 1 window (D or DNOT)
	      $illegalWaveshape = 2;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	  } # if ($RuleCheck == 1)

	  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	}
      }
      print "\n    //   1 strobe followed by 1 window (Three events per sequence)\n";
      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {  # Strobe elements
	for ($state2 = 0; $state2 < $numWindowElements; $state2++) {  # Window elements
	  $illegalWaveshape = 0;

	  if ($RuleCheck == 1) {
	    @this_waveshape = ($state_elements[$state1], $window_elements[$state2], $CLOSE_event, $firstState);

	    ###
	    # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	    ###
	    if ( ($this_waveshape[0] eq $D2_event) ||
		 ($this_waveshape[0] eq $D3_event) ||
		 ($this_waveshape[0] eq $D2NOT_event) ||
		 ($this_waveshape[0] eq $D3NOT_event) ) {
	      $illegalWaveshape = 1;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 2 Checks - DriveData bits must be used sequentially
	    ###
	    if ( ($this_waveshape[1] eq $OPEN_D2_event) ||
		 ($this_waveshape[1] eq $OPEN_D2NOT_event) ) {
	      if ( ($this_waveshape[0] ne $D1_event) &&
		   ($this_waveshape[0] ne $D1NOT_event) ) {
		# Bit 2 (D2 or DNOT2) can only come after Bit 1 window (D or DNOT)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	  } # if ($RuleCheck == 1)

	  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	}
      }

    } elsif ($events == 4) {
      ###
      # Four events per sequence
      ###
      print "\n    //   1 window followed by 2 strobes (Four events per sequence)\n";
      for ($state1 = 0; $state1 < $numWindowElements; $state1++) {  # Window elements
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) {  # Strobe elements - Skip DriveOff
	  for ($state3 = 1; $state3 < $numStrobeElements; $state3++) {  # Strobe elements - Skip DriveOff
	    $illegalWaveshape = 0;

	    if ($RuleCheck == 1) {
	      @this_waveshape = ($window_elements[$state1], $CLOSE_event, $state_elements[$state2], $state_elements[$state3], $firstState);

	      ###
	      # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	      ###
	      if ( ($this_waveshape[0] eq $OPEN_D2_event) ||
		   ($this_waveshape[0] eq $OPEN_D2NOT_event) ) {
		$illegalWaveshape = 1;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 2 Checks - DriveData bits must be used sequentially
	      ###
	      if ( ($this_waveshape[2] eq $D2_event) || ($this_waveshape[2] eq $D2NOT_event) ) {
		if (!(($this_waveshape[0] eq $OPEN_D1_event) ||
		      ($this_waveshape[0] eq $OPEN_D1NOT_event)) ) {
		  # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT) (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		} elsif ( ($this_waveshape[3] eq $D1_event) ||
			  ($this_waveshape[3] eq $D1NOT_event) ) {
		  # Bit 1 can not follow Bit 2 (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $D3_event) || ($this_waveshape[2] eq $D3NOT_event) ) {
		## Bit 3 can only come after Bit 1 followed by Bit 2. (2)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      #
	      # is bit follows itself legal?
	      #
	      if ( ($this_waveshape[3] eq $D2_event) || ($this_waveshape[3] eq $D2NOT_event) ) {
		if (!( ($this_waveshape[0] eq $OPEN_D1_event) ||
		       ($this_waveshape[0] eq $OPEN_D1NOT_event) ||
		       ($this_waveshape[2] eq $D1_event) ||
		       ($this_waveshape[2] eq $D1NOT_event) )) {
		  ## Bit 2 can only come after Bit 1. (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[3] eq $D3_event) || ($this_waveshape[3] eq $D3NOT_event) ) {
		  if (!( (($this_waveshape[2] eq $D2_event) ||
			($this_waveshape[2] eq $D2NOT_event)) &&
		       (($this_waveshape[0] eq $OPEN_D1_event) ||
			($this_waveshape[0] eq $OPEN_D1NOT_event))) ) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	    } # RuleCheck

	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  } # for state3
	} # for state2
      } # for state1

      print "\n    //   1 strobe followed by 1 window followed by 1 strobe (Four events per sequence)\n";
      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {  # Strobe elements
	for ($state2 = 0; $state2 < $numWindowElements; $state2++) {  # Window elements
	  for ($state3 = 1; $state3 < $numStrobeElements; $state3++) {  # Strobe elements - Skip DriveOff
	    $illegalWaveshape = 0;

	    if ($RuleCheck == 1) {
	      @this_waveshape = ($state_elements[$state1], $window_elements[$state2], $CLOSE_event, $state_elements[$state3], $firstState);

	      ###
	      # Rule 1 Check - Data bit 1 or 1NOT must be used first
	      ###
	      if ( ($this_waveshape[0] eq $D2_event) ||
		   ($this_waveshape[0] eq $D3_event) ||
		   ($this_waveshape[0] eq $D2NOT_event) ||
		   ($this_waveshape[0] eq $D3NOT_event) ) {
		$illegalWaveshape = 1;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 2 Checks - Data bits must be used sequentially
	      ###
	      if ( ($this_waveshape[1] eq $OPEN_D2_event) || ($this_waveshape[1] eq $OPEN_D2NOT_event) ) {
		if (!(($this_waveshape[0] eq $D1_event) ||
		      ($this_waveshape[0] eq $D1NOT_event)) ) {
		  # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT) (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		} elsif ( ($this_waveshape[3] eq $D1_event) ||
			  ($this_waveshape[3] eq $D1NOT_event) ) {
		  # Bit 1 can not follow Bit 2 (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[3] eq $D2_event) || ($this_waveshape[3] eq $D2NOT_event) ) {
		if (!( ($this_waveshape[1] eq $OPEN_D1_event) ||
		       ($this_waveshape[1] eq $OPEN_D1NOT_event) ||
		       ($this_waveshape[0] eq $D1_event) ||
		       ($this_waveshape[0] eq $D1NOT_event) )) {
		  ## Bit 2 can only come after Bit 1. (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[3] eq $D3_event) || ($this_waveshape[3] eq $D3NOT_event) ) {
		  if (!( (($this_waveshape[1] eq $OPEN_D2_event) || ($this_waveshape[1] eq $OPEN_D2NOT_event)) &&
			 (($this_waveshape[0] eq $D1_event) || ($this_waveshape[0] eq $D1NOT_event))) ) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	    } # RuleCheck

	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  } # for state3
	} # for state2
      } # for state1

      print "\n    //   2 strobes followed by 1 window (Four events per sequence)\n";
      for ($state1 = 0; $state1 < $numStrobeElements; $state1++) {  # Strobe elements
	for ($state2 = 1; $state2 < $numStrobeElements; $state2++) {  # Strobe elements - Skip DriveOff
	  for ($state3 = 0; $state3 < $numWindowElements; $state3++) {  #  Window elements
	    $illegalWaveshape = 0;

	    if ($RuleCheck == 1) {
	      @this_waveshape = ($state_elements[$state1], $state_elements[$state2], $window_elements[$state3], $CLOSE_event, $firstState);

	      ###
	      # Rule 1 Check - Data bit 1 or 1NOT must be used first
	      ###
	      if ( ($this_waveshape[0] eq $D2_event) ||
		   ($this_waveshape[0] eq $D3_event) ||
		   ($this_waveshape[0] eq $D2NOT_event) ||
		   ($this_waveshape[0] eq $D3NOT_event) ) {
		$illegalWaveshape = 1;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      ###
	      # Rule 2 Checks - Data bits must be used sequentially
	      ###
	      if ( ($this_waveshape[1] eq $D2_event) || ($this_waveshape[1] eq $D2NOT_event) ) {
		if (!(($this_waveshape[0] eq $D1_event) ||
		      ($this_waveshape[0] eq $D1NOT_event)) ) {
		  # Bit 2 (D2 or DNOT2) can only come after Bit 1 (D or DNOT) (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		} elsif ( ($this_waveshape[2] eq $OPEN_D1_event) ||
			  ($this_waveshape[2] eq $OPEN_D1NOT_event) ) {
		  # Bit 1 can not follow Bit 2 (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[1] eq $D3_event) || ($this_waveshape[1] eq $D3NOT_event) ) {
		# Bit 3 (D3 or DNOT3) can only come after Bit 2 (D2 or DNOT2)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[2] eq $OPEN_D2_event) || ($this_waveshape[2] eq $OPEN_D2NOT_event) ) {
		if (!( ($this_waveshape[0] eq $D1_event) ||
		       ($this_waveshape[0] eq $D1NOT_event) ||
		       ($this_waveshape[1] eq $D1_event) ||
		       ($this_waveshape[1] eq $D1NOT_event) )) {
		  ## Bit 2 can only come after Bit 1. (2)
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	      if ( ($this_waveshape[3] eq $D3_event) || ($this_waveshape[3] eq $D3NOT_event) ) {
		  if (!( (($this_waveshape[2] eq $D2_event) ||
			($this_waveshape[2] eq $D2NOT_event)) &&
		       (($this_waveshape[0] eq $OPEN_D1_event) ||
			($this_waveshape[0] eq $OPEN_D1NOT_event))) ) {
		  ## Bit 3 can only come after Bit 1 followed by Bit 2.
		  $illegalWaveshape = 2;
		  if ($PrintAll == 1) {
		    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		  }
		}
	      }
	      next if $illegalWaveshape > 0;

	    } # RuleCheck
	    printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	  } # for state3
	} # for state2
      } # for state1


      print "\n    //   2 windows (Four events per sequence)\n";
      for ($state1 = 0; $state1 < $numWindowElements; $state1++) {  # Window elements
	for ($state2 = 0; $state2 < $numWindowElements; $state2++) {  # Window elements
	  $illegalWaveshape = 0;

	  if ($RuleCheck == 1) {
	    @this_waveshape = ($window_elements[$state1], $CLOSE_event, $window_elements[$state2], $CLOSE_event, $firstState);

	    ###
	    # Rule 1 Check - DriveData bit 1 or 1NOT must be used first
	    ###
	    if ( ($this_waveshape[0] eq $OPEN_D2_event) ||
		 ($this_waveshape[0] eq $OPEN_D2NOT_event) ) {
	      $illegalWaveshape = 1;
	      if ($PrintAll == 1) {
		printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	      }
	    }
	    next if $illegalWaveshape > 0;

	    ###
	    # Rule 2 Checks - DriveData bits must be used sequentially
	    ###
	    if ( ($this_waveshape[2] eq $OPEN_D2_event) ||
		 ($this_waveshape[2] eq $OPEN_D2NOT_event) ) {
	      if ( ($this_waveshape[0] ne $OPEN_D1_event) &&
		   ($this_waveshape[0] ne $OPEN_D1NOT_event) ) {
		# Bit 2 (D2 or DNOT2) can only come after Bit 1 window (D or DNOT)
		$illegalWaveshape = 2;
		if ($PrintAll == 1) {
		  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
		}
	      }
	    }
	    next if $illegalWaveshape > 0;

	  } # if ($RuleCheck == 1)

	  printWaveshape ($events+1, @this_waveshape, $illegalWaveshape);
	}
      }
    }
  }
}


sub printWaveshape () {

#  print "printWaveshape() ->  The full parameter list = @_ \n";
  $numEvents = @_[0];
  $ruleInfraction = @_[$numEvents+1];
  if ($ruleInfraction > 0) {
    print "    // {";  # Rule infraction.  Comment out this line,
  } else {
    print "    {";
  }
  for ($element = 1; $element <= $numEvents; $element++) {
    if ($element == 1) {
      print " @_[$element]";
    } else {
      print ", @_[$element]";
    }
  }
  if ($ruleInfraction > 0) {
    print " },  (Rule: $ruleInfraction)\n";  # Display the rule infraction
  } else {
    print " },\n";
  }
}
