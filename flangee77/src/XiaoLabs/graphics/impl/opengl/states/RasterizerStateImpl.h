#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
#include "../../../states/RasterizerState.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace states {



class RasterizerStateImpl final
    : public graphics::states::RasterizerState
{

public:
    class Attorney
    {
        static RasterizerStateImpl* create(const CreateContext& ctx, const graphics::states::RasterizerStateDesc& desc) { return new RasterizerStateImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    /**
     * The OpenGL values of a rasterizer state. OpenGL has no state objects (apart
     * from samplers), so the rendering context applies the values individually.
     */
    struct GlValues
    {
        GLenum polygon_mode;
        bool is_culling_enabled;
        GLenum cull_face;
        GLenum front_face;

        bool operator==(const GlValues& other) const = default;
    };



    RasterizerStateImpl() = delete;

    RasterizerStateImpl(const RasterizerStateImpl&) = delete;
    RasterizerStateImpl& operator=(const RasterizerStateImpl&) = delete;
    RasterizerStateImpl(RasterizerStateImpl&&) = delete;
    RasterizerStateImpl& operator=(RasterizerStateImpl&&) = delete;



    /**
     * Returns the OpenGL values of this rasterizer state.
     */
    const GlValues& get_gl_values() const { return _gl_values; }



    /**
     * Maps the specified rasterizer state descriptor to corresponding OpenGL
     * values.
     */
    static GlValues map_gl_values(const graphics::states::RasterizerStateDesc& desc);



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit RasterizerStateImpl(const CreateContext& ctx, const graphics::states::RasterizerStateDesc& desc);
    ~RasterizerStateImpl() override = default;



private:

    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool _acquire_impl() override;

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool _dispose_impl() override;



    // #############################################################################
    // Attributes
    // #############################################################################

    /**
     * The OpenGL values of this rasterizer state.
     */
    GlValues _gl_values;

}; // class RasterizerStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
