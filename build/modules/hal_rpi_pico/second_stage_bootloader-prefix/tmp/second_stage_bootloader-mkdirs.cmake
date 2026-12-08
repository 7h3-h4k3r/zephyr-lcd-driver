# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/workdir/zephyrproject/zephyr/modules/hal_rpi_pico/bootloader"
  "/workdir/lcd1602/build/bootloader"
  "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix"
  "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/tmp"
  "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/src/second_stage_bootloader-stamp"
  "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/src"
  "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/src/second_stage_bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/src/second_stage_bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/workdir/lcd1602/build/modules/hal_rpi_pico/second_stage_bootloader-prefix/src/second_stage_bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
