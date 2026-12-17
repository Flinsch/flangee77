#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
#include "../../../states/DepthStencilState.h"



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



    DepthStencilStateImpl() = delete;

    DepthStencilStateImpl(const DepthStencilStateImpl&) = delete;
    DepthStencilStateImpl& operator=(const DepthStencilStateImpl&) = delete;
    DepthStencilStateImpl(DepthStencilStateImpl&&) = delete;
    DepthStencilStateImpl& operator=(DepthStencilStateImpl&&) = delete;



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

}; // class DepthStencilStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_DEPTHSTENCILSTATEIMPL_H
