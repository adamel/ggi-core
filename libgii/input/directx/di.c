/* $Id$
******************************************************************************

   DirectX inputlib

   Copyright (C) 1999-2000 John Fortin		[fortinj@ibm.net]
   Copyright (C) 2000      Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2004      Peter Ekberg		[peda@lysator.liu.se]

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

#include "config.h"
#include <dxinput.h>


HRESULT
_gii_dx_InitDirectInput(gii_di_priv *priv, HWND hWnd, HINSTANCE hInstance)
{
	HRESULT hr;
	DIPROPDWORD dipdw_k;
	DIPROPDWORD dipdw_m;

	hr = DirectInputCreate(hInstance, 0x0300, &priv->pDI, NULL);
	if (FAILED(hr))	return hr;

	hr = priv->pDI->lpVtbl->CreateDevice(priv->pDI, &GUID_SysKeyboard,
					     &priv->pKeyboard, NULL);
	if (FAILED(hr))	return hr;

	hr = IDirectInputDevice_SetDataFormat(priv->pKeyboard,
					      &c_dfDIKeyboard);
	if (FAILED(hr))	return hr;

	hr = IDirectInputDevice_SetCooperativeLevel(priv->pKeyboard, hWnd,
				  DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (FAILED(hr))	return hr;

	dipdw_k.diph.dwSize = sizeof(DIPROPDWORD);
	dipdw_k.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	dipdw_k.diph.dwObj = 0;
	dipdw_k.diph.dwHow = DIPH_DEVICE;
	dipdw_k.dwData = GII_DX_BUFFER_SIZE;

	hr = IDirectInputDevice_SetProperty(priv->pKeyboard, DIPROP_BUFFERSIZE,
					    &dipdw_k.diph);

	hr = priv->pDI->lpVtbl->CreateDevice(priv->pDI, &GUID_SysMouse,
					     &priv->pMouse, NULL);
	if (FAILED(hr)) {
		return hr;
	}
	hr = IDirectInputDevice_SetDataFormat(priv->pMouse, &c_dfDIMouse);
	if (FAILED(hr)) {
		return hr;
	}
	hr = IDirectInputDevice_SetCooperativeLevel(priv->pMouse, hWnd,
				  DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (FAILED(hr)) {
		return hr;
	}
	dipdw_m.diph.dwSize = sizeof(DIPROPDWORD);
	dipdw_m.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	dipdw_m.diph.dwObj = 0;
	dipdw_m.diph.dwHow = DIPH_DEVICE;
	dipdw_m.dwData = GII_DX_BUFFER_SIZE;

	hr = IDirectInputDevice_SetProperty(priv->pMouse, DIPROP_BUFFERSIZE,
					    &dipdw_m.diph);

	if (FAILED(hr)) {
		return hr;
	}

	return S_OK;
}


HRESULT
_gii_dx_SetAcquire(gii_di_priv *priv)
{
	if (NULL == priv->pKeyboard) return S_FALSE;

	IDirectInputDevice_Acquire(priv->pKeyboard);
	IDirectInputDevice_Acquire(priv->pMouse);

	return S_OK;
}


HRESULT
_gii_dx_GetKBInput(gii_di_priv *priv, DWORD *dwElements, char *kb_buff)
{
	DWORD i, hr;
	DIDEVICEOBJECTDATA didod[GII_DX_BUFFER_SIZE];

	if (NULL == priv->pKeyboard) {
		*dwElements = 0;
		return S_OK;
	}

	do {
		short state;
		*dwElements = GII_DX_BUFFER_SIZE;
		hr = IDirectInputDevice_GetDeviceData(priv->pKeyboard,
				sizeof(DIDEVICEOBJECTDATA),
				didod, dwElements, 0);
		if(hr == DI_OK)
			break;

		*dwElements = 0;

		hr = IDirectInputDevice_Acquire(priv->pKeyboard);
		if(FAILED(hr))
			return hr;
		if(hr != DI_OK)
			/* was already acquired, don't retry */
			return hr;

		/* Keyboard was not acquired previously. */
		priv->di_modifiers = 0;
		priv->modifiers = 0;

		state = GetKeyState(VK_CAPITAL);
		if(state & 1)
			priv->modifiers |= GII_MOD_CAPS;
		if(state & 0x80)
			/* Toggle the modifier so that the state will be
			 * correct when the keypress is received that is
			 * generated for keys pressed down at the time the
			 * keyboard is acquired.
			 */
			priv->modifiers ^= GII_MOD_CAPS;

		for(i=0; i<255; ++i) {
			if(priv->symlabel[i][0] == GIIK_NIL)
				/* Not recorded down, ignore */
				continue;

			/* fake key release */
			kb_buff[2 * *dwElements] = i;
			kb_buff[2 * (*dwElements)++ + 1] = 'U';
		}
		/* GetDeviceData returns strange stuff if
		 * called immediately, return and wait for next
		 * poll.
		 */
		return DI_OK;
	} while (hr != DI_OK);

	for (i = 0; i < *dwElements; i++) {
		kb_buff[2 * i] = didod[i].dwOfs;
		kb_buff[2 * i + 1]
			= (didod[i].dwData & 0x80) ? 'D' : 'U';
	}

	return S_OK;
}


HRESULT
_gii_dx_GetPtrInput(gii_di_priv *priv, DWORD *dwElements, DWORD *ptr_buff)
{
	DWORD i, hr;
	DIDEVICEOBJECTDATA didod[GII_DX_BUFFER_SIZE];
	int start = 0;
	DIMOUSESTATE dims;

	if (NULL == priv->pMouse) {
		*dwElements = 0;
		return DI_OK;
	}
	
	do {
		*dwElements = GII_DX_BUFFER_SIZE;
		hr = IDirectInputDevice_GetDeviceData(priv->pMouse,
					sizeof(DIDEVICEOBJECTDATA),
					didod, dwElements, 0);
		if(SUCCEEDED(hr))
			break;

		/* Failed, assume no elements returned */
		*dwElements = 0;

		hr = IDirectInputDevice_Acquire(priv->pMouse);
		if(FAILED(hr))
			return hr;
		if(hr != DI_OK)
			/* was already acquired, don't retry */
			return hr;
	} while(hr != DI_OK);

	for (i = 0; i < *dwElements; i++) {
		int btn;
		ptr_buff[2 * (start + i)] = didod[i].dwOfs;
		ptr_buff[2 * (start + i) + 1] = didod[i].dwData;
		if(didod[i].dwOfs <
		   ((char *)dims.rgbButtons - (char *)&dims))
			continue;
	   	/* button, handle double events */
		btn = didod[i].dwOfs-((char *)dims.rgbButtons-(char *)&dims);
		if(priv->ptrbtn[btn] == didod[i].dwData) {
			if(didod[i].dwData) {
				/* btn down *again*, fake up first */
				ptr_buff[2*(start+i)+1] = 0;
				ptr_buff[2*(++start+i)] = didod[i].dwOfs;
				ptr_buff[2*(start+i)+1] = didod[i].dwData;
			}
			else
				/* btn up *again*, ignore */
				--start;
			/*fprintf(stderr, "double-");*/
		}
		priv->ptrbtn[btn] = didod[i].dwData;
		/*fprintf(stderr, "btn %d=%d\n",
			btn, didod[i].dwData);
		fflush(stderr);*/
	}
	*dwElements += start;

	return hr;
}


HRESULT
_gii_dx_FreeDirectInput(gii_di_priv *priv)
{
	if (NULL != priv->pKeyboard) {
		IDirectInputDevice_Unacquire(priv->pKeyboard);
		IDirectInputDevice_Release(priv->pKeyboard);
		priv->pKeyboard = NULL;
	}
	if (NULL != priv->pMouse) {
		IDirectInputDevice_Unacquire(priv->pMouse);
		IDirectInputDevice_Release(priv->pMouse);
		priv->pMouse = NULL;
	}
	if (NULL != priv->pDI) {
		IDirectInput2_Release(priv->pDI);
		priv->pDI = NULL;
	}

	return 0;
}


typedef struct DDMessageBoxStruct
{
	HWND hWnd;
	LPCTSTR text;
	LPCTSTR caption;
	UINT type;
} DDMBS, *LPDDMBS;


HRESULT
_gii_dx_DDMessageBox(HWND hWnd, LPCTSTR text, LPCTSTR caption)
{
	DDMBS MessageData;

	MessageData.hWnd = hWnd;
	MessageData.text = text;
	MessageData.caption = caption;
	MessageData.type = MB_OK;
	SendMessage(hWnd, WM_DDMESSAGEBOX, 0, (LPARAM) & MessageData);

	return 0;
}
