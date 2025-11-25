#!/usr/bin/python3
import os, sys, re
sys.path.append(os.getenv("LATEST_BUILD") + "/python")
import TesterBus

def usage():
    print("""
trace.py: Enables or Disables register trace
    options:
        - enable   
        - disable

examples:
    trace.py -enable    Enables register trace  
    trace.py -disable   Disables register trace

""")

################################################################################
# main
################################################################################
def main():
    if len(sys.argv) == 2:
        if sys.argv[1] == '-enable': 
            TesterBus.tbus.setB("TracingEnable", 1)
        elif sys.argv[1] == '-disable':
            TesterBus.tbus.setB("TracingEnable", 0)
        else:
            usage();
    else:            
        usage(); 

if __name__ == '__main__':
    main()
