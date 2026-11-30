// SPDX-License-Identifier: GPL-2.0

#include <asm/mach/arch.h>

static const char *const s5l8920x_dt_compat[] __initconst = {
	"apple,s5l8920x",
	"apple,n88ap",
	NULL
};

DT_MACHINE_START(S5L8920X, "Apple S5L8920X")
	.dt_compat	= s5l8920x_dt_compat,
MACHINE_END
