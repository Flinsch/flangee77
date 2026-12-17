#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
#include "../../../states/BlendState.h"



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



    BlendStateImpl() = delete;

    BlendStateImpl(const BlendStateImpl&) = delete;
    BlendStateImpl& operator=(const BlendStateImpl&) = delete;
    BlendStateImpl(BlendStateImpl&&) = delete;
    BlendStateImpl& operator=(BlendStateImpl&&) = delete;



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

}; // class BlendStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_BLENDSTATEIMPL_H
