cmake_minimum_required(VERSION 3.19)
project(ZDLPlayer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()
include_directories(${PROJECT_SOURCE_DIR})
set(CMAKE_AUTORCC on)


qt_add_executable(ZDLPlayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    zdlplayer.cpp
    zdlplayer.h
    zdlplayer.ui
    roletableitem.cpp
    .gitignore adminwidget.cpp adminwidget.h adminwidget.ui avatarbutton.cpp avatarbutton.h barrageedit.cpp barrageedit.h bulletscreenitem.cpp bulletscreenitem.h checktable.cpp checktable.h checktable.ui checktableitem.cpp checktableitem.h checktableitem.ui CMakeLists.txt CMakeLists.txt.user edituserdialog.cpp edituserdialog.h edituserdialog.ui hompagewidget.cpp hompagewidget.h hompagewidget.ui imageRes.qrc login.cpp login.h login.ui main.cpp modifymyselfdialog.cpp modifymyselfdialog.h modifymyselfdialog.ui myselfwidget.cpp myselfwidget.h myselfwidget.ui newpasswddialog.cpp newpasswddialog.h newpasswddialog.ui pagebutton.cpp pagebutton.h pageswitchbutton.cpp pageswitchbutton.h paginator.cpp paginator.h playerpage.cpp playerpage.h playerpage.ui playslider.cpp playslider.h playslider.ui playspeed.cpp playspeed.h playspeed.ui roletable.cpp roletable.h roletable.ui roletableitem.cpp roletableitem.h roletableitem.ui searchlineedit.cpp searchlineedit.h startuppage.cpp startuppage.h toast.cpp toast.h uploadvideopage.cpp uploadvideopage.h uploadvideopage.ui util.h videobox.cpp videobox.h videobox.ui volume.cpp volume.h volume.ui zdlplayer.cpp zdlplayer.h zdlplayer.ui
    mpv/client.h mpv/mpvplayer.cpp mpv/mpvplayer.h mpv/render.h mpv/render_gl.h mpv/stream_cb.h
    model/DataCenter.cpp
    model/DataCenter.h
    model/data.h
    model/data.cpp
    netclient/network.h netclient/network.cpp
    test/testHttp.h
    confirmdialog.h confirmdialog.cpp
    ZdlPlayer.rc

)
find_package(Qt6 REQUIRED COMPONENTS Network)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_link_libraries(ZDLPlayer PRIVATE Qt6::Network)
target_link_libraries(ZDLPlayer
    PRIVATE
        Qt::Core
        Qt::Widgets
)
set(MPV_DLL ${CMAKE_CURRENT_SOURCE_DIR}/mpv/dll/libmpv-2.dll) #设置mpv库⽬录
target_link_libraries(ZDLPlayer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
${MPV_DLL})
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
