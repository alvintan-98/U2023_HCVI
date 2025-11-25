"""
Merges together the important sections of a calibration and a license .svf.

Example of use:
    # Output to merged.svf
    python2 svfMerger.py calibration.svf license.svf

    # Output to mergedFilename.svf
    python2 svfMerger.py calibration.svf license.svf -o mergedFilename.svf
"""
from argparse import ArgumentParser


def parseArgs():
    parser = ArgumentParser(description="Merges together the important "
            "sections of a calibration and a license .svf.")
    parser.add_argument("calSvf", help="Path to calibration svf")
    parser.add_argument("licSvf", help="Path to license svf")

    parser.add_argument("-o", dest="mergedSvf", action="store",
            default='merged.svf', help="Output merged file. Default is 'merged.svf'")
    args = parser.parse_args()
    return args
# ------------------------------------------------------------------------------

def findProgSectionIdx(lines):
    """Find the indices of the !PROGRAM section in 'lines', such that
    lines[start:end] corresponds exactly to the program section"""
    foundProg = False
    progStart = None
    for k, line in enumerate(lines):
        if not foundProg:
            if line.startswith("!PROGRAM"):
                foundProg = True
            continue

        if line.startswith("!"):
            continue
        progStart = k
        break
    else:
        raise Exception("Failed to find the bounds of the '!PROGRAM' section")

    startOfCommentSection = 0
    prevWasExclamation = False
    numProg = None
    for k, line in enumerate(lines[progStart:]):
        if line.startswith('!'):
            if not prevWasExclamation:
                startOfCommentSection = k
            prevWasExclamation = True
            if line.startswith("!VERIFY"):
                numProg = startOfCommentSection
                break
        else:
            prevWasExclamation = False
    else:
        raise Exception("Failed to find the bounds of the '!PROGRAM' section")
    return progStart, numProg + progStart
# -----------------------------------------------------------------------------

def findDataIdxsWithinProg(lines):
    """Find the indices of the data portions within the !PROGRAM section in
    'lines', such that lines[start:end] corresponds exactly to the program
    section"""
    progIdxs = findProgSectionIdx(lines)
    progLines = lines[slice(*progIdxs)]

    dataStart = None
    dataEnd = None
    for k, line in enumerate(progLines):
        if dataStart is None:
            if line.startswith("SDR 2108 TDI"):
                dataStart = k
            continue

        if (line.startswith('\t') or  line.startswith("SDR 2108 TDI")
                or line.startswith("RUNTEST")):
            continue

        dataEnd = k
        break
    else:
        raise Exception("Failed to find the data bounds within the '!PROGRAM' section")

    # Correct for prog section offset
    dataIdxs = (dataStart + progIdxs[0], dataEnd + progIdxs[0])
    return dataIdxs
# -----------------------------------------------------------------------------

def findLastSdrIdx(lines):
    """Find the indices of the last 'SDR 8192 TDI' line in 'lines', such that
    lines[start:end] corresponds exactly to the sdr section section"""
    sdrStart = None
    sdrEnd = None

    numLines = len(lines)
    k = numLines - 1
    while k >= 0:
        line = lines[k]
        if line.startswith("SDR 8192 TDI"):
            sdrStart = k
            break
        k -= 1
    else:
        raise Exception("Failed to find a line with 'SDR 8192 TDI'")

    k += 1
    while k < numLines:
        line = lines[k]
        if not line: # should never happen
            continue

        if line.strip()[-1] == ';':
            sdrEnd = k + 1
            break
        k += 1
    else:
        raise Exception("Failed to the end of the last 'SDR 8192 TDI' line")

    return sdrStart, sdrEnd
# -----------------------------------------------------------------------------

def main():
    scriptArgs = parseArgs()

    with open(scriptArgs.calSvf, 'r') as fh:
        calLines = fh.readlines()

    with open(scriptArgs.licSvf, 'r') as fh:
        licLines = fh.readlines()

    calProgIdxs = findDataIdxsWithinProg(calLines)
    licProgIdxs = findDataIdxsWithinProg(licLines)

    calLines[calProgIdxs[1]:calProgIdxs[1]] = licLines[slice(*licProgIdxs)]

    calSdrIdxs = findLastSdrIdx(calLines)
    licSdrIdxs = findLastSdrIdx(licLines)

    calLines[slice(*calSdrIdxs)] = licLines[slice(*licSdrIdxs)]

    with open(scriptArgs.mergedSvf, 'w') as fh:
        fh.writelines(calLines)

if __name__ == '__main__':
    main()
