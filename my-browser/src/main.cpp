// main.cpp
#include "BrowserApp.h"
#include "include/cef_app.h"

int main(int argc, char* argv[]) {
    CefMainArgs main_args(argc, argv);
    CefRefPtr<BrowserApp> app(new BrowserApp);

    return CefExecuteProcess(main_args, app, nullptr);
}
