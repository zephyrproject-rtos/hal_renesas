/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include <zephyr/devicetree.h>

#ifndef BSP_MCU_OFS_CFG_H_
#define BSP_MCU_OFS_CFG_H_

/* LVD0 configuration, ENABLE is the LVDAS bit: 0 = reset enabled, 1 = disabled */
#if defined(CONFIG_RENESAS_RA_LVD0_DISABLE)
#define BSP_CFG_LVD0_ENABLE 1U
#define BSP_CFG_LVD0_THRESHOLD 2U
#else
#define BSP_CFG_LVD0_ENABLE 0U
#if defined(CONFIG_RENESAS_RA_LVD0_3880MV)
#define BSP_CFG_LVD0_THRESHOLD 2U
#elif defined(CONFIG_RENESAS_RA_LVD0_2910MV)
#define BSP_CFG_LVD0_THRESHOLD 3U
#elif defined(CONFIG_RENESAS_RA_LVD0_2620MV)
#define BSP_CFG_LVD0_THRESHOLD 4U
#elif defined(CONFIG_RENESAS_RA_LVD0_2330MV)
#define BSP_CFG_LVD0_THRESHOLD 5U
#elif defined(CONFIG_RENESAS_RA_LVD0_1860MV)
#define BSP_CFG_LVD0_THRESHOLD 6U
#elif defined(CONFIG_RENESAS_RA_LVD0_1650MV)
#define BSP_CFG_LVD0_THRESHOLD 7U
#else
#error "No LVD0 detection voltage is selected"
#endif
#endif /* CONFIG_RENESAS_RA_LVD0_DISABLE */

#ifndef BSP_CFG_OPTION_SETTING_OFS0
/* RA0E1 OFS0 has no WDT field: bits 31:15 are all reserved and written as 1 */
#define OFS_IWDT_BASE 0xFFFFA001
#include "../bsp_mcu_ofs_iwdt.h"
#define BSP_CFG_OPTION_SETTING_OFS0  (OFS_IWDT)
#endif
#ifndef BSP_CFG_OPTION_SETTING_OFS1
#define BSP_CFG_OPTION_SETTING_OFS1_NO_HOCOFRQ \
	(0xE0000FC3 | (BSP_CFG_LVD0_ENABLE << 2) | (BSP_CFG_LVD0_THRESHOLD << 3) \
	 | (1 << 15) | (0x3F << 22) | (0x01 << 16) \
	 | (1 << 28))

#define BSP_CFG_OPTION_SETTING_OFS1  ((uint32_t) BSP_CFG_OPTION_SETTING_OFS1_NO_HOCOFRQ | ((uint32_t) BSP_CFG_HOCO_FREQUENCY << BSP_FEATURE_BSP_OFS1_HOCOFRQ_OFFSET))
#endif

#if DT_NODE_HAS_STATUS_OKAY(DT_NODELABEL(option_setting_osis))
/*
 ID Code
 Note: To permanently lock and disable the debug interface define the BSP_ID_CODE_PERMANENTLY_LOCKED in the compiler settings.
 WARNING: This will disable debug access to the part and cannot be reversed by a debug probe.
 */
#if defined(BSP_ID_CODE_PERMANENTLY_LOCKED)
/*
ID Code
Note: To lock and disable the debug interface define BSP_ID_CODE_LOCKED in compiler settings.
WARNING: This will disable debug access to the part. However, ALeRASE command will be accepted, which will clear (reset) the ID code. After clearing ID code, debug access will be enabled.
Please read the HWM for full details of the clearing process.
*/
#define BSP_CFG_ID_CODE_LONG_1 (0x00000000)
#define BSP_CFG_ID_CODE_LONG_2 (0x00000000)
#define BSP_CFG_ID_CODE_LONG_3 (0x00000000)
#define BSP_CFG_ID_CODE_LONG_4 (0x00000000)
#else
/* ID Code: FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF */

#define BSP_CFG_ID_CODE_LONG_1 (0xFFFFFFFF)

#define BSP_CFG_ID_CODE_LONG_2 (0xFFFFFFFF)

#define BSP_CFG_ID_CODE_LONG_3 (0xFFFFFFFF)

#define BSP_CFG_ID_CODE_LONG_4 (0xffFFFFFF)
#endif
#define BSP_CFG_OPTION_SETTING_OSIS   BSP_CFG_ID_CODE_LONG_1, 0xFFFFFFFF, BSP_CFG_ID_CODE_LONG_2, 0xFFFFFFFF, BSP_CFG_ID_CODE_LONG_3, 0xFFFFFFFF, BSP_CFG_ID_CODE_LONG_4
#endif /* option_setting_osis */
#endif /* BSP_MCU_OFS_CFG_H_ */
