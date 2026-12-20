cmake_minimum_required(VERSION 3.16)

cmake_minimum_required(VERSION 3.14)

# Nom du projet
project(TAskFolD LANGUAGES CXX)

# Inclure les modules nécessaires de Qt
find_package(Qt6 COMPONENTS Core Gui Widgets Sql REQUIRED)


project(TAskFolD VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt6 COMPONENTS Sql Network REQUIRED)



set(TS_FILES TAskFolD_fr_FR.ts)

set(PROJECT_SOURCES
        main.cpp
        mongestionnaireapp.cpp
        mongestionnaireapp.h
        mongestionnaireapp.ui
        ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(TAskFolD
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        task.h task.cpp
        user.h user.cpp
        threadgestionnaire.h threadgestionnaire.cpp
        scheduler.h scheduler.cpp
        gestiondonnees.h gestiondonnees.cpp
        gestionException.h gestionException.cpp
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET TAskFolD APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else()
    if(ANDROID)
        add_library(TAskFolD SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(TAskFolD
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(TAskFolD PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(TAskFolD PRIVATE Qt6::Sql Qt6::Network)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.TAskFolD)
endif()
set_target_properties(TAskFolD PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS TAskFolD
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(TAskFolD)
endif()

# Essais sans interface : base SQLite, mots de passe, ordonnanceur
enable_testing()
add_executable(essais tests/essais.cpp task.cpp user.cpp gestiondonnees.cpp scheduler.cpp gestionException.cpp)
target_include_directories(essais PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(essais PRIVATE Qt6::Core Qt6::Sql Qt6::Network)
add_test(NAME essais COMMAND essais)
