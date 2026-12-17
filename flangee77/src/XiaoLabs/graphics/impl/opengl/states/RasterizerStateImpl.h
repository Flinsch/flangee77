#ifndef XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
#define XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
#include "../../../states/RasterizerState.h"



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



    RasterizerStateImpl() = delete;

    RasterizerStateImpl(const RasterizerStateImpl&) = delete;
    RasterizerStateImpl& operator=(const RasterizerStateImpl&) = delete;
    RasterizerStateImpl(RasterizerStateImpl&&) = delete;
    RasterizerStateImpl& operator=(RasterizerStateImpl&&) = delete;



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

}; // class RasterizerStateImpl



} // namespace states
} // namespace xl7::graphics::impl::opengl

#endif // XL7_GRAPHICS_IMPL_OPENGL_STATES_RASTERIZERSTATEIMPL_H
