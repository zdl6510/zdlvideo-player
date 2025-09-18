cmake_minimum_required(VERSION 3.19)
project(ZDLPlayer LANGUAGES CXX)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
include_directories(${PROJECT_SOURCE_DIR})
set(CMAKE_AUTORCC on)
qt_add_executable(ZDLPlayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    zdlplayer.cpp
    zdlplayer.h
    zdlplayer.ui
    avatarbutton.cpp avatarbutton.h barrageedit.cpp barrageedit.h CMakeLists.txt CMakeLists.txt.user hompagewidget.cpp hompagewidget.h hompagewidget.ui imageRes.qrc main.cpp modifymyselfdialog.cpp modifymyselfdialog.h modifymyselfdialog.ui
    myselfwidget.cpp myselfwidget.h myselfwidget.ui newpasswddialog.cpp newpasswddialog.h newpasswddialog.ui pageswitchbutton.cpp pageswitchbutton.h playerpage.cpp playerpage.h playerpage.ui playslider.cpp playslider.h playslider.ui playspeed.cpp
    playspeed.h playspeed.ui searchlineedit.cpp searchlineedit.h startuppage.cpp startuppage.h uploadvideopage.cpp uploadvideopage.h uploadvideopage.ui util.h videobox.cpp videobox.h videobox.ui volume.cpp volume.h volume.ui zdlplayer.cpp zdlplayer.h zdlplayer.ui
    adminwidget.h adminwidget.cpp adminwidget.ui
    checktable.h checktable.cpp checktable.ui
    roletable.h roletable.cpp roletable.ui
    checktableitem.h checktableitem.cpp checktableitem.ui
    roletableitem.h roletableitem.cpp roletableitem.ui
    edituserdialog.h edituserdialog.cpp edituserdialog.ui
    pagebutton.h pagebutton.cpp
    paginator.h paginator.cpp
    login.h login.cpp login.ui
    toast.h toast.cpp
    mpv/client.h mpv/mpvplayer.cpp mpv/mpvplayer.h mpv/render.h mpv/render_gl.h mpv/stream_cb.h
    mpv/mpv/render_gl.h mpv/mpv/stream_cb.h
    mpv/mpvplayer.h mpv/mpvplayer.cpp
    bulletscreenitem.h bulletscreenitem.cpp
)

target_link_libraries(ZDLPlayer
    PRIVATE
        Qt::Core
        Qt::Widgets
)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Widgets)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Widgets)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Widgets)

set(MPV_DLL ${CMAKE_CURRENT_SOURCE_DIR}/mpv/dll/libmpv-2.dll) #设置mpv库⽬录
target_link_libraries(ZDLPlayer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
${MPV_DLL})
target_link_libraries(ZDLPlayer PRIVATE Qt6::Core)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Core)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Widgets)

include(GNUInstallDirs)

install(TARGETS ZDLPlayer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
qt_generate_deploy_app_script(
    TARGET ZDLPlayer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
