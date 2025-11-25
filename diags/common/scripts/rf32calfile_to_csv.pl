# Usage perl rf32calfile_to_csv.pl [OptionalFullCallFileName [OptionalFullCSVFileName] ] on a tester

# Description:
# Reads /opt/ltx_nic/calfiles/RF32Calibrtion.xml and creates /tmp.RF32Calibration.csv
# This script mines the xml file by looking for tags and know where the information is that is needed. 
# It assumes a valid xml and does not do any format checking.
# That said it may be prone to changes in the format of the calfile.
# Since the calfile does not contain the key information for the calfactors the RF32 specific factors and headings are hard coded.
# 

print "Running rf32calfile2csv\n";

# default xml file and csv file
$binfilename = "/opt/ltx_nic/calfiles/RF32Calibration";
$txtfilename = "/tmp/RF32Calibration.txt";
$csvfilename = "/tmp/RF32Calibration.csv";

# optional xml file and csv file
if( @ARGV == 1 )
{
   if( $ARGV[0] =~ /-h/ )
   {
      die "\tUsage perl rf32calfile_to_csv.pl [OptionalFullCallFileName [OptionalFullCSVFileName] ] on a tester\n";
   }
   else
   {
      $binfilename = $ARGV[0];
   }
      
}
elsif( @ARGV == 2 )
{
   $binfilename = $ARGV[0];
   $csvfilename = $ARGV[1];
}

@prefixs;
$prefixs[0] = "RF32_NOISE";
$prefixs[1] = "RF32_SCALAR";
$prefixs[2] = "RF32_VECTOR";
$prefixs[3] = "RF32_AWG";

@factors;
$factors[0] = "RF32_NOISE_MEASURE";
$factors[1] = "RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN";	
$factors[2] = "RF32_NOISE_SOURCE";
$factors[3] = "RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN";
$factors[4] = "RF32_NOISE_SOURCE_AND_MEASURE";
$factors[5] = "RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN";
$factors[6] = "RF32_SCALAR_MEASURE_RF_PATH_GAIN"; 
$factors[7] = "RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN";
$factors[8] = "RF32_VECTOR_TWO_PORT_ERROR_TERM";
$factors[9] = "RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN";
$factors[10] = "RF32_VECTOR_ONE_PORT_ERROR_TERM"; 
$factors[11] = "RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN";
$factors[12] = "RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN";
$factors[13] = "RF32_AWG_MODULATION";
$factors[14] = "RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN";
$factors[15] = "RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN";

@headings;
$headings[0] = "RF_MAX_NUM_PORTS,RF_DIG_INSTANCE_NUM,Index,Frequency,RxNoiseColdPower(W),ReceiverGainBandwidthProduct(dBHz),RxYCal,NfSys(dB),";
$headings[1] = "RF_MAX_NUM_PORTS,RF_SRC_PATH_NUM,RF_MAX_NUM_TONES,RF_MAX_NUM_GEN,RF_MAX_NUM_OPTIONS,Index,Frequency,DeltaRFGain(dB),";
$headings[2] = "RF_MAX_NUM_PORTS,Index,Frequency,SrcNoiseEnr(dB),SrcPortDsa(dB),SrcNoiseEnrRxTc/T0,";
$headings[3] = "RF_MAX_NUM_PORTS,Index,Frequency,";
for( $i=0; $i<128; $i++)
{
   $headings[3] = $headings[3]."Dsa".$i."(dB),";
}
$headings[4] = "RF_MAX_NUM_PORTS,RF_MAX_NUM_PORTS,RF_DIG_INSTANCE_NUM,Index,Frequency,NoiseColdPower(W),NoiseHotPower(W),";
$headings[5] = "RF_MAX_NUM_PORT_MODULES,RF_BRICK_NUM,Index,Frequency,";
for( $i=0; $i<256; $i++)
{
   $headings[5] = $headings[5]."Dsa".$i."(dB),";
}
$headings[6] = "RF_MAX_NUM_PORTS,RF_RCV_PATH_NUM,RF_PORT_DISCRIMINATOR_NUM,Index,Frequency,RFGain(dBm),";
$headings[7] = "RF_MAX_NUM_PORT_MODULES,RF_BRICK_NUM,RF_PORT_DIPLEXER_NUM,RF_MAX_NUM_DSAS,RF_PORT_FILTER_NUM,Index,Frequency,DeltaIFGain(dB),";
$headings[8] = "RF_MAX_NUM_PORTS,RF_MAX_NUM_PORTS,RF_RCV_PATH_NUM,RF_DIG_INSTANCE_NUM,Index,Frequency,Port1LeakageE30(real),Port1LeakageE30(imag),Port2LeakageE03(real),Port2LeakageE03(imag),Port2MatchE22(real),Port2MatchE22(imag),TransmissionTrackingPort1E10E32(real),TransmissionTrackingPort1E10E32(imag),Port1MatchE11R(real),Port1MatchE11R(imag),TransmissionTrackingPort2E23E01(real),TransmissionTrackingPort2E23E01(imag),";
$headings[9] = "RF_MAX_NUM_PORTS,RF_MAX_NUM_TONES,RF_MAX_NUM_GEN,RF_MAX_NUM_OPTIONS,Index,Frequency,RFGain(dB),";
$headings[10] = "RF_MAX_NUM_PORTS,RF_RCV_PATH_NUM,Index,Frequency,DirectivityE00(real),DirectivityE00(imag),PortMatchE11(real),PortMatchE11(imag),ReflectionTrackingE10E01(real),ReflectionTrackingE10E01(imag),";
$headings[11] = "RF_MAX_NUM_PORT_MODULES,RF_BRICK_NUM,RF_MAX_NUM_GEN,Index,Frequency,DeltaRFGain(dB),";
$headings[12] = "RF_MAX_NUM_PORTS,RF_SRC_PATH_NUM,RF_MAX_NUM_TONES,RF_MAX_NUM_GEN,RF_MAX_NUM_OPTIONS,Index,Frequency,DeltaRFGain(dB),";
$headings[13] = "RF_MAX_NUM_PORTS,RF_MAX_NUM_GEN,RF_AWG_FILTER_NUM,Index,Frequency,IGain(V/V),QGain(V/V),IOffset(V),QOffset(V),";
$headings[14] = "RF_MAX_NUM_PORT_MODULES,RF_BRICK_NUM,RF_MAX_NUM_OPTIONS/*ampsel*/,RF_DIG_INSTANCE_NUM,Index,Frequency,DeltaIFGain(dB),";
$headings[15] = "RF_MAX_NUM_PORT_MODULES,RF_BRICK_NUM,RF_PORT_DIPLEXER_NUM,RF_PORT_FILTER_NUM,RF_MAX_NUM_OPTIONS,RF_DIG_INSTANCE_NUM,Index,Frequency,DeltaIFGain(dB),";

# processing string
$factortag = "";
$mode = "";
$freq = "";
$DArr = "1";
$idx  = "";
$data = "";
$level = 0;

# translate the calfile to text:
print "\tTranslating calfile $binfilename to text\n";
unlink $txtfilename;
@args = ("/ltx/bin/rfcaldump $binfilename > $txtfilename");
system(@args) == 0 or die "Failed to translate $binfilename to text ($txtfilename)!\n";

# open the calfile and the CSV files
open( TXTFILE, "<$txtfilename") or die "\tFirst Pass Can't open $txtfilename !!!\n";
print "\tReading calfile = $txtfilename\n";

open( CSVFILE, ">$csvfilename") or die "\tFirst Pass Can't open $csvfilename !!!\n";
print "\tWriting to CSV file = $csvfilename\n";

# read all the lines from the calfile one at at time and process making comma separated strings
while( $line=<TXTFILE> )
{
   # remove carrage return and line feed from line string
   chomp($line);

   # debug print
   # print STDOUT "$line\n";

   # process cal factor name line
   if( $line=~/$prefixs[0]|$prefixs[1]|$prefixs[2]|$prefixs[3]/ )
   {
      # get the factor tag string
      $factortag = $line;
      $factortag =~ s/[:|\s]//g; 
 	  $level = 1;
      	
      # print to stdout the factors found
      print STDOUT "\tProcessing falfactor tag $factortag\n";  

      # print heading
      print CSVFILE "\n\n$factortag\n";
      for( $i=0; $i<=15; $i++)
      {
         if( $factortag eq $factors[$i] )
         {
            print CSVFILE "$headings[$i]\n";
         }
      }
   } 
   # process data line
   elsif( $line=~/\s\s\s\s/ && $level != 0)
   {
 	  $level = 3;

      @splitline = split /:/,$line;
      $freq = $splitline[0];
      $freq =~ s/[\s]//g;
      $data = $splitline[1];
      $data =~ s/[\s]/,/g;
      
      # debug print to stdout the idx and freq found
      # print STDOUT "\t\t\tDArr=$DArr IDX=$idx FREQ=$freq DATA=$data\n";   

      print CSVFILE "$mode$idx,$freq$data\n";    

	  $idx  = $idx + 1;
   }
   # process mode line
   elsif( $line=~/\s\s/ && $level != 0)
   {
	  # print a blank line at the end of each mode section
      if ($level == 3)	
      {
	       print CSVFILE "\n";
	  } 

 	  $level = 2;

      $mode = substr($line, 2, -1);
      $mode =~ s/[:]/,/g; 
	  $idx  = 0;
   }
   #ignore the serial numbers
   elsif( $line=~/RF32_SERIAL_NUMBERS/ )
   {
 	  $level = 0;
   }
}
close( TXTFILE );
close( CSVFILE );
unlink $txtfilename;

print STDOUT "\tDone\n";
