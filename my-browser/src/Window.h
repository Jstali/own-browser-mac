#pragma once

#include "include/cef_client.h"
#include "include/wrapper/cef_helpers.h"

// A basic CefClient implementation to handle browser life-span events.
class BrowserClient : public CefClient,
                      public CefLifeSpanHandler {
public:
    BrowserClient();

    // CefClient methods:
    virtual CefRefPtr<CefLifeSpanHandler> GetLifeSpanHandler() override {
        return this;
    }

    // CefLifeSpanHandler methods:
    void OnAfterCreated(CefRefPtr<CefBrowser> browser) override;
        void OnBeforeClose(CefRefPtr<CefBrowser> browser) override;

    CefRefPtr<CefBrowser> GetBrowser() const { return browser_; }

private:
    CefRefPtr<CefBrowser> browser_;

    IMPLEMENT_REFCOUNTING(BrowserClient);
};

// Represents the native window of the browser.
class Window {
public:
    Window();
    ~Window();

    void CreateBrowser(const CefString& url);
    void CloseBrowser();

private:
    CefRefPtr<BrowserClient> client_handler_;
    // Native window handle will be added later.
};
