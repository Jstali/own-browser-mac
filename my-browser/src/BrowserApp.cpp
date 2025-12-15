#include "BrowserApp.h"
#include "include/cef_browser.h"
#include "include/cef_command_line.h"
#if defined(OS_WIN)
#include "include/cef_sandbox_win.h"
#endif
#include "include/wrapper/cef_helpers.h"

void BrowserApp::OnContextInitialized() {
    CEF_REQUIRE_UI_THREAD();

    CefWindowInfo window_info;
    CefBrowserSettings browser_settings;

#if defined(OS_WIN)
    window_info.SetAsPopup(NULL, "My CEF Browser");
#elif defined(OS_MAC)
    window_info.SetAsWindowless(nullptr);
#endif

    CefRefPtr<CefClient> client;

    CefBrowserHost::CreateBrowser(window_info, client, "https://example.com", browser_settings, nullptr, nullptr);
}
