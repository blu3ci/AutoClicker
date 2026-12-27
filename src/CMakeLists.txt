if (WIN32)
    set(APP_RESOURCE "${CMAKE_CURRENT_SOURCE_DIR}/autoclicker.rc")
    set(PLATFORM_SOURCES globalhotkey_win.cpp nativecursor_win.cpp)
else ()
    set(PLATFORM_SOURCES globalhotkey_unsupported.cpp nativecursor_unsupported.cpp)
endif ()

qt_add_executable(AutoClicker
        WIN32 MACOSX_BUNDLE
        main.cpp
        autoclicker.cpp
        autoclicker.h
        autoclicker.ui
        clickworker.cpp
        clickworker.h
        clicksettings.h
        globalhotkey.h
        hotkeycapturedialog.cpp
        hotkeycapturedialog.h
        locationpicker.cpp
        locationpicker.h
        nativecursor.h
        ${PLATFORM_SOURCES}
        ${APP_RESOURCE}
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

set(CPACK_PACKAGE_VENDOR "blu3ci")
include(CPack)

if (WIN32)
    find_program(WINDEPLOYQT_EXE windeployqt)
    if (WINDEPLOYQT_EXE)
        add_custom_command(
                TARGET AutoClicker
                POST_BUILD
                COMMAND "${WINDEPLOYQT_EXE}"
                --no-compiler-runtime
                --no-translations
                "$<TARGET_FILE:AutoClicker>"
                COMMENT "Deploying Qt DLLs to build directory..."
        )
    else ()
        message(WARNING "Couldn't find windeployqt, the built exe may not run.")
    endif ()
endif ()