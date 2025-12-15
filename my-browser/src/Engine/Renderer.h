#pragma once
#include "include/cef_render_handler.h"

class Renderer : public CefRenderHandler {
public:
    Renderer();

    // CefRenderHandler methods
    void GetViewRect(CefRefPtr<CefBrowser> browser, CefRect& rect) override;
    void OnPaint(CefRefPtr<CefBrowser> browser, PaintElementType type, const RectList& dirtyRects, const void* buffer, int width, int height) override;

private:
    int view_width_;
    int view_height_;

    IMPLEMENT_REFCOUNTING(Renderer);
};
