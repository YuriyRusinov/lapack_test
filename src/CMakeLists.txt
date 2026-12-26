cmake_minimum_required(VERSION 3.12)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

find_package(Qt6 COMPONENTS Widgets REQUIRED)
find_package(LAPACK REQUIRED)
find_package(GSL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LAPACKE REQUIRED lapacke)
pkg_check_modules(FLEXIBLAS REQUIRED flexiblas)

set(HEADERS
    ui/MatrixWidget.h
    ui/MatrixModel.h
    ui/MatrixDelegate.h
    MatrixObject.h
    math/LMatrix.h
)

set(FORMS
    ui/matrix_widget.ui
)

set(SOURCES
    ui/MatrixWidget.cpp
    ui/MatrixModel.cpp
    ui/MatrixDelegate.cpp
    MatrixObject.cpp
    math/LMatrix.cpp
)

set(RESOURCES
)

if (BUILD_SHARED)
    add_library(${PROJECT_NAME} SHARED ${HEADERS} ${SOURCES} ${FORMS})
else ()
    add_library(${PROJECT_NAME} STATIC ${HEADERS} ${SOURCES} ${FORMS})
endif()

#set(${PROJECT_NAME}_RUNTIME_LIBRARY_DIRS ${CMAKE_INSTALL_LIBDIR} )
target_include_directories( ${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/math
    ${LAPACKE_INCLUDE_DIRS}
    ${FLEXIBLAS_INCLUDE_DIRS}
    ${Qt6Core_INCLUDE_DIRS}
    ${Qt6Widgets_INCLUDE_DIRS}
)

target_include_directories(${PROJECT_NAME} PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)

target_include_directories(${PROJECT_NAME} PUBLIC
                           "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets GSL::gsl GSL::gslcblas ${LAPACK_LIBRARIES} ${LAPACKE_LIBRARIES})


install(FILES ${HEADERS} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME})

