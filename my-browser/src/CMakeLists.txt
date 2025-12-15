add_subdirectory(Engine)

add_executable(MyBrowser
    main.cpp
    BrowserApp.cpp
    Window.cpp
)

target_include_directories(MyBrowser PRIVATE ${CEF_ROOT})
target_link_directories(MyBrowser PRIVATE ${CEF_ROOT}/Release)

target_link_libraries(MyBrowser
    Renderer
    "-framework Chromium Embedded Framework"
)
