/* $Id$
***************************************************************************

   LibGII keyboard definitions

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

#define GII_KEY(typ,val)	(((typ) << 8) | (val))
#define GII_KTYP(x)		((x) >> 8)
#define GII_KVAL(x)		((x) & 0xff)
#define GII_UNICODE(x)		((x) < 0xE000 || (x) >= 0xF900)

/* types */

#define GII_KT_LATIN1	0x00
#define GII_KT_FN	0xf1
#define GII_KT_SPEC	0xf2
#define GII_KT_PAD	0xf3
#define GII_KT_DEAD	0xf4
#define GII_KT_CONS	0xf5
#define GII_KT_CUR	0xf6
#define GII_KT_SHIFT	0xf7
#define GII_KT_META	0xf8
/* We can't add more types here if we wan't to keep within the unicode
   "application private zone", so we start at 0xe0 for the rest of the
   types. */
#define GII_KT_ASCII	0xe0

/* modifiers */

#define GII_KM_SHIFT	0
#define GII_KM_ALTR	1
#define GII_KM_CTRL	2
#define GII_KM_ALTL	3
#define GII_KM_SHIFTL	4
#define GII_KM_SHIFTR	5
#define GII_KM_CTRLL	6
#define GII_KM_CTRLR	7

#define GII_KM_SUPERL	0x0f
#define GII_KM_SUPERR	0x0e
#define GII_KM_HYPERL	0x0d
#define GII_KM_HYPERR	0x0c

#define GII_KM_MASK	0x0f
#define GII_KM_STICKY	0x10	/* additive */
#define GII_KM_LOCKED	0x20	/* additive */

/* function keys */

#define GII_KEY_F1		GII_KEY(GII_KT_FN, 0)
#define GII_KEY_F2		GII_KEY(GII_KT_FN, 1)
#define GII_KEY_F3		GII_KEY(GII_KT_FN, 2)
#define GII_KEY_F4		GII_KEY(GII_KT_FN, 3)
#define GII_KEY_F5		GII_KEY(GII_KT_FN, 4)
#define GII_KEY_F6		GII_KEY(GII_KT_FN, 5)
#define GII_KEY_F7		GII_KEY(GII_KT_FN, 6)
#define GII_KEY_F8		GII_KEY(GII_KT_FN, 7)
#define GII_KEY_F9		GII_KEY(GII_KT_FN, 8)
#define GII_KEY_F10		GII_KEY(GII_KT_FN, 9)
#define GII_KEY_F11		GII_KEY(GII_KT_FN, 10)
#define GII_KEY_F12		GII_KEY(GII_KT_FN, 11)
#define GII_KEY_F13		GII_KEY(GII_KT_FN, 12)
#define GII_KEY_F14		GII_KEY(GII_KT_FN, 13)
#define GII_KEY_F15		GII_KEY(GII_KT_FN, 14)
#define GII_KEY_F16		GII_KEY(GII_KT_FN, 15)
#define GII_KEY_F17		GII_KEY(GII_KT_FN, 16)
#define GII_KEY_F18		GII_KEY(GII_KT_FN, 17)
#define GII_KEY_F19		GII_KEY(GII_KT_FN, 18)
#define GII_KEY_F20		GII_KEY(GII_KT_FN, 19)

#define GII_KEY_FIND		GII_KEY(GII_KT_FN, 20)
#define GII_KEY_INSERT		GII_KEY(GII_KT_FN, 21)
#define GII_KEY_REMOVE		GII_KV_Delete
#define GII_KEY_SELECT		GII_KEY(GII_KT_FN, 23)
#define GII_KEY_PRIOR		GII_KEY(GII_KT_FN, 24)
#define GII_KEY_PGUP		GII_KEY_PRIOR
#define GII_KEY_NEXT		GII_KEY(GII_KT_FN, 25)
#define GII_KEY_PGDN		GII_KEY_NEXT
#define GII_KEY_MACRO	 	GII_KEY(GII_KT_FN, 26)
#define GII_KEY_HELP		GII_KEY(GII_KT_FN, 27)
#define GII_KEY_DO		GII_KEY(GII_KT_FN, 28)
#define GII_KEY_PAUSE	 	GII_KEY(GII_KT_FN, 29)

#define GII_KEY_F21		GII_KEY(GII_KT_FN, 30)
#define GII_KEY_F22		GII_KEY(GII_KT_FN, 31)
#define GII_KEY_F23		GII_KEY(GII_KT_FN, 32)
#define GII_KEY_F24		GII_KEY(GII_KT_FN, 33)
#define GII_KEY_F25		GII_KEY(GII_KT_FN, 34)
#define GII_KEY_F26		GII_KEY(GII_KT_FN, 35)
#define GII_KEY_F27		GII_KEY(GII_KT_FN, 36)
#define GII_KEY_F28		GII_KEY(GII_KT_FN, 37)
#define GII_KEY_F29		GII_KEY(GII_KT_FN, 38)
#define GII_KEY_F30		GII_KEY(GII_KT_FN, 39)
#define GII_KEY_F31		GII_KEY(GII_KT_FN, 40)
#define GII_KEY_F32		GII_KEY(GII_KT_FN, 41)
#define GII_KEY_F33		GII_KEY(GII_KT_FN, 42)
#define GII_KEY_F34		GII_KEY(GII_KT_FN, 43)
#define GII_KEY_F35		GII_KEY(GII_KT_FN, 44)
#define GII_KEY_F36		GII_KEY(GII_KT_FN, 45)
#define GII_KEY_F37		GII_KEY(GII_KT_FN, 46)
#define GII_KEY_F38		GII_KEY(GII_KT_FN, 47)
#define GII_KEY_F39		GII_KEY(GII_KT_FN, 48)
#define GII_KEY_F40		GII_KEY(GII_KT_FN, 49)
#define GII_KEY_F41		GII_KEY(GII_KT_FN, 50)
#define GII_KEY_F42		GII_KEY(GII_KT_FN, 51)
#define GII_KEY_F43		GII_KEY(GII_KT_FN, 52)
#define GII_KEY_F44		GII_KEY(GII_KT_FN, 53)
#define GII_KEY_F45		GII_KEY(GII_KT_FN, 54)
#define GII_KEY_F46		GII_KEY(GII_KT_FN, 55)
#define GII_KEY_F47		GII_KEY(GII_KT_FN, 56)
#define GII_KEY_F48		GII_KEY(GII_KT_FN, 57)
#define GII_KEY_F49		GII_KEY(GII_KT_FN, 58)
#define GII_KEY_F50		GII_KEY(GII_KT_FN, 59)
#define GII_KEY_F51		GII_KEY(GII_KT_FN, 60)
#define GII_KEY_F52		GII_KEY(GII_KT_FN, 61)
#define GII_KEY_F53		GII_KEY(GII_KT_FN, 62)
#define GII_KEY_F54		GII_KEY(GII_KT_FN, 63)
#define GII_KEY_F55		GII_KEY(GII_KT_FN, 64)
#define GII_KEY_F56		GII_KEY(GII_KT_FN, 65)
#define GII_KEY_F57		GII_KEY(GII_KT_FN, 66)
#define GII_KEY_F58		GII_KEY(GII_KT_FN, 67)
#define GII_KEY_F59		GII_KEY(GII_KT_FN, 68)
#define GII_KEY_F60		GII_KEY(GII_KT_FN, 69)
#define GII_KEY_F61		GII_KEY(GII_KT_FN, 70)
#define GII_KEY_F62		GII_KEY(GII_KT_FN, 71)
#define GII_KEY_F63		GII_KEY(GII_KT_FN, 72)
#define GII_KEY_F64		GII_KEY(GII_KT_FN, 73)

#define GII_KEY_UNDO		GII_KEY(GII_KT_FN, 255)
#define GII_KEY_REDO		GII_KEY(GII_KT_FN, 254)
#define GII_KEY_MENU		GII_KEY(GII_KT_FN, 253)
#define GII_KEY_CANCEL		GII_KEY(GII_KT_FN, 252)
#define GII_KEY_PRINTSCREEN	GII_KEY(GII_KT_FN, 251)
#define GII_KEY_EXECUTE		GII_KEY(GII_KT_FN, 250)
#define GII_KEY_HOME		GII_KEY(GII_KT_FN, 249)
#define GII_KEY_END		GII_KEY(GII_KT_FN, 248)
#define GII_KEY_BEGIN		GII_KEY(GII_KT_FN, 247)
#define GII_KEY_CLEAR		GII_KEY(GII_KT_FN, 246)

/* special keys */

#define GII_KEY_VOID		GII_KEY(GII_KT_SPEC, 0)
#define GII_KEY_ENTER		GII_KV_Return
#define GII_KEY_SH_REGS		GII_KEY(GII_KT_SPEC, 2)
#define GII_KEY_SH_MEM		GII_KEY(GII_KT_SPEC, 3)
#define GII_KEY_SH_STAT		GII_KEY(GII_KT_SPEC, 4)
#define GII_KEY_BREAK		GII_KEY(GII_KT_SPEC, 5)
#define GII_KEY_CONS		GII_KEY(GII_KT_SPEC, 6)
#define GII_KEY_LASTCONSOLE	GII_KEY_CONS
#define GII_KEY_CAPS		GII_KEY_CAPSLOCK
#define GII_KEY_NUM		GII_KEY(GII_KT_SPEC, 8)
#define GII_KEY_HOLD		GII_KEY(GII_KT_SPEC, 9)
#define GII_KEY_SCROLLFORW	GII_KEY(GII_KT_SPEC, 10)
#define GII_KEY_SCROLLBACK	GII_KEY(GII_KT_SPEC, 11)
#define GII_KEY_BOOT		GII_KEY(GII_KT_SPEC, 12)
#define GII_KEY_CAPSON		GII_KEY(GII_KT_SPEC, 13)
#define GII_KEY_COMPOSE		GII_KEY(GII_KT_SPEC, 14)
#define GII_KEY_SAK		GII_KEY(GII_KT_SPEC, 15)
#define GII_KEY_DECRCONSOLE	GII_KEY(GII_KT_SPEC, 16)
#define GII_KEY_INCRCONSOLE	GII_KEY(GII_KT_SPEC, 17)
#define GII_KEY_SPAWNCONSOLE	GII_KEY(GII_KT_SPEC, 18)
#define GII_KEY_BARENUMLOCK	GII_KEY(GII_KT_SPEC, 19)
#define GII_KEY_TEXTSCREEN	GII_KEY(GII_KT_SPEC, 20)
#define GII_KEY_GRAPHSCREEN	GII_KEY(GII_KT_SPEC, 21)
#define GII_KEY_TOGGLESCREEN	GII_KEY(GII_KT_SPEC, 22)

#define GII_KEY_SCROLLLOCK	GII_KEY_HOLD
#define GII_KEY_SYSREQ		GII_KEY(GII_KT_SPEC, 254)
#define GII_KEY_MODESWITCH	GII_KEY(GII_KT_SPEC, 253)

/* keys on the numeric keypad */

#define GII_KEY_P0		GII_KEY(GII_KT_PAD, 0)
#define GII_KEY_P1		GII_KEY(GII_KT_PAD, 1)
#define GII_KEY_P2		GII_KEY(GII_KT_PAD, 2)
#define GII_KEY_P3		GII_KEY(GII_KT_PAD, 3)
#define GII_KEY_P4		GII_KEY(GII_KT_PAD, 4)
#define GII_KEY_P5		GII_KEY(GII_KT_PAD, 5)
#define GII_KEY_P6		GII_KEY(GII_KT_PAD, 6)
#define GII_KEY_P7		GII_KEY(GII_KT_PAD, 7)
#define GII_KEY_P8		GII_KEY(GII_KT_PAD, 8)
#define GII_KEY_P9		GII_KEY(GII_KT_PAD, 9)
#define GII_KEY_PPLUS		GII_KEY(GII_KT_PAD, 10)	/* plus */
#define GII_KEY_PMINUS		GII_KEY(GII_KT_PAD, 11)	/* minus */
#define GII_KEY_PSTAR		GII_KEY(GII_KT_PAD, 12)	/* asterisk */
#define GII_KEY_PSLASH		GII_KEY(GII_KT_PAD, 13)	/* slash */
#define GII_KEY_PENTER		GII_KEY(GII_KT_PAD, 14)	/* enter */
#define GII_KEY_PCOMMA		GII_KEY(GII_KT_PAD, 15)	/* comma: kludge... */
#define GII_KEY_PDOT		GII_KEY(GII_KT_PAD, 16)	/* period: kludge... */
#define GII_KEY_PPLUSMINUS	GII_KEY(GII_KT_PAD, 17)	/* plus/minus */
#define GII_KEY_PPARENL		GII_KEY(GII_KT_PAD, 18)	/* left parenthesis */
#define GII_KEY_PPARENR		GII_KEY(GII_KT_PAD, 19)	/* right parenthesis */

#define GII_KEY_PSPACE		GII_KEY(GII_KT_PAD, 255)
#define GII_KEY_PTAB		GII_KEY(GII_KT_PAD, 254)
#define GII_KEY_PF1		GII_KEY(GII_KT_PAD, 253)
#define GII_KEY_PF2		GII_KEY(GII_KT_PAD, 252)
#define GII_KEY_PF3		GII_KEY(GII_KT_PAD, 251)
#define GII_KEY_PF4		GII_KEY(GII_KT_PAD, 250)
#define GII_KEY_PBEGIN		GII_KEY(GII_KT_PAD, 249)
#define GII_KEY_PINSERT		GII_KEY(GII_KT_PAD, 248)
#define GII_KEY_PEQUAL		GII_KEY(GII_KT_PAD, 247)
#define GII_KEY_PSEPARATOR	GII_KEY(GII_KT_PAD, 246)

/* dead keys */

#define GII_KEY_DGRAVE		GII_KEY(GII_KT_DEAD, 0)
#define GII_KEY_DACUTE		GII_KEY(GII_KT_DEAD, 1)
#define GII_KEY_DCIRCM		GII_KEY(GII_KT_DEAD, 2)
#define GII_KEY_DTILDE		GII_KEY(GII_KT_DEAD, 3)
#define GII_KEY_DDIERE		GII_KEY(GII_KT_DEAD, 4)
#define GII_KEY_DCEDIL		GII_KEY(GII_KT_DEAD, 5)

/* cursor keys */

#define GII_KEY_DOWN		GII_KEY(GII_KT_CUR, 0)
#define GII_KEY_LEFT		GII_KEY(GII_KT_CUR, 1)
#define GII_KEY_RIGHT		GII_KEY(GII_KT_CUR, 2)
#define GII_KEY_UP		GII_KEY(GII_KT_CUR, 3)

/* modifier keys */

#define GII_MODKEY(val)		GII_KEY(GII_KT_SHIFT, val)

#define GII_KEY_SHIFT		GII_MODKEY(GII_KM_SHIFT)
#define GII_KEY_CTRL		GII_MODKEY(GII_KM_CTRL)
#define GII_KEY_ALTL		GII_MODKEY(GII_KM_ALTL)
#define GII_KEY_ALTR		GII_MODKEY(GII_KM_ALTR)
#define GII_KEY_SHIFTL		GII_MODKEY(GII_KM_SHIFTL)
#define GII_KEY_SHIFTR		GII_MODKEY(GII_KM_SHIFTR)
#define GII_KEY_CTRLL		GII_MODKEY(GII_KM_CTRLL)
#define GII_KEY_CTRLR		GII_MODKEY(GII_KM_CTRLR)
#define GII_KEY_HYPERL		GII_MODKEY(GII_KM_HYPERL)
#define GII_KEY_HYPERR		GII_MODKEY(GII_KM_HYPERR)
#define GII_KEY_SUPERL		GII_MODKEY(GII_KM_SUPERL)
#define GII_KEY_SUPERR		GII_MODKEY(GII_KM_SUPERR)

#define GII_KEY_STICKY_SHIFT	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFT)
#define GII_KEY_STICKY_CTRL	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRL)
#define GII_KEY_STICKY_ALTL	GII_MODKEY(GII_KM_STICKY | GII_KM_ALTL
#define GII_KEY_STICKY_ALTR	GII_MODKEY(GII_KM_STICKY | GII_KM_ALTR)
#define GII_KEY_STICKY_SHIFTL	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFTL)
#define GII_KEY_STICKY_SHIFTR	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFTR)
#define GII_KEY_STICKY_CTRLL	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRLL)
#define GII_KEY_STICKY_CTRLR	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRLR)

#define GII_KEY_LOCKED_SHIFT	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFT)
#define GII_KEY_LOCKED_CTRL	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRL)
#define GII_KEY_LOCKED_ALTL	GII_MODKEY(GII_KM_LOCKED | GII_KM_ALTL
#define GII_KEY_LOCKED_ALTR	GII_MODKEY(GII_KM_LOCKED | GII_KM_ALTR)
#define GII_KEY_LOCKED_SHIFTL	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFTL)
#define GII_KEY_LOCKED_SHIFTR	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFTR)
#define GII_KEY_LOCKED_CTRLL	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRLL)
#define GII_KEY_LOCKED_CTRLR	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRLR)

#define GII_KEY_CAPSLOCK	GII_KEY_STICKY_SHIFT
#define GII_KEY_SHIFTLOCK	GII_KEY_LOCKED_SHIFT
#define GII_KEY_NUMLOCK		GII_KEY_BARENUMLOCK

/* keys for entering raw key-values */

#define GII_KEY_ASC0		GII_KEY(GII_KT_ASCII, 0)
#define GII_KEY_ASC1		GII_KEY(GII_KT_ASCII, 1)
#define GII_KEY_ASC2		GII_KEY(GII_KT_ASCII, 2)
#define GII_KEY_ASC3		GII_KEY(GII_KT_ASCII, 3)
#define GII_KEY_ASC4		GII_KEY(GII_KT_ASCII, 4)
#define GII_KEY_ASC5		GII_KEY(GII_KT_ASCII, 5)
#define GII_KEY_ASC6		GII_KEY(GII_KT_ASCII, 6)
#define GII_KEY_ASC7		GII_KEY(GII_KT_ASCII, 7)
#define GII_KEY_ASC8		GII_KEY(GII_KT_ASCII, 8)
#define GII_KEY_ASC9		GII_KEY(GII_KT_ASCII, 9)

#define GII_KEY_HEX0		GII_KEY(GII_KT_ASCII, 10)
#define GII_KEY_HEX1		GII_KEY(GII_KT_ASCII, 11)
#define GII_KEY_HEX2		GII_KEY(GII_KT_ASCII, 12)
#define GII_KEY_HEX3		GII_KEY(GII_KT_ASCII, 13)
#define GII_KEY_HEX4		GII_KEY(GII_KT_ASCII, 14)
#define GII_KEY_HEX5		GII_KEY(GII_KT_ASCII, 15)
#define GII_KEY_HEX6		GII_KEY(GII_KT_ASCII, 16)
#define GII_KEY_HEX7		GII_KEY(GII_KT_ASCII, 17)
#define GII_KEY_HEX8		GII_KEY(GII_KT_ASCII, 18)
#define GII_KEY_HEX9		GII_KEY(GII_KT_ASCII, 19)
#define GII_KEY_HEXa		GII_KEY(GII_KT_ASCII, 20)
#define GII_KEY_HEXb		GII_KEY(GII_KT_ASCII, 21)
#define GII_KEY_HEXc		GII_KEY(GII_KT_ASCII, 22)
#define GII_KEY_HEXd		GII_KEY(GII_KT_ASCII, 23)
#define GII_KEY_HEXe		GII_KEY(GII_KT_ASCII, 24)
#define GII_KEY_HEXf		GII_KEY(GII_KT_ASCII, 25)

/* miscellaneous */

#define GII_KEY_NIL   0xffff	/* used to indicate "not mapped yet" */
#define GII_CODE_NIL  0xff	/* used for pseudo keys (composed ones) */

/* ASCII keys */
#define GII_KV_BackSpace           0x08
#define GII_KV_Tab                 0x09
#define GII_KV_Linefeed            0x0a
#define GII_KV_Return              0x0d
#define GII_KV_Escape              0x1b
#define GII_KV_Delete              0x7f

#define GII_KV_space               0x020
#define GII_KV_exclam              0x021
#define GII_KV_quotedbl            0x022
#define GII_KV_numbersign          0x023
#define GII_KV_dollar              0x024
#define GII_KV_percent             0x025
#define GII_KV_ampersand           0x026
#define GII_KV_apostrophe          0x027
#define GII_KV_parenleft           0x028
#define GII_KV_parenright          0x029
#define GII_KV_asterisk            0x02a
#define GII_KV_plus                0x02b
#define GII_KV_comma               0x02c
#define GII_KV_minus               0x02d
#define GII_KV_period              0x02e
#define GII_KV_slash               0x02f
#define GII_KV_0                   0x030
#define GII_KV_1                   0x031
#define GII_KV_2                   0x032
#define GII_KV_3                   0x033
#define GII_KV_4                   0x034
#define GII_KV_5                   0x035
#define GII_KV_6                   0x036
#define GII_KV_7                   0x037
#define GII_KV_8                   0x038
#define GII_KV_9                   0x039
#define GII_KV_colon               0x03a
#define GII_KV_semicolon           0x03b
#define GII_KV_less                0x03c
#define GII_KV_equal               0x03d
#define GII_KV_greater             0x03e
#define GII_KV_question            0x03f
#define GII_KV_at                  0x040
#define GII_KV_A                   0x041
#define GII_KV_B                   0x042
#define GII_KV_C                   0x043
#define GII_KV_D                   0x044
#define GII_KV_E                   0x045
#define GII_KV_F                   0x046
#define GII_KV_G                   0x047
#define GII_KV_H                   0x048
#define GII_KV_I                   0x049
#define GII_KV_J                   0x04a
#define GII_KV_K                   0x04b
#define GII_KV_L                   0x04c
#define GII_KV_M                   0x04d
#define GII_KV_N                   0x04e
#define GII_KV_O                   0x04f
#define GII_KV_P                   0x050
#define GII_KV_Q                   0x051
#define GII_KV_R                   0x052
#define GII_KV_S                   0x053
#define GII_KV_T                   0x054
#define GII_KV_U                   0x055
#define GII_KV_V                   0x056
#define GII_KV_W                   0x057
#define GII_KV_X                   0x058
#define GII_KV_Y                   0x059
#define GII_KV_Z                   0x05a
#define GII_KV_bracketleft         0x05b
#define GII_KV_backslash           0x05c
#define GII_KV_bracketright        0x05d
#define GII_KV_Kiicircum           0x05e
#define GII_KV_underscore          0x05f
#define GII_KV_grave               0x060
#define GII_KV_a                   0x061
#define GII_KV_b                   0x062
#define GII_KV_c                   0x063
#define GII_KV_d                   0x064
#define GII_KV_e                   0x065
#define GII_KV_f                   0x066
#define GII_KV_g                   0x067
#define GII_KV_h                   0x068
#define GII_KV_i                   0x069
#define GII_KV_j                   0x06a
#define GII_KV_k                   0x06b
#define GII_KV_l                   0x06c
#define GII_KV_m                   0x06d
#define GII_KV_n                   0x06e
#define GII_KV_o                   0x06f
#define GII_KV_p                   0x070
#define GII_KV_q                   0x071
#define GII_KV_r                   0x072
#define GII_KV_s                   0x073
#define GII_KV_t                   0x074
#define GII_KV_u                   0x075
#define GII_KV_v                   0x076
#define GII_KV_w                   0x077
#define GII_KV_x                   0x078
#define GII_KV_y                   0x079
#define GII_KV_z                   0x07a
#define GII_KV_braceleft           0x07b
#define GII_KV_bar                 0x07c
#define GII_KV_braceright          0x07d
#define GII_KV_Kiitilde            0x07e

#define GII_KV_nobreakspace        0x0a0
#define GII_KV_exclamdown          0x0a1
#define GII_KV_cent                0x0a2
#define GII_KV_sterling            0x0a3
#define GII_KV_currency            0x0a4
#define GII_KV_yen                 0x0a5
#define GII_KV_brokenbar           0x0a6
#define GII_KV_section             0x0a7
#define GII_KV_diaeresis           0x0a8
#define GII_KV_copyright           0x0a9
#define GII_KV_ordfeminine         0x0aa
#define GII_KV_guillemotleft       0x0ab
#define GII_KV_notsign             0x0ac
#define GII_KV_hyphen              0x0ad
#define GII_KV_registered          0x0ae
#define GII_KV_macron              0x0af
#define GII_KV_degree              0x0b0
#define GII_KV_plusminus           0x0b1
#define GII_KV_twosuperior         0x0b2
#define GII_KV_threesuperior       0x0b3
#define GII_KV_acute               0x0b4
#define GII_KV_mu                  0x0b5
#define GII_KV_paragraph           0x0b6
#define GII_KV_periodcentered      0x0b7
#define GII_KV_cedilla             0x0b8
#define GII_KV_onesuperior         0x0b9
#define GII_KV_mKuline             0x0ba
#define GII_KV_guillemotright      0x0bb
#define GII_KV_onequarter          0x0bc
#define GII_KV_onehalf             0x0bd
#define GII_KV_threequarters       0x0be
#define GII_KV_questiondown        0x0bf
#define GII_KV_Agrave              0x0c0
#define GII_KV_Aacute              0x0c1
#define GII_KV_Acircumflex         0x0c2
#define GII_KV_Atilde              0x0c3
#define GII_KV_Adiaeresis          0x0c4
#define GII_KV_Aring               0x0c5
#define GII_KV_AE                  0x0c6
#define GII_KV_Ccedilla            0x0c7
#define GII_KV_Egrave              0x0c8
#define GII_KV_Eacute              0x0c9
#define GII_KV_Ecircumflex         0x0ca
#define GII_KV_Ediaeresis          0x0cb
#define GII_KV_Igrave              0x0cc
#define GII_KV_Iacute              0x0cd
#define GII_KV_Icircumflex         0x0ce
#define GII_KV_Idiaeresis          0x0cf
#define GII_KV_ETH                 0x0d0
#define GII_KV_Ntilde              0x0d1
#define GII_KV_Ograve              0x0d2
#define GII_KV_Oacute              0x0d3
#define GII_KV_Ocircumflex         0x0d4
#define GII_KV_Otilde              0x0d5
#define GII_KV_Odiaeresis          0x0d6
#define GII_KV_multiply            0x0d7
#define GII_KV_Ooblique            0x0d8
#define GII_KV_Ugrave              0x0d9
#define GII_KV_Uacute              0x0da
#define GII_KV_Ucircumflex         0x0db
#define GII_KV_Udiaeresis          0x0dc
#define GII_KV_Yacute              0x0dd
#define GII_KV_THORN               0x0de
#define GII_KV_ssharp              0x0df
#define GII_KV_agrave              0x0e0
#define GII_KV_aacute              0x0e1
#define GII_KV_acircumflex         0x0e2
#define GII_KV_atilde              0x0e3
#define GII_KV_adiaeresis          0x0e4
#define GII_KV_aring               0x0e5
#define GII_KV_ae                  0x0e6
#define GII_KV_ccedilla            0x0e7
#define GII_KV_egrave              0x0e8
#define GII_KV_eacute              0x0e9
#define GII_KV_ecircumflex         0x0ea
#define GII_KV_ediaeresis          0x0eb
#define GII_KV_igrave              0x0ec
#define GII_KV_iacute              0x0ed
#define GII_KV_icircumflex         0x0ee
#define GII_KV_idiaeresis          0x0ef
#define GII_KV_eth                 0x0f0
#define GII_KV_ntilde              0x0f1
#define GII_KV_ograve              0x0f2
#define GII_KV_oacute              0x0f3
#define GII_KV_ocircumflex         0x0f4
#define GII_KV_otilde              0x0f5
#define GII_KV_odiaeresis          0x0f6
#define GII_KV_division            0x0f7
#define GII_KV_oslash              0x0f8
#define GII_KV_ugrave              0x0f9
#define GII_KV_uacute              0x0fa
#define GII_KV_ucircumflex         0x0fb
#define GII_KV_udiaeresis          0x0fc
#define GII_KV_yacute              0x0fd
#define GII_KV_thorn               0x0fe
#define GII_KV_ydiaeresis          0x0ff

#endif /* _GGI_KEYBOARD_H */
