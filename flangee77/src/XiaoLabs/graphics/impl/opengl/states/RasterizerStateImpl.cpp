#include "RasterizerStateImpl.h"



namespace xl7::graphics::impl::opengl::states {



namespace {

    GLenum _gl_polygon_mode_from(graphics::states::FillMode fill_mode)
    {
        switch (fill_mode)
        {
        // "None" is handled explicitly anyway (nothing is drawn at all).
        case graphics::states::FillMode::None:      return GL_FILL;
        case graphics::states::FillMode::Point:     return GL_POINT;
        case graphics::states::FillMode::Wireframe: return GL_LINE;
        case graphics::states::FillMode::Solid:     return GL_FILL;
        default:
            assert(false);
        }

        return GL_FILL;
    }

} // namespace



    /**
     * Maps the specified rasterizer state descriptor to corresponding OpenGL
     * values.
     */
    RasterizerStateImpl::GlValues RasterizerStateImpl::map_gl_values(const graphics::states::RasterizerStateDesc& desc)
    {
        // The winding order refers to the triangles as they appear on screen, in
        // OpenGL just as in Direct3D, since the image is not flipped vertically.
        return {
            .polygon_mode = _gl_polygon_mode_from(desc.fill_mode),
            .is_culling_enabled = desc.cull_mode != graphics::states::CullMode::None,
            .cull_face = desc.cull_mode == graphics::states::CullMode::Front ? GL_FRONT : GL_BACK,
            .front_face = desc.winding_order == graphics::states::WindingOrder::CounterClockwise ? GL_CCW : GL_CW,
        };
    }



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    RasterizerStateImpl::RasterizerStateImpl(const CreateContext& ctx, const graphics::states::RasterizerStateDesc& desc)
        : RasterizerState(ctx, desc)
        , _gl_values(map_gl_values(desc))
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool RasterizerStateImpl::_acquire_impl()
    {
        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool RasterizerStateImpl::_dispose_impl()
    {
        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
