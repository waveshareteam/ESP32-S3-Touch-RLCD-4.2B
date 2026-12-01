idf_component_register(
    SRCS "DrawingBoard.cpp" "assets/image_draw_mono.c"
    INCLUDE_DIRS "."
    REQUIRES lvgl brookesia_core
    PRIV_REQUIRES esp32_s3_touch_rlcd_4_2b
)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
