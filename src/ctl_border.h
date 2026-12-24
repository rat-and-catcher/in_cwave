/*
 *      CWAVE (RWAVE==WAV) input plugin / quad modulator for WinAmp (XMPlay) player
 *
 *      ctl_border.h -- border around control(s) -- definitions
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

#if !defined(_ctl_border_h_)
#define _ctl_border_h_

#include "compatibility/compat_gcc.h"

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>

#include "compatibility/compat_win32_gcc.h"

#include "cmalloc.h"

#if defined(__cplusplus)
extern "C" {
#endif

// the border draw subclass context
typedef struct tagCTL_BORDER_FRAME
{
 BOOL is_enable;                    // does we need to draw
 COLORREF rgb_frame;                // color of frame
} CTL_BORDER_FRAME;

/* ctl_border API::
 * ---------- -----
 */
/* create subclass object
*/
CTL_BORDER_FRAME *ctl_border_create(HWND hwnd, BOOL is_enable, COLORREF rgb_frame);
/* destroy subclass object
*/
void ctl_border_destroy(CTL_BORDER_FRAME *cbf, HWND hwnd);
/* enable / disable the border
*/
void ctl_border_endis(CTL_BORDER_FRAME *cbf, HWND hwnd, BOOL is_enable, BOOL force_redraw);


#if defined(__cplusplus)
}
#endif

#endif                  // def _ctl_border_h_

/* the end...
*/

