cmake_minimum_required(VERSION 3.16)

project(JigsawMaster VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql Multimedia Network)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    resources.qrc
    challengemode.h challengemode.cpp challengemode.ui
    ModePages/storymode.h ModePages/storymode.cpp ModePages/storymode.ui
    JigsawPages/jigsaw33.cpp JigsawPages/jigsaw33.h JigsawPages/jigsaw33.ui JigsawPages/jigsaw33rotate.cpp JigsawPages/jigsaw33rotate.h JigsawPages/jigsaw33rotate.ui JigsawPages/jigsaw55.cpp JigsawPages/jigsaw55.h JigsawPages/jigsaw55.ui JigsawPages/jigsawpiecewidget.cpp JigsawPages/jigsawpiecewidget.h
    JigsawPages/jigsawtriangle.cpp JigsawPages/jigsawtriangle.h JigsawPages/jigsawtriangle.ui
    ModePages/freemodewidget.cpp ModePages/freemodewidget.h ModePages/gamemodewidget.cpp ModePages/gamemodewidget.h ModePages/pkmode.cpp ModePages/pkmodewidget.h ModePages/puzzlecustomizationwidget.cpp ModePages/puzzlecustomizationwidget.h ModePages/recordwidget.cpp ModePages/recordwidget.h ModePages/imagecropdialog.cpp ModePages/imagecropdialog.h
    JigsawPages/jigsaw44.h JigsawPages/jigsaw44.cpp JigsawPages/jigsaw44.ui
    ModePages/championshipmode.h ModePages/championshipmode.cpp ModePages/championshipmode.ui
    ModePages/bossbattlewindow.h ModePages/bossbattlewindow.cpp
    ModePages/bossbattlecontroller.h ModePages/bossbattlecontroller.cpp
    ModePages/progressmanager.h ModePages/progressmanager.cpp
    ModePages/aiimagegeneratordialog.h ModePages/aiimagegeneratordialog.cpp
    imageSource.qrc
)

qt_add_executable(JigsawMaster
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    databaseManager.h
    databaseManager.cpp
    ModePages/Freedomrecordwidget.h
    ModePages/freedomrecordwidget.cpp
    ModePages/championshiprecordwidget.cpp
    ModePages/championshiprecordwidget.h
    cloudrankingservice.h
    cloudrankingservice.cpp
    ChallengeSourcw.qrc
    mygradientlabel.h
)

target_link_libraries(JigsawMaster PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Multimedia
    Qt6::Network)

# 复制 SQLite 插件
find_path(Qt_PLUGINS_DIR sqldrivers
    PATHS
        ${Qt6_DIR}/../plugins
        /opt/homebrew/share/qt/plugins  # Mac Homebrew Qt 安装路径
        D:/QT/6.10.1/mingw_64/plugins  # Windows Qt 安装路径
    NO_DEFAULT_PATH)
if(EXISTS "${Qt_PLUGINS_DIR}/sqldrivers")
    file(COPY "${Qt_PLUGINS_DIR}/sqldrivers"
         DESTINATION "${CMAKE_BINARY_DIR}/sqldrivers")
    message(STATUS "Copying sqldrivers from ${Qt_PLUGINS_DIR}/sqldrivers to ${CMAKE_BINARY_DIR}/sqldrivers")
else()
    message(WARNING "sqldrivers directory not found at ${Qt_PLUGINS_DIR}/sqldrivers")
endif()

# 复制 MinGW 依赖库 (仅 Windows)
if(WIN32)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
    get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(QT_BIN_DIR "${QT_QMAKE_EXECUTABLE}" DIRECTORY)
    
    if(EXISTS "${QT_BIN_DIR}/libgcc_s_seh-1.dll")
        file(COPY "${QT_BIN_DIR}/libgcc_s_seh-1.dll" DESTINATION ${CMAKE_BINARY_DIR})
    endif()
endif()


if(QT_VERSION_MAJOR EQUAL 6 AND QT_VERSION VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.JigsawMaster)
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
if(QT_VERSION_MAJOR EQUAL 6 AND NOT ANDROID)
    qt_finalize_executable(JigsawMaster)
endif()
