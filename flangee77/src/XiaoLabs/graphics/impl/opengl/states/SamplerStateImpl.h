#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_SAMPLERSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_SAMPLERSTATEIMPL_H
#include "../../../states/SamplerState.h"

#include "../prerequisites.h"



namespace xl7::graphics::impl::opengl {
    class ResourceFactoryImpl;
namespace states {



class SamplerStateImpl final
    : public graphics::states::SamplerState
{

public:
    class Attorney
    {
        static SamplerStateImpl* create(const CreateContext& ctx, const graphics::states::SamplerStateDesc& desc) { return new SamplerStateImpl(ctx, desc); }
        friend class opengl::ResourceFactoryImpl;
    };



    SamplerStateImpl() = delete;

    SamplerStateImpl(const SamplerStateImpl&) = delete;
    SamplerStateImpl& operator=(const SamplerStateImpl&) = delete;
    SamplerStateImpl(SamplerStateImpl&&) = delete;
    SamplerStateImpl& operator=(SamplerStateImpl&&) = delete;



    /**
     * Returns the name of the OpenGL sampler object.
     */
    GLuint get_gl_sampler() const { return _gl_sampler; }



protected:

    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    explicit SamplerStateImpl(const CreateContext& ctx, const graphics::states::SamplerStateDesc& desc);
    ~SamplerStateImpl() override = default;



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
     * The name of the OpenGL sampler object.
     */
    GLuint _gl_sampler = 0;

}; // class SamplerStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_SAMPLERSTATEIMPL_H
