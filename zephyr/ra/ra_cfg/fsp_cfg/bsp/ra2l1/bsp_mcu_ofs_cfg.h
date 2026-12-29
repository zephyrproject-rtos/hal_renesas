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
#define BSP_CFG_LVD0_THRESHOLD 4U
#else
#define BSP_CFG_LVD0_ENABLE 0U
#if defined(CONFIG_RENESAS_RA_LVD0_3850MV)
#define BSP_CFG_LVD0_THRESHOLD 0U
#elif defined(CONFIG_RENESAS_RA_LVD0_2850MV)
#define BSP_CFG_LVD0_THRESHOLD 1U
#elif defined(CONFIG_RENESAS_RA_LVD0_2530MV)
#define BSP_CFG_LVD0_THRESHOLD 2U
#elif defined(CONFIG_RENESAS_RA_LVD0_1900MV)
#define BSP_CFG_LVD0_THRESHOLD 3U
#elif defined(CONFIG_RENESAS_RA_LVD0_1690MV)
#define BSP_CFG_LVD0_THRESHOLD 4U
#else
#error "No LVD0 detection voltage is selected"
#endif
#endif /* CONFIG_RENESAS_RA_LVD0_DISABLE */

/* OFS0 WDT configurations */
#ifdef CONFIG_WDT_RENESAS_RA_START_IN_BOOT
#define WDTSTRT    (0)
#else
#define WDTSTRT    (1)
#endif /* CONFIG_WDT_RENESAS_RA_START_IN_BOOT */

#include "../bsp_mcu_ofs_iwdt.h"
#define OFS_WDT  (WDTSTRT << 17 | 3 << 18 | 15 << 20 | 3 << 24 | 3 << 26 | 1 << 28 | 1 << 30)
#define BSP_CFG_OPTION_SETTING_OFS0  (OFS_IWDT | OFS_WDT)

#ifndef BSP_CFG_OPTION_SETTING_OFS1_ICSATS
#define BSP_CFG_OPTION_SETTING_OFS1_ICSATS (1 << 31)
#endif
#define BSP_CFG_OPTION_SETTING_OFS1_NO_HOCOFRQ \
	(0x7FFF8EC3 | (BSP_CFG_LVD0_ENABLE << 2) | (BSP_CFG_LVD0_THRESHOLD << 3) | 1 << 8 | \
	 BSP_CFG_OPTION_SETTING_OFS1_ICSATS)

#define BSP_CFG_OPTION_SETTING_OFS1  ((uint32_t) BSP_CFG_OPTION_SETTING_OFS1_NO_HOCOFRQ | ((uint32_t) BSP_CFG_HOCO_FREQUENCY << BSP_FEATURE_BSP_OFS1_HOCOFRQ_OFFSET))

#ifndef BSP_CFG_OPTION_SETTING_SECMPU
#define BSP_CFG_OPTION_SETTING_SECMPU 0x0003FFFC,0x0003FFFF,0x0003FFFC,0x0003FFFF,0x0003FFFC,0x0003FFFF,0x20007FFC,0x20007FFF,0x400DFFFC,0x400DFFFF,0x400DFFFC,0x400DFFFF,0xFFFFFFFF
#endif

#if DT_NODE_HAS_STATUS_OKAY(DT_NODELABEL(option_setting_osis))
/*
 ID Code
 Note: To lock and disable the debug interface define BSP_ID_CODE_LOCKED in compiler settings.
 WARNING: This will disable debug access to the part. However, ALeRASE command will be accepted, which will clear (reset) the ID code. After clearing ID code, debug access will be enabled.
 Please read the HWM for full details of the clearing process.
 */
#if defined(BSP_ID_CODE_LOCKED)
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
