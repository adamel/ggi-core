/* $Id$
***************************************************************************

   Event handling for the various X targets.

   Copyright (C) 1997 Jason McMullan  [jmcc@ggi-project.org]
   Copyright (C) 1998 Marcus Sundberg [marcus@ggi-project.org]
   Copyright (C) 1998 Steve Cheng     [steve@ggi-project.org]
   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#include <stdlib.h>
#include <string.h>
#ifdef HAVE_SYS_SELECT_H
#include <sys/select.h>
#endif
#ifdef HAVE_STRINGS_H
#include <strings.h>
#endif
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

#include <ggi/internal/ggi-dl.h>
#define WANT__NewEvent
#include "../common/evqueue.inc"

#include <X11/cursorfont.h>

#define LATIN_KEY(n)  (n)

static uint32 translate_key(KeySym sym)
{
	if (sym < 256) {  /* Latin1 - map through */
		return LATIN_KEY(sym);
	}
		
	switch(sym) { 
		case XK_VoidSymbol: return GGI_KEY_VOID;

		case XK_BackSpace : return GGI_KV_BackSpace;
		case XK_Tab       : return GGI_KV_Tab;
		case XK_Clear	  : return GGI_KEY_CLEAR;
		case XK_Linefeed  : return GGI_KV_Linefeed;
		case XK_Return    : return GGI_KV_Return;
		case XK_Pause	  : return GGI_KEY_PAUSE;
		case XK_Scroll_Lock: return GGI_KEY_SCROLLLOCK;
		case XK_Sys_Req   : return GGI_KEY_SYSREQ;
		case XK_Escape  : return GGI_KV_Escape;
		case XK_Delete	: return GGI_KV_Delete;

		/* Japanese Language shifts not yet */

		/* Cursor control & motion */
		case XK_Home	: return GGI_KEY_HOME;
		case XK_Left    : return GGI_KEY_LEFT;
		case XK_Up      : return GGI_KEY_UP;
		case XK_Right   : return GGI_KEY_RIGHT;
		case XK_Down    : return GGI_KEY_DOWN;
		case XK_Prior	: return GGI_KEY_PGUP;
		case XK_Next	: return GGI_KEY_PGDN;
/* 
 * An el cheapo backdoor. Immediately kills the program when End
 * is pressed. Could be useful when XF86DGA program hangs, but
 * won't work most of the time because the hung program probably
 * won't be reading any input.
 */
		case XK_End	:
#if defined(GGI_DGA_TARGET) && defined(DGA_ABORT_HOTKEY)
		ggiPanic("display-XF86DGA: Abort hotkey pressed\n");
#else
		return GGI_KEY_END;
#endif
		case XK_Begin	: return GGI_KEY_BEGIN;

		/* Misc Functions */
		case XK_Select	: return GGI_KEY_SELECT;
		case XK_Print	: return GGI_KEY_PRINTSCREEN;
		case XK_Execute	: return GGI_KEY_EXECUTE;
		case XK_Insert	: return GGI_KEY_INSERT;
		case XK_Undo	: return GGI_KEY_UNDO;
		case XK_Redo	: return GGI_KEY_REDO;
		case XK_Menu	: return GGI_KEY_MENU;
		case XK_Cancel	: return GGI_KEY_CANCEL;
		case XK_Find	: return GGI_KEY_FIND;
		case XK_Help	: return GGI_KEY_HELP;
		case XK_Break	: return GGI_KEY_BREAK;
		case XK_Mode_switch : return GGI_KEY_MODESWITCH;
		case XK_Num_Lock: return GGI_KEY_NUMLOCK;

		/* Keypad Functions */

		case XK_KP_Space : return GGI_KEY_PSPACE;
		case XK_KP_Tab	 : return GGI_KEY_PTAB;
		case XK_KP_Enter : return GGI_KEY_PENTER;
		case XK_KP_F1	 : return GGI_KEY_PF1;
		case XK_KP_F2	 : return GGI_KEY_PF2;
		case XK_KP_F3	 : return GGI_KEY_PF2;
		case XK_KP_F4	 : return GGI_KEY_PF4;
		case XK_KP_Home	 : return GGI_KEY_P7;
		case XK_KP_Left  : return GGI_KEY_P4;
		case XK_KP_Up	 : return GGI_KEY_P8;
		case XK_KP_Right : return GGI_KEY_P6;
		case XK_KP_Down  : return GGI_KEY_P2;
		case XK_KP_Prior : return GGI_KEY_P9;
		case XK_KP_Next	 : return GGI_KEY_P3;
		case XK_KP_End	 : return GGI_KEY_P1;
		case XK_KP_Begin : return GGI_KEY_PBEGIN;
		case XK_KP_Insert: return GGI_KEY_PINSERT;
		case XK_KP_Delete: return GGI_KEY_PDOT;
		case XK_KP_Equal : return GGI_KEY_PEQUAL;
		case XK_KP_Multiply : return GGI_KEY_PSTAR;
		case XK_KP_Add	    : return GGI_KEY_PPLUS;
		case XK_KP_Separator: return GGI_KEY_PSEPARATOR;
		case XK_KP_Subtract : return GGI_KEY_PMINUS;
		case XK_KP_Decimal  : return GGI_KEY_PDOT;
		case XK_KP_Divide: return GGI_KEY_PSLASH;

		case XK_KP_0	: return GGI_KEY_P0;
		case XK_KP_1	: return GGI_KEY_P1;
		case XK_KP_2	: return GGI_KEY_P2;
		case XK_KP_3	: return GGI_KEY_P3;
		case XK_KP_4	: return GGI_KEY_P4;
		case XK_KP_5	: return GGI_KEY_P5;
		case XK_KP_6	: return GGI_KEY_P6;
		case XK_KP_7	: return GGI_KEY_P7;
		case XK_KP_8	: return GGI_KEY_P8;
		case XK_KP_9	: return GGI_KEY_P9;

		/* function keys */
		case XK_F1	: return GGI_KEY_F1;
		case XK_F2	: return GGI_KEY_F2;
		case XK_F3	: return GGI_KEY_F3;
		case XK_F4	: return GGI_KEY_F4;
		case XK_F5	: return GGI_KEY_F5;
		case XK_F6	: return GGI_KEY_F6;
		case XK_F7	: return GGI_KEY_F7;
		case XK_F8	: return GGI_KEY_F8;
		case XK_F9	: return GGI_KEY_F9;
		case XK_F10	: return GGI_KEY_F10;
		case XK_F11	: return GGI_KEY_F11;
		case XK_F12	: return GGI_KEY_F12;
		case XK_F13	: return GGI_KEY_F13;
		case XK_F14	: return GGI_KEY_F14;
		case XK_F15	: return GGI_KEY_F15;
		case XK_F16	: return GGI_KEY_F16;
		case XK_F17	: return GGI_KEY_F17;
		case XK_F18	: return GGI_KEY_F18;
		case XK_F19	: return GGI_KEY_F19;
		case XK_F20	: return GGI_KEY_F20;
		case XK_F21	: return GGI_KEY_F21;
		case XK_F22	: return GGI_KEY_F22;
		case XK_F23	: return GGI_KEY_F23;
		case XK_F24	: return GGI_KEY_F24;
		case XK_F25	: return GGI_KEY_F25;
		case XK_F26	: return GGI_KEY_F26;
		case XK_F27	: return GGI_KEY_F27;
		case XK_F28	: return GGI_KEY_F28;
		case XK_F29	: return GGI_KEY_F29;
		case XK_F30	: return GGI_KEY_F30;
		case XK_F31	: return GGI_KEY_F31;
		case XK_F32	: return GGI_KEY_F32;
		case XK_F33	: return GGI_KEY_F33;
		case XK_F34	: return GGI_KEY_F34;
		case XK_F35	: return GGI_KEY_F35;
		
		/* Modifiers */

		case XK_Shift_L   : return GGI_KEY_SHIFTL;
		case XK_Shift_R   : return GGI_KEY_SHIFTR;
		case XK_Control_L : return GGI_KEY_CTRLL;
		case XK_Control_R : return GGI_KEY_CTRLR;
		case XK_Caps_Lock : return GGI_KEY_CAPSLOCK;
		case XK_Shift_Lock: return GGI_KEY_SHIFTLOCK;

		case XK_Meta_L : return GGI_KEY_ALTL;
		case XK_Meta_R : return GGI_KEY_ALTR;
		case XK_Alt_L  : return GGI_KEY_ALTL;
		case XK_Alt_R  : return GGI_KEY_ALTR;
		case XK_Super_L: return GGI_KEY_SUPERL;
		case XK_Super_R: return GGI_KEY_SUPERR;
		case XK_Hyper_L: return GGI_KEY_HYPERL;
		case XK_Hyper_R: return GGI_KEY_HYPERR;

		/* ISO 9995 Function and Modifier Keys missing */
		/* 3270 Terminal Keys missing */

#ifdef XK_LATIN2
		case XK_Aogonek		: return 0x0104;
		case XK_breve		: return 0x02D8;
		case XK_Lstroke		: return 0x0141;
		case XK_Lcaron		: return 0x013D;
		case XK_Sacute		: return 0x015A;
		case XK_Scaron		: return 0x0160;
		case XK_Scedilla	: return 0x015E;
		case XK_Tcaron		: return 0x0164;
		case XK_Zacute		: return 0x0179;
		case XK_Zcaron		: return 0x017D;
		case XK_Zabovedot	: return 0x017B;
		case XK_aogonek		: return 0x0105;
		case XK_ogonek		: return 0x02DB;
		case XK_lstroke		: return 0x0142;
		case XK_lcaron		: return 0x013E;
		case XK_sacute		: return 0x015B;
		case XK_caron		: return 0x02C7;
		case XK_scaron		: return 0x0161;
		case XK_scedilla	: return 0x015F;
		case XK_tcaron		: return 0x0165;
		case XK_zacute		: return 0x017A;
		case XK_doubleacute	: return 0x02DD;
		case XK_zcaron		: return 0x017E;
		case XK_zabovedot	: return 0x017C;
		case XK_Racute		: return 0x0154;
		case XK_Abreve		: return 0x0102;
		case XK_Lacute		: return 0x0139;
		case XK_Cacute		: return 0x0106;
		case XK_Ccaron		: return 0x010C;
		case XK_Eogonek		: return 0x0118;
		case XK_Ecaron		: return 0x011A;
		case XK_Dcaron		: return 0x010E;
		case XK_Dstroke		: return 0x0110;
		case XK_Nacute		: return 0x0143;
		case XK_Ncaron		: return 0x0147;
		case XK_Odoubleacute	: return 0x0150;
		case XK_Rcaron		: return 0x0158;
		case XK_Uring		: return 0x016E;
		case XK_Udoubleacute	: return 0x0170;
		case XK_Tcedilla	: return 0x0162;
		case XK_racute		: return 0x0155;
		case XK_abreve		: return 0x0103;
		case XK_lacute		: return 0x013A;
		case XK_cacute		: return 0x0107;
		case XK_ccaron		: return 0x010D;
		case XK_eogonek		: return 0x0119;
		case XK_ecaron		: return 0x011B;
		case XK_dcaron		: return 0x010F;
		case XK_dstroke		: return 0x0111;
		case XK_nacute		: return 0x0144;
		case XK_ncaron		: return 0x0148;
		case XK_odoubleacute	: return 0x0151;
		case XK_udoubleacute	: return 0x0171;
		case XK_rcaron		: return 0x0159;
		case XK_uring		: return 0x016F;
		case XK_tcedilla	: return 0x0163;
		case XK_abovedot	: return 0x02D9;
#endif /* XK_LATIN2 */

#ifdef XK_LATIN3
		case XK_Hstroke		: return 0x0126;
		case XK_Hcircumflex	: return 0x0124;
		case XK_Iabovedot	: return 0x0130;
		case XK_Gbreve		: return 0x011E;
		case XK_Jcircumflex	: return 0x0134;
		case XK_hstroke		: return 0x0127;
		case XK_hcircumflex	: return 0x0125;
		case XK_idotless	: return 0x0131;
		case XK_gbreve		: return 0x011F;
		case XK_jcircumflex	: return 0x0135;
		case XK_Cabovedot	: return 0x010A;
		case XK_Ccircumflex	: return 0x0108;
		case XK_Gabovedot	: return 0x0120;
		case XK_Gcircumflex	: return 0x011C;
		case XK_Ubreve		: return 0x016C;
		case XK_Scircumflex	: return 0x015C;
		case XK_cabovedot	: return 0x010B;
		case XK_ccircumflex	: return 0x0109;
		case XK_gabovedot	: return 0x0121;
		case XK_gcircumflex	: return 0x011D;
		case XK_ubreve		: return 0x016D;
		case XK_scircumflex	: return 0x015D;
#endif /* XK_LATIN3 */

#ifdef XK_LATIN4
		case XK_kra		: return 0x0138;
		case XK_Rcedilla	: return 0x0156;
		case XK_Itilde		: return 0x0128;
		case XK_Lcedilla	: return 0x013B;
		case XK_Emacron		: return 0x0112;
		case XK_Gcedilla	: return 0x0122;
		case XK_Tslash		: return 0x0166;
		case XK_rcedilla	: return 0x0157;
		case XK_itilde		: return 0x0129;
		case XK_lcedilla	: return 0x013C;
		case XK_emacron		: return 0x0113;
		case XK_gcedilla	: return 0x0123;
		case XK_tslash		: return 0x0167;
		case XK_ENG		: return 0x014A;
		case XK_eng		: return 0x014B;
		case XK_Amacron		: return 0x0100;
		case XK_Iogonek		: return 0x012E;
		case XK_Eabovedot	: return 0x0116;
		case XK_Imacron		: return 0x012A;
		case XK_Ncedilla	: return 0x0145;
		case XK_Omacron		: return 0x014C;
		case XK_Kcedilla	: return 0x0136;
		case XK_Uogonek		: return 0x0172;
		case XK_Utilde		: return 0x0168;
		case XK_Umacron		: return 0x016A;
		case XK_amacron		: return 0x0101;
		case XK_iogonek		: return 0x012F;
		case XK_eabovedot	: return 0x0117;
		case XK_imacron		: return 0x012B;
		case XK_ncedilla	: return 0x0146;
		case XK_omacron		: return 0x014D;
		case XK_kcedilla	: return 0x0137;
		case XK_uogonek		: return 0x0173;
		case XK_utilde		: return 0x0169;
		case XK_umacron		: return 0x016B;
#endif /* XK_LATIN4 */

#ifdef XK_KATAKANA
		case XK_overline		: break;
		case XK_kana_fullstop		: break;
		case XK_kana_openingbracket	: break;
		case XK_kana_closingbracket	: break;
		case XK_kana_comma		: break;
		case XK_kana_conjunctive	: return 0x30FB;
		case XK_kana_WO			: return 0x30F2;
		case XK_kana_a			: return 0x30A1;
		case XK_kana_i			: return 0x30A3;
		case XK_kana_u			: return 0x30A5;
		case XK_kana_e			: return 0x30A7;
		case XK_kana_o			: return 0x30A9;
		case XK_kana_ya			: return 0x30E3;
		case XK_kana_yu			: return 0x30E5;
		case XK_kana_yo			: return 0x30E7;
		case XK_kana_tsu		: return 0x30C3;
		case XK_prolongedsound		: return 0x30FC;
		case XK_kana_A			: return 0x30A2;
		case XK_kana_I			: return 0x30A4;
		case XK_kana_U			: return 0x30A6;
		case XK_kana_E			: return 0x30A8;
		case XK_kana_O			: return 0x30AA;
		case XK_kana_KA			: return 0x30AB;
		case XK_kana_KI			: return 0x30AD;
		case XK_kana_KU			: return 0x30AF;
		case XK_kana_KE			: return 0x30B1;
		case XK_kana_KO			: return 0x30B3;
		case XK_kana_SA			: return 0x30B5;
		case XK_kana_SHI		: break;
		case XK_kana_SU			: return 0x30B9;
		case XK_kana_SE			: return 0x30BB;
		case XK_kana_SO			: return 0x30BD;
		case XK_kana_TA			: return 0x30BF;
		case XK_kana_CHI		: return 0x30C1;
		case XK_kana_TSU		: return 0x30C4;
		case XK_kana_TE			: return 0x30C6;
		case XK_kana_TO			: return 0x30C8;
		case XK_kana_NA			: return 0x30CA;
		case XK_kana_NI			: return 0x30CB;
		case XK_kana_NU			: return 0x30CC;
		case XK_kana_NE			: return 0x30CD;
		case XK_kana_NO			: return 0x30CE;
		case XK_kana_HA			: return 0x30CF;
		case XK_kana_HI			: return 0x30D2;
		case XK_kana_FU			: return 0x30D5;
		case XK_kana_HE			: return 0x30D8;
		case XK_kana_HO			: return 0x30DB;
		case XK_kana_MA			: return 0x30DE;
		case XK_kana_MI			: return 0x30DF;
		case XK_kana_MU			: return 0x30E0;
		case XK_kana_ME			: return 0x30E1;
		case XK_kana_MO			: return 0x30E2;
		case XK_kana_YA			: return 0x30E4;
		case XK_kana_YU			: return 0x30E6;
		case XK_kana_YO			: return 0x30E8;
		case XK_kana_RA			: return 0x30E9;
		case XK_kana_RI			: return 0x30EA;
		case XK_kana_RU			: return 0x30EB;
		case XK_kana_RE			: return 0x30EC;
		case XK_kana_RO			: return 0x30ED;
		case XK_kana_WA			: return 0x30EF;
		case XK_kana_N			: return 0x30F3;
		case XK_voicedsound		: return 0x309B;
		case XK_semivoicedsound		: return 0x309C;
		/* case XK_kana_switch          0xFF7E  Alias for mode_switch */
#endif /* XK_KATAKANA */

#ifdef XK_ARABIC
		case XK_Arabic_comma		: return 0x060C;
		case XK_Arabic_semicolon	: return 0x061B;
		case XK_Arabic_question_mark	: return 0x061F;
		case XK_Arabic_hamza		: return 0x0621;
		case XK_Arabic_maddaonalef	: return 0x0622;
		case XK_Arabic_hamzaonalef	: return 0x0623;
		case XK_Arabic_hamzaonwaw	: return 0x0624;
		case XK_Arabic_hamzaunderalef	: return 0x0625;
		case XK_Arabic_hamzaonyeh	: return 0x0626;
		case XK_Arabic_alef		: return 0x0627;
		case XK_Arabic_beh		: return 0x0628;
		case XK_Arabic_tehmarbuta	: return 0x0629;
		case XK_Arabic_teh		: return 0x062a;
		case XK_Arabic_theh		: return 0x062b;
		case XK_Arabic_jeem		: return 0x062c;
		case XK_Arabic_hah		: return 0x062d;
		case XK_Arabic_khah		: return 0x062e;
		case XK_Arabic_dal		: return 0x062f;
		case XK_Arabic_thal		: return 0x0630;
		case XK_Arabic_ra		: return 0x0631;
		case XK_Arabic_zain		: return 0x0632;
		case XK_Arabic_seen		: return 0x0633;
		case XK_Arabic_sheen		: return 0x0634;
		case XK_Arabic_sad		: return 0x0635;
		case XK_Arabic_dad		: return 0x0636;
		case XK_Arabic_tah		: return 0x0637;
		case XK_Arabic_zah		: return 0x0638;
		case XK_Arabic_ain		: return 0x0639;
		case XK_Arabic_ghain		: return 0x063A;
		case XK_Arabic_tatweel		: return 0x0640;
		case XK_Arabic_feh		: return 0x0641;
		case XK_Arabic_qaf		: return 0x0642;
		case XK_Arabic_kaf		: return 0x0643;
		case XK_Arabic_lam		: return 0x0644;
		case XK_Arabic_meem		: return 0x0645;
		case XK_Arabic_noon		: return 0x0646;
		case XK_Arabic_ha		: return 0x0647;
		case XK_Arabic_waw		: return 0x0648;
		case XK_Arabic_alefmaksura	: return 0x0649;
		case XK_Arabic_yeh		: return 0x064A;
		case XK_Arabic_fathatan		: return 0x064B;
		case XK_Arabic_dammatan		: return 0x064C;
		case XK_Arabic_kasratan		: return 0x064D;
		case XK_Arabic_fatha		: return 0x064E;
		case XK_Arabic_damma		: return 0x064F;
		case XK_Arabic_kasra		: return 0x0650;
		case XK_Arabic_shadda		: return 0x0651;
		case XK_Arabic_sukun		: return 0x0652;
		/* case XK_Arabic_switch        0xFF7E  Alias for mode_switch */
#endif /* XK_ARABIC */

#ifdef XK_CYRILLIC
		case XK_Serbian_dje	: return 0x0452;
		case XK_Macedonia_gje	: return 0x0453;
		case XK_Cyrillic_io	: return 0x0451;
		case XK_Ukrainian_ie	: return 0x0458;
		case XK_Macedonia_dse	: return 0x0455;
		case XK_Ukrainian_i	: return 0x0456;
		case XK_Ukrainian_yi	: return 0x0457;
		case XK_Cyrillic_je	: return 0x0454;
		case XK_Cyrillic_lje	: return 0x0459;
		case XK_Cyrillic_nje	: return 0x045A;
		case XK_Serbian_tshe	: return 0x045B;
		case XK_Macedonia_kje	: return 0x045C;
		case XK_Byelorussian_shortu : return 0x045E;
		case XK_Cyrillic_dzhe	: return 0x045F;
		case XK_numerosign	: return 0x2116;
		case XK_Serbian_DJE	: return 0x0402;
		case XK_Macedonia_GJE	: return 0x0403;
		case XK_Cyrillic_IO	: return 0x042E;
		case XK_Ukrainian_IE	: return 0x0404;
		case XK_Macedonia_DSE	: return 0x0405;
		case XK_Ukrainian_I	: return 0x0406;
		case XK_Ukrainian_YI	: return 0x0407;
		case XK_Cyrillic_JE	: return 0x0408;
		case XK_Cyrillic_LJE	: return 0x0409;
		case XK_Cyrillic_NJE	: return 0x040A;
		case XK_Serbian_TSHE	: return 0x040B;
		case XK_Macedonia_KJE	: return 0x040C;
		case XK_Byelorussian_SHORTU	: return 0x040E;
		case XK_Cyrillic_DZHE	: return 0x040F;
		case XK_Cyrillic_yu	: return 0x044E;
		case XK_Cyrillic_a	: return 0x0430;
		case XK_Cyrillic_be	: return 0x0431;
		case XK_Cyrillic_tse	: return 0x0446;
		case XK_Cyrillic_de	: return 0x0434;
		case XK_Cyrillic_ie	: return 0x0435;
		case XK_Cyrillic_ef	: return 0x0444;
		case XK_Cyrillic_ghe	: return 0x0433;
		case XK_Cyrillic_ha	: return 0x0445;
		case XK_Cyrillic_i	: return 0x0438;
		case XK_Cyrillic_shorti	: return 0x0439;
		case XK_Cyrillic_ka	: return 0x043A;
		case XK_Cyrillic_el	: return 0x043B;
		case XK_Cyrillic_em	: return 0x043C;
		case XK_Cyrillic_en	: return 0x043D;
		case XK_Cyrillic_o	: return 0x043E;
		case XK_Cyrillic_pe	: return 0x043F;
		case XK_Cyrillic_ya	: return 0x044F;
		case XK_Cyrillic_er	: return 0x0440;
		case XK_Cyrillic_es	: return 0x0441;
		case XK_Cyrillic_te	: return 0x0442;
		case XK_Cyrillic_u	: return 0x0443;
		case XK_Cyrillic_zhe	: return 0x0436;
		case XK_Cyrillic_ve	: return 0x0432;
		case XK_Cyrillic_softsign	: return 0x044C;
		case XK_Cyrillic_yeru	: return 0x044B;
		case XK_Cyrillic_ze	: return 0x0437;
		case XK_Cyrillic_sha	: return 0x0448;
		case XK_Cyrillic_e	: return 0x044D;
		case XK_Cyrillic_shcha	: return 0x0449;
		case XK_Cyrillic_che	: return 0x0447;
		case XK_Cyrillic_hardsign	: return 0x044A;

		case XK_Cyrillic_YU	: return 0x0401;
		case XK_Cyrillic_A	: return 0x0410;
		case XK_Cyrillic_BE	: return 0x0411;
		case XK_Cyrillic_TSE	: return 0x0426;
		case XK_Cyrillic_DE	: return 0x0414;
		case XK_Cyrillic_IE	: return 0x0415;
		case XK_Cyrillic_EF	: return 0x0424;
		case XK_Cyrillic_GHE	: return 0x0413;
		case XK_Cyrillic_HA	: return 0x0425;
		case XK_Cyrillic_I	: return 0x0418;
		case XK_Cyrillic_SHORTI	: return 0x0419;
		case XK_Cyrillic_KA	: return 0x041A;
		case XK_Cyrillic_EL	: return 0x041B;
		case XK_Cyrillic_EM	: return 0x041C;
		case XK_Cyrillic_EN	: return 0x041D;
		case XK_Cyrillic_O	: return 0x041E;
		case XK_Cyrillic_PE	: return 0x041F;
		case XK_Cyrillic_YA	: return 0x042F;
		case XK_Cyrillic_ER	: return 0x0420;
		case XK_Cyrillic_ES	: return 0x0421;
		case XK_Cyrillic_TE	: return 0x0422;
		case XK_Cyrillic_U	: return 0x0423;
		case XK_Cyrillic_ZHE	: return 0x0416;
		case XK_Cyrillic_VE	: return 0x0412;
		case XK_Cyrillic_SOFTSIGN	: return 0x042C;
		case XK_Cyrillic_YERU	: return 0x042B;
		case XK_Cyrillic_ZE	: return 0x0417;
		case XK_Cyrillic_SHA	: return 0x0428;
		case XK_Cyrillic_E	: return 0x042D;
		case XK_Cyrillic_SHCHA	: return 0x0429;
		case XK_Cyrillic_CHE	: return 0x0427;
		case XK_Cyrillic_HARDSIGN	: return 0x042A;
#endif

		/* Technical, Special missing*/

		case XK_Greek_ALPHAaccent	: return 0x0386;
		case XK_Greek_EPSILONaccent	: return 0x0388;
		case XK_Greek_ETAaccent		: return 0x0389;
		case XK_Greek_IOTAaccent	: return 0x038A;
		case XK_Greek_IOTAdiaeresis	: return 0x03AA;
		case XK_Greek_OMICRONaccent	: return 0x038C;
		case XK_Greek_UPSILONaccent	: return 0x038E;
		case XK_Greek_UPSILONdieresis	: return 0x03AB;
		case XK_Greek_OMEGAaccent	: return 0x038F;
		case XK_Greek_accentdieresis	: return 0x0385;
		case XK_Greek_horizbar		: return 0x2015;
		case XK_Greek_alphaaccent	: return 0x03AC;
		case XK_Greek_epsilonaccent	: return 0x03AD;
		case XK_Greek_etaaccent		: return 0x03AE;
		case XK_Greek_iotaaccent	: return 0x03AF;
		case XK_Greek_iotadieresis	: return 0x03CA;
		case XK_Greek_iotaaccentdieresis: return 0x0390;
		case XK_Greek_omicronaccent	: return 0x03CC;
		case XK_Greek_upsilonaccent	: return 0x03CD;
		case XK_Greek_upsilondieresis	: return 0x03CB;
		case XK_Greek_upsilonaccentdieresis: return 0x03B0;
		case XK_Greek_omegaaccent	: return 0x03CE;
		case XK_Greek_ALPHA		: return 0x0391;
		case XK_Greek_BETA		: return 0x0392;
		case XK_Greek_GAMMA		: return 0x0393;
		case XK_Greek_DELTA		: return 0x0394;
		case XK_Greek_EPSILON		: return 0x0395;
		case XK_Greek_ZETA		: return 0x0396;
		case XK_Greek_ETA		: return 0x0397;
		case XK_Greek_THETA		: return 0x0398;
		case XK_Greek_IOTA		: return 0x0399;
		case XK_Greek_KAPPA		: return 0x039A;
		case XK_Greek_LAMBDA		: return 0x039B;
		case XK_Greek_MU		: return 0x039C;
		case XK_Greek_NU		: return 0x039D;
		case XK_Greek_XI		: return 0x039E;
		case XK_Greek_OMICRON		: return 0x039F;
		case XK_Greek_PI		: return 0x03A0;
		case XK_Greek_RHO		: return 0x03A1;
		case XK_Greek_SIGMA		: return 0x03A3;
		case XK_Greek_TAU		: return 0x03A4;
		case XK_Greek_UPSILON		: return 0x03A5;
		case XK_Greek_PHI		: return 0x03A6;
		case XK_Greek_CHI		: return 0x03A7;
		case XK_Greek_PSI		: return 0x03A8;
		case XK_Greek_OMEGA		: return 0x03A9;
		case XK_Greek_alpha		: return 0x03B1;
		case XK_Greek_beta		: return 0x03B2;
		case XK_Greek_gamma		: return 0x03B3;
		case XK_Greek_delta		: return 0x03B4;
		case XK_Greek_epsilon		: return 0x03B5;
		case XK_Greek_zeta		: return 0x03B6;
		case XK_Greek_eta		: return 0x03B7;
		case XK_Greek_theta		: return 0x03B8;
		case XK_Greek_iota		: return 0x03B9;
		case XK_Greek_kappa		: return 0x03BA;
		case XK_Greek_lambda		: return 0x03BB;
		case XK_Greek_mu		: return 0x03BC;
		case XK_Greek_nu		: return 0x03BD;
		case XK_Greek_xi		: return 0x03BE;
		case XK_Greek_omicron		: return 0x03BF;
		case XK_Greek_pi		: return 0x03C0;
		case XK_Greek_rho		: return 0x03C1;
		case XK_Greek_sigma		: return 0x03C3;
		case XK_Greek_finalsmallsigma	: return 0x03C2;
		case XK_Greek_tau		: return 0x03C4;
		case XK_Greek_upsilon		: return 0x03C5;
		case XK_Greek_phi		: return 0x03C6;
		case XK_Greek_chi		: return 0x03C7;
		case XK_Greek_psi		: return 0x03C8;
		case XK_Greek_omega		: return 0x03C9;
		/* case XK_Greek_switch         0xFF7E  Alias for mode_switch */

		/* Publishing, APL missing*/

#ifdef XK_HEBREW
		case XK_hebrew_doublelowline: return 0x2017;
		case XK_hebrew_aleph	: return 0x05D0;
		case XK_hebrew_bet     	: return 0x05D1;
		case XK_hebrew_gimel	: return 0x05D2;
		case XK_hebrew_dalet	: return 0x05D3;
		case XK_hebrew_he	: return 0x05D4;
		case XK_hebrew_waw	: return 0x05D5;
		case XK_hebrew_zain	: return 0x05D6;
		case XK_hebrew_chet	: return 0x05D7;
		case XK_hebrew_tet	: return 0x05D8;
		case XK_hebrew_yod	: return 0x05D9;
		case XK_hebrew_finalkaph: return 0x05DA;
		case XK_hebrew_kaph	: return 0x05DB;
		case XK_hebrew_lamed	: return 0x05DC;
		case XK_hebrew_finalmem	: return 0x05DD;
		case XK_hebrew_mem	: return 0x05DE;
		case XK_hebrew_finalnun	: return 0x05DF;
		case XK_hebrew_nun	: return 0x05E0;
		case XK_hebrew_samech	: return 0x05E1;
		case XK_hebrew_ayin	: return 0x05E2;
		case XK_hebrew_finalpe	: return 0x05E3;
		case XK_hebrew_pe	: return 0x05E4;
		case XK_hebrew_finalzade: return 0x05E5;
		case XK_hebrew_zade	: return 0x05E6;
		case XK_hebrew_qoph	: return 0x05E7;
		case XK_hebrew_resh	: return 0x05E8;
		case XK_hebrew_shin	: return 0x05E9;
		case XK_hebrew_taw	: return 0x05EA;
		/* case XK_Hebrew_switch        0xFF7E  Alias for mode_switch */
#endif
		/* Thai, Korean missing*/

		case XK_space   : return LATIN_KEY(' ');
	}

	return GGI_KEY_VOID;
}

static uint16 translate_modifier(unsigned int state)
{
	uint16 mask = 0;

	if(state & ShiftMask)
		mask |= 1 << GGI_KM_SHIFT;
	
	if(state & ControlMask)
		mask |= 1 << GGI_KM_CTRL;
		
	if(state & Mod1Mask)	/* No name, but it appears to be Alt */
		mask |= 1 << GGI_KM_ALTL;

	return mask;
}

static uint32 translate_button(unsigned int button)
{
	switch(button) {
		case Button1:
			return 1;
		case Button2:
			return 4;
		case Button3:
			return 2;
		case Button4:
			return 8;
		case Button5:
			return 16;
	}
	return 0;
}

/* Use this instead of XLookupKeysym: will handle modifiers */
static KeySym get_keysym(XKeyEvent *event)
{
	char buf[32];	/* We don't care about rebound keys */
	KeySym sym;

	XLookupString(event, buf, 32, &sym, NULL);
	
	return sym;
}

/************************** GGI Functions ***************************/
/* Event Handling */
ggi_event_mask GGI_X_eventpoll(ggi_visual_t vis,ggi_event_mask mask,
			    struct timeval *t)
{
#define BUFFER_SIZE (sizeof(ggi_event)*4)
	
	
#define XlibWaitLock	while(xhook->XLibLock++!=0) \
	{xhook->XLibLock--;_ggi_usleep(1000);}     /* FIXME use spinlocks here !*/
#define	XlibReleaseLock	xhook->XLibLock--

#ifndef GGI_DGA_TARGET	
	KeySym relsyms[RELPTR_NUMKEYS] = RELPTR_KEYS;
	int i;
#endif
	fd_set fds;
	int err,n;
	struct timeval tod,tnew,thelp;
	ggi_event_mask evmask;
	ggi_event ggievent;
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);

	DPRINT_EVENTS("GGIeventpoll(%p,0x%.8x",vis,mask);
	if (t==NULL) {
		DPRINT_EVENTS(",NULL)\n");
	} else {
		DPRINT_EVENTS(",{%d,%d})\n",t->tv_sec,t->tv_usec);
	}

	evmask=_ggiEvQueueSeen(vis,mask);
	if (evmask!=0)  
		return evmask;

	gettimeofday(&tod,NULL);

	do {
		retry:	/* sorry .. I know ... */
		DPRINT_EVENTS("retry:");
		
		XlibWaitLock;
		n=XEventsQueued(xhook->display,QueuedAfterReading);
		XlibReleaseLock;

		if (! n ) {
			/* No event read. Use select(); */
			if (t && ( t->tv_sec<0 ||
				   ( t->tv_sec==0 && t->tv_usec==0) ) )
				break;	/* Fast poll. */
			
			FD_ZERO(&fds);
			FD_SET(LIBGGI_SELECT_FD(vis),&fds);
			if (t) {
				thelp=*t;
				err=select(LIBGGI_SELECT_FD(vis)+1,&fds,NULL,NULL,&thelp);
			} else {
				err=select(LIBGGI_SELECT_FD(vis)+1,&fds,NULL,NULL,NULL);
			}
			
				/* Now update the time remaining. */
			if (t) {
				DPRINT_EVENTS("t before: %ld,%ld",t->tv_sec,t->tv_usec);
				gettimeofday(&tnew,NULL);
				tod.tv_sec-=tnew.tv_sec;tod.tv_usec-=tnew.tv_usec;
				if (tod.tv_usec>0) {tod.tv_usec-=1000000;tod.tv_sec++;}
				t->tv_sec +=tod.tv_sec ;t->tv_usec +=tod.tv_usec ;
				if (t->tv_usec<0) {t->tv_usec+=1000000;t->tv_sec--;}
				tod=tnew;
				DPRINT_EVENTS("t after: %ld,%ld",t->tv_sec,t->tv_usec);
			}
			if (err<0) {
				/* Something bad happened. Break out. */
				if (errno==EINTR) {
					/* Except if it is only the itimer ... */
					DPRINT_EVENTS("GGIeventpoll: select interrupted\n");
					goto retry;
				} else {
					break;
				}
			}
			if (FD_ISSET(LIBGGI_SELECT_FD(vis),&fds)) 
				goto retry;	/* retry ... otherwise it was a timeout. */
		}
		
		while(n--) {
 			XEvent event;

			XlibWaitLock;
			XNextEvent(xhook->display,&event);
			XlibReleaseLock;

			__NewEvent(&ggievent);

			ggievent.any.type=0;

			switch(event.type) { 
			case KeyPress:
			{
				KeySym sym=XLookupKeysym((XKeyEvent*)&event, 0);
				DPRINT_EVENTS("GGIeventpoll: KeyPress\n");
#ifndef GGI_DGA_TARGET
				for (i=0; i < RELPTR_NUMKEYS; i++) {
					if (sym == relsyms[i]) {
						xhook->relptr_keymask &= ~(1<<i);
						break;
					}
				}
				if (xhook->relptr_keymask == 0) {
					if (xhook->relptr) {
						XUngrabPointer(xhook->display, CurrentTime);
						XUndefineCursor(xhook->display,
								xhook->window);
						xhook->relptr=0;
						DPRINT_EVENTS("GGIeventpoll: Using absolute pointerevents\n");
					} else {
						char emptybm[] = {0};
						Pixmap crsrpix;
						XColor nocol;
						Cursor mycrsr;
						crsrpix=XCreateBitmapFromData(xhook->display,
									      xhook->window,
									      emptybm, 1, 1);
						mycrsr=XCreatePixmapCursor(xhook->display,
									   crsrpix, crsrpix,
									   &nocol, &nocol,
									   0, 0);
						XFreePixmap(xhook->display, crsrpix);
						XGrabPointer(xhook->display, xhook->window, 1, 0,
							     GrabModeAsync,
							     GrabModeAsync,
							     xhook->window,
							     mycrsr,
							     CurrentTime);
						XWarpPointer(xhook->display, None,
							     xhook->window,
							     0, 0, 0, 0,
							     xhook->viswidth/2, xhook->visheight/2);
						xhook->relptr=1;
						xhook->oldmousex=xhook->viswidth/2;
						xhook->oldmousey=xhook->visheight/2;
						DPRINT_EVENTS("GGIeventpoll: Using relative pointerevents\n");
					}
				}
#endif /* !GGI_DGA_TARGET */
				ggievent.any.type=evKeyPress;
				XlibWaitLock;
				ggievent.key.sym=translate_key(get_keysym((XKeyEvent*)&event));
				XlibReleaseLock;
				ggievent.key.code=event.xkey.keycode;
				ggievent.key.label=translate_key(sym);
				break;
			}
			case KeyRelease: 
			{
				KeySym sym=XLookupKeysym((XKeyEvent*)&event, 0);
#ifndef GGI_DGA_TARGET
				for (i=0; i < RELPTR_NUMKEYS; i++) {
					if (sym == relsyms[i]) {
						xhook->relptr_keymask |= (1<<i);
						break;
					}
				}
#endif /* !GGI_DGA_TARGET */
				ggievent.any.type=evKeyRelease;
				XlibWaitLock;
				ggievent.key.sym=translate_key(get_keysym((XKeyEvent*)&event));
				XlibReleaseLock;
				ggievent.key.code=event.xkey.keycode;
				ggievent.key.label=translate_key(sym);
				DPRINT_EVENTS("GGIeventpoll: KeyRelease\n"); break;
			}
			case ButtonPress:
				ggievent.any.type=evPtrButtonPress;
				ggievent.pbutton.state=event.xbutton.state;
				ggievent.pbutton.button=translate_button(event.xbutton.button);
				DPRINT_EVENTS("GGIeventpoll: ButtonPress %x,%x\n",event.xbutton.state,ggievent.pbutton.button); 
				break;
			case ButtonRelease:
				ggievent.any.type=evPtrButtonRelease;
				ggievent.pbutton.state=event.xbutton.state;
				ggievent.pbutton.button=translate_button(event.xbutton.button);
				DPRINT_EVENTS("GGIeventpoll: ButtonRelease %x,%x\n",event.xbutton.state,ggievent.pbutton.button); 
				break;
			case MotionNotify:
#ifndef GGI_DGA_TARGET
				if (xhook->relptr) {
					int realmove=0;
					if (!event.xmotion.send_event) {
						ggievent.pmove.x =
							event.xmotion.x-xhook->oldmousex;
						ggievent.pmove.y =
							event.xmotion.y-xhook->oldmousey;
						ggievent.any.type=evPtrRelative;
						realmove=1;
#undef ABS
#define ABS(a) (((a)<0) ? -(a) : (a) )
						if (ABS(xhook->viswidth/2 - event.xmotion.x)
						    > 3 * xhook->viswidth / 8
						    || ABS(xhook->visheight/2 - event.xmotion.y)
						    > 3 * xhook->visheight / 8) {
#undef ABS								
							XEvent event;
							event.type = MotionNotify;
							event.xmotion.display = xhook->display;
							event.xmotion.window = xhook->window;
							event.xmotion.x = xhook->viswidth/2;
							event.xmotion.y = xhook->visheight/2;
							XSendEvent(xhook->display, xhook->window, False, PointerMotionMask, &event);
							XWarpPointer(xhook->display, None,
								     xhook->window,
								     0, 0, 0, 0,
								     xhook->viswidth/2, xhook->visheight/2);
						}
					}
					xhook->oldmousex=event.xmotion.x;
					xhook->oldmousey=event.xmotion.y;
					if (!realmove)
						goto dont_queue_this_event;
				} else {
					ggievent.any.type=evPtrAbsolute;
					ggievent.pmove.x=event.xmotion.x;
					ggievent.pmove.y=event.xmotion.y;
				}
#else
				ggievent.any.type=evPtrRelative;
				ggievent.pmove.x=event.xmotion.x_root;
				ggievent.pmove.y=event.xmotion.y_root;
#endif /* !GGI_DGA_TARGET */
				DPRINT_EVENTS("GGIeventpoll: MouseMove %d,%d\n",
				       ggievent.pmove.x,ggievent.pmove.y); 
				break;
#ifndef GGI_DGA_TARGET
			case Expose:
				ggievent.any.type=evExpose;
				ggievent.expose.x=event.xexpose.x;
				ggievent.expose.y=event.xexpose.y;
				ggievent.expose.w=event.xexpose.width;
				ggievent.expose.h=event.xexpose.height;
				break;
#endif
			default: 
				DPRINT_EVENTS("GGIeventpoll: Other Event (%d)\n",event.type); break;
			}      
			switch(ggievent.any.type) {
			case evKeyPress:
			case evKeyRelease:
				ggievent.any.size=sizeof(ggi_key_event);
				ggievent.key.effect=
					ggievent.key.normal=translate_modifier(event.xkey.state);
				ggievent.key.locked=0;
				ggievent.key.sticky=0;
				break;
			case evPtrButtonPress:
			case evPtrButtonRelease:
				ggievent.any.size=sizeof(ggi_pbutton_event);
				break;
			case evPtrRelative:
#ifndef GGI_DGA_TARGET
			case evPtrAbsolute:
#endif /* !GGI_DGA_TARGET */
				ggievent.any.size=sizeof(ggi_pmove_event);
				break;
#ifndef GGI_DGA_TARGET
			case evExpose:
				ggievent.any.size=sizeof(ggi_expose_event);
#endif
			}
			if (ggievent.any.type) _ggiEvQueueAdd(vis,&ggievent);
			evmask = _ggiEvQueueSeen(vis,mask);
#ifndef GGI_DGA_TARGET
			dont_queue_this_event:
			/* "ANSI C forbids label at end of compound statement"
			   Well, this makes GCC happy at least... */
			{};
#endif /* !GGI_DGA_TARGET */
		}
	} while (evmask==0);

	return evmask;
}

int GGI_X_eventread(ggi_visual_t vis,ggi_event *ev,ggi_event_mask mask)
{
	/* Block if we don't have anything queued... */
	GGI_X_eventpoll(vis,mask,NULL);
	return _ggiEvQueueRelease(vis,ev,mask);
}
