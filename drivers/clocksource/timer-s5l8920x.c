#include <linux/clockchips.h>
#include <linux/clocksource.h>
#include <linux/console.h>
#include <linux/font.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/serial_core.h>
#include <asm/early_ioremap.h>
#include <asm/mach/arch.h>
#include <asm/mach/map.h>

static void __iomem *timer_base;

static u64 s5l8920x_timer_read(struct clocksource *cs)
{
	u32 hi, lo;

	do {
		hi = readl_relaxed(timer_base + 0x1004);
		lo = readl_relaxed(timer_base + 0x1000);
	} while (hi != readl_relaxed(timer_base + 0x1004));

	return ((u64)hi << 32) | lo;
}

static struct clocksource s5l8920x_cs = {
	.name	= "s5l8920x_timer",
	.rating	= 300,
	.read	= s5l8920x_timer_read,
	.mask	= CLOCKSOURCE_MASK(64),
	.flags	= CLOCK_SOURCE_IS_CONTINUOUS,
};

static int s5l8920x_set_next_event(unsigned long delta, struct clock_event_device *evt)
{
	u64 target = s5l8920x_timer_read(NULL) + delta;

	writel_relaxed(0, timer_base + 0x1010);                  /* Disable timer IRQ */
	writel_relaxed((u32)target, timer_base + 0x1008);        /* Match low */
	writel_relaxed((u32)(target >> 32), timer_base + 0x100C);/* Match high */
	writel_relaxed(0x3, timer_base + 0x1010);                /* Clear pending + enable IRQ */
	return 0;
}

static int s5l8920x_shutdown(struct clock_event_device *evt)
{
	writel_relaxed(0x2, timer_base + 0x1010); /* Clear pending & disable IRQ */
	return 0;
}

static struct clock_event_device s5l8920x_ce = {
	.name			= "s5l8920x_tick",
	.features		= CLOCK_EVT_FEAT_ONESHOT,
	.rating			= 300,
	.set_next_event		= s5l8920x_set_next_event,
	.set_state_shutdown	= s5l8920x_shutdown,
	.set_state_oneshot	= s5l8920x_shutdown,
};

static irqreturn_t s5l8920x_timer_irq(int irq, void *dev_id)
{
	struct clock_event_device *evt = dev_id;

	writel_relaxed(0x2, timer_base + 0x1010); /* Ack & disable IRQ */
	evt->event_handler(evt);
	return IRQ_HANDLED;
}
