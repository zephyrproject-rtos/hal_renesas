/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
#ifndef R_IWDT_CFG_H_
#define R_IWDT_CFG_H_
#ifdef __cplusplus
        extern "C" {
        #endif

#define IWDT_CFG_PARAM_CHECKING_ENABLE (BSP_CFG_PARAM_CHECKING_ENABLE)

/*
 * Whether the IWDT NMI is available in register start mode.
 *
 * Only needed when the MCU supports register start mode
 * (BSP_FEATURE_IWDT_SUPPORTS_REGISTER_START_MODE, e.g. RA8) and OFS0.IWDTSTRT = 1
 * (CONFIG_WDT_RENESAS_RA_IWDT_REGISTER_START_MODE).
 * In auto start mode this is ignored: FSP uses OFS0.IWDTRSTIRQS instead.
 */
#define IWDT_CFG_REGISTER_START_NMI_SUPPORTED (IS_ENABLED(CONFIG_WDT_RENESAS_RA_IWDT_NMI))

#ifdef __cplusplus
        }
        #endif
#endif /* R_IWDT_CFG_H_ */
