/* $Id$
*****************************************************************************

   LibGGI DirectX target - Internal functions

   Copyright (C) 1999 John Fortin	[fortinj@ibm.net]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <ggi/internal/ggi-dl.h>
#include "ddinit.h"


LPDIRECTDRAW lpdd = NULL;
LPDIRECTDRAW4 lpdd4 = NULL;
LPDIRECTDRAWSURFACE4 lppdds4 = NULL;
LPDIRECTDRAWSURFACE4 lpbdds4 = NULL;
DDSURFACEDESC2 pddsd;
DDSURFACEDESC2 bddsd;
DDPIXELFORMAT ddpf;
HWND hWnd;
HANDLE hSem;
HANDLE hThreadID;
char *lpSurfaceAdd;
static int Active;

int CreatePrimary(void);
int CreateBackup(void);
int GetDesc(directx_priv *priv);
void ReleaseAllObjects(void);

long FAR PASCAL
WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT ps;
	HDC hdc;
	DDMBS DDMessage;
	DDCMS ddcms;

	switch (message) {
	case WM_ACTIVATEAPP:
		/* Pause if minimized or not the top window */
		return 0;

	case WM_KILLFOCUS:
		Active = -1;
		return 0;

	case WM_SETFOCUS:
		if (Active == 0) {	/* Don't make active first time through */
			return 0;
		}
		Active = 1;
		return 0;

	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		if (Active == 1) {
			redraw();
		}
		EndPaint(hWnd, &ps);
		return 0;

	case WM_DESTROY:
		/* Clean up and close the app */
		ReleaseAllObjects();
		PostQuitMessage(0);
		return 0;

	case WM_DDMESSAGEBOX:
		DDMessage = *(LPDDMBS) lParam;
		MessageBox(DDMessage.hWnd, DDMessage.text, DDMessage.caption, DDMessage.type);
		return 0;

	case WM_DDCHANGEMODE:
		ddcms = *(LPDDCMS) lParam;
		ReleaseAllObjects();
		IDirectDraw_SetCooperativeLevel(lpdd4, hWnd, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN);
		IDirectDraw2_SetDisplayMode(lpdd4, ddcms.width, ddcms.height, ddcms.BPP, 0, 0);
		CreatePrimary();
		CreateBackup();
		return 0;


	case WM_KEYDOWN:
		/* Handle any non-accelerated key commands */
		switch (wParam) {
		case VK_ESCAPE:
		case VK_F12:
			PostMessage(hWnd, WM_CLOSE, 0, 0);
			return 0;
		}
		break;

/*        case WM_SETCURSOR: */
/*          Turn off the cursor since this is a full-screen app */
/*          SetCursor(NULL); */
/*          return TRUE; */
	}

	return DefWindowProc(hWnd, message, wParam, lParam);
}

void ReleaseAllObjects(void)
{
	if (lpbdds4 != NULL) {
		IDirectDraw_Release(lpbdds4);
		lpbdds4 = NULL;
	}
	if (lppdds4 != NULL) {
		IDirectDraw_Release(lppdds4);
		lppdds4 = NULL;
	}
}

int CreatePrimary(void)
{

	memset(&pddsd, 0, sizeof(pddsd));
	pddsd.dwSize = sizeof(pddsd);
	pddsd.dwFlags = DDSD_CAPS;
	pddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
	IDirectDraw_CreateSurface(lpdd4, &pddsd, &lppdds4, NULL);
	pddsd.dwSize = sizeof(pddsd);
	return IDirectDrawSurface_GetSurfaceDesc(lppdds4, &pddsd);
}

int GetDesc(directx_priv *priv)
{
	pddsd.dwSize = sizeof(pddsd);

	IDirectDrawSurface_GetSurfaceDesc(lppdds4, &pddsd);

	priv->hWnd = hWnd;
	priv->pitch = pddsd.lPitch;
	priv->maxX = pddsd.dwWidth;
	priv->maxY = pddsd.dwHeight;
	priv->ColorDepth = pddsd.ddpfPixelFormat.dwRGBBitCount;
	priv->BPP = priv->ColorDepth / 8;

	return 0;
}

int CreateBackup(void)
{

	memset(&bddsd, 0, sizeof(bddsd));
	bddsd.dwSize = sizeof(bddsd);
	bddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
	bddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	bddsd.dwWidth = pddsd.dwWidth;
	bddsd.dwHeight = pddsd.dwHeight;

	return IDirectDraw_CreateSurface(lpdd4, &bddsd, &lpbdds4, NULL);
}

HANDLE
DDInit(directx_priv *priv)
{
	DWORD ThreadID;

	hSem = CreateSemaphore(NULL, 0, 1, NULL);
	hThreadID = CreateThread(NULL, 0, DDInitThread, (LPVOID) priv, 0,
				 &ThreadID);
	if (hThreadID) {
		WaitForSingleObject(hSem, INFINITE);
	}
	return hThreadID;
}

DWORD WINAPI
DDInitThread(LPVOID lpParm)
{
	WNDCLASS wc;
	MSG msg;
	HINSTANCE hInstance;
#if 0
	HRESULT rc;
	directx_priv *priv = (LPGRAPHOBJ) lpParm;

	priv = calloc(1, sizeof(GRAPHOBJ));
	lpParm = (LPVOID) priv;
#endif

	Active = 0;
	hInstance = GetModuleHandle(NULL);

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = WindowProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE("DirectX.ico"));
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH) GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = NAME;
	wc.lpszClassName = NAME;
	RegisterClass(&wc);

	/* Create a window */
	hWnd = CreateWindowEx(WS_EX_TOPMOST,
			      NAME,
			      TITLE,
			      WS_POPUP,
			      0,
			      0,
			      GetSystemMetrics(SM_CXSCREEN),
			      GetSystemMetrics(SM_CYSCREEN),
			      NULL,
			      NULL,
			      hInstance,
			      NULL);
	if (!hWnd)
		return FALSE;

	ShowWindow(hWnd, SW_SHOWNORMAL);
	UpdateWindow(hWnd);
	SetFocus(hWnd);

	DirectDrawCreate(NULL, &lpdd, NULL);
	IDirectDraw_QueryInterface(lpdd, &IID_IDirectDraw4, (LPVOID *) & lpdd4);

	ReleaseSemaphore(hSem, 1, NULL);

	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return msg.wParam;
}

char locked = 0;

char *DDLock(void)
{
	if (!locked) {
		IDirectDrawSurface_Lock(lpbdds4, NULL, &bddsd,
					DDLOCK_WRITEONLY, NULL);
		locked = 1;
	}
	return (char *) bddsd.lpSurface;
}

HRESULT DDUnlock(void)
{
	if (locked) {
		IDirectDrawSurface_Unlock(lpbdds4, NULL);
		locked = 0;
	}
	return 0;
}

HRESULT redraw(void)
{
	SetForegroundWindow(hWnd);
	IDirectDrawSurface_Restore(lppdds4);
	IDirectDrawSurface_BltFast(lppdds4,
				   0, 0,	    /* Upper left xy of destination */
				   lpbdds4, NULL, DDBLTFAST_WAIT);
	return 0;
}

int DXChangeMode(directx_priv *priv, DWORD width, DWORD height, DWORD BPP)
{
	DDCMS ddcms;
	char message[100];
	int rc;

	ddcms.width = width;
	ddcms.height = height;
	ddcms.BPP = BPP;


	rc = DDChangeMode(priv, &ddcms);
	if (rc) {
		sprintf(message, "ChangeMode failed with rc= %d\n",
			rc & 0xffff);
		DDMessageBox(hWnd, message, "INFO");
	} else {
		GetDesc(priv);
	}

	return rc;
}

HRESULT DDChangeMode(directx_priv *priv, DDCMS * ddcms)
{
	return SendMessage(hWnd, WM_DDCHANGEMODE, 0, (LPARAM) ddcms);
}


int DXGetPixel(directx_priv *priv, int x, int y, ggi_pixel *pix)
{
	char *MemAdd;

	MemAdd = DDLock();
	if (priv->BPP == 1)
		*pix = MemAdd[y * priv->pitch + x];
	if (priv->BPP == 2)
		*pix = *(uint16 *)(MemAdd + y * priv->pitch + x * priv->BPP);
	DDUnlock();

	return 0;
}


int DDPutPixel(directx_priv *priv, int x, int y, ggi_pixel pix)
{
	RECT rect;
	uint8 *MemAdd;

	MemAdd = DDLock();
	if (priv->BPP == 1) {
		MemAdd[y * priv->pitch + x] = pix;
	}
	if (priv->BPP == 2) {
		*(short *) (MemAdd + y * priv->pitch + x * priv->BPP) = pix;
	}
	DDUnlock();

	IDirectDraw4_RestoreAllSurfaces(lpdd4);

	rect.top = y;
	rect.left = x;
	rect.bottom = y + 1;
	rect.right = x + 1;

	IDirectDrawSurface_BltFast(lppdds4,
				   x, y,  /* Upper left xy of destination */
				   lpbdds4, &rect,
				   DDBLTFAST_WAIT);

	return 0;
}

int DDDrawLine(directx_priv *priv, int x0, int y0, int x1, int y1,
	       ggi_pixel pix)
{
	int temp, dx, dy, d, incre, incrne;
	short x, y;
	uint8 *surface;

	surface = DDLock();

	if (x0 < 0)
		x0 = 0;
	if (y0 < 0)
		y0 = 0;
	if (x1 < 0)
		x1 = 0;
	if (y1 < 0)
		y1 = 0;
	if (x0 > priv->maxX)
		x0 = priv->maxX;
	if (x1 > priv->maxX)
		x1 = priv->maxX;
	if (y0 > priv->maxY)
		y0 = priv->maxY;
	if (y1 > priv->maxY)
		y1 = priv->maxY;

	if (y0 > y1) {
		temp = x1;
		x1 = x0;
		x0 = temp;
		temp = y1;
		y1 = y0;
		y0 = temp;
	}
	/*If line is actually just a pixel */
	if ((x0 == x1) && (y0 == y1)) {
		DDPutPixel(priv, x0, y0, pix);
	}
	/*Horizontal Line 1 */
	else if ((x0 < x1) && (y0 == y1)) {
		for (x = x0; x < x1; x++)
			DDPutPixel(priv, x, y0, pix);
	}
	/*Horizontal Line 2 */
	else if ((x0 > x1) && (y0 == y1)) {
		for (x = x1; x < x0; x++)
			DDPutPixel(priv, x, y0, pix);
	}
	/*Vertical line drawn from top to bottom */
	else if ((x0 == x1) && (y0 < y1)) {
		x = x0;
		for (y = y0; y <= y1; y++)
			DDPutPixel(priv, x, y, pix);
	}
	/*Vertical line drawn from bottom to top */
	else if ((x0 == x1) && (y0 > y1)) {
		x = x0;
		for (y = y0; y >= y1; y--)
			DDPutPixel(priv, x, y, pix);
	}
	/*Diagonal Line.  Upper Left to Lower Right */
	else if (x0 < x1) {
		x = x0;
		y = y0;
		DDPutPixel(priv, x, y, pix);
		dx = x1 - x0;
		dy = y1 - y0;
		if (dy == dx) {
			while (x < x1) {
				x++;
				y++;
				DDPutPixel(priv, x, y, pix);
			}
		} else if (dy < dx) {
			d = 2 * dy - dx;
			incre = 2 * dy;
			incrne = 2 * (dy - dx);
			while (x < x1) {
				if (d <= 0) {
					d += incre;
					x++;
				} else {
					d += incrne;
					x++;
					y++;
				}
				DDPutPixel(priv, x, y, pix);
			}
		} else {
			d = 2 * dx - dy;
			incre = 2 * dx;
			incrne = 2 * (dx - dy);
			while (y < y1) {
				if (d <= 0) {
					d += incre;
					y++;
				} else {
					d += incrne;
					x++;
					y++;
				}
				DDPutPixel(priv, x, y, pix);
			}
		}
	}
	/*Diagonal Line.  Right to Left */
	else if (x0 > x1) {
		x = x0;
		y = y0;
		DDPutPixel(priv, x, y, pix);
		dx = x0 - x1;
		dy = y1 - y0;
		if (dy == dx) {
			while (x > x1) {
				x--;
				y++;
				DDPutPixel(priv, x, y, pix);
			}
		} else if (dy < dx) {
			d = 2 * dy - dx;
			incre = 2 * dy;
			incrne = 2 * (dy - dx);
			while (x > x1) {
				if (d <= 0) {
					d += incre;
					x--;
				} else {
					d += incrne;
					x--;
					y++;
				}
				DDPutPixel(priv, x, y, pix);
			}
		} else {
			d = 2 * dx - dy;
			incre = 2 * dx;
			incrne = 2 * (dx - dy);
			while (y < y1) {
				if (d <= 0) {
					d += incre;
					y++;
				} else {
					d += incrne;
					x--;
					y++;
				}
				DDPutPixel(priv, x, y, pix);
			}
		}

	}
	DDUnlock();

	return 0;
}

DDMBS MessageData;

HRESULT DDMessageBox(HWND hWnd, LPCTSTR text, LPCTSTR caption)
{

	MessageData.hWnd = hWnd;
	MessageData.text = text;
	MessageData.caption = caption;
	MessageData.type = MB_OK;
	SendMessage(hWnd, WM_DDMESSAGEBOX, 0, (LPARAM) & MessageData);
	return 0;
}
