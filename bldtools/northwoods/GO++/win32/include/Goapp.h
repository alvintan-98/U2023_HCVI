/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// goapp.h : main header file for the GO++ applications

#ifndef _GOAPP_H_
#define _GOAPP_H_ 

#include "godll.h"
#include "gobmcach.h"   // bitmap cache
#include "gopalett.h"   // palette 

class CGoHandle;        // forward declaration

// application color defaults...
const COLORREF PRIMARY_RGB   = RGB(0,255,0);
const COLORREF SECONDARY_RGB = RGB(0,255,255);
const int DEFAULT_GRAVITY = 45;

// Bitmap cache controls
const int BITMAP_CACHE_WIDTH_MULTIPLIER = 10;

#define WM_DOREFRESH   (WM_USER + 0)

// GO++ DLL initialization - run in context of client application

extern "C"
extern void WINAPI GoInitDLL();

/////////////////////////////////////////////////////////////////////////////
// CGoAppMixIn:
//
//  See goapp.cpp for the implementation of this class

const int CURSOR_MAX = 32;              // Maximum number of cursors that GoApp will cache

//:application wide context for GO.
//This class provides support for: <UL>
//<LI>Application Initialization and Exiting
//<LI>Color Palette Support
//<LI>User/Application preferences like selection color
//<LI>GDI Caches 
//<LI>Built-in Cursors
//</UL>
//<P>
//Be sure to call InitGoInstance() in your application's InitInstance() method.
//<P>
//Be sure to call ExitGoInstance() in your application's ExitInstance() method.   Also be sure to delete any bitmap resources used by CGoPort.
//<P>
//Classes like CGoDrawable make use of the GDI caches, so you probably won't need to use these directly.
//<p>

 

class CLASS_DECL_GODLL CGoAppMixIn
{
public:
    CGoAppMixIn();
    //:Constructor

    virtual BOOL InitGoInstance();
    //:Initialization method, call from application's InitInstance()
    virtual int ExitGoInstance();
    //:Initialization method, call from application's ExitInstance()

/* Gravity setting */

    int GetPortGravity() {return m_nPortGravity;}
      //: returns the "gravity" used when creating a link. 
    void SetPortGravity(int nGravity) {m_nPortGravity = nGravity;}
      //: When a link is being created as a result of a mouse down over a port, 
      //the "gravity" defines how close the cursor must be to a destination port before the
      //link will snap to that port.
      //!param: nGravity - Minimum distance between the CGoPort and the cursor.    

/* Color control */

    void SetPrimarySelectionColor (COLORREF color);
    //:Sets the color for primary selection
    //defaults to RGB(0,255,0)
    void UseSystemSelectionColor();
    //:Tells GO++ to use the System color COLOR_HIGHLIGHT for primary selection.
    void SetSecondarySelectionColor (COLORREF color);
    //:Sets the color for primary selection
    //defaults to RGB(0,255,255)
    COLORREF GetPrimarySelectionColor();
    //:Returns the color being used for the primary selection
    COLORREF GetSecondarySelectionColor();
    //:Returns the color being used for the secondary selection

/* Color Palette */
                             
    BOOL InitializePalette();
    //:Call this from your application's InitInstance if you plan to use CGoMetaFile or non-standard colors.
    CGoPalette* GetPalette();
    //:returns the CGoPalette object, or NULL if InitializePalette has not been called.
    CPalette* GetCPalette();
    //:returns the CPalette object from the CGoPalette.
    COLORREF GetPaletteIndex (COLORREF color);
    //:Gets a palette index if a palette is being used, otherwise returns color passed in.
    COLORREF GetPaletteIndexBlack () {return m_colorBlack;} 
    //:Gets the palette index for Black.
    COLORREF GetPaletteIndexWhite () {return m_colorWhite;}
    //:Gets the palette index for White.
    void OnPaletteChanged(CWnd* pFocusWnd);
    //:Internal method, handles Windows Palette Changed message.
    BOOL OnQueryNewPalette();
    //:Internal method, handles Windows QueryNewPalette message.

    void RefreshAllWindows();
    //:forces all GO Views to repaint themselves.
    
/* Cursor Handling */

    enum GoCursors {CURSOR_ARROW,
                    CURSOR_IBEAM,
                    CURSOR_WAIT,
                    CURSOR_CROSS ,
                    CURSOR_UPARROW,
                    CURSOR_SIZE,
                    CURSOR_ICON,
                    CURSOR_SIZENWSE,
                    CURSOR_SIZENESW,
                    CURSOR_SIZEWE,
                    CURSOR_SIZENS,
                    CURSOR_NODROP,
                    CURSOR_STANDARD_MAX};
    //:System cursors, use SetCursor
    
    HCURSOR SetCursor (int nCursorIndex, CWnd* pWnd = NULL);
    //:Sets the mouse cursor.
    //!param: nCursorIndex - See GoCursors enumeration
    HCURSOR GetCursor (int nCursorIndex) {return arrayCursors[nCursorIndex]; } 
    //:Returns the handle to a cursor if the cursor has been loaded.
    //!param: nCursorIndex - See GoCursors enumeration
    
/* metafile bitmap cache controls */

    void SetMetafileUseBitmap(BOOL flag) {m_bMetafileUseBitmap = flag;}
    //:Sets the flag that determines whether CGoMetafile will use a bitmap cache.
    //!param: flag - FALSE will disable bitmap caching of metafiles.
    //The bitmap cache is substantially faster than redrawing from the metafile, so it is recommended that you use this cache. 

    BOOL GetMetafileUseBitmap() {return m_bMetafileUseBitmap;}
    //:Returns the setting of the flag that determines whether CGoMetafile will use a bitmap cache.

    CGoBitmapCacheDesc* AllocBitmapDesc (CDC* pDC, const CString& sName, CSize sizeBitmapDP, BOOL bTransparent); 
    //:Internal method: used by CGoMetafile
    //!param: pDC - pointer to a CDC device context
    //!param: sName - the name of this cached item.
    //!param: sizeBitmapDP - size of the bitmap in Device units (i.e. pixels)
    //!param: bTransparent - whether there is to be an additional transparency mask bitmap
    //Allocates a bitmap of the requested size.  Returns a CGoBitmapCacheDesc that describes that bitmap.  If a bitmap descriptor with the same name has been created previously, the previously created CGoBitmapCacheDesc object is returned after its reference count as been bumped by 1.
    //<p>The bitmap cache is currently only used by CGoMetaFile, but it is our belief that it 
    //is general enough to be used by any class that needs such a cache. The cache is 
    //kept in two parts, the Descriptors and the Stores.	The Stores contain a Windows 
    //bitmap and allocation information. The bitmap in the store is allocated in a strip 
    //from left to right. The Descriptors describe the allocation within the Stores. 
    //A Descriptor exists for each "Name" that has been allocated.

    void DeallocBitmapDesc (const CString& sName);
    //:Internal method: used by CGoMetafile
    //!param: sName - the name of this cached item.
    //Decrements the reference count for this CGoBitmapCacheDesc and returns it to the free list if count has gone to zero.

    CGoBitmapCacheStore* AllocBitmapStore (CDC* pDC, CGoBitmapCacheDesc* pDesc, 
                CSize sizeBitmapDP, BOOL bTransparentBM);
    //:Internal method: used by CGoMetafile
    
    void PurgeBitmapCaches();
    //:Internal method: used in ExitInstance
    void InvalidateBitmapDesc(const CString& sName);    
    //: call this function when the contents of a metafile.wmf file have changed
    // call this function when the contents of a metafile.wmf file have changed
    // and you want to invalidate all of the bitmap caches created from the
    // old file contents.
    //!param: sName - path of the metafile that has changed. 

/* Pen and Brush cache */

    void InvalidateStockCache();
    //:Internal method used set up drawing to the screen
    CPen* AllocPen(int wStockIndex);
    //:allocates a pen from cache, or creates a new if necessary
    //!param: wStockIndex - WHITE_PEN, BLACK_PEN, NULL_PEN or GoNoStock
    //Returns a pointer to a CPen object. If the pen requested was a Windows Stock pen, it is ready to be selected into the DC with CDC::SelectObject.  If the pen is not stock (GoNoStock), then it is up to the caller of AllocPen to do a CDC::CreatePen before calling SelectObject. See CGoDrawable's PreparePen for an example of the usage.
    //<P>Pen and Brush caches exist to save GO++ from continuously calling new and delete on frequently used CPen and CBrush class objects. You are encouraged to use these caches in your own CGoObject-derived classes. See CGoDrawable source code for an example of their use.
    void DeallocPen(CPen* pPen, int wStockIndex);
    //:returns a pen back to the cache
    //!param: pPen - pointer to the CPen to Deallocate
    //!param: wStockIndex - must be the same value passed when AllocPen was called.
    //DeallocPen calls DeleteObject to delete the attached Windows GDI object from memory by freeing all system storage associated with the Windows GDI object. 
    CBrush* AllocBrush(int wStockIndex);
    //:allocates a brush from cache, or creates a new if necessary
    //!param: wStockIndex - WHITE_BRUSH, LTGRAY_BRUSH, GRAY_BRUSH, DKGRAY_BRUSH, BLACK_BRUSH, NULL_BRUSH or GoNoStock
    //Returns a pointer to a CBrush object. If the pen requested was a Windows Stock brush, it is ready to be selected into the DC with CDC::SelectObject.  If the brush is not stock (GoNoStock), then it is up to the caller of AllocBrush to do a CDC::CreateBrush before calling SelectObject. See CGoDrawable's PrepareBrush for an example of the usage.
    void DeallocBrush(CBrush* pBrush, int wStockIndex);
    //:returns a brush back to the cache
    //!param: pBrush - pointer to the CBrush to Deallocate
    //!param: wStockIndex - must be the same value passed when AllocPen was called.
    //DeallocBrush calls DeleteObject to delete the attached Windows GDI object from memory by freeing all system storage associated with the Windows GDI object. 
    void PurgePenAndBrushCaches();  
    //:Internal method used during Exit

/* CGoHandle cache */

    CGoHandle* AllocHandle();
    //:Allocates a selection handle
    void DeallocHandle(CGoHandle* pHandle);
    //:Deallocates a selection handle
    void PurgeHandleCache();
    //:Internal method used during Exit

/* Double Buffering control */

    void SetDoubleBuffer(BOOL flag) {m_bDoubleBuffer = flag;}
    //:Sets the flag that determines whether double buffering will be used.
    //!param: flag - FALSE to disable double buffering
    //GO++ by default uses double buffering in drawing to the screen.  This makes updates to the screen very smooth and avoids flashing common to many graphics applications.  Probably the only reason you would ever want to turn it off is for debugging, so that you can see the individual draws that happen to the screen.
    BOOL GetDoubleBuffer() {return m_bDoubleBuffer;}
    //:Returns the setting of the flag that determines whether double buffering will be used.

/* Mapping mode support */

    void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo, int nScale);
    //:Called from CGoView's OnPrepareDC, handles scaling and resolution parameters.
    //Also sometimes useful when you don't have a view available.

/* Resolution */
    
    CSize GetPixelsPerCM();
    //:The number GO++ uses for number of pixels per CM.  
    //GO++ defaults this to 32, rather than use Windows device characteristics (except when printing).
    void SetPixelsPerCM(CSize szRes);
    //::The number GO++ uses for number of pixels per CM.
    //GO++ defaults this to 32, rather than use Windows device characteristics (except when printing).
    int     GetPixelsPerUnit() {return m_nPixelsPerUnit;}
    //:returns logical units per CM (defaults to 100).
    //See SetPixelsPerUnit.
    void    SetPixelsPerUnit(int n) {m_nPixelsPerUnit = n;}
    //:For CAD applications.
    //!param: n - number of logical units per CM. 
    //The "unit" here is a centimeter. The default for PixelsPerUnit is 100, thereby making the default scale for coordinates in GO++ the same as MM_LOMETRIC.  In other words, the default is 100 units per CM (or 1/10 mm).  (Pixels is a misnomer here, really 'logical units per CM'.)
    // Use with care.  Increasing this number from 100 to 1000 will give you a more precise system (1000 logical units per CM) allowing more "zooming".  Perhaps useful in a CAD application, but probably not for a node-arc program.

	virtual int GetResizeHandleSize() {return 2;}

/* Diagnostics */

#ifdef _DEBUG  
    int m_nStoreCount;      // count of "new" Stores allocated
    void DumpBitmapCaches(CDumpContext& dc) const;
    //:Debug routine for dumping internal bitmap cache structure

    DWORD GetTimerMs();
    //:Debug routine for timing operations
    DWORD StartTimer(const CString& sTagLine, DWORD TimerMask);
    //:Debug routine for timing operations
    void EndTimer(const CString& sTagLine, DWORD timeStart, DWORD TimerMask);
    //:Debug routine for timing operations

    enum timerFlags {
        tflagDoSelectionInBox  = 0x01,         // 
        tflagDoDraw            = 0x02,         // 
        tflagUnused1           = 0x04,         // 
        tflagUnused2           = 0x08,         // 
        tflagUnused3           = 0x10,         // 
        tflagUnused4           = 0x20,         // 
        tflagUnused5           = 0x40          // 
    }; 
    //: bitmask for which timers are active

private:
    DWORD m_dwTimerFlags;
    //:Debug storage for timing operations

#endif 

private:

/* Implementation */

    CBitmap* m_pPortBitmap;
    int     m_nPortGravity;
    
    BOOL            m_bMetafileUseBitmap;           // Metafile object bitmap cache on/off switch
    BOOL            m_bDoubleBuffer;                // double buffer on/off switch
    CMapStringToOb  m_mapBitmapDesc;                // name-> bitmap Descriptor map
    CObList         m_listBitmapStore;              // list of bitmap stores
    CObList         m_listFreeBitmapDesc;           // free bitmap descriptors  
    CObList         m_listFreeHandles;              // free CGoHandle Objects  
    
    // cached colors   
    COLORREF    m_colorPrimary;             // Primary selection color
    COLORREF    m_colorSecondary;           // Secondary selection color
    COLORREF    m_colorBlack;               // index for Black
    COLORREF    m_colorWhite;               // index for White
    
    // palette
    
    CGoPalette* m_pPalette;
    BOOL        m_bUsingPalette;            // TRUE if Initialize is successful
    
    // Pen and Brush Cache
    
    CObList     m_listPenCache;
    CObList     m_listBrushCache;
    CGdiObject* m_arrayGdiCache[256];
    int         m_nLastStockPen;
    int         m_nLastStockBrush;
    
    // Cursor array
    
    HCURSOR     arrayCursors[CURSOR_MAX];
    int         m_nCursorFreeSlot;
    
    // Device resolution
    
    CSize       m_szResolution;             // Number of pixels per CM.      
    int         m_nPixelsPerUnit;           // Normally 100

public:                
    //{{AFX_MSG(CGoAppMixIn)
    //}}AFX_MSG
};

/////////////////////////////////////////////////////////////////////////////
#endif // _GOAPP_H_
