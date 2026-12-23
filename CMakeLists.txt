# SPDX-FileCopyrightText: 2011 Volker Götz
# SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
# SPDX-License-Identifier: BSD-2-Clause

cmake_minimum_required(VERSION 3.16)
project(nuspellchecker-qt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(QT_MAIN_VERSION Qt6)
set(QT_MINIMUM_VERSION 6.0)

find_package(${QT_MAIN_VERSION} ${QT_MINIMUM_VERSION}
    REQUIRED Core Gui Widgets
)
    
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

qt_add_executable(nuspellchecker-qt)

target_compile_definitions(nuspellchecker-qt PRIVATE
    QT_NO_FOREACH
)

# Macro added with Qt 6.5
if(${Qt6Core_VERSION} VERSION_GREATER_EQUAL "6.5.0")
    target_compile_definitions(nuspellchecker-qt
        PRIVATE
            $<$<CONFIG:DEBUG>:QT_DISABLE_DEPRECATED_UP_TO=0x060c00>
    )
else() # Macro deprecated with Qt 6.5
    target_compile_definitions(nuspellchecker-qt
        PRIVATE
            $<$<CONFIG:DEBUG>:QT_DISABLE_DEPRECATED_BEFORE=0x060c00>
    )
endif()
# Macro added with Qt 6.8
if(${Qt6Core_VERSION} VERSION_GREATER_EQUAL "6.8.0")
    target_compile_definitions(nuspellchecker-qt
        PRIVATE
            $<$<CONFIG:DEBUG>:QT_ENABLE_STRICT_MODE_UP_TO=0x060c00>
    )
endif()

if(MSVC)
    target_compile_options(nuspellchecker-qt
        PRIVATE
            $<$<CONFIG:DEBUG>:/W4 /permissive->
    )
else()
    target_compile_options(nuspellchecker-qt
        PRIVATE
            $<$<CONFIG:DEBUG>:-Wall -Wextra -pedantic>
    )
endif()

target_link_libraries(nuspellchecker-qt PRIVATE
    ${QT_MAIN_VERSION}::Core
    ${QT_MAIN_VERSION}::Gui
    ${QT_MAIN_VERSION}::Widgets
)

set(HEADERS
    dialog.h
    nuspellcheck.h
    nuspellcheckdialog.h
)

set(SOURCES
    main.cpp
    dialog.cpp
    nuspellcheck.cpp
    nuspellcheckdialog.cpp
)

set(FORMS
    dialog.ui
    nuspellcheckdialog.ui
)

target_sources(nuspellchecker-qt PRIVATE ${HEADERS} ${SOURCES} ${FORMS})

if(UNIX)
    find_package(ICU REQUIRED COMPONENTS uc data)
    target_link_libraries(nuspellchecker-qt PRIVATE
        nuspell
        ICU::uc
        ICU::data
    )
elseif(WIN32)
    # Adjust paths as needed or pass them via -D
    set(NUSPELL_INCLUDE_DIR "C:/path/to/nuspell/include" CACHE PATH "nuspell include dir")
    set(NUSPELL_LIBRARY    "C:/path/to/nuspell/nuspell.lib" CACHE FILEPATH "nuspell library")
    target_include_directories(nuspellchecker-qt PRIVATE "${NUSPELL_INCLUDE_DIR}")
    target_link_libraries(nuspellchecker-qt PRIVATE "${NUSPELL_LIBRARY}")
endif()
