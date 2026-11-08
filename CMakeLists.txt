
cmake_minimum_required(VERSION 3.21)

project(DynamicIsland
    VERSION 0.1
    DESCRIPTION "Cross-platform desktop Dynamic Island"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Quick
    Qml
    DBus
)

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

qt_standard_project_setup()

qt_add_executable(DynamicIslandApp

        # Volume integration
    src/integrations/volume/VolumeController.cpp
    src/integrations/volume/VolumeController.h

    
    src/main.cpp

    # Music integration
    src/integrations/music/MusicController.cpp
    src/integrations/music/MusicController.h

    # Volume integration
    src/integrations/volume/VolumeController.cpp
    src/integrations/volume/VolumeController.h

    # Shortcut model
    src/integrations/shortcuts/ShortcutModel.cpp
    src/integrations/shortcuts/ShortcutModel.h

    # Shortcut manager
    src/integrations/shortcuts/ShortcutManager.cpp
    src/integrations/shortcuts/ShortcutManager.h

    # Shortcut storage
    src/integrations/shortcuts/ShortcutStorage.cpp
    src/integrations/shortcuts/ShortcutStorage.h
)

qt_add_qml_module(DynamicIslandApp
    URI DynamicIsland
    VERSION 1.0

    QML_FILES
        qml/Main.qml
        qml/components/shortcuts/ShortcutButton.qml
        qml/components/shortcuts/ShortcutPopup.qml
)

target_link_libraries(DynamicIslandApp
    PRIVATE
        Qt6::Quick
        Qt6::Qml
        Qt6::DBus
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(LayerShellQt REQUIRED CONFIG)

    target_link_libraries(DynamicIslandApp
        PRIVATE
            LayerShellQt::Interface
    )

    target_compile_definitions(DynamicIslandApp
        PRIVATE
            HAS_LAYERSHELLQT
    )
endif()

set_target_properties(DynamicIslandApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)
