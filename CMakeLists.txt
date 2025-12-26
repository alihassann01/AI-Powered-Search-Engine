cmake_minimum_required(VERSION 3.19)
project(SearchEngine LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

# --- CHANGE 1: Tell CMake where your header files are ---
include_directories(header)

qt_add_executable(SearchEngine
    WIN32 MACOSX_BUNDLE

    # --- CHANGE 2: Use the Root main.cpp (The GUI Launcher) ---


    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # Your Header Files
    header/FileManager.h
    header/FileParser.h
    header/InvertedIndex.h
    header/OllamaClient.h
    header/Ranker.h
    header/SearchEngine.h
    header/StringMatcher.h
    header/Trie.h
    header/Utils.h
    header/WordGraph.h

    # Your Source Files
    # --- CHANGE 3: REMOVED src/main.cpp to prevent conflict ---
    src/FileManager.cpp
    src/FileParser.cpp
    src/InvertedIndex.cpp
    src/OllamaClient.cpp
    src/Ranker.cpp
    src/SearchEngine.cpp
    src/StringMatcher.cpp
    src/Trie.cpp
    src/Utils.cpp
    src/WordGraph.cpp
    main.cpp

)

target_link_libraries(SearchEngine
    PRIVATE
        Qt::Core
        Qt::Widgets
        ws2_32
)

include(GNUInstallDirs)

install(TARGETS SearchEngine
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET SearchEngine
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
