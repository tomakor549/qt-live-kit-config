cmake_minimum_required(VERSION 3.16)
project(Livekit VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia)
qt_standard_project_setup(REQUIRES 6.8)

# === LIVEKIT ===
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(LiveKitSDK)

livekit_sdk_setup(
    VERSION "latest"
    SDK_DIR "${CMAKE_BINARY_DIR}/_deps/livekit-sdk"
)

find_package(LiveKit CONFIG REQUIRED)

qt_add_executable(appLivekit main.cpp)

qt_add_qml_module(appLivekit
    URI Livekit
    QML_FILES
        Main.qml
        qml/LocalView.qml
        qml/MuteButton.qml
        qml/ParticipantTile.qml
        qml/RemoteGallery.qml
    SOURCES
        livekit/MediaReceivers.h
        livekit/LivekitRoomDelegate.h
        livekit/LivekitRoomDelegate.cpp
        livekit/MediaCapture.h
        livekit/MediaCapture.cpp
        livekit/LiveKitService.h
        livekit/LiveKitService.cpp
        livekit/VideoSurface.h
        livekit/VideoSurface.cpp
        livekit/RoomViewModel.h
        livekit/RoomViewModel.cpp
)

set_target_properties(appLivekit PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appLivekit
    PRIVATE Qt6::Quick
    PRIVATE Qt6::Multimedia
    PRIVATE LiveKit::livekit
)

install(TARGETS appLivekit
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)