target_sources(${CMAKE_PROJECT_NAME} PRIVATE
  homework_logic.c
  board/bsp/bsp_usb_cdc.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
  board
  board/bsp
)
