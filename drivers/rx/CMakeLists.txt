# SPDX-License-Identifier: Apache-2.0

if(CONFIG_HAS_RENESAS_RX_RDP)
	set(include_dirs
		rdp/src/r_bsp
		rdp/src/r_bsp/board/generic_${CONFIG_SOC_SERIES}
		rdp/src/r_bsp/mcu
		rdp/src/r_bsp/mcu/all
		rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}
		rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}/register_access/gnuc
	)

	set(srcs
		rdp/src/r_bsp/mcu/all/r_bsp_common.c
		rdp/src/r_bsp/mcu/all/r_bsp_cpu.c
		rdp/src/r_bsp/mcu/all/r_bsp_interrupts.c
		rdp/src/r_bsp/mcu/all/r_bsp_locking.c
		rdp/src/r_bsp/mcu/all/r_bsp_software_interrupt.c
		rdp/src/r_bsp/mcu/all/r_rx_intrinsic_functions.c
		rdp/src/r_bsp/mcu/all/mcu_locks.c
		rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}/mcu_clocks.c
		rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}/mcu_init.c
		rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}/mcu_interrupts.c
	)

	zephyr_include_directories(${include_dirs})
	zephyr_library_sources(${srcs})

	# Optional build base on feature configuration
	if(CONFIG_USE_RX_RDP_GPIO)
		zephyr_library_sources(
			rdp/src/r_gpio_rx/src/r_gpio_rx.c
			rdp/src/r_gpio_rx/src/targets/${CONFIG_SOC_SERIES}/r_gpio_${CONFIG_SOC_SERIES}.c
		)
		zephyr_include_directories(rdp/src/r_gpio_rx)
	endif()

	if(CONFIG_USE_RX_RDP_MPC)
		zephyr_library_sources(
			rdp/src/r_mpc_rx/src/r_mpc_rx.c
		)
		zephyr_include_directories(rdp/src/r_mpc_rx)
	endif()

	if(CONFIG_USE_RX_RDP_SCI_UART)
		zephyr_include_directories(
			rdp/src/r_byteq
			rdp/src/r_byteq/src
			rdp/src/r_sci_rx
			rdp/src/r_sci_rx/src
			rdp/src/r_sci_rx/src/targets/${CONFIG_SOC_SERIES}
		)
		zephyr_library_sources(
			rdp/src/r_sci_rx/src/r_sci_rx.c
			rdp/src/r_sci_rx/src/targets/${CONFIG_SOC_SERIES}/r_sci_${CONFIG_SOC_SERIES}.c
			rdp/src/r_sci_rx/src/targets/${CONFIG_SOC_SERIES}/r_sci_${CONFIG_SOC_SERIES}_data.c
			rdp/src/r_byteq/src/r_byteq.c
		)
		zephyr_library_compile_options(
			"-Wno-missing-braces"
		)
	endif()

	if(CONFIG_USE_RX_RDP_FLASH)
		zephyr_library_sources(
			rdp/src/r_flash_rx/src/r_flash_fcu.c
			rdp/src/r_flash_rx/src/r_flash_group.c
			rdp/src/r_flash_rx/src/r_flash_nofcu.c
			rdp/src/r_flash_rx/src/r_flash_rx.c
		)
		zephyr_include_directories(
			rdp/src/r_flash_rx
			rdp/src/r_flash_rx/src
			rdp/src/r_flash_rx/src/targets/${CONFIG_SOC_SERIES}
		)

		if(CONFIG_RX_FLASH_TYPE1)
			zephyr_library_sources(
				rdp/src/r_flash_rx/src/flash_type_1/r_flash_type1.c
			)
			zephyr_include_directories(
				rdp/src/r_flash_rx/src/flash_type_1
			)
		endif()

		if(CONFIG_RX_FLASH_TYPE5)
			zephyr_library_sources(
				rdp/src/r_flash_rx/src/flash_type_5/r_flash_type5.c
			)
			zephyr_include_directories(
				rdp/src/r_flash_rx/src/flash_type_5
			)
		endif()
	endif()

	if(CONFIG_USE_RX_RDP_RSPI)
		zephyr_library_sources(
			rdp/src/r_rspi_rx/src/r_rspi_rx.c
		)
		zephyr_include_directories(
			rdp/src/r_rspi_rx/src
			rdp/src/r_rspi_rx)
	endif()

	if(CONFIG_USE_RX_RDP_I2C)
		zephyr_include_directories(
			rdp/src/r_riic_rx
			rdp/src/r_riic_rx/src
			rdp/src/r_riic_rx/src/targets/${CONFIG_SOC_SERIES}
		)
		zephyr_library_sources(
			rdp/src/r_riic_rx/src/r_riic_rx.c
			rdp/src/r_riic_rx/src/targets/${CONFIG_SOC_SERIES}/r_riic_${CONFIG_SOC_SERIES}.c
		)
	endif()

	if(CONFIG_USE_RX_RDP_ADC)
		zephyr_include_directories(
			rdp/src/r_s12ad_rx
			rdp/src/r_s12ad_rx/src
			rdp/src/r_s12ad_rx/src/targets/${CONFIG_SOC_SERIES}
		)
		zephyr_library_sources(
			rdp/src/r_s12ad_rx/src/r_s12ad_rx.c
			rdp/src/r_s12ad_rx/src/targets/${CONFIG_SOC_SERIES}/r_s12ad_${CONFIG_SOC_SERIES}.c
		)
	endif()

	if(CONFIG_USE_RX_RDP_IWDT)
		zephyr_include_directories(
			rdp/src/r_iwdt_rx
			rdp/src/r_iwdt_rx/src
		)
		zephyr_library_sources(
			rdp/src/r_iwdt_rx/src/r_iwdt_rx.c
		)
	endif()

	if(CONFIG_USE_RX_RDP_LVD)
		zephyr_library_sources(
			rdp/src/r_lvd_rx/src/r_lvd_rx_hw.c
			rdp/src/r_lvd_rx/src/r_lvd_rx.c
		)
		zephyr_include_directories(
			rdp/src/r_lvd_rx
			rdp/src/r_lvd_rx/src
			rdp/src/r_lvd_rx/src/targets/${CONFIG_SOC_SERIES})
	endif()

	if(CONFIG_USE_RX_RDP_CTSU)
		zephyr_library_sources(
			rdp/src/r_ctsu_qe/src/r_ctsu_qe.c
			rdp/src/r_ctsu_qe/src/r_ctsu_qe_pinset.c
			rdp/src/rm_touch_qe/src/rm_touch_qe.c
		)
		zephyr_include_directories(
			rdp/src/r_ctsu_qe
			rdp/src/r_ctsu_qe/inc
			rdp/src/rm_touch_qe
			rdp/src/rm_touch_qe/inc
		)
	endif()

	zephyr_compile_definitions_ifdef(CONFIG_INPUT_RENESAS_RX_QE_TOUCH_CFG QE_TOUCH_CONFIGURATION)

	if(CONFIG_HAS_MAPPED_INTERRUPTS)
		zephyr_library_sources(
			rdp/src/r_bsp/mcu/${CONFIG_SOC_SERIES}/mcu_mapped_interrupts.c
		)
	endif()

	if(CONFIG_USE_RX_RDP_LPC)
		zephyr_library_sources(
			rdp/src/r_lpc_rx/src/r_lpc_rx.c
			rdp/src/r_lpc_rx/src/targets/${CONFIG_SOC_SERIES}/r_lpc_${CONFIG_SOC_SERIES}.c
		)
		zephyr_include_directories(
			rdp/src/r_lpc_rx
			rdp/src/r_lpc_rx/src
		)
	endif()

endif()

if(CONFIG_HAS_RENESAS_RX_FSP)
	set(include_dirs
		fsp/inc
		fsp/inc/api
		fsp/inc/instances
		fsp/src/bsp/mcu/all
		fsp/src/bsp/mcu/${CONFIG_SOC_SERIES}
		fsp/src/bsp/cmsis/Device/RENESAS/Include
	)

	set(srcs
		fsp/src/bsp/mcu/all/bsp_clocks.c
		fsp/src/bsp/mcu/all/bsp_delay.c
		fsp/src/bsp/mcu/all/bsp_register_protection.c
		fsp/src/bsp/mcu/all/bsp_irq.c
		fsp/src/bsp/mcu/all/bsp_group_irq.c
	)

	zephyr_include_directories(${include_dirs})
	zephyr_library_sources(${srcs})

	if(CONFIG_SOC_SERIES_RX74M)
		zephyr_include_directories(
			fsp/src/bsp/cmsis/Device/RENESAS/Include/R5K574M
		)
	endif()

	if(CONFIG_SOC_SERIES_RX74N)
		zephyr_include_directories(
			fsp/src/bsp/cmsis/Device/RENESAS/Include/R5K574N
		)
	endif()

	if(CONFIG_USE_RX_FSP_SCI_B_UART)
		zephyr_library_sources(
			fsp/src/r_sci_b_uart/r_sci_b_uart.c
		)
	endif()

	if(CONFIG_USE_RX_FSP_SPI_B)
		zephyr_library_sources(
			fsp/src/r_spi_b/r_spi_b.c
		)
	endif()

	if(CONFIG_USE_RX_FSP_MRAM)
		zephyr_library_sources(
			fsp/src/r_mram/r_mram.c
		)
	endif()

	if(CONFIG_USE_RX_FSP_SCI_B_I2C)
		zephyr_library_sources(
			fsp/src/r_sci_b_i2c/r_sci_b_i2c.c
		)
	endif()

	if(CONFIG_USE_RX_FSP_GPT)
		zephyr_library_sources(
			fsp/src/r_gpt/r_gpt.c
		)
	endif()

	if(CONFIG_USE_RX_FSP_XSPI_CONTROLLER)
		zephyr_library_sources(
			fsp/src/r_xspi_controller/r_xspi_controller.c
		)
	endif()
endif()
