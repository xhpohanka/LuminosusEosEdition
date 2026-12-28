cmake_minimum_required(VERSION 3.16)

# Project
project(LuminosusEosEdition LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Prefer Qt5 by default (project was written against Qt5 APIs). Allow opting into Qt6.
option(USE_QT6 "Build with Qt6 instead of Qt5" OFF)
set(QT_MIN_VERSION 5.12)

if(USE_QT6)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Widgets Multimedia Svg Network NetworkAuth)
    set(QT_PACKAGE Qt6)
else()
    find_package(Qt5 ${QT_MIN_VERSION} REQUIRED COMPONENTS Core Gui Qml Quick Widgets Multimedia Svg Network NetworkAuth)
    set(QT_PACKAGE Qt5)
endif()

# Qt build flags
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Source root
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
include_directories(${SRC_DIR})

# Collect sources (cpp only; headers are pulled by AUTOMOC)
file(GLOB_RECURSE APP_SOURCES
    ${SRC_DIR}/*.cpp
)

# Also add all headers so header-only Q_OBJECT classes are processed by moc
file(GLOB_RECURSE APP_HEADERS
    ${SRC_DIR}/*.h
)

# Explicitly add RtMidi sources (present in repository)
list(APPEND APP_SOURCES
    ${SRC_DIR}/RtMidi/RtMidi.cpp
    ${SRC_DIR}/RtMidi/rtmidi_c.cpp
)

# Exclude sources that depend on missing optional modules (Conversation)
list(REMOVE_ITEM APP_SOURCES ${SRC_DIR}/block_implementations/Luminosus/SafeLockBlock.cpp)
list(REMOVE_ITEM APP_HEADERS ${SRC_DIR}/block_implementations/Luminosus/SafeLockBlock.h)

# Qt resources
set(APP_RESOURCES
    ${SRC_DIR}/qml.qrc
    ${SRC_DIR}/images.qrc
    ${SRC_DIR}/fonts.qrc
    ${SRC_DIR}/qmlBlocks.qrc
    ${SRC_DIR}/examples.qrc
    ${SRC_DIR}/sounds.qrc
    ${SRC_DIR}/tutorial.qrc
)

# Platform specific settings
set(APP_TARGET Luminosus)

if(APPLE)
    add_executable(${APP_TARGET} MACOSX_BUNDLE
        ${APP_SOURCES}
        ${APP_HEADERS}
        ${APP_RESOURCES}
    )
    # Bundle icon
    set(MACOSX_BUNDLE_ICON_FILE app_icon_icns.icns)
    set(APP_ICON ${SRC_DIR}/images/icon/app_icon_icns.icns)
    set_source_files_properties(${APP_ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    target_sources(${APP_TARGET} PRIVATE ${APP_ICON})
elseif(WIN32)
    add_executable(${APP_TARGET} WIN32
        ${APP_SOURCES}
        ${APP_HEADERS}
        ${APP_RESOURCES}
        ${SRC_DIR}/luminosus.rc
    )
else()
    add_executable(${APP_TARGET}
        ${APP_SOURCES}
        ${APP_HEADERS}
        ${APP_RESOURCES}
    )
endif()

# Link Qt modules
target_link_libraries(${APP_TARGET} PRIVATE
    ${QT_PACKAGE}::Core
    ${QT_PACKAGE}::Gui
    ${QT_PACKAGE}::Qml
    ${QT_PACKAGE}::Quick
    ${QT_PACKAGE}::Widgets
    ${QT_PACKAGE}::Multimedia
    ${QT_PACKAGE}::Svg
    ${QT_PACKAGE}::Network
    ${QT_PACKAGE}::NetworkAuth
)

# No VLC-Qt linkage (dependency removed)

# Platform MIDI/system libraries similar to qmake project
if(WIN32)
    target_compile_definitions(${APP_TARGET} PRIVATE RTMIDI_EXPORT)
    target_link_libraries(${APP_TARGET} PRIVATE winmm)
elseif(APPLE)
    find_library(COREMIDI_FRAMEWORK CoreMIDI)
    find_library(COREAUDIO_FRAMEWORK CoreAudio)
    find_library(COREFOUNDATION_FRAMEWORK CoreFoundation)
    target_link_libraries(${APP_TARGET} PRIVATE
        ${COREMIDI_FRAMEWORK}
        ${COREAUDIO_FRAMEWORK}
        ${COREFOUNDATION_FRAMEWORK}
    )
elseif(UNIX)
    # Linux
    find_package(Threads REQUIRED)
    # ALSA may not be present on all systems; make it optional but link if found
    find_library(ALSA_LIB asound)
    if(ALSA_LIB)
        target_link_libraries(${APP_TARGET} PRIVATE ${ALSA_LIB})
    endif()
    target_link_libraries(${APP_TARGET} PRIVATE Threads::Threads)
endif()

# On macOS, force application bundle name and properties
if(APPLE)
    set_target_properties(${APP_TARGET} PROPERTIES
        OUTPUT_NAME "Luminosus"
        MACOSX_BUNDLE_BUNDLE_NAME "Luminosus (Eos Edition)"
        MACOSX_BUNDLE_GUI_IDENTIFIER "org.luminosus.app"
        MACOSX_BUNDLE_INFO_STRING "Luminosus (Eos Edition)"
        MACOSX_BUNDLE_LONG_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    )
endif()

# Install rules (optional basic setup)
include(GNUInstallDirs)
install(TARGETS ${APP_TARGET}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

message(STATUS "Configured ${APP_TARGET} with ${QT_PACKAGE}")
