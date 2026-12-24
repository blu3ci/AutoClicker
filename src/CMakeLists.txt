qt_add_executable(AutoClicker
        WIN32 MACOSX_BUNDLE
        main.cpp
)

target_link_libraries(AutoClicker
        PRIVATE
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

install(TARGETS AutoClicker
        BUNDLE DESTINATION .
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
        TARGET AutoClicker
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})