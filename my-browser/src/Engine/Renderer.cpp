#include "Renderer.h"

Renderer::Renderer() : view_width_(800), view_height_(600) {
}

void Renderer::GetViewRect(CefRefPtr<CefBrowser> browser, CefRect& rect) {
    rect.x = 0;
    rect.y = 0;
    rect.width = view_width_;
    rect.height = view_height_;
}

void Renderer::OnPaint(CefRefPtr<CefBrowser> browser, PaintElementType type, const RectList& dirtyRects, const void* buffer, int width, int height) {
    // This is where the pixel data would be drawn to the screen.
    // For now, we'll leave this empty.
}
