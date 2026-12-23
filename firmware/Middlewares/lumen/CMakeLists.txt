# Lumen UI library: core + widgets + fonts + bundled u8g2 (fonts only).
# Hardware-free: a board supplies an lm_port_t (see core/lm_ui.h) and adds
# this directory with add_subdirectory().
file(GLOB LUMEN_U8G2_SRC ${CMAKE_CURRENT_LIST_DIR}/third_party/u8g2/csrc/*.c)

add_library(lumen_ui STATIC
  ${LUMEN_U8G2_SRC}
  fonts/u8g2_fonts_subset.c          # only the 6 fonts Lumen uses
  core/lm_anim.c core/lm_math.c core/lm_gfx.c core/lm_input.c
  core/lm_settings.c core/lm_ui.c core/lm_overlay.c
  widget/lm_widgets.c widget/lm_menu.c widget/lm_icons.c)

target_include_directories(lumen_ui PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/core
  ${CMAKE_CURRENT_LIST_DIR}/widget
  ${CMAKE_CURRENT_LIST_DIR}/fonts
  ${CMAKE_CURRENT_LIST_DIR}/third_party/u8g2/csrc)

# PUBLIC: the application and library must agree on struct layouts.
target_compile_definitions(lumen_ui PUBLIC
  LM_COMPACT_UI=1 LM_MAX_STACK=3 LM_MAX_OVERLAYS=2 LM_EVQ_SIZE=8
  LM_MAX_SUBSCRIBERS=3 LM_MENU_MAX_ITEMS=6 LM_ROLL_MAX=6)
target_compile_options(lumen_ui PRIVATE
  $<$<COMPILE_LANGUAGE:C>:-Os -g0 -std=gnu11
  -ffunction-sections -fdata-sections -fsingle-precision-constant>
  -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers)
set_source_files_properties(${LUMEN_U8G2_SRC}
  ${CMAKE_CURRENT_LIST_DIR}/fonts/u8g2_fonts_subset.c
  PROPERTIES COMPILE_OPTIONS "-w")
