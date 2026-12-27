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
        settingsstore.cpp
        settingsstore.h
        ${PLATFORM_SOURCES}
        ${APP_RESOURCE}
)

# Application identity, defined here so the code doesn't repeat it
set(APP_VENDOR "blu3ci")

# C++ only, as windres fails on quoted definitions when its path has spaces.
# Debug builds get their own name so they don't share settings.
target_compile_definitions(AutoClicker PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:APP_VENDOR=\"${APP_VENDOR}\">"
        "$<$<COMPILE_LANGUAGE:CXX>:APP_NAME=\"${PROJECT_NAME}$<$<CONFIG:Debug>:-Debug>\">"
        "$<$<COMPILE_LANGUAGE:CXX>:APP_VERSION=\"${PROJECT_VERSION}\">"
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

# Ship the MSVC runtime DLLs next to the exe, so users don't need the Visual C++
# Redistributable. Does nothing for MinGW. Must come before include(CPack).
include(InstallRequiredSystemLibraries)

set(CPACK_PACKAGE_VENDOR "${APP_VENDOR}")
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