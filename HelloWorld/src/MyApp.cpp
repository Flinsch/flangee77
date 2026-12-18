#include "MyApp.h"

    #include <FaceLabs/fonts/detail/ttf/TrueTypeFontLoader.h>
    #include <FaceLabs/fonts/TextLayout.h>
    #include <FaceLabs/fonts/render/Markup.h>

    #include <FaceLabs/gui/ConfigBinding.h>
    #include <FaceLabs/gui/config/FaceBuilder.h>
    #include <FaceLabs/gui/config/StockFaceTypes.h>
    #include <FaceLabs/gui/faces/Button.h>
    #include <FaceLabs/gui/faces/CheckBox.h>
    #include <FaceLabs/gui/faces/DropDown.h>
    #include <FaceLabs/gui/faces/Frame.h>
    #include <FaceLabs/gui/faces/Label.h>
    #include <FaceLabs/gui/faces/ListBox.h>
    #include <FaceLabs/gui/faces/PictureBox.h>
    #include <FaceLabs/gui/faces/RadioButton.h>
    #include <FaceLabs/gui/faces/ScrollPanel.h>
    #include <FaceLabs/gui/faces/Slider.h>
    #include <FaceLabs/gui/faces/TextField.h>
    #include <FaceLabs/gui/layout/BoxLayout.h>
    #include <FaceLabs/gui/layout/DefaultLayout.h>
    #include <FaceLabs/gui/layout/GridLayout.h>

#include <DataLabs/config/Binder.h>
#include <DataLabs/config/yaml.h>
#include <DataLabs/yaml/YamlReader.h>

#include <XiaoLabs/graphics.h>
    #include <XiaoLabs/graphics/images/codecs/targa/Reader.h>
    #include <XiaoLabs/graphics/images/codecs/png/Reader.h>
    #include <XiaoLabs/graphics/images/codecs/netpbm/Reader.h>
#include <XiaoLabs/graphics/images/ImageConverter.h>

#include <MathLabs/math.h>

#include <CoreLabs/platform/filesystem.h>
#include <CoreLabs/io/File.h>
#include <CoreLabs/io/Utf8Reader.h>

#include <CoreLabs/profiling.h>
#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <algorithm>
#include <filesystem>
#include <fstream>



namespace helloworld {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    MyApp::MyApp(int argc, wchar_t* argv[])
        : pl7::Application({argc, argv})
        , _glyph_raster_cache(cl7::platform::filesystem::get_cache_directory() + u8"flangee77/glyphcache/", u8"HelloWorld-")
    {
    }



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
    bool MyApp::_pre_init_impl(xl7::Config& config)
    {
        config.general.use_hardware_cursor = true;
        //config.video.driver_name = u8"OpenGL";

        return true;
    }

    /**
     * Initializes the actual application instance after the framework components
     * have (successfully) been initialized. In the event of an error, false is
     * returned and the application exits without even entering the main loop.
     */
    bool MyApp::_post_init_impl()
    {
        struct Vertex
        {
            float x, y, z;
            unsigned color;
            float u, v;
        };

        xl7::graphics::meshes::VertexLayout vertex_layout;
        vertex_layout.elements.push_back({.semantic = xl7::graphics::meshes::VertexLayout::Semantic::POSITION,  .semantic_index = 0,  .data_type = xl7::graphics::meshes::VertexLayout::DataType::FLOAT3});
        vertex_layout.elements.push_back({.semantic = xl7::graphics::meshes::VertexLayout::Semantic::COLOR,     .semantic_index = 0,  .data_type = xl7::graphics::meshes::VertexLayout::DataType::COLOR});
        vertex_layout.elements.push_back({.semantic = xl7::graphics::meshes::VertexLayout::Semantic::TEXCOORD,  .semantic_index = 0,  .data_type = xl7::graphics::meshes::VertexLayout::DataType::FLOAT2});
        assert(vertex_layout.calculate_size() == sizeof(Vertex));

        xl7::graphics::meshes::VertexBufferDesc vertex_buffer_desc{
            .usage = xl7::graphics::meshes::MeshBufferUsage::Immutable,
            .topology = xl7::graphics::meshes::Topology::PointList,
            .vertex_count = 4,
            .vertex_stride = sizeof(Vertex),
            .vertex_layout = vertex_layout,
        };

        xl7::graphics::meshes::IndexBufferDesc index_buffer_desc{
            .usage = xl7::graphics::meshes::MeshBufferUsage::Immutable,
            .topology = xl7::graphics::meshes::Topology::TriangleStrip,
            .index_count = 4,
            .index_type = xl7::graphics::meshes::IndexType::UINT16,
        };

        // NOLINTBEGIN(*-use-designated-initializers)
        constexpr Vertex vertices[]{
            {-0.5f, -0.5f,  0.5f, 0xffff0000, -0.5, 1.5},
            {-0.5f, +0.5f,  0.5f, 0xff00ff00, -0.5, -0.5},
            {+0.5f, -0.5f,  0.5f, 0xff0000ff, 1.5, 1.5},
            {+0.5f, +0.5f,  0.5f, 0xffffff00, 1.5, -0.5},
        };
        // NOLINTEND(*-use-designated-initializers)
        constexpr unsigned short indices[]{0, 1, 2, 3};

        auto vertex_buffer_write = xl7::graphics::meshes::VertexBufferWrite::from_vertices<Vertex>(vertices);
        auto index_buffer_write = xl7::graphics::meshes::IndexBufferWrite::from_indices<unsigned short>(indices);

        _vertex_buffer_id = xl7::graphics::mesh_manager()->create_vertex_buffer(u8"My Vertex Buffer", vertex_buffer_desc, &vertex_buffer_write);
        _index_buffer_id = xl7::graphics::mesh_manager()->create_index_buffer(u8"My Index Buffer", index_buffer_desc, &index_buffer_write);


        xl7::graphics::shaders::ShaderDesc vertex_shader_desc{
            .language = xl7::graphics::shaders::ShaderCode::Language::HighLevel,
            .entry_point = "",
        };
        xl7::graphics::shaders::ShaderDesc pixel_shader_desc{
            .language = xl7::graphics::shaders::ShaderCode::Language::HighLevel,
            .entry_point = "",
        };

        const cl7::u8string shader_file_extension{xl7::graphics::shaders::get_source_file_extension(xl7::graphics::rendering_device()->get_capabilities().shaders.language)};
        cl7::io::File file(cl7::platform::filesystem::get_working_directory() + u8"assets/shaders/shader" + shader_file_extension);
        cl7::io::Utf8Reader utf8_reader(&file);
        cl7::u8string high_level_code = utf8_reader.read_all();
        xl7::graphics::shaders::ShaderCode shader_code{high_level_code};
        xl7::graphics::shaders::CompileOptions compile_options;
        compile_options.include_directories.push_back(file.get_path());
        xl7::graphics::shaders::ShaderWrite shader_write{.shader_code = &shader_code, .compile_options = &compile_options};

        _vertex_shader_id = xl7::graphics::shader_manager()->create_vertex_shader(u8"My Vertex Shader", vertex_shader_desc, shader_write);
        _pixel_shader_id = xl7::graphics::shader_manager()->create_pixel_shader(u8"My Pixel Shader", pixel_shader_desc, shader_write);


        xl7::graphics::shaders::ConstantBufferDesc constant_buffer_desc;
        // NOLINTBEGIN(*-use-designated-initializers)
        constant_buffer_desc.layout.constant_declarations = {
            {"VertexOffset", xl7::graphics::shaders::ConstantType::Float, xl7::graphics::shaders::ConstantClass::Vector, 1, 3, 1, 0, 12, 12},
            {"PixelBaseColor", xl7::graphics::shaders::ConstantType::Float, xl7::graphics::shaders::ConstantClass::Vector, 1, 4, 1, 12, 16, 16},
        };
        // NOLINTEND(*-use-designated-initializers)

        _constant_buffer_id = xl7::graphics::shader_manager()->create_constant_buffer(u8"My Constant Buffer", constant_buffer_desc);


        xl7::graphics::images::Image image;
        xl7::graphics::images::codecs::targa::Reader targa_image_reader;
        xl7::graphics::images::codecs::png::Reader png_image_reader;
        xl7::graphics::images::codecs::netpbm::Reader netpbm_image_reader;
        targa_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy.tga", image);
        //targa_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-compressed.tga", image);
        //png_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy.png", image);
        //png_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-indexed.png", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p1.pbm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p2.pgm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p3.ppm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p4.pbm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p5.pgm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p6.ppm", image);
        //netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/dummy-p7.pam", image);

        xl7::graphics::textures::Texture2DDesc texture_desc{
            .usage = xl7::graphics::textures::TextureUsage::Immutable,
            .pixel_format = xl7::graphics::PixelFormat::R8G8B8A8_UNORM,
            .preferred_channel_order = xl7::graphics::ChannelOrder::RGBA,
            .mip_levels = 0,
            .extent = {
                .width = image.get_width(),
                .height = image.get_height(),
            },
        };

        xl7::graphics::states::SamplerStateDesc sampler_desc;

        auto texture_image = xl7::graphics::images::ImageConverter::convert_image(image, texture_desc.pixel_format, texture_desc.preferred_channel_order);
        auto texture_write = xl7::graphics::textures::Texture2DWrite::from_image(texture_image);

        _texture_id = xl7::graphics::texture_manager()->create_texture_2d(u8"My Texture", texture_desc, &texture_write);
        _sampler_state_id = xl7::graphics::state_manager()->ensure_sampler_state(sampler_desc);

        _gui_picture_box_image.texture_id = xl7::resources::id_cast<xl7::graphics::textures::Texture2D::Id>(_texture_id);
        _gui_picture_box_image.native_size = {static_cast<float>(image.get_width()), static_cast<float>(image.get_height())};


        xl7::graphics::states::RasterizerStateDesc rasterizer_desc;
        rasterizer_desc.cull_mode = xl7::graphics::states::CullMode::None;

        _rasterizer_state_id = xl7::graphics::state_manager()->ensure_rasterizer_state(rasterizer_desc);


        xl7::graphics::states::DepthStencilStateDesc depth_stencil_desc;
        depth_stencil_desc.is_depth_testing_enabled = true;
        depth_stencil_desc.is_depth_writing_enabled = true;

        _depth_stencil_state_id = xl7::graphics::state_manager()->ensure_depth_stencil_state(depth_stencil_desc);


        xl7::graphics::states::BlendStateDesc blend_desc;
        blend_desc.is_blending_enabled = true;
        blend_desc.src_color_factor = blend_desc.src_alpha_factor = xl7::graphics::states::BlendFactor::SrcAlpha;
        blend_desc.dest_color_factor = blend_desc.dest_alpha_factor = xl7::graphics::states::BlendFactor::InvSrcAlpha;

        _blend_state_id = xl7::graphics::state_manager()->ensure_blend_state(blend_desc);



        for (size_t i = 0; i < xl7::graphics::shader_manager()->get_resource_count(); ++i)
        {
            const auto* resource = xl7::graphics::shader_manager()->get_resource(i);
            const auto* shader = dynamic_cast<const xl7::graphics::shaders::Shader*>(resource);
            if (!shader)
                continue;

            LOG_TYPE(u8"Parameters of " + shader->get_qualified_identifier() + u8':', cl7::logging::LogType::Caption);

            std::vector<const xl7::graphics::shaders::ConstantBufferDeclaration*> constant_buffer_declarations;
            for (const auto& constant_buffer_declaration : shader->get_reflection_result().constant_buffer_declarations)
                constant_buffer_declarations.push_back(&constant_buffer_declaration);
            std::ranges::sort(constant_buffer_declarations, [](const auto& a, const auto& b) {
                return a->index < b->index;
            });

            for (const auto* cb : constant_buffer_declarations)
            {
                if (!cb->name.empty())
                    LOG_TYPE(cl7::text::codec::to_utf8(cb->name) + u8"\tcb" + cl7::to_string(cb->index) + u8" (" + cl7::to_string(cb->layout.calculate_size()) + u8")", cl7::logging::LogType::Item);

                std::vector<const xl7::graphics::shaders::ConstantDeclaration*> constant_declarations;
                constant_declarations.reserve(cb->layout.constant_declarations.size());
                for (const auto& constant_declaration : cb->layout.constant_declarations)
                    constant_declarations.push_back(&constant_declaration);
                std::ranges::sort(constant_declarations, [](const auto& a, const auto& b) {
                    return a->offset < b->offset;
                });

                for (const auto* c : constant_declarations)
                {
                    assert(c->offset % 16 == 0);
                    if (cb->name.empty())
                        LOG_TYPE(cl7::text::codec::to_utf8(c->name) + u8"\tc" + cl7::to_string(c->offset / 16) + u8" (" + cl7::to_string((c->size + 15) / 16) + u8")", cl7::logging::LogType::Item);
                    else
                        LOG_TYPE(u8"." + cl7::text::codec::to_utf8(c->name) + u8"\tc" + cl7::to_string(c->offset / 16) + u8" (" + cl7::to_string((c->size + 15) / 16) + u8")", cl7::logging::LogType::Item);
                } // for each constant "variable"
            } // for each cbuffer

            std::vector<const xl7::graphics::shaders::TextureSamplerDeclaration*> sampler_declarations;
            for (const auto& texture_sampler_declaration : shader->get_reflection_result().texture_sampler_declarations)
            {
                if (texture_sampler_declaration.type == xl7::graphics::shaders::TextureSamplerDeclaration::Type::Sampler)
                    sampler_declarations.push_back(&texture_sampler_declaration);
            }
            std::ranges::sort(sampler_declarations, [](const auto& a, const auto& b) {
                return a->index < b->index;
            });

            for (const auto* s : sampler_declarations)
            {
                LOG_TYPE(cl7::text::codec::to_utf8(s->name) + u8"\ts" + cl7::to_string(s->index), cl7::logging::LogType::Item);
            } // for each sampler
        }



        auto font_loader = std::make_unique<fl7::fonts::detail::ttf::TrueTypeFontLoader>(cl7::platform::filesystem::get_working_directory() + u8"assets/fonts/Noto/NotoSans-Regular.ttf");
        //auto font_loader = std::make_unique<fl7::fonts::detail::ttf::TrueTypeFontLoader>(cl7::platform::filesystem::get_working_directory() + u8"assets/fonts/Noto/NotoSerif-Regular.ttf");
        _font = std::make_unique<fl7::fonts::Font>(std::move(font_loader));

        _sdf_rasterizer.set_cache(&_glyph_raster_cache);
        _msdf_rasterizer.set_cache(&_glyph_raster_cache);

        _bitmap_renderer = std::make_unique<fl7::fonts::render::BitmapRenderer>(&_bitmap_rasterizer);
        _sdf_renderer = std::make_unique<fl7::fonts::render::SdfRenderer>(&_sdf_rasterizer);
        _msdf_renderer = std::make_unique<fl7::fonts::render::MsdfRenderer>(&_msdf_rasterizer);
        _test_renderer = std::make_unique<fl7::fonts::render::TestRenderer>();


        // 9-slicing demo chrome atlas (see assets/gfx/chrome.ppm): two 32x32
        // raised-bevel sprites side by side, 8px border each, frame chrome on
        // the left half, button chrome on the right half.
        xl7::graphics::images::Image chrome_image;
        netpbm_image_reader.load_from_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gfx/chrome.ppm", chrome_image);

        xl7::graphics::textures::Texture2DDesc chrome_texture_desc{
            .usage = xl7::graphics::textures::TextureUsage::Immutable,
            .pixel_format = xl7::graphics::PixelFormat::R8G8B8A8_UNORM,
            .preferred_channel_order = xl7::graphics::ChannelOrder::RGBA,
            .mip_levels = 0,
            .extent = {
                .width = chrome_image.get_width(),
                .height = chrome_image.get_height(),
            },
        };
        auto chrome_texture_image = xl7::graphics::images::ImageConverter::convert_image(chrome_image, chrome_texture_desc.pixel_format, chrome_texture_desc.preferred_channel_order);
        auto chrome_texture_write = xl7::graphics::textures::Texture2DWrite::from_image(chrome_texture_image);
        _gui_chrome_texture_id = xl7::graphics::texture_manager()->create_texture_2d(u8"My GUI Chrome Texture", chrome_texture_desc, &chrome_texture_write);

        const auto gui_chrome_texture_id = xl7::resources::id_cast<xl7::graphics::textures::Texture2D::Id>(_gui_chrome_texture_id);

        // Loads the frame/button chrome sprites from assets/gui/chrome.yaml instead
        // of building them up by hand in C++: texture_name in there resolves against
        // this registry, which only ever holds the one chrome texture this demo
        // actually loaded above.
        fl7::gui::config::TextureRegistry gui_texture_registry;
        gui_texture_registry.register_entry(u8"chrome_atlas", gui_chrome_texture_id);

        cl7::io::File gui_chrome_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gui/chrome.yaml");
        cl7::io::Utf8Reader gui_chrome_utf8_reader(&gui_chrome_file);
        const cl7::u8string gui_chrome_yaml_source = gui_chrome_utf8_reader.read_all();

        dl7::yaml::YamlReader gui_chrome_yaml_reader;
        const auto gui_chrome_yaml = gui_chrome_yaml_reader.parse(gui_chrome_yaml_source);
        gui_chrome_yaml_reader.get_diagnostics().try_log_all();

        dl7::config::Binder gui_chrome_binder;
        fl7::gui::config::ChromeSetConfig gui_chrome_set_config;
        gui_chrome_binder.load(dl7::config::from_yaml(gui_chrome_yaml), gui_chrome_set_config);
        gui_chrome_binder.get_diagnostics().try_log_all();

        for (const auto& [name, chrome_config] : gui_chrome_set_config.chromes)
        {
            _gui_chrome_manager.load_chrome(name, chrome_config, gui_texture_registry);
            _gui_chrome_manager.get_diagnostics().try_log_all();
        }

        _gui_renderer = std::make_unique<fl7::gui::render::DefaultRenderer>(_bitmap_renderer.get());
        _gui_shell = std::make_unique<fl7::gui::Shell>(_gui_renderer.get());

        // Loads the actual theme from assets/gui/theme.yaml instead of building it
        // up by hand in C++: chrome_name/font_name in there resolve against these
        // registries, which only ever hold the few chrome/font assets this demo
        // actually loaded above (see _gui_chrome_manager/_font).
        fl7::gui::config::FontRegistry gui_font_registry;
        gui_font_registry.register_entry(u8"default", _font.get());

        fl7::gui::config::ChromeRegistry gui_chrome_registry;
        gui_chrome_registry.register_entry(u8"frame_chrome", _gui_chrome_manager.find_chrome(u8"frame_chrome"));
        gui_chrome_registry.register_entry(u8"button_chrome", _gui_chrome_manager.find_chrome(u8"button_chrome"));

        cl7::io::File gui_theme_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gui/theme.yaml");
        cl7::io::Utf8Reader gui_theme_utf8_reader(&gui_theme_file);
        const cl7::u8string gui_theme_yaml_source = gui_theme_utf8_reader.read_all();

        dl7::yaml::YamlReader gui_theme_yaml_reader;
        const auto gui_theme_yaml = gui_theme_yaml_reader.parse(gui_theme_yaml_source);
        gui_theme_yaml_reader.get_diagnostics().try_log_all();

        dl7::config::Binder gui_theme_binder;
        fl7::gui::config::ThemeConfig gui_theme_config;
        gui_theme_binder.load(dl7::config::from_yaml(gui_theme_yaml), gui_theme_config);
        gui_theme_binder.get_diagnostics().try_log_all();

        fl7::gui::Theme& gui_theme = _gui_theme_manager.load_theme(u8"default", gui_theme_config, gui_font_registry, gui_chrome_registry);
        _gui_theme_manager.get_diagnostics().try_log_all();

        _gui_shell->set_theme(&gui_theme);

        auto& frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo Frame");
        frame.set_position({600.0f, 210.0f});
        // Own size set further down (see frame.set_size() below), once
        // the content area's children/layout are actually in place:
        // dogfoods Frame::get_effective_preferred_size() instead of
        // hand-maintaining the arithmetic that used to sit here.

        // Sequences the children added below, each at its own explicit
        // set_preferred_size() (see below), top to bottom with a fixed gap,
        // within a fixed padding: same visual margins as the individual
        // set_position() calls this replaced, but now also keeping up
        // automatically as faces are added/removed (see remove_checkbox_button
        // below).
        auto& content_layout = frame.get_content_area().set_layout<fl7::gui::layout::BoxLayout>(fl7::gui::layout::BoxLayout::Orientation::Vertical, 10.0f, 20.0f);

        // Dogfooding gui::layout::BoxLayout: every direct child of the content area
        // below also gets an explicit set_preferred_size(), mirroring its own
        // set_size() (a plain Container/ScrollPanel/Button/... has no calculated
        // preferred size of its own; see Face::get_effective_preferred_size()),
        // so the layout treats it the same way it already visually looks; position
        // is fully layout-controlled on both axes, not set explicitly at all
        // anymore. Each one is added through content_layout's own add_child(),
        // not the content area's: that's what actually makes it part of this
        // sequence (see layout::BoxLayout's own doc comment).
        auto& panel = content_layout.add_child<fl7::gui::faces::ScrollPanel>();
        panel.set_size({180.0f, 120.0f});
        panel.set_preferred_size({180.0f, 120.0f});
        // Left at the default stretch (1, see BoxLayout) and given Top+Bottom+
        // Right anchor (fills its own main-axis cell and the full cross-axis
        // width): the one element in this stack that actually grows/shrinks
        // with the frame along its main axis, demoing both stretch (gets 100%
        // of whatever's left over, since every sibling below is explicitly
        // pinned to 0) and anchor (Top+Bottom = fill) together; Right alone
        // (shared by every sibling below too) is what keeps it, and them,
        // flush to the content area's own (possibly resized) width.
        panel.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Bottom | fl7::gui::Anchor::Right);
        // Three times taller than the panel's own (viewport) size, to demo
        // actually scrolling via its built-in scroll bars, not just clipping.
        panel.set_content_size({180.0f, 360.0f});

        // Deliberately oversized (both text and box): demonstrates that the panel
        // clips overflowing content instead of letting it spill out horizontally.
        auto& label = panel.get_content_area().add_child<fl7::gui::faces::Label>(U"Hello, Panel! This line is intentionally much too long to fit, to test clipping.");
        label.set_position({10.0f, 10.0f});
        label.set_size({500.0f, 24.0f});

        // Further down the panel's (scrollable) content, only reachable by
        // actually scrolling down via its built-in vertical scroll bar.
        auto& scrolled_label = panel.get_content_area().add_child<fl7::gui::faces::Label>(U"You scrolled all the way down!");
        scrolled_label.set_position({10.0f, 330.0f});
        scrolled_label.set_size({160.0f, 24.0f});

        auto& button = content_layout.add_child<fl7::gui::faces::Button>(U"Click me");
        button.set_size({100.0f, 36.0f}); // +6: offsets its own now-inset text (see Style::padding).
        button.set_preferred_size({100.0f, 36.0f});
        // Right anchor: stays pinned to its own fixed height (stretch 0, no
        // Bottom), but still stretches to the content area's own width.
        button.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        button.get_clicked().connect([&button]() {
            LOG_INFO(u8"Button clicked!");
            button.set_text(button.get_text() == U"Click me" ? U"Clicked!" : U"Click me");
        });

        auto& checkbox = content_layout.add_child<fl7::gui::faces::CheckBox>(false, U"Enable extra sparkle");
        checkbox.set_size({180.0f, 26.0f}); // +6: offsets its own now-inset caption text (see Style::padding).
        checkbox.set_preferred_size({180.0f, 26.0f});
        checkbox.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        checkbox.get_changed().connect([](bool checked) {
            LOG_INFO(checked ? u8"CheckBox checked." : u8"CheckBox unchecked.");
        });

        auto& radio_button_1 = content_layout.add_child<fl7::gui::faces::RadioButton>(&_gui_radio_group, true, U"Option A");
        radio_button_1.set_size({180.0f, 26.0f}); // +6: offsets its own now-inset caption text (see Style::padding).
        radio_button_1.set_preferred_size({180.0f, 26.0f});
        radio_button_1.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        radio_button_1.get_changed().connect([](bool checked) {
            LOG_INFO(checked ? u8"RadioButton 1 checked." : u8"RadioButton 1 unchecked.");
        });

        auto& radio_button_2 = content_layout.add_child<fl7::gui::faces::RadioButton>(&_gui_radio_group, false, U"Option B");
        radio_button_2.set_size({180.0f, 26.0f}); // +6: offsets its own now-inset caption text (see Style::padding).
        radio_button_2.set_preferred_size({180.0f, 26.0f});
        radio_button_2.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        radio_button_2.get_changed().connect([](bool checked) {
            LOG_INFO(checked ? u8"RadioButton 2 checked." : u8"RadioButton 2 unchecked.");
        });

        auto& text_field = content_layout.add_child<fl7::gui::faces::TextField>(U"Edit me");
        text_field.set_size({180.0f, 30.0f}); // +6: offsets its own now-narrowed text box (see Style::padding).
        text_field.set_preferred_size({180.0f, 30.0f});
        text_field.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        text_field.get_changed().connect([](const cl7::u32string& text) {
            LOG_INFO(u8"TextField changed.");
        });

        auto& slider = content_layout.add_child<fl7::gui::faces::Slider>(fl7::gui::TrackControl::Orientation::Horizontal, 0.5f);
        slider.set_size({180.0f, 24.0f});
        slider.set_preferred_size({180.0f, 24.0f});
        slider.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        slider.get_changed().connect([](float value) {
            LOG_INFO(u8"Slider changed: " + cl7::to_string(value));
        });

        // Collection::remove_child() demo: removes a sibling face (the checkbox
        // above), not itself or an ancestor, so it's safe to call from within this
        // button's own _on_click() (see remove_child()'s doc comment). Disables
        // itself afterwards so a second click can't try to remove it again.
        auto& remove_checkbox_button = content_layout.add_child<fl7::gui::faces::Button>(U"Remove checkbox");
        remove_checkbox_button.set_size({180.0f, 30.0f}); // +6: offsets its own now-inset text (see Style::padding).
        remove_checkbox_button.set_preferred_size({180.0f, 30.0f});
        remove_checkbox_button.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        remove_checkbox_button.get_clicked().connect([&frame, &checkbox, &remove_checkbox_button]() {
            LOG_INFO(u8"Removing CheckBox face...");
            // Also dogfoods BoxLayout reacting to remove_child(): every face
            // below the checkbox shifts up to close the gap automatically.
            frame.get_content_area().remove_child(checkbox);
            remove_checkbox_button.set_text(U"(checkbox removed)");
            remove_checkbox_button.set_enabled(false);
        });

        // Stretch defaults to 1 (every cell splits the main axis evenly); every
        // one of these except panel (see its own Top+Bottom anchor above) is
        // pinned to its own explicit size instead, same as before this existed.
        content_layout.set_stretch(button, 0.0f);
        content_layout.set_stretch(checkbox, 0.0f);
        content_layout.set_stretch(radio_button_1, 0.0f);
        content_layout.set_stretch(radio_button_2, 0.0f);
        content_layout.set_stretch(text_field, 0.0f);
        content_layout.set_stretch(slider, 0.0f);
        content_layout.set_stretch(remove_checkbox_button, 0.0f);
        content_layout.perform(frame.get_content_area());

        // Dogfooding Frame's own _calculate_preferred_size(): asks the
        // content area's just-configured layout/children for the size they'd
        // actually need (see Frame::_calculate_preferred_size()) instead of
        // hand-maintaining that arithmetic here; re-performs content_layout
        // once more, against the now-final size, via Frame::_on_size_changed().
        frame.set_size(frame.get_effective_preferred_size());


        // Demo GridLayout: a 3-column x 4-row grid dogfooding its own specifics
        // in one place: per-column/per-row stretch (including a factor other
        // than just 0/1, see column 2 below), every anchor combination (near/
        // far/center/fill, independent of stretch), row/column gaps, padding
        // around the whole grid, the minimum-size floor (drag this frame's own
        // resize handle narrower once it's open to see it kick in), and the
        // grid growing on its own as add_child() is called, rather than
        // needing a fixed row/column count upfront (see the footer below,
        // added only after, and only at column 1, growing the grid from 3 to
        // 4 rows). A child spanning more than one row/column at once (see
        // `GridLayout::set_span()`) is demoed separately, in "Demo GridLayout
        // Spans" below, rather than bolted onto this already carefully-tuned
        // grid.
        auto& grid_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo GridLayout");
        // A fresh column of its own, clear of every other demo frame above
        // regardless of any of their own actual (computed) heights.
        grid_frame.set_position({1320.0f, 210.0f});

        auto& grid_layout = grid_frame.get_content_area().set_layout<fl7::gui::layout::GridLayout>(8.0f, 12.0f, 12.0f);

        // Column 0 stays pinned to its own widest preferred width (every label
        // in it is short); columns 1/2 split whatever's left over, column 2
        // getting twice column 1's own share. Stretch factors have to be set
        // before add_child() below, not after: unlike add_child() itself, these
        // setters don't re-perform this layout on their own.
        grid_layout.set_column_stretch(0, 0.0f);
        grid_layout.set_column_stretch(2, 2.0f);
        // Row 0 (header) and row 3 (footer) likewise stay pinned to their own
        // content height; rows 1/2 evenly split whatever's left vertically.
        grid_layout.set_row_stretch(0, 0.0f);
        grid_layout.set_row_stretch(3, 0.0f);

        auto& grid_header_0 = grid_layout.add_child<fl7::gui::faces::Button>(0, 0, U"Fixed col");
        grid_header_0.set_anchor(fl7::gui::Anchor::All);
        auto& grid_header_1 = grid_layout.add_child<fl7::gui::faces::Button>(0, 1, U"Stretch x1");
        grid_header_1.set_anchor(fl7::gui::Anchor::All);
        auto& grid_header_2 = grid_layout.add_child<fl7::gui::faces::Button>(0, 2, U"Stretch x2");
        grid_header_2.set_anchor(fl7::gui::Anchor::All);

        // Left at the default anchor (Left|Top): demos "near" alignment within
        // a cell larger than its own preferred size.
        grid_layout.add_child<fl7::gui::faces::Button>(1, 0, U"Default\n(near)");

        auto& grid_center_demo = grid_layout.add_child<fl7::gui::faces::Button>(1, 1, U"Anchor: None\n(center)");
        grid_center_demo.set_anchor(fl7::gui::Anchor::None);

        auto& grid_fill_demo = grid_layout.add_child<fl7::gui::faces::Button>(1, 2, U"Anchor: All\n(fill)");
        grid_fill_demo.set_anchor(fl7::gui::Anchor::All);

        grid_layout.add_child<fl7::gui::faces::Button>(2, 0, U"Row\nstretch");

        auto& grid_far_demo = grid_layout.add_child<fl7::gui::faces::Button>(2, 1, U"Far\n(R+B)");
        grid_far_demo.set_anchor(fl7::gui::Anchor::Right | fl7::gui::Anchor::Bottom);

        auto& grid_min_size_demo = grid_layout.add_child<fl7::gui::faces::Button>(2, 2, U"Min-size\nfloor");
        // A floor past this button's own short text, but still comfortably
        // below column 2's own actual initial width (see the slack added to
        // this frame's own size further down): demos that a cell only ever
        // shrinks its child down to its own effective minimum size, then
        // simply overflows the cell (and possibly this frame) instead of
        // shrinking it further. Drag this frame's own resize handle
        // narrower to see it actually kick in.
        grid_min_size_demo.set_minimum_size({150.0f, 50.0f});

        // Added only now, after every cell above, and only at column 2
        // (columns 0/1 on this row are left empty: a cell doesn't have to
        // hold a child; see GridLayout's own doc comment): grows this grid
        // from 3 to 4 rows on its own, rather than needing row 3 declared
        // upfront. Deliberately in column 2 (stretch x2), not column 1
        // (stretch x1): this text is the widest in either column, and column
        // 1's own smaller share of the stretched space wouldn't actually fit
        // it (see the next comment).
        auto& grid_footer = grid_layout.add_child<fl7::gui::faces::Button>(3, 2, U"Footer (auto-grown row)");
        grid_footer.set_anchor(fl7::gui::Anchor::All);

        // Dogfooding GridLayout's own calculate_preferred_size(), same idea as
        // "Demo Frame" above, plus a bit of horizontal slack: stretch only
        // ever splits the stretched columns' own share of space by their
        // relative stretch factor, not by their own relative preferred width
        // (see GridLayout's own doc comment), so sizing this frame at exactly
        // its own preferred size can still come up short for whichever
        // stretched column needs more than its own share of that factor-based
        // split: without this, column 1 above would actually clip its own
        // text by a few pixels. Re-performs this layout once more, against
        // the now-final size, via Frame::_on_size_changed().
        grid_frame.set_size(grid_frame.get_effective_preferred_size() + ml7::Vector2f{40.0f, 0.0f});


        // Demo GridLayout Spans: a second, minimal grid built only to make
        // set_span()'s own even shortfall split visible, side by side with
        // the fixed-track case that's always exact (see `GridLayout::set_span()`'s
        // own doc comment). Two diagonal 2x2 spans, one pair of always-fixed
        // rows/columns each, one pair of differently-stretched (1:3)
        // rows/columns each, plus one small cell at (4, 4) stretched on both
        // axes just to give those stretched rows/columns something else to
        // compete with: without a competitor, a span that owns its whole
        // stretched pool by itself still ends up exactly right regardless of
        // how unevenly that pool is then actually split between its own
        // rows/columns, since only their sum (not the individual split) ever
        // reaches the span itself. Every other cell gets its own small
        // "r<row>c<column>" marker button (see below), so the grid's own
        // row/column boundaries stay visible even where a span's merged
        // rectangle wouldn't otherwise show them. Sized to exactly its own
        // preferred size on purpose, unlike the grid above: no slack added,
        // so any shortfall here shows up as real clipping.
        auto& grid_spans_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo GridLayout Spans");
        grid_spans_frame.set_position({1320.0f, grid_frame.get_position().y + grid_frame.get_size().y + 20.0f});

        auto& grid_spans_layout = grid_spans_frame.get_content_area().set_layout<fl7::gui::layout::GridLayout>(8.0f, 8.0f, 12.0f);

        grid_spans_layout.set_row_stretch(0, 0.0f);
        grid_spans_layout.set_row_stretch(1, 0.0f);
        grid_spans_layout.set_row_stretch(2, 1.0f);
        grid_spans_layout.set_row_stretch(3, 3.0f);
        grid_spans_layout.set_row_stretch(4, 2.0f);
        grid_spans_layout.set_column_stretch(0, 1.0f);
        grid_spans_layout.set_column_stretch(1, 3.0f);
        grid_spans_layout.set_column_stretch(2, 0.0f);
        grid_spans_layout.set_column_stretch(3, 0.0f);
        grid_spans_layout.set_column_stretch(4, 2.0f);

        auto& span_a = grid_spans_layout.add_child<fl7::gui::faces::Button>(0, 0, U"Span A\n(rows fixed+fixed,\ncols stretch 1:3)");
        span_a.set_anchor(fl7::gui::Anchor::All);
        grid_spans_layout.set_span(span_a, 2, 2);

        auto& span_b = grid_spans_layout.add_child<fl7::gui::faces::Button>(2, 2, U"Span B\n(rows stretch 1:3,\ncols fixed+fixed)");
        span_b.set_anchor(fl7::gui::Anchor::All);
        grid_spans_layout.set_span(span_b, 2, 2);

        // The competitor mentioned above.
        auto& competitor = grid_spans_layout.add_child<fl7::gui::faces::Button>(4, 4, U"Competing\nstretch cell");
        competitor.set_anchor(fl7::gui::Anchor::All);

        // Every remaining cell's own boundary marker; see this frame's own
        // comment above. Filled (Anchor::All), not just placed, so each
        // one's own edges actually line up with its own cell's boundary.
        for (int r = 0; r < 5; ++r)
        {
            for (int c = 0; c < 5; ++c)
            {
                const bool in_span_a = r < 2 && c < 2;
                const bool in_span_b = r >= 2 && r < 4 && c >= 2 && c < 4;
                const bool is_competitor = r == 4 && c == 4;
                if (in_span_a || in_span_b || is_competitor)
                    continue;

                auto& marker = grid_spans_layout.add_child<fl7::gui::faces::Button>(r, c,
                    U"r" + cl7::text::codec::to_utf32(cl7::to_string(r)) + U"c" + cl7::text::codec::to_utf32(cl7::to_string(c)));
                marker.set_anchor(fl7::gui::Anchor::All);
            }
        }

        grid_spans_frame.set_size(grid_spans_frame.get_effective_preferred_size());


        auto& list_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo ListBox");
        list_frame.set_position({840.0f, 210.0f});
        list_frame.set_size({220.0f, 238.0f});
        // Both children below are fixed-width (no anchor fills that axis):
        // disables horizontal resizing, leaving vertical resizing meaningful
        // instead (see the list box's own stretch/anchor further down).
        list_frame.set_horizontal_resize_enabled(false);

        auto& list_layout = list_frame.get_content_area().set_layout<fl7::gui::layout::BoxLayout>(fl7::gui::layout::BoxLayout::Orientation::Vertical, 10.0f, 20.0f);

        auto& list_box = list_layout.add_child<fl7::gui::faces::ListBox>();
        // Shorter than its 8 items' total height (8 * 24px row height), to demo
        // the built-in vertical scroll bar alongside the selection itself.
        // Left at the default stretch (1) and given every anchor (Anchor::All):
        // the one element here that actually grows/shrinks with this frame,
        // so resizing it vertically means seeing more of the list, not just
        // more dead space below the button.
        list_box.set_size({180.0f, 140.0f});
        list_box.set_preferred_size({180.0f, 140.0f});
        list_box.set_anchor(fl7::gui::Anchor::All);

        for (int i = 1; i <= 8; ++i)
            list_box.add_item<fl7::gui::faces::Label>(U"Item " + cl7::text::codec::to_utf32(cl7::to_string(i)));

        list_box.set_selected_index(0);
        list_box.get_selection_changed().connect([](int index) {
            LOG_INFO(u8"ListBox selection changed: " + cl7::to_string(index));
        });

        // ListBox::remove_item() demo: removes whichever item is currently
        // selected (if any), so clicking this repeatedly eats through the whole
        // list, re-numbering/re-stacking the remaining items each time.
        auto& remove_item_button = list_layout.add_child<fl7::gui::faces::Button>(U"Remove selected item");
        remove_item_button.set_size({180.0f, 24.0f});
        remove_item_button.set_preferred_size({180.0f, 24.0f});
        remove_item_button.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        remove_item_button.get_clicked().connect([&list_box]() {
            const int index = list_box.get_selected_index();
            if (index < 0)
            {
                LOG_INFO(u8"No ListBox item selected to remove.");
                return;
            }
            LOG_INFO(u8"Removing ListBox item " + cl7::to_string(index) + u8"...");
            list_box.remove_item(index);
        });

        // Pinned to its own fixed height (stretch 0): see list_box's own
        // Anchor::All above for the one element that actually grows.
        list_layout.set_stretch(remove_item_button, 0.0f);
        list_layout.perform(list_frame.get_content_area());


        auto& drop_down_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo DropDown");
        drop_down_frame.set_position({840.0f, 458.0f});
        drop_down_frame.set_size({220.0f, 88.0f});
        // Its one child is fixed-height, no anchor fills that axis: disables
        // vertical resizing, leaving horizontal resizing meaningful instead
        // (see the drop-down's own Right anchor below).
        drop_down_frame.set_vertical_resize_enabled(false);

        auto& drop_down = drop_down_frame.get_content_area().add_child<fl7::gui::faces::DropDown>();
        drop_down.set_position({20.0f, 20.0f});
        drop_down.set_size({180.0f, 24.0f});

        for (int i = 1; i <= 8; ++i)
            drop_down.add_item(U"Item " + cl7::text::codec::to_utf32(cl7::to_string(i)));

        drop_down.set_selected_index(0);
        drop_down.get_selection_changed().connect([](int index) {
            LOG_INFO(u8"DropDown selection changed: " + cl7::to_string(index));
        });

        // Dogfooding gui::layout::DefaultLayout (same idiom as the Multi-Line
        // TextField demo below): Right anchor (without Bottom) stretches the
        // drop-down's width along with this frame, while its height stays
        // pinned to its own fixed, preferred size.
        drop_down.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right);
        drop_down_frame.get_content_area().set_layout<fl7::gui::layout::DefaultLayout>();


        auto& multiline_text_field_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo Multi-Line TextField");
        multiline_text_field_frame.set_position({1080.0f, 210.0f});
        multiline_text_field_frame.set_size({220.0f, 260.0f});

        auto& multiline_text_field = multiline_text_field_frame.get_content_area().add_child<fl7::gui::faces::TextField>(
            U"This is a multi-line, word-wrapping text field.\n\n"
            U"Type more, press Enter for a new line, and once the "
            U"content overflows, scroll with the bar or the mouse "
            U"wheel.\n\nLine 5\nLine 6\nLine 7\nLine 8");
        multiline_text_field.set_position({20.0f, 20.0f});
        // Deliberately not tall enough to fit all of the above, to demo the
        // scroll bar (see set_multiline_enabled()'s own doc comment).
        multiline_text_field.set_size({180.0f, 200.0f});
        multiline_text_field.set_multiline_enabled(true);
        multiline_text_field.get_changed().connect([](const cl7::u32string&) {
            LOG_INFO(u8"Multi-line TextField changed.");
        });

        // Dogfooding gui::layout::DefaultLayout, now that Frame actually has a
        // resize handle to drag: fills the content area on every edge (all
        // four anchor flags), so dragging the new corner grip (see
        // faces::Frame) stretches the field along with it, instead of it
        // just sitting at its own originally captured size/margins.
        multiline_text_field.set_anchor(fl7::gui::Anchor::Left | fl7::gui::Anchor::Top | fl7::gui::Anchor::Right | fl7::gui::Anchor::Bottom);
        multiline_text_field_frame.get_content_area().set_layout<fl7::gui::layout::DefaultLayout>();


        // Demo PictureBox: the same dummy texture (see _gui_picture_box_image),
        // shown three times stacked vertically, one per ImageScaleMode, to
        // make the difference visible: Stretch distorts it to exactly fill
        // its box, Zoom scales it uniformly to fit (letterboxed), Center
        // draws it at its own native size (cropped/letterboxed by its box,
        // whichever applies). Each one anchored on every edge (Anchor::All),
        // so all three actually grow/shrink evenly as this frame is resized,
        // instead of just leaving dead space below them.
        auto& picture_box_frame = _gui_shell->add_face<fl7::gui::faces::Frame>(U"Demo PictureBox");
        picture_box_frame.set_position({1080.0f, 480.0f});
        // 20 (top margin) + 60*3 + 10*2 (gaps) + 20 (bottom margin, matching
        // the top one) = 240 content height, i.e., 264 overall once Frame's
        // own 24px title bar is added back on top; see the BoxLayout's own
        // gap/padding below, which now actually enforces this instead of it
        // just being hand-matched arithmetic.
        picture_box_frame.set_size({220.0f, 264.0f});

        auto& picture_box_layout = picture_box_frame.get_content_area().set_layout<fl7::gui::layout::BoxLayout>(fl7::gui::layout::BoxLayout::Orientation::Vertical, 10.0f, 20.0f);

        auto& stretch_picture_box = picture_box_layout.add_child<fl7::gui::faces::PictureBox>(_gui_picture_box_image);
        stretch_picture_box.set_size({180.0f, 60.0f});
        stretch_picture_box.set_preferred_size({180.0f, 60.0f});
        stretch_picture_box.set_anchor(fl7::gui::Anchor::All);
        stretch_picture_box.set_image_scale_mode(fl7::gui::ImageScaleMode::Stretch);

        auto& zoom_picture_box = picture_box_layout.add_child<fl7::gui::faces::PictureBox>(_gui_picture_box_image);
        zoom_picture_box.set_size({180.0f, 60.0f});
        zoom_picture_box.set_preferred_size({180.0f, 60.0f});
        zoom_picture_box.set_anchor(fl7::gui::Anchor::All);
        zoom_picture_box.set_image_scale_mode(fl7::gui::ImageScaleMode::Zoom);

        auto& center_picture_box = picture_box_layout.add_child<fl7::gui::faces::PictureBox>(_gui_picture_box_image);
        center_picture_box.set_size({180.0f, 60.0f});
        center_picture_box.set_preferred_size({180.0f, 60.0f});
        center_picture_box.set_anchor(fl7::gui::Anchor::All);
        center_picture_box.set_image_scale_mode(fl7::gui::ImageScaleMode::Center);

        // Re-performs now that every child's final anchor is actually in
        // place: each add_child() above already re-performs immediately
        // (see layout::BoxLayout's own doc comment), but against whatever
        // anchor that particular child had at that moment, not any sibling's
        // later change.
        picture_box_layout.perform(picture_box_frame.get_content_area());


        // Demo FaceBuilder: unlike every frame above, this one's own content
        // area isn't hand-built in C++ at all, it's built entirely from
        // assets/gui/facebuilder-demo.yaml, via fl7::gui::config::FaceBuilder/
        // register_stock_face_types(), exercising "layout"/"children"/
        // "layout_slot"/"anchor" for both a "box" and a nested "grid" layout,
        // plus "drop_down"/"check_box" (their own custom construct/apply).
        // The grid container is the one item anchored/stretched to actually
        // grow with this frame, so resizing it behaves sensibly. Its own
        // "title" comes from that same YAML too, via apply_frame_config().
        auto& facebuilder_frame = _gui_shell->add_face<fl7::gui::faces::Frame>();
        // Same column as "Demo Frame" above, directly below it (same idea as
        // "Demo GridLayout Spans"' own position relative to "Demo GridLayout"):
        // its actual height depends on content built by hand further up, so
        // this avoids hand-guessing (and getting wrong) a fixed y that might
        // overlap it.
        facebuilder_frame.set_position({600.0f, frame.get_position().y + frame.get_size().y + 20.0f});

        cl7::io::File facebuilder_demo_file(cl7::platform::filesystem::get_working_directory() + u8"assets/gui/facebuilder-demo.yaml");
        cl7::io::Utf8Reader facebuilder_demo_utf8_reader(&facebuilder_demo_file);
        const cl7::u8string facebuilder_demo_yaml_source = facebuilder_demo_utf8_reader.read_all();

        dl7::yaml::YamlReader facebuilder_demo_yaml_reader;
        const auto facebuilder_demo_yaml = facebuilder_demo_yaml_reader.parse(facebuilder_demo_yaml_source);
        facebuilder_demo_yaml_reader.get_diagnostics().try_log_all();

        fl7::gui::config::FaceBuilder facebuilder_demo_builder;
        fl7::gui::config::register_stock_face_types(facebuilder_demo_builder);
        fl7::gui::config::apply_frame_config(facebuilder_demo_builder, dl7::config::from_yaml(facebuilder_demo_yaml), facebuilder_frame);
        facebuilder_demo_builder.get_diagnostics().try_log_all();

        // Dogfooding Frame's own _calculate_preferred_size(), same idea as
        // "Demo Frame" above: gives it its own initial size (every child's
        // preferred size, regardless of stretch); from here on, dragging
        // this frame's own resize handle is what actually exercises "anchor"/
        // "stretch" (see facebuilder-demo.yaml), not this call.
        facebuilder_frame.set_size(facebuilder_frame.get_effective_preferred_size());



        LOG_INFO(u8"Please note the following: The quick brown fox jumps over the lazy dog.");
        LOG_SUCCESS(u8"Great things have been done!");
        LOG_WARNING(u8"Brace yourselves! Winter is coming.");
        LOG_ERROR(u8"Something went terribly wrong!");

        LOG_TYPE(u8"Caption", cl7::logging::LogType::Caption);
        LOG_TYPE(u8"Section", cl7::logging::LogType::Section);
        LOG_TYPE(u8"Item A\tItem", cl7::logging::LogType::Item);
        LOG_TYPE(u8"Item B\tPass", cl7::logging::LogType::ItemPass);
        LOG_TYPE(u8"Item C\tFail", cl7::logging::LogType::ItemFail);

        LOG_TYPE(u8"print(\"Hello, World!\");", cl7::logging::LogType::Code);
        LOG_TYPE(u8"This is so meta", cl7::logging::LogType::Meta);
        LOG_TYPE(u8"The best comment is the one you don't have to write.", cl7::logging::LogType::Comment);
        LOG_TYPE(u8"This is something completely different.", cl7::logging::LogType::Other);

        return true;
    }

    /**
     * Shuts down the application instance before the framework components are also
     * shut down. If false is returned, the application will then be terminated in
     * any case, even if it should actually be restarted.
     */
    bool MyApp::_shutdown_impl()
    {
        _gui_shell.reset();
        _gui_renderer.reset();

        _bitmap_renderer.reset();
        _sdf_renderer.reset();
        _msdf_renderer.reset();
        _test_renderer.reset();

        _font.reset();


        xl7::graphics::state_manager()->release_resource_and_invalidate(_blend_state_id);
        xl7::graphics::state_manager()->release_resource_and_invalidate(_depth_stencil_state_id);
        xl7::graphics::state_manager()->release_resource_and_invalidate(_rasterizer_state_id);

        xl7::graphics::state_manager()->release_resource_and_invalidate(_sampler_state_id);
        xl7::graphics::texture_manager()->release_resource_and_invalidate(_texture_id);
        xl7::graphics::texture_manager()->release_resource_and_invalidate(_gui_chrome_texture_id);

        xl7::graphics::shader_manager()->release_resource_and_invalidate(_constant_buffer_id);

        xl7::graphics::shader_manager()->release_resource_and_invalidate(_vertex_shader_id);
        xl7::graphics::shader_manager()->release_resource_and_invalidate(_pixel_shader_id);

        xl7::graphics::mesh_manager()->release_resource_and_invalidate(_vertex_buffer_id);
        xl7::graphics::mesh_manager()->release_resource_and_invalidate(_index_buffer_id);

        return true;
    }

    /**
     * Performs the actual rendering.
     */
    void MyApp::_render_impl()
    {
        cl7::profiling::Profiler profiler(u8"MyApp::_render_impl");

        unsigned fps = xl7::graphics::graphics_system().get_config().video.refresh_rate;
        if (!fps)
            fps = 60;
        static float a = 0.0f;
        a += ml7::constantsf::pi2 / static_cast<float>(fps);
        float sn = std::sin(a) * 0.01f;
        float cs = std::cos(a) * 0.01f;

        struct ConstantBufferData
        {
            float x, y, z;
            xl7::graphics::Color color;
        } constant_buffer_data = {cs, sn, 0.0f, {1.0f, 1.0f, 1.0f, 1.0f}}; // NOLINT(*-use-designated-initializers)

        auto constant_buffer_write = xl7::graphics::shaders::ConstantBufferWrite::from_data_ptr(&constant_buffer_data);

        auto* constant_buffer = xl7::graphics::shader_manager()->find_resource<xl7::graphics::shaders::ConstantBuffer>(_constant_buffer_id);
        assert(constant_buffer);
        constant_buffer->edit().write(constant_buffer_write);


        auto* rendering_context = xl7::graphics::primary_context();

        rendering_context->clear(xl7::graphics::ClearFlags::All, {1.0f, 0.333f, 0.75f}, 1.0f, 0x0);

        rendering_context->pipeline.ia.set_vertex_buffer_id(_vertex_buffer_id);
        rendering_context->pipeline.ia.set_index_buffer_id(_index_buffer_id);

        rendering_context->pipeline.vs.set_vertex_shader_id(_vertex_shader_id);
        rendering_context->pipeline.vs.set_constant_buffer_id(0, _constant_buffer_id);

        rendering_context->pipeline.ps.set_pixel_shader_id(_pixel_shader_id);
        rendering_context->pipeline.ps.set_constant_buffer_id(0, _constant_buffer_id);
        rendering_context->pipeline.ps.set_texture_id(0, _texture_id);
        rendering_context->pipeline.ps.set_sampler_state_id(0, _sampler_state_id);

        rendering_context->pipeline.rs.set_rasterizer_state_id(_rasterizer_state_id);

        rendering_context->pipeline.om.set_depth_stencil_state_id(_depth_stencil_state_id);
        rendering_context->pipeline.om.set_blend_state_id(_blend_state_id);

        rendering_context->draw_indexed();


        _gui_shell->draw();


        fl7::fonts::TextStyle text_style;
        text_style.font_size = 16.0f;
        text_style.scaling = {2.0f, 2.0f};
        text_style.background_padding = {2.0f, 0.0f};
        text_style.background_color = {0.1f, 0.2f, 0.4f, 0.7f};
        cl7::u8string text = u8"Hello, World!";
        text.reserve(text.size() + (0x7e - 0x20) + 1);
        for (cl7::u8char_t c = 0x20; c <= 0x7e; ++c)
            text.append(1, c);

        // Draw the same text with each renderer, stacked vertically, for comparison.
        const float line_height = text_style.font_size * text_style.scaling.y + 20.0f;
        float y = text_style.font_size * text_style.scaling.y + 10.0f;

        _test_renderer->draw_text(text, _font.get(), &text_style, {10.0f, y});
        y += line_height;
        _bitmap_renderer->draw_text(text, _font.get(), &text_style, {10.0f, y});
        y += line_height;
        _sdf_renderer->draw_text(text, _font.get(), &text_style, {10.0f, y});
        y += line_height;
        _msdf_renderer->draw_text(text, _font.get(), &text_style, {10.0f, y});
        y += line_height;

        // Point-based draw_text with alignment: `position` is treated as the
        // anchor point matching the given alignment (here: horizontally
        // centered on, and starting right below, the given point).
        fl7::fonts::TextStyle anchored_text_style = text_style;
        anchored_text_style.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Center;
        anchored_text_style.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Top;
        _bitmap_renderer->draw_text(
            u8"centered on this point",
            _font.get(), &anchored_text_style, {400.0f, y});
        y += line_height;

        // Box-based draw_text_in_box with word-wrapping.
        fl7::fonts::TextStyle box_text_style = text_style;
        box_text_style.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;
        box_text_style.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Center;
        box_text_style.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Top;
        _bitmap_renderer->draw_text_in_box(
            u8"This is a longer sentence that should wrap across multiple lines within the given box width.",
            _font.get(), &box_text_style, {10.0f, y}, {300.0f, 200.0f});
        y += 200.0f + line_height;

        // Cropping demo: WrapMode::None (so the long line isn't wrapped) and a
        // box height smaller than the line itself, so the rendered text is
        // clipped at the box edges on all four sides instead of spilling out.
        fl7::fonts::TextStyle crop_text_style = text_style;
        crop_text_style.wrap_mode = fl7::fonts::TextStyle::WrapMode::None;
        crop_text_style.vertical_align = fl7::fonts::TextStyle::VerticalAlign::Middle;
        _bitmap_renderer->draw_text_in_box(
            u8"This single unwrapped line is intentionally far too long and tall to fit, so it must be cropped at the box edges.",
            _font.get(), &crop_text_style, {10.0f, y}, {300.0f, 24.0f});
        y += 24.0f + line_height;

        // Justify demo: WrapMode::Word wraps this into several lines; every
        // line except the last should stretch flush to both box edges, while
        // the last line stays left-aligned.
        fl7::fonts::TextStyle justify_text_style = text_style;
        justify_text_style.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;
        justify_text_style.horizontal_align = fl7::fonts::TextStyle::HorizontalAlign::Justify;
        _bitmap_renderer->draw_text_in_box(
            u8"This text is justified, so every line except the last one should stretch flush to both edges of the box.",
            _font.get(), &justify_text_style, {10.0f, y}, {300.0f, 200.0f});
        y += 200.0f + line_height;

        // Letter/word spacing demo: extra spacing between characters and
        // between words, exercised both point-based and box-based (wrapped).
        fl7::fonts::TextStyle spacing_text_style = text_style;
        spacing_text_style.letter_spacing = 4.0f;
        spacing_text_style.word_spacing = 20.0f;
        _bitmap_renderer->draw_text(
            u8"Letter and word spacing demo",
            _font.get(), &spacing_text_style, {10.0f, y});
        y += line_height;

        spacing_text_style.wrap_mode = fl7::fonts::TextStyle::WrapMode::Word;
        _bitmap_renderer->draw_text_in_box(
            u8"This text has extra letter and word spacing, which should also shift its word-wrap boundaries.",
            _font.get(), &spacing_text_style, {10.0f, y}, {300.0f, 200.0f});
        y += 200.0f + line_height;

        // From here on, continue in a second column to the right: the first
        // column's demos already fill the window's full height on their own.
        // Positioned past the right edge of the first four (very wide,
        // full-ASCII) comparison lines, measured (rather than hardcoded) so
        // it doesn't matter that this column starts back at the very top.
        const float x2 = 10.0f + fl7::fonts::TextLayout::measure_width(text, *_font, text_style) + 40.0f;
        float y2 = text_style.font_size * text_style.scaling.y + 10.0f;

        // Style-run demo: "World" is colored, italicized, and bolded
        // differently than the rest of the text, via a StyleRun override on
        // top of the base TextStyle. Codepoint indices are plain string
        // offsets here since the text is pure ASCII. Bold is a pseudo-bold
        // SDF/MSDF edge bias, so it has no effect on the bitmap renderer.
        const cl7::u8string style_run_text = u8"Hello, World!";
        const fl7::fonts::render::StyleRun style_runs[] = {
            {.codepoint_begin = 7, .codepoint_end = 12, .style = {.weight = 1.0f, .italic_intensity = 1.0f, .text_color = xl7::graphics::Color::YELLOW}},
        };
        _bitmap_renderer->draw_text(style_run_text, _font.get(), &text_style, {x2, y2}, style_runs);
        y2 += line_height;
        _sdf_renderer->draw_text(style_run_text, _font.get(), &text_style, {x2, y2}, style_runs);
        y2 += line_height;
        _msdf_renderer->draw_text(style_run_text, _font.get(), &text_style, {x2, y2}, style_runs);
        y2 += line_height;

        // Whole-line italic demo: TextStyle::italic_intensity applies a
        // pseudo-italic geometric skew (not a true italic typeface).
        fl7::fonts::TextStyle italic_text_style = text_style;
        italic_text_style.italic_intensity = 1.0f;
        _bitmap_renderer->draw_text(u8"Italic text demo", _font.get(), &italic_text_style, {x2, y2});
        y2 += line_height;
        _sdf_renderer->draw_text(u8"Italic text demo", _font.get(), &italic_text_style, {x2, y2});
        y2 += line_height;
        _msdf_renderer->draw_text(u8"Italic text demo", _font.get(), &italic_text_style, {x2, y2});
        y2 += line_height;

        // Whole-line bold demo: TextStyle::weight biases the SDF/MSDF edge
        // threshold to thicken strokes. Bitmap has no distance field to bias,
        // so it's skipped here (weight is simply ignored there).
        fl7::fonts::TextStyle bold_text_style = text_style;
        bold_text_style.weight = 1.0f;
        _sdf_renderer->draw_text(u8"Bold text demo", _font.get(), &bold_text_style, {x2, y2});
        y2 += line_height;
        _msdf_renderer->draw_text(u8"Bold text demo", _font.get(), &bold_text_style, {x2, y2});
        y2 += line_height;

        // Whole-line outline demo: GlyphStyle::outline_color/outline_width add
        // a stroke around the glyph shape via an SDF/MSDF dual-threshold blend.
        // Bitmap has no distance field to blend against, so it's skipped here.
        fl7::fonts::TextStyle outline_text_style = text_style;
        outline_text_style.outline_color = xl7::graphics::Color::BLACK;
        outline_text_style.outline_width = 2.0f;
        _sdf_renderer->draw_text(u8"Outline text demo", _font.get(), &outline_text_style, {x2, y2});
        y2 += line_height;
        _msdf_renderer->draw_text(u8"Outline text demo", _font.get(), &outline_text_style, {x2, y2});
        y2 += line_height;

        // Icon demo: an inline icon (reusing the dummy texture already loaded
        // for the spinning quad above) placed via an IconRun at the '*'
        // placeholder's code point index. Icons keep their own texture colors
        // (not tinted like glyphs) and render identically across all three
        // atlas renderers, since icon rendering doesn't depend on the
        // rasterization technique used for text.
        const fl7::fonts::Icon icon{
            .texture_id = xl7::resources::id_cast<xl7::graphics::textures::Texture2D::Id>(_texture_id),
            .size = {24.0f, 24.0f},
            .offset = {2.0f, -20.0f},
        };
        const cl7::u8string icon_text = u8"Look: * an icon";
        const fl7::fonts::IconRun icon_runs[] = {
            {.codepoint_index = 6, .icon = &icon},
        };
        _bitmap_renderer->draw_text(icon_text, _font.get(), &text_style, {x2, y2}, {}, icon_runs);
        y2 += line_height;
        _sdf_renderer->draw_text(icon_text, _font.get(), &text_style, {x2, y2}, {}, icon_runs);
        y2 += line_height;
        _msdf_renderer->draw_text(icon_text, _font.get(), &text_style, {x2, y2}, {}, icon_runs);
        y2 += line_height;

        // Markup demo: the same bold/color/outline/icon capabilities as the
        // manual StyleRun/IconRun demos above, but authored as a single
        // marked-up string via fl7::fonts::render::parse_markup instead of
        // hand-computed code point indices. Reuses the same icon declared
        // above. [outline=...]/[outline-width=...] only have a visible effect
        // on SDF/MSDF, same as the standalone outline demo. [outline-width]
        // nests independently of [outline], here overriding just the width
        // of an outline whose color was set by the enclosing tag.
        const fl7::fonts::render::NamedIcon named_icons[] = {
            {.name = u8"gem", .icon = &icon},
        };
        const auto markup = fl7::fonts::render::parse_markup(
            u8"[b]Bold[/b] and [color=#ff0000]red[/color] and [icon=gem] and [b][color=#00ff00]both[/color][/b] and [outline=#000000]outlined[/outline] and [outline=#000000][outline-width=3]thick[/outline-width][/outline]!",
            text_style, named_icons);
        _bitmap_renderer->draw_text(markup.text, _font.get(), &text_style, {x2 - 178.0f, y2}, markup.style_runs, markup.icon_runs);
        y2 += line_height;
        _sdf_renderer->draw_text(markup.text, _font.get(), &text_style, {x2 - 178.0f, y2}, markup.style_runs, markup.icon_runs);
        y2 += line_height;
        _msdf_renderer->draw_text(markup.text, _font.get(), &text_style, {x2 - 178.0f, y2}, markup.style_runs, markup.icon_runs);
        y2 += line_height;


        // Kept up to date for further demos (appended to either column).
        (void)y;
        (void)y2;
    }

    /**
     * Performs the application logic.
     */
    void MyApp::_move_impl()
    {
        cl7::profiling::Profiler profiler(u8"MyApp::_move_impl");

        _gui_shell->update();
    }



} // namespace helloworld
