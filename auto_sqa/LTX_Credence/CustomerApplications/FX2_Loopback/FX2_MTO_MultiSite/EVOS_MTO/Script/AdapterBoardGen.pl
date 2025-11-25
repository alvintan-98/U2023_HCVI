     	#!/usr/local/bin/perl5
	
	# Generate DPM for checker board Fails
 
 #my $adapter_board = "MTO_OCTAL_SITES_CRATE_0_2_EX_BOARD";
 #my $adapter_board = "MTO_OCTAL_SITES_CRATE_1_3_EX_BOARD";
 my $adapter_board = "MTO_MULTISITES_EX_BOARD"; 
 
 my $out_file = " > ../board_$adapter_board.evo";

{ &MAIN; }
     	
 sub MAIN {
   my $NumCh = 16;   
   
   
   my $FC = 256;
   my $FF = 272;
   my $FG = 288;
   my $FB = 304;
   my $FD = 320;
   my $FE = 336;
   my $FH = 352;
   my $FA = 368;
   my $FK = 384;
   my $FN = 400;
   my $FP = 416;
   my $FT = 432;   
   my $FL = 448;
   my $FM = 464;
   my $FR = 480;
   my $FS = 496;
    
   my $fk = 0;
   my $fn = 16;
   my $fp = 32;
   my $ft = 48;
   my $fl = 64;
   my $fm = 80;
   my $fr = 96;   
   my $fs = 112;
   my $fc = 128;
   my $ff = 144;
   my $fg = 160;
   my $fb = 176;
   my $fd = 192;
   my $fe = 208;
   my $fh = 224;
   my $fa = 240;
   
   my @upperpin; #Not usin FK for MemAlg pin DFAULT for 15 Sites
   my @lowerpin; #Not usin fk for MemAlg pin
  
   #if ($adapter_board = "MTO_OCTAL_SITES_CRATE_0_4_EX_BOARD") {
   #   @upperpin = ($FK, $FN, $FP, $FT, $FL, $FM, $FR, $FS); #Not usin FK for MemAlg pin
   #   @lowerpin = ($fk, $fn, $fp, $ft, $fl, $fm, $fr, $fs); #Not usin fk for MemAlg pin
   #   $MemLogPin = $fc;
   #}
   #else {
   #   @upperpin = ($FK, $FN, $FP, $FT, $FL, $FM, $FR, $FS); #Not usin FK for MemAlg pin
   #   @lowerpin = ($fk, $fn, $fp, $ft, $fl, $fm, $fr, $fs); #Not usin fk for MemAlg pin
   #   $MemLogPin = $fc; 
   #}

   use Switch;

   switch ($adapter_board) {

	case "MTO_OCTAL_SITES_CRATE_0_2_EX_BOARD" 
	     {	@upperpin = ($FK, $FN, $FP, $FT, $FL, $FM, $FR, $FS); 
      		@lowerpin = ($fk, $fn, $fp, $ft, $fl, $fm, $fr, $fs); 
      		$MemLogPin = $fc; 
		print "\nGenerating Adapterboard $adapter_board\n";
	      }
		      
	case "MTO_OCTAL_SITES_CRATE_1_3_EX_BOARD" 
	     {	@upperpin = ($FC, $FF, $FG, $FB, $FD, $FE, $FH, $FA); 
      		@lowerpin = ($fc, $ff, $fg, $fb, $fd, $fe, $fh, $fa); 
      		$MemLogPin = $fk; 
		print "\nGenerating Adapterboard $adapter_board\n";
	      }
	case "MTO_MULTISITES_EX_BOARD" 
	     {	@upperpin = ($FN, $FP, $FT, $FL, $FM, $FR, $FS, $FC, $FF, $FG, $FB, $FD, $FE, $FH, $FA);  # site 384 - 399 used for MemAlg pin
      		@lowerpin = ($fn, $fp, $ft, $fl, $fm, $fr, $fs, $fc, $ff, $fg, $fb, $fd, $fe, $fh, $fa);  # site 0-15 used for MemAlg pin
      		$MemLogPin = $fk; 
		print "\nGenerating Adapterboard $adapter_board\n";
	      }
	     
	else	
	      { print "\n\nNo Adapter Board Defined.\n\n" }
	}  
   
  
   open(OUTFILE, $out_file);
   
   print OUTFILE "enVision:\"bl8:R15.3.0:S4.2\";\n\n";   	   
   print OUTFILE "AdapterBoard $adapter_board {\n";
   print OUTFILE "	Comment = \"AdapterBoardGen.pl / kkim\";\n";
   
   my $pin_prefix = "FA";
   my $num_sites = $#upperpin;
   
   for (my $i = 0 ; $i < $NumCh ; $i++) {
      
      my $pin_name = sprintf($pin_prefix."%.2d",$i);
 
      print OUTFILE "	   Pin { Name = $pin_name; Ppid = \"$pin_name\"; XCoord = (0,100); Shape = 15; PinType = IO;\n"; 
      print OUTFILE "		   Connection[0] {"; 
   
      for (my $site = 0 ; $site < $num_sites + 1; $site++) {
          
	  my $ch = $upperpin[$site] +$i;
	  my $sites_pos = $site%4;
          
	  printf (OUTFILE " TesterCh[%d] = %-.3d; ", $site+1, $ch );   
      }
      print OUTFILE " }\n";
      print OUTFILE "	   }\n";   }
   
   my $pin_prefix = "fa";
   my $num_sites = $#lowerpin;
  
   for (my $i = 0 ; $i < $NumCh ; $i++) {
      
      my $pin_name = sprintf($pin_prefix."%.2d",$i);
 
      print OUTFILE "	   Pin { Name = $pin_name; Ppid = \"$pin_name\"; XCoord = (0,100); Shape = 15; PinType = IO;\n"; 
      print OUTFILE "		   Connection[0] {"; 
   
      for (my $site = 0 ; $site < $num_sites + 1; $site++) {
          
	  my $ch = $lowerpin[$site] +$i;
	  my $sites_pos = $site%4;
          
	  printf (OUTFILE " TesterCh[%d] = %-.3d; ", $site+1, $ch );
      }
      print OUTFILE " }\n";
      print OUTFILE "	   }\n";   
   }
   
   my $total_sites = $num_sites+1;
   print OUTFILE "	  evMemLogPin = $MemLogPin;\n";
   print OUTFILE "	  evSyncToConfig = True;\n";
   print OUTFILE "	  MaxSite = $total_sites;\n";   
   print OUTFILE "}";
   
   close(OUTFILE);   
    	
}
