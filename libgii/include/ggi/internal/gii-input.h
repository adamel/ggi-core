/* $Id$
******************************************************************************

   libgii inputs
   
   Copyright (C) 2007 Eric Faurot	[eric.faurot@gmail.com]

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

#ifndef _GGI_INTERNAL_GII_INPUT_H
#define _GGI_INTERNAL_GII_INPUT_H

#include <ggi/gii.h>

struct gii_input;
struct gii_source;
struct gii_evqueue;
struct gii_input_reactor;


struct gii_input {
	
	/*
	 * Inputs are logically organized into a tree.
	 */
	struct gii_input *root;
	struct gii_input *parent;
	GG_LIST_ENTRY(gii_input) siblings;

	/*
	 * The queue where events should go. It is shared with all
	 * inputs with the same root.
	 */
	struct gii_evqueue *queue;
	
	/*
	 * Doubly linked list of underlying sources that
	 * generate events and post them on the queue.
	 */
	GG_LIST_HEAD(, gii_source)  sources;
	gii_event_mask reqmask;   /* desired events */
	gii_event_mask canmask;   /* possible events */
	
	/*
	 * Input-specific data for the underlying reactor.
	 */
	struct gii_input_reactor *reactor;
};


#endif /*  _GGI_INTERNAL_GII_INPUT_H  */
