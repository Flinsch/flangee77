#ifndef HELLOWORLD_MYAPP_H
#define HELLOWORLD_MYAPP_H
#include <ProgLabs/Application.h>

#include <FaceLabs/fonts/Font.h>

#include <FaceLabs/fonts/raster/GlyphRasterCache.h>
#include <FaceLabs/fonts/raster/AnalyticalCoverageRasterizer.h>
#include <FaceLabs/fonts/raster/SdfRasterizer.h>
#include <FaceLabs/fonts/raster/MsdfRasterizer.h>
#include <FaceLabs/fonts/render/BitmapRenderer.h>
#include <FaceLabs/fonts/render/SdfRenderer.h>
#include <FaceLabs/fonts/render/MsdfRenderer.h>
#include <FaceLabs/fonts/render/TestRenderer.h>

#include <FaceLabs/gui/Image.h>
#include <FaceLabs/gui/NineSliceChrome.h>
#include <FaceLabs/gui/RadioGroup.h>
#include <FaceLabs/gui/Shell.h>
#include <FaceLabs/gui/ThemeManager.h>
#include <FaceLabs/gui/render/DefaultRenderer.h>

#include <XiaoLabs/graphics/meshes/VertexBuffer.h>
#include <XiaoLabs/graphics/meshes/IndexBuffer.h>

#include <XiaoLabs/graphics/shaders/VertexShader.h>
#include <XiaoLabs/graphics/shaders/PixelShader.h>
#include <XiaoLabs/graphics/shaders/ConstantBuffer.h>

#include <XiaoLabs/graphics/textures/Texture.h>

#include <XiaoLabs/graphics/states/SamplerState.h>
#include <XiaoLabs/graphics/states/RasterizerState.h>
#include <XiaoLabs/graphics/states/DepthStencilState.h>
#include <XiaoLabs/graphics/states/BlendState.h>



namespace helloworld {



class MyApp
    : public pl7::Application
{

public:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    MyApp() = delete;

    MyApp(int argc, wchar_t* argv[]);

    MyApp(const MyApp&) = delete;
    MyApp& operator=(const MyApp&) = delete;
    MyApp(MyApp&&) = delete;
    MyApp& operator=(MyApp&&) = delete;

    ~MyApp() override = default;



private:

    // #############################################################################
    // Application Implementations
    // #############################################################################

    /**
     * Initializes the actual application instance before initializing the framework
     * components. The passed configuration object might be manipulated to influence
     * the following initialization process accordingly. In the event of an error,
     * false is returned and the application exits without continuing initialization
     * let alone entering the main loop.
     */
    bool _pre_init_impl(xl7::Config& config) override;

    /**
     * Initializes the actual application instance after the framework components
     * have (successfully) been initialized. In the event of an error, false is
     * returned and the application exits without even entering the main loop.
     */
    bool _post_init_impl() override;

    /**
     * Shuts down the application instance before the framework components are also
     * shut down. If false is returned, the application will then be terminated in
     * any case, even if it should actually be restarted.
     */
    bool _shutdown_impl() override;

    /**
     * Performs the actual rendering.
     */
    void _render_impl() override;

    /**
     * Performs the application logic.
     */
    void _move_impl() override;



    // #############################################################################
    // Attributes
    // #############################################################################

    std::shared_ptr<fl7::fonts::Font> _font;

    fl7::fonts::raster::GlyphRasterCache _glyph_raster_cache;

    fl7::fonts::raster::AnalyticalCoverageRasterizer _bitmap_rasterizer;
    std::unique_ptr<fl7::fonts::render::BitmapRenderer> _bitmap_renderer;

    fl7::fonts::raster::SdfRasterizer _sdf_rasterizer;
    std::unique_ptr<fl7::fonts::render::SdfRenderer> _sdf_renderer;

    fl7::fonts::raster::MsdfRasterizer _msdf_rasterizer;
    std::unique_ptr<fl7::fonts::render::MsdfRenderer> _msdf_renderer;

    std::unique_ptr<fl7::fonts::render::TestRenderer> _test_renderer;

    /** Uses _bitmap_renderer for text, so must outlive/out-construct it accordingly. */
    std::unique_ptr<fl7::gui::render::DefaultRenderer> _gui_renderer;
    std::unique_ptr<fl7::gui::Shell> _gui_shell;
    fl7::gui::RadioGroup _gui_radio_group;
    /** Loaded from assets/gui/theme.yaml (see _post_init_impl()), not built up by hand. */
    fl7::gui::ThemeManager _gui_theme_manager;
    /** 9-slicing demo chrome atlas (see assets/gfx/chrome.ppm, backed by _gui_chrome_texture_id): frame chrome on the left half, button chrome on the right half. */
    fl7::gui::NineSliceChrome _gui_frame_chrome;
    fl7::gui::NineSliceChrome _gui_button_chrome;

    /** Backs _gui_frame_chrome/_gui_button_chrome (see NineSliceChrome). */
    xl7::graphics::textures::Texture::Id _gui_chrome_texture_id;

    /** Demo PictureBox image (reuses the dummy texture already loaded for the spinning quad above, backed by _texture_id). */
    fl7::gui::Image _gui_picture_box_image;

    xl7::graphics::meshes::VertexBuffer::Id _vertex_buffer_id;
    xl7::graphics::meshes::IndexBuffer::Id _index_buffer_id;

    xl7::graphics::shaders::VertexShader::Id _vertex_shader_id;
    xl7::graphics::shaders::PixelShader::Id _pixel_shader_id;

    xl7::graphics::shaders::ConstantBuffer::Id _constant_buffer_id;

    xl7::graphics::textures::Texture::Id _texture_id;
    xl7::graphics::states::SamplerState::Id _sampler_state_id;

    xl7::graphics::states::RasterizerState::Id _rasterizer_state_id;
    xl7::graphics::states::DepthStencilState::Id _depth_stencil_state_id;
    xl7::graphics::states::BlendState::Id _blend_state_id;

}; // class MyApp



} // namespace helloworld

#endif // HELLOWORLD_MYAPP_H
