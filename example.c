/**
  ******************************************************************************
  * file           : example.c
  * brief          : example program body
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "example.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define TIMING_BUDGET (30U) /*  time needed by the sensor to perform and report ranging measurement*/
#define RANGING_FREQUENCY (5U) /* ranging frequency Hz  */
#define POLLING_PERIOD (1000U/RANGING_FREQUENCY) /* refresh rate for polling mode (milliseconds) */
/* Private variables ---------------------------------------------------------*/
vl53l7cx_object_t *pVl53l7cx0 /* pointer referencing the VL53L7CX object instance */;
/* Private function prototypes -----------------------------------------------*/


/** ########## Step 1 ##########
  * The init of VL53L7CX is triggered by the applicative code
  */

app_status_t app_init(void)
{
  app_status_t return_status;
  vl53l7cx_profile_config_t profile;
  profile.ranging_profile = VL53L7CX_PROFILE_4X4_CONTINUOUS;
  profile.timing_budget = TIMING_BUDGET;
  profile.frequency = RANGING_FREQUENCY; /* Ranging frequency Hz */
  profile.enable_ambient = 1; /* Enable: 1, Disable: 0 */
  profile.enable_signal = 1; /* Enable: 1, Disable: 0 */
  /* Retrieve and store the VL53L7CX object pointer */
  pVl53l7cx0 = MX_VL53L7CX_getobject();
  /* Initialize the VL53L7CX device 0 */
  if (vl53l7cx_drv_init(pVl53l7cx0, MX_VL53L7CX) != 0)
  {
    PRINTF("[ERROR] Step 1: VL53L7CX sensor init error\r\n");
    return_status = EXEC_STATUS_ERROR;
    goto _app_init_exit;
  }
  else
  {
    PRINTF("[INFO] Step 1: VL53L7CX sensor init completed\r\n");
    return_status = EXEC_STATUS_INIT_OK;
  }

  if (vl53l7cx_drv_config_profile(pVl53l7cx0, &profile) != 0)
  {
    PRINTF("[ERROR] Step 1: VL53L7CX sensor configuration error\r\n");
    return_status = EXEC_STATUS_ERROR;
    goto _app_init_exit;
  }
  else
  {
    PRINTF("[INFO] Step 1: VL53L7CX sensor configuration completed\r\n");
    return_status = EXEC_STATUS_INIT_OK;
  }

  if (vl53l7cx_drv_start(pVl53l7cx0, VL53L7CX_MODE_BLOCKING_CONTINUOUS) != 0)
  {
    PRINTF("[ERROR] Step 1: VL53L7CX sensor start error\r\n");
    return_status = EXEC_STATUS_ERROR;
    goto _app_init_exit;
  }
  else
  {
    PRINTF("[INFO] Step 1: VL53L7CX sensor start completed\r\n");
    return_status = EXEC_STATUS_INIT_OK;
  }
  HAL_Delay(POLLING_PERIOD);

_app_init_exit:
  return return_status;
}

/** ########## Step 2 ##########
  * Gets the values of the distance in mm.
  * The values are displayed on the terminal.
  * output: EXEC_STATUS_OK if OK, EXEC_STATUS_ERROR in case of error
  */

app_status_t app_process(void)
{
  app_status_t return_status;
  vl53l7cx_result_t result;

  if (vl53l7cx_drv_get_distance(pVl53l7cx0, &result) != VL53L7CX_OK)
  {
    PRINTF("[ERROR] Step 2: VL53L7CX sensor read data error\r\n");
    return_status = EXEC_STATUS_ERROR;
    goto _app_process_exit;
  }

  else
  {
    for (uint8_t i = 0; i < result.number_of_zones; i++)
    {
      for (uint8_t j = 0; j < result.zone_result[i].number_of_targets; j++)
      {
        PRINTF("[INFO] Step 2: Vl53l7cx[%.2d] = Distance:%.4" PRIu32 "mm, Ambient:%.5" PRIu32 "kcps/spad,"
               " Signal:%.5" PRIu32 "kcps/spad, Status:%.3" PRIu32 "\r\n",
               i * result.zone_result[i].number_of_targets + j,
               (uint32_t)result.zone_result[i].distance[j],
               (uint32_t)result.zone_result[i].ambient[j],
               (uint32_t)result.zone_result[i].signal[j],
               (uint32_t)result.zone_result[i].status[j]);
      }
    }
    HAL_Delay(POLLING_PERIOD);
    return_status = EXEC_STATUS_OK;
  }
_app_process_exit:
  return return_status;
}

/** Deinitializes the VL53L7CX instance.
  * In this example, app_deinit is never called and is provided as a reference only.
  */

app_status_t app_deinit(void)
{
  app_status_t return_status;
  if (vl53l7cx_drv_deinit(pVl53l7cx0) != 0)
  {
    PRINTF("[ERROR] Step 3: VL53L7CX sensor deinit error\r\n");
    return_status = EXEC_STATUS_ERROR;
    goto _app_deinit_exit;
  }
  else
  {
    PRINTF("[INFO] Step 3: VL53L7CX sensor deinit completed\r\n");
    return_status = EXEC_STATUS_OK;
  }

_app_deinit_exit:
  return return_status;
}
