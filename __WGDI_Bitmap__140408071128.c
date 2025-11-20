/*************************************************************/
/*                                                           */
/*                      Be_Name_Khoda                        */
/*                                                           */
/*  Windows_GDI_Bitmap  (C/C++ Library)                      */
/*                                                           */
/*  file      : __WGDI_Bitmap__xxxxxxxxxxxx.c                */
/*  write by  : Mohammad_Qadiany                             */
/*  email     : qadiany_mohammad@yahoo.com                   */
/*                                                           */
/*  version   :                                              */
/*                                                           */
/*      1404_08_07__11_28  ( WGDI_Bitmap_SetPatternBrush   ) */
/*                         ( WGDI_Bitmap_GetTextColor      ) */
/*                         ( Remove:                         */
/*                              T_WGDI_Bitmap::__TextColor ) */
/*                         ( Using "prv__" prefix for        */
/*                              T_WGDI_Bitmap privates.    ) */
/*                         ( Change:                         */
/*                              T_WGDI_Bitmap::              */
/*                                  Font::Color_Get()        */
/*                                  Canvas::FillRect()     ) */
/*                         ( Change:                         */
/*                            WGDI_Bitmap__CreateInRes_BkClr */
/*                            WGDI_Bitmap_SetSize            */
/*                            WGDI_Bitmap_SetTextColor       */
/*                              WGB_STDFNPROC              ) */
/*                         ( Remove:                         */
/*                              WGB_BITMAP::                 */
/*                                  Allocated_Width          */
/*                                  Allocated_Height       ) */
/*                                                           */
/*                                                           */
/*      1402_04_14__16_49  ( DLL Export Import             ) */
/*                         ( __QM_PRVFNNAME__              ) */
/*                         ( WGB_STDFNPROC                 ) */
/*                         ( ANSI C (__STDC__)             ) */
/*                                                           */
/*      1401_07_19__23_46  ( PolyBezier                    ) */
/*                                                           */
/*      1401_06_14__10_58  ( WGDI_Bitmap_SetSize           ) */
/*                         ( T_WGDI_Bitmap::Size_Set       ) */
/*                                                           */
/*      1401_04_23__08_30  ( T_WGDI_Bitmap::GetHandle      ) */
/*                                                           */
/*      1401_02_24__21_33  ( LOGFONT W char                ) */
/*                                                           */
/*      1401_01_21__04_05  ( fix Err in VC++               ) */
/*                                                           */
/*      1401_01_17__01_37  ( WGDI_Bitmap_GetDC             ) */
/*                                                           */
/*      1401_01_12__17_40  ( ifdef(__cplusplus)              */
/*                              T_WGDI_Bitmap class        ) */
/*                                                           */
/*      1400_07_09__01_20                                    */
/*                                                           */
/*************************************************************/

#if !defined(WGB_DLL_IMPORT)

/*===========================================================*/

#undef  FORCEINCLUDE__WGDI_BITMAP__XXXXXXXXXXXX_H
#define FORCEINCLUDE__WGDI_BITMAP__XXXXXXXXXXXX_H
#   include        "__WGDI_Bitmap__140408071128.h"
#undef  FORCEINCLUDE__WGDI_BITMAP__XXXXXXXXXXXX_H
#include             "WGDI_Bitmap.h"

/*===========================================================*/

#undef  SBR_DECLSPEC
#define SBR_DECLSPEC

/*===========================================================*/

#include <malloc.h>

/*===========================================================*/

#pragma pack(push, 1)

/*===========================================================*/

typedef struct _WGB_BITMAP
{
    /*
    WGB_ULONG         Allocated_Width;
    WGB_ULONG         Allocated_Height;
    */
    WGB_ULONG         Width;
    WGB_ULONG         Height;
    WGB_BGRA_U8    ** pp_Pixels;
    HBITMAP           hBitmap;
    HDC               hDC;
} WGB_BITMAP;

typedef struct _WGB_BITMAP_RES
{
    WGB_BITMAP        Bitmap[1];
    HWGDI_BITMAP__    Handle[1];
} WGB_BITMAP_RES;

/*===========================================================*/

#pragma pack(pop)

/*===========================================================*/

#define WGB_BITMAP_RESOURCE_ID  (0x00010000UL | (         \
                                sizeof(WGB_BITMAP)))

/*===========================================================*/

#define __WGB_GETRESOURCE__(hBitmap)                      \
    ((WGB_BITMAP_RES *)&(                                 \
        (WGB_UCHAR *)hBitmap)[-(WGB_SLONG)(               \
        WGB_BITMAP_RESOURCE_ID & 0xffffUL)])


/* inline */
WGB_STDFNPROC(
WGB_BITMAP_RES *,       WGB__GetResource)(
          HWGDI_BITMAP  hBitmap);


/* inline */
WGB_STDFNPROC(
HDC             ,       WGB_Bitmap_GetDC)(
          HWGDI_BITMAP  hBitmap);

/* inline */
WGB_STDFNPROC(
WGB_BITMAP_RES *,       WGB__GetResource)(
          HWGDI_BITMAP  hBitmap)
{
    return __WGB_GETRESOURCE__(hBitmap);
};

/* inline */
WGB_STDFNPROC(
HDC,                    WGB_Bitmap_GetDC)
    (
              HWGDI_BITMAP          hBitmap
    )
{
    return __WGB_GETRESOURCE__(hBitmap)->Bitmap->hDC;
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,               WGDI_Bitmap__ReleaseInRes)
    (
              WGB_BITMAP_RES      * p_Res
    )
{
    DeleteDC(p_Res->Bitmap->hDC);
    DeleteObject(p_Res->Bitmap->hBitmap);
    free(p_Res->Bitmap->pp_Pixels);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_BITMAP_RES *,       WGDI_Bitmap__CreateInRes_BkClr)
    (
              WGB_BITMAP_RES      * p_Out_Res,
        const WGB_ULONG             Width,
        const WGB_ULONG             Height,
        const WGB_ULONG             BkColor
    )
{
    HBITMAP             hbitm;
    WGB_BGRA_U8       * p_pixels;
    WGB_BGRA_U8      ** pp_pixels;
    BITMAPINFO          bi;
    BITMAPINFOHEADER  * bih;
    WGB_ULONG           clr;

    bih = &bi.bmiHeader;
    ZeroMemory(&bi, sizeof(bi));

    bih->biBitCount        = sizeof(WGB_BGRA_U8) * 8;
    bih->biWidth           =   (WGB_SLONG)Width;
    bih->biHeight          = -((WGB_SLONG)Height);
    bih->biPlanes          = 1;
    bih->biXPelsPerMeter   =
    bih->biYPelsPerMeter   = 100;
    bih->biCompression     = BI_RGB;
    bih->biSize            = sizeof(bih[0]);

    p_pixels = NULL;
    hbitm =
        CreateDIBSection
            (
                NULL,
                &bi,
                DIB_RGB_COLORS,
                (void **)&p_pixels,
                NULL,
                0
            );

    clr = ((BkColor & 0x000000ffUL) << 16) |
          ((BkColor & 0x00ff0000UL) >> 16) |
           (BkColor & 0xff00ff00UL);

    pp_pixels =
        (WGB_BGRA_U8 **)malloc
            (
                Height * sizeof(WGB_BGRA_U8 *)
            );

    if (pp_pixels)
    {
        WGB_ULONG   j;

        for (j = 0; j < Height; j++)
        {
            WGB_ULONG   i;

            pp_pixels[j] = (WGB_BGRA_U8 *)(&(p_pixels[j * Width]));
            for (i = 0; i < Width; i++)
            {
                pp_pixels[j][i].ULClr = clr;
            };
        };
    };


    /*
    p_Out_Res->Bitmap->Allocated_Width      = Width;
    p_Out_Res->Bitmap->Allocated_Height     = Height;
    */
    p_Out_Res->Bitmap->Width                = Width;
    p_Out_Res->Bitmap->Height               = Height;
    p_Out_Res->Bitmap->pp_Pixels            = pp_pixels;
    p_Out_Res->Bitmap->hBitmap              = hbitm;
    p_Out_Res->Bitmap->hDC                  = CreateCompatibleDC(NULL);
    DeleteDC
        (
            (HDC)SelectObject
                (
                    p_Out_Res->Bitmap->hDC,
                    p_Out_Res->Bitmap->hBitmap
                )
        );
    p_Out_Res->Handle->Reserved    = WGB_BITMAP_RESOURCE_ID;
    return p_Out_Res;
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,               WGDI_Bitmap_SetSize)
    (
              HWGDI_BITMAP      hBitmap,
        const WGB_ULONG         NewWidth,
        const WGB_ULONG         NewHeight,
        const WGB_ULONG         BkColor
    )
{
    WGB_BITMAP_RES * p_res;
    p_res = WGB__GetResource(hBitmap);
    /*
    if (
            (p_res->Bitmap->Allocated_Width  < NewWidth ) ||
            (p_res->Bitmap->Allocated_Height < NewHeight)
        )
    */
    if (
            (p_res->Bitmap->Width  != NewWidth ) ||
            (p_res->Bitmap->Height != NewHeight)
        )
    {
        WGB_BITMAP_RES      new_res,
                            old_res;

        memset
            (
                &new_res,
                0,
                sizeof(new_res)
            );

        WGDI_Bitmap__CreateInRes_BkClr
            (
                &new_res,
                NewWidth,
                NewHeight,
                BkColor
            );
        BitBlt
            (
                new_res.Bitmap->hDC,
                0,
                0,
                (p_res->Bitmap->Width  < NewWidth ) ?
                 p_res->Bitmap->Width  : NewWidth,
                (p_res->Bitmap->Height < NewHeight) ?
                 p_res->Bitmap->Height : NewHeight,
                 p_res->Bitmap->hDC,
                0,
                0,
                SRCCOPY
            );
        old_res = *p_res;
        *p_res = new_res;
        WGDI_Bitmap__ReleaseInRes(&old_res);
    } /*
    else
    {
        p_res->Bitmap->Width  = NewWidth;
        p_res->Bitmap->Height = NewHeight;
    } */ ;
};

/*===========================================================*/

WGB_STDFNPROC(
HWGDI_BITMAP,               WGDI_Bitmap_Create_BkClr)
    (
        const WGB_ULONG             Width,
        const WGB_ULONG             Height,
        const WGB_ULONG             BkColor
    )
{
    WGB_BITMAP_RES    * p_res;

    p_res = (WGB_BITMAP_RES *)malloc(sizeof(WGB_BITMAP_RES));
    WGDI_Bitmap__CreateInRes_BkClr(
        p_res,
        Width,
        Height,
        BkColor);
    return (HWGDI_BITMAP)p_res->Handle;
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Release)
    (
              HWGDI_BITMAP          hBitmap
    )
{
    if (hBitmap)
    {
        WGB_BITMAP_RES * p_res;
        p_res = WGB__GetResource(hBitmap);
        WGDI_Bitmap__ReleaseInRes(p_res);
        free(p_res);
    };
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetPen)
    (
              HWGDI_BITMAP          hBitmap,
              HPEN                  hPen
    )
{
    DeleteObject(SelectObject(
        WGB_Bitmap_GetDC(hBitmap),
        hPen));
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetBrush)
    (
              HWGDI_BITMAP          hBitmap,
              HBRUSH                hBrush
    )
{
    DeleteObject
        (
            SelectObject
                (
                    WGB_Bitmap_GetDC(hBitmap),
                    hBrush
                )
        );
};

/*===========================================================*/
/*
WGB_STDFNPROC(
WGB_COLOR,                  WGDI_Bitmap_GetPenColor)(
          HWGDI_BITMAP  hBitmap)
{
    return
        GetDCPenColor
            (
                WGB__GetResource(hBitmap)->Bitmap->hDC
            );
};
*/
/*===========================================================*/
/*
WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetPenColor)
    (
          HWGDI_BITMAP  hBitmap,
          WGB_COLOR     Color
    )
{
    HDC dc = WGB__GetResource(hBitmap)->Bitmap->hDC;
    SelectObject
        (
            dc,
            GetStockObject(DC_PEN)
        );
    SetDCPenColor
        (
            dc,
            Color
        );
};
*/
/*===========================================================*/
/*
WGB_STDFNPROC(
WGB_COLOR,                  WGDI_Bitmap_GetBrushColor)(
          HWGDI_BITMAP  hBitmap)
{
    return
        GetDCBrushColor
            (
                WGB__GetResource(hBitmap)->Bitmap->hDC
            );
};
*/
/*===========================================================*/
/*
WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetBrushColor)
    (
          HWGDI_BITMAP  hBitmap,
          WGB_COLOR     Color
    )
{
    HDC dc = WGB__GetResource(hBitmap)->Bitmap->hDC;
    SelectObject
        (
            dc,
            GetStockObject(DC_BRUSH)
        );
    SetDCBrushColor
        (
            dc,
            Color
        );
};
*/
/*===========================================================*/

/*
WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetPatternBrush)
    (
          HWGDI_BITMAP  hBitmap,
          HWGDI_BITMAP  hPattern
    )
{
    if (hPattern)
    {
        WGB_BITMAP_RES * p_res;
        p_res = WGB__GetResource(hPattern);

        DeleteObject
            (
                SelectObject
                    (
                        WGB_Bitmap_GetDC
                            (
                                hBitmap
                            ),
                        CreatePatternBrush
                            (
                                p_res->Bitmap->hBitmap
                            )
                    )
            );
    };
};
*/

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_SetFont)
    (
              HWGDI_BITMAP          hBitmap,
              HFONT                 hFont
    )
{
    DeleteObject
        (
            SelectObject
                (
                    WGB_Bitmap_GetDC(hBitmap),
                    hFont
                )
        );
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_DrawOnDC)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y,
        const HDC                   hDc
    )
{
    WGB_BITMAP_RES * p_res;
    p_res = WGB__GetResource(hBitmap);

    BitBlt(
        hDc,
        X,
        Y,
        p_res->Bitmap->Width,
        p_res->Bitmap->Height,
        p_res->Bitmap->hDC,
        0,
        0,
        SRCCOPY);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_DrawOnWnd)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y,
        const HWND                  hWnd
    )
{
    HDC dc = GetDC(hWnd);
    WGDI_Bitmap_DrawOnDC(
        hBitmap,
        X,
        Y,
        dc);
    ReleaseDC(hWnd, dc);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Rectangle)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom
    )
{
    Rectangle(
        WGB_Bitmap_GetDC(hBitmap),
        Left,
        Top,
        Right,
        Bottom);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_FillRect)
    (
              HWGDI_BITMAP          hBitmap,
              HBRUSH                hBrush,
        const RECT                * p_Rect
    )
{
    FillRect
        (
            WGB_Bitmap_GetDC(hBitmap),
            p_Rect,
            hBrush
        );
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_RoundRect)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom,
        const WGB_SLONG             Radius_X,
        const WGB_SLONG             Radius_Y
    )
{
    RoundRect(
        WGB_Bitmap_GetDC(hBitmap),
        Left,
        Top,
        Right,
        Bottom,
        Radius_X,
        Radius_Y);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Ellipse)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom
    )
{
    Ellipse(
        WGB_Bitmap_GetDC(hBitmap),
        Left,
        Top,
        Right,
        Bottom);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Pie)(
          HWGDI_BITMAP  hBitmap,
    const WGB_SLONG     Left,
    const WGB_SLONG     Top,
    const WGB_SLONG     Right,
    const WGB_SLONG     Bottom,
    const WGB_SLONG     Start_X,
    const WGB_SLONG     Start_Y,
    const WGB_SLONG     Stop_X,
    const WGB_SLONG     Stop_Y)
{
    Pie(
        WGB_Bitmap_GetDC(hBitmap),
        Left,
        Top,
        Right,
        Bottom,
        Start_X,
        Start_Y,
        Stop_X,
        Stop_Y);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Arc)(
          HWGDI_BITMAP  hBitmap,
    const WGB_SLONG     Left,
    const WGB_SLONG     Top,
    const WGB_SLONG     Right,
    const WGB_SLONG     Bottom,
    const WGB_SLONG     Start_X,
    const WGB_SLONG     Start_Y,
    const WGB_SLONG     Stop_X,
    const WGB_SLONG     Stop_Y)
{
    Arc(
        WGB_Bitmap_GetDC(hBitmap),
        Left,
        Top,
        Right,
        Bottom,
        Start_X,
        Start_Y,
        Stop_X,
        Stop_Y);
};




/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_MoveTo)(
          HWGDI_BITMAP  hBitmap,
    const WGB_SLONG     X,
    const WGB_SLONG     Y)
{
    MoveToEx(
        WGB_Bitmap_GetDC(hBitmap),
        X,
        Y,
        NULL);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_LineTo)(
          HWGDI_BITMAP  hBitmap,
    const WGB_SLONG     X,
    const WGB_SLONG     Y)
{
    LineTo(
        WGB_Bitmap_GetDC(hBitmap),
        X,
        Y);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Polygon)(
          HWGDI_BITMAP  hBitmap,
    const WGB_POINT2  * p_Points,
    const WGB_SLONG     NumPoints)
{
    Polygon(
        WGB_Bitmap_GetDC(hBitmap),
        (POINT *)p_Points,
        NumPoints);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_Polyline)(
          HWGDI_BITMAP  hBitmap,
    const WGB_POINT2  * p_Points,
    const WGB_SLONG     NumPoints)
{
    Polyline(
        WGB_Bitmap_GetDC(hBitmap),
        (POINT *)p_Points,
        NumPoints);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                   WGDI_Bitmap_PolyBezier)(
          HWGDI_BITMAP  hBitmap,
    const WGB_POINT2  * p_Points,
    const WGB_SLONG     NumPoints)
{
    PolyBezier(
        WGB_Bitmap_GetDC(hBitmap),
        (POINT *)p_Points,
        NumPoints);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_PolyBezierTo)(
          HWGDI_BITMAP      hBitmap,
    const WGB_POINT2      * p_Points,
    const WGB_SLONG         NumPoints)
{
    PolyBezierTo(
        WGB_Bitmap_GetDC(hBitmap),
        (POINT *)p_Points,
        NumPoints);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_BGRA_U8 *,                  WGDI_Bitmap_ScanLine)(
          HWGDI_BITMAP      hBitmap,
    const WGB_ULONG         LineIndex)
{
    return WGDI_Bitmap_Pixels(hBitmap, 0, LineIndex);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_BGRA_U8 *,                  WGDI_Bitmap_Pixels)(
          HWGDI_BITMAP      hBitmap,
    const WGB_ULONG         I,
    const WGB_ULONG         J)
{
    return &WGB__GetResource(hBitmap)->Bitmap->pp_Pixels[J][I];
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawTextW)(
          HWGDI_BITMAP      hBitmap,
    const WGB_SLONG         X,
    const WGB_SLONG         Y,
    const WGB_WCHAR       * p_WStr,
    const WGB_SLONG         WStr_Len)
{
    TextOutW(
        WGB_Bitmap_GetDC(hBitmap),
        X,
        Y,
        p_WStr,
        WStr_Len); /* wcslen(p_WStr)); */
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawTextExW)(
          HWGDI_BITMAP      hBitmap,
    const WGB_WCHAR       * p_WStr,
    const WGB_SLONG         WStr_Len,
    const WGB_LRECT       * p_Rect,
    const WGB_ULONG         Format,
          DRAWTEXTPARAMS  * p_DrawTextParams)
{
    DrawTextExW(
        WGB_Bitmap_GetDC(hBitmap),
        (LPWSTR)p_WStr,
        WStr_Len,
        (RECT *)p_Rect->p_winRect,
        Format,
        p_DrawTextParams);
};

/*===========================================================*/

WGB_STDFNPROC(
SIZE *,                         WGDI_Bitmap_GetTextSizeW)(
          HWGDI_BITMAP      hBitmap,
          SIZE            * p_OutSize,
    const WGB_WCHAR       * p_WStr,
    const WGB_ULONG         WStr_Len)
{
    GetTextExtentPoint32W(
        WGB_Bitmap_GetDC(hBitmap),
        p_WStr,
        WStr_Len,
        p_OutSize);
    return p_OutSize;
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetBkMode)(
          HWGDI_BITMAP      hBitmap,
    const WGB_SLONG         Mode)
{
    SetBkMode(
        WGB_Bitmap_GetDC(hBitmap),
        Mode);
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetBkColor)(
          HWGDI_BITMAP      hBitmap,
    const WGB_ULONG         Color)
{
    SetBkColor(
        WGB_Bitmap_GetDC(hBitmap),
        Color); 
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_COLOR,                      WGDI_Bitmap_GetTextColor)
    (
          HWGDI_BITMAP      hBitmap
    )
{
    return
        GetTextColor
            (
                WGB_Bitmap_GetDC(hBitmap)
            );
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetTextColor)(
          HWGDI_BITMAP      hBitmap,
    const WGB_COLOR         Color)
{
    SetTextColor
        (
            WGB_Bitmap_GetDC(hBitmap),
            Color
        );
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_ULONG,                      WGDI_Bitmap_GetWidth)(
          HWGDI_BITMAP      hBitmap)
{
    return WGB__GetResource(hBitmap)->Bitmap->Width;
};

/*===========================================================*/

WGB_STDFNPROC(
WGB_ULONG,                      WGDI_Bitmap_GetHeight)(
          HWGDI_BITMAP      hBitmap)
{
    return WGB__GetResource(hBitmap)->Bitmap->Height;
};

/*===========================================================*/

WGB_STDFNPROC(
HDC,                            WGDI_Bitmap_GetDC)(
          HWGDI_BITMAP      hBitmap)
{
    return WGB__GetResource(hBitmap)->Bitmap->hDC;
};

/*===========================================================*/

#endif /* !defined(WGB_DLL_IMPORT) */



