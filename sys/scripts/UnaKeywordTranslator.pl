#!/user/tools/linux/Development/perl/latest/bin/perl

# USAGE: /vobs/sys/scripts/UnaKeywordTranslator.pl input.una > output.una
# Do not use the same input file for the output file. Doing so will erase
# the file.

use strict;
use 5.10.0;
use IO::File;
use lib '/user/tools/LINUX/Development/perl/extralibs/';
use Regexp::Common;

my $UNISON_VERSION_STR = 'U1.0';

my $FILE = $ARGV[0];
if (scalar @ARGV != 1)
{
    say "USAGE: $0 input.una > output.una";
    die "Expected 1 argument, got " . scalar @ARGV;
}
my $POSTFIX_TEXT = "";
{
    my $keywordsHash = genKeywordsHash();
    
    sub ReplaceKeyword
    {
        my ($word,$hash,$ind) = @_;
        if (exists $hash->[1]{$word})
        {
            if (ref $hash->[1]{$word} eq "ARRAY")
            {
                return $hash->[1]{$word}[$ind];
            }
            return $hash->[1]{$word};
        }

        if (ref $keywordsHash->{default}[1]{$word} eq "ARRAY")
        {
            return $keywordsHash->{default}[1]{$word}[$ind];
        }
        return $keywordsHash->{default}[1]{$word};
    }

    sub recurse
    {
        my $text = shift;
        my $data = shift;

        my $replace = sub
        {
            return replace($data,shift);
        };
    
        my ($header) = ($text =~ /^([^\n]+[\n\r]*)/cg);
    
        my $output = $header;
    
        while($text =~ m/
            \G([^{}]*)
            (                   # start of capture buffer 1
            {                   # match an opening angle bracket
                (?:               
                    [^{}]++     # one or more non angle brackets, non back
                      |                  
                    (?2)        # found < or >, so recurse to capture buff
                )*                 
            }                   # match a closing angle bracket
            [\n\r]*)                   # end of capture buffer 1
            /xcg)
        {
            my $prefix = $1;
            my $block = $2;
            my $temp = $prefix;
            $temp =~ s/<<<C\d+>>>//g;
            my ($label) = ($temp =~ /^(?:.*;)?\s*([^\s]+).*?$/s);

            {
                my $hash = $keywordsHash->{default};
                $prefix =~ s#\b(?<!\.)($hash->[0])(?!\.)\b#ReplaceKeyword($1,$hash,0)#ge;
                $output .= $prefix;
            }
            {
                my $tempLabel = $label;
                my $hash = (exists $keywordsHash->{sublist}{$tempLabel}) ?
                                $keywordsHash->{sublist}{$tempLabel} :
                                $keywordsHash->{default};

                my $keywords = qr/(?:$hash->[0])/;

                if ($label eq "TimeSet")
                {
                    $block =~ s#\b(evEdge|evCompare)(\s+)([^\s]+)\b#ReplaceKeyword($1,$hash,1).$2.$replace->($3)#gex;
                }

                $block =~ s#\b(?<!\.)(?<!LTXC::)($keywords)(?!\.)(?!:;)\b#ReplaceKeyword($1,$hash,1)#gex;

                $output .= $block;
            }
    
        }
        if ($text =~ m/(.+)$/scg)
        {
            $output .= $1;
        }
        return $output;
    
    }
}

parse($FILE);


sub parse
{
    my $file = shift;
    my $fh = new IO::File($file,"r");

    if ( defined $fh )
    {
        my $text = do { local $/; <$fh> };

        my ($text,$data) = pre_parse($text); # Remove all comments / quotes, change headline
        $text = recurse($text,$data);
        print post_parse($text,$data);
        undef $fh;
    }
    else
    {
        die "Failed to open file: $file";
    }
}

sub replace
{
    my ($data,$text) = @_;
    state $iter = 0;
    if ($text =~ /^["']/)
    {
        $text =~ s#(?<!LTXC::)(RandomizedOffset)#LTXC::$1#g;
    }
    $data->{$iter} = $text;
    my $ret = "<<<C${iter}>>>";
    $iter++;
    return $ret;
}

sub pre_parse
{
    my $text = shift;
    my $data = {};

    my $iter = 0;
    my $replace = sub
    {
        return replace($data,shift);
    };

    # Modify the headline
    # Match:
    # (enVision|enVision-Unison|Unison|Unison-UDS):"...:...:S#";
    # Replace with:
    # (Unison|Unison-UDS):U1.0:S#;
    # 
    # Also matches enVisionObject:"..." and enVisionObject:"...:S#"
    my ($count) = ($text =~ s/^(?:enVision(?:(?<suffix>Object)|-Unison)?|Unison(?<suffix>-UDS)?):\s*"(?:[^;"]+?)(?::(?<rev>S[\d\.]+))?"\s*;/
                              $replace->("Unison".$+{suffix}.":".$UNISON_VERSION_STR.(exists $+{rev} ? ":".$+{rev} : "").";")
                             /xe);

    #if ($count != 1)
    #{
        #my ($headline) = ($text =~ /^([^\n]+)/s);
        #die "Unrecognized headline: $headline";
    #}

    # Remove all comments/quotes
    $text =~ s#($RE{comment}{'C++'}|$RE{quoted})#$replace->($1)#gse;
    
    #my $endRegex = qr/([^\}]+)$/s;
    #if ($text =~ /$endRegex/)
    #{
    #    $POSTFIX_TEXT = $1;
    #    $text =~ s/$endRegex//;
    #}
    return ($text,$data);
}

sub post_parse
{
    my ($text,$data) = @_;
    my $fix = sub
    {
        my $index = shift;
        return $data->{$index};
    };
    $text =~ s/<<<C(\d+)>>>/$fix->($1)/ge;

    return $text;
}


sub genListRe
{
    my (@list) = @_;
    my $reg = join("|",@list);
    return qr/$reg/;
}

sub genKeywordsHash
{
    my $hash = {};

    my $pio =
    {
        "Rate"                            => "__Rate",
        "Default"                         => "__Default",
        "Format"                          => "__Format",
        "Signals"                         => "__Signals",
        "TriggerRef"                      => "__TriggerRef",
        "Constant"                        => "__Constant",
        "Duplicate"                       => "__Duplicate",
        "Bus"                             => "__Bus",
        "ChainLength"                     => "__ChainLength",
        "ScanLength"                      => "__ScanLength",
        "Fill"                            => "__Fill",
        "PreFill"                         => "__PreFill",
        "PostFill"                        => "__PostFill",
        "Radix"                           => "__Radix",
        "Floating"                        => "__Floating",
        "Fixed"                           => "__Fixed",
        "Decimal"                         => "__Decimal",
        "Octal"                           => "__Octal",
        "Hex"                             => "__Hex",
        "ByName"                          => "__ByName",
        "EntryState"                      => "__EntryState"
    };

    my $wio =
    {
        "Period"                          => "__Period",
        "Cell"                            => "__Cell",
        "Drive"                           => "__Drive",
        "Compare"                         => "__Compare",
        "Expect"                          => "__Expect",
        "Waveform"                        => "__Waveform",
        "EdgeMarker"                      => "__EdgeMarker",
        "CompareData"                     => "__CompareData",
        "CompareDataHold"                 => "__CompareDataHold",
        "CompareDataNot"                  => "__CompareDataNot",
        "CompareHigh"                     => "__CompareHigh",
        "CompareLow"                      => "__CompareLow",
        "CompareHighHold"                 => "__CompareHighHold",
        "CompareLowHold"                  => "__CompareLowHold",
        "CompareHighIfOne"                => "__CompareHighIfOne",
        "CompareLowIfZero"                => "__CompareLowIfZero",
        "CompareFloat"                    => "__CompareFloat",
        "CompareFloatNot"                 => "__CompareFloatNot",
        "CompareOpenData"                 => "__CompareOpenData",
        "CompareOpenHigh"                 => "__CompareOpenHigh",
        "CompareOpenLow"                  => "__CompareOpenLow",
        "CompareOpenFloat"                => "__CompareOpenFloat",
        "CompareOpenFloatNot"             => "__CompareOpenFloatNot",
        "CompareClose"                    => "__CompareClose",
        "CompareCloseFloat"               => "__CompareCloseFloat",
        "CompareCloseFloatNot"            => "__CompareCloseFloatNot",
        "CaptureData"                     => "__CaptureData",
        "CaptureInvertData"               => "__CaptureInvertData",
        "CaptureWindow"                   => "__CaptureWindow",
        "CaptureInvertWindow"             => "__CaptureInvertWindow",
        "DriveHigh"                       => "__DriveHigh",
        "DriveHighIfOne"                  => "__DriveHighIfOne",
        "DriveHighIfZero"                 => "__DriveHighIfZero",
        "DriveHighIfOn"                   => "__DriveHighIfOn",
        "DriveHighIfOnAndOne"             => "__DriveHighIfOnAndOne",
        "DriveHighIfOnAndZero"            => "__DriveHighIfOnAndZero",
        "DriveLow"                        => "__DriveLow",
        "DriveLowIfZero"                  => "__DriveLowIfZero",
        "DriveLowIfOne"                   => "__DriveLowIfOne",
        "DriveLowIfOn"                    => "__DriveLowIfOn",
        "DriveLowIfOnAndZero"             => "__DriveLowIfOnAndZero",
        "DriveLowIfOnAndOne"              => "__DriveLowIfOnAndOne",
        "DriveData"                       => "__DriveData",
        "DriveDataIfOn"                   => "__DriveDataIfOn",
        "DriveDataNot"                    => "__DriveDataNot",
        "DriveDataNotIfOn"                => "__DriveDataNotIfOn",
        "DriveOff"                        => "__DriveOff",
        "DriveOn"                         => "__DriveOn",
        "SetupToDriveHigh"                => "__SetupToDriveHigh",
        "SetupToDriveHighIfDataOne"       => "__SetupToDriveHighIfDataOne",
        "SetupToDriveHighIfDataZero"      => "__SetupToDriveHighIfDataZero",
        "SetupToDriveLow"                 => "__SetupToDriveLow",
        "SetupToDriveLowIfDataZero"       => "__SetupToDriveLowIfDataZero",
        "SetupToDriveLowIfDataOne"        => "__SetupToDriveLowIfDataOne",
        "SetupToDriveData"                => "__SetupToDriveData",
        "SetupToDriveDataNot"             => "__SetupToDriveDataNot",
        "Control"                         => "__Control",
        "Calibrate"                       => "__Calibrate",
        "DSPEvent"                        => "__DSPEvent",
        "LoadTimed"                       => "__LoadTimed",
        "LoadOff"                         => "__LoadOff",
        "LoadOn"                          => "__LoadOn",
        "PullUp"                          => "__PullUp",
        "PullDown"                        => "__PullDown",
        "Vterm"                           => "__Vterm",
        "SingleEnded"                     => "__SingleEnded",
        "DriveDiff"                       => "__DriveDifferential",
        "LowVoltage"                      => "__LowVoltage",
        "LowVoltageDiff"                  => "__LowVoltageDifferential",
        "NonMuxed"                        => "__NonMuxed",
        "Muxed"                           => "__Muxed",
        "Serial"                          => "__Serial",
        "Other"                           => "__Other",
        "DSPSend"                         => "__DSPSend",
        "SendDspData"                     => "__SendDspData",
        "SendDspDataIncr"                 => "__SendDspDataIncr",
        "Care"                            => "__Care",
        "DontCare"                        => "__DontCare",
        "PeriodMarker"                    => "__PeriodMarker",
        "CInvert"                         => "__CInvert",
        "Constraints"                     => "__Constraints",
        "MaxEdgeValue"                    => "__MaxEdgeValue",
        "MinEdgeValue"                    => "__MinEdgeValue",
        "Capture"                         => "__Capture",
        "EndCapture"                      => "__EndCapture",
        "BankSwitch"                      => "__BankSwitch",
        "EntryState"                      => "__EntryState",
        %$pio
    };

    my $pdb =
    {
        "Count"                           => "__Count",
        "Vector"                          => "__Vector",
        "LineNo"                          => "__LineNo",
        "Label"                           => "__Label",
        "WFTRef"                          => "__WFTRef",
        "TimeSet"                         => "__TimeSet",
        "uInst"                           => "__uInst",
        "DspRef"                          => "__DspRef",
        "Pins"                            => "__Pins",
        "Period"                          => "__Period",
        "TriggerRef"                      => "__TriggerRef"

    };

    my $erf =
    {
        "DynamicLink"                     => "__DynamicLink",
        "UnitTestLibrary"                 => "__UnitTestLibrary"
    };

    my $aio =
    {
        "AdapterBoard"                    => "__AdapterBoard",
        "PinGroup"                        => "__PinGroup",
        "Levels"                          => "__Levels",
        "PatternGroup"                    => "__PatternGroup",
        "Spec"                            => "__Spec",
        "Param"                           => "__Param",
        "PinType"                         => "__PinType",
        "OperatorVariable"                => "__OperatorVariable",
        "Plot"                            => "__Plot",
        "ReservedWord"                    => "__ReservedWord",
        "TestMethod"                      => "__TestMethod",
        "Mask"                            => "__Mask",
        "Trigger"                         => "__Trigger",
        "Pin"                             => "__Pin",
        "Icon"                            => "__Icon",
        "Log"                             => "__Log",
        "PatternSequence"                 => "__PatternSequence",
        "TestProg"                        => "__TestProg",
        "Axis"                            => "__Axis",
        "WaveformCapture"                 => "__WaveformCapture",
        "Thread"                          => "__Thread",
        "Zipper"                          => "__Zipper",
        "Hardware"                        => "__Hardware",
        "Search"                          => "__Search",
        "UserFunction"                    => "__UserFunction",
        "DLogFormat"                      => "__DLogFormat",
        "MicroFlowMid"                    => "__MicroFlowMid",
        "ExtIntfMid"                      => "__ExtIntfMid",
        "NullObject"                      => "__NullObject",
        "Pattern"                         => "__Pattern",
        "PatternLoadVar"                  => "__PatternLoadVar",
        "WaveformTable"                   => "__WaveformTable",
        "MicroFlow"                       => "__MicroFlow",
        "SignalHeader"                    => "__SignalHeader",
        "CaptureWFTable"                  => "__CaptureWFTable",
        "ExtInterface"                    => "__ExtInterface",
        "WaferDescriptor"                 => "__WaferDescriptor",
        "TranslationSetup"                => "__TranslationSetup",
        "Flow_"                           => "__Flow",
        "SubFlowInstance"                 => "__SubFlowInstance",
        "SubFlow"                         => "__SubFlow",
        "FlowNodeInstance"                => "__FlowNodeInstance",
        "FlowNode_"                       => "__FlowNode",
        "Bin_"                            => "__Bin",
        "PinState"                        => "__PinState",
        "BinMap"                          => "__BinMap",
        "SuspendState"                    => "__SuspendState",
        "Margin"                          => "__Margin",
        "ExprContext"                     => "__ExpressionContext",
        "EVO_Calibration"                 => "__Calibration",
        "MemoryDescriptor"                => "__MemoryDescriptor",
        "MemoryBitMap"                    => "__MemoryBitMap",
        "Cadence"                         => "__Cadence",
        "SetupConnection"                 => "__SetupConnection",
        "ExprObject"                      => "__ExpressionObject",
        "ExternalRef"                     => "__ExternalRef",
        "PatternMap"                      => "__PatternMap",
        "ETest"                           => "__ETest",
        "PatternDebug"                    => "__PatternDebug",
        "ev_MixedSignalDigital"           => "__MixedSignalDigital",
        "LimitTable"                      => "__LimitTable",
        "DecisionTable"                   => "__DecisionTable",
        "GraphicalDebug"                  => "__GraphicalDebug",
        "PatternSetup"                    => "__PatternSetup",
        "TimeSet"                         => "__TimeSet",
        "UserFormat"                      => "__UserFormat",
        "AliasMap"                        => "__AliasMap",
        "SyncTable"                       => "__SyncTable",
        "UTLTestMethod"                   => "__UTLTestMethod",
        "UTLFunction"                     => "__UTLFunction",
        "UTLDatalogMethod"                => "__UTLDatalogMethod",
        "FunctionCall"                    => "__FunctionCall",
        "ApplicationLibrary"              => "__ApplicationLibrary",
        "Breakpoint"                      => "__Breakpoint",
        "True"                            => "__True",
        "False"                           => "__False",
        "Result"                          => "__Result",
        "PortExpr"                        => "__PortExpression",
        "PortAction"                      => "__PortAction",
        "Entry"                           => "__Entry",
        "Exit"                            => "__Exit",
        "LoopExpr"                        => "__LoopExpression",
        "LoopNotify"                      => "__LoopNotify",
        "LoopDepth"                       => "__LoopDepth",
        "Arg"                             => "__Arg",
        "Name"                            => "__Name",
        "Comment"                         => "__Comment",
        "Type"                            => "__Type",
        "Expr"                            => "__Expression",
        "String"                          => "__String",
        "Value"                           => "__Value",
        "Direction"                       => "__Direction",
        "Mode"                            => "__Mode",
        "Mux"                             => "__Mux",
        "Background"                      => "__Background",
        "evTesterChCal"                   => "__TesterChannelCal",
        "Ppid"                            => "__Ppid",
        "TesterCh"                        => "__TesterChannel",
        "XCoord"                          => "__XCoord",
        "GridCoord"                       => "__GridCoord",
        "Shape"                           => "__Shape",
        "Data"                            => "__Data",
        "Group"                           => "__Group",
        "Title"                           => "__Title",
        "Number"                          => "__Number",
        "Column"                          => "__Column",
        "Category"                        => "__Category",
        "Rev"                             => "__Rev",
        "Node"                            => "__Node",
        "Port"                            => "__Port",
        "PortNumber"                      => "__PortNumber",
        "StartNode"                       => "__StartNode",
        "Bin"                             => "__Bin",
        "Exec"                            => "__Exec",
        "SpecPairs"                       => "__SpecPairs",
        "Connect"                         => "__Connect",
        "To"                              => "__To",
        "Device"                          => "__Device",
        "MaxCount"                        => "__MaxCount",
        "CheckOverFlow"                   => "__CheckOverFlow",
        "Color"                           => "__Color",
        "ParamCheck"                      => "__ParamCheck",
        "File"                            => "__File",
        "Path"                            => "__Path",
        "Start"                           => "__Start",
        "Stop"                            => "__Stop",
        "Status"                          => "__Status",
        "Row"                             => "__Row",
        "evRow"                           => "__Row",
        "evSubRow"                        => "__SubRow",
        "evSyncRow"                       => "__SyncRow",
        "State"                           => "__State",
        "Slope"                           => "__Slope",
        "Time"                            => "__Time",
        "From"                            => "__From",
        "Field"                           => "__Field",
        "Offset"                          => "__Offset",
        "Anchor"                          => "__Anchor",
        "TimingRelation"                  => "__TimingRelation",
        "Cycle"                           => "__Cycle",
        "Index"                           => "__Index",
        "Aliases"                         => "__Aliases",
        "Width"                           => "__Width",
        "NumPorts"                        => "__NumberPorts",
        "Marker"                          => "__Marker",
        "FocusCal"                        => "__FocusCal",
        "StdCalOnly"                      => "__StandardCalOnly",
        "ResolveAndLoad"                  => "__ResolveAndLoad",
        "BreakFilter"                     => "__BreakFilter",
        "DatalogFilter"                   => "__DatalogFilter",
        "TraceFilter"                     => "__TraceFilter",
        "Comments"                        => "__Comments",
        "TrigRow"                         => "__TriggerRow",
        "ClassType"                       => "__ClassType",
        "Item"                            => "__Item",
        "ObjPos"                          => "__ObjectPos",
        "ObjName"                         => "__ObjectName",
        "TrigState"                       => "__TriggerState",
        "TrigIndex"                       => "__TriggerIndex",
        "Before_trig_block"               => "__BeforeTriggerBlock",
        "After_trig_block"                => "__AfterTriggerBlock",
        "Qualifier"                       => "__Qualifier",
        "TrigAction"                      => "__TriggerAction",
        "TrigActionType"                  => "__TriggerActionType",
        "TrigExpr"                        => "__TriggerExpression",
        "NumSteps"                        => "__NumberSteps",
        "PostProcessExpr"                 => "__PostProcessExpression",
        "Function"                        => "__Function",
        "ParameterVariance"               => "__ParameterVariance",
        "SpecVariance"                    => "__SpecVariance",
        "RelativeVariance"                => "__RelativeVariance",
        "AbsoluteVariance"                => "__AbsoluteVariance",
        "ExprVariance"                    => "__ExpressionVariance",
        "Algorithm"                       => "__Algorithm",
        "Increment"                       => "__Increment",
        "SendTo"                          => "__SendTo",
        "TestSpace"                       => "__TestSpace",
        "DataSpace"                       => "__DataSpace",
        "DataGen"                         => "__DataGen",
        "ColorGen"                        => "__ColorGen",
        "Rotation"                        => "__Rotation",
        "Scale"                           => "__Scale",
        "Translation"                     => "__Translation",
        "ActiveAxis"                      => "__ActiveAxis",
        "XAxis"                           => "__XAxis",
        "YAxis"                           => "__YAxis",
        "ZAxis"                           => "__ZAxis",
        "Tiny"                            => "__Tiny",
        "Cache"                           => "__Cache",
        "CachePath"                       => "__CachePath",
        "Tester"                          => "__Tester",
        "Arch"                            => "__Arch",
        "Release"                         => "__Release",
        "Interval"                        => "__Interval",
        "Access"                          => "__Access",
        "Reference"                       => "__Reference",
        "Destination"                     => "__Destination",
        "Restore"                         => "__Restore",
        "Parent"                          => "__Parent",
        "Immediate"                       => "__Immediate",
        "Buffered"                        => "__Buffered",
        "SamplingSize"                    => "__SamplingSize",
        "FunctionalFails"                 => "__FunctionalFails",
        "OutputList"                      => "__OutputList",
        "Flush"                           => "__Flush",
        "TransactionCount"                => "__TransactionCount",
        "DefaultPeriod"                   => "__DefaultPeriod",
        "PinFilter"                       => "__PinFilter",
        "AliasFilter"                     => "__AliasFilter",
        "WaveformFilter"                  => "__WaveformFilter",
        "TestId"                          => "__TestID",
        "MajorIdDefaultInt"               => "__MajorIDDefaultInt",
        "MajorIdDefaultGen"               => "__MajorIDDefaultGen",
        "TestIdMode"                      => "__TestIDMode",
        "IdConcatStr"                     => "__IDConcatString",
        "CalTableName"                    => "__CalTableName",
        "PatternLabel"                    => "__PatternLabel",
        "ThreadAction"                    => "__ThreadAction",
        "IndexExpr"                       => "__IndexExpression",
        "EnableExpr"                      => "__EnableExpression",
        "Event"                           => "__Event",
        "Tag"                             => "__Tag",
        "Enable"                          => "__Enable",
        "Goto"                            => "__Goto",
        "SerialMode"                      => "__SerialMode",
        "ResultMode"                      => "__ResultMode",
        "Return"                          => "__Return",
        "enVisionObject"                  => "__enVisionObject",
        "Method"                          => "__Method",
        "RTypeStatus"                     => "__RTypeStatus",
        "NoOperation"                     => "__NoOperation",
        "TestMethodCondition"             => "__TestMethodCondition",
        "TestMethodExprType"              => "__TestMethodExpressionType",
        "PatternRef"                      => "__PatternRef",
        "UserDefaultCalId"                => "__UserDefaultCalID",
        "FinderFilter"                    => "__FinderFilter",
        "ActiveExtInterface"              => "__ActiveExtInterface",
        "Display"                         => "__Display",
        "TPHeader"                        => "__TPHeader",
        "TPDataLog"                       => "__TPDataLog",
        "TPSummary"                       => "__TPSummary",
        "TPInitialization"                => "__TPInitialization",
        "TestObject"                      => "__TestObject",
        "TestFailCount"                   => "__TestFailCount",
        "Guideline"                       => "__Guideline",
        "MaxSite"                         => "__MaxSite",
        "SyncMode"                        => "__SyncMode",
        "NoSyncClocks"                    => "__NoSyncClocks",
        "T0GatedSync"                     => "__T0GatedSync",
        "FreeRunSync"                     => "__FreeRunSync",
        "ContinuousSync"                  => "__ContinuousSync",
        "StartState"                      => "__StartState",
        "PortSelect"                      => "__PortSelect",
        "SyncPoint"                       => "__SyncPoint",
        "evCarryDigitalContext"           => "__CarryDigitalContext",
        "UIFPort"                         => "__UIFPort",
        "UIFInfo"                         => "__UIFInfo",
        "SuspendObject"                   => "__SuspendObject",
        "PreConditionMode"                => "__PreConditionMode",
        "ExtendVecType"                   => "__ExtendVectorType",
        "NoStatus"                        => "__NoStatus",
        "Dirty"                           => "__Dirty",
        "IndividualPins"                  => "__IndividualPins",
        "Normal"                          => "__Normal",
        "Scan"                            => "__Scan",
        "Scope"                           => "__Scope",
        "Etic"                            => "__Etic",
        "UserDefined"                     => "__UserDefined",
        "UsePrevious"                     => "__UsePrevious",
        "Binary"                          => "__Binary",
        "Linear"                          => "__Linear",
        "BinaryLinear"                    => "__BinaryLinear",
        "LinearLinear"                    => "__LinearLinear",
        "PinPriority"                     => "__PinPriority",
        "Decompose"                       => "__Decompose",
        "ExecutionType"                   => "__ExecutionType",
        "PatternRow"                      => "__PatternRow",
        "ABDivisor"                       => "__ABDivisor",
        "StopCount"                       => "__StopCount",
        "IgnoreCount"                     => "__IgnoreCount",
        "VxTriggerCount"                  => "__VxTriggerCount",
        "CalMethod"                       => "__CalMethod",
        "UpdateFinal"                     => "__UpdateFinal",
        "ClearPartial"                    => "__ClearPartial",
        "ClearFinal"                      => "__ClearFinal",
        "evSummaryBySite"                 => "__SummaryBySite",
        "evLotTypeSummary"                => "__LotTypeSummary",
        "evReportSummary"                 => "__ReportSummary",
        "evBus"                           => "__Bus",
        "BusType"                         => "__BusType",
        "Logging"                         => "__Logging",
        "Topology"                        => "__Topology",
        "Sequence"                        => "__Sequence",
        "MaxFrequency"                    => "__MaxFrequency",
        "AutoConfigPins"                  => "__AutoConfigPins",
        "Option"                          => "__Option",
        "Disconnect"                      => "__Disconnect",
        "Connection"                      => "__Connection",
        "evSetup"                         => "__Setup",
        "evResource"                      => "__Resource",
        "evCentralPMU"                    => "__CentralPMU",
        "SetVariable"                     => "__SetVariable",
        "GetVariable"                     => "__GetVariable",
        "SetDspRcvVar"                    => "__SetDspRcvVar",
        "ReadDspRcvVar"                   => "__ReadDspRcvVar",
        "evPins"                          => "__Pins",
        "IOStreamList"                    => "__IOStreamList",
        "IOStreamType"                    => "__IOStreamType",
        "IOStreamFlush"                   => "__IOStreamFlush",
        "IOStreamCode"                    => "__IOStreamCode",
        "MaskDefault"                     => "__MaskDefault",
        "ParamGlobals"                    => "__ParamGlobals",
        "MinConstraint"                   => "__MinConstraint",
        "MaxConstraint"                   => "__MaxConstraint",
        "InheritFrom"                     => "__InheritFrom",
        "DefaultSourcePath"               => "__DefaultSourcePath",
        "DefaultBinaryPath"               => "__DefaultBinaryPath",
        "DefaultPatternGroup"             => "__DefaultPatternGroup",
        "DefaultNumSegments"              => "__DefaultNumberSegments",
        "evCompileForTesterType"          => "__CompileForTesterType",
        "evDiagAddr"                      => "__DiagAddr",
        "evRemove"                        => "__Remove",
        "Inherit"                         => "__Inherit",
        "BasePeriodResolution"            => "__BasePeriodResolution",
        "OnProgramLoad"                   => "__OnProgramLoad",
        "LevelsColumnType"                => "__LevelsColumnType",
        "evSyncToConfig"                  => "__SyncToConfig",
        "evMemLogPin"                     => "__MemLogPin",
        "evBMLatency"                     => "__DUTLatency",
        "evTotalFails"                    => "__TotalFails",
        "evXYLookup"                      => "__XYLookup",
        "evDataAddress"                   => "__DataAddress",
        "evAddressTransform"              => "__AddressTransform",
        "evLookupFile"                    => "__LookupFile",
        "evNumAddress"                    => "__NumberAddress",
        "evNumBits"                       => "__NumberBits",
        "evBit"                           => "__Bit",
        "DAAxis"                          => "__DAAxis",
        "evSector"                        => "__Sector",
        "evSize"                          => "__Size",
        "evDelay"                         => "__Delay",
        "evArea"                          => "__Area",
        "evModulo"                        => "__Modulo",
        "evOrigin"                        => "__Origin",
        "evNumberRow"                     => "__NumberRow",
        "evNumberColumn"                  => "__NumberColumn",
        "evRedundantCell"                 => "__RedundantCell",
        "evDefaultView"                   => "__DefaultView",
        "evRedundancyRule"                => "__RedundancyRule",
        "evLogical"                       => "__Logical",
        "evPhysical"                      => "__Physical",
        "evLocal"                         => "__Local",
        "evGlobal"                        => "__Global",
        "evSource"                        => "__Source",
        "evInclude"                       => "__Include",
        "evLibraryPath"                   => "__LibraryPath",
        "evBuildPath"                     => "__BuildPath",
        "evIncludePath"                   => "__IncludePath",
        "evSourcePath"                    => "__SourcePath",
        "evLinkerPath"                    => "__LinkerPath",
        "evCompilerFlags"                 => "__CompilerFlags",
        "evLinkerFlags"                   => "__LinkerFlags",
        "evLibraryType"                   => "__LibraryType",
        "evDebug"                         => "__Debug",
        "evOptimized"                     => "__Optimized",
        "evSiteConfigName"                => "__SiteConfigName",
        "evSearchPaths"                   => "__SearchPaths",
        "evFlip"                          => "__Flip",
        "evBlankLine"                     => "__BlankLine",
        "evNumSegments"                   => "__NumberSegments",
        "evSegmentName"                   => "__SegmentName",
        "AutoBinCreate"                   => "__AutoBinCreate",
        "evEnable"                        => "__Enable",
        "evMerge"                         => "__Merge",
        "evDriveEnable"                   => "__DriveEnable",
        "evDriveSize"                     => "__DriveSize",
        "evResponseEnable"                => "__ResponseEnable",
        "evResponseSize"                  => "__ResponseSize",
        "evResponseVoh"                   => "__ResponseVoh",
        "evResponseVol"                   => "__ResponseVol",
        "evScopeEnable"                   => "__ScopeEnable",
        "evScopeDriveSize"                => "__ScopeDriveSize",
        "evScopeHi"                       => "__ScopeHi",
        "evScopeLo"                       => "__ScopeLo",
        "evReferenceSegment"              => "__ReferenceSegment",
        "evStart"                         => "__Start",
        "evStop"                          => "__Stop",
        "evResolution"                    => "__Resolution",
        "evSteps"                         => "__Steps",
        "evOnContinuous"                  => "__OnContinuous",
        "evOnContinuousFunctionCall"      => "__OnContinuousFunctionCall",
        "evResultDatalog"                 => "__ResultDatalog",
        "evInterfaceFile"                 => "__InterfaceFile",
        "evSelection"                     => "__Selection",
        "evMinorId"                       => "__MinorID",
        "evCondition"                     => "__Condition",
        "evPriority"                      => "__Priority",
        "evTestLimit"                     => "__TestLimit",
        "evAction"                        => "__Action",
        "evFormat"                        => "__Format",
        "evFlagDefs"                      => "__FlagDefs",
        "evFlagDecisions"                 => "__FlagDecisions",
        "evPostResult"                    => "__PostResult",
        "evAttribute"                     => "__Attribute",
        "HWT_Display"                     => "__HWTDisplay",
        "HWT_evMemory"                    => "__HWTMemory",
        "HWT_DisplayPins"                 => "__HWTDisplayPins",
        "HWT_DefPingroup"                 => "__HWTDefPingroup",
        "HWT_DisplayStart"                => "__HWTDisplayStart",
        "HWT_DisplayStop"                 => "__HWTDisplayStop",
        "HWT_FailLimit"                   => "__HWTFailLimit",
        "HWT_PatternStart"                => "__HWTPatternStart",
        "HWT_StopAddress"                 => "__HWTStopAddress",
        "HWT_StopOnCount"                 => "__HWTStopOnCount",
        "HWT_IgnoreAddress"               => "__HWTIgnoreAddress",
        "HWT_IgnoreCount"                 => "__HWTIgnoreCount",
        "HWT_IgnoreFails"                 => "__HWTIgnoreFails",
        "HWT_ScopeTrigger"                => "__HWTScopeTrigger",
        "HWT_TsChannel"                   => "__HWTTsChannel",
        "HWT_TriggerAddress"              => "__HWTTriggerAddress",
        "HWT_TriggerCount"                => "__HWTTriggerCount",
        "HWT_TimePhase"                   => "__HWTTimePhase",
        "HWT_TriggerName"                 => "__HWTTriggerName",
        "HWT_DatalogControl"              => "__HWTDatalogControl",
        "HWT_ExecuteControl"              => "__HWTExecuteControl",
        "HWT_DatalogOutput"               => "__HWTDatalogOutput",
        "HWT_Algorithm"                   => "__HWTAlgorithm",
        "FastBinning"                     => "__FastBinning",
        "ObjectInfo"                      => "__ObjectInfo",
        "SelectedSites"                   => "__SelectedSites",
        "TestIdFilter"                    => "__TestIDFilter",
        "MulticolumnDlog"                 => "__MulticolumnDlog",
        "ExtendedDlog"                    => "__ExtendedDlog",
        "DatalogObject"                   => "__DatalogObject",
        "FileFrequency"                   => "__FileFrequency",
        "UserMode"                        => "__UserMode",
        "OnContinous"                     => "__OnContinous",
        "ReserveIgen"                     => "__ReserveIgen",
        "MixedSignalMaster"               => "__MixedSignalMaster",
        "evDlogAllDeviceInfo"             => "__DlogAllDeviceInfo",
        "evDlogAllTestDescInfo"           => "__DlogAllTestDescInfo",
        "evDlogAllSegmentInfo"            => "__DlogAllSegmentInfo",
        "evCollectTestSummaryInfo"        => "__CollectTestSummaryInfo",
        "evUniformDlogUnitsScaling"       => "__UniformDlogUnitsScaling",
        "KeepAlive"                       => "__KeepAlive",
        "evPatternList"                   => "__PatternList",
        "evClocking"                      => "__Clocking",
        "evPinModes"                      => "__PinModes",
        "evPinConfig"                     => "__PinConfig",
        "evDirection"                     => "__Direction",
        "evTimingMode"                    => "__TimingMode",
        "evMux"                           => "__Mux",
        "evDiff"                          => "__Differential",
        "evDifferential"                  => "__Differential",
        "evDrive"                         => "__Drive",
        "evCompare"                       => "__Compare",
        "evTerm"                          => "__Term",
        "evTermination"                   => "__Termination",
        "evClockPin"                      => "__ClockPin",
        "evPhase"                         => "__Phase",
        "evBitCell"                       => "__BitCell",
        "evClock"                         => "__Clock",
        "evExtendedMarker"                => "__ExtendedMarker",
        "evAlias"                         => "__Alias",
        "evIOFormat"                      => "__IOFormat",
        "evDrvFormat"                     => "__DrvFormat",
        "evCmpFormat"                     => "__CmpFormat",
        "evBlock"                         => "__Block",
        "evCharacterization"              => "__Characterization",
        "evContinueOnFail"                => "__ContinueOnFail",
        "evMaxLoops"                      => "__MaxLoops",
        "evFunctionalTest"                => "__FunctionalTest",
        "evParametricTest"                => "__ParametricTest",
        "evFailBin"                       => "__FailBin",
        "evTestText"                      => "__TestText",
        "evLowLimit"                      => "__LowLimit",
        "evHighLimit"                     => "__HighLimit",
        "evSimulateValue"                 => "__SimulateValue",
        "evUnits"                         => "__Units",
        "evNumLoops"                      => "__NumberLoops",
        "evHeaderHeight"                  => "__HeaderHeight",
        "evCapacitancePerBulkCap"         => "__CapacitancePerBulkCap",
        "evNumBulkCaps"                   => "__NumberBulkCaps",
        "evEsrPerBulkCap"                 => "__EsrPerBulkCap",
        "evSupplyType"                    => "__SupplyType",
        "evSetupSelection"                => "__SetupSelection",
        "evBulkCapTimeConstant"           => "__BulkCapTimeConstant",
        "evIntegratorTimeConstant"        => "__IntegratorTimeConstant",
        "evGain"                          => "__Gain",
        "evManagedPower"                  => "__ManagedPower",
        "evPrimaryPeriod"                 => "__PrimaryPeriod",
        "evAutoBasePeriod"                => "__AutoBasePeriod",
        "evRelateSegments"                => "__RelateSegments",
        "evEntryExpr"                     => "__EntryExpression",
        "evExitExpr"                      => "__ExitExpression",
        "TriggerWFT"                      => "__TriggerWFT",
        "evSection"                       => "__Section",
        "evExecution"                     => "__Execution",
        "evComposite"                     => "__Composite",
        "evGlobalResult"                  => "__GlobalResult",
        "evEventType"                     => "__EventType",
        "evEventName"                     => "__EventName",
        "evT0"                            => "__T0",
        "evC0"                            => "__C0",
        "evA0"                            => "__A0",
        "evEdge"                          => "__Edge",
        "evDisplayPeriod"                 => "__DisplayPeriod",
        "evDriveDataLow"                  => "__DriveDataLow",
        "evDriveDataHigh"                 => "__DriveDataHigh",
        "evCompareDataLow"                => "__CompareDataLow",
        "evCompareDataHigh"               => "__CompareDataHigh",
        "evCompareDataMidBand"            => "__CompareDataMidBand",
        "evCompareDataValid"              => "__CompareDataValid",
        "evCompareMask"                   => "__CompareMask",
        "evRepeatLastDataState"           => "__RepeatLastDataState",
        "evDSPSend"                       => "__DSPSend",
        "evDSPCompare"                    => "__DSPCompare",
        "evRegSend"                       => "__RegSend",
        "evRegSendInvert"                 => "__RegSendInvert",
        "evRegCompare"                    => "__RegCompare",
        "evRegCompareInvert"              => "__RegCompareInvert",
        "evShowAllExecTime"               => "__ShowAllExecTime",
        "evMode"                          => "__Mode",
        "evMixedSignal"                   => "__MixedSignal",
        "evDigital"                       => "__Digital",
        "evErrorOutOfSync"                => "__ErrorOutOfSync",
        "evSyncType"                      => "__SyncType",
        "evSourcePin"                     => "__SourcePin",
        "evDestinationPins"               => "__DestinationPins",
        "evGlobalFlag"                    => "__GlobalFlag",
        "evGroupId"                       => "__GroupID",
        "evModeDefaults"                  => "__ModeDefaults",
        "evModeForce"                     => "__ModeForce",
        "evModeMask"                      => "__ModeMask",
        "evMultisite"                     => "__Multisite",
        "evPerSite"                       => "__PerSite",
        "evArrayOf"                       => "__ArrayOf",
        "evArrayOfGroup"                  => "__ArrayOfGroup",
        "evWrapCells"                     => "__WrapCells",
        "evNameFormat"                    => "__NameFormat",
        "evInputPosition"                 => "__InputPosition",
        "evPortPosition"                  => "__PortPosition",
        "evPortConnections"               => "__PortConnections",
        "UTest"                           => "__Test",
        "Flow"                            => "__OldFlow",
        "ConcurrentTest"                  => "__OldConcurrentTest",
        "FlowNode"                        => "__OldFlowNode",
        "Test"                            => ["__OldTest","__Test"],
        "evCoupling"                      => "__Coupling",
        "evSyncWord"                      => "__SyncWord",
        "evInstrumentRow"                 => "__InstrumentRow",
        # UTest Methods
        "BoardIDTest"                     => "LTXC::BoardIDTest",
        "Connections"                     => "LTXC::Connections",
        "DCTest"                          => "LTXC::DCTest",
        "FocusCalibration"                => "LTXC::FocusCalibration",
        "FreqTest"                        => "LTXC::FreqTest",
        "FuncOpenShortTest"               => "LTXC::FuncOpenShortTest",
        "FuncTest"                        => "LTXC::FuncTest",
        "MarginTest"                      => "LTXC::MarginTest",
        "MemoryTest"                      => "LTXC::MemoryTest",
        "OutputSearchTest"                => "LTXC::OutputSearchTest",
        "PowerTest"                       => "LTXC::PowerTest",
        "SearchTest"                      => "LTXC::SearchTest",
        # FunctionCall Methods
        "SearchStepPatterns"              => "LTXC::SearchStepPatterns",
        "ExecuteSearchPatterns"           => "LTXC::ExecuteSearchPatterns",
        # VerifyBin
        "evVerifyBin"                     => "__VerifyBin"
    };

    my @aio = keys %$aio;
    my @wio = keys %{{map {$_ => 1} keys %$aio, keys %$wio }};
    my @pio = keys %{{map {$_ => 1} keys %$aio, keys %$pio }};
    my @pdb = keys %{{map {$_ => 1} keys %$aio, keys %$pdb }};
    my @erf = keys %{{map {$_ => 1} keys %$aio, keys %$erf }};


    my $createRe = sub 
    {
        my $temp = join("|",@{$_[0]});
        return qr/$temp/;
    };
    my $aioRe = $createRe->(\@aio);
    my $wioRe = $createRe->(\@wio);
    my $pioRe = $createRe->(\@pio);
    my $pdbRe = $createRe->(\@pdb);
    my $erfRe = $createRe->(\@erf);

    my $hash =
    {
        default => [$aioRe,$aio],
        sublist => 
        {
            WaveformTable   => [$wioRe,$wio],
            SignalHeader    => [$pioRe,$pio],
            PatternDebug    => [$pdbRe,$pdb],
            ExternalRef     => [$erfRe,$erf]
        }
    };

    return $hash;
}
