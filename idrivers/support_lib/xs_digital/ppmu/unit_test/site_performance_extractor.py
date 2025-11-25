#!/u/stnelson/bin/python3

import sys
import os

# to find builds which failed (anything >= 100.0%):
# the test retries, so just because there was something over 100.0% doesn't mean the build failed
# site_performance_extractor.py | grep '^[1-9]..\.'

path = '/u/sad/project/bl8/target/'
unsortedListing = os.listdir(path)
listing = sorted(unsortedListing)
print("%error 4sitebogoInstructions 4siteJiffies 1siteBogoInstructions 1siteJiffies buildName")
for infile in listing:
    #print "build is: " + infile
    newPath = path + infile + '/working/i686_linux_2.6.9/test_logs/idrivers/support_lib/xs_digital/ppmu/unit_test'
    try:
        newListing = os.listdir(newPath)
        for infile2 in newListing:
            #print "dir contains: " + infile2
            cmd = 'cat ' + newPath + '/xs_ppmu_driver_EUT.ut-out.txt | grep Using | grep range'
            #line = os.system(cmd)
            f = os.popen(cmd)
            result = f.read()
            f.close()
            percentError = []
            results = []
            percentIndex = -1
            usingIndex = -1
            for i in range(100):
                usingIndex = result.find("Using", usingIndex + 1)
                percentIndex = result.find("%", percentIndex + 1)
                if (percentIndex == -1):
                    results.append(len(result))
                    break
                percentError.append(result[usingIndex + 6 : percentIndex])
                results.append(usingIndex)

            cmd = 'cat ' + newPath + '/xs_ppmu_driver_EUT.ut-out.txt | grep 100000'
            f = os.popen(cmd)
            result2 = f.read()
            f.close()
            resultWords = result2.rsplit()
            #print(resultWords)
            i = 0
            for item in percentError:
                if (i == 0):
                    print(item,  resultWords[5+(i*15)], resultWords[7+(i*15)], resultWords[20+(i*15)], resultWords[22+(i*15)], infile, ": ", result[(results[i]):(results[i+1] -1)])
                else:
                    print(item,  resultWords[5+(i*15)], resultWords[7+(i*15)], resultWords[20+(i*15)], resultWords[22+(i*15)], infile, ": RETRY ", result[(results[i]):(results[i+1] -1)])                    
                i += 1
    except:
        pass
        #don't really care if the file is missing, just want to collect the data that does exist
        
    


