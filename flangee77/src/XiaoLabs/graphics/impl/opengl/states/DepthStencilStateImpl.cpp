#include "DepthStencilStateImpl.h"



namespace xl7::graphics::impl::opengl::states {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    DepthStencilStateImpl::DepthStencilStateImpl(const CreateContext& ctx, const graphics::states::DepthStencilStateDesc& desc)
        : DepthStencilState(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool DepthStencilStateImpl::_acquire_impl()
    {
        // The state is applied directly from its descriptor,
        // so there is no OpenGL object to create.
        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool DepthStencilStateImpl::_dispose_impl()
    {
        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
