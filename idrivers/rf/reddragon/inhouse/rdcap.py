#!/usr/bin/python3
################################################################################
import os, sys, re
sys.path.append(os.getenv("LATEST_BUILD") + "/python")
import CAP
from InstrGeneric import TesterBus

def usage():
    print("""Usage:
    %s <CAPAREA>  [command line]

    CAPAREA         - Hw.RedDragon.Debug
    command line    - is specific for each CAPAREAs.
                      Use '%s <CAPAREA> help' to get command line help
                      
    Output will apper in Dataviever.                    
""" % (sys.argv[0], sys.argv[0]))

################################################################################
# main
################################################################################
def main():
    if len(sys.argv) < 3:
        usage();
        exit(1)
    TesterBus.CAP.CapArea(sys.argv[1].upper()).setS("execCmd", ' '.join(sys.argv[2:]))

if __name__ == '__main__':
    main()
