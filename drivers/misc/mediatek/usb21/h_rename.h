/*
 * AC8227L second USB port (stock "usb21"): this header is force-included in every usb21 file
 * (-include, see Makefile). It renames the global symbols of the usb20 copy so that port 1 links
 * beside port 0, as the stock kernel does with its "h_" prefix (h_mtk_musb, h_musb_interrupt...).
 * List: the global symbols of drivers/misc/mediatek/usb20/built-in.o (System.map of r64) that the
 * usb21 files use. List made from System.map (r64) address ranges of usb20; tools/usb21/mk_usb21.py makes the copies.
 */
#ifndef __USB21_RENAME_H__
#define __USB21_RENAME_H__

/* CarPlay role switch is a port 0 feature only */
#undef CONFIG_ATC_CARPLAY_FEATURE

#define Charger_Detect_Init h_Charger_Detect_Init
#define Charger_Detect_Release h_Charger_Detect_Release
#define USB_DMA_address h_USB_DMA_address
#define USB_DMA_status h_USB_DMA_status
#define apple h_apple
#define carplay_resume h_carplay_resume
#define carplay_suspend h_carplay_suspend
#define carplay_suspend_flag h_carplay_suspend_flag
#define carplay_work h_carplay_work
#define delay_time h_delay_time
#define delay_time1 h_delay_time1
#define dev_attr_cmode h_dev_attr_cmode
#define dev_attr_saving h_dev_attr_saving
#define dma_controller_create h_dma_controller_create
#define dma_controller_destroy h_dma_controller_destroy
#define dma_controller_irq h_dma_controller_irq
#define dts_np h_dts_np
#define dumpTime h_dumpTime
#define enable_phy_clock h_enable_phy_clock
#define ep_config_from_table_for_host h_ep_config_from_table_for_host
#define g_carplay_setalt h_g_carplay_setalt
#define getCarplayConnectStatus h_getCarplayConnectStatus
#define interruptTime h_interruptTime
#define is_saving_mode h_is_saving_mode
#define is_switch_charger h_is_switch_charger
#define kernel_init_done h_kernel_init_done
#define mt_usb_check_reconnect h_mt_usb_check_reconnect
#define mt_usb_connect h_mt_usb_connect
#define mt_usb_disconnect h_mt_usb_disconnect
#define mt_usb_get_vbus_status h_mt_usb_get_vbus_status
#define mt_usb_iddig_int h_mt_usb_iddig_int
#define mt_usb_init_drvvbus h_mt_usb_init_drvvbus
#define mt_usb_is_device h_mt_usb_is_device
#define mt_usb_otg_init h_mt_usb_otg_init
#define mt_usb_set_vbus h_mt_usb_set_vbus
#define mtk_musb h_mtk_musb
#define mtk_usb_power h_mtk_usb_power
#define musb_alloc_request h_musb_alloc_request
#define musb_connect_legacy h_musb_connect_legacy
#define musb_debug h_musb_debug
#define musb_dma_completion h_musb_dma_completion
#define musb_driver_name h_musb_driver_name
#define musb_ep_restart h_musb_ep_restart
#define musb_fake_CDP h_musb_fake_CDP
#define musb_fake_disc h_musb_fake_disc
#define musb_force_on h_musb_force_on
#define musb_free_request h_musb_free_request
#define musb_g_disconnect h_musb_g_disconnect
#define musb_g_ep0_irq h_musb_g_ep0_irq
#define musb_g_ep0_ops h_musb_g_ep0_ops
#define musb_g_giveback h_musb_g_giveback
#define musb_g_reset h_musb_g_reset
#define musb_g_resume h_musb_g_resume
#define musb_g_rx h_musb_g_rx
#define musb_g_suspend h_musb_g_suspend
#define musb_g_tx h_musb_g_tx
#define musb_g_wakeup h_musb_g_wakeup
#define musb_gadget_cleanup h_musb_gadget_cleanup
#define musb_gadget_setup h_musb_gadget_setup
#define musb_generic_disable h_musb_generic_disable
#define musb_get_id h_musb_get_id
#define musb_h_ep0_irq h_musb_h_ep0_irq
#define musb_h_flush_rxfifo h_musb_h_flush_rxfifo
#define musb_h_pre_disable h_musb_h_pre_disable
#define musb_hc_driver h_musb_hc_driver
#define musb_hnp_stop h_musb_hnp_stop
#define musb_host_alloc_ep_fifo h_musb_host_alloc_ep_fifo
#define musb_host_dynamic_fifo h_musb_host_dynamic_fifo
#define musb_host_dynamic_fifo_usage_msk h_musb_host_dynamic_fifo_usage_msk
#define musb_host_free_ep_fifo h_musb_host_free_ep_fifo
#define musb_host_rx h_musb_host_rx
#define musb_host_tx h_musb_host_tx
#define musb_hub_control h_musb_hub_control
#define musb_hub_status_data h_musb_hub_status_data
#define musb_interrupt h_musb_interrupt
#define musb_is_shutting h_musb_is_shutting
#define musb_load_testpacket h_musb_load_testpacket
#define musb_platform_reset h_musb_platform_reset
#define musb_put_id h_musb_put_id
#define musb_read_fifo h_musb_read_fifo
#define musb_removed h_musb_removed
#define musb_root_disconnect h_musb_root_disconnect
#define musb_session_restart h_musb_session_restart
#define musb_speed h_musb_speed
#define musb_start h_musb_start
#define musb_stop h_musb_stop
#define musb_sync_with_bat h_musb_sync_with_bat
#define musb_uart_debug h_musb_uart_debug
#define musb_write_fifo h_musb_write_fifo
#define otg_state h_otg_state
#define pinctrl_drvvbus h_pinctrl_drvvbus
#define pinctrl_drvvbus_high h_pinctrl_drvvbus_high
#define pinctrl_drvvbus_low h_pinctrl_drvvbus_low
#define pinctrl_iddig h_pinctrl_iddig
#define pmic_chrdet_int_en h_pmic_chrdet_int_en
#define register_usb_hal_disconnect_check h_register_usb_hal_disconnect_check
#define setCarplayConnectStatus h_setCarplayConnectStatus
#define startCarplayWork h_startCarplayWork
#define sw_deboun_time h_sw_deboun_time
#define switch_int_to_device h_switch_int_to_device
#define switch_int_to_host h_switch_int_to_host
#define switch_int_to_host_and_mask h_switch_int_to_host_and_mask
#define usb0main_clk h_usb0main_clk
#define usb0mcu_clk h_usb0mcu_clk
#define usb1main_clk h_usb1main_clk
#define usb1mcu_clk h_usb1mcu_clk
#define usb_cable_connected h_usb_cable_connected
#define usb_enable_clock h_usb_enable_clock
#define usb_hal_disconnect_check h_usb_hal_disconnect_check
#define usb_io_lock h_usb_io_lock
#define usb_irq_number h_usb_irq_number
#define usb_irq_number1 h_usb_irq_number1
#define usb_phy_base h_usb_phy_base
#define usb_phy_context_restore h_usb_phy_context_restore
#define usb_phy_context_save h_usb_phy_context_save
#define usb_phy_poweron h_usb_phy_poweron
#define usb_phy_recover h_usb_phy_recover
#define usb_phy_savecurrent h_usb_phy_savecurrent
#define usb_pre_clock h_usb_pre_clock
#define usbslv_clk h_usbslv_clk
#define writeTime h_writeTime

#endif
