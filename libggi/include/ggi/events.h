/* $Id$
***************************************************************************

   LibGGI event definitions

   Copyright (C) 1995-1997	Steffen Seeger	[seeger@ggi.project.org]
   Copyright (C) 1998		Andrew Apted	[andrew@ggi-project.org]
  
   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.
 
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.
 
   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

***************************************************************************
*/

#ifndef _GGI_EVENTS_H
#define	_GGI_EVENTS_H

#include <errno.h>

#ifdef __MINGW32__
#include <windows.h>
#include <Windows32/Sockets.h>
#else
#include <sys/time.h>
#endif /* __MINGW32__ */

#include <ggi/types.h>
#include <ggi/keyboard.h>

typedef enum ggi_input_type
{
	GGI_IC_NULL = 0,

	GGI_IC_KEYBOARD = 0,		/* character input devices	*/
		GGI_IT_KEYBOARD,	/* a simple keyboard		*/
		GGI_IT_VOICE,		/* voice recognition 		*/

	GGI_IC_2DPOINTER = 0x10000000,	/* simple 2D pointing devices	*/
		GGI_IT_MOUSE,		/* all kinds of mice		*/
		GGI_IT_TRACKBALL,	/* a mouse on it's back ;-)	*/
		GGI_IT_DIGITIZER,	/* digitizer boards with pen	*/
		GGI_IT_LIGHTPEN,	/* are there any left?		*/
		GGI_IT_JOYSTICK,	/* the thing used for gaming	*/

	GGI_IC_3DPOINTER = 0x20000000,	/* 3D pointing devices	 	*/
		GGI_IT_3DMOUSE,

	GGI_IC_CONTROLLER = 0x30000000,	/* any other stuff		*/
		GGI_IT_DATAGLOVE,
		GGI_IT_VR_HEAD,

	GGI_IC_KEYPAD			/* character input but no kbd	*/

} ggi_input_type;

#define	GGI_IC_MASK	0xF0000000	/* avoid ANSI warning -- core	*/

typedef enum ggi_event_type {

	evNothing = 0,	/* event is not valid. (must be zero)	*/

	evCommand,	/* report command/do action		*/
	evInformation,	/* notification of new information	*/

	evExpose,	/* exposure event			*/	
	/* empty slot */

	evKeyPress=5,	/* key has been pressed			*/
	evKeyRelease,	/* key has been released		*/
	evKeyRepeat,	/* automatically repeated keypress	*/
	evKeyState,	/* resynchronize keys state		*/

	evPtrRelative,	/* pointer movements reported relative	*/
	evPtrAbsolute,	/* pointer movements reported absolute	*/
	evPtrButtonPress,	/* pointer button pressed	*/
	evPtrButtonRelease,	/* pointer button released	*/
	evPtrState,	/* resynchronize pointer state		*/

	evValRelative,	/* valuator change (reported relative)	*/
	evValAbsolute,	/* valuator change (reported absolute)	*/
	evValState,	/* resynchronize valuator state		*/

	evLast		/* must be less than 33			*/

}  ggi_event_type;

#define	EVMASK(x)	em ## x = (1 << ev ## x)
typedef enum ggi_event_mask {

	EVMASK(Nothing),

	EVMASK(Command),
	EVMASK(Information),
	EVMASK(Expose),

	EVMASK(KeyPress),
	EVMASK(KeyRelease),
	EVMASK(KeyRepeat),
	EVMASK(KeyState),
	emKey		= emKeyPress | emKeyRelease | emKeyRepeat,
	emKeyboard	= emKey | emKeyState,

	EVMASK(PtrRelative),
	EVMASK(PtrAbsolute),
	EVMASK(PtrButtonPress),
	EVMASK(PtrButtonRelease),
	EVMASK(PtrState),
	emPtrMove	= emPtrRelative | emPtrAbsolute,
	emPtrButton	= emPtrButtonPress | emPtrButtonRelease,
	emPointer	= emPtrMove | emPtrButton | emPtrState,

	EVMASK(ValRelative),
	EVMASK(ValAbsolute),
	EVMASK(ValState),
	emValuator	= emValRelative | emValAbsolute | emValState,

	emZero  = 0,
	emAll	= ((1 << evLast) - 1) & ~emNothing

} ggi_event_mask;
#undef EVMASK


/*	Symbolic names for the keyboard LEDs. A keyboard driver should just
**	set the ones that are possible and ignore the rest.
*/
#define	KBD_LED_SCROLLOCK	0
#define	KBD_LED_NUMLOCK		1
#define	KBD_LED_CAPSLOCK	2

/*	We allow for up to eight modifier keys, the names below have no
**	meaning at all, but it is recommended to map them according to
**	their names. They are unlikely to be extended, just because
**	you normally have only ten fingers.
*/
typedef enum ggi_modifier_keys {

	mkShift,	mkCtrl,		mkAlt,		mkAltGr,
	mkShiftL,	mkShiftR,	mkCtrlL,	mkCtrlR

} ggi_modifier_keys;

#define	MAX_NR_KEYMAPS		256
#define	MAX_NR_USER_KEYMAPS	MAX_NR_KEYMAPS


#define EV_ORIGIN_NONE		0x00000000	/* Anonymous */
#define EV_ORIGIN(stackid)	(stackid)	/* Otherwise, it's a stackid */
				
#define EV_TARGET_NONE		0x00000000	/* Ignore this event */
#define EV_TARGET_ISSPECIAL	0x80000000
#define EV_TARGET_ISVT		0x80020000	/* Sent to a VT/Head combo 
						** Low byte is VT, next to low
						** byte is head 
						*/
	/* Specific VT */
#define EV_VT_SPECIAL			0x80
#define EV_TARGET_VT(head,vt)		(EV_TARGET_ISVT | (((head)&0x7F)<<8) \
							| ((vt) & 0x7F))	
	/* Get the VT */
#define EV_TARGET_GET_VT(targ)		((targ)&0xFF)
	/* Get the Head */
#define EV_TARGET_GET_HEAD(targ)	(((targ)&0xFF00)>>8)

	/* All VTs on all heads */
#define EV_VT_ALL			0x81
#define EV_TARGET_VT_ALL		(EV_TARGET_ISVT|0x81)
	/* Current VT on target head */
#define EV_VT_HEAD_CURRENT		0x82
#define EV_TARGET_VT_HEAD_CURRENT(hdid)	(EV_TARGET_ISVT|(((hdid)&0xFF)<<8)|0x82)
	/* Current VTs on all heads */
#define EV_VT_ALL_CURRENT		0x83
#define EV_TARGET_VT_ALL_CURRENT	(EV_TARGET_ISVT|0x83)
	/* All VTs on target head */
#define EV_VT_HEAD_ALL			0x84
#define EV_TARGET_VT_HEAD_ALL(hdid)	(EV_TARGET_ISVT|(((hdid)&0xFF)<<8)|0x84)


#define	COMMON_DATA  \
	uint8	size;		/* size of event in bytes	*/\
	uint8	type;		/* type of this event		*/\
	uint32	origin;		/* Origin stack/device		*/\
	uint32	target;		/* Target VT/head/stack		*/\
	struct timeval	time	/* timestamp			*/

#define	MODIFIER_DATA  \
	uint16	effect;		/* current modifiers in effect	*/\
	uint16	normal;		/* normal modifiers		*/\
	uint16	locked;		/* locked modifiers		*/\
	uint16	sticky		/* sticky modifiers		*/


/*	this information is reported with all events. Use the <any> field
**	in a ggi_event structure to access these fields.
*/ 
typedef struct ggi_any_event {

	COMMON_DATA;

} ggi_any_event;

/*	These are used internally either to the application or the
**	kernel. The recipient must not store references to the data.
**	If the data information is needed afterwards, copy it!
*/
typedef struct ggi_cmd_nodata_event {

	COMMON_DATA;

	uint32	code;		/* command/request code		*/
} ggi_cmd_nodata_event;

#define GGI_CMD_DATA_MAX  (255-sizeof(ggi_cmd_nodata_event))

/*	These are used internally either to the application or the
 *	kernel. The same event is used for both Command and Information
 *	events. The recipient must not store references to the data. If
 *	the data information is needed afterwards, copy it!
 */
typedef struct ggi_cmd_event {

	COMMON_DATA;

	uint32	code;			/* command/request code */
	char	data[GGI_CMD_DATA_MAX];	/* command related data */ 

} ggi_cmd_event;

/*	Exposure events give rectangles that need to be refreshed.
**	The null rectangle (0,0,0,0) means redraw all.
*/
typedef struct ggi_expose_event {

	COMMON_DATA;

	uint32	x,y;
	uint32	h,w;

} ggi_expose_event;


/*	key events should be used to report events obtained from keys and
**	other switches. 
*/
typedef struct ggi_key_event {

	COMMON_DATA;
	MODIFIER_DATA;		/* current state of modfiers	*/

	uint32	sym;		/* meaning of key (action)	*/
	uint32  label;		/* label on key			*/
	uint32	code;		/* Target dependent,
				   don't use in applications	*/
} ggi_key_event;

/*	This is used to report change of pointer position. 
**	Depending on the event type, the values are either absolute
**	or relative.
*/
typedef struct ggi_pmove_event {

	COMMON_DATA;
	MODIFIER_DATA;		/* current state of modfiers	*/

	sint32	x, y;		/* absolute/relative position	*/
	sint32  z, wheel;

} ggi_pmove_event;

/*	Button events are sent to report a change in pointer button
**	state.  Depending on the event type, the button is either being
**	pressed or released.
*/
typedef struct ggi_pbutton_event {

	COMMON_DATA;
	MODIFIER_DATA;		/* current state of modfiers	*/

	uint32	button;		/* button(s) that caused event	*/
	uint32  state;		/* Previous button state	*/
} ggi_pbutton_event;

/*	valuator events report a change of up to 32 of the
**	input device valuators. Only a range of 32 valuators beginning
**	from first can be reported with one event. For performance reasons,
**	only changed values are reported in value[] thus you can't use
**	(num-first) as index to get info for valuator (num).
*/
typedef struct ggi_val_event {

	COMMON_DATA;

	uint32	first;		/* first valuator reported	*/
	uint32	changed;	/* modifiers reported		*/
	sint32	value[32];	/* absolute/relative values	*/

} ggi_val_event;

typedef union ggi_event {

	uint8			size;		/* size of this event	*/

	ggi_any_event		any;		/* access COMMON_DATA	*/
	ggi_cmd_event		cmd;		/* command/information	*/
	ggi_expose_event	expose;		/* exposure event	*/
	ggi_val_event		val;		/* valuator change	*/
	ggi_key_event		key;		/* key press/release	*/
	ggi_pmove_event		pmove;		/* pointer move		*/
	ggi_pbutton_event	pbutton;	/* pointer buttons	*/

} ggi_event;

#define EV_TIMESTAMP(ev)  { gettimeofday(& (ev)->any.time, NULL); }

#endif	/* #ifdef _GGI_EVENTS_H */
