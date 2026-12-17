#ifndef XL7_GRAPHICS_IMPL_OPENGL_GRAPHICSSYSTEMIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_GRAPHICSSYSTEMIMPL_H
#include "../../GraphicsSystem.h"

#include "./prerequisites.h"



namespace xl7::graphics::impl::opengl {



class GraphicsSystemImpl final
    : public GraphicsSystem
{
    struct Registrar
    {
        Registrar() { backend_registry().register_backend(DRIVER_NAME, DRIVER_ALIASES, factory_func, 2); }
        static GraphicsSystem* factory_func() { return new GraphicsSystemImpl(); }
    } static inline const _registrar = {}; // NOLINT(bugprone-throwing-static-initialization): Can only throw if the registry is full, which is a programming error (asserted beforehand).

public:
    static constexpr cl7::u8string_view DRIVER_NAME = u8"OpenGL";
    static constexpr std::initializer_list<cl7::u8string_view> DRIVER_ALIASES = {u8"GL", u8"OpenGL", u8"OGL", u8"OpenGL 4", u8"OpenGL 4.5", u8"OpenGL 4.6"};



    GraphicsSystemImpl(const GraphicsSystemImpl&) = delete;
    GraphicsSystemImpl& operator=(const GraphicsSystemImpl&) = delete;
    GraphicsSystemImpl(GraphicsSystemImpl&&) = delete;
    GraphicsSystemImpl& operator=(GraphicsSystemImpl&&) = delete;



    /**
     * Returns the name of the driver/implementation.
     */
    cl7::u8string_view get_driver_name() const override { return DRIVER_NAME; }



protected:
    GraphicsSystemImpl() = default;
    ~GraphicsSystemImpl() override = default;



private:

    // #############################################################################
    // GraphicsSystem Implementations
    // #############################################################################

    /**
     * Performs preliminary initialization steps so that the rendering device can be
     * created afterward.
     */
    bool _init_before_rendering_device_impl() override;

    /**
     * Handles any remaining cleanup actions after the rendering device has been
     * destroyed.
     */
    bool _shutdown_after_rendering_device_impl() override;

    /**
     * Creates the rendering device (and all of its manager objects), but without
     * fully initializing it so that it can be initialized afterward.
     */
    RenderingDevice* _rendering_device_factory_impl() override;

}; // class GraphicsSystemImpl



} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_GRAPHICSSYSTEMIMPL_H
