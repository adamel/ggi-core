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


static const EventTypeSpec defaultWindowEvents[] = {
	{ kEventClassWindow, kEventWindowClosed },
};


static const EventTypeSpec defaultApplicationEvents[] = {
	{ kEventClassMouse, kEventMouseDown },
	{ kEventClassMouse, kEventMouseUp },
	{ kEventClassMouse, kEventMouseMoved },
	{ kEventClassMouse, kEventMouseEntered },
	{ kEventClassMouse, kEventMouseExited },
	{ kEventClassMouse, kEventMouseWheelMoved },

	{ kEventClassKeyboard, kEventRawKeyDown },
	{ kEventClassKeyboard, kEventRawKeyUp },
	{ kEventClassKeyboard, kEventRawKeyRepeat },
	{ kEventClassKeyboard, kEventRawKeyModifiersChanged },
};

#define NUM_EVENTS(ev)	(sizeof(ev) / sizeof(EventTypeSpec))


int QuartzInit(quartz_priv *priv)
{
	LIB_ASSERT(priv != NULL, "invalid argument");


	return GGI_OK;
}


int QuartzFinishLaunch(gii_input *inp)
{
	quartz_priv *priv = QUARTZ_PRIV(inp);

	LIB_ASSERT(priv != NULL, "invalid argument");

	if (priv->theWindow != NULL) {
		return QuartzInitEventHandler(inp);
	}

	return GGI_OK;
}


int QuartzExit(quartz_priv *priv)
{
	LIB_ASSERT(priv != NULL, "invalid argument");

	return GGI_OK;
}


int QuartzUninitEventHandler(gii_input *inp)
{
	quartz_priv *priv = QUARTZ_PRIV(inp);
	OSStatus err;

	LIB_ASSERT(priv != NULL, "invalid argument");
	LIB_ASSERT(priv->theWindow != NULL, "invalid window reference");

	if (priv->windowHandler != NULL) {
		err = RemoveEventHandler(priv->windowHandler);
		LIB_ASSERT(err == noErr,
			"Could not uninstall the window handler.\n");
		priv->windowHandler = NULL;
	}
	if (priv->applicationHandler != NULL) {
		err = RemoveEventHandler(priv->applicationHandler);
		LIB_ASSERT(err == noErr,
			"Could not uninstall the application handler.\n");
		priv->applicationHandler = NULL;
	}

	return GGI_OK;
}

int QuartzInitEventHandler(gii_input *inp)
{
	quartz_priv *priv = QUARTZ_PRIV(inp);
	OSStatus err;

	LIB_ASSERT(priv != NULL, "invalid argument");
	LIB_ASSERT(priv->theWindow != NULL, "invalid window reference");

	err = InstallWindowEventHandler(priv->theWindow, NewEventHandlerUPP(DefaultWindowEventHandler),
			NUM_EVENTS(defaultWindowEvents), defaultWindowEvents, (void *)inp,
			&priv->windowHandler);
	LIB_ASSERT(err == noErr, "an error occured during window handler installation.\n");

	err = InstallApplicationEventHandler(NewEventHandlerUPP(DefaultApplicationEventHandler),
			NUM_EVENTS(defaultApplicationEvents), defaultApplicationEvents, (void *)inp,
			&priv->applicationHandler);
	LIB_ASSERT(err == noErr, "an error occured during application handler installation.\n");

	return GGI_OK;
}	/* QuartzInitEventHandler */


gii_event_mask transEvent2Mask(const EventRef theEvent)
{
	gii_event_mask mask = 0;
	EventRecord event;

	ConvertEventRefToEventRecord(theEvent, &event);

	switch (event.what) {
	case nullEvent:
		mask = emNothing;
		break;

	case mouseDown:
		mask = emPtrButtonPress;
		break;

	case mouseUp:
		mask = emPtrButtonRelease;
		break;

	case keyDown:
		mask = emKeyPress;
		break;

	case keyUp:
		mask = emKeyRelease;
		break;

	case autoKey:
		mask = emKeyRepeat;
		break;

	case updateEvt:
#if 0
		mask = emExpose;
#endif
		break;

	case mouseMovedMessage:
		mask = emPtrRelative;
		break;

	case diskEvt:
	case activateEvt:
	case osEvt:
	case kHighLevelEvent:
		break;

	default:
		break;
	}	/* switch */

	return mask;
}	/* transEvent2Mask */


#if 0
/* convert GII event masks to Quartz/Carbon event masks
 */
EventMask convertMaskGII2Quartz(gii_event_mask giievmask)
{
	switch (giievmask) {
	case emNothing:
		return 0;

	case emCommand:
	case emInformation:
		return 0;	/* FIXME */

	case emExpose:
		return updateMask;

	case emKeyPress:
		return keyDownMask;
	case emKeyRelease:
		return keyUpMask;
	case emKeyRepeat:
		return autoKeyMask;
	case emKey:
		return keyDownMask | keyUpMask | autoKeyMask;

	case emPtrRelative:
	case emPtrAbsolute:
		return 0;	/* FIXME */
	case emPtrButtonPress:
		return mDownMask;
	case emPtrButtonRelease:
		return mUpMask;
	case emPtrMove:
		return 0;	/* FIXME */
	case emPtrButton:
		return mDownMask | mUpMask;
	case emPointer:
		return 0 | mDownMask | mUpMask;	/* FIXME */

	case emValRelative:
	case emValAbsolute:
	case emValuator:
		return 0;	/* FIXME */

	case emZero:
		return 0;

	case emAll:
		return everyEvent;
	}

	return 0;
}



/* convert Quartz/Carbon event masks to GII event masks
 */
gii_event_mask convertMaskQuartz2GII(EventMask mask)
{
	switch (mask) {
	case mDownMask:
		return emPtrButtonPress;
	case mUpMask:
		return emPtrButtonRelease;

	case keyDownMask:
		return emKeyPress;
	case keyUpMask:
		return emKeyRelease;
	case autoKeyMask:
		return emKeyRepeat;

	case updateMask:
		return emExpose;

	case diskMask:
	case activMask:
	case highLevelEventMask:
	case osMask:
		return 0; /* FIXME */
	case everyEvent:
		return emAll;
	default:
		return 0;
	}
}




static gii_event convertMouseButtonQuartz2GII(const EventRecord *theEvent)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_pbutton_event));
	ev.any.size = sizeof(gii_pbutton_event);
	ev.pbutton.button = theEvent->modifiers & btnStateBit;

	switch (theEvent->what) {
	case mouseDown:
		ev.any.type = evPtrButtonPress;
		break;

	case mouseUp:
		ev.any.type = evPtrButtonRelease;
		break;

	default:
		DPRINT("invalid mouse button event: %i\n",
			(int)theEvent->what);
		break;
	}	/* switch */

	return ev;
}	/* convertMouseButtonQuartz2GII */


#define MOUSEMOVED_MASK	(0xF << 24)
#define MOUSEMOVED_X_MASK	0xF
#define MOUSEMOVED_Y_MASK	0xF

static gii_event convertMouseMoveQuartz2GII(const EventRecord *theEvent)
{
	gii_event ev;
	uint32 mouseMoved = theEvent->message & MOUSEMOVED_MASK;

	_giiEventBlank(&ev, sizeof(gii_pmove_event));
	ev.any.size = sizeof(gii_pmove_event);
	ev.any.type = evPtrRelative;

	switch (theEvent->what) {
	case mouseMovedMessage:
		ev.pmove.x = mouseMoved & MOUSEMOVED_X_MASK;
		ev.pmove.y = mouseMoved & MOUSEMOVED_Y_MASK;
		break;

	default:
		DPRINT("invalid mouse move event: %i\n",
			(int)theEvent->what);
		break;
	}

	return ev;
}	/* convertMouseMoveQuartz2GII */



static gii_event convertKeyQuartz2GII(const EventRecord *theEvent)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_key_event));
	ev.any.size = sizeof(gii_key_event);

	if ((theEvent->modifiers & shiftKeyBit)
	  || (theEvent->modifiers & rightShiftKeyBit))
	{
		ev.key.modifiers |= GII_MOD_SHIFT;
	}
	if ((theEvent->modifiers & controlKeyBit)
	  || (theEvent->modifiers & rightControlKeyBit))
	{
		ev.key.modifiers |= GII_MOD_CTRL;
	}
	if ((theEvent->modifiers & optionKeyBit)
	  || (theEvent->modifiers & rightOptionKeyBit))
	{
		ev.key.modifiers |= GII_MOD_ALT;
	}
	if (theEvent->modifiers & cmdKeyBit) {
		ev.key.modifiers |= GII_MOD_META;
	}
	if (theEvent->modifiers & alphaLockBit) {
		ev.key.modifiers |= GII_MOD_CAPS;
	}


	switch (theEvent->what) {
	case keyDown:
		ev.any.type = evKeyPress;		
		break;

	case keyUp:
		ev.any.type = evKeyRelease;
		break;

	case autoKey:
		ev.any.type = evKeyRepeat;
		break;

	default:
		DPRINT("invalid key event: %i\n",
			(int)theEvent->what);
		break;
	}

	return ev;
}	/* convertKeyQuartz2GII */


static gii_event convertExposeQuartz2GII(const EventRecord *theEvent)
{
	gii_event ev;
	WindowRef window = NULL;

	_giiEventBlank(&ev, sizeof(gii_expose_event));
	ev.any.size = sizeof(gii_expose_event);
	ev.any.type = evExpose;

	switch (theEvent->what) {
	case updateEvt:
		window = (WindowRef)(theEvent->message);

		ev.expose.x = ev.expose.y = 0;
		ev.expose.w = ev.expose.h = 0;
#if 0
		ev.expose.w = window->w;
		ev.expose.h = window->h;
#endif
		break;

	default:
		DPRINT("invalid key event: %i\n",
			(int)theEvent->what);
		break;
	}	/* switch */

	return ev;
}	/* convertExposeQuartz2GII */


gii_event convertEventQuartz2GII(const EventRecord *theEvent)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_event));

	switch (theEvent->what) {
	case nullEvent:
		return ev;

	case mouseDown:
	case mouseUp:
		return convertMouseButtonQuartz2GII(theEvent);

	case mouseMovedMessage:
		return convertMouseMoveQuartz2GII(theEvent);

	case keyDown:
	case keyUp:
	case autoKey:
		return convertKeyQuartz2GII(theEvent);

	case updateEvt:
		return convertExposeQuartz2GII(theEvent);

	case diskEvt:
	case activateEvt:
	case osEvt:
		return ev;

	case kHighLevelEvent:
		return ev;

#if 0	/* These are duplicate case values of mouseDown */
	case suspendResumeMessage:
	case resumeFlag:
	case convertClipboardFlag:
		return ev;
#endif

	default:
		return ev;
	}

}
#endif
