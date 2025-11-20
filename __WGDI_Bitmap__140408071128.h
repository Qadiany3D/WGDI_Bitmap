/*************************************************************/
/*                                                           */
/*                      Be_Name_Khoda                        */
/*                                                           */
/*  Windows_GDI_Bitmap  (C/C++ Library)                      */
/*                                                           */
/*  file      : __WGDI_Bitmap__xxxxxxxxxxxx.h                */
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
/*                                                           */
/* included in "WGDI_Bitmap.h"                               */
/*                                                           */
/*************************************************************/

#ifndef FORCEINCLUDE__WGDI_BITMAP__XXXXXXXXXXXX_H
#   error Do not include this file directly.  Include 'WGDI_Bitmap.h'.
#endif

/*===========================================================*/

#ifndef     ____WGDI_BITMAP__140408071128_H__DEFINED
#define     ____WGDI_BITMAP__140408071128_H__DEFINED

#ifndef     ____WGDI_BITMAP__XXXXXXXXXXXX_H__DEFINED
#   define  ____WGDI_BITMAP__XXXXXXXXXXXX_H__DEFINED
#else
#   error Incompatibility of file versions!
#endif

/*===========================================================*/

#if !defined(_WIN32)
#   error "WGDI_Bitmap.h" is for Windows platform only!
#endif

/*===========================================================*/

#ifndef     __WGDI_BITMAP__
#   define  __WGDI_BITMAP__
#endif   /* __WGDI_BITMAP__ */

/*===========================================================*/

#include <Windows.h>
#include <wingdi.h>
#include <stdint.h>

/*===========================================================*/

#ifdef              WGB_DLL_EXPORT
#       define WGB_DECLSPEC     __declspec(dllexport)
#else
#   ifdef           WGB_DLL_IMPORT
#       define WGB_DECLSPEC     __declspec(dllimport)
#   else
#       define WGB_DECLSPEC
#   endif
#endif

#define WGB_STDCALL             __stdcall

/*===========================================================*/

#define WGB_STDFNPROC(t, x) \
        WGB_DECLSPEC t WGB_STDCALL x

/*===========================================================*/

typedef    int8_t     WGB_SCHAR;
typedef   uint8_t     WGB_UCHAR;
typedef    char       WGB_ACHAR;
typedef   wchar_t     WGB_WCHAR;

typedef    int32_t    WGB_SLONG;
typedef   uint32_t    WGB_ULONG;
typedef WGB_ULONG     WGB_COLOR;

#define               WGB_VOID  void

/*===========================================================*/

#pragma pack(push, 1)
typedef struct _WGB_BGRA_U8
{
    union
    {
        struct { WGB_UCHAR   b, g, r, a; } BGRA;
        struct { WGB_UCHAR   B, G, R, A; } _;
        WGB_UCHAR ui[4];
        WGB_ULONG ULClr;
    };
} WGB_BGRA_U8;

typedef struct _WGB_POINT2
{
    union
    {
        struct { WGB_SLONG      X, Y; } _;
        struct { WGB_SLONG      x, y; } XY;
        WGB_SLONG               i[2];
        POINT                   p_winPoint[1];
    };
} WGB_POINT2;

typedef struct _WGB_LRECT
{
    union
    {
        struct { WGB_SLONG      L, T, R, B; } _;
        struct { WGB_SLONG      left, top, right, bottom; } Rect;
        WGB_SLONG               i[4];
        RECT                    p_winRect[1];
    };
} WGB_LRECT;

typedef struct _HWGDI_BITMAP__
{
    WGB_ULONG     Reserved;
} HWGDI_BITMAP__, * HWGDI_BITMAP;
#pragma pack(pop)

/*===========================================================*/

#ifdef    __QM_PRVFNNAME__
#   include "qmpfn.h"
#endif /* __QM_PRVFNNAME__ */

/*===========================================================*/

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*===========================================================*/

WGB_STDFNPROC(
HWGDI_BITMAP,                   WGDI_Bitmap_Create_BkClr)
    (
        const WGB_ULONG             Width,
        const WGB_ULONG             Height,
        const WGB_ULONG             BkColor
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Release)
    (
              HWGDI_BITMAP          hBitmap
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetSize)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_ULONG             NewWidth,
        const WGB_ULONG             NewHeight,
        const WGB_ULONG             BkColor
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetPen)
    (
              HWGDI_BITMAP          hBitmap,
              HPEN                  hPen
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetBrush)
    (
              HWGDI_BITMAP          hBitmap,
              HBRUSH                hBrush
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetPatternBrush)
    (
              HWGDI_BITMAP          hBitmap,
              HWGDI_BITMAP          hPattern
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetFont)
    (
              HWGDI_BITMAP          hBitmap,
              HFONT                 hFont
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawOnDC)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y,
        const HDC                   hDc
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawOnWnd)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y,
        const HWND                  hWnd
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Rectangle)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_FillRect)
    (
              HWGDI_BITMAP          hBitmap,
              HBRUSH                hBrush,
        const RECT                * p_Rect
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_RoundRect)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom,
        const WGB_SLONG             Radius_X,
        const WGB_SLONG             Radius_Y
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Ellipse)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Pie)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom,
        const WGB_SLONG             Start_X,
        const WGB_SLONG             Start_Y,
        const WGB_SLONG             Stop_X,
        const WGB_SLONG             Stop_Y
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Arc)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Left,
        const WGB_SLONG             Top,
        const WGB_SLONG             Right,
        const WGB_SLONG             Bottom,
        const WGB_SLONG             Start_X,
        const WGB_SLONG             Start_Y,
        const WGB_SLONG             Stop_X,
        const WGB_SLONG             Stop_Y
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_MoveTo)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_LineTo)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Polygon)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_POINT2          * p_Points,
        const WGB_SLONG             NumPoints
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_Polyline)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_POINT2          * p_Points,
        const WGB_SLONG             NumPoints
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_PolyBezier)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_POINT2          * p_Points,
        const WGB_SLONG             NumPoints
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_PolyBezierTo)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_POINT2          * p_Points,
        const WGB_SLONG             NumPoints
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_BGRA_U8 *,                  WGDI_Bitmap_ScanLine)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_ULONG             LineIndex
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_BGRA_U8 *,                  WGDI_Bitmap_Pixels)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_ULONG             I,
        const WGB_ULONG             J
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawTextW)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             X,
        const WGB_SLONG             Y,
        const WGB_WCHAR           * p_WStr,
        const WGB_SLONG             WStr_Len
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_DrawTextExW)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_WCHAR           * p_WStr,
        const WGB_SLONG             WStr_Len,
        const WGB_LRECT           * p_Rect,
        const WGB_ULONG             Format,
              DRAWTEXTPARAMS      * p_DrawTextParams
    );
/*===========================================================*/
WGB_STDFNPROC(
SIZE *,                         WGDI_Bitmap_GetTextSizeW)
    (
              HWGDI_BITMAP          hBitmap,
              SIZE                * p_OutSize,
        const WGB_WCHAR           * p_WStr,
        const WGB_ULONG             WStr_Len
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_COLOR,                      WGDI_Bitmap_GetTextColor)
    (
              HWGDI_BITMAP          hBitmap
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetBkMode)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_SLONG             Mode
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetBkColor)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_ULONG             Color
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_VOID,                       WGDI_Bitmap_SetTextColor)
    (
              HWGDI_BITMAP          hBitmap,
        const WGB_COLOR             Color
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_ULONG,                      WGDI_Bitmap_GetWidth)
    (
              HWGDI_BITMAP          hBitmap
    );
/*===========================================================*/
WGB_STDFNPROC(
WGB_ULONG,                      WGDI_Bitmap_GetHeight)
    (
              HWGDI_BITMAP          hBitmap
    );
/*===========================================================*/
WGB_STDFNPROC(
HDC,                            WGDI_Bitmap_GetDC)
    (
              HWGDI_BITMAP          hBitmap
    );
/*===========================================================*/

#ifdef __cplusplus
} /* extern "C" { */
#endif /* __cplusplus */

/*===========================================================*/







/*****************************/
/*                           */
/* T_WGDI_Bitmap             */
/*                           */
/*****************************/

#ifdef __cplusplus

/*===========================================================*/

struct T_WGDI_Bitmap
{
private:
    /*=======================================================*/
    WGB_COLOR        prv____BkColor;
    WGB_SLONG        prv____BkMode;     /* OPAQUE      */
                                        /* TRANSPARENT */
    LOGFONTW         prv____Font[1];
    LOGPEN           prv____Pen[1];
    LOGBRUSH         prv____Brush[1];
    HWGDI_BITMAP     prv____hBitmap;

    /*=======================================================*/
    WGB_WCHAR * prv____WStr_Write
        (
                  WGB_WCHAR * p_Dst,
            const WGB_WCHAR * p_Src
        )
    {
        WGB_ULONG i;
        i = 0;
        while (p_Src[i])
        {
            p_Dst[i] = p_Src[i];
            i++;
        };
        p_Dst[i] = 0;
        return p_Dst;
    };
    /*=======================================================*/
    void prv____Update_Font()
    {
        HFONT hFont = CreateFontIndirectW(this->prv____Font);
        WGDI_Bitmap_SetFont(    this->prv____hBitmap, hFont);
    };
    /*=======================================================*/
    void prv____Update_Pen()
    {
        WGDI_Bitmap_SetPen(     this->prv____hBitmap,
            CreatePenIndirect(  this->prv____Pen));
    };
    /*=======================================================*/
    void prv____Update_Bk()
    {
        WGDI_Bitmap_SetBkColor( this->prv____hBitmap, this->prv____BkColor);
        WGDI_Bitmap_SetBkMode(  this->prv____hBitmap, this->prv____BkMode);
    };
    /*=======================================================*/
    void prv____Update_Brush()
    {
        WGDI_Bitmap_SetBrush(   this->prv____hBitmap,
            CreateBrushIndirect(this->prv____Brush));
    };
    /*=======================================================*/


public:
    /*=======================================================*/
    ~T_WGDI_Bitmap()
    {
        WGDI_Bitmap_Release(this->prv____hBitmap);
    };
    /*=======================================================*/
    T_WGDI_Bitmap
        (
            WGB_ULONG Width,
            WGB_ULONG Height,
            WGB_ULONG BkColor
        )
    {
        this->Font->p_this      = this;
        this->Pen->p_this       = this;
        this->Brush->p_this     = this;
        this->Canvas->p_this    = this;

        this->prv____hBitmap =
            WGDI_Bitmap_Create_BkClr
                (
                    Width,
                    Height,
                    BkColor
                );

        this->prv____BkColor                 = 0;
        this->prv____BkMode                  = TRANSPARENT;
        this->Font->Color_Set(0);
        this->prv____Font->lfHeight          = 0;
        this->prv____Font->lfWidth           = 10;
        this->prv____Font->lfEscapement      = 0;
        this->prv____Font->lfOrientation     = 0;
        this->prv____Font->lfWeight          = FW_NORMAL;
        this->prv____Font->lfItalic          = 0;
        this->prv____Font->lfUnderline       = 0;
        this->prv____Font->lfStrikeOut       = 0;
        this->prv____Font->lfStrikeOut       = 0;
        this->prv____Font->lfCharSet         = DEFAULT_CHARSET;
        this->prv____Font->lfOutPrecision    = 0;
        this->prv____Font->lfClipPrecision   = 0;
        this->prv____Font->lfQuality         = 0;
        this->prv____Font->lfPitchAndFamily  = 0;
        this->prv____WStr_Write
            (
                this->prv____Font->lfFaceName,
                L"Courier New"
            );

        this->prv____Brush->lbStyle      = BS_SOLID;
        this->prv____Brush->lbColor      = 0x00ffffffUL;
        this->prv____Brush->lbHatch      = 0;

        this->prv____Pen->lopnStyle      = PS_SOLID;
        this->prv____Pen->lopnWidth.x    =
        this->prv____Pen->lopnWidth.y    = 1;
        this->prv____Pen->lopnColor      = 0;

        this->prv____Update_Font();
        this->prv____Update_Bk();
        this->prv____Update_Brush();
        this->prv____Update_Pen();
    };

    /*=======================================================*/

    struct
    {
        /*===================================================*/
        WGB_ULONG Style_Get()
        {
            return p_this->prv____Pen->lopnStyle;
        };
        /*===================================================*/
        void Style_Set(WGB_ULONG Style)
        {
            p_this->prv____Pen->lopnStyle = Style;
            p_this->prv____Update_Pen();
        };
        /*===================================================*/
        WGB_SLONG Width_X_Get()
        {
            return p_this->prv____Pen->lopnWidth.x;
        };
        /*===================================================*/
        WGB_SLONG Width_Y_Get()
        {
            return p_this->prv____Pen->lopnWidth.y;
        };
        /*===================================================*/
        void Width_Set
            (
                const WGB_SLONG     Width_XY
            )
        {
            p_this->prv____Pen->lopnWidth.x =
            p_this->prv____Pen->lopnWidth.x = Width_XY;
            p_this->prv____Update_Pen();
        };
        /*===================================================*/
        void WidthXY_Set
            (
                const WGB_SLONG     Width_X,
                const WGB_SLONG     Width_Y
            )
        {
            p_this->prv____Pen->lopnWidth.x = Width_X;
            p_this->prv____Pen->lopnWidth.y = Width_Y;
            p_this->prv____Update_Pen();
        };
        /*===================================================*/
        WGB_COLOR Color_Get()
        {
            return p_this->prv____Pen->lopnColor;
        };
        /*===================================================*/
        void Color_Set(WGB_COLOR Color)
        {
            p_this->prv____Pen->lopnColor = Color;
            p_this->prv____Update_Pen();
        };
        /*===================================================*/
    private:
        friend T_WGDI_Bitmap;
        T_WGDI_Bitmap   * p_this;
    } Pen[1];

    /*=======================================================*/

    struct
    {
        /*===================================================*/
        WGB_ULONG Style_Get()
        {
            return p_this->prv____Brush->lbStyle;
        };
        /*===================================================*/
        void Style_Set(WGB_ULONG Style)
        {
            p_this->prv____Brush->lbStyle = Style;
            p_this->prv____Update_Brush();
        };
        /*===================================================*/
        WGB_COLOR Color_Get()
        {
            return p_this->prv____Brush->lbColor;
        };
        /*===================================================*/
        void Color_Set(WGB_COLOR Color)
        {
            p_this->prv____Brush->lbColor = Color;
            p_this->prv____Update_Brush();
        };
        /*===================================================*/
        ULONG_PTR Hatch_Get()
        {
            return p_this->prv____Brush->lbHatch;
        };
        /*===================================================*/
        void Hatch_Set(ULONG_PTR Hatch)
        {
            p_this->prv____Brush->lbHatch = Hatch;
            p_this->prv____Update_Brush();
        };
        /*===================================================*/
    private:
        friend T_WGDI_Bitmap;
        T_WGDI_Bitmap   * p_this;
    } Brush[1];
    /*=======================================================*/

    #define __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(           \
        prop_name, type_out, prop)                            \
    type_out prop_name##_Get()                                \
    {                                                         \
        return p_this->prv____Font->prop;                     \
    };                                                        \
    void prop_name##_Set(const type_out prop_name)            \
    {                                                         \
        p_this->prv____Font->prop = prop_name;                \
        p_this->prv____Update_Font();                         \
    };

    struct
    {
        /*===================================================*/
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Height         , WGB_SLONG, lfHeight         );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Width          , WGB_SLONG, lfWidth          );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Escapement     , WGB_SLONG, lfEscapement     );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Orientation    , WGB_SLONG, lfOrientation    );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Weight         , WGB_SLONG, lfWeight         );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Italic         , WGB_UCHAR, lfItalic         );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(Underline      , WGB_UCHAR, lfUnderline      );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(StrikeOut      , WGB_UCHAR, lfStrikeOut      );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(CharSet        , WGB_UCHAR, lfCharSet        );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(OutPrecision   , WGB_UCHAR, lfOutPrecision   );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(ClipPrecision  , WGB_UCHAR, lfClipPrecision  );
        __T_WGDI_Bitmap_Font_GetSet_DECL_MACRO(PitchAndFamily , WGB_UCHAR, lfPitchAndFamily );
        /*===================================================*/
        WGB_WCHAR * FaceName_Get(WGB_WCHAR * p_OutFaceName)
        {
            return p_this->prv____WStr_Write(
                p_OutFaceName,
                p_this->prv____Font->lfFaceName);
        };
        /*===================================================*/
        void FaceName_Set(const WGB_WCHAR * p_FaceName)
        {
            p_this->prv____WStr_Write(
                p_this->prv____Font->lfFaceName,
                p_FaceName);
            p_this->prv____Update_Font();
        };
        /*===================================================*/
        WGB_ULONG Color_Get()
        {
            return
                WGDI_Bitmap_GetTextColor
                    (
                        p_this->prv____hBitmap
                    );
        };
        /*===================================================*/
        void Color_Set(const WGB_ULONG Color)
        {
            WGDI_Bitmap_SetTextColor
                (
                    p_this->prv____hBitmap,      /*       HWGDI_BITMAP  hBitmap, */
                    Color                   /* const WGB_ULONG     Color);  */
                );
        };
        /*===================================================*/
        WGB_COLOR BkColor_Get()
        {
            return p_this->prv____BkColor;
        };
        /*===================================================*/
        void BkColor_Set(WGB_COLOR Color)
        {
            p_this->prv____BkColor = Color;
            p_this->prv____Update_Bk();
        };
        /*===================================================*/
        WGB_SLONG BkMode_Get()
        {
            return p_this->prv____BkMode;
        };
        /*===================================================*/
        void BkMode_Set(WGB_SLONG Mode)
        {
            p_this->prv____BkMode = Mode;
            p_this->prv____Update_Bk();
        };
        /*===================================================*/
    private:
        friend T_WGDI_Bitmap;
        T_WGDI_Bitmap   * p_this;
    } Font[1];

    /*=======================================================*/

    struct
    {
        /*===================================================*/
        void DrawOnDC
            (
                const WGB_SLONG     X,
                const WGB_SLONG     Y,
                const HDC           hDc
            )
        {
            WGDI_Bitmap_DrawOnDC
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    X,                          /* const WGB_SLONG     X,       */
                    Y,                          /* const WGB_SLONG     Y,       */
                    hDc                         /* const HDC           hDc);    */
                );
        };
        /*===================================================*/
        void DrawOnWnd
            (
                const WGB_SLONG     X,
                const WGB_SLONG     Y,
                const HWND          hWnd
            )
        {
            WGDI_Bitmap_DrawOnWnd
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    X,                          /* const WGB_SLONG     X,       */
                    Y,                          /* const WGB_SLONG     Y,       */
                    hWnd                        /* const HWND          hWnd);   */
                );
        };
        /*===================================================*/
        void Rectangle
            (
                const WGB_SLONG     Left,
                const WGB_SLONG     Top,
                const WGB_SLONG     Right,
                const WGB_SLONG     Bottom
            )
        {
            WGDI_Bitmap_Rectangle
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    Left,                       /* const WGB_SLONG     Left,    */
                    Top,                        /* const WGB_SLONG     Top,     */
                    Right,                      /* const WGB_SLONG     Right,   */
                    Bottom                      /* const WGB_SLONG     Bottom); */
                );
        };
        /*===================================================*/
        void FillRect_Brush
            (
                      HBRUSH        hBrush,
                const RECT        * p_Rect
            )
        {
            WGDI_Bitmap_FillRect
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    hBrush,                     /*       HBRUSH        hBrush,  */
                    p_Rect                      /* const RECT        * p_Rect); */
                );
        };
        /*===================================================*/
        void FillRect
            (
                const RECT        * p_Rect
            )
        {
            HBRUSH hBrush =
                (HBRUSH)GetCurrentObject
                    (
                        p_this->Canvas->GetDC(),
                        OBJ_BRUSH
                    );
            this->FillRect_Brush
                (
                    hBrush,
                    p_Rect
                );
        };
        /*===================================================*/
        void RoundRect
            (
                const WGB_SLONG     Left,
                const WGB_SLONG     Top,
                const WGB_SLONG     Right,
                const WGB_SLONG     Bottom,
                const WGB_SLONG     Radius_X,
                const WGB_SLONG     Radius_Y
            )
        {
            WGDI_Bitmap_RoundRect
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap,   */
                    Left,                       /* const WGB_SLONG     Left,      */
                    Top,                        /* const WGB_SLONG     Top,       */
                    Right,                      /* const WGB_SLONG     Right,     */
                    Bottom,                     /* const WGB_SLONG     Bottom,    */
                    Radius_X,                   /* const WGB_SLONG     Radius_X,  */
                    Radius_Y                    /* const WGB_SLONG     Radius_Y); */
                );
        };
        /*===================================================*/
        void Ellipse
            (
                const WGB_SLONG     Left,
                const WGB_SLONG     Top,
                const WGB_SLONG     Right,
                const WGB_SLONG     Bottom
            )
        {
            WGDI_Bitmap_Ellipse
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    Left,                       /* const WGB_SLONG     Left,    */
                    Top,                        /* const WGB_SLONG     Top,     */
                    Right,                      /* const WGB_SLONG     Right,   */
                    Bottom                      /* const WGB_SLONG     Bottom); */
                );
        };
        /*===================================================*/
        void Pie
            (
                const WGB_SLONG     Left,
                const WGB_SLONG     Top,
                const WGB_SLONG     Right,
                const WGB_SLONG     Bottom,
                const WGB_SLONG     Start_X,
                const WGB_SLONG     Start_Y,
                const WGB_SLONG     Stop_X,
                const WGB_SLONG     Stop_Y
            )
        {
            WGDI_Bitmap_Pie
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    Left,                       /* const WGB_SLONG     Left,    */
                    Top,                        /* const WGB_SLONG     Top,     */
                    Right,                      /* const WGB_SLONG     Right,   */
                    Bottom,                     /* const WGB_SLONG     Bottom,  */
                    Start_X,                    /* const WGB_SLONG     Start_X, */
                    Start_Y,                    /* const WGB_SLONG     Start_Y, */
                    Stop_X,                     /* const WGB_SLONG     Stop_X,  */
                    Stop_Y                      /* const WGB_SLONG     Stop_Y); */
                );
        };
        /*===================================================*/
        void Arc
            (
                const WGB_SLONG     Left,
                const WGB_SLONG     Top,
                const WGB_SLONG     Right,
                const WGB_SLONG     Bottom,
                const WGB_SLONG     Start_X,
                const WGB_SLONG     Start_Y,
                const WGB_SLONG     Stop_X,
                const WGB_SLONG     Stop_Y
            )
        {
            WGDI_Bitmap_Arc
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    Left,                       /* const WGB_SLONG     Left,    */
                    Top,                        /* const WGB_SLONG     Top,     */
                    Right,                      /* const WGB_SLONG     Right,   */
                    Bottom,                     /* const WGB_SLONG     Bottom,  */
                    Start_X,                    /* const WGB_SLONG     Start_X, */
                    Start_Y,                    /* const WGB_SLONG     Start_Y, */
                    Stop_X,                     /* const WGB_SLONG     Stop_X,  */
                    Stop_Y                      /* const WGB_SLONG     Stop_Y); */
                );
        };
        /*===================================================*/
        void MoveTo
            (
                const WGB_SLONG     X,
                const WGB_SLONG     Y
            )
        {
            WGDI_Bitmap_MoveTo
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    X,                          /* const WGB_SLONG     X,       */
                    Y                           /* const WGB_SLONG     Y);      */
                );
        };
        /*===================================================*/
        void LineTo
            (
                const WGB_SLONG     X,
                const WGB_SLONG     Y
            )
        {
            WGDI_Bitmap_LineTo
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap, */
                    X,                          /* const WGB_SLONG     X,       */
                    Y                           /* const WGB_SLONG     Y);      */
                );
        };
        /*===================================================*/
        void Polygon
            (
                const WGB_POINT2  * p_Points,
                const WGB_SLONG     NumPoints
            )
        {
            WGDI_Bitmap_Polygon
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap,    */
                    p_Points,                   /* const WGB_POINT2  * p_Points,   */
                    NumPoints                   /* const WGB_SLONG     NumPoints); */
                );
        };
        /*===================================================*/
        void Polyline
            (
                const WGB_POINT2  * p_Points,
                const WGB_SLONG     NumPoints
            )
        {
            WGDI_Bitmap_Polyline
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap,    */
                    p_Points,                   /* const WGB_POINT2  * p_Points,   */
                    NumPoints                   /* const WGB_SLONG     NumPoints); */
                );
        };
        /*===================================================*/
        void PolyBezier
            (
                const WGB_POINT2  * p_Points,
                const WGB_SLONG     NumPoints
            )
        {
            WGDI_Bitmap_PolyBezier
                (
                    p_this->prv____hBitmap,
                    p_Points,
                    NumPoints
                );
        };
        /*===================================================*/
        void PolyBezierTo
            (
                const WGB_POINT2  * p_Points,
                const WGB_SLONG     NumPoints
            )
        {
            WGDI_Bitmap_PolyBezierTo
                (
                    p_this->prv____hBitmap,
                    p_Points,
                    NumPoints
                );
        };
        /*===================================================*/
        WGB_BGRA_U8 * ScanLine
            (
                const WGB_ULONG     LineIndex
            )
        {
            return WGDI_Bitmap_ScanLine
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap,    */
                    LineIndex                   /* const WGB_ULONG     LineIndex); */
                );
        };
        /*===================================================*/
        WGB_BGRA_U8 * Pixels
            (
                const WGB_ULONG     I,
                const WGB_ULONG     J
            )
        {
            return WGDI_Bitmap_Pixels
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP  hBitmap,    */
                    I,                          /* const WGB_ULONG     I,          */
                    J                           /* const WGB_ULONG     J);         */
                );
        };
        /*===================================================*/
        void DrawTextW
            (
                const WGB_SLONG     X,
                const WGB_SLONG     Y,
                const WGB_WCHAR   * p_WStr,
                const WGB_ULONG     WStr_Len
            )
        {
            WGB_SLONG s_len;
            s_len = (WGB_SLONG)((WStr_Len) ? WStr_Len : wcslen(p_WStr));
            WGDI_Bitmap_DrawTextW
                (
                    p_this->prv____hBitmap,     /*      HWGDI_BITMAP  hBitmap,      */
                    X,                          /* const WGB_SLONG     X,           */
                    Y,                          /* const WGB_SLONG     Y,           */
                    p_WStr,                     /* const WGB_WCHAR   * p_WStr,      */
                    s_len                       /* const WGB_SLONG     WStr_Len);   */
                );
        };
        /*===================================================*/
        void DrawTextExW
            (
                const WGB_WCHAR       * p_WStr,
                const WGB_ULONG         WStr_Len,
                const WGB_LRECT       * p_Rect,
                const WGB_ULONG         Format,
                      DRAWTEXTPARAMS  * p_DrawTextParams
            )
        {
            WGB_SLONG s_len;
            s_len = (WGB_SLONG)((WStr_Len) ? WStr_Len : wcslen(p_WStr));
            WGDI_Bitmap_DrawTextExW
                (
                    p_this->prv____hBitmap,     /*       HWGDI_BITMAP      hBitmap,            */
                    p_WStr,                     /* const WGB_WCHAR       * p_WStr,             */
                    s_len,                      /* const WGB_SLONG         WStr_Len,           */
                    p_Rect,                     /* const WGB_LRECT       * p_Rect,             */
                    Format,                     /* const WGB_ULONG         Format,             */
                    p_DrawTextParams            /*       DRAWTEXTPARAMS  * p_DrawTextParams);  */
                );
        };
        /*===================================================*/
        SIZE * GetTextSizeW
            (
                      SIZE        * p_OutSize,
                const WGB_WCHAR   * p_WStr,
                const WGB_ULONG     WStr_Len
            )
        {
            return
                WGDI_Bitmap_GetTextSizeW
                    (
                        p_this->prv____hBitmap, /*       HWGDI_BITMAP  hBitmap,    */
                        p_OutSize,              /*       SIZE        * p_OutSize,  */
                        p_WStr,                 /* const WGB_WCHAR   * p_WStr,     */
                        WStr_Len                /* const WGB_ULONG     WStr_Len);  */
                    );
        };
        /*===================================================*/
        HDC GetDC()
        {
            return
                WGDI_Bitmap_GetDC
                    (
                        p_this->prv____hBitmap
                    );
        };
        /*===================================================*/
    private:
        friend T_WGDI_Bitmap;
        T_WGDI_Bitmap * p_this;
    } Canvas[1];

    /*=======================================================*/

    WGB_ULONG Width_Get()
    {
        return WGDI_Bitmap_GetWidth(this->prv____hBitmap);
    };

    /*=======================================================*/

    WGB_ULONG Height_Get()
    {
        return WGDI_Bitmap_GetHeight(this->prv____hBitmap);
    };

    /*=======================================================*/

    void Size_Set
        (
            const WGB_ULONG        NewWidth,
            const WGB_ULONG        NewHeight
        )
    {
        WGDI_Bitmap_SetSize
            (
                this->prv____hBitmap,
                NewWidth,
                NewHeight,
                this->Brush->Color_Get()
            );
    };

    HWGDI_BITMAP Handle_Get()
    {
        return this->prv____hBitmap;
    };
};

/*===========================================================*/

#endif /* __cplusplus */

/*===========================================================*/

#endif /* ____WGDI_BITMAP__140408071128_H__DEFINED */


