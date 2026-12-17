#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
#include "../../../states/DepthStencilState.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace states {



class DepthStencilStateImpl final
    : public graphics::states::DepthStencilState
{

public:
    class Attorney
    {
        static DepthStencilStateImpl* create(const CreateContext& ctx, const graphics::states::DepthStencilStateDesc& desc) { return new DepthStencilStateImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    /**
     * The OpenGL values of a depth/stencil state. OpenGL has no state objects
     * (apart from samplers), so the rendering context applies the values
     * individually.
     */
    struct GlStencilFaceValues
    {
        GLenum function;
        GLenum stencil_fail_operation;
        GLenum depth_fail_operation;
        GLenum pass_operation;

        bool operator==(const GlStencilFaceValues& other) const = default;
    };

    struct GlValues
    {
        bool is_depth_testing_enabled;
        GLboolean depth_mask;
        GLenum depth_function;
        bool is_stenciling_enabled;
        GLuint stencil_test_mask;
        GLuint stencil_write_mask;
        GlStencilFaceValues front_face;
        GlStencilFaceValues back_face;

        bool operator==(const GlValues& other) const = default;
    };



    DepthStencilStateImpl() = delete;

    DepthStencilStateImpl(const DepthStencilStateImpl&) = delete;
    DepthStencilStateImpl& operator=(const DepthStencilStateImpl&) = delete;
    DepthStencilStateImpl(DepthStencilStateImpl&&) = delete;
    DepthStencilStateImpl& operator=(DepthStencilStateImpl&&) = delete;



    /**
     * Returns the OpenGL values of this depth/stencil state.
     */
    const GlValues& get_gl_values() const { return _gl_values; }



    /**
     * Maps the specified depth/stencil state descriptor to corresponding OpenGL
     * values.
     */
    static GlValues map_gl_values(const graphics::states::DepthStencilStateDesc& desc);



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit DepthStencilStateImpl(const CreateContext& ctx, const graphics::states::DepthStencilStateDesc& desc);
    ~DepthStencilStateImpl() override = default;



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
     * The OpenGL values of this depth/stencil state.
     */
    GlValues _gl_values;

}; // class DepthStencilStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
