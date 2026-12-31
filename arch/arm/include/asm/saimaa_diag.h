/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __ASM_ARM_SAIMAA_DIAG_H
#define __ASM_ARM_SAIMAA_DIAG_H

#define SAIMAA_FB_PHYS		0x83200000
#define SAIMAA_FB_VIRT		0xc3200000
#define SAIMAA_STRIPE_H		8
#define SAIMAA_STRIDE		2880
#define SAIMAA_STRIPE_BYTES	(SAIMAA_STRIPE_H * SAIMAA_STRIDE)
#define SAIMAA_STRIPE_WORDS	(SAIMAA_STRIPE_BYTES / 4)

#ifndef __ASSEMBLY__
#include <linux/types.h>
void saimaa_diag_mark(int idx, u32 color);
#else
/*
 * Fill one full-width horizontal stripe (8 rows) in the LK framebuffer.
 * The framebuffer is already scanned out by MDP while LK keeps it enabled.
 * Scratch registers must not overlap live values at the call site.
 */
.macro saimaa_mark_phys r_addr, r_cnt, r_val, idx, color
	movw	\r_addr, #:lower16:(SAIMAA_FB_PHYS + (\idx) * SAIMAA_STRIPE_BYTES)
	movt	\r_addr, #:upper16:(SAIMAA_FB_PHYS + (\idx) * SAIMAA_STRIPE_BYTES)
	movw	\r_cnt, #:lower16:SAIMAA_STRIPE_WORDS
	movt	\r_cnt, #:upper16:SAIMAA_STRIPE_WORDS
	movw	\r_val, #:lower16:(\color)
	movt	\r_val, #:upper16:(\color)
9910:
	str	\r_val, [\r_addr], #4
	subs	\r_cnt, \r_cnt, #1
	bne	9910b
.endm

/*
 * Same stripe through the kernel linear mapping.  Requires the temporary
 * 1:1-style section mapping installed by kernel/head.S, and cleans the
 * written cache lines by MVA so the display engine sees the pixels.
 */
.macro saimaa_mark_virt r_addr, r_cnt, r_val, idx, color
	movw	\r_addr, #:lower16:(SAIMAA_FB_VIRT + (\idx) * SAIMAA_STRIPE_BYTES)
	movt	\r_addr, #:upper16:(SAIMAA_FB_VIRT + (\idx) * SAIMAA_STRIPE_BYTES)
	movw	\r_cnt, #:lower16:SAIMAA_STRIPE_WORDS
	movt	\r_cnt, #:upper16:SAIMAA_STRIPE_WORDS
	movw	\r_val, #:lower16:(\color)
	movt	\r_val, #:upper16:(\color)
9920:
	str	\r_val, [\r_addr], #4
	subs	\r_cnt, \r_cnt, #1
	bne	9920b
	movw	\r_addr, #:lower16:(SAIMAA_FB_VIRT + (\idx) * SAIMAA_STRIPE_BYTES)
	movt	\r_addr, #:upper16:(SAIMAA_FB_VIRT + (\idx) * SAIMAA_STRIPE_BYTES)
	movw	\r_cnt, #:lower16:(SAIMAA_STRIPE_BYTES / 32)
	movt	\r_cnt, #:upper16:(SAIMAA_STRIPE_BYTES / 32)
9930:
	mcr	p15, 0, \r_addr, c7, c10, 1
	add	\r_addr, \r_addr, #32
	subs	\r_cnt, \r_cnt, #1
	bne	9930b
	mcr	p15, 0, \r_val, c7, c10, 4
.endm
#endif

#endif /* __ASM_ARM_SAIMAA_DIAG_H */
