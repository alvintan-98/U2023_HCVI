#!/vobs/ui/unison_tools/python/venv/bin/python
import requests
# While we don't use Queue, we need to import it so pyInstaller sees it
from multiprocessing import Queue
import sys
from pathlib import Path
import argparse
import xml.etree.ElementTree as ET
import re

defaultServer = None

def extractHostname(hostname):
    # Extract the hostname without the http: or https:
    # and without any /request, etc

    m = re.match('(?:https?://)?([^/]+)(?:/.*)?', hostname)
    if m:
        return m.group(1)
    return hostname


# See if there is a server in LicensingInfo.xml. Set it as the default.
try:
    root = ET.parse("/opt/ltx/site/LicensingInfo.xml")
    servers = root.findall("source[@type='server']")
    if len(servers) > 0:
        defaultServer = extractHostname(servers[0].text)
except:
    pass


parser = argparse.ArgumentParser(
    prog='licenseActivationTool',
    formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    description='Activate a binary license on a license server')
parser.add_argument('-s', '--server', type=str, default=defaultServer, required=(defaultServer == None), help="Server to activate licenses on. Default pulled from first server in /opt/ltx/site/LicensingInfo.xml")
parser.add_argument('-u', '--username', type=str, help="If the server is protected by a username/password, provide the username here")
parser.add_argument('-p', '--password', type=str, help="If the server is protected by a username/password, provide the password here")
parser.add_argument('-f', '--file', type=str, required=True, help="Filename of binary license to activate")
parser.add_argument('-l', '--list', action="store_true", default=False, help="If specified, also prints the list of features from the server")
args = parser.parse_args()

licenseFile = Path(args.file)

# Verify the input file is accessible
if not licenseFile.is_file():
    print("Could not find license file:", licenseFile)
    sys.exit(1)

licenseData = None
try:
    licenseData = licenseFile.open('rb').read()
except Exception as ex:
    print("Could not read the license file '{}':".format(licenseFile), ex)
    sys.exit(1)

hostname = extractHostname(args.server)

# Try HTTPS first, then HTTP:
try:
    requests.get("https://{}/api/1.0/instances/~".format(hostname))
    hostname = "https://" + hostname
except:
    hostname = "http://" + hostname

authToken = None
# If a username+password was specified, try to get an authentication token
# And use it in the rest of the API calls
if args.username and args.password:
    try:
        authReq = requests.post("{}/api/1.0/instances/~/authorize".format(hostname), json={"user": args.username, "password": args.password})
        
        authToken = "Bearer " + authReq.json()['token']

    except Exception as ex:
        print("Error authenticating with server:", ex)
        sys.exit(1)

try:
    activateReq = requests.post("{}/api/1.0/capability_response".format(hostname),
        data=licenseData, headers={'Content-Type': 'application/octet-stream', 'Authorization': authToken})

    returnVal = 0
    if activateReq.status_code != 200:
        errData = activateReq.json()
        print("Error from server:", errData['message'])
        print()
        print("License response binary may be too old or may have already been activated.")
        returnVal = 1
    else:
        print("Success. License activated.")

    if not args.list:
        sys.exit(returnVal)

    print()

    versionReq = requests.get("{}/api/1.0/instances/~/version".format(hostname),headers={'Authorization': authToken})
    print ("License server version:", versionReq.json()['LLS']['version'])
    print()

    features = []
    pageNum = 0
    while True:
        featuresReq = requests.get("{}/api/1.0/instances/~/features".format(hostname), 
            {'page': pageNum, 'size': 100},
            headers={'Authorization': authToken})
        pageNum += 1
        if len(featuresReq.json()) == 0 or featuresReq.status_code != 200:
            break
        features += featuresReq.json()

    print("Features on server:")
    print("{:>20} {:>15} {:>15}".format("Feature Name", "Count", "Expires"))
    print('-' * 80)
    for feature in features:
        print ("{:>20} {:>15} {:>15}".format(feature['featureName'], feature['featureCount'], feature['expiry']))
    print()

    sys.exit(returnVal)

except Exception as ex:
    print("Could not contact server:", ex)
    sys.exit(1)

