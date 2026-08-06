# Copyright (c) 2025 YANG
# zmk klink indicator
zephyr_library()
zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
zephyr_library_include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
zephyr_library_sources(src/klink_indicator.c)
zephyr_library_sources(src/behavior_secret_ctrl.c)
zephyr_library_sources(src/behavior_secret_key.c)
zephyr_library_sources(src/behavior_secret_play.c)