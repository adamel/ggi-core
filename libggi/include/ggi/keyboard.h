/* $Id$
***************************************************************************

   LibGGI keyboard definitions

   Copyright (C) 1998	Andrew Apted	[andrew@ggi-project.org]
  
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

#ifndef _GGI_KEYBOARD_H
#define _GGI_KEYBOARD_H

#define GGI_KEY(typ,val)	(((typ) << 8) | (val))
#define GGI_KTYP(x)		((x) >> 8)
#define GGI_KVAL(x)		((x) & 0xff)
#define GGI_UNICODE(x)		((x) < 0xE000 || (x) >= 0xF900)

/* types */

#define GGI_KT_LATIN1	0x00
#define GGI_KT_FN	0xf1
#define GGI_KT_SPEC	0xf2
#define GGI_KT_PAD	0xf3
#define GGI_KT_DEAD	0xf4
#define GGI_KT_CONS	0xf5
#define GGI_KT_CUR	0xf6
#define GGI_KT_SHIFT	0xf7
#define GGI_KT_META	0xf8
/* We can't add more types here if we wan't to keep within the unicode
   "application private zone", so we start at 0xe0 for the rest of the
   types. */
#define GGI_KT_ASCII	0xe0

/* modifiers */

#define GGI_KM_SHIFT	0
#define GGI_KM_ALTR	1
#define GGI_KM_CTRL	2
#define GGI_KM_ALTL	3
#define GGI_KM_SHIFTL	4
#define GGI_KM_SHIFTR	5
#define GGI_KM_CTRLL	6
#define GGI_KM_CTRLR	7

#define GGI_KM_SUPERL	0x0f
#define GGI_KM_SUPERR	0x0e
#define GGI_KM_HYPERL	0x0d
#define GGI_KM_HYPERR	0x0c

#define GGI_KM_MASK	0x0f
#define GGI_KM_STICKY	0x10	/* additive */
#define GGI_KM_LOCKED	0x20	/* additive */

/* function keys */

#define GGI_KEY_F1		GGI_KEY(GGI_KT_FN, 0)
#define GGI_KEY_F2		GGI_KEY(GGI_KT_FN, 1)
#define GGI_KEY_F3		GGI_KEY(GGI_KT_FN, 2)
#define GGI_KEY_F4		GGI_KEY(GGI_KT_FN, 3)
#define GGI_KEY_F5		GGI_KEY(GGI_KT_FN, 4)
#define GGI_KEY_F6		GGI_KEY(GGI_KT_FN, 5)
#define GGI_KEY_F7		GGI_KEY(GGI_KT_FN, 6)
#define GGI_KEY_F8		GGI_KEY(GGI_KT_FN, 7)
#define GGI_KEY_F9		GGI_KEY(GGI_KT_FN, 8)
#define GGI_KEY_F10		GGI_KEY(GGI_KT_FN, 9)
#define GGI_KEY_F11		GGI_KEY(GGI_KT_FN, 10)
#define GGI_KEY_F12		GGI_KEY(GGI_KT_FN, 11)
#define GGI_KEY_F13		GGI_KEY(GGI_KT_FN, 12)
#define GGI_KEY_F14		GGI_KEY(GGI_KT_FN, 13)
#define GGI_KEY_F15		GGI_KEY(GGI_KT_FN, 14)
#define GGI_KEY_F16		GGI_KEY(GGI_KT_FN, 15)
#define GGI_KEY_F17		GGI_KEY(GGI_KT_FN, 16)
#define GGI_KEY_F18		GGI_KEY(GGI_KT_FN, 17)
#define GGI_KEY_F19		GGI_KEY(GGI_KT_FN, 18)
#define GGI_KEY_F20		GGI_KEY(GGI_KT_FN, 19)

#define GGI_KEY_FIND		GGI_KEY(GGI_KT_FN, 20)
#define GGI_KEY_INSERT		GGI_KEY(GGI_KT_FN, 21)
#define GGI_KEY_REMOVE		GGI_KV_Delete
#define GGI_KEY_SELECT		GGI_KEY(GGI_KT_FN, 23)
#define GGI_KEY_PRIOR		GGI_KEY(GGI_KT_FN, 24)
#define GGI_KEY_PGUP		GGI_KEY_PRIOR
#define GGI_KEY_NEXT		GGI_KEY(GGI_KT_FN, 25)
#define GGI_KEY_PGDN		GGI_KEY_NEXT
#define GGI_KEY_MACRO	 	GGI_KEY(GGI_KT_FN, 26)
#define GGI_KEY_HELP		GGI_KEY(GGI_KT_FN, 27)
#define GGI_KEY_DO		GGI_KEY(GGI_KT_FN, 28)
#define GGI_KEY_PAUSE	 	GGI_KEY(GGI_KT_FN, 29)

#define GGI_KEY_F21		GGI_KEY(GGI_KT_FN, 30)
#define GGI_KEY_F22		GGI_KEY(GGI_KT_FN, 31)
#define GGI_KEY_F23		GGI_KEY(GGI_KT_FN, 32)
#define GGI_KEY_F24		GGI_KEY(GGI_KT_FN, 33)
#define GGI_KEY_F25		GGI_KEY(GGI_KT_FN, 34)
#define GGI_KEY_F26		GGI_KEY(GGI_KT_FN, 35)
#define GGI_KEY_F27		GGI_KEY(GGI_KT_FN, 36)
#define GGI_KEY_F28		GGI_KEY(GGI_KT_FN, 37)
#define GGI_KEY_F29		GGI_KEY(GGI_KT_FN, 38)
#define GGI_KEY_F30		GGI_KEY(GGI_KT_FN, 39)
#define GGI_KEY_F31		GGI_KEY(GGI_KT_FN, 40)
#define GGI_KEY_F32		GGI_KEY(GGI_KT_FN, 41)
#define GGI_KEY_F33		GGI_KEY(GGI_KT_FN, 42)
#define GGI_KEY_F34		GGI_KEY(GGI_KT_FN, 43)
#define GGI_KEY_F35		GGI_KEY(GGI_KT_FN, 44)
#define GGI_KEY_F36		GGI_KEY(GGI_KT_FN, 45)
#define GGI_KEY_F37		GGI_KEY(GGI_KT_FN, 46)
#define GGI_KEY_F38		GGI_KEY(GGI_KT_FN, 47)
#define GGI_KEY_F39		GGI_KEY(GGI_KT_FN, 48)
#define GGI_KEY_F40		GGI_KEY(GGI_KT_FN, 49)
#define GGI_KEY_F41		GGI_KEY(GGI_KT_FN, 50)
#define GGI_KEY_F42		GGI_KEY(GGI_KT_FN, 51)
#define GGI_KEY_F43		GGI_KEY(GGI_KT_FN, 52)
#define GGI_KEY_F44		GGI_KEY(GGI_KT_FN, 53)
#define GGI_KEY_F45		GGI_KEY(GGI_KT_FN, 54)
#define GGI_KEY_F46		GGI_KEY(GGI_KT_FN, 55)
#define GGI_KEY_F47		GGI_KEY(GGI_KT_FN, 56)
#define GGI_KEY_F48		GGI_KEY(GGI_KT_FN, 57)
#define GGI_KEY_F49		GGI_KEY(GGI_KT_FN, 58)
#define GGI_KEY_F50		GGI_KEY(GGI_KT_FN, 59)
#define GGI_KEY_F51		GGI_KEY(GGI_KT_FN, 60)
#define GGI_KEY_F52		GGI_KEY(GGI_KT_FN, 61)
#define GGI_KEY_F53		GGI_KEY(GGI_KT_FN, 62)
#define GGI_KEY_F54		GGI_KEY(GGI_KT_FN, 63)
#define GGI_KEY_F55		GGI_KEY(GGI_KT_FN, 64)
#define GGI_KEY_F56		GGI_KEY(GGI_KT_FN, 65)
#define GGI_KEY_F57		GGI_KEY(GGI_KT_FN, 66)
#define GGI_KEY_F58		GGI_KEY(GGI_KT_FN, 67)
#define GGI_KEY_F59		GGI_KEY(GGI_KT_FN, 68)
#define GGI_KEY_F60		GGI_KEY(GGI_KT_FN, 69)
#define GGI_KEY_F61		GGI_KEY(GGI_KT_FN, 70)
#define GGI_KEY_F62		GGI_KEY(GGI_KT_FN, 71)
#define GGI_KEY_F63		GGI_KEY(GGI_KT_FN, 72)
#define GGI_KEY_F64		GGI_KEY(GGI_KT_FN, 73)

#define GGI_KEY_UNDO		GGI_KEY(GGI_KT_FN, 255)
#define GGI_KEY_REDO		GGI_KEY(GGI_KT_FN, 254)
#define GGI_KEY_MENU		GGI_KEY(GGI_KT_FN, 253)
#define GGI_KEY_CANCEL		GGI_KEY(GGI_KT_FN, 252)
#define GGI_KEY_PRINTSCREEN	GGI_KEY(GGI_KT_FN, 251)
#define GGI_KEY_EXECUTE		GGI_KEY(GGI_KT_FN, 250)
#define GGI_KEY_HOME		GGI_KEY(GGI_KT_FN, 249)
#define GGI_KEY_END		GGI_KEY(GGI_KT_FN, 248)
#define GGI_KEY_BEGIN		GGI_KEY(GGI_KT_FN, 247)
#define GGI_KEY_CLEAR		GGI_KEY(GGI_KT_FN, 246)

/* special keys */

#define GGI_KEY_VOID		GGI_KEY(GGI_KT_SPEC, 0)
#define GGI_KEY_ENTER		GGI_KV_Return
#define GGI_KEY_SH_REGS		GGI_KEY(GGI_KT_SPEC, 2)
#define GGI_KEY_SH_MEM		GGI_KEY(GGI_KT_SPEC, 3)
#define GGI_KEY_SH_STAT		GGI_KEY(GGI_KT_SPEC, 4)
#define GGI_KEY_BREAK		GGI_KEY(GGI_KT_SPEC, 5)
#define GGI_KEY_CONS		GGI_KEY(GGI_KT_SPEC, 6)
#define GGI_KEY_LASTCONSOLE	GGI_KEY_CONS
#define GGI_KEY_CAPS		GGI_KEY_CAPSLOCK
#define GGI_KEY_NUM		GGI_KEY(GGI_KT_SPEC, 8)
#define GGI_KEY_HOLD		GGI_KEY(GGI_KT_SPEC, 9)
#define GGI_KEY_SCROLLFORW	GGI_KEY(GGI_KT_SPEC, 10)
#define GGI_KEY_SCROLLBACK	GGI_KEY(GGI_KT_SPEC, 11)
#define GGI_KEY_BOOT		GGI_KEY(GGI_KT_SPEC, 12)
#define GGI_KEY_CAPSON		GGI_KEY(GGI_KT_SPEC, 13)
#define GGI_KEY_COMPOSE		GGI_KEY(GGI_KT_SPEC, 14)
#define GGI_KEY_SAK		GGI_KEY(GGI_KT_SPEC, 15)
#define GGI_KEY_DECRCONSOLE	GGI_KEY(GGI_KT_SPEC, 16)
#define GGI_KEY_INCRCONSOLE	GGI_KEY(GGI_KT_SPEC, 17)
#define GGI_KEY_SPAWNCONSOLE	GGI_KEY(GGI_KT_SPEC, 18)
#define GGI_KEY_BARENUMLOCK	GGI_KEY(GGI_KT_SPEC, 19)
#define GGI_KEY_TEXTSCREEN	GGI_KEY(GGI_KT_SPEC, 20)
#define GGI_KEY_GRAPHSCREEN	GGI_KEY(GGI_KT_SPEC, 21)
#define GGI_KEY_TOGGLESCREEN	GGI_KEY(GGI_KT_SPEC, 22)

#define GGI_KEY_SCROLLLOCK	GGI_KEY_HOLD
#define GGI_KEY_SYSREQ		GGI_KEY(GGI_KT_SPEC, 254)
#define GGI_KEY_MODESWITCH	GGI_KEY(GGI_KT_SPEC, 253)

/* keys on the numeric keypad */

#define GGI_KEY_P0		GGI_KEY(GGI_KT_PAD, 0)
#define GGI_KEY_P1		GGI_KEY(GGI_KT_PAD, 1)
#define GGI_KEY_P2		GGI_KEY(GGI_KT_PAD, 2)
#define GGI_KEY_P3		GGI_KEY(GGI_KT_PAD, 3)
#define GGI_KEY_P4		GGI_KEY(GGI_KT_PAD, 4)
#define GGI_KEY_P5		GGI_KEY(GGI_KT_PAD, 5)
#define GGI_KEY_P6		GGI_KEY(GGI_KT_PAD, 6)
#define GGI_KEY_P7		GGI_KEY(GGI_KT_PAD, 7)
#define GGI_KEY_P8		GGI_KEY(GGI_KT_PAD, 8)
#define GGI_KEY_P9		GGI_KEY(GGI_KT_PAD, 9)
#define GGI_KEY_PPLUS		GGI_KEY(GGI_KT_PAD, 10)	/* plus */
#define GGI_KEY_PMINUS		GGI_KEY(GGI_KT_PAD, 11)	/* minus */
#define GGI_KEY_PSTAR		GGI_KEY(GGI_KT_PAD, 12)	/* asterisk */
#define GGI_KEY_PSLASH		GGI_KEY(GGI_KT_PAD, 13)	/* slash */
#define GGI_KEY_PENTER		GGI_KEY(GGI_KT_PAD, 14)	/* enter */
#define GGI_KEY_PCOMMA		GGI_KEY(GGI_KT_PAD, 15)	/* comma: kludge... */
#define GGI_KEY_PDOT		GGI_KEY(GGI_KT_PAD, 16)	/* period: kludge... */
#define GGI_KEY_PPLUSMINUS	GGI_KEY(GGI_KT_PAD, 17)	/* plus/minus */
#define GGI_KEY_PPARENL		GGI_KEY(GGI_KT_PAD, 18)	/* left parenthesis */
#define GGI_KEY_PPARENR		GGI_KEY(GGI_KT_PAD, 19)	/* right parenthesis */

#define GGI_KEY_PSPACE		GGI_KEY(GGI_KT_PAD, 255)
#define GGI_KEY_PTAB		GGI_KEY(GGI_KT_PAD, 254)
#define GGI_KEY_PF1		GGI_KEY(GGI_KT_PAD, 253)
#define GGI_KEY_PF2		GGI_KEY(GGI_KT_PAD, 252)
#define GGI_KEY_PF3		GGI_KEY(GGI_KT_PAD, 251)
#define GGI_KEY_PF4		GGI_KEY(GGI_KT_PAD, 250)
#define GGI_KEY_PBEGIN		GGI_KEY(GGI_KT_PAD, 249)
#define GGI_KEY_PINSERT		GGI_KEY(GGI_KT_PAD, 248)
#define GGI_KEY_PEQUAL		GGI_KEY(GGI_KT_PAD, 247)
#define GGI_KEY_PSEPARATOR	GGI_KEY(GGI_KT_PAD, 246)

/* dead keys */

#define GGI_KEY_DGRAVE		GGI_KEY(GGI_KT_DEAD, 0)
#define GGI_KEY_DACUTE		GGI_KEY(GGI_KT_DEAD, 1)
#define GGI_KEY_DCIRCM		GGI_KEY(GGI_KT_DEAD, 2)
#define GGI_KEY_DTILDE		GGI_KEY(GGI_KT_DEAD, 3)
#define GGI_KEY_DDIERE		GGI_KEY(GGI_KT_DEAD, 4)
#define GGI_KEY_DCEDIL		GGI_KEY(GGI_KT_DEAD, 5)

/* cursor keys */

#define GGI_KEY_DOWN		GGI_KEY(GGI_KT_CUR, 0)
#define GGI_KEY_LEFT		GGI_KEY(GGI_KT_CUR, 1)
#define GGI_KEY_RIGHT		GGI_KEY(GGI_KT_CUR, 2)
#define GGI_KEY_UP		GGI_KEY(GGI_KT_CUR, 3)

/* modifier keys */

#define GGI_MODKEY(val)		GGI_KEY(GGI_KT_SHIFT, val)

#define GGI_KEY_SHIFT		GGI_MODKEY(GGI_KM_SHIFT)
#define GGI_KEY_CTRL		GGI_MODKEY(GGI_KM_CTRL)
#define GGI_KEY_ALTL		GGI_MODKEY(GGI_KM_ALTL)
#define GGI_KEY_ALTR		GGI_MODKEY(GGI_KM_ALTR)
#define GGI_KEY_SHIFTL		GGI_MODKEY(GGI_KM_SHIFTL)
#define GGI_KEY_SHIFTR		GGI_MODKEY(GGI_KM_SHIFTR)
#define GGI_KEY_CTRLL		GGI_MODKEY(GGI_KM_CTRLL)
#define GGI_KEY_CTRLR		GGI_MODKEY(GGI_KM_CTRLR)
#define GGI_KEY_HYPERL		GGI_MODKEY(GGI_KM_HYPERL)
#define GGI_KEY_HYPERR		GGI_MODKEY(GGI_KM_HYPERR)
#define GGI_KEY_SUPERL		GGI_MODKEY(GGI_KM_SUPERL)
#define GGI_KEY_SUPERR		GGI_MODKEY(GGI_KM_SUPERR)

#define GGI_KEY_STICKY_SHIFT	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_SHIFT)
#define GGI_KEY_STICKY_CTRL	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_CTRL)
#define GGI_KEY_STICKY_ALTL	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_ALTL
#define GGI_KEY_STICKY_ALTR	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_ALTR)
#define GGI_KEY_STICKY_SHIFTL	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_SHIFTL)
#define GGI_KEY_STICKY_SHIFTR	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_SHIFTR)
#define GGI_KEY_STICKY_CTRLL	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_CTRLL)
#define GGI_KEY_STICKY_CTRLR	GGI_MODKEY(GGI_KM_STICKY | GGI_KM_CTRLR)

#define GGI_KEY_LOCKED_SHIFT	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_SHIFT)
#define GGI_KEY_LOCKED_CTRL	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_CTRL)
#define GGI_KEY_LOCKED_ALTL	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_ALTL
#define GGI_KEY_LOCKED_ALTR	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_ALTR)
#define GGI_KEY_LOCKED_SHIFTL	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_SHIFTL)
#define GGI_KEY_LOCKED_SHIFTR	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_SHIFTR)
#define GGI_KEY_LOCKED_CTRLL	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_CTRLL)
#define GGI_KEY_LOCKED_CTRLR	GGI_MODKEY(GGI_KM_LOCKED | GGI_KM_CTRLR)

#define GGI_KEY_CAPSLOCK	GGI_KEY_STICKY_SHIFT
#define GGI_KEY_SHIFTLOCK	GGI_KEY_LOCKED_SHIFT
#define GGI_KEY_NUMLOCK		GGI_KEY_BARENUMLOCK

/* keys for entering raw key-values */

#define GGI_KEY_ASC0		GGI_KEY(GGI_KT_ASCII, 0)
#define GGI_KEY_ASC1		GGI_KEY(GGI_KT_ASCII, 1)
#define GGI_KEY_ASC2		GGI_KEY(GGI_KT_ASCII, 2)
#define GGI_KEY_ASC3		GGI_KEY(GGI_KT_ASCII, 3)
#define GGI_KEY_ASC4		GGI_KEY(GGI_KT_ASCII, 4)
#define GGI_KEY_ASC5		GGI_KEY(GGI_KT_ASCII, 5)
#define GGI_KEY_ASC6		GGI_KEY(GGI_KT_ASCII, 6)
#define GGI_KEY_ASC7		GGI_KEY(GGI_KT_ASCII, 7)
#define GGI_KEY_ASC8		GGI_KEY(GGI_KT_ASCII, 8)
#define GGI_KEY_ASC9		GGI_KEY(GGI_KT_ASCII, 9)

#define GGI_KEY_HEX0		GGI_KEY(GGI_KT_ASCII, 10)
#define GGI_KEY_HEX1		GGI_KEY(GGI_KT_ASCII, 11)
#define GGI_KEY_HEX2		GGI_KEY(GGI_KT_ASCII, 12)
#define GGI_KEY_HEX3		GGI_KEY(GGI_KT_ASCII, 13)
#define GGI_KEY_HEX4		GGI_KEY(GGI_KT_ASCII, 14)
#define GGI_KEY_HEX5		GGI_KEY(GGI_KT_ASCII, 15)
#define GGI_KEY_HEX6		GGI_KEY(GGI_KT_ASCII, 16)
#define GGI_KEY_HEX7		GGI_KEY(GGI_KT_ASCII, 17)
#define GGI_KEY_HEX8		GGI_KEY(GGI_KT_ASCII, 18)
#define GGI_KEY_HEX9		GGI_KEY(GGI_KT_ASCII, 19)
#define GGI_KEY_HEXa		GGI_KEY(GGI_KT_ASCII, 20)
#define GGI_KEY_HEXb		GGI_KEY(GGI_KT_ASCII, 21)
#define GGI_KEY_HEXc		GGI_KEY(GGI_KT_ASCII, 22)
#define GGI_KEY_HEXd		GGI_KEY(GGI_KT_ASCII, 23)
#define GGI_KEY_HEXe		GGI_KEY(GGI_KT_ASCII, 24)
#define GGI_KEY_HEXf		GGI_KEY(GGI_KT_ASCII, 25)

/* miscellaneous */

#define GGI_KEY_NIL   0xffff	/* used to indicate "not mapped yet" */
#define GGI_CODE_NIL  0xff	/* used for pseudo keys (composed ones) */

/* ASCII keys */
#define GGI_KV_BackSpace           0x08
#define GGI_KV_Tab                 0x09
#define GGI_KV_Linefeed            0x0a
#define GGI_KV_Return              0x0d
#define GGI_KV_Escape              0x1b
#define GGI_KV_Delete              0x7f

#define GGI_KV_space               0x020
#define GGI_KV_exclam              0x021
#define GGI_KV_quotedbl            0x022
#define GGI_KV_numbersign          0x023
#define GGI_KV_dollar              0x024
#define GGI_KV_percent             0x025
#define GGI_KV_ampersand           0x026
#define GGI_KV_apostrophe          0x027
#define GGI_KV_parenleft           0x028
#define GGI_KV_parenright          0x029
#define GGI_KV_asterisk            0x02a
#define GGI_KV_plus                0x02b
#define GGI_KV_comma               0x02c
#define GGI_KV_minus               0x02d
#define GGI_KV_period              0x02e
#define GGI_KV_slash               0x02f
#define GGI_KV_0                   0x030
#define GGI_KV_1                   0x031
#define GGI_KV_2                   0x032
#define GGI_KV_3                   0x033
#define GGI_KV_4                   0x034
#define GGI_KV_5                   0x035
#define GGI_KV_6                   0x036
#define GGI_KV_7                   0x037
#define GGI_KV_8                   0x038
#define GGI_KV_9                   0x039
#define GGI_KV_colon               0x03a
#define GGI_KV_semicolon           0x03b
#define GGI_KV_less                0x03c
#define GGI_KV_equal               0x03d
#define GGI_KV_greater             0x03e
#define GGI_KV_question            0x03f
#define GGI_KV_at                  0x040
#define GGI_KV_A                   0x041
#define GGI_KV_B                   0x042
#define GGI_KV_C                   0x043
#define GGI_KV_D                   0x044
#define GGI_KV_E                   0x045
#define GGI_KV_F                   0x046
#define GGI_KV_G                   0x047
#define GGI_KV_H                   0x048
#define GGI_KV_I                   0x049
#define GGI_KV_J                   0x04a
#define GGI_KV_K                   0x04b
#define GGI_KV_L                   0x04c
#define GGI_KV_M                   0x04d
#define GGI_KV_N                   0x04e
#define GGI_KV_O                   0x04f
#define GGI_KV_P                   0x050
#define GGI_KV_Q                   0x051
#define GGI_KV_R                   0x052
#define GGI_KV_S                   0x053
#define GGI_KV_T                   0x054
#define GGI_KV_U                   0x055
#define GGI_KV_V                   0x056
#define GGI_KV_W                   0x057
#define GGI_KV_X                   0x058
#define GGI_KV_Y                   0x059
#define GGI_KV_Z                   0x05a
#define GGI_KV_bracketleft         0x05b
#define GGI_KV_backslash           0x05c
#define GGI_KV_bracketright        0x05d
#define GGI_KV_Kiicircum           0x05e
#define GGI_KV_underscore          0x05f
#define GGI_KV_grave               0x060
#define GGI_KV_a                   0x061
#define GGI_KV_b                   0x062
#define GGI_KV_c                   0x063
#define GGI_KV_d                   0x064
#define GGI_KV_e                   0x065
#define GGI_KV_f                   0x066
#define GGI_KV_g                   0x067
#define GGI_KV_h                   0x068
#define GGI_KV_i                   0x069
#define GGI_KV_j                   0x06a
#define GGI_KV_k                   0x06b
#define GGI_KV_l                   0x06c
#define GGI_KV_m                   0x06d
#define GGI_KV_n                   0x06e
#define GGI_KV_o                   0x06f
#define GGI_KV_p                   0x070
#define GGI_KV_q                   0x071
#define GGI_KV_r                   0x072
#define GGI_KV_s                   0x073
#define GGI_KV_t                   0x074
#define GGI_KV_u                   0x075
#define GGI_KV_v                   0x076
#define GGI_KV_w                   0x077
#define GGI_KV_x                   0x078
#define GGI_KV_y                   0x079
#define GGI_KV_z                   0x07a
#define GGI_KV_braceleft           0x07b
#define GGI_KV_bar                 0x07c
#define GGI_KV_braceright          0x07d
#define GGI_KV_Kiitilde            0x07e

#define GGI_KV_nobreakspace        0x0a0
#define GGI_KV_exclamdown          0x0a1
#define GGI_KV_cent                0x0a2
#define GGI_KV_sterling            0x0a3
#define GGI_KV_currency            0x0a4
#define GGI_KV_yen                 0x0a5
#define GGI_KV_brokenbar           0x0a6
#define GGI_KV_section             0x0a7
#define GGI_KV_diaeresis           0x0a8
#define GGI_KV_copyright           0x0a9
#define GGI_KV_ordfeminine         0x0aa
#define GGI_KV_guillemotleft       0x0ab
#define GGI_KV_notsign             0x0ac
#define GGI_KV_hyphen              0x0ad
#define GGI_KV_registered          0x0ae
#define GGI_KV_macron              0x0af
#define GGI_KV_degree              0x0b0
#define GGI_KV_plusminus           0x0b1
#define GGI_KV_twosuperior         0x0b2
#define GGI_KV_threesuperior       0x0b3
#define GGI_KV_acute               0x0b4
#define GGI_KV_mu                  0x0b5
#define GGI_KV_paragraph           0x0b6
#define GGI_KV_periodcentered      0x0b7
#define GGI_KV_cedilla             0x0b8
#define GGI_KV_onesuperior         0x0b9
#define GGI_KV_mKuline             0x0ba
#define GGI_KV_guillemotright      0x0bb
#define GGI_KV_onequarter          0x0bc
#define GGI_KV_onehalf             0x0bd
#define GGI_KV_threequarters       0x0be
#define GGI_KV_questiondown        0x0bf
#define GGI_KV_Agrave              0x0c0
#define GGI_KV_Aacute              0x0c1
#define GGI_KV_Acircumflex         0x0c2
#define GGI_KV_Atilde              0x0c3
#define GGI_KV_Adiaeresis          0x0c4
#define GGI_KV_Aring               0x0c5
#define GGI_KV_AE                  0x0c6
#define GGI_KV_Ccedilla            0x0c7
#define GGI_KV_Egrave              0x0c8
#define GGI_KV_Eacute              0x0c9
#define GGI_KV_Ecircumflex         0x0ca
#define GGI_KV_Ediaeresis          0x0cb
#define GGI_KV_Igrave              0x0cc
#define GGI_KV_Iacute              0x0cd
#define GGI_KV_Icircumflex         0x0ce
#define GGI_KV_Idiaeresis          0x0cf
#define GGI_KV_ETH                 0x0d0
#define GGI_KV_Ntilde              0x0d1
#define GGI_KV_Ograve              0x0d2
#define GGI_KV_Oacute              0x0d3
#define GGI_KV_Ocircumflex         0x0d4
#define GGI_KV_Otilde              0x0d5
#define GGI_KV_Odiaeresis          0x0d6
#define GGI_KV_multiply            0x0d7
#define GGI_KV_Ooblique            0x0d8
#define GGI_KV_Ugrave              0x0d9
#define GGI_KV_Uacute              0x0da
#define GGI_KV_Ucircumflex         0x0db
#define GGI_KV_Udiaeresis          0x0dc
#define GGI_KV_Yacute              0x0dd
#define GGI_KV_THORN               0x0de
#define GGI_KV_ssharp              0x0df
#define GGI_KV_agrave              0x0e0
#define GGI_KV_aacute              0x0e1
#define GGI_KV_acircumflex         0x0e2
#define GGI_KV_atilde              0x0e3
#define GGI_KV_adiaeresis          0x0e4
#define GGI_KV_aring               0x0e5
#define GGI_KV_ae                  0x0e6
#define GGI_KV_ccedilla            0x0e7
#define GGI_KV_egrave              0x0e8
#define GGI_KV_eacute              0x0e9
#define GGI_KV_ecircumflex         0x0ea
#define GGI_KV_ediaeresis          0x0eb
#define GGI_KV_igrave              0x0ec
#define GGI_KV_iacute              0x0ed
#define GGI_KV_icircumflex         0x0ee
#define GGI_KV_idiaeresis          0x0ef
#define GGI_KV_eth                 0x0f0
#define GGI_KV_ntilde              0x0f1
#define GGI_KV_ograve              0x0f2
#define GGI_KV_oacute              0x0f3
#define GGI_KV_ocircumflex         0x0f4
#define GGI_KV_otilde              0x0f5
#define GGI_KV_odiaeresis          0x0f6
#define GGI_KV_division            0x0f7
#define GGI_KV_oslash              0x0f8
#define GGI_KV_ugrave              0x0f9
#define GGI_KV_uacute              0x0fa
#define GGI_KV_ucircumflex         0x0fb
#define GGI_KV_udiaeresis          0x0fc
#define GGI_KV_yacute              0x0fd
#define GGI_KV_thorn               0x0fe
#define GGI_KV_ydiaeresis          0x0ff

#endif /* _GGI_KEYBOARD_H */
