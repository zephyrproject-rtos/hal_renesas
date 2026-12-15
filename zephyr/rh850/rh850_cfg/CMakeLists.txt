# SPDX-License-Identifier: Apache-2.0

zephyr_include_directories(fsp_cfg)
zephyr_include_directories(fsp_cfg/bsp)
zephyr_include_directories(fsp_cfg/bsp/${CONFIG_SOC_SERIES})

if(CONFIG_SOC_R7F70254XFABG_C
	OR CONFIG_SOC_R7F70254XFABA_C
	OR CONFIG_SOC_R7F70254XFABB_C
	OR CONFIG_SOC_R7F70254XAFABG_C
	OR CONFIG_SOC_R7F70254XAFABA_C
	OR CONFIG_SOC_R7F70254XAFABB_C)

	zephyr_include_directories(fsp_cfg/bsp/${CONFIG_SOC_SERIES}/rh850u2b10)

endif()
