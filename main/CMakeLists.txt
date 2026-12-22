set(mic_srcs)
if(CONFIG_HAT_MIC)
    # Its pins are only in the configuration with the microphone on.
    set(mic_srcs "mic.c")
endif()

idf_component_register(
    SRCS "main.c" "mpu6500.c" "ota.c" "ws2812.c" ${mic_srcs}
         "core/attitude.c" "core/audio.c" "core/hat.c" "core/color.c" "core/fire.c" "core/fluid.c" "core/frame.c" "core/gyro_cal.c" "core/imu.c" "core/mode.c" "core/motion.c" "core/mpu6500_decode.c" "core/rings.c" "core/sky.c"
         "core/spectrum.c" "core/storm.c" "core/tap.c"
    INCLUDE_DIRS "." "core"
    REQUIRES esp_driver_spi esp_driver_i2s esp_driver_gpio esp_timer log freertos
             app_update esp_app_format esp_event esp_http_server esp_netif esp_wifi nvs_flash
)
# The physics dominates frame time; optimise the core for speed.
set_source_files_properties(
    core/attitude.c core/color.c core/fire.c core/fluid.c core/frame.c core/hat.c core/motion.c core/spectrum.c core/rings.c core/sky.c core/storm.c
    PROPERTIES COMPILE_OPTIONS "-O2")
