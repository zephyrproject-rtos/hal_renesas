/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_XSPI_CONTROLLER_CFG_H_
#define R_XSPI_CONTROLLER_CFG_H_
#ifdef __cplusplus
extern "C" {
#endif

#define XSPI_CONTROLLER_CFG_PARAM_CHECKING_ENABLE          ((BSP_CFG_PARAM_CHECKING_ENABLE))
#define XSPI_CONTROLLER_CFG_DMAC_SUPPORT_ENABLE            ((0))
#define XSPI_CONTROLLER_CFG_XIP_SUPPORT_ENABLE             ((0))
#define XSPI_CONTROLLER_CFG_AUTOCALIBRATION_SUPPORT_ENABLE ((0))
#define XSPI_CONTROLLER_CFG_PREFETCH_FUNCTION              ((1))
#define XSPI_CONTROLLER_CFG_COMBINATION_FUNCTION           (XSPI_CONTROLLER_COMBINATION_FUNCTION_64BYTE)
#define XSPI_CONTROLLER_CFG_ROW_ADDRESSING_SUPPORT_ENABLE  ((0))

#if (2 == (0))
    #define XSPI_CONTROLLER_CFG_DOTF_SUPPORT_ENABLE            (1)
    #define XSPI_CONTROLLER_CFG_DOTF_PROTECTED_MODE_SUPPORT_ENABLE
#else
#define XSPI_CONTROLLER_CFG_DOTF_SUPPORT_ENABLE            ((0))
#endif

#ifdef __cplusplus
}
#endif
#endif /* R_XSPI_CONTROLLER_CFG_H_ */
