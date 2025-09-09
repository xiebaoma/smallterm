cmake_minimum_required(VERSION 3.16)

project(JigsawMaster VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

<<<<<<< HEAD
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    qt_add_executable(JigsawMaster
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        resources.qrc
        challengemode.h challengemode.cpp challengemode.ui
        JigsawPages/jigsaw33.cpp JigsawPages/jigsaw33.h JigsawPages/jigsaw33.ui JigsawPages/jigsawpiecewidget.cpp JigsawPages/jigsawpiecewidget.h
        JigsawPages/jigsawtriangle.cpp JigsawPages/jigsawtriangle.h JigsawPages/jigsawtriangle.ui
        ModePages/freemodewidget.cpp ModePages/freemodewidget.h ModePages/gamemodewidget.cpp ModePages/gamemodewidget.h ModePages/pkmode.cpp ModePages/pkmodewidget.h ModePages/puzzlecustomizationwidget.cpp ModePages/puzzlecustomizationwidget.h ModePages/recordwidget.cpp ModePages/recordwidget.h ModePages/imagecropdialog.cpp ModePages/imagecropdialog.h
        JigsawPages/jigsaw44.h JigsawPages/jigsaw44.cpp JigsawPages/jigsaw44.ui
        ModePages/championshipmode.h ModePages/championshipmode.cpp ModePages/championshipmode.ui
        imageSource.qrc






    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET JigsawMaster APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(JigsawMaster SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(JigsawMaster
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(JigsawMaster PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(JigsawMaster PRIVATE Qt6::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.JigsawMaster)
=======
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    resources.qrc
    challengemode.h challengemode.cpp challengemode.ui
    JigsawPages/jigsaw33.cpp JigsawPages/jigsaw33.h JigsawPages/jigsaw33.ui JigsawPages/jigsawpiecewidget.cpp JigsawPages/jigsawpiecewidget.h
    ModePages/freemodewidget.cpp ModePages/freemodewidget.h ModePages/gamemodewidget.cpp ModePages/gamemodewidget.h ModePages/pkmode.cpp ModePages/pkmodewidget.h ModePages/puzzlecustomizationwidget.cpp ModePages/puzzlecustomizationwidget.h ModePages/recordwidget.cpp ModePages/recordwidget.h ModePages/imagecropdialog.cpp ModePages/imagecropdialog.h
    JigsawPages/jigsaw44.h JigsawPages/jigsaw44.cpp JigsawPages/jigsaw44.ui
    ModePages/championshipmode.h ModePages/championshipmode.cpp ModePages/championshipmode.ui
    imageSource.qrc
)

qt_add_executable(JigsawMaster
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    databaseManager.h
    databaseManager.cpp
    ModePages/Freedomrecordwidget.h
    ModePages/Freedomrecordwidget.cpp
)

target_link_libraries(JigsawMaster PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql)

# 复制 SQLite 插件
find_path(Qt_PLUGINS_DIR sqldrivers
    PATHS
        ${Qt6_DIR}/../plugins
        H:/qt/6.9.1/mingw_64/plugins  # 你的 Qt 安装路径
    NO_DEFAULT_PATH)
if(EXISTS "${Qt_PLUGINS_DIR}/sqldrivers")
    file(COPY "${Qt_PLUGINS_DIR}/sqldrivers"
         DESTINATION "${CMAKE_BINARY_DIR}/Desktop_Qt_6_9_1_MinGW_64_bit-Debug/sqldrivers")
    message(STATUS "Copying sqldrivers from ${Qt_PLUGINS_DIR}/sqldrivers to ${CMAKE_BINARY_DIR}/Desktop_Qt_6_9_1_MinGW_64_bit-Debug/sqldrivers")
else()
    message(WARNING "sqldrivers directory not found at ${Qt_PLUGINS_DIR}/sqldrivers")
endif()

# 复制 MinGW 依赖库
file(COPY
    H:/qt/6.9.1/mingw_64/bin/libgcc_s_seh-1.dll
    H:/qt/6.9.1/mingw_64/bin/libstdc++-6.dll
    H:/qt/6.9.1/mingw_64/bin/libwinpthread-1.dll
    DESTINATION "${CMAKE_BINARY_DIR}/Desktop_Qt_6_9_1_MinGW_64_bit-Debug")


if(QT_VERSION_MAJOR EQUAL 6 AND QT_VERSION VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.JigsawMaster)
>>>>>>> localdatabase
endif()
set_target_properties(JigsawMaster PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS JigsawMaster
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

<<<<<<< HEAD
if(QT_VERSION_MAJOR EQUAL 6)
=======
if(QT_VERSION_MAJOR EQUAL 6 AND NOT ANDROID)
>>>>>>> localdatabase
    qt_finalize_executable(JigsawMaster)
endif()
