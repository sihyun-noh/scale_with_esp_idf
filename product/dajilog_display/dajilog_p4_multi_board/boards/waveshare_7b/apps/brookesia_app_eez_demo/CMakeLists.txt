set(APP_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(APP_SOURCES_C "")
set(APP_SOURCES_CPP "")

if(CONFIG_DAJILOG_APP_EEZ_DEMO)
    file(GLOB_RECURSE APP_SOURCES_C CONFIGURE_DEPENDS "${APP_ROOT}/*.c")
    file(GLOB_RECURSE APP_SOURCES_CPP CONFIGURE_DEPENDS "${APP_ROOT}/*.cpp")
endif()

idf_component_register(
    SRCS ${APP_SOURCES_C} ${APP_SOURCES_CPP}
    INCLUDE_DIRS
        "."
        "eez/ui"
        "eez/ui/compat"
        "${CMAKE_CURRENT_LIST_DIR}/../../config/calculation"
    REQUIRES
        dajilog_ui_adaptor
        dajilog_ui_bridge
        dajilog_ui_msg
        dajilog_system_core
        dajilog_calibration_catalog
        dajilog_ridge_preview
        dajilog_flow_calculator
    WHOLE_ARCHIVE
)

# 현장 검증 후보 번호는 검증본을 새로 묶을 때 올린다.
set(DAJILOG_FW_RC "RC01")
set(DAJILOG_FW_VERSION_HEADER "${CMAKE_CURRENT_BINARY_DIR}/dajilog_fw_version.h")
add_custom_target(dajilog_fw_version_header ALL
    COMMAND ${CMAKE_COMMAND}
        "-DPROJECT_ROOT=${CMAKE_SOURCE_DIR}"
        "-DOUTPUT=${DAJILOG_FW_VERSION_HEADER}"
        "-DRC=${DAJILOG_FW_RC}"
        -P "${CMAKE_CURRENT_LIST_DIR}/generate_fw_version.cmake"
    BYPRODUCTS "${DAJILOG_FW_VERSION_HEADER}"
    VERBATIM
)
add_dependencies(${COMPONENT_LIB} dajilog_fw_version_header)
target_include_directories(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

if(CONFIG_DAJILOG_APP_EEZ_DEMO)
    set_source_files_properties(
        ${APP_SOURCES_CPP}
        PROPERTIES COMPILE_FLAGS "-Wno-missing-field-initializers"
    )
endif()
