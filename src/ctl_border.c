/*
 *      CWAVE (RWAVE==WAV) input plugin / quad modulator for WinAmp (XMPlay) player
 *
 *      ctl_border.c -- border around control(s) -- implementation
 *
 * Copyright (c) 2010-2026, Rat and Catcher Technologies
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *    * Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *    * Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in the
 *      documentation and/or other materials provided with the distribution.
 *    * Neither the name of the Rat and Catcher Technologies nor the
 *      names of its contributors may be used to endorse or promote products
 *      derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL RAT AND CATCHER TECHNOLOGIES BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ctl_border.h"

// border subclass ID
#define SUBCL_ID            (1)

/* Subclass handler(s)
*/
static LRESULT CALLBACK subcl_callback
    ( HWND hwnd
    , UINT msg
    , WPARAM wParam
    , LPARAM lParam
    , UINT_PTR uIdSubclass
    , DWORD_PTR dwRefData
    )
{
 CTL_BORDER_FRAME *cbf = (CTL_BORDER_FRAME *)dwRefData;

 if((WM_PAINT == msg) && cbf -> is_enable)
 {
  HDC hdc = NULL;
  PAINTSTRUCT ps;
  RECT ctl_rect;
  HBRUSH hbr = NULL;

  hdc = BeginPaint(hwnd, &ps);

  if(hdc)
  {
   GetClientRect(hwnd, &ctl_rect);

   hbr = CreateSolidBrush(cbf -> rgb_frame);
   if(hbr)
   {
    FrameRect(hdc, &ctl_rect, hbr);
    DeleteObject(hbr);
    hbr = NULL;
   }
  }

  EndPaint(hwnd, &ps);
  hdc = NULL;
  return 0;
 }

 return DefSubclassProc(hwnd, msg, wParam, lParam);
}


/* ctl_border API::
 * ---------- -----
 */
/* create subclass object
*/
CTL_BORDER_FRAME *ctl_border_create(HWND hwnd, BOOL is_enable, COLORREF rgb_frame)
{
 CTL_BORDER_FRAME *res = cmalloc(sizeof(CTL_BORDER_FRAME));

 res -> is_enable = is_enable;
 res -> rgb_frame = rgb_frame;

 SetWindowSubclass(hwnd, subcl_callback, SUBCL_ID, (DWORD_PTR)res);
 return res;
}

/* destroy subclass object
*/
void ctl_border_destroy(CTL_BORDER_FRAME *cbf, HWND hwnd)
{
 if(NULL != cbf)
 {
  RemoveWindowSubclass(hwnd, subcl_callback, SUBCL_ID);
  free(cbf);
  cbf = NULL;
 }
}

/* enable / disable the border
*/
void ctl_border_endis(CTL_BORDER_FRAME *cbf, HWND hwnd, BOOL is_enable, BOOL force_redraw)
{
 if(NULL != cbf)
 {
  BOOL is_change = (cbf -> is_enable != is_enable);

  cbf -> is_enable = is_enable;
  InvalidateRect(hwnd, NULL, ((!is_enable) && is_change) || force_redraw);
 }
}


/* the end...
*/

