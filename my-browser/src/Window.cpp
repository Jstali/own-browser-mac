#include "Window.h"
#include "include/wrapper/cef_helpers.h"

// BrowserClient methods
BrowserClient::BrowserClient() {}

void BrowserClient::OnAfterCreated(CefRefPtr<CefBrowser> browser) {
    CEF_REQUIRE_UI_THREAD();
    browser_ = browser;
}

void BrowserClient::OnBeforeClose(CefRefPtr<CefBrowser> browser) {
    CEF_REQUIRE_UI_THREAD();
    browser_ = nullptr;
}

// Window methods
Window::Window() : client_handler_(new BrowserClient()) {}

Window::~Window() {
    CloseBrowser();
}

void Window::CreateBrowser(const CefString& url) {
    CefWindowInfo window_info;

#if defined(OS_MAC)
    window_info.SetAsWindowless(nullptr);
#else
    window_info.SetAsPopup(NULL, "MyBrowser");
#endif

    CefBrowserSettings browser_settings;
    CefBrowserHost::CreateBrowser(window_info, client_handler_, url, browser_settings, nullptr, nullptr);
}

void Window::CloseBrowser() {
    if (client_handler_ && client_handler_->GetBrowser()) {
        client_handler_->GetBrowser()->GetHost()->CloseBrowser(false);
    }
}
