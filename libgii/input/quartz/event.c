/* $Id$
******************************************************************************

   Quartz: Input driver

   Copyright (C) 2004 Christoph Egger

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

#include <ggi/internal/gii-dl.h>
#include <ggi/internal/gii_debug.h>

#include "quartz.h"
#include "keysyms.h"


int GII_quartz_seteventmask(gii_input *inp, gii_event_mask evm)
{
	return 0;
}

int GII_quartz_geteventmask(gii_input *inp)
{
	return 0;
}

gii_event_mask GII_quartz_eventpoll(gii_input *inp, void *arg)
{
	gii_event_mask mask = 0;

	EventRef theEvent;
	EventTargetRef theTarget;
	OSStatus theErr;


	/* Get event */
	theTarget = GetEventDispatcherTarget();
	theErr = ReceiveNextEvent(0,0, kEventDurationNoWait, TRUE, &theEvent);
	if (theErr == noErr && theEvent != NULL) {
		SendEventToEventTarget(theEvent, theTarget);
		mask = transEvent2Mask(theEvent);
		ReleaseEvent(theEvent);
	}	/* if */

	return mask;
}	/* GII_quartz_eventpoll */




static int transKeyQuartz2GII(gii_event *ev, uint32 macKeyCode, char macCharCodes, uint32 modifiers)
{
	uint32 symbol;
	uint32 label;
	uint32 button = macCharCodes;

	switch (macKeyCode) {
	case QUARTZ_F1:
		symbol = GIIK_F1;
		label = GIIK_BrightnessDown;
		break;
	case QUARTZ_F2:
		symbol = GIIK_F2;
		label = GIIK_BrightnessUp;
		break;
	case QUARTZ_F3:
		symbol = GIIK_F3;
		label = GIIK_Mute;
		break;
	case QUARTZ_F4:
		symbol = GIIK_F4;
		label = GIIK_VolumeDown;	/* XXX: *Book */
		break;
	case QUARTZ_F5:
		symbol = GIIK_F5;
		label = GIIK_VolumeUp;		/* XXX: *Book */
		break;
	case QUARTZ_F6:
		symbol = label = GIIK_F6;
		break;
	case QUARTZ_F7:
		symbol = GIIK_F7;
		label = GIIK_ModeSwitch;
		break;
	case QUARTZ_F8:
		symbol = label = GIIK_F8;
		break;
	case QUARTZ_F9:
		symbol = label = GIIK_F9;
		break;
	case QUARTZ_F10:
		symbol = label = GIIK_F10;
		break;
	case QUARTZ_F11:
		symbol = label = GIIK_F11;
		break;
	case QUARTZ_F12:
		symbol = label = GIIK_F12;
		break;

	case QUARTZ_0:
		symbol = label = GIIUC_0;
		break;
	case QUARTZ_1:
		symbol = label = GIIUC_1;
		break;
	case QUARTZ_2:
		symbol = label = GIIUC_2;
		break;
	case QUARTZ_3:
		symbol = label = GIIUC_3;
		break;
	case QUARTZ_4:
		symbol = label = GIIUC_4;
		break;
	case QUARTZ_5:
		symbol = label = GIIUC_5;
		break;
	case QUARTZ_6:
		symbol = label = GIIUC_6;
		break;
	case QUARTZ_7:
		symbol = label = GIIUC_7;
		break;
	case QUARTZ_8:
		symbol = label = GIIUC_8;
		break;
	case QUARTZ_9:
		symbol = label = GIIUC_9;
		break;

#if 0
	case QUARTZ_a:
		symbol = GIIUC_a;
		label = GIIUC_A;
		break;
	case QUARTZ_b:
		symbol = GIIUC_b;
		label = GIIUC_B;
		break;
	case QUARTZ_c:
		symbol = GIIUC_c;
		label = GIIUC_C;
		break;
	case QUARTZ_d:
		symbol = GIIUC_d;
		label = GIIUC_D;
		break;
	case QUARTZ_e:
		symbol = GIIUC_e;
		label = GIIUC_E;
		break;
	case QUARTZ_f:
		symbol = GIIUC_f;
		label = GIIUC_F;
		break;
	case QUARTZ_g:
		symbol = GIIUC_g;
		label = GIIUC_G;
		break;
	case QUARTZ_h:
		symbol = GIIUC_h;
		label = GIIUC_H;
		break;
	case QUARTZ_i:
		symbol = GIIUC_i;
		label = GIIUC_I;
		break;
	case QUARTZ_j:
		symbol = GIIUC_j;
		label = GIIUC_J;
		break;
	case QUARTZ_k:
		symbol = GIIUC_k;
		label = GIIUC_K;
		break;
	case QUARTZ_l:
		symbol = GIIUC_l;
		label = GIIUC_L;
		break;
	case QUARTZ_m:
		symbol = GIIUC_m;
		label = GIIUC_M;
		break;
	case QUARTZ_n:
		symbol = GIIUC_n;
		label = GIIUC_N;
		break;
	case QUARTZ_o:
		symbol = GIIUC_o;
		label = GIIUC_O;
		break;
	case QUARTZ_p:
		symbol = GIIUC_p;
		label = GIIUC_P;
		break;
	case QUARTZ_q:
		symbol = GIIUC_q;
		label = GIIUC_Q;
		break;
	case QUARTZ_r:
		symbol = GIIUC_r;
		label = GIIUC_R;
		break;
	case QUARTZ_s:
		symbol = GIIUC_s;
		label = GIIUC_S;
		break;
	case QUARTZ_t:
		symbol = GIIUC_t;
		label = GIIUC_T;
		break;
	case QUARTZ_u:
		symbol = GIIUC_u;
		label = GIIUC_U;
		break;
	case QUARTZ_v:
		symbol = GIIUC_v;
		label = GIIUC_V;
		break;
	case QUARTZ_w:
		symbol = GIIUC_w;
		label = GIIUC_W;
		break;
	case QUARTZ_x:
		symbol = GIIUC_x;
		label = GIIUC_X;
		break;
	case QUARTZ_y:
		symbol = GIIUC_y;
		label = GIIUC_Y;
		break;
	case QUARTZ_z:
		symbol = GIIUC_z;
		label = GIIUC_Z;
		break;
#endif

	case QUARTZ_EQUALS:
		symbol = GIIUC_Equal;
		label = GIIUC_0;	/* XXX: german layout */
		break;
	case QUARTZ_LEFTBRACKET:
		symbol = GIIUC_BracketLeft;
		label = GIIUC_8;	/* XXX: german layout */
		break;
	case QUARTZ_RIGHTBRACKET:
		symbol = GIIUC_BracketRight;
		label = GIIUC_9;	/* XXX: german layout */
		break;
	case QUARTZ_MINUS:
		symbol = label = GIIUC_Minus;
		if (modifiers & GII_MOD_SHIFT) symbol = GIIUC_Underscore;
		break;
	case QUARTZ_KP_DIVIDE:
		symbol = label = GIIK_PSlash;
		break;
	case QUARTZ_KP_ENTER:
		symbol = label = GIIK_PEnter;
		break;
	case QUARTZ_KP_EQUALS:
		symbol = label = GIIK_PEqual;
		break;
	case QUARTZ_KP_MINUS:
		symbol = label = GIIK_PMinus;
		break;
	case QUARTZ_KP_MULTIPLY:
		symbol = label = GIIK_PAsterisk;
		break;
	case QUARTZ_KP_PERIOD:
		fprintf(stderr, "Pressed QUATRZ_KP_PERIOD key!\n");
		symbol = GIIUC_PeriodCentered;
		label = GIIK_P5;
		break;
	case QUARTZ_KP_PLUS:
		symbol = label = GIIK_PMinus;
		break;
	case QUARTZ_KP0:
		symbol = label = GIIK_P0;
		break;
	case QUARTZ_KP1:
		symbol = label = GIIK_P1;
		break;
	case QUARTZ_KP2:
		symbol = label = GIIK_P2;
		break;
	case QUARTZ_KP3:
		symbol = label = GIIK_P3;
		break;
	case QUARTZ_KP4:
		symbol = label = GIIK_P4;
		break;
	case QUARTZ_KP5:
		symbol = label = GIIK_P5;
		break;
	case QUARTZ_KP6:
		symbol = label = GIIK_P6;
		break;
	case QUARTZ_KP7:
		symbol = label = GIIK_P7;
		break;
	case QUARTZ_KP8:
		symbol = label = GIIK_P8;
		break;
	case QUARTZ_KP9:
		symbol = label = GIIK_P9;
		break;

	case QUARTZ_CAPSLOCK:
		symbol = label = GIIK_CapsLock;
		break;
	case QUARTZ_NUMLOCK:
		symbol = label = GIIK_NumLock;
		break;
	case QUARTZ_PAUSE:
		symbol = label = GIIK_Pause;
		break;
	case QUARTZ_POWER:
		symbol = label = GIIK_Power;
		break;

	case QUARTZ_PRINT:
		symbol = label = GIIK_PrintScreen;
		break;
	case QUARTZ_SCROLLOCK:
		symbol = label = GIIK_ScrollLock;
		break;

	case QUARTZ_BACKQUOTE:
		symbol = GIIUC_Circumflex;
		label = GIIUC_Apostrophe;
		break;
	case QUARTZ_BACKSLASH:
		symbol = label = GIIUC_BackSlash;
		break;
	case QUARTZ_COMMA:
		symbol = label = GIIUC_Comma;
		break;
	case QUARTZ_DELETE:
		symbol = label = GIIK_Delete;
		break;
	case QUARTZ_INSERT:
		symbol = label = GIIK_Insert;
		break;
	case QUARTZ_SEMICOLON:
		symbol = label = GIIUC_Semicolon;
		break;
	case QUARTZ_SLASH:
		symbol = GIIUC_Slash;
		label = GIIUC_7;	/* XXX: german layout */
		break;
	case QUARTZ_PERIOD:
		symbol = GIIUC_Period;
		break;
	case QUARTZ_QUOTE:
		symbol = label = GIIUC_Apostrophe;
		break;
	case QUARTZ_RETURN:
		symbol = label = GIIK_Enter;
		break;

	case QUARTZ_ESCAPE:
		symbol = label = GIIUC_Escape;
		break;
	case QUARTZ_BACKSPACE:
		symbol = label = GIIUC_BackSpace;
		break;
	case QUARTZ_SPACE:
		symbol = label = GIIUC_Space;
		break;
	case QUARTZ_TAB:
		symbol = label = GIIUC_Tab;
		break;

	case QUARTZ_LSHIFT:
#if 0
	case QUARTZ_RSHIFT:
#endif
		symbol = label = GIIK_Shift;
		break;

	case QUARTZ_LCTRL:
#if 0
	case QUARTZ_RCTRL:
#endif
		symbol = label = GIIK_Ctrl;
		break;

	case QUARTZ_LALT:
#if 0
	case QUARTZ_RALT:
#endif
		symbol = label = GIIK_Alt;
		break;

	case QUARTZ_LMETA:
#if 0
	case QUARTZ_RMETA:
#endif
		symbol = label = GIIK_Meta;
		break;

	case QUARTZ_HOME:
		symbol = GIIK_Home;
		label = GIIK_Left;	/* XXX: *Book */
		break;
	case QUARTZ_PAGEUP:
		symbol = GIIK_PageUp;
		label = GIIK_Up;	/* XXX: *Book */
		break;
	case QUARTZ_END:
		symbol = GIIK_End;
		label = GIIK_Right;	/* XXX: *Book */
		break;
	case QUARTZ_PAGEDOWN:
		symbol = GIIK_PageDown;
		label = GIIK_Down;	/* XXX: *Book */
		break;
	case QUARTZ_LEFT:
		symbol = label = GIIK_Left;
		break;
	case QUARTZ_DOWN:
		symbol = label = GIIK_Down;
		break;
	case QUARTZ_RIGHT:
		symbol = label = GIIK_Right;
		break;
	case QUARTZ_UP:
		symbol = label = GIIK_Up;
		break;

	case QUARTZ_NOTEBOOK_ENTER:
		symbol = label = GIIK_Enter;
		break;
	case QUARTZ_NOTEBOOK_LEFT:
		symbol = label = GIIK_Left;
		break;
	case QUARTZ_NOTEBOOK_RIGHT:
		symbol = label = GIIK_Right;
		break;
	case QUARTZ_NOTEBOOK_DOWN:
		symbol = label = GIIK_Down;
		break;
	case QUARTZ_NOTEBOOK_UP:
		symbol = label = GIIK_Up;
		break;

	default:
		fprintf(stderr, "macKeyCode = %X, macCharCodes = %c\n",
			macKeyCode, macCharCodes);
		symbol = macCharCodes;
		label = macKeyCode;
		break;
	}	/* switch */


	ev->key.sym = symbol;
	ev->key.label = label;
	ev->key.button = button;

	return 0;
}	/* transKeyQuartz2GII */




OSStatus DefaultWindowEventHandler(EventHandlerCallRef nextHandler,
			EventRef event, void *userData)
{
	OSStatus result = noErr;
	uint32 eventClass = GetEventClass(event);
	uint32 eventKind = GetEventKind(event);

	result = CallNextEventHandler(nextHandler, event);

	switch (eventClass) {
	case kEventClassWindow:
		switch (eventKind) {
		case kEventWindowClosed:
			do {
				WindowRef window;

				DPRINT("Received kEventClassWindow::kEventWindowClosed\n");

				GetEventParameter(event, kEventParamDirectObject, typeWindowRef,
					NULL, sizeof(WindowRef), NULL, &window);

			} while (0);
			break;

		default:
			DPRINT("Received unknown event kind of kEventClassWindow: %i\n",
				eventKind);
			result = eventNotHandledErr;
			break;
		}	/* switch */
		break;

	default:
		DPRINT("Received unknown event class: %i\n",
			eventClass);
		result = eventNotHandledErr;
		break;
	}	/* switch */

	return result;
}	/* DefaultWindowEventHandler */


OSStatus DefaultApplicationEventHandler(EventHandlerCallRef nextHandler,
			EventRef event, void *userData)
{
	OSStatus result = noErr;
	uint32 eventClass = GetEventClass(event);
	uint32 eventKind = GetEventKind(event);
	gii_input *inp = (gii_input *)userData;
	quartz_priv *priv = QUARTZ_PRIV(inp);
	gii_event ev;

	result = CallNextEventHandler(nextHandler, event);

	switch (eventClass) {
	case kEventClassMouse:
		switch (eventKind) {
		case kEventMouseDown:
			do {
				EventMouseButton button;

				DPRINT("Received kEventClassMouse::kEventMouseDown\n");

				GetEventParameter(event, kEventParamMouseButton, typeMouseButton,
						0, sizeof(EventMouseButton), 0, &button);

				DPRINT("Pressed mouse button: %i\n", button);

				_giiEventBlank(&ev, sizeof(gii_pbutton_event));
				ev.any.size = sizeof(gii_pbutton_event);
				ev.any.type = evPtrButtonPress;
				ev.any.origin = priv->origin[QZ_DEV_MOUSE];
				ev.pbutton.button = button;

				_giiEvQueueAdd(inp, &ev);
			} while (0);
			break;

		case kEventMouseUp:
			do {
				EventMouseButton button;

				DPRINT("Received kEventClassMouse::kEventMouseUp\n");

				GetEventParameter(event, kEventParamMouseButton, typeMouseButton,
						0, sizeof(EventMouseButton), 0, &button);

				DPRINT("Released mouse button: %i\n", button);

				_giiEventBlank(&ev, sizeof(gii_pbutton_event));
				ev.any.size = sizeof(gii_pbutton_event);
				ev.any.type = evPtrButtonRelease;
				ev.any.origin = priv->origin[QZ_DEV_MOUSE];
				ev.pbutton.button = button;

				_giiEvQueueAdd(inp, &ev);
			} while (0);
			break;

		case kEventMouseMoved:
			do {
				HIPoint mouse_delta;
				HIPoint mouse_pos;

				DPRINT("Received kEventClassMouse::kEventMouseMoved\n");

				GetEventParameter(event, kEventParamMouseLocation, typeQDPoint,
						0, sizeof(HIPoint), 0, &mouse_pos);
				GetEventParameter(event, kEventParamMouseDelta, typeHIPoint,
						0, sizeof(HIPoint), 0, &mouse_delta);

				DPRINT("Mouse position: %f,%f\n", mouse_pos.x, mouse_pos.y);
				DPRINT("Mouse delta: %f,%f\n", mouse_delta.x, mouse_delta.y);

				_giiEventBlank(&ev, sizeof(gii_pmove_event));
				ev.any.size = sizeof(gii_pmove_event);
				ev.any.type = evPtrRelative;
				ev.any.origin = priv->origin[QZ_DEV_MOUSE];
				ev.pmove.x = (int)mouse_delta.x;
				ev.pmove.y = (int)mouse_delta.y;

				_giiEvQueueAdd(inp, &ev);
			} while (0);
			break;

		case kEventMouseEntered:
			DPRINT("Received kEventClassMouse::kEventMouseEntered\n");
			break;

		case kEventMouseExited:
			DPRINT("Received kEventClassMouse::kEventMouseExited\n");
			break;

		case kEventMouseWheelMoved:
			do {
				int wheel;
				EventMouseWheelAxis wheel_axis;

				DPRINT("Received kEventClassMouse::kEventMouseWheelMoved\n");

				GetEventParameter(event, kEventParamMouseWheelDelta,
						typeSInt32, 0, sizeof(int), 0, &wheel);
				GetEventParameter(event, kEventParamMouseWheelAxis,
						kEventParamTabletPointRec, 0,
						sizeof(EventMouseWheelAxis), 0, &wheel_axis);

				DPRINT("Wheel moved: %i\n", wheel);

				_giiEventBlank(&ev, sizeof(gii_pmove_event));
				ev.any.size = sizeof(gii_pmove_event);
				ev.any.type = evPtrRelative;
				ev.any.origin = priv->origin[QZ_DEV_MOUSE];
				ev.pmove.wheel = wheel;

				_giiEvQueueAdd(inp, &ev);
			} while (0);
			break;

		default:
			DPRINT("Received unknown event kind of kEventClassMouse: %i\n",
				eventKind);
			result = eventNotHandledErr;
			return result;
		}
		break;

	case kEventClassKeyboard:
		do {
			char macCharCodes;
			uint32 macKeyCode;
			uint32 macKeyModifiers;

			GetEventParameter(event, kEventParamKeyMacCharCodes, typeChar,
					NULL, sizeof(macCharCodes), NULL, &macCharCodes);
			GetEventParameter(event, kEventParamKeyCode, typeUInt32, NULL,
					sizeof(macKeyCode), NULL, &macKeyCode);
			GetEventParameter(event, kEventParamKeyModifiers, typeUInt32,
					NULL, sizeof(macKeyModifiers), NULL, &macKeyModifiers);

			_giiEventBlank(&ev, sizeof(gii_key_event));
			ev.any.size = sizeof(gii_key_event);
			ev.any.origin = priv->origin[QZ_DEV_KEY];
			ev.key.modifiers = priv->modifiers;

			switch (eventKind) {
			case kEventRawKeyDown:
				DPRINT("Received kEventClassKeyboard::kEventRawKeyDown\n");

				ev.any.type = evKeyPress;
				transKeyQuartz2GII(&ev, macKeyCode, macCharCodes, priv->modifiers);

				_giiEvQueueAdd(inp, &ev);
				break;

			case kEventRawKeyUp:
				DPRINT("Received kEventClassKeyboard::kEventRawKeyUp\n");

				ev.any.type = evKeyRelease;
				transKeyQuartz2GII(&ev, macKeyCode, macCharCodes, priv->modifiers);

				_giiEvQueueAdd(inp, &ev);
				break;

			case kEventRawKeyRepeat:
				DPRINT("Received kEventClassKeyboard::kEventRawKeyRepeat\n");

				ev.any.type = evKeyRepeat;
				transKeyQuartz2GII(&ev, macKeyCode, macCharCodes, priv->modifiers);

				_giiEvQueueAdd(inp, &ev);
				break;

			case kEventRawKeyModifiersChanged:
				DPRINT("Received kEventClassKeyboard::kEventRawKeyModifiersChanged\n");
				fprintf(stderr, "Received kEventClassKeyboard::kEventRawKeyModifiersChanged\n");

				if (macKeyModifiers & kEventKeyModifierNumLockBit) {
					priv->modifiers |= GII_MOD_NUM;
				} else {
					priv->modifiers |= ~GII_MOD_NUM;
				}
#if 0
				if (macKeyModifiers & kEventKeyModifierFnBit) {
					priv->modifiers |= GII_MOD_FN;
				} else {
					priv->modifiers |= ~GII_MOD_FN;
				}
#endif
				if (macKeyModifiers & cmdKeyBit) {
					priv->modifiers |= GII_MOD_META;
				} else {
					priv->modifiers |= ~GII_MOD_META;
				}
				if ((macKeyModifiers & shiftKeyBit)
				  || (macKeyModifiers & rightShiftKeyBit))
				{
					priv->modifiers |= GII_MOD_SHIFT;
				} else {
					priv->modifiers |= ~GII_MOD_SHIFT;
				}
				if (macKeyModifiers & alphaLockBit) {
					priv->modifiers |= GII_MOD_CAPS;
				} else {
					priv->modifiers |= ~GII_MOD_CAPS;
				}
				if ((macKeyModifiers & optionKeyBit)
				  || (macKeyModifiers & rightOptionKeyBit))
				{
					priv->modifiers |= GII_MOD_ALT;
				} else {
					priv->modifiers |= ~GII_MOD_ALT;
				}
				if ((macKeyModifiers & controlKeyBit)
				  || (macKeyModifiers & rightControlKeyBit))
				{
					priv->modifiers |= GII_MOD_CTRL;
				} else {
					priv->modifiers |= ~GII_MOD_CTRL;
				}
				break;

			default:
				DPRINT("Received unknown event kind of kEventClassKeyboard: %i\n",
					eventKind);
				result = eventNotHandledErr;
				return result;
			}
		} while(0);
		break;

	default:
		DPRINT("Received unknown event class: %i\n",
			eventClass);
		result = eventNotHandledErr;
		break;
	}

//	_giiEvQueueAdd(inp, &ev);
	return result;
}	/* DefaultApplicationEventHandler */

