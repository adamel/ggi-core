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

#define GIIK_F1			GII_KEY(GII_KT_FN, 0)
#define GIIK_F2			GII_KEY(GII_KT_FN, 1)
#define GIIK_F3			GII_KEY(GII_KT_FN, 2)
#define GIIK_F4			GII_KEY(GII_KT_FN, 3)
#define GIIK_F5			GII_KEY(GII_KT_FN, 4)
#define GIIK_F6			GII_KEY(GII_KT_FN, 5)
#define GIIK_F7			GII_KEY(GII_KT_FN, 6)
#define GIIK_F8			GII_KEY(GII_KT_FN, 7)
#define GIIK_F9			GII_KEY(GII_KT_FN, 8)
#define GIIK_F10		GII_KEY(GII_KT_FN, 9)
#define GIIK_F11		GII_KEY(GII_KT_FN, 10)
#define GIIK_F12		GII_KEY(GII_KT_FN, 11)
#define GIIK_F13		GII_KEY(GII_KT_FN, 12)
#define GIIK_F14		GII_KEY(GII_KT_FN, 13)
#define GIIK_F15		GII_KEY(GII_KT_FN, 14)
#define GIIK_F16		GII_KEY(GII_KT_FN, 15)
#define GIIK_F17		GII_KEY(GII_KT_FN, 16)
#define GIIK_F18		GII_KEY(GII_KT_FN, 17)
#define GIIK_F19		GII_KEY(GII_KT_FN, 18)
#define GIIK_F20		GII_KEY(GII_KT_FN, 19)

#define GIIK_FIND		GII_KEY(GII_KT_FN, 20)
#define GIIK_INSERT		GII_KEY(GII_KT_FN, 21)
#define GIIK_REMOVE		GIIUC_Delete
#define GIIK_SELECT		GII_KEY(GII_KT_FN, 23)
#define GIIK_PRIOR		GII_KEY(GII_KT_FN, 24)
#define GIIK_PGUP		GIIK_PRIOR
#define GIIK_NEXT		GII_KEY(GII_KT_FN, 25)
#define GIIK_PGDN		GIIK_NEXT
#define GIIK_MACRO	 	GII_KEY(GII_KT_FN, 26)
#define GIIK_HELP		GII_KEY(GII_KT_FN, 27)
#define GIIK_DO			GII_KEY(GII_KT_FN, 28)
#define GIIK_PAUSE	 	GII_KEY(GII_KT_FN, 29)

#define GIIK_F21		GII_KEY(GII_KT_FN, 30)
#define GIIK_F22		GII_KEY(GII_KT_FN, 31)
#define GIIK_F23		GII_KEY(GII_KT_FN, 32)
#define GIIK_F24		GII_KEY(GII_KT_FN, 33)
#define GIIK_F25		GII_KEY(GII_KT_FN, 34)
#define GIIK_F26		GII_KEY(GII_KT_FN, 35)
#define GIIK_F27		GII_KEY(GII_KT_FN, 36)
#define GIIK_F28		GII_KEY(GII_KT_FN, 37)
#define GIIK_F29		GII_KEY(GII_KT_FN, 38)
#define GIIK_F30		GII_KEY(GII_KT_FN, 39)
#define GIIK_F31		GII_KEY(GII_KT_FN, 40)
#define GIIK_F32		GII_KEY(GII_KT_FN, 41)
#define GIIK_F33		GII_KEY(GII_KT_FN, 42)
#define GIIK_F34		GII_KEY(GII_KT_FN, 43)
#define GIIK_F35		GII_KEY(GII_KT_FN, 44)
#define GIIK_F36		GII_KEY(GII_KT_FN, 45)
#define GIIK_F37		GII_KEY(GII_KT_FN, 46)
#define GIIK_F38		GII_KEY(GII_KT_FN, 47)
#define GIIK_F39		GII_KEY(GII_KT_FN, 48)
#define GIIK_F40		GII_KEY(GII_KT_FN, 49)
#define GIIK_F41		GII_KEY(GII_KT_FN, 50)
#define GIIK_F42		GII_KEY(GII_KT_FN, 51)
#define GIIK_F43		GII_KEY(GII_KT_FN, 52)
#define GIIK_F44		GII_KEY(GII_KT_FN, 53)
#define GIIK_F45		GII_KEY(GII_KT_FN, 54)
#define GIIK_F46		GII_KEY(GII_KT_FN, 55)
#define GIIK_F47		GII_KEY(GII_KT_FN, 56)
#define GIIK_F48		GII_KEY(GII_KT_FN, 57)
#define GIIK_F49		GII_KEY(GII_KT_FN, 58)
#define GIIK_F50		GII_KEY(GII_KT_FN, 59)
#define GIIK_F51		GII_KEY(GII_KT_FN, 60)
#define GIIK_F52		GII_KEY(GII_KT_FN, 61)
#define GIIK_F53		GII_KEY(GII_KT_FN, 62)
#define GIIK_F54		GII_KEY(GII_KT_FN, 63)
#define GIIK_F55		GII_KEY(GII_KT_FN, 64)
#define GIIK_F56		GII_KEY(GII_KT_FN, 65)
#define GIIK_F57		GII_KEY(GII_KT_FN, 66)
#define GIIK_F58		GII_KEY(GII_KT_FN, 67)
#define GIIK_F59		GII_KEY(GII_KT_FN, 68)
#define GIIK_F60		GII_KEY(GII_KT_FN, 69)
#define GIIK_F61		GII_KEY(GII_KT_FN, 70)
#define GIIK_F62		GII_KEY(GII_KT_FN, 71)
#define GIIK_F63		GII_KEY(GII_KT_FN, 72)
#define GIIK_F64		GII_KEY(GII_KT_FN, 73)

#define GIIK_UNDO		GII_KEY(GII_KT_FN, 255)
#define GIIK_REDO		GII_KEY(GII_KT_FN, 254)
#define GIIK_MENU		GII_KEY(GII_KT_FN, 253)
#define GIIK_CANCEL		GII_KEY(GII_KT_FN, 252)
#define GIIK_PRINTSCREEN	GII_KEY(GII_KT_FN, 251)
#define GIIK_EXECUTE		GII_KEY(GII_KT_FN, 250)
#define GIIK_HOME		GII_KEY(GII_KT_FN, 249)
#define GIIK_END		GII_KEY(GII_KT_FN, 248)
#define GIIK_BEGIN		GII_KEY(GII_KT_FN, 247)
#define GIIK_CLEAR		GII_KEY(GII_KT_FN, 246)

/* special keys */

#define GIIK_VOID		GII_KEY(GII_KT_SPEC, 0)
#define GIIK_ENTER		GIIUC_Return
#define GIIK_SH_REGS		GII_KEY(GII_KT_SPEC, 2)
#define GIIK_SH_MEM		GII_KEY(GII_KT_SPEC, 3)
#define GIIK_SH_STAT		GII_KEY(GII_KT_SPEC, 4)
#define GIIK_BREAK		GII_KEY(GII_KT_SPEC, 5)
#define GIIK_CONS		GII_KEY(GII_KT_SPEC, 6)
#define GIIK_LASTCONSOLE	GIIK_CONS
#define GIIK_CAPS		GIIK_CAPSLOCK
#define GIIK_NUM		GII_KEY(GII_KT_SPEC, 8)
#define GIIK_HOLD		GII_KEY(GII_KT_SPEC, 9)
#define GIIK_SCROLLFORW		GII_KEY(GII_KT_SPEC, 10)
#define GIIK_SCROLLBACK		GII_KEY(GII_KT_SPEC, 11)
#define GIIK_BOOT		GII_KEY(GII_KT_SPEC, 12)
#define GIIK_CAPSON		GII_KEY(GII_KT_SPEC, 13)
#define GIIK_COMPOSE		GII_KEY(GII_KT_SPEC, 14)
#define GIIK_SAK		GII_KEY(GII_KT_SPEC, 15)
#define GIIK_DECRCONSOLE	GII_KEY(GII_KT_SPEC, 16)
#define GIIK_INCRCONSOLE	GII_KEY(GII_KT_SPEC, 17)
#define GIIK_SPAWNCONSOLE	GII_KEY(GII_KT_SPEC, 18)
#define GIIK_BARENUMLOCK	GII_KEY(GII_KT_SPEC, 19)
#define GIIK_TEXTSCREEN		GII_KEY(GII_KT_SPEC, 20)
#define GIIK_GRAPHSCREEN	GII_KEY(GII_KT_SPEC, 21)
#define GIIK_TOGGLESCREEN	GII_KEY(GII_KT_SPEC, 22)

#define GIIK_SCROLLLOCK		GIIK_HOLD
#define GIIK_SYSREQ		GII_KEY(GII_KT_SPEC, 254)
#define GIIK_MODESWITCH		GII_KEY(GII_KT_SPEC, 253)

/* keys on the numeric keypad */

#define GIIK_P0			GII_KEY(GII_KT_PAD, 0)
#define GIIK_P1			GII_KEY(GII_KT_PAD, 1)
#define GIIK_P2			GII_KEY(GII_KT_PAD, 2)
#define GIIK_P3			GII_KEY(GII_KT_PAD, 3)
#define GIIK_P4			GII_KEY(GII_KT_PAD, 4)
#define GIIK_P5			GII_KEY(GII_KT_PAD, 5)
#define GIIK_P6			GII_KEY(GII_KT_PAD, 6)
#define GIIK_P7			GII_KEY(GII_KT_PAD, 7)
#define GIIK_P8			GII_KEY(GII_KT_PAD, 8)
#define GIIK_P9			GII_KEY(GII_KT_PAD, 9)
#define GIIK_PPLUS		GII_KEY(GII_KT_PAD, 10)	/* plus */
#define GIIK_PMINUS		GII_KEY(GII_KT_PAD, 11)	/* minus */
#define GIIK_PSTAR		GII_KEY(GII_KT_PAD, 12)	/* asterisk */
#define GIIK_PSLASH		GII_KEY(GII_KT_PAD, 13)	/* slash */
#define GIIK_PENTER		GII_KEY(GII_KT_PAD, 14)	/* enter */
#define GIIK_PCOMMA		GII_KEY(GII_KT_PAD, 15)	/* comma: kludge... */
#define GIIK_PDOT		GII_KEY(GII_KT_PAD, 16)	/* period: kludge... */
#define GIIK_PPLUSMINUS		GII_KEY(GII_KT_PAD, 17)	/* plus/minus */
#define GIIK_PPARENL		GII_KEY(GII_KT_PAD, 18)	/* left parenthesis */
#define GIIK_PPARENR		GII_KEY(GII_KT_PAD, 19)	/* right parenthesis */

#define GIIK_PSPACE		GII_KEY(GII_KT_PAD, 255)
#define GIIK_PTAB		GII_KEY(GII_KT_PAD, 254)
#define GIIK_PF1		GII_KEY(GII_KT_PAD, 253)
#define GIIK_PF2		GII_KEY(GII_KT_PAD, 252)
#define GIIK_PF3		GII_KEY(GII_KT_PAD, 251)
#define GIIK_PF4		GII_KEY(GII_KT_PAD, 250)
#define GIIK_PBEGIN		GII_KEY(GII_KT_PAD, 249)
#define GIIK_PINSERT		GII_KEY(GII_KT_PAD, 248)
#define GIIK_PEQUAL		GII_KEY(GII_KT_PAD, 247)
#define GIIK_PSEPARATOR		GII_KEY(GII_KT_PAD, 246)

/* dead keys */

#define GIIK_DGRAVE		GII_KEY(GII_KT_DEAD, 0)
#define GIIK_DACUTE		GII_KEY(GII_KT_DEAD, 1)
#define GIIK_DCIRCM		GII_KEY(GII_KT_DEAD, 2)
#define GIIK_DTILDE		GII_KEY(GII_KT_DEAD, 3)
#define GIIK_DDIERE		GII_KEY(GII_KT_DEAD, 4)
#define GIIK_DCEDIL		GII_KEY(GII_KT_DEAD, 5)

/* cursor keys */

#define GIIK_DOWN		GII_KEY(GII_KT_CUR, 0)
#define GIIK_LEFT		GII_KEY(GII_KT_CUR, 1)
#define GIIK_RIGHT		GII_KEY(GII_KT_CUR, 2)
#define GIIK_UP			GII_KEY(GII_KT_CUR, 3)

/* modifier keys */

#define GII_MODKEY(val)		GII_KEY(GII_KT_SHIFT, val)

#define GIIK_SHIFT		GII_MODKEY(GII_KM_SHIFT)
#define GIIK_CTRL		GII_MODKEY(GII_KM_CTRL)
#define GIIK_ALTL		GII_MODKEY(GII_KM_ALTL)
#define GIIK_ALTR		GII_MODKEY(GII_KM_ALTR)
#define GIIK_SHIFTL		GII_MODKEY(GII_KM_SHIFTL)
#define GIIK_SHIFTR		GII_MODKEY(GII_KM_SHIFTR)
#define GIIK_CTRLL		GII_MODKEY(GII_KM_CTRLL)
#define GIIK_CTRLR		GII_MODKEY(GII_KM_CTRLR)
#define GIIK_HYPERL		GII_MODKEY(GII_KM_HYPERL)
#define GIIK_HYPERR		GII_MODKEY(GII_KM_HYPERR)
#define GIIK_SUPERL		GII_MODKEY(GII_KM_SUPERL)
#define GIIK_SUPERR		GII_MODKEY(GII_KM_SUPERR)

#define GIIK_STICKY_SHIFT	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFT)
#define GIIK_STICKY_CTRL	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRL)
#define GIIK_STICKY_ALTL	GII_MODKEY(GII_KM_STICKY | GII_KM_ALTL
#define GIIK_STICKY_ALTR	GII_MODKEY(GII_KM_STICKY | GII_KM_ALTR)
#define GIIK_STICKY_SHIFTL	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFTL)
#define GIIK_STICKY_SHIFTR	GII_MODKEY(GII_KM_STICKY | GII_KM_SHIFTR)
#define GIIK_STICKY_CTRLL	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRLL)
#define GIIK_STICKY_CTRLR	GII_MODKEY(GII_KM_STICKY | GII_KM_CTRLR)

#define GIIK_LOCKED_SHIFT	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFT)
#define GIIK_LOCKED_CTRL	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRL)
#define GIIK_LOCKED_ALTL	GII_MODKEY(GII_KM_LOCKED | GII_KM_ALTL
#define GIIK_LOCKED_ALTR	GII_MODKEY(GII_KM_LOCKED | GII_KM_ALTR)
#define GIIK_LOCKED_SHIFTL	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFTL)
#define GIIK_LOCKED_SHIFTR	GII_MODKEY(GII_KM_LOCKED | GII_KM_SHIFTR)
#define GIIK_LOCKED_CTRLL	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRLL)
#define GIIK_LOCKED_CTRLR	GII_MODKEY(GII_KM_LOCKED | GII_KM_CTRLR)

#define GIIK_CAPSLOCK		GIIK_STICKY_SHIFT
#define GIIK_SHIFTLOCK		GIIK_LOCKED_SHIFT
#define GIIK_NUMLOCK		GIIK_BARENUMLOCK

/* keys for entering raw key-values */

#define GIIK_ASC0		GII_KEY(GII_KT_ASCII, 0)
#define GIIK_ASC1		GII_KEY(GII_KT_ASCII, 1)
#define GIIK_ASC2		GII_KEY(GII_KT_ASCII, 2)
#define GIIK_ASC3		GII_KEY(GII_KT_ASCII, 3)
#define GIIK_ASC4		GII_KEY(GII_KT_ASCII, 4)
#define GIIK_ASC5		GII_KEY(GII_KT_ASCII, 5)
#define GIIK_ASC6		GII_KEY(GII_KT_ASCII, 6)
#define GIIK_ASC7		GII_KEY(GII_KT_ASCII, 7)
#define GIIK_ASC8		GII_KEY(GII_KT_ASCII, 8)
#define GIIK_ASC9		GII_KEY(GII_KT_ASCII, 9)

#define GIIK_HEX0		GII_KEY(GII_KT_ASCII, 10)
#define GIIK_HEX1		GII_KEY(GII_KT_ASCII, 11)
#define GIIK_HEX2		GII_KEY(GII_KT_ASCII, 12)
#define GIIK_HEX3		GII_KEY(GII_KT_ASCII, 13)
#define GIIK_HEX4		GII_KEY(GII_KT_ASCII, 14)
#define GIIK_HEX5		GII_KEY(GII_KT_ASCII, 15)
#define GIIK_HEX6		GII_KEY(GII_KT_ASCII, 16)
#define GIIK_HEX7		GII_KEY(GII_KT_ASCII, 17)
#define GIIK_HEX8		GII_KEY(GII_KT_ASCII, 18)
#define GIIK_HEX9		GII_KEY(GII_KT_ASCII, 19)
#define GIIK_HEXa		GII_KEY(GII_KT_ASCII, 20)
#define GIIK_HEXb		GII_KEY(GII_KT_ASCII, 21)
#define GIIK_HEXc		GII_KEY(GII_KT_ASCII, 22)
#define GIIK_HEXd		GII_KEY(GII_KT_ASCII, 23)
#define GIIK_HEXe		GII_KEY(GII_KT_ASCII, 24)
#define GIIK_HEXf		GII_KEY(GII_KT_ASCII, 25)

/* miscellaneous */

#define GIIK_NIL   		0xffff	/* used to indicate "not mapped yet" */
#define GII_CODE_NIL  		0xff	/* used for pseudo keys (composed ones) */

/* ASCII keys */
#define GIIUC_BackSpace           0x08
#define GIIUC_Tab                 0x09
#define GIIUC_Linefeed            0x0a
#define GIIUC_Return              0x0d
#define GIIUC_Escape              0x1b
#define GIIUC_Delete              0x7f

#define GIIUC_space               0x020
#define GIIUC_exclam              0x021
#define GIIUC_quotedbl            0x022
#define GIIUC_numbersign          0x023
#define GIIUC_dollar              0x024
#define GIIUC_percent             0x025
#define GIIUC_ampersand           0x026
#define GIIUC_apostrophe          0x027
#define GIIUC_parenleft           0x028
#define GIIUC_parenright          0x029
#define GIIUC_asterisk            0x02a
#define GIIUC_plus                0x02b
#define GIIUC_comma               0x02c
#define GIIUC_minus               0x02d
#define GIIUC_period              0x02e
#define GIIUC_slash               0x02f
#define GIIUC_0                   0x030
#define GIIUC_1                   0x031
#define GIIUC_2                   0x032
#define GIIUC_3                   0x033
#define GIIUC_4                   0x034
#define GIIUC_5                   0x035
#define GIIUC_6                   0x036
#define GIIUC_7                   0x037
#define GIIUC_8                   0x038
#define GIIUC_9                   0x039
#define GIIUC_colon               0x03a
#define GIIUC_semicolon           0x03b
#define GIIUC_less                0x03c
#define GIIUC_equal               0x03d
#define GIIUC_greater             0x03e
#define GIIUC_question            0x03f
#define GIIUC_at                  0x040
#define GIIUC_A                   0x041
#define GIIUC_B                   0x042
#define GIIUC_C                   0x043
#define GIIUC_D                   0x044
#define GIIUC_E                   0x045
#define GIIUC_F                   0x046
#define GIIUC_G                   0x047
#define GIIUC_H                   0x048
#define GIIUC_I                   0x049
#define GIIUC_J                   0x04a
#define GIIUC_K                   0x04b
#define GIIUC_L                   0x04c
#define GIIUC_M                   0x04d
#define GIIUC_N                   0x04e
#define GIIUC_O                   0x04f
#define GIIUC_P                   0x050
#define GIIUC_Q                   0x051
#define GIIUC_R                   0x052
#define GIIUC_S                   0x053
#define GIIUC_T                   0x054
#define GIIUC_U                   0x055
#define GIIUC_V                   0x056
#define GIIUC_W                   0x057
#define GIIUC_X                   0x058
#define GIIUC_Y                   0x059
#define GIIUC_Z                   0x05a
#define GIIUC_bracketleft         0x05b
#define GIIUC_backslash           0x05c
#define GIIUC_bracketright        0x05d
#define GIIUC_Kiicircum           0x05e
#define GIIUC_underscore          0x05f
#define GIIUC_grave               0x060
#define GIIUC_a                   0x061
#define GIIUC_b                   0x062
#define GIIUC_c                   0x063
#define GIIUC_d                   0x064
#define GIIUC_e                   0x065
#define GIIUC_f                   0x066
#define GIIUC_g                   0x067
#define GIIUC_h                   0x068
#define GIIUC_i                   0x069
#define GIIUC_j                   0x06a
#define GIIUC_k                   0x06b
#define GIIUC_l                   0x06c
#define GIIUC_m                   0x06d
#define GIIUC_n                   0x06e
#define GIIUC_o                   0x06f
#define GIIUC_p                   0x070
#define GIIUC_q                   0x071
#define GIIUC_r                   0x072
#define GIIUC_s                   0x073
#define GIIUC_t                   0x074
#define GIIUC_u                   0x075
#define GIIUC_v                   0x076
#define GIIUC_w                   0x077
#define GIIUC_x                   0x078
#define GIIUC_y                   0x079
#define GIIUC_z                   0x07a
#define GIIUC_braceleft           0x07b
#define GIIUC_bar                 0x07c
#define GIIUC_braceright          0x07d
#define GIIUC_Kiitilde            0x07e

#define GIIUC_nobreakspace        0x0a0
#define GIIUC_exclamdown          0x0a1
#define GIIUC_cent                0x0a2
#define GIIUC_sterling            0x0a3
#define GIIUC_currency            0x0a4
#define GIIUC_yen                 0x0a5
#define GIIUC_brokenbar           0x0a6
#define GIIUC_section             0x0a7
#define GIIUC_diaeresis           0x0a8
#define GIIUC_copyright           0x0a9
#define GIIUC_ordfeminine         0x0aa
#define GIIUC_guillemotleft       0x0ab
#define GIIUC_notsign             0x0ac
#define GIIUC_hyphen              0x0ad
#define GIIUC_registered          0x0ae
#define GIIUC_macron              0x0af
#define GIIUC_degree              0x0b0
#define GIIUC_plusminus           0x0b1
#define GIIUC_twosuperior         0x0b2
#define GIIUC_threesuperior       0x0b3
#define GIIUC_acute               0x0b4
#define GIIUC_mu                  0x0b5
#define GIIUC_paragraph           0x0b6
#define GIIUC_periodcentered      0x0b7
#define GIIUC_cedilla             0x0b8
#define GIIUC_onesuperior         0x0b9
#define GIIUC_mKuline             0x0ba
#define GIIUC_guillemotright      0x0bb
#define GIIUC_onequarter          0x0bc
#define GIIUC_onehalf             0x0bd
#define GIIUC_threequarters       0x0be
#define GIIUC_questiondown        0x0bf
#define GIIUC_Agrave              0x0c0
#define GIIUC_Aacute              0x0c1
#define GIIUC_Acircumflex         0x0c2
#define GIIUC_Atilde              0x0c3
#define GIIUC_Adiaeresis          0x0c4
#define GIIUC_Aring               0x0c5
#define GIIUC_AE                  0x0c6
#define GIIUC_Ccedilla            0x0c7
#define GIIUC_Egrave              0x0c8
#define GIIUC_Eacute              0x0c9
#define GIIUC_Ecircumflex         0x0ca
#define GIIUC_Ediaeresis          0x0cb
#define GIIUC_Igrave              0x0cc
#define GIIUC_Iacute              0x0cd
#define GIIUC_Icircumflex         0x0ce
#define GIIUC_Idiaeresis          0x0cf
#define GIIUC_ETH                 0x0d0
#define GIIUC_Ntilde              0x0d1
#define GIIUC_Ograve              0x0d2
#define GIIUC_Oacute              0x0d3
#define GIIUC_Ocircumflex         0x0d4
#define GIIUC_Otilde              0x0d5
#define GIIUC_Odiaeresis          0x0d6
#define GIIUC_multiply            0x0d7
#define GIIUC_Ooblique            0x0d8
#define GIIUC_Ugrave              0x0d9
#define GIIUC_Uacute              0x0da
#define GIIUC_Ucircumflex         0x0db
#define GIIUC_Udiaeresis          0x0dc
#define GIIUC_Yacute              0x0dd
#define GIIUC_THORN               0x0de
#define GIIUC_ssharp              0x0df
#define GIIUC_agrave              0x0e0
#define GIIUC_aacute              0x0e1
#define GIIUC_acircumflex         0x0e2
#define GIIUC_atilde              0x0e3
#define GIIUC_adiaeresis          0x0e4
#define GIIUC_aring               0x0e5
#define GIIUC_ae                  0x0e6
#define GIIUC_ccedilla            0x0e7
#define GIIUC_egrave              0x0e8
#define GIIUC_eacute              0x0e9
#define GIIUC_ecircumflex         0x0ea
#define GIIUC_ediaeresis          0x0eb
#define GIIUC_igrave              0x0ec
#define GIIUC_iacute              0x0ed
#define GIIUC_icircumflex         0x0ee
#define GIIUC_idiaeresis          0x0ef
#define GIIUC_eth                 0x0f0
#define GIIUC_ntilde              0x0f1
#define GIIUC_ograve              0x0f2
#define GIIUC_oacute              0x0f3
#define GIIUC_ocircumflex         0x0f4
#define GIIUC_otilde              0x0f5
#define GIIUC_odiaeresis          0x0f6
#define GIIUC_division            0x0f7
#define GIIUC_oslash              0x0f8
#define GIIUC_ugrave              0x0f9
#define GIIUC_uacute              0x0fa
#define GIIUC_ucircumflex         0x0fb
#define GIIUC_udiaeresis          0x0fc
#define GIIUC_yacute              0x0fd
#define GIIUC_thorn               0x0fe
#define GIIUC_ydiaeresis          0x0ff

#endif /* _GGI_KEYBOARD_H */
