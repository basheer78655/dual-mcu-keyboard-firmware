# This is a copy of <pico-sdk>/external/pico_sdk_import.cmake

if (DEFINED ENV{PICO_SDK_PATH} AND (NOT PICO_SDK_PATH))
    set(PICO_SDK_PATH $ENV{PICO_SDK_PATH})
    message("Using PICO_SDK_PATH from environment ('${PICO_SDK_PATH}')")
endif ()

if (NOT PICO_SDK_PATH)
    # Check if SDK is in a sibling directory or standard location
    if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/../pico-sdk")
        set(PICO_SDK_PATH "${CMAKE_CURRENT_LIST_DIR}/../pico-sdk")
    elseif (EXISTS "${CMAKE_CURRENT_LIST_DIR}/pico-sdk")
        set(PICO_SDK_PATH "${CMAKE_CURRENT_LIST_DIR}/pico-sdk")
    else ()
        # Fallback to home dir
        file(TO_CMAKE_PATH "$ENV{HOME}/pico-sdk" PICO_SDK_PATH)
    endif ()
endif ()

set(PICO_SDK_PATH "${PICO_SDK_PATH}" CACHE PATH "Path to the Pico SDK")

if (NOT EXISTS "${PICO_SDK_PATH}/pico_sdk_init.cmake")
    message(WARNING "Pico SDK path '${PICO_SDK_PATH}' is not valid. Building might fail if PICO_SDK_PATH is not set correctly in your environment.")
else ()
    include(${PICO_SDK_PATH}/pico_sdk_init.cmake)
endif ()
