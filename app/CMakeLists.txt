cmake_minimum_required(VERSION 3.12)

#project(app_${PROJECT_NAME} VERSION 1.0)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/app)

find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
find_package(LAPACK REQUIRED)
find_package(GSL REQUIRED)    # See below (2)

set(HEADERS
    LapackTestMainWindow.h
)

set(FORMS
    lapack_test_main_window.ui
)

set(SOURCES
    LapackTestMainWindow.cpp
    main.cpp
)

set(RESOURCES
)

qt_add_executable(app_${PROJECT_NAME} ${SOURCES} ${HEADERS} ${FORMS})

if(UNIX)
    target_link_libraries(app_${PROJECT_NAME} ${DL_LIBRARY} )
elseif(WIN32)
    target_link_libraries(app_${PROJECT_NAME} kernel32 )
endif()

target_link_libraries(app_${PROJECT_NAME} PUBLIC ${PROJECT_NAME} Qt6::Core Qt6::Widgets GSL::gslcblas ${LAPACK_LIBRARIES})

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug build detected, adding DEBUG_MODE definition")
    target_compile_definitions(app_${PROJECT_NAME} PRIVATE LapackTestV1DEBUG)
endif()

target_include_directories( app_${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src )
target_include_directories(app_${PROJECT_NAME} PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
)

qt_standard_project_setup()
#install(TARGETS app_${PROJECT_NAME}
#  RUNTIME DESTINATION bin
#)
