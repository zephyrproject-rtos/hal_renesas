/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef BSP_MCU_OFS_IWDT_H_
#define BSP_MCU_OFS_IWDT_H_

#include <zephyr/devicetree.h>

#if DT_HAS_COMPAT_STATUS_OKAY(renesas_ra_iwdt)

#define IWDT_OFS_STRT                                                          \
  (IS_ENABLED(CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_MODE) ? 0 : 1)
/* IWDTRSTIRQS: 0 = NMI/interrupt request, 1 = reset */
#define IWDT_OFS_RSTIRQS (IS_ENABLED(CONFIG_WDT_RENESAS_RA_IWDT_NMI) ? 0 : 1)
/*
 * IWDTSTPCTL: 0 = keep counting in Sleep, Snooze and Software Standby modes,
 * 1 = stop counting. It is only used in auto start mode. In register start mode
 * the sleep behaviour is selected by IWDTCSTPR.SLCSTP at runtime.
 */
#define IWDT_OFS_STPCTL (0)

#if defined(CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_MODE)

/* Option values are checked by the driver (BUILD_ASSERT) */

/* IWDTTOPS[1:0]: timeout period, in IWDTCLK cycles */
#define IWDT_OFS_TOPS                                                          \
  (CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_TIMEOUT_CYCLES == 128    ? 0          \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_TIMEOUT_CYCLES == 512  ? 1          \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_TIMEOUT_CYCLES == 1024 ? 2          \
                                                                  : 3)

/* IWDTCKS[3:0]: divisor applied to IWDTCLK */
#define IWDT_OFS_CKS                                                           \
  (CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_CLOCK_DIVISION == 1     ? 0x0         \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_CLOCK_DIVISION == 16  ? 0x2         \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_CLOCK_DIVISION == 32  ? 0x3         \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_CLOCK_DIVISION == 64  ? 0x4         \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_CLOCK_DIVISION == 128 ? 0xF         \
                                                                 : 0x5)

/* IWDTRPES[1:0]: window end position */
#define IWDT_OFS_RPES                                                          \
  (CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_END == 75   ? 0                \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_END == 50 ? 1                \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_END == 25 ? 2                \
                                                            : 3)

/* IWDTRPSS[1:0]: window start position */
#define IWDT_OFS_RPSS                                                          \
  (CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_START == 25   ? 0              \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_START == 50 ? 1              \
   : CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_WINDOW_START == 75 ? 2              \
                                                              : 3)

#else /* register start mode: these fields are not used by the HW */

#define IWDT_OFS_TOPS (3)
#define IWDT_OFS_CKS (0x5)
#define IWDT_OFS_RPES (3)
#define IWDT_OFS_RPSS (3)

#endif /* CONFIG_WDT_RENESAS_RA_IWDT_AUTO_START_MODE */

#else /* !DT_HAS_COMPAT_STATUS_OKAY(renesas_ra_iwdt) */

/* IWDT disabled: same value as the previous hard-coded OFS_IWDT (erased-flash
 * defaults). */
#define IWDT_OFS_STRT (1)
#define IWDT_OFS_RSTIRQS (1)
#define IWDT_OFS_STPCTL (1)
#define IWDT_OFS_TOPS (3)
#define IWDT_OFS_CKS (0xF)
#define IWDT_OFS_RPES (3)
#define IWDT_OFS_RPSS (3)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(renesas_ra_iwdt) */

/*
 * Fixed bits outside the IWDT fields. Most MCUs also have the WDT fields in
 * OFS0 (bits 17-31), which the SoC header ORs in, so only the reserved bits 0,
 * 13, 15, 16 and 29/31 are set here. MCUs without a WDT field in OFS0 (RA0E1)
 * define OFS_IWDT_BASE before including this file so that all reserved bits
 * 31:15 are written as 1.
 */
#ifndef OFS_IWDT_BASE
#define OFS_IWDT_BASE 0xA001A001
#endif

#define OFS_IWDT                                                               \
	(OFS_IWDT_BASE | IWDT_OFS_STRT << 1 | IWDT_OFS_TOPS << 2 |                   \
	 IWDT_OFS_CKS << 4 | IWDT_OFS_RPES << 8 | IWDT_OFS_RPSS << 10 |              \
	 IWDT_OFS_RSTIRQS << 12 | IWDT_OFS_STPCTL << 14)

#endif /* BSP_MCU_OFS_IWDT_H_ */
