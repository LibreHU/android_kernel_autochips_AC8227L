/*
 * AC8227L second USB port (stock "usb21"): host only. The stock usb21 has no gadget code; the musb
 * core copy still calls the gadget hooks of usb20, so they are empty here (renamed h_* by
 * h_rename.h like the rest of usb21).
 */
#include <linux/interrupt.h>
#include "musb_core.h"
#include "musb_gadget.h"

irqreturn_t musb_g_ep0_irq(struct musb *musb)
{
	return IRQ_NONE;
}

void musb_g_tx(struct musb *musb, u8 epnum)
{
}

void musb_g_rx(struct musb *musb, u8 epnum)
{
}

void musb_g_reset(struct musb *musb)
{
}

void musb_g_suspend(struct musb *musb)
{
}

void musb_g_resume(struct musb *musb)
{
}

void musb_g_wakeup(struct musb *musb)
{
}

void musb_g_disconnect(struct musb *musb)
{
}

int musb_gadget_setup(struct musb *musb)
{
	return 0;
}

void musb_gadget_cleanup(struct musb *musb)
{
}
