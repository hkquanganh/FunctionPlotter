#include "png.h"
#include <cairo/cairo.h>
#include <stdexcept>

void run_png_output(const Config& cfg) {
    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, cfg.img_width, cfg.img_height);

    if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS)
        throw std::runtime_error("Cairo_surface_create fehlgeschlagen");

    cairo_t* cr = cairo_create(surface);
    if (cairo_status(cr) != CAIRO_STATUS_SUCCESS) 
        throw std::runtime_error("cairo_create fehlgeschlagen");

    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    if (cairo_surface_write_to_png(surface, cfg.pngFile.c_str())
        != CAIRO_STATUS_SUCCESS)
        throw std::runtime_error("png schreiben fehlgeschlagen");

    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}   