# SPDX-License-Identifier: Apache-2.0

add_subdirectory(rdp_cfg)
add_subdirectory(fsp_cfg)
zephyr_include_directories(portable)

zephyr_include_directories(
    fsp_cfg)

zephyr_include_directories(
    portable
    portable/inc)

zephyr_library_sources_ifdef(CONFIG_USE_RX_FSP_PVD
    portable/src/rp_pvd/rp_pvd.c)
