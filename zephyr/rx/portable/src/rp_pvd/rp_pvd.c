/*
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rp_pvd.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define PVD_STABILIZATION_TIME_US    20U

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
/* Look-up tables for writing to monitor 1, monitor 2, monitor 4, monitor 5, registers. monitor 3
 * registers are dummy variables. */
static uint8_t volatile * const g_pvdncr0_lut[] =
{
    &(R_SYSTEM->PVD1CR0), &(R_SYSTEM->PVD2CR0),
    NULL, &(R_SYSTEM->PVD4CR0),
    &(R_SYSTEM->PVD5CR0)
};
static uint8_t volatile * const g_pvdncr1_lut[] =
{
    &(R_SYSTEM->PVD1CR1), &(R_SYSTEM->PVD2CR1),
    NULL, NULL,
    NULL
};
static uint8_t volatile * const g_pvdnsr_lut[] = {&(R_SYSTEM->PVD1SR), &(R_SYSTEM->PVD2SR), NULL, NULL, NULL};

#if BSP_FEATURE_PVD_SUPPORT_RESET_ON_RISING_EDGE
static uint8_t volatile * const g_pvdnfcr_lut[] =
{
    &(R_SYSTEM->PVD1FCR), &(R_SYSTEM->PVD2FCR),
    NULL, &(R_SYSTEM->PVD4FCR),
    &(R_SYSTEM->PVD5FCR)
};
 #endif

static uint8_t volatile * const g_pvdncmpcr_lut[] =
{
    &(R_SYSTEM->PVD1CMPCR), &(R_SYSTEM->PVD2CMPCR), NULL, &(R_SYSTEM->PVD4CMPCR),
    &(R_SYSTEM->PVD5CMPCR)
};

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Enable or disable PVD interrupt/reset response.
 *
 * @retval FSP_SUCCESS             Enable/Disable was successful.
 * @retval FSP_ERR_ASSERTION       p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN        Module not opened.
 **********************************************************************************************************************/
fsp_err_t RP_PVD_Enable (voltage_detection_ctrl_t * const p_api_ctrl, bool enable)
{
    pvd_instance_ctrl_t * p_ctrl = (pvd_instance_ctrl_t *) p_api_ctrl;
    int channel_index            = p_ctrl->p_cfg->monitor_number - 1;

#if PVD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_PVD);

    if (enable)
    {
        *g_pvdncr0_lut[channel_index] |= (R_SYSTEM_PVD1CR0_RIE_Msk);
    }
    else
    {
        *g_pvdncr0_lut[channel_index] &= ~(R_SYSTEM_PVD1CR0_RIE_Msk);
        *g_pvdnsr_lut[channel_index]  &= ~(R_SYSTEM_PVD1SR_DET_Msk);
    }

    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_PVD);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current status of the PVD response (reset/interrupt enabled).
 *
 * @retval FSP_SUCCESS             Get status was successful.
 * @retval FSP_ERR_ASSERTION       p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN        Module not opened.
 **********************************************************************************************************************/
fsp_err_t RP_PVD_IsEnable (voltage_detection_ctrl_t * const p_api_ctrl, bool * is_enabled)
{
    pvd_instance_ctrl_t * p_ctrl = (pvd_instance_ctrl_t *) p_api_ctrl;
    int channel_index            = p_ctrl->p_cfg->monitor_number - 1;

#if PVD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ASSERT(is_enabled);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    *(is_enabled) = (bool) (*g_pvdncr0_lut[channel_index] & R_SYSTEM_PVD1CR0_RIE_Msk);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set PVD trigger edge.
 *
 * @retval FSP_SUCCESS                     Setting was successful.
 * @retval FSP_ERR_ASSERTION               p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN                Module not opened.
 * @retval FSP_ERR_INVALID_ARGUMENT        Trigger both edge when in reset action.
 **********************************************************************************************************************/
fsp_err_t RP_PVD_TriggerSet (voltage_detection_ctrl_t * const p_api_ctrl, bool reset_action, voltage_detection_voltage_slope_t voltage_slope)
{
    pvd_instance_ctrl_t * p_ctrl = (pvd_instance_ctrl_t *) p_api_ctrl;
    int channel_index            = p_ctrl->p_cfg->monitor_number - 1;

#if PVD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);

    /* Reset response is not accepted in case voltage slope is both edges */
    FSP_ERROR_RETURN((reset_action == false) || (voltage_slope != VOLTAGE_DETECTION_VOLTAGE_SLOPE_BOTH),
                     FSP_ERR_INVALID_ARGUMENT);
#endif

    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_PVD);

    if (reset_action)
    {
        *g_pvdncmpcr_lut[channel_index] &= ~(R_SYSTEM_PVD1CMPCR_PVDE_Msk);
        *g_pvdnfcr_lut[channel_index]    = (voltage_slope == VOLTAGE_DETECTION_VOLTAGE_SLOPE_RISING);
        *g_pvdncmpcr_lut[channel_index] |= R_SYSTEM_PVD1CMPCR_PVDE_Msk;
        R_BSP_SoftwareDelay(PVD_STABILIZATION_TIME_US, BSP_DELAY_UNITS_MICROSECONDS);
    }
    else
    {
        *g_pvdncr1_lut[channel_index] &= ~(R_SYSTEM_PVD1CR1_IDTSEL_Msk);
        *g_pvdncr1_lut[channel_index] |=
            ((voltage_slope << R_SYSTEM_PVD1CR1_IDTSEL_Pos) & R_SYSTEM_PVD1CR1_IDTSEL_Msk);
    }

    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_PVD);

    return FSP_SUCCESS;
}
