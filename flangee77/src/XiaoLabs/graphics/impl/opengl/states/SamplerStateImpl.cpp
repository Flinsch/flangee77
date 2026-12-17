#include "SamplerStateImpl.h"



namespace xl7::graphics::impl::opengl::states {



    // #############################################################################
    // Construction / Destruction
    // #############################################################################

    SamplerStateImpl::SamplerStateImpl(const CreateContext& ctx, const graphics::states::SamplerStateDesc& desc)
        : SamplerState(ctx, desc)
    {
    }



    // #############################################################################
    // Resource Implementations
    // #############################################################################

    /**
     * Requests/acquires the resource, bringing it into a usable state.
     */
    bool SamplerStateImpl::_acquire_impl()
    {
        // Sampler states only keep their descriptor so far.
        return true;
    }

    /**
     * Disposes/"unacquires" the resource.
     * The resource may be in an incompletely acquired state before this function is
     * called. Any cleanup work that is necessary should still be carried out.
     */
    bool SamplerStateImpl::_dispose_impl()
    {
        return true;
    }



} // namespace xl7::graphics::impl::opengl::states
