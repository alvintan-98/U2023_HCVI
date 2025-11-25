#!/usr/bin/python3

import os, sys

################################################################################
def findpath(filename):
    if os.environ.get('WDSP_DIG_RECIPE_PATH') is not None:
        environpath = os.environ['WDSP_DIG_RECIPE_PATH']
        if environpath[-1] != '/':
            printPath = environpath + '/'
        else:
            printPath = environpath
        if os.path.isfile(printPath + filename):
            print ("Using %s (specified in WDSP_DIG_RECIPE_PATH environment variable)" % (printPath + filename))
            sys.path.append(environpath)
            return
    if os.path.isfile('wdspd_recipes/'+filename):
        print ("Using wdspd_recipes/%s" % (filename))
        sys.path.append("wdspd_recipes")
    elif os.path.isfile(os.path.expanduser('~/wdspd_recipes/'+filename)):
        sys.path.append(os.path.expanduser('~/wdspd_recipes'))
        print ("Using %s" % (os.path.expanduser('~/wdspd_recipes/'+filename)))
    elif os.path.isfile(os.path.dirname(os.path.realpath(__file__))+'/../recipes/'+filename):
        sys.path.append(os.path.dirname(os.path.realpath(__file__))+'/../recipes')
        print ("Using %s/../recipes/%s" % (os.path.dirname(os.path.realpath(__file__)),filename))
    else:
        print ("Could not find: %s in the allowed paths" % (filename))

def uniqueslots(slots):
    uniqSlots = []
    for slot in slots:
        if slot not in uniqSlots:
            uniqSlots.append(slot)
    return uniqSlots
