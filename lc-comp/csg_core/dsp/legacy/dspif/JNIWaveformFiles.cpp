/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::ReadWaveformFile(char* pszFilename, WAVEFORM_FILETYPES nFileType,
 *                               __int32 nInType, __int32 nSoOften, __int32 nFirst)
 *
 * Description:
 *
 *  Given the name of a waveform file to load into a DSP waveform, call the DSP
 *  utility library function indicated by the given file type to read the file
 *  and to create a waveform that it can work with. Then copy the DSP
 *  waveform's data to the Java waveform associated with the JNI waveform in
 *  whose context this method is called.
 *
 *  This function returns a reference to the Java waveform that contains the
 *  waveform data loaded from the file.
 */
void
CJNIWaveform::ReadWaveformFile(char* pszFilename, WAVEFORM_FILETYPES nFileType,
                               __int32 nInType, __int32 nSoOften, __int32 nFirst)
{
    ERRORTYPE   error = NOERROR;

    switch (nFileType)
    {
    case FILE_ADIF:
        error = adif_to_wf(pszFilename, &m_pDSPWaveform);
        break;
    case AWAV:
        {
            mk_list* pMarkerList = NULL;
            error = file_to_wf(pszFilename, &m_pDSPWaveform, &pMarkerList);

            if (NOERROR == error && NULL != pMarkerList)
            {
                // There were markers in the file. Set the marker data in the
                // Java waveform.
                SetJavaMarkerData(pMarkerList);
            }
	    //free(pMarkerList);
        }
        break;
    case AWG:
        error = awg_to_wf(pszFilename, &m_pDSPWaveform);
        break;
    case CP:
#ifdef WIN32
        error = cp_to_wf(pszFilename, &m_pDSPWaveform);
#endif
        break;
    case RAW:
        {
            int fAscii = (W_UNDEF == nInType) ? ASCII : BINARY;
            error = df_to_wf(pszFilename, fAscii, nInType, nSoOften, nFirst, &m_pDSPWaveform);
        }
        break;
    default:
        break;
    }

    if ((WARN < error) || 
        (NULL == m_pDSPWaveform->w_aptr) || 
        (0 >= m_pDSPWaveform->w_asize))
    {
    	free(m_pDSPWaveform);
        m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    if (NULL == m_pDSPWaveform)
    {
        // If we were unable to read the waveform, 
        // then there was an unreported error in 
        // parsing the file, so throw an exception.
        throw(new CJNIException(m_pJNIEnv, FATAL, E_FailOpenInputFile));
    }

    SetJavaWaveformData();
}

void
CJNIWaveform::WriteWaveformToFile(char* pszFilename, bool bAscii, WAVEFORM_FILETYPES nFileType)
{
    ERRORTYPE   error = NOERROR;

    switch (nFileType)
    {
    case FILE_ADIF:
        {
#ifdef WIN32
            SetWaveformData();
            error = wf_to_adif(m_pDSPWaveform, pszFilename, bAscii);
            ReleaseWaveformData();

            CheckDSPError(error);
#endif
        }
        break;
    case AWAV:
        {
            mk_list*    pMarkerList = CreateMarkerList();

            SetWaveformData();
            error = wf_to_afile(m_pDSPWaveform, pszFilename, pMarkerList);
            ReleaseWaveformData();

            try
            {
                // This needs to happen before the ReleaseMarkerList() call, since
                // the ReleaseMarkerList() call will clear any dsp error.
                CheckDSPError(error);
            }
            catch(...)
            {
                // This should happen whether or not an exception is thrown.
                ReleaseMarkerList();
                throw;
            }

            ReleaseMarkerList();
        }
        break;
    default:
        break;
    }
}

void
CJNIWaveform::WriteAWGWaveformToFile(char* pszFilename, __int32 nVersion, double dMinVal, double dMaxVal,
                                     signed int nlMinCode, signed int nlMaxCode)
{
    SetWaveformData();
    ERRORTYPE error = wf_to_named_awg(pszFilename, m_pDSPWaveform, nVersion, dMinVal, dMaxVal,
                                      (unsigned int) nlMinCode, (unsigned int) nlMaxCode);
    ReleaseWaveformData();

    CheckDSPError(error);
}

void
CJNIWaveform::WriteSWAVWaveformToFile(char* pszFilename, bool bParallelOutput, __int32 nNumBits,
                                      double dScale, double dOffset, __int32 nInterleaveBitOrder,
                                      __int32 nEncodeType)
{
    SetWaveformData();
    ERRORTYPE error = wf_to_swav(pszFilename, m_pDSPWaveform, bParallelOutput, nNumBits,
                                 dScale, dOffset, nInterleaveBitOrder, nEncodeType);
    ReleaseWaveformData();

    CheckDSPError(error);
}

void
CJNIWaveform::WriteSTILWaveformToFile(char* pszFilename, bool bOutput, __int32 nNumBits,
                                      double dScale, double dOffset, __int32 nInterleaveBitOrder,
                                      __int32 nEncodeType)
{
    SetWaveformData();
    
//  ERRORTYPE error = wf_to_stil(pszFilename, m_pDSPWaveform, bOutput, nNumBits, dScale, dOffset, nInterleaveBitOrder, nEncodeType);
    ERRORTYPE error = (ERRORTYPE)-1;
    ReleaseWaveformData();

    CheckDSPError(error);
}

