/* $Id$
***************************************************************************

   Convert Linux keysyms into libggi syms and labels

   Copyright (C) 1998  Andrew Apted  [andrew@ggi-project.org]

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

#include <linux/keyboard.h>

static uint32 basic_trans(int sym)
{
	int typ = KTYP(sym);
	int val = KVAL(sym);
	
	switch (typ) {

		case KT_LATIN: 
		case KT_LETTER: 
			return val;

		case KT_FN:
			if (val < 20) {
				return GII_KEY(GII_KT_FN, val+1);
			} else if (val >= 30) {
				return GII_KEY(GII_KT_FN, val-9);
			}
			break;

		case KT_CONS: return GII_KEY(GII_KT_CONS, val);
		case KT_META: return GII_KEY(GII_KT_META, val);

		case KT_SPEC:
		case KT_PAD:
		case KT_CUR:
		case KT_SHIFT: 
			break;

		default:  /* The rest not handled yet */
			return GIIK_VOID;
	}

	switch (sym) {
		case K_HOLE:		return GIIK_VOID;

		case K_FIND:		return GIIK_Home;
		case K_SELECT:		return GIIK_End;
		case K_INSERT:		return GIIK_Insert;
		case K_REMOVE:		return GIIK_Remove;
		case K_PGUP:		return GIIK_PageUp;
		case K_PGDN:		return GIIK_PageDown;
		case K_MACRO:		return GIIK_Macro;
		case K_HELP:		return GIIK_Help;
		case K_DO:		return GIIK_Do;
		case K_PAUSE:		return GIIK_Pause;
		case K_UNDO:		return GIIK_Undo;

		case K_ENTER:		return GIIK_Enter;
		case K_SH_REGS:		return GIIK_ShowRegs;
		case K_SH_MEM:		return GIIK_ShowMem;
		case K_SH_STAT:		return GIIK_ShowStat;
		case K_BREAK:		return GIIK_Break;
		case K_CONS:		return GIIK_LastConsole;
		case K_CAPS:		return GIIK_CapsLock;
		case K_NUM:		return GIIK_NumLock;
		case K_HOLD:		return GIIK_ScrollLock;
		case K_BOOT:		return GIIK_Boot;
		case K_CAPSON:		return GIIK_CapsLock;
		case K_COMPOSE:		return GIIK_Compose;
		case K_SAK:		return GIIK_SAK;

		case K_SCROLLFORW:	return GIIK_ScrollForw;
		case K_SCROLLBACK:	return GIIK_ScrollBack;
		case K_DECRCONSOLE:	return GIIK_PrevConsole;
		case K_INCRCONSOLE:	return GIIK_NextConsole;
		case K_SPAWNCONSOLE:	return GIIK_SpawnConsole;
		case K_BARENUMLOCK:	return GIIK_NumLock;

		case K_P0:		return GIIK_P0;
		case K_P1:		return GIIK_P1;
		case K_P2:		return GIIK_P2;
		case K_P3:		return GIIK_P3;
		case K_P4:		return GIIK_P4;
		case K_P5:		return GIIK_P5;
		case K_P6:		return GIIK_P6;
		case K_P7:		return GIIK_P7;
		case K_P8:		return GIIK_P8;
		case K_P9:		return GIIK_P9;
		case K_PPLUS:		return GIIK_PPlus;
		case K_PMINUS:		return GIIK_PMinus;
		case K_PSTAR:		return GIIK_PStar;
		case K_PSLASH:		return GIIK_PSlash;
		case K_PENTER:		return GIIK_PEnter;
		case K_PCOMMA:		return GIIK_PComma;
		case K_PDOT:		return GIIK_PDot;
		case K_PPLUSMINUS:	return GIIK_PPlusMinus;
		case K_PPARENL:		return GIIK_PParenLeft;
		case K_PPARENR:		return GIIK_PParenRight;

		case K_DOWN:		return GIIK_Down;
		case K_LEFT:		return GIIK_Left;
		case K_RIGHT:		return GIIK_Right;
		case K_UP:		return GIIK_Up;

		case K_ALT:		return GIIK_AltL;
		case K_ALTGR:		return GIIK_AltR;
		case K_SHIFT:
		case K_SHIFTL:		return GIIK_ShiftL;
		case K_SHIFTR:		return GIIK_ShiftR;
		case K_CTRL:
		case K_CTRLL:		return GIIK_CtrlL;
		case K_CTRLR:		return GIIK_CtrlR;
		case K_CAPSSHIFT:	return GIIK_CapsLock;
	}

	/* Undo some Linux braindamage */

	if (sym >= 0x2000) {
		return sym ^ 0xf000;
	}

	return GIIK_VOID;
}
	
static uint32 translate_label(int keysym)
{
	uint32 label = basic_trans(keysym);

	if ((label >= GIIUC_a && label <= GIIUC_a)
	    || (label >= GIIUC_agrave && label <= GIIUC_thorn)) {
		/* Label is always uppercase for letters */
		if (label == GIIUC_Division) {
			/* But this doesn't look like a letter... */
			return label;
		}
		return label - 0x20;
	}

	return label;
}

static uint32 translate_sym(int keysym, int shift)
{
	uint32 sym = basic_trans(keysym);
	
	if (GII_KTYP(sym) == GII_KT_SHIFT) {
		sym &= ~GII_KM_RIGHT;
	}

	return sym;
}

#ifndef DONTWANT_TRANSLATE_SHIFT
static int translate_shift(int shift)
{
	return shift;
}
#endif
