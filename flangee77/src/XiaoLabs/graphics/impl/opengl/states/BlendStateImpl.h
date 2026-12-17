#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
#include "../../../states/BlendState.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace states {



class BlendStateImpl final
    : public graphics::states::BlendState
{

public:
    class Attorney
    {
        static BlendStateImpl* create(const CreateContext& ctx, const graphics::states::BlendStateDesc& desc) { return new BlendStateImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    /**
     * The OpenGL values of a blend state. OpenGL has no state objects (apart
     * from samplers), so the rendering context applies the values individually.
     */
    struct GlValues
    {
        bool is_blending_enabled;
        GLenum src_color_factor;
        GLenum dest_color_factor;
        GLenum color_operation;
        GLenum src_alpha_factor;
        GLenum dest_alpha_factor;
        GLenum alpha_operation;
        GLboolean color_mask[4];

        bool operator==(const GlValues& other) const = default;
    };



    BlendStateImpl() = delete;

    BlendStateImpl(const BlendStateImpl&) = delete;
    BlendStateImpl& operator=(const BlendStateImpl&) = delete;
    BlendStateImpl(BlendStateImpl&&) = delete;
    BlendStateImpl& operator=(BlendStateImpl&&) = delete;



    /**
     * Returns the OpenGL values of this blend state.
     */
    const GlValues& get_gl_values() const { return _gl_values; }



    /**
     * Maps the specified blend state descriptor to corresponding OpenGL
     * values.
     */
    static GlValues map_gl_values(const graphics::states::BlendStateDesc& desc);



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit BlendStateImpl(const CreateContext& ctx, const graphics::states::BlendStateDesc& desc);
    ~BlendStateImpl() override = default;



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
     * The OpenGL values of this blend state.
     */
    GlValues _gl_values;

}; // class BlendStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
