/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// LoadImg.cpp : Loads a bitmap from file.
// Author : Belenov Roman.

#include "stdafx.h"
#include "LoadImg.h"

//  Loads bitmap into outBmp and returns TRUE on success.

BOOL LoadImageFromFile(HWND hwndOwner, HBITMAP &outBmp)
{
    HANDLE           hFile;
    DWORD            dwBytesRead=0,dwPaletteSize=0;
    HBITMAP          hBmp   = 0;

    BITMAPFILEHEADER bfh;
    BYTE             buffer[sizeof(BITMAPINFO)+255*4];
    BITMAPINFO      *bi = (BITMAPINFO*)(&buffer);
    TCHAR           *pstrFileName = (TCHAR*)buffer;
    OPENFILENAME     ofn;
    BOOL             readFlag=FALSE;
    DWORD            bytesToRead;

    memset(&ofn,0,sizeof(OPENFILENAME));
    memset(buffer,0,sizeof(buffer));
    ofn.lStructSize  = sizeof(OPENFILENAME);
    ofn.lpstrFilter  = "Bitmaps (*.BMP,*DIB)\0*.BMP;*.DIB\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFile    = (LPTSTR)buffer;
    ofn.nMaxFile     = sizeof(buffer)/sizeof(TCHAR);
    ofn.Flags        = OFN_EXPLORER | OFN_FILEMUSTEXIST;
    ofn.hwndOwner    = hwndOwner;

    if (!GetOpenFileName(&ofn)) return FALSE;

    hFile = CreateFile(ofn.lpstrFile,GENERIC_READ,0,0,OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,0);

    if (hFile!=INVALID_HANDLE_VALUE &&
        ReadFile(hFile,&bfh,sizeof(BITMAPFILEHEADER),&dwBytesRead,0) &&
        dwBytesRead == sizeof(BITMAPFILEHEADER) &&
        bfh.bfType == MAKEWORD('B','M') &&
        ReadFile(hFile,&bi->bmiHeader,sizeof(BITMAPINFOHEADER),&dwBytesRead,0) &&
        dwBytesRead == sizeof(BITMAPINFOHEADER) &&
        bi->bmiHeader.biSize == sizeof(BITMAPINFOHEADER))
    {
        HDC     dstDC  = CreateCompatibleDC(0);
        WORD    nBits  = bi->bmiHeader.biBitCount;
        LPVOID  lpData = 0;

        if (nBits <= 8)
        {
            dwPaletteSize=((bi->bmiHeader.biClrUsed) ? bi->bmiHeader.biClrUsed :
                           (1 << nBits))*4;
            if (ReadFile(hFile,bi->bmiColors,dwPaletteSize,&dwBytesRead,0)==FALSE ||
                dwBytesRead < dwPaletteSize)
            {
                CloseHandle(hFile);
                return FALSE;
            }
        }

        dstDC = CreateCompatibleDC(0);
        hBmp  = CreateDIBSection(dstDC,bi,DIB_RGB_COLORS,&lpData,0,0);
        SetFilePointer(hFile,bfh.bfOffBits,NULL,FILE_BEGIN);
        if ( bi->bmiHeader.biSizeImage )
        {
            bytesToRead=bi->bmiHeader.biSizeImage;
        }
        else if ( bi->bmiHeader.biCompression == BI_RGB )
        {
            bytesToRead=bi->bmiHeader.biWidth*bi->bmiHeader.biHeight*
                bi->bmiHeader.biBitCount/8;
        }
        else
        {
            if ( hBmp )
            {
                ::DeleteObject ( hBmp );
            }
            hBmp = NULL ;
        }

        if (hBmp != NULL &&
            ReadFile(hFile,lpData,bytesToRead,&dwBytesRead,0) &&
            dwBytesRead == bytesToRead)
        {
            if (nBits != 24)
            {
                HGDIOBJ srcOld,dstOld;
                HBITMAP hBmp1  = hBmp;
                HDC     srcDC  = CreateCompatibleDC(0);

                bi->bmiHeader.biBitCount = 24;
                hBmp   = CreateDIBSection(srcDC,bi,DIB_RGB_COLORS,0,0,0);
                srcOld = SelectObject(srcDC,hBmp1);
                dstOld = SelectObject(dstDC,hBmp);
                BitBlt(dstDC,0,0,bi->bmiHeader.biWidth,bi->bmiHeader.biHeight,
                       srcDC,0,0,SRCCOPY);
                SelectObject(dstDC,dstOld);
                DeleteObject(SelectObject(srcDC,srcOld));
                DeleteDC(srcDC);
            }
            readFlag=TRUE;
        }
        DeleteDC(dstDC);
    }

    CloseHandle(hFile);
    if ( readFlag )
    {
        if (outBmp) ::DeleteObject(outBmp);
        outBmp = hBmp;
        return TRUE;
    }
    else
    {
        if ( hBmp )
        {
            ::DeleteObject ( hBmp );
        }
        MessageBox( NULL,"Error loading bitmap", "Error", MB_OK | MB_ICONERROR );
        return FALSE;
    }
}

// End of file.
