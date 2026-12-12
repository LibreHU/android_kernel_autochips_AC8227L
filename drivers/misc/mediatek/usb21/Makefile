#
# AC8227L second USB port (stock "usb21", DT "mediatek,mt8127-usb11", 0x11270000, SPI 33).
# A host-only copy of ../usb20 (port 0). Every global symbol is renamed h_* by h_rename.h, as in
# the stock kernel. Regenerate with tools/usb21/mk_usb21.py after a change in usb20.
#
ccflags-y += -include $(srctree)/drivers/misc/mediatek/usb21/h_rename.h
ccflags-y += -I$(srctree)/drivers/misc/mediatek/usb21
ccflags-y += -I$(srctree)/drivers/misc/mediatek/include/mt-plat

obj-$(CONFIG_MTK_USB21) += h_musb_hdrc.o h_usb20.o h_usb20_phy.o h_usb20_host.o h_stubs.o
h_musb_hdrc-y := musb_core.o musb_virthub.o musb_host.o musbhsdma.o
